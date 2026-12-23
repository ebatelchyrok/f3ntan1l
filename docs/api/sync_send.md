# API: `sdk/include/fn/sync_send.hpp`

## `fn::sync_detail::Guard::Enter`

```cpp
public: void Enter() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::sync_detail::Guard::Exit`

```cpp
void Exit() const noexcept { flag_.clear(std::memory_order_release); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::sync_detail::WaitQueue::Link`

```cpp
void Link(WaiterLink* w) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::sync_detail::WaitQueue::Unlink`

```cpp
void Unlink(WaiterLink* w) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::sync_detail::WaitQueue::PopOne`

```cpp
WaiterLink* PopOne() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::sync_detail::WaitQueue::StealAll`

```cpp
WaiterLink* StealAll() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Channel::RecvOp::Undonate`

```cpp
static void Undonate(uint64_t holder) noexcept {
```

- **What:** What: снять одну донацию с продюсера (один эпизод ожидания).
- **Low-level:** Low-level: один верб Jobs_UnboostTask по handle; 0 — no-op.
- **Cost:** Cost: один предикат + верб, без локов и аллокаций.
- **Thread:** Thread: воркер пула (Dispatch/деструктор) либо игровой поток (Dispatch).
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** один предикат + верб, без локов и аллокаций.
- **Source:** —
- **Since:** build 11300839

## `fn::Channel::RecvOp::Dispatch`

```cpp
static void Dispatch(void* ctx) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Channel::RecvOp::EnqueueLink`

```cpp
static void EnqueueLink(sync_detail::WaiterLink* w) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Channel::RecvOp::Start`

```cpp
void Start() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Channel::RecvSenderT::Connect`

```cpp
template <typename Rcvr> RecvOp<Sched, Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Channel::RecvSenderT::Connect`

```cpp
template <typename Rcvr> RecvOp<Sched, Rcvr> Connect(Rcvr rcvr) const& noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Channel::TrySend`

```cpp
bool TrySend(const T& v) noexcept requires std::is_nothrow_copy_constructible_v<T> {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Channel::TrySend`

```cpp
bool TrySend(T&& v) noexcept requires std::is_nothrow_move_constructible_v<T> {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Channel::Recv`

```cpp
auto Recv() noexcept { return RecvSender(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Channel::Close`

```cpp
void Close() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Channel::IsClosed`

```cpp
bool IsClosed() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Channel::PlaceInto`

```cpp
private: static void PlaceInto(exec::detail::ValueSlot<T>& dst, exec::detail::ValueSlot<T>& src) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Channel::TakeFrom`

```cpp
static T TakeFrom(exec::detail::ValueSlot<T>& src) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Channel::PushImpl`

```cpp
template <typename U> bool PushImpl(U&& u) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Channel::CurrentTask`

```cpp
static uint64_t CurrentTask() noexcept {
```

- **What:** What: handle текущей задачи пула (0 вне пула/без верба) для producer_task_.
- **Low-level:** Low-level: один верб Jobs_CurrentTask (чтение TLS хоста), своих externals нет.
- **Cost:** Cost: один предикат + верб на успешный push, без локов и аллокаций.
- **Thread:** Thread: задача пула внутри TrySend; вне пула возвращает 0 (не затирает).
- **Unit:** uint64_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** один предикат + верб на успешный push, без локов и аллокаций.
- **Source:** —
- **Since:** build 11300839

## `fn::Event::WaitSenderT::Connect`

```cpp
template <typename Rcvr> WaitOp<Sched, Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Event::WaitSenderT::Connect`

```cpp
template <typename Rcvr> WaitOp<Sched, Rcvr> Connect(Rcvr rcvr) const& noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Event::Fire`

```cpp
void Fire() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Event::IsSet`

```cpp
bool IsSet() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::CountdownLatch::WaitSenderT::Connect`

```cpp
template <typename Rcvr> WaitOp<Sched, Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** What: binds a receiver to this latch, producing the wait operation.
- **Low-level:** Low-level: constructs WaitOp over the latch and the receiver env.
- **Cost:** Cost: no allocation; Links the waiter node under the guard on Start.
- **Thread:** Thread: any thread; completion fires on the receiver scheduler.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; Links the waiter node under the guard on Start.
- **Source:** —
- **Since:** build 11300839

## `fn::CountdownLatch::WaitSenderT::Connect`

```cpp
template <typename Rcvr> WaitOp<Sched, Rcvr> Connect(Rcvr rcvr) const& noexcept {
```

- **What:** What: binds a receiver to this latch, producing the wait operation.
- **Low-level:** Low-level: constructs WaitOp over the latch and the receiver env.
- **Cost:** Cost: no allocation; Links the waiter node under the guard on Start.
- **Thread:** Thread: any thread; completion fires on the receiver scheduler.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; Links the waiter node under the guard on Start.
- **Source:** —
- **Since:** build 11300839

## `fn::CountdownLatch::CountDown`

```cpp
void CountDown() noexcept {
```

- **What:** What: decrements the barrier; the last arrival wakes all waiters.
- **Low-level:** Low-level: guard-protected counter decrement, StealAll + enqueue.
- **Cost:** Cost: no allocation; one guard spin, dispatches run on waiters' schedulers.
- **Thread:** Thread: any thread; extra calls past zero are no-op.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one guard spin, dispatches run on waiters' schedulers.
- **Source:** —
- **Since:** build 11300839

## `fn::CountdownLatch::Count`

```cpp
uint32_t Count() const noexcept {
```

- **What:** What: returns the current barrier counter (arrivals still missing).
- **Low-level:** Low-level: guard-protected load of count_.
- **Cost:** Cost: no allocation; one guard acquire/release pair.
- **Thread:** Thread: any thread; racy by design (snapshot for orchestration only).
- **Unit:** uint32_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one guard acquire/release pair.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*