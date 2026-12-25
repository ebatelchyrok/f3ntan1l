# API: `sdk/include/dota/async.hpp`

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

## `dota::Task::SetStopReason`

```cpp
void SetStopReason(const std::atomic<uint8_t>* r) noexcept {
```

- **What:** What: inject the owner's reason slot so a parked frame carries it.
- **Low-level:** Low-level: pointer store into the promise, no verbs.
- **Cost:** Cost: O(1).
- **Thread:** Thread: any.

## `dota::Task::StopReasonCode`

```cpp
uint8_t StopReasonCode(uint8_t dflt) const noexcept {
```

- **What:** What: raw cancellation-reason code from the owner's cancel source
- **Low-level:** Low-level: relaxed load from the promise slot, no verbs.
- **Cost:** Cost: O(1).
- **Thread:** Thread: any.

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

## `dota::Task::ChildAwaiter::SiteFile`

```cpp
const char* SiteFile() const noexcept { return site_file_; }
```

- **What:** What: файл пользовательского co_await (заголовок при прямом пути).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: O(1).
- **Thread:** Thread: any.

## `dota::Task::ChildAwaiter::SiteLine`

```cpp
uint32_t SiteLine() const noexcept { return site_line_; }
```

- **What:** What: строка пользовательского co_await.
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: O(1).
- **Thread:** Thread: any.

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
template <typename Promise> std::coroutine_handle<> await_suspend( std::coroutine_handle<Promise> h) noexcept {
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

## `dota::Task::SetStopReason`

```cpp
void SetStopReason(const std::atomic<uint8_t>* r) noexcept {
```

- **What:** What: inject the owner's reason slot so a parked frame carries it.
- **Low-level:** Low-level: pointer store into the promise, no verbs.
- **Cost:** Cost: O(1).
- **Thread:** Thread: any.

## `dota::Task::StopReasonCode`

```cpp
uint8_t StopReasonCode(uint8_t dflt) const noexcept {
```

- **What:** What: raw cancellation-reason code from the owner's cancel source
- **Low-level:** Low-level: relaxed load from the promise slot, no verbs.
- **Cost:** Cost: O(1).
- **Thread:** Thread: any.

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

## `dota::Task::ChildAwaiter::SiteFile`

```cpp
const char* SiteFile() const noexcept { return site_file_; }
```

- **What:** What: файл пользовательского co_await (заголовок при прямом пути).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: O(1).
- **Thread:** Thread: any.

## `dota::Task::ChildAwaiter::SiteLine`

```cpp
uint32_t SiteLine() const noexcept { return site_line_; }
```

- **What:** What: строка пользовательского co_await.
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** Cost: O(1).
- **Thread:** Thread: any.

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
template <typename Promise> std::coroutine_handle<> await_suspend( std::coroutine_handle<Promise> h) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Task::ChildAwaiter::await_resume`

```cpp
void await_resume() noexcept {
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

## `dota::Await`

```cpp
template <typename T> typename Task<T>::ChildAwaiter Await( Task<T> &&t, std::source_location loc = std::source_location::current()) noexcept {
```

- **What:** What: co_await-адаптер с точкой вызова (точный AsyncFrame, R-16).
- **Low-level:** Low-level: ChildAwaiter с source_location вызывающего, ни во что не lowers.
- **Cost:** Cost: O(1).
- **Thread:** Thread: owning thread.
