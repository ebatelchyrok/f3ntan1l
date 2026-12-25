# API: `sdk/include/dota/map_index.hpp`

## `dota::map::Zone::Contains`

```cpp
bool Contains(Vec3 p) const noexcept { return center.IsInRange2D(p, radius); }
```

- **What:** Tests whether a world point falls inside the zone disc (2D).
- **Low-level:** 
- **Cost:** O(1) arithmetic, no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) arithmetic, no allocation.
- **Source:** —
- **Since:** —

## `dota::map::CollectStaticZones`

```cpp
inline size_t CollectStaticZones(Zone *out, size_t cap) noexcept {
```

- **What:** Collects the static zones into caller storage: camps, then runes, then fountains.
- **Low-level:** 
- **Cost:** no allocation; one pass over the tables, truncated to cap.
- **Thread:** any thread; tables and constants are immutable.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation; one pass over the tables, truncated to cap.
- **Source:** —
- **Since:** —

## `dota::map::CircleZone::Contains`

```cpp
constexpr bool Contains(Vec3 p) const noexcept {
```

- **What:** true when p falls inside the disc (2D); empty radius holds nothing.
- **Low-level:** 
- **Cost:** O(1), no allocation.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::map::CircleZone::Intersects`

```cpp
constexpr bool Intersects(const CircleZone &o) const noexcept {
```

- **What:** true when two discs overlap or touch (2D); empty holds nothing.
- **Low-level:** 
- **Cost:** O(1), no allocation.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::map::CircleZone::DistanceToBorder`

```cpp
Distance DistanceToBorder(Vec3 p) const noexcept {
```

- **What:** distance from p to the border (2D): radius at the center, gap outside, zero on the border; degenerate radius measures to the center.
- **Low-level:** 
- **Cost:** O(1), no allocation.
- **Thread:** any.
- **Unit:** Distance (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::map::CircleZone::Draw`

```cpp
void Draw(Color border, Color fill, float thickness = 1.5f, uint32_t segments = 24) const noexcept {
```

- **What:** draws the disc outline (B3-9): tessellated ring through the polygon verb, no-op without a host.
- **Low-level:** 
- **Cost:** O(segments) stack arithmetic + one verb, no allocation.
- **Thread:** game thread (draw phase).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (draw phase).
- **Price:** Cheap — O(segments) stack arithmetic + one verb, no allocation.
- **Source:** —
- **Since:** —

## `dota::map::PolyZone::Push`

```cpp
constexpr bool Push(Vec3 p) noexcept {
```

- **What:** appends one ring vertex; false when full.
- **Low-level:** 
- **Cost:** O(1), no allocation.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::map::PolyZone::Contains`

```cpp
constexpr bool Contains(Vec3 p) const noexcept {
```

- **What:** true when p falls inside the ring (2D even-odd rule) or on its border; fewer than 3 vertices and NaN points hold nothing. Border is inclusive (CircleZone parity), so an edge hit never reaches ray-cast parity, which alone answers left/right border points inconsistently.
- **Low-level:** 
- **Cost:** O(n), no allocation.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n), no allocation.
- **Source:** —
- **Since:** —

## `dota::map::PolyZone::Intersects`

```cpp
constexpr bool Intersects(const CircleZone &c) const noexcept {
```

- **What:** true when a disc touches the polygon (2D): disc center inside, polygon vertex inside the disc, or an edge within disc radius.
- **Low-level:** 
- **Cost:** O(n), no allocation.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n), no allocation.
- **Source:** —
- **Since:** —

## `dota::map::PolyZone::Intersects`

```cpp
template <size_t C> constexpr bool Intersects(const PolyZone<C> &o) const noexcept {
```

- **What:** true when two rings overlap (2D): a vertex inside either way or a crossing edge pair; degenerate rings never intersect.
- **Low-level:** 
- **Cost:** O(n*m), no allocation.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n*m), no allocation.
- **Source:** —
- **Since:** —

## `dota::map::PolyZone::DistanceToBorder`

```cpp
Distance DistanceToBorder(Vec3 p) const noexcept {
```

- **What:** distance from p to the ring border (2D, min over edges); empty rings answer zero.
- **Low-level:** 
- **Cost:** O(n), no allocation.
- **Thread:** any.
- **Unit:** Distance (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n), no allocation.
- **Source:** —
- **Since:** —

## `dota::map::PolyZone::Draw`

```cpp
void Draw(Color border, Color fill, float thickness = 1.5f) const noexcept {
```

- **What:** draws the ring outline (B3-9) through the polygon verb, no-op without a host or with fewer than 3 vertices.
- **Low-level:** 
- **Cost:** one verb call, no allocation.
- **Thread:** game thread (draw phase).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (draw phase).
- **Price:** Cheap — one verb call, no allocation.
- **Source:** —
- **Since:** —

## `dota::map::Region::FromDisc`

```cpp
static constexpr Region FromDisc(CircleZone z) noexcept {
```

- **What:** region wrapping a disc zone.
- **Low-level:** 
- **Cost:** O(1), no allocation.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::map::Region::FromPoly`

```cpp
template <size_t C> static constexpr Region FromPoly(const PolyZone<C> &p) noexcept {
```

- **What:** region wrapping a polygon zone of any caller cap (forests and rivers pack up to 32 vertices); longer rings truncate to 32, the same
- **Low-level:** 
- **Cost:** O(vertices), no allocation.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(vertices), no allocation.
- **Source:** —
- **Since:** —

## `dota::map::Region::Contains`

```cpp
constexpr bool Contains(Vec3 p) const noexcept {
```

- **What:** true when p falls inside the active shape (2D); empty holds nothing.
- **Low-level:** 
- **Cost:** shape query cost, no allocation.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — shape query cost, no allocation.
- **Source:** —
- **Since:** —

## `dota::map::Region::Intersects`

```cpp
constexpr bool Intersects(const Region &o) const noexcept {
```

- **What:** true when two regions overlap (2D); empty never intersects.
- **Low-level:** 
- **Cost:** shape-pair query cost, no allocation.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — shape-pair query cost, no allocation.
- **Source:** —
- **Since:** —

## `dota::map::Region::DistanceToBorder`

```cpp
Distance DistanceToBorder(Vec3 p) const noexcept {
```

- **What:** distance from p to the active border (2D); empty answers zero.
- **Low-level:** 
- **Cost:** shape query cost, no allocation.
- **Thread:** any.
- **Unit:** Distance (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — shape query cost, no allocation.
- **Source:** —
- **Since:** —

## `dota::map::Region::Draw`

```cpp
void Draw(Color border, Color fill, float thickness = 1.5f) const noexcept {
```

- **What:** draws the active shape (B3-9), no-op when empty or hostless.
- **Low-level:** 
- **Cost:** shape draw cost, no allocation.
- **Thread:** game thread (draw phase).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (draw phase).
- **Price:** Cheap — shape draw cost, no allocation.
- **Source:** —
- **Since:** —

## `dota::map::ZoneToCircle`

```cpp
constexpr CircleZone ZoneToCircle(const Zone &z) noexcept {
```

- **What:** converts a static map zone (camp block box, fountain pin) into a
- **Low-level:** 
- **Cost:** O(1), no allocation.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::map::FindContaining`

```cpp
inline fn::Option<uint32_t> FindContaining(std::span<const Region> regions, Vec3 p) noexcept {
```

- **What:** index of the first region containing p (2D); None when no region covers the point. Linear scan: keep hot sets small, use BvhIndex over centers for the broadphase (same shape the host keeps for units/zones).
- **Low-level:** 
- **Cost:** O(regions), no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(regions), no allocation.
- **Source:** —
- **Since:** —

## `dota::map::BvhIndex::Rebuild`

```cpp
bool Rebuild(std::span<const Vec3> pts) noexcept {
```

- **What:** Rebuilds the index over pts (copies the points); false when pts exceeds capacity.
- **Low-level:** 
- **Cost:** O(n log n) average; copies n points into index storage.
- **Thread:** not thread-safe; one index per thread or external locking.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n log n) average; copies n points into index storage.
- **Source:** —
- **Since:** —

## `dota::map::BvhIndex::QueryRadius`

```cpp
size_t QueryRadius(Vec3 c, float r, std::span<uint32_t> out) const noexcept {
```

- **What:** Writes the indices of points within r of c (2D) into out; returns the written count.
- **Low-level:** 
- **Cost:** O(log n + hits) average; truncated to out.size(), extra hits are dropped.
- **Thread:** safe for concurrent queries when no Rebuild runs alongside.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(log n + hits) average; truncated to out.size(), extra hits are dropped.
- **Source:** —
- **Since:** —

## `dota::map::BvhIndex::Size`

```cpp
size_t Size() const noexcept { return static_cast<size_t>(size_); }
```

- **What:** Returns the number of indexed points (0 after an empty or failed rebuild).
- **Low-level:** 
- **Cost:** O(1).
- **Thread:** any; the count is set by Rebuild.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::map::BvhIndex::Coord`

```cpp
static float Coord(const Vec3 &p, int axis) noexcept {
```

- **What:** Reads one axis coordinate of a point (0 for x, 1 for y).
- **Low-level:** 
- **Cost:** O(1), no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::map::BvhIndex::Build`

```cpp
void Build(int32_t node, int32_t start, int32_t count, int depth) noexcept {
```

- **What:** Recursively builds one subtree over order_[start, start + count).
- **Low-level:** 
- **Cost:** O(count log count) average; writes into the index node storage.
- **Thread:** Rebuild only; never concurrent with queries.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(count log count) average; writes into the index node storage.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).