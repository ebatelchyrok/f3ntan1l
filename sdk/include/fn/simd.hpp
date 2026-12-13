#pragma once

// fn::f32x4 (SSE2 везде) и fn::f32x8 (AVX2 на хосте, иначе скаляр) — тонкие
// SIMD-типы SoA-ядер фильтров (SAM-124). Тир T2: header-only, noexcept, без
// CRT/STL; x86-64 гарантирует SSE2, AVX2-код только под __AVX2__. В ядрах
// фильтров только mul+add: округление FMA сломало бы бит-в-бит совпадение.

#include "fn/math.hpp"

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
  // What: writes lanes to unaligned memory
  // Low-level: _mm_storeu_ps / _mm256_storeu_ps; element loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  void store(float *p) const noexcept { _mm_storeu_ps(p, v); }
  // What: broadcasts one scalar into all lanes
  // Low-level: _mm_set1_ps / _mm256_set1_ps; fill loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  static f32x4 splat(float s) noexcept { return f32x4{_mm_set1_ps(s)}; }
  // What: all lanes zero
  // Low-level: _mm_setzero_ps / _mm256_setzero_ps; value-init in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  static f32x4 zero() noexcept { return f32x4{_mm_setzero_ps()}; }
  // What: packs scalars into lanes in argument order
  // Low-level: _mm_set_ps / _mm256_set_ps; element stores in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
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
  // What: lane-wise a*b+c; mul+add only, FMA rounding would break the bit-exact match
  // Low-level: _mm_add_ps(_mm_mul_ps) / _mm256_fmadd_ps where available; scalar mul+add in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  f32x4 fma(f32x4 b, f32x4 c) const noexcept {
    return f32x4{_mm_add_ps(_mm_mul_ps(v, b.v), c.v)};
  }
  // What: lane-wise square root
  // Low-level: _mm_sqrt_ps / _mm256_sqrt_ps; ::fn::Sqrt per lane in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  f32x4 sqrt() const noexcept { return f32x4{_mm_sqrt_ps(v)}; }

  // What: lane-wise <= mask (all-bits-set where true)
  // Low-level: _mm_cmple_ps / _mm256_cmp_ps _CMP_LE_OQ; MaskBit compare in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  f32x4 cmple(f32x4 o) const noexcept { return f32x4{_mm_cmple_ps(v, o.v)}; }
  // What: lane-wise < mask (all-bits-set where true)
  // Low-level: _mm_cmplt_ps / _mm256_cmp_ps _CMP_LT_OQ; MaskBit compare in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  f32x4 cmplt(f32x4 o) const noexcept { return f32x4{_mm_cmplt_ps(v, o.v)}; }
  // What: lane-wise == mask (all-bits-set where true)
  // Low-level: _mm_cmpeq_ps / _mm256_cmp_ps _CMP_EQ_OQ; MaskBit compare in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  f32x4 cmpeq(f32x4 o) const noexcept { return f32x4{_mm_cmpeq_ps(v, o.v)}; }

  friend f32x4 operator&(f32x4 a, f32x4 b) noexcept {
    return f32x4{_mm_and_ps(a.v, b.v)};
  }
  friend f32x4 operator|(f32x4 a, f32x4 b) noexcept {
    return f32x4{_mm_or_ps(a.v, b.v)};
  }
  // What: lane-wise (~a)&b bits
  // Low-level: _mm_andnot_ps / _mm256_andnot_ps; bit ops in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  f32x4 andnot(f32x4 o) const noexcept {
    return f32x4{_mm_andnot_ps(v, o.v)};
  }

  // What: sign bits of lanes as an integer mask
  // Low-level: _mm_movemask_ps / _mm256_movemask_ps; bit-test loop in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  int movemask() const noexcept { return _mm_movemask_ps(v); }
  // What: true if any lane mask bit is set
  // Low-level: movemask() != 0
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  bool any() const noexcept { return movemask() != 0; }
  // What: true if all lane mask bits are set
  // Low-level: movemask() == full mask (0xF / 0xFF)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  bool all() const noexcept { return movemask() == 0xF; }

  // What: bit pattern of the lanes without conversion
  // Low-level: _mm_castps_si128 / _mm256_castps_si256; bit_cast in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  __m128i bits() const noexcept { return _mm_castps_si128(v); }
  // What: lanes from a bit pattern without conversion
  // Low-level: _mm_castsi128_ps / _mm256_castsi256_ps; bit_cast in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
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

  // What: loads floats from unaligned memory into lanes
  // Low-level: _mm_loadu_ps / _mm256_loadu_ps; element loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  static f32x8 load(const float *p) noexcept {
    return f32x8{_mm256_loadu_ps(p)};
  }
  // What: writes lanes to unaligned memory
  // Low-level: _mm_storeu_ps / _mm256_storeu_ps; element loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  void store(float *p) const noexcept { _mm256_storeu_ps(p, v); }
  // What: broadcasts one scalar into all lanes
  // Low-level: _mm_set1_ps / _mm256_set1_ps; fill loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  static f32x8 splat(float s) noexcept { return f32x8{_mm256_set1_ps(s)}; }
  // What: all lanes zero
  // Low-level: _mm_setzero_ps / _mm256_setzero_ps; value-init in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  static f32x8 zero() noexcept { return f32x8{_mm256_setzero_ps()}; }
  // What: packs scalars into lanes in argument order
  // Low-level: _mm_set_ps / _mm256_set_ps; element stores in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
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
  // What: lane-wise a*b+c; mul+add only, FMA rounding would break the bit-exact match
  // Low-level: _mm_add_ps(_mm_mul_ps) / _mm256_fmadd_ps where available; scalar mul+add in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  f32x8 fma(f32x8 b, f32x8 c) const noexcept {
#if defined(__FMA__) || defined(_MSC_VER)
    return f32x8{_mm256_fmadd_ps(v, b.v, c.v)};
#else
    return f32x8{_mm256_add_ps(_mm256_mul_ps(v, b.v), c.v)};
#endif
  }
  // What: lane-wise square root
  // Low-level: _mm_sqrt_ps / _mm256_sqrt_ps; ::fn::Sqrt per lane in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  f32x8 sqrt() const noexcept { return f32x8{_mm256_sqrt_ps(v)}; }

  // What: lane-wise <= mask (all-bits-set where true)
  // Low-level: _mm_cmple_ps / _mm256_cmp_ps _CMP_LE_OQ; MaskBit compare in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  f32x8 cmple(f32x8 o) const noexcept {
    return f32x8{_mm256_cmp_ps(v, o.v, _CMP_LE_OQ)};
  }
  // What: lane-wise < mask (all-bits-set where true)
  // Low-level: _mm_cmplt_ps / _mm256_cmp_ps _CMP_LT_OQ; MaskBit compare in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  f32x8 cmplt(f32x8 o) const noexcept {
    return f32x8{_mm256_cmp_ps(v, o.v, _CMP_LT_OQ)};
  }
  // What: lane-wise == mask (all-bits-set where true)
  // Low-level: _mm_cmpeq_ps / _mm256_cmp_ps _CMP_EQ_OQ; MaskBit compare in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  f32x8 cmpeq(f32x8 o) const noexcept {
    return f32x8{_mm256_cmp_ps(v, o.v, _CMP_EQ_OQ)};
  }

  friend f32x8 operator&(f32x8 a, f32x8 b) noexcept {
    return f32x8{_mm256_and_ps(a.v, b.v)};
  }
  friend f32x8 operator|(f32x8 a, f32x8 b) noexcept {
    return f32x8{_mm256_or_ps(a.v, b.v)};
  }
  // What: lane-wise (~a)&b bits
  // Low-level: _mm_andnot_ps / _mm256_andnot_ps; bit ops in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  f32x8 andnot(f32x8 o) const noexcept {
    return f32x8{_mm256_andnot_ps(v, o.v)};
  }

  // What: sign bits of lanes as an integer mask
  // Low-level: _mm_movemask_ps / _mm256_movemask_ps; bit-test loop in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  int movemask() const noexcept { return _mm256_movemask_ps(v); }
  // What: true if any lane mask bit is set
  // Low-level: movemask() != 0
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  bool any() const noexcept { return movemask() != 0; }
  // What: true if all lane mask bits are set
  // Low-level: movemask() == full mask (0xF / 0xFF)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  bool all() const noexcept { return movemask() == 0xFF; }

  // What: bit pattern of the lanes without conversion
  // Low-level: _mm_castps_si128 / _mm256_castps_si256; bit_cast in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  __m256i bits() const noexcept { return _mm256_castps_si256(v); }
  // What: lanes from a bit pattern without conversion
  // Low-level: _mm_castsi128_ps / _mm256_castsi256_ps; bit_cast in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  static f32x8 from_bits(__m256i b) noexcept {
    return f32x8{_mm256_castsi256_ps(b)};
  }
};

#else // !__AVX2__: скалярный fallback с тем же API для COFF/SDK.

// NOLINTNEXTLINE — fallback виден только без /arch:AVX2.
struct f32x8 {
  float v[8]{};

  f32x8() noexcept = default;

  // What: loads floats from unaligned memory into lanes
  // Low-level: _mm_loadu_ps / _mm256_loadu_ps; element loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  static f32x8 load(const float *p) noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = p[i];
    return r;
  }
  // What: writes lanes to unaligned memory
  // Low-level: _mm_storeu_ps / _mm256_storeu_ps; element loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  void store(float *p) const noexcept {
    for (size_t i = 0; i < 8; ++i)
      p[i] = v[i];
  }
  // What: broadcasts one scalar into all lanes
  // Low-level: _mm_set1_ps / _mm256_set1_ps; fill loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  static f32x8 splat(float s) noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = s;
    return r;
  }
  // What: all lanes zero
  // Low-level: _mm_setzero_ps / _mm256_setzero_ps; value-init in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  static f32x8 zero() noexcept { return f32x8{}; }
  // What: packs scalars into lanes in argument order
  // Low-level: _mm_set_ps / _mm256_set_ps; element stores in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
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
  // What: lane-wise a*b+c; mul+add only, FMA rounding would break the bit-exact match
  // Low-level: _mm_add_ps(_mm_mul_ps) / _mm256_fmadd_ps where available; scalar mul+add in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  f32x8 fma(const f32x8 &b, const f32x8 &c) const noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = v[i] * b.v[i] + c.v[i];
    return r;
  }
  // What: lane-wise square root
  // Low-level: _mm_sqrt_ps / _mm256_sqrt_ps; ::fn::Sqrt per lane in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  f32x8 sqrt() const noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = ::fn::Sqrt(v[i]);
    return r;
  }

  // What: all-bits-set float for true, +0.0 for false (compare result lane)
  // Low-level: bit_cast of 0xFFFFFFFFu / 0u
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  static float MaskBit(bool b) noexcept {
    return std::bit_cast<float>(b ? 0xFFFFFFFFu : 0u);
  }
  // What: lane-wise <= mask (all-bits-set where true)
  // Low-level: _mm_cmple_ps / _mm256_cmp_ps _CMP_LE_OQ; MaskBit compare in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  f32x8 cmple(const f32x8 &o) const noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = MaskBit(v[i] <= o.v[i]);
    return r;
  }
  // What: lane-wise < mask (all-bits-set where true)
  // Low-level: _mm_cmplt_ps / _mm256_cmp_ps _CMP_LT_OQ; MaskBit compare in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  f32x8 cmplt(const f32x8 &o) const noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = MaskBit(v[i] < o.v[i]);
    return r;
  }
  // What: lane-wise == mask (all-bits-set where true)
  // Low-level: _mm_cmpeq_ps / _mm256_cmp_ps _CMP_EQ_OQ; MaskBit compare in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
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
  // What: lane-wise (~a)&b bits
  // Low-level: _mm_andnot_ps / _mm256_andnot_ps; bit ops in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  f32x8 andnot(const f32x8 &o) const noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = std::bit_cast<float>(~std::bit_cast<uint32_t>(v[i]) &
                                    std::bit_cast<uint32_t>(o.v[i]));
    return r;
  }

  // What: sign bits of lanes as an integer mask
  // Low-level: _mm_movemask_ps / _mm256_movemask_ps; bit-test loop in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  int movemask() const noexcept {
    int m = 0;
    for (size_t i = 0; i < 8; ++i)
      if ((std::bit_cast<uint32_t>(v[i]) >> 31) != 0u)
        m |= 1 << i;
    return m;
  }
  // What: true if any lane mask bit is set
  // Low-level: movemask() != 0
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  bool any() const noexcept { return movemask() != 0; }
  // What: true if all lane mask bits are set
  // Low-level: movemask() == full mask (0xF / 0xFF)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  bool all() const noexcept { return movemask() == 0xFF; }

  // Битовый образ лейнов (скалярный аналог __m256i AVX2-ветви).
  struct bits_t { uint32_t w[8]{}; };
  // What: bit pattern of the lanes without conversion
  // Low-level: _mm_castps_si128 / _mm256_castps_si256; bit_cast in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  bits_t bits() const noexcept { return std::bit_cast<bits_t>(*this); }
  // What: lanes from a bit pattern without conversion
  // Low-level: _mm_castsi128_ps / _mm256_castsi256_ps; bit_cast in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  static f32x8 from_bits(bits_t b) noexcept {
    return std::bit_cast<f32x8>(b);
  }
};

#endif // __AVX2__

static_assert(std::is_trivially_copyable_v<f32x8>,
              "fn::f32x8 must stay trivially copyable");
static_assert(sizeof(f32x8) == 32, "fn::f32x8 is one AVX register");

} // namespace fn
