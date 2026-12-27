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
// Unit: —
// Thread level: Any
// Phase: —
// Price: Heavy — one pass over the file-name string, heap-alloc paths only.
// Source: —
// Since: —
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
// Unit: —
// Thread level: Any
// Phase: —
// Price: one bridge call + one filename hash; counted in the module quota.
// Source: —
// Since: —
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
// Unit: —
// Thread level: Any
// Phase: —
// Price: one bridge call + map erase under the host lock.
// Source: —
// Since: —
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
// Unit: —
// Thread level: Game
// Phase: game thread during the tick (workers use their scratch half).
// Price: Heavy — bump pointer under one host lock; no per-allocation record.
// Source: —
// Since: —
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
// Unit: —
// Thread level: Any
// Phase: —
// Price: one relaxed load, free.
// Source: —
// Since: —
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
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: one bridge call + one filename hash; counted in the module quota.
  // Source: —
  // Since: —
  static void *Alloc(size_t size, size_t align,
                     const std::source_location &loc =
                         std::source_location::current()) noexcept {
    const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
    if (api != nullptr && api->Mem_AllocTagged != nullptr) {
#if !defined(NDEBUG)
      // Dev: the default plugin heap hugs a guard page (F-02); the tagged
      // heap stays the fallback (class/site/quota intact on old hosts).
      if constexpr (C == MemClass::Plugin) {
        if (api->Mem_AllocGuardedAt != nullptr) {
          return api->Mem_AllocGuardedAt(size, align, SiteHash(loc),
                                         loc.line());
        }
      }
#endif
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
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: one bridge call; counted in the module quota.
  // Source: —
  // Since: —
  template <uint32_t FileHash, uint32_t Line>
  static void *AllocAt(size_t size, size_t align) noexcept {
    const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
    if (api != nullptr && api->Mem_AllocTagged != nullptr) {
#if !defined(NDEBUG)
      // Dev: same guard-page routing as Alloc above (F-02).
      if constexpr (C == MemClass::Plugin) {
        if (api->Mem_AllocGuardedAt != nullptr) {
          return api->Mem_AllocGuardedAt(size, align, FileHash, Line);
        }
      }
#endif
      return api->Mem_AllocTagged(size, align, static_cast<uint8_t>(C),
                                  FileHash, Line);
    }
    return nullptr;
  }
  // What: free a BasicHeap block (size re-read from the host ledger).
  // Low-level: Mem_Free (routes guarded blocks to their own span too).
  // Cost: one bridge call + ledger erase.
  // Thread: any plugin thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: one bridge call + ledger erase.
  // Source: —
  // Since: —
  static void Free(void *p, size_t /*size*/, size_t /*align*/) noexcept {
    PluginFree(p);
  }
  // What: owning plugin token for quota attribution.
  // Low-level: g_PluginOwnerToken, no bridge call.
  // Cost: one relaxed load, free.
  // Thread: any plugin thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: one relaxed load, free.
  // Source: —
  // Since: —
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

// What: background-job heap (dies with the job or on unload).
// Low-level: BasicHeap<Task> (Mem_AllocTagged / Mem_Free above).
// Heap-backed: no per-task bump arena exists yet, the class tag still lands
// in Mem_ClassStats and the leak ledger.
// Cost: one bridge call per op; ledger keeps class + site + owner.
// Thread: any plugin thread.
using TaskHeap = BasicHeap<MemClass::Task>;

// What: world-branch computation heap (dropped with the branch or on unload).
// Low-level: BasicHeap<Branch> (Mem_AllocTagged / Mem_Free above).
// Heap-backed like TaskHeap above (bump halves cover Frame/Tick only).
// Cost: one bridge call per op; ledger keeps class + site + owner.
// Thread: any plugin thread.
using BranchHeap = BasicHeap<MemClass::Branch>;

// What: overlay-window heap (explicitly freed or on unload).
// Low-level: BasicHeap<Ui> (Mem_AllocTagged / Mem_Free above).
// Cost: one bridge call per op; ledger keeps class + site + owner.
// Thread: any plugin thread.
using UiHeap = BasicHeap<MemClass::Ui>;

// What: dev guard-paged heap (overruns fault immediately, F-02).
// Low-level: Mem_AllocGuardedAt (page-edge user block + NOACCESS guard) with
// the caller site; Mem_Free drains guarded spans through their own release,
// so Free rides the same PluginFree path as every other heap.
// Cost: one VirtualAlloc span per block — dev only; release falls back to
// the tagged heap (no VirtualAlloc in release paths).
// Thread: any plugin thread.
struct GuardedHeap {
  static constexpr MemClass kClass = MemClass::Plugin;
  // What: allocate `size` bytes hugging a guard page, site from the caller.
  // Low-level: Mem_AllocGuardedAt in dev; tagged heap in release.
  // The source_location default argument is evaluated at the caller, so
  // file/line name this call, no macro.
  // Cost: one VirtualAlloc span + ledger record (dev); one bridge call
  // (release). Counted in the module quota on every path.
  // Thread: any plugin thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Heavy — one VirtualAlloc span + ledger record (dev); one bridge call (release). Counted in the module quota on every path.
  // Source: —
  // Since: —
  static void *Alloc(size_t size, size_t align,
                     const std::source_location &loc =
                         std::source_location::current()) noexcept {
    const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
    if (api == nullptr)
      return nullptr;
#ifndef NDEBUG
    if (api->Mem_AllocGuardedAt != nullptr) {
      return api->Mem_AllocGuardedAt(size, align, SiteHash(loc), loc.line());
    }
    if (api->Mem_AllocGuarded != nullptr) {
      return api->Mem_AllocGuarded(size, align);
    }
#endif
    return api->Mem_AllocTagged != nullptr
               ? api->Mem_AllocTagged(size, align,
                                      static_cast<uint8_t>(MemClass::Plugin),
                                      SiteHash(loc), loc.line())
               : nullptr;
  }
  // What: allocate with a compile-time allocation site for the leak report.
  // Low-level: Mem_AllocGuardedAt in dev; tagged heap in release. Call as
  // AllocAt<dota::Hash(__FILE__), __LINE__>: the hash is consteval, zero
  // runtime hashing on hot paths.
  // Cost: one VirtualAlloc span + ledger record (dev); one bridge call
  // (release).
  // Thread: any plugin thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Heavy — one VirtualAlloc span + ledger record (dev); one bridge call (release).
  // Source: —
  // Since: —
  template <uint32_t FileHash, uint32_t Line>
  static void *AllocAt(size_t size, size_t align) noexcept {
    const ::dota::detail::CoreApiTable *api = ::dota::detail::g_Api;
    if (api == nullptr)
      return nullptr;
#ifndef NDEBUG
    if (api->Mem_AllocGuardedAt != nullptr) {
      return api->Mem_AllocGuardedAt(size, align, FileHash, Line);
    }
    if (api->Mem_AllocGuarded != nullptr) {
      return api->Mem_AllocGuarded(size, align);
    }
#endif
    return api->Mem_AllocTagged != nullptr
               ? api->Mem_AllocTagged(size, align,
                                      static_cast<uint8_t>(MemClass::Plugin),
                                      FileHash, Line)
               : nullptr;
  }
  // What: free a guarded block (size re-read from the ledger).
  // Low-level: Mem_Free (cross-guarded: the ledger owns the span release).
  // Cost: one bridge call + ledger erase.
  // Thread: any plugin thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: one bridge call + ledger erase.
  // Source: —
  // Since: —
  static void Free(void *p, size_t /*size*/, size_t /*align*/) noexcept {
    PluginFree(p);
  }
  // What: owning plugin token for quota attribution.
  // Low-level: g_PluginOwnerToken, no bridge call.
  // Cost: one relaxed load, free.
  // Thread: any plugin thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: one relaxed load, free.
  // Source: —
  // Since: —
  static uint64_t Owner() noexcept { return OwnerToken(); }
};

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
  // Unit: —
  // Thread level: Game
  // Phase: game thread during the tick.
  // Price: bump pointer under one host lock.
  // Source: —
  // Since: —
  static void *Alloc(size_t size, size_t align) noexcept {
    return ArenaAllocTagged(size, align, C);
  }
  // What: release an arena block (no-op; the flip/reset reclaims it).
  // Low-level: none, documents the bump lifetime in the type.
  // Cost: zero.
  // Thread: any thread (nothing happens).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: zero.
  // Source: —
  // Since: —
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
static_assert(AllocatorConcept<TaskHeap>, "TaskHeap must be an fn allocator");
static_assert(AllocatorConcept<BranchHeap>, "BranchHeap must be an fn allocator");
static_assert(AllocatorConcept<UiHeap>, "UiHeap must be an fn allocator");
static_assert(AllocatorConcept<GuardedHeap>, "GuardedHeap must be an fn allocator");

// Freed-slot pattern: reading a wiped slot traps on uninitialized use.
// (The wipe loops live in fn::SlotMap; no shared helper is used anywhere.)
inline constexpr uint8_t kFreedPattern = 0xDD;

// What: generation-checked fixed-size pool for plugin objects.
// Low-level: a SlotMap with a per-instantiation tag (single generation-pool
// implementation); Emplace/WeakRef/the debug wipe live in SlotMap.
// Cost/thread: same as SlotMap (O(1) ops, owning thread only).
template <typename T> struct PoolTag {};
template <typename T, size_t N>
class Pool : public ::fn::SlotMap<T, N, PoolTag<T>> {
  using Base = ::fn::SlotMap<T, N, PoolTag<T>>;

public:
  using HandleT = ::fn::Handle<PoolTag<T>>;
  using WeakRef = typename Base::WeakRef;
  // What: slot count (compile-time N).
  // Low-level: constant.
  // Cost: free.
  // Thread: any thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: free.
  // Source: —
  // Since: —
  static constexpr size_t Capacity() noexcept { return N; }
};

} // namespace mem

// Plan-v3 short spellings for the per-plugin allocators: containers name
// these, so `fn::Vec<T, fn::TickArena>` reads without the mem:: prefix.
// No FrameArena alias here: fn::FrameArena already names the bump-span
// helper in fn/frame_arena.hpp, and a second meaning would collide.
using mem::BranchHeap;
using mem::GuardedHeap;
using mem::MatchArena;
using mem::PluginHeap;
using mem::TaskHeap;
using mem::TickArena;
using mem::UiHeap;
template <typename T, size_t N> using Pool = mem::Pool<T, N>;

} // namespace fn
