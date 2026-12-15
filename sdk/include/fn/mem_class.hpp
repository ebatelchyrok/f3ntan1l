#pragma once

// SAM-174 (B2-8): memory classes, the fn::Allocator concept and the named
// per-plugin allocators, plus a generation-checked fixed-size pool.
// Containers take one of these as their policy; everything except the two
// bump arenas rides the per-plugin quota heap (Mem_AllocTagged) and dies on
// unload, with the leak ledger keeping class + allocation site.

#include "dota/detail/abi_autogen.hpp"
#include "dota/mem_abi.hpp"
#include "fn/option.hpp"
#include "fn/slot_map.hpp"

#include <cstddef>
#include <cstdint>
#include <new>
#include <type_traits>
#include <utility>

namespace fn {

// F-02 allocator concept: stateless type with sized Alloc/Free and an Owner.
template <typename A>
concept AllocatorConcept = requires(size_t n, size_t al, void *p) {
  { A::Alloc(n, al) } -> std::same_as<void *>;
  { A::Free(p, n, al) } -> std::same_as<void>;
  { A::Owner() } -> std::same_as<uint64_t>;
};

namespace mem {

// What: allocate `size` bytes for the plugin heap lifetime.
// Low-level: Mem_AllocTagged(class=Plugin) when the table is bound.
// Cost: one bridge call; counted in the module quota.
// Thread: any plugin thread.
inline void *PluginAlloc(size_t size, size_t align, uint32_t file_hash,
                         uint32_t line) noexcept {
  const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
  if (api != nullptr && api->Mem_AllocTagged != nullptr) {
    return api->Mem_AllocTagged(size, align,
                                static_cast<uint8_t>(::dota::MemClass::Plugin),
                                file_hash, line);
  }
  return nullptr;
}

// What: free a PluginHeap allocation (size is re-read from the ledger).
// Low-level: Mem_Free (host looks the record up, no caller header needed).
// Cost: one bridge call + map erase under the host lock.
// Thread: any plugin thread.
inline void PluginFree(void *p) noexcept {
  const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
  if (api != nullptr && api->Mem_Free != nullptr) {
    api->Mem_Free(p);
  }
}

// What: allocate `size` bytes on the tick bump arena.
// Low-level: Arena_Alloc (double-buffered halves, no heap traffic).
// Cost: bump pointer under one host lock; no per-allocation record.
// Thread: game thread during the tick (workers use their scratch half).
inline void *TickAlloc(size_t size, size_t align) noexcept {
  const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
  if (api != nullptr && api->Arena_Alloc != nullptr) {
    return api->Arena_Alloc(size, align);
  }
  return nullptr;
}

// What: owning plugin token for every mem allocator below.
// Low-level: reads dota::detail::g_PluginOwnerToken, no bridge call.
// Cost: one relaxed load, free.
// Thread: any plugin thread.
inline uint64_t OwnerToken() noexcept {
  return ::dota::detail::g_PluginOwnerToken;
}

// What: per-plugin heap (lives until Free or unload sweep).
// Low-level: Mem_AllocTagged / Mem_Free above.
// Cost: one bridge call per op; ledger keeps class + site.
// Thread: any plugin thread.
struct PluginHeap {
  static constexpr ::dota::MemClass kClass = ::dota::MemClass::Plugin;
  // What: allocate `size` bytes without an allocation site.
  // Low-level: Mem_AllocTagged with file_hash=0, line=0.
  // Cost: one bridge call; counted in the module quota.
  // Thread: any plugin thread.
  static void *Alloc(size_t size, size_t align) noexcept {
    return PluginAlloc(size, align, 0, 0);
  }
  // What: allocate with a compile-time allocation site for the leak report.
  // Low-level: Mem_AllocTagged; call as AllocAt<dota::Hash(__FILE__), __LINE__>.
  // Cost: one bridge call; the hash is consteval, zero runtime hashing.
  // Thread: any plugin thread.
  template <uint32_t FileHash, uint32_t Line>
  static void *AllocAt(size_t size, size_t align) noexcept {
    return PluginAlloc(size, align, FileHash, Line);
  }
  // What: free a PluginHeap block (size re-read from the host ledger).
  // Low-level: Mem_Free.
  // Cost: one bridge call + ledger erase.
  // Thread: any plugin thread.
  static void Free(void *p, size_t /*size*/, size_t /*align*/) noexcept {
    PluginFree(p);
  }
  // What: owning plugin token for quota attribution.
  // Low-level: g_PluginOwnerToken, no bridge call.
  // Cost: one relaxed load, free.
  // Thread: any plugin thread.
  static uint64_t Owner() noexcept { return OwnerToken(); }
};

// What: one-tick scratch (dies at the tick end, never freed manually).
// Low-level: Arena_Alloc bump; Free is a no-op by construction.
// Cost: bump pointer; zero heap traffic.
// Thread: game thread during the tick.
struct TickArena {
  static constexpr ::dota::MemClass kClass = ::dota::MemClass::Tick;
  // What: bump `size` bytes on the tick half.
  // Low-level: Arena_Alloc.
  // Cost: bump pointer under one host lock.
  // Thread: game thread during the tick.
  static void *Alloc(size_t size, size_t align) noexcept {
    return TickAlloc(size, align);
  }
  // What: release a tick block (no-op; the tick reset reclaims it).
  // Low-level: none, documents the bump lifetime in the type.
  // Cost: zero.
  // Thread: game thread during the tick.
  static void Free(void * /*p*/, size_t /*size*/, size_t /*align*/) noexcept {}
  // What: owning plugin token for quota attribution.
  // Low-level: g_PluginOwnerToken, no bridge call.
  // Cost: one relaxed load, free.
  // Thread: any plugin thread.
  static uint64_t Owner() noexcept { return OwnerToken(); }
};

// What: one-frame scratch (dies at the frame end, never freed manually).
// Low-level: Arena_Alloc bump; Free is a no-op by construction.
// Cost: bump pointer; zero heap traffic.
// Thread: render thread during the frame.
struct FrameArena {
  static constexpr ::dota::MemClass kClass = ::dota::MemClass::Frame;
  // What: bump `size` bytes on the frame half.
  // Low-level: Arena_Alloc.
  // Cost: bump pointer under one host lock.
  // Thread: render thread during the frame.
  static void *Alloc(size_t size, size_t align) noexcept {
    return TickAlloc(size, align);
  }
  // What: release a frame block (no-op; the frame reset reclaims it).
  // Low-level: none, documents the bump lifetime in the type.
  // Cost: zero.
  // Thread: render thread during the frame.
  static void Free(void * /*p*/, size_t /*size*/, size_t /*align*/) noexcept {}
  // What: owning plugin token for quota attribution.
  // Low-level: g_PluginOwnerToken, no bridge call.
  // Cost: one relaxed load, free.
  // Thread: any plugin thread.
  static uint64_t Owner() noexcept { return OwnerToken(); }
};

// What: match-lifetime heap (freed explicitly at match end or on unload).
// Low-level: Mem_AllocTagged(class=Match) / Mem_Free.
// Cost: one bridge call per op; ledger keeps class + site.
// Thread: any plugin thread.
struct MatchArena {
  static constexpr ::dota::MemClass kClass = ::dota::MemClass::Match;
  // What: allocate `size` bytes without an allocation site.
  // Low-level: Mem_AllocTagged with file_hash=0, line=0.
  // Cost: one bridge call; counted in the module quota.
  // Thread: any plugin thread.
  static void *Alloc(size_t size, size_t align) noexcept {
    const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
    if (api != nullptr && api->Mem_AllocTagged != nullptr) {
      return api->Mem_AllocTagged(size, align,
                                  static_cast<uint8_t>(kClass), 0, 0);
    }
    return nullptr;
  }
  // What: free a MatchArena block (size re-read from the host ledger).
  // Low-level: Mem_Free.
  // Cost: one bridge call + ledger erase.
  // Thread: any plugin thread.
  static void Free(void *p, size_t /*size*/, size_t /*align*/) noexcept {
    PluginFree(p);
  }
  // What: owning plugin token for quota attribution.
  // Low-level: g_PluginOwnerToken, no bridge call.
  // Cost: one relaxed load, free.
  // Thread: any plugin thread.
  static uint64_t Owner() noexcept { return OwnerToken(); }
};

static_assert(AllocatorConcept<PluginHeap>, "PluginHeap must be an fn allocator");
static_assert(AllocatorConcept<TickArena>, "TickArena must be an fn allocator");
static_assert(AllocatorConcept<FrameArena>, "FrameArena must be an fn allocator");
static_assert(AllocatorConcept<MatchArena>, "MatchArena must be an fn allocator");

// What: overwrite `n` bytes with a debug pattern (use-after-free trap).
// Low-level: plain byte loop, no CRT, no bridge call.
// Cost: one pass over the block; called only on free paths.
// Thread: any thread holding the block.
inline void *Wipe(void *dst, uint8_t pattern, size_t n) noexcept {
  auto *b = static_cast<uint8_t *>(dst);
  for (size_t i = 0; i < n; ++i) {
    b[i] = pattern;
  }
  return dst;
}

// Freed-slot pattern: reading a wiped slot traps on uninitialized use.
inline constexpr uint8_t kFreedPattern = 0xDD;

// What: fixed-capacity pool with SlotMap-style generations.
// Low-level: inline slots, free list, no heap, no exceptions.
// Cost: O(1) insert/erase/get; Erase wipes the slot with kFreedPattern.
// Thread: confine to one thread (no atomics, like SlotMap).
template <typename T, size_t N> class Pool {
  static_assert(N > 0, "fn::Pool capacity must be > 0");
  static_assert(N <= 0xFFFFFFFFu, "fn::Pool index must fit in 32 bits");

public:
  struct Tag {};
  using HandleT = ::fn::Handle<Tag>;
  using WeakRef = ::fn::Handle<Tag>;

  // What: build the free list (LIFO, slot N-1 first).
  // Low-level: index fill, no allocation.
  // Cost: O(N) once.
  // Thread: constructing thread.
  Pool() noexcept {
    for (size_t i = 0; i < N; ++i) {
      free_[i] = static_cast<uint32_t>(N - 1 - i);
    }
  }
  // What: destroy live objects (Pool is not copyable, not movable).
  // Low-level: Clear without wipe elision.
  // Cost: O(live).
  // Thread: owning thread only.
  ~Pool() noexcept { Clear(); }
  Pool(const Pool &) = delete;
  Pool &operator=(const Pool &) = delete;

  // What: build a T in a free slot and hand out a generational handle.
  // Low-level: placement new into the free-list head slot.
  // Cost: O(1); null Option when full or T is not nothrow-constructible.
  // Thread: owning thread only.
  template <typename... Args>
  Option<HandleT> Emplace(Args &&...args) noexcept(
      std::is_nothrow_constructible_v<T, Args &&...>) {
    static_assert(std::is_nothrow_constructible_v<T, Args &&...>,
                  "fn::Pool::Emplace requires a nothrow-constructible T");
    if (Full()) {
      return Option<HandleT>{};
    }
    const uint32_t i = free_[--nfree_];
    T *slot = At(i);
    ::new (static_cast<void *>(slot)) T(std::forward<Args>(args)...);
    live_[i] = true;
    ++count_;
    return Option<HandleT>{HandleT{i, gen_[i]}};
  }
  // What: destroy the object, wipe the slot, recycle the handle generation.
  // Low-level: dtor + kFreedPattern wipe; stale handles keep failing Get.
  // Cost: O(1) + one wipe pass over sizeof(T).
  // Thread: owning thread only.
  bool Erase(HandleT h) noexcept(std::is_nothrow_destructible_v<T>) {
    if (Stale(h)) {
      return false;
    }
    At(h.index)->~T();
    Wipe(At(h.index), kFreedPattern, sizeof(T));
    live_[h.index] = false;
    if (++gen_[h.index] == 0) {
      ++gen_[h.index];
    }
    free_[nfree_++] = h.index;
    --count_;
    return true;
  }
  // What: resolve a handle to a live object, empty when stale.
  // Low-level: index + generation compare, no lookup.
  // Cost: O(1), branch-predictable on live handles.
  // Thread: owning thread only.
  Option<T *> Get(HandleT h) noexcept {
    if (Stale(h)) {
      return Option<T *>{};
    }
    return Option<T *>{At(h.index)};
  }
  // What: resolve a handle without mutable access, empty when stale.
  // Low-level: index + generation compare, no lookup.
  // Cost: O(1), branch-predictable on live handles.
  // Thread: owning thread only.
  Option<const T *> Get(HandleT h) const noexcept {
    if (Stale(h)) {
      return Option<const T *>{};
    }
    return Option<const T *>{At(h.index)};
  }
  // What: true when the handle still names its live object.
  // Low-level: index + generation compare, no lookup.
  // Cost: O(1).
  // Thread: owning thread only.
  bool Contains(HandleT h) const noexcept { return !Stale(h); }
  // What: destroy all live objects and wipe their slots.
  // Low-level: dtors + wipes, generations advance past every old handle.
  // Cost: O(N).
  // Thread: owning thread only.
  void Clear() noexcept(std::is_nothrow_destructible_v<T>) {
    for (size_t i = 0; i < N; ++i) {
      if (!live_[i]) {
        continue;
      }
      At(i)->~T();
      Wipe(At(i), kFreedPattern, sizeof(T));
      live_[i] = false;
      if (++gen_[static_cast<uint32_t>(i)] == 0) {
        ++gen_[static_cast<uint32_t>(i)];
      }
      free_[nfree_++] = static_cast<uint32_t>(i);
    }
    count_ = 0;
  }
  // What: number of live objects.
  // Low-level: cached counter, no scan.
  // Cost: free.
  // Thread: owning thread only.
  constexpr size_t Size() const noexcept { return count_; }
  // What: true when no object is live.
  // Low-level: cached counter, no scan.
  // Cost: free.
  // Thread: owning thread only.
  constexpr bool Empty() const noexcept { return count_ == 0; }
  // What: true when every slot is live.
  // Low-level: cached counter, no scan.
  // Cost: free.
  // Thread: owning thread only.
  constexpr bool Full() const noexcept { return count_ == N; }
  // What: slot count (compile-time N).
  // Low-level: constant.
  // Cost: free.
  // Thread: any thread.
  static constexpr size_t Capacity() noexcept { return N; }

private:
  struct Slot {
    alignas(T) unsigned char mem[sizeof(T)]{};
  };
  // What: slot address without any validity check (callers check first).
  // Low-level: raw reinterpret of inline storage.
  // Cost: free.
  // Thread: owning thread only.
  T *At(size_t i) noexcept {
    return reinterpret_cast<T *>(slots_ + i * sizeof(Slot));
  }
  // What: slot address without any validity check (callers check first).
  // Low-level: raw reinterpret of inline storage.
  // Cost: free.
  // Thread: owning thread only.
  const T *At(size_t i) const noexcept {
    return reinterpret_cast<const T *>(slots_ + i * sizeof(Slot));
  }
  // What: true when the handle is dead (bad index, free slot, old gen).
  // Low-level: three integer compares.
  // Cost: free.
  // Thread: owning thread only.
  bool Stale(HandleT h) const noexcept {
    return !h.Valid() || h.index >= N || !live_[h.index] ||
           gen_[h.index] != h.gen;
  }

  Slot slots_[N]{};
  uint32_t gen_[N]{};
  bool live_[N]{};
  uint32_t free_[N]{};
  size_t nfree_ = N;
  size_t count_ = 0;
};

} // namespace mem
} // namespace fn
