#pragma once

// Fixed-size bitset for COFF/.obj plugins.
// Header-only, constexpr-capable, no allocations. Indexing is bounds-checked
// in debug builds via FN_ASSERT; out-of-range access panics like the rest of
// fn:: instead of silently corrupting memory.

#include "fn/bits.hpp"
#include "fn/core_stl.hpp"

#include <cstddef>
#include <cstdint>

namespace fn {

template <size_t N> class FixedBitset {
  static_assert(N > 0, "fn::FixedBitset size must be > 0");

  static constexpr size_t kWords = (N + 63) / 64;
  static constexpr uint64_t kLastMask =
      (N % 64 == 0) ? 0xFFFFFFFFFFFFFFFFULL : ((1ULL << (N % 64)) - 1ULL);

  uint64_t words_[kWords]{};

  static constexpr size_t WordOf(size_t i) noexcept { return i / 64; }
  static constexpr uint64_t BitOf(size_t i) noexcept {
    return 1ULL << (i % 64);
  }

public:
  constexpr FixedBitset() noexcept = default;

  static constexpr size_t Size() noexcept { return N; }

  constexpr void Set(size_t i) noexcept {
    FN_ASSERT(i < N, "fn::FixedBitset::Set out of range");
    words_[WordOf(i)] |= BitOf(i);
  }

  constexpr void Clear(size_t i) noexcept {
    FN_ASSERT(i < N, "fn::FixedBitset::Clear out of range");
    words_[WordOf(i)] &= ~BitOf(i);
  }

  constexpr void Flip(size_t i) noexcept {
    FN_ASSERT(i < N, "fn::FixedBitset::Flip out of range");
    words_[WordOf(i)] ^= BitOf(i);
  }

  constexpr bool Test(size_t i) const noexcept {
    return i < N && (words_[WordOf(i)] & BitOf(i)) != 0;
  }

  constexpr void Reset() noexcept {
    for (size_t w = 0; w < kWords; ++w)
      words_[w] = 0;
  }

  constexpr void SetAll() noexcept {
    for (size_t w = 0; w < kWords; ++w)
      words_[w] = 0xFFFFFFFFFFFFFFFFULL;
    words_[kWords - 1] &= kLastMask;
  }

  constexpr size_t Count() const noexcept {
    size_t n = 0;
    for (size_t w = 0; w < kWords; ++w)
      n += static_cast<size_t>(PopCount(words_[w]));
    return n;
  }

  constexpr bool Any() const noexcept {
    for (size_t w = 0; w < kWords; ++w) {
      if (words_[w] != 0)
        return true;
    }
    return false;
  }

  constexpr bool None() const noexcept { return !Any(); }

  constexpr bool All() const noexcept {
    for (size_t w = 0; w + 1 < kWords; ++w) {
      if (words_[w] != 0xFFFFFFFFFFFFFFFFULL)
        return false;
    }
    return (words_[kWords - 1] & kLastMask) == kLastMask;
  }

  constexpr FixedBitset operator&(const FixedBitset &o) const noexcept {
    FixedBitset out;
    for (size_t w = 0; w < kWords; ++w)
      out.words_[w] = words_[w] & o.words_[w];
    return out;
  }

  constexpr FixedBitset operator|(const FixedBitset &o) const noexcept {
    FixedBitset out;
    for (size_t w = 0; w < kWords; ++w)
      out.words_[w] = words_[w] | o.words_[w];
    return out;
  }

  constexpr FixedBitset operator^(const FixedBitset &o) const noexcept {
    FixedBitset out;
    for (size_t w = 0; w < kWords; ++w)
      out.words_[w] = words_[w] ^ o.words_[w];
    out.words_[kWords - 1] &= kLastMask;
    return out;
  }

  constexpr FixedBitset &operator&=(const FixedBitset &o) noexcept {
    for (size_t w = 0; w < kWords; ++w)
      words_[w] &= o.words_[w];
    return *this;
  }

  constexpr FixedBitset &operator|=(const FixedBitset &o) noexcept {
    for (size_t w = 0; w < kWords; ++w)
      words_[w] |= o.words_[w];
    return *this;
  }

  constexpr FixedBitset &operator^=(const FixedBitset &o) noexcept {
    for (size_t w = 0; w < kWords; ++w)
      words_[w] ^= o.words_[w];
    words_[kWords - 1] &= kLastMask;
    return *this;
  }

  constexpr FixedBitset operator~() const noexcept {
    FixedBitset out;
    for (size_t w = 0; w < kWords; ++w)
      out.words_[w] = ~words_[w];
    out.words_[kWords - 1] &= kLastMask;
    return out;
  }

  constexpr bool operator==(const FixedBitset &o) const noexcept {
    for (size_t w = 0; w < kWords; ++w) {
      if (words_[w] != o.words_[w])
        return false;
    }
    return true;
  }
};

} // namespace fn

// Compile-time smoke: set/test/count/operators without any runtime.
namespace fn::detail_smoke {

constexpr bool BitsetSmoke() {
  ::fn::FixedBitset<130> b;
  b.Set(0);
  b.Set(64);
  b.Set(129);
  if (!b.Test(0) || !b.Test(64) || !b.Test(129))
    return false;
  if (b.Test(1) || b.Test(63) || b.Test(128))
    return false;
  if (b.Count() != 3)
    return false;
  if (!b.Any() || b.None() || b.All())
    return false;
  ::fn::FixedBitset<130> c;
  c.Set(64);
  auto both = b & c;
  if (both.Count() != 1 || !both.Test(64))
    return false;
  auto either = b | c;
  if (either.Count() != 3)
    return false;
  auto diff = b ^ c;
  if (diff.Count() != 2 || diff.Test(64))
    return false;
  b.Clear(64);
  if (b.Count() != 2)
    return false;
  b.Flip(1);
  if (!b.Test(1) || b.Count() != 3)
    return false;
  b.Reset();
  if (b.Any())
    return false;
  b.SetAll();
  if (!b.All() || b.Count() != 130)
    return false;
  return true;
}

} // namespace fn::detail_smoke

static_assert(::fn::detail_smoke::BitsetSmoke(), "fn::FixedBitset smoke");
static_assert(::fn::FixedBitset<8>::Size() == 8, "fn::FixedBitset size");
