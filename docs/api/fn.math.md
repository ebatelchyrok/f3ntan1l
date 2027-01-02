# API: `sdk/include/fn/math.hpp`

## `fn::Sin`

```cpp
constexpr float Sin(float x) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Cos`

```cpp
constexpr float Cos(float x) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Sqrt`

```cpp
constexpr float Sqrt(float x) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Atan2`

```cpp
constexpr float Atan2(float y, float x) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::Hypot`

```cpp
constexpr float Hypot(float x, float y) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::WrapPi`

```cpp
constexpr float WrapPi(float x) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::AngleLerp`

```cpp
constexpr float AngleLerp(float a, float b, float t) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `fn::SmoothStep`

```cpp
constexpr float SmoothStep(float x) noexcept {
```

- **What:** smoothstep on [0, 1] (Hermite 3t^2 - 2t^3), clamped outside.
- **Low-level:** two multiplies and a subtract, no <cmath>.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::SmoothStep`

```cpp
constexpr float SmoothStep(float edge0, float edge1, float x) noexcept {
```

- **What:** maps x from [edge0, edge1] to smoothstep [0, 1].
- **Low-level:** clamped (x-edge0)/(edge1-edge0) + SmoothStep; equal edges give a step (0 below edge0, 1 at/above), NaN propagates.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::EaseIn`

```cpp
constexpr float EaseIn(float t) noexcept {
```

- **What:** ease-in curve t^2 on clamped t in [0, 1].
- **Low-level:** clamp + multiply, no <cmath>.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::EaseOut`

```cpp
constexpr float EaseOut(float t) noexcept {
```

- **What:** ease-out curve 1 - (1 - t)^2 on clamped t in [0, 1].
- **Low-level:** clamp + two arithmetic ops, no <cmath>.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::Exp`

```cpp
constexpr float Exp(float x) noexcept {
```

- **What:** e^x, overflow to +inf, underflow flushes to +0, NaN propagates.
- **Low-level:** range reduction x = k*ln2 + r + degree-6 Taylor, 2^k via bits.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `fn::Log`

```cpp
constexpr float Log(float x) noexcept {
```

- **What:** natural log; Log(0) is -inf, negatives and NaN give quiet NaN.
- **Low-level:** exponent/mantissa bit split + atanh series in double.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).