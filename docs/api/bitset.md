# API: `sdk/include/fn/bitset.hpp`

## `fn::FixedBitset::WordOf`

```cpp
static constexpr size_t WordOf(size_t i) noexcept { return i / 64; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedBitset::BitOf`

```cpp
static constexpr uint64_t BitOf(size_t i) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedBitset::Size`

```cpp
static constexpr size_t Size() noexcept { return N; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedBitset::Set`

```cpp
constexpr void Set(size_t i) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedBitset::Clear`

```cpp
constexpr void Clear(size_t i) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedBitset::Flip`

```cpp
constexpr void Flip(size_t i) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedBitset::Test`

```cpp
constexpr bool Test(size_t i) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedBitset::At`

```cpp
Option<bool> At(size_t i) const noexcept {
```

- **What:** What: checked bit test, empty Option when out of range.
- **Low-level:** Low-level: bounds compare plus one word test, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread.

## `fn::FixedBitset::Len`

```cpp
static constexpr size_t Len() noexcept { return N; }
```

- **What:** What: bit count, fn spelling of Size().
- **Low-level:** Low-level: constant, no host verbs.
- **Cost:** Cost: free.
- **Thread:** Thread: any thread.

## `fn::FixedBitset::Reset`

```cpp
constexpr void Reset() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedBitset::SetAll`

```cpp
constexpr void SetAll() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedBitset::Count`

```cpp
constexpr size_t Count() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedBitset::Any`

```cpp
constexpr bool Any() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedBitset::None`

```cpp
constexpr bool None() const noexcept { return !Any(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedBitset::All`

```cpp
constexpr bool All() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::BitsetSmoke`

```cpp
} namespace fn::detail_smoke { constexpr bool BitsetSmoke() {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
