# API: `sdk/include/dota/q.hpp`

## `dota::q::Hp`

```cpp
inline constexpr ColTag<&Unit::Hp> Hp() noexcept { return {}; }
```

- **What:** column tag for Hp() expressions (Where(Hp() < 200_hp)).
- **Low-level:** pure tag, no codegen.
- **Cost:** zero (compile time).
- **Thread:** any (compile time).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** —

## `dota::q::MaxHp`

```cpp
inline constexpr ColTag<&Unit::MaxHp> MaxHp() noexcept { return {}; }
```

- **What:** column tag for MaxHp() expressions.
- **Low-level:** pure tag, no codegen.
- **Cost:** zero (compile time).
- **Thread:** any (compile time).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** —

## `dota::q::Mana`

```cpp
inline constexpr ColTag<&Unit::Mana> Mana() noexcept { return {}; }
```

- **What:** column tag for Mana() expressions.
- **Low-level:** pure tag, no codegen.
- **Cost:** zero (compile time).
- **Thread:** any (compile time).
- **Unit:** Mana (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** —

## `dota::q::Armor`

```cpp
inline constexpr ColTag<&Unit::Armor> Armor() noexcept { return {}; }
```

- **What:** column tag for Armor(); Armor has no snapshot lane, so Where(Armor() ...) is rejected with [SAM197-E02] (verb-backed field, game thread only).
- **Low-level:** pure tag, no codegen.
- **Cost:** zero (compile time).
- **Thread:** any (compile time).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** —

## `dota::q::LaneRange::Intersect`

```cpp
void Intersect(Cmp cmp, float t) noexcept {
```

- **What:** intersects one comparison into the range (Eq collapses to a point, NaN threshold matches nothing — same as every probe comparison).
- **Low-level:** float compares, no verbs.
- **Cost:** O(1); no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::LaneRange::Matches`

```cpp
bool Matches(float v) const noexcept {
```

- **What:** tests one lane value (NaN lane never matches: every lane compare with NaN is false, same as the probe tail).
- **Low-level:** float compares, no verbs.
- **Cost:** O(1); no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::LaneRange::Active`

```cpp
constexpr bool Active() const noexcept { return has_min || has_max; }
```

- **What:** true when the range constrains the lane (any bound set).
- **Low-level:** flag read, no verbs.
- **Cost:** O(1); no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::EmitOne`

```cpp
bool EmitOne(E &out, Handle h, size_t row) const noexcept {
```

- **What:** builds one result element from a fused SoA row (index, not just
- **Low-level:** Live wraps the handle, Snap pins the view row + query epoch,
- **Cost:** one pin per row; no allocation.
- **Thread:** game thread for Live pins; any thread holding the view for Snap; worker pool inside the branch for Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one pin per row; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::RowMatches`

```cpp
static bool RowMatches(const SoAEntityView &v, const FilterSpec &s, size_t i) noexcept {
```

- **What:** one fused spec test for an absolute row — the same predicate
- **Low-level:** scalar lane compares, no verbs.
- **Cost:** O(1); no allocation.
- **Thread:** any thread holding the view.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::LaneMatchesRow`

```cpp
bool LaneMatchesRow(size_t i) const noexcept {
```

- **What:** one fused lane test for an absolute row (Hp/MaxHp/Mana ranges from pending Where(ColPred); a missing lane matches nothing — the same rule as a missing flags column).
- **Low-level:** lane reads + LaneRange compares, no verbs.
- **Cost:** O(1); no allocation.
- **Thread:** any thread holding the view.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::EmitRow`

```cpp
bool EmitRow(size_t i) const noexcept {
```

- **What:** shared accept-tail for one absolute row: kind check, fused lane check, element build, Cap accounting. True = accepted (counts toward Cap, whether stored or overflowing).
- **Low-level:** scalar checks + EmitOne, no verbs beyond kind/Branch pins.
- **Cost:** O(1); no allocation.
- **Thread:** game thread for Live rows; any thread holding the view for Snap; worker pool inside the branch for Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Materialize`

```cpp
void Materialize() const noexcept {
```

- **What:** runs the fused pass (or no-op when already materialized). The fast
- **Low-level:** fast window (host verb else grid else SSE2) or one scalar row loop with the same predicate; no allocation.
- **Cost:** one pass over columns + EmitRow per match; no allocation.
- **Thread:** game thread for live views; any thread holding a valid view.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one pass over columns + EmitRow per match; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::TeamOf`

```cpp
static Enum::TeamNum TeamOf(const E &e, const Branch &b) noexcept {
```

- **What:** element team (probe for Live, frozen bytes for Snap/Sim, entity handle for dropped items).
- **Low-level:** Team verb or frozen read, no allocation.
- **Cost:** O(1); no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::AliveOf`

```cpp
static bool AliveOf(const E &e, const Branch &b) noexcept {
```

- **What:** element liveness (probe for Live, frozen bit for Snap/Sim).
- **Low-level:** IsAlive verb or frozen kFlagAlive read, no allocation.
- **Cost:** O(1); no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::DormantOf`

```cpp
static bool DormantOf(const E &e, const Branch &b) noexcept {
```

- **What:** element dormancy (probe for Live, frozen bit for Snap/Sim).
- **Low-level:** IsDormant verb or frozen kFlagDormant read, no allocation.
- **Cost:** O(1); no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::PosOf`

```cpp
static Vec3 PosOf(const E &e, const Branch &b) noexcept {
```

- **What:** element position (probe for Live, frozen bytes for Snap/Sim, the stored position for dropped items).
- **Low-level:** Pos verb or frozen read, no allocation.
- **Cost:** O(1); no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::FilterScalar`

```cpp
template <typename Pred> void FilterScalar(Pred &&pred) noexcept {
```

- **What:** scalar tail over the materialized array (used once pending_ is false).
- **Low-level:** in-place partition, no verbs.
- **Cost:** O(n) over candidates; no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(n) over candidates; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::ClearAll`

```cpp
void ClearAll() noexcept {
```

- **What:** empties the query and drops the pending pass (empty by construction,
- **Low-level:** count reset, no verbs.
- **Cost:** O(1); no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::EnemyOf`

```cpp
Query &EnemyOf(Enum::TeamNum my_team) noexcept {
```

- **What:** fused team filter (enemies of a team); stays fused while pending.
- **Low-level:** FilterSpec team fields, or a scalar team pass when fused.
- **Cost:** O(1) while pending, O(n) after materialization; no allocation.
- **Thread:** game thread for Live reads; any thread for Snap/Sim bytes.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) while pending, O(n) after materialization; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::EnemyOf`

```cpp
Query &EnemyOf(CEntity me) noexcept { return EnemyOf(me.Team()); }
```

- **What:** enemies of an entity (team read from the probe or frozen bytes).
- **Low-level:** EnemyOf(team) above.
- **Cost:** one team read + EnemyOf(team); no allocation.
- **Thread:** game thread for Live observers; any thread for Snap observers.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one team read + EnemyOf(team); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::EnemyOf`

```cpp
template <typename T> Query &EnemyOf(const Live<T> &me) noexcept {
```

- **What:** enemies of a Live handle.
- **Low-level:** EnemyOf(team) above.
- **Cost:** one team read + EnemyOf(team); no allocation.
- **Thread:** game thread (Live probe reads the world).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one team read + EnemyOf(team); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::EnemyOf`

```cpp
template <typename T> Query &EnemyOf(const Snap<T> &me) noexcept {
```

- **What:** enemies of a Snap pin (frozen team, worker-safe).
- **Low-level:** EnemyOf(team) above.
- **Cost:** one frozen read + EnemyOf(team); no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one frozen read + EnemyOf(team); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Enemy`

```cpp
Query &Enemy() noexcept {
```

- **What:** enemies of the local hero (live world read: Live queries only — a Snap query names its observer explicitly via EnemyOf(snap_hero), a Sim query passes the team explicitly via EnemyOf(Frozen(b).Team())).
- **Low-level:** EnemyOf(team) over Heroes_GetLocal.
- **Cost:** one verb + EnemyOf(team); no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb + EnemyOf(team); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::AllyOf`

```cpp
Query &AllyOf(Enum::TeamNum my_team) noexcept {
```

- **What:** fused team filter (allies of a team); stays fused while pending.
- **Low-level:** FilterSpec team fields, or a scalar team pass when fused.
- **Cost:** O(1) while pending, O(n) after materialization; no allocation.
- **Thread:** game thread for Live reads; any thread for Snap/Sim bytes.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) while pending, O(n) after materialization; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::AllyOf`

```cpp
Query &AllyOf(CEntity me) noexcept { return AllyOf(me.Team()); }
```

- **What:** allies of an entity.
- **Low-level:** AllyOf(team) above.
- **Cost:** one team read + AllyOf(team); no allocation.
- **Thread:** game thread for Live observers; any thread for Snap observers.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one team read + AllyOf(team); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::AllyOf`

```cpp
template <typename T> Query &AllyOf(const Live<T> &me) noexcept {
```

- **What:** allies of a Live handle.
- **Low-level:** AllyOf(team) above.
- **Cost:** one team read + AllyOf(team); no allocation.
- **Thread:** game thread (Live probe reads the world).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one team read + AllyOf(team); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::AllyOf`

```cpp
template <typename T> Query &AllyOf(const Snap<T> &me) noexcept {
```

- **What:** allies of a Snap pin (frozen team, worker-safe).
- **Low-level:** AllyOf(team) above.
- **Cost:** one frozen read + AllyOf(team); no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one frozen read + AllyOf(team); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Ally`

```cpp
Query &Ally() noexcept {
```

- **What:** allies of the local hero (live world read: Live queries only — a Snap query names its observer explicitly via AllyOf(snap_hero), a Sim query passes the team explicitly via AllyOf(Frozen(b).Team())).
- **Low-level:** AllyOf(team) over Heroes_GetLocal.
- **Cost:** one verb + AllyOf(team); no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb + AllyOf(team); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Alive`

```cpp
Query &Alive() noexcept {
```

- **What:** fused alive filter; stays fused while pending.
- **Low-level:** FilterSpec required kFlagAlive, or a scalar pass when fused.
- **Cost:** O(1) while pending, O(n) after materialization; no allocation.
- **Thread:** game thread for Live reads; any thread for Snap/Sim bytes.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) while pending, O(n) after materialization; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::ExcludeIllusions`

```cpp
Query &ExcludeIllusions() noexcept {
```

- **What:** fused illusion filter; stays fused while pending.
- **Low-level:** FilterSpec forbidden kFlagIllusion, or a scalar flags pass.
- **Cost:** O(1) while pending, O(n) after materialization; no allocation.
- **Thread:** game thread for Live reads; any thread for Snap/Sim bytes.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) while pending, O(n) after materialization; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::InRadius`

```cpp
Query &InRadius(Vector center, float radius) noexcept {
```

- **What:** fused radius filter around a point; stays fused while pending.
- **Low-level:** FilterSpec circle, or a scalar 2D-distance pass when fused.
- **Cost:** O(1) while pending, O(n) after materialization; no allocation.
- **Thread:** game thread for Live reads; any thread for Snap/Sim bytes.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) while pending, O(n) after materialization; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::InRadius`

```cpp
Query &InRadius(Vector center, Distance radius) noexcept {
```

- **What:** fused radius filter around a point (typed distance).
- **Low-level:** InRadius(center, radius.units).
- **Cost:** same as InRadius; no allocation.
- **Thread:** game thread for Live reads; any thread for Snap/Sim bytes.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — same as InRadius; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::InRadiusOf`

```cpp
Query &InRadiusOf(CEntity center_ent, Distance radius) noexcept {
```

- **What:** radius filter around an entity.
- **Low-level:** InRadius(pos, radius); empty observer clears the query.
- **Cost:** one pos read + InRadius; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one pos read + InRadius; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::InRadiusOf`

```cpp
template <typename T> Query &InRadiusOf(const Live<T> &center_ent, Distance radius) noexcept {
```

- **What:** radius filter around a Live/Snap observer (frozen-safe).
- **Low-level:** InRadius(pos, radius).
- **Cost:** one pos read + InRadius; no allocation.
- **Thread:** game thread for Live observers; any thread for Snap observers.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one pos read + InRadius; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::InRadiusOf`

```cpp
template <typename T> Query &InRadiusOf(const Snap<T> &center_ent, Distance radius) noexcept {
```

- **What:** radius filter around a Snap pin (frozen pos, worker-safe).
- **Low-level:** InRadius(pos, radius).
- **Cost:** one frozen read + InRadius; no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one frozen read + InRadius; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Visible`

```cpp
Query &Visible() noexcept {
```

- **What:** visibility filter (fog-of-war aware on Live, not-dormant on Snap).
- **Low-level:** NPC_IsVisibleToEnemies verb for Live units, frozen dormancy bit for Snap/Sim (the snapshot carries no visibility bit).
- **Cost:** one scalar pass; no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one scalar pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::InCone`

```cpp
Query &InCone(Vector origin, AngleDeg facing, AngleDeg half, Distance range) noexcept {
```

- **What:** cone filter from explicit observer data (uniform on all paths: the snapshot has no facing lane, so facing always travels with the caller).
- **Low-level:** radius prefilter fused while pending, then a 2D angle pass.
- **Cost:** one fused prefilter + one scalar pass; no allocation.
- **Thread:** game thread for Live reads; any thread for Snap/Sim bytes.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one fused prefilter + one scalar pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::InConeOf`

```cpp
Query &InConeOf(const CNPC &from, AngleDeg half, Distance range) noexcept {
```

- **What:** cone filter around a unit observer (pos + facing from the probe).
- **Low-level:** InCone(pos, facing, half, range); empty observer clears.
- **Cost:** one pos/facing read + InCone; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one pos/facing read + InCone; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::InConeOf`

```cpp
template <typename T> Query &InConeOf(const Live<T> &from, AngleDeg half, Distance range) noexcept {
```

- **What:** cone filter around a Live observer.
- **Low-level:** InConeOf(CNPC, half, range).
- **Cost:** one probe + InConeOf; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one probe + InConeOf; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Where`

```cpp
template <typename Pred> Query &Where(Pred &&pred) noexcept {
```

- **What:** ad-hoc predicate filter (breaks fusion: runs the fused pass first).
- **Low-level:** Materialize + one scalar pass over candidates.
- **Cost:** O(n) over candidates; no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Costly — O(n) over candidates; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::CellOf`

```cpp
template <auto Member> static float CellOf(const E &e, const Branch &b) noexcept {
```

- **What:** one scalar lane value for a column predicate (probe getters for Live, frozen bytes for Snap/Sim; items and lanelless columns are rejected with [SAM197-E02]/[SAM197-E03]).
- **Low-level:** typed getter or frozen read, no verbs beyond the probe.
- **Cost:** O(1); no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::MatchCol`

```cpp
template <auto Member> static bool MatchCol(const E &e, const Branch &b, ColPred<Member> pred) noexcept {
```

- **What:** evaluates one column predicate against an element.
- **Low-level:** CellOf + comparison, no allocation.
- **Cost:** O(1); no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::LaneOf`

```cpp
template <auto Member> LaneRange *LaneOf() noexcept {
```

- **What:** fused lane bucket for a column member (Hp/MaxHp/Mana only; the caller rejects lanelless members with [SAM197-E02] first).
- **Low-level:** field address, no verbs.
- **Cost:** O(1); no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Where`

```cpp
template <auto Member> Query &Where(ColPred<Member> pred) noexcept {
```

- **What:** column-expression filter (Where(Hp() < 200_hp)). While the query is still pending the predicate fuses into a lane range (no materialization,
- **Low-level:** LaneRange intersect while pending, else Materialize + MatchCol.
- **Cost:** O(1) while pending, O(n) over candidates otherwise; no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Costly — O(1) while pending, O(n) over candidates otherwise; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::CastableBy`

```cpp
Query &CastableBy(const CAbility &ab) noexcept {
```

- **What:** ready-to-cast filter for one ability (target suitability only: behavior, team and range via CheckCast; caster mana/cd stay on CanCast).
- **Low-level:** CAbility::CanCast(target) per candidate; without verbs every candidate is dropped (the SDK empty-safe convention).
- **Cost:** one scalar pass; no allocation.
- **Thread:** game thread (verb reads); elsewhere yields empty.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one scalar pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::ScoreOf`

```cpp
template <typename S> static float ScoreOf(S s) noexcept {
```

- **What:** normalizes an OrderBy score to float (arithmetic or Health/Mana/Distance strong types).
- **Low-level:** pure conversion, no codegen beyond a cast.
- **Cost:** zero; no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — zero; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::OrderBy`

```cpp
template <typename ScoreFn> Query &OrderBy(ScoreFn &&score) noexcept {
```

- **What:** sorts ascending by a score over elements (OrderBy + Take == Top, OrderBy + First == MinBy). In-place insertion sort over cached scores: one score call per element, then moves only. The cache is Cap floats next to the Cap-element array, so Cap itself bounds the stack (largest in-tree use is the 512-cap query_bench scenario).
- **Low-level:** scalar passes over the materialized array.
- **Cost:** O(n) score calls + O(n^2) moves worst case; no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(n) score calls + O(n^2) moves worst case; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Take`

```cpp
Query &Take(size_t n) noexcept {
```

- **What:** keeps the first n elements.
- **Low-level:** count clamp, no moves.
- **Cost:** O(1); no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::First`

```cpp
fn::Option<E> First() const noexcept {
```

- **What:** first element, if any (OrderBy + First == MinBy).
- **Low-level:** index read over the materialized array.
- **Cost:** O(1) after Materialize; no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) after Materialize; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::ClosestTo`

```cpp
fn::Option<E> ClosestTo(Vector pt) const noexcept {
```

- **What:** element nearest to a point.
- **Low-level:** one linear scan over frozen/probed positions.
- **Cost:** O(n); no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(n); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::ClosestTo`

```cpp
fn::Option<E> ClosestTo(CEntity ref) const noexcept {
```

- **What:** element nearest to an entity.
- **Low-level:** ClosestTo(pos); empty reference yields empty.
- **Cost:** one pos read + ClosestTo; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one pos read + ClosestTo; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::ClosestTo`

```cpp
template <typename T> fn::Option<E> ClosestTo(const Live<T> &ref) const noexcept {
```

- **What:** element nearest to a Live observer.
- **Low-level:** ClosestTo(pos of the probe).
- **Cost:** one pos read + ClosestTo; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one pos read + ClosestTo; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::ClosestTo`

```cpp
template <typename T> fn::Option<E> ClosestTo(const Snap<T> &ref) const noexcept {
```

- **What:** element nearest to a Snap pin (frozen pos, worker-safe).
- **Low-level:** ClosestTo(frozen pos).
- **Cost:** one frozen read + ClosestTo; no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one frozen read + ClosestTo; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Count`

```cpp
size_t Count() const noexcept {
```

- **What:** number of elements.
- **Low-level:** Materialize + count read.
- **Cost:** O(1) after Materialize; no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) after Materialize; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Any`

```cpp
bool Any() const noexcept {
```

- **What:** true when the query holds at least one element.
- **Low-level:** Materialize + empty check.
- **Cost:** O(1) after Materialize; no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) after Materialize; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Any`

```cpp
template <typename Pred> bool Any(Pred &&pred) const noexcept {
```

- **What:** true when any element satisfies the predicate.
- **Low-level:** Materialize + one linear scan.
- **Cost:** O(n); no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(n); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Push`

```cpp
bool Push(const E &e) noexcept {
```

- **What:** pushes one element (cap overflow sets Overflowed(), never silent). A pending fused pass runs first, so fusion ends here: fused rows keep their order and the manual element lands last (never before them).
- **Low-level:** Materialize + array store, no verbs.
- **Cost:** O(1) past the fused pass; no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) past the fused pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Overflowed`

```cpp
bool Overflowed() const noexcept {
```

- **What:** true when the source held more than Cap elements.
- **Low-level:** flag read.
- **Cost:** O(1); no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Fused`

```cpp
bool Fused() const noexcept { return pending_; }
```

- **What:** true while the fused pass has not run yet (live entries only).
- **Low-level:** flag read; the inspector uses it to show the query plan.
- **Cost:** O(1); no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Spec`

```cpp
const FilterSpec &Spec() const noexcept { return spec_; }
```

- **What:** recorded fused filter projection for the pending pass.
- **Low-level:** field read.
- **Cost:** O(1); no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::FromView`

```cpp
static Query FromView(SoAEntityView view, FilterSpec spec, Kind kind, const SpatialGrid *grid, Branch branch, bool pin_now, uint32_t epoch = 0, bool has_epoch = false) noexcept {
```

- **What:** builds a query over a SoA view; pin_now materializes immediately (Snap/Sim own their bytes), otherwise the pass stays lazy (live world). Snap queries additionally carry the view tick (frozen pins never re-read the live clock); live/branch queries leave it empty.
- **Low-level:** field init + optional Materialize.
- **Cost:** O(1) lazy, one fused pass when pinning; no allocation.
- **Thread:** game thread for live views; any thread holding a valid view.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) lazy, one fused pass when pinning; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Size`

```cpp
size_t Size() const noexcept { return Count(); }
```

- **What:** number of elements (span-compatible name).
- **Low-level:** Count().
- **Cost:** O(1) after Materialize; no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) after Materialize; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Empty`

```cpp
bool Empty() const noexcept { return Count() == 0; }
```

- **What:** true when the query holds no elements.
- **Low-level:** Count() == 0.
- **Cost:** O(1) after Materialize; no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) after Materialize; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::Data`

```cpp
const E *Data() const noexcept {
```

- **What:** raw data pointer for caller-owned copies.
- **Low-level:** array pointer.
- **Cost:** O(1); no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1); no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::AsSpan`

```cpp
std::span<const E> AsSpan() const noexcept {
```

- **What:** elements as a span (for range-for and manual loops).
- **Low-level:** span over the materialized array.
- **Cost:** O(1) after Materialize; no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) after Materialize; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::begin`

```cpp
auto begin() const noexcept {
```

- **What:** range-for begin (materializes the pending fused pass first).
- **Low-level:** Materialize + array iterator.
- **Cost:** O(1) after Materialize; no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) after Materialize; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Query::end`

```cpp
auto end() const noexcept {
```

- **What:** range-for end (materializes the pending fused pass first).
- **Low-level:** Materialize + array iterator.
- **Cost:** O(1) after Materialize; no allocation.
- **Thread:** game thread for Live; any thread for Snap/Sim.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) after Materialize; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Heroes`

```cpp
inline Query<Live<CHero>, 32> Heroes(const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** all heroes of the live world as Live<CHero> (fused hero flag).
- **Low-level:** lazy fused pass over World_GetSoAView; Snap/Sim pin at build.
- **Cost:** O(1) at build; one fused pass at first use; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) at build; one fused pass at first use; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Units`

```cpp
inline Query<Live<CNPC>, 64> Units(const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** every SoA row as Live<CNPC> (heroes, creeps and other NPCs: the snapshot carries no class column, so Units is the full row set).
- **Low-level:** lazy fused pass over World_GetSoAView.
- **Cost:** O(1) at build; one fused pass at first use; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) at build; one fused pass at first use; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Creeps`

```cpp
inline Query<Live<CNPC>, 64> Creeps(const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** lane and neutral creeps as Live<CNPC> (kind checked per candidate: the snapshot carries no class column).
- **Low-level:** lazy fused pass over World_GetSoAView + scalar IsCreep tail.
- **Cost:** O(1) at build; one fused pass + one small tail; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) at build; one fused pass + one small tail; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Items`

```cpp
inline Query<CPhysicalItem, 64> Items() noexcept {
```

- **What:** dropped physical items as values (items are not HandleEntity and
- **Low-level:** World_GetPhysicalItems into the caller-side array.
- **Cost:** one verb + one pass; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb + one pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Runes`

```cpp
inline Query<Live<CRune>, 32> Runes() noexcept {
```

- **What:** runes as Live<CRune> (verb-fetched handle list, scalar filters only: runes carry no SoA lanes).
- **Low-level:** World_GetRunes into the caller-side array.
- **Cost:** one verb + one pass; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb + one pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::RuneValues`

```cpp
inline Query<CRune, 32> RuneValues() noexcept {
```

- **What:** runes as values (SAM-216 replacement for the deleted World::Runes()). Full verb payload (Type/Pos without a GameCtx view); q::Runes() carries Live handles for Now(g) views instead.
- **Low-level:** World_GetRunes into the caller-side array.
- **Cost:** one verb + one pass; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb + one pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Trees`

```cpp
inline Query<CTree, 128> Trees() noexcept {
```

- **What:** trees as values (SAM-216 replacement for the deleted World::Trees()).
- **Low-level:** World_GetTrees into the caller-side array.
- **Cost:** one verb + one pass; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb + one pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Wards`

```cpp
inline Query<CWard, 64> Wards() noexcept {
```

- **What:** wards as values (SAM-216 replacement for the deleted World::Wards()).
- **Low-level:** World_GetWards into the caller-side array.
- **Cost:** one verb + one pass; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb + one pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Thinkers`

```cpp
inline Query<CThinker, 64> Thinkers() noexcept {
```

- **What:** thinker projectiles as values (SAM-216 replacement for the deleted
- **Low-level:** World_GetThinkers into the caller-side array.
- **Cost:** one verb + one pass; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb + one pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Watchers`

```cpp
inline Query<CWatcher, 32> Watchers() noexcept {
```

- **What:** watcher units (SAM-216 replacement for the deleted World::Watchers()).
- **Low-level:** World_GetMapObjectives (+schema fallback), see FetchMapUnits.
- **Cost:** one verb + one pass; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb + one pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::LotusPools`

```cpp
inline Query<CLotusPool, 16> LotusPools() noexcept {
```

- **What:** lotus pools (SAM-216 replacement for the deleted
- **Low-level:** World_GetMapObjectives (+schema fallback), see FetchMapUnits.
- **Cost:** one verb + one pass; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb + one pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::WisdomShrines`

```cpp
inline Query<CWisdomShrine, 16> WisdomShrines() noexcept {
```

- **What:** wisdom shrines (SAM-216 replacement for the deleted
- **Low-level:** World_GetMapObjectives (+schema fallback), see FetchMapUnits.
- **Cost:** one verb + one pass; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb + one pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::TwinGates`

```cpp
inline Query<CTwinGate, 16> TwinGates() noexcept {
```

- **What:** twin gates (SAM-216 replacement for the deleted World::TwinGates()).
- **Low-level:** World_GetMapObjectives (+schema fallback), see FetchMapUnits.
- **Cost:** one verb + one pass; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb + one pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::Tormentors`

```cpp
inline Query<CTormentor, 16> Tormentors() noexcept {
```

- **What:** tormentors (SAM-216 replacement for the deleted
- **Low-level:** World_GetMapObjectives (+schema fallback), see FetchMapUnits.
- **Cost:** one verb + one pass; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb + one pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::SnapHeroes`

```cpp
inline Query<Snap<CHero>, 32> SnapHeroes(const SnapshotView &snap, const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** heroes of a snapshot as Snap<CHero> (pins at build from the passed
- **Low-level:** one fused pass over snap.cols + PinSnapRow per row.
- **Cost:** one pass over snapshot columns; no allocation.
- **Thread:** game thread (fresh snapshot) or worker (live snapshot).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Free — one pass over snapshot columns; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::SnapUnits`

```cpp
inline Query<Snap<CNPC>, 64> SnapUnits(const SnapshotView &snap, const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** every snapshot row as Snap<CNPC> (pins at build, no live verbs).
- **Low-level:** one fused pass over snap.cols + PinSnapRow per row.
- **Cost:** one pass over snapshot columns; no allocation.
- **Thread:** game thread (fresh snapshot) or worker (live snapshot).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Free — one pass over snapshot columns; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::SnapCreeps`

```cpp
inline Query<Snap<CNPC>, 64> SnapCreeps(const SnapshotView &snap, const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** snapshot creeps as Snap<CNPC> (the snapshot carries no creep lane: the kind pre-filter probes the live world per candidate at build, so build on the game thread; the built query owns Snap pins and is worker-safe to read while the snapshot is alive).
- **Low-level:** one fused pass over snap.cols + live IsCreep tail + PinSnapRow.
- **Cost:** one pass + one small tail; no allocation.
- **Thread:** game thread (build from a fresh snapshot).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one pass + one small tail; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::SnapItems`

```cpp
inline Query<CPhysicalItem, 64> SnapItems(const SnapshotView &snap) noexcept {
```

- **What:** dropped items as values (the snapshot carries no item lanes: this is a game-thread verb fetch with the same uniform entry, not a snapshot read — build it on the game thread via g.SnapItems(snap) and move the built query to the worker; WorkerCtx carries no SnapItems entry (compile guard), but nothing stops a direct free-function call, so never call this from a worker thread).
- **Low-level:** World_GetPhysicalItems into the caller-side array.
- **Cost:** one verb + one pass; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb + one pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::SnapRunes`

```cpp
inline Query<Snap<CRune>, 32> SnapRunes(const SnapshotView &snap) noexcept {
```

- **What:** snapshot runes as Snap<CRune> (the snapshot carries no rune lanes: this is a game-thread verb fetch with the same uniform entry, not a snapshot read — build it on the game thread via g.SnapRunes(snap) and move the built query to the worker; WorkerCtx carries no SnapRunes entry (compile guard), but nothing stops a direct free-function call, so never call this from a worker thread).
- **Low-level:** World_GetRunes + CaptureSnap per row.
- **Cost:** one verb + one pass; no allocation.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb + one pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::SimHeroes`

```cpp
inline Query<Sim<CHero>, 32> SimHeroes(const Branch &branch, const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** heroes of a branch as Sim<CHero> (pins at build).
- **Low-level:** one fused pass over the live SoA view + Branch::OfFrozen per row (the bound view row, no per-element live rescan).
- **Cost:** one pass; no allocation.
- **Thread:** worker pool, inside the branch.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::SimUnits`

```cpp
inline Query<Sim<CNPC>, 64> SimUnits(const Branch &branch, const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** every branch row as Sim<CNPC> (pins at build).
- **Low-level:** one fused pass over the live SoA view + Branch::OfFrozen per row (the bound view row, no per-element live rescan).
- **Cost:** one pass; no allocation.
- **Thread:** worker pool, inside the branch.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one pass; no allocation.
- **Source:** —
- **Since:** —

## `dota::q::SimCreeps`

```cpp
inline Query<Sim<CNPC>, 64> SimCreeps(const Branch &branch, const SpatialGrid *grid = nullptr) noexcept {
```

- **What:** branch creeps as Sim<CNPC> (the snapshot carries no creep lane: the kind pre-filter probes the live world per candidate at build, so build on the game thread; scalar reads afterwards go only through the branch token).
- **Low-level:** one fused pass + live IsCreep tail + Branch::OfFrozen per row (the bound view row, no per-element live rescan).
- **Cost:** one pass + one small tail; no allocation.
- **Thread:** game thread (build); worker pool, inside the branch (reads).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one pass + one small tail; no allocation.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).