# API: `sdk/include/fn/exec_sched.hpp`

## `fn::exec::Describe`

```cpp
constexpr const char* Describe(ExecError e) noexcept {
```

- **What:** What: human-readable text for the error value (static string, never null).
- **Low-level:** Low-level: pure switch, no host verbs.
- **Cost:** Cost: no allocations, no locks, constexpr.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations, no locks, constexpr.
- **Source:** —
- **Since:** build 11300839

## `fn::exec::Describe`

```cpp
constexpr const char* Describe(CastError e) noexcept {
```

- **What:** What: human-readable text for the error value (static string, never null).
- **Low-level:** Low-level: pure switch, no host verbs.
- **Cost:** Cost: no allocations, no locks, constexpr.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations, no locks, constexpr.
- **Source:** —
- **Since:** build 11300839

## `fn::exec::Describe`

```cpp
constexpr const char* Describe(OrderError e) noexcept {
```

- **What:** What: human-readable text for the error value (static string, never null).
- **Low-level:** Low-level: pure switch, no host verbs.
- **Cost:** Cost: no allocations, no locks, constexpr.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations, no locks, constexpr.
- **Source:** —
- **Since:** build 11300839

## `fn::exec::ErrorTraits::EmptyOption`

```cpp
static constexpr exec::CastError EmptyOption() noexcept { return exec::CastError::Failed; }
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

## `fn::exec::ErrorTraits::OutOfMemory`

```cpp
static constexpr exec::CastError OutOfMemory() noexcept { return exec::CastError::Failed; }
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

## `fn::exec::ErrorTraits::EmptyOption`

```cpp
static constexpr exec::OrderError EmptyOption() noexcept { return exec::OrderError::Failed; }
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

## `fn::exec::ErrorTraits::OutOfMemory`

```cpp
static constexpr exec::OrderError OutOfMemory() noexcept { return exec::OrderError::Failed; }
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

## `fn::exec::WorkerPoolScheduler::Enqueue`

```cpp
static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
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

## `fn::exec::WorkerPoolScheduler::EnqueueOwned`

```cpp
static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx, uint64_t owner) noexcept {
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

## `fn::exec::WorkerPool`

```cpp
constexpr WorkerPoolScheduler WorkerPool() noexcept { return {}; }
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

## `fn::exec::GameTickScheduler::Enqueue`

```cpp
static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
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

## `fn::exec::GameTickScheduler::EnqueueOwned`

```cpp
static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx, uint64_t owner) noexcept {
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

## `fn::exec::GameTick`

```cpp
constexpr GameTickScheduler GameTick() noexcept { return {}; }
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

## `fn::exec::LaneScheduler::Enqueue`

```cpp
static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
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

## `fn::exec::LaneScheduler::EnqueueOwned`

```cpp
static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx, uint64_t owner) noexcept {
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

## `fn::exec::LanePool`

```cpp
template <Lane L> constexpr LaneScheduler<L> LanePool() noexcept {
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

## `fn::exec::SnapshotScheduler::Enqueue`

```cpp
static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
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

## `fn::exec::SnapshotScheduler::EnqueueOwned`

```cpp
static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx, uint64_t owner) noexcept {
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

## `fn::exec::Snapshot`

```cpp
constexpr SnapshotScheduler Snapshot() noexcept { return {}; }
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

## `fn::exec::InlineExec::Enqueue`

```cpp
static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
```

- **What:** What: run fn(ctx) on the calling thread, synchronously.
- **Low-level:** Low-level: direct call, no host verb.
- **Cost:** Cost: one call, no allocations, no locks.
- **Thread:** What: run fn(ctx) on the calling thread, synchronously. Thread: caller thread, any tick phase. Thread level: Any Phase: caller thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** caller thread, any tick phase.
- **Price:** one call, no allocations, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::exec::InlineExec::EnqueueOwned`

```cpp
static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx, uint64_t) noexcept {
```

- **What:** What: owner-token overload; the token is ignored, dispatch stays inline.
- **Low-level:** Low-level: direct call, no host verb.
- **Cost:** Cost: one call, no allocations, no locks.
- **Thread:** Thread: caller thread, any tick phase. Thread level: Any Phase: caller thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** caller thread, any tick phase.
- **Price:** one call, no allocations, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::exec::ReplayExec::Enqueue`

```cpp
void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
```

- **What:** What: append fn(ctx) to the queue; inline fallback when storage is
- **Low-level:** Low-level: masked-index stores on the shared word, no host verb.
- **Cost:** Cost: O(1), no allocations, no locks.
- **Thread:** Thread: the single enqueuer thread; never concurrent with another Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocations, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::exec::ReplayExec::Drain`

```cpp
uint32_t Drain() noexcept {
```

- **What:** What: run queued continuations FIFO, including arrivals during the
- **Low-level:** Low-level: plain loads/stores on the shared word, no host verb.
- **Cost:** Cost: O(n) in queued tasks, no allocations, no locks.
- **Thread:** Thread: the single drainer thread; never concurrent with Enqueue. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n) in queued tasks, no allocations, no locks.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).