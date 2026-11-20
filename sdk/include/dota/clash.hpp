#pragma once

// Sim-backed clash verdict over the existing Sim_* ABI surface.
//
// Uses only already-exposed surfaces: SimWorld::Capture / InjectAction /
// Step / Evaluate (Sim_Capture / Sim_InjectAction / Sim_Step /
// Sim_Evaluate). No new ABI, no allocations.
//
// Simplification (documented): ally intent is unknown, so every valid ally
// ability is injected once at the clash center as a generic committed nuke;
// positioning and sequencing are left to the sim's adversary level.

#include "dota/entities.hpp"
#include "dota/services.hpp"

#include <cstddef>
#include <cstdint>
#include <span>

namespace dota::clash {

struct ClashVerdict {
  float kill_p = 0.0f;
  float survive_p = 0.0f;
  float ev = 0.0f;
  bool commit = false;

  constexpr bool operator==(const ClashVerdict &) const noexcept = default;
};

inline ClashVerdict EvalClash(CEntity center, std::span<const CAbility> allies,
                              uint8_t adv_lvl = 1) noexcept {
  ClashVerdict out{};
  if (!center || !center.IsAlive()) {
    return out;
  }
  SimWorld sim = SimWorld::Capture(center, Distance{2200.0f});
  size_t injected = 0;
  for (const CAbility &ab : allies) {
    if (injected >= 4) {
      break;
    }
    if (!ab) {
      continue;
    }
    sim.InjectAction(ab.Id(), center.Id(), center.GetAbsOrigin());
    ++injected;
  }
  sim.Step(Duration{3.0f}, adv_lvl);
  const EvalMetrics m = sim.Evaluate(center);
  out.kill_p = m.kill_prob;
  out.survive_p = m.survival_prob;
  out.ev = m.expected_value;
  out.commit = out.kill_p >= 0.5f && out.survive_p >= 0.4f && out.ev > 0.0f;
  return out;
}

} // namespace dota::clash
