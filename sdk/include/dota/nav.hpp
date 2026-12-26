#pragma once

// Shared navigation model + worker-side pathfinding (plan_v3 O-15, O-16, A-13).
//
// The host owns the single navigation model (NavHostModel, double-buffered
// on the host and refreshed from the obstacle registry; the Nav_* verb layer
// is served from its Pin(), so the common plugin path needs no per-plugin
// model). All solvers here are pure over a snapshot: no verbs, no
// allocation, no exceptions, no RTTI — safe on any worker thread in both
// Direct and COFF builds. Plugins that need custom edges (Blink/TP tails,
// danger weights) build their own snapshot through the existing GridNav
// verbs (RebuildFromLive) and solve worker-side; the host snapshot itself
// stays host-side (a Pin()-over-ABI verb is future ABI growth, not this
// change). Async vocabulary (Task<Path> coroutines, worker-bound senders)
// lives in <dota/nav_async.hpp> on top of these solvers. The only
// live-world helpers (NearestWalkableLive) read the Any-thread
// GridNav::IsTraversable verb: existing Nav_*/GridNav_* verbs are reused,
// none added.

#include "dota/services.hpp"
#include "dota/types.hpp"
#include "dota/units.hpp"
#include "fn/estimate.hpp"
#include "fn/fault.hpp"
#include "fn/lru_cache.hpp"
#include "fn/option.hpp"
#include "fn/result.hpp"

#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>

namespace dota::nav {

// What: tree occupancy of a cell (O-15: live, cut, regrow time).
// Low-level: caller/host-filled value, no verbs.
// Cost: one byte inside Cell.
// Thread: any; mutation bumps the snapshot version.
enum class TreeState : uint8_t { None = 0, Alive = 1, Cut = 2 };

// What: which graph edge produced a route (O-16 ability edges).
// Low-level: vocabulary only, no verbs.
// Cost: one byte inside Path.
// Thread: any.
enum class EdgeKind : uint8_t { Walk = 0, Blink = 1, Force = 2, Tp = 3, Travel = 4, Dash = 5 };

// What: cell flag bits (walkable base layer, dynamic blocker overlay).
// Low-level: none, plain masks over Cell::flags.
// Cost: zero (compile-time).
// Thread: any.
inline constexpr uint8_t kCellWalkable = 1u << 0;
inline constexpr uint8_t kCellBlockedDyn = 1u << 1;

// What: diagonal step length in cells (octile heuristic scale).
// Low-level: none, pure math constant.
// Cost: zero (compile-time).
// Thread: any.
inline constexpr float kDiagonalStep = 1.41421356f;

// What: coarse-stride ceiling for SolveHierarchical (O-16 HPA*-lite).
// Low-level: none, pure tuning.
// Cost: zero (compile-time).
// Thread: any.
inline constexpr uint32_t kMaxCoarseStride = 8u;

// What: one navigation cell: height, danger/fog fields, zone, tree state.
// Low-level: host/GridNav-filled value; plugins mutate synthetic copies.
// Cost: 20 bytes, trivially copyable.
// Thread: any; every setter below bumps the snapshot version.
struct Cell {
  float height = 0.0f;
  float danger = 0.0f;
  float fog = 0.0f;
  uint16_t zone = 0;
  uint8_t flags = kCellWalkable;
  uint8_t tree = static_cast<uint8_t>(TreeState::None);
  uint32_t regrow_tick = 0;

  constexpr bool operator==(const Cell &) const noexcept = default;
};

// What: cell coordinates (x right, y up in snapshot space).
// Low-level: none, plain index pair.
// Cost: 8 bytes, trivially copyable.
// Thread: any.
struct CellPos {
  uint32_t x = 0;
  uint32_t y = 0;

  constexpr bool operator==(const CellPos &) const noexcept = default;
};

// What: unit movement profile (O-15: size, flight, tree/phase walking).
// Low-level: caller-filled from KV/schema by the plugin, no verbs.
// Cost: 8 bytes, trivially copyable.
// Thread: any.
struct UnitProfile {
  Distance radius{};
  bool flying = false;
  bool tree_walker = false;
  bool phased = false;

  constexpr bool operator==(const UnitProfile &) const noexcept = default;
};

// What: per-solve costs and limits (speed, danger/fog weights, climbing).
// Low-level: none, pure tuning carried by the caller.
// Cost: plain value, copied per solve.
// Thread: any.
struct SolveOpts {
  Speed speed{300.0f};
  float danger_weight = 0.0f;
  float fog_weight = 0.0f;
  float climb_per_unit = 0.0f;
  Distance max_climb{512.0f};
  UnitProfile profile{};
  // What: zone id treated as blocked by every solver (-1 disables).
  // Low-level: none, plain cell-zone compare in TryStep.
  // Cost: one compare per step, no allocation.
  // Thread: any; part of the route-cache key.
  int32_t avoid_zone = -1;

  constexpr bool operator==(const SolveOpts &) const noexcept = default;
};

// What: ability/item mobility ready state (O-16 edges with cost + readiness).
// Low-level: plugin fills readiness from its own cooldown/mana reads.
// Cost: plain value, copied per solve.
// Thread: any.
struct Mobility {
  bool blink_ready = false;
  Distance blink_range{1200.0f};
  Duration blink_cast{0.2f};
  bool force_ready = false;
  Distance force_range{600.0f};
  Duration force_cast{0.2f};
  bool tp_ready = false;
  Duration tp_cast{3.0f};
  bool travel_ready = false;
  Duration travel_cast{3.0f};
  bool dash_ready = false;
  Distance dash_range{0.0f};
  Duration dash_cast{0.2f};

  constexpr bool operator==(const Mobility &) const noexcept = default;
};

// What: route result: world waypoints, time cost, used edge (O-16).
// Low-level: none, plain value filled by Solve*.
// Cost: Cap waypoints inline, trivially copyable.
// Thread: any.
template <size_t Cap = 256> struct Path {
  static_assert(Cap > 0, "dota::nav::Path capacity must be > 0");
  Vec3 pts[Cap]{};
  uint32_t n = 0;
  float cost_time = 0.0f;
  EdgeKind edge = EdgeKind::Walk;
  Vec3 edge_from{};
  Vec3 edge_to{};

  constexpr bool operator==(const Path &) const noexcept = default;
};

// What: shared model view over caller/host-owned cells (O-15).
// Low-level: raw pointer + dims; the host version points at its own model,
//   workers get a snapshot copy. No verbs, no ownership.
// Cost: one pointer + scalars; solvers read O(visited) cells.
// Thread: any while no setter runs alongside a solve.
struct NavSnapshot {
  Cell *cells = nullptr;
  uint32_t w = 0;
  uint32_t h = 0;
  Vec3 origin{};
  float cell_world = 64.0f;
  uint64_t version = 0;
  // What: bind generation, bumped by NavHostModel::Attach (O-16 rebind key).
  // Low-level: plain counter, part of the RouteCache identity.
  // Cost: zero (compile-time).
  // Thread: owning thread only; hand-rolled snapshots keep 0.
  uint64_t bind_epoch = 0;

  // What: true when (x, y) names a cell of this snapshot.
  // Low-level: bounds compare, no verbs.
  // Cost: O(1), no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  constexpr bool InBounds(uint32_t x, uint32_t y) const noexcept {
    return x < w && y < h;
  }

  // What: cell reference; caller must have checked InBounds.
  // Low-level: pointer arithmetic, no verbs. Raw stores through this
  //   reference bypass versioning: call MarkChanged() after a batch of
  //   direct writes, otherwise RouteCache keeps serving the stale version.
  // Cost: O(1), no allocation.
  // Thread: any while no setter runs alongside.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  Cell &At(uint32_t x, uint32_t y) noexcept { return cells[y * w + x]; }

  // What: cell reference (const); caller must have checked InBounds.
  // Low-level: pointer arithmetic, no verbs.
  // Cost: O(1), no allocation.
  // Thread: any while no setter runs alongside.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  const Cell &At(uint32_t x, uint32_t y) const noexcept {
    return cells[y * w + x];
  }

  // What: world position of a cell center, ground height included.
  // Low-level: arithmetic over origin/cell_world plus the cell height field.
  // Cost: O(1), no allocation. Caller must have checked InBounds.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation. Caller must have checked InBounds.
  // Source: —
  // Since: —
  Vec3 CellToWorld(CellPos c) const noexcept {
    return Vec3{origin.x + (static_cast<float>(c.x) + 0.5f) * cell_world,
                origin.y + (static_cast<float>(c.y) + 0.5f) * cell_world,
                origin.z + At(c.x, c.y).height};
  }

  // What: cell containing a world point; empty when outside the snapshot.
  // Low-level: arithmetic over origin/cell_world, no verbs.
  // Cost: O(1), no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  fn::Option<CellPos> WorldToCell(Vec3 p) const noexcept {
    if (!(cell_world > 0.0f)) {
      return fn::Option<CellPos>{};
    }
    const float fx = (p.x - origin.x) / cell_world;
    const float fy = (p.y - origin.y) / cell_world;
    // Range gate before the float->int32 cast: NaN fails the comparison,
    // huge/inf coordinates return empty instead of UB.
    if (!(fx > -2147483520.0f && fx < 2147483520.0f &&
          fy > -2147483520.0f && fy < 2147483520.0f)) {
      return fn::Option<CellPos>{};
    }
    int32_t ix = static_cast<int32_t>(fx);
    int32_t iy = static_cast<int32_t>(fy);
    if (fx < 0.0f && static_cast<float>(ix) != fx) {
      --ix;
    }
    if (fy < 0.0f && static_cast<float>(iy) != fy) {
      --iy;
    }
    if (ix < 0 || iy < 0) {
      return fn::Option<CellPos>{};
    }
    const uint32_t x = static_cast<uint32_t>(ix);
    const uint32_t y = static_cast<uint32_t>(iy);
    if (!InBounds(x, y)) {
      return fn::Option<CellPos>{};
    }
    fn::Option<CellPos> out;
    out = CellPos{x, y};
    return out;
  }

  // What: bump the change version (re-plans and caches key off it).
  // Low-level: counter increment, no verbs.
  // Cost: O(1), no allocation.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  void MarkChanged() noexcept { ++version; }

  // What: set base walkability of one cell (O-15 tick updates).
  // Low-level: field store + version bump, no verbs.
  // Cost: O(1), no allocation.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  void SetWalkable(uint32_t x, uint32_t y, bool v) noexcept {
    if (cells == nullptr || !InBounds(x, y)) {
      return;
    }
    if (v) {
      At(x, y).flags =
          static_cast<uint8_t>(At(x, y).flags | kCellWalkable);
    } else {
      At(x, y).flags =
          static_cast<uint8_t>(At(x, y).flags & ~kCellWalkable);
    }
    MarkChanged();
  }

  // What: set ground height of one cell (O-15 height/cliffs).
  // Low-level: field store + version bump, no verbs.
  // Cost: O(1), no allocation.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  void SetHeight(uint32_t x, uint32_t y, float z) noexcept {
    if (cells == nullptr || !InBounds(x, y)) {
      return;
    }
    At(x, y).height = z;
    MarkChanged();
  }

  // What: set danger value of one cell (host DangerField writes here).
  // Low-level: field store + version bump, no verbs.
  // Cost: O(1), no allocation.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  void SetDanger(uint32_t x, uint32_t y, float d) noexcept {
    if (cells == nullptr || !InBounds(x, y)) {
      return;
    }
    At(x, y).danger = d;
    MarkChanged();
  }

  // What: set fog value of one cell (1 = hidden, PreferFog reads it).
  // Low-level: field store + version bump, no verbs.
  // Cost: O(1), no allocation.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  void SetFog(uint32_t x, uint32_t y, float f) noexcept {
    if (cells == nullptr || !InBounds(x, y)) {
      return;
    }
    At(x, y).fog = f;
    MarkChanged();
  }

  // What: set zone id of one cell (O-19 ids assigned by the caller).
  // Low-level: field store + version bump, no verbs.
  // Cost: O(1), no allocation.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  void SetZone(uint32_t x, uint32_t y, uint16_t z) noexcept {
    if (cells == nullptr || !InBounds(x, y)) {
      return;
    }
    At(x, y).zone = z;
    MarkChanged();
  }

  // What: set tree state of one cell (O-15 live/cut + regrow tick).
  // Low-level: field store + version bump, no verbs.
  // Cost: O(1), no allocation.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  void SetTree(uint32_t x, uint32_t y, TreeState s,
               uint32_t regrow_tick = 0) noexcept {
    if (cells == nullptr || !InBounds(x, y)) {
      return;
    }
    At(x, y).tree = static_cast<uint8_t>(s);
    At(x, y).regrow_tick = regrow_tick;
    MarkChanged();
  }

  // What: set a dynamic blocker overlay bit (Fissure/Wall/Sprout, O-15).
  // Low-level: field store + version bump, no verbs.
  // Cost: O(1), no allocation.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  void SetBlocked(uint32_t x, uint32_t y, bool v) noexcept {
    if (cells == nullptr || !InBounds(x, y)) {
      return;
    }
    if (v) {
      At(x, y).flags =
          static_cast<uint8_t>(At(x, y).flags | kCellBlockedDyn);
    } else {
      At(x, y).flags =
          static_cast<uint8_t>(At(x, y).flags & ~kCellBlockedDyn);
    }
    MarkChanged();
  }

  // What: clear all dynamic blocker bits (end of a game tick).
  // Low-level: linear flag pass + one version bump, no verbs.
  // Cost: O(cells), no allocation.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(cells), no allocation.
  // Source: —
  // Since: —
  void ClearDynamic() noexcept {
    if (cells == nullptr) {
      return;
    }
    const size_t n = static_cast<size_t>(w) * static_cast<size_t>(h);
    for (size_t i = 0; i < n; ++i) {
      cells[i].flags =
          static_cast<uint8_t>(cells[i].flags & ~kCellBlockedDyn);
    }
    MarkChanged();
  }
};

// What: host-owned navigation model (O-15 shared model on the host).
// Low-level: never allocates; Attach/AttachDouble borrow host-owned cells,
//   workers Pin() the front view. No verbs except RebuildFromLive.
// Cost: pointers + scalars; ApplyTick/RebuildFromLive are O(cells) once per
//   game tick, Pin/Flip are O(1).
// Thread: every mutating member on the owning (host) thread only. Between
//   two Flip() calls the host touches the back buffer only and workers read
//   the front buffer only, so a Pin() stays valid until the next Flip().
//   Flip() itself runs at the tick barrier (no solve in flight). The
//   double-buffered tick order is RebuildFromLive, then ApplyTick, then
//   Flip: ApplyTick targets the back buffer while it exists, so the front
//   view never mutates under a pinned worker solve.
struct NavHostModel {
  NavSnapshot view{};
  uint32_t tick_now = 0;
  Cell *back = nullptr;
  uint64_t attach_seq_ = 0;

  // What: bind host-owned storage (no copy, no ownership taken).
  // Low-level: pointer + scalar stores, version reset, bind-epoch bump so a
  //   rebind of the same storage never aliases a cached route, no verbs.
  // Cost: O(1), no allocation.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  void Attach(Cell *cells, uint32_t w, uint32_t h, Vec3 origin,
              float cell_world) noexcept {
    view.cells = cells;
    view.w = w;
    view.h = h;
    view.origin = origin;
    view.cell_world = cell_world;
    view.version = 0;
    view.bind_epoch = ++attach_seq_;
    tick_now = 0;
    back = nullptr;
  }

  // What: bind host-owned double-buffered storage (no copy, no ownership).
  // Low-level: pointer + scalar stores for both buffers, version reset,
  //   no verbs. Both buffers hold w*h cells owned by the host.
  // Cost: O(1), no allocation.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  void AttachDouble(Cell *front, Cell *keep, uint32_t w, uint32_t h,
                    Vec3 origin, float cell_world) noexcept {
    Attach(front, w, h, origin, cell_world);
    back = keep;
  }

  // What: immutable snapshot for one worker solve (O-16 snapshot pinning).
  // Low-level: struct copy of the front view (pointer + scalars), no verbs.
  // Cost: O(1), no allocation.
  // Thread: any; the pinned front buffer is valid until the next Flip()
  //   (single-buffer Attach: until the next host setter/ApplyTick).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  NavSnapshot Pin() const noexcept { return view; }

  // What: refresh walkability from live GridNav into the back buffer (tick).
  // Low-level: GridNav::IsTraversable per cell center (existing verb, none
  //   added); other fields (height, danger, fog, zone, trees) are carried
  //   over from the front buffer. Single-buffer Attach refreshes in place.
  // Cost: O(cells) IsTraversable probes, no allocation.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(cells) IsTraversable probes, no allocation.
  // Source: —
  // Since: —
  void RebuildFromLive() noexcept {
    if (view.cells == nullptr) {
      return;
    }
    Cell *dst = back != nullptr ? back : view.cells;
    if (dst == nullptr) {
      return;
    }
    if (dst != view.cells) {
      const size_t n =
          static_cast<size_t>(view.w) * static_cast<size_t>(view.h);
      for (size_t i = 0; i < n; ++i) {
        dst[i] = view.cells[i];
      }
    }
    for (uint32_t y = 0; y < view.h; ++y) {
      for (uint32_t x = 0; x < view.w; ++x) {
        const Vec3 c{view.origin.x + (static_cast<float>(x) + 0.5f) *
                                          view.cell_world,
                     view.origin.y + (static_cast<float>(y) + 0.5f) *
                                          view.cell_world,
                     dst[y * view.w + x].height};
        if (GridNav::IsTraversable(c)) {
          dst[y * view.w + x].flags =
              static_cast<uint8_t>(dst[y * view.w + x].flags | kCellWalkable);
        } else {
          dst[y * view.w + x].flags =
              static_cast<uint8_t>(dst[y * view.w + x].flags & ~kCellWalkable);
        }
      }
    }
  }

  // What: publish the refreshed back buffer (tick barrier, double-buffer).
  // Low-level: pointer swap + version bump, no verbs. Single-buffer Attach
  //   is a no-op (RebuildFromLive already wrote the front in place).
  // Cost: O(1), no allocation.
  // Thread: owning thread only, no solve in flight.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  void Flip() noexcept {
    if (back == nullptr || view.cells == nullptr) {
      return;
    }
    Cell *tmp = view.cells;
    view.cells = back;
    back = tmp;
    view.MarkChanged();
  }

  // What: per-tick host maintenance: cut trees regrow on schedule (O-15).
  // Low-level: linear pass over the tick buffer + one version bump when
  //   anything changed, no verbs. Double-buffered tick flow: RebuildFromLive
  //   (front -> back), then ApplyTick (back only), then Flip at the barrier.
  // Cost: O(cells), no allocation.
  // Thread: owning thread only. Single-buffer Attach keeps the old behavior
  //   (front mutated in place with a version bump).
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(cells), no allocation.
  // Source: —
  // Since: —
  void ApplyTick(uint32_t now_tick) noexcept {
    tick_now = now_tick;
    if (view.cells == nullptr) {
      return;
    }
    Cell *dst = back != nullptr ? back : view.cells;
    bool changed = false;
    const size_t n =
        static_cast<size_t>(view.w) * static_cast<size_t>(view.h);
    for (size_t i = 0; i < n; ++i) {
      Cell &c = dst[i];
      if (c.tree == static_cast<uint8_t>(TreeState::Cut) &&
          c.regrow_tick != 0 && now_tick >= c.regrow_tick) {
        c.tree = static_cast<uint8_t>(TreeState::Alive);
        c.regrow_tick = 0;
        changed = true;
      }
    }
    // Double-buffered: the version bump is Flip()'s job at the barrier, so
    // workers pinned on the front view never observe a torn version.
    if (changed && back == nullptr) {
      view.MarkChanged();
    }
  }
};

// What: passability of one cell for a unit profile (O-15 profile rule).
// Low-level: flag/tree/blocker reads, no verbs.
// Cost: O(1), no allocation.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), no allocation.
// Source: —
// Since: —
inline bool IsPassable(const NavSnapshot &s, uint32_t x, uint32_t y,
                       const UnitProfile &p) noexcept {
  if (s.cells == nullptr || !s.InBounds(x, y)) {
    return false;
  }
  const Cell &c = s.At(x, y);
  if ((c.flags & kCellWalkable) == 0) {
    return false;
  }
  if (!p.flying) {
    if ((c.flags & kCellBlockedDyn) != 0 && !p.phased) {
      return false;
    }
    if (c.tree == static_cast<uint8_t>(TreeState::Alive) &&
        !p.tree_walker) {
      return false;
    }
  }
  if (p.radius.units > s.cell_world && !p.flying) {
    // One-ring hard-block clearance for wide units (documented
    // approximation: exact footprint inflation stays host-side).
    if (x + 1 < s.w && (s.At(x + 1, y).flags & kCellWalkable) == 0) {
      return false;
    }
    if (x > 0 && (s.At(x - 1, y).flags & kCellWalkable) == 0) {
      return false;
    }
    if (y + 1 < s.h && (s.At(x, y + 1).flags & kCellWalkable) == 0) {
      return false;
    }
    if (y > 0 && (s.At(x, y - 1).flags & kCellWalkable) == 0) {
      return false;
    }
  }
  return true;
}

// What: caller-owned A* scratch (no allocation inside solvers).
// Low-level: plain spans; dist/parent/heap_pos/closed sized >= w*h,
//   heap sized >= w*h (decrease-key keeps one entry per cell max).
// Cost: allocated once by the caller, reused across solves.
// Thread: one solve at a time per scratch.
struct SolveScratch {
  std::span<float> dist;
  std::span<int32_t> parent;
  std::span<int32_t> heap_pos;
  std::span<uint8_t> closed;
  std::span<uint32_t> heap;
};

// What: scratch cell count for one snapshot shape (sizes all spans above).
// Low-level: 64-bit multiply, no verbs.
// Cost: O(1), no allocation.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), no allocation.
// Source: —
// Since: —
inline size_t ScratchCells(const NavSnapshot &s) noexcept {
  return static_cast<size_t>(s.w) * static_cast<size_t>(s.h);
}

namespace detail_nav {

// What: linear index of a cell.
// Low-level: arithmetic, no verbs.
// Cost: O(1), no allocation.
// Thread: any.
inline size_t NavIdx(const NavSnapshot &s, uint32_t x, uint32_t y) noexcept {
  return static_cast<size_t>(y) * static_cast<size_t>(s.w) +
         static_cast<size_t>(x);
}

// What: step time in seconds between adjacent cells (walk model).
// Low-level: arithmetic over cell_world/speed, no verbs.
// Cost: O(1), no allocation.
// Thread: any.
inline float StepTime(const NavSnapshot &s, const SolveOpts &o, bool diag,
                      uint32_t x0, uint32_t y0, uint32_t x1,
                      uint32_t y1) noexcept {
  const float len = (diag ? kDiagonalStep : 1.0f) * s.cell_world;
  float t = o.speed.ups > 0.0f ? len / o.speed.ups : 0.0f;
  const float dh = s.At(x1, y1).height - s.At(x0, y0).height;
  t += (dh >= 0.0f ? dh : -dh) * o.climb_per_unit;
  // Cell danger/fog values are a host-maintained non-negative field: a
  // negative VALUE would discount the step below the base time and break the
  // A* admissibility below, so it is clamped to zero on read. Negative
  // WEIGHTS stay a supported feature (PreferFog): they fall back to
  // Dijkstra in Heuristic instead.
  const float danger = s.At(x1, y1).danger > 0.0f ? s.At(x1, y1).danger : 0.0f;
  const float fog = s.At(x1, y1).fog > 0.0f ? s.At(x1, y1).fog : 0.0f;
  const float w = 1.0f + o.danger_weight * danger + o.fog_weight * fog;
  return t * (w > 0.0f ? w : 0.0f);
}

// What: true when the target cell sits in the avoided zone (O-15 zones).
// Low-level: two field compares, no verbs.
// Cost: O(1), no allocation.
// Thread: any.
inline bool ZoneBlocked(const NavSnapshot &s, const SolveOpts &o, uint32_t x,
                        uint32_t y) noexcept {
  return o.avoid_zone >= 0 &&
         s.At(x, y).zone == static_cast<uint16_t>(o.avoid_zone);
}

// What: cost of one orthogonal/diagonal step, empty when the step is
//   illegal (target impassable, diagonal corner blocked, avoided zone, or a
//   cliff above max_climb for a grounded unit). Single shared expansion
//   rule for Solve/Reachable/IsReachable/Hierarchical.
// Low-level: IsPassable + height compares + StepTime, no verbs.
// Cost: O(1), no allocation.
// Thread: any.
inline fn::Option<float> TryStep(const NavSnapshot &s, const SolveOpts &o,
                                 uint32_t cx, uint32_t cy, uint32_t ux,
                                 uint32_t uy, bool diag) noexcept {
  if (!IsPassable(s, ux, uy, o.profile)) {
    return fn::Option<float>{};
  }
  if (diag && (!IsPassable(s, cx, uy, o.profile) ||
               !IsPassable(s, ux, cy, o.profile))) {
    return fn::Option<float>{};
  }
  if (ZoneBlocked(s, o, ux, uy) ||
      (diag && (ZoneBlocked(s, o, cx, uy) || ZoneBlocked(s, o, ux, cy)))) {
    return fn::Option<float>{};
  }
  const float dh = s.At(ux, uy).height - s.At(cx, cy).height;
  const float ah = dh >= 0.0f ? dh : -dh;
  if (ah > o.max_climb.units && !o.profile.flying) {
    return fn::Option<float>{};
  }
  fn::Option<float> out;
  out = StepTime(s, o, diag, cx, cy, ux, uy);
  return out;
}

// What: octile distance in seconds (admissible A* heuristic).
// Low-level: arithmetic, no verbs.
// Cost: O(1), no allocation.
// Thread: any.
inline float Heuristic(const NavSnapshot &s, const SolveOpts &o, uint32_t x,
                       uint32_t y, uint32_t gx, uint32_t gy) noexcept {
  // Negative danger/fog weights discount steps below the base time, so the
  // plain octile time would overestimate and A* would keep a suboptimal
  // straight path (e.g. fog_weight < 0 never detours into fog). A negative
  // climb_per_unit discounts height steps the same way. Fall back to
  // Dijkstra (h = 0, always admissible) in those cases. Negative cell
  // VALUES never reach the cost: StepTime clamps them to zero on read.
  if (o.danger_weight < 0.0f || o.fog_weight < 0.0f ||
      o.climb_per_unit < 0.0f) {
    return 0.0f;
  }
  const uint32_t dx = x >= gx ? x - gx : gx - x;
  const uint32_t dy = y >= gy ? y - gy : gy - y;
  const uint32_t mn = dx < dy ? dx : dy;
  const uint32_t mx = dx < dy ? dy : dx;
  const float cells =
      static_cast<float>(mx) + (kDiagonalStep - 1.0f) * static_cast<float>(mn);
  return o.speed.ups > 0.0f ? cells * s.cell_world / o.speed.ups : 0.0f;
}

// What: push a cell onto the solver heap (binary heap, decrease-key).
// Low-level: index arithmetic over caller spans, no verbs.
// Cost: O(log n), no allocation.
// Thread: owning solve only.
inline void HeapPush(const SolveScratch &sc, const NavSnapshot &s,
                     const SolveOpts &o, uint32_t gx, uint32_t gy,
                     uint32_t x, uint32_t y, size_t &heap_n) noexcept {
  const size_t i = NavIdx(s, x, y);
  const int32_t at = sc.heap_pos[i];
  if (at >= 0) {
    int32_t k = at;
    while (k > 0) {
      const uint32_t pk = static_cast<uint32_t>(k - 1) / 2u;
      const uint32_t pi = sc.heap[pk];
      const uint32_t ci = sc.heap[static_cast<size_t>(k)];
      const float pf =
          sc.dist[pi] +
          Heuristic(s, o, static_cast<uint32_t>(pi % s.w),
                    static_cast<uint32_t>(pi / s.w), gx, gy);
      const float cf =
          sc.dist[ci] +
          Heuristic(s, o, static_cast<uint32_t>(ci % s.w),
                    static_cast<uint32_t>(ci / s.w), gx, gy);
      if (pf <= cf) {
        break;
      }
      sc.heap[static_cast<size_t>(k)] = pi;
      sc.heap[pk] = ci;
      sc.heap_pos[pi] = k;
      sc.heap_pos[ci] = static_cast<int32_t>(pk);
      k = static_cast<int32_t>(pk);
    }
    return;
  }
  size_t k = heap_n;
  sc.heap[k] = static_cast<uint32_t>(i);
  sc.heap_pos[i] = static_cast<int32_t>(k);
  ++heap_n;
  while (k > 0) {
    const size_t pk = (k - 1) / 2u;
    const uint32_t pi = sc.heap[pk];
    const uint32_t ci = sc.heap[k];
    const float pf =
        sc.dist[pi] +
        Heuristic(s, o, static_cast<uint32_t>(pi % s.w),
                  static_cast<uint32_t>(pi / s.w), gx, gy);
    const float cf =
        sc.dist[ci] +
        Heuristic(s, o, static_cast<uint32_t>(ci % s.w),
                  static_cast<uint32_t>(ci / s.w), gx, gy);
    if (pf <= cf) {
      break;
    }
    sc.heap[k] = pi;
    sc.heap[pk] = ci;
    sc.heap_pos[pi] = static_cast<int32_t>(k);
    sc.heap_pos[ci] = static_cast<int32_t>(pk);
    k = pk;
  }
}

// What: pop the best cell from the solver heap.
// Low-level: index arithmetic over caller spans, no verbs.
// Cost: O(log n), no allocation.
// Thread: owning solve only.
inline uint32_t HeapPop(const SolveScratch &sc, const NavSnapshot &s,
                        const SolveOpts &o, uint32_t gx, uint32_t gy,
                        size_t &heap_n) noexcept {
  const uint32_t top = sc.heap[0];
  --heap_n;
  if (heap_n > 0) {
    const uint32_t last = sc.heap[heap_n];
    sc.heap[0] = last;
    sc.heap_pos[last] = 0;
    size_t k = 0;
    for (;;) {
      const size_t l = k * 2u + 1u;
      const size_t r = l + 1u;
      size_t best = k;
      const auto f_at = [&](size_t kk) noexcept {
        const uint32_t ii = sc.heap[kk];
        return sc.dist[ii] +
               Heuristic(s, o, static_cast<uint32_t>(ii % s.w),
                         static_cast<uint32_t>(ii / s.w), gx, gy);
      };
      const float bf = f_at(best);
      if (l < heap_n && f_at(l) < bf) {
        best = l;
      }
      if (r < heap_n && f_at(r) < (best == k ? bf : f_at(best))) {
        best = r;
      }
      if (best == k) {
        break;
      }
      const uint32_t a = sc.heap[k];
      const uint32_t b = sc.heap[best];
      sc.heap[k] = b;
      sc.heap[best] = a;
      sc.heap_pos[a] = static_cast<int32_t>(best);
      sc.heap_pos[b] = static_cast<int32_t>(k);
      k = best;
    }
  }
  sc.heap_pos[top] = -1;
  return top;
}

// What: rebuild a world-space path from the parent chain.
// Low-level: parent walk + CellToWorld, no verbs.
// Cost: O(length), no allocation.
// Thread: owning solve only.
template <size_t Cap>
fn::Result<float, fn::Fault> BuildPath(const NavSnapshot &s,
                                       const SolveScratch &sc, uint32_t sx,
                                       uint32_t sy, uint32_t gx, uint32_t gy,
                                       float cost, Path<Cap> &out) noexcept {
  uint32_t rev[Cap];
  uint32_t rn = 0;
  uint32_t cx = gx;
  uint32_t cy = gy;
  for (;;) {
    if (rn >= Cap) {
      return fn::Result<float, fn::Fault>::MakeErr(
          fn::Fault::Make(fn::FaultCode::Overflow, "nav path over cap"));
    }
    rev[rn++] = cy * s.w + cx;
    if (cx == sx && cy == sy) {
      break;
    }
    const int32_t p = sc.parent[NavIdx(s, cx, cy)];
    if (p < 0) {
      return fn::Result<float, fn::Fault>::MakeErr(
          fn::Fault::Make(fn::FaultCode::NotFound, "nav chain broken"));
    }
    cx = static_cast<uint32_t>(p % static_cast<int32_t>(s.w));
    cy = static_cast<uint32_t>(p / static_cast<int32_t>(s.w));
  }
  out.n = rn;
  for (uint32_t i = 0; i < rn; ++i) {
    const uint32_t flat = rev[rn - 1u - i];
    out.pts[i] = s.CellToWorld(
        CellPos{flat % s.w, flat / s.w});
  }
  out.cost_time = cost;
  out.edge = EdgeKind::Walk;
  return fn::Result<float, fn::Fault>::MakeOk(cost);
}

} // namespace detail_nav

// What: shortest walk route on a snapshot (A*, O-16; worker entry point).
// Low-level: pure over snapshot + caller scratch; no verbs, no allocation.
// Cost: O(visited log visited) time, four O(cells) scratch fills per call.
// Thread: any; the snapshot must stay immutable for the call.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(visited log visited) time, four O(cells) scratch fills per call.
// Source: —
// Since: —
template <size_t Cap>
fn::Result<float, fn::Fault> Solve(const NavSnapshot &s, CellPos from,
                                   CellPos goal, const SolveOpts &o,
                                   const SolveScratch &sc,
                                   Path<Cap> &out) noexcept {
  out.n = 0;
  if (s.cells == nullptr || s.w == 0 || s.h == 0) {
    return fn::Result<float, fn::Fault>::MakeErr(
        fn::Fault::Make(fn::FaultCode::InvalidArg, "nav empty snapshot"));
  }
  const size_t n = ScratchCells(s);
  if (sc.dist.size() < n || sc.parent.size() < n || sc.heap_pos.size() < n ||
      sc.closed.size() < n || sc.heap.size() < n) {
    return fn::Result<float, fn::Fault>::MakeErr(
        fn::Fault::Make(fn::FaultCode::InvalidArg, "nav scratch too small"));
  }
  if (!s.InBounds(from.x, from.y) || !s.InBounds(goal.x, goal.y)) {
    return fn::Result<float, fn::Fault>::MakeErr(
        fn::Fault::Make(fn::FaultCode::InvalidArg, "nav endpoint outside"));
  }
  if ((!IsPassable(s, goal.x, goal.y, o.profile) ||
       detail_nav::ZoneBlocked(s, o, goal.x, goal.y)) &&
      !(from.x == goal.x && from.y == goal.y)) {
    return fn::Result<float, fn::Fault>::MakeErr(
        fn::Fault::Make(fn::FaultCode::NotFound, "nav goal blocked"));
  }
  // A route starting inside a wall or in the avoided zone is not built: the
  // endpoint-singleton case below stays honest only on a legal cell too.
  if (!IsPassable(s, from.x, from.y, o.profile) ||
      detail_nav::ZoneBlocked(s, o, from.x, from.y)) {
    return fn::Result<float, fn::Fault>::MakeErr(
        fn::Fault::Make(fn::FaultCode::NotFound, "nav start blocked"));
  }
  if (from.x == goal.x && from.y == goal.y) {
    if (Cap < 1) {
      return fn::Result<float, fn::Fault>::MakeErr(
          fn::Fault::Make(fn::FaultCode::Overflow, "nav path over cap"));
    }
    out.n = 1;
    out.pts[0] = s.CellToWorld(from);
    out.cost_time = 0.0f;
    out.edge = EdgeKind::Walk;
    return fn::Result<float, fn::Fault>::MakeOk(0.0f);
  }
  for (size_t i = 0; i < n; ++i) {
    sc.dist[i] = 1.0e30f;
    sc.parent[i] = -1;
    sc.heap_pos[i] = -1;
    sc.closed[i] = 0;
  }
  size_t heap_n = 0;
  sc.dist[detail_nav::NavIdx(s, from.x, from.y)] = 0.0f;
  detail_nav::HeapPush(sc, s, o, goal.x, goal.y, from.x, from.y, heap_n);
  static constexpr int32_t kDx[8] = {-1, 1, 0, 0, -1, 1, -1, 1};
  static constexpr int32_t kDy[8] = {0, 0, -1, 1, -1, -1, 1, 1};
  while (heap_n > 0) {
    const uint32_t cur = detail_nav::HeapPop(sc, s, o, goal.x, goal.y, heap_n);
    if (sc.closed[cur] != 0) {
      continue;
    }
    sc.closed[cur] = 1;
    const uint32_t cx = cur % s.w;
    const uint32_t cy = cur / s.w;
    if (cx == goal.x && cy == goal.y) {
      return detail_nav::BuildPath(s, sc, from.x, from.y, goal.x, goal.y,
                                   sc.dist[cur], out);
    }
    for (int d = 0; d < 8; ++d) {
      const int32_t nx = static_cast<int32_t>(cx) + kDx[d];
      const int32_t ny = static_cast<int32_t>(cy) + kDy[d];
      if (nx < 0 || ny < 0) {
        continue;
      }
      const uint32_t ux = static_cast<uint32_t>(nx);
      const uint32_t uy = static_cast<uint32_t>(ny);
      const bool diag = kDx[d] != 0 && kDy[d] != 0;
      fn::Option<float> step =
          detail_nav::TryStep(s, o, cx, cy, ux, uy, diag);
      if (!step.HasValue()) {
        continue;
      }
      const size_t ni = detail_nav::NavIdx(s, ux, uy);
      const float nd = sc.dist[cur] + *step;
      if (nd < sc.dist[ni]) {
        sc.dist[ni] = nd;
        sc.parent[ni] = static_cast<int32_t>(cur);
        detail_nav::HeapPush(sc, s, o, goal.x, goal.y, ux, uy, heap_n);
      }
    }
  }
  return fn::Result<float, fn::Fault>::MakeErr(
      fn::Fault::Make(fn::FaultCode::NotFound, "nav unreachable"));
}

// What: furthest passable cell from `from` along the Bresenham ray to goal
//   within `range` (blink/dash landing search, O-16).
// Low-level: integer line walk + IsPassable, no verbs.
// Cost: O(cells along ray), no allocation.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(cells along ray), no allocation.
// Source: —
// Since: —
inline fn::Option<CellPos>
RayLanding(const NavSnapshot &s, CellPos from, CellPos goal, Distance range,
           const UnitProfile &p) noexcept {
  const int32_t dx =
      static_cast<int32_t>(goal.x) - static_cast<int32_t>(from.x);
  const int32_t dy =
      static_cast<int32_t>(goal.y) - static_cast<int32_t>(from.y);
  const int32_t ax = dx >= 0 ? dx : -dx;
  const int32_t ay = dy >= 0 ? dy : -dy;
  const int32_t steps = ax >= ay ? ax : ay;
  if (steps == 0) {
    return fn::Option<CellPos>{};
  }
  const float range_cells =
      s.cell_world > 0.0f ? range.units / s.cell_world : 0.0f;
  int32_t lim = static_cast<int32_t>(range_cells);
  if (lim > steps) {
    lim = steps;
  }
  if (lim <= 0) {
    return fn::Option<CellPos>{};
  }
  const int32_t sx = dx >= 0 ? 1 : -1;
  const int32_t sy = dy >= 0 ? 1 : -1;
  fn::Option<CellPos> best{};
  int32_t err = (ax >= ay ? ax : -ay) / 2;
  int32_t x = static_cast<int32_t>(from.x);
  int32_t y = static_cast<int32_t>(from.y);
  for (int32_t i = 0; i <= lim; ++i) {
    if (x >= 0 && y >= 0 && IsPassable(s, static_cast<uint32_t>(x),
                                      static_cast<uint32_t>(y), p)) {
      best = CellPos{static_cast<uint32_t>(x), static_cast<uint32_t>(y)};
    }
    if (i == lim) {
      break;
    }
    const int32_t e2 = err;
    if (e2 > -ax) {
      err -= ay;
      x += sx;
    }
    if (e2 < ay) {
      err += ax;
      y += sy;
    }
  }
  if (best.HasValue() && best->x == from.x && best->y == from.y) {
    return fn::Option<CellPos>{};
  }
  return best;
}

// What: distinct furthest-passable landings along the from->goal ray at
//   decreasing fractions of `range` (O-16 ability-edge candidates).
// Low-level: up to three RayLanding probes (full, 2/3, 1/3), deduped; the
//   furthest landing alone is not a graph edge (a pocket past it can trap
//   the route while a shorter hop still connects), so edges try each.
//   shortcut: straight-ray samples only, no lateral fan-out around corners;
//   upgrade to a radial landing set when an edge needs it.
// Cost: O(cells along ray) per probe, no allocation.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(cells along ray) per probe, no allocation.
// Source: —
// Since: —
inline uint32_t EdgeLandings(const NavSnapshot &s, CellPos from, CellPos goal,
                             Distance range, const UnitProfile &p, CellPos *out,
                             uint32_t cap) noexcept {
  if (out == nullptr || cap == 0 || !(range.units > 0.0f)) {
    return 0;
  }
  static constexpr float kRangeFrac[3] = {1.0f, 0.6666667f, 0.3333333f};
  uint32_t n = 0;
  for (uint32_t i = 0; i < 3 && n < cap; ++i) {
    fn::Option<CellPos> land = RayLanding(
        s, from, goal, Distance{range.units * kRangeFrac[i]}, p);
    if (!land.HasValue()) {
      continue;
    }
    bool dup = false;
    for (uint32_t j = 0; j < n; ++j) {
      if (out[j].x == land->x && out[j].y == land->y) {
        dup = true;
        break;
      }
    }
    if (!dup) {
      out[n++] = *land;
    }
  }
  return n;
}

// What: cheapest route over walk + ready ability edges (O-16 graph edges).
// Low-level: one walk A* plus tail/landing A* probes per usable edge, no
//   verbs. An edge route keeps the start point: pts[0] is `from` (the cast
//   origin); the tail is the walk from the landing (ray edges) or from the
//   anchor (jump edges) to the goal. Stack: one spare Path<Cap> reused by
//   every probe — callers with a huge Cap keep the out path in thread-local
//   or heap storage instead of the worker stack (see the stack note on
//   SolveHierarchical).
// Cost: 1 walk solve + up to 3 landing solves per ready ray edge + 1 tail
//   solve per ready jump edge; single edge per route, chains via re-solve
//   from the landing.
// Thread: any; snapshot must stay immutable for the call.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — 1 walk solve + up to 3 landing solves per ready ray edge + 1 tail solve per ready jump edge; single edge per route, chains via re-solve from the landing.
// Source: —
// Since: —
template <size_t Cap>
fn::Result<float, fn::Fault>
SolveWithEdges(const NavSnapshot &s, CellPos from, CellPos goal,
               const SolveOpts &o, const Mobility &m, const SolveScratch &sc,
               Path<Cap> &out,
               fn::Option<CellPos> tp_anchor = fn::Option<CellPos>()) noexcept {
  Path<Cap> best{};
  Path<Cap> cand{}; // probe buffer reused by every edge below (no per-edge stack copy)
  fn::Result<float, fn::Fault> bw = Solve(s, from, goal, o, sc, best);
  if (!s.InBounds(from.x, from.y) || !s.InBounds(goal.x, goal.y)) {
    return bw; // Solve already reported the endpoint error; edges add nothing
               // and must not touch out-of-range cells.
  }
  bool have = bw.IsOk();
  const auto consider = [&](EdgeKind kind, Duration cast, CellPos land) noexcept {
    // Avoided zones steer landings exactly like walk steps.
    if (detail_nav::ZoneBlocked(s, o, land.x, land.y)) {
      return;
    }
    fn::Result<float, fn::Fault> r = Solve(s, land, goal, o, sc, cand);
    if (!r.IsOk() || cand.n + 1 > Cap) {
      return;
    }
    const float total = cast.seconds + r.Value();
    if (!have || total < best.cost_time) {
      best.n = 0;
      best.pts[best.n++] = s.CellToWorld(from);
      for (uint32_t i = 0; i < cand.n; ++i) {
        best.pts[best.n++] = cand.pts[i];
      }
      best.cost_time = total;
      best.edge = kind;
      best.edge_from = best.pts[0];
      best.edge_to = s.CellToWorld(land);
      have = true;
    }
  };
  const auto consider_ray = [&](EdgeKind kind, Duration cast,
                                Distance range) noexcept {
    CellPos lands[3]{};
    const uint32_t n =
        EdgeLandings(s, from, goal, range, o.profile, lands, 3);
    for (uint32_t i = 0; i < n; ++i) {
      consider(kind, cast, lands[i]);
    }
  };
  if (m.blink_ready && m.blink_range.units > 0.0f) {
    consider_ray(EdgeKind::Blink, m.blink_cast, m.blink_range);
  }
  if (m.dash_ready && m.dash_range.units > 0.0f) {
    consider_ray(EdgeKind::Dash, m.dash_cast, m.dash_range);
  }
  if (m.force_ready && m.force_range.units > 0.0f) {
    consider_ray(EdgeKind::Force, m.force_cast, m.force_range);
  }
  const auto consider_jump = [&](EdgeKind kind, Duration cast) noexcept {
    if (from.x == goal.x && from.y == goal.y) {
      return;
    }
    // TP/Travel land on a caller-resolved anchor cell (tower, ward, allied
    // unit: the domain lookup stays with the caller, the solver never names
    // buildings). The anchor is mandatory: without one the edge never fires.
    // The route is the jump plus a walk tail anchor -> goal, so "TP to the
    // tower, walk to the fight" scores as one graph edge; an anchor exactly
    // on the goal degenerates to the direct jump.
    if (!tp_anchor.HasValue()) {
      return;
    }
    const CellPos anchor = *tp_anchor;
    if (!s.InBounds(anchor.x, anchor.y)) {
      return;
    }
    if (!IsPassable(s, anchor.x, anchor.y, o.profile) ||
        detail_nav::ZoneBlocked(s, o, anchor.x, anchor.y)) {
      return;
    }
    fn::Result<float, fn::Fault> r = Solve(s, anchor, goal, o, sc, cand);
    if (!r.IsOk()) {
      return;
    }
    const float total = cast.seconds + r.Value();
    if (have && total >= best.cost_time) {
      return;
    }
    const bool prepend = !(anchor.x == from.x && anchor.y == from.y);
    if (cand.n == 0 || cand.n + (prepend ? 1u : 0u) > Cap) {
      return;
    }
    best.n = 0;
    if (prepend) {
      best.pts[best.n++] = s.CellToWorld(from);
    }
    for (uint32_t i = 0; i < cand.n; ++i) {
      best.pts[best.n++] = cand.pts[i];
    }
    best.cost_time = total;
    best.edge = kind;
    best.edge_from = s.CellToWorld(from);
    best.edge_to = s.CellToWorld(anchor);
    have = true;
  };
  if (m.tp_ready) {
    consider_jump(EdgeKind::Tp, m.tp_cast);
  }
  if (m.travel_ready) {
    consider_jump(EdgeKind::Travel, m.travel_cast);
  }
  if (!have) {
    return bw;
  }
  out = best;
  return fn::Result<float, fn::Fault>::MakeOk(best.cost_time);
}

// What: two-level route: coarse A* with `stride` steps, then fine A* per
//   leg, stitched (O-16 hierarchical; HPA*-lite without precomputed regions).
// Low-level: coarse walk over the same snapshot + Solve per leg, no verbs.
//   Coarse edges carry the true ray cost (danger/fog/climb via TryStep),
//   and a coarse miss falls back to the exact Solve.
// Cost: coarse solve + one fine solve per leg; same scratch reused.
// Thread: any; snapshot must stay immutable for the call.
// Unit: —
// Thread level: Any
// Phase: —
// Price: coarse solve + one fine solve per leg; same scratch reused.
// Source: —
// Since: —
template <size_t Cap>
fn::Result<float, fn::Fault>
SolveHierarchical(const NavSnapshot &s, CellPos from, CellPos goal,
                  const SolveOpts &o, uint32_t stride, const SolveScratch &sc,
                  Path<Cap> &out) noexcept {
  out.n = 0;
  if (s.cells == nullptr || s.w == 0 || s.h == 0) {
    return fn::Result<float, fn::Fault>::MakeErr(
        fn::Fault::Make(fn::FaultCode::InvalidArg, "nav empty snapshot"));
  }
  if (!s.InBounds(from.x, from.y) || !s.InBounds(goal.x, goal.y)) {
    return fn::Result<float, fn::Fault>::MakeErr(
        fn::Fault::Make(fn::FaultCode::InvalidArg, "nav endpoint outside"));
  }
  if (!IsPassable(s, goal.x, goal.y, o.profile) ||
      detail_nav::ZoneBlocked(s, o, goal.x, goal.y) ||
      !IsPassable(s, from.x, from.y, o.profile) ||
      detail_nav::ZoneBlocked(s, o, from.x, from.y)) {
    return fn::Result<float, fn::Fault>::MakeErr(
        fn::Fault::Make(fn::FaultCode::NotFound, "nav endpoint blocked"));
  }
  if (stride <= 1) {
    return Solve(s, from, goal, o, sc, out);
  }
  if (stride > kMaxCoarseStride) {
    stride = kMaxCoarseStride;
  }
  const size_t n = ScratchCells(s);
  if (sc.dist.size() < n || sc.parent.size() < n || sc.heap_pos.size() < n ||
      sc.closed.size() < n || sc.heap.size() < n) {
    return fn::Result<float, fn::Fault>::MakeErr(
        fn::Fault::Make(fn::FaultCode::InvalidArg, "nav scratch too small"));
  }
  for (size_t i = 0; i < n; ++i) {
    sc.dist[i] = 1.0e30f;
    sc.parent[i] = -1;
    sc.heap_pos[i] = -1;
    sc.closed[i] = 0;
  }
  size_t heap_n = 0;
  sc.dist[detail_nav::NavIdx(s, from.x, from.y)] = 0.0f;
  detail_nav::HeapPush(sc, s, o, goal.x, goal.y, from.x, from.y, heap_n);
  static constexpr int32_t kDx[8] = {-1, 1, 0, 0, -1, 1, -1, 1};
  static constexpr int32_t kDy[8] = {0, 0, -1, 1, -1, -1, 1, 1};
  bool reached = (from.x == goal.x && from.y == goal.y);
  while (heap_n > 0 && !reached) {
    const uint32_t cur = detail_nav::HeapPop(sc, s, o, goal.x, goal.y, heap_n);
    if (sc.closed[cur] != 0) {
      continue;
    }
    sc.closed[cur] = 1;
    const uint32_t cx = cur % s.w;
    const uint32_t cy = cur / s.w;
    if (cx == goal.x && cy == goal.y) {
      reached = true;
      break;
    }
    for (int d = 0; d < 8; ++d) {
      const int st = static_cast<int>(stride);
      const int32_t nx = static_cast<int32_t>(cx) + kDx[d] * st;
      const int32_t ny = static_cast<int32_t>(cy) + kDy[d] * st;
      if (nx < 0 || ny < 0 || static_cast<uint32_t>(nx) >= s.w ||
          static_cast<uint32_t>(ny) >= s.h) {
        continue;
      }
      const uint32_t ux = static_cast<uint32_t>(nx);
      const uint32_t uy = static_cast<uint32_t>(ny);
      // Coarse edge cost is the true walk cost along the ray (danger, fog
      // and climb included via TryStep), not the heuristic: priority stays
      // heuristic-guided, costs stay exact.
      float seg = 0.0f;
      bool ok = true;
      uint32_t px = cx;
      uint32_t py = cy;
      for (int i = 1; i <= st && ok; ++i) {
        const uint32_t ix =
            static_cast<uint32_t>(static_cast<int32_t>(cx) + kDx[d] * i);
        const uint32_t iy =
            static_cast<uint32_t>(static_cast<int32_t>(cy) + kDy[d] * i);
        fn::Option<float> step =
            detail_nav::TryStep(s, o, px, py, ix, iy, d >= 4);
        if (!step.HasValue()) {
          ok = false;
        } else {
          seg += *step;
          px = ix;
          py = iy;
        }
      }
      if (!ok) {
        continue;
      }
      const size_t ni = detail_nav::NavIdx(s, ux, uy);
      const float nd = sc.dist[cur] + seg;
      if (nd < sc.dist[ni]) {
        sc.dist[ni] = nd;
        sc.parent[ni] = static_cast<int32_t>(cur);
        detail_nav::HeapPush(sc, s, o, goal.x, goal.y, ux, uy, heap_n);
      }
    }
    const uint32_t gdx =
        goal.x >= cx ? goal.x - cx : cx - goal.x;
    const uint32_t gdy =
        goal.y >= cy ? goal.y - cy : cy - goal.y;
    const uint32_t gdist = gdx >= gdy ? gdx : gdy;
    if (gdist > 0 && gdist <= stride) {
      float tail = 0.0f;
      bool ok = true;
      const int32_t gx = static_cast<int32_t>(goal.x);
      const int32_t gy = static_cast<int32_t>(goal.y);
      const int32_t bx = static_cast<int32_t>(cx);
      const int32_t by = static_cast<int32_t>(cy);
      const int32_t steps = static_cast<int32_t>(gdist);
      uint32_t px = cx;
      uint32_t py = cy;
      for (int32_t i = 1; i <= steps && ok; ++i) {
        const uint32_t ix = static_cast<uint32_t>(bx + (gx - bx) * i / steps);
        const uint32_t iy = static_cast<uint32_t>(by + (gy - by) * i / steps);
        const uint32_t adx = ix >= px ? ix - px : px - ix;
        const uint32_t ady = iy >= py ? iy - py : py - iy;
        if (adx > 1 || ady > 1) {
          ok = false;
          break;
        }
        if (adx == 0 && ady == 0) {
          continue;
        }
        fn::Option<float> step = detail_nav::TryStep(
            s, o, px, py, ix, iy, adx == 1 && ady == 1);
        if (!step.HasValue()) {
          ok = false;
        } else {
          tail += *step;
          px = ix;
          py = iy;
        }
      }
      if (ok) {
        const size_t ni = detail_nav::NavIdx(s, goal.x, goal.y);
        const float nd = sc.dist[cur] + tail;
        if (nd < sc.dist[ni]) {
          sc.dist[ni] = nd;
          sc.parent[ni] = static_cast<int32_t>(cur);
          detail_nav::HeapPush(sc, s, o, goal.x, goal.y, goal.x, goal.y,
                               heap_n);
        }
      }
    }
  }
  if (!reached && !(from.x == goal.x && from.y == goal.y)) {
    // Coarse grid missed the connection (e.g. no stride-aligned corridor):
    // fall back to the exact solver instead of reporting unreachable.
    return Solve(s, from, goal, o, sc, out);
  }
  // Flat indices, not CellPos: halves the coarse-chain stack (4 bytes/cell).
  // Stack note: SolveHierarchical holds legs + one spare leg + the output
  // path at once (~(Cap*4 + 2*Cap*12) bytes). For worker threads with a small
  // stack keep Cap modest and prefer the RouteCache/hierarchical split over
  // one giant Path; 2000x2000 maps solve fine with Cap ~4096 in thread-local
  // or heap storage, not as a stack local.
  uint32_t legs[Cap];
  uint32_t ln = 0;
  {
    uint32_t cx = goal.x;
    uint32_t cy = goal.y;
    for (;;) {
      if (ln >= Cap) {
        return fn::Result<float, fn::Fault>::MakeErr(
            fn::Fault::Make(fn::FaultCode::Overflow, "nav legs over cap"));
      }
      legs[ln++] = cy * s.w + cx;
      if (cx == from.x && cy == from.y) {
        break;
      }
      const int32_t p = sc.parent[detail_nav::NavIdx(s, cx, cy)];
      if (p < 0) {
        return fn::Result<float, fn::Fault>::MakeErr(
            fn::Fault::Make(fn::FaultCode::NotFound, "nav coarse broken"));
      }
      cx = static_cast<uint32_t>(p % static_cast<int32_t>(s.w));
      cy = static_cast<uint32_t>(p / static_cast<int32_t>(s.w));
    }
  }
  Path<Cap> acc{};
  acc.n = 0;
  acc.cost_time = 0.0f;
  Path<Cap> leg{}; // one spare leg reused by every stitch (no per-leg stack copy)
  for (uint32_t i = ln; i > 1; --i) {
    const uint32_t a = legs[i - 1];
    const uint32_t b = legs[i - 2];
    fn::Result<float, fn::Fault> r =
        Solve(s, CellPos{a % s.w, a / s.w}, CellPos{b % s.w, b / s.w}, o, sc,
              leg);
    if (!r.IsOk()) {
      return r;
    }
    for (uint32_t k = (acc.n == 0 ? 0u : 1u); k < leg.n; ++k) {
      if (acc.n >= Cap) {
        return fn::Result<float, fn::Fault>::MakeErr(
            fn::Fault::Make(fn::FaultCode::Overflow, "nav path over cap"));
      }
      acc.pts[acc.n++] = leg.pts[k];
    }
    acc.cost_time += leg.cost_time;
  }
  if (acc.n == 0) {
    acc.n = 1;
    acc.pts[0] = s.CellToWorld(from);
    acc.cost_time = 0.0f;
  }
  acc.edge = EdgeKind::Walk;
  out = acc;
  return fn::Result<float, fn::Fault>::MakeOk(acc.cost_time);
}

// What: flood cells reachable within a time budget (O-15 Reachable).
// Low-level: Dijkstra limited by max_cost over snapshot + scratch, no verbs.
//   Expansion matches Solve exactly (shared TryStep: passability, diagonal
//   corners, zones, max_climb).
// Cost: O(visited log visited); writes up to cap cells into out.
// Thread: any; snapshot must stay immutable for the call.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(visited log visited); writes up to cap cells into out.
// Source: —
// Since: —
inline uint32_t ReachableInto(const NavSnapshot &s, CellPos from,
                              Duration max_cost, const SolveOpts &o,
                              const SolveScratch &sc, CellPos *out,
                              uint32_t cap) noexcept {
  if (s.cells == nullptr || out == nullptr || cap == 0 ||
      !s.InBounds(from.x, from.y)) {
    return 0;
  }
  // No flood from inside a wall or the avoided zone (matches Solve).
  if (!IsPassable(s, from.x, from.y, o.profile) ||
      detail_nav::ZoneBlocked(s, o, from.x, from.y)) {
    return 0;
  }
  const size_t n = ScratchCells(s);
  if (sc.dist.size() < n || sc.parent.size() < n || sc.heap_pos.size() < n ||
      sc.closed.size() < n || sc.heap.size() < n) {
    return 0;
  }
  for (size_t i = 0; i < n; ++i) {
    sc.dist[i] = 1.0e30f;
    sc.heap_pos[i] = -1;
    sc.closed[i] = 0;
  }
  size_t heap_n = 0;
  sc.dist[detail_nav::NavIdx(s, from.x, from.y)] = 0.0f;
  detail_nav::HeapPush(sc, s, o, from.x, from.y, from.x, from.y, heap_n);
  static constexpr int32_t kDx[8] = {-1, 1, 0, 0, -1, 1, -1, 1};
  static constexpr int32_t kDy[8] = {0, 0, -1, 1, -1, -1, 1, 1};
  uint32_t m = 0;
  while (heap_n > 0) {
    const uint32_t cur = detail_nav::HeapPop(sc, s, o, from.x, from.y, heap_n);
    if (sc.closed[cur] != 0) {
      continue;
    }
    if (sc.dist[cur] > max_cost.seconds) {
      continue;
    }
    sc.closed[cur] = 1;
    const uint32_t cx = cur % s.w;
    const uint32_t cy = cur / s.w;
    if (m < cap) {
      out[m++] = CellPos{cx, cy};
    }
    for (int d = 0; d < 8; ++d) {
      const int32_t nx = static_cast<int32_t>(cx) + kDx[d];
      const int32_t ny = static_cast<int32_t>(cy) + kDy[d];
      if (nx < 0 || ny < 0) {
        continue;
      }
      const uint32_t ux = static_cast<uint32_t>(nx);
      const uint32_t uy = static_cast<uint32_t>(ny);
      const bool diag = kDx[d] != 0 && kDy[d] != 0;
      fn::Option<float> step =
          detail_nav::TryStep(s, o, cx, cy, ux, uy, diag);
      if (!step.HasValue()) {
        continue;
      }
      const size_t ni = detail_nav::NavIdx(s, ux, uy);
      const float nd = sc.dist[cur] + *step;
      if (nd < sc.dist[ni] && nd <= max_cost.seconds) {
        sc.dist[ni] = nd;
        detail_nav::HeapPush(sc, s, o, from.x, from.y, ux, uy, heap_n);
      }
    }
  }
  return m;
}

// What: true when goal is reachable from `from` within a time budget.
// Low-level: early-exit A* capped by max_cost, no verbs. Expansion matches
//   Solve exactly (shared TryStep: passability, diagonal corners, zones,
//   max_climb).
// Cost: O(visited log visited), no allocation.
// Thread: any; snapshot must stay immutable for the call.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(visited log visited), no allocation.
// Source: —
// Since: —
inline bool IsReachable(const NavSnapshot &s, CellPos from, CellPos goal,
                        Duration max_cost, const SolveOpts &o,
                        const SolveScratch &sc) noexcept {
  if (!s.InBounds(from.x, from.y) || !s.InBounds(goal.x, goal.y)) {
    return false;
  }
  // Both endpoints must be legal cells (goal zone included): a from==goal
  // query inside a wall or the avoided zone answers false, like Solve.
  if (!IsPassable(s, goal.x, goal.y, o.profile) ||
      detail_nav::ZoneBlocked(s, o, goal.x, goal.y) ||
      !IsPassable(s, from.x, from.y, o.profile) ||
      detail_nav::ZoneBlocked(s, o, from.x, from.y)) {
    return false;
  }
  const size_t n = ScratchCells(s);
  if (sc.dist.size() < n || sc.parent.size() < n || sc.heap_pos.size() < n ||
      sc.closed.size() < n || sc.heap.size() < n) {
    return false;
  }
  for (size_t i = 0; i < n; ++i) {
    sc.dist[i] = 1.0e30f;
    sc.heap_pos[i] = -1;
    sc.closed[i] = 0;
  }
  size_t heap_n = 0;
  sc.dist[detail_nav::NavIdx(s, from.x, from.y)] = 0.0f;
  detail_nav::HeapPush(sc, s, o, goal.x, goal.y, from.x, from.y, heap_n);
  static constexpr int32_t kDx[8] = {-1, 1, 0, 0, -1, 1, -1, 1};
  static constexpr int32_t kDy[8] = {0, 0, -1, 1, -1, -1, 1, 1};
  while (heap_n > 0) {
    const uint32_t cur = detail_nav::HeapPop(sc, s, o, goal.x, goal.y, heap_n);
    if (sc.closed[cur] != 0) {
      continue;
    }
    if (sc.dist[cur] > max_cost.seconds) {
      continue;
    }
    sc.closed[cur] = 1;
    const uint32_t cx = cur % s.w;
    const uint32_t cy = cur / s.w;
    if (cx == goal.x && cy == goal.y) {
      return true;
    }
    for (int d = 0; d < 8; ++d) {
      const int32_t nx = static_cast<int32_t>(cx) + kDx[d];
      const int32_t ny = static_cast<int32_t>(cy) + kDy[d];
      if (nx < 0 || ny < 0) {
        continue;
      }
      const uint32_t ux = static_cast<uint32_t>(nx);
      const uint32_t uy = static_cast<uint32_t>(ny);
      const bool diag = kDx[d] != 0 && kDy[d] != 0;
      fn::Option<float> step =
          detail_nav::TryStep(s, o, cx, cy, ux, uy, diag);
      if (!step.HasValue()) {
        continue;
      }
      const size_t ni = detail_nav::NavIdx(s, ux, uy);
      const float nd = sc.dist[cur] + *step;
      if (nd < sc.dist[ni] && nd <= max_cost.seconds) {
        sc.dist[ni] = nd;
        detail_nav::HeapPush(sc, s, o, goal.x, goal.y, ux, uy, heap_n);
      }
    }
  }
  return false;
}

// What: nearest passable cell to a world point within radius (O-15 Nearest).
// Low-level: full-square walk over the snapshot + IsPassable with best
//   euclidean tracking (a ring scan would return the first ring cell, not
//   the closest one). No verbs.
// Cost: O(radius^2 / cell^2) worst case, no allocation.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(radius^2 / cell^2) worst case, no allocation.
// Source: —
// Since: —
inline fn::Option<CellPos> NearestWalkable(const NavSnapshot &s, Vec3 p,
                                           Distance radius,
                                           const UnitProfile &prof) noexcept {
  // A query point outside the snapshot still resolves when the radius
  // reaches into it; a disc missing the snapshot resolves to empty. All
  // comparisons are true world-space distances to p: the radius is a real
  // bound, not a scan-square side.
  if (!(s.cell_world > 0.0f) || s.cells == nullptr || s.w == 0 || s.h == 0 ||
      s.w > 100000u || s.h > 100000u) {
    return fn::Option<CellPos>{};
  }
  const float rc_full = radius.units / s.cell_world;
  if (!(rc_full >= 0.0f)) {
    return fn::Option<CellPos>{};  // negative or NaN radius
  }
  const float fx = (p.x - s.origin.x) / s.cell_world;
  const float fy = (p.y - s.origin.y) / s.cell_world;
  if (!(fx > -2147483520.0f && fx < 2147483520.0f &&
        fy > -2147483520.0f && fy < 2147483520.0f)) {
    return fn::Option<CellPos>{};  // NaN or huge point: cast would be UB
  }
  // Box arithmetic runs on a capped radius (a huge disc is the whole
  // snapshot); acceptance below still uses the true radius.
  const float rc = rc_full > 1000000.0f ? 1000000.0f : rc_full;
  const float w1 = static_cast<float>(s.w) - 1.0f;
  const float h1 = static_cast<float>(s.h) - 1.0f;
  float ax = fx - rc;
  float bx = fx + rc;
  float ay = fy - rc;
  float by = fy + rc;
  if (!(ax >= 0.0f)) {
    ax = 0.0f;
  }
  if (!(ay >= 0.0f)) {
    ay = 0.0f;
  }
  if (!(bx <= w1)) {
    bx = w1;
  }
  if (!(by <= h1)) {
    by = h1;
  }
  if (ax > bx || ay > by) {
    return fn::Option<CellPos>{};  // disc misses the snapshot
  }
  // Floor/ceil via truncation with a correction step (no <cmath> here).
  int32_t x0 = static_cast<int32_t>(ax);
  if (static_cast<float>(x0) > ax) {
    --x0;
  }
  int32_t y0 = static_cast<int32_t>(ay);
  if (static_cast<float>(y0) > ay) {
    --y0;
  }
  int32_t x1 = static_cast<int32_t>(bx);
  if (static_cast<float>(x1) < bx) {
    ++x1;
  }
  int32_t y1 = static_cast<int32_t>(by);
  if (static_cast<float>(y1) < by) {
    ++y1;
  }
  if (x0 < 0) {
    x0 = 0;
  }
  if (y0 < 0) {
    y0 = 0;
  }
  if (x1 > static_cast<int32_t>(s.w) - 1) {
    x1 = static_cast<int32_t>(s.w) - 1;
  }
  if (y1 > static_cast<int32_t>(s.h) - 1) {
    y1 = static_cast<int32_t>(s.h) - 1;
  }
  const float r2 = radius.units * radius.units;
  fn::Option<CellPos> best{};
  float best_d2 = 0.0f;
  for (int32_t y = y0; y <= y1; ++y) {
    for (int32_t x = x0; x <= x1; ++x) {
      if (!IsPassable(s, static_cast<uint32_t>(x),
                      static_cast<uint32_t>(y), prof)) {
        continue;
      }
      const float wx =
          s.origin.x + (static_cast<float>(x) + 0.5f) * s.cell_world - p.x;
      const float wy =
          s.origin.y + (static_cast<float>(y) + 0.5f) * s.cell_world - p.y;
      const float d2 = wx * wx + wy * wy;
      if (d2 <= r2 && (!best.HasValue() || d2 < best_d2)) {
        best = CellPos{static_cast<uint32_t>(x), static_cast<uint32_t>(y)};
        best_d2 = d2;
      }
    }
  }
  return best;
}

// What: nearest live-walkable point to p (verb layer over live GridNav).
// Low-level: GridNav::IsTraversable full-square walk (Any thread) with best
//   euclidean tracking, no new verbs.
// Cost: O(radius^2 / cell^2) verb calls worst case, no allocation.
// Thread: any (GridNav verbs are Any-thread).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — O(radius^2 / cell^2) verb calls worst case, no allocation.
// Source: —
// Since: —
inline fn::Option<Vec3> NearestWalkableLive(Vec3 p, Distance radius) noexcept {
  constexpr float kLiveStep = 64.0f;
  int32_t rr = static_cast<int32_t>(radius.units / kLiveStep);
  if (rr < 0) {
    rr = 0;
  }
  fn::Option<Vec3> best{};
  float best_d2 = 0.0f;
  for (int32_t dy = -rr; dy <= rr; ++dy) {
    for (int32_t dx = -rr; dx <= rr; ++dx) {
      const Vec3 c{p.x + static_cast<float>(dx) * kLiveStep,
                   p.y + static_cast<float>(dy) * kLiveStep, p.z};
      if (!GridNav::IsTraversable(c)) {
        continue;
      }
      const float wx = static_cast<float>(dx) * kLiveStep;
      const float wy = static_cast<float>(dy) * kLiveStep;
      const float d2 = wx * wx + wy * wy;
      if (!best.HasValue() || d2 < best_d2) {
        best = c;
        best_d2 = d2;
      }
    }
  }
  return best;
}

// What: ETA for a distance at speed with danger discount (O-17 Estimate).
// Low-level: arithmetic only, no verbs.
// Cost: O(1), no allocation.
// Thread: any.
// Unit: Duration (тип возврата)
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), no allocation.
// Source: —
// Since: —
inline fn::Estimate<Duration> Eta(Distance dist, Speed speed,
                                  float danger) noexcept {
  const float t = speed.ups > 0.0f ? dist.units / speed.ups : 0.0f;
  const float slowed = t * (1.0f + (danger > 0.0f ? danger * 0.5f : 0.0f));
  const float conf = 1.0f / (1.0f + (danger > 0.0f ? danger : 0.0f));
  return fn::Estimate<Duration>(Duration{slowed}, conf,
                                dota::Hash("dota::nav::Eta"));
}

// What: ETA for an already solved route (sums nothing, wraps route cost).
// Low-level: arithmetic only, no verbs.
// Cost: O(1), no allocation.
// Thread: any.
// Unit: Duration (тип возврата)
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), no allocation.
// Source: —
// Since: —
template <size_t Cap>
fn::Estimate<Duration> EtaForRoute(const Path<Cap> &path, Speed speed,
                                   float danger) noexcept {
  (void)speed;
  const float conf = 1.0f / (1.0f + (danger > 0.0f ? danger : 0.0f));
  return fn::Estimate<Duration>(Duration{path.cost_time}, conf,
                                dota::Hash("dota::nav::Eta"));
}

// What: typed inputs for the arrival-time spread (O-17): cruise and slowed
//   speeds, per-turn penalty, slowed share and interruption model.
// Low-level: plain value, no verbs.
// Cost: zero (compile-time); copied per query.
// Thread: any.
struct EtaFactors {
  Speed cruise{};
  Speed slowed{};
  Duration turn_penalty{};
  Percent slow_share{};
  Percent interrupt_chance{};
  Duration interrupt_delay{};

  constexpr bool operator==(const EtaFactors &) const noexcept = default;
};

// What: arrival time as a spread, not one number (O-17): minimum, expected
//   and maximum. Planners take the quantile they need via Quantile(q).
// Low-level: three Durations, arithmetic only, no verbs.
// Cost: zero (compile-time); copied per query.
// Thread: any.
struct EtaSpread {
  Duration min{};
  Duration expected{};
  Duration max{};

  constexpr bool operator==(const EtaSpread &) const noexcept = default;

  // What: linear quantile of the spread: q <= 0 gives min, q >= 1 max.
  // Low-level: clamp + lerp over Durations, no verbs.
  // Cost: O(1), no allocation.
  // Thread: any; constant-evaluated.
  // Unit: Duration (тип возврата)
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  constexpr Duration Quantile(float q) const noexcept {
    const float qc = q < 0.0f ? 0.0f : (q > 1.0f ? 1.0f : q);
    return min + (max - min) * qc;
  }
};

// What: counts turns of a route by octant change between consecutive legs
//   (sign of dx/dy in 2D; a straight route has 0, an L-route 1).
// Low-level: float compares only, no <cmath>, no verbs.
// Cost: O(n), no allocation.
// Thread: any.
// shortcut: octant rule overcounts smooth curves; upgrade to an angle
// threshold when EtaFactors grows a bend parameter.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n), no allocation.
// Source: —
// Since: —
template <size_t Cap>
uint32_t CountTurns(const Path<Cap> &path) noexcept {
  if (path.n < 3) {
    return 0;
  }
  const auto sgn = [](float v) noexcept {
    return v > 0.0f ? 1 : (v < 0.0f ? -1 : 0);
  };
  uint32_t turns = 0;
  int32_t px = sgn(path.pts[1].x - path.pts[0].x);
  int32_t py = sgn(path.pts[1].y - path.pts[0].y);
  for (uint32_t i = 2; i < path.n; ++i) {
    const int32_t cx = sgn(path.pts[i].x - path.pts[i - 1].x);
    const int32_t cy = sgn(path.pts[i].y - path.pts[i - 1].y);
    if ((cx != 0 || cy != 0) && (cx != px || cy != py)) {
      ++turns;
      px = cx;
      py = cy;
    }
  }
  return turns;
}

// What: arrival-time spread for an already solved route (O-17) from four
//   sources: grid-path cost (walk base, danger-weighted by the solve),
//   speed (cruise vs slowed ratio), turns (CountTurns times penalty) and
//   interruptions (chance-weighted delay in expected, full delay in max).
// Low-level: Duration/float arithmetic only, no verbs.
// Cost: O(n) for the turn count, no allocation.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n) for the turn count, no allocation.
// Source: —
// Since: —
template <size_t Cap>
EtaSpread EtaSpreadForRoute(const Path<Cap> &path,
                            const EtaFactors &f) noexcept {
  if (path.n == 0) {
    return EtaSpread{};
  }
  const float base =
      path.cost_time >= 0.0f ? path.cost_time : 0.0f;
  float ratio = 1.0f;
  if (f.cruise.ups > 0.0f && f.slowed.ups > 0.0f &&
      f.slowed.ups < f.cruise.ups) {
    ratio = f.cruise.ups / f.slowed.ups;
  }
  const float walk_min = base;
  const float walk_max = base * ratio;
  // NaN shares (failed reads) clamp to 0, like every NaN guard in nav.
  const float share = !(f.slow_share.value >= 0.0f)
                          ? 0.0f
                          : (f.slow_share.value > 100.0f
                                 ? 1.0f
                                 : f.slow_share.value / 100.0f);
  const float chance = !(f.interrupt_chance.value >= 0.0f)
                           ? 0.0f
                           : (f.interrupt_chance.value > 100.0f
                                  ? 1.0f
                                  : f.interrupt_chance.value / 100.0f);
  const float pen =
      f.turn_penalty.seconds > 0.0f ? f.turn_penalty.seconds : 0.0f;
  const float delay =
      f.interrupt_delay.seconds > 0.0f ? f.interrupt_delay.seconds : 0.0f;
  const float turns =
      static_cast<float>(CountTurns(path)) * pen;
  EtaSpread out;
  out.min = Duration{walk_min + turns};
  out.expected =
      Duration{walk_min + (walk_max - walk_min) * share + turns +
               chance * delay};
  out.max = Duration{walk_max + turns + delay};
  return out;
}

// What: arrival-time distribution for a solved route (O-17): 8 deterministic
//   samples over the same spread as EtaSpreadForRoute, so planners use the
//   quantile they need. Walk time spreads evenly, the top chance-weighted
//   samples carry the interruption delay; Quantile(0/1) equal spread min/max.
// Low-level: fills a caller-value ring, no verbs, no RNG.
// Cost: O(n) for the turn count, no allocation.
// Thread: any.
// Unit: Duration (тип возврата)
// Thread level: Any
// Phase: —
// Price: Cheap — O(n) for the turn count, no allocation.
// Source: —
// Since: —
template <size_t Cap>
fn::Distribution<Duration, 8> EtaDist(const Path<Cap> &path,
                                      const EtaFactors &f) noexcept {
  fn::Distribution<Duration, 8> out;
  const EtaSpread s = EtaSpreadForRoute(path, f);
  const float chance = !(f.interrupt_chance.value >= 0.0f)
                           ? 0.0f
                           : (f.interrupt_chance.value > 100.0f
                                  ? 1.0f
                                  : f.interrupt_chance.value / 100.0f);
  // Top chance-weighted samples carry the delay; sample 0 never does and
  // the walk part spans [min, max - delay], so Quantile(0) == spread.min
  // and Quantile(1) == spread.max hold for every chance in [0, 1]. Mean is
  // the sample mean, not spread.expected: the contract is the quantiles.
  // A degenerate (empty-route) spread pins every sample to min == max.
  uint32_t delayed = static_cast<uint32_t>(chance * 8.0f + 0.5f);
  if (delayed > 7u) {
    delayed = 7u;
  }
  const float total =
      s.max.seconds > s.min.seconds ? s.max.seconds - s.min.seconds : 0.0f;
  float top = (delayed > 0 && f.interrupt_delay.seconds > 0.0f)
                  ? f.interrupt_delay.seconds
                  : 0.0f;
  if (top > total) {
    top = total;
  }
  const float span = total - top;
  for (uint32_t i = 0; i < 8; ++i) {
    const float walk = s.min.seconds + span * (static_cast<float>(i) / 7.0f);
    out.Push(Duration{walk + (i >= 8 - delayed && top > 0.0f ? top : 0.0f)});
  }
  return out;
}

// What: nearest route checkpoint to a world point (O-18 answer shape).
// Low-level: plain value, no verbs.
// Cost: zero (compile-time).
// Thread: any.
struct RouteHit {
  uint32_t index = 0;
  Distance dist{};

  constexpr bool operator==(const RouteHit &) const noexcept = default;
};

// What: named orienteering route (O-18): checkpoints, nearest-point query
//   and suffix branches. Points double as checkpoints; empty route answers
//   None from Nearest and false from BranchFrom.
// Low-level: caller-sized inline points; Draw uses Render Line3D verbs.
// Cost: Cap waypoints inline, trivially copyable.
// Thread: any.
template <size_t Cap = 32> struct Route {
  static_assert(Cap > 0, "dota::nav::Route capacity must be > 0");
  uint32_t name = 0;
  Vec3 pts[Cap]{};
  uint32_t n = 0;

  constexpr bool operator==(const Route &) const noexcept = default;

  // What: empty route carrying a name hash (dota::Hash("mid_camps")).
  // Low-level: hash store, no verbs.
  // Cost: O(1), no allocation.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  static constexpr Route Named(Hash32 h) noexcept {
    Route r{};
    r.name = h;
    return r;
  }

  // What: appends one checkpoint; false when full.
  // Low-level: indexed store, no verbs.
  // Cost: O(1), no allocation.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  constexpr bool Push(Vec3 p) noexcept {
    if (n >= Cap) {
      return false;
    }
    pts[n++] = p;
    return true;
  }

  // What: copies a solved path into checkpoints (truncates to Cap).
  // Low-level: point copies, no verbs.
  // Cost: O(waypoints), no allocation.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(waypoints), no allocation.
  // Source: —
  // Since: —
  template <size_t C>
  uint32_t CopyFrom(const Path<C> &p) noexcept {
    n = 0;
    const uint32_t m = p.n < Cap ? p.n : static_cast<uint32_t>(Cap);
    for (uint32_t i = 0; i < m; ++i) {
      pts[i] = p.pts[i];
    }
    n = m;
    return n;
  }

  // What: total 2D length of the checkpoint polyline.
  // Low-level: hypot over legs (<cmath> via types.hpp), no verbs.
  // Cost: O(n), no allocation.
  // Thread: any.
  // Unit: Distance (тип возврата)
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(n), no allocation.
  // Source: —
  // Since: —
  Distance Length() const noexcept {
    float acc = 0.0f;
    for (uint32_t i = 1; i < n; ++i) {
      acc += pts[i].Dist2D(pts[i - 1]);
    }
    return Distance{acc};
  }

  // What: nearest point on the checkpoint polyline to a world point (2D);
  //   None when empty. Segments win over vertices, so a query between two
  //   far checkpoints projects onto the leg; index is the winning segment
  //   start (0 for a single-point route), ties keep the first segment.
  // Low-level: per-segment 2D projection, one sqrt, no verbs.
  // Cost: O(n), no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(n), no allocation.
  // Source: —
  // Since: —
  fn::Option<RouteHit> Nearest(Vec3 p) const noexcept {
    if (n == 0) {
      return fn::Option<RouteHit>{};
    }
    uint32_t best = 0;
    float best_d2 = pts[0].DistanceSqr2D(p);
    for (uint32_t i = 1; i < n; ++i) {
      const float dx = pts[i].x - pts[i - 1].x;
      const float dy = pts[i].y - pts[i - 1].y;
      const float len2 = dx * dx + dy * dy;
      float t = 0.0f;
      if (len2 > 0.0f) {
        t = ((p.x - pts[i - 1].x) * dx + (p.y - pts[i - 1].y) * dy) / len2;
        t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
      }
      const float qx = pts[i - 1].x + dx * t - p.x;
      const float qy = pts[i - 1].y + dy * t - p.y;
      const float d2 = qx * qx + qy * qy;
      if (d2 < best_d2) {
        best_d2 = d2;
        best = i - 1;
      }
    }
    fn::Option<RouteHit> out;
    float d = 0.0f;
    if (best_d2 > 0.0f) {
      d = static_cast<float>(std::sqrt(best_d2));
    }
    out = RouteHit{best, Distance{d}};
    return out;
  }

  // What: branch route starting at checkpoint idx (O-18 fork): suffix
  //   idx..n with the same name; false and empty out when idx >= n, except
  //   a failed self-branch (out aliases *this) leaves the route untouched.
  //   A successful self-branch compacts the suffix in place.
  // Low-level: suffix copy, no verbs.
  // Cost: O(n - idx), no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(n - idx), no allocation.
  // Source: —
  // Since: —
  bool BranchFrom(uint32_t idx, Route &out) const noexcept {
    if (idx >= n) {
      if (&out != this) {
        out = Route{};
      }
      return false;
    }
    if (&out == this) {
      uint32_t m = 0;
      for (uint32_t i = idx; i < n; ++i) {
        out.pts[m++] = pts[i];
      }
      out.n = m;
      return true;
    }
    out = Route{};
    out.name = name;
    for (uint32_t i = idx; i < n; ++i) {
      out.pts[out.n++] = pts[i];
    }
    return true;
  }

  // What: draws the checkpoint polyline (B3-9): one Line3D per leg, no-op
  //   without a host (same guard as every Render verb wrapper).
  // Low-level: Render::Line3D verbs, no new ABI.
  // Cost: O(n) verb calls, no allocation.
  // Thread: game thread (draw phase).
  // Unit: —
  // Thread level: Game
  // Phase: game thread (draw phase).
  // Price: Costly — O(n) verb calls, no allocation.
  // Source: —
  // Since: —
  void Draw(Color col, float thickness = 1.5f) const noexcept {
    for (uint32_t i = 1; i < n; ++i) {
      ::dota::Render::Line3D(pts[i - 1], pts[i], col, thickness);
    }
  }
};

namespace eta_checks {
// Нулевая цена в .obj: плоские value-типы без vtable.
static_assert(sizeof(EtaFactors) == 24);
static_assert(sizeof(EtaSpread) == 12);
static_assert(sizeof(RouteHit) == 8);
static_assert(std::is_trivially_copyable_v<EtaFactors>);
static_assert(std::is_trivially_copyable_v<EtaSpread>);
static_assert(std::is_trivially_copyable_v<Route<32>>);
static_assert(std::is_trivially_copyable_v<RouteHit>);
// Пустой маршрут даёт нулевой спред, квантили зажаты на концах. В самих
// static_assert только круглые скобки: фигурные ломают api_docs-парсер
// (внутреннее Name(...) читается как недокументированная функция).
constexpr EtaSpread kZeroSpread{};
constexpr Duration kZeroDur{};
static_assert(kZeroSpread.Quantile(-1.0f) == kZeroDur);
static_assert(kZeroSpread.Quantile(2.0f) == kZeroDur);
}  // namespace eta_checks

// What: cache key: endpoints + full snapshot identity + quantized tuning.
// Low-level: plain value; the snapshot identity is the cell pointer, dims,
//   origin, cell size, version and bind epoch. An Attach rebind resets the
//   version to 0, so the epoch is what separates the old map from the new
//   one; raw cell writes that bypass the setters must call MarkChanged().
// Cost: zero (compile-time hash).
// Thread: any.
struct RouteKey {
  uint32_t sx = 0;
  uint32_t sy = 0;
  uint32_t gx = 0;
  uint32_t gy = 0;
  uint64_t version = 0;
  const Cell *cells = nullptr;
  uint32_t w = 0;
  uint32_t h = 0;
  Vec3 origin{};
  float cell_world = 0.0f;
  uint64_t bind_epoch = 0;
  uint32_t opts_hash = 0;
  uint32_t mob_hash = 0;
  uint32_t anchor_set = 0;
  uint32_t anchor_x = 0;
  uint32_t anchor_y = 0;

  constexpr bool operator==(const RouteKey &) const noexcept = default;
};

// What: field-wise FNV-1a hash of a RouteKey (ADL-found by fn::LruCache).
// Low-level: hashes every field value, never padding bytes: padding is
//   indeterminate, so the default HashBytes-over-object would hash garbage
//   and turn equal keys into spurious misses.
// Cost: O(1), no allocation.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), no allocation.
// Source: —
// Since: —
inline uint64_t HashValue(const RouteKey &k) noexcept {
  uint64_t h = 14695981039346656037ULL;
  const auto mix = [&](uint64_t v) noexcept {
    h ^= v + 0x9e3779b97f4a7c15ULL + (h << 6) + (h >> 2);
    h *= 1099511628211ULL;
  };
  const auto mix32 = [&](uint32_t v) noexcept {
    mix(static_cast<uint64_t>(v));
  };
  const auto mixf = [&](float v) noexcept {
    mix32(std::bit_cast<uint32_t>(v));
  };
  mix32(k.sx);
  mix32(k.sy);
  mix32(k.gx);
  mix32(k.gy);
  mix(k.version);
  mix(static_cast<uint64_t>(reinterpret_cast<uintptr_t>(k.cells)));
  mix32(k.w);
  mix32(k.h);
  mixf(k.origin.x);
  mixf(k.origin.y);
  mixf(k.origin.z);
  mixf(k.cell_world);
  mix(k.bind_epoch);
  mix32(k.opts_hash);
  mix32(k.mob_hash);
  mix32(k.anchor_set);
  mix32(k.anchor_x);
  mix32(k.anchor_y);
  return h;
}

// What: quantize solve tuning into a cache-key word (sign-preserving: a
//   negative fog/danger weight hashes differently from zero).
// Low-level: float scaling + sign-preserving casts, no verbs.
// Cost: O(1), no allocation.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), no allocation.
// Source: —
// Since: —
inline uint32_t HashOpts(const SolveOpts &o) noexcept {
  const auto q = [](float v, float k) noexcept {
    const float s = v * k;
    const int32_t i =
        static_cast<int32_t>(s >= 0.0f ? s + 0.5f : s - 0.5f);
    return static_cast<uint32_t>(i);
  };
  uint32_t h = 2166136261u;
  const uint32_t parts[8] = {
      q(o.speed.ups, 1000.0f), q(o.danger_weight, 10000.0f),
      q(o.fog_weight, 10000.0f), q(o.climb_per_unit, 1000000.0f),
      q(o.max_climb.units, 1000.0f),
      static_cast<uint32_t>((o.profile.flying ? 1u : 0u) |
                            (o.profile.tree_walker ? 2u : 0u) |
                            (o.profile.phased ? 4u : 0u)),
      q(o.profile.radius.units, 1000.0f),
      static_cast<uint32_t>(o.avoid_zone)};
  for (uint32_t p : parts) {
    h ^= p;
    h *= 16777619u;
  }
  return h;
}

// What: quantize mobility readiness into a cache-key word: every range and
//   every cast time that changes the route participates (sign-preserving).
// Low-level: flag packing + float scaling, no verbs.
// Cost: O(1), no allocation.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), no allocation.
// Source: —
// Since: —
inline uint32_t HashMobility(const Mobility &m) noexcept {
  const auto q = [](float v, float k) noexcept {
    const float s = v * k;
    const int32_t i =
        static_cast<int32_t>(s >= 0.0f ? s + 0.5f : s - 0.5f);
    return static_cast<uint32_t>(i);
  };
  uint32_t h = 2166136261u;
  const uint32_t parts[9] = {
      m.blink_ready ? q(m.blink_range.units, 1000.0f) : 0u,
      m.dash_ready ? q(m.dash_range.units, 1000.0f) : 0u,
      m.force_ready ? q(m.force_range.units, 1000.0f) : 0u,
      m.blink_ready ? q(m.blink_cast.seconds, 1000.0f) : 0u,
      m.dash_ready ? q(m.dash_cast.seconds, 1000.0f) : 0u,
      m.force_ready ? q(m.force_cast.seconds, 1000.0f) : 0u,
      m.tp_ready ? q(m.tp_cast.seconds, 1000.0f) : 0u,
      m.travel_ready ? q(m.travel_cast.seconds, 1000.0f) : 0u,
      (m.blink_ready ? 1u : 0u) | (m.dash_ready ? 2u : 0u) |
          (m.force_ready ? 4u : 0u) | (m.tp_ready ? 8u : 0u) |
          (m.travel_ready ? 16u : 0u)};
  for (uint32_t p : parts) {
    h ^= p;
    h *= 16777619u;
  }
  return h;
}

// What: version-keyed route cache (O-16 re-plan only on change).
// Low-level: fn::LruCache over SolveWithEdges; key carries the snapshot
//   version, so edits auto-invalidate without explicit clearing.
// Cost: one cache probe per call; hits skip the A* entirely.
// Thread: owning thread only (cache is not internally locked).
template <size_t N = 16, size_t Cap = 256> struct RouteCache {
  fn::LruCache<RouteKey, Path<Cap>, N> impl_{};
  uint64_t hits_ = 0;
  uint64_t misses_ = 0;

  // What: cached route: hit returns the stored path, miss solves + stores.
  // Low-level: LruCache probe, SolveWithEdges on miss; no verbs. Every miss
  //   counts, solved or not; only solved routes are stored (a failed lookup
  //   re-solves next time instead of caching the failure).
  // Cost: O(1) on hit, one full solve on miss; no allocation.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1) on hit, one full solve on miss; no allocation.
  // Source: —
  // Since: —
  fn::Result<float, fn::Fault> CachedSolve(const NavSnapshot &s, CellPos from,
                                           CellPos goal, const SolveOpts &o,
                                           const Mobility &m,
                                           const SolveScratch &sc,
                                           Path<Cap> &out,
                                           fn::Option<CellPos> tp_anchor = fn::Option<CellPos>()) noexcept {
    const RouteKey k{from.x,
                     from.y,
                     goal.x,
                     goal.y,
                     s.version,
                     s.cells,
                     s.w,
                     s.h,
                     s.origin,
                     s.cell_world,
                     s.bind_epoch,
                     HashOpts(o),
                     HashMobility(m),
                     tp_anchor.HasValue() ? 1u : 0u,
                     tp_anchor.HasValue() ? tp_anchor->x : 0u,
                     tp_anchor.HasValue() ? tp_anchor->y : 0u};
    if (auto hit = impl_.Get(k); hit.HasValue()) {
      out = **hit;
      ++hits_;
      return fn::Result<float, fn::Fault>::MakeOk(out.cost_time);
    }
    ++misses_;
    fn::Result<float, fn::Fault> r =
        SolveWithEdges(s, from, goal, o, m, sc, out, tp_anchor);
    if (r.IsOk()) {
      impl_.Put(k, out);
    }
    return r;
  }

  // What: drop all cached routes and zero the hit/miss counters (explicit
  //   reset, e.g. on profile switch; Hits/Misses count since this call).
  // Low-level: LruCache clear + counter stores, no verbs.
  // Cost: O(N), no locks.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(N), no locks.
  // Source: —
  // Since: —
  void Clear() noexcept {
    impl_.Clear();
    hits_ = 0;
    misses_ = 0;
  }

  // What: cache hit count since construction/last Clear.
  // Low-level: counter read, no verbs.
  // Cost: O(1), no locks.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no locks.
  // Source: —
  // Since: —
  uint64_t Hits() const noexcept { return hits_; }

  // What: cache probe-miss count since construction/last Clear (every
  //   miss counts, including lookups the solver then fails to route).
  // Low-level: counter read, no verbs.
  // Cost: O(1), no locks.
  // Thread: owning thread only.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no locks.
  // Source: —
  // Since: —
  uint64_t Misses() const noexcept { return misses_; }
};

} // namespace dota::nav

