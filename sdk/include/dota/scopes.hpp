#pragma once

// SAM-192 [plan v3 R-11..R-14, A-01, A-21]: области жизни, структурная
// конкурентность, отмена с причинами, словарь ожиданий, владеющие поля.
//
// Header-only, без новых ABI-вербов (таблица DOTA_SDK_API_TABLE не тронута,
// бамп kCurrentApiVersion не нужен): всё построено поверх GameTick-насоса,
// NPC_GetMana, Events_CopyGameEx/Events_PostGameEx и Entity_IsAlive.
// Хост закрывает области вызовом Scope::Close (выгрузка — Close(Unload)),
// поля плагина обслуживаются TickFields/StopFields из тика и OnUnload.
//
// Инварианты AGENTS.md: без макросов, исключений, RTTI и STL-контейнеров;
// только fn::-контейнеры и сырые массивы фиксированной ёмкости.

#include "dota/async.hpp"
#include "dota/column_ids.hpp"
#include "dota/columns.hpp"
#include "dota/events.hpp"
#include "dota/live.hpp"
#include "dota/orders.hpp"
#include "fn/exec.hpp"
#include "fn/fault.hpp"
#include "fn/reflect.hpp"
#include "fn/result.hpp"
#include "fn/stop_token.hpp"
#include "fn/task.hpp"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <source_location>
#include <span>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

namespace dota {

// ---- R-14: причина отмены ----

// Причина отмены задачи (plan v3 R-14). Несёт CancelSource, доходит до задачи
// через CancelPoint, в Fault — через ToFault.
enum class CancelReason : uint8_t {
  Unload = 0,      // выгрузка плагина: всё принадлежащее плагину гаснет
  Reload = 1,       // горячая перезагрузка модуля
  MatchEnd = 2,     // матч закончился, матчевые области закрыты
  EntityGone = 3,   // сущность-владелец умерла или ушла из мира
  Timeout = 4,      // истёк Within/таймаут ожидания
  Superseded = 5,   // вытеснена: рестарт, сосед упал, новая ветвь
  BranchDropped = 6,// ветвь мира отброшена
  ComponentRestart = 7, // перезапуск компонента (K-09)
  User = 8,         // явный Stop/отмена автором
};

// What: короткое имя причины отмены для логов и Fault.
// Low-level: чистый switch, без вербов.
// Cost: ноль (compile time).
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль (compile time).
// Source: —
// Since: —
constexpr const char *CancelReasonName(CancelReason r) noexcept {
  switch (r) {
  case CancelReason::Unload: return "unload";
  case CancelReason::Reload: return "reload";
  case CancelReason::MatchEnd: return "match-end";
  case CancelReason::EntityGone: return "entity-gone";
  case CancelReason::Timeout: return "timeout";
  case CancelReason::Superseded: return "superseded";
  case CancelReason::BranchDropped: return "branch-dropped";
  case CancelReason::ComponentRestart: return "component-restart";
  case CancelReason::User: return "user";
  }
  return "unknown";
}

// Отмена, доставленная задаче: значение после co_await в отменённой задаче
// (R-14). Причина, а не мусор: получатель ветвится по reason.
struct Cancelled {
  CancelReason reason = CancelReason::User;
};

// What: сворачивает отмену в Fault для цепочек Result<T, Fault>.
// Low-level: Fault::Make(Cancelled, имя причины), без вербов.
// Cost: одна маленькая структура.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: одна маленькая структура.
// Source: —
// Since: —
constexpr fn::Fault ToFault(
    Cancelled c,
    std::source_location loc = std::source_location::current()) noexcept {
  return fn::Fault::Make(fn::FaultCode::Cancelled, CancelReasonName(c.reason),
                         loc);
}

// What: true, если Fault — доставленная отмена (код Cancelled).
// Low-level: сравнение кода, без вербов.
// Cost: ноль.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
constexpr bool IsCancelFault(const fn::Fault &f) noexcept {
  return f.code == fn::FaultCode::Cancelled;
}

// ---- R-14: источник отмены с причиной ----

// Снимок источника отмены: указатель на флаг плюс указатель на причину.
// Тривиально копируем, размер двух указателей, без vtable.
struct CancelToken {
  fn::StopToken stop_{};
  const std::atomic<uint8_t> *reason_ = nullptr;

  // What: пустой токен: StopRequested всегда false (тесты без источника).
  // Low-level: нулевые указатели, без вербов.
  // Cost: ноль.
  // Thread: любой.
  constexpr CancelToken() noexcept = default;

  // What: токен над флагом и причиной источника (только из CancelSource).
  // Low-level: два указателя, без вербов.
  // Cost: ноль.
  // Thread: любой.
  constexpr explicit CancelToken(
      fn::StopToken stop,
      const std::atomic<uint8_t> *reason) noexcept
      : stop_(stop), reason_(reason) {}

  // What: запрошена ли отмена (флаг источника).
  // Low-level: один acquire-load флага, без вербов.
  // Cost: O(1), без аллокаций и локов.
  // Thread: любой.
  bool StopRequested() const noexcept { return stop_.stop_requested(); }

  // What: причина последней отмены (User, если отмены не было).
  // Low-level: один relaxed-load причины, без вербов.
  // Cost: O(1), без аллокаций и локов.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), без аллокаций и локов.
  // Source: —
  // Since: —
  CancelReason Reason() const noexcept {
    if (reason_ == nullptr)
      return CancelReason::User;
    return static_cast<CancelReason>(
        reason_->load(std::memory_order_relaxed));
  }

  // What: флаг как fn::StopToken для Task::SetStopToken и старых точек.
  // Low-level: копия POD-снимка, без вербов.
  // Cost: ноль.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  constexpr fn::StopToken AsStopToken() const noexcept { return stop_; }

  // What: есть ли за токеном живой источник.
  // Low-level: проверка указателя, без вербов.
  // Cost: ноль.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  constexpr bool Valid() const noexcept { return reason_ != nullptr; }
};

// Источник отмены с причиной: живёт у владельца (поле плагина, Scope),
// задачам раздаётся CancelToken-снимок. Первая причина побеждает: повторный
// RequestStop без Reset держит первую причину (обычно Unload).
struct CancelSource {
  fn::StopSource stop_{};
  std::atomic<uint8_t> reason_{static_cast<uint8_t>(CancelReason::User)};

  CancelSource() noexcept = default;
  CancelSource(const CancelSource &) = delete;
  CancelSource &operator=(const CancelSource &) = delete;
  // Move копирует значения. Move нужен только reflect-пробе арности
  // (невычисляемый контекст, не выполняется) и предпубликационной настройке:
  // moved-from объект хранит свой адрес, поэтому токены, выданные до move,
  // продолжают смотреть в старый флаг. Никогда не двигать вооружённый
  // источник и источник с выданными токенами — отмена потеряется тихо.
  CancelSource(CancelSource &&o) noexcept
      : stop_(std::move(o.stop_)),
        reason_(o.reason_.load(std::memory_order_relaxed)) {
    FN_ASSERT(!o.StopRequested(),
              "dota::CancelSource: move armed source orphans its tokens");
  }
  CancelSource &operator=(CancelSource &&o) noexcept {
    FN_ASSERT(!o.StopRequested() && !StopRequested(),
              "dota::CancelSource: move armed source orphans its tokens");
    stop_ = std::move(o.stop_);
    reason_.store(o.reason_.load(std::memory_order_relaxed),
                  std::memory_order_relaxed);
    return *this;
  }

  // What: запросить отмену с причиной (первая причина побеждает).
  // Low-level: relaxed-store причины + release-store флага, без вербов.
  // Cost: O(1), без аллокаций и локов.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), без аллокаций и локов.
  // Source: —
  // Since: —
  void RequestStop(CancelReason r) noexcept {
    if (!stop_.stop_requested()) {
      reason_.store(static_cast<uint8_t>(r), std::memory_order_relaxed);
      stop_.request_stop();
    }
  }

  // What: сбросить флаг и причину (перезапуск после Stop).
  // Low-level: два store, без вербов.
  // Cost: O(1), без аллокаций и локов.
  // Thread: любой (владелец).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), без аллокаций и локов.
  // Source: —
  // Since: —
  void Reset() noexcept {
    stop_.reset();
    reason_.store(static_cast<uint8_t>(CancelReason::User),
                  std::memory_order_relaxed);
  }

  // What: запрошена ли отмена.
  // Low-level: acquire-load флага, без вербов.
  // Cost: O(1), без аллокаций и локов.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), без аллокаций и локов.
  // Source: —
  // Since: —
  bool StopRequested() const noexcept { return stop_.stop_requested(); }

  // What: причина последней отмены (User, если отмены не было).
  // Low-level: relaxed-load, без вербов.
  // Cost: O(1), без аллокаций и локов.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), без аллокаций и локов.
  // Source: —
  // Since: —
  CancelReason Reason() const noexcept {
    return static_cast<CancelReason>(
        reason_.load(std::memory_order_relaxed));
  }

  // What: указатель причины для инжекции в кадр Task (SetStopReason):
  // подвешенная задача несёт ту же причину, что источник.
  // Low-level: адрес поля, без вербов.
  // Cost: ноль.
  // Thread: любой (читать — любой; источник живёт у владельца).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  const std::atomic<uint8_t> *ReasonPtr() const noexcept { return &reason_; }

  // What: снимок для задачи (флаг + причина).
  // Low-level: два указателя, без вербов.
  // Cost: ноль.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  CancelToken Token() const noexcept {
    return CancelToken(stop_.token(), &reason_);
  }

  // What: флаг как fn::StopToken для Task::SetStopToken.
  // Low-level: копия POD-снимка, без вербов.
  // Cost: ноль.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  fn::StopToken AsStopToken() const noexcept { return stop_.token(); }
};

// What: проверка отмены в длинном цикле без co_await (R-14): Some(reason),
// если источник остановлен, иначе пусто.
// Low-level: чтение флага и причины источника, без вербов.
// Cost: O(1), без аллокаций и локов.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций и локов.
// Source: —
// Since: —
inline fn::Option<Cancelled> CancelPoint(
    const CancelSource &src) noexcept {
  if (!src.StopRequested())
    return fn::Option<Cancelled>{};
  return fn::Option<Cancelled>{Cancelled{src.Reason()}};
}

// What: то же для уже взятого токена.
// Low-level: чтение флага и причины токена, без вербов.
// Cost: O(1), без аллокаций и локов.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций и локов.
// Source: —
// Since: —
inline fn::Option<Cancelled> CancelPoint(
    const CancelToken &tok) noexcept {
  if (!tok.StopRequested())
    return fn::Option<Cancelled>{};
  return fn::Option<Cancelled>{Cancelled{tok.Reason()}};
}

// What: причина, инжектированная в кадр подвешенной задачи (R-14):
// кадр несёт причину источника, даже если код после co_await уже не
// выполняется (парк разбирает Defer, см. Task::SetStopReason). Без инжекции
// (Adopt/Script её делают) — User.
// Low-level: чтение reason-слота промиса, без вербов.
// Cost: O(1), без аллокаций и локов.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций и локов.
// Source: —
// Since: —
inline CancelReason TaskCancelReason(const Task<void> &t) noexcept {
  return static_cast<CancelReason>(
      t.StopReasonCode(static_cast<uint8_t>(CancelReason::User)));
}

// ---- R-11: области жизни ----

// Область жизни задачи (plan v3 R-11). Закрывает хост вызовом Close;
// деструктор страхует Close(Unload), если хост не закрыл.
enum class ScopeKind : uint8_t {
  Plugin = 0,  // выгрузка/перезагрузка/отключение: сторож плагина
  Match = 1,   // конец матча: статистика матча
  Tick = 2,    // конец тика: проба, которая нужна только сейчас
  Entity = 3,  // сущность умерла или ушла: преследование цели
  Scenario = 4,// сценарий/компонент: работа одного компонента
  Branch = 5,  // ветвь отброшена: расчёт внутри ветви
};

// What: короткое имя области для логов и инспектора.
// Low-level: чистый switch, без вербов.
// Cost: ноль (compile time).
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль (compile time).
// Source: —
// Since: —
constexpr const char *ScopeKindName(ScopeKind k) noexcept {
  switch (k) {
  case ScopeKind::Plugin: return "plugin";
  case ScopeKind::Match: return "match";
  case ScopeKind::Tick: return "tick";
  case ScopeKind::Entity: return "entity";
  case ScopeKind::Scenario: return "scenario";
  case ScopeKind::Branch: return "branch";
  }
  return "unknown";
}

// Область как владелец задач-сендеров: Spawn складывает в fn::Scope,
// Close(reason) гасит своё и каскадом детей (отмена родителя отменяет
// детей), первая причина побеждает. Некопируема и неперемещаема: дети
// держат указатель на родителя.
class Scope {
  ScopeKind kind_ = ScopeKind::Plugin;
  CancelSource cancel_{};
  fn::Scope senders_{};
  Scope *parent_ = nullptr;
  Scope *kids_[8]{};
  uint8_t nkids_ = 0;
  bool closed_ = false;

  // What: отцепить ребёнка из списка (вызывается деструктором ребёнка).
  // Low-level: линейный поиск по ≤8 указателям, без вербов.
  // Cost: O(8), без аллокаций и локов.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(8), без аллокаций и локов.
  // Source: —
  // Since: —
  void Unadopt(Scope *kid) noexcept {
    for (uint8_t i = 0; i < nkids_; ++i) {
      if (kids_[i] == kid) {
        kids_[i] = kids_[--nkids_];
        kids_[nkids_] = nullptr;
        return;
      }
    }
  }

public:
  // What: область вида kind, опционально ребёнок parent (регистрация).
  // Low-level: запись указателей; переполнение детей — FN_ASSERT, без вербов.
  // Cost: O(1), без аллокаций.
  // Thread: игровой.
  explicit Scope(ScopeKind kind = ScopeKind::Plugin,
                 Scope *parent = nullptr) noexcept
      : kind_(kind), parent_(parent) {
    if (parent_ != nullptr) {
      if (parent_->nkids_ >= 8) {
        FN_ASSERT(false, "dota::Scope: too many child scopes (max 8)");
        parent_ = nullptr;
        return;
      }
      parent_->kids_[parent_->nkids_++] = this;
    }
  }

  Scope(const Scope &) = delete;
  Scope &operator=(const Scope &) = delete;
  Scope(Scope &&) = delete;
  Scope &operator=(Scope &&) = delete;

  // What: страховка хоста: незакрытая область гаснет с Unload.
  // Low-level: Close(Unload) + отцепление от родителя, без вербов.
  // Cost: O(дети), без аллокаций.
  // Thread: игровой.
  ~Scope() noexcept {
    if (!closed_)
      Close(CancelReason::Unload);
    if (parent_ != nullptr)
      parent_->Unadopt(this);
  }

  // What: вид области (plugin/match/tick/entity/scenario/branch).
  // Low-level: чтение поля, без вербов.
  // Cost: ноль.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  ScopeKind Kind() const noexcept { return kind_; }

  // What: закрыта ли область (Close уже вызван).
  // Low-level: чтение флага, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  bool IsClosed() const noexcept { return closed_; }

  // What: причина закрытия (User, если не закрыта).
  // Low-level: чтение причины источника, без вербов.
  // Cost: O(1).
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  CancelReason Reason() const noexcept { return cancel_.Reason(); }

  // What: токен отмены области для задач и CancelPoint.
  // Low-level: два указателя, без вербов.
  // Cost: ноль.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  CancelToken Token() const noexcept { return cancel_.Token(); }

  // What: флаг как fn::StopToken для Task::SetStopToken.
  // Low-level: копия POD-снимка, без вербов.
  // Cost: ноль.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  fn::StopToken AsStopToken() const noexcept {
    return cancel_.AsStopToken();
  }

  // What: положить сендер в область; после Close/Stop — отказ (false).
  // Сендеры токена не несут (канал fn::Scope — bool-only Abandoned):
  // причина отмены области читается через Token()/Reason() и доставляется
  // задачам-корутинам инжекцией в кадре (Script::Adopt + TaskCancelReason).
  // Low-level: fn::Scope::Spawn, без вербов.
  // Cost: O(1), аллокация кадра — из квоты exec.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1), аллокация кадра — из квоты exec.
  // Source: —
  // Since: —
  template <typename Sender>
    requires fn::exec::detail::IsSender<std::remove_cvref_t<Sender>>
  bool Spawn(Sender &&sender) noexcept {
    if (closed_ || cancel_.StopRequested())
      return false;
    return senders_.Spawn(std::forward<Sender>(sender));
  }

  // What: погасить область с причиной и каскадом детей (первая побеждает).
  // Low-level: RequestStop + CancelAll + Close детей, без вербов.
  // Cost: O(дети + задачи), без аллокаций.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(дети + задачи), без аллокаций.
  // Source: —
  // Since: —
  void Cancel(CancelReason r) noexcept {
    cancel_.RequestStop(r);
    senders_.CancelAll();
    for (uint8_t i = 0; i < nkids_; ++i) {
      if (kids_[i] != nullptr)
        kids_[i]->Cancel(r);
    }
  }

  // What: закрыть область (вызывает хост; повторный вызов — no-op).
  // Low-level: Cancel + флаг закрытия, без вербов.
  // Cost: O(дети + задачи), без аллокаций.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(дети + задачи), без аллокаций.
  // Source: —
  // Since: —
  void Close(CancelReason r) noexcept {
    if (closed_)
      return;
    closed_ = true;
    Cancel(r);
  }

  // What: число незавершённых задач области (своих; дети считаются отдельно).
  // Low-level: fn::Scope::PendingCount, без вербов.
  // Cost: O(задачи ≤16).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(задачи ≤16).
  // Source: —
  // Since: —
  size_t PendingCount() const noexcept { return senders_.PendingCount(); }

  // What: все свои задачи завершены или погашены.
  // Low-level: PendingCount == 0, без вербов.
  // Cost: O(задачи ≤16).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(задачи ≤16).
  // Source: —
  // Since: —
  bool PollReady() const noexcept { return senders_.PollReady(); }
};

namespace detail_scopes {

// What: игровое время хоста (для таймаутов ожиданий).
// Low-level: верб GameRules_GetGameTime, без аллокаций.
// Cost: один верб за вызов.
// Thread: игровой.
inline float GameNow() noexcept {
  return (detail::g_Api && detail::g_Api->GameRules_GetGameTime)
             ? detail::g_Api->GameRules_GetGameTime()
             : 0.0f;
}

// What: true, если value_type сендера — fn::Result<T, fn::Fault>.
// Low-level: чистый типаж, без вербов.
// Cost: ноль (compile time).
// Thread: любой (compile time).
template <typename T> struct IsFaultResult : std::false_type {};
template <typename U>
struct IsFaultResult<fn::Result<U, fn::Fault>> : std::true_type {};

// What: true, если предикат — колонко-зависимый GuardedPredicate (только ему
// разрешён tick == nullptr: guard давит лишние вычисления сам).
// Low-level: чистый типаж, без вербов.
// Cost: ноль (compile time).
// Thread: любой (compile time).
template <typename P> struct IsGuarded : std::false_type {};
template <typename C, typename P>
struct IsGuarded<GuardedPredicate<C, P>> : std::true_type {};

} // namespace detail_scopes

// ---- R-12: структурная конкурентность ----

// Группа задач как область (plan v3 R-12): все Spawn живут не дольше нее.
// Принимает только сендеры со значением fn::Result<T, fn::Fault>: первая
// ошибка гасит соседей (Superseded) и забирается через TakeFault с точкой
// Spawn в async-стеке (Fault::At); выше по стеку клеится через Because.
// Отмена Nursery гасит детей; висящих задач без владельца нет.
class Nursery {
  Scope scope_;
  fn::Fault first_{};
  bool has_fault_ = false;

  // What: записать первую ошибку, погасить соседей с Superseded.
  // Low-level: копия Fault + At + Scope::Cancel, без вербов.
  // Cost: O(задачи), без аллокаций.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(задачи), без аллокаций.
  // Source: —
  // Since: —
  void NoteFault(const fn::Fault &f, std::source_location loc) noexcept {
    if (has_fault_)
      return;
    has_fault_ = true;
    first_ = f.At(loc);
    scope_.Cancel(CancelReason::Superseded);
  }

public:
  // What: группа вида kind (по умолчанию Branch), опционально ребёнок parent.
  // Low-level: конструктор Scope, без вербов.
  // Cost: ноль сверх Scope.
  // Thread: игровой.
  explicit Nursery(ScopeKind kind = ScopeKind::Branch,
                   Scope *parent = nullptr) noexcept
      : scope_(kind, parent) {}

  Nursery(const Nursery &) = delete;
  Nursery &operator=(const Nursery &) = delete;
  Nursery(Nursery &&) = delete;
  Nursery &operator=(Nursery &&) = delete;

  // What: страховка хоста: незакрытая группа гаснет с BranchDropped.
  // Low-level: Scope::~Scope, без вербов.
  // Cost: O(дети + задачи).
  // Thread: игровой.
  ~Nursery() noexcept {
    if (!scope_.IsClosed())
      scope_.Close(CancelReason::BranchDropped);
  }

  // What: положить задачу в группу; после первой ошибки — отказ (false).
  // Ошибка дочерней задачи гасит соседей и ждёт TakeFault.
  // Замыкание держит raw this: его время жизни ограничено записями scope_
  // (Close/Cancel/~Scope синхронно дренируют записи на игровом потоке до
  // освобождения памяти), moves удалены — адрес стабилен. Только игровой.
  // Low-level: Then-ответвление с NoteFault поверх Scope::Spawn, без вербов.
  // Cost: O(1) + кадр сендера из квоты exec.
  // Thread: игровой.
  template <typename Sender>
    requires(fn::exec::detail::IsSender<std::remove_cvref_t<Sender>> &&
             detail_scopes::IsFaultResult<
                 typename std::remove_cvref_t<Sender>::value_type>::value)
  bool Spawn(Sender &&sender,
             std::source_location loc =
                 std::source_location::current()) noexcept {
    if (has_fault_)
      return false;
    auto tapped =
        std::forward<Sender>(sender) |
        fn::exec::Then([this, loc](typename std::remove_cvref_t<
                                   Sender>::value_type r) noexcept {
          if (!r)
            NoteFault(r.Error(), loc);
          return r;
        });
    return scope_.Spawn(std::move(tapped));
  }

  // What: положить обычную задачу без Result-ошибки в значении (например,
  // WaitTicks | Then, чей value_type уже распакован из Result в int/void):
  // надзора за ошибкой нет, просто в область; после первой ошибки — отказ.
  // Low-level: прямой Scope::Spawn, без вербов.
  // Cost: O(1) + кадр сендера из квоты exec.
  // Thread: игровой.
  template <typename Sender>
    requires(fn::exec::detail::IsSender<std::remove_cvref_t<Sender>> &&
             !detail_scopes::IsFaultResult<
                 typename std::remove_cvref_t<Sender>::value_type>::value)
  bool Spawn(Sender &&sender,
             std::source_location =
                 std::source_location::current()) noexcept {
    if (has_fault_)
      return false;
    return scope_.Spawn(std::forward<Sender>(sender));
  }

  // What: забрать первую ошибку группы (пусто — ошибок не было); забирает
  // один раз, повторный вызов пуст. Выше по стеку клеить через Because.
  // Low-level: копия Fault + сброс флага, без вербов.
  // Cost: O(1).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  fn::Option<fn::Fault> TakeFault() noexcept {
    if (!has_fault_)
      return fn::Option<fn::Fault>{};
    has_fault_ = false;
    return fn::Option<fn::Fault>{first_};
  }

  // What: погасить группу с причиной (отмена родителя отменяет детей).
  // Low-level: Scope::Cancel, без вербов.
  // Cost: O(задачи), без аллокаций.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(задачи), без аллокаций.
  // Source: —
  // Since: —
  void Cancel(CancelReason r) noexcept { scope_.Cancel(r); }

  // What: закрыть группу (повторный вызов — no-op).
  // Low-level: Scope::Close, без вербов.
  // Cost: O(задачи), без аллокаций.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(задачи), без аллокаций.
  // Source: —
  // Since: —
  void Close(CancelReason r) noexcept { scope_.Close(r); }

  // What: все задачи группы завершены или погашены.
  // Low-level: Scope::PollReady, без вербов.
  // Cost: O(задачи ≤16).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(задачи ≤16).
  // Source: —
  // Since: —
  bool PollReady() const noexcept { return scope_.PollReady(); }

  // What: число незавершённых задач группы.
  // Low-level: Scope::PendingCount, без вербов.
  // Cost: O(задачи ≤16).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(задачи ≤16).
  // Source: —
  // Since: —
  size_t PendingCount() const noexcept { return scope_.PendingCount(); }
};

// ---- R-13: словарь ожиданий ----

// What: подождать длительность на колесе таймеров (R-13 Delay).
// Low-level: dota::WaitDuration поверх TimerWheel, без опроса.
// Cost: ноль в простое; одно пробуждение GameTick-насоса.
// Thread: только внутри dota::Task (co_await), завершение — игровой тик.
// Unit: —
// Thread level: Game
// Phase: только внутри dota::Task (co_await), завершение — игровой тик.
// Price: ноль в простое; одно пробуждение GameTick-насоса.
// Source: —
// Since: —
inline WaitDuration Delay(Duration d) noexcept { return WaitDuration{d}; }

// What: подождать N тиков на колесе таймеров.
// Low-level: dota::WaitTicks поверх TimerWheel, без опроса.
// Cost: ноль в простое; одно пробуждение GameTick-насоса.
// Thread: только внутри dota::Task (co_await), завершение — игровой тик.
// Unit: —
// Thread level: Game
// Phase: только внутри dota::Task (co_await), завершение — игровой тик.
// Price: ноль в простое; одно пробуждение GameTick-насоса.
// Source: —
// Since: —
inline WaitTicks Ticks(uint32_t n) noexcept { return WaitTicks{n}; }

// What: опрос каждый тик (true) или пересчёт по тику колонок (false):
// профиль-флаг словаря ожиданий. Колесо (Delay/Ticks/WaitExpr с колонкой)
// не опрашивает; произвольная лямбда, события и GuardedUntil (фабрика Until:
// Op будит каждый тик, предикат давит guard) — опрашивают.
// Low-level: чистый типаж, без вербов.
// Cost: ноль (compile time).
// Thread: любой (compile time).
template <typename S> inline constexpr bool PollsEachTick = true;
template <> inline constexpr bool PollsEachTick<WaitTicks> = false;
template <> inline constexpr bool PollsEachTick<WaitSeconds> = false;
template <> inline constexpr bool PollsEachTick<WaitDuration> = false;

// Предикат-выражение из колонки снимка (R-13 Until): мана ≥ порога.
// Считает вычисления (evals) для профиля; kMask — бит колонки Manas.
struct ManaAtLeast {
  Handle h{};
  float min_mana = 0.0f;
  mutable uint32_t evals = 0;
  static constexpr ColumnMask kMask =
      (1u << static_cast<uint32_t>(ColumnId::Manas));

  // What: проверить ману юнита через верб (считает вызов для профиля).
  // Low-level: верб NPC_GetMana, без аллокаций.
  // Cost: один верб за вычисление.
  // Thread: игровой.
  bool operator()() const noexcept {
    ++evals;
    if (!detail::g_Api || !detail::g_Api->NPC_GetMana)
      return false;
    return detail::g_Api->NPC_GetMana(h) >= min_mana;
  }
};

// Until с пересчётом по тику колонки (R-13): предикат вычисляется один раз
// при постановке и дальше — только когда *tick изменился (тик колонки из
// UpdateColumnTicks / col_ticks). Таймаут — по игровым часам. Сырой предикат
// с tick == nullptr запрещён (FN_ASSERT в Start): произвольная лямбда с
// опросом каждый тик — это dota::WaitUntil, а колонко-зависимый путь с
// пробуждением каждый тик строится фабрикой Until (GuardedPredicate, трейт
// PollsEachTick для неё — true).
template <typename Pred> struct WaitExpr : fn::exec::detail::SenderTag {
  using value_type = bool;
  using error_type = fn::exec::ExecError;
  static constexpr bool kNeedsMainTick = true;

  Pred pred;
  const uint32_t *tick = nullptr;
  float timeout = 5.0f;

  // What: ожидание с таймаутом в секундах.
  // Low-level: поля, без вербов.
  // Cost: ноль.
  // Thread: любой (постановка — игровой тик внутри Task).
  WaitExpr(Pred p, const uint32_t *t, float s) noexcept(
      std::is_nothrow_move_constructible_v<Pred>)
      : pred(std::move(p)), tick(t), timeout(s) {}

  // What: ожидание с типизированной длительностью.
  // Low-level: поля, без вербов.
  // Cost: ноль.
  // Thread: любой (постановка — игровой тик внутри Task).
  WaitExpr(Pred p, const uint32_t *t, Duration d) noexcept(
      std::is_nothrow_move_constructible_v<Pred>)
      : pred(std::move(p)), tick(t), timeout(d.seconds) {}

  template <typename Rcvr> struct Op {
    Pred pred;
    const uint32_t *tick = nullptr;
    float timeout = 5.0f;
    uint32_t last = 0;
    float deadline = 0.0f;
    bool done = false;
    Rcvr rcvr;

    // What: построить операцию ожидания.
    // Low-level: поля, без вербов.
    // Cost: ноль.
    // Thread: игровой.
    Op(Pred p, const uint32_t *t, float s, Rcvr r) noexcept
        : pred(std::move(p)), tick(t), timeout(s), rcvr(std::move(r)) {}

    Op(const Op &) = delete;
    Op &operator=(const Op &) = delete;
    Op(Op &&) = delete;
    Op &operator=(Op &&) = delete;

    // What: первичное вычисление; дальше — GameTick-диспетч.
    // Low-level: один вызов предиката + Enqueue, без вербов кроме предиката.
    // Cost: один вызов предиката.
    // Thread: игровой.
    void Start() noexcept {
      FN_ASSERT(tick != nullptr || detail_scopes::IsGuarded<Pred>::value,
                "dota::WaitExpr: raw predicate requires a column tick; "
                "use Until() or dota::WaitUntil");
      if (pred()) {
        rcvr.SetValue(true);
        return;
      }
      if (timeout <= 0.0f) {
        rcvr.SetValue(false);
        return;
      }
      if constexpr (requires(const Rcvr &r) { r.Abandoned(); }) {
        if (rcvr.Abandoned()) {
          rcvr.SetStopped();
          return;
        }
      }
      last = tick != nullptr ? *tick : 0u;
      deadline = detail_scopes::GameNow() + timeout;
      fn::exec::GameTick().Enqueue(&Dispatch, this);
    }

    // What: GameTick-диспетч: пересчёт только при смене тика колонки.
    // Low-level: сравнение тика + предикат при смене, без вербов кроме него.
    // Cost: O(1) в простое; предикат — только при смене колонки.
    // Thread: игровой тик.
    static void Dispatch(void *ctx) noexcept {
      auto *self = static_cast<Op *>(ctx);
      if (self->done)
        return;
      if constexpr (requires(const Rcvr &r) { r.Abandoned(); }) {
        if (self->rcvr.Abandoned()) {
          self->done = true;
          self->rcvr.SetStopped();
          return;
        }
      }
      const uint32_t cur = self->tick != nullptr ? *self->tick : self->last + 1;
      if (cur != self->last) {
        self->last = cur;
        if (self->pred()) {
          self->done = true;
          self->rcvr.SetValue(true);
          return;
        }
      }
      if (detail_scopes::GameNow() >= self->deadline) {
        self->done = true;
        self->rcvr.SetValue(false);
        return;
      }
      fn::exec::GameTick().Enqueue(&Dispatch, self);
    }
  };

  // What: связать ожидание с получателем (план/домен — по типу значения).
  // Low-level: построение Op, без вербов.
  // Cost: ноль (постановка — в Start).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль (постановка — в Start).
  // Source: —
  // Since: —
  template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
    return Op<Rcvr>{std::move(pred), tick, timeout, std::move(rcvr)};
  }
  // What: связать ожидание с получателем (копируемый предикат).
  // Low-level: построение Op, без вербов.
  // Cost: ноль (постановка — в Start).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль (постановка — в Start).
  // Source: —
  // Since: —
  template <typename Rcvr>
    requires std::is_copy_constructible_v<Pred>
  Op<Rcvr> Connect(Rcvr rcvr) const &noexcept {
    return Op<Rcvr>{pred, tick, timeout, std::move(rcvr)};
  }
};

// What: вывод типа предиката WaitExpr (CTAD) для таймаута в секундах.
// Low-level: только типы, без вербов.
// Cost: ноль (compile time).
// Thread: любой (compile time).
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль (compile time).
// Source: —
// Since: —
template <typename Pred>
WaitExpr(Pred, const uint32_t *, float) -> WaitExpr<std::decay_t<Pred>>;

// What: вывод типа предиката WaitExpr (CTAD) для типизированной длительности.
// Low-level: только типы, без вербов.
// Cost: ноль (compile time).
// Thread: любой (compile time).
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль (compile time).
// Source: —
// Since: —
template <typename Pred>
WaitExpr(Pred, const uint32_t *, Duration) -> WaitExpr<std::decay_t<Pred>>;

template <typename Pred>
inline constexpr bool PollsEachTick<WaitExpr<Pred>> = false;

// GuardedUntil будит Op каждый тик (tick == nullptr, guard давит лишние
// вычисления предиката): профиль честен — эта инстанциация опрашивает.
template <typename ColTicksFn, typename Pred>
inline constexpr bool
    PollsEachTick<WaitExpr<GuardedPredicate<ColTicksFn, Pred>>> = true;

// What: Until по маске колонок (R-13, фабрика поверх GuardUntilColumns):
// предикат вычисляется только при смене подписанных колонок col_ticks —
// реального выхода UpdateColumnTicks. Будит Op каждый тик (см. трейт выше),
// лишние вычисления давит ColumnPollGuard. Таймаут — по игровым часам.
// Low-level: GuardedPredicate + WaitExpr, без вербов кроме предиката.
// Cost: пробуждение за тик + предикат только при смене колонок.
// Thread: постановка — игровой тик внутри Task.
// Unit: —
// Thread level: Game
// Phase: постановка — игровой тик внутри Task.
// Price: пробуждение за тик + предикат только при смене колонок.
// Source: —
// Since: —
template <typename ColTicksFn, typename Pred>
WaitExpr<GuardedPredicate<ColTicksFn, Pred>>
Until(ColTicksFn col_ticks, ColumnMask mask, Pred pred,
      float timeout_sec) noexcept(
      std::is_nothrow_move_constructible_v<ColTicksFn> &&
      std::is_nothrow_move_constructible_v<Pred>) {
  return WaitExpr<GuardedPredicate<ColTicksFn, Pred>>(
      GuardUntilColumns(col_ticks, mask, std::move(pred)), nullptr,
      timeout_sec);
}

// What: то же с типизированной длительностью.
// Low-level: GuardedPredicate + WaitExpr, без вербов кроме предиката.
// Cost: пробуждение за тик + предикат только при смене колонок.
// Thread: постановка — игровой тик внутри Task.
// Unit: —
// Thread level: Game
// Phase: постановка — игровой тик внутри Task.
// Price: пробуждение за тик + предикат только при смене колонок.
// Source: —
// Since: —
template <typename ColTicksFn, typename Pred>
WaitExpr<GuardedPredicate<ColTicksFn, Pred>>
Until(ColTicksFn col_ticks, ColumnMask mask, Pred pred,
      Duration timeout) noexcept(
      std::is_nothrow_move_constructible_v<ColTicksFn> &&
      std::is_nothrow_move_constructible_v<Pred>) {
  return WaitExpr<GuardedPredicate<ColTicksFn, Pred>>(
      GuardUntilColumns(col_ticks, mask, std::move(pred)), nullptr, timeout);
}

// Next<ev::X> (R-13): первое событие id, строго новее постановки — через
// seq-курсор ListenSince (events.hpp), поэтому повтор идентичного события
// доставляется, а не умирает по таймауту. Опрос каждый тик —
// PollsEachTick::true, видно в профиле. Пустой Option — таймаут (как R-14:
// конец потока, причина в таймауте). Без Since-вербы — legacy-откат на
// FindRecent с побайтовой базой.
struct NextEvent : fn::exec::detail::SenderTag {
  using value_type = fn::Option<GameEventExAbi>;
  using error_type = fn::exec::ExecError;
  static constexpr bool kNeedsMainTick = true;

  events::GameEventId id{};
  Handle entity{};
  float timeout = 5.0f;

  // What: ждать событие id (любая сущность) с таймаутом в секундах.
  // Low-level: поля, без вербов.
  // Cost: ноль.
  // Thread: любой (постановка — игровой тик внутри Task).
  NextEvent(events::GameEventId e, float s = 5.0f) noexcept
      : id(e), timeout(s) {}

  // What: ждать событие id по сущности (комбинация с таймаутом — через
  // поле timeout после конструкции: w.entity = h).
  // Low-level: поля, без вербов.
  // Cost: ноль.
  // Thread: любой (постановка — игровой тик внутри Task).
  NextEvent(events::GameEventId e, Handle h) noexcept : id(e), entity(h) {}

  // What: ждать событие id с типизированной длительностью.
  // Low-level: поля, без вербов.
  // Cost: ноль.
  // Thread: любой (постановка — игровой тик внутри Task).
  NextEvent(events::GameEventId e, Duration d) noexcept
      : id(e), timeout(d.seconds) {}

  template <typename Rcvr> struct Op {
    events::GameEventId id{};
    Handle entity{};
    float timeout = 5.0f;
    float deadline = 0.0f;
    bool done = false;
    // Seq-курсор ListenSince: доставляется только событие новее курсора —
    // повтор идентичного события не теряется. Без Since-вербы use_cursor_
    // false: legacy-откат на FindRecent с побайтовой базой (had/base/Same).
    uint64_t cursor_ = 0;
    bool use_cursor_ = false;
    bool had = false;
    GameEventExAbi base{};
    Rcvr rcvr;

    // What: построить операцию ожидания события.
    // Low-level: поля, без вербов.
    // Cost: ноль.
    // Thread: игровой.
    Op(events::GameEventId e, Handle h, float s, Rcvr r) noexcept
        : id(e), entity(h), timeout(s), rcvr(std::move(r)) {}

    Op(const Op &) = delete;
    Op &operator=(const Op &) = delete;
    Op(Op &&) = delete;
    Op &operator=(Op &&) = delete;

    // What: встать за последнее буферизованное событие (курсор) или снять
    // базу (legacy) и встать на GameTick-диспетч.
    // Low-level: ListenSince-дренаж или FindRecent + Enqueue, без аллокаций.
    // Cost: один проход кольца за постановку.
    // Thread: игровой.
    void Start() noexcept {
      if constexpr (requires(const Rcvr &r) { r.Abandoned(); }) {
        if (rcvr.Abandoned()) {
          rcvr.SetStopped();
          return;
        }
      }
      use_cursor_ =
          (detail::g_Api && detail::g_Api->Events_CopyGameExSince != nullptr);
      if (use_cursor_) {
        GameEventExAbi tmp[8]{};
        while (events::ListenSince(std::span<GameEventExAbi>(tmp), cursor_) ==
               8) {
        }
      } else {
        GameEventExAbi cur{};
        had = events::FindRecent(id, &cur) && EntityMatch(cur);
        if (had)
          base = cur;
      }
      deadline = detail_scopes::GameNow() + timeout;
      fn::exec::GameTick().Enqueue(&Dispatch, this);
    }

    // What: GameTick-диспетч: завершить на новом событии или таймауте.
    // Low-level: ListenSince с курсором (или FindRecent + база в legacy),
    // без аллокаций.
    // Cost: один проход кольца за тик (PollsEachTick).
    // Thread: игровой тик.
    static void Dispatch(void *ctx) noexcept {
      auto *self = static_cast<Op *>(ctx);
      if (self->done)
        return;
      if constexpr (requires(const Rcvr &r) { r.Abandoned(); }) {
        if (self->rcvr.Abandoned()) {
          self->done = true;
          self->rcvr.SetStopped();
          return;
        }
      }
      if (self->use_cursor_) {
        GameEventExAbi tmp[8]{};
        size_t n = 0;
        const GameEventExAbi *hit = nullptr;
        do {
          n = events::ListenSince(std::span<GameEventExAbi>(tmp),
                                  self->cursor_);
          for (size_t i = 0; i < n; ++i) {
            if (tmp[i].name == static_cast<uint32_t>(self->id) &&
                self->EntityMatch(tmp[i])) {
              hit = &tmp[i];
              break;
            }
          }
        } while (n == 8 && hit == nullptr);
        if (hit != nullptr) {
          self->done = true;
          self->rcvr.SetValue(fn::Option<GameEventExAbi>{*hit});
          return;
        }
      } else {
        GameEventExAbi cur{};
        if (events::FindRecent(self->id, &cur) && self->EntityMatch(cur) &&
            (!self->had || !Same(self->base, cur))) {
          self->done = true;
          self->rcvr.SetValue(fn::Option<GameEventExAbi>{cur});
          return;
        }
      }
      if (detail_scopes::GameNow() >= self->deadline) {
        self->done = true;
        self->rcvr.SetValue(fn::Option<GameEventExAbi>{});
        return;
      }
      fn::exec::GameTick().Enqueue(&Dispatch, self);
    }

  private:
    // What: фильтр сущности: пустой Handle принимает любое событие.
    // Low-level: сравнение Handle, без вербов.
    // Cost: ноль.
    // Thread: игровой.
    bool EntityMatch(const GameEventExAbi &ev) const noexcept {
      return !entity.IsValid() || ev.entity == entity;
    }

    // What: побайтово-равные события (legacy-откат без Since-вербы).
    // Low-level: сравнение полей и значений, без вербов.
    // Cost: O(value_count ≤ 24).
    // Thread: любой.
    static bool Same(const GameEventExAbi &a,
                     const GameEventExAbi &b) noexcept {
      if (a.name != b.name || !(a.entity == b.entity) ||
          a.value_count != b.value_count)
        return false;
      for (uint8_t i = 0; i < a.value_count; ++i) {
        // NaN-safe float compare: identical NaN payloads mean "same event".
        const float x = a.values[i].f;
        const float y = b.values[i].f;
        if (a.values[i].key_hash != b.values[i].key_hash ||
            a.values[i].type != b.values[i].type ||
            a.values[i].i != b.values[i].i ||
            (x != y && (x == x || y == y)))
          return false;
      }
      return true;
    }
  };

  // What: связать ожидание с получателем (план/домен — по типу значения).
  // Low-level: построение Op, без вербов.
  // Cost: ноль (постановка — в Start).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль (постановка — в Start).
  // Source: —
  // Since: —
  template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
    return Op<Rcvr>{id, entity, timeout, std::move(rcvr)};
  }
  // What: связать ожидание с получателем (константный доступ).
  // Low-level: построение Op, без вербов.
  // Cost: ноль (постановка — в Start).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль (постановка — в Start).
  // Source: —
  // Since: —
  template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) const &noexcept {
    return Op<Rcvr>{id, entity, timeout, std::move(rcvr)};
  }
};

// Acked (R-13) V1: приказ дожил до следующего паблиша — движок применил
// состояние, отдельного ack-верба в таблице нет (решение: персональный
// ack-верб — будущая работа ABI, V1 селится на границе тика).
// Оговорка V1: отклонённый движком приказ (стан, переполненная очередь)
// тоже числится подтверждённым — отказа в квитанции нет, отличить нечем.
struct WaitAck : fn::exec::detail::SenderTag {
  using value_type = orders::OrderReceipt;
  using error_type = fn::exec::ExecError;
  static constexpr bool kNeedsMainTick = true;

  orders::OrderReceipt receipt{};

  // What: ждать подтверждения квитанции (V1: следующий паблиш).
  // Low-level: поле, без вербов.
  // Cost: ноль.
  // Thread: любой (постановка — игровой тик внутри Task).
  explicit WaitAck(orders::OrderReceipt r) noexcept : receipt(r) {}

  template <typename Rcvr> struct Op {
    orders::OrderReceipt receipt{};
    Rcvr rcvr;

    // What: построить операцию ожидания подтверждения.
    // Low-level: поля, без вербов.
    // Cost: ноль.
    // Thread: игровой.
    Op(orders::OrderReceipt r, Rcvr rcvr) noexcept
        : receipt(r), rcvr(std::move(rcvr)) {}

    Op(const Op &) = delete;
    Op &operator=(const Op &) = delete;
    Op(Op &&) = delete;
    Op &operator=(Op &&) = delete;

    // What: встать на следующий GameTick (граница паблиша).
    // Low-level: Enqueue, без вербов.
    // Cost: O(1).
    // Thread: игровой.
    void Start() noexcept {
      if constexpr (requires(const Rcvr &r) { r.Abandoned(); }) {
        if (rcvr.Abandoned()) {
          rcvr.SetStopped();
          return;
        }
      }
      fn::exec::GameTick().Enqueue(&Dispatch, this);
    }

    // What: GameTick-диспетч: вернуть квитанцию (движок видел паблиш).
    // Low-level: SetValue, без вербов.
    // Cost: O(1).
    // Thread: игровой тик.
    static void Dispatch(void *ctx) noexcept {
      auto *self = static_cast<Op *>(ctx);
      if constexpr (requires(const Rcvr &r) { r.Abandoned(); }) {
        if (self->rcvr.Abandoned()) {
          self->rcvr.SetStopped();
          return;
        }
      }
      self->rcvr.SetValue(self->receipt);
    }
  };

  // What: связать ожидание с получателем (план/домен — по типу значения).
  // Low-level: построение Op, без вербов.
  // Cost: ноль (постановка — в Start).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль (постановка — в Start).
  // Source: —
  // Since: —
  template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
    return Op<Rcvr>{receipt, std::move(rcvr)};
  }
  // What: связать ожидание с получателем (константный доступ).
  // Low-level: построение Op, без вербов.
  // Cost: ноль (постановка — в Start).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль (постановка — в Start).
  // Source: —
  // Since: —
  template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) const &noexcept {
    return Op<Rcvr>{receipt, std::move(rcvr)};
  }
};

// ---- A-01: владеющие поля плагина ----

// Одна корутина плагина (A-01 Script): EnsureRunning не перезапускает идущую,
// Restart перезапускает, Stop(reason) гасит с причиной из R-14, Pause держит
// состояние без потери. Хост шагает Tick() из тика и гасит StopFields из
// OnUnload — ручных Step()/Cancel() у автора нет.
struct Script {
  // What: запустить, если не идёт (идущую не трогает).
  // Low-level: Adopt при простое, без вербов.
  // Cost: O(1) + шаг корутины.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1) + шаг корутины.
  // Source: —
  // Since: —
  void EnsureRunning(Task<void> &&t) noexcept {
    if (task_.IsRunning())
      return;
    Adopt(std::move(t));
  }

  // What: перезапустить с новой корутиной (старая гаснет с Superseded).
  // Low-level: Cancel + Adopt, без вербов.
  // Cost: O(1) + шаг корутины.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1) + шаг корутины.
  // Source: —
  // Since: —
  void Restart(Task<void> &&t) noexcept {
    cancel_.RequestStop(CancelReason::Superseded);
    task_.Cancel();
    Adopt(std::move(t));
  }

  // What: остановить с причиной из R-14 (Defer в корутине выполняется).
  // Low-level: RequestStop + destroy кадра (деструкторы локалов), без вербов.
  // Cost: O(1).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void Stop(CancelReason r = CancelReason::User) noexcept {
    cancel_.RequestStop(r);
    task_.Cancel();
  }

  // What: приостановить без потери состояния (видно в инспекторе).
  // Low-level: флаг, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Pause() noexcept { paused_ = true; }

  // What: снять приостановку.
  // Low-level: флаг, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Resume() noexcept { paused_ = false; }

  // What: приостановлена ли задача.
  // Low-level: чтение флага, без вербов.
  // Cost: ноль.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  bool IsPaused() const noexcept { return paused_; }

  // What: идёт ли корутина.
  // Low-level: Task::IsRunning, без вербов.
  // Cost: O(1).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  bool IsRunning() const noexcept { return task_.IsRunning(); }

  // What: причина последнего Stop (User, если Stop не вызывался).
  // Low-level: чтение причины источника, без вербов.
  // Cost: O(1).
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  CancelReason Reason() const noexcept { return cancel_.Reason(); }

  // What: токен отмены задачи для CancelPoint.
  // Low-level: два указателя, без вербов.
  // Cost: ноль.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  CancelToken Token() const noexcept { return cancel_.Token(); }

  // What: шаг хоста: двигает корутину, если не на паузе; конец — освободить.
  // Low-level: Task::Step/Cancel, без вербов.
  // Cost: O(1) + шаг корутины.
  // Thread: игровой тик.
  // Unit: —
  // Thread level: Game
  // Phase: игровой тик.
  // Price: O(1) + шаг корутины.
  // Source: —
  // Since: —
  void Tick() noexcept {
    if (paused_ || !task_.IsRunning())
      return;
    if (!task_.Step())
      task_.Cancel();
  }

private:
  Task<void> task_{};
  CancelSource cancel_{};
  bool paused_ = false;

  // What: принять кадр: сбросить отмену, привязать токен с причиной,
  // шагнуть один раз. Подвешенная задача несёт причину источника в кадре
  // (TaskCancelReason) и в токене (CancelPoint) — R-14.
  // Low-level: Reset + SetStopToken/SetStopReason + Step, без вербов.
  // Cost: O(1) + шаг корутины.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1) + шаг корутины.
  // Source: —
  // Since: —
  void Adopt(Task<void> &&t) noexcept {
    cancel_.Reset();
    task_ = std::move(t);
    task_.SetStopToken(cancel_.AsStopToken());
    task_.SetStopReason(cancel_.ReasonPtr());
    task_.Step();
  }
};

// До N экземпляров задачи с ключом-юнитом (A-01 Scripts): гаснет, когда юнит
// исчез (Sweep), всё — StopAll(reason). Без ручных Step()/Cancel().
template <size_t N = 8> struct UnitScripts {
  // Слот экземпляра: ключ-юнит плюс его задача.
  struct Slot {
    Handle key{};
    Script task{};
  };
  Slot slots_[N]{};

  // What: найти задачу юнита (null — нет).
  // Low-level: линейный поиск по ≤N ключам, без вербов.
  // Cost: O(N), без аллокаций.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(N), без аллокаций.
  // Source: —
  // Since: —
  Script *Find(Handle key) noexcept {
    for (size_t i = 0; i < N; ++i) {
      if (slots_[i].key == key)
        return &slots_[i].task;
    }
    return nullptr;
  }

  // What: запустить задачу юнита (идущую не трогает); переполнение — отказ.
  // Low-level: Find или свободный слот + EnsureRunning, без вербов.
  // Cost: O(N) + шаг корутины.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(N) + шаг корутины.
  // Source: —
  // Since: —
  bool EnsureRunning(Handle key, Task<void> &&t) noexcept {
    if (!key.IsValid())
      return false;
    if (Script *s = Find(key)) {
      s->EnsureRunning(std::move(t));
      return true;
    }
    for (size_t i = 0; i < N; ++i) {
      if (!slots_[i].key.IsValid()) {
        slots_[i].key = key;
        slots_[i].task.EnsureRunning(std::move(t));
        return true;
      }
    }
    FN_ASSERT(false, "dota::UnitScripts: instance table full");
    return false;
  }

  // What: остановить задачу юнита с причиной.
  // Low-level: Script::Stop, без вербов.
  // Cost: O(N).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(N).
  // Source: —
  // Since: —
  void StopUnit(Handle key,
                CancelReason r = CancelReason::User) noexcept {
    if (Script *s = Find(key))
      s->Stop(r);
  }

  // What: остановить все экземпляры с причиной (выгрузка, конец матча).
  // Low-level: Script::Stop по всем занятым слотам, без вербов.
  // Cost: O(N).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(N).
  // Source: —
  // Since: —
  void StopAll(CancelReason r) noexcept {
    for (size_t i = 0; i < N; ++i) {
      if (slots_[i].key.IsValid())
        slots_[i].task.Stop(r);
    }
  }

  // What: то же для StopFields (единое имя поля-останова).
  // Low-level: StopAll, без вербов.
  // Cost: O(N).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(N).
  // Source: —
  // Since: —
  void Stop(CancelReason r) noexcept { StopAll(r); }

  // What: погасить экземпляры исчезнувших сущностей (EntityGone).
  // Low-level: верб Entity_IsAlive по занятым слотам, без аллокаций.
  // Cost: один верб за занятый слот.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: один верб за занятый слот.
  // Source: —
  // Since: —
  void Sweep() noexcept {
    for (size_t i = 0; i < N; ++i) {
      if (!slots_[i].key.IsValid())
        continue;
      const bool alive =
          (detail::g_Api && detail::g_Api->Entity_IsAlive)
              ? detail::g_Api->Entity_IsAlive(slots_[i].key)
              : false;
      if (!alive) {
        slots_[i].task.Stop(CancelReason::EntityGone);
        slots_[i].key = Handle{};
      }
    }
  }

  // What: шаг хоста: двигает все идущие экземпляры.
  // Low-level: Script::Tick по занятым слотам, без вербов.
  // Cost: O(N) + шаги корутин.
  // Thread: игровой тик.
  // Unit: —
  // Thread level: Game
  // Phase: игровой тик.
  // Price: O(N) + шаги корутин.
  // Source: —
  // Since: —
  void Tick() noexcept {
    for (size_t i = 0; i < N; ++i) {
      if (slots_[i].key.IsValid()) {
        slots_[i].task.Tick();
        if (!slots_[i].task.IsRunning())
          slots_[i].key = Handle{};
      }
    }
  }

  // What: число занятых слотов.
  // Low-level: подсчёт валидных ключей, без вербов.
  // Cost: O(N).
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(N).
  // Source: —
  // Since: —
  size_t ActiveCount() const noexcept {
    size_t n = 0;
    for (size_t i = 0; i < N; ++i) {
      if (slots_[i].key.IsValid())
        ++n;
    }
    return n;
  }
};

// Периодический таймер плагина (A-01 Every): метод вызывается каждые
// PeriodTicks тиков на шаге TickFields (первый выстрел — на PeriodTicks-м
// тике, не раньше); живёт на колесе тиков хоста через шаг, без ручных
// Step()/Cancel(). Method — void (P::*)().
template <auto Method, uint32_t PeriodTicks> struct Every {
  static_assert(PeriodTicks > 0,
                "dota::Every: PeriodTicks обязан быть > 0");
  uint32_t left_ = PeriodTicks;
  bool paused_ = false;
  CancelReason stop_reason_ = CancelReason::User;

  // What: шаг хоста: отсчёт тиков, вызов метода по сроку.
  // Low-level: вызов (self->*Method)(), без вербов.
  // Cost: O(1) в простое.
  // Thread: игровой тик.
  // Unit: —
  // Thread level: Game
  // Phase: игровой тик.
  // Price: O(1) в простое.
  // Source: —
  // Since: —
  template <typename P> void Tick(P *self) {
    if (paused_ || self == nullptr)
      return;
    if (--left_ != 0)
      return;
    (self->*Method)();
    left_ = PeriodTicks;
  }

  // What: остановить с причиной (пауза + запись причины).
  // Low-level: флаг и поле, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Stop(CancelReason r) noexcept {
    stop_reason_ = r;
    paused_ = true;
  }

  // What: снять паузу/остановку.
  // Low-level: флаг, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Resume() noexcept { paused_ = false; }

  // What: на паузе ли таймер.
  // Low-level: чтение флага, без вербов.
  // Cost: ноль.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  bool IsPaused() const noexcept { return paused_; }

  // What: причина последнего Stop.
  // Low-level: чтение поля, без вербов.
  // Cost: ноль.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  CancelReason Reason() const noexcept { return stop_reason_; }
};

// Сторож условия (A-01 Watch): срабатывает на переходе ложь→истина, а не
// каждый тик, пока условие истинно. Cond — bool (P::*)() const, Act —
// void (P::*)().
template <auto Cond, auto Act> struct Watch {
  bool last_ = false;
  bool paused_ = false;
  CancelReason stop_reason_ = CancelReason::User;

  // What: шаг хоста: фронт условия, однократный вызов действия.
  // Low-level: (self->*Cond)() + (self->*Act)() на фронте, без вербов.
  // Cost: O(1) + условие; действие — только на фронте.
  // Thread: игровой тик.
  // Unit: —
  // Thread level: Game
  // Phase: игровой тик.
  // Price: O(1) + условие; действие — только на фронте.
  // Source: —
  // Since: —
  template <typename P> void Tick(P *self) {
    if (paused_ || self == nullptr)
      return;
    const bool cur = (self->*Cond)();
    if (cur && !last_)
      (self->*Act)();
    last_ = cur;
  }

  // What: остановить с причиной (пауза + запись причины): StopFields из
  // OnUnload гасит сторож, TickFields больше не зовёт действие.
  // Low-level: флаг и поле, без вербов.
  // Cost: ноль.
  // Thread: игровой (выгрузка).
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Stop(CancelReason r) noexcept {
    stop_reason_ = r;
    paused_ = true;
  }

  // What: приостановить сторож без потери фронта.
  // Low-level: флаг, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Pause() noexcept { paused_ = true; }

  // What: снять приостановку/остановку.
  // Low-level: флаг, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Resume() noexcept { paused_ = false; }

  // What: на паузе ли сторож.
  // Low-level: чтение флага, без вербов.
  // Cost: ноль.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  bool IsPaused() const noexcept { return paused_; }

  // What: причина последнего Stop.
  // Low-level: чтение поля, без вербов.
  // Cost: ноль.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  CancelReason Reason() const noexcept { return stop_reason_; }
};

// Владеющее поле подписки (A-01): id, выданный SubscribeTrackedHook или
// Hook_Subscribe, с отпиской в Stop (StopFields из OnUnload) и в деструкторе
// (страховка). После StopFields публикаций в объект уже не будет, даже если
// хост продолжает шагать поля. Голые uint64_t-id подписок полями не хранят —
// их не за что остановить.
struct HookSub {
  uint64_t id = 0;

  // What: взять владение подпиской (предыдущая, если была, отписывается).
  // Low-level: верб Hook_Unsubscribe + запись id, без аллокаций.
  // Cost: один верб.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: один верб.
  // Source: —
  // Since: —
  void Track(uint64_t sub) noexcept {
    if (id != 0 && id != sub) {
      if (detail::g_Api && detail::g_Api->Hook_Unsubscribe)
        detail::g_Api->Hook_Unsubscribe(id);
    }
    id = sub;
  }

  // What: отписать и забыть id (идемпотентно; без API просто забывает).
  // Low-level: верб Hook_Unsubscribe, без аллокаций.
  // Cost: один верб.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: один верб.
  // Source: —
  // Since: —
  void Reset() noexcept {
    if (id != 0) {
      if (detail::g_Api && detail::g_Api->Hook_Unsubscribe)
        detail::g_Api->Hook_Unsubscribe(id);
      id = 0;
    }
  }

  // What: остановить для StopFields (отписка; причине негде храниться —
  // подписке нечего гасить, только отписаться).
  // Low-level: Reset, без аллокаций.
  // Cost: один верб.
  // Thread: игровой (выгрузка).
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: один верб.
  // Source: —
  // Since: —
  void Stop(CancelReason) noexcept { Reset(); }

  // What: страховка хоста: неотписанная подписка гаснет здесь.
  // Low-level: Reset, без аллокаций.
  // Cost: один верб.
  // Thread: игровой.
  ~HookSub() noexcept { Reset(); }

  // What: текущий id подписки (0 — нет).
  // Low-level: чтение поля, без вербов.
  // Cost: ноль.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  uint64_t Id() const noexcept { return id; }
};

namespace detail_scopes {

// Понятия владеющих полей: TickFields/StopFields обслуживают только их,
// остальные члены (конфиг, счётчики) пропускаются молча.
template <typename F, typename P>
concept TickWithSelf = requires(F &f, P *p) { f.Tick(p); };
template <typename F>
concept TickNoArg = requires(F &f) { f.Tick(); };
template <typename F>
concept Stoppable = requires(F &f, CancelReason r) { f.Stop(r); };

// Шаг одного поля: имена полей не нужны, поэтому обход идёт через Tie, а не
// через ForEachField (имя требует constexpr-экземпляра плагина, которого нет
// у Script с атомиком: MSVC C2131).
template <typename P, typename F> void TickOne(P &plugin, F &field) {
  using Raw = std::remove_cvref_t<F>;
  if constexpr (TickWithSelf<Raw, P>)
    field.Tick(&plugin);
  else if constexpr (TickNoArg<Raw>)
    field.Tick();
}

template <typename F> void StopOne(F &field, CancelReason r) {
  if constexpr (Stoppable<std::remove_cvref_t<F>>)
    field.Stop(r);
}

} // namespace detail_scopes

// What: шаг хоста по владеющим полям: Tick()/Tick(&plugin) у каждого поля,
// у которого он есть (Script, UnitScripts, Every, Watch); остальное — пропуск
// (HookSub шага не имеет — только Stop в StopFields).
// Low-level: fn::reflect::Tie + std::apply (имена полей не вычисляются),
// без вербов.
// Cost: O(число полей) + шаги.
// Thread: игровой тик.
//
// Плагин обязан быть агрегатом без баз (условие fn::reflect), иначе
// [SAM192-E02] с подсказкой.
// Unit: —
// Thread level: Game
// Phase: игровой тик. Плагин обязан быть агрегатом без баз (условие fn::reflect), иначе [SAM192-E02] с подсказкой.
// Price: O(число полей) + шаги.
// Source: —
// Since: —
template <typename P> void TickFields(P &plugin) {
  static_assert(fn::Reflectable<P>,
                "[SAM192-E02] dota::TickFields: плагин обязан быть "
                "агрегатом без баз (методы можно, конструкторы/базы — нет: "
                "иначе fn::reflect не видит поля); либо вызывайте Tick() "
                "каждого поля вручную.");
  auto tied = fn::reflect::Tie(plugin);
  std::apply(
      [&plugin](auto &...fields) {
        ((void)detail_scopes::TickOne(plugin, fields), ...);
      },
      tied);
}

// What: останов хоста по владеющим полям: Stop(reason) у каждого поля,
// у которого он есть (Script, UnitScripts, Every, Watch, HookSub — отписка);
// вызывается из OnUnload.
// Low-level: fn::reflect::Tie + std::apply (имена полей не вычисляются),
// без вербов.
// Cost: O(число полей).
// Thread: игровой (выгрузка).
// Unit: —
// Thread level: Game
// Phase: —
// Price: O(число полей).
// Source: —
// Since: —
template <typename P>
void StopFields(P &plugin, CancelReason r = CancelReason::Unload) {
  static_assert(fn::Reflectable<P>,
                "[SAM192-E02] dota::StopFields: плагин обязан быть "
                "агрегатом без баз (методы можно, конструкторы/базы — нет: "
                "иначе fn::reflect не видит поля); либо вызывайте Stop() "
                "каждого поля вручную.");
  auto tied = fn::reflect::Tie(plugin);
  std::apply(
      [r](auto &...fields) {
        ((void)detail_scopes::StopOne(fields, r), ...);
      },
      tied);
}

// ---- A-21: состояние на юнит, на тик, на матч ----

namespace detail_scopes {

// Зонд, принимающий ТОЛЬКО Live/Now-содержащие типы (прямо, в Option, в
// массиве или во вложенном агрегате). Остальные позиции затыкаются AnyProbe.
// Рекурсия — как у detail_live_stale, но цель инвертирована: ищется само
// хранение Live, а не протухающие ручки.
template <class R, std::size_t D = 0> constexpr bool ContainsLive();

template <std::size_t D> struct LiveOnlyProbe {
  template <class U>
    requires(::dota::detail_scopes::ContainsLive<std::remove_cvref_t<U>,
                                                D + 1>())
  operator U &&() const noexcept;
};

template <std::size_t I, std::size_t Pos, std::size_t D>
using LiveProbeFor =
    std::conditional_t<I == Pos, LiveOnlyProbe<D>, detail_live::AnyProbe>;

template <class R, std::size_t D, std::size_t Pos, std::size_t... I>
constexpr bool LiveProbeWithAt(std::index_sequence<I...>) {
  return requires { R{LiveProbeFor<I, Pos, D>{}...}; };
}

template <class R, std::size_t D, std::size_t N, std::size_t... Ps>
constexpr bool LiveProbeExactN(std::index_sequence<Ps...>) {
  return (... ||
          LiveProbeWithAt<R, D, Ps>(std::make_index_sequence<N>{}));
}

template <class R, std::size_t D> constexpr bool LiveSweepAll() {
  constexpr std::size_t N = detail_live::AggregateArity<R>();
  return LiveProbeExactN<R, D, N>(std::make_index_sequence<N>{});
}

template <class R, std::size_t D> constexpr bool ContainsLive() {
  using Raw = std::remove_cvref_t<R>;
  if constexpr (IsLiveHandle<Raw>::value || IsNowTick<Raw>::value) {
    return true;
  } else if constexpr (OptionInner<Raw>::contains) {
    return ContainsLive<typename OptionInner<Raw>::type, D + 1>();
  } else if constexpr (D > detail_live::kMaxDepth) {
    return false;
  } else if constexpr (std::is_array_v<Raw>) {
    return ContainsLive<std::remove_extent_t<Raw>, D + 1>();
  } else if constexpr (detail_live::IsStdArray<Raw>::value) {
    return ContainsLive<typename detail_live::StdArrayElem<Raw>::type,
                        D + 1>();
  } else if constexpr (!std::is_class_v<Raw> || std::is_union_v<Raw> ||
                       !std::is_aggregate_v<Raw>) {
    return false;
  } else {
    return LiveSweepAll<Raw, D>();
  }
}

} // namespace detail_scopes

// Состояние на тик (A-21 PerTick): сбрасывается BeginTick в начале тика.
// Хранить dota::Live<T>/Now<T> в значении запрещено ([SAM192-E01]): вид
// протухает в конце тика, храните Live в Script/UnitScripts, а в PerTick —
// plain-данные.
template <typename T> struct PerTick {
  static_assert(!detail_scopes::ContainsLive<T>(),
                "[SAM192-E01] PerTick<T>: нельзя хранить dota::Live<T> или "
                "Now<T> в состоянии на тик — вид протухает в конце тика. "
                "Храните dota::Live<T> в Script/UnitScripts, а в PerTick — "
                "plain-данные.");
  T value{};

  // What: сброс в начале тика (вызывает хост).
  // Low-level: присваивание T{}, без вербов.
  // Cost: O(sizeof T).
  // Thread: игровой (начало тика).
  // Unit: —
  // Thread level: Game
  // Phase: игровой (начало тика).
  // Price: O(sizeof T).
  // Source: —
  // Since: —
  void BeginTick() noexcept { value = T{}; }

  // What: доступ к значению тика.
  // Low-level: ссылка на поле, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  T &Get() noexcept { return value; }

  // What: доступ к значению тика (константный).
  // Low-level: ссылка на поле, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  const T &Get() const noexcept { return value; }
};

// Состояние на матч (A-21 PerMatch): живёт до конца матча, сбрасывается
// BeginMatch. Тот же compile-time бан Live/Now ([SAM192-E01]).
template <typename T> struct PerMatch {
  static_assert(!detail_scopes::ContainsLive<T>(),
                "[SAM192-E01] PerMatch<T>: нельзя хранить dota::Live<T> или "
                "Now<T> в состоянии на матч — вид протухает в конце тика. "
                "Храните dota::Live<T> в Script/UnitScripts, а в PerMatch — "
                "plain-данные.");
  T value{};

  // What: сброс в начале матча (вызывает хост).
  // Low-level: присваивание T{}, без вербов.
  // Cost: O(sizeof T).
  // Thread: игровой (начало матча).
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(sizeof T).
  // Source: —
  // Since: —
  void BeginMatch() noexcept { value = T{}; }

  // What: доступ к значению матча.
  // Low-level: ссылка на поле, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  T &Get() noexcept { return value; }

  // What: доступ к значению матча (константный).
  // Low-level: ссылка на поле, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  const T &Get() const noexcept { return value; }
};

// Состояние на юнит (A-21 PerUnit): значение по ключу-сущности, чистится
// Sweep() когда юнит исчез. Значение — plain-данные ([SAM192-E01]).
template <typename T, size_t Cap = 32> struct PerUnit {
  static_assert(!detail_scopes::ContainsLive<T>(),
                "[SAM192-E01] PerUnit<T>: нельзя хранить dota::Live<T> или "
                "Now<T> в состоянии на юнит — храните ключом Handle, а "
                "значением plain-данные.");
  // Слот состояния: ключ-сущность плюс значение.
  struct Slot {
    Handle key{};
    T value{};
  };
  Slot slots_[Cap]{};

  // What: значение юнита (null — нет записи).
  // Low-level: линейный поиск по ≤Cap ключам, без вербов.
  // Cost: O(Cap), без аллокаций.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(Cap), без аллокаций.
  // Source: —
  // Since: —
  T *Find(Handle key) noexcept {
    for (size_t i = 0; i < Cap; ++i) {
      if (slots_[i].key == key)
        return &slots_[i].value;
    }
    return nullptr;
  }

  // What: значение юнита или запись по умолчанию (null при переполнении).
  // Low-level: Find или свободный слот, без вербов.
  // Cost: O(Cap), без аллокаций.
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(Cap), без аллокаций.
  // Source: —
  // Since: —
  T *Ensure(Handle key) {
    if (!key.IsValid())
      return nullptr;
    if (T *v = Find(key))
      return v;
    for (size_t i = 0; i < Cap; ++i) {
      if (!slots_[i].key.IsValid()) {
        slots_[i].key = key;
        slots_[i].value = T{};
        return &slots_[i].value;
      }
    }
    FN_ASSERT(false, "dota::PerUnit: slot table full");
    return nullptr;
  }

  // What: убрать запись юнита.
  // Low-level: инвалидация ключа, без вербов.
  // Cost: O(Cap).
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(Cap).
  // Source: —
  // Since: —
  void Remove(Handle key) noexcept {
    for (size_t i = 0; i < Cap; ++i) {
      if (slots_[i].key == key) {
        slots_[i].key = Handle{};
        slots_[i].value = T{};
      }
    }
  }

  // What: убрать записи исчезнувших сущностей.
  // Low-level: верб Entity_IsAlive по занятым слотам, без аллокаций.
  // Cost: один верб за занятый слот.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: один верб за занятый слот.
  // Source: —
  // Since: —
  void Sweep() noexcept {
    for (size_t i = 0; i < Cap; ++i) {
      if (!slots_[i].key.IsValid())
        continue;
      const bool alive =
          (detail::g_Api && detail::g_Api->Entity_IsAlive)
              ? detail::g_Api->Entity_IsAlive(slots_[i].key)
              : false;
      if (!alive) {
        slots_[i].key = Handle{};
        slots_[i].value = T{};
      }
    }
  }

  // What: убрать всё.
  // Low-level: инвалидация всех ключей, без вербов.
  // Cost: O(Cap).
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(Cap).
  // Source: —
  // Since: —
  void Clear() noexcept {
    for (size_t i = 0; i < Cap; ++i) {
      slots_[i].key = Handle{};
      slots_[i].value = T{};
    }
  }

  // What: число занятых слотов.
  // Low-level: подсчёт валидных ключей, без вербов.
  // Cost: O(Cap).
  // Thread: любой.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(Cap).
  // Source: —
  // Since: —
  size_t Size() const noexcept {
    size_t n = 0;
    for (size_t i = 0; i < Cap; ++i) {
      if (slots_[i].key.IsValid())
        ++n;
    }
    return n;
  }
};

} // namespace dota
