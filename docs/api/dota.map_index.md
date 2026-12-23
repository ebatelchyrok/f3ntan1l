# API: `sdk/include/dota/map_index.hpp`

## `dota::map::Zone::Contains`

```cpp
bool Contains(Vec3 p) const noexcept { return center.IsInRange2D(p, radius); }
```

- **What:** What: Tests whether a world point falls inside the zone disc (2D).
- **Low-level:** Low-level: Vec3::IsInRange2D against center/radius; no verbs.
- **Cost:** Cost: O(1) arithmetic, no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) arithmetic, no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::CollectStaticZones`

```cpp
inline size_t CollectStaticZones(Zone *out, size_t cap) noexcept {
```

- **What:** What: Collects the static zones into caller storage: camps, then runes, then fountains.
- **Low-level:** Low-level: map_data tables (kCampBoxes/kRuneSpawns) + dota::map::k*Fountain; camp radius
- **Cost:** Cost: no allocation; one pass over the tables, truncated to cap.
- **Thread:** Thread: any thread; tables and constants are immutable. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one pass over the tables, truncated to cap.
- **Source:** —
- **Since:** build 11300839

## `dota::map::CircleZone::Contains`

```cpp
constexpr bool Contains(Vec3 p) const noexcept {
```

- **What:** What: true when p falls inside the disc (2D); empty radius holds nothing.
- **Low-level:** Low-level: squared-distance compare, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::CircleZone::Intersects`

```cpp
constexpr bool Intersects(const CircleZone &o) const noexcept {
```

- **What:** What: true when two discs overlap or touch (2D); empty holds nothing.
- **Low-level:** Low-level: squared-distance compare, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::CircleZone::DistanceToBorder`

```cpp
Distance DistanceToBorder(Vec3 p) const noexcept {
```

- **What:** What: distance from p to the border (2D): radius at the center, gap
- **Low-level:** Low-level: one 2D length, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** Distance (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::CircleZone::Draw`

```cpp
void Draw(Color border, Color fill, float thickness = 1.5f, uint32_t segments = 24) const noexcept {
```

- **What:** What: draws the disc outline (B3-9): tessellated ring through the
- **Low-level:** Low-level: Gfx_DrawPolygon3D verb, no new ABI.
- **Cost:** Cost: O(segments) stack arithmetic + one verb, no allocation.
- **Thread:** Thread: game thread (draw phase). Thread level: Game Phase: game thread (draw phase).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (draw phase).
- **Price:** O(segments) stack arithmetic + one verb, no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::PolyZone::Push`

```cpp
constexpr bool Push(Vec3 p) noexcept {
```

- **What:** What: appends one ring vertex; false when full.
- **Low-level:** Low-level: indexed store, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::PolyZone::Contains`

```cpp
constexpr bool Contains(Vec3 p) const noexcept {
```

- **What:** What: true when p falls inside the ring (2D even-odd rule) or on its
- **Low-level:** Low-level: exact on-segment test, then ray cast over edges, no verbs.
- **Cost:** Cost: O(n), no allocation.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::PolyZone::Intersects`

```cpp
constexpr bool Intersects(const CircleZone &c) const noexcept {
```

- **What:** What: true when a disc touches the polygon (2D): disc center inside,
- **Low-level:** Low-level: Contains + squared segment distances, no verbs.
- **Cost:** Cost: O(n), no allocation.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::PolyZone::Intersects`

```cpp
template <size_t C> constexpr bool Intersects(const PolyZone<C> &o) const noexcept {
```

- **What:** What: true when two rings overlap (2D): a vertex inside either way or
- **Low-level:** Low-level: Contains + centerline segment crossings, no verbs.
- **Cost:** Cost: O(n*m), no allocation.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n*m), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::PolyZone::DistanceToBorder`

```cpp
Distance DistanceToBorder(Vec3 p) const noexcept {
```

- **What:** What: distance from p to the ring border (2D, min over edges); empty
- **Low-level:** Low-level: squared segment distances + one sqrt, no verbs.
- **Cost:** Cost: O(n), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** Distance (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::PolyZone::Draw`

```cpp
void Draw(Color border, Color fill, float thickness = 1.5f) const noexcept {
```

- **What:** What: draws the ring outline (B3-9) through the polygon verb, no-op
- **Low-level:** Low-level: Gfx_DrawPolygon3D verb, no new ABI.
- **Cost:** Cost: one verb call, no allocation.
- **Thread:** Thread: game thread (draw phase). Thread level: Game Phase: game thread (draw phase).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (draw phase).
- **Price:** one verb call, no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::Region::FromDisc`

```cpp
static constexpr Region FromDisc(CircleZone z) noexcept {
```

- **What:** What: region wrapping a disc zone.
- **Low-level:** Low-level: payload copy, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::Region::FromPoly`

```cpp
template <size_t C> static constexpr Region FromPoly(const PolyZone<C> &p) noexcept {
```

- **What:** What: region wrapping a polygon zone of any caller cap (forests and
- **Low-level:** Low-level: vertex copy, no verbs.
- **Cost:** Cost: O(vertices), no allocation.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(vertices), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::Region::Contains`

```cpp
constexpr bool Contains(Vec3 p) const noexcept {
```

- **What:** What: true when p falls inside the active shape (2D); empty holds nothing.
- **Low-level:** Low-level: dispatches to the active shape, no verbs.
- **Cost:** Cost: shape query cost, no allocation. Price: shape query cost, no allocation.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** shape query cost, no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::Region::Intersects`

```cpp
constexpr bool Intersects(const Region &o) const noexcept {
```

- **What:** What: true when two regions overlap (2D); empty never intersects.
- **Low-level:** Low-level: dispatches to the active shape pair, no verbs.
- **Cost:** Cost: shape-pair query cost, no allocation. Price: shape-pair query cost, no allocation.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** shape-pair query cost, no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::Region::DistanceToBorder`

```cpp
Distance DistanceToBorder(Vec3 p) const noexcept {
```

- **What:** What: distance from p to the active border (2D); empty answers zero.
- **Low-level:** Low-level: dispatches to the active shape, no verbs.
- **Cost:** Cost: shape query cost, no allocation. Price: shape query cost, no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** Distance (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** shape query cost, no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::Region::Draw`

```cpp
void Draw(Color border, Color fill, float thickness = 1.5f) const noexcept {
```

- **What:** What: draws the active shape (B3-9), no-op when empty or hostless.
- **Low-level:** Low-level: shape Draw dispatch, no new ABI.
- **Cost:** Cost: shape draw cost, no allocation. Price: shape draw cost, no allocation.
- **Thread:** Thread: game thread (draw phase). Thread level: Game Phase: game thread (draw phase).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (draw phase).
- **Price:** shape draw cost, no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::ZoneToCircle`

```cpp
constexpr CircleZone ZoneToCircle(const Zone &z) noexcept {
```

- **What:** What: converts a static map zone (camp block box, fountain pin) into a
- **Low-level:** Low-level: field copies, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::FindContaining`

```cpp
inline fn::Option<uint32_t> FindContaining(std::span<const Region> regions, Vec3 p) noexcept {
```

- **What:** What: index of the first region containing p (2D); None when no region
- **Low-level:** Low-level: Contains per region, no verbs.
- **Cost:** Cost: O(regions), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(regions), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::zone_checks::Rebuild`

```cpp
bool Rebuild(std::span<const Vec3> pts) noexcept {
```

- **What:** What: Rebuilds the index over pts (copies the points); false when pts exceeds capacity.
- **Low-level:** Low-level: pure arithmetic over caller memory; no verbs, no allocation.
- **Cost:** Cost: O(n log n) average; copies n points into index storage.
- **Thread:** Thread: not thread-safe; one index per thread or external locking. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n log n) average; copies n points into index storage.
- **Source:** —
- **Since:** build 11300839

## `dota::map::zone_checks::QueryRadius`

```cpp
size_t QueryRadius(Vec3 c, float r, std::span<uint32_t> out) const noexcept {
```

- **What:** What: Writes the indices of points within r of c (2D) into out; returns the written count.
- **Low-level:** Low-level: iterative depth-first walk over the node array; no verbs, no allocation.
- **Cost:** Cost: O(log n + hits) average; truncated to out.size(), extra hits are dropped.
- **Thread:** Thread: safe for concurrent queries when no Rebuild runs alongside. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(log n + hits) average; truncated to out.size(), extra hits are dropped.
- **Source:** —
- **Since:** build 11300839

## `dota::map::zone_checks::Size`

```cpp
size_t Size() const noexcept { return static_cast<size_t>(size_); }
```

- **What:** What: Returns the number of indexed points (0 after an empty or failed rebuild).
- **Low-level:** Low-level: none, stored count.
- **Cost:** Cost: O(1).
- **Thread:** Thread: any; the count is set by Rebuild. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::map::zone_checks::Coord`

```cpp
static float Coord(const Vec3 &p, int axis) noexcept {
```

- **What:** What: Reads one axis coordinate of a point (0 for x, 1 for y).
- **Low-level:** Low-level: none, plain field select for the partition step.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::map::zone_checks::Build`

```cpp
void Build(int32_t node, int32_t start, int32_t count, int depth) noexcept {
```

- **What:** What: Recursively builds one subtree over order_[start, start + count).
- **Low-level:** Low-level: bounds scan plus median-of-three 3-way partition; degenerate or over-deep spans become leaves so the tree stays correct and shallow.
- **Cost:** Cost: O(count log count) average; writes into the index node storage.
- **Thread:** Thread: Rebuild only; never concurrent with queries. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(count log count) average; writes into the index node storage.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).