#pragma once

// Last-hit and farm-spot helpers over existing ABI data (opt-in, SAM-63).
// Low-level эквивалент: те же чтения через low::GetField/low::SnapshotNow,
// выдача атаки через low::EmitOrder (см. dota/low.hpp).
//
// Uses only already-exposed surfaces: World::{LaneCreeps,
// IsPositionSafeForFarming, EnemyHeroesNearCount,
// HasIncomingEnemyTeleportNear}, HealthPrediction::{ CanKillWithAttack,
// OptimalAttackWaitTime, CanLastHitAfterTowerHit }, AsTower().AttackTarget(),
// CNPC::EstimatedAttackDamageTo. No new ABI.

#include "dota/entities.hpp"
#include "dota/prediction.hpp"
#include "dota/query.hpp"
#include "dota/world_objects.hpp"

namespace dota::farm {

struct LastHitPlan {
  CNPC creep{};
  Duration wait{};
  Damage expected{};
  bool after_tower = false;

  constexpr bool operator==(const LastHitPlan &) const noexcept = default;
};

// Best last-hit opportunity for `me` right now: a creep killable with the
// next attack (wait = OptimalAttackWaitTime), or killable right after the
// allied tower hit lands (after_tower = true, wait = 0).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline fn::Option<LastHitPlan> BestLastHit(CNPC me) noexcept {
  if (!me || !me.IsAlive() || !me.CanAttack()) {
    return {};
  }
  auto creeps = ::dota::Entities::LaneCreeps();
  creeps.EnemiesOf(me).Alive();

  bool have = false;
  LastHitPlan best{};
  // Prefer an immediate killable creep (lowest HP first); otherwise fall
  // back to an after-tower setup.
  LastHitPlan tower_best{};
  bool tower_have = false;

  for (const CNPC &creep : creeps) {
    if (!creep || creep.IsDormant() || creep.IsInvulnerable() ||
        creep.IsAttackImmune()) {
      continue;
    }
    const Damage expected = me.EstimatedAttackDamageTo(creep, true);
    if (!(expected.value > 0.0f)) {
      continue;
    }
    if (HealthPrediction::CanKillWithAttack(me, creep)) {
      Duration wait = HealthPrediction::OptimalAttackWaitTime(me, creep);
      if (wait.seconds < -0.5f) {
        wait = Duration{0.0f};
      }
      if (!have || wait.seconds < best.wait.seconds ||
          (wait.seconds == best.wait.seconds &&
           creep.Health().ValueOr(0) < best.creep.Health().ValueOr(0))) {
        best = LastHitPlan{creep, wait, expected, false};
        have = true;
      }
    } else if (HealthPrediction::CanLastHitAfterTowerHit(me, creep)) {
      if (!tower_have || creep.Health().ValueOr(0) <
                                   tower_best.creep.Health().ValueOr(0)) {
        tower_best = LastHitPlan{creep, Duration{0.0f}, expected, true};
        tower_have = true;
      }
    }
  }
  if (have) {
    return best;
  }
  if (tower_have) {
    return tower_best;
  }
  return {};
}

// Nearest neutral-camp center within `radius` that is safe for farming.
// Safety = World::IsPositionSafeForFarming (no enemy tower coverage, no enemy
// heroes nearby, no incoming enemy teleport).
inline fn::Option<Vector> SafeFarmSpot(CHero me, Distance radius = Distance{
                                                     1400.0f}) noexcept {
  if (!me || !me.IsAlive()) {
    return {};
  }
  const Vector here = me.Pos().ValueOr(Vector{});
  bool have = false;
  Vector best{};
  float best_d = 0.0f;
  for (const CCampBox &box : Camps::AllStream()) {
    if (box.IsKnownClear()) {
      continue;
    }
    const Vector center = box.Center();
    const float d = here.Dist2D(center);
    if (d > radius.units) {
      continue;
    }
    if (!World::IsPositionSafeForFarming(center, me)) {
      continue;
    }
    if (!have || d < best_d) {
      best = center;
      best_d = d;
      have = true;
    }
  }
  if (!have) {
    return {};
  }
  return best;
}

} // namespace dota::farm
