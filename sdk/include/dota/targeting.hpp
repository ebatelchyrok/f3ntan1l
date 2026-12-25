#pragma once

// Sticky enemy-hero selection with hysteresis over existing ABI data.
//
// Uses only already-exposed surfaces: kit::Pick / kit::TargetQuery
// (query-preferred candidate gets a small bonus), damage::EvalDamage
// (burst discount from ready nukes), awareness::IsConfirmedRealHero /
// CNPC::IsIllusion / IsClone (illusion penalty),
// awareness::EstimatedCooldown (punish window when an enemy spell is on
// cooldown), timing::EscapeReadiness (escape penalty), World::Heroes for
// the capped candidate list. No new ABI, no allocations (stack cap 32).
//
// Lower score is better (mirrors combat::ScoreCandidate semantics).
// combat::SelectTarget itself is a single-winner query and cannot express
// sticky hysteresis, so BestTarget enumerates the same candidate set with
// role shaping instead; the 20% margin is multiplicative on the
// lower-is-better scale (see BestTarget).

#include "dota/automation.hpp"
#include "dota/awareness.hpp"
#include "dota/combat.hpp"
#include "dota/damage.hpp"
#include "dota/query.hpp"
#include "dota/tactical_intelligence.hpp"

#include <array>
#include <cstdint>

namespace dota::targeting {

enum class HuntRole : uint8_t {
  Damage = 0,
  Disable = 1,
  Save = 2,
  SplitPush = 3,
};

struct TargetLock {
  Handle current{};
  float score = 0.0f;
  float last_switch_time = 0.0f;

  constexpr bool operator==(const TargetLock &) const noexcept = default;
};

struct TargetPick {
  CHero target{};
  float score = 0.0f;
  bool switched = false;

  constexpr bool operator==(const TargetPick &) const noexcept = default;
};

namespace detail_targeting {

constexpr float kIllusionPenalty = 5000.0f;
constexpr float kQueryBonus = 50.0f;
constexpr float kPunishBonus = 150.0f;
constexpr float kSwitchMargin = 0.8f; // 20% better required (lower is better)
constexpr float kStickyWindowSec = 0.35f;
constexpr float kScanRadius = 1600.0f;

inline float BurstVs(CHero me, CHero enemy) noexcept {
  float burst = 0.0f;
  if (!me || !enemy) {
    return burst;
  }
  for (const CAbility &spell : me.AbilitiesStream()) {
    if (!spell) {
      continue;
    }
    if (!spell.JudgeOn(me, enemy)) {
      continue;
    }
    burst += damage::EvalDamage(me, spell, enemy).dealt.value;
  }
  return burst > 0.0f ? burst : 0.0f;
}

inline float PunishWindow(CHero enemy) noexcept {
  for (const CAbility &ab : enemy.AbilitiesStream()) {
    if (!ab) {
      continue;
    }
    if (awareness::EstimatedCooldown(ab).seconds > 1.0f) {
      return kPunishBonus;
    }
  }
  return 0.0f;
}

inline float ScoreCandidate(CHero me, CHero enemy, HuntRole role,
                            bool query_preferred) noexcept {
  float base = enemy.EffectiveHP(Enum::DamageType::Physical);
  const float burst = BurstVs(me, enemy);
  const float punish = PunishWindow(enemy);
  const float escape = timing::EscapeReadiness(
      enemy, Duration{1.5f}); // 0..1, uses EstimatedCooldown

  float score = base - burst - punish + escape * 300.0f;
  if (query_preferred) {
    score -= kQueryBonus;
  }
  if (!awareness::IsConfirmedRealHero(enemy) || enemy.IsIllusion() ||
      enemy.IsClone()) {
    score += kIllusionPenalty;
  }

  switch (role) {
  case HuntRole::Damage:
    break; // base shaping already prefers killable targets
  case HuntRole::Disable: {
    if (enemy.IsChannellingAbility()) {
      score -= 800.0f;
    }
    // Prefer high-value disablers' victims: threat-weighted.
    const float threat = enemy.AttackDamageAvg().value +
                         static_cast<float>(enemy.GetCurrentLevel()) * 15.0f;
    score -= threat * 0.5f;
    break;
  }
  case HuntRole::Save: {
    // Peel the enemy that is easiest to finish before it kills an ally:
    // low HP pool first, but keep burst discount partial (saves are reactive).
    score = base * 0.5f - burst * 0.5f - punish + escape * 300.0f;
    score += enemy.HealthPct() * 400.0f;
    break;
  }
  case HuntRole::SplitPush: {
    // Prefer isolated targets: distance-weighted, nearby help penalized.
    const float dist = me.DistanceTo(enemy).units;
    const size_t help = World::EnemyHeroesNearCount(
        enemy.Pos().ValueOr(Vector{}), me, Distance{1200.0f});
    score = base * 0.3f - burst * 0.3f + dist * 0.4f +
            static_cast<float>(help) * 500.0f;
    break;
  }
  }
  return score;
}

inline kit::TargetStyle StyleFor(HuntRole role) noexcept {
  switch (role) {
  case HuntRole::Damage:
    return kit::TargetStyle::FastestKill;
  case HuntRole::Save:
    return kit::TargetStyle::LowestHp;
  case HuntRole::Disable:
  case HuntRole::SplitPush:
    return kit::TargetStyle::Nearest;
  }
  return kit::TargetStyle::Nearest;
}

} // namespace detail_targeting

// Pick the best enemy hero for `role`, keeping the locked target unless a
// strictly better one (20% margin) appears outside the 0.35s sticky window.
// Returns empty when no alive enemy hero is visible.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<TargetPick> BestTarget(CHero me, HuntRole role,
                                         TargetLock &lock) noexcept {
  if (!me || !me.IsAlive()) {
    return {};
  }

  kit::TargetQuery query{};
  query.style = detail_targeting::StyleFor(role);
  query.radius = Distance{detail_targeting::kScanRadius};
  query.allow_fog = true;
  query.allow_under_tower = true;
  const CNPC query_pick = kit::Pick(me, query);

  std::array<CHero, 32> cands{};
  size_t n = 0;
  {
    auto stream = ::dota::Entities::Heroes();
    stream.EnemiesOf(me).Alive().NotDormant();
    for (const CHero &e : stream) {
      if (n >= cands.size()) {
        break;
      }
      cands[n++] = e;
    }
  }
  if (n == 0) {
    lock.current = Handle{};
    return {};
  }

  const float now = GameRules::GetGameTime();

  float old_score = 0.0f;
  bool have_old = false;
  CHero old_hero{};
  if (lock.current.IsValid()) {
    CHero cur(lock.current);
    if (cur && cur.IsAlive() && !cur.IsDormant()) {
      old_hero = cur;
      old_score = detail_targeting::ScoreCandidate(me, cur, role,
                                                   query_pick.Id() == cur.Id());
      have_old = !(old_score != old_score); // skip NaN
      if (!have_old) {
        old_hero = CHero{};
      }
    }
  }

  CHero best{};
  float best_score = 0.0f;
  bool have_best = false;
  for (size_t i = 0; i < n; ++i) {
    const CHero &e = cands[i];
    if (!e || !e.IsAlive()) {
      continue;
    }
    const float s = detail_targeting::ScoreCandidate(me, e, role,
                                                     query_pick.Id() == e.Id());
    if (s != s) {
      continue; // skip NaN
    }
    if (!have_best || s < best_score) {
      best = e;
      best_score = s;
      have_best = true;
    }
  }
  if (!have_best) {
    lock.current = Handle{};
    return {};
  }

  if (have_old && old_hero.Id() == best.Id()) {
    lock.score = best_score;
    return TargetPick{best, best_score, false};
  }
  if (have_old) {
    if (now - lock.last_switch_time < detail_targeting::kStickyWindowSec) {
      return TargetPick{old_hero, old_score, false};
    }
    if (!(best_score < old_score * detail_targeting::kSwitchMargin)) {
      return TargetPick{old_hero, old_score, false};
    }
  }

  lock.current = best.Id();
  lock.score = best_score;
  lock.last_switch_time = now;
  return TargetPick{best, best_score, have_old};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Reset(TargetLock &lock) noexcept { lock = TargetLock{}; }

} // namespace dota::targeting
