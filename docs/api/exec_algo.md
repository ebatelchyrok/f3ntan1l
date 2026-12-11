# API: `sdk/include/fn/exec_algo.hpp`

## `fn::exec::BulkReceiver::GetEnv`

```cpp
const Env& GetEnv() const noexcept { return state->env; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::BulkReceiver::SetValue`

```cpp
template <typename V> void SetValue(V&& v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::BulkReceiver::SetError`

```cpp
void SetError(typename StateT::error_type e) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::BulkReceiver::SetStopped`

```cpp
void SetStopped() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::BulkReceiver::GetEnv`

```cpp
const Env& GetEnv() const noexcept { return state->env; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::BulkReceiver::SetValue`

```cpp
void SetValue() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::BulkReceiver::SetError`

```cpp
void SetError(typename StateT::error_type e) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::BulkReceiver::SetStopped`

```cpp
void SetStopped() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::BulkOp::SeedEnv`

```cpp
static Env SeedEnv(const Rcvr& r) noexcept { return GetEnvOf(r); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::BulkOp::Start`

```cpp
void Start() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::BulkSender::Connect`

```cpp
template <typename Rcvr> BulkOp<Child&&, Fn, Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::DeduceWhenAllValueType`

```cpp
template <typename R1, typename R2> consteval auto DeduceWhenAllValueType() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::WhenAllState::FinishOne`

```cpp
void FinishOne() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::WhenAllNoteStop`

```cpp
template <typename StateT> inline bool WhenAllNoteStop(StateT* state) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::WhenAllNoteExpiry`

```cpp
template <typename StateT> inline bool WhenAllNoteExpiry(StateT* state) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::WhenAllReceiver::GetEnv`

```cpp
const Env& GetEnv() const noexcept { return state->env; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::WhenAllReceiver::SetValue`

```cpp
template <typename U> void SetValue(U&& v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::WhenAllReceiver::SetError`

```cpp
void SetError(typename StateT::error_type e) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::WhenAllReceiver::SetStopped`

```cpp
void SetStopped() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::WhenAllReceiver::GetEnv`

```cpp
const Env& GetEnv() const noexcept { return state->env; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::WhenAllReceiver::SetValue`

```cpp
void SetValue() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::WhenAllReceiver::SetError`

```cpp
void SetError(typename StateT::error_type e) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::WhenAllReceiver::SetStopped`

```cpp
void SetStopped() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::WhenAllOp::SeedEnv`

```cpp
static Env SeedEnv(const Rcvr& r) noexcept { return GetEnvOf(r); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::WhenAllOp::Start`

```cpp
void Start() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::WhenAllSender::Connect`

```cpp
template <typename Rcvr> WhenAllOp<S1&&, S2&&, Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::Bulk`

```cpp
template <typename Fn> constexpr auto Bulk(size_t count, size_t min_batch, Fn&& fn) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::Bulk`

```cpp
template <typename Sender, typename Fn> requires detail::IsSender<std::remove_cvref_t<Sender>> constexpr auto Bulk(Sender&& s, size_t count, size_t min_batch, Fn&& fn) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::StartDetached`

```cpp
template <typename Sender> requires detail::IsSender<std::remove_cvref_t<Sender>> bool StartDetached(Sender&& s, uint64_t owner = 0) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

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
bool Init(size_t cap, Overflow pol = Overflow::DropOldest) noexcept {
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
template <typename T> inline EventBuffer<T> MakeEventBuffer(size_t cap, Overflow pol = Overflow::DropOldest) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::MakeKeyedEventBuffer`

```cpp
template <typename T, typename Key, typename KeyFn> inline KeyedEventBuffer<T, Key, KeyFn> MakeKeyedEventBuffer(size_t cap, KeyFn keyfn, Overflow pol = Overflow::DropOldest) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
