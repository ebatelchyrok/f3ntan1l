# API: `sdk/include/fn/span2d.hpp`

## `fn::Span2D::Width`

```cpp
constexpr size_t Width() const noexcept { return w_; }
```

- **What:** What: number of columns.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Span2D::Height`

```cpp
constexpr size_t Height() const noexcept { return h_; }
```

- **What:** What: number of rows.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Span2D::Contains`

```cpp
constexpr bool Contains(size_t x, size_t y) const noexcept { return x < w_ && y < h_; }
```

- **What:** What: membership test.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Span2D::At`

```cpp
constexpr T* At(size_t x, size_t y) const noexcept {
```

- **What:** What: bounds-checked element pointer or null.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Span2D::Row`

```cpp
constexpr T* Row(size_t y) const noexcept {
```

- **What:** What: pointer to the start of a row.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Span2D::Sub`

```cpp
constexpr Span2D Sub(size_t x, size_t y, size_t w, size_t h) const noexcept {
```

- **What:** What: clamped sub-rectangle view sharing storage.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).