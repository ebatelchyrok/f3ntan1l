# API: `sdk/include/fn/parallel.hpp`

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
- **Since:** build 11300839

## `fn::par::reduce_unordered_f32`

```cpp
inline float reduce_unordered_f32(std::span<const float> items, float init = 0.0f, size_t min_batch = kDefaultMinBatch) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** float (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::par::Map`

```cpp
template <typename T, typename U, typename MapFn> requires std::invocable<MapFn&, const T&> inline void Map(std::span<const T> in, std::span<U> out, MapFn&& map_fn, size_t min_batch = kDefaultMinBatch) noexcept {
```

- **What:** What: parallel Map (out-of-place transform); thin host-executor call (F-08/F-15).
- **Low-level:** Low-level: ForIndex over Jobs_ParallelFor(Ex); Grain{n} passes as the split hint.
- **Cost:** Cost: one executor dispatch (amortized over batches).
- **Thread:** Thread: worker pool; map_fn must be read-only w.r.t. game state.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** one executor dispatch (amortized over batches).
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*