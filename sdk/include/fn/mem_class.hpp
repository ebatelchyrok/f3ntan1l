#pragma once

// SAM-174 (B2-8): memory classes, the fn allocator concept and the named
// per-plugin allocators, plus a generation-checked fixed-size pool.
// Bump arenas ride Arena_AllocTagged (class travels in the verb args, so
// Mem_ClassStats sees a real Frame/Tick split); everything else rides the
// per-plugin quota heap (Mem_AllocTagged) and dies on unload, with the leak
// ledger keeping class + allocation site + owning module.
// Default Alloc paths capture their call site via std::source_location
// (a default argument, evaluated at the caller, no macro); AllocAt keeps
// the zero-runtime-cost consteval site for hot paths.
// NOTE: this header stays out of fn/fn.hpp on purpose: fn.hpp is tier T0
// (lean), and the fn-budget gate forbids a T0 header from pulling untiered
// or higher-tier headers (mem_class pulls slot_map, tier T1). Include
// <fn/mem_class.hpp> directly where the allocators are needed.

#include "dota/detail/abi_autogen.hpp"
#include "fn/hash.hpp"
#include "fn/mem_class_id.hpp"
#include "fn/option.hpp"
#include "fn/slot_map.hpp"

#include <cstddef>
#include <cstdint>
#include <new>
#include <source_location>
#include <type_traits>
#include <utility>

namespace fn {

// The plan-v3 name `fn::Allocator` is taken by the type-erased 16-byte POD
// in fn/mem.hpp, so the static shape check keeps its own Concept-suffixed
// name instead of colliding with it.
template <typename A>
concept AllocatorConcept = requires(size_t n, size_t al, void *p) {
  { A::Alloc(n, al) } -> std::same_as<void *>;
  { A::Free(p, n, al) } -> std::same_as<void>;
  { A::Owner() } -> std::same_as<uint64_t>;
};

namespace mem {

// What: hash one allocation call site for the host leak ledger.
// Low-level: FNV-1a over the caller file name (same function as dota::Hash).
// Cost: one pass over the file-name string, heap-alloc paths only.
// Thread: any thread holding the caller location.
inline uint32_t SiteHash(const std::source_location &loc) noexcept {
  const char *file = loc.file_name();
  if (file == nullptr)
    return 0;
  return Fnv1a32(std::string_view(file));
}

// What: allocate `size` bytes for the plugin heap lifetime.
// Low-level: Mem_AllocTagged(class=Plugin) when the table is bound; the
// site defaults to the caller (source_location, no macro).
// Cost: one bridge call + one filename hash; counted in the module quota.
// Thread: any plugin thread.
inline void *PluginAlloc(size_t size, size_t align, uint32_t file_hash,
                         uint32_t line) noexcept {
  const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
  if (api != nullptr && api->Mem_AllocTagged != nullptr) {
    return api->Mem_AllocTagged(size, align,
                                static_cast<uint8_t>(MemClass::Plugin),
                                file_hash, line);
  }
  return nullptr;
}

// What: free a plugin-heap allocation (size is re-read from the ledger).
// Low-level: Mem_Free (host looks the record up, no caller header needed).
// Cost: one bridge call + map erase under the host lock.
// Thread: any plugin thread.
inline void PluginFree(void *p) noexcept {
  const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
  if (api != nullptr && api->Mem_Free != nullptr) {
    api->Mem_Free(p);
  }
}

// What: allocate `size` bytes on a bump arena tagged with `cls`.
// Low-level: Arena_AllocTagged (double-buffered halves, no heap traffic).
// Cost: bump pointer under one host lock; no per-allocation record.
// Thread: game thread during the tick (workers use their scratch half).
inline void *ArenaAllocTagged(size_t size, size_t align,
                              MemClass cls) noexcept {
  const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
  if (api != nullptr && api->Arena_AllocTagged != nullptr) {
    return api->Arena_AllocTagged(size, align, static_cast<uint8_t>(cls));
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

// What: one heap policy for every whole-lifetime class (Plugin, Match).
// Low-level: Mem_AllocTagged with the template class + caller site.
// Cost: one bridge call per op; ledger keeps class + site + owner.
// Thread: any plugin thread.
template <MemClass C> struct BasicHeap {
  static constexpr MemClass kClass = C;
  // What: allocate `size` bytes, site captured from the caller.
  // Low-level: Mem_AllocTagged; the source_location default argument is
  // evaluated at the caller, so file/line name this call, no macro.
  // Cost: one bridge call + one filename hash; counted in the module quota.
  // Thread: any plugin thread.
  static void *Alloc(size_t size, size_t align,
                     const std::source_location &loc =
                         std::source_location::current()) noexcept {
    const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
    if (api != nullptr && api->Mem_AllocTagged != nullptr) {
      return api->Mem_AllocTagged(size, align, static_cast<uint8_t>(C),
                                  SiteHash(loc), loc.line());
    }
    return nullptr;
  }
  // What: allocate with a compile-time allocation site for the leak report.
  // Low-level: Mem_AllocTagged; call as AllocAt<dota::Hash(__FILE__),
  // __LINE__>: the hash is consteval, zero runtime hashing on hot paths.
  // Cost: one bridge call; counted in the module quota.
  // Thread: any plugin thread.
  template <uint32_t FileHash, uint32_t Line>
  static void *AllocAt(size_t size, size_t align) noexcept {
    const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
    if (api != nullptr && api->Mem_AllocTagged != nullptr) {
      return api->Mem_AllocTagged(size, align, static_cast<uint8_t>(C),
                                  FileHash, Line);
    }
    return nullptr;
  }
  // What: free a BasicHeap block (size re-read from the host ledger).
  // Low-level: Mem_Free (routes guarded blocks to their own span too).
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

// What: per-plugin heap (lives until Free or unload sweep).
// Low-level: BasicHeap<Plugin> (Mem_AllocTagged / Mem_Free above).
// Cost: one bridge call per op; ledger keeps class + site + owner.
// Thread: any plugin thread.
using PluginHeap = BasicHeap<MemClass::Plugin>;

// What: match-lifetime heap (freed explicitly at match end or on unload).
// Low-level: BasicHeap<Match> (Mem_AllocTagged / Mem_Free above).
// Cost: one bridge call per op; ledger keeps class + site + owner.
// Thread: any plugin thread.
using MatchArena = BasicHeap<MemClass::Match>;

// What: one bump-arena policy per transient class (Tick, Frame).
// Low-level: Arena_AllocTagged with the template class; Free is a no-op.
// Cost: bump pointer; zero heap traffic; counted in Mem_ClassStats.
// Thread: game thread during the tick (workers use their scratch half).
template <MemClass C> struct BasicArena {
  static constexpr MemClass kClass = C;
  // What: bump `size` bytes on the arena half tagged with the class.
  // Low-level: Arena_AllocTagged.
  // Cost: bump pointer under one host lock.
  // Thread: game thread during the tick.
  static void *Alloc(size_t size, size_t align) noexcept {
    return ArenaAllocTagged(size, align, C);
  }
  // What: release an arena block (no-op; the flip/reset reclaims it).
  // Low-level: none, documents the bump lifetime in the type.
  // Cost: zero.
  // Thread: any thread (nothing happens).
  static void Free(void * /*p*/, size_t /*size*/, size_t /*align*/) noexcept {}
  // What: owning plugin token for quota attribution.
  // Low-level: g_PluginOwnerToken, no bridge call.
  // Cost: one relaxed load, free.
  // Thread: any plugin thread.
  static uint64_t Owner() noexcept { return OwnerToken(); }
};

// What: one-tick scratch (dies at the tick end, never freed manually).
// Low-level: BasicArena<Tick> (Arena_AllocTagged, class Tick).
// Cost: bump pointer; zero heap traffic.
// Thread: game thread during the tick.
using TickArena = BasicArena<MemClass::Tick>;

// What: one-frame scratch (dies at the frame end, never freed manually).
// Low-level: BasicArena<Frame> (Arena_AllocTagged, class Frame).
// Cost: bump pointer; zero heap traffic.
// Thread: render thread during the frame.
using FrameArena = BasicArena<MemClass::Frame>;

static_assert(AllocatorConcept<PluginHeap>, "PluginHeap must be an fn allocator");
static_assert(AllocatorConcept<TickArena>, "TickArena must be an fn allocator");
static_assert(AllocatorConcept<FrameArena>, "FrameArena must be an fn allocator");
static_assert(AllocatorConcept<MatchArena>, "MatchArena must be an fn allocator");

// What: overwrite `n` bytes with a debug pattern (use-after-free trap).
// Low-level: plain byte loop, no CRT, no bridge call.
// Cost: one pass over the block; called only on debug free paths.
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
// Cost: O(1) insert/erase/get; debug Erase wipes the slot with kFreedPattern.
// Thread: confine to one thread (no atomics, like SlotMap).
template <typename T, size_t N> class Pool {
  static_assert(N > 0, "fn::Pool capacity must be > 0");
  static_assert(N <= 0xFFFFFFFFu, "fn::Pool index must fit in 32 bits");

public:
  struct Tag {};
  using HandleT = ::fn::Handle<Tag>;
  // What: weak view of a pool slot (never frees, only observes).
  // Low-level: wraps one generational handle; a distinct type so a strong
  // handle never silently passes where only observation is meant.
  // Cost: one handle copy.
  // Thread: owning thread only.
  struct WeakRef {
    HandleT h{};
    constexpr WeakRef() noexcept = default;
    // Implicit on purpose: observing a live handle needs no ceremony.
    constexpr WeakRef(HandleT v) noexcept : h(v) {}
  };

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
  // What: destroy the object and recycle the handle generation.
  // Low-level: dtor + (debug only) kFreedPattern wipe; stale handles fail Get.
  // Cost: O(1) + debug-only one wipe pass over sizeof(T).
  // Thread: owning thread only.
  bool Erase(HandleT h) noexcept(std::is_nothrow_destructible_v<T>) {
    if (Stale(h)) {
      return false;
    }
    At(h.index)->~T();
#ifndef NDEBUG
    Wipe(At(h.index), kFreedPattern, sizeof(T));
#endif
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
  // What: resolve a weak handle to a live object, empty when stale.
  // Low-level: index + generation compare on the wrapped handle, no lookup.
  // Cost: O(1), branch-predictable on live handles.
  // Thread: owning thread only.
  Option<T *> Get(WeakRef w) noexcept { return Get(w.h); }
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
  // What: resolve a weak handle without mutable access, empty when stale.
  // Low-level: index + generation compare on the wrapped handle, no lookup.
  // Cost: O(1), branch-predictable on live handles.
  // Thread: owning thread only.
  Option<const T *> Get(WeakRef w) const noexcept { return Get(w.h); }
  // What: true when the handle still names its live object.
  // Low-level: index + generation compare, no lookup.
  // Cost: O(1).
  // Thread: owning thread only.
  bool Contains(HandleT h) const noexcept { return !Stale(h); }
  // What: true when the weak handle still names its live object.
  // Low-level: index + generation compare on the wrapped handle, no lookup.
  // Cost: O(1).
  // Thread: owning thread only.
  bool Contains(WeakRef w) const noexcept { return !Stale(w.h); }
  // What: destroy all live objects and recycle their generations.
  // Low-level: dtors + (debug only) wipes, generations advance past old handles.
  // Cost: O(N).
  // Thread: owning thread only.
  void Clear() noexcept(std::is_nothrow_destructible_v<T>) {
    for (size_t i = 0; i < N; ++i) {
      if (!live_[i]) {
        continue;
      }
      At(i)->~T();
#ifndef NDEBUG
      Wipe(At(i), kFreedPattern, sizeof(T));
#endif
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
    return reinterpret_cast<T *>(slots_[i].mem);
  }
  // What: slot address without any validity check (callers check first).
  // Low-level: raw reinterpret of inline storage.
  // Cost: free.
  // Thread: owning thread only.
  const T *At(size_t i) const noexcept {
    return reinterpret_cast<const T *>(slots_[i].mem);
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

// Plan-v3 short spellings for the per-plugin allocators: containers name
// these, so `fn::Vec<T, fn::TickArena>` reads without the mem:: prefix.
// No FrameArena alias here: fn::FrameArena already names the bump-span
// helper in fn/frame_arena.hpp, and a second meaning would collide.
using mem::MatchArena;
using mem::PluginHeap;
using mem::TickArena;
template <typename T, size_t N> using Pool = mem::Pool<T, N>;

} // namespace fn
