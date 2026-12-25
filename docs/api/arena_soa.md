# API: `sdk/include/dota/arena_soa.hpp`

## `dota::FrameArena::deprecated`

```cpp
public: template <typename T> [[deprecated( )]] static std::span<T> AllocSpan(size_t count) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::FrameArena::deprecated`

```cpp
[[deprecated( )]] static void Reset() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::FrameArena::deprecated`

```cpp
[[deprecated( )]] static size_t UsedBytes() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ScratchScope::Alloc`

```cpp
template <typename T> T* Alloc(size_t count = 1) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ScratchScope::AllocSpan`

```cpp
template <typename T> std::span<T> AllocSpan(size_t count) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ScratchScope::Mark`

```cpp
size_t Mark() const noexcept { return mark_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ScratchScope::IsActive`

```cpp
bool IsActive() const noexcept { return active_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::query::filter`

```cpp
inline constexpr auto Alive = std::views::filter([](const auto& u) { return u.IsAlive(); });
```

- **What:** What: range adaptor keeping only alive units (u.IsAlive()).
- **Low-level:** Low-level: std::views::filter over unit ranges; no verbs.
- **Cost:** Cost: O(1) to compose, O(1) per element; no allocation.
- **Thread:** Thread: any (evaluated where the range is iterated).

## `dota::query::filter`

```cpp
inline constexpr auto Visible = std::views::filter([](const auto& u) { return !u.IsDormant(); });
```

- **What:** What: range adaptor keeping only non-dormant units (!u.IsDormant()).
- **Low-level:** Low-level: std::views::filter over unit ranges; no verbs.
- **Cost:** Cost: O(1) to compose, O(1) per element; no allocation.
- **Thread:** Thread: any (evaluated where the range is iterated).

## `dota::query::filter`

```cpp
inline constexpr auto RealHeroes = std::views::filter([](const auto& h) {
```

- **What:** What: range adaptor keeping only real heroes (not an illusion, not a clone).
- **Low-level:** Low-level: std::views::filter over hero ranges; no verbs.
- **Cost:** Cost: O(1) to compose, O(1) per element; no allocation.
- **Thread:** Thread: any (evaluated where the range is iterated).

## `dota::query::Within`

```cpp
inline auto Within(WorldPos center, float radius) {
```

- **What:** What: range adaptor factory keeping units within a 2D radius of center.
- **Low-level:** Low-level: std::views::filter over unit ranges; position via u.Pos().ValueOr.
- **Cost:** Cost: O(1) to compose, O(1) per element (one 2D distance compare); no allocation.
- **Thread:** Thread: any (evaluated where the range is iterated).
