# API: `sdk/include/dota/arena_soa.hpp`

## `dota::ScratchScope::Alloc`

```cpp
template <typename T> T* Alloc(size_t count = 1) noexcept {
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

## `dota::ScratchScope::AllocSpan`

```cpp
template <typename T> std::span<T> AllocSpan(size_t count) noexcept {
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

## `dota::ScratchScope::Mark`

```cpp
size_t Mark() const noexcept { return mark_; }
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

## `dota::ScratchScope::IsActive`

```cpp
bool IsActive() const noexcept { return active_; }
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

## `dota::query::filter`

```cpp
inline constexpr auto Alive = std::views::filter([](const auto& u) { return u.IsAlive(); });
```

- **What:** What: range adaptor keeping only alive units (u.IsAlive()).
- **Low-level:** Low-level: std::views::filter over unit ranges; no verbs.
- **Cost:** O(1) to compose, O(1) per element; no allocation.
- **Thread:** any (evaluated where the range is iterated).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) to compose, O(1) per element; no allocation.
- **Source:** —
- **Since:** —

## `dota::query::filter`

```cpp
inline constexpr auto Visible = std::views::filter([](const auto& u) { return !u.IsDormant(); });
```

- **What:** What: range adaptor keeping only non-dormant units (!u.IsDormant()).
- **Low-level:** Low-level: std::views::filter over unit ranges; no verbs.
- **Cost:** O(1) to compose, O(1) per element; no allocation.
- **Thread:** any (evaluated where the range is iterated).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) to compose, O(1) per element; no allocation.
- **Source:** —
- **Since:** —

## `dota::query::filter`

```cpp
inline constexpr auto RealHeroes = std::views::filter([](const auto& h) {
```

- **What:** What: range adaptor keeping only real heroes (not an illusion, not a clone).
- **Low-level:** Low-level: std::views::filter over hero ranges; no verbs.
- **Cost:** O(1) to compose, O(1) per element; no allocation.
- **Thread:** any (evaluated where the range is iterated).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) to compose, O(1) per element; no allocation.
- **Source:** —
- **Since:** —

## `dota::query::Within`

```cpp
inline auto Within(WorldPos center, float radius) {
```

- **What:** What: range adaptor factory keeping units within a 2D radius of center.
- **Low-level:** Low-level: std::views::filter over unit ranges; position via u.Pos().ValueOr.
- **Cost:** O(1) to compose, O(1) per element (one 2D distance compare); no allocation.
- **Thread:** any (evaluated where the range is iterated).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) to compose, O(1) per element (one 2D distance compare); no allocation.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).