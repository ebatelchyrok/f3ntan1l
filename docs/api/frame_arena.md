# API: `sdk/include/fn/frame_arena.hpp`

## `fn::FrameSpan::size`

```cpp
constexpr size_t size() const noexcept { return n_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FrameSpan::tick`

```cpp
constexpr uint32_t tick() const noexcept { return tick_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FrameSpan::empty`

```cpp
constexpr bool empty() const noexcept { return n_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FrameSpan::front`

```cpp
constexpr T &front() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FrameSpan::back`

```cpp
constexpr T &back() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FrameSpan::begin`

```cpp
constexpr T *begin() const noexcept { return ptr_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FrameSpan::end`

```cpp
constexpr T *end() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FrameArena::Alloc`

```cpp
public: template <typename T> static Option<FrameSpan<T>> Alloc(size_t count) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FrameArena::Tick`

```cpp
static uint32_t Tick() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FrameArena::UsedBytes`

```cpp
static size_t UsedBytes() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FrameSpanSmoke`

```cpp
} namespace fn::detail_smoke { constexpr bool FrameSpanSmoke() {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
