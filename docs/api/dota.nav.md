# API: `sdk/include/dota/nav.hpp`

## `dota::nav::NavSnapshot::InBounds`

```cpp
constexpr bool InBounds(uint32_t x, uint32_t y) const noexcept {
```

- **What:** true when (x, y) names a cell of this snapshot.
- **Low-level:** bounds compare, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavSnapshot::At`

```cpp
Cell &At(uint32_t x, uint32_t y) noexcept { return cells[y * w + x]; }
```

- **What:** cell reference; caller must have checked InBounds.
- **Low-level:** pointer arithmetic, no verbs. Raw stores through this
- **Cost:** O(1), no allocation.
- **Thread:** any while no setter runs alongside.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavSnapshot::At`

```cpp
const Cell &At(uint32_t x, uint32_t y) const noexcept {
```

- **What:** cell reference (const); caller must have checked InBounds.
- **Low-level:** pointer arithmetic, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** any while no setter runs alongside.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavSnapshot::CellToWorld`

```cpp
Vec3 CellToWorld(CellPos c) const noexcept {
```

- **What:** world position of a cell center, ground height included.
- **Low-level:** arithmetic over origin/cell_world plus the cell height field.
- **Cost:** O(1), no allocation. Caller must have checked InBounds.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation. Caller must have checked InBounds.
- **Source:** —
- **Since:** —

## `dota::nav::NavSnapshot::WorldToCell`

```cpp
fn::Option<CellPos> WorldToCell(Vec3 p) const noexcept {
```

- **What:** cell containing a world point; empty when outside the snapshot.
- **Low-level:** arithmetic over origin/cell_world, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavSnapshot::MarkChanged`

```cpp
void MarkChanged() noexcept { ++version; }
```

- **What:** bump the change version (re-plans and caches key off it).
- **Low-level:** counter increment, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavSnapshot::SetWalkable`

```cpp
void SetWalkable(uint32_t x, uint32_t y, bool v) noexcept {
```

- **What:** set base walkability of one cell (O-15 tick updates).
- **Low-level:** field store + version bump, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavSnapshot::SetHeight`

```cpp
void SetHeight(uint32_t x, uint32_t y, float z) noexcept {
```

- **What:** set ground height of one cell (O-15 height/cliffs).
- **Low-level:** field store + version bump, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavSnapshot::SetDanger`

```cpp
void SetDanger(uint32_t x, uint32_t y, float d) noexcept {
```

- **What:** set danger value of one cell (host DangerField writes here).
- **Low-level:** field store + version bump, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavSnapshot::SetFog`

```cpp
void SetFog(uint32_t x, uint32_t y, float f) noexcept {
```

- **What:** set fog value of one cell (1 = hidden, PreferFog reads it).
- **Low-level:** field store + version bump, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavSnapshot::SetZone`

```cpp
void SetZone(uint32_t x, uint32_t y, uint16_t z) noexcept {
```

- **What:** set zone id of one cell (O-19 ids assigned by the caller).
- **Low-level:** field store + version bump, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavSnapshot::SetTree`

```cpp
void SetTree(uint32_t x, uint32_t y, TreeState s, uint32_t regrow_tick = 0) noexcept {
```

- **What:** set tree state of one cell (O-15 live/cut + regrow tick).
- **Low-level:** field store + version bump, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavSnapshot::SetBlocked`

```cpp
void SetBlocked(uint32_t x, uint32_t y, bool v) noexcept {
```

- **What:** set a dynamic blocker overlay bit (Fissure/Wall/Sprout, O-15).
- **Low-level:** field store + version bump, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavSnapshot::ClearDynamic`

```cpp
void ClearDynamic() noexcept {
```

- **What:** clear all dynamic blocker bits (end of a game tick).
- **Low-level:** linear flag pass + one version bump, no verbs.
- **Cost:** O(cells), no allocation.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(cells), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavHostModel::Attach`

```cpp
void Attach(Cell *cells, uint32_t w, uint32_t h, Vec3 origin, float cell_world) noexcept {
```

- **What:** bind host-owned storage (no copy, no ownership taken).
- **Low-level:** pointer + scalar stores, version reset, bind-epoch bump so a rebind of the same storage never aliases a cached route, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavHostModel::AttachDouble`

```cpp
void AttachDouble(Cell *front, Cell *keep, uint32_t w, uint32_t h, Vec3 origin, float cell_world) noexcept {
```

- **What:** bind host-owned double-buffered storage (no copy, no ownership).
- **Low-level:** pointer + scalar stores for both buffers, version reset, no verbs. Both buffers hold w*h cells owned by the host.
- **Cost:** O(1), no allocation.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavHostModel::Pin`

```cpp
NavSnapshot Pin() const noexcept { return view; }
```

- **What:** immutable snapshot for one worker solve (O-16 snapshot pinning).
- **Low-level:** struct copy of the front view (pointer + scalars), no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** any; the pinned front buffer is valid until the next Flip() (single-buffer Attach: until the next host setter/ApplyTick).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavHostModel::RebuildFromLive`

```cpp
void RebuildFromLive() noexcept {
```

- **What:** refresh walkability from live GridNav into the back buffer (tick).
- **Low-level:** GridNav::IsTraversable per cell center (existing verb, none added); other fields (height, danger, fog, zone, trees) are carried over from the front buffer. Single-buffer Attach refreshes in place.
- **Cost:** O(cells) IsTraversable probes, no allocation.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(cells) IsTraversable probes, no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavHostModel::Flip`

```cpp
void Flip() noexcept {
```

- **What:** publish the refreshed back buffer (tick barrier, double-buffer).
- **Low-level:** pointer swap + version bump, no verbs. Single-buffer Attach is a no-op (RebuildFromLive already wrote the front in place).
- **Cost:** O(1), no allocation.
- **Thread:** owning thread only, no solve in flight.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NavHostModel::ApplyTick`

```cpp
void ApplyTick(uint32_t now_tick) noexcept {
```

- **What:** per-tick host maintenance: cut trees regrow on schedule (O-15).
- **Low-level:** linear pass over the tick buffer + one version bump when anything changed, no verbs. Double-buffered tick flow: RebuildFromLive (front -> back), then ApplyTick (back only), then Flip at the barrier.
- **Cost:** O(cells), no allocation.
- **Thread:** owning thread only. Single-buffer Attach keeps the old behavior (front mutated in place with a version bump).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(cells), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::IsPassable`

```cpp
inline bool IsPassable(const NavSnapshot &s, uint32_t x, uint32_t y, const UnitProfile &p) noexcept {
```

- **What:** passability of one cell for a unit profile (O-15 profile rule).
- **Low-level:** flag/tree/blocker reads, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::ScratchCells`

```cpp
inline size_t ScratchCells(const NavSnapshot &s) noexcept {
```

- **What:** scratch cell count for one snapshot shape (sizes all spans above).
- **Low-level:** 64-bit multiply, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::Solve`

```cpp
template <size_t Cap> fn::Result<float, fn::Fault> Solve(const NavSnapshot &s, CellPos from, CellPos goal, const SolveOpts &o, const SolveScratch &sc, Path<Cap> &out) noexcept {
```

- **What:** shortest walk route on a snapshot (A*, O-16; worker entry point).
- **Low-level:** pure over snapshot + caller scratch; no verbs, no allocation.
- **Cost:** O(visited log visited) time, four O(cells) scratch fills per call.
- **Thread:** any; the snapshot must stay immutable for the call.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(visited log visited) time, four O(cells) scratch fills per call.
- **Source:** —
- **Since:** —

## `dota::nav::RayLanding`

```cpp
inline fn::Option<CellPos> RayLanding(const NavSnapshot &s, CellPos from, CellPos goal, Distance range, const UnitProfile &p) noexcept {
```

- **What:** furthest passable cell from `from` along the Bresenham ray to goal within `range` (blink/dash landing search, O-16).
- **Low-level:** integer line walk + IsPassable, no verbs.
- **Cost:** O(cells along ray), no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(cells along ray), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::EdgeLandings`

```cpp
inline uint32_t EdgeLandings(const NavSnapshot &s, CellPos from, CellPos goal, Distance range, const UnitProfile &p, CellPos *out, uint32_t cap) noexcept {
```

- **What:** distinct furthest-passable landings along the from->goal ray at decreasing fractions of `range` (O-16 ability-edge candidates).
- **Low-level:** up to three RayLanding probes (full, 2/3, 1/3), deduped; the furthest landing alone is not a graph edge (a pocket past it can trap the route while a shorter hop still connects), so edges try each.
- **Cost:** O(cells along ray) per probe, no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(cells along ray) per probe, no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::SolveWithEdges`

```cpp
template <size_t Cap> fn::Result<float, fn::Fault> SolveWithEdges(const NavSnapshot &s, CellPos from, CellPos goal, const SolveOpts &o, const Mobility &m, const SolveScratch &sc, Path<Cap> &out, fn::Option<CellPos> tp_anchor = fn::Option<Ce
```

- **What:** cheapest route over walk + ready ability edges (O-16 graph edges).
- **Low-level:** one walk A* plus tail/landing A* probes per usable edge, no verbs. An edge route keeps the start point: pts[0] is `from` (the cast origin); the tail is the walk from the landing (ray edges) or from the anchor (jump edges) to the goal. Stack: one spare Path<Cap> reused by every probe — callers with a huge Cap keep the out path in thread-local or heap storage instead of the worker stack (see the stack note on SolveHierarchical).
- **Cost:** 1 walk solve + up to 3 landing solves per ready ray edge + 1 tail solve per ready jump edge; single edge per route, chains via re-solve from the landing.
- **Thread:** any; snapshot must stay immutable for the call.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — 1 walk solve + up to 3 landing solves per ready ray edge + 1 tail solve per ready jump edge; single edge per route, chains via re-solve from the landing.
- **Source:** —
- **Since:** —

## `dota::nav::SolveHierarchical`

```cpp
template <size_t Cap> fn::Result<float, fn::Fault> SolveHierarchical(const NavSnapshot &s, CellPos from, CellPos goal, const SolveOpts &o, uint32_t stride, const SolveScratch &sc, Path<Cap> &out) noexcept {
```

- **What:** two-level route: coarse A* with `stride` steps, then fine A* per leg, stitched (O-16 hierarchical; HPA*-lite without precomputed regions).
- **Low-level:** coarse walk over the same snapshot + Solve per leg, no verbs. Coarse edges carry the true ray cost (danger/fog/climb via TryStep), and a coarse miss falls back to the exact Solve.
- **Cost:** coarse solve + one fine solve per leg; same scratch reused.
- **Thread:** any; snapshot must stay immutable for the call.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** coarse solve + one fine solve per leg; same scratch reused.
- **Source:** —
- **Since:** —

## `dota::nav::ReachableInto`

```cpp
inline uint32_t ReachableInto(const NavSnapshot &s, CellPos from, Duration max_cost, const SolveOpts &o, const SolveScratch &sc, CellPos *out, uint32_t cap) noexcept {
```

- **What:** flood cells reachable within a time budget (O-15 Reachable).
- **Low-level:** Dijkstra limited by max_cost over snapshot + scratch, no verbs. Expansion matches Solve exactly (shared TryStep: passability, diagonal corners, zones, max_climb).
- **Cost:** O(visited log visited); writes up to cap cells into out.
- **Thread:** any; snapshot must stay immutable for the call.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(visited log visited); writes up to cap cells into out.
- **Source:** —
- **Since:** —

## `dota::nav::IsReachable`

```cpp
inline bool IsReachable(const NavSnapshot &s, CellPos from, CellPos goal, Duration max_cost, const SolveOpts &o, const SolveScratch &sc) noexcept {
```

- **What:** true when goal is reachable from `from` within a time budget.
- **Low-level:** early-exit A* capped by max_cost, no verbs. Expansion matches Solve exactly (shared TryStep: passability, diagonal corners, zones, max_climb).
- **Cost:** O(visited log visited), no allocation.
- **Thread:** any; snapshot must stay immutable for the call.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(visited log visited), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NearestWalkable`

```cpp
inline fn::Option<CellPos> NearestWalkable(const NavSnapshot &s, Vec3 p, Distance radius, const UnitProfile &prof) noexcept {
```

- **What:** nearest passable cell to a world point within radius (O-15 Nearest).
- **Low-level:** full-square walk over the snapshot + IsPassable with best euclidean tracking (a ring scan would return the first ring cell, not the closest one). No verbs.
- **Cost:** O(radius^2 / cell^2) worst case, no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(radius^2 / cell^2) worst case, no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::NearestWalkableLive`

```cpp
inline fn::Option<Vec3> NearestWalkableLive(Vec3 p, Distance radius) noexcept {
```

- **What:** nearest live-walkable point to p (verb layer over live GridNav).
- **Low-level:** GridNav::IsTraversable full-square walk (Any thread) with best euclidean tracking, no new verbs.
- **Cost:** O(radius^2 / cell^2) verb calls worst case, no allocation.
- **Thread:** any (GridNav verbs are Any-thread).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(radius^2 / cell^2) verb calls worst case, no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::Eta`

```cpp
inline fn::Estimate<Duration> Eta(Distance dist, Speed speed, float danger) noexcept {
```

- **What:** ETA for a distance at speed with danger discount (O-17 Estimate).
- **Low-level:** arithmetic only, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** any.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::EtaForRoute`

```cpp
template <size_t Cap> fn::Estimate<Duration> EtaForRoute(const Path<Cap> &path, Speed speed, float danger) noexcept {
```

- **What:** ETA for an already solved route (sums nothing, wraps route cost).
- **Low-level:** arithmetic only, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** any.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::EtaSpread::Quantile`

```cpp
constexpr Duration Quantile(float q) const noexcept {
```

- **What:** linear quantile of the spread: q <= 0 gives min, q >= 1 max.
- **Low-level:** clamp + lerp over Durations, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** any; constant-evaluated.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::CountTurns`

```cpp
template <size_t Cap> uint32_t CountTurns(const Path<Cap> &path) noexcept {
```

- **What:** counts turns of a route by octant change between consecutive legs (sign of dx/dy in 2D; a straight route has 0, an L-route 1).
- **Low-level:** float compares only, no <cmath>, no verbs.
- **Cost:** O(n), no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::EtaSpreadForRoute`

```cpp
template <size_t Cap> EtaSpread EtaSpreadForRoute(const Path<Cap> &path, const EtaFactors &f) noexcept {
```

- **What:** arrival-time spread for an already solved route (O-17) from four
- **Low-level:** Duration/float arithmetic only, no verbs.
- **Cost:** O(n) for the turn count, no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n) for the turn count, no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::EtaDist`

```cpp
template <size_t Cap> fn::Distribution<Duration, 8> EtaDist(const Path<Cap> &path, const EtaFactors &f) noexcept {
```

- **What:** arrival-time distribution for a solved route (O-17): 8 deterministic samples over the same spread as EtaSpreadForRoute, so planners use the quantile they need. Walk time spreads evenly, the top chance-weighted samples carry the interruption delay; Quantile(0/1) equal spread min/max.
- **Low-level:** fills a caller-value ring, no verbs, no RNG.
- **Cost:** O(n) for the turn count, no allocation.
- **Thread:** any.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n) for the turn count, no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::Route::Named`

```cpp
static constexpr Route Named(Hash32 h) noexcept {
```

- **What:** empty route carrying a name hash (dota::Hash("mid_camps")).
- **Low-level:** hash store, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::Route::Push`

```cpp
constexpr bool Push(Vec3 p) noexcept {
```

- **What:** appends one checkpoint; false when full.
- **Low-level:** indexed store, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::Route::CopyFrom`

```cpp
template <size_t C> uint32_t CopyFrom(const Path<C> &p) noexcept {
```

- **What:** copies a solved path into checkpoints (truncates to Cap).
- **Low-level:** point copies, no verbs.
- **Cost:** O(waypoints), no allocation.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(waypoints), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::Route::Length`

```cpp
Distance Length() const noexcept {
```

- **What:** total 2D length of the checkpoint polyline.
- **Low-level:** hypot over legs (<cmath> via types.hpp), no verbs.
- **Cost:** O(n), no allocation.
- **Thread:** any.
- **Unit:** Distance (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::Route::Nearest`

```cpp
fn::Option<RouteHit> Nearest(Vec3 p) const noexcept {
```

- **What:** nearest point on the checkpoint polyline to a world point (2D); None when empty. Segments win over vertices, so a query between two far checkpoints projects onto the leg; index is the winning segment start (0 for a single-point route), ties keep the first segment.
- **Low-level:** per-segment 2D projection, one sqrt, no verbs.
- **Cost:** O(n), no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::Route::BranchFrom`

```cpp
bool BranchFrom(uint32_t idx, Route &out) const noexcept {
```

- **What:** branch route starting at checkpoint idx (O-18 fork): suffix idx..n with the same name; false and empty out when idx >= n, except a failed self-branch (out aliases *this) leaves the route untouched. A successful self-branch compacts the suffix in place.
- **Low-level:** suffix copy, no verbs.
- **Cost:** O(n - idx), no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n - idx), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::Route::Draw`

```cpp
void Draw(Color col, float thickness = 1.5f) const noexcept {
```

- **What:** draws the checkpoint polyline (B3-9): one Line3D per leg, no-op without a host (same guard as every Render verb wrapper).
- **Low-level:** Render::Line3D verbs, no new ABI.
- **Cost:** O(n) verb calls, no allocation.
- **Thread:** game thread (draw phase).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (draw phase).
- **Price:** Costly — O(n) verb calls, no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::HashValue`

```cpp
inline uint64_t HashValue(const RouteKey &k) noexcept {
```

- **What:** field-wise FNV-1a hash of a RouteKey (ADL-found by fn::LruCache).
- **Low-level:** hashes every field value, never padding bytes: padding is indeterminate, so the default HashBytes-over-object would hash garbage and turn equal keys into spurious misses.
- **Cost:** O(1), no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::HashOpts`

```cpp
inline uint32_t HashOpts(const SolveOpts &o) noexcept {
```

- **What:** quantize solve tuning into a cache-key word (sign-preserving: a negative fog/danger weight hashes differently from zero).
- **Low-level:** float scaling + sign-preserving casts, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::HashMobility`

```cpp
inline uint32_t HashMobility(const Mobility &m) noexcept {
```

- **What:** quantize mobility readiness into a cache-key word: every range and every cast time that changes the route participates (sign-preserving).
- **Low-level:** flag packing + float scaling, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::RouteCache::CachedSolve`

```cpp
fn::Result<float, fn::Fault> CachedSolve(const NavSnapshot &s, CellPos from, CellPos goal, const SolveOpts &o, const Mobility &m, const SolveScratch &sc, Path<Cap> &out, fn::Option<CellPos> tp_anchor = fn::Option<CellPos>()) noexcept {
```

- **What:** cached route: hit returns the stored path, miss solves + stores.
- **Low-level:** LruCache probe, SolveWithEdges on miss; no verbs. Every miss counts, solved or not; only solved routes are stored (a failed lookup re-solves next time instead of caching the failure).
- **Cost:** O(1) on hit, one full solve on miss; no allocation.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) on hit, one full solve on miss; no allocation.
- **Source:** —
- **Since:** —

## `dota::nav::RouteCache::Clear`

```cpp
void Clear() noexcept {
```

- **What:** drop all cached routes and zero the hit/miss counters (explicit reset, e.g. on profile switch; Hits/Misses count since this call).
- **Low-level:** LruCache clear + counter stores, no verbs.
- **Cost:** O(N), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(N), no locks.
- **Source:** —
- **Since:** —

## `dota::nav::RouteCache::Hits`

```cpp
uint64_t Hits() const noexcept { return hits_; }
```

- **What:** cache hit count since construction/last Clear.
- **Low-level:** counter read, no verbs.
- **Cost:** O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `dota::nav::RouteCache::Misses`

```cpp
uint64_t Misses() const noexcept { return misses_; }
```

- **What:** cache probe-miss count since construction/last Clear (every miss counts, including lookups the solver then fails to route).
- **Low-level:** counter read, no verbs.
- **Cost:** O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).