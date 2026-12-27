#pragma once

// Typed map zones + shared spatial index (plan_v3 D-25, O-19).
//
// Zones are the typed view of the committed map tables (dota/generated/
// map_data.gen.hpp) plus the canonical dota::map constants: fountains from
// kRadiantFountain/kDireFountain, camps from MapCampBox rows (the box is the
// block zone, the center + half-diagonal is the query disc), runes from
// MapRuneSpawn rows (points). Lane/Roshan/HighGround have no committed
// static source (the entity lump payload is undecodable, see the generator
// probe in map_data.gen.hpp) and are live-only: build them from World::
// queries (lane waypoints, Roshan entity, GridNav height) and push them
// into the same index. No new ABI verbs: this builds on top of the
// existing GridNav::*/Nav_* surface, it does not replace it.
//
// The index is header-only, CRT-free (no exceptions, no STL containers,
// caller-owned buffers) so every plugin — Direct and COFF .obj — shares
// the same query shape the host keeps for units/trees/zones.

#include "dota/detail/abi_autogen.hpp"
#include "dota/generated/map_data.gen.hpp"
#include "dota/shapes.hpp"
#include "dota/types.hpp"
#include "dota/units.hpp"
#include "fn/option.hpp"

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>

namespace dota::map {

// What: Map zone kind (plan_v3 O-19), in task order.
// Low-level: none, pure vocabulary over the map tables.
// Cost: none (enum).
// Thread: any.
enum class ZoneKind : uint8_t {
  Fountain,
  Camp,
  Lane,
  Rune,
  Roshan,
  HighGround,
};

// What: One typed map zone: kind, 2D center, query radius, source row id.
// Low-level: rows come from map_data tables (camps/runes) or dota::map constants (fountains).
// Cost: none (plain value, 8-byte aligned, trivially copyable).
// Thread: any.
struct Zone {
  ZoneKind kind = ZoneKind::HighGround;
  Vec3 center{};
  // 2D extent in units; 0 marks a point zone (rune spawn, fountain pin):
  // the query radius supplies the extent.
  float radius = 0.0f;
  // map_data row id; 0 marks a synthetic zone derived from dota::map
  // constants (fountains) rather than from a table row.
  uint32_t id = 0;

  constexpr bool operator==(const Zone &) const noexcept = default;

  // What: Tests whether a world point falls inside the zone disc (2D).
  // Low-level: Vec3::IsInRange2D against center/radius; no verbs.
  // Cost: O(1) arithmetic, no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1) arithmetic, no allocation.
  // Source: —
  // Since: —
  bool Contains(Vec3 p) const noexcept { return center.IsInRange2D(p, radius); }
};

// What: Collects the static zones into caller storage: camps, then runes, then fountains.
// Low-level: map_data tables (kCampBoxes/kRuneSpawns) + dota::map::k*Fountain; camp radius
//   is half the 2D block-box diagonal, runes/fountains are point zones (radius 0).
// Cost: no allocation; one pass over the tables, truncated to cap.
// Thread: any thread; tables and constants are immutable.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation; one pass over the tables, truncated to cap.
// Source: —
// Since: —
inline size_t CollectStaticZones(Zone *out, size_t cap) noexcept {
  if (out == nullptr || cap == 0) {
    return 0;
  }
  size_t m = 0;
  for (const map_data::MapCampBox &b : map_data::kCampBoxes) {
    if (m >= cap) {
      break;
    }
    const float dx = b.max.x - b.min.x;
    const float dy = b.max.y - b.min.y;
    // 2D half-diagonal of the committed block box: data-derived, no tuning.
    const float half_diag =
        0.5f * std::sqrt(dx * dx + dy * dy);
    out[m++] = Zone{ZoneKind::Camp, b.center, half_diag, b.id};
  }
  for (const map_data::MapRuneSpawn &r : map_data::kRuneSpawns) {
    if (m >= cap) {
      break;
    }
    out[m++] = Zone{ZoneKind::Rune, r.pos, 0.0f, r.id};
  }
  if (m < cap) {
    out[m++] = Zone{ZoneKind::Fountain, kRadiantFountain, 0.0f, 0};
  }
  if (m < cap) {
    out[m++] = Zone{ZoneKind::Fountain, kDireFountain, 0.0f, 0};
  }
  return m;
}

// What: typed disc zone (O-19): center + unit-typed radius for inside /
//   overlap / border-distance queries and debug drawing.
// Low-level: 2D arithmetic, no verbs except Draw.
// Cost: O(1) per query, no allocation.
// Thread: any.
struct CircleZone {
  Vec3 center{};
  Distance radius{};

  constexpr bool operator==(const CircleZone &) const noexcept = default;

  // What: true when p falls inside the disc (2D); empty radius holds nothing.
  // Low-level: squared-distance compare, no verbs.
  // Cost: O(1), no allocation.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  constexpr bool Contains(Vec3 p) const noexcept {
    return radius.units > 0.0f && center.IsInRange2D(p, radius.units);
  }

  // What: true when two discs overlap or touch (2D); empty holds nothing.
  // Low-level: squared-distance compare, no verbs.
  // Cost: O(1), no allocation.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  constexpr bool Intersects(const CircleZone &o) const noexcept {
    if (!(radius.units > 0.0f) || !(o.radius.units > 0.0f)) {
      return false;
    }
    const float rr = radius.units + o.radius.units;
    return center.DistanceSqr2D(o.center) <= rr * rr;
  }

  // What: distance from p to the border (2D): radius at the center, gap
  //   outside, zero on the border; degenerate radius measures to the center.
  // Low-level: one 2D length, no verbs.
  // Cost: O(1), no allocation.
  // Thread: any.
  // Unit: Distance (тип возврата)
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  Distance DistanceToBorder(Vec3 p) const noexcept {
    const float d = center.Dist2D(p);
    if (!(radius.units > 0.0f)) {
      return Distance{d};
    }
    return Distance{d >= radius.units ? d - radius.units : radius.units - d};
  }

  // What: draws the disc outline (B3-9): tessellated ring through the
  //   polygon verb, no-op without a host.
  // Low-level: Gfx_DrawPolygon3D verb, no new ABI.
  // Cost: O(segments) stack arithmetic + one verb, no allocation.
  // Thread: game thread (draw phase).
  // Unit: —
  // Thread level: Game
  // Phase: game thread (draw phase).
  // Price: Cheap — O(segments) stack arithmetic + one verb, no allocation.
  // Source: —
  // Since: —
  void Draw(Color border, Color fill, float thickness = 1.5f,
            uint32_t segments = 24) const noexcept {
    const auto *api = ::dota::detail::g_Api;
    if (api == nullptr || api->Gfx_DrawPolygon3D == nullptr) {
      return;
    }
    uint32_t segs = segments < 3u ? 3u : segments;
    if (segs > 24u) {
      segs = 24u;
    }
    Vec3 ring[24]{};
    constexpr float kTwoPi = 6.283185307179586f;
    for (uint32_t i = 0; i < segs; ++i) {
      const float a =
          kTwoPi * static_cast<float>(i) / static_cast<float>(segs);
      ring[i] = Vec3{center.x + std::cos(a) * radius.units,
                     center.y + std::sin(a) * radius.units, center.z};
    }
    api->Gfx_DrawPolygon3D({ring, static_cast<size_t>(segs)}, border, fill,
                           thickness);
  }
};

// What: typed polygon zone (O-19): caller-owned ring for inside / overlap /
//   border-distance queries and debug drawing (forests, rivers and custom
//   areas are caller-built: the committed entity lump carries no polygon
//   source, so the SDK fabricates none).
// Low-level: 2D arithmetic over caller storage, no verbs except Draw.
// Cost: O(n) per query, no allocation.
// Thread: any.
template <size_t Cap = 8> struct PolyZone {
  static_assert(Cap >= 3, "dota::map::PolyZone needs room for 3+ vertices");
  Vec3 pts[Cap]{};
  uint32_t n = 0;

  constexpr bool operator==(const PolyZone &) const noexcept = default;

  // What: appends one ring vertex; false when full.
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

  // What: true when p falls inside the ring (2D even-odd rule) or on its
  //   border; fewer than 3 vertices and NaN points hold nothing. Border is
  //   inclusive (CircleZone parity), so an edge hit never reaches ray-cast
  //   parity, which alone answers left/right border points inconsistently.
  // Low-level: exact on-segment test, then ray cast over edges, no verbs.
  // Cost: O(n), no allocation.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(n), no allocation.
  // Source: —
  // Since: —
  constexpr bool Contains(Vec3 p) const noexcept {
    if (n < 3) {
      return false;
    }
    bool inside = false;
    for (uint32_t i = 0, j = n - 1; i < n; j = i++) {
      const Vec3 &a = pts[i];
      const Vec3 &b = pts[j];
      const float cross =
          (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
      if (cross == 0.0f &&
          (p.x - a.x) * (p.x - b.x) + (p.y - a.y) * (p.y - b.y) <= 0.0f) {
        return true;
      }
      if ((a.y > p.y) != (b.y > p.y)) {
        const float t = (p.y - a.y) / (b.y - a.y);
        if (p.x < a.x + t * (b.x - a.x)) {
          inside = !inside;
        }
      }
    }
    return inside;
  }

  // What: true when a disc touches the polygon (2D): disc center inside,
  //   polygon vertex inside the disc, or an edge within disc radius.
  // Low-level: Contains + squared segment distances, no verbs.
  // Cost: O(n), no allocation.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(n), no allocation.
  // Source: —
  // Since: —
  constexpr bool Intersects(const CircleZone &c) const noexcept {
    if (n < 3 || !(c.radius.units > 0.0f)) {
      return false;
    }
    if (Contains(c.center) || c.Contains(pts[0])) {
      return true;
    }
    const float r2 = c.radius.units * c.radius.units;
    for (uint32_t i = 1; i < n; ++i) {
      if (math::DistSqrToSegment(pts[i - 1].To2D(), pts[i].To2D(),
                                 c.center.To2D()) <= r2) {
        return true;
      }
    }
    return math::DistSqrToSegment(pts[n - 1].To2D(), pts[0].To2D(),
                                  c.center.To2D()) <= r2;
  }

  // What: true when two rings overlap (2D): a vertex inside either way or
  //   a crossing edge pair; degenerate rings never intersect.
  // Low-level: Contains + centerline segment crossings, no verbs.
  // Cost: O(n*m), no allocation.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(n*m), no allocation.
  // Source: —
  // Since: —
  template <size_t C>
  constexpr bool Intersects(const PolyZone<C> &o) const noexcept {
    if (n < 3 || o.n < 3) {
      return false;
    }
    for (uint32_t i = 0; i < n; ++i) {
      if (o.Contains(pts[i])) {
        return true;
      }
    }
    for (uint32_t i = 0; i < o.n; ++i) {
      if (Contains(o.pts[i])) {
        return true;
      }
    }
    for (uint32_t i = 0; i < n; ++i) {
      const math::Line e{pts[i].To2D(), pts[(i + 1) % n].To2D(), 0.0f};
      for (uint32_t j = 0; j < o.n; ++j) {
        const math::Line f{o.pts[j].To2D(), o.pts[(j + 1) % o.n].To2D(),
                           0.0f};
        if (math::Intersects(e, f)) {
          return true;
        }
      }
    }
    return false;
  }

  // What: distance from p to the ring border (2D, min over edges); empty
  //   rings answer zero.
  // Low-level: squared segment distances + one sqrt, no verbs.
  // Cost: O(n), no allocation.
  // Thread: any.
  // Unit: Distance (тип возврата)
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(n), no allocation.
  // Source: —
  // Since: —
  Distance DistanceToBorder(Vec3 p) const noexcept {
    if (n == 0) {
      return Distance{};
    }
    float best = pts[0].DistanceSqr2D(p);
    for (uint32_t i = 1; i < n; ++i) {
      const float d2 = math::DistSqrToSegment(pts[i - 1].To2D(),
                                              pts[i].To2D(), p.To2D());
      if (d2 < best) {
        best = d2;
      }
    }
    if (n > 1) {
      const float d2 = math::DistSqrToSegment(pts[n - 1].To2D(),
                                              pts[0].To2D(), p.To2D());
      if (d2 < best) {
        best = d2;
      }
    }
    return Distance{static_cast<float>(std::sqrt(best > 0.0f ? best : 0.0f))};
  }

  // What: draws the ring outline (B3-9) through the polygon verb, no-op
  //   without a host or with fewer than 3 vertices.
  // Low-level: Gfx_DrawPolygon3D verb, no new ABI.
  // Cost: one verb call, no allocation.
  // Thread: game thread (draw phase).
  // Unit: —
  // Thread level: Game
  // Phase: game thread (draw phase).
  // Price: Cheap — one verb call, no allocation.
  // Source: —
  // Since: —
  void Draw(Color border, Color fill, float thickness = 1.5f) const noexcept {
    const auto *api = ::dota::detail::g_Api;
    if (api == nullptr || api->Gfx_DrawPolygon3D == nullptr || n < 3) {
      return;
    }
    api->Gfx_DrawPolygon3D({pts, n}, border, fill, thickness);
  }
};

// What: one typed map region (O-19): either a disc or a polygon ring, plus
//   game-zone converters. Camps/fountains/runes convert from the committed
//   static tables; forests/rivers stay caller-built polygons (no committed
//   source, no fabricated coordinates).
// Low-level: tagged inline payload, dispatch per query, no verbs except Draw.
// Cost: inline storage, trivially copyable; queries cost the active shape.
// Thread: any.
struct Region {
  // What: which payload answers the queries (O-19 shape tag).
  // Low-level: none, plain tag for the dispatch below.
  // Cost: none (enum).
  // Thread: any.
  enum class Kind : uint8_t { Empty, Disc, Poly };

  Kind kind = Kind::Empty;
  CircleZone disc{};
  PolyZone<32> poly{};

  constexpr bool operator==(const Region &) const noexcept = default;

  // What: region wrapping a disc zone.
  // Low-level: payload copy, no verbs.
  // Cost: O(1), no allocation.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  static constexpr Region FromDisc(CircleZone z) noexcept {
    Region r{};
    r.kind = Kind::Disc;
    r.disc = z;
    return r;
  }

  // What: region wrapping a polygon zone of any caller cap (forests and
  //   rivers pack up to 32 vertices); longer rings truncate to 32, the same
  //   truncation rule as Route::CopyFrom.
  // Low-level: vertex copy, no verbs.
  // Cost: O(vertices), no allocation.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(vertices), no allocation.
  // Source: —
  // Since: —
  template <size_t C>
  static constexpr Region FromPoly(const PolyZone<C> &p) noexcept {
    Region r{};
    r.kind = Kind::Poly;
    const uint32_t m = p.n < 32u ? p.n : 32u;
    for (uint32_t i = 0; i < m; ++i) {
      r.poly.pts[i] = p.pts[i];
    }
    r.poly.n = m;
    return r;
  }

  // What: true when p falls inside the active shape (2D); empty holds nothing.
  // Low-level: dispatches to the active shape, no verbs.
  // Cost: shape query cost, no allocation.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — shape query cost, no allocation.
  // Source: —
  // Since: —
  constexpr bool Contains(Vec3 p) const noexcept {
    if (kind == Kind::Disc) {
      return disc.Contains(p);
    }
    if (kind == Kind::Poly) {
      return poly.Contains(p);
    }
    return false;
  }

  // What: true when two regions overlap (2D); empty never intersects.
  // Low-level: dispatches to the active shape pair, no verbs.
  // Cost: shape-pair query cost, no allocation.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — shape-pair query cost, no allocation.
  // Source: —
  // Since: —
  constexpr bool Intersects(const Region &o) const noexcept {
    if (kind == Kind::Disc && o.kind == Kind::Disc) {
      return disc.Intersects(o.disc);
    }
    if (kind == Kind::Disc && o.kind == Kind::Poly) {
      return o.poly.Intersects(disc);
    }
    if (kind == Kind::Poly && o.kind == Kind::Disc) {
      return poly.Intersects(o.disc);
    }
    if (kind == Kind::Poly && o.kind == Kind::Poly) {
      return poly.Intersects(o.poly);
    }
    return false;
  }

  // What: distance from p to the active border (2D); empty answers zero.
  // Low-level: dispatches to the active shape, no verbs.
  // Cost: shape query cost, no allocation.
  // Thread: any.
  // Unit: Distance (тип возврата)
  // Thread level: Any
  // Phase: —
  // Price: Cheap — shape query cost, no allocation.
  // Source: —
  // Since: —
  Distance DistanceToBorder(Vec3 p) const noexcept {
    if (kind == Kind::Disc) {
      return disc.DistanceToBorder(p);
    }
    if (kind == Kind::Poly) {
      return poly.DistanceToBorder(p);
    }
    return Distance{};
  }

  // What: draws the active shape (B3-9), no-op when empty or hostless.
  // Low-level: shape Draw dispatch, no new ABI.
  // Cost: shape draw cost, no allocation.
  // Thread: game thread (draw phase).
  // Unit: —
  // Thread level: Game
  // Phase: game thread (draw phase).
  // Price: Cheap — shape draw cost, no allocation.
  // Source: —
  // Since: —
  void Draw(Color border, Color fill, float thickness = 1.5f) const noexcept {
    if (kind == Kind::Disc) {
      disc.Draw(border, fill, thickness);
    } else if (kind == Kind::Poly) {
      poly.Draw(border, fill, thickness);
    }
  }
};

// What: converts a static map zone (camp block box, fountain pin) into a
//   typed disc: center kept, float extent wrapped in Distance.
// Low-level: field copies, no verbs.
// Cost: O(1), no allocation.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), no allocation.
// Source: —
// Since: —
constexpr CircleZone ZoneToCircle(const Zone &z) noexcept {
  return CircleZone{z.center, Distance{z.radius}};
}

// What: index of the first region containing p (2D); None when no region
//   covers the point. Linear scan: keep hot sets small, use BvhIndex over
//   centers for the broadphase (same shape the host keeps for units/zones).
// Low-level: Contains per region, no verbs.
// Cost: O(regions), no allocation.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(regions), no allocation.
// Source: —
// Since: —
inline fn::Option<uint32_t> FindContaining(std::span<const Region> regions,
                                           Vec3 p) noexcept {
  for (size_t i = 0; i < regions.size(); ++i) {
    if (regions[i].Contains(p)) {
      fn::Option<uint32_t> out;
      out = static_cast<uint32_t>(i);
      return out;
    }
  }
  return fn::Option<uint32_t>{};
}

namespace zone_checks {
// Нулевая цена в .obj: плоские value-типы без vtable.
static_assert(sizeof(CircleZone) == 16);
static_assert(std::is_trivially_copyable_v<CircleZone>);
static_assert(std::is_trivially_copyable_v<PolyZone<8>>);
static_assert(std::is_trivially_copyable_v<Region>);
// Эталонная геометрия (все запросы — constexpr, кроме DistanceToBorder:
// там один sqrt). Значения — именованные constexpr выше, в самих
// static_assert только круглые скобки: фигурные ломают api_docs-парсер
// (внутреннее Name(...) читается как недокументированная функция).
constexpr Vec3 kIn34{3.0f, 4.0f, 0.0f};
constexpr Vec3 kOutTT{10.0f, 10.0f, 0.0f};
constexpr Vec3 kEdgeX{10.0f, 0.0f, 0.0f};
constexpr Vec3 kOrigin{};
constexpr CircleZone kUnit{{0.0f, 0.0f, 0.0f}, Distance{10.0f}};
constexpr CircleZone kTouch{{20.0f, 0.0f, 0.0f}, Distance{10.0f}};
constexpr CircleZone kFar{{21.0f, 0.0f, 0.0f}, Distance{10.0f}};
constexpr CircleZone kEmptyDisc{};
constexpr Region kEmpty{};
static_assert(kUnit.Contains(kIn34));
static_assert(!kUnit.Contains(kOutTT));
static_assert(kUnit.Contains(kEdgeX));
static_assert(kUnit.Intersects(kTouch));
static_assert(!kUnit.Intersects(kFar));
static_assert(!kEmptyDisc.Contains(kOrigin));
static_assert(!kEmptyDisc.Intersects(kUnit));
static_assert(Region::FromDisc(kUnit).Contains(kIn34));
static_assert(!kEmpty.Contains(kOrigin));
static_assert(!kEmpty.Intersects(Region::FromDisc(kUnit)));
}  // namespace zone_checks

// Shared 2D bounding-volume hierarchy over points (zone centers, unit
// positions, tree spots): the same query shape for every plugin.
// Median-of-three + 3-way partition; degenerate or over-deep subtrees
// become leaves, so a rebuild is always correct (a leaf scans its points)
// and a radius query always agrees with brute force. Depth is capped at
// 60 during the build, therefore the iterative query stack of 64 slots
// can never overflow: the frontier of a depth-first walk holds at most
// depth + 1 nodes.
template <size_t kMaxPoints = 256> class BvhIndex {
public:
  // What: BVH node: 2D bounds plus either two child indices or a leaf point range.
  // Low-level: none, plain aggregate inside the index storage.
  // Cost: none (32 bytes, trivially copyable).
  // Thread: same as the owning index (not thread-safe on its own).
  struct Node {
    float minx = 0.0f;
    float miny = 0.0f;
    float maxx = 0.0f;
    float maxy = 0.0f;
    // Internal node: left/right are child indices. Leaf: both are -1 and
    // [start, start + count) spans the index's order_ array.
    int32_t left = -1;
    int32_t right = -1;
    int32_t start = 0;
    int32_t count = 0;
  };

  static constexpr size_t kCapacity = kMaxPoints;

  // What: Rebuilds the index over pts (copies the points); false when pts exceeds capacity.
  // Low-level: pure arithmetic over caller memory; no verbs, no allocation.
  // Cost: O(n log n) average; copies n points into index storage.
  // Thread: not thread-safe; one index per thread or external locking.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(n log n) average; copies n points into index storage.
  // Source: —
  // Since: —
  bool Rebuild(std::span<const Vec3> pts) noexcept {
    // Index 0 is the root; children allocate from 1.
    nodes_used_ = 1;
    size_ = 0;
    if (pts.size() > kMaxPoints) {
      return false;
    }
    const auto n = static_cast<int32_t>(pts.size());
    for (int32_t i = 0; i < n; ++i) {
      points_[i] = pts[static_cast<size_t>(i)];
      order_[i] = static_cast<uint32_t>(i);
    }
    size_ = n;
    if (n == 0) {
      return true;
    }
    Build(0, 0, n, 0);
    return true;
  }

  // What: Writes the indices of points within r of c (2D) into out; returns the written count.
  // Low-level: iterative depth-first walk over the node array; no verbs, no allocation.
  // Cost: O(log n + hits) average; truncated to out.size(), extra hits are dropped.
  // Thread: safe for concurrent queries when no Rebuild runs alongside.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(log n + hits) average; truncated to out.size(), extra hits are dropped.
  // Source: —
  // Since: —
  size_t QueryRadius(Vec3 c, float r,
                     std::span<uint32_t> out) const noexcept {
    size_t m = 0;
    if (size_ == 0 || r < 0.0f || out.empty()) {
      return 0;
    }
    const float r2 = r * r;
    int32_t stack[64];
    int top = 0;
    stack[top++] = 0;
    while (top > 0) {
      const Node &nd = nodes_[stack[--top]];
      float dx = 0.0f;
      if (c.x < nd.minx) {
        dx = nd.minx - c.x;
      } else if (c.x > nd.maxx) {
        dx = c.x - nd.maxx;
      }
      float dy = 0.0f;
      if (c.y < nd.miny) {
        dy = nd.miny - c.y;
      } else if (c.y > nd.maxy) {
        dy = c.y - nd.maxy;
      }
      if (dx * dx + dy * dy > r2) {
        continue;
      }
      if (nd.left < 0) {
        for (int32_t k = 0; k < nd.count; ++k) {
          const uint32_t idx = order_[nd.start + k];
          if (points_[idx].DistanceSqr2D(c) <= r2) {
            if (m < out.size()) {
              out[m++] = idx;
            }
          }
        }
      } else if (top + 2 <= 64) {
        // Depth-capped build keeps the frontier within the stack.
        stack[top++] = nd.left;
        stack[top++] = nd.right;
      } else {
        // Unreachable at kMaxDepth=60 (frontier holds at most depth + 1
        // nodes): scan the node as a leaf so the result stays complete
        // instead of silently dropping a subtree.
        for (int32_t k = 0; k < nd.count; ++k) {
          const uint32_t idx = order_[nd.start + k];
          if (points_[idx].DistanceSqr2D(c) <= r2) {
            if (m < out.size()) {
              out[m++] = idx;
            }
          }
        }
      }
    }
    return m;
  }

  // What: Returns the number of indexed points (0 after an empty or failed rebuild).
  // Low-level: none, stored count.
  // Cost: O(1).
  // Thread: any; the count is set by Rebuild.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  size_t Size() const noexcept { return static_cast<size_t>(size_); }

private:
  static constexpr int32_t kLeafSize = 8;
  static constexpr int kMaxDepth = 60;

  // What: Reads one axis coordinate of a point (0 for x, 1 for y).
  // Low-level: none, plain field select for the partition step.
  // Cost: O(1), no allocation.
  // Thread: any.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(1), no allocation.
  // Source: —
  // Since: —
  static float Coord(const Vec3 &p, int axis) noexcept {
    return axis == 0 ? p.x : p.y;
  }

  // What: Recursively builds one subtree over order_[start, start + count).
  // Low-level: bounds scan plus median-of-three 3-way partition; degenerate or
  //   over-deep spans become leaves so the tree stays correct and shallow.
  // Cost: O(count log count) average; writes into the index node storage.
  // Thread: Rebuild only; never concurrent with queries.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(count log count) average; writes into the index node storage.
  // Source: —
  // Since: —
  void Build(int32_t node, int32_t start, int32_t count, int depth) noexcept {
    Node &nd = nodes_[node];
    float minx = points_[order_[start]].x;
    float miny = points_[order_[start]].y;
    float maxx = minx;
    float maxy = miny;
    for (int32_t k = start + 1; k < start + count; ++k) {
      const Vec3 &p = points_[order_[k]];
      if (p.x < minx) {
        minx = p.x;
      }
      if (p.x > maxx) {
        maxx = p.x;
      }
      if (p.y < miny) {
        miny = p.y;
      }
      if (p.y > maxy) {
        maxy = p.y;
      }
    }
    nd.minx = minx;
    nd.miny = miny;
    nd.maxx = maxx;
    nd.maxy = maxy;
    nd.start = start;
    nd.count = count;
    if (count <= kLeafSize || depth > kMaxDepth ||
        nodes_used_ + 2 > static_cast<int32_t>(kMaxPoints) * 2) {
      nd.left = -1;
      nd.right = -1;
      return;
    }
    const int axis = (maxx - minx) >= (maxy - miny) ? 0 : 1;
    // Median-of-three pivot over the span endpoints and middle.
    const float a = Coord(points_[order_[start]], axis);
    const float b = Coord(points_[order_[start + count / 2]], axis);
    const float cc = Coord(points_[order_[start + count - 1]], axis);
    float pivot = a;
    if ((a <= b && b <= cc) || (cc <= b && b <= a)) {
      pivot = b;
    } else if ((b <= a && a <= cc) || (cc <= a && a <= b)) {
      pivot = a;
    } else {
      pivot = cc;
    }
    // 3-way partition: < pivot, == pivot, > pivot.
    int32_t lt = start;
    int32_t gt = start + count - 1;
    int32_t i = start;
    while (i <= gt) {
      const float v = Coord(points_[order_[i]], axis);
      if (v < pivot) {
        const uint32_t t = order_[lt];
        order_[lt] = order_[i];
        order_[i] = t;
        ++lt;
        ++i;
      } else if (v > pivot) {
        const uint32_t t = order_[i];
        order_[i] = order_[gt];
        order_[gt] = t;
        --gt;
      } else {
        ++i;
      }
    }
    int32_t mid = lt;
    if (mid == start || mid == start + count) {
      // All values equal (or one side empty): split by count so both
      // children stay non-empty and the depth still shrinks.
      mid = start + count / 2;
      if (mid == start || mid == start + count) {
        nd.left = -1;
        nd.right = -1;
        return;
      }
    }
    const int32_t left = nodes_used_++;
    const int32_t right = nodes_used_++;
    nd.left = left;
    nd.right = right;
    Build(left, start, mid - start, depth + 1);
    Build(right, mid, start + count - mid, depth + 1);
  }

  Vec3 points_[kMaxPoints];
  uint32_t order_[kMaxPoints]{};
  Node nodes_[kMaxPoints * 2]{};
  int32_t size_ = 0;
  int32_t nodes_used_ = 1;
};

} // namespace dota::map
