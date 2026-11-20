#include "registry.hpp"

namespace host::builtin {
namespace {

// Zero-initialized at load time; no dynamic initialization, no CRT callbacks.
constinit HeartbeatCounters g_counters{};
constinit bool g_armed = false;

} // namespace

bool HeartbeatInit() noexcept {
  ++g_counters.init_calls;
  g_counters.last_tick_count = 0;
  g_armed = true;
  return true;
}

void HeartbeatTick(uint32_t tick_count, float frame_dt) noexcept {
  if (!g_armed) {
    ++g_counters.skipped_tick_calls;
    return;
  }
  ++g_counters.tick_calls;
  g_counters.last_tick_count = tick_count;
  g_counters.accumulated_dt += frame_dt;
}

void HeartbeatDraw() noexcept {
  if (!g_armed)
    return;
  ++g_counters.draw_calls;
}

void HeartbeatUnload() noexcept {
  ++g_counters.unload_calls;
  g_armed = false;
}

HeartbeatCounters GetHeartbeatCounters() noexcept { return g_counters; }

} // namespace host::builtin
