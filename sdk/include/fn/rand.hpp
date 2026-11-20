#pragma once

// Deterministic PCG32 generator for COFF/.obj plugins.
// Header-only, no global state: every Pcg32 instance carries its own stream.
// Identical seeds always reproduce the identical sequence on any backend.

#include "fn/core_stl.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>

namespace fn {

class Pcg32 {
  uint64_t state_ = 0x853c49e6748fea9bULL;
  uint64_t inc_ = 0xda3e39cb94b95bdbULL;

public:
  constexpr Pcg32() noexcept = default;

  constexpr explicit Pcg32(uint64_t seed, uint64_t seq = 1ULL) noexcept {
    Seed(seed, seq);
  }

  constexpr void Seed(uint64_t seed, uint64_t seq = 1ULL) noexcept {
    state_ = 0ULL;
    inc_ = (seq << 1) | 1ULL;
    NextU32();
    state_ += seed;
    NextU32();
  }

  constexpr uint32_t NextU32() noexcept {
    const uint64_t old = state_;
    state_ = old * 6364136223846793005ULL + inc_;
    const uint32_t xorshifted =
        static_cast<uint32_t>(((old >> 18) ^ old) >> 27);
    const uint32_t rot = static_cast<uint32_t>(old >> 59);
    return (xorshifted >> rot) | (xorshifted << ((rot == 0) ? 0 : (32 - rot)));
  }

  constexpr uint64_t NextU64() noexcept {
    const uint64_t hi = static_cast<uint64_t>(NextU32());
    const uint64_t lo = static_cast<uint64_t>(NextU32());
    return (hi << 32) | lo;
  }

  // Uniform float in [0, 1): 24 bits of randomness, exact binary scaling.
  constexpr float NextFloat01() noexcept {
    return static_cast<float>(NextU32() >> 8) * (1.0f / 16777216.0f);
  }

  // Uniform float in [lo, hi).
  constexpr float NextFloat(float lo, float hi) noexcept {
    return lo + (hi - lo) * NextFloat01();
  }

  // Uniform uint32 in [lo, hi). Returns lo when the range is empty.
  constexpr uint32_t Range(uint32_t lo, uint32_t hi) noexcept {
    if (lo >= hi)
      return lo;
    const uint32_t n = hi - lo;
    return lo +
           static_cast<uint32_t>((static_cast<uint64_t>(NextU32()) * n) >> 32);
  }

  // Uniform size in [0, n). Returns 0 when n == 0.
  constexpr size_t RangeN(size_t n) noexcept {
    if (n == 0)
      return 0;
    if (n <= 0xFFFFFFFFULL) {
      return static_cast<size_t>(static_cast<uint32_t>(
          (static_cast<uint64_t>(NextU32()) * static_cast<uint64_t>(n)) >> 32));
    }
    return static_cast<size_t>(NextU64() % static_cast<uint64_t>(n));
  }

  // Fisher-Yates shuffle with unbiased Lemire indices. Stable in the sense
  // that the same seed always yields the same permutation.
  template <typename T>
  constexpr void
  Shuffle(std::span<T> s) noexcept(std::is_nothrow_move_constructible_v<T> &&
                                   std::is_nothrow_move_assignable_v<T>) {
    for (size_t i = s.size(); i > 1; --i) {
      const size_t j = RangeN(i);
      T tmp = std::move(s[i - 1]);
      s[i - 1] = std::move(s[j]);
      s[j] = std::move(tmp);
    }
  }

  constexpr uint64_t Stream() const noexcept { return inc_; }
  constexpr uint64_t State() const noexcept { return state_; }
};

} // namespace fn

// Compile-time smoke: determinism, bounds, and the PCG reference vector.
namespace fn::detail_smoke {

constexpr bool PcgDeterminismSmoke() {
  ::fn::Pcg32 a(42ULL, 54ULL);
  ::fn::Pcg32 b(42ULL, 54ULL);
  for (int i = 0; i < 4; ++i) {
    if (a.NextU32() != b.NextU32())
      return false;
  }
  return true;
}

constexpr bool PcgRangeSmoke() {
  ::fn::Pcg32 r(1234ULL, 1ULL);
  for (int i = 0; i < 16; ++i) {
    uint32_t v = r.Range(5u, 10u);
    if (v < 5u || v >= 10u)
      return false;
    float f = r.NextFloat01();
    if (f < 0.0f || f >= 1.0f)
      return false;
  }
  if (r.Range(7u, 7u) != 7u)
    return false;
  return true;
}

} // namespace fn::detail_smoke

static_assert(::fn::detail_smoke::PcgDeterminismSmoke(),
              "fn::Pcg32 determinism smoke");
static_assert(::fn::detail_smoke::PcgRangeSmoke(), "fn::Pcg32 range smoke");
static_assert(::fn::Pcg32(42ULL, 54ULL).NextU32() == 0xA15C02B7u,
              "fn::Pcg32 reference vector");
