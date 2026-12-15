#pragma once

// SAM-174 (B2-8): memory classes and leak-report POD for the plugin heap.
// Pure POD, only <cstdint>: safe for Direct DLL, CRT-free COFF .obj plugins
// and the host. Allocations are only *accounted* by class (R-19: no limits,
// only accounting); Frame/Tick arenas keep their bump lifetimes, everything
// else rides the per-plugin quota heap and dies on unload (sweep).

#include <cstdint>

namespace dota {

// Memory class of one allocation (R-19 table). Stored per allocation in the
// host ledger; queried through Mem_ClassStats, reported on leaks.
enum class MemClass : uint8_t {
  Frame = 0,   // one video frame (bump arena, reset by watermark)
  Tick = 1,    // one simulation tick (bump arena, reset at tick end)
  Task = 2,    // one background job (arena of the task)
  Coroutine = 3, // coroutine frame (size-classed, from the plugin heap)
  Plugin = 4,  // whole plugin lifetime (freed explicitly or on unload)
  Branch = 5,  // one world-branch computation (arena, dropped with branch)
  Ui = 6,      // overlay window (plugin heap, tagged)
  Match = 7,   // whole match (freed explicitly at match end or on unload)
  Count = 8,
};

// One outstanding (leaked-at-unload) allocation, by value.
struct MemLeakInfo {
  uint64_t size_bytes = 0;
  uint8_t mem_class = 0; // dota::MemClass as uint8_t (ABI-stable)
  uint8_t reserved[3] = {};
  uint32_t file_hash = 0; // dota::Hash(__FILE__) at the alloc site, 0 unknown
  uint32_t line = 0;      // __LINE__ at the alloc site, 0 unknown
};

} // namespace dota
