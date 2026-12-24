# API: `sdk/include/fn/span.hpp`

## `fn::ArrayView::size`

```cpp
constexpr size_t size() const noexcept { return n_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ArrayView::Len`

```cpp
constexpr size_t Len() const noexcept { return n_; }
```

- **What:** What: live element count, fn spelling.
- **Low-level:** Low-level: header load, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread.

## `fn::ArrayView::empty`

```cpp
constexpr bool empty() const noexcept { return n_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ArrayView::At`

```cpp
Option<const T*> At(size_t i) const noexcept {
```

- **What:** What: checked element access, empty Option when out of range.
- **Low-level:** Low-level: bounds compare, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread.

## `fn::ArrayView::front`

```cpp
constexpr const T &front() const noexcept { return ptr_[0]; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ArrayView::back`

```cpp
constexpr const T &back() const noexcept { return ptr_[n_ - 1]; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ArrayView::begin`

```cpp
constexpr const T *begin() const noexcept { return ptr_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ArrayView::end`

```cpp
constexpr const T *end() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ArrayView::span`

```cpp
constexpr std::span<const T> span() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ArrayView::first`

```cpp
constexpr ArrayView first(size_t m) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Span::size`

```cpp
constexpr size_t size() const noexcept { return n_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Span::Len`

```cpp
constexpr size_t Len() const noexcept { return n_; }
```

- **What:** What: live element count, fn spelling.
- **Low-level:** Low-level: header load, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread.

## `fn::Span::empty`

```cpp
constexpr bool empty() const noexcept { return n_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Span::At`

```cpp
Option<T*> At(size_t i) const noexcept {
```

- **What:** What: checked element access, empty Option when out of range.
- **Low-level:** Low-level: bounds compare, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread.

## `fn::Span::front`

```cpp
constexpr T &front() const noexcept { return ptr_[0]; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Span::back`

```cpp
constexpr T &back() const noexcept { return ptr_[n_ - 1]; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Span::begin`

```cpp
constexpr T *begin() const noexcept { return ptr_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Span::end`

```cpp
constexpr T *end() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Span::span`

```cpp
constexpr std::span<T> span() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Span::first`

```cpp
constexpr Span first(size_t m) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Span::subspan`

```cpp
constexpr Span subspan(size_t off, size_t m) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Array::data`

```cpp
constexpr T *data() noexcept { return items_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Array::data`

```cpp
constexpr const T *data() const noexcept { return items_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Array::size`

```cpp
static constexpr size_t size() noexcept { return N; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Array::Len`

```cpp
static constexpr size_t Len() noexcept { return N; }
```

- **What:** What: slot count, fn spelling of size().
- **Low-level:** Low-level: constant, no host verbs.
- **Cost:** Cost: free.
- **Thread:** Thread: any thread.

## `fn::Array::empty`

```cpp
static constexpr bool empty() noexcept { return false; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Array::At`

```cpp
Option<T*> At(size_t i) noexcept {
```

- **What:** What: checked element access, empty Option when out of range.
- **Low-level:** Low-level: bounds compare, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread.

## `fn::Array::At`

```cpp
Option<const T*> At(size_t i) const noexcept {
```

- **What:** What: checked const element access, empty Option when out of range.
- **Low-level:** Low-level: bounds compare, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread.

## `fn::Array::front`

```cpp
constexpr T &front() noexcept { return items_[0]; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Array::front`

```cpp
constexpr const T &front() const noexcept { return items_[0]; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Array::back`

```cpp
constexpr T &back() noexcept { return items_[N - 1]; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Array::back`

```cpp
constexpr const T &back() const noexcept { return items_[N - 1]; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Array::begin`

```cpp
constexpr T *begin() noexcept { return items_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Array::end`

```cpp
constexpr T *end() noexcept { return items_ + N; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Array::begin`

```cpp
constexpr const T *begin() const noexcept { return items_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Array::end`

```cpp
constexpr const T *end() const noexcept { return items_ + N; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Array::AsSpan`

```cpp
constexpr std::span<const T> AsSpan() const noexcept { return {items_, N}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Array::AsMutSpan`

```cpp
constexpr std::span<T> AsMutSpan() noexcept { return {items_, N}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Array::Fill`

```cpp
constexpr void Fill(const T &v) noexcept( std::is_nothrow_copy_assignable_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ArraySmoke`

```cpp
} namespace fn::detail_smoke { constexpr bool ArraySmoke() {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
