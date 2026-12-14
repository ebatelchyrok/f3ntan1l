# API: `sdk/include/fn/rand.hpp`

## `fn::Pcg32::Seed`

```cpp
constexpr void Seed(uint64_t seed, uint64_t seq = 1ULL) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Pcg32::NextU32`

```cpp
constexpr uint32_t NextU32() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Pcg32::NextU64`

```cpp
constexpr uint64_t NextU64() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Pcg32::NextFloat01`

```cpp
constexpr float NextFloat01() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Pcg32::NextFloat`

```cpp
constexpr float NextFloat(float lo, float hi) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Pcg32::Range`

```cpp
constexpr uint32_t Range(uint32_t lo, uint32_t hi) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Pcg32::RangeN`

```cpp
constexpr size_t RangeN(size_t n) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Pcg32::Shuffle`

```cpp
template <typename T> constexpr void Shuffle(std::span<T> s) noexcept(std::is_nothrow_move_constructible_v<T> && std::is_nothrow_move_assignable_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Pcg32::Stream`

```cpp
constexpr uint64_t Stream() const noexcept { return inc_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Pcg32::State`

```cpp
constexpr uint64_t State() const noexcept { return state_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::PcgDeterminismSmoke`

```cpp
} namespace fn::detail_smoke { constexpr bool PcgDeterminismSmoke() {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::PcgRangeSmoke`

```cpp
constexpr bool PcgRangeSmoke() {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
