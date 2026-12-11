# API: `sdk/include/dota/jobs.hpp`

## `dota::jobs::ll::is_main_thread`

```cpp
inline bool is_main_thread() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::assert_main_thread`

```cpp
inline void assert_main_thread(const char* op) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::pool_info`

```cpp
inline bool pool_info(JobsPoolInfo* out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::spawn`

```cpp
inline JobHandle spawn(const JobsTaskDesc& desc) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::join2`

```cpp
inline void join2(JobHandle a, JobHandle b) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::scope_enter`

```cpp
inline ScopeId scope_enter(uint64_t owner_token) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::scope_exit`

```cpp
inline bool scope_exit(ScopeId scope) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::parallel_for_ex`

```cpp
inline void parallel_for_ex(uint32_t count, void (*fn)(void* ctx, uint32_t idx), void* ctx, uint32_t min_batch) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::yield_now`

```cpp
inline bool yield_now() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::now_ns`

```cpp
inline uint64_t now_ns() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::tick_remaining_ns`

```cpp
inline uint64_t tick_remaining_ns() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::snapshot_acquire`

```cpp
inline SnapHandle snapshot_acquire(uint32_t tick) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::snapshot_release`

```cpp
inline void snapshot_release(SnapHandle snap) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::lane_submit`

```cpp
inline JobHandle lane_submit(Lane lane, const JobsTaskDesc& desc) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::last_reject_reason`

```cpp
inline RejectReason last_reject_reason() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::wait`

```cpp
inline void wait(JobHandle a, JobHandle b) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::Scope::Enter`

```cpp
[[nodiscard]] static Scope Enter(uint64_t owner) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::Scope::Exit`

```cpp
bool Exit() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::pool_info`

```cpp
inline bool pool_info(JobsPoolInfo& out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::yield_now`

```cpp
inline bool yield_now() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::now_ns`

```cpp
inline uint64_t now_ns() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::tick_remaining_ns`

```cpp
inline uint64_t tick_remaining_ns() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::snapshot_acquire`

```cpp
inline SnapHandle snapshot_acquire(uint32_t tick) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::snapshot_release`

```cpp
inline void snapshot_release(SnapHandle snap) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::lane_submit`

```cpp
inline JobHandle lane_submit(Lane lane, const JobsTaskDesc& desc) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::last_reject_reason`

```cpp
inline RejectReason last_reject_reason() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::is_main_thread`

```cpp
inline bool is_main_thread() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::assert_main_thread`

```cpp
inline void assert_main_thread(const char* op) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::critical`

```cpp
} namespace dota::jobs::opt { inline JobHandle critical(void (*fn)(void*), void* ctx, uint64_t owner) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::background`

```cpp
inline JobHandle background(void (*fn)(void*), void* ctx, uint64_t owner) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::yield_if_needed`

```cpp
inline bool yield_if_needed() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::jobs::ll::with_scope`

```cpp
template <typename Fn> inline bool with_scope(uint64_t owner, Fn& f) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
