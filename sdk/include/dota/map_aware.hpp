#pragma once

// Map-awareness helpers: path danger, ward spots, next objective (opt-in, SAM-63).
// Low-level эквивалент: low::SnapshotNow + low::GetField + GridNav-вербы,
// подписки — курсорные Listen/ListenSince, выдача — low::EmitOrder.
//
// Uses only already-exposed surfaces: awareness::GetLastSeen (via LastSeen),
// monitors::GetActiveTeleports, GridNav::IsTraversable, World towers / heroes
// / runes, World::IsUnderEnemyTower, World::HasLineOfSight,
// GameRules::NextBountyRuneIn / NextPowerRuneIn / NextLotusIn / NextWisdomIn.
// No new ABI, no allocations (fixed-size stack arrays).
//
// WardSpot is a documented heuristic (UNVERIFIED): the ABI exposes no ward
// spot database, so candidates are sampled on rings around `zone` and ranked
// by traversability + line of sight + distance to known wards/enemies.
// NextObjective prefers already-visible runes (in == 0); future spawns fall
// back to the earliest timer with `pos` = requester position, because exact
// future spawn spots have no ABI source (documented simplification).

#include "dota/awareness.hpp"
#include "dota/monitors.hpp"
#include "dota/query.hpp"
#include "dota/services.hpp"

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>

namespace dota::map_aware {

struct DangerField {
  float score = 0.0f;
  Vector safest{};

  constexpr bool operator==(const DangerField &) const noexcept = default;
};

namespace detail_map_aware {

constexpr uint8_t kPathSamples = 9;
constexpr float kHeroRadius = 1200.0f;
constexpr float kTeleportRadius = 1800.0f;
constexpr float kTowerPad = 150.0f;

inline float SampleDanger(Vector p, Enum::TeamNum local_team,
                          const std::array<monitors::TeleportInfo, 16> &tps,
                          size_t tp_n) noexcept {
  float danger = 0.0f;

  if (!GridNav::IsTraversable(p)) {
    danger += 5.0f;
  }

  // Enemy towers covering the point.
  {
    auto towers = ::dota::Entities::Towers();
    for (const CNPC &t : towers) {
      if (!t || !t.IsAlive()) {
        continue;
      }
      const Enum::TeamNum tt = t.Team();
      if (local_team != Enum::TeamNum::None &&
          (tt == local_team || tt == Enum::TeamNum::None)) {
        continue;
      }
      float range = t.AttackRange().units;
      if (range <= 0.0f) {
        // Canonical fallback (dota::map); a live attack-range read wins.
        range = ::dota::map::kTowerAttackRange;
      }
      if (p.IsInRange2D(t.Pos().ValueOr(Vector{}), range + kTowerPad)) {
        danger += 3.0f;
      }
    }
  }

  // Visible enemies + last-seen reach of dormant ones.
  for (const CHero &e : Heroes::All()) {
    if (!e || !e.IsAlive()) {
      continue;
    }
    const Enum::TeamNum et = e.Team();
    if (local_team != Enum::TeamNum::None &&
        (et == local_team || et == Enum::TeamNum::None)) {
      continue;
    }
    if (e.IsDormant()) {
      const auto ls = awareness::LastSeen(e);
      if (ls.HasValue() &&
          p.IsInRange2D(Vector{ls->pos.x, ls->pos.y, ls->pos.z},
                        ls->max_reach_radius + 400.0f)) {
        danger += 1.0f;
      }
      continue;
    }
    const float d = p.Dist2D(e.Pos().ValueOr(Vector{}));
    if (d < kHeroRadius) {
      danger += 2.0f * (1.0f - d / kHeroRadius);
    }
  }

  // Incoming enemy teleports landing near the point.
  for (size_t i = 0; i < tp_n; ++i) {
    const monitors::TeleportInfo &tp = tps[i];
    if (!tp.hero) {
      continue;
    }
    if (local_team != Enum::TeamNum::None &&
        tp.hero.Team() == local_team) {
      continue;
    }
    if (p.IsInRange2D(tp.end_pos, kTeleportRadius)) {
      danger += 2.5f;
    }
  }

  return danger;
}

} // namespace detail_map_aware

// Average danger along a->b plus the least-dangerous sampled point.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline DangerField PathDanger(Vector a, Vector b) noexcept {
  DangerField out{};
  out.safest = a;

  const CHero local = World::LocalHero();
  const Enum::TeamNum local_team =
      local ? local.Team() : Enum::TeamNum::None;

  std::array<monitors::TeleportInfo, 16> tps{};
  const size_t tp_n = monitors::GetActiveTeleportsInto(
      std::span<monitors::TeleportInfo>(tps.data(), tps.size()));

  float sum = 0.0f;
  float best = 0.0f;
  bool have_best = false;
  for (uint8_t i = 0; i < detail_map_aware::kPathSamples; ++i) {
    const float f = static_cast<float>(i) /
                    static_cast<float>(detail_map_aware::kPathSamples - 1);
    const Vector p{a.x + (b.x - a.x) * f, a.y + (b.y - a.y) * f,
                   a.z + (b.z - a.z) * f};
    const float d = detail_map_aware::SampleDanger(p, local_team, tps, tp_n);
    sum += d;
    if (!have_best || d < best) {
      best = d;
      out.safest = p;
      have_best = true;
    }
  }
  out.score = sum / static_cast<float>(detail_map_aware::kPathSamples);
  return out;
}

// Heuristic ward spot near `zone` (UNVERIFIED: no ward-spot DB in ABI).
// Observer: traversable point with line of sight to `zone`, preferring
// distance from known wards; sentry: closest traversable point to `zone`.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline fn::Option<Vector> WardSpot(Vector zone, bool sentry) noexcept {
  constexpr float kRadii[2] = {350.0f, 700.0f};
  constexpr size_t kDirs = 8;
  constexpr float kTwoPi = 6.28318530717958647692f;

  const CHero local = World::LocalHero();
  const Enum::TeamNum local_team =
      local ? local.Team() : Enum::TeamNum::None;

  fn::Option<Vector> best{};
  float best_score = 0.0f;
  auto consider = [&](Vector cand) noexcept {
    if (!GridNav::IsTraversable(cand)) {
      return;
    }
    float score;
    if (sentry) {
      score = 2000.0f - cand.Dist2D(zone);
    } else {
      if (!World::HasLineOfSight(cand, zone)) {
        return;
      }
      score = cand.Dist2D(zone);
      for (const CWard &w : ::dota::World::detail_q::FetchAbiObjects<CWard, WardInfoAbi, 64>(::dota::detail::g_Api ? ::dota::detail::g_Api->World_GetWards : nullptr)) {
        if (!w) {
          continue;
        }
        if (local_team != Enum::TeamNum::None && w.Team() == local_team) {
          continue;
        }
        score += cand.Dist2D(w.Pos()) * 0.25f;
      }
    }
    if (!best.HasValue() || score > best_score) {
      best = cand;
      best_score = score;
    }
  };

  consider(zone);
  for (float r : kRadii) {
    for (size_t i = 0; i < kDirs; ++i) {
      const float ang =
          (static_cast<float>(i) / static_cast<float>(kDirs)) * kTwoPi;
      consider(Vector{zone.x + std::cos(ang) * r, zone.y + std::sin(ang) * r,
                      zone.z});
    }
  }
  return best;
}

struct ObjectiveTimer {
  Enum::RuneType rune{};
  Duration in{};
  Vector pos{};

  constexpr bool operator==(const ObjectiveTimer &) const noexcept = default;
};

// Nearest visible rune (in == 0), else the earliest upcoming rune timer.
// Future-spawn `pos` falls back to the requester (documented simplification).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
inline fn::Option<ObjectiveTimer> NextObjective(CHero me) noexcept {
  if (!me) {
    return {};
  }
  const Vector here = me.Pos().ValueOr(Vector{});

  std::array<CRune, 32> runes{};
  size_t n = 0;
  for (const CRune &r : ::dota::World::detail_q::FetchAbiObjects<CRune, RuneInfoAbi, 32>(::dota::detail::g_Api ? ::dota::detail::g_Api->World_GetRunes : nullptr)) {
    if (n >= runes.size()) {
      break;
    }
    if (r) {
      runes[n++] = r;
    }
  }
  if (n > 0) {
    size_t bi = 0;
    float bd = runes[0].Pos().Dist2D(here);
    for (size_t i = 1; i < n; ++i) {
      const float d = runes[i].Pos().Dist2D(here);
      if (d < bd) {
        bd = d;
        bi = i;
      }
    }
    return ObjectiveTimer{runes[bi].Type(), Duration{0.0f},
                          runes[bi].Pos()};
  }

  const Duration bounty = GameRules::NextBountyRuneIn();
  const Duration power = GameRules::NextPowerRuneIn();
  const Duration wisdom = GameRules::NextWisdomIn();
  ObjectiveTimer out{Enum::RuneType::Bounty, bounty, here};
  if (power.seconds < out.in.seconds) {
    // Power-rune flavor cycles; Arcane is a placeholder kind (documented).
    out = ObjectiveTimer{Enum::RuneType::Arcane, power, here};
  }
  if (wisdom.seconds < out.in.seconds) {
    out = ObjectiveTimer{Enum::RuneType::Wisdom, wisdom, here};
  }
  return out;
}

} // namespace dota::map_aware
