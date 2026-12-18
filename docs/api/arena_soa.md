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

## `dota::World::deprecated`

```cpp
[[deprecated( )]] inline SoAEntityView SoA() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::World::deprecated`

```cpp
[[deprecated( )]] inline fn::TempVec<CHero, 16> EnemyHeroes() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::World::filter`

```cpp
} namespace query { inline constexpr auto Alive = std::views::filter([](const auto& u) { return u.IsAlive(); });
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::World::filter`

```cpp
inline constexpr auto Visible = std::views::filter([](const auto& u) { return !u.IsDormant(); });
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::World::filter`

```cpp
inline constexpr auto RealHeroes = std::views::filter([](const auto& h) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::World::Within`

```cpp
inline auto Within(WorldPos center, float radius) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
