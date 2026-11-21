/**
 * fenv-schema worker — MSVC x64 RTTI scanner
 *
 * The SchemaSystem stores fields and bases but not the C++ parent chain of
 * classes that exist only in code. This scanner walks the loaded image's RTTI
 * data and returns, per class, the direct parent, the full chain and the
 * primary vtable location. Ported from dezlock-dump's `rtti-hierarchy.cpp`.
 */
#pragma once
#ifndef FENV_WORKER_RTTI_SCAN_HPP
#define FENV_WORKER_RTTI_SCAN_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace fenv::worker {

struct RttiClass {
  std::string name;
  std::string parent;             // direct parent, empty for a root class
  std::vector<std::string> chain; // [self, parent, grandparent, ...]
  std::uint32_t vtable_rva = 0;   // module-relative RVA of vtable[0]
  std::uint32_t function_count = 0;
};

// Scans `[base, base + size)` for TypeDescriptors, CompleteObjectLocators and
// vtables. Returns classes sorted by name; an empty vector means the image has
// no readable RTTI (never an error).
std::vector<RttiClass> ScanRttiModule(std::uintptr_t base, std::size_t size);

// ".?AVC_BaseEntity@@" -> "C_BaseEntity". Exposed for the self-test. The input
// must be NUL-terminated; the bounded overload is used on image memory.
std::string DemangleRttiName(const char *mangled);

// Bounded variant: inspects at most `available` readable bytes and never scans
// past them, so it is safe on a partially mapped image buffer. Returns an empty
// string when the prefix, the "@@" terminator or the printable range is absent.
std::string DemangleRttiNameBounded(const char *mangled, std::size_t available);

} // namespace fenv::worker

#endif // FENV_WORKER_RTTI_SCAN_HPP
