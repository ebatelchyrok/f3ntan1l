#pragma once

// fn:: bit manipulation primitives for COFF/.obj plugins.
// Header-only, constexpr where possible, no allocations, no CRT/STL.

#include <cstdint>
#include <type_traits>

namespace fn {

namespace detail_bits {

template <typename T> constexpr int BitWidth() noexcept {
  return static_cast<int>(sizeof(T) * 8);
}

} // namespace detail_bits

// Population count (number of set bits).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T> constexpr int PopCount(T v) noexcept {
  static_assert(std::is_unsigned_v<T>,
                "fn::PopCount requires an unsigned integer");
  uint64_t x = static_cast<uint64_t>(v);
  x = x - ((x >> 1) & 0x5555555555555555ULL);
  x = (x & 0x3333333333333333ULL) + ((x >> 2) & 0x3333333333333333ULL);
  x = (x + (x >> 4)) & 0x0F0F0F0F0F0F0F0FULL;
  return static_cast<int>((x * 0x0101010101010101ULL) >> 56);
}

// Count leading zeros. Returns the full width when v == 0.
template <typename T> constexpr int CLZ(T v) noexcept {
  static_assert(std::is_unsigned_v<T>, "fn::CLZ requires an unsigned integer");
  if (v == 0)
    return detail_bits::BitWidth<T>();
  int n = 0;
  T probe =
      static_cast<T>(static_cast<T>(1) << (detail_bits::BitWidth<T>() - 1));
  while ((v & probe) == 0) {
    ++n;
    probe >>= 1;
  }
  return n;
}

// Count trailing zeros. Returns the full width when v == 0.
template <typename T> constexpr int CTZ(T v) noexcept {
  static_assert(std::is_unsigned_v<T>, "fn::CTZ requires an unsigned integer");
  if (v == 0)
    return detail_bits::BitWidth<T>();
  int n = 0;
  while ((v & static_cast<T>(1)) == 0) {
    ++n;
    v >>= 1;
  }
  return n;
}

// Rotate left by s bits (s is taken modulo the width, negative counts rotate
// right).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T> constexpr T Rotl(T v, int s) noexcept {
  static_assert(std::is_unsigned_v<T>, "fn::Rotl requires an unsigned integer");
  constexpr int kW = detail_bits::BitWidth<T>();
  int r = s % kW;
  if (r < 0)
    r += kW;
  if (r == 0)
    return v;
  return static_cast<T>((v << r) | (v >> (kW - r)));
}

// Rotate right by s bits (s is taken modulo the width, negative counts rotate
// left).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T> constexpr T Rotr(T v, int s) noexcept {
  static_assert(std::is_unsigned_v<T>, "fn::Rotr requires an unsigned integer");
  constexpr int kW = detail_bits::BitWidth<T>();
  int r = s % kW;
  if (r < 0)
    r += kW;
  if (r == 0)
    return v;
  return static_cast<T>((v >> r) | (v << (kW - r)));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr uint16_t ByteSwap(uint16_t v) noexcept {
  return static_cast<uint16_t>((v << 8) | (v >> 8));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr uint32_t ByteSwap(uint32_t v) noexcept {
  return ((v & 0x000000FFu) << 24) | ((v & 0x0000FF00u) << 8) |
         ((v & 0x00FF0000u) >> 8) | ((v & 0xFF000000u) >> 24);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr uint64_t ByteSwap(uint64_t v) noexcept {
  return ((v & 0x00000000000000FFULL) << 56) |
         ((v & 0x000000000000FF00ULL) << 40) |
         ((v & 0x0000000000FF0000ULL) << 24) |
         ((v & 0x00000000FF000000ULL) << 8) |
         ((v & 0x000000FF00000000ULL) >> 8) |
         ((v & 0x0000FF0000000000ULL) >> 24) |
         ((v & 0x00FF000000000000ULL) >> 40) |
         ((v & 0xFF00000000000000ULL) >> 56);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T> constexpr bool IsPow2(T v) noexcept {
  static_assert(std::is_unsigned_v<T>,
                "fn::IsPow2 requires an unsigned integer");
  return v != 0 && (v & (v - 1)) == 0;
}

// Smallest power of two >= v. Returns 1 for v <= 1; saturates at the topmost
// representable power of two instead of wrapping around.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T> constexpr T NextPow2(T v) noexcept {
  static_assert(std::is_unsigned_v<T>,
                "fn::NextPow2 requires an unsigned integer");
  if (v <= 1)
    return static_cast<T>(1);
  constexpr int kW = detail_bits::BitWidth<T>();
  if ((v & (v - 1)) == 0)
    return v;
  T top = static_cast<T>(static_cast<T>(1) << (kW - 1));
  if (v > top)
    return top;
  v -= 1;
  for (int shift = 1; shift < kW; shift <<= 1)
    v |= (v >> shift);
  return v + 1;
}

// The canonical flag set is fn::EnumFlags<E> in fn/enum_flags.hpp.
// The helpers below cover raw enum-class bitmasks without a wrapper.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename E>
constexpr std::underlying_type_t<E> EnumRaw(E e) noexcept {
  static_assert(std::is_enum_v<E>, "fn::EnumRaw requires an enum type");
  return static_cast<std::underlying_type_t<E>>(e);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename E> constexpr bool EnumHasFlag(E value, E flag) noexcept {
  static_assert(std::is_enum_v<E>, "fn::EnumHasFlag requires an enum type");
  using U = std::underlying_type_t<E>;
  return (static_cast<U>(value) & static_cast<U>(flag)) == static_cast<U>(flag);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename E> constexpr E EnumOr(E a, E b) noexcept {
  static_assert(std::is_enum_v<E>, "fn::EnumOr requires an enum type");
  using U = std::underlying_type_t<E>;
  return static_cast<E>(static_cast<U>(a) | static_cast<U>(b));
}

} // namespace fn

// Compile-time smoke over exact names required by the fn:: surface.
static_assert(::fn::PopCount(0b1011u) == 3, "fn::PopCount smoke");
static_assert(::fn::PopCount(0ULL) == 0, "fn::PopCount zero");
static_assert(::fn::CLZ(uint8_t{0x01}) == 7, "fn::CLZ smoke");
static_assert(::fn::CTZ(uint8_t{0x08}) == 3, "fn::CTZ smoke");
static_assert(::fn::CLZ(0u) == 32, "fn::CLZ zero is full width");
static_assert(::fn::Rotl(uint8_t{0x81}, 1) == uint8_t{0x03}, "fn::Rotl smoke");
static_assert(::fn::Rotr(uint8_t{0x03}, 1) == uint8_t{0x81}, "fn::Rotr smoke");
static_assert(::fn::ByteSwap(0x12345678u) == 0x78563412u,
              "fn::ByteSwap32 smoke");
static_assert(::fn::ByteSwap(uint16_t{0x1234}) == uint16_t{0x3412},
              "fn::ByteSwap16 smoke");
static_assert(::fn::IsPow2(8u) && !::fn::IsPow2(6u) && !::fn::IsPow2(0u),
              "fn::IsPow2 smoke");
static_assert(::fn::NextPow2(5u) == 8u && ::fn::NextPow2(16u) == 16u &&
                  ::fn::NextPow2(0u) == 1u,
              "fn::NextPow2 smoke");
