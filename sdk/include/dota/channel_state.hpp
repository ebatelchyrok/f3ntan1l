#pragma once

// Channel-gate verdicts plus order-spam-free toggle/autocast setters.
//
// Uses only already-exposed surfaces: ChannelGate::IsSafeToChannel,
// CAbility::IsChannelling / IsInAbilityPhase, trackers::UnitAnimation
// (Trackers_GetUnitAnimation), CNPC crowd-control state, distance and HP.
// No new ABI, no allocations.
//
// Verdict contract:
//   Free   - `ch` is not started and the area is safe (may start channel).
//   Wait   - `ch` is in ability phase and safe, or not started but unsafe
//            (hold; do not start yet, do not cancel anything).
//   Cast   - actively channelling and safe (keep going).
//   Cancel - actively channelling/starting but must break, or `me` is dead /
//            hard-CC'd, or HP-critical with enemies on top of `me`.

#include "dota/entities.hpp"
#include "dota/monitors.hpp"
#include "dota/query.hpp"
#include "dota/tactical_intelligence.hpp"

#include <cstdint>

namespace dota::channel {

enum class ChannelVerdict : uint8_t {
  Free = 0,
  Cast = 1,
  Cancel = 2,
  Wait = 3,
};

namespace detail_channel {

inline bool HardLocked(CNPC me) noexcept {
  return me.IsStunned() || me.IsHexed() || me.IsSilenced();
}

} // namespace detail_channel

inline ChannelVerdict GateChannel(CHero me, CAbility ch,
                                  Duration extra = Duration{0.15f}) noexcept {
  if (!me || !me.IsAlive()) {
    return ChannelVerdict::Cancel;
  }
  if (!ch) {
    return ChannelVerdict::Free;
  }

  // Time-based reaction buffer -> distance buffer at current move speed.
  const float ms = me.MoveSpeed();
  const float buf = 150.0f + (ms > 0.0f ? ms : 300.0f) *
                                 (extra.seconds > 0.0f ? extra.seconds : 0.0f);
  const bool safe = ChannelGate::IsSafeToChannel(me, Distance{buf});

  const bool active = ch.IsChannelling() || ch.IsInAbilityPhase();
  if (!active) {
    return safe ? ChannelVerdict::Free : ChannelVerdict::Wait;
  }
  if (detail_channel::HardLocked(me)) {
    return ChannelVerdict::Cancel;
  }
  if (!safe) {
    return ChannelVerdict::Cancel;
  }
  if (me.HealthPct() < 0.25f &&
      World::EnemyHeroesNearCount(me.Pos().ValueOr(Vector{}), me,
                                          Distance{800.0f}) >
          0) {
    return ChannelVerdict::Cancel;
  }
  // Channelling flag set but the unit has no active channel animation yet:
  // the server has not confirmed the channel (or it was just broken).
  if (ch.IsChannelling()) {
    const auto anim = trackers::UnitAnimation(me);
    if (anim.HasValue() && !anim->is_active) {
      return ChannelVerdict::Wait;
    }
  }
  return ChannelVerdict::Cast;
}

// Set toggle state without spamming orders: no-op when already `want`.
// Returns false when `ab` is not a toggle ability.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool EnsureToggle(CAbility ab, bool want) noexcept {
  if (!ab || !ab.IsToggle()) {
    return false;
  }
  if (ab.ToggleState() == want) {
    return true;
  }
  ab.Toggle();
  return true;
}

// Set autocast state without spamming orders: no-op when already `want`.
// Returns false for an invalid ability.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool EnsureAutoCast(CAbility ab, bool want) noexcept {
  if (!ab) {
    return false;
  }
  if (ab.AutoCastState() == want) {
    return true;
  }
  ab.ToggleAutoCast();
  return true;
}

} // namespace dota::channel
