// Layered reference (SAM-62, owner amendment: no facades as ideology).
// Порядок мержа с SAM-63 (#12 поверх #11, layered_reference): SAM-62 идёт
// первой (этот файл — её эталон), SAM-63 ложится сверху и мигрирует её
// вызовы под канон §4.2 (GetAbsOrigin → Pos().ValueOr): конфликтов пулов
// нет (sam63_* — отдельные файлы), сьюты сосуществуют (RunSuite40Sam62 +
// RunSuite40Sam63, см. tests/fentanyl_sdk_tests.cpp).
// The same tick logic — chase the nearest living enemy hero, cast the first
// ready unit-target nuke when in range, else close distance — written three
// times, once per public layer:
//
//   (a) low-level only : raw detail::g_Api verbs + raw structs, no CEntity /
//       CNPC / World / Orders::Submit. Nothing is hidden: handles, offsets
//       (FieldId), constants and the ABI structs are all directly visible.
//   (b) core only      : thin domain types (World query, CAbility, CNPC), no
//       detail:: in the same tick. Every call is a transparent wrapper over
//       the verbs variant (a) uses.
//   (c) mixed          : core query + one detail:: read + Orders::Submit in
//       the same tick. Authors may drop a layer anywhere, line by line.
//
// Low-level equivalent of each upper-layer operation is shown inline, so any
// top-layer line decomposes to (a) by construction. Menu selects the layer;
// default is core.

#include <dota/orders.hpp>
#include <dota/script.hpp>

using namespace dota;

namespace ref_lowlevel {

// Nearest living non-dormant enemy hero, raw handles only.
// Core equivalent: World::Heroes().EnemiesOf(me).Alive().NotDormant().
inline bool NearestEnemy(Handle me, Handle &out_enemy, float &out_dist) {
  if (!detail::g_Api || !detail::g_Api->Heroes_GetAll)
    return false;
  const Vec3 my_pos = detail::g_Api->Entity_GetAbsOrigin(me);
  const auto my_team = detail::g_Api->Entity_GetTeamNum(me);
  bool found = false;
  float best = 1200.0f;
  for (Handle h : detail::g_Api->Heroes_GetAll()) {
    if (h.raw == me.raw || !detail::g_Api->Entity_IsAlive(h) ||
        detail::g_Api->Entity_IsDormant(h) ||
        detail::g_Api->Entity_GetTeamNum(h) == my_team)
      continue;
    const float d = my_pos.Dist2D(detail::g_Api->Entity_GetAbsOrigin(h));
    if (d < best) {
      best = d;
      out_enemy = h;
      found = true;
    }
  }
  out_dist = best;
  return found;
}

// First ready unit-target ability with the enemy inside its cast range.
// Core equivalent: me.FindAbility(...) + a.Ready() + a.Range().
inline bool ReadyNukeInRange(Handle me, Handle enemy, float dist,
                             Handle &out_ability) {
  if (!detail::g_Api || !detail::g_Api->NPC_GetAbilities ||
      !detail::g_Api->Ability_IsReady || !detail::g_Api->Ability_GetBehavior ||
      !detail::g_Api->Ability_GetCastRange)
    return false;
  Handle buf[16]{};
  const size_t n = detail::g_Api->NPC_GetAbilities(me, buf, 16);
  for (size_t i = 0; i < n; ++i) {
    const uint64_t beh = detail::g_Api->Ability_GetBehavior(buf[i]);
    constexpr uint64_t kUnitTarget =
        static_cast<uint64_t>(Enum::AbilityBehavior::UnitTarget);
    if ((beh & kUnitTarget) == 0)
      continue;
    if (!detail::g_Api->Ability_IsReady(buf[i]))
      continue;
    if (dist <= detail::g_Api->Ability_GetCastRange(buf[i])) {
      out_ability = buf[i];
      return true;
    }
  }
  return false;
}

// Direct order emission, no SDK tag/validation layer: raw counter, local tag
// mix, raw verb. Upper layers (CAbility::CastTarget, Orders::Submit) pack
// these same bytes; this path must not call orders:: helpers, so the layer
// boundary holds by construction, not by comment. The mix is byte-identical
// to orders::TagHash for module 0 (same two FNV steps, same dedup-window
// merge behavior on collision); only the sequence source is local.
inline uint32_t NextLowLevelSeq() noexcept {
  static uint32_t s_seq = 0;
  return ++s_seq;
}

inline void EmitTagged(Enum::UnitOrder kind, Handle me, Handle target,
                       Handle ability, Vec3 pos) {
  if (!detail::g_Api || !detail::g_Api->Orders_SubmitTagged)
    return;
  const uint32_t seq = NextLowLevelSeq();
  // orders::TagHash{module 0, seq} step for step (module slot mixed first,
  // exactly like the L1 Submit path, so tag bytes match across layers).
  uint32_t h = 2166136261u;
  h ^= 0u; // module 0 (unspecified slot)
  h *= 16777619u;
  h ^= seq;
  h *= 16777619u;
  TaggedOrderAbi req{};
  req.order.order = static_cast<OrderType>(kind);
  req.order.issuer = me;
  req.order.target_unit = target;
  req.order.target_pos = pos;
  req.order.ability = ability;
  req.order.is_from_script = true;
  req.tag_hash = h != 0u ? h : 1u;
  req.ttl_ms = detail::kDefaultOrderTtlMs;
  detail::g_Api->Orders_SubmitTagged(req);
}

inline void Tick() {
  if (!detail::g_Api)
    return;
  const Handle me = detail::g_Api->Heroes_GetLocal();
  if (!me.IsValid() || !detail::g_Api->Entity_IsAlive(me))
    return;
  Handle enemy{};
  float dist = 0.0f;
  if (!NearestEnemy(me, enemy, dist))
    return;
  Handle nuke{};
  if (ReadyNukeInRange(me, enemy, dist, nuke)) {
    EmitTagged(Enum::UnitOrder::CastTarget, me, enemy, nuke, Vec3{});
    return;
  }
  EmitTagged(Enum::UnitOrder::MoveToPosition, me, Handle{}, Handle{},
             detail::g_Api->Entity_GetAbsOrigin(enemy));
}

} // namespace ref_lowlevel

namespace ref_core {

// Same logic, core layer only: no detail:: anywhere in this namespace.
// Each line unwraps to the ref_lowlevel verb calls above:
//   script::Me()              -> Heroes_GetLocal
//   World::Heroes()...        -> Heroes_GetAll + Entity_* filters
//   DistanceTo                -> Entity_GetAbsOrigin + Dist2D
//   FindAbility/IsReady/Range -> NPC_GetAbilities + Ability_* verbs
//   CastTarget/MoveTo         -> Orders_SubmitTagged (see ref_mixed)
inline void Tick() {
  if (!script::Playing())
    return;
  const CHero me = script::Me();
  if (!me.IsValid() || !me.IsAlive())
    return;
  CNPC target{};
  float best = 1200.0f;
  for (CHero enemy : ::dota::Entities::Heroes().EnemiesOf(me).Alive().NotDormant()) {
    const float d = me.DistanceTo(enemy).units;
    if (d < best) {
      best = d;
      target = enemy;
    }
  }
  if (!target.IsValid())
    return;
  if (auto nuke = me.FindAbility([best](const CAbility &a) {
        constexpr uint64_t kUnitTarget =
            static_cast<uint64_t>(Enum::AbilityBehavior::UnitTarget);
        return (static_cast<uint64_t>(a.Behavior()) & kUnitTarget) != 0 &&
               a.Ready() && best <= a.Range().units;
      })) {
    nuke->CastTarget(target); // low-level: EmitTagged(CastTarget, ...) above
    return;
  }
  const Vector p = target.Pos().ValueOr(Vector{});
  me.MoveTo(p, orders::OrderOpts{.prio = Enum::OrderPriority::Move}); // low-level: EmitTagged(MoveToPosition, ...) above
}

} // namespace ref_core

namespace ref_mixed {

// Core query, one raw read, one explicit Submit: layers compose line by line.
inline void Tick() {
  if (!script::Playing())
    return;
  const CHero me = script::Me();
  if (!me.IsValid() || !me.IsAlive() || !detail::g_Api)
    return;
  CNPC target{};
  float best = 1200.0f;
  for (CHero enemy : ::dota::Entities::Heroes().EnemiesOf(me).Alive().NotDormant()) {
    const float d = me.DistanceTo(enemy).units;
    if (d < best) {
      best = d;
      target = enemy;
    }
  }
  if (!target.IsValid())
    return;
  auto nukes = me.FindAbility([](const CAbility &a) {
    constexpr uint64_t kUnitTarget =
        static_cast<uint64_t>(Enum::AbilityBehavior::UnitTarget);
    return (static_cast<uint64_t>(a.Behavior()) & kUnitTarget) != 0 &&
           a.Ready();
  });
  if (!nukes.HasValue())
    return;
  // The single dropped-down line: raw cast range instead of a.Range().
  const float range =
      detail::g_Api->Ability_GetCastRange(nukes.Value().Id());
  orders::OrderBuilder b{};
  if (best <= range) {
    b.order = Enum::UnitOrder::CastTarget;
    b.target = target;
    b.ability = nukes.Value();
  } else {
    b.order = Enum::UnitOrder::MoveToPosition;
    const Vector p = target.Pos().ValueOr(Vector{});
    b.pos = WorldPos{p.x, p.y, p.z};
  }
  b.issuer = me;
  b.queue = false;
  const auto rc = orders::Submit(b);
  (void)rc;
}

} // namespace ref_mixed

class LayeredReference {
  UI::Var<int> layer_{"layers/ref", 1, 0, 2};

public:
  bool OnLoad() {
    Log::Info("layered reference loaded: 0=low-level 1=core 2=mixed");
    return true;
  }

  void OnUpdate() {
    switch (layer_.Get()) {
    case 0:
      ref_lowlevel::Tick();
      break;
    case 2:
      ref_mixed::Tick();
      break;
    case 1:
    default:
      ref_core::Tick();
      break;
    }
  }
};

DOTA_SCRIPT(LayeredReference)
