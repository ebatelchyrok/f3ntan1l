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

#include "dota/generated/map_data.gen.hpp"
#include "dota/types.hpp"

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
  bool Contains(Vec3 p) const noexcept { return center.IsInRange2D(p, radius); }
};

// What: Collects the static zones into caller storage: camps, then runes, then fountains.
// Low-level: map_data tables (kCampBoxes/kRuneSpawns) + dota::map::k*Fountain; camp radius
//   is half the 2D block-box diagonal, runes/fountains are point zones (radius 0).
// Cost: no allocation; one pass over the tables, truncated to cap.
// Thread: any thread; tables and constants are immutable.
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
  size_t Size() const noexcept { return static_cast<size_t>(size_); }

private:
  static constexpr int32_t kLeafSize = 8;
  static constexpr int kMaxDepth = 60;

  // What: Reads one axis coordinate of a point (0 for x, 1 for y).
  // Low-level: none, plain field select for the partition step.
  // Cost: O(1), no allocation.
  // Thread: any.
  static float Coord(const Vec3 &p, int axis) noexcept {
    return axis == 0 ? p.x : p.y;
  }

  // What: Recursively builds one subtree over order_[start, start + count).
  // Low-level: bounds scan plus median-of-three 3-way partition; degenerate or
  //   over-deep spans become leaves so the tree stays correct and shallow.
  // Cost: O(count log count) average; writes into the index node storage.
  // Thread: Rebuild only; never concurrent with queries.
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
