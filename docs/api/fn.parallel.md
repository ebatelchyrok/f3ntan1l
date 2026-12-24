# API: `sdk/include/fn/parallel.hpp`

## `fn::par::ForIndex`

```cpp
template <typename BodyFn> requires std::invocable<BodyFn&, size_t> inline void ForIndex(size_t count, size_t min_batch, BodyFn&& body) noexcept {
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

## `fn::par::ForEach`

```cpp
template <typename T, size_t Extent, typename BodyFn> requires std::invocable<BodyFn&, T&> inline void ForEach(std::span<T, Extent> items, BodyFn&& body, size_t min_batch = kDefaultMinBatch) noexcept {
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

## `fn::par::BestBy`

```cpp
template <typename T, typename ScoreFn> requires std::invocable<ScoreFn&, const T&> inline Option<T> BestBy( std::span<const T> items, ScoreFn&& score_fn, size_t min_batch = kDefaultMinBatch) noexcept {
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

## `fn::par::par_for`

```cpp
template <typename BodyFn> requires std::invocable<BodyFn&, size_t> inline void par_for(size_t count, BodyFn&& body) noexcept {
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

## `fn::par::par_for`

```cpp
template <typename BodyFn> requires std::invocable<BodyFn&, size_t> inline void par_for(size_t count, size_t min_batch, BodyFn&& body) noexcept {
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

## `fn::par::par_for`

```cpp
template <typename T, size_t Extent, typename BodyFn> requires std::invocable<BodyFn&, T&> inline void par_for(std::span<T, Extent> items, BodyFn&& body, size_t min_batch = kDefaultMinBatch) noexcept {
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

## `fn::par::par_map`

```cpp
template <typename T, typename U, typename MapFn> requires std::invocable<MapFn&, const T&> inline void par_map(std::span<const T> in, std::span<U> out, MapFn&& map_fn, size_t min_batch = kDefaultMinBatch) noexcept {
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

## `fn::par::par_find`

```cpp
template <typename T, typename PredFn> requires std::invocable<PredFn&, const T&> inline Option<size_t> par_find(std::span<const T> items, PredFn&& pred_fn, size_t min_batch = kDefaultMinBatch) noexcept {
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

## `fn::par::par_any`

```cpp
template <typename T, typename PredFn> requires std::invocable<PredFn&, const T&> inline bool par_any(std::span<const T> items, PredFn&& pred_fn, size_t min_batch = kDefaultMinBatch) noexcept {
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

## `fn::par::par_partition`

```cpp
template <typename T, typename PredFn> requires std::invocable<PredFn&, const T&> inline size_t par_partition(std::span<const T> in, std::span<T> out, PredFn&& pred_fn, size_t min_batch = kDefaultMinBatch) noexcept {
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

## `fn::par::par_count_if`

```cpp
template <typename T, typename PredFn> requires std::invocable<PredFn&, const T&> inline size_t par_count_if(std::span<const T> items, PredFn&& pred_fn, size_t min_batch = kDefaultMinBatch) noexcept {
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

## `fn::par::reduce_unordered_f32`

```cpp
inline float reduce_unordered_f32(std::span<const float> items, float init = 0.0f, size_t min_batch = kDefaultMinBatch) noexcept {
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

## `fn::par::Map`

```cpp
template <typename T, typename U, typename MapFn> requires std::invocable<MapFn&, const T&> inline void Map(std::span<const T> in, std::span<U> out, MapFn&& map_fn, size_t min_batch = kDefaultMinBatch) noexcept {
```

- **What:** What: parallel Map (out-of-place transform); thin host-executor call (F-08/F-15).
- **Low-level:** Low-level: ForIndex over Jobs_ParallelFor(Ex); Grain{n} passes as the split hint.
- **Cost:** one executor dispatch (amortized over batches).
- **Thread:** worker pool; map_fn must be read-only w.r.t. game state.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one executor dispatch (amortized over batches).
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).