# API: `sdk/include/fn/exec_sched.hpp`

## `fn::exec::Describe`

```cpp
constexpr const char* Describe(ExecError e) noexcept {
```

- **What:** What: human-readable text for the error value (static string, never null).
- **Low-level:** Low-level: pure switch, no host verbs.
- **Cost:** Cost: no allocations, no locks, constexpr.
- **Thread:** Thread: any thread, any tick phase.

## `fn::exec::Describe`

```cpp
constexpr const char* Describe(CastError e) noexcept {
```

- **What:** What: human-readable text for the error value (static string, never null).
- **Low-level:** Low-level: pure switch, no host verbs.
- **Cost:** Cost: no allocations, no locks, constexpr.
- **Thread:** Thread: any thread, any tick phase.

## `fn::exec::Describe`

```cpp
constexpr const char* Describe(OrderError e) noexcept {
```

- **What:** What: human-readable text for the error value (static string, never null).
- **Low-level:** Low-level: pure switch, no host verbs.
- **Cost:** Cost: no allocations, no locks, constexpr.
- **Thread:** Thread: any thread, any tick phase.

## `fn::exec::ErrorTraits::EmptyOption`

```cpp
static constexpr exec::CastError EmptyOption() noexcept { return exec::CastError::Failed; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::ErrorTraits::OutOfMemory`

```cpp
static constexpr exec::CastError OutOfMemory() noexcept { return exec::CastError::Failed; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::ErrorTraits::EmptyOption`

```cpp
static constexpr exec::OrderError EmptyOption() noexcept { return exec::OrderError::Failed; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::ErrorTraits::OutOfMemory`

```cpp
static constexpr exec::OrderError OutOfMemory() noexcept { return exec::OrderError::Failed; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::WorkerPoolScheduler::Enqueue`

```cpp
static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::WorkerPoolScheduler::EnqueueOwned`

```cpp
static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx, uint64_t owner) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::WorkerPool`

```cpp
constexpr WorkerPoolScheduler WorkerPool() noexcept { return {}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::GameTickScheduler::Enqueue`

```cpp
static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::GameTickScheduler::EnqueueOwned`

```cpp
static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx, uint64_t owner) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::GameTick`

```cpp
constexpr GameTickScheduler GameTick() noexcept { return {}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::LaneScheduler::Enqueue`

```cpp
static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::LaneScheduler::EnqueueOwned`

```cpp
static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx, uint64_t owner) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::LanePool`

```cpp
template <Lane L> constexpr LaneScheduler<L> LanePool() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::SnapshotScheduler::Enqueue`

```cpp
static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::SnapshotScheduler::EnqueueOwned`

```cpp
static void EnqueueOwned(void (*fn)(void*) noexcept, void* ctx, uint64_t owner) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::Snapshot`

```cpp
constexpr SnapshotScheduler Snapshot() noexcept { return {}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
