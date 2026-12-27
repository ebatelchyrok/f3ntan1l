#pragma once

// SAM-201 (plan_v3 A-04, A-05, A-06, M-02): приказы как глаголы.
//
// Три слоя над одной схемой (расхождение слоёв исключено: вид цели везде
// выводится из traits::TargetOfAbility / TargetOfItem поверх db-спеки):
//   глаголы  Live<T>::Cast<A>/Use<I>/MoveTo/... — одна строка поверх билдера;
//   билдеры  Order()/CastDraft<K> с состояниями в типе (Target для способности
//            без цели — ошибка компиляции, Build возвращает Result);
//   данные   dota::Send(OrderSpec{...}) — немедленная отправка.
//
// V1 без новых ABI-вербов (таблица не тронута, версия не бампится):
// отправка идёт через Orders_SubmitTagged, Acked означает следующий паблиш
// (тот же смысл, что у WaitAck), Started/Done движутся хуками Note* — шов,
// куда встанут персональные ack-вербы, когда появятся в таблице. Транспорт V1
// подтверждает только паблиш, поэтому ожидание стадии ограничено: без прогресса
// за kMaxStageWaitTicks тиков оно завершается Err(Timeout), а не висит вечно.

#include "dota/ability_traits.hpp"
#include "dota/entities.hpp"
#include "dota/live.hpp"
#include "dota/orders.hpp"
#include "fn/exec.hpp"

#include <cstdint>
#include <optional>
#include <type_traits>
#include <utility>

namespace dota {

// Ticket states (задача SAM-201): Queued (в конвейере, ещё не отправлен),
// Sent (ушёл в движок), Acked (движок принял), Started (каст начался),
// Done (эффект применён / приказ завершён), Failed (отклонён, см. Reason),
// Replaced (перебит приказом с большим приоритетом).
enum class TicketState : uint8_t {
  Queued = 0,
  Sent,
  Acked,
  Started,
  Done,
  Failed,
  Replaced,
};

// What: human-readable text for the ticket state (static string, never null).
// Low-level: pure switch, no host verbs.
// Cost: no allocations, no locks, constexpr.
// Thread: any thread, any tick phase.
// Unit: —
// Thread level: Any
// Phase: any thread, any tick phase.
// Price: Cheap — no allocations, no locks, constexpr.
// Source: —
// Since: —
constexpr const char *Describe(TicketState s) noexcept {
  switch (s) {
  case TicketState::Queued: return "queued";
  case TicketState::Sent: return "sent";
  case TicketState::Acked: return "acked";
  case TicketState::Started: return "started";
  case TicketState::Done: return "done";
  case TicketState::Failed: return "failed";
  case TicketState::Replaced: return "replaced";
  }
  return "unknown TicketState";
}

namespace detail_ticket {

// What: linear rank of a progressing state (Failed/Replaced are terminal).
// Low-level: pure over the enumerator, no host verbs.
// Cost: none, constexpr.
// Thread: any.
constexpr int StateRank(TicketState s) noexcept {
  switch (s) {
  case TicketState::Queued: return 0;
  case TicketState::Sent: return 1;
  case TicketState::Acked: return 2;
  case TicketState::Started: return 3;
  case TicketState::Done: return 4;
  case TicketState::Failed:
  case TicketState::Replaced: return -1;
  }
  return -1;
}

} // namespace detail_ticket

// Порог просрочки подтверждения M-03: Acked ждут три медианы задержки
// (оценка — LatencyEstimator в dota/order_pipeline.hpp), дальше — NoAck.
inline constexpr float kNoAckOverdueFactor = 3.0f;

// Designated-init данные приказа (третий слой): те же поля, что у
// orders::detail_orders::Order, плюс ключ идемпотентности (key уходит в транспорт
// как tag_hash) и локальные метки origin/channel (M-02/M-04: в транспорт V1
// не уходят, см. ToBuilder — только диагностика и подсказки планировщику).
struct OrderSpec {
  Enum::UnitOrder kind = Enum::UnitOrder::None;
  CEntity issuer{};
  CEntity target{};
  fn::Option<WorldPos> pos{};
  fn::Option<WorldPos> direction{};
  CAbility ability{};
  int32_t num = 0;
  bool queue = false;
  Enum::OrderPriority priority = Enum::OrderPriority::StandardCast;
  Duration dedup = Duration{0.05f};
  Hash32 key = 0;
  Hash32 origin = 0;

  // What: проверка спеки и сборка orders::detail_orders::Order для отправки.
  // Локальные метки origin/channel в заявку не переносятся (у транспорта V1
  // нет их полей) — молча, но задокументировано в Ticket::Origin/Channel.
  // Low-level: та же таблица RequiredArgs, что у orders::SubmitWithTag.
  // Cost: сканы дескрипторов, без аллокаций и локов.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — сканы дескрипторов, без аллокаций и локов.
  // Source: —
  // Since: —
  fn::Result<orders::detail_orders::Order, orders::OrderError> ToBuilder() const noexcept {
    using orders::OrderError;
    if (kind == Enum::UnitOrder::None)
      return fn::Result<orders::detail_orders::Order, OrderError>::MakeErr(OrderError::BadOrder);
    if (!issuer.IsValid())
      return fn::Result<orders::detail_orders::Order, OrderError>::MakeErr(OrderError::BadIssuer);
    const uint8_t args = orders::RequiredArgs(kind);
    if (args == 0xFFu)
      return fn::Result<orders::detail_orders::Order, OrderError>::MakeErr(OrderError::BadOrder);
    if (orders::detail_orders::PublishesTarget(args) && !target.IsValid())
      return fn::Result<orders::detail_orders::Order, OrderError>::MakeErr(OrderError::BadTarget);
    if (orders::detail_orders::PublishesAbility(args) && !ability.IsValid())
      return fn::Result<orders::detail_orders::Order, OrderError>::MakeErr(OrderError::BadAbility);
    if (orders::detail_orders::PublishesPosition(args) && !pos.HasValue())
      return fn::Result<orders::detail_orders::Order, OrderError>::MakeErr(OrderError::BadPosition);
    if (orders::detail_orders::PublishesDirection(args) && !direction.HasValue())
      return fn::Result<orders::detail_orders::Order, OrderError>::MakeErr(OrderError::BadDirection);
    // Контекстно-свободный префикс нормализации (тот же fail-closed, что в
    // NormalizeOrder конвейера): нефинитные координаты — не спека, отказ до
    // транспорта. Поэтому EnsureSent/деструктор никогда не отправляют NaN/Inf
    // даже в обход полного конвейера (дедуп/звенья/права — только через
    // RunOrderPipeline с контекстом хоста).
    if (orders::detail_orders::PublishesPosition(args) && pos.HasValue()) {
      if (!orders::detail_orders::IsFinitePos(*pos))
        return fn::Result<orders::detail_orders::Order, OrderError>::MakeErr(
            OrderError::BadPosition);
    }
    if (orders::detail_orders::PublishesDirection(args) &&
        direction.HasValue()) {
      if (!orders::detail_orders::IsFinitePos(*direction))
        return fn::Result<orders::detail_orders::Order, OrderError>::MakeErr(
            OrderError::BadDirection);
    }
    orders::detail_orders::Order b{};
    b.order = kind;
    b.issuer = issuer;
    b.target = target;
    b.pos = pos.HasValue() ? std::optional<WorldPos>{*pos} : std::optional<WorldPos>{};
    b.direction = direction.HasValue() ? std::optional<WorldPos>{*direction}
                                       : std::optional<WorldPos>{};
    b.ability = ability;
    b.num = num;
    b.priority = priority;
    b.dedup_window = dedup;
    b.queue = queue;
    return fn::Result<orders::detail_orders::Order, OrderError>::MakeOk(b);
  }
};

class Ticket;

// What: ожидание стадии тикета (возврат Acked/Started/Done/Until).
// Low-level: GameTick-перепроверка до стадии, терминального состояния или
// капа kMaxStageWaitTicks (дальше — Err(Timeout), вечного ожидания нет).
// Cost: ноль до постановки; диспетч на тик до готовности.
// Thread: ожидание — игровой тик; тикет живёт дольше ожидания (borrow: тикет
// обязан пережить все свои ожидания; ожидание по moved-from тикету — сразу
// Err(Internal), а не мнимое Ok(Done)).
struct TicketStage : fn::exec::detail::SenderTag {
  // What: кап ожидания стадии в тиках (дальше — Err(Timeout), см. Op::Dispatch).
  // Low-level: константа; ~20 секунд при 30 Гц — с запасом дольше любого ченнелинга.
  // Cost: ноль.
  // Thread: any.
  static constexpr uint32_t kMaxStageWaitTicks = 600;
  using value_type = fn::Result<TicketState, orders::OrderError>;
  using error_type = fn::exec::ExecError;
  static constexpr bool kNeedsMainTick = true;

  Ticket *ticket = nullptr;
  TicketState want = TicketState::Done;

  // What: построить ожидание стадии (только из методов Ticket).
  // Low-level: поля, без вербов.
  // Cost: ноль.
  // Thread: any.
  constexpr TicketStage() noexcept = default;
  // What: построить ожидание стадии тикета.
  // Low-level: поля, без вербов.
  // Cost: ноль.
  // Thread: any.
  constexpr TicketStage(Ticket *t, TicketState w) noexcept : ticket(t), want(w) {}

  template <typename Rcvr> struct Op {
    Ticket *ticket = nullptr;
    TicketState want = TicketState::Done;
    uint32_t spins = 0;
    Rcvr rcvr;

    // What: построить операцию ожидания стадии.
    // Low-level: поля, без вербов.
    // Cost: ноль.
    // Thread: игровой.
    Op(Ticket *t, TicketState w, Rcvr r) noexcept
        : ticket(t), want(w), rcvr(std::move(r)) {}

    Op(const Op &) = delete;
    Op &operator=(const Op &) = delete;
    Op(Op &&) = delete;
    Op &operator=(Op &&) = delete;

    // What: отправить тикет при нужде и встать на GameTick.
    // Low-level: Ticket::EnsureSent + GameTick().Enqueue, без вербов сверх.
    // Cost: O(1) + отправка при первом старте.
    // Thread: игровой.
    void Start() noexcept;

    // What: GameTick-диспетч: готовность, провал, кап или перепроверка на тик.
    // Low-level: чтение TicketState; Acked на первом диспетче после Sent
    // (семантика V1 как у WaitAck: паблиш = движок применил) при любом want
    // не ниже Acked; без прогресса за kMaxStageWaitTicks — Err(Timeout).
    // Cost: O(1) на диспетч.
    // Thread: игровой тик.
    static void Dispatch(void *ctx) noexcept;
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
    return Op<Rcvr>{ticket, want, std::move(rcvr)};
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
    return Op<Rcvr>{ticket, want, std::move(rcvr)};
  }
};

// Приказ как глагол: каждый глагол возвращает Ticket. Его можно выбросить
// (ордер уйдёт без ожидания: уничтожение в Queued отправляет), настроить до
// отправки (.Priority/.Key/.Queue/.Origin/.Channel) и ждать
// (co_await t.Acked()/Started()/Done()/Until(s), co_await t == Done).
// Move-only: владение намерением единолично; moved-from читается как Done,
// но ждать по нему уже нельзя (IsDisarmed → Err(Internal), см. TicketStage).
class Ticket : public fn::exec::detail::SenderTag {
public:
  using value_type = fn::Result<TicketState, orders::OrderError>;
  using error_type = fn::exec::ExecError;
  static constexpr bool kNeedsMainTick = true;

  // What: построить намерение из спеки (Queued, не отправлен).
  // Low-level: копия спеки, без вербов.
  // Cost: копия спеки; без аллокаций и локов.
  // Thread: игровой.
  explicit Ticket(const OrderSpec &spec) noexcept : spec_(spec) {}
  ~Ticket() noexcept { EnsureSent(); }

  Ticket(const Ticket &) = delete;
  Ticket &operator=(const Ticket &) = delete;
  // What: передать владение намерением (источник разоружается).
  // Low-level: перенос полей; источник читается как Done, не отправляет,
  // а его ожидания завершаются Err(Internal) через IsDisarmed.
  // Cost: копия спеки.
  // Thread: игровой.
  Ticket(Ticket &&o) noexcept
      : spec_(o.spec_), tag_(o.tag_), state_(o.state_), fail_(o.fail_),
        channel_(o.channel_), expected_ack_(o.expected_ack_),
        disarmed_(o.disarmed_), pipe_passed_(o.pipe_passed_),
        bound_(o.bound_), observe_only_(o.observe_only_),
        limit_wait_(o.limit_wait_) {
    o.state_ = TicketState::Done;
    o.disarmed_ = true;
  }
  // What: передать владение намерением (текущий Queued сначала уходит).
  // Low-level: EnsureSent + перенос полей; источник разоружается.
  // Cost: копия спеки + отправка при нужде.
  // Thread: игровой.
  Ticket &operator=(Ticket &&o) noexcept {
    if (this != &o) {
      EnsureSent();
      spec_ = o.spec_;
      tag_ = o.tag_;
      state_ = o.state_;
      fail_ = o.fail_;
      channel_ = o.channel_;
      expected_ack_ = o.expected_ack_;
      disarmed_ = o.disarmed_;
      pipe_passed_ = o.pipe_passed_;
      bound_ = o.bound_;
      observe_only_ = o.observe_only_;
      limit_wait_ = o.limit_wait_;
      o.state_ = TicketState::Done;
      o.disarmed_ = true;
    }
    return *this;
  }

  // What: приоритет отправки (действует только до отправки).
  // Low-level: поле спеки, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  Ticket &Priority(Enum::OrderPriority p) noexcept {
    if (state_ == TicketState::Queued) {
      spec_.priority = p;
    } else {
      FN_ASSERT(false, "Ticket::Priority after send is ignored");
    }
    return *this;
  }
  // What: поставить в очередь игры (shift-очередь) вместо замены ордера.
  // Low-level: поле спеки, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  Ticket &Queue(bool q = true) noexcept {
    if (state_ == TicketState::Queued) {
      spec_.queue = q;
    } else {
      FN_ASSERT(false, "Ticket::Queue after send is ignored");
    }
    return *this;
  }
  // What: ключ идемпотентности (дедуплика повторов, M-02).
  // Low-level: поле спеки → tag_hash транспорта, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  Ticket &Key(Hash32 key) noexcept {
    if (state_ == TicketState::Queued) {
      spec_.key = key;
    } else {
      FN_ASSERT(false, "Ticket::Key after send is ignored");
    }
    return *this;
  }
  // What: источник ордера (M-04: User/Plugin/Intent/Plan/Host как хэш).
  // Локальная метка: в транспорт V1 не уходит (у TaggedOrderAbi нет поля),
  // видна только в Spec() для диагностики; не влияет на отправку.
  // Low-level: поле спеки, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  Ticket &Origin(Hash32 origin) noexcept {
    if (state_ == TicketState::Queued) {
      spec_.origin = origin;
    } else {
      FN_ASSERT(false, "Ticket::Origin after send is ignored");
    }
    return *this;
  }
  // What: ожидаемая длина ченнелинга (подсказка планировщику).
  // Локальная метка: в транспорт не уходит (см. Origin), видна в ChannelHint().
  // Low-level: поле, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  Ticket &Channel(Duration d) noexcept {
    channel_ = d;
    return *this;
  }
  // What: ожидаемое время подтверждения (M-03): сколько ждать Acked после
  // Sent до NoAck. Ставит конвейер из оценки задержки (ApplyExpectedAck) или
  // автор вручную; действует только до отправки, в транспорт не уходит.
  // Low-level: поле, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  Ticket &ExpectAck(Duration d) noexcept {
    if (state_ == TicketState::Queued) {
      expected_ack_ = d;
    } else {
      FN_ASSERT(false, "Ticket::ExpectAck after send is ignored");
    }
    return *this;
  }
  // What: ожидаемое время подтверждения (см. ExpectAck): ноль — оценка ещё
  // не ставилась; порог просрочки — три медианы (см. kNoAckOverdueFactor).
  // Low-level: поле, без вербов.
  // Cost: ноль.
  // Thread: any.
  // Unit: Duration (тип возврата)
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  Duration ExpectedAck() const noexcept { return expected_ack_; }
  // What: истёк ли срок ожидания подтверждения (M-03): время с отправки
  // больше ожидаемого, умноженного на kNoAckOverdueFactor. Ручного повтора
  // нет: просрочку фиксирует NoteNoAck, повтор — за сверщиками (Y-12).
  // Low-level: сравнение float, без вербов.
  // Cost: ноль.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  bool Overdue(Duration elapsed_since_sent) const noexcept {
    if (expected_ack_.seconds <= 0.0f)
      return false;
    return elapsed_since_sent.seconds >
           expected_ack_.seconds * kNoAckOverdueFactor;
  }
  // What: принять нормализованную спеку из конвейера (SAM-204 M-06):
  // конвейер владеет приказом после BindTicket, тикет везёт его копию.
  // Действует только до отправки (потом — игнор с FN_ASSERT, как Priority).
  // Low-level: копия спеки, без вербов.
  // Cost: копия спеки; без аллокаций и локов.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — копия спеки; без аллокаций и локов.
  // Source: —
  // Since: —
  void SyncSpec(const OrderSpec &s) noexcept {
    if (state_ != TicketState::Queued) {
      FN_ASSERT(false, "Ticket::SyncSpec after send is ignored");
      return;
    }
    spec_ = s;
  }
  // What: отметить успешный прогон конвейера (ставит RunOrderPipeline).
  // Low-level: флаг, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void NotePipePassed() noexcept { pipe_passed_ = true; }
  // What: отметить привязку к OrderCtx (ставит BindTicket конвейера).
  // Привязанный тикет идёт только через RunOrderPipeline: его EnsureSent
  // (включая деструктор) без прогона отказывает Failed(Vetoed) вместо
  // отправки сырого ордера в обход стадий конвейера.
  // Low-level: флаг, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void NoteBound() noexcept { bound_ = true; }
  // What: отметить режим наблюдения M-20 (ставит RunObserved после полного
  // прогона конвейера): тикет прошёл все стадии и записан в журнал, но в
  // движок не уйдёт — EnsureSent откажет Failed(Vetoed) вместо отправки.
  // Low-level: флаг, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void NoteObserveOnly() noexcept { observe_only_ = true; }
  // What: стоит ли режим наблюдения (тикет в журнале, отправки не будет).
  // Low-level: флаг, без вербов.
  // Cost: ноль.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  bool IsObserveOnly() const noexcept { return observe_only_; }
  // What: прошёл ли тикет конвейер (защёлка NotePipePassed).
  // Low-level: флаг, без вербов.
  // Cost: ноль.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  bool IsPipePassed() const noexcept { return pipe_passed_; }
  // What: звено EngineLimit отложило ордер до следующего окна (M-09): флаг
  // ставит хост через ctx.ticket, когда Admit отказал; после отправки/
  // отказа ожидание кончилось и флаг не читается (см. WaitingOnEngineLimit).
  // Low-level: флаг, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void NoteLimitWait() noexcept {
    if (state_ == TicketState::Queued)
      limit_wait_ = true;
  }
  // What: ждёт ли ордер окна EngineLimit прямо сейчас (видно в профайлере).
  // Low-level: флаг + состояние, без вербов.
  // Cost: ноль.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  bool WaitingOnEngineLimit() const noexcept {
    return limit_wait_ && state_ == TicketState::Queued;
  }

  // What: отправить намерение, если ещё Queued (идемпотентно).
  // Полный путь — привязать тикет к OrderCtx (BindTicket) и прогнать
  // RunOrderPipeline: отказ конвейера переводит тикет в Failed/Replaced и
  // отправки нет; успех синхронизирует нормализованную спеку (SyncSpec) и
  // ставит NotePipePassed. Привязанный тикет без прогона (bound, но не
  // pipe-passed — забыли RunOrderPipeline) отказывает Failed(Vetoed): сырой
  // ордер в обход validate/normalize/dedupe/звеньев/прав не уходит, в том
  // числе из деструктора. Режим наблюдения (NoteObserveOnly от RunObserved)
  // отказывает Failed(Vetoed): конвейер пройден, журнал записан, отправки нет.
  // Непривязанный тикет стадий дедупа/звеньев/прав не
  // проходит (им нужен контекст хоста), но ToBuilder всегда валидирует форму
  // и финитность координат — местный префикс нормализации.
  // Low-level: OrderSpec::ToBuilder + Orders_SubmitTagged, без вербов сверх.
  // Cost: одна отправка; без аллокаций и локов.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — одна отправка; без аллокаций и локов.
  // Source: —
  // Since: —
  void EnsureSent() noexcept {
    if (state_ != TicketState::Queued)
      return;
    if (observe_only_) {
      NoteFailed(orders::OrderError::Vetoed);
      return;
    }
    if (bound_ && !pipe_passed_) {
      NoteFailed(orders::OrderError::Vetoed);
      return;
    }
    auto built = spec_.ToBuilder();
    if (built.IsErr()) {
      NoteFailed(*built.Err());
      return;
    }
    const orders::OrderTag tag =
        spec_.key != 0 ? orders::OrderTag{0, spec_.key} : orders::NextTag(0);
    auto sent = orders::SubmitWithTag(built.Value(), tag);
    if (sent.IsOk()) {
      tag_ = sent.Value().tag;
      state_ = TicketState::Sent;
    } else {
      NoteFailed(*sent.Err());
    }
  }

  // What: текущее состояние тикета.
  // Low-level: поле, без вербов.
  // Cost: ноль.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  TicketState State() const noexcept { return state_; }
  // What: находится ли тикет ровно в этом состоянии.
  // Low-level: сравнение поля, без вербов.
  // Cost: ноль.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  bool Is(TicketState s) const noexcept { return state_ == s; }
  // What: завершён ли приказ (Done).
  // Low-level: сравнение поля, без вербов.
  // Cost: ноль.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  bool Ok() const noexcept { return state_ == TicketState::Done; }
  // What: причина отказа/замены (статический текст, никогда null).
  // Low-level: поле/Describe, без вербов.
  // Cost: ноль.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  const char *Reason() const noexcept {
    if (state_ == TicketState::Failed)
      return orders::Describe(fail_);
    if (state_ == TicketState::Replaced)
      return "replaced by newer order";
    return Describe(state_);
  }
  // What: спека приказа (для тестов эквивалентности слоёв).
  // Low-level: ссылка на поле, без вербов.
  // Cost: ноль.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  const OrderSpec &Spec() const noexcept { return spec_; }
  // What: ожидаемая длина ченнелинга (см. Channel).
  // Low-level: поле, без вербов.
  // Cost: ноль.
  // Thread: any.
  // Unit: Duration (тип возврата)
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  Duration ChannelHint() const noexcept { return channel_; }

  // Хост/тест-шов подтверждений (сюда встанут ack-вербы таблицы):
  // What: отметить приём движком (монотонно вперёд).
  // Low-level: поле, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void NoteAcked() noexcept {
    if (detail_ticket::StateRank(state_) < detail_ticket::StateRank(TicketState::Acked) &&
        state_ != TicketState::Failed && state_ != TicketState::Replaced)
      state_ = TicketState::Acked;
  }
  // What: отметить начало каста/анимации (монотонно вперёд).
  // Low-level: поле, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void NoteStarted() noexcept {
    if (detail_ticket::StateRank(state_) < detail_ticket::StateRank(TicketState::Started) &&
        state_ != TicketState::Failed && state_ != TicketState::Replaced)
      state_ = TicketState::Started;
  }
  // What: отметить завершение приказа (монотонно вперёд).
  // Low-level: поле, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void NoteDone() noexcept {
    if (state_ != TicketState::Failed && state_ != TicketState::Replaced)
      state_ = TicketState::Done;
  }
  // What: отметить отклонение с причиной.
  // Low-level: поля, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void NoteFailed(orders::OrderError e) noexcept {
    if (state_ != TicketState::Done) {
      state_ = TicketState::Failed;
      fail_ = e;
    }
  }
  // What: отметить просрочку подтверждения (M-03): Sent без Acked за
  // kNoAckOverdueFactor от ожидаемого — Failed(NoAck). Терминалы не трогает.
  // Low-level: поля, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void NoteNoAck() noexcept {
    if (state_ == TicketState::Sent)
      NoteFailed(orders::OrderError::NoAck);
  }
  // What: отметить перебитие приказом с большим приоритетом.
  // Low-level: поля, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  void NoteReplaced() noexcept {
    if (state_ != TicketState::Done && state_ != TicketState::Failed)
      state_ = TicketState::Replaced;
  }

  // What: ждать приёма движком.
  // Low-level: TicketStage-сендер, без вербов сверх GameTick.
  // Cost: ноль до постановки; диспетч на тик до готовности.
  // Thread: игровой тик.
  // Unit: —
  // Thread level: Game
  // Phase: игровой тик.
  // Price: ноль до постановки; диспетч на тик до готовности.
  // Source: —
  // Since: —
  TicketStage Acked() noexcept { return TicketStage{this, TicketState::Acked}; }
  // What: ждать начала каста/анимации.
  // Low-level: TicketStage-сендер, без вербов сверх GameTick.
  // Cost: ноль до постановки; диспетч на тик до готовности.
  // Thread: игровой тик.
  // Unit: —
  // Thread level: Game
  // Phase: игровой тик.
  // Price: ноль до постановки; диспетч на тик до готовности.
  // Source: —
  // Since: —
  TicketStage Started() noexcept { return TicketStage{this, TicketState::Started}; }
  // What: ждать завершения приказа.
  // Low-level: TicketStage-сендер, без вербов сверх GameTick.
  // Cost: ноль до постановки; диспетч на тик до готовности.
  // Thread: игровой тик.
  // Unit: —
  // Thread level: Game
  // Phase: игровой тик.
  // Price: ноль до постановки; диспетч на тик до готовности.
  // Source: —
  // Since: —
  TicketStage Done() noexcept { return TicketStage{this, TicketState::Done}; }
  // What: ждать не ниже указанного состояния прогресса.
  // Low-level: TicketStage-сендер, без вербов сверх GameTick.
  // Cost: ноль до постановки; диспетч на тик до готовности.
  // Thread: игровой тик.
  // Unit: —
  // Thread level: Game
  // Phase: игровой тик.
  // Price: ноль до постановки; диспетч на тик до готовности.
  // Source: —
  // Since: —
  TicketStage Until(TicketState want) noexcept { return TicketStage{this, want}; }

  // What: связать тикет как сендер (co_await t == Until(Done)).
  // Low-level: построение Op поверх TicketStage, без вербов. Только rvalue:
  // именованный тикет ждут через t.Done()/Acked()/Started()/Until(s).
  // Cost: ноль (постановка — в Start).
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль (постановка — в Start).
  // Source: —
  // Since: —
  template <typename Rcvr> TicketStage::Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
    return TicketStage::Op<Rcvr>{this, TicketState::Done, std::move(rcvr)};
  }

  // What: код отказа тикета (OrderError при Failed, иначе NoBridge).
  // Low-level: поле, без вербов.
  // Cost: ноль.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  orders::OrderError Fail() const noexcept { return fail_; }
  // What: разоружён ли тикет move-ом (ожидания по нему — Err(Internal)).
  // Low-level: флаг, без вербов.
  // Cost: ноль.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  bool IsDisarmed() const noexcept { return disarmed_; }

private:
  OrderSpec spec_{};
  orders::OrderTag tag_{};
  TicketState state_ = TicketState::Queued;
  orders::OrderError fail_ = orders::OrderError::NoBridge;
  Duration channel_ = Duration{0.0f};
  Duration expected_ack_ = Duration{0.0f};
  bool disarmed_ = false;
  bool pipe_passed_ = false;
  bool bound_ = false;
  bool observe_only_ = false; // M-20: прогон был наблюдением, отправки нет
  bool limit_wait_ = false;
};

// What: отправить тикет при нужде и встать на GameTick (реализация Op).
// Low-level: Ticket::EnsureSent + GameTick().Enqueue, без вербов сверх.
// Cost: O(1) + отправка при первом старте.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: O(1) + отправка при первом старте.
// Source: —
// Since: —
template <typename Rcvr> void TicketStage::Op<Rcvr>::Start() noexcept {
  if constexpr (requires(const Rcvr &r) { r.Abandoned(); }) {
    if (rcvr.Abandoned()) {
      rcvr.SetStopped();
      return;
    }
  }
  if (ticket != nullptr)
    ticket->EnsureSent();
  Dispatch(this);
}

// What: GameTick-диспетч ожидания стадии (реализация Op).
// Low-level: чтение TicketState; Acked на первом диспетче после Sent при
// любом want не ниже Acked; без прогресса за kMaxStageWaitTicks — Timeout.
// Cost: O(1) на диспетч.
// Thread: игровой тик.
// Unit: —
// Thread level: Game
// Phase: игровой тик.
// Price: O(1) на диспетч.
// Source: —
// Since: —
template <typename Rcvr> void TicketStage::Op<Rcvr>::Dispatch(void *ctx) noexcept {
  auto *self = static_cast<Op *>(ctx);
  if constexpr (requires(const Rcvr &r) { r.Abandoned(); }) {
    if (self->rcvr.Abandoned()) {
      self->rcvr.SetStopped();
      return;
    }
  }
  using R = fn::Result<TicketState, orders::OrderError>;
  if (self->ticket == nullptr || self->ticket->IsDisarmed()) {
    self->rcvr.SetValue(R::MakeErr(orders::OrderError::Internal));
    return;
  }
  // V1: первый диспетч после Sent — паблиш, движок применил (как WaitAck).
  if (self->ticket->State() == TicketState::Sent &&
      detail_ticket::StateRank(self->want) >=
          detail_ticket::StateRank(TicketState::Acked)) {
    self->ticket->NoteAcked();
  }
  const TicketState st = self->ticket->State();
  if (st == TicketState::Failed) {
    self->rcvr.SetValue(R::MakeErr(self->ticket->Fail()));
    return;
  }
  if (st == TicketState::Replaced) {
    self->rcvr.SetValue(R::MakeErr(orders::OrderError::Denied));
    return;
  }
  if (detail_ticket::StateRank(st) >= detail_ticket::StateRank(self->want)) {
    self->rcvr.SetValue(R::MakeOk(st));
    return;
  }
  if (++self->spins >= TicketStage::kMaxStageWaitTicks) {
    self->rcvr.SetValue(R::MakeErr(orders::OrderError::Timeout));
    return;
  }
  fn::exec::GameTick().Enqueue(&Dispatch, self);
}

namespace detail_ticket {

// What: проверка, что U — сущность с Id (цель приказа).
// Low-level: только компиляция; рантайм-кода нет.
// Cost: только компиляция; рантайм-кода нет.
// Thread: любая.
template <typename U>
concept HasId = requires(const U &u) {
  { u.Id() } -> std::same_as<Handle>;
};

// What: проверка, что I — тип предмета (есть I::kId под ItemId).
// Low-level: только компиляция; рантайм-кода нет.
// Cost: только компиляция; рантайм-кода нет.
// Thread: любая.
template <typename I>
concept ItemClass = requires {
  { I::kId } -> std::convertible_to<ItemId>;
};

} // namespace detail_ticket

// Билдер приказа с состояниями в типе (второй слой): K — вид цели из
// traits::TargetOfAbility/TargetOfItem. Target для неподходящего вида —
// ошибка компиляции [SAM201-E01], Build без обязательного параметра —
// Result::Err. Живёт на стеке, ни одной аллокации.
template <Target K> class CastDraft {
  // What: черновик каста строит только OrderRoot::Cast/Use (вид цели K
  // выведен из traits::TargetOfAbility/TargetOfItem там же): конструктор
  // закрыт, мимо OrderRoot traits-проверки не обойти.
  friend class OrderRoot;

  // What: начать черновик каста (только из OrderRoot::Cast/Use).
  // Low-level: поля спеки, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  CastDraft(const CNPC &issuer, CAbility ability, Enum::UnitOrder kind) noexcept {
    spec_.issuer = issuer;
    spec_.ability = ability;
    spec_.kind = kind;
  }

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
public:
  // What: цель-юнит (только для видов с целью-юнитом).
  // Low-level: поле спеки, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  CastDraft &Target(const CNPC &target) noexcept {
    static_assert(K == Target::Unit || K == Target::PointOrUnit,
                  "[SAM201-E01] Target(юнит): способность принимает только "
                  "точку/без цели, а передан юнит");
    spec_.target = target;
    if constexpr (K == Target::PointOrUnit)
      spec_.kind = Enum::UnitOrder::CastTarget;
    return *this;
  }
  // What: точка назначения (только для видов с точкой).
  // Low-level: поле спеки, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  CastDraft &Target(WorldPos pos) noexcept {
    static_assert(K == Target::Point || K == Target::PointOrUnit,
                  "[SAM201-E01] Target(точка): способность принимает только "
                  "юнита/без цели, а передана точка");
    spec_.pos = fn::Option<WorldPos>{pos};
    if constexpr (K == Target::PointOrUnit)
      spec_.kind = Enum::UnitOrder::CastPosition;
    return *this;
  }
  // What: поставить в очередь игры вместо замены ордера.
  // Low-level: поле спеки, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  CastDraft &Queue(bool q = true) noexcept {
    spec_.queue = q;
    return *this;
  }
  // What: приоритет отправки.
  // Low-level: поле спеки, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  CastDraft &Priority(Enum::OrderPriority p) noexcept {
    spec_.priority = p;
    return *this;
  }
  // What: ключ идемпотентности (дедуплика повторов).
  // Low-level: поле спеки, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  CastDraft &Key(Hash32 key) noexcept {
    spec_.key = key;
    return *this;
  }
  // What: источник ордера (M-04 как хэш; локальная метка, см. Ticket::Origin).
  // Low-level: поле спеки, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  CastDraft &Origin(Hash32 origin) noexcept {
    spec_.origin = origin;
    return *this;
  }
  // What: собрать спеку (проверка обязательных полей → Result).
  // Low-level: присутствие цели/точки по виду K, без вербов.
  // Cost: ноль.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: ноль.
  // Source: —
  // Since: —
  fn::Result<OrderSpec, orders::OrderError> Build() const noexcept {
    using orders::OrderError;
    using R = fn::Result<OrderSpec, OrderError>;
    if (!spec_.issuer.IsValid())
      return R::MakeErr(OrderError::BadIssuer);
    if (!spec_.ability.IsValid())
      return R::MakeErr(OrderError::BadAbility);
    if constexpr (K == Target::Unit || K == Target::PointOrUnit) {
      if (!spec_.target.IsValid() && !spec_.pos.HasValue())
        return R::MakeErr(OrderError::BadTarget);
    }
    if constexpr (K == Target::Point) {
      if (!spec_.pos.HasValue())
        return R::MakeErr(OrderError::BadPosition);
    }
    return R::MakeOk(spec_);
  }
  // What: отправить черновик (немедленно, без ленивого тикета).
  // Low-level: dota::Send поверх спеки.
  // Cost: одна отправка; без аллокаций и локов.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — одна отправка; без аллокаций и локов.
  // Source: —
  // Since: —
  Ticket Submit() const noexcept;

private:
  OrderSpec spec_{};
};

// Корень билдера (второй слой): dota::Order(issuer).Cast<A>()…, та же схема,
// что у глаголов Live (оба выводят вид из traits — слои не расходятся).
class OrderRoot {
public:
  // What: начать приказ от юнита.
  // Low-level: поле, без вербов.
  // Cost: ноль.
  // Thread: игровой.
  explicit OrderRoot(const CNPC &issuer) noexcept : issuer_(issuer) {}

  // What: черновик каста способности A (вид цели — из трейтов).
  // Low-level: способность из кита кастера по A::kId, вид из TargetOfAbility.
  // Cost: один верб поиска способности; без аллокаций и локов.
  // Thread: игровой.
  template <typename A>
    requires traits::AbilityClass<A>
  CastDraft<traits::TargetOfAbility(A::kId)> Cast() const noexcept {
    static_assert(requires { { A::kId } -> std::convertible_to<AbilityId>; },
                  "[SAM201-E05] Cast<A>: у A нет A::kId (не способность)");
    static_assert(traits::TargetOfAbility(A::kId) != Target::Passive,
                  "[SAM201-E03] Cast<A>: способность вне уровня (пассивная "
                  "или неизвестная) — каст невозможен");
    constexpr Target k = traits::TargetOfAbility(A::kId);
    Enum::UnitOrder kind = Enum::UnitOrder::CastNoTarget;
    if constexpr (k == Target::Unit)
      kind = Enum::UnitOrder::CastTarget;
    else if constexpr (k == Target::Point)
      kind = Enum::UnitOrder::CastPosition;
    else if constexpr (k == Target::Toggle)
      kind = Enum::UnitOrder::CastToggle;
    return CastDraft<k>(issuer_, issuer_.Ability(A::kId), kind);
  }
  // What: черновик применения предмета I (вид цели — из трейтов).
  // Low-level: предмет из инвентаря кастера по I::kId, вид из TargetOfItem.
  // Cost: один верб поиска предмета; без аллокаций и локов.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Costly — один верб поиска предмета; без аллокаций и локов.
  // Source: —
  // Since: —
  template <typename I>
    requires detail_ticket::ItemClass<I>
  CastDraft<traits::TargetOfItem(I::kId)> Use() const noexcept {
    static_assert(requires { { I::kId } -> std::convertible_to<ItemId>; },
                  "[SAM201-E05] Use<I>: у I нет I::kId (не предмет)");
    static_assert(traits::TargetOfItem(I::kId) != Target::Passive,
                  "[SAM201-E03] Use<I>: предмет вне уровня (пассивный или "
                  "неизвестный) — применение невозможно");
    constexpr Target k = traits::TargetOfItem(I::kId);
    Enum::UnitOrder kind = Enum::UnitOrder::CastNoTarget;
    if constexpr (k == Target::Unit)
      kind = Enum::UnitOrder::CastTarget;
    else if constexpr (k == Target::Point)
      kind = Enum::UnitOrder::CastPosition;
    return CastDraft<k>(issuer_, issuer_.Item(I::kId, true), kind);
  }
  // What: приказ движения (простой ордер: спека + тикет, без тип-состояния).
  // Low-level: OrderSpec{MoveToPosition} + Ticket, без вербов сверх отправки.
  // Cost: один ордер; без аллокаций и локов.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — один ордер; без аллокаций и локов.
  // Source: —
  // Since: —
  Ticket MoveTo(WorldPos pos) const noexcept;
  // What: приказ атаки цели (простой ордер: спека + тикет).
  // Low-level: OrderSpec{AttackTarget} + Ticket, без вербов сверх отправки.
  // Cost: один ордер; без аллокаций и локов.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — один ордер; без аллокаций и локов.
  // Source: —
  // Since: —
  Ticket Attack(const CNPC &target) const noexcept;
  // What: приказ остановки (простой ордер: спека + тикет).
  // Low-level: OrderSpec{Stop} + Ticket, без вербов сверх отправки.
  // Cost: один ордер; без аллокаций и локов.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — один ордер; без аллокаций и локов.
  // Source: —
  // Since: —
  Ticket Stop() const noexcept;
  // What: приказ удержания позиции (простой ордер: спека + тикет).
  // Low-level: OrderSpec{HoldPosition} + Ticket, без вербов сверх отправки.
  // Cost: один ордер; без аллокаций и локов.
  // Thread: игровой.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — один ордер; без аллокаций и локов.
  // Source: —
  // Since: —
  Ticket Hold() const noexcept;

private:
  CNPC issuer_{};
};

// What: корень билдера приказов от юнита (второй слой).
// Low-level: OrderRoot{issuer}, без вербов.
// Cost: ноль.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: ноль.
// Source: —
// Since: —
inline OrderRoot Order(const CNPC &issuer) noexcept { return OrderRoot{issuer}; }

// What: корень билдера приказов от ручки Live (второй слой).
// Low-level: CNPC по Handle ручки, без вербов.
// Cost: ноль.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: ноль.
// Source: —
// Since: —
template <typename T> inline OrderRoot Order(const Live<T> &unit) noexcept {
  return OrderRoot{CNPC(unit.Id())};
}

// What: немедленная отправка спеки (третий слой, данные).
// Low-level: ToBuilder + Orders_SubmitTagged; Failed-тикет без отправки.
// Cost: одна отправка; без аллокаций и локов.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — одна отправка; без аллокаций и локов.
// Source: —
// Since: —
inline Ticket Send(const OrderSpec &spec) noexcept {
  Ticket t(spec);
  t.EnsureSent();
  return t;
}

// What: приказ движения (реализация корня билдера).
// Low-level: OrderSpec{MoveToPosition} + Ticket, без вербов сверх отправки.
// Cost: один ордер; без аллокаций и локов.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один ордер; без аллокаций и локов.
// Source: —
// Since: —
inline Ticket OrderRoot::MoveTo(WorldPos pos) const noexcept {
  OrderSpec spec{};
  spec.kind = Enum::UnitOrder::MoveToPosition;
  spec.issuer = issuer_;
  spec.pos = fn::Option<WorldPos>{pos};
  spec.priority = Enum::OrderPriority::Move;
  return Ticket{spec};
}

// What: приказ атаки цели (реализация корня билдера).
// Low-level: OrderSpec{AttackTarget} + Ticket, без вербов сверх отправки.
// Cost: один ордер; без аллокаций и локов.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один ордер; без аллокаций и локов.
// Source: —
// Since: —
inline Ticket OrderRoot::Attack(const CNPC &target) const noexcept {
  OrderSpec spec{};
  spec.kind = Enum::UnitOrder::AttackTarget;
  spec.issuer = issuer_;
  spec.target = target;
  return Ticket{spec};
}

// What: приказ остановки (реализация корня билдера).
// Low-level: OrderSpec{Stop} + Ticket, без вербов сверх отправки.
// Cost: один ордер; без аллокаций и локов.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один ордер; без аллокаций и локов.
// Source: —
// Since: —
inline Ticket OrderRoot::Stop() const noexcept {
  OrderSpec spec{};
  spec.kind = Enum::UnitOrder::Stop;
  spec.issuer = issuer_;
  return Ticket{spec};
}

// What: приказ удержания позиции (реализация корня билдера).
// Low-level: OrderSpec{HoldPosition} + Ticket, без вербов сверх отправки.
// Cost: один ордер; без аллокаций и локов.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один ордер; без аллокаций и локов.
// Source: —
// Since: —
inline Ticket OrderRoot::Hold() const noexcept {
  OrderSpec spec{};
  spec.kind = Enum::UnitOrder::HoldPosition;
  spec.issuer = issuer_;
  return Ticket{spec};
}

// What: отправить черновик (реализация; см. объявление в классе).
// Low-level: Build + dota::Send поверх спеки.
// Cost: одна отправка; без аллокаций и локов.
// Thread: игровой.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — одна отправка; без аллокаций и локов.
// Source: —
// Since: —
template <Target K> inline Ticket CastDraft<K>::Submit() const noexcept {
  auto built = Build();
  if (built.IsErr()) {
    Ticket t(spec_);
    t.NoteFailed(*built.Err());
    return t;
  }
  return Send(*built);
}

// Глаголы Live<T> (первый слой): каждый — одна строка поверх CastDraft /
// OrderSpec, ничего сверх билдера не умеют. Вид цели проверяется при
// компиляции по traits (В1-4); неверная цель — [SAM201-E01], пропущенный
// параметр — [SAM201-E02], пассивная способность — [SAM201-E03].

// What: глагол движения (реализация; см. объявление в Live).
// Low-level: OrderRoot::MoveTo поверх спеки, без вербов сверх отправки.
// Cost: один ордер; без аллокаций и локов.
// Thread: только игровой поток.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один ордер; без аллокаций и локов.
// Source: —
// Since: —
template <typename T>
template <typename P>
inline Ticket Live<T>::MoveTo(const P &pos) const noexcept {
  static_assert(std::convertible_to<T, CNPC>,
                "[SAM201-E04] MoveTo: ручка не юнита — приказ вне уровня");
  static_assert(std::convertible_to<P, WorldPos>,
                "[SAM201-E01] MoveTo: нужна точка, а передан не-позиция");
  return Order(CNPC(h_)).MoveTo(static_cast<WorldPos>(pos));
}

// What: глагол атаки (реализация; см. объявление в Live).
// Low-level: OrderRoot::Attack поверх спеки, без вербов сверх отправки.
// Cost: один ордер; без аллокаций и локов.
// Thread: только игровой поток.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один ордер; без аллокаций и локов.
// Source: —
// Since: —
template <typename T>
template <typename U>
inline Ticket Live<T>::Attack(const U &target) const noexcept {
  static_assert(std::convertible_to<T, CNPC>,
                "[SAM201-E04] Attack: ручка не юнита — приказ вне уровня");
  static_assert(detail_ticket::HasId<U>,
                "[SAM201-E01] Attack: нужна цель-юнит с Id(), а передан "
                "не-юнит");
  return Order(CNPC(h_)).Attack(CNPC(target.Id()));
}

// What: глагол остановки (реализация; см. объявление в Live).
// Low-level: OrderRoot::Stop поверх спеки, без вербов сверх отправки.
// Cost: один ордер; без аллокаций и локов.
// Thread: только игровой поток.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один ордер; без аллокаций и локов.
// Source: —
// Since: —
template <typename T> inline Ticket Live<T>::Stop() const noexcept {
  static_assert(std::convertible_to<T, CNPC>,
                "[SAM201-E04] Stop: ручка не юнита — приказ вне уровня");
  return Order(CNPC(h_)).Stop();
}

// What: глагол удержания (реализация; см. объявление в Live).
// Low-level: OrderRoot::Hold поверх спеки, без вербов сверх отправки.
// Cost: один ордер; без аллокаций и локов.
// Thread: только игровой поток.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один ордер; без аллокаций и локов.
// Source: —
// Since: —
template <typename T> inline Ticket Live<T>::Hold() const noexcept {
  static_assert(std::convertible_to<T, CNPC>,
                "[SAM201-E04] Hold: ручка не юнита — приказ вне уровня");
  return Order(CNPC(h_)).Hold();
}

// What: глагол каста без цели (реализация; вид проверен при компиляции).
// Low-level: CastDraft<A> + Ticket, без вербов сверх Orders_SubmitTagged.
// Cost: один ордер; без аллокаций и локов.
// Thread: только игровой поток.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один ордер; без аллокаций и локов.
// Source: —
// Since: —
template <typename T>
template <typename A>
inline Ticket Live<T>::Cast() const noexcept {
  static_assert(std::convertible_to<T, CNPC>,
                "[SAM201-E04] Cast: ручка не юнита — приказ вне уровня");
  static_assert(requires { { A::kId } -> std::convertible_to<AbilityId>; },
                "[SAM201-E05] Cast<A>: у A нет A::kId (не способность)");
  constexpr Target k = traits::TargetOfAbility(A::kId);
  static_assert(k != Target::Passive,
                "[SAM201-E03] Cast: способность вне уровня (пассивная или "
                "неизвестная) — каст невозможен");
  static_assert(k == Target::NoTarget || k == Target::Toggle || k == Target::Channel,
                "[SAM201-E02] Cast: пропущен обязательный параметр — "
                "способность требует цель");
  auto draft = Order(CNPC(h_)).Cast<A>();
  auto built = draft.Build();
  if (built.IsErr()) {
    OrderSpec spec{};
    spec.kind = Enum::UnitOrder::CastNoTarget;
    spec.issuer = CNPC(h_);
    Ticket t(spec);
    t.NoteFailed(*built.Err());
    return t;
  }
  return Ticket{*built};
}

// What: глагол каста в цель (реализация; вид проверен при компиляции).
// Low-level: CastDraft<A> + Ticket, без вербов сверх Orders_SubmitTagged.
// Cost: один ордер; без аллокаций и локов.
// Thread: только игровой поток.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один ордер; без аллокаций и локов.
// Source: —
// Since: —
template <typename T>
template <typename A, typename U>
inline Ticket Live<T>::Cast(const U &target) const noexcept {
  static_assert(std::convertible_to<T, CNPC>,
                "[SAM201-E04] Cast: ручка не юнита — приказ вне уровня");
  static_assert(requires { { A::kId } -> std::convertible_to<AbilityId>; },
                "[SAM201-E05] Cast<A>: у A нет A::kId (не способность)");
  constexpr Target k = traits::TargetOfAbility(A::kId);
  static_assert(k != Target::Passive,
                "[SAM201-E03] Cast: способность вне уровня (пассивная или "
                "неизвестная) — каст невозможен");
  static_assert(k != Target::NoTarget && k != Target::Toggle && k != Target::Channel,
                "[SAM201-E01] Cast: способность без цели, а передана цель");
  auto draft = Order(CNPC(h_)).Cast<A>();
  if constexpr (detail_ticket::HasId<U>) {
    static_assert(k == Target::Unit || k == Target::PointOrUnit,
                  "[SAM201-E01] Cast: способность принимает только точку, а "
                  "передан юнит");
    draft.Target(CNPC(target.Id()));
  } else if constexpr (std::convertible_to<U, WorldPos>) {
    static_assert(k == Target::Point || k == Target::PointOrUnit,
                  "[SAM201-E01] Cast: способность принимает только юнита, а "
                  "передан WorldPos");
    draft.Target(static_cast<WorldPos>(target));
  } else {
    static_assert(!sizeof(U),
                  "[SAM201-E01] Cast: неверная цель — нужен юнит с Id() или "
                  "точка WorldPos");
  }
  auto built = draft.Build();
  if (built.IsErr()) {
    OrderSpec spec{};
    spec.issuer = CNPC(h_);
    Ticket t(spec);
    t.NoteFailed(*built.Err());
    return t;
  }
  return Ticket{*built};
}

// What: глагол применения предмета без цели (реализация).
// Low-level: CastDraft<I> + Ticket, без вербов сверх Orders_SubmitTagged.
// Cost: один ордер; без аллокаций и локов.
// Thread: только игровой поток.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один ордер; без аллокаций и локов.
// Source: —
// Since: —
template <typename T>
template <typename I>
inline Ticket Live<T>::Use() const noexcept {
  static_assert(std::convertible_to<T, CNPC>,
                "[SAM201-E04] Use: ручка не юнита — приказ вне уровня");
  static_assert(requires { { I::kId } -> std::convertible_to<ItemId>; },
                "[SAM201-E05] Use<I>: у I нет I::kId (не предмет)");
  constexpr Target k = traits::TargetOfItem(I::kId);
  static_assert(k != Target::Passive,
                "[SAM201-E03] Use: предмет вне уровня (пассивный или "
                "неизвестный) — применение невозможно");
  static_assert(k == Target::NoTarget,
                "[SAM201-E02] Use: пропущен обязательный параметр — предмет "
                "требует цель");
  auto draft = Order(CNPC(h_)).Use<I>();
  auto built = draft.Build();
  if (built.IsErr()) {
    OrderSpec spec{};
    spec.kind = Enum::UnitOrder::CastNoTarget;
    spec.issuer = CNPC(h_);
    Ticket t(spec);
    t.NoteFailed(*built.Err());
    return t;
  }
  return Ticket{*built};
}

// What: глагол применения предмета в цель (реализация).
// Low-level: CastDraft<I> + Ticket, без вербов сверх Orders_SubmitTagged.
// Cost: один ордер; без аллокаций и локов.
// Thread: только игровой поток.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — один ордер; без аллокаций и локов.
// Source: —
// Since: —
template <typename T>
template <typename I, typename U>
inline Ticket Live<T>::Use(const U &target) const noexcept {
  static_assert(std::convertible_to<T, CNPC>,
                "[SAM201-E04] Use: ручка не юнита — приказ вне уровня");
  static_assert(requires { { I::kId } -> std::convertible_to<ItemId>; },
                "[SAM201-E05] Use<I>: у I нет I::kId (не предмет)");
  constexpr Target k = traits::TargetOfItem(I::kId);
  static_assert(k != Target::Passive,
                "[SAM201-E03] Use: предмет вне уровня (пассивный или "
                "неизвестный) — применение невозможно");
  static_assert(k != Target::NoTarget,
                "[SAM201-E01] Use: предмет без цели, а передана цель");
  auto draft = Order(CNPC(h_)).Use<I>();
  if constexpr (detail_ticket::HasId<U>) {
    static_assert(k == Target::Unit || k == Target::PointOrUnit,
                  "[SAM201-E01] Use: предмет принимает только точку, а "
                  "передан юнит");
    draft.Target(CNPC(target.Id()));
  } else if constexpr (std::convertible_to<U, WorldPos>) {
    static_assert(k == Target::Point || k == Target::PointOrUnit,
                  "[SAM201-E01] Use: предмет принимает только юнита, а "
                  "передан WorldPos");
    draft.Target(static_cast<WorldPos>(target));
  } else {
    static_assert(!sizeof(U),
                  "[SAM201-E01] Use: неверная цель — нужен юнит с Id() или "
                  "точка WorldPos");
  }
  auto built = draft.Build();
  if (built.IsErr()) {
    OrderSpec spec{};
    spec.issuer = CNPC(h_);
    Ticket t(spec);
    t.NoteFailed(*built.Err());
    return t;
  }
  return Ticket{*built};
}

} // namespace dota
