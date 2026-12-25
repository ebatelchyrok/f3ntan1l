#pragma once

// SAM-194 [plan v3 B2-7; R-09/R-17/R-18, Q-11, Y-16]: declared access and the
// plugin system graph, event policies, determinism.
//
// A system declares what it reads and writes with types: `fn::Read<...>` and
// `fn::Write<...>` parameters. The graph is built inside one plugin only:
// systems without write conflicts run in parallel, conflicting ones run in
// deterministic topo order (explicit edges first, lowest ID breaks ties).
// Plugins read one snapshot and write to
// the world only through the order pipeline (per-system `Orders` sinks merge
// in system-ID order, so steals never change the result order).
//
// Placement [decision]: everything lives in this `dota/` header while the
// access tags keep the plan spelling (`fn::Read`, `fn::Write`, `fn::System`,
// `fn::Systems`). A new `fn/*.hpp` file is not an option: fn-budget-check
// pins the total bytes of every file under `fn/`. `dota::Phase` from the
// plan text is the existing `dota::TickPhase` (no separate `dota::Phase`
// exists in the SDK).
//
// No new ABI verbs: scheduling rides the existing `Jobs_ParallelFor` verb
// and `dota::profiler::ScopedZone`, so `kCurrentApiVersion` and the pin are
// untouched. No exceptions, no RTTI, no STL containers, no user macros.

#include "dota/columns.hpp"
#include "dota/detail/abi_autogen.hpp"
#include "dota/phase.hpp"
#include "dota/profiler.hpp"
#include "dota/snapshot.hpp"
#include "dota/types.hpp"
#include "fn/clock.hpp"
#include "fn/crt.hpp"
#include "fn/rand.hpp"

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>

// Small hidden vocabulary shared by the tags below (resource keys, pack
// indexing). Lives in detail so the doc gate ignores it.
namespace dota::sys::detail_sys {

// Unique per-type resource key (one address per type per binary).
template <typename T> struct ResKey {
  static inline char k{};
};

// What: identity of resource T for conflict detection (address compare).
// (detail: hidden from the doc gate by the namespace name.)
template <typename T> constexpr const void *ResId() noexcept {
  return &ResKey<T>::k;
}

// Position of T inside Ts... (compile-time holder indexing).
template <typename T, typename... Ts> struct IndexOf;
template <typename T, typename... Rest>
struct IndexOf<T, T, Rest...> : std::integral_constant<size_t, 0> {};
template <typename T, typename U, typename... Rest>
struct IndexOf<T, U, Rest...>
    : std::integral_constant<size_t, 1 + IndexOf<T, Rest...>::value> {};

} // namespace dota::sys::detail_sys

// Fence (tools/api_docs.py): a lone `}` never pops a namespace block, so the
// next block would inherit this scope. A real check of the closed content
// flushes the parser state back to global scope.
static_assert(dota::sys::detail_sys::IndexOf<int, int, float>::value == 0 &&
                  dota::sys::detail_sys::IndexOf<float, int, float>::value == 1,
              "sys: IndexOf pack indexing drifted");

namespace fn {

// Declared read access (R-09): the listed types are what the system reads.
// The runner fills the holder from the resource registry, the snapshot, or
// static column tags; bodies use Get<T>(). Snapshot columns travel as
// `Read<Column<&Unit::Hp>>` (declaration only: cells are read through the
// snapshot with ColumnCell/ColumnLane, see TickCtx::snap).
template <typename... Ts> struct Read {
  static constexpr size_t kCount = sizeof...(Ts);
  static_assert(kCount > 0, "fn::Read needs at least one type");
  const void *ptrs[kCount]{};

  // What: typed read pointer for one of the declared types (null = unbound).
  // Low-level: index lookup over the holder slots, no verbs.
  // Cost: O(1), no allocations.
  // Thread: the owning system only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocations.
  // Source: —
  // Since: —
  template <typename T> const T *Get() const noexcept {
    static_assert((std::is_same_v<T, Ts> || ...),
                  "fn::Read::Get needs one of the declared types");
    return static_cast<const T *>(
        ptrs[dota::sys::detail_sys::IndexOf<T, Ts...>::value]);
  }
};

// Declared write access (R-09): the listed types are what the system writes.
// Two systems writing one type serialize in topo order; sharing one type
// inside the same wave trips the dev AccessGuard with both names.
// `Write<Orders>` hands the system's private order sink (per-system slices,
// so it never conflicts: no edge, no serialization, merge stays ID-ordered).
template <typename... Ts> struct Write {
  static constexpr size_t kCount = sizeof...(Ts);
  static_assert(kCount > 0, "fn::Write needs at least one type");
  void *ptrs[kCount]{};

  // What: typed write pointer for one of the declared types (null = unbound).
  // Low-level: index lookup over the holder slots, no verbs.
  // Cost: O(1), no allocations.
  // Thread: the owning system only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocations.
  // Source: —
  // Since: —
  template <typename T> T *Get() const noexcept {
    static_assert((std::is_same_v<T, Ts> || ...),
                  "fn::Write::Get needs one of the declared types");
    return static_cast<T *>(
        ptrs[dota::sys::detail_sys::IndexOf<T, Ts...>::value]);
  }
};

} // namespace fn

// Fence (tools/api_docs.py): flushes the namespace scope above; also pins
// the holder layout (callers may embed Read/Write holders in their systems).
static_assert(sizeof(fn::Read<int>) == sizeof(const void *),
              "sys: Read holder must stay one pointer per type");
static_assert(sizeof(fn::Write<int>) == sizeof(void *),
              "sys: Write holder must stay one pointer per type");

namespace dota::sys {

// Snapshot as an access-declared resource: `Read<Snapshot>` pins the same
// tick image as `Read<SnapshotView>` (caller-owned, lives through the run).
using Snapshot = SnapshotView;

// What: per-system private order sink (the `Write<Orders>` resource).
// Low-level: plain view over a caller-owned slice; no verbs, no ownership.
// Cost: O(1) per push, no allocations.
// Thread: the owning system only; merge into the shared output is ID-ordered.
struct Orders {
  OrderEvent *buf = nullptr;
  size_t cap = 0;
  size_t count = 0;

  // What: appends one order to this system's private slice (false when full).
  // Low-level: bounds check plus one struct copy, no verbs.
  // Cost: O(1), no allocations.
  // Thread: the owning system only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocations.
  // Source: —
  // Since: —
  bool Push(const OrderEvent &ev) noexcept {
    if (buf == nullptr || count >= cap)
      return false;
    buf[count++] = ev;
    return true;
  }
};

// What: registry binding resource types to caller-owned storage and names.
// Low-level: fixed slot array; the runner only reads it, never owns it.
// Cost: O(kMaxBindings) per bind/lookup, no allocations.
// Thread: bind before Run; read-only while systems run.
struct Registry {
  struct Slot {
    const void *key = nullptr;
    const void *read_ptr = nullptr;
    void *write_ptr = nullptr;
    const char *name = "?";
  };
  static constexpr size_t kMaxBindings = 16;
  Slot slots[kMaxBindings]{};
  size_t count = 0;

  // What: binds read storage for resource T under a diagnostic name.
  // Low-level: linear scan over at most kMaxBindings slots, no verbs.
  // Cost: O(kMaxBindings), no allocations.
  // Thread: call before Run, never while systems run.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(kMaxBindings), no allocations.
  // Source: —
  // Since: —
  template <typename T> void BindRead(const char *name, const T *ptr) noexcept {
    const void *key = detail_sys::ResId<T>();
    for (size_t i = 0; i < count; ++i) {
      if (slots[i].key == key) {
        slots[i].read_ptr = ptr;
        if (name != nullptr)
          slots[i].name = name;
        return;
      }
    }
    FN_ASSERT(count < kMaxBindings, "sys::Registry: too many bindings");
    if (count >= kMaxBindings)
      return;
    slots[count++] = Slot{key, ptr, nullptr, name != nullptr ? name : "?"};
  }

  // What: binds write storage for resource T under a diagnostic name.
  // Low-level: linear scan over at most kMaxBindings slots, no verbs.
  // Cost: O(kMaxBindings), no allocations.
  // Thread: call before Run, never while systems run.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(kMaxBindings), no allocations.
  // Source: —
  // Since: —
  template <typename T> void BindWrite(const char *name, T *ptr) noexcept {
    const void *key = detail_sys::ResId<T>();
    for (size_t i = 0; i < count; ++i) {
      if (slots[i].key == key) {
        slots[i].write_ptr = ptr;
        if (name != nullptr)
          slots[i].name = name;
        return;
      }
    }
    FN_ASSERT(count < kMaxBindings, "sys::Registry: too many bindings");
    if (count >= kMaxBindings)
      return;
    slots[count++] = Slot{key, nullptr, ptr, name != nullptr ? name : "?"};
  }
};

// What: execution trace ring (caller-owned, filled by the runner).
// Low-level: one atomic fetch-add per system run; entries stay disjoint.
// Cost: O(1) per system, no allocations.
// Thread: safe under concurrent wave execution (steals change timing only:
// every entry keeps its own system index, commit order is ID-based).
struct Trace {
  struct Entry {
    uint8_t sys = 0;
    uint32_t seq = 0;
    uint64_t task = 0;
  };
  Entry *buf = nullptr;
  size_t cap = 0;
  std::atomic<uint32_t> next{0};
};

// What: per-wait poll counters ("which waits are polled every tick", R-13).
// Low-level: pointer-keyed slots over stable string literals, no verbs.
// Cost: O(kMaxPolls) per note, no allocations.
// Thread: safe under concurrent wave execution (one spinlock around the
// scan + append; every wait site passes one stable literal).
struct PollTracker {
  struct Entry {
    const char *name = "";
    uint32_t polls = 0;
    uint32_t changed = 0;
  };
  static constexpr size_t kMaxPolls = 16;
  Entry entries[kMaxPolls]{};
  size_t n = 0;
  int spin = 0; // plain guard word (locked through std::atomic_ref)

  // What: records one poll of the named wait (changed = it did work).
  // Low-level: locked pointer-identity slot lookup over stable literals,
  // no verbs.
  // Cost: O(kMaxPolls), no allocations.
  // Thread: any; concurrent Notes serialize on the tracker spinlock.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(kMaxPolls), no allocations.
  // Source: —
  // Since: —
  void Note(const char *name, bool changed) noexcept {
    std::atomic_ref<int> lk(spin);
    while (lk.exchange(1, std::memory_order_acquire)) {
    }
    for (size_t i = 0; i < n; ++i) {
      if (entries[i].name == name) {
        ++entries[i].polls;
        entries[i].changed += changed ? 1u : 0u;
        lk.store(0, std::memory_order_release);
        return;
      }
    }
    // No FN_ASSERT: this runs under the tracker spinlock and PanicAbort never
    // returns, so an assert would hang every wave worker (same rule as
    // AccessGuard::Enter and PushEdge); waits past the table are dropped.
    if (n >= kMaxPolls) {
      lk.store(0, std::memory_order_release);
      return;
    }
    entries[n].name = (name != nullptr) ? name : "?";
    entries[n].polls = 1;
    entries[n].changed = changed ? 1u : 0u;
    ++n;
    lk.store(0, std::memory_order_release);
  }
};

// What: per-invocation system context (tick, game time, deterministic rng).
// Low-level: plain values; rng is forked per system from the tick seed
// salted with the system index (duplicate or "?" names still diverge).
// Cost: one Rng fork per system run, no allocations.
// Thread: the owning system only; never shared between systems.
struct TickCtx {
  uint32_t tick = 0;
  fn::GameTime time{};
  fn::Rng rng{};
  uint64_t plugin_id = 0;
  const SnapshotView *snap = nullptr;
  PollTracker *polls = nullptr;
};

// What: run-wide shared state (one per Run call, copied per invocation).
// Low-level: plain pointers into caller-owned storage, no ownership.
// Cost: one shallow copy per system run, no allocations.
// Thread: copies are per system; guard/trace/out stay shared (atomics inside).
struct RunCtx {
  uint32_t tick = 0;
  uint64_t plugin_id = 0;
  fn::GameTime time{};
  const SnapshotView *snap = nullptr;
  const Registry *reg = nullptr;
  struct AccessGuard *guard = nullptr;
  Trace *trace = nullptr;
  PollTracker *polls = nullptr;
  Orders *slices = nullptr; // per-system private sinks, count = system count
  size_t n_slices = 0;
  OrderEvent *out = nullptr; // merged pipeline output, system-ID order
  size_t out_cap = 0;
  size_t out_count = 0;
  size_t dropped_orders = 0;
  bool deterministic = false;
  // Per-invocation fields (set by the runner on its local copy):
  uint8_t sys_idx = 0;
  const char *sys_name = "";
  // First guard conflict observed by this run (best effort under races).
  char conflict_msg[192]{};
  bool has_conflict = false;
};

// What: dev access guard (R-09): read-during-write or write-write on one
// resource from two running systems is an error naming both systems.
// Low-level: fixed held-set plus a dev-only spinlock, no verbs.
// Cost: O(kMaxHeld) per enter/exit; the runner skips Enter/Exit entirely in
// release (NDEBUG), so shipped code pays nothing.
// Thread: safe under concurrent waves (spinlock); direct test use is exact.
struct AccessGuard {
  struct Held {
    const void *res = nullptr;
    const char *sys = "";
    const char *res_name = "?";
    bool write = false;
  };
  // Worst-case concurrent holds in one wave: 16 systems x (8 reads + 8
  // writes). Readers of one shared key each keep their own hold, so a small
  // table would false-conflict on a legal wave; overflow still reports a
  // conflict, never stops the thread (no FN_ASSERT under the spinlock).
  static constexpr size_t kMaxHeld = 256;
  Held held[kMaxHeld]{};
  size_t n = 0;
  std::atomic_flag lock = ATOMIC_FLAG_INIT;
  // Last conflict parties (valid after a 1 return from Enter).
  const char *conflict_a = "";
  const char *conflict_b = "";
  const char *conflict_res = "?";
  bool conflict_write = false;

  // What: acquires read (write=false) or write (write=true) on a resource.
  // Low-level: spinlock plus a linear scan of the held set, no verbs.
  // Cost: O(kMaxHeld), no allocations.
  // Thread: any; concurrent Enter calls serialize on the dev spinlock.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(kMaxHeld), no allocations.
  // Source: —
  // Since: —
  int Enter(const void *res, const char *sys, const char *res_name,
            bool write) noexcept {
    if (res == nullptr)
      return 0;
    detail_guard_lock(lock);
    int rc = 0;
    for (size_t i = 0; i < n; ++i) {
      if (held[i].res != res)
        continue;
      if (write || held[i].write) {
        conflict_a = held[i].sys;
        conflict_b = (sys != nullptr) ? sys : "?";
        conflict_res = (res_name != nullptr) ? res_name : "?";
        conflict_write = write;
        rc = 1;
        break;
      }
    }
    if (rc == 0) {
      if (n < kMaxHeld) {
        held[n++] = Held{res, (sys != nullptr) ? sys : "?",
                         (res_name != nullptr) ? res_name : "?", write};
      } else {
        // No FN_ASSERT: PanicAbort never returns and this runs under the
        // wave spinlock, so an assert would hang every wave thread.
        conflict_a = (sys != nullptr) ? sys : "?";
        conflict_b = "guard-full";
        conflict_res = (res_name != nullptr) ? res_name : "?";
        conflict_write = write;
        rc = 1;
      }
    }
    detail_guard_unlock(lock);
    return rc;
  }

  // What: releases the hold this system acquired by Enter (no-op when this
  // system holds nothing on the resource; never touches another hold).
  // Low-level: spinlock plus a linear scan with an owner check, no verbs.
  // Cost: O(kMaxHeld), no allocations.
  // Thread: any; pairs with Enter on the same resource and owner name.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(kMaxHeld), no allocations.
  // Source: —
  // Since: —
  void Exit(const void *res, const char *sys, bool write) noexcept {
    if (res == nullptr)
      return;
    const std::string_view want = (sys != nullptr) ? sys : "?";
    detail_guard_lock(lock);
    for (size_t i = 0; i < n; ++i) {
      if (held[i].res == res && held[i].write == write &&
          std::string_view(held[i].sys) == want) {
        held[i] = held[--n];
        break;
      }
    }
    detail_guard_unlock(lock);
  }

  // What: clears all holds and the last conflict (reusable across runs).
  // Low-level: counter reset, no verbs.
  // Cost: O(1), no allocations.
  // Thread: call when no system runs.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocations.
  // Source: —
  // Since: —
  void Reset() noexcept {
    n = 0;
    conflict_a = "";
    conflict_b = "";
    conflict_res = "?";
    conflict_write = false;
  }

  // What: serializes dev conflict reporting across a running wave.
  // Low-level: the same dev spinlock Enter/Exit use, no verbs.
  // Cost: one atomic op uncontended, no allocations.
  // Thread: the runner holds Lock across FormatConflict plus the publish
  // into the shared RunCtx, so two racing conflicts cannot tear the message
  // (conflict parties are written under this lock by Enter).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — one atomic op uncontended, no allocations.
  // Source: —
  // Since: —
  void Lock() noexcept { detail_guard_lock(lock); }

  // What: releases the dev conflict-reporting lock (pairs with Lock).
  // Low-level: atomic_flag clear, no verbs.
  // Cost: one atomic op, no allocations.
  // Thread: any; hold only across FormatConflict plus the message publish.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — one atomic op, no allocations.
  // Source: —
  // Since: —
  void Unlock() noexcept { detail_guard_unlock(lock); }

  // What: formats the last conflict so both system names are inside.
  // Low-level: manual copy into the caller buffer, no verbs.
  // Cost: O(message), no allocations.
  // Thread: call when no system runs; inside a running wave hold Lock()
  // across this call (Enter writes the parties under the same lock).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(message), no allocations.
  // Source: —
  // Since: —
  size_t FormatConflict(char *out, size_t cap) const noexcept {
    return detail_guard_format(out, cap, conflict_a, conflict_b, conflict_res,
                               conflict_write);
  }

  // What: dev spinlock acquire for the held set (private helper).
  // Low-level: atomic_flag test-and-set spin, no verbs.
  // Cost: one atomic op uncontended, no allocations.
  // Thread: any; pairs with detail_guard_unlock.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — one atomic op uncontended, no allocations.
  // Source: —
  // Since: —
  static void detail_guard_lock(std::atomic_flag &f) noexcept {
    while (f.test_and_set(std::memory_order_acquire)) {
    }
  }

  // What: dev spinlock release for the held set (private helper).
  // Low-level: atomic_flag clear, no verbs.
  // Cost: one atomic op, no allocations.
  // Thread: any; pairs with detail_guard_lock.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — one atomic op, no allocations.
  // Source: —
  // Since: —
  static void detail_guard_unlock(std::atomic_flag &f) noexcept {
    f.clear(std::memory_order_release);
  }

  // What: manual message assembly for FormatConflict (private helper).
  // Low-level: pointer-chasing copies with a cap, no verbs.
  // Cost: O(message), no allocations.
  // Thread: any; caller owns the buffer.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(message), no allocations.
  // Source: —
  // Since: —
  static size_t detail_guard_format(char *out, size_t cap, const char *a,
                                    const char *b, const char *res,
                                    bool write) noexcept {
    const char *p1 = "sys-access: '";
    const char *p2 = write ? "' writes '" : "' reads '";
    const char *p3 = "' while '";
    const char *p4 = "' holds it";
    size_t n = 0;
    auto put = [&](const char *s) {
      if (s == nullptr || out == nullptr)
        return;
      while (*s != '\0' && n + 1 < cap) {
        out[n++] = *s++;
      }
    };
    put(p1);
    put(a);
    put(p2);
    put(res);
    put(p3);
    put(b);
    put(p4);
    if (out != nullptr && cap != 0) {
      if (n < cap)
        out[n] = '\0';
      else
        out[cap - 1] = '\0';
    }
    return n;
  }
};

// What: deterministic seed from tick + plugin id (R-18: Rng seeded by both).
// Low-level: splitmix64 finalizer over the mixed pair, no verbs.
// Cost: O(1), no allocations.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), no allocations.
// Source: —
// Since: —
inline uint64_t SeedForTick(uint32_t tick, uint64_t plugin_id) noexcept {
  uint64_t z = static_cast<uint64_t>(tick) + 0x9E3779B97F4A7C15ULL;
  z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL + plugin_id;
  z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
  return z ^ (z >> 31);
}

// Event subscription policies (R-17): the policy is which helper the
// subscription site calls — CopyAll (All), Latest, UpTo (Up<N>), Merge,
// DispatchBatch (Batch). Latest leans on change ticks: pass one tick per
// event (an UpdateColumnTicks cell lane, ChangedRows output, or event
// sequence numbers); an empty tick span falls back to batch order. Merge
// takes no tick span (it folds the whole batch; a tick-aware merge zips
// ticks into the folded value instead). All helpers are caller-buffered
// and allocation-free.
namespace ev {

// What: All policy — every event, queue without loss; overflow is counted.
// Low-level: plain copy into the caller buffer, no verbs.
// Cost: O(in), no allocations.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(in), no allocations.
// Source: —
// Since: —
template <typename E>
size_t CopyAll(std::span<const E> in, std::span<E> out,
               uint32_t *dropped) noexcept {
  const size_t n = in.size() < out.size() ? in.size() : out.size();
  for (size_t i = 0; i < n; ++i)
    out[i] = in[i];
  if (dropped != nullptr)
    *dropped = static_cast<uint32_t>(in.size() - n);
  return n;
}

// What: Latest policy — only the newest event of the tick (by change tick).
// Low-level: linear max over the caller tick span, no verbs.
// Cost: O(in), no allocations.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(in), no allocations.
// Source: —
// Since: —
template <typename E>
bool Latest(std::span<const E> in, std::span<const uint32_t> ticks,
            E *out) noexcept {
  if (in.empty() || out == nullptr)
    return false;
  size_t best = in.size() - 1;
  if (!ticks.empty()) {
    best = 0;
    for (size_t i = 1; i < in.size(); ++i) {
      const uint32_t ti = i < ticks.size() ? ticks[i] : 0u;
      const uint32_t tb = best < ticks.size() ? ticks[best] : 0u;
      if (ti > tb || (ti == tb && i > best))
        best = i;
    }
  }
  *out = in[best];
  return true;
}

// What: Up<N> policy — at most n events per tick, the rest is a loss counter.
// Low-level: bounded prefix copy, no verbs.
// Cost: O(n), no allocations.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n), no allocations.
// Source: —
// Since: —
template <typename E>
size_t UpTo(std::span<const E> in, size_t n, std::span<E> out,
            uint32_t *dropped) noexcept {
  const size_t want = in.size() < n ? in.size() : n;
  const size_t got = want < out.size() ? want : out.size();
  for (size_t i = 0; i < got; ++i)
    out[i] = in[i];
  if (dropped != nullptr)
    *dropped = static_cast<uint32_t>(in.size() - got);
  return got;
}

// What: Merge policy — folds the whole tick batch with f (e.g. total
// damage); unlike Latest it takes no tick span.
// Low-level: left fold in batch order, no verbs.
// Cost: O(in), no allocations.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(in), no allocations.
// Source: —
// Since: —
template <typename E, typename R, typename F>
R Merge(std::span<const E> in, R init, F &&fold) noexcept {
  R acc = init;
  for (size_t i = 0; i < in.size(); ++i)
    acc = fold(acc, in[i]);
  return acc;
}

// What: Batch policy — delivers the whole tick batch in a single call.
// Low-level: one visitor call with the full span (no per-event wakeups).
// Cost: O(1) dispatch plus the visitor, no allocations.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1) dispatch plus the visitor, no allocations.
// Source: —
// Since: —
template <typename E, typename V>
void DispatchBatch(std::span<const E> batch, V &&visit) noexcept {
  visit(batch);
}

} // namespace ev

} // namespace dota::sys

// Fence (tools/api_docs.py): flushes the namespace scope above; also pins
// the fixed budgets callers rely on (bindings, trace and slice counts).
static_assert(sizeof(dota::sys::Orders) == 3 * sizeof(void *),
              "sys: Orders must stay a plain {buf, cap, count} view");
static_assert(dota::sys::Registry::kMaxBindings == 16,
              "sys: Registry binding budget drifted");

// Hidden graph machinery (namespace name keeps the doc gate away).
namespace dota::sys::detail_sys {

// Read/Write recognition for access-set extraction.
template <typename P> struct IsRead : std::false_type {};
template <typename... Ts> struct IsRead<fn::Read<Ts...>> : std::true_type {};
template <typename P> struct IsWrite : std::false_type {};
template <typename... Ts> struct IsWrite<fn::Write<Ts...>> : std::true_type {};

// Snapshot-column recognition (`Read<Column<...>>` is declaration-only:
// cells are read through the snapshot with ColumnCell/ColumnLane).
template <typename T> struct IsColumn : std::false_type {};
template <auto M> struct IsColumn<dota::Column<M>> : std::true_type {};

// Tag instance handed out for column declarations (the snapshot owns data).
template <typename C> struct ColumnTag {
  static inline C k{};
};

// Display label for built-in resources (custom ones resolve via Registry).
template <typename T> constexpr const char *TypeLabel() noexcept {
  if constexpr (std::is_same_v<T, SnapshotView>)
    return "Snapshot";
  else if constexpr (std::is_same_v<T, Orders>)
    return "Orders";
  else if constexpr (IsColumn<T>::value)
    return "Column";
  else
    return "?";
}

// Homogeneous graph node: everything Validate/Run/Describe needs.
struct SysDesc {
  static constexpr size_t kMaxAccess = 8;
  static constexpr size_t kMaxDeps = 4;
  const char *name = "?";
  dota::TickPhase phase = dota::TickPhase::Think;
  void (*thunk)(RunCtx &){};
  void (*after[kMaxDeps])(RunCtx &){};
  uint8_t n_after = 0;
  void (*before[kMaxDeps])(RunCtx &){};
  uint8_t n_before = 0;
  const void *reads[kMaxAccess]{};
  const char *read_names[kMaxAccess]{};
  uint8_t n_reads = 0;
  const void *writes[kMaxAccess]{};
  const char *write_names[kMaxAccess]{};
  uint8_t n_writes = 0;
};

inline void AppendKey(const void *keys[], const char *names[], uint8_t &n,
                      const void *key, const char *label) noexcept {
  if (n >= SysDesc::kMaxAccess) {
    FN_ASSERT(n < SysDesc::kMaxAccess,
              "sys: too many access keys (max 8 per system)");
    return;
  }
  for (uint8_t i = 0; i < n; ++i) {
    if (keys[i] == key)
      return;
  }
  keys[n] = key;
  names[n] = (label != nullptr) ? label : "?";
  ++n;
}

template <typename T> struct AlwaysFalse : std::false_type {};

template <typename P> struct ReadAccess;
template <typename... Ts> struct ReadAccess<fn::Read<Ts...>> {
  static void Add(SysDesc &d) noexcept {
    static_assert(!(std::is_same_v<Ts, Orders> || ...),
                  "sys: Read<Orders> is meaningless (orders are write-only)");
    (AppendKey(d.reads, d.read_names, d.n_reads, ResId<Ts>(),
               TypeLabel<Ts>()),
     ...);
  }
};

template <typename P> struct WriteAccess;
template <typename... Ts> struct WriteAccess<fn::Write<Ts...>> {
  static void Add(SysDesc &d) noexcept {
    (AppendKey(d.writes, d.write_names, d.n_writes, ResId<Ts>(),
               TypeLabel<Ts>()),
     ...);
  }
};

template <typename... Ps> struct Pack {};

template <typename T> struct FnParams;
template <typename R, typename... Ps> struct FnParams<R (*)(Ps...)> {
  using Pack = Pack<Ps...>;
};
// SDK systems are usually noexcept: match that spelling too (otherwise the
// Pack lookup fails with a bare incomplete-type error).
template <typename R, typename... Ps> struct FnParams<R (*)(Ps...) noexcept> {
  using Pack = Pack<Ps...>;
};

template <typename... Ps> void FillAccess(SysDesc &d, Pack<Ps...>) noexcept {
  (ReadAccessIf<Ps>(d), ...);
  (WriteAccessIf<Ps>(d), ...);
}

template <typename P> void ReadAccessIf(SysDesc &d) noexcept {
  if constexpr (IsRead<P>::value)
    ReadAccess<P>::Add(d);
}

template <typename P> void WriteAccessIf(SysDesc &d) noexcept {
  if constexpr (IsWrite<P>::value)
    WriteAccess<P>::Add(d);
}

// Registry lookups (null when unbound; the runner asserts in dev).
inline const void *FindRead(const Registry *reg, const void *key) noexcept {
  if (reg == nullptr)
    return nullptr;
  for (size_t i = 0; i < reg->count; ++i) {
    if (reg->slots[i].key == key)
      return reg->slots[i].read_ptr;
  }
  return nullptr;
}

// Registry lookups (null when unbound; the runner asserts in dev).
inline void *FindWrite(const Registry *reg, const void *key) noexcept {
  if (reg == nullptr)
    return nullptr;
  for (size_t i = 0; i < reg->count; ++i) {
    if (reg->slots[i].key == key)
      return reg->slots[i].write_ptr;
  }
  return nullptr;
}

// Registry name for a key ("?" when unbound; builtins use their label).
inline const char *ResName(const Registry *reg, const void *key,
                           const char *fallback) noexcept {
  if (reg != nullptr) {
    for (size_t i = 0; i < reg->count; ++i) {
      if (reg->slots[i].key == key)
        return reg->slots[i].name;
    }
  }
  return (fallback != nullptr) ? fallback : "?";
}

// Erased runner: resolves every parameter of F from the run context.
template <auto *F> void ErasedRun(RunCtx &rt) noexcept;

// Builds one parameter value from the run context.
template <typename P> P MakeParam(RunCtx &rt) noexcept;

} // namespace dota::sys::detail_sys

// Fence (tools/api_docs.py): flushes the namespace scope above; also pins
// the node budget (fixed wave tables: 1..16 systems, bounded access/edges).
static_assert(sizeof(dota::sys::detail_sys::SysDesc) <= 512,
              "sys: SysDesc must stay small (fixed wave tables)");

namespace fn {

// Declared system: function F plus its graph node (name, phase, order).
// Read/write sets come from F's own parameter types (see Systems::Validate).
template <auto *F> struct System {
  const char *name = "?";
  dota::TickPhase phase = dota::TickPhase::Think;
  static constexpr size_t kMaxDeps = 4;
  void (*after_[kMaxDeps])(dota::sys::RunCtx &){};
  size_t n_after = 0;
  void (*before_[kMaxDeps])(dota::sys::RunCtx &){};
  size_t n_before = 0;

  // What: sets the graph node name (used by guards, traces, Describe).
  // Low-level: pointer copy, no verbs.
  // Cost: O(1), no allocations.
  // Thread: call while building the graph, never while it runs.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocations.
  // Source: —
  // Since: —
  constexpr System Named(const char *n) const noexcept {
    System s = *this;
    s.name = (n != nullptr) ? n : "?";
    return s;
  }

  // What: pins the tick phase this system belongs to (Think default).
  // Low-level: enum copy, no verbs.
  // Cost: O(1), no allocations.
  // Thread: call while building the graph, never while it runs.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocations.
  // Source: —
  // Since: —
  constexpr System In(dota::TickPhase p) const noexcept {
    System s = *this;
    s.phase = p;
    return s;
  }

  // What: orders this system after G (edge G -> this; a cycle is an error).
  // Low-level: stores G's erased thunk id, no verbs.
  // Cost: O(1), no allocations.
  // Thread: call while building the graph, never while it runs.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocations.
  // Source: —
  // Since: —
  template <auto *G> constexpr System After() const noexcept {
    System s = *this;
    FN_ASSERT(s.n_after < kMaxDeps, "sys: too many After edges (max 4)");
    if (s.n_after < kMaxDeps)
      s.after_[s.n_after++] = &dota::sys::detail_sys::ErasedRun<G>;
    return s;
  }

  // What: orders this system before G (edge this -> G; a cycle is an error).
  // Low-level: stores G's erased thunk id, no verbs.
  // Cost: O(1), no allocations.
  // Thread: call while building the graph, never while it runs.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocations.
  // Source: —
  // Since: —
  template <auto *G> constexpr System Before() const noexcept {
    System s = *this;
    FN_ASSERT(s.n_before < kMaxDeps, "sys: too many Before edges (max 4)");
    if (s.n_before < kMaxDeps)
      s.before_[s.n_before++] = &dota::sys::detail_sys::ErasedRun<G>;
    return s;
  }

  constexpr explicit System(const char *n = "?") noexcept : name(n) {}
};

} // namespace fn

// Fence (tools/api_docs.py): flushes the namespace scope above; also pins
// the node size (graph nodes are copied by value while the graph is built).
static_assert(sizeof(fn::System<static_cast<void (*)(
                    dota::sys::RunCtx &)>(nullptr)>) <= 128,
              "sys: System node must stay small");

// Runner internals (hidden from the doc gate by the namespace name).
namespace dota::sys::detail_sys {

template <typename T> const void *ResolveRead(RunCtx &rt) noexcept {
  if constexpr (std::is_same_v<T, SnapshotView>)
    return rt.snap;
  else if constexpr (IsColumn<T>::value)
    return &ColumnTag<T>::k;
  else {
    const void *p = FindRead(rt.reg, ResId<T>());
    FN_ASSERT(p != nullptr, "sys: unbound Read resource (bind it in Registry)");
    return p;
  }
}

template <typename T> void *ResolveWrite(RunCtx &rt) noexcept {
  if constexpr (std::is_same_v<T, Orders>) {
    FN_ASSERT(rt.slices != nullptr && rt.sys_idx < rt.n_slices,
              "sys: Write<Orders> needs per-system slices in RunCtx");
    if (rt.slices == nullptr || rt.sys_idx >= rt.n_slices)
      return nullptr;
    return &rt.slices[rt.sys_idx];
  } else {
    void *p = FindWrite(rt.reg, ResId<T>());
    FN_ASSERT(p != nullptr,
              "sys: unbound Write resource (bind it in Registry)");
    return p;
  }
}

template <typename... Ts> fn::Read<Ts...> BuildRead(RunCtx &rt) noexcept {
  fn::Read<Ts...> h{};
  size_t i = 0;
  ((h.ptrs[i++] = ResolveRead<Ts>(rt)), ...);
  return h;
}

template <typename... Ts> fn::Write<Ts...> BuildWrite(RunCtx &rt) noexcept {
  fn::Write<Ts...> h{};
  size_t i = 0;
  ((h.ptrs[i++] = ResolveWrite<Ts>(rt)), ...);
  return h;
}

template <typename P> struct ReadBuilder;
template <typename... Ts> struct ReadBuilder<fn::Read<Ts...>> {
  static fn::Read<Ts...> Build(RunCtx &rt) noexcept { return BuildRead<Ts...>(rt); }
};

template <typename P> struct WriteBuilder;
template <typename... Ts> struct WriteBuilder<fn::Write<Ts...>> {
  static fn::Write<Ts...> Build(RunCtx &rt) noexcept {
    return BuildWrite<Ts...>(rt);
  }
};

template <typename P> P MakeParam(RunCtx &rt) noexcept {
  if constexpr (IsRead<P>::value) {
    return ReadBuilder<P>::Build(rt);
  } else if constexpr (IsWrite<P>::value) {
    return WriteBuilder<P>::Build(rt);
  } else if constexpr (std::is_same_v<P, TickCtx>) {
    TickCtx t{};
    t.tick = rt.tick;
    t.time = rt.time;
    t.plugin_id = rt.plugin_id;
    t.snap = rt.snap;
    t.polls = rt.polls;
    uint64_t seed = SeedForTick(rt.tick, rt.plugin_id);
    // Salt with the system index: unnamed systems (plan spelling
    // System<F>{} leaves the name at "?") and duplicate names still get
    // independent streams. Same golden-ratio mix constant as SeedForTick.
    seed ^= (static_cast<uint64_t>(rt.sys_idx) + 1u) * 0x9E3779B97F4A7C15ULL;
    fn::Rng base(seed);
    t.rng = base.Fork(rt.sys_name != nullptr ? std::string_view(rt.sys_name)
                                            : std::string_view{});
    return t;
  } else {
    static_assert(AlwaysFalse<P>::value,
                  "sys: unsupported system parameter "
                  "(use fn::Read<...>, fn::Write<...>, or dota::sys::TickCtx)");
    return P{};
  }
}

template <auto *F, typename... Ps>
void InvokeWith(RunCtx &rt, Pack<Ps...>) noexcept {
  F(MakeParam<Ps>(rt)...);
}

template <auto *F> void ErasedRun(RunCtx &rt) noexcept {
  using Params = typename FnParams<decltype(F)>::Pack;
  InvokeWith<F>(rt, Params{});
}

template <auto *F> SysDesc MakeDesc(const fn::System<F> &s) noexcept {
  SysDesc d{};
  d.name = s.name;
  d.phase = s.phase;
  d.thunk = &ErasedRun<F>;
  for (size_t i = 0; i < s.n_after && d.n_after < SysDesc::kMaxDeps; ++i)
    d.after[d.n_after++] = s.after_[i];
  for (size_t i = 0; i < s.n_before && d.n_before < SysDesc::kMaxDeps; ++i)
    d.before[d.n_before++] = s.before_[i];
  using Params = typename FnParams<decltype(F)>::Pack;
  FillAccess(d, Params{});
  return d;
}

// Edge kinds for Describe (explicit order vs access-conflict order).
// Conflict edges carry the resource key: Describe resolves it through the
// Registry (TypeLabel is only the fallback).
struct Edge {
  uint8_t from = 0;
  uint8_t to = 0;
  uint8_t kind = 0; // 0 = after/before, 1 = write-write, 2 = read-write
  const void *key = nullptr;
  const char *label = "";
};

struct Graph {
  static constexpr size_t kMaxEdges = 48;
  uint8_t level[16]{};
  uint8_t topo[16]{};
  uint8_t n = 0;
  uint8_t max_level = 0;
  Edge edges[kMaxEdges]{};
  uint8_t n_edges = 0;
  // Set when PushEdge drops an edge past kMaxEdges: Describe prints a
  // truncation line instead of silently underprinting the tail.
  bool truncated = false;
};

// Build result codes (0 = ok; messages go through err/out only in Validate).
enum class BuildRc : uint8_t { kOk = 0, kTooMany, kDuplicate, kUnknown, kCycle };

inline void SetErr(char *err, size_t cap, const char *sys_a, const char *mid,
                   const char *sys_b) noexcept {
  if (err == nullptr || cap == 0)
    return;
  size_t n = 0;
  auto put = [&](const char *s) {
    if (s == nullptr)
      return;
    while (*s != '\0' && n + 1 < cap)
      err[n++] = *s++;
  };
  put("sys-validate: '");
  put(sys_a);
  put(mid);
  put(sys_b);
  put("'");
  if (n < cap)
    err[n] = '\0';
  else
    err[cap - 1] = '\0';
}

inline int FindThunk(const SysDesc *descs, size_t n,
                     void (*thunk)(RunCtx &)) noexcept {
  for (size_t i = 0; i < n; ++i) {
    if (descs[i].thunk == thunk)
      return static_cast<int>(i);
  }
  return -1;
}

// Orders sinks are per-system slices merged in ID order, never shared
// storage: Write<Orders> on two systems is not a write-write conflict and
// must not serialize them (or the merge would be pointless).
inline bool IsOrdersKey(const void *key) noexcept {
  return key == ResId<Orders>();
}

inline bool SharesWriteWrite(const SysDesc &a, const SysDesc &b,
                             const void *&key,
                             const char *&label) noexcept {
  for (uint8_t i = 0; i < a.n_writes; ++i) {
    for (uint8_t j = 0; j < b.n_writes; ++j) {
      if (a.writes[i] == b.writes[j] && !IsOrdersKey(a.writes[i])) {
        key = a.writes[i];
        label = a.write_names[i];
        return true;
      }
    }
  }
  return false;
}

inline bool SharesReadWrite(const SysDesc &a, const SysDesc &b,
                            const void *&key,
                            const char *&label) noexcept {
  for (uint8_t i = 0; i < a.n_writes; ++i) {
    for (uint8_t j = 0; j < b.n_reads; ++j) {
      if (a.writes[i] == b.reads[j]) {
        key = a.writes[i];
        label = a.write_names[i];
        return true;
      }
    }
  }
  for (uint8_t i = 0; i < b.n_writes; ++i) {
    for (uint8_t j = 0; j < a.n_reads; ++j) {
      if (b.writes[i] == a.reads[j]) {
        key = b.writes[i];
        label = b.write_names[i];
        return true;
      }
    }
  }
  return false;
}

// What: path query over the explicit order arcs (transitive After/Before).
// Low-level: iterative DFS over at most 16 nodes, no verbs.
// Cost: O(n^2), no allocations.
// Thread: any; call while building the graph, never while it runs.
inline bool Reaches(const bool adj[16][16], size_t n, size_t from,
                    size_t to) noexcept {
  if (from == to)
    return true;
  bool seen[16]{};
  size_t stack[16]{};
  size_t top = 0;
  seen[from] = true;
  stack[top++] = from;
  while (top > 0) {
    const size_t a = stack[--top];
    for (size_t b = 0; b < n; ++b) {
      if (adj[a][b] && !seen[b]) {
        if (b == to)
          return true;
        seen[b] = true;
        stack[top++] = b;
      }
    }
  }
  return false;
}

inline void PushEdge(Graph &g, uint8_t from, uint8_t to, uint8_t kind,
                     const void *key, const char *label) noexcept {
  // Edge-table overflow is not a planning error: the scheduler reads adj,
  // so a full table only shortens Describe (truncated line below).
  // NOTE: no FN_ASSERT here — PanicAbort never returns and would hang a
  // legal dense graph (up to 120 pairs) inside Validate/Run/Describe.
  if (g.n_edges >= Graph::kMaxEdges) {
    g.truncated = true;
    return;
  }
  // Deduplicate exact duplicates only: an explicit order edge and a
  // conflict edge on the same pair differ in kind, so both stay visible in
  // Describe (planning reads adj, which holds one arc per pair).
  for (uint8_t i = 0; i < g.n_edges; ++i) {
    if (g.edges[i].from == from && g.edges[i].to == to &&
        g.edges[i].kind == kind)
      return;
  }
  g.edges[g.n_edges++] = Edge{from, to, kind, key, label};
}

inline BuildRc BuildGraph(const SysDesc *descs, size_t n, Graph &g,
                          char *err, size_t err_cap) noexcept {
  g = Graph{};
  if (n > 16) {
    SetErr(err, err_cap, "graph", "' too many systems (max 16): '", "?");
    return BuildRc::kTooMany;
  }
  g.n = static_cast<uint8_t>(n);
  for (size_t i = 0; i < n; ++i) {
    for (size_t j = i + 1; j < n; ++j) {
      if (descs[i].thunk == descs[j].thunk) {
        SetErr(err, err_cap, descs[i].name, "' duplicated in Systems: '",
               descs[j].name);
        return BuildRc::kDuplicate;
      }
    }
  }
  bool adj[16][16]{};
  // Explicit order edges.
  for (size_t i = 0; i < n; ++i) {
    for (uint8_t k = 0; k < descs[i].n_after; ++k) {
      const int j = FindThunk(descs, n, descs[i].after[k]);
      if (j < 0) {
        SetErr(err, err_cap, descs[i].name,
               "' has an unknown order edge (target not in Systems): '", "?");
        return BuildRc::kUnknown;
      }
      if (static_cast<size_t>(j) != i) {
        adj[j][i] = true;
        PushEdge(g, static_cast<uint8_t>(j), static_cast<uint8_t>(i), 0,
                 nullptr, "after");
      } else {
        SetErr(err, err_cap, descs[i].name, "' orders after itself: '",
               descs[i].name);
        return BuildRc::kCycle;
      }
    }
    for (uint8_t k = 0; k < descs[i].n_before; ++k) {
      const int j = FindThunk(descs, n, descs[i].before[k]);
      if (j < 0) {
        SetErr(err, err_cap, descs[i].name,
               "' has an unknown order edge (target not in Systems): '", "?");
        return BuildRc::kUnknown;
      }
      if (static_cast<size_t>(j) != i) {
        adj[i][j] = true;
        PushEdge(g, static_cast<uint8_t>(i), static_cast<uint8_t>(j), 0,
                 nullptr, "before");
      } else {
        SetErr(err, err_cap, descs[i].name, "' orders before itself: '",
               descs[i].name);
        return BuildRc::kCycle;
      }
    }
  }
  // Conflict edges: lower ID first (deterministic serialization), but an
  // explicit After/Before path always wins: when j already reaches i through
  // any path, adding i->j would close a cycle (e.g. explicit 1->2, 2->0 plus
  // a WW conflict on pair (0,1)) — no planning arc is added, but the
  // conflict is still recorded for Describe (one pair, two edges). When i
  // already reaches j, planning needs no new arc; the conflict is still
  // recorded for Describe.
  for (size_t i = 0; i < n; ++i) {
    for (size_t j = i + 1; j < n; ++j) {
      const void *key = nullptr;
      const char *label = "?";
      uint8_t kind = 0;
      if (SharesWriteWrite(descs[i], descs[j], key, label)) {
        kind = 1;
      } else if (SharesReadWrite(descs[i], descs[j], key, label)) {
        kind = 2;
      } else {
        continue;
      }
      if (Reaches(adj, n, j, i)) {
        // Explicit path against the IDs wins for planning; the conflict is
        // still recorded so Describe shows both edges of the pair.
        PushEdge(g, static_cast<uint8_t>(i), static_cast<uint8_t>(j), kind,
                 key, label);
        continue;
      }
      if (!Reaches(adj, n, i, j))
        adj[i][j] = true;
      PushEdge(g, static_cast<uint8_t>(i), static_cast<uint8_t>(j), kind, key,
               label);
    }
  }
  // Kahn with lowest-index-first ready selection (deterministic topo order).
  uint8_t indeg[16]{};
  for (size_t a = 0; a < n; ++a) {
    for (size_t b = 0; b < n; ++b) {
      if (adj[a][b])
        ++indeg[b];
    }
  }
  bool done[16]{};
  uint8_t placed = 0;
  while (placed < n) {
    int pick = -1;
    for (size_t i = 0; i < n; ++i) {
      if (!done[i] && indeg[i] == 0) {
        pick = static_cast<int>(i);
        break;
      }
    }
    if (pick < 0) {
      int a = -1;
      int b = -1;
      for (size_t i = 0; i < n && (a < 0 || b < 0); ++i) {
        if (!done[i]) {
          if (a < 0)
            a = static_cast<int>(i);
          else
            b = static_cast<int>(i);
        }
      }
      SetErr(err, err_cap, a >= 0 ? descs[a].name : "?",
             "' is in an order cycle with '", b >= 0 ? descs[b].name : "?");
      return BuildRc::kCycle;
    }
    done[pick] = true;
    g.topo[placed++] = static_cast<uint8_t>(pick);
    for (size_t b = 0; b < n; ++b) {
      if (adj[pick][b] && indeg[b] > 0)
        --indeg[b];
    }
  }
  for (uint8_t t = 0; t < placed; ++t) {
    const uint8_t b = g.topo[t];
    for (uint8_t tt = 0; tt < t; ++tt) {
      const uint8_t a = g.topo[tt];
      if (adj[a][b] && g.level[b] < g.level[a] + 1) {
        g.level[b] = static_cast<uint8_t>(g.level[a] + 1);
        if (g.level[b] > g.max_level)
          g.max_level = g.level[b];
      }
    }
  }
  return BuildRc::kOk;
}

// One system invocation: guard, zone, thunk, trace (shared state by pointer).
inline void RunSingle(RunCtx &shared, const SysDesc &d, uint8_t idx) noexcept {
  RunCtx rt = shared;
  rt.sys_idx = idx;
  rt.sys_name = d.name;
#if !defined(NDEBUG)
  bool guard_ok = true;
  // Holds taken by this system (unwound below on conflict; Exit only ever
  // releases our own holds, never another system's).
  const void *entered[SysDesc::kMaxAccess * 2]{};
  bool entered_write[SysDesc::kMaxAccess * 2]{};
  uint8_t n_entered = 0;
  auto note_entered = [&](const void *res, bool write) noexcept {
    if (n_entered < SysDesc::kMaxAccess * 2) {
      entered[n_entered] = res;
      entered_write[n_entered] = write;
      ++n_entered;
    }
  };
  if (rt.guard != nullptr) {
    for (uint8_t i = 0; i < d.n_reads && guard_ok; ++i) {
      // Self read+write (read-modify-write) holds the key once, as a write:
      // the guard reports conflicts between two systems, never with itself.
      bool also_written = false;
      for (uint8_t j = 0; j < d.n_writes; ++j) {
        if (d.writes[j] == d.reads[i]) {
          also_written = true;
          break;
        }
      }
      if (also_written)
        continue;
      // Write<Orders> targets the system's private slice, never shared
      // storage: guarding it by the common ResId<Orders> key would fake a
      // conflict between two parallel order producers in one wave. The
      // graph already excludes Orders from write-write keys, so the guard
      // skips it too (Read<Orders> cannot be declared; kept for symmetry).
      if (IsOrdersKey(d.reads[i]))
        continue;
      if (rt.guard->Enter(d.reads[i], d.name,
                           ResName(rt.reg, d.reads[i], d.read_names[i]),
                           false) != 0)
        guard_ok = false;
      else
        note_entered(d.reads[i], false);
    }
    for (uint8_t i = 0; i < d.n_writes && guard_ok; ++i) {
      if (IsOrdersKey(d.writes[i]))
        continue;
      if (rt.guard->Enter(d.writes[i], d.name,
                           ResName(rt.reg, d.writes[i], d.write_names[i]),
                           true) != 0)
        guard_ok = false;
      else
        note_entered(d.writes[i], true);
    }
    if (!guard_ok) {
      // Serialize reporting under the guard spinlock: FormatConflict reads
      // the conflict parties Enter wrote under the same lock, and the
      // shared message cell is written by every conflicting wave thread.
      rt.guard->Lock();
      char msg[192]{};
      rt.guard->FormatConflict(msg, sizeof(msg));
      size_t n = 0;
      while (msg[n] != '\0' && n + 1 < sizeof(shared.conflict_msg)) {
        shared.conflict_msg[n] = msg[n];
        ++n;
      }
      if (n < sizeof(shared.conflict_msg))
        shared.conflict_msg[n] = '\0';
      shared.has_conflict = true;
      rt.guard->Unlock();
      for (uint8_t i = 0; i < n_entered; ++i)
        rt.guard->Exit(entered[i], d.name, entered_write[i]);
      return;
    }
  }
#endif
  {
    // Zone name is "sys/<system>" so system waves stay distinct from
    // plugin handlers in the profiler. Stack buffer only: ScopedZone
    // consumes the view synchronously in BeginZone.
    char zone_name[96]{};
    size_t zn = 0;
    const char *p = "sys/";
    while (*p != '\0' && zn + 1 < sizeof(zone_name))
      zone_name[zn++] = *p++;
    const char *nm = (d.name != nullptr) ? d.name : "?";
    while (*nm != '\0' && zn + 1 < sizeof(zone_name))
      zone_name[zn++] = *nm++;
    dota::profiler::ScopedZone zone{std::string_view(zone_name, zn)};
    d.thunk(rt);
  }
#if !defined(NDEBUG)
  if (rt.guard != nullptr) {
    for (uint8_t i = 0; i < d.n_writes; ++i) {
      if (IsOrdersKey(d.writes[i]))
        continue; // never entered above (private slice): nothing to release
      rt.guard->Exit(d.writes[i], d.name, true);
    }
    for (uint8_t i = 0; i < d.n_reads; ++i) {
      bool also_written = false;
      for (uint8_t j = 0; j < d.n_writes; ++j) {
        if (d.writes[j] == d.reads[i]) {
          also_written = true;
          break;
        }
      }
      if (!also_written && !IsOrdersKey(d.reads[i]))
        rt.guard->Exit(d.reads[i], d.name, false);
    }
  }
#endif
  if (rt.trace != nullptr && rt.trace->buf != nullptr) {
    const uint32_t s = rt.trace->next.fetch_add(1, std::memory_order_relaxed);
    if (s < rt.trace->cap) {
      uint64_t task = 0;
      if (dota::detail::g_Api && dota::detail::g_Api->Jobs_CurrentTask)
        task = dota::detail::g_Api->Jobs_CurrentTask();
      rt.trace->buf[s] = Trace::Entry{idx, s, task};
    }
  }
}

// One wave of independent systems (parallel fan-out, synchronous join).
struct WaveJob {
  RunCtx *rt = nullptr;
  const SysDesc *descs = nullptr;
  const uint8_t *members = nullptr;
  uint8_t count = 0;

  static void RunOne(void *ctx, uint32_t i) noexcept {
    auto *w = static_cast<WaveJob *>(ctx);
    if (w == nullptr || i >= w->count)
      return;
    RunSingle(*w->rt, w->descs[w->members[i]], w->members[i]);
  }
};

// Manual text assembly for Describe (caller buffer, no CRT formatting).
inline size_t AppendText(char *out, size_t cap, size_t n,
                         const char *s) noexcept {
  if (s == nullptr || out == nullptr)
    return n;
  while (*s != '\0' && n + 1 < cap) {
    out[n++] = *s++;
  }
  return n;
}

// Manual decimal assembly for Describe (caller buffer, no CRT formatting).
inline size_t AppendU64(char *out, size_t cap, size_t n,
                        uint64_t v) noexcept {
  char rev[20]{};
  size_t rn = 0;
  do {
    rev[rn++] = static_cast<char>('0' + (v % 10u));
    v /= 10u;
  } while (v != 0u && rn < sizeof(rev));
  while (rn != 0u && n + 1 < cap)
    out[n++] = rev[--rn];
  return n;
}

} // namespace dota::sys::detail_sys

// Fence (tools/api_docs.py): flushes the namespace scope above; also pins
// the wave-table budget (levels, topo order and conflict edges are fixed).
static_assert(dota::sys::detail_sys::Graph::kMaxEdges >= 32,
              "sys: Graph edge table budget drifted");

namespace fn {

// What: per-run counters (waves, systems, merged orders, trace fill).
// Low-level: plain values filled by Systems::Run, no verbs.
// Cost: O(1), no allocations.
// Thread: the calling thread only (filled before Run returns).
struct RunStats {
  bool ok = false;
  uint8_t waves = 0;
  uint8_t systems = 0;
  size_t orders = 0;
  size_t dropped_orders = 0;
  uint32_t traced = 0;
};

// Declared system graph: conflict-free systems share a wave (parallel),
// conflicting ones serialize in deterministic topo order (explicit edges
// first, conflict edges point from the lower to the higher ID; R-09).
// Steals never change the merged order because every system writes a
// private slice and Run concatenates slices in ID order (R-18).
template <typename... Ss> struct Systems {
  static constexpr size_t kCount = sizeof...(Ss);
  static_assert(kCount > 0 && kCount <= 16,
                "fn::Systems needs 1..16 systems (fixed wave tables)");
  dota::sys::detail_sys::SysDesc descs_[kCount]{};

  // What: validates order edges and reports cycles/duplicates/unknowns.
  // Low-level: Kahn over the explicit + conflict edges, no verbs.
  // Cost: O(systems^2), no allocations.
  // Thread: any; call before Run (Run re-checks without messages).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(systems^2), no allocations.
  // Source: —
  // Since: —
  bool Validate(char *err, size_t err_cap) const noexcept {
    dota::sys::detail_sys::Graph g{};
    return dota::sys::detail_sys::BuildGraph(descs_, kCount, g, err,
                                             err_cap) ==
           dota::sys::detail_sys::BuildRc::kOk;
  }

  // What: runs all waves (parallel intra-wave; one deterministic topo
  // pass when rt.deterministic) and merges private order slices in
  // system-ID order; time comes from the tick, rng is forked per system
  // from SeedForTick(tick, plugin) salted with the system index.
  // Low-level: Jobs_ParallelFor fan-out (sequential fallback), one
  // ScopedZone per system, no allocations.
  // Cost: O(systems + orders), no allocations.
  // Thread: the calling (game) thread; systems run on pool workers.
  // Unit: —
  // Thread level: Game
  // Phase: —
  // Price: Cheap — O(systems + orders), no allocations.
  // Source: —
  // Since: —
  RunStats Run(dota::sys::RunCtx &rt) const noexcept {
    namespace dd = dota::sys::detail_sys;
    RunStats st{};
    dd::Graph g{};
    if (dd::BuildGraph(descs_, kCount, g, nullptr, 0) != dd::BuildRc::kOk)
      return st;
    st.systems = static_cast<uint8_t>(kCount);
    st.waves = static_cast<uint8_t>(g.max_level + 1);
    rt.out_count = 0;
    rt.dropped_orders = 0;
    rt.has_conflict = false;
    rt.time = fn::GameTime::FromTick(fn::Tick{static_cast<int32_t>(rt.tick)});
    bool need_slices = false;
    for (size_t i = 0; i < kCount; ++i) {
      for (uint8_t w = 0; w < descs_[i].n_writes; ++w) {
        if (descs_[i].writes[w] ==
            dd::ResId<dota::sys::Orders>()) {
          need_slices = true;
        }
      }
    }
    if (need_slices) {
      FN_ASSERT(rt.slices != nullptr && rt.n_slices >= kCount,
                "sys::Systems::Run with Write<Orders> needs slices >= systems");
      if (rt.slices == nullptr || rt.n_slices < kCount)
        return st;
      for (size_t i = 0; i < kCount; ++i)
        rt.slices[i].count = 0;
    }
    if (rt.deterministic) {
      // Deterministic mode: fixed topo order (explicit After/Before edges
      // first, lowest ID breaks ties) — no waves, no fan-out. ID order
      // alone would violate explicit edges that run against the IDs.
      for (uint8_t t = 0; t < g.n; ++t)
        dd::RunSingle(rt, descs_[g.topo[t]], g.topo[t]);
    } else {
      for (uint8_t lv = 0; lv <= g.max_level; ++lv) {
        uint8_t members[16]{};
        uint8_t m = 0;
        for (uint8_t t = 0; t < g.n; ++t) {
          const uint8_t s = g.topo[t];
          if (g.level[s] == lv)
            members[m++] = s;
        }
        if (m == 0)
          continue;
        if (m > 1 && dota::detail::g_Api != nullptr &&
            dota::detail::g_Api->Jobs_ParallelFor != nullptr) {
          dd::WaveJob job{&rt, descs_, members, m};
          dota::detail::g_Api->Jobs_ParallelFor(m, &dd::WaveJob::RunOne, &job);
        } else {
          for (uint8_t k = 0; k < m; ++k)
            dd::RunSingle(rt, descs_[members[k]], members[k]);
        }
      }
    }
    if (need_slices) {
      // slices is non-null here (the null case returned above).
      if (rt.out == nullptr) {
        // No merge sink: every produced slice is lost — count it as dropped
        // instead of reporting orders=0 with no signal.
        for (size_t i = 0; i < kCount; ++i)
          rt.dropped_orders += rt.slices[i].count;
      } else {
        for (size_t i = 0; i < kCount; ++i) {
          dota::sys::Orders &sl = rt.slices[i];
          for (size_t k = 0; k < sl.count; ++k) {
            if (rt.out_count < rt.out_cap)
              rt.out[rt.out_count++] = sl.buf[k];
            else
              ++rt.dropped_orders;
          }
        }
      }
    }
    st.orders = rt.out_count;
    st.dropped_orders = rt.dropped_orders;
    st.ok = !rt.has_conflict;
    if (rt.trace != nullptr) {
      const uint32_t n =
          rt.trace->next.load(std::memory_order_relaxed);
      st.traced = n < rt.trace->cap ? n : static_cast<uint32_t>(rt.trace->cap);
    }
    return st;
  }

  // What: dumps the graph (nodes, edges, waves) and poll counters as text.
  // Low-level: manual copy into the caller buffer, no verbs.
  // Cost: O(systems^2 + polls), no allocations.
  // Thread: any; call when no run is in flight (or accept a best-effort read).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(systems^2 + polls), no allocations.
  // Source: —
  // Since: —
  size_t Describe(char *out, size_t cap, const dota::sys::Registry *reg,
                  const dota::sys::PollTracker *polls) const noexcept {
    namespace dd = dota::sys::detail_sys;
    size_t n = 0;
    dd::Graph g{};
    char err[192]{};
    if (dd::BuildGraph(descs_, kCount, g, err, sizeof(err)) !=
        dd::BuildRc::kOk) {
      n = dd::AppendText(out, cap, n, "sys-graph invalid: ");
      n = dd::AppendText(out, cap, n, err);
      n = dd::AppendText(out, cap, n, "\n");
      if (out != nullptr && cap != 0) {
        if (n < cap)
          out[n] = '\0';
        else
          out[cap - 1] = '\0';
      }
      return n;
    }
    n = dd::AppendText(out, cap, n, "sys-graph systems=");
    n = dd::AppendU64(out, cap, n, kCount);
    n = dd::AppendText(out, cap, n, " waves=");
    n = dd::AppendU64(out, cap, n, static_cast<uint64_t>(g.max_level) + 1);
    n = dd::AppendText(out, cap, n, "\n");
    for (size_t i = 0; i < kCount; ++i) {
      const dd::SysDesc &d = descs_[i];
      n = dd::AppendText(out, cap, n, "sys ");
      n = dd::AppendU64(out, cap, n, i);
      n = dd::AppendText(out, cap, n, " '");
      n = dd::AppendText(out, cap, n, d.name);
      n = dd::AppendText(out, cap, n, "' phase=");
      n = dd::AppendU64(out, cap, n,
                        static_cast<uint64_t>(d.phase));
      n = dd::AppendText(out, cap, n, " wave=");
      n = dd::AppendU64(out, cap, n, g.level[i]);
      n = dd::AppendText(out, cap, n, " reads=[");
      for (uint8_t r = 0; r < d.n_reads; ++r) {
        if (r != 0)
          n = dd::AppendText(out, cap, n, ",");
        n = dd::AppendText(out, cap, n,
                           dd::ResName(reg, d.reads[r], d.read_names[r]));
      }
      n = dd::AppendText(out, cap, n, "] writes=[");
      for (uint8_t w = 0; w < d.n_writes; ++w) {
        if (w != 0)
          n = dd::AppendText(out, cap, n, ",");
        n = dd::AppendText(out, cap, n,
                           dd::ResName(reg, d.writes[w], d.write_names[w]));
      }
      n = dd::AppendText(out, cap, n, "]\n");
    }
    for (uint8_t e = 0; e < g.n_edges; ++e) {
      const dd::Edge &ed = g.edges[e];
      n = dd::AppendText(out, cap, n, "edge ");
      n = dd::AppendU64(out, cap, n, ed.from);
      n = dd::AppendText(out, cap, n, " -> ");
      n = dd::AppendU64(out, cap, n, ed.to);
      n = dd::AppendText(out, cap, n, " ");
      n = dd::AppendText(out, cap, n,
                         ed.kind == 0   ? "order"
                         : ed.kind == 1 ? "write-write"
                                        : "read-write");
      n = dd::AppendText(out, cap, n, ":");
      n = dd::AppendText(out, cap, n, dd::ResName(reg, ed.key, ed.label));
      n = dd::AppendText(out, cap, n, "\n");
    }
    if (g.truncated) {
      n = dd::AppendText(out, cap, n, "edges truncated at ");
      n = dd::AppendU64(out, cap, n,
                        static_cast<uint64_t>(dd::Graph::kMaxEdges));
      n = dd::AppendText(out, cap, n, "\n");
    }
    if (polls != nullptr) {
      for (size_t i = 0; i < polls->n; ++i) {
        n = dd::AppendText(out, cap, n, "poll '");
        n = dd::AppendText(out, cap, n, polls->entries[i].name);
        n = dd::AppendText(out, cap, n, "' polls=");
        n = dd::AppendU64(out, cap, n, polls->entries[i].polls);
        n = dd::AppendText(out, cap, n, " changed=");
        n = dd::AppendU64(out, cap, n, polls->entries[i].changed);
        n = dd::AppendText(out, cap, n, "\n");
      }
    } else {
      n = dd::AppendText(out, cap, n, "polls none\n");
    }
    if (out != nullptr && cap != 0) {
      if (n < cap)
        out[n] = '\0';
      else
        out[cap - 1] = '\0';
    }
    return n;
  }

  // Note: not constexpr (MakeDesc/FillAccess/AppendKey run at graph-build
  // time; only the System nodes themselves are constexpr).
  Systems(Ss... ss) noexcept
      : descs_{dota::sys::detail_sys::MakeDesc(ss)...} {}
};

// What: deduces Systems<Ss...> from System nodes (one graph object).
// Low-level: class template argument deduction, no verbs.
// Cost: none (compile time).
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: none (compile time).
// Source: —
// Since: —
template <typename... Ss> Systems(Ss...) -> Systems<Ss...>;

} // namespace fn
