# API: `sdk/include/dota/async.hpp`

## `dota::WaitSeconds::Op::Start`

```cpp
void Start() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::WaitSeconds::Op::OnFire`

```cpp
static void OnFire(void* ctx) noexcept {
```

- **What:** What: timer-wheel callback: completes the parked op with success.
- **Low-level:** Low-level: TimerWheel::FireDue invokes fire_(ctx); completes the receiver.
- **Cost:** Cost: no allocation; one receiver completion, no locks.
- **Thread:** Thread: game thread; fired from the GameTick pump dispatch.

## `dota::WaitSeconds::Op::DispatchLegacy`

```cpp
static void DispatchLegacy(void* ctx) noexcept {
```

- **What:** What: legacy per-tick poll fallback when the wheel rejects the node.
- **Low-level:** Low-level: GameTick().Enqueue re-arms until the deadline passes.
- **Cost:** Cost: no allocation; one scheduler enqueue per tick, no locks.
- **Thread:** Thread: game thread; runs on the GameTick scheduler.

## `dota::WaitSeconds::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::WaitSeconds::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) const& noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::WaitDuration::Connect`

```cpp
template <typename Rcvr> auto Connect(Rcvr rcvr) const& noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::WaitUntil::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::WaitUntil::Connect`

```cpp
template <typename Rcvr> requires std::is_copy_constructible_v<Pred> Op<Rcvr> Connect(Rcvr rcvr) const& noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::WaitUntil`

```cpp
template <typename Pred> WaitUntil(Pred, float = 5.0f) -> WaitUntil<std::decay_t<Pred>>;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::WaitUntil`

```cpp
template <typename Pred> WaitUntil(Pred, Duration) -> WaitUntil<std::decay_t<Pred>>;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CastSender::Op::Start`

```cpp
void Start() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CastSender::Op::Dispatch`

```cpp
static void Dispatch(void* ctx) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CastSender::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CastSender::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) const& noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CastVerified`

```cpp
inline CastSender CAbility::CastVerified(Vector pos) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::CastVerified`

```cpp
inline CastSender CAbility::CastVerified(const CNPC& target) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::SetStopToken`

```cpp
void SetStopToken(fn::StopToken t) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::Step`

```cpp
bool Step() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::Cancel`

```cpp
void Cancel() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::IsRunning`

```cpp
bool IsRunning() const noexcept { return coro_ && !coro_.done(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::IsDone`

```cpp
bool IsDone() const noexcept { return coro_ && coro_.done(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::Result`

```cpp
const fn::Option<T>& Result() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::Release`

```cpp
HandleType Release() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::ChildAwaiter::await_ready`

```cpp
bool await_ready() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::ChildAwaiter::await_suspend`

```cpp
template <typename Promise> void await_suspend(std::coroutine_handle<Promise> h) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::ChildAwaiter::await_resume`

```cpp
T await_resume() noexcept(std::is_nothrow_move_constructible_v<T> || std::is_nothrow_default_constructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::Completed`

```cpp
static Task Completed(T val) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::SetStopToken`

```cpp
void SetStopToken(fn::StopToken t) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::Step`

```cpp
bool Step() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::Cancel`

```cpp
void Cancel() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::IsRunning`

```cpp
bool IsRunning() const noexcept { return coro_ && !coro_.done(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::IsDone`

```cpp
bool IsDone() const noexcept { return coro_ && coro_.done(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::Release`

```cpp
HandleType Release() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::ChildAwaiter::await_ready`

```cpp
bool await_ready() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::ChildAwaiter::await_suspend`

```cpp
template <typename Promise> void await_suspend(std::coroutine_handle<Promise> h) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::ChildAwaiter::await_resume`

```cpp
void await_resume() noexcept {} };
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::Completed`

```cpp
static Task Completed() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
