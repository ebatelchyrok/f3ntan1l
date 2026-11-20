#pragma once

#include <cstddef>
#include <cstdint>

// Compiled-in host builtins.
//
// A builtin is ordinary host source linked into fentanyl_host.dll: no PE
// image, no manual mapping, no registration call and no hot reload. This
// header is the single explicit list of those modules. Adding one means
// adding a TU with the four lifecycle entry points and one row in
// kDescriptors.
//
// Lifecycle contract (all calls are made by host/src/dllmain.cpp):
//   * InitializeAll - once on DLL_PROCESS_ATTACH, under the loader lock.
//     Init must not load modules, create threads or block.
//   * TickAll       - per game tick, after the schema bridge began the tick.
//   * DrawAll       - per rendered frame, after OnDraw was published.
//   * ShutdownAll   - on host shutdown and DLL_PROCESS_DETACH. Idempotent;
//     builtins are unloaded in reverse table order.
//
// All dispatch is serialized by one non-recursive mutex that stays held while
// a descriptor callback runs. Consequently every callback (init, tick, draw
// and unload) must not call back into this registry - InitializeAll, TickAll,
// DrawAll, ShutdownAll, IsInitialized or GetRegistryStats: locking a
// non-recursive mutex twice deadlocks the calling thread.
//
// DllMain caveat: attach and detach run under the loader lock. If another
// thread already holds the registry mutex (for example it is inside TickAll)
// and that thread is itself blocked on the loader lock, ShutdownAll on
// DLL_PROCESS_DETACH blocks until the process dies. Keep builtin callbacks
// free of LoadLibrary and any other loader-lock wait, and treat detach
// shutdown as best-effort: the host also calls ShutdownAll from
// FentanylShutdownHost(), before the module is unmapped.
namespace host::builtin {

// Builtin entry points. `init` returns false when the builtin declined to
// run; a declined builtin receives no tick/draw/unload calls.
using InitFn = bool (*)() noexcept;
using TickFn = void (*)(uint32_t tick_count, float frame_dt) noexcept;
using DrawFn = void (*)() noexcept;
using UnloadFn = void (*)() noexcept;

struct Descriptor {
  const char *name;
  InitFn init;
  TickFn tick;
  DrawFn draw;
  UnloadFn unload;
};

// --- builtin_heartbeat.cpp ---
// Minimal compiled-in builtin that proves the lifecycle wiring: every entry
// point only records that it ran.
bool HeartbeatInit() noexcept;
void HeartbeatTick(uint32_t tick_count, float frame_dt) noexcept;
void HeartbeatDraw() noexcept;
void HeartbeatUnload() noexcept;

struct HeartbeatCounters {
  uint64_t init_calls = 0;
  uint64_t tick_calls = 0;
  uint64_t draw_calls = 0;
  uint64_t unload_calls = 0;
  uint64_t skipped_tick_calls = 0;
  uint32_t last_tick_count = 0;
  float accumulated_dt = 0.0f;
};

// Snapshot for host-side diagnostics. Counters are written by the lifecycle
// thread, so read them from that same thread (typically tick or draw).
HeartbeatCounters GetHeartbeatCounters() noexcept;

// Explicit compile-time builtin table. Row order is tick/draw order;
// shutdown runs in reverse. Function pointers are resolved at link time, so
// names exist for diagnostics only and are never looked up.
inline constexpr Descriptor kDescriptors[] = {
    {"builtin_heartbeat", &HeartbeatInit, &HeartbeatTick, &HeartbeatDraw,
     &HeartbeatUnload},
};

inline constexpr size_t kDescriptorCount =
    sizeof(kDescriptors) / sizeof(kDescriptors[0]);

struct RegistryStats {
  uint32_t registered = 0;
  uint32_t active = 0;
  uint32_t init_failed = 0;
  uint64_t init_calls = 0;
  uint64_t tick_calls = 0;
  uint64_t draw_calls = 0;
  uint64_t unload_calls = 0;
  uint64_t ticks_without_init = 0;
  uint64_t draws_without_init = 0;
};

// Returns true when every descriptor initialized. Failed builtins stay
// inactive and never receive later calls. A second call is a no-op.
bool InitializeAll() noexcept;
// Safe before init and after shutdown: the call is counted and skipped.
void TickAll(uint32_t tick_count, float frame_dt) noexcept;
void DrawAll() noexcept;
// Idempotent; unloads active builtins in reverse table order.
void ShutdownAll() noexcept;
bool IsInitialized() noexcept;
RegistryStats GetRegistryStats() noexcept;

} // namespace host::builtin
