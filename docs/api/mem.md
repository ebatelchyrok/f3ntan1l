# API: `sdk/include/fn/mem.hpp`

## `fn::QuotaPolicy::Alloc`

```cpp
static void* Alloc(size_t bytes, size_t align) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::QuotaPolicy::Free`

```cpp
static void Free(void* p, size_t bytes, size_t align) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchPolicy::Alloc`

```cpp
static void* Alloc(size_t bytes, size_t align) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchPolicy::Free`

```cpp
static void Free(void*, size_t, size_t) noexcept {} };
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Slab::At`

```cpp
T *At(size_t i) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Slab::Clear`

```cpp
void Clear() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Slab::Emplace`

```cpp
template <typename... Args> T *Emplace(Args &&...args) noexcept( std::is_nothrow_constructible_v<T, Args &&...>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Slab::Free`

```cpp
void Free(T *p) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Slab::Size`

```cpp
constexpr size_t Size() const noexcept { return live_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Slab::Capacity`

```cpp
static constexpr size_t Capacity() noexcept { return N; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Slab::Empty`

```cpp
constexpr bool Empty() const noexcept { return live_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Slab::Full`

```cpp
constexpr bool Full() const noexcept { return live_ >= N; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
