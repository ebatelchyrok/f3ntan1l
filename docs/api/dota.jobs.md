# API: `sdk/include/dota/jobs.hpp`

## `dota::jobs::ll::is_main_thread`

```cpp
inline bool is_main_thread() noexcept {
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

## `dota::jobs::ll::assert_main_thread`

```cpp
inline void assert_main_thread(const char* op) noexcept {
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

## `dota::jobs::ll::pool_info`

```cpp
inline bool pool_info(JobsPoolInfo* out) noexcept {
```

- **What:** What: снимок состояния пула (число воркеров, очереди, флаги потоков).
- **Low-level:** Low-level: прямое чтение CoreApiTable->Jobs_PoolInfo с проверкой на nullptr.
- **Cost:** один верб + старт пула при первом вызове; O(воркеры).
- **Thread:** любой поток; вне пула worker_index = kNoWorker.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — один верб + старт пула при первом вызове; O(воркеры).
- **Source:** —
- **Since:** —

## `dota::jobs::ll::pool_stats`

```cpp
inline bool pool_stats(JobsPoolStats* out) noexcept {
```

- **What:** What: счётчики исполнителя в профиль — кражи, простои воркеров, глубина дек.
- **Low-level:** Low-level: прямое чтение CoreApiTable->Jobs_PoolStats с проверкой на nullptr.
- **Cost:** один верб; relaxed-счётчики + max глубины дек под мьютексом.
- **Thread:** любой поток; под гонкой приблизительно, в покое точно.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — один верб; relaxed-счётчики + max глубины дек под мьютексом.
- **Source:** —
- **Since:** —

## `dota::jobs::ll::spawn`

```cpp
inline JobHandle spawn(const JobsTaskDesc& desc) noexcept {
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

## `dota::jobs::ll::join2`

```cpp
inline void join2(JobHandle a, JobHandle b) noexcept {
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

## `dota::jobs::ll::scope_enter`

```cpp
inline ScopeId scope_enter(uint64_t owner_token) noexcept {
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

## `dota::jobs::ll::scope_exit`

```cpp
inline bool scope_exit(ScopeId scope) noexcept {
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

## `dota::jobs::ll::parallel_for_ex`

```cpp
inline void parallel_for_ex(uint32_t count, void (*fn)(void* ctx, uint32_t idx), void* ctx, uint32_t min_batch) noexcept {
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

## `dota::jobs::ll::yield_now`

```cpp
inline bool yield_now() noexcept {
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

## `dota::jobs::ll::now_ns`

```cpp
inline uint64_t now_ns() noexcept {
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

## `dota::jobs::ll::tick_remaining_ns`

```cpp
inline uint64_t tick_remaining_ns() noexcept {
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

## `dota::jobs::ll::snapshot_acquire`

```cpp
inline SnapHandle snapshot_acquire(uint32_t tick) noexcept {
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

## `dota::jobs::ll::snapshot_release`

```cpp
inline void snapshot_release(SnapHandle snap) noexcept {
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

## `dota::jobs::ll::lane_submit`

```cpp
inline JobHandle lane_submit(Lane lane, const JobsTaskDesc& desc) noexcept {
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

## `dota::jobs::ll::last_reject_reason`

```cpp
inline RejectReason last_reject_reason() noexcept {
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

## `dota::jobs::LaneOf`

```cpp
inline constexpr Lane LaneOf(TaskPriority p) noexcept {
```

- **What:** What: транспортная полоса для логического приоритета (SAM-163, R-02).
- **Low-level:** Low-level: чистый switch над TaskPriority, хоста не касается.
- **Cost:** constexpr, ноль на рантайме.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — constexpr, ноль на рантайме.
- **Source:** —
- **Since:** —

## `dota::jobs::TaskDesc::Single`

```cpp
static TaskDesc Single(void (*fn)(void*), void* ctx, uint64_t owner) noexcept {
```

- **What:** What: задача на внешнем ctx (памятью владеет модуль); полоса Inherit.
- **Low-level:** Low-level: JobsTaskDesc с fn/ctx/owner и lane = Inherit (хост резолвит
- **Cost:** ноль (заполнение struct).
- **Thread:** любой (полоса применяется хостом при Spawn/LaneSubmit).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль (заполнение struct).
- **Source:** —
- **Since:** —

## `dota::jobs::TaskDesc::Inline`

```cpp
static TaskDesc Inline(void (*fn)(void*), const void* bytes, uint8_t size, uint64_t owner) noexcept {
```

- **What:** What: задача с inline-состоянием (до 64 байт); полоса Inherit.
- **Low-level:** Low-level: JobsTaskDesc с копией bytes в state/state_size, ctx не нужен.
- **Cost:** ноль (копия до 64 байт на стеке вызывающего).
- **Thread:** любой (полоса применяется хостом при Spawn/LaneSubmit).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль (копия до 64 байт на стеке вызывающего).
- **Source:** —
- **Since:** —

## `dota::jobs::TaskDesc::OnLane`

```cpp
TaskDesc& OnLane(Lane lane) noexcept {
```

- **What:** What: явная транспортная полоса (перезаписывает Inherit из Single/Inline).
- **Low-level:** Low-level: запись lane в JobsTaskDesc.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::jobs::TaskDesc::WithDeadline`

```cpp
TaskDesc& WithDeadline(uint32_t tick) noexcept {
```

- **What:** What: явный срок в тиках хоста (0 = без дедлайна).
- **Low-level:** Low-level: запись deadline_tick в JobsTaskDesc.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::jobs::TaskDesc::WithPriority`

```cpp
TaskDesc& WithPriority(TaskPriority p) noexcept {
```

- **What:** What: явный логический приоритет задачи (SAM-163, R-02).
- **Low-level:** Low-level: LaneOf(p) в поле lane (перезаписывает Inherit).
- **Cost:** ноль.
- **Thread:** любой (полоса применяется хостом при Spawn/LaneSubmit).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::jobs::TaskDesc::WithPriority`

```cpp
TaskDesc& WithPriority(TaskPriority p, uint32_t now_tick) noexcept {
```

- **What:** What: приоритет со сроком по умолчанию (SAM-163, R-03): Reflex — тик
- **Low-level:** Low-level: WithPriority(p) + WithDeadline по правилу выше.
- **Cost:** ноль.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::jobs::TaskDesc::WithStop`

```cpp
TaskDesc& WithStop(const volatile uint32_t* flag) noexcept {
```

- **What:** What: флаг кооперативной остановки (неатомарный, проверяется хостом).
- **Low-level:** Low-level: запись stop_flag в JobsTaskDesc.
- **Cost:** ноль.
- **Thread:** любой (флаг читается воркером пула).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

## `dota::jobs::wait`

```cpp
inline void wait(JobHandle a, JobHandle b) noexcept {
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

## `dota::jobs::Scope::Enter`

```cpp
[[nodiscard]] static Scope Enter(uint64_t owner) noexcept {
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

## `dota::jobs::Scope::Exit`

```cpp
bool Exit() noexcept {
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

## `dota::jobs::pool_info`

```cpp
inline bool pool_info(JobsPoolInfo& out) noexcept {
```

- **What:** What: снимок состояния пула (число воркеров, очереди, флаги потоков).
- **Low-level:** Low-level: прямой вызов ll::pool_info, ноль скрытого состояния.
- **Cost:** один верб + старт пула при первом вызове; O(воркеры).
- **Thread:** любой поток; вне пула worker_index = kNoWorker.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — один верб + старт пула при первом вызове; O(воркеры).
- **Source:** —
- **Since:** —

## `dota::jobs::pool_stats`

```cpp
inline bool pool_stats(JobsPoolStats& out) noexcept {
```

- **What:** What: счётчики исполнителя в профиль — кражи, простои воркеров, глубина дек.
- **Low-level:** Low-level: прямой вызов ll::pool_stats, ноль скрытого состояния.
- **Cost:** один верб; relaxed-счётчики + max глубины дек под мьютексом.
- **Thread:** любой поток; под гонкой приблизительно, в покое точно.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — один верб; relaxed-счётчики + max глубины дек под мьютексом.
- **Source:** —
- **Since:** —

## `dota::jobs::spawn`

```cpp
inline JobHandle spawn(const JobsTaskDesc& desc) noexcept {
```

- **What:** What: постановка задачи в пул (фасад Spawn: разовая работа с результатом
- **Low-level:** Low-level: прямой вызов ll::spawn над CoreApiTable->Jobs_Spawn.
- **Cost:** lock-free быстрый путь (slab узлов, учёт в узле); inline при останове.
- **Thread:** любой поток; полоса читается из TaskDesc::lane.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — lock-free быстрый путь (slab узлов, учёт в узле); inline при останове.
- **Source:** —
- **Since:** —

## `dota::jobs::yield_now`

```cpp
inline bool yield_now() noexcept {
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

## `dota::jobs::now_ns`

```cpp
inline uint64_t now_ns() noexcept {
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

## `dota::jobs::tick_remaining_ns`

```cpp
inline uint64_t tick_remaining_ns() noexcept {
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

## `dota::jobs::snapshot_acquire`

```cpp
inline SnapHandle snapshot_acquire(uint32_t tick) noexcept {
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

## `dota::jobs::snapshot_release`

```cpp
inline void snapshot_release(SnapHandle snap) noexcept {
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

## `dota::jobs::lane_submit`

```cpp
inline JobHandle lane_submit(Lane lane, const JobsTaskDesc& desc) noexcept {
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

## `dota::jobs::last_reject_reason`

```cpp
inline RejectReason last_reject_reason() noexcept {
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

## `dota::jobs::is_main_thread`

```cpp
inline bool is_main_thread() noexcept {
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

## `dota::jobs::assert_main_thread`

```cpp
inline void assert_main_thread(const char* op) noexcept {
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

## `dota::jobs::opt::critical`

```cpp
inline JobHandle critical(void (*fn)(void*), void* ctx, uint64_t owner) noexcept {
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

## `dota::jobs::opt::background`

```cpp
inline JobHandle background(void (*fn)(void*), void* ctx, uint64_t owner) noexcept {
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

## `dota::jobs::opt::yield_if_needed`

```cpp
inline bool yield_if_needed() noexcept {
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

## `dota::jobs::opt::with_scope`

```cpp
template <typename Fn> inline bool with_scope(uint64_t owner, Fn& f) noexcept {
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