#pragma once

// dota::math — geometry kit (SAM-86). Source: SDK-DESIGN-RU §7.1/7.2.
// 2D shapes over dota::Vec2 with intersection predicates and index selection
// over caller-owned position arrays (SoA-friendly: no allocations, matches go
// into the caller's span; the host Spatial_* verbs stay the fast path for
// live-world queries, this kit is for pure/constexpr geometry and tests).
// All functions constexpr + noexcept, NaN-safe (a NaN point is outside every
// shape). Degenerate shapes (radius/range <= 0, width < 0, zero cone dir)
// contain nothing and never intersect — no Option, plain bool.

#include "dota/types.hpp"
#include "fn/math.hpp"
#include "fn/option.hpp"
#include "fn/variant.hpp"

#include <cstddef>
#include <cstdint>
#include <span>

namespace dota::math {

struct Circle {
  Vec2 center{};
  float radius = 0.0f; // > 0, else the circle is empty
};

struct Cone {
  Vec2 origin{};
  Vec2 dir{1.0f, 0.0f};     // must be normalized
  float half_angle_rad = 0.0f; // (0, pi)
  float range = 0.0f;          // > 0
};

// Segment-with-width (skillshot beam, §7.1 rules): centerline a->b,
// full width across it. width < 0 is degenerate (empty).
struct Line {
  Vec2 a{};
  Vec2 b{};
  float width = 0.0f;
};

struct Ray {
  Vec2 origin{};
  Vec2 dir{1.0f, 0.0f}; // must be normalized
};

// Segment of two points (no width; use Line for a beam with width).
struct Segment2 {
  Vec2 a{};
  Vec2 b{};
};

// Axis-aligned box; min > max (or NaN) is degenerate and contains nothing.
struct AABB2 {
  Vec2 min{};
  Vec2 max{};
};

// Non-owning view of a simple polygon; fewer than 3 points is degenerate.
struct Polygon {
  std::span<const Vec2> pts{};
};

// Skillshot shape: circle, segment-with-width or cone (§7.1).
using SkillshotShape = ::fn::Variant<Circle, Line, Cone>;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr Vec2 ClosestPointOnSegment(Vec2 a, Vec2 b, Vec2 p) noexcept {
  const float dx = b.x - a.x;
  const float dy = b.y - a.y;
  const float len2 = dx * dx + dy * dy;
  if (!(len2 > 0.0f))
    return a;
  float t = ((p.x - a.x) * dx + (p.y - a.y) * dy) / len2;
  t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
  return {a.x + dx * t, a.y + dy * t};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr float DistSqrToSegment(Vec2 a, Vec2 b, Vec2 p) noexcept {
  return ClosestPointOnSegment(a, b, p).DistSqr(p);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr bool Contains(const Circle &c, Vec2 p) noexcept {
  if (!(c.radius > 0.0f))
    return false;
  return c.center.DistSqr(p) <= c.radius * c.radius;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr bool Contains(const Rect &r, Vec2 p) noexcept {
  return r.IsValid() && r.Contains(p);
}

namespace detail_shapes {
// Angular-span test shared by Contains and the cone-circle arc check: true
// when the offset (dx,dy) of squared length dist2 from the apex falls within
// +/- half_angle (precomputed cos_half) of dir. No range check — callers pin
// dist2 themselves (Contains measures the point, the arc check passes the
// exact range squared so construction noise cannot fail the test).
constexpr bool InSpan(Vec2 dir, float cos_half, float dx, float dy,
                      float dist2) noexcept {
  const float along = dx * dir.x + dy * dir.y;
  if (along >= 0.0f)
    // A wide cone (half-angle > 90 deg, cos < 0) covers the whole front
    // half-plane: any forward point within range is inside.
    return cos_half < 0.0f || along * along >= dist2 * cos_half * cos_half;
  // Behind the apex: only a wide cone (half-angle > 90 deg, cos < 0) reaches
  // here; squaring flips the comparison since both sides are negative.
  return cos_half < 0.0f && along * along <= dist2 * cos_half * cos_half;
}
} // namespace detail_shapes

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr bool Contains(const Cone &c, Vec2 p) noexcept {
  if (!(c.range > 0.0f) ||
      !(c.half_angle_rad > 0.0f && c.half_angle_rad < ::fn::kPi))
    return false;
  if (!(c.dir.x * c.dir.x + c.dir.y * c.dir.y > 0.0f))
    return false; // zero dir: degenerate, contains nothing
  const float dx = p.x - c.origin.x;
  const float dy = p.y - c.origin.y;
  const float dist2 = dx * dx + dy * dy;
  if (!(dist2 <= c.range * c.range))
    return false;
  if (dist2 == 0.0f)
    return true; // the apex itself belongs to every non-degenerate cone
  return detail_shapes::InSpan(c.dir, ::fn::Cos(c.half_angle_rad), dx, dy,
                               dist2);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr bool Contains(const Line &l, Vec2 p) noexcept {
  if (!(l.width >= 0.0f))
    return false;
  const float half = l.width * 0.5f;
  return DistSqrToSegment(l.a, l.b, p) <= half * half;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr bool Intersects(const Circle &a, const Circle &b) noexcept {
  if (!(a.radius > 0.0f) || !(b.radius > 0.0f))
    return false;
  const float rr = a.radius + b.radius;
  return a.center.DistSqr(b.center) <= rr * rr;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr bool Intersects(const Circle &c, const Line &l) noexcept {
  if (!(c.radius > 0.0f) || !(l.width >= 0.0f))
    return false;
  const float half = l.width * 0.5f + c.radius;
  return DistSqrToSegment(l.a, l.b, c.center) <= half * half;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr bool Intersects(const Line &a, const Line &b) noexcept {
  // Segment-segment intersection of the centerlines. Widths only matter for
  // degeneracy here (a beam overlap test is Contains(circle-approx) or
  // CollectInShape per shape): a negative (or NaN) width never intersects.
  if (!(a.width >= 0.0f) || !(b.width >= 0.0f))
    return false;
  const auto cross = [](Vec2 u, Vec2 v) noexcept {
    return u.x * v.y - u.y * v.x;
  };
  const Vec2 r{b.b.x - b.a.x, b.b.y - b.a.y};
  const Vec2 s{a.b.x - a.a.x, a.b.y - a.a.y};
  const float denom = cross(r, s);
  if (denom == 0.0f)
    return false; // parallel (incl. collinear) — no single crossing
  const Vec2 d{a.a.x - b.a.x, a.a.y - b.a.y};
  const float t = cross(d, s) / denom;
  const float u = cross(d, r) / denom;
  return t >= 0.0f && t <= 1.0f && u >= 0.0f && u <= 1.0f;
}

// Ray vs circle: true + entry distance t along dir when the ray hits.
// Zero dir never hits.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr bool RayHitsCircle(const Ray &r, const Circle &c,
                             float &t_out) noexcept {
  if (!(c.radius > 0.0f))
    return false;
  const float ox = r.origin.x - c.center.x;
  const float oy = r.origin.y - c.center.y;
  const float a = r.dir.x * r.dir.x + r.dir.y * r.dir.y;
  if (!(a > 0.0f))
    return false;
  const float b = ox * r.dir.x + oy * r.dir.y;
  const float c0 = ox * ox + oy * oy - c.radius * c.radius;
  if (c0 <= 0.0f) {
    t_out = 0.0f; // origin inside: entry is now
    return true;
  }
  const float disc = b * b - a * c0;
  if (!(disc >= 0.0f))
    return false;
  const float t = (-b - ::fn::Sqrt(disc)) / a;
  if (!(t >= 0.0f))
    return false;
  t_out = t;
  return true;
}

namespace detail_shapes {
constexpr Vec2 Rotate(Vec2 v, float cos_a, float sin_a) noexcept {
  return {v.x * cos_a - v.y * sin_a, v.x * sin_a + v.y * cos_a};
}
} // namespace detail_shapes

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr bool Intersects(const Cone &c, const Circle &s) noexcept {
  if (!(c.range > 0.0f) ||
      !(c.half_angle_rad > 0.0f && c.half_angle_rad < ::fn::kPi) ||
      !(c.dir.x * c.dir.x + c.dir.y * c.dir.y > 0.0f) ||
      !(s.radius > 0.0f))
    return false; // degenerate cone or circle: never intersects
  if (Contains(c, s.center) || Contains(s, c.origin))
    return true;
  // Either cone edge is a ray from the apex: a hit means overlap.
  const float cos_h = ::fn::Cos(c.half_angle_rad);
  const float sin_h = ::fn::Sin(c.half_angle_rad);
  float t = 0.0f;
  if (RayHitsCircle(
          Ray{c.origin, detail_shapes::Rotate(c.dir, cos_h, sin_h)}, s, t) &&
      t <= c.range)
    return true;
  if (RayHitsCircle(
          Ray{c.origin, detail_shapes::Rotate(c.dir, cos_h, -sin_h)}, s,
          t) &&
      t <= c.range)
    return true;
  // The closing arc (radius range around the apex) can cut the circle even
  // when the center is outside the sector and both edges miss it — e.g. a
  // disk sitting on the cone axis past the tip but overlapping the interior.
  const float ox = s.center.x - c.origin.x;
  const float oy = s.center.y - c.origin.y;
  const float d = ::fn::Sqrt(ox * ox + oy * oy);
  if (!(d > 0.0f) || !(d <= c.range + s.radius))
    return false;
  const float range2 = c.range * c.range;
  const float a = (range2 - s.radius * s.radius + d * d) / (2.0f * d);
  const float h2 = range2 - a * a;
  if (!(h2 >= 0.0f))
    return false; // disks nested without touching: covered above or disjoint
  const float h = ::fn::Sqrt(h2);
  const float ux = ox / d;
  const float uy = oy / d;
  // Chord endpoints relative to the apex. They sit exactly on the arc, so
  // the span test runs against range2 itself: re-measuring the points would
  // let 1-ulp construction noise fail the range check on a true crossing.
  const float dx1 = a * ux - h * uy;
  const float dy1 = a * uy + h * ux;
  const float dx2 = a * ux + h * uy;
  const float dy2 = a * uy - h * ux;
  return detail_shapes::InSpan(c.dir, cos_h, dx1, dy1, range2) ||
         detail_shapes::InSpan(c.dir, cos_h, dx2, dy2, range2);
}

// Index selection over a caller-owned item array: positions come from a
// projection (SoA column, snapshot, query stream — anything), matches go
// into out as indices. Returns the TOTAL match count (may exceed out.size();
// the first out.size() indices are written, so count > out.size() means
// truncation). Empty out just counts.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename PosOf, typename Pred>
constexpr size_t CollectIf(std::span<const T> items, PosOf &&pos_of,
                           Pred &&pred, std::span<uint32_t> out) noexcept(
                               noexcept(pred(pos_of(items[0])))) {
  size_t n = 0;
  for (size_t i = 0; i < items.size(); ++i) {
    if (pred(pos_of(items[i]))) {
      if (n < out.size())
        out[n] = static_cast<uint32_t>(i);
      ++n;
    }
  }
  return n;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename PosOf>
constexpr size_t
CollectInShape(std::span<const T> items, PosOf &&pos_of, const Circle &c,
               std::span<uint32_t> out) noexcept(noexcept(pos_of(items[0]))) {
  return CollectIf(items, pos_of,
                   [&](Vec2 p) noexcept { return Contains(c, p); }, out);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename PosOf>
constexpr size_t
CollectInShape(std::span<const T> items, PosOf &&pos_of, const Cone &c,
               std::span<uint32_t> out) noexcept(noexcept(pos_of(items[0]))) {
  return CollectIf(items, pos_of,
                   [&](Vec2 p) noexcept { return Contains(c, p); }, out);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename PosOf>
constexpr size_t
CollectInShape(std::span<const T> items, PosOf &&pos_of, const Line &l,
               std::span<uint32_t> out) noexcept(noexcept(pos_of(items[0]))) {
  return CollectIf(items, pos_of,
                   [&](Vec2 p) noexcept { return Contains(l, p); }, out);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T, typename PosOf>
constexpr size_t
CollectInShape(std::span<const T> items, PosOf &&pos_of, const Rect &r,
               std::span<uint32_t> out) noexcept(noexcept(pos_of(items[0]))) {
  return CollectIf(items, pos_of,
                   [&](Vec2 p) noexcept { return Contains(r, p); }, out);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr Vec2 ClosestPointOnSegment(const Segment2 &s, Vec2 p) noexcept {
  return ClosestPointOnSegment(s.a, s.b, p);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr float DistSqrToSegment(const Segment2 &s, Vec2 p) noexcept {
  return DistSqrToSegment(s.a, s.b, p);
}

// What: Euclidean distance from a point to a segment (squared internally).
// Low-level: ClosestPointOnSegment + fn::Sqrt, no <cmath>.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr float DistanceToSegment(const Segment2 &s, Vec2 p) noexcept {
  const float d2 = DistSqrToSegment(s, p);
  return ::fn::Sqrt(d2 > 0.0f ? d2 : 0.0f);
}

// What: point inside or on the box boundary (inclusive).
// Low-level: four comparisons plus degenerate-box guard.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool Contains(const AABB2 &b, Vec2 p) noexcept {
  if (!(b.min.x <= b.max.x) || !(b.min.y <= b.max.y))
    return false;
  return p.x >= b.min.x && p.x <= b.max.x && p.y >= b.min.y &&
         p.y <= b.max.y;
}

namespace detail_shapes {
constexpr float Orient2D(Vec2 a, Vec2 b, Vec2 c) noexcept {
  return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

constexpr bool OnSegment(Vec2 a, Vec2 b, Vec2 p) noexcept {
  if (Orient2D(a, b, p) != 0.0f)
    return false;
  return p.x >= (a.x < b.x ? a.x : b.x) && p.x <= (a.x > b.x ? a.x : b.x) &&
         p.y >= (a.y < b.y ? a.y : b.y) && p.y <= (a.y > b.y ? a.y : b.y);
}

// Even-odd ray cast + explicit boundary check; NaN point or <3 points false.
constexpr bool PointInPolygonRaw(Vec2 p, std::span<const Vec2> pts) noexcept {
  const size_t n = pts.size();
  if (n < 3 || !(p.x == p.x) || !(p.y == p.y))
    return false;
  bool inside = false;
  for (size_t i = 0, j = n - 1; i < n; j = i++) {
    const Vec2 a = pts[i];
    const Vec2 b = pts[j];
    if (OnSegment(b, a, p))
      return true;
    const bool crosses = (a.y > p.y) != (b.y > p.y);
    if (crosses) {
      const float x =
          a.x + (p.y - a.y) * (b.x - a.x) / (b.y - a.y);
      if (p.x < x)
        inside = !inside;
    }
  }
  return inside;
}

constexpr bool SlotClip(float p, float q, float lo, float hi, float &t0,
                        float &t1) noexcept {
  if (q == 0.0f) {
    if (p < lo || p > hi)
      return false;
    return true;
  }
  const float r0 = (lo - p) / q;
  const float r1 = (hi - p) / q;
  const float a = r0 < r1 ? r0 : r1;
  const float b = r0 < r1 ? r1 : r0;
  if (a > t0)
    t0 = a;
  if (b < t1)
    t1 = b;
  return t0 <= t1;
}

constexpr bool SegmentAabb(Vec2 a, Vec2 b, const AABB2 &box) noexcept {
  if (!(box.min.x <= box.max.x) || !(box.min.y <= box.max.y))
    return false;
  if (!(a.x == a.x) || !(a.y == a.y) || !(b.x == b.x) || !(b.y == b.y))
    return false;
  const float dx = b.x - a.x;
  const float dy = b.y - a.y;
  float t0 = 0.0f, t1 = 1.0f;
  if (!SlotClip(a.x, dx, box.min.x, box.max.x, t0, t1))
    return false;
  if (!SlotClip(a.y, dy, box.min.y, box.max.y, t0, t1))
    return false;
  return t0 <= t1;
}

constexpr bool SegmentSegment(const Segment2 &a, const Segment2 &b) noexcept {
  const float d1 = Orient2D(a.a, a.b, b.a);
  const float d2 = Orient2D(a.a, a.b, b.b);
  const float d3 = Orient2D(b.a, b.b, a.a);
  const float d4 = Orient2D(b.a, b.b, a.b);
  if (((d1 > 0.0f && d2 < 0.0f) || (d1 < 0.0f && d2 > 0.0f)) &&
      ((d3 > 0.0f && d4 < 0.0f) || (d3 < 0.0f && d4 > 0.0f)))
    return true;
  if (d1 == 0.0f && OnSegment(a.a, a.b, b.a))
    return true;
  if (d2 == 0.0f && OnSegment(a.a, a.b, b.b))
    return true;
  if (d3 == 0.0f && OnSegment(b.a, b.b, a.a))
    return true;
  if (d4 == 0.0f && OnSegment(b.a, b.b, a.b))
    return true;
  return false;
}
} // namespace detail_shapes

// What: point inside or on the polygon boundary; degenerate polygon is empty.
// Low-level: even-odd ray cast with edge boundary test, O(n) edges.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool Contains(const Polygon &poly, Vec2 p) noexcept {
  return detail_shapes::PointInPolygonRaw(p, poly.pts);
}

// What: alias of Contains(polygon, point) for the §7.1 spelling.
// Low-level: delegates to Contains(Polygon, Vec2).
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool PointInPolygon(Vec2 p, const Polygon &poly) noexcept {
  return Contains(poly, p);
}

// What: circle and segment touch or overlap (radius > 0).
// Low-level: squared distance from center to segment <= radius^2.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool Intersects(const Circle &c, const Segment2 &s) noexcept {
  if (!(c.radius > 0.0f))
    return false;
  return DistSqrToSegment(s, c.center) <= c.radius * c.radius;
}

// What: symmetric overload of Intersects(Circle, Segment2).
// Low-level: delegates to Intersects(Circle, Segment2).
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool Intersects(const Segment2 &s, const Circle &c) noexcept {
  return Intersects(c, s);
}

// What: two boxes overlap (inclusive edges); invalid boxes are empty.
// Low-level: four separation comparisons.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool Intersects(const AABB2 &a, const AABB2 &b) noexcept {
  if (!(a.min.x <= a.max.x) || !(a.min.y <= a.max.y) ||
      !(b.min.x <= b.max.x) || !(b.min.y <= b.max.y))
    return false;
  return a.min.x <= b.max.x && a.max.x >= b.min.x && a.min.y <= b.max.y &&
         a.max.y >= b.min.y;
}

// What: circle overlaps an axis-aligned box.
// Low-level: clamp center to box, squared distance <= radius^2.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool Intersects(const AABB2 &b, const Circle &c) noexcept {
  if (!(c.radius > 0.0f) || !(b.min.x <= b.max.x) || !(b.min.y <= b.max.y))
    return false;
  const float x = c.center.x < b.min.x ? b.min.x
                  : (c.center.x > b.max.x ? b.max.x : c.center.x);
  const float y = c.center.y < b.min.y ? b.min.y
                  : (c.center.y > b.max.y ? b.max.y : c.center.y);
  const float dx = c.center.x - x;
  const float dy = c.center.y - y;
  return dx * dx + dy * dy <= c.radius * c.radius;
}

// What: symmetric overload of Intersects(AABB2, Circle).
// Low-level: delegates to Intersects(AABB2, Circle).
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool Intersects(const Circle &c, const AABB2 &b) noexcept {
  return Intersects(b, c);
}

// What: segment clips an axis-aligned box (slab test, inclusive).
// Low-level: Liang-Barsky t0/t1 interval over two axes.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool Intersects(const Segment2 &s, const AABB2 &b) noexcept {
  return detail_shapes::SegmentAabb(s.a, s.b, b);
}

// What: symmetric overload of Intersects(Segment2, AABB2).
// Low-level: delegates to Intersects(Segment2, AABB2).
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool Intersects(const AABB2 &b, const Segment2 &s) noexcept {
  return detail_shapes::SegmentAabb(s.a, s.b, b);
}

// What: two segments cross or touch (incl. collinear overlap).
// Low-level: four orientations + boundary OnSegment checks.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool Intersects(const Segment2 &a, const Segment2 &b) noexcept {
  return detail_shapes::SegmentSegment(a, b);
}

// What: circle touches or overlaps a polygon (inside or edge crossing).
// Low-level: center-in-polygon + each edge circle-segment test.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool Intersects(const Circle &c, const Polygon &poly) noexcept {
  if (!(c.radius > 0.0f) || poly.pts.size() < 3)
    return false;
  if (Contains(poly, c.center))
    return true;
  const size_t n = poly.pts.size();
  for (size_t i = 0, j = n - 1; i < n; j = i++) {
    if (Intersects(c, Segment2{poly.pts[j], poly.pts[i]}))
      return true;
  }
  return false;
}

// What: symmetric overload of Intersects(Circle, Polygon).
// Low-level: delegates to Intersects(Circle, Polygon).
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool Intersects(const Polygon &poly, const Circle &c) noexcept {
  return Intersects(c, poly);
}

// What: segment crosses or touches a polygon (endpoints or edges).
// Low-level: endpoint-in-polygon + edge segment-segment tests.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool Intersects(const Segment2 &s, const Polygon &poly) noexcept {
  if (poly.pts.size() < 3)
    return false;
  if (Contains(poly, s.a) || Contains(poly, s.b))
    return true;
  const size_t n = poly.pts.size();
  for (size_t i = 0, j = n - 1; i < n; j = i++) {
    if (Intersects(s, Segment2{poly.pts[j], poly.pts[i]}))
      return true;
  }
  return false;
}

// What: symmetric overload of Intersects(Segment2, Polygon).
// Low-level: delegates to Intersects(Segment2, Polygon).
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool Intersects(const Polygon &poly, const Segment2 &s) noexcept {
  return Intersects(s, poly);
}

// What: box overlaps a polygon (edge crossing or one contains a vertex).
// Low-level: edge segment-box tests + vertex containment both ways.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool Intersects(const AABB2 &b, const Polygon &poly) noexcept {
  if (poly.pts.size() < 3 || !(b.min.x <= b.max.x) || !(b.min.y <= b.max.y))
    return false;
  const size_t n = poly.pts.size();
  for (size_t i = 0; i < n; ++i)
    if (Contains(b, poly.pts[i]))
      return true;
  const Vec2 corners[4] = {{b.min.x, b.min.y},
                           {b.max.x, b.min.y},
                           {b.max.x, b.max.y},
                           {b.min.x, b.max.y}};
  for (const Vec2 &c : corners)
    if (Contains(poly, c))
      return true;
  for (size_t i = 0, j = n - 1; i < n; j = i++)
    if (Intersects(Segment2{poly.pts[j], poly.pts[i]}, b))
      return true;
  return false;
}

// What: symmetric overload of Intersects(AABB2, Polygon).
// Low-level: delegates to Intersects(AABB2, Polygon).
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool Intersects(const Polygon &poly, const AABB2 &b) noexcept {
  return Intersects(b, poly);
}

// What: two polygons overlap (edge crossing or vertex containment).
// Low-level: all vertex pairs of Contains + O(n*m) edge intersections.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
constexpr bool Intersects(const Polygon &a, const Polygon &b) noexcept {
  const size_t na = a.pts.size();
  const size_t nb = b.pts.size();
  if (na < 3 || nb < 3)
    return false;
  for (size_t i = 0; i < na; ++i)
    if (Contains(b, a.pts[i]))
      return true;
  for (size_t i = 0; i < nb; ++i)
    if (Contains(a, b.pts[i]))
      return true;
  for (size_t i = 0, i0 = na - 1; i < na; i0 = i++)
    for (size_t j = 0, j0 = nb - 1; j < nb; j0 = j++)
      if (Intersects(Segment2{a.pts[i0], a.pts[i]},
                     Segment2{b.pts[j0], b.pts[j]}))
        return true;
  return false;
}

// What: ray entry point into a circle (Option; miss or zero dir is None).
// Low-level: RayHitsCircle + origin + dir * t.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
inline ::fn::Option<Vec2> RayCircle(const Ray &r, const Circle &c) noexcept {
  float t = 0.0f;
  if (!RayHitsCircle(r, c, t))
    return ::fn::Option<Vec2>{};
  return ::fn::Option<Vec2>{
      Vec2{r.origin.x + r.dir.x * t, r.origin.y + r.dir.y * t}};
}

// What: writes a segment approximation of a circle into the caller's buffer.
// Low-level: fn::Cos/Sin per vertex; returns a view of the written prefix.
// Cost: no allocation, no locks; writes at most out.size() points.
// Thread: any; pure math over caller storage.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; writes at most out.size() points.
// Source: —
// Since: —
inline Polygon CircleAsPolygon(const Circle &c, int segments,
                               std::span<Vec2> out) noexcept {
  if (!(c.radius > 0.0f) || segments < 3 || out.size() < 3)
    return Polygon{};
  size_t n = static_cast<size_t>(segments);
  if (n > out.size())
    n = out.size();
  for (size_t i = 0; i < n; ++i) {
    const float a = ::fn::kPi * 2.0f * static_cast<float>(i) /
                    static_cast<float>(n);
    out[i] = {c.center.x + c.radius * ::fn::Cos(a),
              c.center.y + c.radius * ::fn::Sin(a)};
  }
  return Polygon{out.first(n)};
}

// What: aim point where a projectile intercepts a linearly moving target.
// Low-level: |d + v t| = speed t quadratic; smallest non-negative root.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; pure math, no world access.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
inline ::fn::Option<Vec2> ProjectileIntercept(Vec2 shooter, float proj_speed,
                                              Vec2 target_pos,
                                              Vec2 target_vel) noexcept {
  if (!(proj_speed > 0.0f) || !(proj_speed == proj_speed) ||
      !(shooter.x == shooter.x) || !(shooter.y == shooter.y) ||
      !(target_pos.x == target_pos.x) || !(target_pos.y == target_pos.y) ||
      !(target_vel.x == target_vel.x) || !(target_vel.y == target_vel.y))
    return ::fn::Option<Vec2>{};
  const float dx = target_pos.x - shooter.x;
  const float dy = target_pos.y - shooter.y;
  const float c = dx * dx + dy * dy;
  if (c == 0.0f)
    return ::fn::Option<Vec2>{target_pos}; // already on target
  const float vx = target_vel.x;
  const float vy = target_vel.y;
  const float a = vx * vx + vy * vy - proj_speed * proj_speed;
  const float b = 2.0f * (dx * vx + dy * vy);
  float t = -1.0f;
  if (a == 0.0f) {
    if (b == 0.0f)
      return ::fn::Option<Vec2>{};
    const float root = -c / b;
    if (root >= 0.0f)
      t = root;
  } else {
    const float disc = b * b - 4.0f * a * c;
    if (disc >= 0.0f) {
      const float sq = ::fn::Sqrt(disc);
      const float r1 = (-b - sq) / (2.0f * a);
      const float r2 = (-b + sq) / (2.0f * a);
      const float lo = r1 < r2 ? r1 : r2;
      const float hi = r1 < r2 ? r2 : r1;
      if (lo >= 0.0f)
        t = lo;
      else if (hi >= 0.0f)
        t = hi;
    }
  }
  if (!(t >= 0.0f) || !(t == t))
    return ::fn::Option<Vec2>{};
  return ::fn::Option<Vec2>{Vec2{target_pos.x + target_vel.x * t,
                                 target_pos.y + target_vel.y * t}};
}

// What: point is inside one of the skillshot shape alternatives.
// Low-level: fn::Match over Circle/Line/Cone -> Contains.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; pure math.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
inline bool Hits(const SkillshotShape &shape, Vec2 p) noexcept {
  return ::fn::Match(shape, ::fn::Overload{
                                [p](const Circle &c) noexcept {
                                  return Contains(c, p);
                                },
                                [p](const Line &l) noexcept {
                                  return Contains(l, p);
                                },
                                [p](const Cone &c) noexcept {
                                  return Contains(c, p);
                                }});
}

// What: skillshot shape overlaps a circle (cast hitbox test).
// Low-level: fn::Match over Circle/Line/Cone -> Intersects.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; pure math.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
inline bool Intersects(const SkillshotShape &shape, const Circle &c) noexcept {
  return ::fn::Match(shape, ::fn::Overload{
                                [c](const Circle &a) noexcept {
                                  return Intersects(a, c);
                                },
                                [c](const Line &l) noexcept {
                                  return Intersects(c, l);
                                },
                                [c](const Cone &k) noexcept {
                                  return Intersects(k, c);
                                }});
}

// ---- §7.2 curves, path trajectory, facing ----

inline constexpr float kDegToRad = 0.017453292519943295f;
inline constexpr float kRadToDeg = 57.29577951308232f;

// What: shortest-path angle interpolation in degrees (wrap at ±180).
// Low-level: fn::WrapPi on the delta, scaled by t.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; pure math.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
inline float AngleLerpDeg(float from_deg, float to_deg, float t) noexcept {
  const float delta =
      ::fn::WrapPi((to_deg - from_deg) * kDegToRad) * kRadToDeg;
  return from_deg + delta * t;
}

// What: uniform Catmull-Rom point between p1 and p2 at t in [0, 1].
// Low-level: four cubic Hermite basis evaluations, no <cmath>.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; pure math.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
inline Vec2 CatmullRom(Vec2 p0, Vec2 p1, Vec2 p2, Vec2 p3,
                       float t) noexcept {
  const float t2 = t * t;
  const float t3 = t2 * t;
  const auto axis = [t, t2, t3](float a, float b, float c, float d) noexcept {
    return 0.5f * ((2.0f * b) + (-a + c) * t +
                   (2.0f * a - 5.0f * b + 4.0f * c - d) * t2 +
                   (-a + 3.0f * b - 3.0f * c + d) * t3);
  };
  return {axis(p0.x, p1.x, p2.x, p3.x), axis(p0.y, p1.y, p2.y, p3.y)};
}

// What: Catmull-Rom sample along a polyline at u in [0, 1] (clamped).
// Low-level: uniform segment index, duplicated endpoints; <2 points -> lerp.
// Cost: no allocation, no locks; O(1).
// Thread: any; pure math.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; O(1).
// Source: —
// Since: —
inline Vec2 CatmullRomPath(std::span<const Vec2> pts, float u) noexcept {
  const size_t n = pts.size();
  if (n == 0)
    return {};
  if (!(u == u) || u <= 0.0f)
    return pts[0];
  if (u >= 1.0f)
    return pts[n - 1];
  if (n == 1)
    return pts[0];
  if (n == 2)
    return Vec2{pts[0].x + (pts[1].x - pts[0].x) * u,
                pts[0].y + (pts[1].y - pts[0].y) * u};
  const float seg = u * static_cast<float>(n - 1);
  size_t i = static_cast<size_t>(seg);
  if (i >= n - 1)
    i = n - 2;
  const float t = seg - static_cast<float>(i);
  const Vec2 &p1 = pts[i];
  const Vec2 &p2 = pts[i + 1];
  const Vec2 &p0 = i > 0 ? pts[i - 1] : p1;
  const Vec2 &p3 = i + 2 < n ? pts[i + 2] : p2;
  return CatmullRom(p0, p1, p2, p3, t);
}

// What: piecewise-linear path traversed at constant speed (§7.2).
// Low-level: non-owning waypoint view; PositionAt walks segment distances.
// Cost: no allocation, no locks; O(waypoints) per query.
// Thread: any; immutable view over caller storage.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
struct Trajectory {
  std::span<const Vec2> pts{};
  float speed = 0.0f; // units per second, <= 0 is invalid

  // What: total polyline length (0 for empty/invalid).
  // Low-level: sum of segment lengths via fn::Sqrt.
  // Cost: O(waypoints); no allocation.
  // Thread: any; pure math.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(waypoints); no allocation.
  // Source: —
  // Since: —
  constexpr float Length() const noexcept {
    if (pts.size() < 2 || !(speed > 0.0f))
      return 0.0f;
    float total = 0.0f;
    for (size_t i = 1; i < pts.size(); ++i) {
      const float dx = pts[i].x - pts[i - 1].x;
      const float dy = pts[i].y - pts[i - 1].y;
      total += ::fn::Sqrt(dx * dx + dy * dy);
    }
    return total;
  }

  // What: position at time t (clamped to path ends; {} when empty/invalid).
  // Low-level: distance = speed * t, walk segments, lerp within the segment.
  // Cost: O(waypoints); no allocation.
  // Thread: any; pure math.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — O(waypoints); no allocation.
  // Source: —
  // Since: —
  constexpr Vec2 PositionAt(Seconds t) const noexcept {
    if (pts.empty())
      return {};
    if (!(speed > 0.0f) || !(t.value() == t.value()) || t.value() <= 0.0f)
      return pts[0];
    float remaining = speed * t.value();
    for (size_t i = 1; i < pts.size(); ++i) {
      const Vec2 a = pts[i - 1];
      const Vec2 b = pts[i];
      const float dx = b.x - a.x;
      const float dy = b.y - a.y;
      const float len = ::fn::Sqrt(dx * dx + dy * dy);
      if (remaining <= len) {
        if (!(len > 0.0f))
          return b;
        const float f = remaining / len;
        return Vec2{a.x + dx * f, a.y + dy * f};
      }
      remaining -= len;
    }
    return pts[pts.size() - 1];
  }
};

// What: seconds to turn from one yaw to another at a given turn rate.
// Low-level: shortest wrapped delta (deg) / turn rate; None on bad input.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; pure math.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — no allocation, no locks; register/stack only.
// Source: —
// Since: —
inline ::fn::Option<Seconds> TimeToFace(float from_deg, float to_deg,
                                        float turn_rate_deg_per_sec) noexcept {
  if (!(turn_rate_deg_per_sec > 0.0f) || !(turn_rate_deg_per_sec == turn_rate_deg_per_sec) ||
      !(from_deg == from_deg) || !(to_deg == to_deg))
    return ::fn::Option<Seconds>{};
  const float delta =
      ::fn::WrapPi((to_deg - from_deg) * kDegToRad) * kRadToDeg;
  const float a = delta < 0.0f ? -delta : delta;
  return ::fn::Option<Seconds>{Seconds{a / turn_rate_deg_per_sec}};
}

// ---- §7.3 matrices and rotations ----

// What: row-major 4x4 matrix, column-vector convention (translation in m[r][3]).
// Low-level: 16 floats; operations by value, no allocation.
// Cost: no allocation, no locks; register/stack only.
// Thread: any; value type.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
struct Mat4 {
  float m[4][4]{};

  constexpr bool operator==(const Mat4 &) const noexcept = default;

  // What: identity matrix.
  // Low-level: diagonal ones.
  // Cost: no allocation, no locks; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — no allocation, no locks; register/stack only.
  // Source: —
  // Since: —
  static constexpr Mat4 Identity() noexcept {
    Mat4 r{};
    r.m[0][0] = r.m[1][1] = r.m[2][2] = r.m[3][3] = 1.0f;
    return r;
  }

  // What: matrix product a * b (apply b, then a).
  // Low-level: 4x4 triply-nested dot products, no allocation.
  // Cost: 64 multiply-adds; register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: Cheap — register/stack only.
  // Source: —
  // Since: —
  friend constexpr Mat4 operator*(const Mat4 &a, const Mat4 &b) noexcept {
    Mat4 r{};
    for (int i = 0; i < 4; ++i)
      for (int j = 0; j < 4; ++j)
        r.m[i][j] = a.m[i][0] * b.m[0][j] + a.m[i][1] * b.m[1][j] +
                    a.m[i][2] * b.m[2][j] + a.m[i][3] * b.m[3][j];
    return r;
  }

  // What: transform a point (w = 1) and project back by w if non-zero else w=1.
  // Low-level: four dot products + divide by w when |w| > 1e-6.
  // Cost: register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: register/stack only.
  // Source: —
  // Since: —
  constexpr Vec3 TransformPoint(Vec3 p) const noexcept {
    const float x = m[0][0] * p.x + m[0][1] * p.y + m[0][2] * p.z + m[0][3];
    const float y = m[1][0] * p.x + m[1][1] * p.y + m[1][2] * p.z + m[1][3];
    const float z = m[2][0] * p.x + m[2][1] * p.y + m[2][2] * p.z + m[2][3];
    const float w = m[3][0] * p.x + m[3][1] * p.y + m[3][2] * p.z + m[3][3];
    if (w != 0.0f && w != 1.0f) {
      const float inv = 1.0f / w;
      return {x * inv, y * inv, z * inv};
    }
    return {x, y, z};
  }

  // What: transform a direction (w = 0, translation ignored).
  // Low-level: three dot products.
  // Cost: register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: register/stack only.
  // Source: —
  // Since: —
  constexpr Vec3 TransformDirection(Vec3 d) const noexcept {
    return {m[0][0] * d.x + m[0][1] * d.y + m[0][2] * d.z,
            m[1][0] * d.x + m[1][1] * d.y + m[1][2] * d.z,
            m[2][0] * d.x + m[2][1] * d.y + m[2][2] * d.z};
  }

  // What: transpose.
  // Low-level: swap off-diagonal entries.
  // Cost: register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: register/stack only.
  // Source: —
  // Since: —
  constexpr Mat4 Transposed() const noexcept {
    Mat4 r{};
    for (int i = 0; i < 4; ++i)
      for (int j = 0; j < 4; ++j)
        r.m[i][j] = m[j][i];
    return r;
  }

  // What: inverse of an affine matrix (last row 0 0 0 1); None if singular.
  // Low-level: 3x3 cofactor inverse + -inv3 * translation, determinant guard.
  // Cost: register/stack only.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: register/stack only.
  // Source: —
  // Since: —
  inline ::fn::Option<Mat4> InverseAffine() const noexcept {
    if (m[3][0] != 0.0f || m[3][1] != 0.0f || m[3][2] != 0.0f ||
        m[3][3] != 1.0f)
      return ::fn::Option<Mat4>{};
    const float a = m[0][0], b = m[0][1], c = m[0][2];
    const float d = m[1][0], e = m[1][1], f = m[1][2];
    const float g = m[2][0], h = m[2][1], i = m[2][2];
    const float c00 = e * i - f * h;
    const float c01 = -(d * i - f * g);
    const float c02 = d * h - e * g;
    const float det = a * c00 + b * c01 + c * c02;
    if (!(det == det) || det == 0.0f)
      return ::fn::Option<Mat4>{};
    const float inv = 1.0f / det;
    Mat4 r{};
    r.m[0][0] = c00 * inv;
    r.m[0][1] = (c * h - b * i) * inv;
    r.m[0][2] = (b * f - c * e) * inv;
    r.m[1][0] = c01 * inv;
    r.m[1][1] = (a * i - c * g) * inv;
    r.m[1][2] = (c * d - a * f) * inv;
    r.m[2][0] = c02 * inv;
    r.m[2][1] = (b * g - a * h) * inv;
    r.m[2][2] = (a * e - b * d) * inv;
    const float tx = m[0][3], ty = m[1][3], tz = m[2][3];
    r.m[0][3] = -(r.m[0][0] * tx + r.m[0][1] * ty + r.m[0][2] * tz);
    r.m[1][3] = -(r.m[1][0] * tx + r.m[1][1] * ty + r.m[1][2] * tz);
    r.m[2][3] = -(r.m[2][0] * tx + r.m[2][1] * ty + r.m[2][2] * tz);
    r.m[3][3] = 1.0f;
    return ::fn::Option<Mat4>{r};
  }
};

// What: quaternion from QAngle (Source order: roll, pitch, yaw), CRT-free.
// Low-level: fn::Sin/Cos of half angles; same formula as QuaternionFromAngles.
// Cost: register/stack only.
// Thread: any; pure math.
// Unit: —
// Thread level: Any
// Phase: —
// Price: register/stack only.
// Source: —
// Since: —
inline Quaternion QuaternionFromQAngle(QAngle angles) noexcept {
  const float p = angles.pitch * 0.5f * kDegToRad;
  const float y = angles.yaw * 0.5f * kDegToRad;
  const float r = angles.roll * 0.5f * kDegToRad;
  const float sp = ::fn::Sin(p), cp = ::fn::Cos(p);
  const float sy = ::fn::Sin(y), cy = ::fn::Cos(y);
  const float sr = ::fn::Sin(r), cr = ::fn::Cos(r);
  return {sr * cp * cy - cr * sp * sy, cr * sp * cy + sr * cp * sy,
          cr * cp * sy - sr * sp * cy, cr * cp * cy + sr * sp * sy};
}

// What: QAngle from a quaternion, CRT-free; gimbal-safe at ±90° pitch.
// Low-level: basis entries + fn::Atan2/Hypot; degenerate pole fallback.
// Cost: register/stack only.
// Thread: any; pure math.
// Unit: —
// Thread level: Any
// Phase: —
// Price: register/stack only.
// Source: —
// Since: —
inline QAngle QAngleFromQuaternion(const Quaternion &q) noexcept {
  const float xx = q.x * q.x, yy = q.y * q.y, zz = q.z * q.z;
  const float xy = q.x * q.y, xz = q.x * q.z, yz = q.y * q.z;
  const float wx = q.w * q.x, wy = q.w * q.y, wz = q.w * q.z;
  const float m00 = 1.0f - 2.0f * (yy + zz);
  const float m02 = 2.0f * (xz + wy);
  const float m10 = 2.0f * (xy + wz);
  const float m11 = 1.0f - 2.0f * (xx + zz);
  const float m20 = 2.0f * (xz - wy);
  const float m21 = 2.0f * (yz + wx);
  const float m22 = 1.0f - 2.0f * (xx + yy);
  const float horizontal = ::fn::Hypot(m00, m10);
  if (horizontal <= 1e-6f)
    return {m20 > 0.0f ? -90.0f : 90.0f, 0.0f,
            ::fn::Atan2(-m02, m22) * kRadToDeg};
  return {-::fn::Atan2(m20, horizontal) * kRadToDeg,
          ::fn::Atan2(m10, m00) * kRadToDeg,
          ::fn::Atan2(m21, m11) * kRadToDeg};
}

// What: forward direction (+X) of an orientation quaternion.
// Low-level: quaternion vector rotation, no <cmath>.
// Cost: register/stack only.
// Thread: any; pure math.
// Unit: —
// Thread level: Any
// Phase: —
// Price: register/stack only.
// Source: —
// Since: —
inline Vec3 DirectionFromQuaternion(const Quaternion &q) noexcept {
  const Vec3 axis{q.x, q.y, q.z};
  const Vec3 v{1.0f, 0.0f, 0.0f};
  const Vec3 cross = axis.Cross(v);
  return v + cross * (2.0f * q.w) + axis.Cross(cross) * 2.0f;
}

// What: forward direction (+X) for a QAngle.
// Low-level: DirectionFromQuaternion(QuaternionFromQAngle(a)).
// Cost: register/stack only.
// Thread: any; pure math.
// Unit: —
// Thread level: Any
// Phase: —
// Price: register/stack only.
// Source: —
// Since: —
inline Vec3 DirectionFromQAngle(QAngle angles) noexcept {
  return DirectionFromQuaternion(QuaternionFromQAngle(angles));
}

// What: QAngle pointing along dir (zero vector -> identity angles).
// Low-level: yaw = atan2(y, x), pitch = -atan2(z, hypot(x, y)), roll = 0.
// Cost: register/stack only.
// Thread: any; pure math.
// Unit: —
// Thread level: Any
// Phase: —
// Price: register/stack only.
// Source: —
// Since: —
inline QAngle QAngleFromDirection(Vec3 dir) noexcept {
  const float horizontal = ::fn::Hypot(dir.x, dir.y);
  if (horizontal <= 1e-6f) {
    if (!(dir.z == dir.z))
      return {};
    return {dir.z < 0.0f ? 90.0f : -90.0f, 0.0f, 0.0f};
  }
  return {-::fn::Atan2(dir.z, horizontal) * kRadToDeg,
          ::fn::Atan2(dir.y, dir.x) * kRadToDeg, 0.0f};
}

} // namespace dota::math

// Compile-time proof the kit is host/CRT-free (constant evaluation cannot
// touch CrtApi, <cmath>, or the live world).
static_assert(::dota::math::Contains(::dota::math::Circle{{0.0f, 0.0f}, 1.0f},
                                     ::dota::Vec2{0.5f, 0.0f}),
              "circle contains inner point");
static_assert(!::dota::math::Contains(
                  ::dota::math::Circle{{0.0f, 0.0f}, 1.0f},
                  ::dota::Vec2{2.0f, 0.0f}),
              "circle rejects outer point");
static_assert(::dota::math::Contains(
                  ::dota::math::Cone{{0.0f, 0.0f},
                                     {1.0f, 0.0f},
                                     ::fn::kHalfPi * 0.5f,
                                     10.0f},
                  ::dota::Vec2{5.0f, 0.0f}),
              "cone contains axial point");
static_assert(!::dota::math::Contains(
                  ::dota::math::Cone{{0.0f, 0.0f},
                                     {1.0f, 0.0f},
                                     ::fn::kHalfPi * 0.5f,
                                     10.0f},
                  ::dota::Vec2{0.0f, 5.0f}),
              "cone rejects side point");
static_assert(::dota::math::Intersects(::dota::math::Circle{{0.0f, 0.0f}, 1.0f},
                                       ::dota::math::Circle{{1.5f, 0.0f}, 1.0f}),
              "overlapping circles intersect");
static_assert(::dota::math::Contains(
                  ::dota::math::Cone{{0.0f, 0.0f},
                                     {1.0f, 0.0f},
                                     ::fn::kHalfPi * 0.5f,
                                     10.0f},
                  ::dota::Vec2{0.0f, 0.0f}),
              "apex belongs to a non-degenerate cone");
static_assert(!::dota::math::Intersects(
                  ::dota::math::Cone{{0.0f, 0.0f},
                                     {1.0f, 0.0f},
                                     ::fn::kHalfPi * 0.5f,
                                     0.0f},
                  ::dota::math::Circle{{0.0f, 0.0f}, 1.0f}),
              "degenerate cone never intersects, even at covered origin");
static_assert(::dota::math::Intersects(
                  ::dota::math::Cone{{0.0f, 0.0f}, {1.0f, 0.0f}, 0.5f, 10.0f},
                  ::dota::math::Circle{{12.0f, 0.0f}, 3.0f}),
              "disk past the tip overlapping the sector hits the arc");
static_assert(!::dota::math::Intersects(
                  ::dota::math::Cone{{0.0f, 0.0f}, {1.0f, 0.0f}, 0.5f, 10.0f},
                  ::dota::math::Circle{{14.0f, 0.0f}, 3.0f}),
              "disk past the tip clear of the sector misses");
