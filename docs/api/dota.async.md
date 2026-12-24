# API: `sdk/include/dota/async.hpp`

## `dota::WaitTicks::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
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
- **Since:** —

## `dota::WaitTicks::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) const& noexcept {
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
- **Since:** —

## `dota::WaitSeconds::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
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
- **Since:** —

## `dota::WaitSeconds::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) const& noexcept {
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
- **Since:** —

## `dota::WaitDuration::Connect`

```cpp
template <typename Rcvr> auto Connect(Rcvr rcvr) const& noexcept {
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
- **Since:** —

## `dota::WaitUntil::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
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
- **Since:** —

## `dota::WaitUntil::Connect`

```cpp
template <typename Rcvr> requires std::is_copy_constructible_v<Pred> Op<Rcvr> Connect(Rcvr rcvr) const& noexcept {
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
- **Since:** —

## `dota::WaitUntil`

```cpp
template <typename Pred> WaitUntil(Pred, float = 5.0f) -> WaitUntil<std::decay_t<Pred>>;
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
- **Since:** —

## `dota::WaitUntil`

```cpp
template <typename Pred> WaitUntil(Pred, Duration) -> WaitUntil<std::decay_t<Pred>>;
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
- **Since:** —

## `dota::CastSender::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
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
- **Since:** —

## `dota::CastSender::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) const& noexcept {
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
- **Since:** —

## `dota::CastVerified`

```cpp
inline CastSender CAbility::CastVerified(Vector pos) const noexcept {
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
- **Since:** —

## `dota::CastVerified`

```cpp
inline CastSender CAbility::CastVerified(const CNPC& target) const noexcept {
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
- **Since:** —

## `dota::Task::SetStopToken`

```cpp
void SetStopToken(fn::StopToken t) noexcept {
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
- **Since:** —

## `dota::Task::SetStopReason`

```cpp
void SetStopReason(const std::atomic<uint8_t>* r) noexcept {
```

- **What:** What: inject the owner's reason slot so a parked frame carries it.
- **Low-level:** Low-level: pointer store into the promise, no verbs.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `dota::Task::StopReasonCode`

```cpp
uint8_t StopReasonCode(uint8_t dflt) const noexcept {
```

- **What:** What: raw cancellation-reason code from the owner's cancel source
- **Low-level:** Low-level: relaxed load from the promise slot, no verbs.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `dota::Task::Step`

```cpp
bool Step() noexcept {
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
- **Since:** —

## `dota::Task::Cancel`

```cpp
void Cancel() noexcept {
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
- **Since:** —

## `dota::Task::IsRunning`

```cpp
bool IsRunning() const noexcept { return coro_ && !coro_.done(); }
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
- **Since:** —

## `dota::Task::IsDone`

```cpp
bool IsDone() const noexcept { return coro_ && coro_.done(); }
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
- **Since:** —

## `dota::Task::Result`

```cpp
const fn::Option<T>& Result() const noexcept {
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
- **Since:** —

## `dota::Task::Release`

```cpp
HandleType Release() noexcept {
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
- **Since:** —

## `dota::Task::ChildAwaiter::SiteFile`

```cpp
const char* SiteFile() const noexcept { return site_file_; }
```

- **What:** What: файл пользовательского co_await (заголовок при прямом пути).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `dota::Task::ChildAwaiter::SiteLine`

```cpp
uint32_t SiteLine() const noexcept { return site_line_; }
```

- **What:** What: строка пользовательского co_await.
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `dota::Task::ChildAwaiter::await_ready`

```cpp
bool await_ready() noexcept {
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
- **Since:** —

## `dota::Task::ChildAwaiter::await_suspend`

```cpp
template <typename Promise> std::coroutine_handle<> await_suspend( std::coroutine_handle<Promise> h) noexcept {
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
- **Since:** —

## `dota::Task::ChildAwaiter::await_resume`

```cpp
T await_resume() noexcept(std::is_nothrow_move_constructible_v<T> || std::is_nothrow_default_constructible_v<T>) {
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
- **Since:** —

## `dota::Task::Completed`

```cpp
static Task Completed(T val) noexcept {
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
- **Since:** —

## `dota::Task::SetStopToken`

```cpp
void SetStopToken(fn::StopToken t) noexcept {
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
- **Since:** —

## `dota::Task::SetStopReason`

```cpp
void SetStopReason(const std::atomic<uint8_t>* r) noexcept {
```

- **What:** What: inject the owner's reason slot so a parked frame carries it.
- **Low-level:** Low-level: pointer store into the promise, no verbs.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `dota::Task::StopReasonCode`

```cpp
uint8_t StopReasonCode(uint8_t dflt) const noexcept {
```

- **What:** What: raw cancellation-reason code from the owner's cancel source
- **Low-level:** Low-level: relaxed load from the promise slot, no verbs.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `dota::Task::Step`

```cpp
bool Step() noexcept {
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
- **Since:** —

## `dota::Task::Cancel`

```cpp
void Cancel() noexcept {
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
- **Since:** —

## `dota::Task::IsRunning`

```cpp
bool IsRunning() const noexcept { return coro_ && !coro_.done(); }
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
- **Since:** —

## `dota::Task::IsDone`

```cpp
bool IsDone() const noexcept { return coro_ && coro_.done(); }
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
- **Since:** —

## `dota::Task::Release`

```cpp
HandleType Release() noexcept {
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
- **Since:** —

## `dota::Task::ChildAwaiter::SiteFile`

```cpp
const char* SiteFile() const noexcept { return site_file_; }
```

- **What:** What: файл пользовательского co_await (заголовок при прямом пути).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `dota::Task::ChildAwaiter::SiteLine`

```cpp
uint32_t SiteLine() const noexcept { return site_line_; }
```

- **What:** What: строка пользовательского co_await.
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `dota::Task::ChildAwaiter::await_ready`

```cpp
bool await_ready() noexcept {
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
- **Since:** —

## `dota::Task::ChildAwaiter::await_suspend`

```cpp
template <typename Promise> std::coroutine_handle<> await_suspend( std::coroutine_handle<Promise> h) noexcept {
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
- **Since:** —

## `dota::Task::ChildAwaiter::await_resume`

```cpp
void await_resume() noexcept {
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
- **Since:** —

## `dota::Task::Completed`

```cpp
static Task Completed() noexcept {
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
- **Since:** —

## `dota::Await`

```cpp
template <typename T> typename Task<T>::ChildAwaiter Await( Task<T> &&t, std::source_location loc = std::source_location::current()) noexcept {
```

- **What:** What: co_await-адаптер с точкой вызова (точный AsyncFrame, R-16).
- **Low-level:** Low-level: ChildAwaiter с source_location вызывающего, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** owning thread. Member operator co_await по правилу языка (MSVC C2808) не принимает операндов, поэтому вызванный напрямую его location указывает в этот заголовок. Внутри корутин Task срабатывает раньше promise::await_transform (перегрузка для Task<U>&&, R-16) и прямой синтаксис `co_await ChildTask()` уже несёт файл/строку вызова; Await — тот же путь для чужих (не-Task) корутин: `co_await dota::Await(std::move(child))`.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `dota::async::CastNoBackswing`

```cpp
inline Task<bool> CastNoBackswing(CHero hero, CAbility abil, Vector pos) noexcept {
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
- **Since:** —

## `dota::async::CastNoBackswing`

```cpp
inline Task<bool> CastNoBackswing(CHero hero, CAbility abil, CNPC target) noexcept {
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
- **Since:** —

## `dota::async::CastNoBackswing`

```cpp
inline Task<bool> CastNoBackswing(CHero hero, CAbility abil) noexcept {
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
- **Since:** —

## `dota::async::WhenAll`

```cpp
template <typename T, typename U> Task<bool> WhenAll(Task<T> a, Task<U> b, T& out_a, U& out_b) noexcept {
```

- **What:** What: выполнить две задачи interleaved, вернуть true когда обе дали значение.
- **Low-level:** Low-level: Step() обеих + WaitTicks{1} между опросами, ни во что не lowers.
- **Cost:** один тик на опрос; без аллокаций.
- **Thread:** game thread (Step и WaitTicks только там).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один тик на опрос; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::async::WhenAny`

```cpp
template <typename T> Task<int> WhenAny(Task<T> a, Task<T> b, T& out) noexcept {
```

- **What:** What: первая завершившаяся задача побеждает (0/1, -1 если обе пустые).
- **Low-level:** Low-level: Step() обеих + WaitTicks{1}, проигравшая отменяется.
- **Cost:** один тик на опрос; без аллокаций.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один тик на опрос; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::async::Race`

```cpp
template <typename T> Task<T> Race(Task<T> a, Task<T> b) noexcept {
```

- **What:** What: значение первой завершившейся задачи (пусто если обе пустые).
- **Low-level:** Low-level: WhenAny + move значения, ни во что не lowers.
- **Cost:** один тик на опрос; без аллокаций.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один тик на опрос; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::async::Timeout`

```cpp
template <typename T> Task<fn::Option<T>> Timeout(Task<T> t, Duration limit) noexcept {
```

- **What:** What: значение задачи, если успела за лимит, иначе пусто (задача гасится).
- **Low-level:** Low-level: Step() + счётчик тиков из Duration::ToTicks (30 Гц), WaitTicks{1}.
- **Cost:** один тик на опрос; без аллокаций.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один тик на опрос; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::async::TimeoutVoid`

```cpp
inline Task<bool> TimeoutVoid(Task<void> t, Duration limit) noexcept {
```

- **What:** What: void-задача, true если успела за лимит (иначе гасится, false).
- **Low-level:** Low-level: Step() + счётчик тиков, WaitTicks{1}.
- **Cost:** один тик на опрос; без аллокаций.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один тик на опрос; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::async::Retry`

```cpp
template <typename T> Task<T> Retry(Task<T> (*make)(), int32_t attempts, Duration backoff) noexcept {
```

- **What:** What: повторять maker пока задача не даст значение или попытки не кончатся.
- **Low-level:** Low-level: последовательные Task + WaitTicks между попытками (backoff).
- **Cost:** попытки x тело; без аллокаций сверх кадров.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — попытки x тело; без аллокаций сверх кадров.
- **Source:** —
- **Since:** —

## `dota::async::RetryVoid`

```cpp
inline Task<void> RetryVoid(Task<void> (*make)(), int32_t attempts, Duration backoff) noexcept {
```

- **What:** What: повторять void-maker пока задача не завершится (IsDone) или попытки не кончатся.
- **Low-level:** Low-level: последовательные Task + WaitTicks между попытками.
- **Cost:** попытки x тело; без аллокаций сверх кадров.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — попытки x тело; без аллокаций сверх кадров.
- **Source:** —
- **Since:** —

## `dota::Scheduler::RunForUnit`

```cpp
inline void RunForUnit(const CNPC& unit, Task<void> task, int32_t priority = 100, bool preempt_current = true) noexcept {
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
- **Since:** —

## `dota::Scheduler::CancelUnitTasks`

```cpp
inline void CancelUnitTasks(const CNPC& unit) noexcept {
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
- **Since:** —

## `dota::Scheduler::HasActiveTask`

```cpp
inline bool HasActiveTask(const CNPC& unit) noexcept {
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
- **Since:** —

## `dota::Scheduler::TickAll`

```cpp
inline void TickAll() noexcept {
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
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).