# API: `sdk/include/dota/shapes.hpp`

## `dota::math::ClosestPointOnSegment`

```cpp
constexpr Vec2 ClosestPointOnSegment(Vec2 a, Vec2 b, Vec2 p) noexcept {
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

## `dota::math::DistSqrToSegment`

```cpp
constexpr float DistSqrToSegment(Vec2 a, Vec2 b, Vec2 p) noexcept {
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

## `dota::math::Contains`

```cpp
constexpr bool Contains(const Circle &c, Vec2 p) noexcept {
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

## `dota::math::Contains`

```cpp
constexpr bool Contains(const Rect &r, Vec2 p) noexcept {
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

## `dota::math::Contains`

```cpp
constexpr bool Contains(const Cone &c, Vec2 p) noexcept {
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

## `dota::math::Contains`

```cpp
constexpr bool Contains(const Line &l, Vec2 p) noexcept {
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

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Circle &a, const Circle &b) noexcept {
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

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Circle &c, const Line &l) noexcept {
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

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Line &a, const Line &b) noexcept {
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

## `dota::math::RayHitsCircle`

```cpp
constexpr bool RayHitsCircle(const Ray &r, const Circle &c, float &t_out) noexcept {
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

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Cone &c, const Circle &s) noexcept {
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

## `dota::math::CollectIf`

```cpp
template <typename T, typename PosOf, typename Pred> constexpr size_t CollectIf(std::span<const T> items, PosOf &&pos_of, Pred &&pred, std::span<uint32_t> out) noexcept( noexcept(pred(pos_of(items[0])))) {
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

## `dota::math::CollectInShape`

```cpp
template <typename T, typename PosOf> constexpr size_t CollectInShape(std::span<const T> items, PosOf &&pos_of, const Circle &c, std::span<uint32_t> out) noexcept(noexcept(pos_of(items[0]))) {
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

## `dota::math::CollectInShape`

```cpp
template <typename T, typename PosOf> constexpr size_t CollectInShape(std::span<const T> items, PosOf &&pos_of, const Cone &c, std::span<uint32_t> out) noexcept(noexcept(pos_of(items[0]))) {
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

## `dota::math::CollectInShape`

```cpp
template <typename T, typename PosOf> constexpr size_t CollectInShape(std::span<const T> items, PosOf &&pos_of, const Line &l, std::span<uint32_t> out) noexcept(noexcept(pos_of(items[0]))) {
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

## `dota::math::CollectInShape`

```cpp
template <typename T, typename PosOf> constexpr size_t CollectInShape(std::span<const T> items, PosOf &&pos_of, const Rect &r, std::span<uint32_t> out) noexcept(noexcept(pos_of(items[0]))) {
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

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).