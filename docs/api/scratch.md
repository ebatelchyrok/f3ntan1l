# API: `sdk/include/fn/scratch.hpp`

## `fn::Describe`

```cpp
constexpr const char* Describe(ScratchError e) noexcept {
```

- **What:** What: human-readable text for the error value (static string, never null).
- **Low-level:** Low-level: pure switch, no host verbs.
- **Cost:** Cost: no allocations, no locks, constexpr.
- **Thread:** Thread: any thread, any tick phase.

## `fn::ErrorTraits::EmptyOption`

```cpp
static constexpr ScratchError EmptyOption() noexcept { return ScratchError::Unavailable; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ErrorTraits::OutOfMemory`

```cpp
static constexpr ScratchError OutOfMemory() noexcept { return ScratchError::OutOfMemory; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchAllocSpan`

```cpp
template <typename T> Result<std::span<T>, ScratchError> ScratchAllocSpan(size_t count) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchVec::DestroyAll`

```cpp
void DestroyAll() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchVec::Reset`

```cpp
void Reset() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchVec::Clear`

```cpp
void Clear() noexcept { DestroyAll(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchVec::Reserve`

```cpp
bool Reserve(size_t want) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchVec::Push`

```cpp
bool Push(const T &v) noexcept(std::is_nothrow_copy_constructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchVec::Push`

```cpp
bool Push(T &&v) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchVec::Emplace`

```cpp
template <typename... Args> T *Emplace(Args &&...args) noexcept( std::is_nothrow_constructible_v<T, Args &&...>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchVec::Pop`

```cpp
bool Pop() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchVec::Data`

```cpp
T *Data() noexcept { return data_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchVec::Data`

```cpp
const T *Data() const noexcept { return data_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchVec::AsSpan`

```cpp
std::span<T> AsSpan() noexcept { return {data_, size_}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchVec::AsSpan`

```cpp
std::span<const T> AsSpan() const noexcept { return {data_, size_}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchVec::Size`

```cpp
size_t Size() const noexcept { return size_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchVec::Capacity`

```cpp
size_t Capacity() const noexcept { return cap_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchVec::Empty`

```cpp
bool Empty() const noexcept { return size_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::ScratchVec::IsActive`

```cpp
bool IsActive() const noexcept { return active_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
