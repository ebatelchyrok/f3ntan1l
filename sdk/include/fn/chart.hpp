#pragma once

// SAM-202 (plan_v3 Y-08): иерархические автоматы (statecharts) в ядре.
//
// Хост поставляет поведение, плагин — только данные: Spec из StateDesc и
// TransDesc живёт в статической памяти плагина, Chart держит рантайм без
// кучи и потоков. Тикает вызывающий (Game или Worker — где разрешено);
// побочных эффектов кроме хуков вызывающего нет, поэтому то же дерево в
// ветви мира даёт тот же результат, что на живом.
//
// Покрытие Y-08: вложенные состояния (parent), параллельные регионы
// (kChartParallel), история (kChartHistory), защитные условия (guard),
// таймауты (timeout_sec), действия на вход/выход (on_enter/on_exit),
// переходы по событию (event = fn::TypeId<Ev>(): один Tick двигает каждый
// регион не более чем на один переход по этому событию, дальше — каскад
// таймаутов до кворума n_trans+1).
// Статус — общий fn::BrickStatus (Y-02): лист BT тикает Chart напрямую,
// Task ждёт Chart через fn::AsTask(chart.Trace()) (dota/bricks.hpp).
// Состояние сохраняется снимком через fn::ser поверх fn::reflect;
// схема выгружается в Graphviz/JSON.

#include "fn/bricks.hpp"
#include "fn/crt.hpp"
#include "fn/hash.hpp"
#include "fn/inplace_vec.hpp"
#include "fn/reflect.hpp"
#include "fn/ser.hpp"
#include "fn/detail/json_writer.hpp"
#include "fn/strbuf.hpp"
#include "fn/type_hash.hpp"

#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace fn {
namespace chart {

// What: предел состояний спеки (вложенность и регионы — внутри лимита).
// Low-level: константа размера рантайм-массивов, без вербов.
// Cost: нет (compile time).
// Thread: любой.
inline constexpr uint16_t kChartMaxStates = 32;

// What: предел переходов спеки (один Tick — не больше n_trans+1 срабатываний).
// Low-level: константа, без вербов.
// Cost: нет (compile time).
// Thread: любой.
inline constexpr uint16_t kChartMaxTrans = 64;

// What: предел одновременно активных листьев (параллельных регионов).
// Low-level: константа размера active_, без вербов.
// Cost: нет (compile time).
// Thread: любой.
inline constexpr uint8_t kChartMaxRegions = 4;

// What: `from`, совпадающий с любым активным листом (plan Y-08: fn::Any).
// Low-level: сентинел, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr int16_t kChartAny = -2;

// What: нет события — Tick только проверяет таймауты.
// Low-level: сентинел, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr uint64_t kNoEvent = 0;

// What: флаг состояния-композита с параллельными регионами-детьми.
// Low-level: бит flags, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr uint8_t kChartParallel = 1u << 0;

// What: флаг shallow history — вход возвращает запомненного ребёнка.
// Low-level: бит flags, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr uint8_t kChartHistory = 1u << 1;

// What: флаг терминального состояния (автомат останавливается).
// Low-level: бит flags, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr uint8_t kChartTerminal = 1u << 2;

// What: терминальное состояние — успех (без бита — провал).
// Low-level: бит flags, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr uint8_t kChartTerminalOk = 1u << 3;

// What: защитное условие перехода (вызывается из Tick вызывающего).
// Low-level: указатель плагина, без вербов хоста.
// Cost: вызов плагина, без аллокаций.
// Thread: поток Tick (Game или Worker — где тикает вызывающий).
using ChartGuard = bool (*)(const void *ctx) noexcept;

// What: действие на вход/выход из состояния (вызывается из Tick/Reset).
// Low-level: указатель плагина, без вербов хоста.
// Cost: вызов плагина, без аллокаций.
// Thread: поток Tick/Reset.
using ChartAction = void (*)(void *ctx, float now_sec) noexcept;

// What: описание состояния (статика плагина, переживает перезагрузку кода).
// Low-level: только данные, без вербов.
// Cost: нет.
// Thread: любой (только чтение).
struct StateDesc {
  uint64_t type = 0;       // fn::TypeId<Tag>() — имя в трассе, без строк
  int16_t parent = -1;     // индекс родителя, -1 = корень
  int16_t initial = -1;    // первый ребёнок композита, -1 = лист
  uint8_t flags = 0;       // kChartParallel/History/Terminal/TerminalOk
  ChartAction on_enter = nullptr;
  ChartAction on_exit = nullptr;
};

// What: описание перехода (статика плагина).
// Low-level: только данные, без вербов.
// Cost: нет.
// Thread: любой (только чтение).
struct TransDesc {
  int16_t from = -1;      // индекс состояния или kChartAny
  int16_t to = -1;        // индекс целевого состояния
  uint64_t event = 0;     // fn::TypeId<Ev>(); 0 = только по таймауту
  ChartGuard guard = nullptr; // null = всегда разрешён
  float timeout_sec = 0.0f;   // >0: огонь через timeout после входа в from
};

// What: снимок рантайма для перезагрузки (reflect + ser, append-only).
// Low-level: агрегат с InplaceVec-полями (паттерн Sam186Cfg).
// Cost: ~150 байт сериализованных.
// Thread: owning thread автомата.
struct ChartSnapshot {
  uint64_t spec = 0; // SpecId спеки (чужой снимок отвергается)
  uint8_t status = 0; // BrickStatus агрегата
  fn::InplaceVec<int16_t, kChartMaxStates> active;
  fn::InplaceVec<int16_t, kChartMaxStates> hist;
  fn::InplaceVec<float, kChartMaxStates> entered;
};

namespace detail {

// What: причина записи трассы (плохая спека без Validate).
// Low-level: FNV-1a времени компиляции, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr uint64_t kReasonBadSpec = fn::Fnv1a64("chart.bad-spec");

// What: причина записи трассы (диагностический тэг, не доменная строка).
// Low-level: FNV-1a времени компиляции, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr uint64_t kReasonReset = fn::Fnv1a64("chart.reset");

// What: причина записи трассы (таймаут After).
// Low-level: FNV-1a времени компиляции, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr uint64_t kReasonTimeout = fn::Fnv1a64("chart.timeout");

// What: причина записи трассы (снимок чужой спеки отвергнут).
// Low-level: FNV-1a времени компиляции, без вербов.
// Cost: нет.
// Thread: любой.
inline constexpr uint64_t kReasonSpecMismatch = fn::Fnv1a64("chart.spec-mismatch");

} // namespace detail

// What: FNV-свёртка спеки (привязка снимка к статике; смена спеки = сброс).
// Low-level: HashCombine над полями дескрипторов, без вербов.
// Cost: O(n_states + n_trans), без аллокаций.
// Thread: любой.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n_states + n_trans), без аллокаций.
// Source: —
// Since: —
inline uint64_t ComputeSpecId(const StateDesc *states, uint16_t n_states,
                              const TransDesc *trans, uint16_t n_trans) noexcept {
  const uint16_t ns = states == nullptr
                          ? 0
                          : (n_states <= kChartMaxStates ? n_states
                                                        : kChartMaxStates);
  const uint16_t nt = trans == nullptr
                          ? 0
                          : (n_trans <= kChartMaxTrans ? n_trans : kChartMaxTrans);
  uint64_t h = fn::kFnv1a64Offset;
  for (uint16_t i = 0; i < ns; ++i) {
    h = HashCombine(h, states[i].type);
    h = HashCombine(h, static_cast<uint64_t>(static_cast<uint16_t>(states[i].parent)));
    h = HashCombine(h, static_cast<uint64_t>(static_cast<uint16_t>(states[i].initial)));
    h = HashCombine(h, static_cast<uint64_t>(states[i].flags));
  }
  for (uint16_t i = 0; i < nt; ++i) {
    h = HashCombine(h, static_cast<uint64_t>(static_cast<uint16_t>(trans[i].from)));
    h = HashCombine(h, static_cast<uint64_t>(static_cast<uint16_t>(trans[i].to)));
    h = HashCombine(h, trans[i].event);
    h = HashCombine(h, HashValue(trans[i].timeout_sec));
  }
  return h;
}

// Иерархический автомат без кучи и потоков (plan_v3 Y-08).
// Spec — заимствованная статика плагина (живёт дольше автомата); ctx —
// данные вызывающего для guard/enter/exit (Game или Worker — где тикает
// вызывающий; своих потоков нет). Один Tick — фаза события (каждый регион —
// не больше одного перехода) плюс каскад таймаутов до кворума (не больше
// n_trans+1 срабатываний), поэтому параллельные регионы двигаются за один
// вызов. Терминал липкий (повторный прогон — через Reset). История shallow
// (прямой ребёнок), таймаут — от входа во from. Капы: 32 состояния,
// 64 перехода, 4 активных региона. Validate отвергает parent-циклы,
// initial мимо прямого ребёнка и его отсутствие у непараллельного композита
// с детьми, мёртвые (без события и таймаута) и смешанные (событие+таймаут)
// переходы, недостижимые состояния и спеки шире 4 регионов; рантайм-циклы
// дополнительно ограничены счётчиками глубины. Потокобезопасности нет:
// один автомат тикает один владелец.
class Chart {
public:
  // What: построить автомат над статикой спеки (валидация — Validate).
  // Low-level: указатели + подсчёт SpecId, без вербов.
  // Cost: O(n_states + n_trans) один раз.
  // Thread: owning thread.
  Chart(const StateDesc *states, uint16_t n_states, const TransDesc *trans,
        uint16_t n_trans, uint64_t name) noexcept
      : states_(states), n_states_(n_states), trans_(trans),
        n_trans_(n_trans),
        spec_id_(ComputeSpecId(states, n_states, trans, n_trans)),
        node_(name) {
    for (uint16_t i = 0; i < kChartMaxStates; ++i) {
      hist_[i] = -1;
      entered_[i] = -1.0f;
    }
  }

  Chart(const Chart &) = delete;
  Chart &operator=(const Chart &) = delete;

  // What: структурная проверка спеки (корень один, индексы в диапазоне,
  // parent-цепочки замыкаются на корень без циклов, initial — прямой ребёнок
  // и обязателен непараллельному композиту с детьми (иначе Descend паркует
  // сам композит листом, а дети недостижимы), параллель и history с детьми,
  // худший случай листьев влезает в kChartMaxRegions (спуск от корня и вход
  // в цель каждого перехода поверх уцелевших вне скоупа), переходы живые
  // (событие xor таймаут, таймаут без kAny), все состояния достижимы из
  // начальной конфигурации через initial/регионы/цели переходов из
  // достижимых from (kAny — отовсюду).
  // Low-level: сканы массивов, без вербов.
  // Cost: O(n_states^2 + n_trans * n_states), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(n_states^2 + n_trans * n_states), без аллокаций.
  // Source: —
  // Since: —
  bool Validate() const noexcept {
    if (states_ == nullptr || n_states_ == 0 || n_states_ > kChartMaxStates)
      return false;
    if (n_trans_ > kChartMaxTrans)
      return false;
    if (trans_ == nullptr && n_trans_ > 0)
      return false;
    const int16_t lim = static_cast<int16_t>(n_states_);
    uint16_t roots = 0;
    for (uint16_t i = 0; i < n_states_; ++i) {
      if (states_[i].parent < -1 || states_[i].parent >= lim)
        return false;
      if (states_[i].parent == -1)
        ++roots;
      if (states_[i].initial < -1 || states_[i].initial >= lim)
        return false;
      // initial — прямой ребёнок: иначе Descend уходит мимо поддерева
      // (самоподчинение и ссылка на предка — тоже отказ).
      if (states_[i].initial >= 0 &&
          states_[static_cast<uint16_t>(states_[i].initial)].parent !=
              static_cast<int16_t>(i))
        return false;
      // parent-цепочка обязана дойти до корня: цикл вешает Lca и подъёмы.
      uint16_t steps = 0;
      for (int16_t s = states_[i].parent; s >= 0;) {
        if (s >= lim || steps >= n_states_)
          return false;
        s = states_[static_cast<uint16_t>(s)].parent;
        ++steps;
      }
      bool has_child = false;
      for (uint16_t c = 0; c < n_states_; ++c)
        if (states_[c].parent == static_cast<int16_t>(i)) {
          has_child = true;
          break;
        }
      if ((states_[i].flags & kChartParallel) != 0) {
        if (!has_child)
          return false;
      } else {
        // Непараллельный композит без initial: Descend делает активным листом
        // сам композит, дети молча недостижимы (history первого входа не
        // спасает — она пуста). History без initial — тот же отказ.
        if (has_child && states_[i].initial < 0)
          return false;
        if (((states_[i].flags & kChartHistory) != 0) && !has_child)
          return false;
      }
    }
    if (roots != 1)
      return false;
    for (uint16_t i = 0; i < n_trans_; ++i) {
      if (trans_[i].from != kChartAny &&
          (trans_[i].from < 0 || trans_[i].from >= lim))
        return false;
      if (trans_[i].to < 0 || trans_[i].to >= lim)
        return false;
      if (trans_[i].timeout_sec > 0.0f && trans_[i].from == kChartAny)
        return false;
      // Мёртвый переход: ни события, ни таймаута — не срабатывает никогда.
      if (trans_[i].event == kNoEvent && trans_[i].timeout_sec <= 0.0f)
        return false;
      // Смешанный переход: FindTimeoutTrans смотрит только event=0,
      // таймаут при событии игнорируется молча.
      if (trans_[i].event != kNoEvent && trans_[i].timeout_sec > 0.0f)
        return false;
    }
    // Достижимость из начальной конфигурации: корень достижим; ребёнок
    // параллели/initial — с родителем; остальной — только целью перехода
    // (сам или потомок: вход в цель активирует предков).
    int16_t root = -1;
    for (uint16_t i = 0; i < n_states_; ++i)
      if (states_[i].parent == -1) {
        root = static_cast<int16_t>(i);
        break;
      }
    if (root < 0)
      return false;
    bool reach[kChartMaxStates] = {};
    reach[static_cast<uint16_t>(root)] = true;
    for (uint16_t pass = 0; pass < n_states_; ++pass) {
      bool changed = false;
      for (uint16_t s = 0; s < n_states_; ++s) {
        if (reach[s])
          continue;
        const int16_t p = states_[s].parent;
        if (p < 0 || p >= lim || !reach[static_cast<uint16_t>(p)])
          continue;
        const StateDesc &pp = states_[static_cast<uint16_t>(p)];
        if ((pp.flags & kChartParallel) != 0 ||
            pp.initial == static_cast<int16_t>(s)) {
          reach[s] = true;
          changed = true;
          continue;
        }
        for (uint16_t t = 0; t < n_trans_; ++t) {
          // Переход стреляет только из достижимого from: цель перехода из
          // недостижимого поддерева (и её предки) достижимыми не становятся.
          if (trans_[t].from != kChartAny &&
              !reach[static_cast<uint16_t>(trans_[t].from)])
            continue;
          uint16_t g = 0;
          for (int16_t d = trans_[t].to;
               d >= 0 && d < lim && g <= n_states_;
               d = states_[static_cast<uint16_t>(d)].parent, ++g)
            if (d == static_cast<int16_t>(s)) {
              reach[s] = true;
              changed = true;
              break;
            }
          if (reach[s])
            break;
        }
      }
      if (!changed)
        break;
    }
    for (uint16_t s = 0; s < n_states_; ++s)
      if (!reach[s])
        return false;
    // Худший случай активных листьев обязан влезть в рантайм: Descend сверх
    // капа молча ронял бы регионы после отработанных on_enter, а
    // RepairParallels до-входил бы их повторно. Проверяется не только спуск
    // от корня (начальная конфигурация), но и каждый переход: вход в цель
    // добавляет EnterCost(to, lca) листьев к KeepMax(lca) листьям, уцелевшим
    // вне скоупа выхода (для kAny уцелевших нет).
    if (MaxLeaves(root, 0) > kChartMaxRegions)
      return false;
    for (uint16_t t = 0; t < n_trans_; ++t) {
      const int16_t from = trans_[t].from;
      const int16_t to = trans_[t].to;
      const int16_t lca = (from == kChartAny) ? -1 : Lca(from, to);
      if (EnterCost(to, lca) + KeepMax(root, lca) > kChartMaxRegions)
        return false;
    }
    return true;
  }

  // What: агрегатный статус (Running — активен, терминал — залипает).
  // Low-level: чтение поля, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  BrickStatus Status() const noexcept { return status_; }

  // What: FNV-свёртка спеки (привязка снимков и дампов).
  // Low-level: чтение поля, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint64_t SpecId() const noexcept { return spec_id_; }

  // What: трасса узла (общий формат Y-23; fn::AsTask(trace) ждёт Chart).
  // Low-level: доступ к Node, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  fn::Node &Trace() noexcept { return node_; }

  // What: трасса узла (константный доступ для инспектора).
  // Low-level: доступ к Node, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  const fn::Node &Trace() const noexcept { return node_; }

  // What: число активных листьев (регионов).
  // Low-level: чтение счётчика, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint8_t ActiveSize() const noexcept { return n_active_; }

  // What: i-й активный лист (тип состояния для тестов/инспектора).
  // Low-level: индекс в active_, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint64_t ActiveType(uint8_t i) const noexcept {
    FN_ASSERT(i < n_active_, "fn::chart::ActiveType out of range");
    return states_[static_cast<uint16_t>(active_[i])].type;
  }

  // What: активен ли тип (сам или через потомка) — для тестов переходов.
  // Low-level: подъём по parent, без вербов.
  // Cost: O(глубина * регионы), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(глубина * регионы), без аллокаций.
  // Source: —
  // Since: —
  bool IsActive(uint64_t type) const noexcept {
    const int16_t lim = static_cast<int16_t>(n_states_);
    for (uint8_t a = 0; a < n_active_; ++a) {
      int16_t s = active_[a];
      uint16_t steps = 0;
      while (s >= 0 && s < lim && steps <= n_states_) {
        if (states_[static_cast<uint16_t>(s)].type == type)
          return true;
        s = states_[static_cast<uint16_t>(s)].parent;
        ++steps;
      }
    }
    return false;
  }

  // What: вход в начальную конфигурацию (on_exit уходящих, затем on_enter
  // корневого пути).
  // Low-level: подъём on_exit по активным листьям, спуск EnterState от корня,
  // без вербов.
  // Cost: O(регионы * глубина + состояния пути), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(регионы * глубина + состояния пути), без аллокаций.
  // Source: —
  // Since: —
  void Reset(void *ctx, float now_sec) noexcept {
    if (!Usable()) {
      status_ = BrickStatus::Failure;
      node_.Fail(detail::kReasonBadSpec, now_sec);
      return;
    }
    // Cleanup живой конфигурации до сброса: иначе хуки плагина теряются.
    // Выход — по глубине дерева: общий предок параллельных регионов выходит
    // один раз и после всех листьев под ним.
    {
      int16_t leaves[kChartMaxRegions]{};
      for (uint8_t a = 0; a < n_active_; ++a)
        leaves[a] = active_[a];
      ExitScope(-1, leaves, n_active_, ctx, now_sec);
    }
    n_active_ = 0;
    for (uint16_t i = 0; i < kChartMaxStates; ++i) {
      hist_[i] = -1;
      entered_[i] = -1.0f;
    }
    status_ = BrickStatus::Running;
    int16_t root = -1;
    for (uint16_t i = 0; i < n_states_; ++i)
      if (states_[i].parent == -1) {
        root = static_cast<int16_t>(i);
        break;
      }
    if (root < 0 || states_ == nullptr) {
      status_ = BrickStatus::Failure;
      node_.Fail(detail::kReasonSpecMismatch, now_sec);
      return;
    }
    EnterState(root, ctx, now_sec);
    uint64_t out = n_active_ > 0 ? states_[static_cast<uint16_t>(active_[0])].type : 0;
    node_.SetStatus(status_, 0, out, now_sec, detail::kReasonReset);
    CheckTerminal(now_sec);
  }

  // What: продвинуть автомат (событие + таймауты; 0 = только таймауты).
  // Low-level: фаза события (каждый регион — не больше одного перехода),
  // затем каскад таймаутов до кворума; хуки плагина, без вербов хоста.
  // Cost: O(регионы * (глубина + переходы) + переходы * регионы * глубина),
  // без аллокаций.
  // Thread: поток вызывающего (Game или Worker); своих потоков нет.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — O(регионы * (глубина + переходы) + переходы * регионы * глубина), без аллокаций.
  // Source: —
  // Since: —
  BrickStatus Tick(uint64_t event, void *ctx, float now_sec) noexcept {
    if (!Usable()) {
      status_ = BrickStatus::Failure;
      return status_;
    }
    if (status_ != BrickStatus::Running)
      return status_;
    if (event != kNoEvent) {
      // SCXML: одно событие двигает каждый регион не более чем на один
      // переход. Регион со stale-листом (вышел раньше в этом же Tick,
      // например через kAny) пропускаем; регион, уже двинутый ранее в этом
      // Tick (его лист вышел и мог заново войти тем же листом после
      // родительского перехода), второй переход по тому же событию не
      // получает — даже другим переходом из перекрывающего скоупа.
      int16_t snap[kChartMaxRegions]{};
      const uint8_t n_snap = n_active_;
      for (uint8_t r = 0; r < n_snap; ++r)
        snap[r] = active_[r];
      int16_t fired[kChartMaxRegions]{};
      uint8_t n_fired = 0;
      for (uint8_t r = 0; r < n_snap; ++r) {
        if (!IsStateActive(snap[r]))
          continue;
        int16_t match = -1;
        int16_t match_from = -1;
        FindEventTransForLeaf(snap[r], event, ctx, match, match_from);
        if (match < 0 || !IsStateActive(match_from))
          continue;
        const TransDesc &tr = trans_[static_cast<uint16_t>(match)];
        if (tr.to < 0 || tr.to >= static_cast<int16_t>(n_states_))
          continue; // битая спека без Validate: игнор вместо порчи конфига
        const int16_t scope =
            (tr.from == kChartAny) ? -1 : Lca(match_from, tr.to);
        if (ScopeTouchesFired(scope, fired, n_fired))
          continue;
        TakeTrans(match, match_from, ctx, now_sec, event);
        if (status_ != BrickStatus::Running)
          return status_;
        MarkScopeFired(scope, fired, n_fired);
      }
    }
    const uint16_t bound = static_cast<uint16_t>(n_trans_ + 1);
    for (uint16_t step = 0; step < bound; ++step) {
      int16_t match = -1;
      int16_t match_from = -1;
      FindTimeoutTrans(ctx, now_sec, match, match_from);
      if (match < 0)
        break;
      TakeTrans(match, match_from, ctx, now_sec, detail::kReasonTimeout);
      if (status_ != BrickStatus::Running)
        break;
    }
    return status_;
  }

  // What: сохранить рантайм в буфер вызывающего (перезагрузка K).
  // Low-level: ser::WriteMessage поверх reflect-агрегата, без вербов.
  // Cost: O(состояния), два прохода; без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — O(состояния), два прохода; без аллокаций.
  // Source: —
  // Since: —
  bool Save(uint8_t *buf, size_t cap, size_t &out_n) const noexcept {
    if (!Usable())
      return false;
    ChartSnapshot snap{};
    snap.spec = spec_id_;
    snap.status = static_cast<uint8_t>(status_);
    for (uint8_t a = 0; a < n_active_; ++a)
      if (snap.active.Push(active_[a]).IsErr())
        return false;
    for (uint16_t i = 0; i < n_states_; ++i) {
      if (snap.hist.Push(hist_[i]).IsErr())
        return false;
      if (snap.entered.Push(entered_[i]).IsErr())
        return false;
    }
    if (buf == nullptr && cap == 0) {
      ser::Writer c = ser::Writer::Counting();
      if (ser::WriteMessage(c, snap).IsErr())
        return false;
      out_n = c.Size();
      return true;
    }
    ser::Writer w(buf, cap);
    if (ser::WriteMessage(w, snap).IsErr())
      return false;
    out_n = w.Size();
    return true;
  }

  // What: восстановить рантайм (чужой/битый снимок — false, живой конфиг
  // и трасса не меняются).
  // Low-level: ser::ParseMessage + проверки, без вербов.
  // Cost: O(состояния), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(состояния), без аллокаций.
  // Source: —
  // Since: —
  bool Restore(const uint8_t *buf, size_t n, float now_sec) noexcept {
    if (!Usable() || buf == nullptr)
      return false;
    ChartSnapshot snap{};
    ser::Reader r(buf, n);
    if (ser::ParseMessage(r, snap).IsErr())
      return false;
    if (snap.spec != spec_id_)
      return false;
    if (snap.status > static_cast<uint8_t>(BrickStatus::Cancelled))
      return false;
    if (snap.active.Size() == 0 || snap.active.Size() > kChartMaxRegions)
      return false;
    if (snap.hist.Size() != n_states_ || snap.entered.Size() != n_states_)
      return false;
    // Активны только различные листья: дубли, композиты и лист-потомок
    // другого активного листа — недостижимая конфигурация.
    bool seen[kChartMaxStates] = {};
    for (uint32_t i = 0; i < snap.active.Size(); ++i) {
      const int16_t v = snap.active[i];
      if (v < 0 || v >= static_cast<int16_t>(n_states_))
        return false;
      if (seen[static_cast<uint16_t>(v)])
        return false;
      seen[static_cast<uint16_t>(v)] = true;
      const StateDesc &st = states_[static_cast<uint16_t>(v)];
      if ((st.flags & kChartParallel) != 0 || st.initial >= 0)
        return false;
    }
    for (uint32_t i = 0; i < snap.active.Size(); ++i) {
      uint16_t steps = 0;
      for (int16_t s = states_[static_cast<uint16_t>(snap.active[i])].parent;
           s >= 0;) {
        if (s >= static_cast<int16_t>(n_states_) || steps > n_states_)
          return false;
        if (seen[static_cast<uint16_t>(s)])
          return false;
        s = states_[static_cast<uint16_t>(s)].parent;
        ++steps;
      }
    }
    // Конфигурация обязана быть достижимой рантаймом: под непараллельным
    // композитом — не больше одной занятой дочерней ветви (два листа из
    // разных детей туда попасть не могут), затронутая параллель покрывает
    // все регионы (Descend/EnterPath/RepairParallels неполных не оставляют).
    for (uint16_t s = 0; s < n_states_; ++s) {
      const bool is_par = (states_[s].flags & kChartParallel) != 0;
      uint16_t n_child = 0;
      uint16_t engaged = 0;
      for (uint16_t c = 0; c < n_states_; ++c) {
        if (states_[c].parent != static_cast<int16_t>(s))
          continue;
        ++n_child;
        bool hit = false;
        for (uint32_t a = 0; a < snap.active.Size() && !hit; ++a) {
          uint16_t steps = 0;
          const int16_t lim = static_cast<int16_t>(n_states_);
          for (int16_t d = snap.active[a];
               d >= 0 && d < lim && steps <= n_states_;
               d = states_[static_cast<uint16_t>(d)].parent, ++steps)
            if (d == static_cast<int16_t>(c)) {
              hit = true;
              break;
            }
        }
        if (!hit)
          continue;
        ++engaged;
        if (!is_par && engaged > 1)
          return false; // два листа под одним непараллельным композитом
      }
      if (n_child == 0)
        continue;
      if (is_par && engaged != 0 && engaged != n_child)
        return false; // неполная параллель: регион без листа
    }
    // История хранит только прямого ребёнка (см. RememberHistory).
    for (uint16_t i = 0; i < n_states_; ++i) {
      const int16_t hv = snap.hist[i];
      if (hv < -1 || hv >= static_cast<int16_t>(n_states_))
        return false;
      if (hv >= 0 &&
          states_[static_cast<uint16_t>(hv)].parent != static_cast<int16_t>(i))
        return false;
    }
    n_active_ = static_cast<uint8_t>(snap.active.Size());
    for (uint8_t a = 0; a < n_active_; ++a)
      active_[a] = snap.active[a];
    for (uint16_t i = 0; i < n_states_; ++i) {
      hist_[i] = snap.hist[i];
      entered_[i] = snap.entered[i];
    }
    status_ = static_cast<BrickStatus>(snap.status);
    node_.SetStatus(status_, 0, spec_id_, now_sec, detail::kReasonReset);
    return true;
  }

  // What: выгрузить схему в Graphviz dot (документация, Y: "одной командой").
  // Low-level: Append в StrBuf вызывающего, ид — десятичные, без вербов.
  // Cost: O(состояния + переходы), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — O(состояния + переходы), без аллокаций.
  // Source: —
  // Since: —
  template <size_t N> void WriteDot(fn::StrBuf<N> &sb) const noexcept {
    if (!Usable())
      return;
    sb.Append("digraph chart {\n");
    for (uint16_t i = 0; i < n_states_; ++i) {
      sb.Append("s");
      sb.AppendUInt(static_cast<uint64_t>(i));
      sb.Append(" [label=\"");
      sb.AppendUInt(states_[i].type);
      sb.Append(" f=");
      sb.AppendUInt(static_cast<uint64_t>(states_[i].flags));
      sb.Append("\"];\n");
    }
    for (uint16_t i = 0; i < n_trans_; ++i) {
      if (trans_[i].to < 0)
        continue;
      sb.Append("s");
      if (trans_[i].from == kChartAny)
        sb.Append("any");
      else
        sb.AppendUInt(static_cast<uint64_t>(static_cast<uint16_t>(trans_[i].from)));
      sb.Append(" -> s");
      sb.AppendUInt(static_cast<uint64_t>(static_cast<uint16_t>(trans_[i].to)));
      sb.Append(" [label=\"");
      sb.AppendUInt(trans_[i].event);
      if (trans_[i].timeout_sec > 0.0f) {
        sb.Append(" after=");
        sb.AppendFloat(trans_[i].timeout_sec);
      }
      sb.Append("\"];\n");
    }
    sb.Append("}\n");
  }

  // What: выгрузить схему и рантайм в JSON (инспектор U).
  // Low-level: JsonWriter вызывающего, без вербов.
  // Cost: O(состояния + переходы + трасса), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — O(состояния + переходы + трасса), без аллокаций.
  // Source: —
  // Since: —
  template <typename Buf> void WriteJson(fn::JsonWriter<Buf> &w) const noexcept {
    if (!Usable())
      return;
    w.beginObject();
    w.key("spec");
    w.value(spec_id_);
    w.key("status");
    w.value(static_cast<uint64_t>(status_));
    w.key("active");
    w.beginArray();
    for (uint8_t a = 0; a < n_active_; ++a)
      w.value(states_[static_cast<uint16_t>(active_[a])].type);
    w.endArray();
    w.key("states");
    w.beginArray();
    for (uint16_t i = 0; i < n_states_; ++i) {
      w.beginObject();
      w.key("type");
      w.value(states_[i].type);
      w.key("parent");
      w.value(static_cast<int64_t>(states_[i].parent));
      w.key("initial");
      w.value(static_cast<int64_t>(states_[i].initial));
      w.key("flags");
      w.value(static_cast<uint64_t>(states_[i].flags));
      w.endObject();
    }
    w.endArray();
    w.key("trans");
    w.beginArray();
    for (uint16_t i = 0; i < n_trans_; ++i) {
      w.beginObject();
      w.key("from");
      w.value(static_cast<int64_t>(trans_[i].from));
      w.key("to");
      w.value(static_cast<int64_t>(trans_[i].to));
      w.key("event");
      w.value(trans_[i].event);
      w.key("timeout");
      w.value(trans_[i].timeout_sec, 3);
      w.endObject();
    }
    w.endArray();
    w.key("trace");
    w.beginArray();
    for (uint8_t i = 0; i < node_.TraceSize(); ++i) {
      const NodeTrace &t = node_.TraceAt(i);
      w.beginObject();
      w.key("node");
      w.value(t.node);
      w.key("status");
      w.value(static_cast<uint64_t>(t.status));
      w.key("input");
      w.value(t.input);
      w.key("output");
      w.value(t.output);
      w.key("time");
      w.value(t.time_sec, 3);
      w.key("reason");
      w.value(t.reason);
      w.endObject();
    }
    w.endArray();
    w.endObject();
  }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
private:
  // What: спека влезает в капы рантайма (дешёвый гард без полного Validate).
  // Low-level: сравнения счётчиков, без вербов.
  // Cost: O(1).
  // Thread: owning thread.
  bool Usable() const noexcept {
    return states_ != nullptr && n_states_ > 0 &&
           n_states_ <= kChartMaxStates && n_trans_ <= kChartMaxTrans &&
           (trans_ != nullptr || n_trans_ == 0);
  }

  const StateDesc *states_ = nullptr;
  uint16_t n_states_ = 0;
  const TransDesc *trans_ = nullptr;
  uint16_t n_trans_ = 0;
  uint64_t spec_id_ = 0;
  fn::Node node_;
  BrickStatus status_ = BrickStatus::Idle;
  int16_t active_[kChartMaxRegions]{};
  uint8_t n_active_ = 0;
  int16_t hist_[kChartMaxStates]{};
  float entered_[kChartMaxStates]{};

  // What: активен ли s (сам лист или предок активного листа).
  // Low-level: подъём по parent от каждого листа, без вербов.
  // Cost: O(регионы * глубина).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(регионы * глубина).
  // Source: —
  // Since: —
  bool IsStateActive(int16_t s) const noexcept {
    const int16_t lim = static_cast<int16_t>(n_states_);
    for (uint8_t a = 0; a < n_active_; ++a) {
      int16_t c = active_[a];
      uint16_t steps = 0;
      while (c >= 0 && c < lim && steps <= n_states_) {
        if (c == s)
          return true;
        c = states_[static_cast<uint16_t>(c)].parent;
        ++steps;
      }
    }
    return false;
  }

  // What: регион листа для правила «не больше одного перехода на регион
  // за Tick»: ребёнок ближайшей охватывающей параллели, иначе ребёнок корня
  // на пути, иначе сам лист-корень.
  // Low-level: подъём по parent, без вербов.
  // Cost: O(глубина), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(глубина), без аллокаций.
  // Source: —
  // Since: —
  int16_t RegionOf(int16_t leaf) const noexcept {
    const int16_t lim = static_cast<int16_t>(n_states_);
    if (leaf < 0 || leaf >= lim)
      return leaf;
    int16_t child = leaf;
    uint16_t steps = 0;
    for (int16_t s = states_[static_cast<uint16_t>(leaf)].parent;
         s >= 0 && s < lim && steps <= n_states_;
         s = states_[static_cast<uint16_t>(s)].parent, ++steps) {
      if ((states_[static_cast<uint16_t>(s)].flags & kChartParallel) != 0)
        return child;
      child = s;
    }
    return child;
  }

  // What: входит ли лист в скоуп выхода (потомок скоупа; скоуп -1 = всё).
  // Low-level: подъём по parent, без вербов.
  // Cost: O(глубина), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(глубина), без аллокаций.
  // Source: —
  // Since: —
  bool UnderScope(int16_t leaf, int16_t scope) const noexcept {
    if (scope < 0)
      return true;
    const int16_t lim = static_cast<int16_t>(n_states_);
    uint16_t steps = 0;
    for (int16_t s = leaf; s >= 0 && s < lim && steps <= n_states_;
         s = states_[static_cast<uint16_t>(s)].parent, ++steps)
      if (s == scope)
        return true;
    return false;
  }

  // What: касается ли скоуп выхода уже двинутых в этом Tick регионов.
  // Low-level: active_ под скоупом x RegionOf, без вербов.
  // Cost: O(регионы * глубина), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(регионы * глубина), без аллокаций.
  // Source: —
  // Since: —
  bool ScopeTouchesFired(int16_t scope, const int16_t *fired,
                         uint8_t n_fired) const noexcept {
    if (n_fired == 0)
      return false;
    for (uint8_t a = 0; a < n_active_; ++a) {
      if (!UnderScope(active_[a], scope))
        continue;
      const int16_t reg = RegionOf(active_[a]);
      for (uint8_t k = 0; k < n_fired; ++k)
        if (fired[k] == reg)
          return true;
    }
    return false;
  }

  // What: отметить регионы скоупа выхода как двинутые в этом Tick.
  // Low-level: active_ под скоупом x RegionOf, без вербов.
  // Cost: O(регионы * глубина), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(регионы * глубина), без аллокаций.
  // Source: —
  // Since: —
  void MarkScopeFired(int16_t scope, int16_t *fired,
                      uint8_t &n_fired) const noexcept {
    for (uint8_t a = 0; a < n_active_; ++a) {
      if (!UnderScope(active_[a], scope))
        continue;
      const int16_t reg = RegionOf(active_[a]);
      bool seen = false;
      for (uint8_t k = 0; k < n_fired; ++k)
        if (fired[k] == reg) {
          seen = true;
          break;
        }
      if (!seen && n_fired < kChartMaxRegions)
        fired[n_fired++] = reg;
    }
  }

  // What: наименьший общий предок (для объёма exit/enter; -1 = корень).
  // Low-level: подъём с отметкой глубины, без вербов.
  // Cost: O(глубина^2), глубины — единицы.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(глубина^2), глубины — единицы.
  // Source: —
  // Since: —
  int16_t Lca(int16_t a, int16_t b) const noexcept {
    const int16_t lim = static_cast<int16_t>(n_states_);
    uint16_t gx = 0;
    for (int16_t x = a; x >= 0 && x < lim && gx <= n_states_;
         x = states_[static_cast<uint16_t>(x)].parent, ++gx) {
      uint16_t gy = 0;
      for (int16_t y = b; y >= 0 && y < lim && gy <= n_states_;
           y = states_[static_cast<uint16_t>(y)].parent, ++gy)
        if (x == y)
          return x;
    }
    return -1;
  }

  // What: первый переход по событию из одного листа (пузырь к корню).
  // Low-level: скан спеки в её порядке, guard плагина, без вербов хоста.
  // Cost: O(глубина * переходы), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — O(глубина * переходы), без аллокаций.
  // Source: —
  // Since: —
  void FindEventTransForLeaf(int16_t leaf, uint64_t event, const void *ctx,
                             int16_t &match, int16_t &match_from) const noexcept {
    const int16_t lim = static_cast<int16_t>(n_states_);
    uint16_t steps = 0;
    for (int16_t s = leaf; s >= 0 && s < lim && steps <= n_states_ && match < 0;
         s = states_[static_cast<uint16_t>(s)].parent, ++steps) {
      for (uint16_t t = 0; t < n_trans_; ++t) {
        const TransDesc &tr = trans_[t];
        if (tr.event != event)
          continue;
        if (tr.from != kChartAny && tr.from != s)
          continue;
        if (tr.guard != nullptr && !tr.guard(ctx))
          continue;
        match = static_cast<int16_t>(t);
        match_from = (tr.from == kChartAny) ? leaf : s;
        break;
      }
    }
  }

  // What: первый созревший таймаут (from активен, срок вышел).
  // Low-level: скан спеки, без вербов.
  // Cost: O(переходы * регионы * глубина), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Costly — O(переходы * регионы * глубина), без аллокаций.
  // Source: —
  // Since: —
  void FindTimeoutTrans(const void *ctx, float now_sec, int16_t &match,
                        int16_t &match_from) const noexcept {
    for (uint16_t t = 0; t < n_trans_; ++t) {
      const TransDesc &tr = trans_[t];
      if (tr.event != kNoEvent || tr.timeout_sec <= 0.0f)
        continue;
      if (tr.from == kChartAny)
        continue;
      if (!IsStateActive(tr.from))
        continue;
      if (now_sec - entered_[static_cast<uint16_t>(tr.from)] < tr.timeout_sec)
        continue;
      if (tr.guard != nullptr && !tr.guard(ctx))
        continue;
      match = static_cast<int16_t>(t);
      match_from = tr.from;
      return;
    }
  }

  // What: глубина узла (число подъёмов до корня; корень — 0).
  // Low-level: подъём по parent, без вербов.
  // Cost: O(глубина), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(глубина), без аллокаций.
  // Source: —
  // Since: —
  uint16_t Depth(int16_t s) const noexcept {
    const int16_t lim = static_cast<int16_t>(n_states_);
    uint16_t d = 0;
    uint16_t steps = 0;
    for (int16_t c = s; c >= 0 && c < lim && steps <= n_states_;
         c = states_[static_cast<uint16_t>(c)].parent, ++steps, ++d)
      ;
    return d;
  }

  // What: выход из скоупа от листьев вверх (общий предок параллельных
  // регионов — один раз и после всех листьев под ним, включая асимметрию:
  // порядок — по глубине дерева, а не по расстоянию от листа, иначе P при
  // P[R1{a}, R2{M{b}}] выходил бы раньше потомка R2 соседнего региона).
  // Low-level: подъёмы с дедупом + стабильная сортировка вставками по глубине,
  // хуки плагина, без вербов хоста.
  // Cost: O(глубина * листья * состояния), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(глубина * листья * состояния), без аллокаций.
  // Source: —
  // Since: —
  void ExitScope(int16_t lca, const int16_t *leaves, uint8_t n_leaves,
                 void *ctx, float now_sec) noexcept {
    const int16_t lim = static_cast<int16_t>(n_states_);
    int16_t exited[kChartMaxStates]{};
    uint8_t n_exited = 0;
    for (uint8_t l = 0; l < n_leaves; ++l) {
      uint16_t steps = 0;
      // Подъём останавливается на lca: выше скоупа не выходим.
      for (int16_t s = leaves[l];
           s >= 0 && s < lim && s != lca && steps <= n_states_;
           s = states_[static_cast<uint16_t>(s)].parent, ++steps) {
        bool seen = false;
        for (uint8_t e = 0; e < n_exited; ++e)
          if (exited[e] == s) {
            seen = true;
            break;
          }
        if (seen)
          continue;
        if (n_exited < kChartMaxStates)
          exited[n_exited++] = s;
      }
    }
    // Стабильная сортировка вставками по глубине (убывание): потомки раньше
    // предков при любой асимметрии регионов; равная глубина — порядок сбора.
    for (uint8_t i = 1; i < n_exited; ++i) {
      const int16_t v = exited[i];
      const uint16_t dv = Depth(v);
      uint8_t j = i;
      while (j > 0 && Depth(exited[j - 1]) < dv) {
        exited[j] = exited[j - 1];
        --j;
      }
      exited[j] = v;
    }
    for (uint8_t e = 0; e < n_exited; ++e)
      if (states_[static_cast<uint16_t>(exited[e])].on_exit != nullptr)
        states_[static_cast<uint16_t>(exited[e])].on_exit(ctx, now_sec);
  }

  // What: выполнить переход (exit до LCA, enter к цели, история, трасса).
  // Low-level: хуки плагина + записи Node, без вербов хоста.
  // Cost: O(глубина + состояния), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(глубина + состояния), без аллокаций.
  // Source: —
  // Since: —
  void TakeTrans(int16_t t, int16_t from_state, void *ctx, float now_sec,
                 uint64_t reason) noexcept {
    const TransDesc &tr = trans_[static_cast<uint16_t>(t)];
    if (tr.to < 0 || tr.to >= static_cast<int16_t>(n_states_))
      return; // битая спека без Validate: событие потреблено, конфиг цел
    const bool any = (tr.from == kChartAny);
    int16_t lca = any ? -1 : Lca(from_state, tr.to);
    // Выходит всё внутри скоупа LCA (потомки lca), остальное keep:
    // параллельные регионы вне перехода не трогаем.
    int16_t keep[kChartMaxRegions]{};
    uint8_t n_keep = 0;
    int16_t exiting[kChartMaxRegions]{};
    uint8_t n_exiting = 0;
    const int16_t lim = static_cast<int16_t>(n_states_);
    for (uint8_t a = 0; a < n_active_; ++a) {
      int16_t leaf = active_[a];
      bool under_lca = any;
      if (!under_lca) {
        uint16_t steps = 0;
        for (int16_t s = leaf; s >= 0 && s < lim && steps <= n_states_;
             s = states_[static_cast<uint16_t>(s)].parent, ++steps)
          if (s == lca) {
            under_lca = true;
            break;
          }
      }
      if (under_lca) {
        if (n_exiting < kChartMaxRegions)
          exiting[n_exiting++] = leaf;
      } else if (n_keep < kChartMaxRegions) {
        keep[n_keep++] = leaf;
      }
    }
    ExitScope(lca, exiting, n_exiting, ctx, now_sec);
    n_active_ = n_keep;
    for (uint8_t a = 0; a < n_keep; ++a)
      active_[a] = keep[a];
    EnterPath(tr.to, lca, ctx, now_sec);
    if (tr.to == lca) {
      // Внешний переход в сам скоуп (self-loop, цель-предок): выйти и войти
      // заново, чтобы entered_ обновился и таймаут не срабатывал повторно.
      const uint16_t to_u = static_cast<uint16_t>(tr.to);
      if (states_[to_u].on_exit != nullptr)
        states_[to_u].on_exit(ctx, now_sec);
      EnterState(tr.to, ctx, now_sec);
    }
    RepairParallels(tr.to, lca, ctx, now_sec);
    RememberHistory();
    uint64_t from_type =
        from_state >= 0 ? states_[static_cast<uint16_t>(from_state)].type : 0;
    uint64_t to_type = states_[static_cast<uint16_t>(tr.to)].type;
    if (status_ == BrickStatus::Running)
      node_.SetStatus(status_, from_type, to_type, now_sec, reason);
    CheckTerminal(now_sec);
  }

  // What: войти в цель от LCA вниз (on_enter наружу-внутрь, спуск к листам).
  // Промежуточные узлы пути входят мелко (хук + метка, без Descend): полный
  // EnterState на них входил бы дважды — сам и через initial потомка, а на
  // параллели заодно поднимал бы чужие регионы. Полный вход — только у цели
  // (Descend раскрывает initial/history/регионы); регионы-братья параллелей
  // на пути до-входят по умолчанию; остаток чинит RepairParallels.
  // Low-level: подъём пути + направленный спуск, хуки плагина, без вербов.
  // Cost: O(глубина + регионы), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(глубина + регионы), без аллокаций.
  // Source: —
  // Since: —
  void EnterPath(int16_t to, int16_t lca, void *ctx, float now_sec) noexcept {
    const int16_t lim = static_cast<int16_t>(n_states_);
    int16_t path[kChartMaxStates]{};
    uint8_t n_path = 0;
    uint16_t guard = 0;
    for (int16_t s = to;
         s >= 0 && s < lim && s != lca && n_path < kChartMaxStates &&
         guard <= n_states_;
         s = states_[static_cast<uint16_t>(s)].parent, ++guard)
      path[n_path++] = s;
    for (uint8_t i = n_path; i > 0; --i) {
      const int16_t s = path[i - 1];
      const uint16_t depth = static_cast<uint16_t>(n_path - i);
      if (s == to) {
        EnterState(s, ctx, now_sec, depth);
        continue;
      }
      if (s < 0 || s >= lim)
        continue; // недостижимо при гардах выше; оборона вместо OOB
      const StateDesc &st = states_[static_cast<uint16_t>(s)];
      if (st.on_enter != nullptr)
        st.on_enter(ctx, now_sec);
      entered_[static_cast<uint16_t>(s)] = now_sec;
      if ((st.flags & kChartParallel) != 0 && i >= 2) {
        const int16_t next = path[i - 2]; // ребёнок на пути к цели
        for (uint16_t c = 0; c < n_states_; ++c)
          if (states_[c].parent == s && static_cast<int16_t>(c) != next)
            EnterState(static_cast<int16_t>(c), ctx, now_sec, depth + 1);
      }
    }
  }

  // What: до-вход регионов параллелей, потерянных выходом под lca (сам lca —
  // включительно: он не выходил, но его регионы под целью могли выйти).
  // Low-level: подъём цели с проверкой активных листьев, без вербов.
  // Cost: O(глубина * регионы), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(глубина * регионы), без аллокаций.
  // Source: —
  // Since: —
  void RepairParallels(int16_t to, int16_t lca, void *ctx,
                       float now_sec) noexcept {
    const int16_t lim = static_cast<int16_t>(n_states_);
    uint16_t steps = 0;
    for (int16_t s = to;
         s >= 0 && s < lim && steps <= n_states_ + 1;
         s = states_[static_cast<uint16_t>(s)].parent, ++steps) {
      if ((states_[static_cast<uint16_t>(s)].flags & kChartParallel) != 0) {
        for (uint16_t c = 0; c < n_states_; ++c)
          if (states_[c].parent == s &&
              !IsStateActive(static_cast<int16_t>(c)))
            EnterState(static_cast<int16_t>(c), ctx, now_sec, 0);
      }
      if (s == lca)
        break;
    }
  }

  // What: войти в состояние (хук, метка времени, спуск/регионы/история).
  // Глубина +1 на уровень спеки (Descend отдаёт тот же счётчик дальше):
  // цепочка композитов проходит гард depth>n_states_ целиком.
  // Low-level: рекурсия по глубине спеки, хуки плагина, без вербов.
  // Cost: O(поддерево), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поддерево), без аллокаций.
  // Source: —
  // Since: —
  void EnterState(int16_t s, void *ctx, float now_sec,
                  uint16_t depth = 0) noexcept {
    if (s < 0 || s >= static_cast<int16_t>(n_states_) || depth > n_states_)
      return; // битая спека без Validate: игнор вместо OOB/рекурсии
    const StateDesc &st = states_[static_cast<uint16_t>(s)];
    if (st.on_enter != nullptr)
      st.on_enter(ctx, now_sec);
    entered_[static_cast<uint16_t>(s)] = now_sec;
    Descend(s, ctx, now_sec, depth);
  }

  // What: спуск от уже активного состояния (initial/регионы/история/лист).
  // Low-level: рекурсия по глубине спеки, хуки плагина, без вербов.
  // Cost: O(поддерево), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поддерево), без аллокаций.
  // Source: —
  // Since: —
  void Descend(int16_t s, void *ctx, float now_sec,
               uint16_t depth = 0) noexcept {
    if (s < 0 || s >= static_cast<int16_t>(n_states_) || depth > n_states_)
      return; // битая спека без Validate: игнор вместо OOB/рекурсии
    const StateDesc &st = states_[static_cast<uint16_t>(s)];
    if ((st.flags & kChartParallel) != 0) {
      for (uint16_t c = 0; c < n_states_; ++c)
        if (states_[c].parent == s)
          EnterState(static_cast<int16_t>(c), ctx, now_sec, depth + 1);
      return;
    }
    int16_t next = -1;
    if ((st.flags & kChartHistory) != 0 && hist_[static_cast<uint16_t>(s)] >= 0)
      next = hist_[static_cast<uint16_t>(s)];
    else
      next = st.initial;
    if (next >= 0 && next < static_cast<int16_t>(n_states_)) {
      EnterState(next, ctx, now_sec, depth + 1);
      return;
    }
    if (n_active_ < kChartMaxRegions)
      active_[n_active_++] = s;
  }

  // What: запомнить прямых детей для history-предков нового конфига.
  // Low-level: подъём каждого листа, без вербов.
  // Cost: O(регионы * глубина), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(регионы * глубина), без аллокаций.
  // Source: —
  // Since: —
  void RememberHistory() noexcept {
    for (uint16_t h = 0; h < n_states_; ++h) {
      if ((states_[h].flags & kChartHistory) == 0)
        continue;
      for (uint8_t a = 0; a < n_active_; ++a) {
        int16_t leaf = active_[a];
        int16_t prev = leaf;
        const int16_t lim = static_cast<int16_t>(n_states_);
        uint16_t steps = 0;
        for (int16_t s = leaf; s >= 0 && s < lim && steps <= n_states_;
             s = states_[static_cast<uint16_t>(s)].parent, ++steps) {
          if (s == static_cast<int16_t>(h)) {
            if (prev != static_cast<int16_t>(h))
              hist_[h] = prev;
            break;
          }
          prev = s;
        }
      }
    }
  }

  // What: худшее число активных листьев под s (для Validate против капа).
  // Low-level: рекурсия по initial/детям (параллели суммируются), без вербов.
  // Cost: O(поддерево), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поддерево), без аллокаций.
  // Source: —
  // Since: —
  uint16_t MaxLeaves(int16_t s, uint16_t depth) const noexcept {
    if (s < 0 || s >= static_cast<int16_t>(n_states_) || depth > n_states_)
      return 1;
    const StateDesc &st = states_[static_cast<uint16_t>(s)];
    if ((st.flags & kChartParallel) != 0) {
      uint16_t sum = 0;
      for (uint16_t c = 0; c < n_states_; ++c)
        if (states_[c].parent == s) {
          sum += MaxLeaves(static_cast<int16_t>(c), depth + 1);
          if (sum > kChartMaxRegions)
            return sum;
        }
      return sum == 0 ? 1 : sum;
    }
    uint16_t best = 1;
    bool has_branch = false;
    if (st.initial >= 0) {
      best = MaxLeaves(st.initial, depth + 1);
      has_branch = true;
    }
    if ((st.flags & kChartHistory) != 0) {
      for (uint16_t c = 0; c < n_states_; ++c)
        if (states_[c].parent == s) {
          has_branch = true;
          const uint16_t v = MaxLeaves(static_cast<int16_t>(c), depth + 1);
          if (v > best)
            best = v;
        }
    }
    return has_branch ? best : 1;
  }

  // What: листья, добавляемые входом в to при скоупе выхода lca (lca=-1:
  // выход отовсюду, уцелевших нет): MaxLeaves(to) плюс братья по каждой
  // параллели на пути от to вверх до lca включительно (их до-входят
  // EnterPath/RepairParallels; промежуточные некомпозиты входят мелко и
  // листьев не добавляют). Оценка сверху: history берёт максимум по детям,
  // фактический вход — одного ребёнка.
  // Low-level: подъём + рекурсия MaxLeaves, без вербов.
  // Cost: O(глубина * поддерево), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(глубина * поддерево), без аллокаций.
  // Source: —
  // Since: —
  uint16_t EnterCost(int16_t to, int16_t lca) const noexcept {
    const int16_t lim = static_cast<int16_t>(n_states_);
    if (to < 0 || to >= lim || lca < -1 || lca >= lim)
      return kChartMaxRegions + 1; // битая спека: Validate и так откажет
    if (to == lca)
      return MaxLeaves(to, 0); // внешний self-loop: выход и полный вход в lca
    uint16_t cost = MaxLeaves(to, 0);
    int16_t prev = to; // ребёнок на пути к to (чьих братьев считать)
    uint16_t guard = 0;
    for (int16_t s = states_[static_cast<uint16_t>(to)].parent;
         s >= 0 && s < lim && guard <= n_states_;
         prev = s, s = states_[static_cast<uint16_t>(s)].parent, ++guard) {
      if ((states_[static_cast<uint16_t>(s)].flags & kChartParallel) != 0) {
        for (uint16_t c = 0; c < n_states_; ++c)
          if (states_[c].parent == s && static_cast<int16_t>(c) != prev) {
            cost += MaxLeaves(static_cast<int16_t>(c), 0);
            if (cost > kChartMaxRegions)
              return cost; // ранний отказ без переполнения счётчика
          }
      }
      if (s == lca)
        break;
    }
    return cost;
  }

  // What: листья, уцелевшие вне скоупа выхода lca (lca=-1: уцелевших нет).
  // Low-level: обход с обнулённым поддеревом lca, без вербов.
  // Cost: O(поддерево), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поддерево), без аллокаций.
  // Source: —
  // Since: —
  uint16_t KeepMax(int16_t scope_root, int16_t excl) const noexcept {
    if (excl < 0)
      return 0; // kAny выходит отовсюду: уцелевших нет
    return ExclLeaves(scope_root, excl, 0);
  }

  // What: худшее число активных листьев под s без поддерева excl (вклад
  // скоупа выхода обнулён). Вне скоупа — любая ветвь (initial/history или
  // цель чужого перехода), поэтому некомпозит берёт максимум по всем детям,
  // а не только initial: оценка сверху, направление безопасное для капа.
  // Low-level: рекурсия по детям (параллели суммируются), без вербов.
  // Cost: O(поддерево), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(поддерево), без аллокаций.
  // Source: —
  // Since: —
  uint16_t ExclLeaves(int16_t s, int16_t excl, uint16_t depth) const noexcept {
    if (s == excl || s < 0 || s >= static_cast<int16_t>(n_states_) ||
        depth > n_states_)
      return 0;
    const StateDesc &st = states_[static_cast<uint16_t>(s)];
    if ((st.flags & kChartParallel) != 0) {
      uint16_t sum = 0;
      for (uint16_t c = 0; c < n_states_; ++c)
        if (states_[c].parent == s) {
          sum += ExclLeaves(static_cast<int16_t>(c), excl, depth + 1);
          if (sum > kChartMaxRegions)
            return sum;
        }
      return sum;
    }
    uint16_t best = 0;
    bool has_child = false;
    for (uint16_t c = 0; c < n_states_; ++c)
      if (states_[c].parent == s) {
        has_child = true;
        const uint16_t v = ExclLeaves(static_cast<int16_t>(c), excl, depth + 1);
        if (v > best)
          best = v;
        if (best > kChartMaxRegions)
          return best;
      }
    return has_child ? best : 1;
  }

  // What: зафиксировать терминал (липкий статус + запись Node).
  // Low-level: проверка флага у единственного листа, без вербов.
  // Cost: O(1).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  void CheckTerminal(float now_sec) noexcept {
    if (status_ != BrickStatus::Running || n_active_ != 1)
      return;
    const StateDesc &st = states_[static_cast<uint16_t>(active_[0])];
    if ((st.flags & kChartTerminal) == 0)
      return;
    if ((st.flags & kChartTerminalOk) != 0) {
      status_ = BrickStatus::Success;
      node_.Complete(st.type, now_sec, st.type);
    } else {
      status_ = BrickStatus::Failure;
      node_.Fail(st.type, now_sec);
    }
  }
};

static_assert(std::is_trivially_copyable_v<StateDesc>,
              "fn::chart::StateDesc must stay trivially copyable");
static_assert(std::is_trivially_copyable_v<TransDesc>,
              "fn::chart::TransDesc must stay trivially copyable");

} // namespace chart
} // namespace fn
