# API: `sdk/include/fn/mem_class.hpp`

## `fn::mem::SiteHash`

```cpp
inline uint32_t SiteHash(const std::source_location &loc) noexcept {
```

- **What:** hash one allocation call site for the host leak ledger.
- **Low-level:** 
- **Cost:** one pass over the file-name string, heap-alloc paths only.
- **Thread:** any thread holding the caller location.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Heavy — one pass over the file-name string, heap-alloc paths only.
- **Source:** —
- **Since:** —

## `fn::mem::PluginAlloc`

```cpp
inline void *PluginAlloc(size_t size, size_t align, uint32_t file_hash, uint32_t line) noexcept {
```

- **What:** allocate `size` bytes for the plugin heap lifetime.
- **Low-level:** 
- **Cost:** one bridge call + one filename hash; counted in the module quota.
- **Thread:** any plugin thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bridge call + one filename hash; counted in the module quota.
- **Source:** —
- **Since:** —

## `fn::mem::PluginFree`

```cpp
inline void PluginFree(void *p) noexcept {
```

- **What:** free a plugin-heap allocation (size is re-read from the ledger).
- **Low-level:** 
- **Cost:** one bridge call + map erase under the host lock.
- **Thread:** any plugin thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bridge call + map erase under the host lock.
- **Source:** —
- **Since:** —

## `fn::mem::ArenaAllocTagged`

```cpp
inline void *ArenaAllocTagged(size_t size, size_t align, MemClass cls) noexcept {
```

- **What:** allocate `size` bytes on a bump arena tagged with `cls`.
- **Low-level:** 
- **Cost:** bump pointer under one host lock; no per-allocation record.
- **Thread:** game thread during the tick (workers use their scratch half).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread during the tick (workers use their scratch half).
- **Price:** Heavy — bump pointer under one host lock; no per-allocation record.
- **Source:** —
- **Since:** —

## `fn::mem::OwnerToken`

```cpp
inline uint64_t OwnerToken() noexcept {
```

- **What:** owning plugin token for every mem allocator below.
- **Low-level:** 
- **Cost:** one relaxed load, free.
- **Thread:** any plugin thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one relaxed load, free.
- **Source:** —
- **Since:** —

## `fn::mem::BasicHeap::Alloc`

```cpp
static void *Alloc(size_t size, size_t align, const std::source_location &loc = std::source_location::current()) noexcept {
```

- **What:** allocate `size` bytes, site captured from the caller.
- **Low-level:** 
- **Cost:** one bridge call + one filename hash; counted in the module quota.
- **Thread:** any plugin thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bridge call + one filename hash; counted in the module quota.
- **Source:** —
- **Since:** —

## `fn::mem::BasicHeap::AllocAt`

```cpp
template <uint32_t FileHash, uint32_t Line> static void *AllocAt(size_t size, size_t align) noexcept {
```

- **What:** allocate with a compile-time allocation site for the leak report.
- **Low-level:** 
- **Cost:** one bridge call; counted in the module quota.
- **Thread:** any plugin thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bridge call; counted in the module quota.
- **Source:** —
- **Since:** —

## `fn::mem::BasicHeap::Free`

```cpp
static void Free(void *p, size_t , size_t ) noexcept {
```

- **What:** free a BasicHeap block (size re-read from the host ledger).
- **Low-level:** 
- **Cost:** one bridge call + ledger erase.
- **Thread:** any plugin thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bridge call + ledger erase.
- **Source:** —
- **Since:** —

## `fn::mem::BasicHeap::Owner`

```cpp
static uint64_t Owner() noexcept { return OwnerToken(); }
```

- **What:** owning plugin token for quota attribution.
- **Low-level:** 
- **Cost:** one relaxed load, free.
- **Thread:** any plugin thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one relaxed load, free.
- **Source:** —
- **Since:** —

## `fn::mem::GuardedHeap::Alloc`

```cpp
static void *Alloc(size_t size, size_t align, const std::source_location &loc = std::source_location::current()) noexcept {
```

- **What:** allocate `size` bytes hugging a guard page, site from the caller.
- **Low-level:** 
- **Cost:** one VirtualAlloc span + ledger record (dev); one bridge call (release). Counted in the module quota on every path.
- **Thread:** any plugin thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Heavy — one VirtualAlloc span + ledger record (dev); one bridge call (release). Counted in the module quota on every path.
- **Source:** —
- **Since:** —

## `fn::mem::GuardedHeap::AllocAt`

```cpp
template <uint32_t FileHash, uint32_t Line> static void *AllocAt(size_t size, size_t align) noexcept {
```

- **What:** allocate with a compile-time allocation site for the leak report.
- **Low-level:** 
- **Cost:** one VirtualAlloc span + ledger record (dev); one bridge call (release).
- **Thread:** any plugin thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Heavy — one VirtualAlloc span + ledger record (dev); one bridge call (release).
- **Source:** —
- **Since:** —

## `fn::mem::GuardedHeap::Free`

```cpp
static void Free(void *p, size_t , size_t ) noexcept {
```

- **What:** free a guarded block (size re-read from the ledger).
- **Low-level:** 
- **Cost:** one bridge call + ledger erase.
- **Thread:** any plugin thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one bridge call + ledger erase.
- **Source:** —
- **Since:** —

## `fn::mem::GuardedHeap::Owner`

```cpp
static uint64_t Owner() noexcept { return OwnerToken(); }
```

- **What:** owning plugin token for quota attribution.
- **Low-level:** 
- **Cost:** one relaxed load, free.
- **Thread:** any plugin thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one relaxed load, free.
- **Source:** —
- **Since:** —

## `fn::mem::BasicArena::Alloc`

```cpp
static void *Alloc(size_t size, size_t align) noexcept {
```

- **What:** bump `size` bytes on the arena half tagged with the class.
- **Low-level:** 
- **Cost:** bump pointer under one host lock.
- **Thread:** game thread during the tick.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread during the tick.
- **Price:** bump pointer under one host lock.
- **Source:** —
- **Since:** —

## `fn::mem::BasicArena::Free`

```cpp
static void Free(void * , size_t , size_t ) noexcept {} static uint64_t Owner() noexcept { return OwnerToken(); }
```

- **What:** release an arena block (no-op; the flip/reset reclaims it).
- **Low-level:** 
- **Cost:** zero.
- **Thread:** any thread (nothing happens).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero.
- **Source:** —
- **Since:** —

## `fn::mem::Pool::Capacity`

```cpp
static constexpr size_t Capacity() noexcept { return N; }
```

- **What:** slot count (compile-time N).
- **Low-level:** 
- **Cost:** free.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** free.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).