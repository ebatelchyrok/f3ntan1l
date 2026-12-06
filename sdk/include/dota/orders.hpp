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
#include "fn/result.hpp"

namespace dota::orders {

// Strong order tag, assigned by the SDK (SAM-62 §3.4). `module` is the
// caller plugin slot (0 = unspecified); `seq` is assigned by Submit via
// NextTag and is unique per module until the 32-bit counter wraps or the
// module reloads (documented, not hidden: see NextTag).
struct OrderTag {
  uint32_t module = 0;
  uint32_t seq = 0;

  constexpr bool IsValid() const noexcept { return seq != 0; }
  constexpr bool operator==(const OrderTag &) const noexcept = default;
};

// Monotonic per-module sequence source. Game thread only (the game loop is
// single-threaded); a hot reload restarts the sequence, which is safe
// because dedup/override keys are (module, seq) pairs scoped by ttl.
inline uint32_t NextOrderSeq() noexcept {
  static uint32_t s_seq = 0;
  return ++s_seq;
}

inline OrderTag NextTag(uint32_t module = 0) noexcept {
  return OrderTag{module, NextOrderSeq()};
}

// Packs an SDK tag into the ABI tag_hash slot. The mix keeps module identity
// visible to arbitration while spreading sequential seq values; collisions
// only ever merge dedup windows, never fabricate orders.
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
struct OrderBuilder {
  Enum::UnitOrder order = Enum::UnitOrder::None;
  CEntity issuer{};
  CEntity target{};
  WorldPos pos{};
  WorldPos direction{};
  CAbility ability{};
  int32_t num = 0;
  Enum::OrderPriority priority = Enum::OrderPriority::StandardCast;
  Duration dedup_window = Duration{0.05f};
  bool queue = false;
  bool show_effects = true;
  bool force_minimap = false;
  uint32_t module = 0;

  // Low-level equivalent, exposed so authors can bypass Submit and talk to
  // the L0 verb directly with byte-identical content.
  TaggedOrderAbi ToAbi(OrderTag tag) const noexcept {
    TaggedOrderAbi req{};
    req.order.order = order;
    req.order.issuer = issuer.Id();
    req.order.target_unit = target.Id();
    req.order.target_pos = Vec3{pos.x, pos.y, pos.z};
    req.order.ability = ability.Id();
    req.order.queue = queue;
    req.order.is_from_script = true;
    req.order.vector_direction = Vec3{direction.x, direction.y, direction.z};
    req.order.int_param = num;
    req.order.show_effects = show_effects;
    req.tag_hash = TagHash(tag);
    req.priority = static_cast<int32_t>(priority);
    req.ttl_ms = detail::kDefaultOrderTtlMs;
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
  WrongPhase,     // SubmitGated outside TickPhase::Orders (emitted never)
  BudgetExhausted, // Humanizer tick budget spent (OrdersCanBeCastedThisTick)
};

struct OrderReceipt {
  OrderTag tag{};
  Enum::UnitOrder order = Enum::UnitOrder::None;
};

// Looks up the required-arg bitmask for an order id from the generated
// descriptor table (dota/generated/orders.gen.hpp, same IR source as the
// per-order helpers). Returns 0xFF for unknown ids (fail-closed: the game
// may have removed the verb, see Submit).
inline uint8_t RequiredArgs(Enum::UnitOrder order) noexcept {
  for (const auto &d : Enum::kOrderDescriptors) {
    if (d.id == order)
      return d.args;
  }
  return 0xFFu;
}

// The descriptor row itself, or nullptr for unknown ids.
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

} // namespace detail_orders

// The single core submit (SAM-62 §3.4). Validates the builder against the
// generated descriptor table, assigns the SDK tag, and emits through the L0
// Orders_SubmitTagged verb. Returns the receipt on acceptance, never throws.
inline fn::Result<OrderReceipt, OrderError>
Submit(const OrderBuilder &b, uint32_t ttl_ms = detail::kDefaultOrderTtlMs) noexcept {
  if (!detail::g_Api || !detail::g_Api->Orders_SubmitTagged)
    return fn::Result<OrderReceipt, OrderError>::MakeErr(OrderError::NoBridge);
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
  const OrderTag tag = NextTag(b.module);
  TaggedOrderAbi req = b.ToAbi(tag);
  req.ttl_ms = ttl_ms;
  if (!detail::g_Api->Orders_SubmitTagged(req))
    return fn::Result<OrderReceipt, OrderError>::MakeErr(OrderError::NoBridge);
  return fn::Result<OrderReceipt, OrderError>::MakeOk(OrderReceipt{tag, b.order});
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
inline OrderStageEvent ReviewOrder(const OrderBuilder &proposal,
                                  bool under_manual_override,
                                  bool claimed_by_other) noexcept {
  OrderStageEvent ev{};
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

inline fn::Result<OrderReceipt, OrderError>
ResolveStage(OrderStageEvent &ev) noexcept {
  if (ev.stage == OrderDecision::Veto)
    return fn::Result<OrderReceipt, OrderError>::MakeErr(OrderError::Vetoed);
  // Rewrite and Allow both submit the (possibly mutated) proposal; the tag
  // is assigned once, here, so the receipt matches the emitted order.
  fn::Result<OrderReceipt, OrderError> r = Submit(ev.proposal);
  if (r.IsOk())
    ev.tag = r.Value().tag;
  return r;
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
  int32_t min_budget = 1; // minimum Humanizer budget left to emit
};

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
// tools/codegen-cue/canonical_orders.cue. The retired handwritten spelling
// MoveTo survives as a thin generated wrapper; AttackTarget, CastTarget and
// CastNoTarget keep their call shapes through new defaults.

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

inline void ReleaseUnit(CEntity unit, uint64_t owner_token) noexcept {
  if (unit.IsValid() && detail::g_Api && detail::g_Api->Orders_ReleaseUnit) {
    detail::g_Api->Orders_ReleaseUnit(unit.Id(), owner_token);
  }
}

inline bool IsUnitClaimedByOther(CEntity unit, uint64_t owner_token) noexcept {
  if (!unit.IsValid() || !detail::g_Api ||
      !detail::g_Api->Orders_IsUnitClaimedByOther)
    return false;
  return detail::g_Api->Orders_IsUnitClaimedByOther(unit.Id(), owner_token);
}

class UnitLeaseGuard {
  CEntity unit_{};
  uint64_t owner_token_ = 0;
  bool acquired_ = false;

public:
  UnitLeaseGuard() noexcept = default;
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

  bool Acquired() const noexcept { return acquired_; }
  explicit operator bool() const noexcept { return acquired_; }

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

} // namespace dota::orders
