# API: `sdk/include/dota/q.hpp`

## `dota::q::Hp`

```cpp
inline constexpr ColTag<&Unit::Hp> Hp() noexcept { return {}; }
```

- **What:** What: column tag for Hp() expressions (Where(Hp() < 200_hp)).
- **Low-level:** Low-level: pure tag, no codegen.
- **Cost:** Cost: zero (compile time).
- **Thread:** Thread: any (compile time).

## `dota::q::MaxHp`

```cpp
inline constexpr ColTag<&Unit::MaxHp> MaxHp() noexcept { return {}; }
```

- **What:** What: column tag for MaxHp() expressions.
- **Low-level:** Low-level: pure tag, no codegen.
- **Cost:** Cost: zero (compile time).
- **Thread:** Thread: any (compile time).

## `dota::q::Mana`

```cpp
inline constexpr ColTag<&Unit::Mana> Mana() noexcept { return {}; }
```

- **What:** What: column tag for Mana() expressions.
- **Low-level:** Low-level: pure tag, no codegen.
- **Cost:** Cost: zero (compile time).
- **Thread:** Thread: any (compile time).

## `dota::q::Armor`

```cpp
inline constexpr ColTag<&Unit::Armor> Armor() noexcept { return {}; }
```

- **What:** What: column tag for Armor(); Armor has no snapshot lane, so Where(Armor()
- **Low-level:** Low-level: pure tag, no codegen.
- **Cost:** Cost: zero (compile time).
- **Thread:** ...) is rejected with [SAM197-E02] (verb-backed field, game thread only). Thread: any (compile time).

## `dota::q::LaneRange::Intersect`

```cpp
void Intersect(Cmp cmp, float t) noexcept {
```

- **What:** What: intersects one comparison into the range (Eq collapses to a point,
- **Low-level:** Low-level: float compares, no verbs.
- **Cost:** Cost: O(1); no allocation.
- **Thread:** Thread: any.

## `dota::q::LaneRange::Matches`

```cpp
bool Matches(float v) const noexcept {
```

- **What:** What: tests one lane value (NaN lane never matches: every lane compare
- **Low-level:** Low-level: float compares, no verbs.
- **Cost:** Cost: O(1); no allocation.
- **Thread:** Thread: any.

## `dota::q::LaneRange::Active`

```cpp
constexpr bool Active() const noexcept { return has_min || has_max; }
```

- **What:** What: true when the range constrains the lane (any bound set).
- **Low-level:** Low-level: flag read, no verbs.
- **Cost:** Cost: O(1); no allocation.
- **Thread:** Thread: any.

## `dota::q::Heroes`

```cpp
inline Query<Live<CHero>, 32> Heroes(const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** What: all heroes of the live world as Live<CHero> (fused hero flag).
- **Low-level:** Low-level: lazy fused pass over World_GetSoAView; Snap/Sim pin at build.
- **Cost:** Cost: O(1) at build; one fused pass at first use; no allocation.
- **Thread:** Thread: game thread.

## `dota::q::Units`

```cpp
inline Query<Live<CNPC>, 64> Units(const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** What: every SoA row as Live<CNPC> (heroes, creeps and other NPCs: the
- **Low-level:** Low-level: lazy fused pass over World_GetSoAView.
- **Cost:** Cost: O(1) at build; one fused pass at first use; no allocation.
- **Thread:** Thread: game thread.

## `dota::q::Creeps`

```cpp
inline Query<Live<CNPC>, 64> Creeps(const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** What: lane and neutral creeps as Live<CNPC> (kind checked per candidate:
- **Low-level:** Low-level: lazy fused pass over World_GetSoAView + scalar IsCreep tail.
- **Cost:** Cost: O(1) at build; one fused pass + one small tail; no allocation.
- **Thread:** Thread: game thread.

## `dota::q::Items`

```cpp
inline Query<CPhysicalItem, 64> Items() noexcept {
```

- **What:** What: dropped physical items as values (items are not HandleEntity and
- **Low-level:** Low-level: World_GetPhysicalItems into the caller-side array.
- **Cost:** Cost: one verb + one pass; no allocation.
- **Thread:** Thread: game thread.

## `dota::q::Runes`

```cpp
inline Query<Live<CRune>, 32> Runes() noexcept {
```

- **What:** What: runes as Live<CRune> (verb-fetched handle list, scalar filters only:
- **Low-level:** Low-level: World_GetRunes into the caller-side array.
- **Cost:** Cost: one verb + one pass; no allocation.
- **Thread:** Thread: game thread.

## `dota::q::RuneValues`

```cpp
inline Query<CRune, 32> RuneValues() noexcept {
```

- **What:** What: runes as values (SAM-216 replacement for the deleted World::Runes()).
- **Low-level:** Low-level: World_GetRunes into the caller-side array.
- **Cost:** Cost: one verb + one pass; no allocation.
- **Thread:** Thread: game thread.

## `dota::q::Trees`

```cpp
inline Query<CTree, 128> Trees() noexcept {
```

- **What:** What: trees as values (SAM-216 replacement for the deleted World::Trees()).
- **Low-level:** Low-level: World_GetTrees into the caller-side array.
- **Cost:** Cost: one verb + one pass; no allocation.
- **Thread:** Thread: game thread.

## `dota::q::Wards`

```cpp
inline Query<CWard, 64> Wards() noexcept {
```

- **What:** What: wards as values (SAM-216 replacement for the deleted World::Wards()).
- **Low-level:** Low-level: World_GetWards into the caller-side array.
- **Cost:** Cost: one verb + one pass; no allocation.
- **Thread:** Thread: game thread.

## `dota::q::Thinkers`

```cpp
inline Query<CThinker, 64> Thinkers() noexcept {
```

- **What:** What: thinker projectiles as values (SAM-216 replacement for the deleted
- **Low-level:** Low-level: World_GetThinkers into the caller-side array.
- **Cost:** Cost: one verb + one pass; no allocation.
- **Thread:** Thread: game thread.

## `dota::q::Watchers`

```cpp
inline Query<CWatcher, 32> Watchers() noexcept {
```

- **What:** What: watcher units (SAM-216 replacement for the deleted World::Watchers()).
- **Low-level:** Low-level: World_GetMapObjectives (+schema fallback), see FetchMapUnits.
- **Cost:** Cost: one verb + one pass; no allocation.
- **Thread:** Thread: game thread.

## `dota::q::LotusPools`

```cpp
inline Query<CLotusPool, 16> LotusPools() noexcept {
```

- **What:** What: lotus pools (SAM-216 replacement for the deleted
- **Low-level:** Low-level: World_GetMapObjectives (+schema fallback), see FetchMapUnits.
- **Cost:** Cost: one verb + one pass; no allocation.
- **Thread:** Thread: game thread.

## `dota::q::WisdomShrines`

```cpp
inline Query<CWisdomShrine, 16> WisdomShrines() noexcept {
```

- **What:** What: wisdom shrines (SAM-216 replacement for the deleted
- **Low-level:** Low-level: World_GetMapObjectives (+schema fallback), see FetchMapUnits.
- **Cost:** Cost: one verb + one pass; no allocation.
- **Thread:** Thread: game thread.

## `dota::q::TwinGates`

```cpp
inline Query<CTwinGate, 16> TwinGates() noexcept {
```

- **What:** What: twin gates (SAM-216 replacement for the deleted World::TwinGates()).
- **Low-level:** Low-level: World_GetMapObjectives (+schema fallback), see FetchMapUnits.
- **Cost:** Cost: one verb + one pass; no allocation.
- **Thread:** Thread: game thread.

## `dota::q::Tormentors`

```cpp
inline Query<CTormentor, 16> Tormentors() noexcept {
```

- **What:** What: tormentors (SAM-216 replacement for the deleted
- **Low-level:** Low-level: World_GetMapObjectives (+schema fallback), see FetchMapUnits.
- **Cost:** Cost: one verb + one pass; no allocation.
- **Thread:** Thread: game thread.

## `dota::q::SnapHeroes`

```cpp
inline Query<Snap<CHero>, 32> SnapHeroes(const SnapshotView &snap, const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** What: heroes of a snapshot as Snap<CHero> (pins at build from the passed
- **Low-level:** Low-level: one fused pass over snap.cols + PinSnapRow per row.
- **Cost:** Cost: one pass over snapshot columns; no allocation.
- **Thread:** Thread: game thread (fresh snapshot) or worker (live snapshot).

## `dota::q::SnapUnits`

```cpp
inline Query<Snap<CNPC>, 64> SnapUnits(const SnapshotView &snap, const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** What: every snapshot row as Snap<CNPC> (pins at build, no live verbs).
- **Low-level:** Low-level: one fused pass over snap.cols + PinSnapRow per row.
- **Cost:** Cost: one pass over snapshot columns; no allocation.
- **Thread:** Thread: game thread (fresh snapshot) or worker (live snapshot).

## `dota::q::SnapCreeps`

```cpp
inline Query<Snap<CNPC>, 64> SnapCreeps(const SnapshotView &snap, const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** What: snapshot creeps as Snap<CNPC> (the snapshot carries no creep lane:
- **Low-level:** Low-level: one fused pass over snap.cols + live IsCreep tail + PinSnapRow.
- **Cost:** Cost: one pass + one small tail; no allocation.
- **Thread:** on the game thread; the built query owns Snap pins and is worker-safe to Thread: game thread (build from a fresh snapshot).

## `dota::q::SnapItems`

```cpp
inline Query<CPhysicalItem, 64> SnapItems(const SnapshotView &snap) noexcept {
```

- **What:** What: dropped items as values (the snapshot carries no item lanes: this is
- **Low-level:** Low-level: World_GetPhysicalItems into the caller-side array.
- **Cost:** Cost: one verb + one pass; no allocation.
- **Thread:** a game-thread verb fetch with the same uniform entry, not a snapshot read — build it on the game thread via g.SnapItems(snap) and move the built worker thread). Thread: game thread.

## `dota::q::SnapRunes`

```cpp
inline Query<Snap<CRune>, 32> SnapRunes(const SnapshotView &snap) noexcept {
```

- **What:** What: snapshot runes as Snap<CRune> (the snapshot carries no rune lanes:
- **Low-level:** Low-level: World_GetRunes + CaptureSnap per row.
- **Cost:** Cost: one verb + one pass; no allocation.
- **Thread:** this is a game-thread verb fetch with the same uniform entry, not a snapshot read — build it on the game thread via g.SnapRunes(snap) and move call this from a worker thread). Thread: game thread.

## `dota::q::SimHeroes`

```cpp
inline Query<Sim<CHero>, 32> SimHeroes(const Branch &branch, const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** What: heroes of a branch as Sim<CHero> (pins at build).
- **Low-level:** Low-level: one fused pass over the live SoA view + Branch::OfFrozen per
- **Cost:** Cost: one pass; no allocation.
- **Thread:** Thread: worker pool, inside the branch.

## `dota::q::SimUnits`

```cpp
inline Query<Sim<CNPC>, 64> SimUnits(const Branch &branch, const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** What: every branch row as Sim<CNPC> (pins at build).
- **Low-level:** Low-level: one fused pass over the live SoA view + Branch::OfFrozen per
- **Cost:** Cost: one pass; no allocation.
- **Thread:** Thread: worker pool, inside the branch.

## `dota::q::SimCreeps`

```cpp
inline Query<Sim<CNPC>, 64> SimCreeps(const Branch &branch, const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** What: branch creeps as Sim<CNPC> (the snapshot carries no creep lane: the
- **Low-level:** Low-level: one fused pass + live IsCreep tail + Branch::OfFrozen per row
- **Cost:** Cost: one pass + one small tail; no allocation.
- **Thread:** the game thread; scalar reads afterwards go only through the branch token). Thread: game thread (build); worker pool, inside the branch (reads).
