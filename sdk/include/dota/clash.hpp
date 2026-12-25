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

#include <array>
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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
    sim.InjectAction(ab.Id(), center.Id(), center.Pos().ValueOr(Vector{}));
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

// Канонический дом волн линий (SAM-63 §4.3): перенесено из umbrella_parity.hpp.
// Lane wave & clash intelligence поверх Lane_* верб.
namespace dota {
namespace lane {

// COFF-safe core: writes into caller-provided storage, returns count.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t WavesInto(std::span<LaneWaveInfoAbi> out) noexcept {
  if (!detail::g_Api || !detail::g_Api->Lane_GetWaves || out.empty())
    return 0;
  size_t n = detail::g_Api->Lane_GetWaves(out.data(), out.size());
  if (n > out.size())
    n = out.size();
  return n;
}

// Value variant: fully caller-owned, no aliasing across calls.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<LaneWaveInfoAbi, 32> WavesStream() noexcept {
  fn::Vec<LaneWaveInfoAbi, 32> s;
  s.Reserve(32);
  LaneWaveInfoAbi buf[32]{};
  const size_t n = WavesInto(std::span<LaneWaveInfoAbi>(buf, 32));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Use lane::WavesInto(out) or lane::WavesStream(): shared static "
             "buffer is racy under fn::par")]]
inline std::span<const LaneWaveInfoAbi> Waves() noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<LaneWaveInfoAbi, 32> s_waves{};
  const size_t n =
      WavesInto(std::span<LaneWaveInfoAbi>(s_waves.data(), s_waves.size()));
  return {s_waves.data(), n};
}

// COFF-safe core: writes into caller-provided storage, returns count.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t WavesInto(Enum::LaneId lane_id,
                        std::span<LaneWaveInfoAbi> out) noexcept {
  if (out.empty())
    return 0;
  LaneWaveInfoAbi buf[32]{};
  const size_t n = WavesInto(std::span<LaneWaveInfoAbi>(buf, 32));
  size_t count = 0;
  for (size_t i = 0; i < n && count < out.size(); ++i) {
    if (buf[i].lane == lane_id) {
      out[count++] = buf[i];
    }
  }
  return count;
}

// Value variant: fully caller-owned, no aliasing across calls.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<LaneWaveInfoAbi, 32>
WavesStream(Enum::LaneId lane_id) noexcept {
  fn::Vec<LaneWaveInfoAbi, 32> s;
  LaneWaveInfoAbi buf[32]{};
  const size_t n =
      WavesInto(lane_id, std::span<LaneWaveInfoAbi>(buf, 32));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Use lane::WavesInto(lane, out) or lane::WavesStream(lane): "
             "shared static buffer is racy under fn::par")]]
inline std::span<const LaneWaveInfoAbi> Waves(Enum::LaneId lane_id) noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<LaneWaveInfoAbi, 32> s_filtered{};
  const size_t n = WavesInto(
      lane_id, std::span<LaneWaveInfoAbi>(s_filtered.data(), 32));
  return {s_filtered.data(), n};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline LaneClashPredictionAbi PredictClash(Enum::LaneId lane_id) noexcept {
  if (!detail::g_Api || !detail::g_Api->Lane_PredictClash) {
    return LaneClashPredictionAbi{.lane = lane_id};
  }
  return detail::g_Api->Lane_PredictClash(lane_id);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr Vector MirrorPos(Vector pos) noexcept {
  return {-pos.x, -pos.y, pos.z};
}

} // namespace lane
} // namespace dota
