#pragma once

// Memory-class vocabulary shared by the per-plugin heap (SAM-174, B2-8).
// Canonical home is this fn-tier header (<cstdint> only, no game knowledge):
// fn::mem::* allocators tag every allocation with one of these, and
// dota::MemClass is a using-alias (see dota/mem_abi.hpp) so host/tests keep
// spelling it dota::MemClass. Values are ABI-stable (stored as uint8_t in the
// host ledger and MemLeakInfo); do not reorder, append only.

#include <cstdint>

namespace fn::mem {

// Memory class of one allocation (R-19 table). Stored per allocation in the
// host ledger; queried through Mem_ClassStats, reported on leaks.
enum class MemClass : uint8_t {
  Frame = 0,    // one video frame (bump arena, reset by watermark)
  Tick = 1,     // one simulation tick (bump arena, reset at tick end)
  Task = 2,     // one background job (arena of the task)
  Coroutine = 3, // coroutine frame (size-classed, from the plugin heap)
  Plugin = 4,   // whole plugin lifetime (freed explicitly or on unload)
  Branch = 5,   // one world-branch computation (arena, dropped with branch)
  Ui = 6,       // overlay window (plugin heap, tagged)
  Match = 7,    // whole match (freed explicitly at match end or on unload)
  Count = 8,
};

} // namespace fn::mem
