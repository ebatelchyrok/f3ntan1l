#pragma once

// SAM-174 (B2-8): memory classes and leak-report POD for the plugin heap.
// Pure POD, only <cstdint>: safe for Direct DLL, CRT-free COFF .obj plugins
// and the host. Allocations are only *accounted* by class (R-19: no limits,
// only accounting); Frame/Tick arenas keep their bump lifetimes, everything
// else rides the per-plugin quota heap and dies on unload (sweep).

#include <cstdint>

#include "fn/mem_class_id.hpp"

namespace dota {

// Canonical vocabulary lives in fn::mem (lower layer, see
// fn/mem_class_id.hpp); the alias keeps dota::MemClass::X spelling working
// for host/tests/plugins.
using MemClass = ::fn::mem::MemClass;

// One outstanding (leaked-at-unload) allocation, by value.
struct MemLeakInfo {
  uint64_t size_bytes = 0;
  uint64_t owner_module = 0; // module_id of the leaking plugin, 0 = host/test
  uint8_t mem_class = 0;     // dota::MemClass as uint8_t (ABI-stable)
  uint8_t reserved[7] = {};
  uint32_t file_hash = 0; // dota::Hash(__FILE__) at the alloc site, 0 unknown
  uint32_t line = 0;      // __LINE__ at the alloc site, 0 unknown
};

} // namespace dota
