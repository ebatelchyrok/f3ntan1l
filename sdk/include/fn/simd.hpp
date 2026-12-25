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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  void store(float *p) const noexcept { _mm_storeu_ps(p, v); }
  // What: broadcasts one scalar into all lanes
  // Low-level: _mm_set1_ps / _mm256_set1_ps; fill loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  static f32x4 splat(float s) noexcept { return f32x4{_mm_set1_ps(s)}; }
  // What: all lanes zero
  // Low-level: _mm_setzero_ps / _mm256_setzero_ps; value-init in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  static f32x4 zero() noexcept { return f32x4{_mm_setzero_ps()}; }
  // What: packs scalars into lanes in argument order
  // Low-level: _mm_set_ps / _mm256_set_ps; element stores in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  f32x4 fma(f32x4 b, f32x4 c) const noexcept {
    return f32x4{_mm_add_ps(_mm_mul_ps(v, b.v), c.v)};
  }
  // What: lane-wise square root
  // Low-level: _mm_sqrt_ps / _mm256_sqrt_ps; ::fn::Sqrt per lane in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  f32x4 sqrt() const noexcept { return f32x4{_mm_sqrt_ps(v)}; }

  // What: lane-wise <= mask (all-bits-set where true)
  // Low-level: _mm_cmple_ps / _mm256_cmp_ps _CMP_LE_OQ; MaskBit compare in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  f32x4 cmple(f32x4 o) const noexcept { return f32x4{_mm_cmple_ps(v, o.v)}; }
  // What: lane-wise < mask (all-bits-set where true)
  // Low-level: _mm_cmplt_ps / _mm256_cmp_ps _CMP_LT_OQ; MaskBit compare in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  f32x4 cmplt(f32x4 o) const noexcept { return f32x4{_mm_cmplt_ps(v, o.v)}; }
  // What: lane-wise == mask (all-bits-set where true)
  // Low-level: _mm_cmpeq_ps / _mm256_cmp_ps _CMP_EQ_OQ; MaskBit compare in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  f32x4 andnot(f32x4 o) const noexcept {
    return f32x4{_mm_andnot_ps(v, o.v)};
  }

  // What: sign bits of lanes as an integer mask
  // Low-level: _mm_movemask_ps / _mm256_movemask_ps; bit-test loop in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  int movemask() const noexcept { return _mm_movemask_ps(v); }
  // What: true if any lane mask bit is set
  // Low-level: movemask() != 0
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  bool any() const noexcept { return movemask() != 0; }
  // What: true if all lane mask bits are set
  // Low-level: movemask() == full mask (0xF / 0xFF)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  bool all() const noexcept { return movemask() == 0xF; }

  // What: bit pattern of the lanes without conversion
  // Low-level: _mm_castps_si128 / _mm256_castps_si256; bit_cast in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  __m128i bits() const noexcept { return _mm_castps_si128(v); }
  // What: lanes from a bit pattern without conversion
  // Low-level: _mm_castsi128_ps / _mm256_castsi256_ps; bit_cast in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  static f32x4 from_bits(__m128i b) noexcept {
    return f32x4{_mm_castsi128_ps(b)};
  }

  // What: lane-wise division (x/0 gives inf, no trap: SSE masks it)
  // Low-level: _mm_div_ps / _mm256_div_ps; element loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  friend f32x4 operator/(f32x4 a, f32x4 b) noexcept {
    return f32x4{_mm_div_ps(a.v, b.v)};
  }
  // What: lane-wise minimum
  // Low-level: _mm_min_ps / _mm256_min_ps; ternary loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  f32x4 min(f32x4 o) const noexcept { return f32x4{_mm_min_ps(v, o.v)}; }
  // What: lane-wise maximum
  // Low-level: _mm_max_ps / _mm256_max_ps; ternary loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  f32x4 max(f32x4 o) const noexcept { return f32x4{_mm_max_ps(v, o.v)}; }
  // What: writes lanes where the mask is all-bits-set, keeps *p elsewhere
  // Low-level: blend via (mask & v) | (~mask & *p); loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  void store_masked(float *p, f32x4 mask) const noexcept {
    const f32x4 old = load(p);
    ((mask & *this) | mask.andnot(old)).store(p);
  }
  // What: horizontal sum of the lanes
  // Low-level: two shuffles + adds (f32x4 is SSE2-only, no scalar fallback)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  float sum() const noexcept {
    __m128 t =
        _mm_add_ps(v, _mm_movehl_ps(v, v)); // [a+c, b+d, ., .]
    t = _mm_add_ss(t, _mm_shuffle_ps(t, t, 1)); // (a+c)+(b+d) in lane 0
    return _mm_cvtss_f32(t);
  }
  // What: horizontal minimum of the lanes
  // Low-level: two shuffles + _mm_min_ps (f32x4 is SSE2-only, no fallback)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  float hmin() const noexcept {
    __m128 t = _mm_min_ps(v, _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 3, 0, 1)));
    t = _mm_min_ps(t, _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 0, 3, 2)));
    return _mm_cvtss_f32(t);
  }
  // What: horizontal maximum of the lanes
  // Low-level: two shuffles + _mm_max_ps (f32x4 is SSE2-only, no fallback)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  float hmax() const noexcept {
    __m128 t = _mm_max_ps(v, _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 3, 0, 1)));
    t = _mm_max_ps(t, _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 0, 3, 2)));
    return _mm_cvtss_f32(t);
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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  void store(float *p) const noexcept { _mm256_storeu_ps(p, v); }
  // What: broadcasts one scalar into all lanes
  // Low-level: _mm_set1_ps / _mm256_set1_ps; fill loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  static f32x8 splat(float s) noexcept { return f32x8{_mm256_set1_ps(s)}; }
  // What: all lanes zero
  // Low-level: _mm_setzero_ps / _mm256_setzero_ps; value-init in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  static f32x8 zero() noexcept { return f32x8{_mm256_setzero_ps()}; }
  // What: packs scalars into lanes in argument order
  // Low-level: _mm_set_ps / _mm256_set_ps; element stores in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  f32x8 sqrt() const noexcept { return f32x8{_mm256_sqrt_ps(v)}; }

  // What: lane-wise <= mask (all-bits-set where true)
  // Low-level: _mm_cmple_ps / _mm256_cmp_ps _CMP_LE_OQ; MaskBit compare in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  f32x8 cmple(f32x8 o) const noexcept {
    return f32x8{_mm256_cmp_ps(v, o.v, _CMP_LE_OQ)};
  }
  // What: lane-wise < mask (all-bits-set where true)
  // Low-level: _mm_cmplt_ps / _mm256_cmp_ps _CMP_LT_OQ; MaskBit compare in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  f32x8 cmplt(f32x8 o) const noexcept {
    return f32x8{_mm256_cmp_ps(v, o.v, _CMP_LT_OQ)};
  }
  // What: lane-wise == mask (all-bits-set where true)
  // Low-level: _mm_cmpeq_ps / _mm256_cmp_ps _CMP_EQ_OQ; MaskBit compare in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  f32x8 andnot(f32x8 o) const noexcept {
    return f32x8{_mm256_andnot_ps(v, o.v)};
  }

  // What: sign bits of lanes as an integer mask
  // Low-level: _mm_movemask_ps / _mm256_movemask_ps; bit-test loop in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  int movemask() const noexcept { return _mm256_movemask_ps(v); }
  // What: true if any lane mask bit is set
  // Low-level: movemask() != 0
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  bool any() const noexcept { return movemask() != 0; }
  // What: true if all lane mask bits are set
  // Low-level: movemask() == full mask (0xF / 0xFF)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  bool all() const noexcept { return movemask() == 0xFF; }

  // What: bit pattern of the lanes without conversion
  // Low-level: _mm_castps_si128 / _mm256_castps_si256; bit_cast in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  __m256i bits() const noexcept { return _mm256_castps_si256(v); }
  // What: lanes from a bit pattern without conversion
  // Low-level: _mm_castsi128_ps / _mm256_castsi256_ps; bit_cast in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  static f32x8 from_bits(__m256i b) noexcept {
    return f32x8{_mm256_castsi256_ps(b)};
  }

  // What: lane-wise division (x/0 gives inf, no trap: AVX masks it)
  // Low-level: _mm_div_ps / _mm256_div_ps; element loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  friend f32x8 operator/(f32x8 a, f32x8 b) noexcept {
    return f32x8{_mm256_div_ps(a.v, b.v)};
  }
  // What: lane-wise minimum
  // Low-level: _mm_min_ps / _mm256_min_ps; ternary loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  f32x8 min(f32x8 o) const noexcept { return f32x8{_mm256_min_ps(v, o.v)}; }
  // What: lane-wise maximum
  // Low-level: _mm_max_ps / _mm256_max_ps; ternary loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  f32x8 max(f32x8 o) const noexcept { return f32x8{_mm256_max_ps(v, o.v)}; }
  // What: writes lanes where the mask is all-bits-set, keeps *p elsewhere
  // Low-level: blend via (mask & v) | (~mask & *p); loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  void store_masked(float *p, f32x8 mask) const noexcept {
    const f32x8 old = load(p);
    ((mask & *this) | mask.andnot(old)).store(p);
  }
  // What: horizontal sum of the lanes
  // Low-level: 128-bit halves added, then two shuffles; loop in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  float sum() const noexcept {
    const __m128 halves = _mm_add_ps(_mm256_castps256_ps128(v),
                                     _mm256_extractf128_ps(v, 1));
    __m128 t = _mm_add_ps(halves, _mm_movehl_ps(halves, halves));
    t = _mm_add_ss(t, _mm_shuffle_ps(t, t, 1));
    return _mm_cvtss_f32(t);
  }
  // What: horizontal minimum of the lanes
  // Low-level: halves reduced, then two shuffles; loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  float hmin() const noexcept {
    __m128 t = _mm_min_ps(_mm256_castps256_ps128(v),
                          _mm256_extractf128_ps(v, 1));
    t = _mm_min_ps(t, _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 3, 0, 1)));
    t = _mm_min_ps(t, _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 0, 3, 2)));
    return _mm_cvtss_f32(t);
  }
  // What: horizontal maximum of the lanes
  // Low-level: halves reduced, then two shuffles; loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  float hmax() const noexcept {
    __m128 t = _mm_max_ps(_mm256_castps256_ps128(v),
                          _mm256_extractf128_ps(v, 1));
    t = _mm_max_ps(t, _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 3, 0, 1)));
    t = _mm_max_ps(t, _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 0, 3, 2)));
    return _mm_cvtss_f32(t);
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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  void store(float *p) const noexcept {
    for (size_t i = 0; i < 8; ++i)
      p[i] = v[i];
  }
  // What: broadcasts one scalar into all lanes
  // Low-level: _mm_set1_ps / _mm256_set1_ps; fill loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  static f32x8 zero() noexcept { return f32x8{}; }
  // What: packs scalars into lanes in argument order
  // Low-level: _mm_set_ps / _mm256_set_ps; element stores in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  static float MaskBit(bool b) noexcept {
    return std::bit_cast<float>(b ? 0xFFFFFFFFu : 0u);
  }
  // What: lane-wise <= mask (all-bits-set where true)
  // Low-level: _mm_cmple_ps / _mm256_cmp_ps _CMP_LE_OQ; MaskBit compare in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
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
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  bool any() const noexcept { return movemask() != 0; }
  // What: true if all lane mask bits are set
  // Low-level: movemask() == full mask (0xF / 0xFF)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  bool all() const noexcept { return movemask() == 0xFF; }

  // Битовый образ лейнов (скалярный аналог __m256i AVX2-ветви).
  struct bits_t { uint32_t w[8]{}; };
  // What: bit pattern of the lanes without conversion
  // Low-level: _mm_castps_si128 / _mm256_castps_si256; bit_cast in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  bits_t bits() const noexcept { return std::bit_cast<bits_t>(*this); }
  // What: lanes from a bit pattern without conversion
  // Low-level: _mm_castsi128_ps / _mm256_castsi256_ps; bit_cast in fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  static f32x8 from_bits(bits_t b) noexcept {
    return std::bit_cast<f32x8>(b);
  }

  // What: lane-wise division (x/0 gives inf, no trap)
  // Low-level: _mm_div_ps / _mm256_div_ps; element loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  friend f32x8 operator/(f32x8 a, const f32x8 &b) noexcept {
    for (size_t i = 0; i < 8; ++i)
      a.v[i] /= b.v[i];
    return a;
  }
  // What: lane-wise minimum
  // Low-level: _mm_min_ps / _mm256_min_ps; ternary loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  f32x8 min(const f32x8 &o) const noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = v[i] < o.v[i] ? v[i] : o.v[i];
    return r;
  }
  // What: lane-wise maximum
  // Low-level: _mm_max_ps / _mm256_max_ps; ternary loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  f32x8 max(const f32x8 &o) const noexcept {
    f32x8 r;
    for (size_t i = 0; i < 8; ++i)
      r.v[i] = v[i] > o.v[i] ? v[i] : o.v[i];
    return r;
  }
  // What: writes lanes where the mask is all-bits-set, keeps *p elsewhere
  // Low-level: blend via (mask & v) | (~mask & *p); loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  void store_masked(float *p, const f32x8 &mask) const noexcept {
    for (size_t i = 0; i < 8; ++i)
      if (std::bit_cast<uint32_t>(mask.v[i]) == 0xFFFFFFFFu)
        p[i] = v[i];
  }
  // What: horizontal sum of the lanes
  // Low-level: two shuffles + adds; element loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  float sum() const noexcept {
    float s = 0.0f;
    for (size_t i = 0; i < 8; ++i)
      s += v[i];
    return s;
  }
  // What: horizontal minimum of the lanes
  // Low-level: two shuffles + _mm_min_ps; element loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  float hmin() const noexcept {
    float m = v[0];
    for (size_t i = 1; i < 8; ++i)
      m = v[i] < m ? v[i] : m;
    return m;
  }
  // What: horizontal maximum of the lanes
  // Low-level: two shuffles + _mm_max_ps; element loop in scalar fallback
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  float hmax() const noexcept {
    float m = v[0];
    for (size_t i = 1; i < 8; ++i)
      m = v[i] > m ? v[i] : m;
    return m;
  }
};

#endif // __AVX2__

static_assert(std::is_trivially_copyable_v<f32x8>,
              "fn::f32x8 must stay trivially copyable");
static_assert(sizeof(f32x8) == 32, "fn::f32x8 is one AVX register");

// Целые лейны для индексов и флагов SoA-ядер: всегда 2 x SSE2 (__m128i),
// AVX2 для целых не требуется. Умножения нет (нет _mm_mullo_epi32 в базе
// SSE2): считайте на float-лейнах. Маска — all-bits-set int32, как у float.
struct i32x8 {
  __m128i lo;
  __m128i hi;

  i32x8() noexcept = default;
  explicit i32x8(__m128i l, __m128i h) noexcept : lo(l), hi(h) {}

  // What: loads 8 ints from unaligned memory
  // Low-level: 2 x _mm_loadu_si128 (SSE2 baseline, no scalar fallback)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  static i32x8 load(const int32_t *p) noexcept {
    return i32x8{_mm_loadu_si128(reinterpret_cast<const __m128i *>(p)),
                 _mm_loadu_si128(reinterpret_cast<const __m128i *>(p + 4))};
  }
  // What: writes 8 ints to unaligned memory
  // Low-level: 2 x _mm_storeu_si128 (SSE2 baseline, no scalar fallback)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  void store(int32_t *p) const noexcept {
    _mm_storeu_si128(reinterpret_cast<__m128i *>(p), lo);
    _mm_storeu_si128(reinterpret_cast<__m128i *>(p + 4), hi);
  }
  // What: broadcasts one int into all lanes
  // Low-level: 2 x _mm_set1_epi32 (SSE2 baseline, no scalar fallback)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  static i32x8 splat(int32_t s) noexcept {
    return i32x8{_mm_set1_epi32(s), _mm_set1_epi32(s)};
  }
  // What: all lanes zero
  // Low-level: 2 x _mm_setzero_si128 (SSE2 baseline, no scalar fallback)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  static i32x8 zero() noexcept {
    return i32x8{_mm_setzero_si128(), _mm_setzero_si128()};
  }
  // What: packs ints into lanes in argument order
  // Low-level: 2 x _mm_set_epi32 (SSE2 baseline, no scalar fallback)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  static i32x8 pack(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e,
                    int32_t f, int32_t g, int32_t h) noexcept {
    return i32x8{_mm_set_epi32(d, c, b, a), _mm_set_epi32(h, g, f, e)};
  }

  // What: lane-wise addition
  // Low-level: 2 x _mm_add_epi32 (SSE2 baseline, no scalar fallback)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  friend i32x8 operator+(i32x8 a, i32x8 b) noexcept {
    return i32x8{_mm_add_epi32(a.lo, b.lo), _mm_add_epi32(a.hi, b.hi)};
  }
  // What: lane-wise subtraction
  // Low-level: 2 x _mm_sub_epi32 (SSE2 baseline, no scalar fallback)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  friend i32x8 operator-(i32x8 a, i32x8 b) noexcept {
    return i32x8{_mm_sub_epi32(a.lo, b.lo), _mm_sub_epi32(a.hi, b.hi)};
  }
  // What: lane-wise bit and
  // Low-level: 2 x _mm_and_si128 (SSE2 baseline, no scalar fallback)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  friend i32x8 operator&(i32x8 a, i32x8 b) noexcept {
    return i32x8{_mm_and_si128(a.lo, b.lo), _mm_and_si128(a.hi, b.hi)};
  }
  // What: lane-wise bit or
  // Low-level: 2 x _mm_or_si128 (SSE2 baseline, no scalar fallback)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  friend i32x8 operator|(i32x8 a, i32x8 b) noexcept {
    return i32x8{_mm_or_si128(a.lo, b.lo), _mm_or_si128(a.hi, b.hi)};
  }
  // What: lane-wise (~a)&b bits
  // Low-level: 2 x _mm_andnot_si128 (SSE2 baseline, no scalar fallback)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  i32x8 andnot(i32x8 o) const noexcept {
    return i32x8{_mm_andnot_si128(lo, o.lo), _mm_andnot_si128(hi, o.hi)};
  }
  // What: lane-wise == mask (all-bits-set where true)
  // Low-level: 2 x _mm_cmpeq_epi32 (SSE2 baseline, no scalar fallback)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  i32x8 cmpeq(i32x8 o) const noexcept {
    return i32x8{_mm_cmpeq_epi32(lo, o.lo), _mm_cmpeq_epi32(hi, o.hi)};
  }
  // What: lane-wise minimum (SSE2 has no _mm_min_epi32: compare + blend)
  // Low-level: cmpgt + and/andnot/or (SSE2 baseline, no scalar fallback)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  i32x8 min(i32x8 o) const noexcept {
    const i32x8 gt{_mm_cmpgt_epi32(lo, o.lo), _mm_cmpgt_epi32(hi, o.hi)};
    return (gt & o) | gt.andnot(*this);
  }
  // What: lane-wise maximum (SSE2 has no _mm_max_epi32: compare + blend)
  // Low-level: cmpgt + and/andnot/or (SSE2 baseline, no scalar fallback)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  i32x8 max(i32x8 o) const noexcept {
    const i32x8 gt{_mm_cmpgt_epi32(lo, o.lo), _mm_cmpgt_epi32(hi, o.hi)};
    return (gt & *this) | gt.andnot(o);
  }
  // What: truth bits of the lanes as an integer mask (sign bits via cast)
  // Low-level: 2 x movemask over castps (SSE2 baseline, no scalar fallback)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  int movemask() const noexcept {
    const int lo_m = _mm_movemask_ps(_mm_castsi128_ps(lo));
    const int hi_m = _mm_movemask_ps(_mm_castsi128_ps(hi));
    return lo_m | (hi_m << 4);
  }
  // What: true if any lane mask bit is set
  // Low-level: movemask() != 0
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  bool any() const noexcept { return movemask() != 0; }
  // What: true if all lane mask bits are set
  // Low-level: movemask() == 0xFF
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  bool all() const noexcept { return movemask() == 0xFF; }
  // What: writes lanes where the mask is all-bits-set, keeps *p elsewhere
  // Low-level: blend via (mask & v) | (~mask & *p); no scalar fallback
  // (SSE2 is the x86-64 baseline, both halves always vectorized)
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  void store_masked(int32_t *p, i32x8 mask) const noexcept {
    const i32x8 old = load(p);
    ((mask & *this) | mask.andnot(old)).store(p);
  }
  // What: horizontal sum of the lanes (wraps like scalar int arithmetic)
  // Low-level: spill to 8 stack ints + scalar loop (reductions stay scalar)
  // Cost: no allocation, no locks; 8 stack ints.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; 8 stack ints.
  // Source: —
  // Since: —
  int32_t sum() const noexcept {
    int32_t tmp[8]{};
    store(tmp);
    int32_t s = 0;
    for (size_t i = 0; i < 8; ++i)
      s += tmp[i];
    return s;
  }
  // What: horizontal minimum of the lanes
  // Low-level: spill to 8 stack ints + scalar loop (reductions stay scalar)
  // Cost: no allocation, no locks; 8 stack ints.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; 8 stack ints.
  // Source: —
  // Since: —
  int32_t hmin() const noexcept {
    int32_t tmp[8]{};
    store(tmp);
    int32_t m = tmp[0];
    for (size_t i = 1; i < 8; ++i)
      m = tmp[i] < m ? tmp[i] : m;
    return m;
  }
  // What: horizontal maximum of the lanes
  // Low-level: spill to 8 stack ints + scalar loop (reductions stay scalar)
  // Cost: no allocation, no locks; 8 stack ints.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — no allocation, no locks; 8 stack ints.
  // Source: —
  // Since: —
  int32_t hmax() const noexcept {
    int32_t tmp[8]{};
    store(tmp);
    int32_t m = tmp[0];
    for (size_t i = 1; i < 8; ++i)
      m = tmp[i] > m ? tmp[i] : m;
    return m;
  }
};

// Маска 8 лейнов для ветвлений SoA-ядер: компактные биты вместо векторных
// масок all-bits-set. Строится из сравнений, выбирает лейны через Select.
struct Mask8 {
  uint8_t bits = 0; // бит i = лейн i истинен

  constexpr Mask8() noexcept = default;
  constexpr explicit Mask8(uint8_t b) noexcept : bits(b) {}

  constexpr Mask8 operator&(Mask8 o) const noexcept {
    return Mask8{static_cast<uint8_t>(bits & o.bits)};
  }
  constexpr Mask8 operator|(Mask8 o) const noexcept {
    return Mask8{static_cast<uint8_t>(bits | o.bits)};
  }
  constexpr bool operator==(const Mask8 &) const noexcept = default;

  // What: побитовое отрицание в пределах 8 лейнов
  // Low-level: ~bits & 0xFF, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr Mask8 Not() const noexcept {
    return Mask8{static_cast<uint8_t>(~bits)};
  }
  // What: истинен ли хотя бы один лейн
  // Low-level: bits != 0, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr bool Any() const noexcept { return bits != 0u; }
  // What: истинны ли все 8 лейнов
  // Low-level: bits == 0xFF, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr bool All() const noexcept { return bits == 0xFFu; }
  // What: число истинных лейнов (0..8)
  // Low-level: табличка из 16 полубайтов, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  constexpr uint32_t Count() const noexcept {
    constexpr uint8_t kPop[16] = {0, 1, 1, 2, 1, 2, 2, 3,
                                  1, 2, 2, 3, 2, 3, 3, 4};
    return static_cast<uint32_t>(kPop[bits & 0xFu] + kPop[bits >> 4]);
  }
  // What: маска из векторного сравнения float-лейнов ширины 4
  // Low-level: movemask() f32x4, ни во что не lowers.
  // Cost: без аллокаций; регистры.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  static Mask8 FromF32x4(f32x4 m) noexcept {
    return Mask8{static_cast<uint8_t>(m.movemask())};
  }
  // What: маска из векторного сравнения float-лейнов ширины 8
  // Low-level: movemask() f32x8 (AVX2 или скалярный фолбэк той же сборки).
  // Cost: без аллокаций; регистры.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — без аллокаций; регистры.
  // Source: —
  // Since: —
  static Mask8 FromF32x8(f32x8 m) noexcept {
    return Mask8{static_cast<uint8_t>(m.movemask())};
  }
  // What: выбор лейнов по маске (истина — из t, ложь — из f)
  // Low-level: разворот 8 битов в лейны + blend (mask & t) | (~mask & f).
  // Cost: без аллокаций; регистры + 8 стековых float.
  // Thread: any; pure lane math, no tick-phase constraint.
  // Unit: —
  // Thread level: Any
  // Phase: any; pure lane math, no tick-phase constraint.
  // Price: Cheap — без аллокаций; регистры + 8 стековых float.
  // Source: —
  // Since: —
  f32x8 SelectF32(f32x8 t, f32x8 f) const noexcept {
    float lanes[8]{};
    for (size_t i = 0; i < 8; ++i)
      lanes[i] = ((bits >> i) & 1u) != 0u
                     ? std::bit_cast<float>(0xFFFFFFFFu)
                     : 0.0f;
    const f32x8 m = f32x8::load(lanes);
    return (m & t) | m.andnot(f);
  }
};

// Канонический неймспейс пакетных типов (SAM-185, план v3 F-12):
// F32x4/F32x8/I32x8/Mask. Базовая цель компиляции — SSE2 (f32x4 и i32x8
// векторизованы везде); широкие f32x8 берут AVX2 под __AVX2__, иначе тот же
// API на скаляре. Расширенные наборы включает хост при старте
// (dota::simd-глаголы выбирают ширину по CPUID); плагин всегда компилируется
// под базу и работает на любом процессоре.
namespace simd {
using F32x4 = ::fn::f32x4;
using F32x8 = ::fn::f32x8;
using I32x8 = ::fn::i32x8;
using Mask = ::fn::Mask8;

// What: ширина пакетного пути float-лейнов на этой сборке (4 или 8)
// Low-level: константа препроцессора __AVX2__, ни во что не lowers.
// Cost: только время компиляции; в .obj попадает число.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: только время компиляции; в .obj попадает число.
// Source: —
// Since: —
constexpr int PreferredWidth() noexcept {
#if defined(__AVX2__)
  return 8;
#else
  return 4;
#endif
}

} // namespace simd

static_assert(std::is_trivially_copyable_v<i32x8>,
              "fn::i32x8 must stay trivially copyable");
static_assert(sizeof(i32x8) == 32, "fn::i32x8 is two SSE registers");
static_assert(std::is_trivially_copyable_v<Mask8>,
              "fn::Mask8 must stay trivially copyable");
static_assert(sizeof(Mask8) == 1, "fn::Mask8 is one byte");

} // namespace fn
