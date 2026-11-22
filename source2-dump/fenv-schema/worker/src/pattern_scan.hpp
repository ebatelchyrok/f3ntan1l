/**
 * fenv-schema worker — signature scan over a loaded image
 *
 * Resolves a probe anchor from the signature table without ever baking an RVA.
 * The scan is deliberately strict, because a false anchor would make every
 * dependent probe read the wrong memory:
 *
 *   - a signature must match exactly once in the image (`ambiguous` otherwise);
 *   - every byte of the image range is read through the SEH primitives, so an
 *     unreadable chunk invalidates the scan instead of yielding a partial
 *     "unique" match;
 *   - when the pattern pins a displacement (`disp_offset`/`expect`), the
 *     extracted value must equal `expect`; a mismatch disables the probe.
 *
 * Results carry a static reason token so the IR row says why a probe did not
 * run instead of silently reporting zero.
 */
#pragma once
#ifndef FENV_WORKER_PATTERN_SCAN_HPP
#define FENV_WORKER_PATTERN_SCAN_HPP

#include <cstddef>
#include <cstdint>
#include <string>

#include "module_list.hpp"
#include "probe_patterns.hpp"

namespace fenv::worker {

// Matches are counted saturating at this value: a probe only cares about
// "exactly one", so scanning further would only cost time.
inline constexpr int kMaxPatternMatches = 4;

struct PatternScanResult {
  bool found = false;      // exactly one match and the displacement checked
  int matches = 0;         // saturating at kMaxPatternMatches
  std::uint32_t rva = 0;   // module-relative anchor of the single match
  std::uint32_t value = 0; // displacement extracted from the match
  const char *reason = "not-scanned";
};

// Scans `module` for `pattern`. The module range comes from the loader (the
// mapped image), so `rva` is a module-relative offset valid for this build.
PatternScanResult ScanPattern(const LoadedModule &module,
                              const ProbePattern &pattern);

// Convenience: resolves the module by name first. An absent module yields
// `matches == 0` with reason `module-absent`.
PatternScanResult ScanPattern(const std::vector<LoadedModule> &modules,
                              const ProbePattern &pattern);

// Reads `width` bytes at `address` as a little-endian value (1 or 4 bytes).
// Exposed for the probes that must re-read a signature byte range; returns
// false when the bytes are not readable.
bool ReadLittleEndian(std::uintptr_t address, int width, std::uint32_t &out);

} // namespace fenv::worker

#endif // FENV_WORKER_PATTERN_SCAN_HPP
