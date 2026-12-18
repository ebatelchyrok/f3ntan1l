# API: `sdk/include/fn/simd.hpp`

## `fn::f32x4::store`

```cpp
void store(float *p) const noexcept { _mm_storeu_ps(p, v); }
```

- **What:** What: writes lanes to unaligned memory
- **Low-level:** Low-level: _mm_storeu_ps / _mm256_storeu_ps; element loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x4::splat`

```cpp
static f32x4 splat(float s) noexcept { return f32x4{_mm_set1_ps(s)}; }
```

- **What:** What: broadcasts one scalar into all lanes
- **Low-level:** Low-level: _mm_set1_ps / _mm256_set1_ps; fill loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x4::zero`

```cpp
static f32x4 zero() noexcept { return f32x4{_mm_setzero_ps()}; }
```

- **What:** What: all lanes zero
- **Low-level:** Low-level: _mm_setzero_ps / _mm256_setzero_ps; value-init in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x4::pack`

```cpp
static f32x4 pack(float a, float b, float c, float d) noexcept {
```

- **What:** What: packs scalars into lanes in argument order
- **Low-level:** Low-level: _mm_set_ps / _mm256_set_ps; element stores in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x4::fma`

```cpp
f32x4 fma(f32x4 b, f32x4 c) const noexcept {
```

- **What:** What: lane-wise a*b+c; mul+add only, FMA rounding would break the bit-exact match
- **Low-level:** Low-level: _mm_add_ps(_mm_mul_ps) / _mm256_fmadd_ps where available; scalar mul+add in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x4::sqrt`

```cpp
f32x4 sqrt() const noexcept { return f32x4{_mm_sqrt_ps(v)}; }
```

- **What:** What: lane-wise square root
- **Low-level:** Low-level: _mm_sqrt_ps / _mm256_sqrt_ps; ::fn::Sqrt per lane in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x4::cmple`

```cpp
f32x4 cmple(f32x4 o) const noexcept { return f32x4{_mm_cmple_ps(v, o.v)}; }
```

- **What:** What: lane-wise <= mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmple_ps / _mm256_cmp_ps _CMP_LE_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x4::cmplt`

```cpp
f32x4 cmplt(f32x4 o) const noexcept { return f32x4{_mm_cmplt_ps(v, o.v)}; }
```

- **What:** What: lane-wise < mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmplt_ps / _mm256_cmp_ps _CMP_LT_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x4::cmpeq`

```cpp
f32x4 cmpeq(f32x4 o) const noexcept { return f32x4{_mm_cmpeq_ps(v, o.v)}; }
```

- **What:** What: lane-wise == mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmpeq_ps / _mm256_cmp_ps _CMP_EQ_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x4::andnot`

```cpp
f32x4 andnot(f32x4 o) const noexcept {
```

- **What:** What: lane-wise (~a)&b bits
- **Low-level:** Low-level: _mm_andnot_ps / _mm256_andnot_ps; bit ops in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x4::movemask`

```cpp
int movemask() const noexcept { return _mm_movemask_ps(v); }
```

- **What:** What: sign bits of lanes as an integer mask
- **Low-level:** Low-level: _mm_movemask_ps / _mm256_movemask_ps; bit-test loop in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x4::any`

```cpp
bool any() const noexcept { return movemask() != 0; }
```

- **What:** What: true if any lane mask bit is set
- **Low-level:** Low-level: movemask() != 0
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x4::all`

```cpp
bool all() const noexcept { return movemask() == 0xF; }
```

- **What:** What: true if all lane mask bits are set
- **Low-level:** Low-level: movemask() == full mask (0xF / 0xFF)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x4::bits`

```cpp
__m128i bits() const noexcept { return _mm_castps_si128(v); }
```

- **What:** What: bit pattern of the lanes without conversion
- **Low-level:** Low-level: _mm_castps_si128 / _mm256_castps_si256; bit_cast in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x4::from_bits`

```cpp
static f32x4 from_bits(__m128i b) noexcept {
```

- **What:** What: lanes from a bit pattern without conversion
- **Low-level:** Low-level: _mm_castsi128_ps / _mm256_castsi256_ps; bit_cast in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::store`

```cpp
void store(float *p) const noexcept { _mm256_storeu_ps(p, v); }
```

- **What:** What: writes lanes to unaligned memory
- **Low-level:** Low-level: _mm_storeu_ps / _mm256_storeu_ps; element loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::splat`

```cpp
static f32x8 splat(float s) noexcept { return f32x8{_mm256_set1_ps(s)}; }
```

- **What:** What: broadcasts one scalar into all lanes
- **Low-level:** Low-level: _mm_set1_ps / _mm256_set1_ps; fill loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::zero`

```cpp
static f32x8 zero() noexcept { return f32x8{_mm256_setzero_ps()}; }
```

- **What:** What: all lanes zero
- **Low-level:** Low-level: _mm_setzero_ps / _mm256_setzero_ps; value-init in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::pack`

```cpp
static f32x8 pack(float a, float b, float c, float d, float e, float f, float g, float h) noexcept {
```

- **What:** What: packs scalars into lanes in argument order
- **Low-level:** Low-level: _mm_set_ps / _mm256_set_ps; element stores in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::fma`

```cpp
f32x8 fma(f32x8 b, f32x8 c) const noexcept {
```

- **What:** What: lane-wise a*b+c; mul+add only, FMA rounding would break the bit-exact match
- **Low-level:** Low-level: _mm_add_ps(_mm_mul_ps) / _mm256_fmadd_ps where available; scalar mul+add in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::sqrt`

```cpp
f32x8 sqrt() const noexcept { return f32x8{_mm256_sqrt_ps(v)}; }
```

- **What:** What: lane-wise square root
- **Low-level:** Low-level: _mm_sqrt_ps / _mm256_sqrt_ps; ::fn::Sqrt per lane in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::cmple`

```cpp
f32x8 cmple(f32x8 o) const noexcept {
```

- **What:** What: lane-wise <= mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmple_ps / _mm256_cmp_ps _CMP_LE_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::cmplt`

```cpp
f32x8 cmplt(f32x8 o) const noexcept {
```

- **What:** What: lane-wise < mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmplt_ps / _mm256_cmp_ps _CMP_LT_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::cmpeq`

```cpp
f32x8 cmpeq(f32x8 o) const noexcept {
```

- **What:** What: lane-wise == mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmpeq_ps / _mm256_cmp_ps _CMP_EQ_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::andnot`

```cpp
f32x8 andnot(f32x8 o) const noexcept {
```

- **What:** What: lane-wise (~a)&b bits
- **Low-level:** Low-level: _mm_andnot_ps / _mm256_andnot_ps; bit ops in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::movemask`

```cpp
int movemask() const noexcept { return _mm256_movemask_ps(v); }
```

- **What:** What: sign bits of lanes as an integer mask
- **Low-level:** Low-level: _mm_movemask_ps / _mm256_movemask_ps; bit-test loop in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::any`

```cpp
bool any() const noexcept { return movemask() != 0; }
```

- **What:** What: true if any lane mask bit is set
- **Low-level:** Low-level: movemask() != 0
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::all`

```cpp
bool all() const noexcept { return movemask() == 0xFF; }
```

- **What:** What: true if all lane mask bits are set
- **Low-level:** Low-level: movemask() == full mask (0xF / 0xFF)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::bits`

```cpp
__m256i bits() const noexcept { return _mm256_castps_si256(v); }
```

- **What:** What: bit pattern of the lanes without conversion
- **Low-level:** Low-level: _mm_castps_si128 / _mm256_castps_si256; bit_cast in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::from_bits`

```cpp
static f32x8 from_bits(__m256i b) noexcept {
```

- **What:** What: lanes from a bit pattern without conversion
- **Low-level:** Low-level: _mm_castsi128_ps / _mm256_castsi256_ps; bit_cast in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::load`

```cpp
static f32x8 load(const float *p) noexcept {
```

- **What:** What: loads floats from unaligned memory into lanes
- **Low-level:** Low-level: _mm_loadu_ps / _mm256_loadu_ps; element loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::store`

```cpp
void store(float *p) const noexcept {
```

- **What:** What: writes lanes to unaligned memory
- **Low-level:** Low-level: _mm_storeu_ps / _mm256_storeu_ps; element loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::splat`

```cpp
static f32x8 splat(float s) noexcept {
```

- **What:** What: broadcasts one scalar into all lanes
- **Low-level:** Low-level: _mm_set1_ps / _mm256_set1_ps; fill loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::zero`

```cpp
static f32x8 zero() noexcept { return f32x8{}; }
```

- **What:** What: all lanes zero
- **Low-level:** Low-level: _mm_setzero_ps / _mm256_setzero_ps; value-init in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::pack`

```cpp
static f32x8 pack(float a, float b, float c, float d, float e, float f, float g, float h) noexcept {
```

- **What:** What: packs scalars into lanes in argument order
- **Low-level:** Low-level: _mm_set_ps / _mm256_set_ps; element stores in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::fma`

```cpp
f32x8 fma(const f32x8 &b, const f32x8 &c) const noexcept {
```

- **What:** What: lane-wise a*b+c; mul+add only, FMA rounding would break the bit-exact match
- **Low-level:** Low-level: _mm_add_ps(_mm_mul_ps) / _mm256_fmadd_ps where available; scalar mul+add in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::sqrt`

```cpp
f32x8 sqrt() const noexcept {
```

- **What:** What: lane-wise square root
- **Low-level:** Low-level: _mm_sqrt_ps / _mm256_sqrt_ps; ::fn::Sqrt per lane in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::MaskBit`

```cpp
static float MaskBit(bool b) noexcept {
```

- **What:** What: all-bits-set float for true, +0.0 for false (compare result lane)
- **Low-level:** Low-level: bit_cast of 0xFFFFFFFFu / 0u
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::cmple`

```cpp
f32x8 cmple(const f32x8 &o) const noexcept {
```

- **What:** What: lane-wise <= mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmple_ps / _mm256_cmp_ps _CMP_LE_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::cmplt`

```cpp
f32x8 cmplt(const f32x8 &o) const noexcept {
```

- **What:** What: lane-wise < mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmplt_ps / _mm256_cmp_ps _CMP_LT_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::cmpeq`

```cpp
f32x8 cmpeq(const f32x8 &o) const noexcept {
```

- **What:** What: lane-wise == mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmpeq_ps / _mm256_cmp_ps _CMP_EQ_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::andnot`

```cpp
f32x8 andnot(const f32x8 &o) const noexcept {
```

- **What:** What: lane-wise (~a)&b bits
- **Low-level:** Low-level: _mm_andnot_ps / _mm256_andnot_ps; bit ops in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::movemask`

```cpp
int movemask() const noexcept {
```

- **What:** What: sign bits of lanes as an integer mask
- **Low-level:** Low-level: _mm_movemask_ps / _mm256_movemask_ps; bit-test loop in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::any`

```cpp
bool any() const noexcept { return movemask() != 0; }
```

- **What:** What: true if any lane mask bit is set
- **Low-level:** Low-level: movemask() != 0
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::all`

```cpp
bool all() const noexcept { return movemask() == 0xFF; }
```

- **What:** What: true if all lane mask bits are set
- **Low-level:** Low-level: movemask() == full mask (0xF / 0xFF)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::bits`

```cpp
bits_t bits() const noexcept { return std::bit_cast<bits_t>(*this); }
```

- **What:** What: bit pattern of the lanes without conversion
- **Low-level:** Low-level: _mm_castps_si128 / _mm256_castps_si256; bit_cast in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.

## `fn::f32x8::from_bits`

```cpp
static f32x8 from_bits(bits_t b) noexcept {
```

- **What:** What: lanes from a bit pattern without conversion
- **Low-level:** Low-level: _mm_castsi128_ps / _mm256_castsi256_ps; bit_cast in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint.
