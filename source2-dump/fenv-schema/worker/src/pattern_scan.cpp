/**
 * fenv-schema worker — signature scan (implementation)
 *
 * The byte matcher is libhat (vendored at third_party/libhat): the table
 * text is parsed with hat::parse_signature and each SEH-guarded chunk is
 * scanned with hat::find_pattern (SIMD engine). All strictness lives
 * around it and is unchanged: SEH-guarded chunk reads, overlap handling,
 * saturating match count, displacement extraction and the failure reasons.
 */
#include "pattern_scan.hpp"

#include <cstring>
#include <vector>

#include <libhat/scanner.hpp>
#include <libhat/signature.hpp>

#include "seh_memory.hpp"

namespace fenv::worker {
namespace {

// Signature tokens are short (<= 64 bytes in the table); this cap rejects a
// malformed entry instead of allocating for it.
constexpr std::size_t kMaxSignatureBytes = 96;
// One megabyte per guarded read keeps the scan to a few hundred syscall-free
// memcpy operations for the largest image (117 MB) while staying small enough
// to allocate on the dump thread.
constexpr std::size_t kScanChunk = 1u << 20;

} // namespace

bool ReadLittleEndian(std::uintptr_t address, int width, std::uint32_t &out) {
  out = 0;
  if (width == 1) {
    std::uint8_t byte = 0;
    if (!ReadBytes(address, &byte, sizeof(byte)))
      return false;
    out = byte;
    return true;
  }
  if (width == 4) {
    std::uint32_t word = 0;
    if (!ReadBytes(address, &word, sizeof(word)))
      return false;
    out = word;
    return true;
  }
  return false;
}

PatternScanResult ScanPattern(const LoadedModule &module,
                              const ProbePattern &pattern) {
  PatternScanResult result;
  // hat::parse_signature rejects empty text, malformed tokens and
  // all-wildcard signatures (missing_masked_byte) — all table bugs, reported
  // as bad-signature exactly like the previous hand parser.
  hat::signature signature;
  if (pattern.signature == nullptr) {
    result.reason = "bad-signature";
    return result;
  }
  auto parsed = hat::parse_signature(pattern.signature);
  if (!parsed.has_value() ||
      parsed.value().size() > kMaxSignatureBytes) {
    result.reason = "bad-signature";
    return result;
  }
  signature = std::move(parsed).value();
  const hat::signature_view signature_view{signature.data(), signature.size()};
  if (module.base < kMinValidAddress || module.size < signature.size()) {
    result.reason = "module-absent";
    return result;
  }
  if (pattern.disp_offset >= 0) {
    if ((pattern.disp_width != 1 && pattern.disp_width != 4) ||
        static_cast<std::size_t>(pattern.disp_offset) +
                static_cast<std::size_t>(pattern.disp_width) >
            signature.size()) {
      result.reason = "bad-displacement-spec";
      return result;
    }
  }

  const std::size_t overlap =
      !signature.empty() ? signature.size() - 1 : 0;
  std::vector<std::uint8_t> buffer;
  buffer.resize(kScanChunk + overlap + 8);

  std::size_t offset = 0;
  std::size_t unreadable = 0;
  while (offset < module.size) {
    const std::size_t available = module.size - offset;
    const std::size_t want = available < kScanChunk ? available : kScanChunk;
    // The overlap lets a match straddle two chunks, but it must never read past
    // the end of the mapped image.
    std::size_t window = want + overlap;
    if (window > available)
      window = available;

    if (!ReadBytes(module.base + offset, buffer.data(), window)) {
      ++unreadable;
    } else {
      // libhat scans the SEH-verified chunk with SIMD; matches are counted
      // with the same saturation ("exactly one" is all a probe cares about).
      const auto *begin =
          reinterpret_cast<const std::byte *>(buffer.data());
      const auto *end = begin + window;
      auto cursor = begin;
      while (result.matches < kMaxPatternMatches) {
        auto found = hat::find_pattern(cursor, end, signature_view);
        if (!found.has_result())
          break;
        const std::byte *hit = found.get();
        if (result.matches == 0) {
          result.rva = static_cast<std::uint32_t>(
              offset + static_cast<std::size_t>(hit - begin));
        }
        ++result.matches;
        cursor = hit + 1;
      }
    }
    offset += want;
  }

  if (unreadable != 0) {
    // A partial scan cannot prove uniqueness.
    result.matches = 0;
    result.rva = 0;
    result.reason = "scan-unreadable";
    return result;
  }
  if (result.matches == 0) {
    result.reason = "not-found";
    return result;
  }
  if (result.matches > 1) {
    result.reason = "ambiguous";
    return result;
  }

  if (pattern.disp_offset >= 0) {
    std::uint32_t value = 0;
    if (!ReadLittleEndian(module.base + result.rva +
                              static_cast<std::size_t>(pattern.disp_offset),
                          pattern.disp_width, value)) {
      result.reason = "displacement-unreadable";
      return result;
    }
    result.value = value;
    if (value != pattern.expect) {
      result.reason = "expect-mismatch";
      return result;
    }
  }

  result.found = true;
  result.reason = "ok";
  return result;
}

PatternScanResult ScanPattern(const std::vector<LoadedModule> &modules,
                              const ProbePattern &pattern) {
  const LoadedModule *module = FindLoadedModule(modules, pattern.module);
  if (module == nullptr) {
    PatternScanResult result;
    result.reason = "module-absent";
    return result;
  }
  return ScanPattern(*module, pattern);
}

} // namespace fenv::worker
