# API: `sdk/include/fn/simd.hpp`

## `fn::f32x4::store`

```cpp
void store(float *p) const noexcept { _mm_storeu_ps(p, v); }
```

- **What:** What: writes lanes to unaligned memory
- **Low-level:** Low-level: _mm_storeu_ps / _mm256_storeu_ps; element loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::splat`

```cpp
static f32x4 splat(float s) noexcept { return f32x4{_mm_set1_ps(s)}; }
```

- **What:** What: broadcasts one scalar into all lanes
- **Low-level:** Low-level: _mm_set1_ps / _mm256_set1_ps; fill loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::zero`

```cpp
static f32x4 zero() noexcept { return f32x4{_mm_setzero_ps()}; }
```

- **What:** What: all lanes zero
- **Low-level:** Low-level: _mm_setzero_ps / _mm256_setzero_ps; value-init in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::pack`

```cpp
static f32x4 pack(float a, float b, float c, float d) noexcept {
```

- **What:** What: packs scalars into lanes in argument order
- **Low-level:** Low-level: _mm_set_ps / _mm256_set_ps; element stores in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::fma`

```cpp
f32x4 fma(f32x4 b, f32x4 c) const noexcept {
```

- **What:** What: lane-wise a*b+c; mul+add only, FMA rounding would break the bit-exact match
- **Low-level:** Low-level: _mm_add_ps(_mm_mul_ps) / _mm256_fmadd_ps where available; scalar mul+add in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::sqrt`

```cpp
f32x4 sqrt() const noexcept { return f32x4{_mm_sqrt_ps(v)}; }
```

- **What:** What: lane-wise square root
- **Low-level:** Low-level: _mm_sqrt_ps / _mm256_sqrt_ps; ::fn::Sqrt per lane in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::cmple`

```cpp
f32x4 cmple(f32x4 o) const noexcept { return f32x4{_mm_cmple_ps(v, o.v)}; }
```

- **What:** What: lane-wise <= mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmple_ps / _mm256_cmp_ps _CMP_LE_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::cmplt`

```cpp
f32x4 cmplt(f32x4 o) const noexcept { return f32x4{_mm_cmplt_ps(v, o.v)}; }
```

- **What:** What: lane-wise < mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmplt_ps / _mm256_cmp_ps _CMP_LT_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::cmpeq`

```cpp
f32x4 cmpeq(f32x4 o) const noexcept { return f32x4{_mm_cmpeq_ps(v, o.v)}; }
```

- **What:** What: lane-wise == mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmpeq_ps / _mm256_cmp_ps _CMP_EQ_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::andnot`

```cpp
f32x4 andnot(f32x4 o) const noexcept {
```

- **What:** What: lane-wise (~a)&b bits
- **Low-level:** Low-level: _mm_andnot_ps / _mm256_andnot_ps; bit ops in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::movemask`

```cpp
int movemask() const noexcept { return _mm_movemask_ps(v); }
```

- **What:** What: sign bits of lanes as an integer mask
- **Low-level:** Low-level: _mm_movemask_ps / _mm256_movemask_ps; bit-test loop in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::any`

```cpp
bool any() const noexcept { return movemask() != 0; }
```

- **What:** What: true if any lane mask bit is set
- **Low-level:** Low-level: movemask() != 0
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::all`

```cpp
bool all() const noexcept { return movemask() == 0xF; }
```

- **What:** What: true if all lane mask bits are set
- **Low-level:** Low-level: movemask() == full mask (0xF / 0xFF)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::bits`

```cpp
__m128i bits() const noexcept { return _mm_castps_si128(v); }
```

- **What:** What: bit pattern of the lanes without conversion
- **Low-level:** Low-level: _mm_castps_si128 / _mm256_castps_si256; bit_cast in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::from_bits`

```cpp
static f32x4 from_bits(__m128i b) noexcept {
```

- **What:** What: lanes from a bit pattern without conversion
- **Low-level:** Low-level: _mm_castsi128_ps / _mm256_castsi256_ps; bit_cast in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::min`

```cpp
f32x4 min(f32x4 o) const noexcept { return f32x4{_mm_min_ps(v, o.v)}; }
```

- **What:** What: lane-wise minimum
- **Low-level:** Low-level: _mm_min_ps / _mm256_min_ps; ternary loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::max`

```cpp
f32x4 max(f32x4 o) const noexcept { return f32x4{_mm_max_ps(v, o.v)}; }
```

- **What:** What: lane-wise maximum
- **Low-level:** Low-level: _mm_max_ps / _mm256_max_ps; ternary loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::store_masked`

```cpp
void store_masked(float *p, f32x4 mask) const noexcept {
```

- **What:** What: writes lanes where the mask is all-bits-set, keeps *p elsewhere
- **Low-level:** Low-level: blend via (mask & v) | (~mask & *p); loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::sum`

```cpp
float sum() const noexcept {
```

- **What:** What: horizontal sum of the lanes
- **Low-level:** Low-level: two shuffles + adds (f32x4 is SSE2-only, no scalar fallback)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::hmin`

```cpp
float hmin() const noexcept {
```

- **What:** What: horizontal minimum of the lanes
- **Low-level:** Low-level: two shuffles + _mm_min_ps (f32x4 is SSE2-only, no fallback)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x4::hmax`

```cpp
float hmax() const noexcept {
```

- **What:** What: horizontal maximum of the lanes
- **Low-level:** Low-level: two shuffles + _mm_max_ps (f32x4 is SSE2-only, no fallback)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::store`

```cpp
void store(float *p) const noexcept { _mm256_storeu_ps(p, v); }
```

- **What:** What: writes lanes to unaligned memory
- **Low-level:** Low-level: _mm_storeu_ps / _mm256_storeu_ps; element loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::splat`

```cpp
static f32x8 splat(float s) noexcept { return f32x8{_mm256_set1_ps(s)}; }
```

- **What:** What: broadcasts one scalar into all lanes
- **Low-level:** Low-level: _mm_set1_ps / _mm256_set1_ps; fill loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::zero`

```cpp
static f32x8 zero() noexcept { return f32x8{_mm256_setzero_ps()}; }
```

- **What:** What: all lanes zero
- **Low-level:** Low-level: _mm_setzero_ps / _mm256_setzero_ps; value-init in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::pack`

```cpp
static f32x8 pack(float a, float b, float c, float d, float e, float f, float g, float h) noexcept {
```

- **What:** What: packs scalars into lanes in argument order
- **Low-level:** Low-level: _mm_set_ps / _mm256_set_ps; element stores in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::fma`

```cpp
f32x8 fma(f32x8 b, f32x8 c) const noexcept {
```

- **What:** What: lane-wise a*b+c; mul+add only, FMA rounding would break the bit-exact match
- **Low-level:** Low-level: _mm_add_ps(_mm_mul_ps) / _mm256_fmadd_ps where available; scalar mul+add in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::sqrt`

```cpp
f32x8 sqrt() const noexcept { return f32x8{_mm256_sqrt_ps(v)}; }
```

- **What:** What: lane-wise square root
- **Low-level:** Low-level: _mm_sqrt_ps / _mm256_sqrt_ps; ::fn::Sqrt per lane in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::cmple`

```cpp
f32x8 cmple(f32x8 o) const noexcept {
```

- **What:** What: lane-wise <= mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmple_ps / _mm256_cmp_ps _CMP_LE_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::cmplt`

```cpp
f32x8 cmplt(f32x8 o) const noexcept {
```

- **What:** What: lane-wise < mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmplt_ps / _mm256_cmp_ps _CMP_LT_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::cmpeq`

```cpp
f32x8 cmpeq(f32x8 o) const noexcept {
```

- **What:** What: lane-wise == mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmpeq_ps / _mm256_cmp_ps _CMP_EQ_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::andnot`

```cpp
f32x8 andnot(f32x8 o) const noexcept {
```

- **What:** What: lane-wise (~a)&b bits
- **Low-level:** Low-level: _mm_andnot_ps / _mm256_andnot_ps; bit ops in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::movemask`

```cpp
int movemask() const noexcept { return _mm256_movemask_ps(v); }
```

- **What:** What: sign bits of lanes as an integer mask
- **Low-level:** Low-level: _mm_movemask_ps / _mm256_movemask_ps; bit-test loop in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::any`

```cpp
bool any() const noexcept { return movemask() != 0; }
```

- **What:** What: true if any lane mask bit is set
- **Low-level:** Low-level: movemask() != 0
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::all`

```cpp
bool all() const noexcept { return movemask() == 0xFF; }
```

- **What:** What: true if all lane mask bits are set
- **Low-level:** Low-level: movemask() == full mask (0xF / 0xFF)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::bits`

```cpp
__m256i bits() const noexcept { return _mm256_castps_si256(v); }
```

- **What:** What: bit pattern of the lanes without conversion
- **Low-level:** Low-level: _mm_castps_si128 / _mm256_castps_si256; bit_cast in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::from_bits`

```cpp
static f32x8 from_bits(__m256i b) noexcept {
```

- **What:** What: lanes from a bit pattern without conversion
- **Low-level:** Low-level: _mm_castsi128_ps / _mm256_castsi256_ps; bit_cast in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::min`

```cpp
f32x8 min(f32x8 o) const noexcept { return f32x8{_mm256_min_ps(v, o.v)}; }
```

- **What:** What: lane-wise minimum
- **Low-level:** Low-level: _mm_min_ps / _mm256_min_ps; ternary loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::max`

```cpp
f32x8 max(f32x8 o) const noexcept { return f32x8{_mm256_max_ps(v, o.v)}; }
```

- **What:** What: lane-wise maximum
- **Low-level:** Low-level: _mm_max_ps / _mm256_max_ps; ternary loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::store_masked`

```cpp
void store_masked(float *p, f32x8 mask) const noexcept {
```

- **What:** What: writes lanes where the mask is all-bits-set, keeps *p elsewhere
- **Low-level:** Low-level: blend via (mask & v) | (~mask & *p); loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::sum`

```cpp
float sum() const noexcept {
```

- **What:** What: horizontal sum of the lanes
- **Low-level:** Low-level: 128-bit halves added, then two shuffles; loop in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::hmin`

```cpp
float hmin() const noexcept {
```

- **What:** What: horizontal minimum of the lanes
- **Low-level:** Low-level: halves reduced, then two shuffles; loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::hmax`

```cpp
float hmax() const noexcept {
```

- **What:** What: horizontal maximum of the lanes
- **Low-level:** Low-level: halves reduced, then two shuffles; loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::load`

```cpp
static f32x8 load(const float *p) noexcept {
```

- **What:** What: loads floats from unaligned memory into lanes
- **Low-level:** Low-level: _mm_loadu_ps / _mm256_loadu_ps; element loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::store`

```cpp
void store(float *p) const noexcept {
```

- **What:** What: writes lanes to unaligned memory
- **Low-level:** Low-level: _mm_storeu_ps / _mm256_storeu_ps; element loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::splat`

```cpp
static f32x8 splat(float s) noexcept {
```

- **What:** What: broadcasts one scalar into all lanes
- **Low-level:** Low-level: _mm_set1_ps / _mm256_set1_ps; fill loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::zero`

```cpp
static f32x8 zero() noexcept { return f32x8{}; }
```

- **What:** What: all lanes zero
- **Low-level:** Low-level: _mm_setzero_ps / _mm256_setzero_ps; value-init in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::pack`

```cpp
static f32x8 pack(float a, float b, float c, float d, float e, float f, float g, float h) noexcept {
```

- **What:** What: packs scalars into lanes in argument order
- **Low-level:** Low-level: _mm_set_ps / _mm256_set_ps; element stores in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::fma`

```cpp
f32x8 fma(const f32x8 &b, const f32x8 &c) const noexcept {
```

- **What:** What: lane-wise a*b+c; mul+add only, FMA rounding would break the bit-exact match
- **Low-level:** Low-level: _mm_add_ps(_mm_mul_ps) / _mm256_fmadd_ps where available; scalar mul+add in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::sqrt`

```cpp
f32x8 sqrt() const noexcept {
```

- **What:** What: lane-wise square root
- **Low-level:** Low-level: _mm_sqrt_ps / _mm256_sqrt_ps; ::fn::Sqrt per lane in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::MaskBit`

```cpp
static float MaskBit(bool b) noexcept {
```

- **What:** What: all-bits-set float for true, +0.0 for false (compare result lane)
- **Low-level:** Low-level: bit_cast of 0xFFFFFFFFu / 0u
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::cmple`

```cpp
f32x8 cmple(const f32x8 &o) const noexcept {
```

- **What:** What: lane-wise <= mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmple_ps / _mm256_cmp_ps _CMP_LE_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::cmplt`

```cpp
f32x8 cmplt(const f32x8 &o) const noexcept {
```

- **What:** What: lane-wise < mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmplt_ps / _mm256_cmp_ps _CMP_LT_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::cmpeq`

```cpp
f32x8 cmpeq(const f32x8 &o) const noexcept {
```

- **What:** What: lane-wise == mask (all-bits-set where true)
- **Low-level:** Low-level: _mm_cmpeq_ps / _mm256_cmp_ps _CMP_EQ_OQ; MaskBit compare in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::andnot`

```cpp
f32x8 andnot(const f32x8 &o) const noexcept {
```

- **What:** What: lane-wise (~a)&b bits
- **Low-level:** Low-level: _mm_andnot_ps / _mm256_andnot_ps; bit ops in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::movemask`

```cpp
int movemask() const noexcept {
```

- **What:** What: sign bits of lanes as an integer mask
- **Low-level:** Low-level: _mm_movemask_ps / _mm256_movemask_ps; bit-test loop in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::any`

```cpp
bool any() const noexcept { return movemask() != 0; }
```

- **What:** What: true if any lane mask bit is set
- **Low-level:** Low-level: movemask() != 0
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::all`

```cpp
bool all() const noexcept { return movemask() == 0xFF; }
```

- **What:** What: true if all lane mask bits are set
- **Low-level:** Low-level: movemask() == full mask (0xF / 0xFF)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::bits`

```cpp
bits_t bits() const noexcept { return std::bit_cast<bits_t>(*this); }
```

- **What:** What: bit pattern of the lanes without conversion
- **Low-level:** Low-level: _mm_castps_si128 / _mm256_castps_si256; bit_cast in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::from_bits`

```cpp
static f32x8 from_bits(bits_t b) noexcept {
```

- **What:** What: lanes from a bit pattern without conversion
- **Low-level:** Low-level: _mm_castsi128_ps / _mm256_castsi256_ps; bit_cast in fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::min`

```cpp
f32x8 min(const f32x8 &o) const noexcept {
```

- **What:** What: lane-wise minimum
- **Low-level:** Low-level: _mm_min_ps / _mm256_min_ps; ternary loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::max`

```cpp
f32x8 max(const f32x8 &o) const noexcept {
```

- **What:** What: lane-wise maximum
- **Low-level:** Low-level: _mm_max_ps / _mm256_max_ps; ternary loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::store_masked`

```cpp
void store_masked(float *p, const f32x8 &mask) const noexcept {
```

- **What:** What: writes lanes where the mask is all-bits-set, keeps *p elsewhere
- **Low-level:** Low-level: blend via (mask & v) | (~mask & *p); loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::sum`

```cpp
float sum() const noexcept {
```

- **What:** What: horizontal sum of the lanes
- **Low-level:** Low-level: two shuffles + adds; element loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::hmin`

```cpp
float hmin() const noexcept {
```

- **What:** What: horizontal minimum of the lanes
- **Low-level:** Low-level: two shuffles + _mm_min_ps; element loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::f32x8::hmax`

```cpp
float hmax() const noexcept {
```

- **What:** What: horizontal maximum of the lanes
- **Low-level:** Low-level: two shuffles + _mm_max_ps; element loop in scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::i32x8::store`

```cpp
void store(int32_t *p) const noexcept {
```

- **What:** What: writes 8 ints to unaligned memory
- **Low-level:** Low-level: 2 x _mm_storeu_si128 (SSE2 baseline, no scalar fallback)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::i32x8::splat`

```cpp
static i32x8 splat(int32_t s) noexcept {
```

- **What:** What: broadcasts one int into all lanes
- **Low-level:** Low-level: 2 x _mm_set1_epi32 (SSE2 baseline, no scalar fallback)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::i32x8::zero`

```cpp
static i32x8 zero() noexcept {
```

- **What:** What: all lanes zero
- **Low-level:** Low-level: 2 x _mm_setzero_si128 (SSE2 baseline, no scalar fallback)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::i32x8::pack`

```cpp
static i32x8 pack(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h) noexcept {
```

- **What:** What: packs ints into lanes in argument order
- **Low-level:** Low-level: 2 x _mm_set_epi32 (SSE2 baseline, no scalar fallback)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::i32x8::andnot`

```cpp
i32x8 andnot(i32x8 o) const noexcept {
```

- **What:** What: lane-wise (~a)&b bits
- **Low-level:** Low-level: 2 x _mm_andnot_si128 (SSE2 baseline, no scalar fallback)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::i32x8::cmpeq`

```cpp
i32x8 cmpeq(i32x8 o) const noexcept {
```

- **What:** What: lane-wise == mask (all-bits-set where true)
- **Low-level:** Low-level: 2 x _mm_cmpeq_epi32 (SSE2 baseline, no scalar fallback)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::i32x8::min`

```cpp
i32x8 min(i32x8 o) const noexcept {
```

- **What:** What: lane-wise minimum (SSE2 has no _mm_min_epi32: compare + blend)
- **Low-level:** Low-level: cmpgt + and/andnot/or (SSE2 baseline, no scalar fallback)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::i32x8::max`

```cpp
i32x8 max(i32x8 o) const noexcept {
```

- **What:** What: lane-wise maximum (SSE2 has no _mm_max_epi32: compare + blend)
- **Low-level:** Low-level: cmpgt + and/andnot/or (SSE2 baseline, no scalar fallback)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::i32x8::movemask`

```cpp
int movemask() const noexcept {
```

- **What:** What: truth bits of the lanes as an integer mask (sign bits via cast)
- **Low-level:** Low-level: 2 x movemask over castps (SSE2 baseline, no scalar fallback)
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::i32x8::any`

```cpp
bool any() const noexcept { return movemask() != 0; }
```

- **What:** What: true if any lane mask bit is set
- **Low-level:** Low-level: movemask() != 0
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::i32x8::all`

```cpp
bool all() const noexcept { return movemask() == 0xFF; }
```

- **What:** What: true if all lane mask bits are set
- **Low-level:** Low-level: movemask() == 0xFF
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::i32x8::store_masked`

```cpp
void store_masked(int32_t *p, i32x8 mask) const noexcept {
```

- **What:** What: writes lanes where the mask is all-bits-set, keeps *p elsewhere
- **Low-level:** Low-level: blend via (mask & v) | (~mask & *p); no scalar fallback
- **Cost:** Cost: no allocation, no locks; register/stack only.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** build 11300839

## `fn::i32x8::sum`

```cpp
int32_t sum() const noexcept {
```

- **What:** What: horizontal sum of the lanes (wraps like scalar int arithmetic)
- **Low-level:** Low-level: spill to 8 stack ints + scalar loop (reductions stay scalar)
- **Cost:** Cost: no allocation, no locks; 8 stack ints.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; 8 stack ints.
- **Source:** —
- **Since:** build 11300839

## `fn::i32x8::hmin`

```cpp
int32_t hmin() const noexcept {
```

- **What:** What: horizontal minimum of the lanes
- **Low-level:** Low-level: spill to 8 stack ints + scalar loop (reductions stay scalar)
- **Cost:** Cost: no allocation, no locks; 8 stack ints.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; 8 stack ints.
- **Source:** —
- **Since:** build 11300839

## `fn::i32x8::hmax`

```cpp
int32_t hmax() const noexcept {
```

- **What:** What: horizontal maximum of the lanes
- **Low-level:** Low-level: spill to 8 stack ints + scalar loop (reductions stay scalar)
- **Cost:** Cost: no allocation, no locks; 8 stack ints.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** no allocation, no locks; 8 stack ints.
- **Source:** —
- **Since:** build 11300839

## `fn::Mask8::Not`

```cpp
constexpr Mask8 Not() const noexcept {
```

- **What:** What: побитовое отрицание в пределах 8 лейнов
- **Low-level:** Low-level: ~bits & 0xFF, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Mask8::Any`

```cpp
constexpr bool Any() const noexcept { return bits != 0u; }
```

- **What:** What: истинен ли хотя бы один лейн
- **Low-level:** Low-level: bits != 0, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Mask8::All`

```cpp
constexpr bool All() const noexcept { return bits == 0xFFu; }
```

- **What:** What: истинны ли все 8 лейнов
- **Low-level:** Low-level: bits == 0xFF, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Mask8::Count`

```cpp
constexpr uint32_t Count() const noexcept {
```

- **What:** What: число истинных лейнов (0..8)
- **Low-level:** Low-level: табличка из 16 полубайтов, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Mask8::FromF32x4`

```cpp
static Mask8 FromF32x4(f32x4 m) noexcept {
```

- **What:** What: маска из векторного сравнения float-лейнов ширины 4
- **Low-level:** Low-level: movemask() f32x4, ни во что не lowers.
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Mask8::FromF32x8`

```cpp
static Mask8 FromF32x8(f32x8 m) noexcept {
```

- **What:** What: маска из векторного сравнения float-лейнов ширины 8
- **Low-level:** Low-level: movemask() f32x8 (AVX2 или скалярный фолбэк той же сборки).
- **Cost:** Cost: без аллокаций; регистры.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** без аллокаций; регистры.
- **Source:** —
- **Since:** build 11300839

## `fn::Mask8::SelectF32`

```cpp
f32x8 SelectF32(f32x8 t, f32x8 f) const noexcept {
```

- **What:** What: выбор лейнов по маске (истина — из t, ложь — из f)
- **Low-level:** Low-level: разворот 8 битов в лейны + blend (mask & t) | (~mask & f).
- **Cost:** Cost: без аллокаций; регистры + 8 стековых float.
- **Thread:** Thread: any; pure lane math, no tick-phase constraint. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; pure lane math, no tick-phase constraint.
- **Price:** без аллокаций; регистры + 8 стековых float.
- **Source:** —
- **Since:** build 11300839

## `fn::simd::PreferredWidth`

```cpp
constexpr int PreferredWidth() noexcept {
```

- **What:** What: ширина пакетного пути float-лейнов на этой сборке (4 или 8)
- **Low-level:** Low-level: константа препроцессора __AVX2__, ни во что не lowers.
- **Cost:** Cost: только время компиляции; в .obj попадает число.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** только время компиляции; в .obj попадает число.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).