#pragma once

// dota/middleware.hpp — мидлвари В3-6 (plan_v3 M-10/M-11/M-14…M-17/M-20/M-21,
// задача SAM-210).
//
// Все мидлвари стоят на общей форме звена В3-4: декларация —
// `order_pipe::LinkDecl<Ctx>`, прогон — `order_pipe::RunPipeChecked`
// (с проверкой прав звена по выданным хостом caps), порядок —
// `ResolveOrder` один раз при загрузке. Каждый Ctx несёт own/user_order
// для проверки прав (M-12). Нового поведения вне этой формы нет.
//
// Правила из плана, зашитые в форму:
// - M-10/Q: звенья событий только синхронные по контракту: обычная функция
//   без захватов (цепочка живёт дольше кадра), один вызов Next за прогон,
//   точек ожидания нет. Сам тип `LinkDecl::fn` — обычный указатель без
//   noexcept и синхронность не форсит, её держат сами звенья (Filter/Map
//   ниже). Долгая работа уходит через `g.Defer<fn::Worker>` из вызывающего
//   кода, результат возвращается отдельным событием; звено сразу возвращает
//   решение.
// - M-11: перехватчики — только для типизированных глаголов X-таблицы
//   (`VerbCall<Args, Ret>` строится на их конкретных сигнатурах; сырых
//   указателей на функции и реестров произвольных адресов здесь нет —
//   M-22). Без `kCapIntercept` доступен только Observe, остальное fail-closed.
// - M-22: глобальные звенья без прав отклоняет `LinkAllowed` (M-12/M-13),
//   смена порядка в середине тика невозможна — у реестра нет такой операции,
//   порядок резолвится один раз при загрузке.
// - M-20: режим наблюдения — полный конвейер + журнал, отправки в игру нет
//   (см. `Ticket::NoteObserveOnly`).
//
// Всё header-only и чистое: ни одного верба хоста, ни одной аллокации,
// ноль макросов, только dota::/fn:: типы. Поэтому новых ABI-вербов нет и
// версия таблицы не бампится (тот же подход, что SAM-201/SAM-204).

#include "dota/order_pipeline.hpp"
#include "dota/services.hpp"
#include "dota/ticket.hpp"
#include "fn/manifest.hpp"
#include "fn/ring_buffer.hpp"

#include <cstddef>
#include <cstdint>
#include <string_view>
#include <type_traits>
#include <utility>

namespace dota::middle {

// ==================== M-10. Мидлвари событий ====================

// Контекст события в цепочке: полезная нагрузка + тик + флаг отказа.
// E — тривиально копируемый тип (события живут в кольцах вызывающего и
// переживают тик только копированием, без владения памятью).
template <typename E> struct EventCtx {
  static_assert(std::is_trivially_copyable_v<E>,
                "middle::EventCtx payload must be trivially copyable");

  E payload{};
  uint64_t tick = 0;
  bool dropped = false;
  const char *note = nullptr; // статическая причина отказа/склейки
  bool own = true; // свой для владельца цепочки (M-12, см. LinkAllowed)
  bool user_order = false; // события — не ордера игрока

  // What: снять событие с цепочки со статической причиной (фильтр/debounce).
  // Low-level: два флага, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Drop(const char *why) noexcept {
    dropped = true;
    note = why;
  }

  // What: живо ли событие (не снято фильтром, debounce или склейкой).
  // Low-level: чтение флага, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  bool Alive() const noexcept { return !dropped; }

  // What: отказ цепочки по правам (M-12/M-13): звено без прав останавливает
  // событие до вызова — та же форма, что OrderCtx::Fail (Denied, Stop).
  // Код отказа — для ордеров, здесь только причина в note через Drop.
  // Low-level: два флага, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Fail(const char *why, orders::OrderError e) noexcept {
    (void)e;
    Drop(why);
  }
};

// Звено событий на общей форме В3-4: тот же LinkDecl/Next/RunPipeChecked,
// что у ордеров (PipeAuth с выданными хостом caps, свои события — всегда,
// чужие — по kCapIntercept через LinkAllowed).
template <typename E>
using EventLink = order_pipe::LinkDecl<EventCtx<E>>;

// What: звено-фильтр M-10: предикат отклонил — событие снято (Stop),
// принял — дальше по цепочке. Пример: оставить только урон по героям.
// Low-level: вызов предиката + Next, без вербов хоста.
// Cost: O(1) + предикат, без аллокаций.
// Thread: игровой.
template <typename E, bool (*Pred)(const E &)>
order_pipe::LinkFlow FilterLink(EventCtx<E> &c,
                               order_pipe::Next<EventCtx<E>> n) noexcept {
  if (!Pred(c.payload)) {
    c.Drop("filtered");
    return order_pipe::LinkFlow::Stop;
  }
  return n.Invoke(c);
}

// What: звено-преобразование M-10: правит нагрузку на месте (пересчёт поля,
// обогащение), цепочка продолжается. Подписчики не меняются.
// Low-level: вызов мутатора + Next, без вербов хоста.
// Cost: O(1) + мутатор, без аллокаций.
// Thread: игровой.
template <typename E, void (*Mut)(E &)>
order_pipe::LinkFlow MapLink(EventCtx<E> &c,
                            order_pipe::Next<EventCtx<E>> n) noexcept {
  Mut(c.payload);
  return n.Invoke(c);
}

// Окно debounce M-10: один ключ внутри окна — повтор, иначе запоминается.
// Та же форма, что DedupeWindow ордеров (M-06): линейный скан кольца,
// вызывающий держит окно (никакого состояния в звене — звенья без захватов).
template <size_t Cap = 32> struct DebounceWindow {
  struct Entry {
    uint64_t key = 0;
    uint64_t tick = 0;
  };
  Entry entries_[Cap]{};
  uint32_t head_ = 0;
  uint32_t n_ = 0;

  // What: проверить ключ и запомнить (true — уже был в окне, дропнуть).
  // Low-level: линейный скан кольца, без вербов хоста.
  // Cost: O(Cap), без аллокаций.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(Cap), без аллокаций.
  // Source: —
  // Since: —
  bool SeenOrAdd(uint64_t key, uint64_t tick,
                 uint64_t window_ticks) noexcept {
    for (uint32_t i = 0; i < n_; ++i) {
      const Entry &e = entries_[i];
      if (e.key == key && tick >= e.tick && tick - e.tick <= window_ticks)
        return true;
    }
    entries_[head_] = Entry{key, tick};
    head_ = (head_ + 1) % Cap;
    if (n_ < Cap)
      ++n_;
    return false;
  }

  // What: сбросить окно (граница матча/записи).
  // Low-level: счётчик, без вербов хоста.
  // Cost: O(1).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void Clear() noexcept {
    n_ = 0;
    head_ = 0;
  }

  // What: число запомненных ключей.
  // Low-level: поле, без вербов хоста.
  // Cost: O(1).
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  uint32_t Size() const noexcept { return n_; }
};

// What: звено-debounce M-10 на общей форме B3-4: ключ события уже был в окне —
// снять (Stop), иначе запомнить и дальше по цепочке. Окно держит вызывающий
// (звенья без захватов): Win — указатель на окно вызывающего с внешним
// связыванием (глобальный объект), WindowTicks — ширина окна в тиках.
// Low-level: KeyOf + SeenOrAdd + Next, без вербов хоста.
// Cost: O(окно) + KeyOf, без аллокаций.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(окно) + KeyOf, без аллокаций.
// Source: —
// Since: —
template <typename E, uint64_t (*KeyOf)(const E &), auto *Win,
          uint64_t WindowTicks>
order_pipe::LinkFlow DebounceLink(EventCtx<E> &c,
                                  order_pipe::Next<EventCtx<E>> n) noexcept {
  if (Win->SeenOrAdd(KeyOf(c.payload), c.tick, WindowTicks)) {
    c.Drop("debounced");
    return order_pipe::LinkFlow::Stop;
  }
  return n.Invoke(c);
}

// What: склейка M-10: свернуть все живые события тика первого живого в
// первое через merge(acc, next), остальные пометить "coalesced", массив
// уплотнить на месте, вернуть число живых. Пример: десять ev::Damage одного
// тика в одно событие с суммой урона (M-10: подписчики не меняются).
// Это пакетная стадия, а не звено: работает над срезом тика целиком между
// прогонами цепочки, поэтому звеньевой обёртки на форме B3-4 у неё нет
// (звено видит один контекст, а не массив). Поединичный debounce —
// DebounceLink выше.
// Low-level: два прохода, без вербов хоста.
// Cost: O(n) + merge на каждое склеенное, без аллокаций.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(n) + merge на каждое склеенное, без аллокаций.
// Source: —
// Since: —
template <typename E, typename Merge>
uint32_t CoalesceEvents(EventCtx<E> *evts, uint32_t n, Merge &&merge) noexcept(
    noexcept(std::declval<Merge &>()(std::declval<E &>(),
                                     std::declval<const E &>()))) {
  if (evts == nullptr)
    return 0;
  uint32_t first = n;
  for (uint32_t i = 0; i < n; ++i) {
    if (evts[i].Alive()) {
      first = i;
      break;
    }
  }
  if (first == n)
    return 0;
  const uint64_t tick = evts[first].tick;
  for (uint32_t i = first + 1; i < n; ++i) {
    if (evts[i].Alive() && evts[i].tick == tick) {
      merge(evts[first].payload, evts[i].payload);
      evts[i].Drop("coalesced");
    }
  }
  uint32_t w = 0;
  for (uint32_t i = 0; i < n; ++i) {
    if (evts[i].Alive()) {
      if (w != i)
        evts[w] = evts[i];
      ++w;
    }
  }
  return w;
}

// ==================== M-11. Перехватчики глаголов ====================

// Исход перехвата (имена из задачи: Ignore/Changed/Replace/Block).
// Observe отдельным значением не является: наблюдение — это Ignore, при
// котором pre/post только читают аргументы и результат.
enum class InterceptVerdict : uint8_t {
  Ignore = 0, // пропустить как есть (включая чистое наблюдение)
  Changed = 1, // аргументы поправлены pre, вызывать с ними
  Replace = 2, // оригинал не вызывать, вернуть replacement
  Block = 3, // вызов снять, вернуть заблокированное значение
};

// What: человекочитаемый текст исхода перехвата (статическая строка).
// Low-level: чистый switch, без вербов хоста.
// Cost: ноль, без блокировок.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — ноль, без блокировок.
// Source: —
// Since: —
constexpr const char *Describe(InterceptVerdict v) noexcept {
  switch (v) {
  case InterceptVerdict::Ignore:
    return "ignore";
  case InterceptVerdict::Changed:
    return "changed";
  case InterceptVerdict::Replace:
    return "replace";
  case InterceptVerdict::Block:
    return "block";
  }
  return "unknown intercept verdict";
}

// Исход проверки прав перехватчика: без kCapIntercept — отказ с кодом
// (QA-приёмка), чужие вызовы перехватывать нельзя, только Observe.
enum class InterceptError : uint8_t {
  Ok = 0,
  NeedCapIntercept = 1,
};

// What: человекочитаемый текст исхода проверки прав (статическая строка).
// Low-level: чистый switch, без вербов хоста.
// Cost: ноль, без блокировок.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — ноль, без блокировок.
// Source: —
// Since: —
constexpr const char *Describe(InterceptError e) noexcept {
  switch (e) {
  case InterceptError::Ok:
    return "ok";
  case InterceptError::NeedCapIntercept:
    return "verb intercept needs kCapIntercept";
  }
  return "unknown intercept error";
}

// Права перехватчика: caps, выданные хостом владельцу (плагин не может
// повысить себе права — caps даёт хост, как PipeAuth у звеньев ордеров).
struct InterceptAuth {
  uint64_t caps = 0;
};

// What: проверка прав перехватчика M-11: есть kCapIntercept — Ok, иначе
// NeedCapIntercept (типизированный отказ для QA и журнала).
// Low-level: проверка бита, без вербов хоста.
// Cost: ноль.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль.
// Source: —
// Since: —
inline InterceptError
CheckInterceptAuth(const InterceptAuth &a) noexcept {
  return (a.caps & fn::caps::kCapIntercept) != 0u
             ? InterceptError::Ok
             : InterceptError::NeedCapIntercept;
}

// Вызов типизированного глагола X-таблицы под перехватом: Args/Ret — его
// конкретные типы (контракт "только типизированные глаголы" — этим: сырые
// адреса и нетипизированные сигнатуры сюда не встают). Pre пишет verdict
// (+ правит *args / ставит replacement), post только наблюдает.
template <typename Args, typename Ret> struct VerbCall {
  Args *args = nullptr; // borrow: правится на месте при Changed
  const Ret *replacement = nullptr; // borrow: значение для Replace
  InterceptVerdict verdict = InterceptVerdict::Ignore;
  const char *note = nullptr; // статическая причина Replace/Block
};

// What: применить исход pre-перехвата M-11: Ignore/Changed — вызвать оригинал
// (Changed — с уже пропатченными pre аргументами); Replace — вернуть
// replacement без вызова (нет replacement — вернуть blocked); Block —
// вернуть blocked без вызова. Без прав (auth != Ok) — всегда оригинал:
// fail-closed, доступен только Observe.
// Low-level: switch + вызов оригинала, без вербов хоста сверх оригинала.
// Cost: ноль сверх оригинала.
// Thread: поток глагола (как у оригинала).
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль сверх оригинала.
// Source: —
// Since: —
template <typename Args, typename Ret, typename Orig>
Ret DispatchVerb(VerbCall<Args, Ret> &c, InterceptError auth, Orig &&orig,
                 const Ret &blocked) noexcept(noexcept(orig(*c.args))) {
  if (c.args == nullptr)
    return blocked;
  if (auth != InterceptError::Ok)
    return orig(*c.args);
  switch (c.verdict) {
  case InterceptVerdict::Ignore:
  case InterceptVerdict::Changed:
    return orig(*c.args);
  case InterceptVerdict::Replace:
    return c.replacement != nullptr ? *c.replacement : blocked;
  case InterceptVerdict::Block:
    return blocked;
  }
  return blocked;
}

// What: связка pre/post по образцу DHooks M-11: pre решает (ставит verdict,
// правит аргументы), DispatchVerb исполняет решение, post наблюдает пару
// (вызов, результат). Все три вызываемых — noexcept (в SDK нет исключений).
// Fail-closed без прав: pre может только наблюдать — мутация *c.args,
// сделанная pre при denied, откатывается из снимка, verdict сбрасывается в
// Ignore, и DispatchVerb вызывает оригинал с нетронутыми аргументами.
// Low-level: снимок Args + три вызова подряд, без вербов хоста сверх orig.
// Cost: ноль сверх pre/orig/post + одна копия Args на denied-пути.
// Thread: поток глагола (как у оригинала).
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль сверх pre/orig/post + одна копия Args на denied-пути.
// Source: —
// Since: —
template <typename Args, typename Ret, typename Pre, typename Orig,
          typename Post>
Ret RunIntercepted(VerbCall<Args, Ret> &c, InterceptError auth,
                   const Ret &blocked, Pre &&pre, Orig &&orig,
                   Post &&post) noexcept(noexcept(pre(c)) &&
                                         noexcept(orig(*c.args)) &&
                                         noexcept(post(c, blocked))) {
  static_assert(std::is_copy_constructible_v<Args> &&
                    std::is_copy_assignable_v<Args>,
                "middle::RunIntercepted needs copyable Args for the "
                "fail-closed denied-pre snapshot");
  if (auth != InterceptError::Ok && c.args != nullptr) {
    const Args saved = *c.args;
    pre(c);
    *c.args = saved; // denied pre наблюдает, править не может
    c.verdict = InterceptVerdict::Ignore;
  } else {
    pre(c);
  }
  const Ret r = DispatchVerb(c, auth, std::forward<Orig>(orig), blocked);
  post(c, r);
  return r;
}

// ==================== M-14. Мидлварь сервисов ====================

// Контекст вызова сервиса на общей форме звена: политика + учёт SAM-208
// (RetryBackoff/CircuitBreaker/GuardedCall), вызывающий держит метрики и
// breaker (состояние видно инспектору через IsOpen/IsProbing).
struct SvcCtx {
  bool (*attempt)() = nullptr; // синхронная попытка (верб сервиса внутри)
  void (*sleep)(float) = nullptr; // задержка backoff: на игровом потоке —
                                  // неблокирующая отложка, иначе срыв кадра
  svc::SvcMetrics *metrics = nullptr; // borrow: учёт вызывает GuardedCall
  svc::CircuitBreaker *breaker = nullptr; // borrow: состояние инспектору
  float now = 0.0f; // игровое время (то же, что у breaker)
  svc::RetryBackoff policy{}; // max_attempts/base/factor/timeout
  bool ok = false; // итог: true — попытка успешна
  const char *note = nullptr; // статическая причина отказа (права/разрыв)
  bool own = true; // свой для владельца цепочки (M-12, см. LinkAllowed)
  bool user_order = false; // вызов сервиса — не ордер игрока

  // What: отказ цепочки по правам (M-12/M-13): звено без прав останавливает
  // вызов до попытки — та же форма, что OrderCtx::Fail (Denied, Stop).
  // Код отказа — для ордеров, здесь только причина в note и итог ok=false.
  // Low-level: флаг + указатель, без вербов хоста.
  // Cost: ноль.
  // Thread: вызывающий поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Fail(const char *why, orders::OrderError e) noexcept {
    (void)e;
    ok = false;
    note = why;
  }
};

// What: звено M-14: отказ разомкнутого breaker без вызова, иначе попытки с
// backoff в бюджете timeout (вся учётность внутри GuardedCall).
// Исходы разделены намеренно: несобранный контекст (нет attempt, sleep,
// метрик или breaker) — Stop fail-closed, низ не идёт (окно повтора не
// гадает, чинить вызывающему); отказ вызова (breaker открыт или попытки
// исчерпаны) — Continue с ok=false, низ идёт (даунстрим-фолбэки видят отказ).
// Причина отказа всегда в note: "no service context", "breaker open" или
// "service failed".
// Low-level: GuardedCall поверх проб вызывающего, без своих вербов.
// Cost: ноль попыток при разомкнутом breaker, иначе <= max_attempts.
// Thread: вызывающий поток (попытки синхронны).
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль попыток при разомкнутом breaker, иначе <= max_attempts.
// Source: —
// Since: —
inline order_pipe::LinkFlow SvcGuardLink(SvcCtx &c,
                                        order_pipe::Next<SvcCtx> n) noexcept {
  if (c.attempt == nullptr || c.sleep == nullptr || c.metrics == nullptr ||
      c.breaker == nullptr) {
    c.ok = false;
    c.note = "no service context";
    return order_pipe::LinkFlow::Stop;
  }
  c.ok = svc::GuardedCall(
      *c.metrics, *c.breaker, c.now,
      [&]() noexcept -> bool { return c.attempt(); }, c.policy,
      [&](float d) noexcept { c.sleep(d); });
  if (!c.ok)
    c.note = c.breaker->IsOpen() ? "breaker open" : "service failed";
  return n.Invoke(c);
}

// ==================== M-16. Мидлварь конфига ====================

// Контекст чтения конфига на общей форме звена: миграция версии, проверка
// диапазона, аудит. Числа — int32 (шкалы Slider живут во float виджетов,
// сюда приходит квантованное значение; единицы Distance/Duration проверяет
// вызывающий до звена тем же clamp по .units/.seconds).
struct CfgAudit;
struct CfgCtx {
  int32_t version = 0; // версия записи
  int32_t current = 0; // текущая версия схемы
  int32_t value = 0;
  int32_t lo = 0;
  int32_t hi = 0;
  uint64_t tick = 0; // тик чтения (для аудита)
  CfgAudit *audit = nullptr; // borrow, опционально: заполняется при действии
  bool migrated = false;
  bool clamped = false;
  const char *note = nullptr; // статическая причина действия
  bool own = true; // свой для владельца цепочки (M-12, см. LinkAllowed)
  bool user_order = false; // чтение конфига — не ордер игрока

  // What: отказ цепочки по правам (M-12/M-13): звено без прав останавливает
  // чтение до вызова — та же форма, что OrderCtx::Fail (Denied, Stop).
  // Код отказа — для ордеров, здесь только причина в note.
  // Low-level: указатель, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Fail(const char *why, orders::OrderError e) noexcept {
    (void)e;
    note = why;
  }
};

// Одна запись аудита конфига: что и когда мигрировало/клампнулось.
struct CfgAudit {
  uint64_t tick = 0;
  int32_t from_version = 0;
  int32_t to_version = 0;
  bool clamped = false;
};

// What: звено M-16: версия старее текущей — пометить миграцией (данные
// переносит вызывающий по RenamedFrom-таблице, звено лишь фиксирует факт и
// двигает версию); значение вне [lo, hi] — клампнуть. Действие пишется в
// audit вызывающего (кольцо — у вызывающего, звено состояния не держит).
// Low-level: сравнения + запись, без вербов хоста.
// Cost: O(1), без аллокаций.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
inline order_pipe::LinkFlow CfgLink(CfgCtx &c,
                                   order_pipe::Next<CfgCtx> n) noexcept {
  const int32_t from = c.version;
  if (c.version < c.current) {
    c.migrated = true;
    c.version = c.current;
    c.note = "migrated";
  }
  if (c.value < c.lo) {
    c.value = c.lo;
    c.clamped = true;
    c.note = "clamped";
  } else if (c.value > c.hi) {
    c.value = c.hi;
    c.clamped = true;
    c.note = "clamped";
  }
  if (c.audit != nullptr && (c.migrated || c.clamped))
    *c.audit = CfgAudit{c.tick, from, c.version, c.clamped};
  return n.Invoke(c);
}

// ==================== M-17. Мидлварь ввода ====================

// Контекст нажатия на общей форме звена: клавиша/кнопка + потребитель.
// Конфликт двух плагинов на одной клавише виден здесь (consumed + owner),
// решается настройкой, а не порядком загрузки: второе звено обязано
// проверить consumed до действия.
struct InputCtx {
  uint32_t vk = 0; // код клавиши/кнопки (как у Input_IsKeyDown)
  bool consumed = false;
  uint32_t owner = 0; // стабильный ID потребившего плагина
  const char *note = nullptr; // статическая причина потребления
  bool own = true; // свой для владельца цепочки (M-12, см. LinkAllowed)
  bool user_order = false; // нажатие — не ордер игрока (ордером станет позже)
  // What: пометить нажатие потреблённым (дальше — только чтение).
  // Low-level: флаги, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Consume(uint32_t by, const char *why) noexcept {
    consumed = true;
    owner = by;
    note = why;
  }

  // What: отказ цепочки по правам (M-12/M-13): звено без прав останавливает
  // нажатие до вызова — та же форма, что OrderCtx::Fail (Denied, Stop).
  // Код отказа — для ордеров, здесь только причина в note.
  // Low-level: указатель, без вербов хоста.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Fail(const char *why, orders::OrderError e) noexcept {
    (void)e;
    note = why;
  }
};

// What: звено M-17: своё нажатие свободно — потребить (первый в цепочке
// побеждает, порядок — ResolveOrder при загрузке); чужое/занятое —
// пропустить нетронутым (конфликт виден в consumed/owner для настройки).
// Low-level: сравнение кода + флаг, без вербов хоста.
// Cost: O(1), без аллокаций.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
template <uint32_t Vk, uint32_t Owner>
order_pipe::LinkFlow InputConsumeLink(InputCtx &c,
                                     order_pipe::Next<InputCtx> n) noexcept {
  if (c.vk == Vk && !c.consumed)
    c.Consume(Owner, "hotkey consumed");
  return n.Invoke(c);
}

// ==================== M-15. Мидлварь отрисовки и UI ====================

// Контекст кадра на общей форме звена: слой, прозрачность, режим стримера.
// Плагин рисует как обычно, конвейер решает, что попадёт на экран.
struct DrawCtx {
  uint8_t layer = 0;
  float opacity = 1.0f; // общая прозрачность звена (DPI/клип — у вызывающего)
  bool streamer_mode = false;
  bool visible = true;
  const char *note = nullptr; // статическая причина скрытия
  bool own = true; // свой для владельца цепочки (M-12, см. LinkAllowed)
  bool user_order = false; // кадр — не ордер игрока

  // What: отказ цепочки по правам (M-12/M-13): звено без прав снимает кадр
  // до вызова — та же форма, что OrderCtx::Fail (Denied, Stop).
  // Код отказа — для ордеров, здесь скрытие + причина в note.
  // Low-level: флаг + указатель, без вербов хоста.
  // Cost: ноль.
  // Thread: отрисовка.
  // Unit: —
  // Thread level: Draw
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void Fail(const char *why, orders::OrderError e) noexcept {
    (void)e;
    visible = false;
    note = why;
  }
};

// What: звено M-15: скрытый слой в режиме стримера или нулевая прозрачность —
// снять (Stop), иначе дальше. Плагин рисует как обычно, решение — здесь.
// Low-level: два сравнения, без вербов хоста.
// Cost: O(1), без аллокаций.
// Thread: отрисовка.
// Unit: —
// Thread level: Draw
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
template <uint8_t HiddenLayer>
order_pipe::LinkFlow DrawPolicyLink(DrawCtx &c,
                                   order_pipe::Next<DrawCtx> n) noexcept {
  if (c.streamer_mode && c.layer == HiddenLayer) {
    c.visible = false;
    c.note = "hidden: streamer mode";
    return order_pipe::LinkFlow::Stop;
  }
  if (!(c.opacity > 0.0f)) {
    c.visible = false;
    c.note = "hidden: transparent";
    return order_pipe::LinkFlow::Stop;
  }
  return n.Invoke(c);
}

// ==================== M-20. Режим наблюдения ====================

// Одна запись журнала наблюдения: ордер прошёл весь конвейер, получил Ticket,
// в игру не ушёл. Spec целиком не копируем (позиция/цель уже в тикете и
// журнале конфликтов) — только ключ маршрутизации для сверки с MockWorld.
struct ObserveEntry {
  uint64_t tick = 0;
  Enum::UnitOrder kind = Enum::UnitOrder::None;
  uint64_t issuer_raw = 0;
  const char *note = nullptr; // всегда "observed: not sent"
};

// Журнал наблюдения M-20: кольцо записей, вызывающий держит (никакого
// состояния в конвейере). Данные — те же, что для инспектора M-21.
template <size_t Cap = 64> struct ObserveJournal {
  fn::RingBuffer<ObserveEntry, Cap> entries_{};

  // What: записать прошедший конвейер ордер (M-20: в журнал, не в игру).
  // Low-level: копия ключа + Push в кольцо, без вербов хоста.
  // Cost: O(1), без аллокаций.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1), без аллокаций.
  // Source: —
  // Since: —
  void PushObserved(const order_pipe::OrderCtx &c) noexcept {
    entries_.Push(ObserveEntry{c.tick, c.spec.kind, c.spec.issuer.Id().raw,
                               "observed: not sent"});
  }

  // What: число записей в журнале.
  // Low-level: счётчик кольца, без вербов хоста.
  // Cost: O(1).
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  size_t Size() const noexcept { return entries_.Size(); }

  // What: запись по индексу (0 — старейшая).
  // Low-level: индекс кольца, без вербов хоста.
  // Cost: O(1).
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  const ObserveEntry &At(size_t i) const { return entries_[i]; }
};

// What: прогон M-20: полный RunOrderPipeline (все стадии, звенья, права,
// свежесть, дедуп), затем — только при успехе — запись в журнал и подавление
// отправки через Ticket::NoteObserveOnly (EnsureSent такого тикета —
// Failed(Vetoed), в движок ничего не уходит). Успех — это и Continue, и
// Replace: подмена тоже коммитится (NotePipePassed, жизнь Committed), поэтому
// она тоже журналируется и подавляется, а не утекает в игру через
// EnsureSent/деструктор. Отказ конвейера возвращается как есть
// (типизированный error + зеркало в Ticket) и не журналируется: в журнале
// только то, что ушло бы в игру. Без тикета отправлять нечего — просто журнал
// и Continue; жизнь контекста не трогаем (она уже Committed, как и в
// тикет-пути — исход для вызывающего един: Continue при Committed).
// Low-level: RunOrderPipeline + Push + флаг тикета, без вербов хоста.
// Cost: O(конвейер) + O(1), без аллокаций.
// Thread: игровой поток, фаза Commit.
// Unit: —
// Thread level: Game
// Phase: игровой поток, фаза Commit.
// Price: Cheap — O(конвейер) + O(1), без аллокаций.
// Source: —
// Since: —
template <size_t JournalCap, size_t DedupCap>
order_pipe::LinkFlow
RunObserved(order_pipe::OrderCtx &ctx,
            order_pipe::PipeRunner<order_pipe::OrderCtx> &links,
            const order_pipe::PipeAuth &auth,
            const order_pipe::NormProbes &probes,
            order_pipe::DedupeWindow<DedupCap> *dedupe,
            uint64_t dedupe_window_ticks,
            ObserveJournal<JournalCap> &journal) noexcept {
  const order_pipe::LinkFlow f = order_pipe::RunOrderPipeline(
      ctx, links, auth, probes, dedupe, dedupe_window_ticks);
  if (f != order_pipe::LinkFlow::Continue &&
      f != order_pipe::LinkFlow::Replace)
    return f;
  journal.PushObserved(ctx);
  if (ctx.ticket != nullptr)
    ctx.ticket->NoteObserveOnly();
  return order_pipe::LinkFlow::Continue;
}

// ==================== M-21. Реестр цепочек ====================

// Срез звена для реестра: порядок, стадия, приоритет, владелец, время и
// исходы. Имя — string_view в статическую декларацию (живёт дольше реестра).
struct ChainLinkStat {
  std::string_view name{};
  order_pipe::PipeStage stage = order_pipe::PipeStage::Validate;
  int16_t prio = 0;
  uint32_t plugin = 0;
  uint64_t total_ns = 0; // суммарное время звена (меряет вызывающий)
  uint32_t calls = 0;
  uint32_t stops = 0;
  uint32_t replaces = 0;
};

// Одна запись журнала причин: какое звено, чем кончилось и почему.
struct ChainReason {
  uint64_t tick = 0;
  std::string_view link{};
  order_pipe::LinkFlow flow = order_pipe::LinkFlow::Continue;
  const char *why = nullptr; // статическая причина (ctx.note)
};

// Реестр цепочки M-21: строится один раз при загрузке из резолвленного
// порядка (порядок виден до первого тика), дальше только учёт: время звеньев,
// счётчики Stop/Replace за последние TickWin тиков, журнал причин. Операции
// смены порядка нет (M-22: порядок не меняется в середине тика) —
// перестроение только через повторный Register при перезагрузке.
template <size_t MaxLinks = 32, size_t TickWin = 16, size_t JournalCap = 64>
struct ChainRegistry {
  struct TickCount {
    uint64_t tick = ~0ULL; // ~0 = слот пуст
    uint32_t stops = 0;
    uint32_t replaces = 0;
  };

  ChainLinkStat links_[MaxLinks]{};
  uint32_t n_ = 0;
  TickCount ticks_[TickWin]{};
  fn::RingBuffer<ChainReason, JournalCap> reasons_{};

  // What: построить реестр из резолвленного порядка M-18 (порядок вызова —
  // порядок цепочки). Вызывать один раз при загрузке; повторный вызов
  // перестраивает (для перезагрузки): счётчики, окна и журнал причин
  // сбрасываются. Больше MaxLinks или nullptr внутри — false fail-closed
  // (не тихий срез), причём проверка идёт до записи: отказ не трогает
  // построенный реестр.
  // Low-level: копия среза, без вербов хоста.
  // Cost: O(n), без аллокаций.
  // Thread: загрузка плагина.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(n), без аллокаций.
  // Source: —
  // Since: —
  bool Register(const order_pipe::LinkDecl<order_pipe::OrderCtx> *const *chain,
                uint32_t n) noexcept {
    if (chain == nullptr) {
      if (n != 0)
        return false;
      n_ = 0;
      for (size_t t = 0; t < TickWin; ++t)
        ticks_[t] = TickCount{};
      reasons_.Clear();
      return true;
    }
    if (n > MaxLinks)
      return false;
    for (uint32_t i = 0; i < n; ++i)
      if (chain[i] == nullptr)
        return false; // сначала вся проверка: отказ не трогает реестр
    for (uint32_t i = 0; i < n; ++i) {
      links_[i].name = chain[i]->name;
      links_[i].stage = chain[i]->stage;
      links_[i].prio = chain[i]->prio;
      links_[i].plugin = chain[i]->plugin;
      links_[i].total_ns = 0;
      links_[i].calls = 0;
      links_[i].stops = 0;
      links_[i].replaces = 0;
    }
    n_ = n;
    for (size_t t = 0; t < TickWin; ++t)
      ticks_[t] = TickCount{};
    reasons_.Clear(); // старые ChainReason со string_view на прежние
                      // декларации не переживают перерегистрацию
    return true;
  }

  // What: учесть время звена (меряет вызывающий вокруг Next::Invoke).
  // Low-level: сложение, без вербов хоста.
  // Cost: O(1).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void NoteTime(uint32_t idx, uint64_t ns) noexcept {
    if (idx >= n_)
      return;
    links_[idx].total_ns += ns;
    ++links_[idx].calls;
  }

  // What: учесть исход звена и записать причину в журнал M-21 (Stop/Replace
  // с tick попадают и в оконные счётчики). Неверный индекс — игнор
  // fail-closed (реестр не врёт про чужие звенья).
  // Low-level: счётчики + Push в кольцо, без вербов хоста.
  // Cost: O(1), без аллокаций.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(1), без аллокаций.
  // Source: —
  // Since: —
  void NoteFlow(uint32_t idx, order_pipe::LinkFlow flow, const char *why,
                uint64_t tick) noexcept {
    if (idx >= n_)
      return;
    if (flow == order_pipe::LinkFlow::Stop)
      ++links_[idx].stops;
    else if (flow == order_pipe::LinkFlow::Replace)
      ++links_[idx].replaces;
    TickCount &slot = ticks_[tick % TickWin];
    if (slot.tick != tick)
      slot = TickCount{tick, 0, 0};
    if (flow == order_pipe::LinkFlow::Stop)
      ++slot.stops;
    else if (flow == order_pipe::LinkFlow::Replace)
      ++slot.replaces;
    reasons_.Push(ChainReason{tick, links_[idx].name, flow, why});
  }

  // What: число звеньев в реестре (порядок — At(0..Size)).
  // Low-level: поле, без вербов хоста.
  // Cost: O(1).
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  uint32_t Size() const noexcept { return n_; }

  // What: срез звена по позиции в порядке запуска.
  // Low-level: индекс массива, без вербов хоста.
  // Cost: O(1).
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  const ChainLinkStat &At(uint32_t i) const noexcept {
    FN_ASSERT(i < n_, "ChainRegistry index out of bounds");
    return links_[i];
  }

  // What: число Stop за окно [now - window, now] тиков (инспектор M-21).
  // Low-level: скан слотов окна, без вербов хоста.
  // Cost: O(TickWin).
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(TickWin).
  // Source: —
  // Since: —
  uint32_t StopsInWindow(uint64_t now_tick,
                         uint64_t window_ticks) const noexcept {
    uint32_t sum = 0;
    for (size_t t = 0; t < TickWin; ++t) {
      const TickCount &s = ticks_[t];
      if (s.tick <= now_tick && now_tick - s.tick <= window_ticks)
        sum += s.stops;
    }
    return sum;
  }

  // What: число Replace за окно [now - window, now] тиков (инспектор M-21).
  // Low-level: скан слотов окна, без вербов хоста.
  // Cost: O(TickWin).
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(TickWin).
  // Source: —
  // Since: —
  uint32_t ReplacesInWindow(uint64_t now_tick,
                            uint64_t window_ticks) const noexcept {
    uint32_t sum = 0;
    for (size_t t = 0; t < TickWin; ++t) {
      const TickCount &s = ticks_[t];
      if (s.tick <= now_tick && now_tick - s.tick <= window_ticks)
        sum += s.replaces;
    }
    return sum;
  }

  // What: число записей в журнале причин.
  // Low-level: счётчик кольца, без вербов хоста.
  // Cost: O(1).
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  size_t ReasonCount() const noexcept { return reasons_.Size(); }

  // What: запись журнала причин по индексу (0 — старейшая).
  // Low-level: индекс кольца, без вербов хоста.
  // Cost: O(1).
  // Thread: любой поток.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  const ChainReason &ReasonAt(size_t i) const { return reasons_[i]; }
};

} // namespace dota::middle
