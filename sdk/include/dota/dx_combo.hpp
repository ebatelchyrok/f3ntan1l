#pragma once

// dota::dx combo glue — отдельный header, чтобы не раздувать все TU,
// включающие dx.hpp (C1060 heap exhaustion при /O2).
//
//   #include <dota/dx_combo.hpp>
//
// Всё header-only, noexcept, без новых ABI-функций: поверх сгенерированных
// ItemId/AbilityId (FNV-1a) и существующего combo::PlanCombo/CommitCombo.

#include "dota/combo.hpp"
#include "dota/dx.hpp"

#include <span>

namespace dota::dx {

// Combo glue over combo::PlanCombo/CommitCombo: plan once, fire once.
// Pool order is caller priority; mana budget and JudgeOn enforced inside.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Pool>
inline bool TryCombo(const CHero &me, const CNPC &target,
                     const Pool &pool) noexcept {
  if (!Ready(me) || !target || !target.IsAlive())
    return false;
  if constexpr (requires {
                  pool.data();
                  pool.size();
                }) {
    if (pool.size() == 0 || pool.size() > 8)
      return false;
    CAbility tmp[8]{};
    for (size_t i = 0; i < pool.size(); ++i)
      tmp[i] = pool[i];
    auto plan = combo::PlanCombo(me, target,
                                 std::span<const CAbility>{tmp, pool.size()});
    if (!plan.HasValue())
      return false;
    return combo::CommitCombo(me, *plan);
  } else {
    return false;
  }
}

// Tick-paced combo owner: keep one per script (member), HotState-compatible
// POD.
using Sequencer = combo::Sequencer;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryComboTick(Sequencer &seq, const CHero &me) noexcept {
  if (!seq.Active())
    return false;
  return seq.Tick(me) != combo::SeqState::Idle;
}

// Farm helpers (opt-in here to keep dx.hpp lean for every TU): deny + harass
// over the same patch-resilient generated surfaces (IsDenyable,
// CanOneShotByAttack, FNV-1a IDs — no strings/RVAs).

// Deny the most deniable allied creep in range.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryDeny(const CNPC &me, float radius_units = 700.0f,
                    bool queue = false) noexcept {
  if (!Ready(me) || !me.CanAttack())
    return false;
  auto creeps = ::dota::Entities::Creeps();
  creeps.AlliesOf(me).Alive().NotDormant().DenyableBy(me);
  if (me)
    creeps.InRadius(me.Pos().ValueOr(Vector{}), radius_units);
  for (const CNPC &c : creeps) {
    if (!c)
      continue;
    return TryAttack(me, c, queue);
  }
  return false;
}

// One-tick harass: nuke the nearest enemy in range.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool TryHarass(const CNPC &me, float radius_units = 900.0f,
                      bool queue = false) noexcept {
  if (!Ready(me))
    return false;
  auto list = Enemies(me, radius_units);
  fn::Option<CHero> best{};
  float best_d = radius_units;
  for (CHero e : list) {
    const float d = Dist2D(me, e);
    if (!best.HasValue() || d < best_d) {
      best = e;
      best_d = d;
    }
  }
  if (best.HasValue())
    return TryNuke(me, *best, queue);
  return false;
}

} // namespace dota::dx
