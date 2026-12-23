# API: `sdk/include/dota/context.hpp`

## `dota::ctx::Me`

```cpp
inline Live<CHero> Me() noexcept {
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
- **Since:** build 11300839

## `dota::ctx::Me`

```cpp
template <typename HeroT> inline Live<HeroT> Me() noexcept {
```

- **What:** What: local hero narrowed to a generated hero type (heroes::Lion, ...);
- **Low-level:** Low-level: Heroes::GetLocal plus the runtime-name-hash check of As<HeroT>().
- **Cost:** Cost: one verb per call; no allocation, no locks.
- **Thread:** Thread: game thread, any tick phase that may read entities. Thread level: Game Phase: game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** one verb per call; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::Me`

```cpp
template <typename HeroT> Live<HeroT> Me() const noexcept {
```

- **What:** What: local hero narrowed to a generated hero type (heroes::Lion, ...);
- **Low-level:** Low-level: World::Me<HeroT> (Heroes::GetLocal plus the runtime-name-hash check of As<HeroT>()).
- **Cost:** Cost: one verb per call; no allocation, no locks.
- **Thread:** Thread: game thread, any tick phase that may read entities. Thread level: Game Phase: game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** one verb per call; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::Me`

```cpp
Live<CHero> Me() const noexcept {
```

- **What:** What: local hero as Live<CHero>; empty when there is no local hero.
- **Low-level:** Low-level: World::Me() (Heroes::GetLocal).
- **Cost:** Cost: one verb per call; no allocation, no locks.
- **Thread:** Thread: game thread, any tick phase that may read entities. Thread level: Game Phase: game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** one verb per call; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::Now`

```cpp
GameTime Now() const noexcept {
```

- **What:** What: игровое время кадра (стоит на паузе; не смешивать с wall-часами).
- **Low-level:** Low-level: GameRules_GetGameTime.
- **Cost:** Cost: один верб; без аллокаций.
- **Thread:** Thread: game thread. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** один верб; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::TickNo`

```cpp
uint32_t TickNo() const noexcept {
```

- **What:** What: номер текущего серверного тика.
- **Low-level:** Low-level: GameRules_GetTick.
- **Cost:** Cost: один верб; без аллокаций.
- **Thread:** Thread: game thread. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** один верб; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::DayNight`

```cpp
bool DayNight() const noexcept {
```

- **What:** What: true — ночь (включая ночь Night Stalker).
- **Low-level:** Low-level: GameRules::IsNighttime (внутри — IsDaytime +
- **Cost:** Cost: до двух вербов; без аллокаций.
- **Thread:** Thread: game thread. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** до двух вербов; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::Timers`

```cpp
::dota::timers::Timers Timers() const noexcept {
```

- **What:** What: таймеры матча (руны, ночь, Рошан, аванпосты, лотосы, тормент).
- **Low-level:** Low-level: чистый фасад без вербов; вербы — внутри Next<Tag>().
- **Cost:** Cost: нет; без аллокаций.
- **Thread:** Thread: game thread. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** нет; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::Net`

```cpp
::dota::net::NetRef Net() const noexcept {
```

- **What:** What: сеть и задержки как данные (O-22/§24.36): g.Net().OrderLatency(),
- **Low-level:** ордеров вне Match/Test недоступны (см. coff::ModeAllowsOrders). Low-level: stateless net::NetRef, вербы — внутри каждого замера.
- **Cost:** Cost: ноль; без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика (как сам net::NetRef). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика (как сам net::NetRef).
- **Price:** ноль; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::Heroes`

```cpp
::dota::q::Query<Live<CHero>, 32> Heroes(const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** What: live heroes as Live<CHero> (SAM-197 single query engine).
- **Low-level:** Low-level: ::dota::q::Heroes, one fused pass, no allocation.
- **Cost:** Cost: O(1) at build; no locks.
- **Thread:** Thread: game thread, tick-local (do not store the lazy query). Thread level: Game Phase: game thread, tick-local (do not store the lazy query).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick-local (do not store the lazy query).
- **Price:** O(1) at build; no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::Units`

```cpp
::dota::q::Query<Live<CNPC>, 64> Units(const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** What: live units as Live<CNPC> (every SoA row: heroes, creeps, NPCs).
- **Low-level:** Low-level: ::dota::q::Units, one fused pass, no allocation.
- **Cost:** Cost: O(1) at build; no locks.
- **Thread:** Thread: game thread, tick-local (do not store the lazy query). Thread level: Game Phase: game thread, tick-local (do not store the lazy query).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick-local (do not store the lazy query).
- **Price:** O(1) at build; no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::Creeps`

```cpp
::dota::q::Query<Live<CNPC>, 64> Creeps(const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** What: live creeps as Live<CNPC>.
- **Low-level:** Low-level: ::dota::q::Creeps, one fused pass plus a kind tail.
- **Cost:** Cost: O(1) at build; no locks.
- **Thread:** Thread: game thread, tick-local (do not store the lazy query). Thread level: Game Phase: game thread, tick-local (do not store the lazy query).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick-local (do not store the lazy query).
- **Price:** O(1) at build; no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::Items`

```cpp
::dota::q::Query<CPhysicalItem, 64> Items() const noexcept {
```

- **What:** What: dropped items as values.
- **Low-level:** Low-level: ::dota::q::Items, verb-fetched, no allocation.
- **Cost:** Cost: one verb; no locks.
- **Thread:** Thread: game thread. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one verb; no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::Runes`

```cpp
::dota::q::Query<Live<CRune>, 32> Runes() const noexcept {
```

- **What:** What: live runes as Live<CRune>.
- **Low-level:** Low-level: ::dota::q::Runes, verb-fetched, no allocation.
- **Cost:** Cost: one verb; no locks.
- **Thread:** Thread: game thread. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one verb; no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::SnapHeroes`

```cpp
::dota::q::Query<Snap<CHero>, 32> SnapHeroes(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** What: snapshot heroes as Snap<CHero> (pins at build, worker-safe after).
- **Low-level:** Low-level: ::dota::q::SnapHeroes, one fused pass over snap.cols.
- **Cost:** Cost: one pass; no locks.
- **Thread:** Thread: game thread (build from a fresh snapshot). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one pass; no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::SnapUnits`

```cpp
::dota::q::Query<Snap<CNPC>, 64> SnapUnits(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** What: snapshot units as Snap<CNPC>.
- **Low-level:** Low-level: ::dota::q::SnapUnits, one fused pass over snap.cols.
- **Cost:** Cost: one pass; no locks.
- **Thread:** Thread: game thread (build from a fresh snapshot). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one pass; no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::SnapCreeps`

```cpp
::dota::q::Query<Snap<CNPC>, 64> SnapCreeps(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** What: snapshot creeps as Snap<CNPC> (the snapshot carries no creep
- **Low-level:** Low-level: ::dota::q::SnapCreeps, one fused pass plus a live kind tail.
- **Cost:** Cost: one pass; no locks.
- **Thread:** Thread: game thread (build from a fresh snapshot). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one pass; no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::SnapItems`

```cpp
::dota::q::Query<CPhysicalItem, 64> SnapItems(const SnapshotView& snap) const noexcept {
```

- **What:** What: snapshot items as values.
- **Low-level:** Low-level: ::dota::q::SnapItems, verb-fetched, no allocation.
- **Cost:** Cost: one verb; no locks.
- **Thread:** Thread: game thread. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one verb; no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::SnapRunes`

```cpp
::dota::q::Query<Snap<CRune>, 32> SnapRunes(const SnapshotView& snap) const noexcept {
```

- **What:** What: snapshot runes as Snap<CRune>.
- **Low-level:** Low-level: ::dota::q::SnapRunes, verb-fetched list pinned at build.
- **Cost:** Cost: one verb; no locks.
- **Thread:** Thread: game thread. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one verb; no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::Orders`

```cpp
GameOrders Orders() const noexcept;
```

- **What:** What: game-level order verbs bound to this context (the only callable
- **Low-level:** Low-level: ctx::Orders free functions below, dropped when moved-from.
- **Cost:** Cost: no allocation, no locks; one verb batch per call at most.
- **Thread:** Thread: game thread only. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** no allocation, no locks; one verb batch per call at most.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::Next`

```cpp
template <typename Ev> requires HasMemberKEvent<Ev> NextEvent Next(float timeout_sec = 5.0f) const noexcept {
```

- **What:** What: wait for the next event of type Ev (`co_await g.Next<ev::Death>()`
- **Low-level:** Low-level: NextEvent over the Events ring (seq-cursor ListenSince).
- **Cost:** Cost: ноль до постановки; опрос каждый тик пока нет события.
- **Thread:** Thread: постановка — игровой тик внутри Task. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** постановка — игровой тик внутри Task.
- **Price:** ноль до постановки; опрос каждый тик пока нет события.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameCtx::Rec`

```cpp
RecRef Rec() const noexcept { return RecRef{}; }
```

- **What:** What: рекордер решений этого контекста (plan_v3 A-19):
- **Low-level:** Low-level: stateless RecRef над FlightRecorder, без вербов при создании.
- **Cost:** Cost: ноль.
- **Thread:** Thread: game thread only. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::HookCtx::Cancel`

```cpp
void Cancel() noexcept {
```

- **What:** What: cancel the intercepted call (the hook returns Flow::Consume).
- **Low-level:** What: cancel the intercepted call (the hook returns Flow::Consume). Low-level: records the decision; no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: engine hook thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::HookCtx::Allow`

```cpp
void Allow() noexcept {
```

- **What:** What: let the intercepted call through (the hook returns Flow::Continue).
- **Low-level:** What: let the intercepted call through (the hook returns Flow::Continue). Low-level: records the decision; no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: engine hook thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::HookCtx::Decision`

```cpp
Flow Decision() const noexcept {
```

- **What:** What: the recorded hook decision for the hook callback to return.
- **Low-level:** Low-level: reads handle state; no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: engine hook thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::HookCtx::Orders`

```cpp
template <typename... A> void Orders(A&&...) const {
```

- **What:** What: compile guard: Orders() is Game-only, so any call from HookCtx
- **Low-level:** Low-level: static_assert on instantiation; no code is generated.
- **Cost:** Cost: compile time only.
- **Thread:** Thread: any (rejected everywhere). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::DrawCtx::Orders`

```cpp
template <typename... A> void Orders(A&&...) const {
```

- **What:** What: compile guard: Orders() is Game-only, so any call from DrawCtx
- **Low-level:** Low-level: static_assert on instantiation; no code is generated.
- **Cost:** Cost: compile time only.
- **Thread:** Thread: any (rejected everywhere). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::WorkerCtx::Orders`

```cpp
template <typename... A> void Orders(A&&...) const {
```

- **What:** What: compile guard: Orders() is Game-only, so any call from WorkerCtx
- **Low-level:** Low-level: static_assert on instantiation; no code is generated.
- **Cost:** Cost: compile time only.
- **Thread:** Thread: any (rejected everywhere). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::WorkerCtx::SnapHeroes`

```cpp
::dota::q::Query<Snap<CHero>, 32> SnapHeroes(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** What: snapshot heroes as Snap<CHero> (SAM-197: the worker carries Snap
- **Low-level:** Low-level: ::dota::q::SnapHeroes, one fused pass over snap.cols.
- **Cost:** Cost: one pass; no locks.
- **Thread:** queries only; live world reads stay on the game thread). Thread: worker pool threads (build from a live snapshot). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one pass; no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::WorkerCtx::SnapUnits`

```cpp
::dota::q::Query<Snap<CNPC>, 64> SnapUnits(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** What: snapshot units as Snap<CNPC>.
- **Low-level:** Low-level: ::dota::q::SnapUnits, one fused pass over snap.cols.
- **Cost:** Cost: one pass; no locks.
- **Thread:** Thread: worker pool threads (build from a live snapshot). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one pass; no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::WorkerCtx::SnapCreeps`

```cpp
::dota::q::Query<Snap<CNPC>, 64> SnapCreeps(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** What: snapshot creeps as Snap<CNPC> (the snapshot carries no creep
- **Low-level:** Low-level: ::dota::q::SnapCreeps, one fused pass plus a kind tail.
- **Cost:** Cost: one pass; no locks.
- **Thread:** the game thread via g.SnapCreeps(snap) and move the built query here; Thread: game thread (build from a fresh snapshot). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one pass; no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::WorkerCtx::SnapItems`

```cpp
template <typename... A> void SnapItems(A&&...) const {
```

- **What:** What: compile guard: item/rune lists are game-thread verb fetches (the
- **Low-level:** Low-level: static_assert on instantiation; no code is generated.
- **Cost:** Cost: compile time only.
- **Thread:** What: compile guard: item/rune lists are game-thread verb fetches (the Thread: any (rejected everywhere). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::WorkerCtx::SnapRunes`

```cpp
template <typename... A> void SnapRunes(A&&...) const {
```

- **What:** What: compile guard (see SnapItems above: rune lists are game-thread
- **Low-level:** Low-level: static_assert on instantiation; no code is generated.
- **Cost:** Cost: compile time only.
- **Thread:** What: compile guard (see SnapItems above: rune lists are game-thread Thread: any (rejected everywhere). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::WorkerCtx::Heroes`

```cpp
template <typename... A> void Heroes(A&&...) const {
```

- **What:** What: compile guard: the worker carries Snap queries only, so any live
- **Low-level:** Low-level: static_assert on instantiation; no code is generated.
- **Cost:** Cost: compile time only.
- **Thread:** Thread: any (rejected everywhere). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::WorkerCtx::Units`

```cpp
template <typename... A> void Units(A&&...) const {
```

- **What:** What: compile guard (see Heroes above).
- **Low-level:** Low-level: static_assert on instantiation; no code is generated.
- **Cost:** Cost: compile time only.
- **Thread:** Thread: any (rejected everywhere). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::WorkerCtx::Creeps`

```cpp
template <typename... A> void Creeps(A&&...) const {
```

- **What:** What: compile guard (see Heroes above).
- **Low-level:** Low-level: static_assert on instantiation; no code is generated.
- **Cost:** Cost: compile time only.
- **Thread:** Thread: any (rejected everywhere). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::WorkerCtx::Items`

```cpp
template <typename... A> void Items(A&&...) const {
```

- **What:** What: compile guard (see Heroes above).
- **Low-level:** Low-level: static_assert on instantiation; no code is generated.
- **Cost:** Cost: compile time only.
- **Thread:** Thread: any (rejected everywhere). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::WorkerCtx::Runes`

```cpp
template <typename... A> void Runes(A&&...) const {
```

- **What:** What: compile guard (see Heroes above).
- **Low-level:** Low-level: static_assert on instantiation; no code is generated.
- **Cost:** Cost: compile time only.
- **Thread:** Thread: any (rejected everywhere). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::WorkerCtx::SimHeroes`

```cpp
template <typename... A> void SimHeroes(A&&...) const {
```

- **What:** What: compile guard (see Heroes above).
- **Low-level:** Low-level: static_assert on instantiation; no code is generated.
- **Cost:** Cost: compile time only.
- **Thread:** Thread: any (rejected everywhere). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::WorkerCtx::SimUnits`

```cpp
template <typename... A> void SimUnits(A&&...) const {
```

- **What:** What: compile guard (see Heroes above).
- **Low-level:** Low-level: static_assert on instantiation; no code is generated.
- **Cost:** Cost: compile time only.
- **Thread:** Thread: any (rejected everywhere). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::WorkerCtx::SimCreeps`

```cpp
template <typename... A> void SimCreeps(A&&...) const {
```

- **What:** What: compile guard (see Heroes above).
- **Low-level:** Low-level: static_assert on instantiation; no code is generated.
- **Cost:** Cost: compile time only.
- **Thread:** Thread: any (rejected everywhere). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::WorkerCtx::SimRunes`

```cpp
template <typename... A> void SimRunes(A&&...) const {
```

- **What:** What: compile guard (see Heroes above).
- **Low-level:** Low-level: static_assert on instantiation; no code is generated.
- **Cost:** Cost: compile time only.
- **Thread:** Thread: any (rejected everywhere). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::IdleCtx::Orders`

```cpp
template <typename... A> void Orders(A&&...) const {
```

- **What:** What: compile guard: Orders() is Game-only, so any call from IdleCtx
- **Low-level:** Low-level: static_assert on instantiation; no code is generated.
- **Cost:** Cost: compile time only.
- **Thread:** Thread: any (rejected everywhere). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::InitCtx::Orders`

```cpp
template <typename... A> void Orders(A&&...) const {
```

- **What:** What: compile guard: Orders() is Game-only, so any call from InitCtx
- **Low-level:** Low-level: static_assert on instantiation; no code is generated.
- **Cost:** Cost: compile time only.
- **Thread:** Thread: any (rejected everywhere). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::TempestDouble`

```cpp
inline Live<CHero> TempestDouble() noexcept {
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
- **Since:** build 11300839

## `dota::ctx::Player`

```cpp
inline CPlayer Player() noexcept {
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
- **Since:** build 11300839

## `dota::ctx::Courier`

```cpp
inline Live<CCourier> Courier() noexcept {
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
- **Since:** build 11300839

## `dota::ctx::InGame`

```cpp
inline bool InGame() noexcept {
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
- **Since:** build 11300839

## `dota::ctx::Time`

```cpp
inline float Time() noexcept {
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
- **Since:** build 11300839

## `dota::ctx::DotaTime`

```cpp
inline float DotaTime(bool pregame = false, bool negative = false) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::Ping`

```cpp
inline float Ping() noexcept {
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
- **Since:** build 11300839

## `dota::ctx::HalfPing`

```cpp
inline float HalfPing() noexcept {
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
- **Since:** build 11300839

## `dota::ctx::IsDaytime`

```cpp
inline bool IsDaytime() noexcept {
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
- **Since:** build 11300839

## `dota::ctx::Enemies`

```cpp
inline fn::Vec<Live<CHero>, 32> Enemies() noexcept {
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
- **Since:** build 11300839

## `dota::ctx::EnemiesAll`

```cpp
inline fn::Vec<Live<CHero>, 32> EnemiesAll() noexcept {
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
- **Since:** build 11300839

## `dota::ctx::EnemiesInRadius`

```cpp
inline fn::Vec<Live<CHero>, 32> EnemiesInRadius(Distance radius, Vector center) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::EnemiesInRadius`

```cpp
inline fn::Vec<Live<CHero>, 32> EnemiesInRadius(Distance radius) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::Allies`

```cpp
inline fn::Vec<Live<CHero>, 32> Allies() noexcept {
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
- **Since:** build 11300839

## `dota::ctx::AlliesInRadius`

```cpp
inline fn::Vec<Live<CHero>, 32> AlliesInRadius(Distance radius, Vector center) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::AlliesInRadius`

```cpp
inline fn::Vec<Live<CHero>, 32> AlliesInRadius(Distance radius) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::CreepsInRadius`

```cpp
inline fn::Vec<Live<CNPC>, 64> CreepsInRadius(Distance radius, Vector center) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::CreepsInRadius`

```cpp
inline fn::Vec<Live<CNPC>, 64> CreepsInRadius(Distance radius) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::EnemyCreepsInRadius`

```cpp
inline fn::Vec<Live<CNPC>, 64> EnemyCreepsInRadius(Distance radius) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::AllyCreepsInRadius`

```cpp
inline fn::Vec<Live<CNPC>, 64> AllyCreepsInRadius(Distance radius) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::IncomingProjectiles`

```cpp
inline fn::Vec<Live<CProjectile>, 64> IncomingProjectiles(CEntity target) noexcept {
```

- **What:** What: incoming tracking projectiles on a unit as Live handles.
- **Low-level:** Low-level: Projectiles::IncomingToStream (up to 64 of the 128-entry scan
- **Cost:** Cost: one verb batch + one Vec; no allocation, no locks.
- **Thread:** Thread: game thread, any tick phase that may read projectiles. Thread level: Game Phase: game thread, any tick phase that may read projectiles.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read projectiles.
- **Price:** one verb batch + one Vec; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::SelectTarget`

```cpp
inline Live<CHero> SelectTarget( Distance range, combat::TargetPriority prio = combat::TargetPriority::LowestEffectiveHp) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::Orders::Submit`

```cpp
template <typename Ctx> inline bool Submit( const Ctx& ctx, const OrderEvent& ev, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, uint32_t ttl_ms = ::dota::detail::kDefaultOrderTtlMs) noexcept {
```

- **What:** What: submit a composed order event from an owning execution context.
- **Low-level:** Low-level: Order_Submit verb; the caller's level is checked against the
- **Cost:** Cost: one verb; no allocation, no locks.
- **Thread:** Thread: game side only (GameCtx; HookCtx where the hook re-enters). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one verb; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::Orders::MoveTo`

```cpp
inline bool MoveTo( Vector pos, Enum::OrderPriority prio = Enum::OrderPriority::Move, bool queue = false) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::Orders::AttackMove`

```cpp
inline bool AttackMove(Vector pos, bool queue = false) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::Orders::Attack`

```cpp
inline bool Attack( const CNPC& target, Enum::OrderPriority prio = Enum::OrderPriority::Patrol, bool queue = false) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::Orders::Hold`

```cpp
inline bool Hold(Enum::OrderPriority prio = Enum::OrderPriority::Hold, bool queue = false) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::Orders::CastNoTarget`

```cpp
inline bool CastNoTarget( const CAbility& ab, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::Orders::CastPosition`

```cpp
inline bool CastPosition( const CAbility& ab, Vector pos, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::Orders::CastTarget`

```cpp
inline bool CastTarget( const CAbility& ab, const CNPC& target, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::Orders::CastSmart`

```cpp
inline bool CastSmart( const CAbility& ab, const CNPC& target, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) noexcept {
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
- **Since:** build 11300839

## `dota::ctx::GameOrders::Live`

```cpp
bool Live() const noexcept { return gen_ != nullptr && *gen_ != detail::kMovedGen; }
```

- **What:** What: whether this view still belongs to a live context.
- **Low-level:** Low-level: borrowed generation compare; no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameOrders::Submit`

```cpp
bool Submit( const OrderEvent& ev, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, uint32_t ttl_ms = ::dota::detail::kDefaultOrderTtlMs) const noexcept {
```

- **What:** What: submit a composed order event.
- **Low-level:** Low-level: Orders::Submit, dropped with [SAM187-B21] when moved-from.
- **Cost:** Cost: one verb; no allocation, no locks.
- **Thread:** Thread: game thread only. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one verb; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameOrders::MoveTo`

```cpp
bool MoveTo( Vector pos, Enum::OrderPriority prio = Enum::OrderPriority::Move, bool queue = false) const noexcept {
```

- **What:** What: order the local hero to move to a point.
- **Low-level:** Low-level: Orders::MoveTo, dropped with [SAM187-B21] when moved-from.
- **Cost:** Cost: one verb batch; no allocation, no locks.
- **Thread:** Thread: game thread only. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one verb batch; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameOrders::AttackMove`

```cpp
bool AttackMove(Vector pos, bool queue = false) const noexcept {
```

- **What:** What: order the local hero to attack-move to a point.
- **Low-level:** Low-level: Orders::AttackMove, dropped with [SAM187-B21] when moved-from.
- **Cost:** Cost: one verb batch; no allocation, no locks.
- **Thread:** Thread: game thread only. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one verb batch; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameOrders::Attack`

```cpp
bool Attack( const CNPC& target, Enum::OrderPriority prio = Enum::OrderPriority::Patrol, bool queue = false) const noexcept {
```

- **What:** What: order the local hero to attack a target.
- **Low-level:** Low-level: Orders::Attack, dropped with [SAM187-B21] when moved-from.
- **Cost:** Cost: one verb batch; no allocation, no locks.
- **Thread:** Thread: game thread only. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one verb batch; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameOrders::Hold`

```cpp
bool Hold(Enum::OrderPriority prio = Enum::OrderPriority::Hold, bool queue = false) const noexcept {
```

- **What:** What: order the local hero to hold position.
- **Low-level:** Low-level: Orders::Hold, dropped with [SAM187-B21] when moved-from.
- **Cost:** Cost: one verb batch; no allocation, no locks.
- **Thread:** Thread: game thread only. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one verb batch; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameOrders::CastNoTarget`

```cpp
bool CastNoTarget( const CAbility& ab, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) const noexcept {
```

- **What:** What: cast a no-target ability with the local hero.
- **Low-level:** Low-level: Orders::CastNoTarget, dropped with [SAM187-B21] when moved-from.
- **Cost:** Cost: one verb batch; no allocation, no locks.
- **Thread:** Thread: game thread only. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one verb batch; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameOrders::CastPosition`

```cpp
bool CastPosition( const CAbility& ab, Vector pos, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) const noexcept {
```

- **What:** What: cast a point-target ability with the local hero.
- **Low-level:** Low-level: Orders::CastPosition, dropped with [SAM187-B21] when moved-from.
- **Cost:** Cost: one verb batch; no allocation, no locks.
- **Thread:** Thread: game thread only. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one verb batch; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameOrders::CastTarget`

```cpp
bool CastTarget( const CAbility& ab, const CNPC& target, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) const noexcept {
```

- **What:** What: cast a unit-target ability with the local hero.
- **Low-level:** Low-level: Orders::CastTarget, dropped with [SAM187-B21] when moved-from.
- **Cost:** Cost: one verb batch; no allocation, no locks.
- **Thread:** Thread: game thread only. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one verb batch; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::GameOrders::CastSmart`

```cpp
bool CastSmart( const CAbility& ab, const CNPC& target, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) const noexcept {
```

- **What:** What: cast an ability picking the targeting mode from its behavior.
- **Low-level:** Low-level: Orders::CastSmart, dropped with [SAM187-B21] when moved-from.
- **Cost:** Cost: one verb batch; no allocation, no locks.
- **Thread:** Thread: game thread only. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one verb batch; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ctx::Orders`

```cpp
inline GameOrders GameCtx::Orders() const noexcept {
```

- **What:** What: game-level order verbs bound to this context (the only callable
- **Low-level:** Low-level: ctx::Orders free functions above, dropped when moved-from.
- **Cost:** Cost: no allocation, no locks; one verb batch per call at most.
- **Thread:** Thread: game thread only. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** no allocation, no locks; one verb batch per call at most.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).