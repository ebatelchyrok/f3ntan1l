# API: `sdk/include/fn/sync.hpp`

## `fn::OnWorker`

```cpp
inline WorkerTag OnWorker() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Mutex::Lock`

```cpp
void Lock(WorkerTag) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Mutex::TryLock`

```cpp
bool TryLock() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Mutex::Unlock`

```cpp
void Unlock() noexcept { flag_.clear(std::memory_order_release); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Mutex::YieldCount`

```cpp
uint64_t YieldCount() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::AtomicCell::Load`

```cpp
T Load() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::AtomicCell::Store`

```cpp
void Store(T v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::AtomicCell::CompareExchange`

```cpp
bool CompareExchange(T& expected, T desired) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::AtomicCell::WideDst`

```cpp
private: volatile int64_t* WideDst() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::AtomicCell::WideDst128`

```cpp
__int128* WideDst128() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Once::CallOnce`

```cpp
template <typename Fn> bool CallOnce(Fn&& fn) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Once::TryCallOnce`

```cpp
template <typename Fn> bool TryCallOnce(Fn&& fn) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Once::IsDone`

```cpp
bool IsDone() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
