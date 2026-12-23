# API: `sdk/include/dota/nav.hpp`

## `dota::nav::NavSnapshot::InBounds`

```cpp
constexpr bool InBounds(uint32_t x, uint32_t y) const noexcept {
```

- **What:** What: true when (x, y) names a cell of this snapshot.
- **Low-level:** Low-level: bounds compare, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavSnapshot::At`

```cpp
Cell &At(uint32_t x, uint32_t y) noexcept { return cells[y * w + x]; }
```

- **What:** What: cell reference; caller must have checked InBounds.
- **Low-level:** Low-level: pointer arithmetic, no verbs. Raw stores through this
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any while no setter runs alongside. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavSnapshot::At`

```cpp
const Cell &At(uint32_t x, uint32_t y) const noexcept {
```

- **What:** What: cell reference (const); caller must have checked InBounds.
- **Low-level:** Low-level: pointer arithmetic, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any while no setter runs alongside. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavSnapshot::CellToWorld`

```cpp
Vec3 CellToWorld(CellPos c) const noexcept {
```

- **What:** What: world position of a cell center, ground height included.
- **Low-level:** Low-level: arithmetic over origin/cell_world plus the cell height field.
- **Cost:** Cost: O(1), no allocation. Caller must have checked InBounds.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation. Caller must have checked InBounds.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavSnapshot::WorldToCell`

```cpp
fn::Option<CellPos> WorldToCell(Vec3 p) const noexcept {
```

- **What:** What: cell containing a world point; empty when outside the snapshot.
- **Low-level:** Low-level: arithmetic over origin/cell_world, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavSnapshot::MarkChanged`

```cpp
void MarkChanged() noexcept { ++version; }
```

- **What:** What: bump the change version (re-plans and caches key off it).
- **Low-level:** Low-level: counter increment, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavSnapshot::SetWalkable`

```cpp
void SetWalkable(uint32_t x, uint32_t y, bool v) noexcept {
```

- **What:** What: set base walkability of one cell (O-15 tick updates).
- **Low-level:** Low-level: field store + version bump, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavSnapshot::SetHeight`

```cpp
void SetHeight(uint32_t x, uint32_t y, float z) noexcept {
```

- **What:** What: set ground height of one cell (O-15 height/cliffs).
- **Low-level:** Low-level: field store + version bump, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavSnapshot::SetDanger`

```cpp
void SetDanger(uint32_t x, uint32_t y, float d) noexcept {
```

- **What:** What: set danger value of one cell (host DangerField writes here).
- **Low-level:** Low-level: field store + version bump, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavSnapshot::SetFog`

```cpp
void SetFog(uint32_t x, uint32_t y, float f) noexcept {
```

- **What:** What: set fog value of one cell (1 = hidden, PreferFog reads it).
- **Low-level:** Low-level: field store + version bump, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavSnapshot::SetZone`

```cpp
void SetZone(uint32_t x, uint32_t y, uint16_t z) noexcept {
```

- **What:** What: set zone id of one cell (O-19 ids assigned by the caller).
- **Low-level:** Low-level: field store + version bump, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavSnapshot::SetTree`

```cpp
void SetTree(uint32_t x, uint32_t y, TreeState s, uint32_t regrow_tick = 0) noexcept {
```

- **What:** What: set tree state of one cell (O-15 live/cut + regrow tick).
- **Low-level:** Low-level: field store + version bump, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavSnapshot::SetBlocked`

```cpp
void SetBlocked(uint32_t x, uint32_t y, bool v) noexcept {
```

- **What:** What: set a dynamic blocker overlay bit (Fissure/Wall/Sprout, O-15).
- **Low-level:** Low-level: field store + version bump, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavSnapshot::ClearDynamic`

```cpp
void ClearDynamic() noexcept {
```

- **What:** What: clear all dynamic blocker bits (end of a game tick).
- **Low-level:** Low-level: linear flag pass + one version bump, no verbs.
- **Cost:** Cost: O(cells), no allocation.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(cells), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavHostModel::Attach`

```cpp
void Attach(Cell *cells, uint32_t w, uint32_t h, Vec3 origin, float cell_world) noexcept {
```

- **What:** What: bind host-owned storage (no copy, no ownership taken).
- **Low-level:** Low-level: pointer + scalar stores, version reset, bind-epoch bump so a
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavHostModel::AttachDouble`

```cpp
void AttachDouble(Cell *front, Cell *keep, uint32_t w, uint32_t h, Vec3 origin, float cell_world) noexcept {
```

- **What:** What: bind host-owned double-buffered storage (no copy, no ownership).
- **Low-level:** Low-level: pointer + scalar stores for both buffers, version reset,
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavHostModel::Pin`

```cpp
NavSnapshot Pin() const noexcept { return view; }
```

- **What:** What: immutable snapshot for one worker solve (O-16 snapshot pinning).
- **Low-level:** Low-level: struct copy of the front view (pointer + scalars), no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any; the pinned front buffer is valid until the next Flip() Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavHostModel::RebuildFromLive`

```cpp
void RebuildFromLive() noexcept {
```

- **What:** What: refresh walkability from live GridNav into the back buffer (tick).
- **Low-level:** Low-level: GridNav::IsTraversable per cell center (existing verb, none
- **Cost:** Cost: O(cells) IsTraversable probes, no allocation.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(cells) IsTraversable probes, no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavHostModel::Flip`

```cpp
void Flip() noexcept {
```

- **What:** What: publish the refreshed back buffer (tick barrier, double-buffer).
- **Low-level:** Low-level: pointer swap + version bump, no verbs. Single-buffer Attach
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: owning thread only, no solve in flight. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::NavHostModel::ApplyTick`

```cpp
void ApplyTick(uint32_t now_tick) noexcept {
```

- **What:** What: per-tick host maintenance: cut trees regrow on schedule (O-15).
- **Low-level:** Low-level: linear pass over the tick buffer + one version bump when anything changed, no verbs. Double-buffered tick flow: RebuildFromLive
- **Cost:** Cost: O(cells), no allocation.
- **Thread:** Thread: owning thread only. Single-buffer Attach keeps the old behavior Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(cells), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::IsPassable`

```cpp
inline bool IsPassable(const NavSnapshot &s, uint32_t x, uint32_t y, const UnitProfile &p) noexcept {
```

- **What:** What: passability of one cell for a unit profile (O-15 profile rule).
- **Low-level:** Low-level: flag/tree/blocker reads, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::ScratchCells`

```cpp
inline size_t ScratchCells(const NavSnapshot &s) noexcept {
```

- **What:** What: scratch cell count for one snapshot shape (sizes all spans above).
- **Low-level:** Low-level: 64-bit multiply, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::EtaSpread::Quantile`

```cpp
constexpr Duration Quantile(float q) const noexcept {
```

- **What:** What: linear quantile of the spread: q <= 0 gives min, q >= 1 max.
- **Low-level:** Low-level: clamp + lerp over Durations, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::CountTurns`

```cpp
template <size_t Cap> uint32_t CountTurns(const Path<Cap> &path) noexcept {
```

- **What:** What: counts turns of a route by octant change between consecutive legs
- **Low-level:** Low-level: float compares only, no <cmath>, no verbs.
- **Cost:** Cost: O(n), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::EtaSpreadForRoute`

```cpp
template <size_t Cap> EtaSpread EtaSpreadForRoute(const Path<Cap> &path, const EtaFactors &f) noexcept {
```

- **What:** What: arrival-time spread for an already solved route (O-17) from four
- **Low-level:** speed (cruise vs slowed ratio), turns (CountTurns times penalty) and Low-level: Duration/float arithmetic only, no verbs.
- **Cost:** sources: grid-path cost (walk base, danger-weighted by the solve), Cost: O(n) for the turn count, no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n) for the turn count, no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::EtaDist`

```cpp
template <size_t Cap> fn::Distribution<Duration, 8> EtaDist(const Path<Cap> &path, const EtaFactors &f) noexcept {
```

- **What:** What: arrival-time distribution for a solved route (O-17): 8 deterministic
- **Low-level:** Low-level: fills a caller-value ring, no verbs, no RNG.
- **Cost:** Cost: O(n) for the turn count, no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n) for the turn count, no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::Route::Named`

```cpp
static constexpr Route Named(Hash32 h) noexcept {
```

- **What:** What: empty route carrying a name hash (dota::Hash("mid_camps")).
- **Low-level:** Low-level: hash store, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::Route::Push`

```cpp
constexpr bool Push(Vec3 p) noexcept {
```

- **What:** What: appends one checkpoint; false when full.
- **Low-level:** Low-level: indexed store, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::Route::CopyFrom`

```cpp
template <size_t C> uint32_t CopyFrom(const Path<C> &p) noexcept {
```

- **What:** What: copies a solved path into checkpoints (truncates to Cap).
- **Low-level:** Low-level: point copies, no verbs.
- **Cost:** Cost: O(waypoints), no allocation.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(waypoints), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::Route::Length`

```cpp
Distance Length() const noexcept {
```

- **What:** What: total 2D length of the checkpoint polyline.
- **Low-level:** Low-level: hypot over legs (<cmath> via types.hpp), no verbs.
- **Cost:** Cost: O(n), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** Distance (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::Route::Nearest`

```cpp
fn::Option<RouteHit> Nearest(Vec3 p) const noexcept {
```

- **What:** What: nearest point on the checkpoint polyline to a world point (2D);
- **Low-level:** Low-level: per-segment 2D projection, one sqrt, no verbs.
- **Cost:** Cost: O(n), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::Route::BranchFrom`

```cpp
bool BranchFrom(uint32_t idx, Route &out) const noexcept {
```

- **What:** What: branch route starting at checkpoint idx (O-18 fork): suffix
- **Low-level:** Low-level: suffix copy, no verbs.
- **Cost:** Cost: O(n - idx), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n - idx), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::Route::Draw`

```cpp
void Draw(Color col, float thickness = 1.5f) const noexcept {
```

- **What:** What: draws the checkpoint polyline (B3-9): one Line3D per leg, no-op
- **Low-level:** Low-level: Render::Line3D verbs, no new ABI.
- **Cost:** Cost: O(n) verb calls, no allocation.
- **Thread:** Thread: game thread (draw phase). Thread level: Game Phase: game thread (draw phase).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (draw phase).
- **Price:** O(n) verb calls, no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::HashValue`

```cpp
inline uint64_t HashValue(const RouteKey &k) noexcept {
```

- **What:** What: field-wise FNV-1a hash of a RouteKey (ADL-found by fn::LruCache).
- **Low-level:** Low-level: hashes every field value, never padding bytes: padding is
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::HashOpts`

```cpp
inline uint32_t HashOpts(const SolveOpts &o) noexcept {
```

- **What:** What: quantize solve tuning into a cache-key word (sign-preserving: a
- **Low-level:** Low-level: float scaling + sign-preserving casts, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::HashMobility`

```cpp
inline uint32_t HashMobility(const Mobility &m) noexcept {
```

- **What:** What: quantize mobility readiness into a cache-key word: every range and
- **Low-level:** Low-level: flag packing + float scaling, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::RouteCache::CachedSolve`

```cpp
fn::Result<float, fn::Fault> CachedSolve(const NavSnapshot &s, CellPos from, CellPos goal, const SolveOpts &o, const Mobility &m, const SolveScratch &sc, Path<Cap> &out, fn::Option<CellPos> tp_anchor = fn::Option<CellPos>()) noexcept {
```

- **What:** What: cached route: hit returns the stored path, miss solves + stores.
- **Low-level:** Low-level: LruCache probe, SolveWithEdges on miss; no verbs. Every miss
- **Cost:** Cost: O(1) on hit, one full solve on miss; no allocation.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) on hit, one full solve on miss; no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::RouteCache::Clear`

```cpp
void Clear() noexcept {
```

- **What:** What: drop all cached routes and zero the hit/miss counters (explicit
- **Low-level:** Low-level: LruCache clear + counter stores, no verbs.
- **Cost:** Cost: O(N), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(N), no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::RouteCache::Hits`

```cpp
uint64_t Hits() const noexcept { return hits_; }
```

- **What:** What: cache hit count since construction/last Clear.
- **Low-level:** Low-level: counter read, no verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::nav::RouteCache::Misses`

```cpp
uint64_t Misses() const noexcept { return misses_; }
```

- **What:** What: cache probe-miss count since construction/last Clear (every
- **Low-level:** Low-level: counter read, no verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).