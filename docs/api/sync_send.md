# API: `sdk/include/fn/sync_send.hpp`

## `fn::sync_detail::Guard::Enter`

```cpp
public: void Enter() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::sync_detail::Guard::Exit`

```cpp
void Exit() const noexcept { flag_.clear(std::memory_order_release); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::sync_detail::WaitQueue::Link`

```cpp
void Link(WaiterLink* w) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::sync_detail::WaitQueue::Unlink`

```cpp
void Unlink(WaiterLink* w) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::sync_detail::WaitQueue::PopOne`

```cpp
WaiterLink* PopOne() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::sync_detail::WaitQueue::StealAll`

```cpp
WaiterLink* StealAll() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Channel::RecvOp::Dispatch`

```cpp
static void Dispatch(void* ctx) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Channel::RecvOp::EnqueueLink`

```cpp
static void EnqueueLink(sync_detail::WaiterLink* w) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Channel::RecvOp::Start`

```cpp
void Start() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Channel::RecvSenderT::Connect`

```cpp
template <typename Rcvr> RecvOp<Sched, Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Channel::RecvSenderT::Connect`

```cpp
template <typename Rcvr> RecvOp<Sched, Rcvr> Connect(Rcvr rcvr) const& noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Channel::TrySend`

```cpp
bool TrySend(const T& v) noexcept requires std::is_nothrow_copy_constructible_v<T> {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Channel::TrySend`

```cpp
bool TrySend(T&& v) noexcept requires std::is_nothrow_move_constructible_v<T> {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Channel::Recv`

```cpp
auto Recv() noexcept { return RecvSender(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Channel::Close`

```cpp
void Close() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Channel::IsClosed`

```cpp
bool IsClosed() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Channel::PlaceInto`

```cpp
private: static void PlaceInto(exec::detail::ValueSlot<T>& dst, exec::detail::ValueSlot<T>& src) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Channel::TakeFrom`

```cpp
static T TakeFrom(exec::detail::ValueSlot<T>& src) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Channel::PushImpl`

```cpp
template <typename U> bool PushImpl(U&& u) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Event::WaitSenderT::Connect`

```cpp
template <typename Rcvr> WaitOp<Sched, Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Event::WaitSenderT::Connect`

```cpp
template <typename Rcvr> WaitOp<Sched, Rcvr> Connect(Rcvr rcvr) const& noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Event::Fire`

```cpp
void Fire() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Event::IsSet`

```cpp
bool IsSet() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Latch::WaitSenderT::Connect`

```cpp
template <typename Rcvr> WaitOp<Sched, Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Latch::WaitSenderT::Connect`

```cpp
template <typename Rcvr> WaitOp<Sched, Rcvr> Connect(Rcvr rcvr) const& noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Latch::CountDown`

```cpp
void CountDown() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Latch::Count`

```cpp
uint32_t Count() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
