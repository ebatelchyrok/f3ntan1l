#pragma once
#ifndef FENTANYL_CODEGEN_FNV_HPP
#define FENTANYL_CODEGEN_FNV_HPP

// FNV-1a 32-bit over UTF-8 bytes.
//
// This is the project hash (``tools/schema_manifest.py:fnv1a_32`` and
// ``dota::Hash32``), not a new one. Every domain identifier in the IR and in
// the manifest is hashed exactly once, here, so the compressor/generator stages
// cannot drift apart.

#include <cstdint>
#include <string>
#include <string_view>

namespace fentanyl::codegen {

inline constexpr std::uint32_t kFnv1aOffsetBasis = 2166136261u;
inline constexpr std::uint32_t kFnv1aPrime = 16777619u;

constexpr std::uint32_t Fnv1a32(std::string_view text) noexcept {
  std::uint32_t hash = kFnv1aOffsetBasis;
  for (const char raw : text) {
    hash ^= static_cast<std::uint8_t>(raw);
    hash *= kFnv1aPrime;
  }
  return hash;
}

inline std::uint32_t Fnv1a32(const std::string &text) noexcept {
  return Fnv1a32(std::string_view(text));
}

inline std::uint32_t Fnv1a32(const char *text) noexcept {
  return Fnv1a32(std::string_view(text == nullptr ? "" : text));
}

// Known-answer vectors used by --self-test (standard FNV-1a 32 values).
inline constexpr std::uint32_t kFnv1a32Empty = Fnv1a32(std::string_view{});
inline constexpr std::uint32_t kFnv1a32A = Fnv1a32(std::string_view{"a"});

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_FNV_HPP
