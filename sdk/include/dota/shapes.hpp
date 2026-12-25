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
