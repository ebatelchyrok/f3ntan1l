#pragma once

// fn::f32x4 (SSE2, везде) и fn::f32x8 (AVX2 на хосте, иначе скаляр) — тонкие
// SIMD-типы для SoA-ядер фильтров (SAM-124, §2.11 дизайна). Тир T2.
//
// COFF-правила: header-only, noexcept, без CRT/STL/исключений; одни интринсики
// (ноль новых externals для аудита .obj). x86-64 гарантирует SSE2, поэтому
// f32x4 собирается везде; AVX2-код существует только под __AVX2__ (хост TU с
// /arch:AVX2), в COFF f32x8 — скалярный fallback с тем же API.
// shortcut: в ядрах фильтров fma() НЕ используется — одиночное округление FMA
// сломало бы бит-в-бит совпадение SIMD со скалярным путём; только mul+add.

#include "fn/math.hpp"

#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>

#include <emmintrin.h>
#if defined(__AVX2__)
#include <immintrin.h>
#endif

namespace fn {

struct f32x4 {
  __m128 v;

  f32x4() noexcept = default;
  explicit f32x4(__m128 vv) noexcept : v(vv) {}

  static f32x4 load(const float *p) noexcept { return f32x4{_mm_loadu_ps(p)}; }
  void store(float *p) const noexcept { _mm_storeu_ps(p, v); }
  static f32x4 splat(float s) noexcept { return f32x4{_mm_set1_ps(s)}; }
  static f32x4 zero() noexcept { return f32x4{_mm_setzero_ps()}; }
  static f32x4 pack(float a, float b, float c, float d) noexcept {
    return f32x4{_mm_set_ps(d, c, b, a)};
  }

  friend f32x4 operator+(f32x4 a, f32x4 b) noexcept {
    return f32x4{_mm_add_ps(a.v, b.v)};
  }
  friend f32x4 operator-(f32x4 a, f32x4 b) noexcept {
    return f32x4{_mm_sub_ps(a.v, b.v)};
  }
  friend f32x4 operator*(f32x4 a, f32x4 b) noexcept {
    return f32x4{_mm_mul_ps(a.v, b.v)};
  }
  f32x4 fma(f32x4 b, f32x4 c) const noexcept {
    return f32x4{_mm_add_ps(_mm_mul_ps(v, b.v), c.v)};
  }
  f32x4 sqrt() const noexcept { return f32x4{_mm_sqrt_ps(v)}; }

  f32x4 cmple(f32x4 o) const noexcept { return f32x4{_mm_cmple_ps(v, o.v)}; }
  f32x4 cmplt(f32x4 o) const noexcept { return f32x4{_mm_cmplt_ps(v, o.v)}; }
  f32x4 cmpeq(f32x4 o) const noexcept { return f32x4{_mm_cmpeq_ps(v, o.v)}; }

  friend f32x4 operator&(f32x4 a, f32x4 b) noexcept {
    return f32x4{_mm_and_ps(a.v, b.v)};
  }
  friend f32x4 operator|(f32x4 a, f32x4 b) noexcept {
    return f32x4{_mm_or_ps(a.v, b.v)};
  }
  f32x4 andnot(f32x4 o) const noexcept {
    return f32x4{_mm_andnot_ps(v, o.v)};
  }

  int movemask() const noexcept { return _mm_movemask_ps(v); }
  bool any() const noexcept { return movemask() != 0; }
  bool all() const noexcept { return movemask() == 0xF; }

  __m128i bits() const noexcept { return _mm_castps_si128(v); }
  static f32x4 from_bits(__m128i b) noexcept {
    return f32x4{_mm_castsi128_ps(b)};
  }
};

static_assert(std::is_trivially_copyable_v<f32x4>,
              "fn::f32x4 must stay trivially copyable");
static_assert(sizeof(f32x4) == 16, "fn::f32x4 is one SSE register");

#if defined(__AVX2__)

struct f32x8 {
  __m256 v;

  f32x8() noexcept = default;
  explicit f32x8(__m256 vv) noexcept : v(vv) {}

  static f32x8 load(const float *p) noexcept {
    return f32x8{_mm256_loadu_ps(p)};
  }
  void store(float *p) const noexcept { _mm256_storeu_ps(p, v); }
  static f32x8 splat(float s) noexcept { return f32x8{_mm256_set1_ps(s)}; }
  static f32x8 zero() noexcept { return f32x8{_mm256_setzero_ps()}; }
  static f32x8 pack(float a, float b, float c, float d, float e, float f,
                    float g, float h) noexcept {
    return f32x8{_mm256_set_ps(h, g, f, e, d, c, b, a)};
  }

  friend f32x8 operator+(f32x8 a, f32x8 b) noexcept {
    return f32x8{_mm256_add_ps(a.v, b.v)};
  }
  friend f32x8 operator-(f32x8 a, f32x8 b) noexcept {
    return f32x8{_mm256_sub_ps(a.v, b.v)};
  }
  friend f32x8 operator*(f32x8 a, f32x8 b) noexcept {
    return f32x8{_mm256_mul_ps(a.v, b.v)};
  }
  f32x8 fma(f32x8 b, f32x8 c) const noexcept {
#if defined(__FMA__) || defined(_MSC_VER)
    return f32x8{_mm256_fmadd_ps(v, b.v, c.v)};
#else
    return f32x8{_mm256_add_ps(_mm256_mul_ps(v, b.v), c.v)};
#endif
  }
  f32x8 sqrt() const noexcept { return f32x8{_mm256_sqrt_ps(v)}; }

  f32x8 cmple(f32x8 o) const noexcept {
    return f32x8{_mm256_cmp_ps(v, o.v, _CMP_LE_OQ)};
  }
  f32x8 cmplt(f32x8 o) const noexcept {
    return f32x8{_mm256_cmp_ps(v, o.v, _CMP_LT_OQ)};
  }
  f32x8 cmpeq(f32x8 o) const noexcept {
    return f32x8{_mm256_cmp_ps(v, o.v, _CMP_EQ_OQ)};
  }

  friend f32x8 operator&(f32x8 a, f32x8 b) noexcept {
    return f32x8{_mm256_and_ps(a.v, b.v)};
  }
  friend f32x8 operator|(f32x8 a, f32x8 b) noexcept {
    return f32x8{_mm256_or_ps(a.v, b.v)};
  }
  f32x8 andnot(f32x8 o) const noexcept {
    return f32x8{_mm256_andnot_ps(v, o.v)};
  }

  int movemask() const noexcept { return _mm256_movemask_ps(v); }
  bool any() const noexcept { return movemask() != 0; }
  bool all() const noexcept { return movemask() == 0xFF; }

  __m256i bits() const noexcept { return _mm256_castps_si256(v); }
  static f32x8 from_bits(__m256i b) noexcept {
    return f32x8{_mm256_castsi256_ps(b)};
  }
};

#else // !__AVX2__: скалярный fallback с тем же API для COFF/SDK.

// NOLINTNEXTLINE — fallback виден только без /arch:AVX2.
struct f32x8 {
  float v[8]{};

  f32x8() noexcept = default;

  static f32x8 load(const float *p) noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = p[i];
    return r;
  }
  void store(float *p) const noexcept {
    for (size_t i = 0; i < 8; ++i)
      p[i] = v[i];
  }
  static f32x8 splat(float s) noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = s;
    return r;
  }
  static f32x8 zero() noexcept { return f32x8{}; }
  static f32x8 pack(float a, float b, float c, float d, float e, float f,
                    float g, float h) noexcept {
    f32x8 r;
    r.v[0] = a;
    r.v[1] = b;
    r.v[2] = c;
    r.v[3] = d;
    r.v[4] = e;
    r.v[5] = f;
    r.v[6] = g;
    r.v[7] = h;
    return r;
  }

  friend f32x8 operator+(f32x8 a, const f32x8 &b) noexcept {
    for (size_t i = 0; i < 8; ++i)
      a.v[i] += b.v[i];
    return a;
  }
  friend f32x8 operator-(f32x8 a, const f32x8 &b) noexcept {
    for (size_t i = 0; i < 8; ++i)
      a.v[i] -= b.v[i];
    return a;
  }
  friend f32x8 operator*(f32x8 a, const f32x8 &b) noexcept {
    for (size_t i = 0; i < 8; ++i)
      a.v[i] *= b.v[i];
    return a;
  }
  f32x8 fma(const f32x8 &b, const f32x8 &c) const noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = v[i] * b.v[i] + c.v[i];
    return r;
  }
  f32x8 sqrt() const noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = ::fn::Sqrt(v[i]);
    return r;
  }

  static float MaskBit(bool b) noexcept {
    return std::bit_cast<float>(b ? 0xFFFFFFFFu : 0u);
  }
  f32x8 cmple(const f32x8 &o) const noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = MaskBit(v[i] <= o.v[i]);
    return r;
  }
  f32x8 cmplt(const f32x8 &o) const noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = MaskBit(v[i] < o.v[i]);
    return r;
  }
  f32x8 cmpeq(const f32x8 &o) const noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = MaskBit(v[i] == o.v[i]);
    return r;
  }

  friend f32x8 operator&(f32x8 a, const f32x8 &b) noexcept {
    for (size_t i = 0; i < 8; ++i)
      a.v[i] = std::bit_cast<float>(std::bit_cast<uint32_t>(a.v[i]) &
                                    std::bit_cast<uint32_t>(b.v[i]));
    return a;
  }
  friend f32x8 operator|(f32x8 a, const f32x8 &b) noexcept {
    for (size_t i = 0; i < 8; ++i)
      a.v[i] = std::bit_cast<float>(std::bit_cast<uint32_t>(a.v[i]) |
                                    std::bit_cast<uint32_t>(b.v[i]));
    return a;
  }
  f32x8 andnot(const f32x8 &o) const noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = std::bit_cast<float>(~std::bit_cast<uint32_t>(v[i]) &
                                    std::bit_cast<uint32_t>(o.v[i]));
    return r;
  }

  int movemask() const noexcept {
    int m = 0;
    for (size_t i = 0; i < 8; ++i)
      if ((std::bit_cast<uint32_t>(v[i]) >> 31) != 0u)
        m |= 1 << i;
    return m;
  }
  bool any() const noexcept { return movemask() != 0; }
  bool all() const noexcept { return movemask() == 0xFF; }

  // Same API as the AVX2 branch (bitwise reinterpret as u32 lanes);
  // the container differs (__m256i needs __AVX2__) but round-trips.
  using bits_t = std::array<uint32_t, 8>;
  bits_t bits() const noexcept {
    bits_t b{};
    for (size_t i = 0; i < 8; ++i)
      b[i] = std::bit_cast<uint32_t>(v[i]);
    return b;
  }
  static f32x8 from_bits(bits_t b) noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = std::bit_cast<float>(b[i]);
    return r;
  }
};

#endif // __AVX2__

static_assert(std::is_trivially_copyable_v<f32x8>,
              "fn::f32x8 must stay trivially copyable");
static_assert(sizeof(f32x8) == 32, "fn::f32x8 is one AVX register");

} // namespace fn
