#include "registry.hpp"

#include <mutex>

namespace host::builtin {
namespace {

// Lifecycle dispatch is main-thread driven, but detach can arrive on another
// thread, so the state is mutex-guarded. The mutex is deliberately
// non-recursive: callbacks run while it is held and must not call back into
// the registry, otherwise the calling thread deadlocks on itself. See the
// loader-lock caveat in registry.hpp for the DllMain detach path.
struct State {
  std::mutex mtx;
  bool initialized = false;
  bool active[kDescriptorCount] = {};
  RegistryStats stats{};
};

State &GetState() {
  // Function-local static: initialized under the loader lock on attach, so no
  // separate startup ordering is required.
  static State state;
  return state;
}

} // namespace

bool InitializeAll() noexcept {
  State &state = GetState();
  std::lock_guard<std::mutex> lock(state.mtx);
  if (state.initialized)
    return state.stats.init_failed == 0;

  state.initialized = true;
  state.stats.registered = static_cast<uint32_t>(kDescriptorCount);
  state.stats.active = 0;
  state.stats.init_failed = 0;
  for (size_t i = 0; i < kDescriptorCount; ++i) {
    const Descriptor &desc = kDescriptors[i];
    ++state.stats.init_calls;
    const bool ok = desc.init ? desc.init() : false;
    state.active[i] = ok;
    if (ok)
      ++state.stats.active;
    else
      ++state.stats.init_failed;
  }
  return state.stats.init_failed == 0;
}

void TickAll(uint32_t tick_count, float frame_dt) noexcept {
  State &state = GetState();
  std::lock_guard<std::mutex> lock(state.mtx);
  ++state.stats.tick_calls;
  if (!state.initialized) {
    ++state.stats.ticks_without_init;
    return;
  }
  for (size_t i = 0; i < kDescriptorCount; ++i) {
    const Descriptor &desc = kDescriptors[i];
    if (state.active[i] && desc.tick)
      desc.tick(tick_count, frame_dt);
  }
}

void DrawAll() noexcept {
  State &state = GetState();
  std::lock_guard<std::mutex> lock(state.mtx);
  ++state.stats.draw_calls;
  if (!state.initialized) {
    ++state.stats.draws_without_init;
    return;
  }
  for (size_t i = 0; i < kDescriptorCount; ++i) {
    const Descriptor &desc = kDescriptors[i];
    if (state.active[i] && desc.draw)
      desc.draw();
  }
}

void ShutdownAll() noexcept {
  // Also reached from DllMain(DLL_PROCESS_DETACH); the lock must be taken
  // here, so see the loader-lock caveat in registry.hpp.
  State &state = GetState();
  std::lock_guard<std::mutex> lock(state.mtx);
  if (!state.initialized)
    return;

  for (size_t i = kDescriptorCount; i-- > 0;) {
    if (!state.active[i])
      continue;
    const Descriptor &desc = kDescriptors[i];
    // Clear the flag before the callback so a partially failed unload is
    // still never retried.
    state.active[i] = false;
    ++state.stats.unload_calls;
    if (desc.unload)
      desc.unload();
  }
  state.initialized = false;
  state.stats.active = 0;
}

bool IsInitialized() noexcept {
  State &state = GetState();
  std::lock_guard<std::mutex> lock(state.mtx);
  return state.initialized;
}

RegistryStats GetRegistryStats() noexcept {
  State &state = GetState();
  std::lock_guard<std::mutex> lock(state.mtx);
  return state.stats;
}

} // namespace host::builtin
