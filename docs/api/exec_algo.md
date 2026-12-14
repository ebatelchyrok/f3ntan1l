# API: `sdk/include/fn/exec_algo.hpp`

## `fn::exec::KeyedEventBuffer::Lock`

```cpp
void Lock() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::KeyedEventBuffer::Unlock`

```cpp
void Unlock() const noexcept { lock_.clear(std::memory_order_release); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::KeyedEventBuffer::ClearLocked`

```cpp
void ClearLocked() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::KeyedEventBuffer::Init`

```cpp
bool Init(size_t cap, detail::Overflow pol = detail::Overflow::DropOldest) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::KeyedEventBuffer::Push`

```cpp
bool Push(T v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::KeyedEventBuffer::Pop`

```cpp
bool Pop(T& out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::KeyedEventBuffer::Clear`

```cpp
void Clear() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::KeyedEventBuffer::Size`

```cpp
size_t Size() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::KeyedEventBuffer::Capacity`

```cpp
size_t Capacity() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::KeyedEventBuffer::Dropped`

```cpp
size_t Dropped() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::KeyedEventBuffer::LastError`

```cpp
ExecError LastError() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::KeyedEventBuffer::Empty`

```cpp
bool Empty() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::KeyedEventBuffer::Full`

```cpp
bool Full() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::MakeEventBuffer`

```cpp
template <typename T> inline EventBuffer<T> MakeEventBuffer(size_t cap, detail::Overflow pol = detail::Overflow::DropOldest) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::MakeKeyedEventBuffer`

```cpp
template <typename T, typename Key, typename KeyFn> inline KeyedEventBuffer<T, Key, KeyFn> MakeKeyedEventBuffer(size_t cap, KeyFn keyfn, detail::Overflow pol = detail::Overflow::DropOldest) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
