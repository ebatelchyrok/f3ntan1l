#pragma once

// fn:: hashing primitives for COFF/.obj plugins.
// Header-only, no allocations, no CRT/STL, noexcept throughout.
// FNV-1a matches dota::Hash / dota::Hash64Str over the same inputs.

#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <type_traits>

namespace fn {

// Offset bases and primes (FNV-1a, public constants).
inline constexpr uint32_t kFnv1a32Offset = 2166136261u;
inline constexpr uint32_t kFnv1a32Prime = 16777619u;
inline constexpr uint64_t kFnv1a64Offset = 14695981039346656037ULL;
inline constexpr uint64_t kFnv1a64Prime = 1099511628211ULL;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr uint32_t Fnv1a32Step(uint32_t hash, char c) noexcept {
  hash ^= static_cast<uint8_t>(c);
  hash *= kFnv1a32Prime;
  return hash;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr uint64_t Fnv1a64Step(uint64_t hash, char c) noexcept {
  hash ^= static_cast<uint8_t>(c);
  hash *= kFnv1a64Prime;
  return hash;
}

// FNV-1a over a byte view. Matches dota::Hash for 32 bit and
// dota::Hash64Str for 64 bit.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr uint32_t Fnv1a32(std::string_view s) noexcept {
  uint32_t h = kFnv1a32Offset;
  for (char c : s)
    h = Fnv1a32Step(h, c);
  return h;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr uint64_t Fnv1a64(std::string_view s) noexcept {
  uint64_t h = kFnv1a64Offset;
  for (char c : s)
    h = Fnv1a64Step(h, c);
  return h;
}

// Case-insensitive FNV-1a: ASCII A-Z folds to a-z, other bytes pass through,
// so "Lion" and "lion" share one id. Non-ASCII bytes are NOT normalized.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr char FoldHashChar(char c) noexcept {
  return (c >= 'A' && c <= 'Z') ? static_cast<char>(c + ('a' - 'A')) : c;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr uint32_t Fnv1a32Nocase(std::string_view s) noexcept {
  uint32_t h = kFnv1a32Offset;
  for (char c : s)
    h = Fnv1a32Step(h, FoldHashChar(c));
  return h;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr uint64_t Fnv1a64Nocase(std::string_view s) noexcept {
  uint64_t h = kFnv1a64Offset;
  for (char c : s)
    h = Fnv1a64Step(h, FoldHashChar(c));
  return h;
}

// FNV-1a over raw object bytes. Runtime only: byte reinterpretation is
// not permitted in constant evaluation.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline uint64_t HashBytes(const void *data, size_t size) noexcept {
  uint64_t h = kFnv1a64Offset;
  const auto *bytes = static_cast<const uint8_t *>(data);
  for (size_t i = 0; i < size; ++i) {
    h ^= bytes[i];
    h *= kFnv1a64Prime;
  }
  return h;
}

// Hash of a key value: integral/enum keys use a 64-bit mix over the value,
// other trivially copyable keys fall back to FNV-1a over object bytes.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T> inline uint64_t HashValue(const T &v) noexcept {
  uint64_t x = 0;
  if constexpr (std::is_enum_v<T>) {
    x = static_cast<uint64_t>(static_cast<std::underlying_type_t<T>>(v));
  } else if constexpr (std::is_integral_v<T>) {
    x = static_cast<uint64_t>(v);
  } else {
    static_assert(
        std::is_trivially_copyable_v<T>,
        "fn::HashValue requires an integral, enum, or trivially copyable key");
    return HashBytes(&v, sizeof(T));
  }
  x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
  x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
  return x ^ (x >> 31);
}

// 64-bit integer avalanche (splitmix64 / murmur finalizer family).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr uint64_t Mix64(uint64_t x) noexcept {
  x ^= x >> 30;
  x *= 0xbf58476d1ce4e5b9ULL;
  x ^= x >> 27;
  x *= 0x94d049bb133111ebULL;
  x ^= x >> 31;
  return x;
}

// Ordered combine of one lane into a seed. Order-sensitive: the same set of
// values combined in a different order yields a different seed.
// Single integer overload: narrower lanes widen to uint64_t. (A separate
// uint32_t overload made HashCombine(0ULL, 0ULL) ambiguous on LP64, where
// uint64_t is unsigned long but 0ULL is unsigned long long.)
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr uint64_t HashCombine(uint64_t seed, uint64_t lane) noexcept {
  return seed ^
         (Mix64(lane + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2)) +
          0x9e3779b97f4a7c15ULL);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr uint64_t HashCombine(uint64_t seed, std::string_view lane) noexcept {
  return HashCombine(seed, Fnv1a64(lane));
}

// ---- CRC32 (ISO 3309, zlib polynomial), table-driven, constexpr ----
// For snapshot/checksum validation of packets and configs where FNV-1a
// collision resistance is not the point — interoperability is.
namespace detail_crc {
inline constexpr uint32_t kPoly = 0xEDB88320u;
constexpr uint32_t CrcStep(uint32_t crc, uint8_t byte) noexcept {
  crc ^= byte;
  for (int i = 0; i < 8; ++i)
    crc = (crc & 1u) ? (crc >> 1) ^ kPoly : (crc >> 1);
  return crc;
}
} // namespace detail_crc

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr uint32_t Crc32(std::string_view s) noexcept {
  uint32_t crc = 0xFFFFFFFFu;
  for (char c : s)
    crc = detail_crc::CrcStep(crc, static_cast<uint8_t>(c));
  return crc ^ 0xFFFFFFFFu;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline uint32_t Crc32Bytes(const void *data, size_t size) noexcept {
  uint32_t crc = 0xFFFFFFFFu;
  const auto *bytes = static_cast<const uint8_t *>(data);
  for (size_t i = 0; i < size; ++i)
    crc = detail_crc::CrcStep(crc, bytes[i]);
  return crc ^ 0xFFFFFFFFu;
}

// ---- hex codec over caller buffers (snapshots, packet dumps, logs) ----
constexpr char kHexDigits[] = "0123456789abcdef";

// Encodes src bytes as lowercase hex into out[]. Returns chars that WOULD
// be written (2 per byte); compare with out.size() for truncation check.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t HexEncode(std::span<const uint8_t> src,
                        std::span<char> out) noexcept {
  size_t need = 0;
  for (uint8_t b : src) {
    if (need < out.size())
      out[need] = kHexDigits[(b >> 4) & 0xFu];
    ++need;
    if (need < out.size())
      out[need] = kHexDigits[b & 0xFu];
    ++need;
  }
  return need;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr int HexVal(char c) noexcept {
  if (c >= '0' && c <= '9')
    return c - '0';
  if (c >= 'a' && c <= 'f')
    return c - 'a' + 10;
  if (c >= 'A' && c <= 'F')
    return c - 'A' + 10;
  return -1;
}

// Decodes even-length hex view into out[]. Returns bytes written, or 0 on
// malformed input (odd length, non-hex char) or empty out[].
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t HexDecode(std::string_view hex,
                        std::span<uint8_t> out) noexcept {
  if ((hex.size() & 1u) != 0u || out.empty())
    return 0;
  const size_t n = hex.size() / 2;
  size_t w = 0;
  for (size_t i = 0; i < n && w < out.size(); ++i, ++w) {
    const int hi = HexVal(hex[2 * i]);
    const int lo = HexVal(hex[2 * i + 1]);
    if (hi < 0 || lo < 0)
      return 0;
    out[w] = static_cast<uint8_t>((hi << 4) | lo);
  }
  return (w == n) ? w : 0;
}

} // namespace fn

// Compile-time smoke: FNV-1a of the empty input equals the offset basis.
static_assert(::fn::Fnv1a32("") == ::fn::kFnv1a32Offset,
              "fn::Fnv1a32 empty digest");
static_assert(::fn::Fnv1a64("") == ::fn::kFnv1a64Offset,
              "fn::Fnv1a64 empty digest");
static_assert(::fn::Fnv1a32("a") == 0xE40C292Cu, "fn::Fnv1a32 single byte");
static_assert(::fn::Mix64(0ULL) == 0ULL, "fn::Mix64 zero stays zero");
static_assert(::fn::HashCombine(0ULL, 0u) != 0ULL,
              "fn::HashCombine avalanches");
static_assert(::fn::Crc32("123456789") == 0xCBF43926u,
              "fn::Crc32 check value");
static_assert(::fn::Crc32("") == 0u, "fn::Crc32 empty");
static_assert(::fn::HexVal('f') == 15 && ::fn::HexVal('A') == 10 &&
                  ::fn::HexVal('0') == 0 && ::fn::HexVal('x') < 0,
              "fn::HexVal smoke");

// Canonical FNV-1a test vectors (public spec): guards against seeding/step drift.
static_assert(::fn::Fnv1a32("foobar") == 0xBF9CF968u,
              "fn::Fnv1a32 vector");
static_assert(::fn::Fnv1a64("foobar") == 0x85944171F73967E8ULL,
              "fn::Fnv1a64 vector");
// Case folding: same id whatever the case; neighbours still distinct.
static_assert(::fn::Fnv1a32Nocase("Lion") == ::fn::Fnv1a32("lion"),
              "fn::Fnv1a32Nocase folds case");
static_assert(::fn::Fnv1a32Nocase("OnUpdate") == ::fn::Fnv1a32("onupdate"),
              "fn::Fnv1a32Nocase topic fold");
static_assert(::fn::Fnv1a64Nocase("OnUpdate") == ::fn::Fnv1a64("onupdate"),
              "fn::Fnv1a64Nocase topic fold");
static_assert(::fn::Fnv1a32("a") != ::fn::Fnv1a32("b"),
              "fn::Fnv1a32 neighbours distinct");
