# API: `sdk/include/dota/shapes.hpp`

## `dota::math::ClosestPointOnSegment`

```cpp
constexpr Vec2 ClosestPointOnSegment(Vec2 a, Vec2 b, Vec2 p) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::DistSqrToSegment`

```cpp
constexpr float DistSqrToSegment(Vec2 a, Vec2 b, Vec2 p) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::Contains`

```cpp
constexpr bool Contains(const Circle &c, Vec2 p) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::Contains`

```cpp
constexpr bool Contains(const Rect &r, Vec2 p) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::Contains`

```cpp
constexpr bool Contains(const Cone &c, Vec2 p) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::Contains`

```cpp
constexpr bool Contains(const Line &l, Vec2 p) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Circle &a, const Circle &b) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Circle &c, const Line &l) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Line &a, const Line &b) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::RayHitsCircle`

```cpp
constexpr bool RayHitsCircle(const Ray &r, const Circle &c, float &t_out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Cone &c, const Circle &s) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::CollectIf`

```cpp
template <typename T, typename PosOf, typename Pred> constexpr size_t CollectIf(std::span<const T> items, PosOf &&pos_of, Pred &&pred, std::span<uint32_t> out) noexcept( noexcept(pred(pos_of(items[0])))) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::CollectInShape`

```cpp
template <typename T, typename PosOf> constexpr size_t CollectInShape(std::span<const T> items, PosOf &&pos_of, const Circle &c, std::span<uint32_t> out) noexcept(noexcept(pos_of(items[0]))) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::CollectInShape`

```cpp
template <typename T, typename PosOf> constexpr size_t CollectInShape(std::span<const T> items, PosOf &&pos_of, const Cone &c, std::span<uint32_t> out) noexcept(noexcept(pos_of(items[0]))) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::CollectInShape`

```cpp
template <typename T, typename PosOf> constexpr size_t CollectInShape(std::span<const T> items, PosOf &&pos_of, const Line &l, std::span<uint32_t> out) noexcept(noexcept(pos_of(items[0]))) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::CollectInShape`

```cpp
template <typename T, typename PosOf> constexpr size_t CollectInShape(std::span<const T> items, PosOf &&pos_of, const Rect &r, std::span<uint32_t> out) noexcept(noexcept(pos_of(items[0]))) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::ClosestPointOnSegment`

```cpp
constexpr Vec2 ClosestPointOnSegment(const Segment2 &s, Vec2 p) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::DistSqrToSegment`

```cpp
constexpr float DistSqrToSegment(const Segment2 &s, Vec2 p) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::math::DistanceToSegment`

```cpp
constexpr float DistanceToSegment(const Segment2 &s, Vec2 p) noexcept {
```

- **What:** Euclidean distance from a point to a segment (squared internally).
- **Low-level:** ClosestPointOnSegment + fn::Sqrt, no <cmath>.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Contains`

```cpp
constexpr bool Contains(const AABB2 &b, Vec2 p) noexcept {
```

- **What:** point inside or on the box boundary (inclusive).
- **Low-level:** four comparisons plus degenerate-box guard.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Contains`

```cpp
constexpr bool Contains(const Polygon &poly, Vec2 p) noexcept {
```

- **What:** point inside or on the polygon boundary; degenerate polygon is empty.
- **Low-level:** even-odd ray cast with edge boundary test, O(n) edges.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::PointInPolygon`

```cpp
constexpr bool PointInPolygon(Vec2 p, const Polygon &poly) noexcept {
```

- **What:** alias of Contains(polygon, point) for the §7.1 spelling.
- **Low-level:** delegates to Contains(Polygon, Vec2).
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Circle &c, const Segment2 &s) noexcept {
```

- **What:** circle and segment touch or overlap (radius > 0).
- **Low-level:** squared distance from center to segment <= radius^2.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Segment2 &s, const Circle &c) noexcept {
```

- **What:** symmetric overload of Intersects(Circle, Segment2).
- **Low-level:** delegates to Intersects(Circle, Segment2).
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const AABB2 &a, const AABB2 &b) noexcept {
```

- **What:** two boxes overlap (inclusive edges); invalid boxes are empty.
- **Low-level:** four separation comparisons.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const AABB2 &b, const Circle &c) noexcept {
```

- **What:** circle overlaps an axis-aligned box.
- **Low-level:** clamp center to box, squared distance <= radius^2.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Circle &c, const AABB2 &b) noexcept {
```

- **What:** symmetric overload of Intersects(AABB2, Circle).
- **Low-level:** delegates to Intersects(AABB2, Circle).
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Segment2 &s, const AABB2 &b) noexcept {
```

- **What:** segment clips an axis-aligned box (slab test, inclusive).
- **Low-level:** Liang-Barsky t0/t1 interval over two axes.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const AABB2 &b, const Segment2 &s) noexcept {
```

- **What:** symmetric overload of Intersects(Segment2, AABB2).
- **Low-level:** delegates to Intersects(Segment2, AABB2).
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Segment2 &a, const Segment2 &b) noexcept {
```

- **What:** two segments cross or touch (incl. collinear overlap).
- **Low-level:** four orientations + boundary OnSegment checks.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Circle &c, const Polygon &poly) noexcept {
```

- **What:** circle touches or overlaps a polygon (inside or edge crossing).
- **Low-level:** center-in-polygon + each edge circle-segment test.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Polygon &poly, const Circle &c) noexcept {
```

- **What:** symmetric overload of Intersects(Circle, Polygon).
- **Low-level:** delegates to Intersects(Circle, Polygon).
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Segment2 &s, const Polygon &poly) noexcept {
```

- **What:** segment crosses or touches a polygon (endpoints or edges).
- **Low-level:** endpoint-in-polygon + edge segment-segment tests.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Polygon &poly, const Segment2 &s) noexcept {
```

- **What:** symmetric overload of Intersects(Segment2, Polygon).
- **Low-level:** delegates to Intersects(Segment2, Polygon).
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const AABB2 &b, const Polygon &poly) noexcept {
```

- **What:** box overlaps a polygon (edge crossing or one contains a vertex).
- **Low-level:** edge segment-box tests + vertex containment both ways.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Polygon &poly, const AABB2 &b) noexcept {
```

- **What:** symmetric overload of Intersects(AABB2, Polygon).
- **Low-level:** delegates to Intersects(AABB2, Polygon).
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
constexpr bool Intersects(const Polygon &a, const Polygon &b) noexcept {
```

- **What:** two polygons overlap (edge crossing or vertex containment).
- **Low-level:** all vertex pairs of Contains + O(n*m) edge intersections.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::RayCircle`

```cpp
inline ::fn::Option<Vec2> RayCircle(const Ray &r, const Circle &c) noexcept {
```

- **What:** ray entry point into a circle (Option; miss or zero dir is None).
- **Low-level:** RayHitsCircle + origin + dir * t.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::CircleAsPolygon`

```cpp
inline Polygon CircleAsPolygon(const Circle &c, int segments, std::span<Vec2> out) noexcept {
```

- **What:** writes a segment approximation of a circle into the caller's buffer.
- **Low-level:** fn::Cos/Sin per vertex; returns a view of the written prefix.
- **Cost:** no allocation, no locks; writes at most out.size() points.
- **Thread:** any; pure math over caller storage.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; writes at most out.size() points.
- **Source:** —
- **Since:** —

## `dota::math::ProjectileIntercept`

```cpp
inline ::fn::Option<Vec2> ProjectileIntercept(Vec2 shooter, float proj_speed, Vec2 target_pos, Vec2 target_vel) noexcept {
```

- **What:** aim point where a projectile intercepts a linearly moving target.
- **Low-level:** |d + v t| = speed t quadratic; smallest non-negative root.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; pure math, no world access.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Hits`

```cpp
inline bool Hits(const SkillshotShape &shape, Vec2 p) noexcept {
```

- **What:** point is inside one of the skillshot shape alternatives.
- **Low-level:** fn::Match over Circle/Line/Cone -> Contains.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; pure math.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Intersects`

```cpp
inline bool Intersects(const SkillshotShape &shape, const Circle &c) noexcept {
```

- **What:** skillshot shape overlaps a circle (cast hitbox test).
- **Low-level:** fn::Match over Circle/Line/Cone -> Intersects.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; pure math.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::AngleLerpDeg`

```cpp
inline float AngleLerpDeg(float from_deg, float to_deg, float t) noexcept {
```

- **What:** shortest-path angle interpolation in degrees (wrap at ±180).
- **Low-level:** fn::WrapPi on the delta, scaled by t.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; pure math.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::CatmullRom`

```cpp
inline Vec2 CatmullRom(Vec2 p0, Vec2 p1, Vec2 p2, Vec2 p3, float t) noexcept {
```

- **What:** uniform Catmull-Rom point between p1 and p2 at t in [0, 1].
- **Low-level:** four cubic Hermite basis evaluations, no <cmath>.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; pure math.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::CatmullRomPath`

```cpp
inline Vec2 CatmullRomPath(std::span<const Vec2> pts, float u) noexcept {
```

- **What:** Catmull-Rom sample along a polyline at u in [0, 1] (clamped).
- **Low-level:** uniform segment index, duplicated endpoints; <2 points -> lerp.
- **Cost:** no allocation, no locks; O(1).
- **Thread:** any; pure math.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; O(1).
- **Source:** —
- **Since:** —

## `dota::math::Trajectory::Length`

```cpp
constexpr float Length() const noexcept {
```

- **What:** total polyline length (0 for empty/invalid).
- **Low-level:** sum of segment lengths via fn::Sqrt.
- **Cost:** O(waypoints); no allocation.
- **Thread:** any; pure math.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(waypoints); no allocation.
- **Source:** —
- **Since:** —

## `dota::math::Trajectory::PositionAt`

```cpp
constexpr Vec2 PositionAt(Seconds t) const noexcept {
```

- **What:** position at time t (clamped to path ends; {} when empty/invalid).
- **Low-level:** distance = speed * t, walk segments, lerp within the segment.
- **Cost:** O(waypoints); no allocation.
- **Thread:** any; pure math.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(waypoints); no allocation.
- **Source:** —
- **Since:** —

## `dota::math::TimeToFace`

```cpp
inline ::fn::Option<Seconds> TimeToFace(float from_deg, float to_deg, float turn_rate_deg_per_sec) noexcept {
```

- **What:** seconds to turn from one yaw to another at a given turn rate.
- **Low-level:** shortest wrapped delta (deg) / turn rate; None on bad input.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; pure math.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Mat4::Identity`

```cpp
static constexpr Mat4 Identity() noexcept {
```

- **What:** identity matrix.
- **Low-level:** diagonal ones.
- **Cost:** no allocation, no locks; register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Mat4::TransformPoint`

```cpp
constexpr Vec3 TransformPoint(Vec3 p) const noexcept {
```

- **What:** transform a point (w = 1) and project back by w if non-zero else w=1.
- **Low-level:** four dot products + divide by w when |w| > 1e-6.
- **Cost:** register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Mat4::TransformDirection`

```cpp
constexpr Vec3 TransformDirection(Vec3 d) const noexcept {
```

- **What:** transform a direction (w = 0, translation ignored).
- **Low-level:** three dot products.
- **Cost:** register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Mat4::Transposed`

```cpp
constexpr Mat4 Transposed() const noexcept {
```

- **What:** transpose.
- **Low-level:** swap off-diagonal entries.
- **Cost:** register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::Mat4::InverseAffine`

```cpp
inline ::fn::Option<Mat4> InverseAffine() const noexcept {
```

- **What:** inverse of an affine matrix (last row 0 0 0 1); None if singular.
- **Low-level:** 3x3 cofactor inverse + -inv3 * translation, determinant guard.
- **Cost:** register/stack only.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::QuaternionFromQAngle`

```cpp
inline Quaternion QuaternionFromQAngle(QAngle angles) noexcept {
```

- **What:** quaternion from QAngle (Source order: roll, pitch, yaw), CRT-free.
- **Low-level:** fn::Sin/Cos of half angles; same formula as QuaternionFromAngles.
- **Cost:** register/stack only.
- **Thread:** any; pure math.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::QAngleFromQuaternion`

```cpp
inline QAngle QAngleFromQuaternion(const Quaternion &q) noexcept {
```

- **What:** QAngle from a quaternion, CRT-free; gimbal-safe at ±90° pitch.
- **Low-level:** basis entries + fn::Atan2/Hypot; degenerate pole fallback.
- **Cost:** register/stack only.
- **Thread:** any; pure math.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::DirectionFromQuaternion`

```cpp
inline Vec3 DirectionFromQuaternion(const Quaternion &q) noexcept {
```

- **What:** forward direction (+X) of an orientation quaternion.
- **Low-level:** quaternion vector rotation, no <cmath>.
- **Cost:** register/stack only.
- **Thread:** any; pure math.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::DirectionFromQAngle`

```cpp
inline Vec3 DirectionFromQAngle(QAngle angles) noexcept {
```

- **What:** forward direction (+X) for a QAngle.
- **Low-level:** DirectionFromQuaternion(QuaternionFromQAngle(a)).
- **Cost:** register/stack only.
- **Thread:** any; pure math.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** register/stack only.
- **Source:** —
- **Since:** —

## `dota::math::QAngleFromDirection`

```cpp
inline QAngle QAngleFromDirection(Vec3 dir) noexcept {
```

- **What:** QAngle pointing along dir (zero vector -> identity angles).
- **Low-level:** yaw = atan2(y, x), pitch = -atan2(z, hypot(x, y)), roll = 0.
- **Cost:** register/stack only.
- **Thread:** any; pure math.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** register/stack only.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).