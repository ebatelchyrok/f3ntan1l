#pragma once

// Threat evaluation helpers over existing ABI data (opt-in, SAM-63).
// Low-level эквивалент: HealthPrediction-вербы + low::SnapshotNow,
// тяжёлый скоринг — fn::par::par_for поверх колонок снапшота.
//
// Uses only already-exposed surfaces: HealthPrediction::IncomingDamage,
// trackers::RecentDamage (Trackers_GetRecentDamage), Projectiles::IncomingTo,
// AttackTracker::IncomingAttacksOn, CNPC::QueryCapabilities<IShieldOrSave>,
// World::{EnemyHeroesNearCount, IsUnderEnemyTower}. No new ABI.

#include "dota/entities.hpp"
#include "dota/prediction.hpp"
#include "dota/monitors.hpp"
#include "dota/query.hpp"
#include "dota/traits.hpp"

namespace dota::threat {

struct ThreatReport {
  Damage incoming_1s{};
  Damage recent_dps{};
  uint8_t attackers = 0;
  bool save_available = false;
  float hp_pct = 1.0f;

  constexpr bool operator==(const ThreatReport &) const noexcept = default;
};

inline ThreatReport EvalThreat(CNPC me,
                               Duration window = Duration{1.0f}) noexcept {
  ThreatReport rep{};
  if (!me || !me.IsAlive()) {
    return rep;
  }
  rep.hp_pct = me.HealthPct();
  rep.incoming_1s = HealthPrediction::IncomingDamage(me, Duration{1.0f});

  const float win = window.seconds > 0.05f ? window.seconds : 1.0f;
  const float recent = trackers::RecentDamage(me, Duration{win});
  rep.recent_dps = Damage{recent / win};

  // Unique hostile damage sources from projectiles + active attacks.
  // Fixed-size stack array, hard cap 16, no allocations.
  Handle seen[16]{};
  uint8_t n = 0;
  auto push_unique = [&](CNPC src) noexcept {
    if (!src || n >= 16) {
      return;
    }
    if (src.Id() == me.Id()) {
      return;
    }
    Enum::TeamNum a = me.Team();
    Enum::TeamNum b = src.Team();
    if (a != Enum::TeamNum::None && b != Enum::TeamNum::None && a == b) {
      return;
    }
    for (uint8_t i = 0; i < n; ++i) {
      if (seen[i] == src.Id()) {
        return;
      }
    }
    seen[n++] = src.Id();
  };
  for (const TrackingProjectile &proj : Projectiles::IncomingToStream(me)) {
    if (proj.IsEvaded()) {
      continue;
    }
    push_unique(proj.Source());
  }
  for (const AttackRecord &atk : AttackTracker::IncomingAttacksOnStream(me)) {
    push_unique(atk.Source());
  }
  rep.attackers = n;

  rep.save_available =
      !me.QueryCapabilitiesVec<traits::IShieldOrSave>(true).Empty();
  return rep;
}

struct RetreatVerdict {
  bool retreat = false;
  Duration window{1.0f};
  fn::Option<CItem> save{};

  // Non-constexpr by necessity: fn::Option<CItem>::operator== is not
  // constexpr, and MSVC alone accepts the constexpr spelling (GCC/Clang
  // diagnose the defaulted body). Runtime comparison is unaffected.
  bool operator==(const RetreatVerdict &) const noexcept = default;
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline RetreatVerdict ShouldRetreat(CHero me) noexcept {
  RetreatVerdict out{};
  if (!me || !me.IsAlive()) {
    return out;
  }
  const float hp_pct = me.HealthPct();
  const float hp = static_cast<float>(me.Hp().ValueOr(0));
  const Damage incoming = HealthPrediction::IncomingDamage(me, Duration{1.0f});
  const size_t enemies_near = World::EnemyHeroesNearCount(
      me.Pos().ValueOr(Vector{}), me, Distance{1200.0f});
  const bool under_tower =
      World::IsUnderEnemyTower(me.Pos().ValueOr(Vector{}), me);

  // First castable shield/save item, if any.
  const auto threat_saves = me.QueryCapabilitiesVec<traits::IShieldOrSave>(true);
  for (const traits::IShieldOrSave &sv : threat_saves) {
    CItem it(sv.ability.Id());
    if (it && it.IsCastable()) {
      out.save = it;
      break;
    }
  }

  out.retreat = (hp_pct < 0.35f && enemies_near > 0) ||
                (hp > 0.0f && incoming.value >= hp * 0.6f) ||
                (hp_pct < 0.5f && under_tower) || (hp_pct < 0.25f);
  return out;
}

} // namespace dota::threat
