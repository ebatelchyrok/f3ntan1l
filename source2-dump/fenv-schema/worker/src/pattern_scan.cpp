/**
 * fenv-schema worker — signature scan (implementation)
 */
#include "pattern_scan.hpp"

#include <cstring>
#include <vector>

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

struct Signature {
  std::uint8_t values[kMaxSignatureBytes] = {};
  std::uint8_t mask[kMaxSignatureBytes] = {};
  std::size_t length = 0;
  std::size_t first_fixed = 0; // index of the first non-wildcard byte
};

bool ParseSignature(const char *text, Signature &out) {
  out = Signature{};
  if (text == nullptr)
    return false;
  const char *cursor = text;
  while (*cursor != '\0' && out.length < kMaxSignatureBytes) {
    while (*cursor == ' ')
      ++cursor;
    if (*cursor == '\0')
      break;
    if (cursor[0] == '?' && cursor[1] == '?') {
      out.values[out.length] = 0;
      out.mask[out.length] = 0;
      cursor += 2;
    } else {
      const auto nibble = [](char c) -> int {
        if (c >= '0' && c <= '9')
          return c - '0';
        if (c >= 'A' && c <= 'F')
          return c - 'A' + 10;
        if (c >= 'a' && c <= 'f')
          return c - 'a' + 10;
        return -1;
      };
      const int high = nibble(cursor[0]);
      const int low = nibble(cursor[1]);
      if (high < 0 || low < 0)
        return false;
      out.values[out.length] = static_cast<std::uint8_t>((high << 4) | low);
      out.mask[out.length] = 1;
      cursor += 2;
    }
    ++out.length;
    while (*cursor == ' ')
      ++cursor;
  }
  if (out.length == 0)
    return false;
  out.first_fixed = out.length;
  for (std::size_t i = 0; i < out.length; ++i) {
    if (out.mask[i] != 0) {
      out.first_fixed = i;
      break;
    }
  }
  // An all-wildcard signature cannot be located and a signature with a lower
  // entropy than its first fixed byte is a table bug, not a probe result.
  return out.first_fixed < out.length;
}

bool MatchAt(const std::uint8_t *buffer, const Signature &signature) {
  for (std::size_t i = 0; i < signature.length; ++i) {
    if (signature.mask[i] != 0 && buffer[i] != signature.values[i])
      return false;
  }
  return true;
}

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
  Signature signature;
  if (!ParseSignature(pattern.signature, signature)) {
    result.reason = "bad-signature";
    return result;
  }
  if (module.base < kMinValidAddress || module.size < signature.length) {
    result.reason = "module-absent";
    return result;
  }
  if (pattern.disp_offset >= 0) {
    if ((pattern.disp_width != 1 && pattern.disp_width != 4) ||
        static_cast<std::size_t>(pattern.disp_offset) +
                static_cast<std::size_t>(pattern.disp_width) >
            signature.length) {
      result.reason = "bad-displacement-spec";
      return result;
    }
  }

  const std::size_t overlap = signature.length > 0 ? signature.length - 1 : 0;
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
      for (std::size_t pos = 0; pos + signature.length <= window; ++pos) {
        if (buffer[pos + signature.first_fixed] !=
            signature.values[signature.first_fixed]) {
          continue;
        }
        if (!MatchAt(buffer.data() + pos, signature))
          continue;
        if (result.matches == 0)
          result.rva = static_cast<std::uint32_t>(offset + pos);
        if (result.matches < kMaxPatternMatches)
          ++result.matches;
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
