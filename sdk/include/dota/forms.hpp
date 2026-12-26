#pragma once

// SAM-203 [plan_v3 B3-15: Y-07/Y-13/Y-14/Y-15/Y-16]: пять форм поверх кирпичей.
//
// Реактивность (Y-07): dota::rx::Signal/Computed уже есть; здесь Effect —
// действие, которое пересчитывается только при изменении зависимостей
// (авто-трекинг чтений dota::rx::Signal через ObserverFrame, тики версий).
// ECS (Y-16): Changed/Added/Removed — фильтры над тиками колонок
// (UpdateColumnTicks/IsChanged/ChangedRows/CountAdded/CountRemoved из
// dota/columns.hpp); система проверяет фильтр в начале и выходит, когда
// колонка не двигалась. Elm (Y-13): чистое Update(State, Msg) -> (State,
// Cmds); команды исполняет вызывающий на игровом потоке; цикл детерминирован.
// Акторы (Y-14): почтовый ящик на ключ, типизированные сообщения, обработка
// строго по одному; виртуальный актор создаётся первым сообщением.
// Графы данных (Y-15): узлы с типизированными портами (все порты несут T);
// уровни DAG показывают независимые ветви (один уровень — параллельно).
// Всё пишет общую трассу fn::Node (B3-13): каждая форма держит Node.
//
// Инварианты: header-only, без новых ABI-вербов (kCurrentApiVersion не
// тронута); CRT-free (фиксированные массивы, без STL-контейнеров с дефолтным
// аллокатором, без исключений и RTTI, без пользовательских макросов);
// состояние только в экземпляре (выгрузка уносит всё, без глобалок).

#include "dota/columns.hpp"
#include "dota/rx.hpp"
#include "dota/services.hpp"
#include "fn/bricks.hpp"
#include "fn/crt.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>
#include <utility>

namespace dota {

// Фильтр изменённых строк колонки Col (plan_v3 Y-16: Changed<T>).
// Col — дескриптор вида Column<&Unit::Hp> (объявленный доступ систем
// пишется как fn::Read<Column<...>>, проверка — вызовом Any/Rows).
template <typename Col> struct Changed {
  static constexpr ColumnId kColumn = Col::kColumn;
  static_assert(Col::kInSnapshot,
                "dota::Changed: column is not in the snapshot "
                "(verb-backed fields need the game thread)");

  // What: true, когда хотя бы одна строка колонки изменилась после since_tick.
  // Low-level: линейный проход с IsChanged по tick-таблице, без вербов.
  // Cost: O(rows), без аллокаций.
  // Thread: любой; таблица и число строк — от вызывающего.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(rows), без аллокаций.
  // Source: —
  // Since: —
  static bool Any(uint32_t since_tick,
                  std::span<const uint32_t> cell_ticks,
                  size_t rows) noexcept {
    for (size_t i = 0; i < rows; ++i) {
      if (IsChanged(kColumn, i, since_tick, cell_ticks, rows))
        return true;
    }
    return false;
  }

  // What: строки колонки, изменившиеся после since_tick, по возрастанию.
  // Low-level: ChangedRows по tick-таблице, без вербов.
  // Cost: O(rows), пишет не больше out.size() индексов.
  // Thread: любой; таблица и число строк — от вызывающего.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(rows), пишет не больше out.size() индексов.
  // Source: —
  // Since: —
  static size_t Rows(uint32_t since_tick,
                     std::span<const uint32_t> cell_ticks, size_t rows,
                     std::span<uint32_t> out) noexcept {
    return ChangedRows(kColumn, since_tick, cell_ticks, rows, out);
  }
};

// Фильтр добавленных строк (plan_v3 Y-16: Added<T>). Col фиксирует написание
// колонки (один спеллинг на Changed/Added/Removed) и обязан лежать в
// снапшоте: Added<Armor> не компилируется, как и Changed<Armor>.
template <typename Col> struct Added {
  static_assert(Col::kInSnapshot,
                "dota::Added: column is not in the snapshot "
                "(verb-backed fields need the game thread)");

  // What: строки cur, чьих handle нет в prev (появились/сдвинулись внутрь).
  // Low-level: CountAdded по handle-идентичности, без вербов.
  // Cost: O(prev.rows * cur.rows) сравнений, пишет не больше out.size().
  // Thread: любой; виды должны пережить вызов.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(prev.rows * cur.rows) сравнений, пишет не больше out.size().
  // Source: —
  // Since: —
  static size_t Rows(const SoAEntityView &prev, const SoAEntityView &cur,
                     std::span<uint32_t> out) noexcept {
    return CountAdded(prev, cur, out);
  }
};

// Фильтр удалённых строк (plan_v3 Y-16: Removed<T>). Col — как в Added:
// только колонка из снапшота, иначе неверный спеллинг виден на сборке.
template <typename Col> struct Removed {
  static_assert(Col::kInSnapshot,
                "dota::Removed: column is not in the snapshot "
                "(verb-backed fields need the game thread)");

  // What: строки prev, чьих handle нет в cur (индексы относятся к prev).
  // Low-level: CountRemoved по handle-идентичности, без вербов.
  // Cost: O(prev.rows * cur.rows) сравнений, пишет не больше out.size().
  // Thread: любой; виды должны пережить вызов.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(prev.rows * cur.rows) сравнений, пишет не больше out.size().
  // Source: —
  // Since: —
  static size_t Rows(const SoAEntityView &prev, const SoAEntityView &cur,
                     std::span<uint32_t> out) noexcept {
    return CountRemoved(prev, cur, out);
  }
};

namespace forms {

// Реактивное действие (plan_v3 Y-07: Effect). Тело читает dota::rx::Signal;
// зависимости собираются автоматически при первом Poll и перепроверяются
// по тикам версий: тело бежит только на грязных зависимостях. Эффекты
// выполняются в фазе действий тика, поэтому порядок предсказуем (R-03).
// Тело обязано не писать сигналы, которые само читает (иначе каждый Poll
// видит собственную запись грязной); fn::Signal явно не трекается —
// читайте dota::rx::Signal внутри Effect. Зависимостей трекается не больше
// 16 (кап ObserverFrame в dota/rx.hpp): тело, читающее больше 16 сигналов,
// не перезапустится при изменении 17-го и далее — держите эффекты узкими.
template <typename Fn> class Effect {
public:
  // What: действие с именем-хэшем для трассы (стартовый статус Idle).
  // Low-level: поля, без вербов.
  // Cost: одна копия Fn; без аллокаций и блокировок.
  // Thread: owning thread (обычно игровой тик, фаза действий).
  explicit Effect(Fn fn, uint64_t name = 0) noexcept(
      std::is_nothrow_move_constructible_v<Fn>)
      : body_(static_cast<Fn &&>(fn)), node_(name) {}

  Effect(const Effect &) = delete;
  Effect &operator=(const Effect &) = delete;
  Effect(Effect &&) = delete;
  Effect &operator=(Effect &&) = delete;

  // What: выполнить тело, если зависимости грязные (первый Poll — всегда).
  // Low-level: проверка ObserverFrame, затем один вызов тела; запись в Node.
  // Cost: O(зависимостей) когда чисто; цена тела на грязи; без аллокаций.
  // Thread: owning thread; тело бежит инлайн на вызывающем.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(зависимостей) когда чисто; цена тела на грязи; без аллокаций.
  // Source: —
  // Since: —
  bool Poll() {
    if (primed_ && !deps_.IsAnyDirty())
      return false;
    rx::detail_rx::ObserverFrame frame{};
    frame.parent = rx::detail_rx::g_ActiveObserver;
    rx::detail_rx::g_ActiveObserver = &frame;
    body_();
    rx::detail_rx::g_ActiveObserver = frame.parent;
    deps_ = frame;
    deps_.parent = nullptr;
    primed_ = true;
    ++runs_;
    node_.SetStatus(fn::BrickStatus::Success, 0,
                    static_cast<uint64_t>(runs_), 0.0f, 0);
    return true;
  }

  // What: сколько раз тело реально выполнялось.
  // Low-level: чтение счётчика, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  size_t Runs() const noexcept { return runs_; }

  // What: число записей в кольце трассы узла (не больше kTraceCap).
  // Low-level: чтение счётчика узла, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint8_t TraceSize() const noexcept { return node_.TraceSize(); }

  // What: всего записей за жизнь узла (кольцо хранит последние).
  // Low-level: чтение счётчика узла, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }

private:
  Fn body_;
  fn::Node node_;
  rx::detail_rx::ObserverFrame deps_{};
  size_t runs_ = 0;
  bool primed_ = false;
};

// Чистое обновление в стиле Elm (plan_v3 Y-13):
// Update(State, Msg) -> (State, Cmds) без побочных эффектов. Ядро (вызывающий)
// исполняет команды на игровом потоке через Execute; то же Update без
// изменений запускается в ветвях мира W. Цикл детерминирован: та же
// последовательность сообщений даёт те же состояния и команды.
template <typename State, typename Msg, typename Cmd, size_t kMaxCmds = 8>
class Elm {
public:
  static_assert(kMaxCmds > 0, "forms::Elm: command buffer must hold >= 1");
  static_assert(std::is_trivially_copyable_v<State>,
                "forms::Elm: State must stay trivially copyable");
  static_assert(std::is_trivially_copyable_v<Msg>,
                "forms::Elm: Msg must stay trivially copyable");
  static_assert(std::is_trivially_copyable_v<Cmd>,
                "forms::Elm: Cmd must stay trivially copyable");

  // What: чистая функция обновления (заполняет до cap команд, n — сколько).
  // Low-level: указатель, без вербов (внутри — только чтение аргументов).
  // Cost: нет.
  // Thread: любая (ветвь мира или игровой поток); побочных эффектов нет.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  using UpdateFn = State (*)(const State &, const Msg &, Cmd *, size_t,
                             size_t *) noexcept;

  // What: Elm с начальным состоянием и чистой функцией обновления.
  // Low-level: поля, без вербов.
  // Cost: одна копия State; без аллокаций и блокировок.
  // Thread: owning thread.
  explicit Elm(State init, UpdateFn update, uint64_t name = 0) noexcept
      : state_(init), update_(update), node_(name) {}

  Elm(const Elm &) = delete;
  Elm &operator=(const Elm &) = delete;
  Elm(Elm &&) = delete;
  Elm &operator=(Elm &&) = delete;

  // What: применить сообщение: новое состояние + команды этого шага.
  // Low-level: один вызов Update, копии команд в слот; запись в Node.
  // Cost: цена Update + O(cmds) копий; без аллокаций.
  // Thread: ветвь мира или игровой поток (команды исполняются позже).
  // Update обязано вернуть n <= kMaxCmds; превышение упирается в FN_ASSERT
  // (с clamp как страховкой) и видно в трассу через счётчик команд ниже.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — цена Update + O(cmds) копий; без аллокаций.
  // Source: —
  // Since: —
  bool Dispatch(const Msg &msg) {
    FN_ASSERT(update_ != nullptr, "forms::Elm: null update");
    if (update_ == nullptr)
      return false;
    Cmd tmp[kMaxCmds]{};
    size_t n = 0;
    const State next = update_(state_, msg, tmp, kMaxCmds, &n);
    FN_ASSERT(n <= kMaxCmds, "forms::Elm: update emitted more cmds than cap");
    if (n > kMaxCmds)
      n = kMaxCmds;
    state_ = next;
    for (size_t i = 0; i < n; ++i)
      cmds_[i] = tmp[i];
    n_cmds_ = n;
    ++seq_;
    node_.SetStatus(fn::BrickStatus::Success,
                    static_cast<uint64_t>(seq_),
                    static_cast<uint64_t>(n_cmds_), 0.0f, 0);
    return true;
  }

  // What: исполнить команды последнего шага на игровом потоке и сбросить их.
  // Low-level: копия команд в локальный слот, по одному вызову exec,
  // без вербов сверх exec. Реентрантность: exec может вызвать Dispatch
  // (обратная связь Cmd→Msg) — цикл идёт по копии, а сброс касается только
  // команд этого шага (свежие от рекурсивного Dispatch остаются в слоте);
  // вложенный Execute во время обхода — занято, возвращает 0 как в Pump.
  // Cost: O(cmds) копий + O(cmds) вызовов exec; без аллокаций.
  // Thread: игровой поток (только здесь команды касаются мира).
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Costly — O(cmds) копий + O(cmds) вызовов exec; без аллокаций.
  // Source: —
  // Since: —
  template <typename Exec> size_t Execute(Exec &&exec) {
    if (busy_)
      return 0;
    const size_t n = n_cmds_;
    const uint32_t seq0 = seq_;
    Cmd pending[kMaxCmds]{};
    for (size_t i = 0; i < n; ++i)
      pending[i] = cmds_[i];
    busy_ = true;
    for (size_t i = 0; i < n; ++i)
      exec(pending[i]);
    busy_ = false;
    if (seq_ == seq0)
      n_cmds_ = 0;
    return n;
  }

  // What: текущее состояние (читать после Dispatch для табличных тестов).
  // Low-level: чтение поля, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  const State &Get() const noexcept { return state_; }

  // What: команды последнего шага (до Execute).
  // Low-level: вид на слот, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  std::span<const Cmd> Cmds() const noexcept {
    return std::span<const Cmd>(cmds_, n_cmds_);
  }

  // What: порядковый номер последнего шага (детерминизм на записи).
  // Low-level: чтение счётчика, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t Seq() const noexcept { return seq_; }

  // What: число записей в кольце трассы узла (не больше kTraceCap).
  // Low-level: чтение счётчика узла, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint8_t TraceSize() const noexcept { return node_.TraceSize(); }

  // What: всего записей за жизнь узла (кольцо хранит последние).
  // Low-level: чтение счётчика узла, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }

private:
  State state_{};
  UpdateFn update_ = nullptr;
  fn::Node node_;
  Cmd cmds_[kMaxCmds]{};
  size_t n_cmds_ = 0;
  uint32_t seq_ = 0;
  bool busy_ = false;
};

// Акторы с почтовым ящиком на ключ (plan_v3 Y-14). Сообщения типизированы
// (Msg), обработка строго по одному: Pump идёт последовательно по слотам,
// реентрантный Pump внутри обработчика возвращает 0 (занято). Виртуальный
// актор создаётся первым Send (слот по ключу, как в Orleans) и освобождается
// явным Release; обработчик один на таблицу (состояние — в Msg/Key или
// снаружи, таблица потоконебезопасна по дизайну — порядок задаёт владелец).
template <typename Key, typename Msg, typename Handler, size_t kSlots = 8,
          size_t kBox = 8>
class ActorTable {
public:
  static_assert(kSlots > 0, "forms::ActorTable: need >= 1 slot");
  static_assert(kBox > 0, "forms::ActorTable: mailbox must hold >= 1");
  static_assert(std::is_trivially_copyable_v<Key>,
                "forms::ActorTable: Key must stay trivially copyable");
  static_assert(std::is_trivially_copyable_v<Msg>,
                "forms::ActorTable: Msg must stay trivially copyable");
  static_assert(std::is_invocable_v<Handler, const Key &, const Msg &>,
                "forms::ActorTable: handler must be (const Key&, const Msg&)");

  // What: таблица акторов с обработчиком и именем-хэшем для трассы.
  // Low-level: поля, без вербов.
  // Cost: одна копия Handler; без аллокаций и блокировок.
  // Thread: owning thread (обычно игровой).
  explicit ActorTable(Handler handler, uint64_t name = 0) noexcept(
      std::is_nothrow_move_constructible_v<Handler>)
      : handler_(static_cast<Handler &&>(handler)), node_(name) {}

  ActorTable(const ActorTable &) = delete;
  ActorTable &operator=(const ActorTable &) = delete;
  ActorTable(ActorTable &&) = delete;
  ActorTable &operator=(ActorTable &&) = delete;

  // What: положить сообщение актору key (первое сообщение создаёт слот).
  // Low-level: линейный поиск слота + Mailbox::TryPush, без вербов.
  // Cost: O(kSlots) сравнений + O(1) push; без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(kSlots) сравнений + O(1) push; без аллокаций.
  // Source: —
  // Since: —
  bool Send(const Key &key, const Msg &msg) {
    for (size_t i = 0; i < kSlots; ++i) {
      if (slots_[i].occupied && slots_[i].key == key) {
        if (!slots_[i].box.TryPush(msg)) {
          ++dropped_;
          return false;
        }
        return true;
      }
    }
    for (size_t i = 0; i < kSlots; ++i) {
      if (!slots_[i].occupied) {
        slots_[i].occupied = true;
        slots_[i].key = key;
        if (!slots_[i].box.TryPush(msg)) {
          ++dropped_;
          return false;
        }
        return true;
      }
    }
    ++dropped_;
    return false;
  }

  // What: освободить слот key вместе с непрочитанной почтой.
  // Low-level: сброс флага и очереди, без вербов.
  // Cost: O(kSlots); без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(kSlots); без аллокаций.
  // Source: —
  // Since: —
  bool Release(const Key &key) noexcept {
    for (size_t i = 0; i < kSlots; ++i) {
      if (slots_[i].occupied && slots_[i].key == key) {
        slots_[i].occupied = false;
        slots_[i].box.Clear();
        return true;
      }
    }
    return false;
  }

  // What: обработать до max_messages сообщений, строго по одному.
  // Low-level: цикл по слотам, по одному TryPop + вызов обработчика; запись
  // в Node на каждое обработанное. Реентрантный вызов (busy) — 0 без входа.
  // Cost: O(сообщений * kSlots); без аллокаций и блокировок.
  // Thread: owning thread; обработчик бежит инлайн на вызывающем.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(сообщений * kSlots); без аллокаций и блокировок.
  // Source: —
  // Since: —
  size_t Pump(size_t max_messages) {
    if (busy_)
      return 0;
    size_t done = 0;
    while (done < max_messages) {
      bool any = false;
      for (size_t s = 0; s < kSlots && done < max_messages; ++s) {
        if (!slots_[s].occupied)
          continue;
        Msg m{};
        if (!slots_[s].box.TryPop(m))
          continue;
        any = true;
        busy_ = true;
        handler_(slots_[s].key, m);
        busy_ = false;
        ++done;
        ++handled_;
        node_.SetStatus(fn::BrickStatus::Success,
                        static_cast<uint64_t>(s),
                        static_cast<uint64_t>(handled_), 0.0f, 0);
      }
      if (!any)
        break;
    }
    return done;
  }

  // What: непрочитанные сообщения во всех слотах.
  // Low-level: сумма Size, без вербов.
  // Cost: O(kSlots).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(kSlots).
  // Source: —
  // Since: —
  size_t Pending() const noexcept {
    size_t n = 0;
    for (size_t i = 0; i < kSlots; ++i) {
      if (slots_[i].occupied)
        n += slots_[i].box.Size();
    }
    return n;
  }

  // What: сколько сообщений реально обработано.
  // Low-level: чтение счётчика, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  size_t Handled() const noexcept { return handled_; }

  // What: сколько Send отброшено (ящик полон или нет слотов).
  // Low-level: чтение счётчика, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  size_t Dropped() const noexcept { return dropped_; }

  // What: идёт ли обработка прямо сейчас (реентрантность запрещена).
  // Low-level: чтение флага, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  bool Busy() const noexcept { return busy_; }

  // What: число записей в кольце трассы узла (не больше kTraceCap).
  // Low-level: чтение счётчика узла, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint8_t TraceSize() const noexcept { return node_.TraceSize(); }

  // What: всего записей за жизнь узла (кольцо хранит последние).
  // Low-level: чтение счётчика узла, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }

private:
  struct Slot {
    Key key{};
    svc::Mailbox<Msg, kBox> box{};
    bool occupied = false;
  };
  Slot slots_[kSlots]{};
  Handler handler_;
  fn::Node node_;
  size_t handled_ = 0;
  size_t dropped_ = 0;
  bool busy_ = false;
};

// Граф данных (plan_v3 Y-15): узлы с типизированными портами — все порты
// несут один T (гетерогенный конвейер — структурой T или отдельными
// графами; дизайн осознанно мономорфный ради CRT-free фиксированных
// массивов). Рёбра только на более ранние индексы (DAG по построению, без
// поиска циклов). Пересчитываются только грязные узлы (тики версий, как в
// Computed). Узлы одного уровня независимы (вход строго ниже по уровню) —
// хост параллелит уровень на воркерах; пачку уровня отдаёт NodesAtLevel,
// Run идёт по уровням тем же порядком.
template <typename T, size_t kMaxNodes = 8, size_t kMaxInputs = 4>
class DataGraph {
public:
  static_assert(kMaxNodes > 0, "forms::DataGraph: need >= 1 node");
  static_assert(kMaxInputs > 0, "forms::DataGraph: need >= 1 input");
  static_assert(std::is_trivially_copyable_v<T>,
                "forms::DataGraph: T must stay trivially copyable");

  // What: нет узла (возврат Add при переполнении/плохих рёбрах).
  // Low-level: константа.
  // Cost: нет.
  // Thread: any.
  static constexpr size_t kBad = static_cast<size_t>(-1);

  // What: функция узла (входы — значения портов по порядку рёбер).
  // Low-level: указатель, без вербов (внутри — чистая арифметика).
  // Cost: нет.
  // Thread: воркер хоста или вызывающий (зависимостей вне входов нет).
  using EvalFn = T (*)(const T *, size_t) noexcept;

  // What: пустой граф с именем-хэшем для трассы.
  // Low-level: поля, без вербов.
  // Cost: нет аллокаций и блокировок.
  // Thread: owning thread.
  explicit DataGraph(uint64_t name = 0) noexcept : node_(name) {}

  DataGraph(const DataGraph &) = delete;
  DataGraph &operator=(const DataGraph &) = delete;
  DataGraph(DataGraph &&) = delete;
  DataGraph &operator=(DataGraph &&) = delete;

  // What: узел-источник (уровень 0, значение задаёт SetSource).
  // Low-level: append в фиксированный массив, без вербов.
  // Cost: O(1); без аллокаций.
  // Thread: owning thread (построение до первого Run).
  size_t AddSource(T initial = T{}) noexcept {
    if (n_ >= kMaxNodes)
      return kBad;
    Node &nd = nodes_[n_];
    nd.value = initial;
    nd.seen[0] = 0;
    nd.n_inputs = 0;
    nd.eval = nullptr;
    nd.level = 0;
    nd.is_source = true;
    return n_++;
  }

  // What: вычислимый узел над более ранними индексами (DAG по построению).
  // Low-level: append + уровень 1 + max(уровни входов), без вербов.
  // Пустой узел (n_inputs == 0) и уровень глубже 255 отклоняются через kBad:
  // узел без входов никогда не грязнеет, а уровень — uint8_t.
  // Cost: O(входов); без аллокаций.
  // Thread: owning thread (построение до первого Run).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(входов); без аллокаций.
  // Source: —
  // Since: —
  size_t AddNode(EvalFn eval, const size_t *inputs, size_t n_inputs) {
    FN_ASSERT(eval != nullptr, "forms::DataGraph: null eval");
    if (eval == nullptr || n_ >= kMaxNodes || inputs == nullptr ||
        n_inputs == 0 || n_inputs > kMaxInputs)
      return kBad;
    uint8_t top = 0;
    for (size_t k = 0; k < n_inputs; ++k) {
      if (inputs[k] >= n_)
        return kBad;
      if (nodes_[inputs[k]].level > top)
        top = nodes_[inputs[k]].level;
    }
    if (top == static_cast<uint8_t>(255))
      return kBad; // top + 1 обернулся бы в 0 и сломал порядок уровней
    Node &nd = nodes_[n_];
    nd.eval = eval;
    nd.n_inputs = n_inputs;
    for (size_t k = 0; k < n_inputs; ++k) {
      nd.inputs[k] = inputs[k];
      nd.seen[k] = 0;
    }
    nd.level = static_cast<uint8_t>(top + 1);
    nd.is_source = false;
    if (max_level_ < nd.level)
      max_level_ = nd.level;
    return n_++;
  }

  // What: новое значение источника (грязнит зависимых к следующему Run).
  // Low-level: сравнение, копия и бамп версии, без вербов.
  // Cost: O(1); без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1); без аллокаций.
  // Source: —
  // Since: —
  bool SetSource(size_t idx, T v) {
    if (idx >= n_ || !nodes_[idx].is_source)
      return false;
    if constexpr (requires(const T &a, const T &b) {
                    static_cast<bool>(a == b);
                  }) {
      if (static_cast<bool>(nodes_[idx].value == v))
        return false;
    }
    nodes_[idx].value = v;
    ++nodes_[idx].version;
    return true;
  }

  // What: пересчитать грязные узлы по уровням (независимые — пачкой уровня).
  // Low-level: проход по индексам (индексы растут с уровнем), один вызов
  // eval на грязный узел; запись в Node на каждый пересчёт. Счётчик уровня
  // широкий (uint32_t): при max_level_ == 255 цикл 0..255 завершается, а не
  // зацикливается как на uint8_t.
  // Cost: O(узлов * входов) + цена eval грязных; без аллокаций.
  // Thread: owning thread (уровни независимы — хост может распараллелить).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(узлов * входов) + цена eval грязных; без аллокаций.
  // Source: —
  // Since: —
  size_t Run() {
    size_t did = 0;
    for (uint32_t lv = 0; lv <= static_cast<uint32_t>(max_level_); ++lv) {
      for (size_t i = 0; i < n_; ++i) {
        Node &nd = nodes_[i];
        if (nd.is_source || nd.level != lv)
          continue;
        bool dirty = false;
        for (size_t k = 0; k < nd.n_inputs; ++k) {
          if (nodes_[nd.inputs[k]].version != nd.seen[k]) {
            dirty = true;
            break;
          }
        }
        if (!dirty)
          continue;
        T in[kMaxInputs]{};
        for (size_t k = 0; k < nd.n_inputs; ++k)
          in[k] = nodes_[nd.inputs[k]].value;
        nd.value = nd.eval(in, nd.n_inputs);
        ++nd.version;
        for (size_t k = 0; k < nd.n_inputs; ++k)
          nd.seen[k] = nodes_[nd.inputs[k]].version;
        ++did;
        ++recomputed_;
        node_.SetStatus(fn::BrickStatus::Success,
                        static_cast<uint64_t>(i),
                        static_cast<uint64_t>(nd.version), 0.0f, 0);
      }
    }
    return did;
  }

  // What: текущее значение узла (источника или вычисленного).
  // Low-level: чтение поля, без вербов; чужой индекс (включая kBad после
  // неудачного Add) упирается в FN_ASSERT, как TraceAt в fn::Node.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  const T &Value(size_t idx) const noexcept {
    FN_ASSERT(idx < n_, "forms::DataGraph: node index out of range");
    return nodes_[idx].value;
  }

  // What: уровень узла в DAG (источники — 0; один уровень — параллельно).
  // Low-level: чтение поля, без вербов; чужой индекс — FN_ASSERT.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint8_t LevelOf(size_t idx) const noexcept {
    FN_ASSERT(idx < n_, "forms::DataGraph: node index out of range");
    return nodes_[idx].level;
  }

  // What: индексы вычислимых узлов уровня level (пачка для хостовой
  // параллелизации; источники пропускаются — у них нет eval).
  // Low-level: линейный проход, пишет не больше out.size().
  // Cost: O(узлов), без аллокаций.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(узлов), без аллокаций.
  // Source: —
  // Since: —
  size_t NodesAtLevel(uint8_t level, std::span<size_t> out) const noexcept {
    size_t w = 0;
    for (size_t i = 0; i < n_ && w < out.size(); ++i) {
      if (!nodes_[i].is_source && nodes_[i].level == level)
        out[w++] = i;
    }
    return w;
  }

  // What: максимальный уровень графа (число пачек минус один).
  // Low-level: чтение поля, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint8_t MaxLevel() const noexcept { return max_level_; }

  // What: число узлов в графе.
  // Low-level: чтение счётчика, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  size_t Size() const noexcept { return n_; }

  // What: сколько пересчётов выполнено за жизнь графа.
  // Low-level: чтение счётчика, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  size_t Recomputed() const noexcept { return recomputed_; }

  // What: число записей в кольце трассы узла (не больше kTraceCap).
  // Low-level: чтение счётчика узла, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint8_t TraceSize() const noexcept { return node_.TraceSize(); }

  // What: всего записей за жизнь узла (кольцо хранит последние).
  // Low-level: чтение счётчика узла, без вербов.
  // Cost: нет.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: нет.
  // Source: —
  // Since: —
  uint32_t TraceTotal() const noexcept { return node_.TraceTotal(); }

private:
  struct Node {
    T value{};
    uint64_t version = 1;
    uint64_t seen[kMaxInputs]{};
    size_t inputs[kMaxInputs]{};
    size_t n_inputs = 0;
    EvalFn eval = nullptr;
    uint8_t level = 0;
    bool is_source = false;
  };
  Node nodes_[kMaxNodes]{};
  size_t n_ = 0;
  uint8_t max_level_ = 0;
  fn::Node node_;
  size_t recomputed_ = 0;
};

} // namespace forms
} // namespace dota
