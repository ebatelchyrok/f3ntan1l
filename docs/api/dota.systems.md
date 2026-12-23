# API: `sdk/include/dota/systems.hpp`

## `fn::Read::Get`

```cpp
template <typename T> const T *Get() const noexcept {
```

- **What:** What: typed read pointer for one of the declared types (null = unbound).
- **Low-level:** Low-level: index lookup over the holder slots, no verbs.
- **Cost:** Cost: O(1), no allocations.
- **Thread:** Thread: the owning system only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocations.
- **Source:** —
- **Since:** build 11300839

## `fn::Write::Get`

```cpp
template <typename T> T *Get() const noexcept {
```

- **What:** What: typed write pointer for one of the declared types (null = unbound).
- **Low-level:** Low-level: index lookup over the holder slots, no verbs.
- **Cost:** Cost: O(1), no allocations.
- **Thread:** Thread: the owning system only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::Orders::Push`

```cpp
bool Push(const OrderEvent &ev) noexcept {
```

- **What:** What: appends one order to this system's private slice (false when full).
- **Low-level:** Low-level: bounds check plus one struct copy, no verbs.
- **Cost:** Cost: O(1), no allocations.
- **Thread:** Thread: the owning system only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::Registry::BindRead`

```cpp
template <typename T> void BindRead(const char *name, const T *ptr) noexcept {
```

- **What:** What: binds read storage for resource T under a diagnostic name.
- **Low-level:** Low-level: linear scan over at most kMaxBindings slots, no verbs.
- **Cost:** Cost: O(kMaxBindings), no allocations.
- **Thread:** Thread: call before Run, never while systems run. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(kMaxBindings), no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::Registry::BindWrite`

```cpp
template <typename T> void BindWrite(const char *name, T *ptr) noexcept {
```

- **What:** What: binds write storage for resource T under a diagnostic name.
- **Low-level:** Low-level: linear scan over at most kMaxBindings slots, no verbs.
- **Cost:** Cost: O(kMaxBindings), no allocations.
- **Thread:** Thread: call before Run, never while systems run. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(kMaxBindings), no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::PollTracker::Note`

```cpp
void Note(const char *name, bool changed) noexcept {
```

- **What:** What: records one poll of the named wait (changed = it did work).
- **Low-level:** Low-level: locked pointer-identity slot lookup over stable literals,
- **Cost:** Cost: O(kMaxPolls), no allocations.
- **Thread:** Thread: any; concurrent Notes serialize on the tracker spinlock. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(kMaxPolls), no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::AccessGuard::Enter`

```cpp
int Enter(const void *res, const char *sys, const char *res_name, bool write) noexcept {
```

- **What:** What: acquires read (write=false) or write (write=true) on a resource.
- **Low-level:** Low-level: spinlock plus a linear scan of the held set, no verbs.
- **Cost:** Cost: O(kMaxHeld), no allocations.
- **Thread:** Thread: any; concurrent Enter calls serialize on the dev spinlock. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(kMaxHeld), no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::AccessGuard::Exit`

```cpp
void Exit(const void *res, const char *sys, bool write) noexcept {
```

- **What:** What: releases the hold this system acquired by Enter (no-op when this
- **Low-level:** Low-level: spinlock plus a linear scan with an owner check, no verbs.
- **Cost:** Cost: O(kMaxHeld), no allocations.
- **Thread:** Thread: any; pairs with Enter on the same resource and owner name. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(kMaxHeld), no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::AccessGuard::Reset`

```cpp
void Reset() noexcept {
```

- **What:** What: clears all holds and the last conflict (reusable across runs).
- **Low-level:** Low-level: counter reset, no verbs.
- **Cost:** Cost: O(1), no allocations.
- **Thread:** Thread: call when no system runs. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::AccessGuard::Lock`

```cpp
void Lock() noexcept { detail_guard_lock(lock); }
```

- **What:** What: serializes dev conflict reporting across a running wave.
- **Low-level:** Low-level: the same dev spinlock Enter/Exit use, no verbs.
- **Cost:** Cost: one atomic op uncontended, no allocations.
- **Thread:** Thread: the runner holds Lock across FormatConflict plus the publish Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one atomic op uncontended, no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::AccessGuard::Unlock`

```cpp
void Unlock() noexcept { detail_guard_unlock(lock); }
```

- **What:** What: releases the dev conflict-reporting lock (pairs with Lock).
- **Low-level:** Low-level: atomic_flag clear, no verbs.
- **Cost:** Cost: one atomic op, no allocations.
- **Thread:** Thread: any; hold only across FormatConflict plus the message publish. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one atomic op, no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::AccessGuard::FormatConflict`

```cpp
size_t FormatConflict(char *out, size_t cap) const noexcept {
```

- **What:** What: formats the last conflict so both system names are inside.
- **Low-level:** Low-level: manual copy into the caller buffer, no verbs.
- **Cost:** Cost: O(message), no allocations.
- **Thread:** Thread: call when no system runs; inside a running wave hold Lock() Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(message), no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::AccessGuard::detail_guard_lock`

```cpp
static void detail_guard_lock(std::atomic_flag &f) noexcept {
```

- **What:** What: dev spinlock acquire for the held set (private helper).
- **Low-level:** Low-level: atomic_flag test-and-set spin, no verbs.
- **Cost:** Cost: one atomic op uncontended, no allocations.
- **Thread:** Thread: any; pairs with detail_guard_unlock. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one atomic op uncontended, no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::AccessGuard::detail_guard_unlock`

```cpp
static void detail_guard_unlock(std::atomic_flag &f) noexcept {
```

- **What:** What: dev spinlock release for the held set (private helper).
- **Low-level:** Low-level: atomic_flag clear, no verbs.
- **Cost:** Cost: one atomic op, no allocations.
- **Thread:** Thread: any; pairs with detail_guard_lock. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one atomic op, no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::AccessGuard::detail_guard_format`

```cpp
static size_t detail_guard_format(char *out, size_t cap, const char *a, const char *b, const char *res, bool write) noexcept {
```

- **What:** What: manual message assembly for FormatConflict (private helper).
- **Low-level:** Low-level: pointer-chasing copies with a cap, no verbs.
- **Cost:** Cost: O(message), no allocations.
- **Thread:** Thread: any; caller owns the buffer. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(message), no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::SeedForTick`

```cpp
inline uint64_t SeedForTick(uint32_t tick, uint64_t plugin_id) noexcept {
```

- **What:** What: deterministic seed from tick + plugin id (R-18: Rng seeded by both).
- **Low-level:** Low-level: splitmix64 finalizer over the mixed pair, no verbs.
- **Cost:** Cost: O(1), no allocations.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::ev::CopyAll`

```cpp
template <typename E> size_t CopyAll(std::span<const E> in, std::span<E> out, uint32_t *dropped) noexcept {
```

- **What:** What: All policy — every event, queue without loss; overflow is counted.
- **Low-level:** What: All policy — every event, queue without loss; overflow is counted. Low-level: plain copy into the caller buffer, no verbs.
- **Cost:** Cost: O(in), no allocations.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(in), no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::ev::Latest`

```cpp
template <typename E> bool Latest(std::span<const E> in, std::span<const uint32_t> ticks, E *out) noexcept {
```

- **What:** What: Latest policy — only the newest event of the tick (by change tick).
- **Low-level:** Low-level: linear max over the caller tick span, no verbs.
- **Cost:** Cost: O(in), no allocations.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(in), no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::ev::UpTo`

```cpp
template <typename E> size_t UpTo(std::span<const E> in, size_t n, std::span<E> out, uint32_t *dropped) noexcept {
```

- **What:** What: Up<N> policy — at most n events per tick, the rest is a loss counter.
- **Low-level:** Low-level: bounded prefix copy, no verbs.
- **Cost:** Cost: O(n), no allocations.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n), no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::ev::Merge`

```cpp
template <typename E, typename R, typename F> R Merge(std::span<const E> in, R init, F &&fold) noexcept {
```

- **What:** What: Merge policy — folds the whole tick batch with f (e.g. total
- **Low-level:** Low-level: left fold in batch order, no verbs.
- **Cost:** Cost: O(in), no allocations.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(in), no allocations.
- **Source:** —
- **Since:** build 11300839

## `dota::sys::ev::DispatchBatch`

```cpp
template <typename E, typename V> void DispatchBatch(std::span<const E> batch, V &&visit) noexcept {
```

- **What:** What: Batch policy — delivers the whole tick batch in a single call.
- **Low-level:** Low-level: one visitor call with the full span (no per-event wakeups).
- **Cost:** Cost: O(1) dispatch plus the visitor, no allocations.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) dispatch plus the visitor, no allocations.
- **Source:** —
- **Since:** build 11300839

## `fn::System::Named`

```cpp
constexpr System Named(const char *n) const noexcept {
```

- **What:** What: sets the graph node name (used by guards, traces, Describe).
- **Low-level:** Low-level: pointer copy, no verbs.
- **Cost:** Cost: O(1), no allocations.
- **Thread:** Thread: call while building the graph, never while it runs. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocations.
- **Source:** —
- **Since:** build 11300839

## `fn::System::In`

```cpp
constexpr System In(dota::TickPhase p) const noexcept {
```

- **What:** What: pins the tick phase this system belongs to (Think default).
- **Low-level:** Low-level: enum copy, no verbs.
- **Cost:** Cost: O(1), no allocations.
- **Thread:** Thread: call while building the graph, never while it runs. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocations.
- **Source:** —
- **Since:** build 11300839

## `fn::System::After`

```cpp
template <auto *G> constexpr System After() const noexcept {
```

- **What:** What: orders this system after G (edge G -> this; a cycle is an error).
- **Low-level:** Low-level: stores G's erased thunk id, no verbs.
- **Cost:** Cost: O(1), no allocations.
- **Thread:** Thread: call while building the graph, never while it runs. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocations.
- **Source:** —
- **Since:** build 11300839

## `fn::System::Before`

```cpp
template <auto *G> constexpr System Before() const noexcept {
```

- **What:** What: orders this system before G (edge this -> G; a cycle is an error).
- **Low-level:** Low-level: stores G's erased thunk id, no verbs.
- **Cost:** Cost: O(1), no allocations.
- **Thread:** Thread: call while building the graph, never while it runs. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocations.
- **Source:** —
- **Since:** build 11300839

## `fn::Systems::Validate`

```cpp
bool Validate(char *err, size_t err_cap) const noexcept {
```

- **What:** What: validates order edges and reports cycles/duplicates/unknowns.
- **Low-level:** Low-level: Kahn over the explicit + conflict edges, no verbs.
- **Cost:** Cost: O(systems^2), no allocations.
- **Thread:** Thread: any; call before Run (Run re-checks without messages). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(systems^2), no allocations.
- **Source:** —
- **Since:** build 11300839

## `fn::Systems::Run`

```cpp
RunStats Run(dota::sys::RunCtx &rt) const noexcept {
```

- **What:** What: runs all waves (parallel intra-wave; one deterministic topo
- **Low-level:** Low-level: Jobs_ParallelFor fan-out (sequential fallback), one
- **Cost:** Cost: O(systems + orders), no allocations.
- **Thread:** Thread: the calling (game) thread; systems run on pool workers. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(systems + orders), no allocations.
- **Source:** —
- **Since:** build 11300839

## `fn::Systems::Describe`

```cpp
size_t Describe(char *out, size_t cap, const dota::sys::Registry *reg, const dota::sys::PollTracker *polls) const noexcept {
```

- **What:** What: dumps the graph (nodes, edges, waves) and poll counters as text.
- **Low-level:** Low-level: manual copy into the caller buffer, no verbs.
- **Cost:** Cost: O(systems^2 + polls), no allocations.
- **Thread:** Thread: any; call when no run is in flight (or accept a best-effort read). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(systems^2 + polls), no allocations.
- **Source:** —
- **Since:** build 11300839

## `fn::Systems`

```cpp
template <typename... Ss> Systems(Ss...) -> Systems<Ss...>;
```

- **What:** What: deduces Systems<Ss...> from System nodes (one graph object).
- **Low-level:** Low-level: class template argument deduction, no verbs.
- **Cost:** Cost: none (compile time).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none (compile time).
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).