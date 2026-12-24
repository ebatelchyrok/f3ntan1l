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

## `fn::Exp`

```cpp
constexpr float Exp(float x) noexcept {
```

- **What:** What: e^x, overflow to +inf, underflow flushes to +0, NaN propagates.
- **Low-level:** Low-level: range reduction x = k*ln2 + r + degree-6 Taylor, 2^k via bits.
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

- **What:** What: natural log; Log(0) is -inf, negatives and NaN give quiet NaN.
- **Low-level:** Low-level: exponent/mantissa bit split + atanh series in double.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).