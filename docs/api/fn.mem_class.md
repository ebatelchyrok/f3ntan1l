# API: `sdk/include/fn/mem_class.hpp`

## `fn::mem::SiteHash`

```cpp
inline uint32_t SiteHash(const std::source_location &loc) noexcept {
```

- **What:** What: hash one allocation call site for the host leak ledger.
- **Low-level:** Low-level: FNV-1a over the caller file name (same function as dota::Hash).
- **Cost:** Cost: one pass over the file-name string, heap-alloc paths only.
- **Thread:** Thread: any thread holding the caller location. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one pass over the file-name string, heap-alloc paths only.
- **Source:** —
- **Since:** build 11300839

## `fn::mem::PluginAlloc`

```cpp
inline void *PluginAlloc(size_t size, size_t align, uint32_t file_hash, uint32_t line) noexcept {
```

- **What:** What: allocate `size` bytes for the plugin heap lifetime.
- **Low-level:** Low-level: Mem_AllocTagged(class=Plugin) when the table is bound; the
- **Cost:** Cost: one bridge call + one filename hash; counted in the module quota.
- **Thread:** Thread: any plugin thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bridge call + one filename hash; counted in the module quota.
- **Source:** —
- **Since:** build 11300839

## `fn::mem::PluginFree`

```cpp
inline void PluginFree(void *p) noexcept {
```

- **What:** What: free a plugin-heap allocation (size is re-read from the ledger).
- **Low-level:** Low-level: Mem_Free (host looks the record up, no caller header needed).
- **Cost:** Cost: one bridge call + map erase under the host lock.
- **Thread:** Thread: any plugin thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bridge call + map erase under the host lock.
- **Source:** —
- **Since:** build 11300839

## `fn::mem::ArenaAllocTagged`

```cpp
inline void *ArenaAllocTagged(size_t size, size_t align, MemClass cls) noexcept {
```

- **What:** What: allocate `size` bytes on a bump arena tagged with `cls`.
- **Low-level:** Low-level: Arena_AllocTagged (double-buffered halves, no heap traffic).
- **Cost:** Cost: bump pointer under one host lock; no per-allocation record.
- **Thread:** Thread: game thread during the tick (workers use their scratch half). Thread level: Game Phase: game thread during the tick (workers use their scratch half).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread during the tick (workers use their scratch half).
- **Price:** bump pointer under one host lock; no per-allocation record.
- **Source:** —
- **Since:** build 11300839

## `fn::mem::OwnerToken`

```cpp
inline uint64_t OwnerToken() noexcept {
```

- **What:** What: owning plugin token for every mem allocator below.
- **Low-level:** What: owning plugin token for every mem allocator below. Low-level: reads dota::detail::g_PluginOwnerToken, no bridge call.
- **Cost:** Cost: one relaxed load, free.
- **Thread:** Thread: any plugin thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one relaxed load, free.
- **Source:** —
- **Since:** build 11300839

## `fn::mem::BasicHeap::Alloc`

```cpp
static void *Alloc(size_t size, size_t align, const std::source_location &loc = std::source_location::current()) noexcept {
```

- **What:** What: allocate `size` bytes, site captured from the caller.
- **Low-level:** Low-level: Mem_AllocTagged; the source_location default argument is
- **Cost:** Cost: one bridge call + one filename hash; counted in the module quota.
- **Thread:** Thread: any plugin thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bridge call + one filename hash; counted in the module quota.
- **Source:** —
- **Since:** build 11300839

## `fn::mem::BasicHeap::AllocAt`

```cpp
template <uint32_t FileHash, uint32_t Line> static void *AllocAt(size_t size, size_t align) noexcept {
```

- **What:** What: allocate with a compile-time allocation site for the leak report.
- **Low-level:** Low-level: Mem_AllocTagged; call as AllocAt<dota::Hash(__FILE__),
- **Cost:** Cost: one bridge call; counted in the module quota.
- **Thread:** Thread: any plugin thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bridge call; counted in the module quota.
- **Source:** —
- **Since:** build 11300839

## `fn::mem::BasicHeap::Free`

```cpp
static void Free(void *p, size_t , size_t ) noexcept {
```

- **What:** What: free a BasicHeap block (size re-read from the host ledger).
- **Low-level:** Low-level: Mem_Free (routes guarded blocks to their own span too).
- **Cost:** Cost: one bridge call + ledger erase.
- **Thread:** Thread: any plugin thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bridge call + ledger erase.
- **Source:** —
- **Since:** build 11300839

## `fn::mem::BasicHeap::Owner`

```cpp
static uint64_t Owner() noexcept { return OwnerToken(); }
```

- **What:** What: owning plugin token for quota attribution.
- **Low-level:** Low-level: g_PluginOwnerToken, no bridge call.
- **Cost:** Cost: one relaxed load, free.
- **Thread:** Thread: any plugin thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one relaxed load, free.
- **Source:** —
- **Since:** build 11300839

## `fn::mem::GuardedHeap::Alloc`

```cpp
static void *Alloc(size_t size, size_t align, const std::source_location &loc = std::source_location::current()) noexcept {
```

- **What:** What: allocate `size` bytes hugging a guard page, site from the caller.
- **Low-level:** Low-level: Mem_AllocGuardedAt in dev; tagged heap in release.
- **Cost:** Cost: one VirtualAlloc span + ledger record (dev); one bridge call
- **Thread:** Thread: any plugin thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one VirtualAlloc span + ledger record (dev); one bridge call
- **Source:** —
- **Since:** build 11300839

## `fn::mem::GuardedHeap::AllocAt`

```cpp
template <uint32_t FileHash, uint32_t Line> static void *AllocAt(size_t size, size_t align) noexcept {
```

- **What:** What: allocate with a compile-time allocation site for the leak report.
- **Low-level:** Low-level: Mem_AllocGuardedAt in dev; tagged heap in release. Call as
- **Cost:** Cost: one VirtualAlloc span + ledger record (dev); one bridge call
- **Thread:** Thread: any plugin thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one VirtualAlloc span + ledger record (dev); one bridge call
- **Source:** —
- **Since:** build 11300839

## `fn::mem::GuardedHeap::Free`

```cpp
static void Free(void *p, size_t , size_t ) noexcept {
```

- **What:** What: free a guarded block (size re-read from the ledger).
- **Low-level:** Low-level: Mem_Free (cross-guarded: the ledger owns the span release).
- **Cost:** Cost: one bridge call + ledger erase.
- **Thread:** Thread: any plugin thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bridge call + ledger erase.
- **Source:** —
- **Since:** build 11300839

## `fn::mem::GuardedHeap::Owner`

```cpp
static uint64_t Owner() noexcept { return OwnerToken(); }
```

- **What:** What: owning plugin token for quota attribution.
- **Low-level:** Low-level: g_PluginOwnerToken, no bridge call.
- **Cost:** Cost: one relaxed load, free.
- **Thread:** Thread: any plugin thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one relaxed load, free.
- **Source:** —
- **Since:** build 11300839

## `fn::mem::BasicArena::Alloc`

```cpp
static void *Alloc(size_t size, size_t align) noexcept {
```

- **What:** What: bump `size` bytes on the arena half tagged with the class.
- **Low-level:** Low-level: Arena_AllocTagged.
- **Cost:** Cost: bump pointer under one host lock.
- **Thread:** Thread: game thread during the tick. Thread level: Game Phase: game thread during the tick.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread during the tick.
- **Price:** bump pointer under one host lock.
- **Source:** —
- **Since:** build 11300839

## `fn::mem::BasicArena::Free`

```cpp
static void Free(void * , size_t , size_t ) noexcept {} static uint64_t Owner() noexcept { return OwnerToken(); }
```

- **What:** What: release an arena block (no-op; the flip/reset reclaims it).
- **Low-level:** Low-level: none, documents the bump lifetime in the type.
- **Cost:** Cost: zero.
- **Thread:** Thread: any thread (nothing happens). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero.
- **Source:** —
- **Since:** build 11300839

## `fn::mem::Pool::Capacity`

```cpp
static constexpr size_t Capacity() noexcept { return N; }
```

- **What:** What: slot count (compile-time N).
- **Low-level:** Low-level: constant.
- **Cost:** Cost: free.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** free.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).