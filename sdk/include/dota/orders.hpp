#pragma once

// Unified core order path (SAM-62 §3.4).
//
// Layer model (owner amendment: no facades, facades banned as wrappers):
//   L0 low-level  — detail::g_Api->Orders_SubmitTagged / Order_Submit verbs,
//                   TaggedOrderAbi / OrderEvent raw structs. Nothing hidden.
//   L1 core here  — OrderTag, OrderBuilder, Orders::Submit, OrderStageEvent.
//                   Every function below is a thin transparent wrapper over L0:
//                   no hidden allocation, no hidden state except the per-module
//                   tag sequence counter (game thread only, see NextTag).
//   L2 opt-in     — combo/query/humanizer sugar elsewhere, never the only path.
//                   Anything L2 does decomposes into Submit calls shown here.
//
// Transport note: Submit goes through Orders_SubmitTagged, the same transport
// as orders::SubmitTagged / IssueTagged (same header, canonical home since
// SAM-63 §4.3). The direct Order_Submit call sites in entities.hpp /
// core_entities.hpp stay on their verb: switching transports blind needs a
// live-game check by the owner, so they are documented as the L0 direct
// path, not silently rerouted.

#include "dota/entities.hpp"
#include "dota/generated/orders.gen.hpp"
#include "dota/phase.hpp"
#include "dota/types.hpp"
#include "fn/exec.hpp"
#include "fn/result.hpp"

#include <limits>
#include <optional>
#include <type_traits>

namespace dota::orders {

// Named order options (SAM-134 §3.6): replaces the positional tail
// (tag_hash, prio, dedup_window_sec, queue). An unset prio (nullopt, the
// default) resolves to the per-order IR default from canonical_orders.cue
// (OrbwalkMove for MoveToPosition, StandardCast for the rest) inside each
// generated helper, so `{.queue = true}` keeps the old positional-tail
// defaults instead of forcing StandardCast on every order.
struct OrderOpts {
  bool queue = false;
  std::optional<Enum::OrderPriority> prio = std::nullopt;
  Hash32 tag_hash = 0;
  Duration dedup = Duration{0.05f}; // 50 ms
};

// Strong order tag, assigned by the SDK (SAM-62 §3.4). `module` is the
// caller plugin slot (0 = unspecified); `seq` is assigned by Submit via
// NextTag and is unique per module until the 32-bit counter wraps or the
// module reloads (documented, not hidden: see NextTag).
struct OrderTag {
  uint32_t module = 0;
  uint32_t seq = 0;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  constexpr bool IsValid() const noexcept { return seq != 0; }
  constexpr bool operator==(const OrderTag &) const noexcept = default;
};

// Monotonic per-module sequence source. Game thread only (the game loop is
// single-threaded); a hot reload restarts the sequence, which is safe
// because dedup/override keys are (module, seq) pairs scoped by ttl.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline uint32_t NextOrderSeq() noexcept {
  static uint32_t s_seq = 0;
  return ++s_seq;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline OrderTag NextTag(uint32_t module = 0) noexcept {
  return OrderTag{module, NextOrderSeq()};
}

// Packs an SDK tag into the ABI tag_hash slot. The mix keeps module identity
// visible to arbitration while spreading sequential seq values; collisions
// only ever merge dedup windows, never fabricate orders.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Hash32 TagHash(OrderTag tag) noexcept {
  uint32_t h = 2166136261u;
  h ^= tag.module;
  h *= 16777619u;
  h ^= tag.seq;
  h *= 16777619u;
  return h != 0u ? h : 1u;
}

// Designated-init order description (SAM-62 §3.4). No boolean tails: every
// field is named at the call site. Positions are WorldPos (the verb's own
// space); the .value()/projection to the ABI Vec3 happens only in Submit.
//
// Presence is explicit (std::optional): WorldPos{0,0,0} is a reachable map
// point (mid-river) and is a legal MoveToPosition/CastPosition target, so a
// zero vector can never mean "not provided". A verb that requires a position
// (kOrderArgPos) or a facing (kOrderArgDir) fails closed with BadPosition /
// BadDirection only when the field is disengaged.
// B3-24-REMOVE (plan_v3 B3-2 §A-26, Q-30): OrderBuilder помечен к удалению
// вместе с новым API приказов (глаголы Live<T>, GameCtx::Orders). Новому коду
// — Draft::Submit() и контекстные глаголы, см. docs/api_migration.md. Сам
// struct пока без [[deprecated]] (валидация SubmitWithTag ещё на нём), уходит
// целиком в В3-24.
struct OrderBuilder {
  Enum::UnitOrder order = Enum::UnitOrder::None;
  CEntity issuer{};
  CEntity target{};
  std::optional<WorldPos> pos{};
  std::optional<WorldPos> direction{};
  CAbility ability{};
  int32_t num = 0;
  Enum::OrderPriority priority = Enum::OrderPriority::StandardCast;
  Duration dedup_window = Duration{0.05f};
  bool queue = false;
  bool show_effects = true;
  bool force_minimap = false;
  uint32_t module = 0;

  // Low-level equivalent, exposed so authors can bypass Submit and talk to
  // the L0 verb directly with byte-identical content. ttl_ms defaults to
  // the host default; pass the SubmitWithTag ttl through here so a custom
  // ttl renders the same bytes the Submit path emits.
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  TaggedOrderAbi ToAbi(OrderTag tag,
                       uint32_t ttl_ms = detail::kDefaultOrderTtlMs) const noexcept {
    const WorldPos p = pos.value_or(WorldPos{});
    const WorldPos d = direction.value_or(WorldPos{});
    TaggedOrderAbi req{};
    req.order.order = order;
    req.order.issuer = issuer.Id();
    req.order.target_unit = target.Id();
    req.order.target_pos = Vec3{p.x, p.y, p.z};
    req.order.ability = ability.Id();
    req.order.queue = queue;
    req.order.is_from_script = true;
    req.order.vector_direction = Vec3{d.x, d.y, d.z};
    req.order.int_param = num;
    req.order.show_effects = show_effects;
    req.tag_hash = TagHash(tag);
    req.priority = static_cast<int32_t>(priority);
    req.ttl_ms = ttl_ms;
    req.dedup_window_sec = dedup_window.ToSeconds().value();
    req.force_minimap = force_minimap;
    return req;
  }
};

enum class OrderError : uint8_t {
  NoBridge = 0,   // host Orders_SubmitTagged verb absent (MockWorld: unbound)
  BadOrder,       // UnitOrder::None or unknown id
  BadIssuer,      // issuer handle invalid
  BadTarget,      // verb requires a target (see kOrderDescriptors) but none
  BadAbility,     // verb requires an ability but none
  Vetoed,         // dropped by ResolveStage, never reached the host
  BadPosition,    // verb requires a ground pos (kOrderArgPos) but none given
  BadDirection,   // verb requires a facing (kOrderArgDir) but none given
  Denied,         // verb present but host refused: dedup window or a
                  // higher-priority lease/arbitration won (see
                  // host/src/detail/umbrella_phase3.inl)
  WrongPhase,     // SubmitGated outside TickPhase::Orders (emitted never)
  // B3-24-REMOVE (plan_v3 B3-2 §A-26, Q-30: бюджетов времени на плагин
  // нет — только фиксированный сторож 250 мс/3 с; ограничение частоты приказов
  // требует движок и живёт в Humanizer, не в бюджете). Значение остаётся до
  // В3-24 ради ABI-совместимости, новый код его не проверяет.
  BudgetExhausted, // Humanizer tick budget spent (OrdersCanBeCastedThisTick)
  EmptyOption,    // an empty fn::Option was awaited inside a Result<_, OrderError> coroutine
  Internal,       // coroutine frame allocation failure and other SDK-internal failures
  Timeout,        // TicketStage wait gave up: V1 transport confirms only the
                  // publish (Acked); Started/Done need a host Note* that never came
  Stale,          // SAM-204 M-07: target/issuer changed between decision and
                  // send (optimistic world-version check in OrderCtx::CheckFresh)
  NoAck,          // SAM-209 M-03: Sent but never Acked within the expected
                  // confirmation window (default 3x median latency, see
                  // dota::order_pipe::LatencyEstimator); the intent is
                  // retried by reconcilers (Y-12), never by hand re-send
};
// What: human-readable text for the error value (static string, never null).
// Low-level: pure switch, no host verbs.
// Cost: no allocations, no locks, constexpr.
// Thread: any thread, any tick phase.
// Unit: —
// Thread level: Any
// Phase: any thread, any tick phase.
// Price: Cheap — no allocations, no locks, constexpr.
// Source: —
constexpr const char *Describe(OrderError e) noexcept {
  switch (e) {
  case OrderError::NoBridge: return "host order verb missing";
  case OrderError::BadOrder: return "unknown or empty order";
  case OrderError::BadIssuer: return "invalid issuer";
  case OrderError::BadTarget: return "target required";
  case OrderError::BadAbility: return "ability required";
  case OrderError::Vetoed: return "vetoed before reaching the host";
  case OrderError::BadPosition: return "ground position required";
  case OrderError::BadDirection: return "direction required";
  case OrderError::Denied: return "refused by the host";
  case OrderError::WrongPhase: return "submitted outside the orders phase";
  case OrderError::BudgetExhausted: return "humanizer tick budget spent";
  case OrderError::EmptyOption: return "empty Option awaited";
  case OrderError::Internal: return "internal SDK failure";
  case OrderError::Timeout: return "stage wait timed out";
  case OrderError::Stale: return "target or issuer changed since the decision";
  case OrderError::NoAck: return "ack never arrived within the expected window";
  }
  return "unknown OrderError";
}

}  // namespace dota::orders

namespace fn {
template <> struct ErrorTraits<::dota::orders::OrderError> {
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  static constexpr ::dota::orders::OrderError EmptyOption() noexcept {
    return ::dota::orders::OrderError::EmptyOption;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  static constexpr ::dota::orders::OrderError OutOfMemory() noexcept {
    return ::dota::orders::OrderError::Internal;
  }
};
}  // namespace fn

namespace dota::orders {

struct OrderReceipt {
  OrderTag tag{};
  Enum::UnitOrder order = Enum::UnitOrder::None;
};

// Looks up the required-arg bitmask for an order id from the generated
// descriptor table (dota/generated/orders.gen.hpp, same IR source as the
// per-order helpers). Returns 0xFF for unknown ids (fail-closed: the game
// may have removed the verb, see Submit).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline uint8_t RequiredArgs(Enum::UnitOrder order) noexcept {
  for (const auto &d : Enum::kOrderDescriptors) {
    if (d.id == order)
      return d.args;
  }
  return 0xFFu;
}

// The descriptor row itself, or nullptr for unknown ids.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline const Enum::OrderDescriptor *
FindDescriptor(Enum::UnitOrder order) noexcept {
  for (const auto &d : Enum::kOrderDescriptors) {
    if (d.id == order)
      return &d;
  }
  return nullptr;
}

namespace detail_orders {

inline bool PublishesTarget(uint8_t args) noexcept {
  return (args & Enum::kOrderArgTarget) != 0;
}
inline bool PublishesAbility(uint8_t args) noexcept {
  return (args & Enum::kOrderArgAbility) != 0;
}
inline bool PublishesPosition(uint8_t args) noexcept {
  return (args & Enum::kOrderArgPos) != 0;
}
inline bool PublishesDirection(uint8_t args) noexcept {
  return (args & Enum::kOrderArgDir) != 0;
}

// What: финитность координаты M-06 fail-closed (NaN И ±Inf — не спека).
// NaN ловит `v == v`, Inf — сравнение с пределами: <limits> — constexpr,
// внешних символов не тянет (тот же приём, что в vscript_global.hpp).
// Low-level: чистые сравнения float, без вербов хоста.
// Cost: ноль.
// Thread: любой поток.
constexpr bool IsFiniteCoord(float v) noexcept {
  return v == v && v != std::numeric_limits<float>::infinity() &&
         v != -std::numeric_limits<float>::infinity();
}

// What: финитность точки мира (все три компоненты) для спеки и нормализации.
// Low-level: IsFiniteCoord x/y/z, без вербов хоста.
// Cost: ноль.
// Thread: любой поток.
constexpr bool IsFinitePos(WorldPos p) noexcept {
  return IsFiniteCoord(p.x) && IsFiniteCoord(p.y) && IsFiniteCoord(p.z);
}

} // namespace detail_orders

// The single core submit (SAM-62 §3.4). Validates the builder against the
// generated descriptor table, emits through the L0 Orders_SubmitTagged verb
// with the caller-provided tag, and returns the receipt on acceptance, never
// throws. Use Submit for the common path (it mints the tag for you).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline fn::Result<OrderReceipt, OrderError>
SubmitWithTag(const OrderBuilder &b, OrderTag tag,
              uint32_t ttl_ms = detail::kDefaultOrderTtlMs) noexcept {
  if (!detail::g_Api || !detail::g_Api->Orders_SubmitTagged)
    return fn::Result<OrderReceipt, OrderError>::MakeErr(OrderError::NoBridge);
  // Fail-closed tag: seq=0 is never minted by NextTag; reject instead of
  // emitting an untraceable order (reachable only from the SDK itself).
  if (!tag.IsValid())
    return fn::Result<OrderReceipt, OrderError>::MakeErr(OrderError::BadOrder);
  if (b.order == Enum::UnitOrder::None)
    return fn::Result<OrderReceipt, OrderError>::MakeErr(OrderError::BadOrder);
  if (!b.issuer.IsValid())
    return fn::Result<OrderReceipt, OrderError>::MakeErr(OrderError::BadIssuer);
  // Unknown order id: not in the generated roster, refuse rather than emit
  // a verb the game update may have removed (fail-closed patch behavior).
  const uint8_t args = RequiredArgs(b.order);
  if (args == 0xFFu)
    return fn::Result<OrderReceipt, OrderError>::MakeErr(OrderError::BadOrder);
  if (detail_orders::PublishesTarget(args) && !b.target.IsValid())
    return fn::Result<OrderReceipt, OrderError>::MakeErr(OrderError::BadTarget);
  if (detail_orders::PublishesAbility(args) && !b.ability.IsValid())
    return fn::Result<OrderReceipt, OrderError>::MakeErr(OrderError::BadAbility);
  // Every kOrderArgPos/kOrderArgDir bit is enforced against explicit
  // presence (OrderBuilder::pos/direction are optional): WorldPos{0,0,0} is
  // a reachable map point, so a zero vector must submit rather than fail.
  // A disengaged field fails closed instead of emitting a junk order.
  // kOrderArgNum has no fail-closed sentinel: 0 is a legal int_param payload
  // (combine-lock flag, stash slot 0), so presence cannot be inferred from
  // the value and no value check applies.
  if (detail_orders::PublishesPosition(args) && !b.pos.has_value())
    return fn::Result<OrderReceipt, OrderError>::MakeErr(OrderError::BadPosition);
  if (detail_orders::PublishesDirection(args) && !b.direction.has_value())
    return fn::Result<OrderReceipt, OrderError>::MakeErr(OrderError::BadDirection);
  TaggedOrderAbi req = b.ToAbi(tag, ttl_ms);
  if (!detail::g_Api->Orders_SubmitTagged(req))
    return fn::Result<OrderReceipt, OrderError>::MakeErr(OrderError::Denied);
  return fn::Result<OrderReceipt, OrderError>::MakeOk(OrderReceipt{tag, b.order});
}

// Mint-a-tag Submit: assigns the SDK tag, then follows SubmitWithTag.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline fn::Result<OrderReceipt, OrderError>
Submit(const OrderBuilder &b, uint32_t ttl_ms = detail::kDefaultOrderTtlMs) noexcept {
  return SubmitWithTag(b, NextTag(b.module), ttl_ms);
}

// ---- Order decisions: typed Allow / Veto / Rewrite events with tag -----
//
// A decision is a value the author computes before Submit: Allow passes the
// proposal through, Veto drops it (ResolveStage reports OrderError::Vetoed
// without touching the host), Rewrite submits the mutated proposal.
// No new ABI: decisions are plain data over the existing Submit path.
// (OrderStage is the old name, kept as an alias.)

enum class OrderDecision : uint8_t {
  Allow = 0,
  Veto,
  Rewrite,
};

using OrderStage = OrderDecision;

struct OrderStageEvent {
  OrderTag tag{};
  OrderBuilder proposal{};
  OrderDecision stage = OrderDecision::Allow;
  const char *reason = nullptr; // static text only, may be null
};

// Pure stage policy over existing arbitration state: under manual override
// or a foreign claim the order is vetoed, otherwise allowed. Inputs are
// explicit booleans (call orders::IsUnderManualOverride /
// IsUnitClaimedByOther above to obtain them); this header stays
// dependency-free.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline OrderStageEvent ReviewOrder(const OrderBuilder &proposal,
                                  bool under_manual_override,
                                  bool claimed_by_other) noexcept {
  OrderStageEvent ev{};
  // Mint the tag up front so the event is never observed with an invalid
  // tag; ResolveStage reuses it for the emitted order (assigned once).
  ev.tag = NextTag(proposal.module);
  ev.proposal = proposal;
  if (under_manual_override) {
    ev.stage = OrderDecision::Veto;
    ev.reason = "manual override";
  } else if (claimed_by_other) {
    ev.stage = OrderDecision::Veto;
    ev.reason = "claimed by other";
  } else {
    ev.stage = OrderDecision::Allow;
  }
  return ev;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline fn::Result<OrderReceipt, OrderError>
ResolveStage(OrderStageEvent &ev) noexcept {
  if (ev.stage == OrderDecision::Veto)
    return fn::Result<OrderReceipt, OrderError>::MakeErr(OrderError::Vetoed);
  // Rewrite and Allow both submit the (possibly mutated) proposal with the
  // event's tag (minted by ReviewOrder, or here for hand-built events), so
  // the receipt matches the emitted order.
  if (!ev.tag.IsValid())
    ev.tag = NextTag(ev.proposal.module);
  return SubmitWithTag(ev.proposal, ev.tag);
}

// ---- Humanizer-as-platform: one order policy, gated on Orders phase -----
//
// Every gate an order must pass — phase, Humanizer tick budget, manual
// override, foreign claim — composed in this single function. Inputs are
// explicit values (call IsUnderManualOverride / IsUnitClaimedByOther above
// and Humanizer::OrdersCanBeCastedThisTick (dota/human.hpp) to obtain
// them); this header stays dependency-free, like ReviewOrder above.
// Fail-closed: any failed gate returns its reason, the host is untouched.

struct OrderGatePolicy {
  bool require_orders_phase = true;
  Duration manual_window = Duration{0.35f}; // informational: pass the matching read
  // B3-24-REMOVE (plan_v3 B3-2 §A-26, Q-30): поле-бюджет уходит вместе с
  // BudgetExhausted; лимит частоты приказов остаётся в Humanizer.
  int32_t min_budget = 1; // minimum Humanizer budget left to emit
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline bool SubmitTagged(const TaggedOrderAbi &ord) noexcept {
  if (!detail::g_Api || !detail::g_Api->Orders_SubmitTagged)
    return false;
  return detail::g_Api->Orders_SubmitTagged(ord);
}

inline bool
IssueTagged(Enum::UnitOrder order, CEntity issuer, CEntity target = {},
            Vector pos = {}, CAbility ability = {}, Hash32 tag_hash = 0,
            Enum::OrderPriority prio = Enum::OrderPriority::StandardCast,
            float dedup_window_sec = 0.05f, bool queue = false,
            bool force_minimap = false) noexcept {
  TaggedOrderAbi req{};
  req.order.order = order;
  req.order.issuer = issuer.Id();
  req.order.target_unit = target.Id();
  req.order.target_pos = pos;
  req.order.ability = ability.Id();
  req.order.queue = queue;
  req.order.is_from_script = true;
  req.tag_hash = tag_hash;
  req.priority = static_cast<int32_t>(prio);
  req.ttl_ms = detail::kDefaultOrderTtlMs;
  req.dedup_window_sec = dedup_window_sec;
  req.force_minimap = force_minimap;
  return SubmitTagged(req);
}

// Per-order typed submit helpers (MoveToPosition, AttackTarget, CastTarget,
// CastPosition, CastNoTarget and 39 more) are generated in
// dota/generated/orders_issue.gen.hpp from
// tools/codegen-cue/canonical_orders.cue: `X(issuer, args, OrderOpts)` plus
// a no-opts overload with the IR default priority, and the old positional
// tails kept as deprecated delegating wrappers (tag required, the rest
// defaulted, so partial tails keep compiling). The retired spelling MoveTo
// is deprecated the same way. CNPC unit methods (MoveTo, AttackTarget, Hold,
// Stop and the other ability-less orders) are generated into the same file;
// the (prio, queue) CNPC overloads above stay on the L0 Order_Submit path.

inline bool IsUnderManualOverride(CEntity unit,
                                  Duration window = Duration{0.35f}) noexcept {
  if (!unit.IsValid() || !detail::g_Api ||
      !detail::g_Api->Orders_IsUnderManualOverride)
    return false;
  return detail::g_Api->Orders_IsUnderManualOverride(unit.Id(), window.seconds);
}

inline bool ClaimUnit(CEntity unit, uint64_t owner_token, int32_t priority,
                      Duration duration = Duration{0.25f}) noexcept {
  if (!unit.IsValid() || !detail::g_Api || !detail::g_Api->Orders_ClaimUnit)
    return false;
  return detail::g_Api->Orders_ClaimUnit(unit.Id(), owner_token, priority,
                                         duration.seconds);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline void ReleaseUnit(CEntity unit, uint64_t owner_token) noexcept {
  if (unit.IsValid() && detail::g_Api && detail::g_Api->Orders_ReleaseUnit) {
    detail::g_Api->Orders_ReleaseUnit(unit.Id(), owner_token);
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline bool IsUnitClaimedByOther(CEntity unit, uint64_t owner_token) noexcept {
  if (!unit.IsValid() || !detail::g_Api ||
      !detail::g_Api->Orders_IsUnitClaimedByOther)
    return false;
  return detail::g_Api->Orders_IsUnitClaimedByOther(unit.Id(), owner_token);
}

// Thin wrappers over the Planner_* arbitration verbs (no new ABI): intent
// submit for one scoped order, plus scope preemption query and release.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline bool PlannerSubmitIntent(CEntity unit, uint8_t channel_mask,
                               int32_t priority, uint64_t scope_id,
                               const OrderEvent &order) noexcept {
  if (!unit.IsValid() || !detail::g_Api ||
      !detail::g_Api->Planner_SubmitIntent)
    return false;
  return detail::g_Api->Planner_SubmitIntent(unit.Id(), channel_mask, priority,
                                            scope_id, order);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline bool PlannerIsScopePreempted(uint64_t scope_id) noexcept {
  if (scope_id == 0 || !detail::g_Api ||
      !detail::g_Api->Planner_IsScopePreempted)
    return false;
  return detail::g_Api->Planner_IsScopePreempted(scope_id);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline void PlannerReleaseScope(uint64_t scope_id) noexcept {
  if (scope_id != 0 && detail::g_Api && detail::g_Api->Planner_ReleaseScope)
    detail::g_Api->Planner_ReleaseScope(scope_id);
}

class UnitLeaseGuard {
  CEntity unit_{};
  uint64_t owner_token_ = 0;
  bool acquired_ = false;

public:
  UnitLeaseGuard() noexcept = default;
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  UnitLeaseGuard(CEntity unit, uint64_t owner_token, int32_t priority,
                 Duration duration = Duration{0.25f}) noexcept
      : unit_(unit), owner_token_(owner_token) {
    acquired_ = ClaimUnit(unit_, owner_token_, priority, duration);
  }
  UnitLeaseGuard(const UnitLeaseGuard &) = delete;
  UnitLeaseGuard &operator=(const UnitLeaseGuard &) = delete;
  UnitLeaseGuard(UnitLeaseGuard &&other) noexcept
      : unit_(other.unit_), owner_token_(other.owner_token_),
        acquired_(other.acquired_) {
    other.acquired_ = false;
  }
  UnitLeaseGuard &operator=(UnitLeaseGuard &&other) noexcept {
    if (this != &other) {
      Release();
      unit_ = other.unit_;
      owner_token_ = other.owner_token_;
      acquired_ = other.acquired_;
      other.acquired_ = false;
    }
    return *this;
  }
  ~UnitLeaseGuard() noexcept { Release(); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  bool Acquired() const noexcept { return acquired_; }
  explicit operator bool() const noexcept { return acquired_; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  void Release() noexcept {
    if (acquired_) {
      ReleaseUnit(unit_, owner_token_);
      acquired_ = false;
    }
  }
};

// ---- Humanizer-as-platform: one order policy, gated on Orders phase -----
// (канонический дом SubmitTagged/IssueTagged/арбитража выше — перенесено
// из umbrella_parity.hpp, SAM-63 §4.3)

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline fn::Result<OrderReceipt, OrderError>
SubmitGated(const OrderBuilder &proposal, const OrderGatePolicy &policy,
            bool under_manual_override, bool claimed_by_other,
            int32_t budget_left) noexcept {
  if (policy.require_orders_phase &&
      PhaseBeacon::Current() != TickPhase::Orders)
    return fn::Result<OrderReceipt, OrderError>::MakeErr(
        OrderError::WrongPhase);
  if (budget_left < policy.min_budget)
    return fn::Result<OrderReceipt, OrderError>::MakeErr(
        OrderError::BudgetExhausted);
  OrderStageEvent ev =
      ReviewOrder(proposal, under_manual_override, claimed_by_other);
  return ResolveStage(ev);
}

// Async submit (SAM-59): the same Submit deferred to the next game tick,
// awaitable from a dota::Task coroutine. Completes with the Submit result as
// a VALUE (both Ok receipt and Err validation travel the value channel; the
// sender never emits transport SetError), so `co_await` yields
// Result<OrderReceipt, OrderError> directly. Low-level equivalent:
//   orders::Submit(builder, ttl) called from a GameTick dispatch.
struct SubmitSender : fn::exec::detail::SenderTag {
  using value_type = fn::Result<OrderReceipt, OrderError>;
  using error_type = fn::exec::ExecError;
  static constexpr bool kNeedsMainTick = true;

  OrderBuilder builder{};
  uint32_t ttl_ms = detail::kDefaultOrderTtlMs;

  // NOTE: explicit ctor (not aggregate init): the SenderTag base must not
  // consume the first braced element (MSVC C2440).
  constexpr SubmitSender(const OrderBuilder &b,
                         uint32_t ttl = detail::kDefaultOrderTtlMs) noexcept
      : builder(b), ttl_ms(ttl) {}

  template <typename Rcvr> struct Op {
    OrderBuilder builder{};
    uint32_t ttl_ms = detail::kDefaultOrderTtlMs;
    Rcvr rcvr;

    void Start() noexcept {
      fn::exec::GameTick().Enqueue(&Dispatch, this);
    }

    static void Dispatch(void *ctx) noexcept {
      auto *self = static_cast<Op *>(ctx);
      if constexpr (requires(const Rcvr &r) { r.Abandoned(); }) {
        if (self->rcvr.Abandoned()) {
          self->rcvr.SetStopped();
          return;
        }
      }
      self->rcvr.SetValue(Submit(self->builder, self->ttl_ms));
    }
  };

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
    return Op<Rcvr>{builder, ttl_ms, std::move(rcvr)};
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) const &noexcept {
    return Op<Rcvr>{builder, ttl_ms, std::move(rcvr)};
  }
};

// What: fire-and-forget sender over Submit (receipt следующим тиком).
// Low-level: SubmitWithTag через Orders_SubmitTagged; без новых вербов.
// Cost: один верб; no allocation, no locks.
// Thread: game thread only.
//
// B3-24-REMOVE (plan_v3 B3-2 §A-26): помечен к удалению вместе с новым API
// (глаголы Live<T>/GameCtx::Orders не требуют (void)co_await).
// Unit: —
// Thread level: Game
// Phase: game thread only. B3-24-REMOVE (plan_v3 B3-2 §A-26): помечен к удалению вместе с новым API (глаголы Live<T>/GameCtx::Orders не требуют (void)co_await).
// Price: Cheap — один верб; no allocation, no locks.
// Source: —
[[deprecated("orders::SubmitAsync is scheduled for removal in V3-24: use "
             "Draft::Submit() or GameCtx::Orders()/Live<T> verbs; see "
             "docs/api_migration.md")]]
inline SubmitSender
SubmitAsync(const OrderBuilder &b,
            uint32_t ttl_ms = detail::kDefaultOrderTtlMs) noexcept {
  return SubmitSender{b, ttl_ms};
}

// ---- SAM-75 Part C: typed order factories (opt-in high layer) --------------
//
//   co_await orders::draft::CastNoTarget(me, phase)
//       .Priority<Enum::OrderPriority::InstantPhase>()
//       .Tag<SugarModule::Orbwalk>()
//       .SubmitAsync();
//   orders::draft::Move(me, pos).Queue().Ttl(300_ms).Submit();
//
// Low-level equivalent (ручной OrderBuilder + Submit, те же байты; транспорт —
// тот же Orders_SubmitTagged, прямые Order_Submit call-site'ы не трогаем):
//
//   orders::OrderBuilder b{};
//   b.order = Enum::UnitOrder::CastNoTarget; b.issuer = me; b.ability = phase;
//   b.priority = Enum::OrderPriority::InstantPhase; b.module = 11;
//   const auto rc = orders::Submit(b);  // или co_await orders::SubmitAsync(b)
//
// Имена: фабрики живут в orders::draft::, потому что короткие имена
// CastTarget/CastPosition/CastNoTarget/Stop уже заняты сгенерированными
// fire-and-forget хелперами (orders_issue.gen.hpp, правки generated руками
// запрещены, прогон кодогена — отдельным шагом владельца). Параллельного
// транспорта/валидации нет: Draft компонует тот же OrderBuilder и тот же
// Submit/SubmitAsync.
//
// Draft<Kind> содержит только поля, допустимые для этого ордера: наличие
// Target/Ability/Pos/Dir проверяется requires по generated-дескриптору
// (Enum::FindOrderDescriptor), поэтому CastNoTarget(...).Target(x) не
// компилируется. Draft — значение: копируется, Builder() показывает собранные
// поля, скрытого состояния и аллокаций нет.
namespace draft_detail {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
template <Enum::UnitOrder K> consteval uint8_t ArgsOf() noexcept {
  const auto *d = Enum::FindOrderDescriptor(K);
  return d != nullptr ? d->args : 0xFFu;
}
template <Enum::UnitOrder K>
concept HasTarget = (ArgsOf<K>() & Enum::kOrderArgTarget) != 0u;
template <Enum::UnitOrder K>
concept HasAbility = (ArgsOf<K>() & Enum::kOrderArgAbility) != 0u;
template <Enum::UnitOrder K>
concept HasPos = (ArgsOf<K>() & Enum::kOrderArgPos) != 0u;
template <Enum::UnitOrder K>
concept HasDir = (ArgsOf<K>() & Enum::kOrderArgDir) != 0u;

} // namespace draft_detail

namespace draft {

template <Enum::UnitOrder Kind> struct Draft {
  OrderBuilder builder{};
  uint32_t ttl_ms = detail::kDefaultOrderTtlMs;

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  Draft &Queue(bool q = true) noexcept {
    builder.queue = q;
    return *this;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  template <Enum::OrderPriority P> Draft &Priority() noexcept {
    builder.priority = P;
    return *this;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  Draft &Priority(Enum::OrderPriority p) noexcept {
    builder.priority = p;
    return *this;
  }
  // NTTP-вариант: .Tag<SugarModule::Orbwalk>() (любая константа,
  // приводимая к uint32_t) либо runtime .Tag(module)/.Tag(OrderTag).
  template <auto M>
    requires(requires { static_cast<uint32_t>(M); })  // scoped enums too
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  Draft &Tag() noexcept {
    builder.module = static_cast<uint32_t>(M);
    return *this;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  Draft &Tag(uint32_t m) noexcept {
    builder.module = m;
    return *this;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  Draft &Tag(OrderTag t) noexcept {
    builder.module = t.module;
    return *this;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  Draft &Ttl(Duration d) noexcept {
    ttl_ms = d.seconds >= 0.0f
                 ? static_cast<uint32_t>(d.seconds * 1000.0f)
                 : 0u;
    return *this;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  Draft &Target(CEntity t) noexcept
    requires(draft_detail::HasTarget<Kind>) {
    builder.target = t;
    return *this;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  Draft &Ability(CAbility a) noexcept
    requires(draft_detail::HasAbility<Kind>) {
    builder.ability = a;
    return *this;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  Draft &Pos(WorldPos p) noexcept requires(draft_detail::HasPos<Kind>) {
    builder.pos = p;
    return *this;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  Draft &Dir(WorldPos d) noexcept requires(draft_detail::HasDir<Kind>) {
    builder.direction = d;
    return *this;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  const OrderBuilder &Builder() const noexcept { return builder; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  fn::Result<OrderReceipt, OrderError> Submit() const noexcept {
    return ::dota::orders::Submit(builder, ttl_ms);
  }
  // What: B3-24-REMOVE alias of Draft::Submit() as a sender (A-26: no
  // (void)co_await in new code; receipt следующим тиком, см. Submit()).
  // Low-level: orders::SubmitAsync, тот же билдер и транспорт.
  // Cost: один верб; no allocation, no locks.
  // Thread: game thread only.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — один верб; no allocation, no locks.
  // Source: —
  [[deprecated("orders::draft::Draft::SubmitAsync is scheduled for removal in "
               "V3-24: use Draft::Submit() or GameCtx::Orders()/Live<T> "
               "verbs; see docs/api_migration.md")]]
  SubmitSender SubmitAsync() const noexcept {
    // Single warning at the user call site: the forward to the equally
    // deprecated orders::SubmitAsync below is an SDK-internal detail.
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4996)
#elif defined(__clang__) || defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif
    return ::dota::orders::SubmitAsync(builder, ttl_ms);
#if defined(_MSC_VER)
#pragma warning(pop)
#elif defined(__clang__) || defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
  }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Draft<Enum::UnitOrder::MoveToPosition> Move(CEntity issuer,
                                                  WorldPos pos) noexcept {
  Draft<Enum::UnitOrder::MoveToPosition> d{};
  d.builder.order = Enum::UnitOrder::MoveToPosition;
  d.builder.issuer = issuer;
  d.builder.pos = pos;
  return d;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Draft<Enum::UnitOrder::AttackTarget> Attack(CEntity issuer,
                                                  CEntity target) noexcept {
  Draft<Enum::UnitOrder::AttackTarget> d{};
  d.builder.order = Enum::UnitOrder::AttackTarget;
  d.builder.issuer = issuer;
  d.builder.target = target;
  return d;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Draft<Enum::UnitOrder::CastTarget> CastTarget(CEntity issuer,
                                                    CAbility ability,
                                                    CEntity target) noexcept {
  Draft<Enum::UnitOrder::CastTarget> d{};
  d.builder.order = Enum::UnitOrder::CastTarget;
  d.builder.issuer = issuer;
  d.builder.ability = ability;
  d.builder.target = target;
  return d;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Draft<Enum::UnitOrder::CastPosition>
CastPosition(CEntity issuer, CAbility ability, WorldPos pos) noexcept {
  Draft<Enum::UnitOrder::CastPosition> d{};
  d.builder.order = Enum::UnitOrder::CastPosition;
  d.builder.issuer = issuer;
  d.builder.ability = ability;
  d.builder.pos = pos;
  return d;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Draft<Enum::UnitOrder::CastNoTarget>
CastNoTarget(CEntity issuer, CAbility ability) noexcept {
  Draft<Enum::UnitOrder::CastNoTarget> d{};
  d.builder.order = Enum::UnitOrder::CastNoTarget;
  d.builder.issuer = issuer;
  d.builder.ability = ability;
  return d;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Draft<Enum::UnitOrder::HoldPosition> Hold(CEntity issuer) noexcept {
  Draft<Enum::UnitOrder::HoldPosition> d{};
  d.builder.order = Enum::UnitOrder::HoldPosition;
  d.builder.issuer = issuer;
  return d;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline Draft<Enum::UnitOrder::Stop> Stop(CEntity issuer) noexcept {
  Draft<Enum::UnitOrder::Stop> d{};
  d.builder.order = Enum::UnitOrder::Stop;
  d.builder.issuer = issuer;
  return d;
}

} // namespace draft

} // namespace dota::orders
