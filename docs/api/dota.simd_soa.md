# API: `sdk/include/dota/simd_soa.hpp`

## `dota::simd::FilterRowsScalar`

```cpp
inline size_t FilterRowsScalar( const SoAEntityView& view, const FilterSpec& spec, uint32_t* out_rows, size_t cap) noexcept {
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

## `dota::simd::FilterRows`

```cpp
inline size_t FilterRows( const SoAEntityView& view, const FilterSpec& spec, uint32_t* out_rows, size_t cap) noexcept {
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

## `dota::simd::SnapshotFilterRows`

```cpp
inline size_t SnapshotFilterRows( const SoAEntityView& view, const FilterSpec& spec, uint32_t* out_rows, size_t cap, const SpatialGrid* grid = nullptr) noexcept {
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

## `dota::simd::CountInRadius2D`

```cpp
inline size_t CountInRadius2D( const SoAEntityView& view, WorldPos center, Distance radius, uint32_t required_flags = 0u, uint32_t forbidden_flags = 0u) noexcept {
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

## `dota::simd::CollectInRadius2D`

```cpp
inline size_t CollectInRadius2D( const SoAEntityView& view, WorldPos center, Distance radius, Handle* out_handles, size_t max_out, uint32_t required_flags = 0u, uint32_t forbidden_flags = 0u) noexcept {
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