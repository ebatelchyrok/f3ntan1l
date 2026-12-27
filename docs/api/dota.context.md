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
- **Since:** —

## `dota::ctx::Me`

```cpp
template <typename HeroT> inline Live<HeroT> Me() noexcept {
```

- **What:** local hero narrowed to a generated hero type (heroes::Lion, ...); empty Live when there is no local hero or you are on another hero.
- **Low-level:** Heroes::GetLocal plus the runtime-name-hash check of As<HeroT>().
- **Cost:** one verb per call; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — one verb per call; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::Me`

```cpp
template <typename HeroT> Live<HeroT> Me() const noexcept {
```

- **What:** local hero narrowed to a generated hero type (heroes::Lion, ...); empty Live when there is no local hero or you are on another hero.
- **Low-level:** Heroes::GetLocal plus the runtime-name-hash check of As<HeroT>().
- **Cost:** one verb per call; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — one verb per call; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::Me`

```cpp
Live<CHero> Me() const noexcept {
```

- **What:** local hero as Live<CHero>; empty when there is no local hero.
- **Low-level:** World::Me() (Heroes::GetLocal).
- **Cost:** one verb per call; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — one verb per call; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::Now`

```cpp
GameTime Now() const noexcept {
```

- **What:** игровое время кадра (стоит на паузе; не смешивать с wall-часами).
- **Low-level:** GameRules_GetGameTime.
- **Cost:** один верб; без аллокаций.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один верб; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::TickNo`

```cpp
uint32_t TickNo() const noexcept {
```

- **What:** номер текущего серверного тика.
- **Low-level:** GameRules_GetTick.
- **Cost:** один верб; без аллокаций.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один верб; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::DayNight`

```cpp
bool DayNight() const noexcept {
```

- **What:** true — ночь (включая ночь Night Stalker).
- **Low-level:** GameRules::IsNighttime (внутри — IsDaytime + IsNightstalkerNight).
- **Cost:** до двух вербов; без аллокаций.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — до двух вербов; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::Timers`

```cpp
::dota::timers::Timers Timers() const noexcept {
```

- **What:** таймеры матча (руны, ночь, Рошан, аванпосты, лотосы, тормент).
- **Low-level:** чистый фасад без вербов; вербы — внутри Next<Tag>().
- **Cost:** нет; без аллокаций.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — нет; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::Net`

```cpp
::dota::net::NetRef Net() const noexcept {
```

- **What:** сеть и задержки как данные (O-22/§24.36): g.Net().OrderLatency(), g.Net().Ping(), g.Net().TickRate() — Estimate с доверием; глаголы ордеров вне Match/Test недоступны (см. coff::ModeAllowsOrders).
- **Low-level:** stateless net::NetRef, вербы — внутри каждого замера.
- **Cost:** ноль; без аллокаций.
- **Thread:** любой поток, любая фаза тика (как сам net::NetRef).
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика (как сам net::NetRef).
- **Price:** Cheap — ноль; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::Heroes`

```cpp
::dota::q::Query<Live<CHero>, 32> Heroes(const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** live heroes as Live<CHero> (SAM-197 single query engine).
- **Low-level:** ::dota::q::Heroes, one fused pass, no allocation.
- **Cost:** O(1) at build; no locks.
- **Thread:** game thread, tick-local (do not store the lazy query).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick-local (do not store the lazy query).
- **Price:** Cheap — O(1) at build; no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::Units`

```cpp
::dota::q::Query<Live<CNPC>, 64> Units(const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** live units as Live<CNPC> (every SoA row: heroes, creeps, NPCs).
- **Low-level:** ::dota::q::Units, one fused pass, no allocation.
- **Cost:** O(1) at build; no locks.
- **Thread:** game thread, tick-local (do not store the lazy query).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick-local (do not store the lazy query).
- **Price:** Cheap — O(1) at build; no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::Creeps`

```cpp
::dota::q::Query<Live<CNPC>, 64> Creeps(const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** live creeps as Live<CNPC>.
- **Low-level:** ::dota::q::Creeps, one fused pass plus a kind tail.
- **Cost:** O(1) at build; no locks.
- **Thread:** game thread, tick-local (do not store the lazy query).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick-local (do not store the lazy query).
- **Price:** Cheap — O(1) at build; no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::Items`

```cpp
::dota::q::Query<CPhysicalItem, 64> Items() const noexcept {
```

- **What:** dropped items as values.
- **Low-level:** ::dota::q::Items, verb-fetched, no allocation.
- **Cost:** one verb; no locks.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb; no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::Runes`

```cpp
::dota::q::Query<Live<CRune>, 32> Runes() const noexcept {
```

- **What:** live runes as Live<CRune>.
- **Low-level:** ::dota::q::Runes, verb-fetched, no allocation.
- **Cost:** one verb; no locks.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb; no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::SnapHeroes`

```cpp
::dota::q::Query<Snap<CHero>, 32> SnapHeroes(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** snapshot heroes as Snap<CHero> (pins at build, worker-safe after).
- **Low-level:** ::dota::q::SnapHeroes, one fused pass over snap.cols.
- **Cost:** one pass; no locks.
- **Thread:** game thread (build from a fresh snapshot).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one pass; no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::SnapUnits`

```cpp
::dota::q::Query<Snap<CNPC>, 64> SnapUnits(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** snapshot units as Snap<CNPC>.
- **Low-level:** ::dota::q::SnapUnits, one fused pass over snap.cols.
- **Cost:** one pass; no locks.
- **Thread:** game thread (build from a fresh snapshot).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one pass; no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::SnapCreeps`

```cpp
::dota::q::Query<Snap<CNPC>, 64> SnapCreeps(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** snapshot creeps as Snap<CNPC> (the snapshot carries no creep
- **Low-level:** ::dota::q::SnapCreeps, one fused pass plus a live kind tail.
- **Cost:** one pass; no locks.
- **Thread:** game thread (build from a fresh snapshot).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one pass; no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::SnapItems`

```cpp
::dota::q::Query<CPhysicalItem, 64> SnapItems(const SnapshotView& snap) const noexcept {
```

- **What:** snapshot items as values.
- **Low-level:** ::dota::q::SnapItems, verb-fetched, no allocation.
- **Cost:** one verb; no locks.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb; no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::SnapRunes`

```cpp
::dota::q::Query<Snap<CRune>, 32> SnapRunes(const SnapshotView& snap) const noexcept {
```

- **What:** snapshot runes as Snap<CRune>.
- **Low-level:** ::dota::q::SnapRunes, verb-fetched list pinned at build.
- **Cost:** one verb; no locks.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb; no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::Orders`

```cpp
GameOrders Orders() const noexcept;
```

- **What:** game-level order verbs bound to this context (the only callable Orders() in the six levels; every other level fails with [SAM114-E45]).
- **Low-level:** ctx::Orders free functions below, dropped when moved-from.
- **Cost:** no allocation, no locks; one verb batch per call at most.
- **Thread:** game thread only.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; one verb batch per call at most.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::Next`

```cpp
template <typename Ev> requires HasMemberKEvent<Ev> NextEvent Next(float timeout_sec = 5.0f) const noexcept {
```

- **What:** wait for the next event of type Ev (`co_await g.Next<ev::Death>()`
- **Low-level:** NextEvent over the Events ring (seq-cursor ListenSince).
- **Cost:** ноль до постановки; опрос каждый тик пока нет события.
- **Thread:** постановка — игровой тик внутри Task.
- **Unit:** —
- **Thread level:** Game
- **Phase:** постановка — игровой тик внутри Task.
- **Price:** ноль до постановки; опрос каждый тик пока нет события.
- **Source:** —
- **Since:** —

## `dota::ctx::GameCtx::Rec`

```cpp
RecRef Rec() const noexcept { return RecRef{}; }
```

- **What:** рекордер решений этого контекста (plan_v3 A-19): g.Rec().Decision<"name">(me, pos, ..., chain).
- **Low-level:** stateless RecRef над FlightRecorder, без вербов при создании.
- **Cost:** ноль.
- **Thread:** game thread only.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::ctx::HookCtx::Cancel`

```cpp
void Cancel() noexcept {
```

- **What:** cancel the intercepted call (the hook returns Flow::Consume).
- **Low-level:** records the decision; no verbs.
- **Cost:** none.
- **Thread:** engine hook thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::ctx::HookCtx::Allow`

```cpp
void Allow() noexcept {
```

- **What:** let the intercepted call through (the hook returns Flow::Continue).
- **Low-level:** records the decision; no verbs.
- **Cost:** none.
- **Thread:** engine hook thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::ctx::HookCtx::Decision`

```cpp
Flow Decision() const noexcept {
```

- **What:** the recorded hook decision for the hook callback to return.
- **Low-level:** reads handle state; no verbs.
- **Cost:** none.
- **Thread:** engine hook thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::ctx::HookCtx::Orders`

```cpp
template <typename... A> void Orders(A&&...) const {
```

- **What:** compile guard: Orders() is Game-only, so any call from HookCtx fails here naming the verb and the way out (no callable Orders exists).
- **Low-level:** static_assert on instantiation; no code is generated.
- **Cost:** compile time only.
- **Thread:** any (rejected everywhere).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `dota::ctx::DrawCtx::Orders`

```cpp
template <typename... A> void Orders(A&&...) const {
```

- **What:** compile guard: Orders() is Game-only, so any call from DrawCtx fails here naming the verb and the way out (no callable Orders exists).
- **Low-level:** static_assert on instantiation; no code is generated.
- **Cost:** compile time only.
- **Thread:** any (rejected everywhere).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `dota::ctx::WorkerCtx::Orders`

```cpp
template <typename... A> void Orders(A&&...) const {
```

- **What:** compile guard: Orders() is Game-only, so any call from WorkerCtx fails here naming the verb and the way out (no callable Orders exists).
- **Low-level:** static_assert on instantiation; no code is generated.
- **Cost:** compile time only.
- **Thread:** any (rejected everywhere).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `dota::ctx::WorkerCtx::SnapHeroes`

```cpp
::dota::q::Query<Snap<CHero>, 32> SnapHeroes(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** snapshot heroes as Snap<CHero> (SAM-197: the worker carries Snap queries only; live world reads stay on the game thread).
- **Low-level:** ::dota::q::SnapHeroes, one fused pass over snap.cols.
- **Cost:** one pass; no locks.
- **Thread:** worker pool threads (build from a live snapshot).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one pass; no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::WorkerCtx::SnapUnits`

```cpp
::dota::q::Query<Snap<CNPC>, 64> SnapUnits(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** snapshot units as Snap<CNPC>.
- **Low-level:** ::dota::q::SnapUnits, one fused pass over snap.cols.
- **Cost:** one pass; no locks.
- **Thread:** worker pool threads (build from a live snapshot).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one pass; no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::WorkerCtx::SnapCreeps`

```cpp
::dota::q::Query<Snap<CNPC>, 64> SnapCreeps(const SnapshotView& snap, const SpatialGrid* grid = nullptr) const noexcept {
```

- **What:** snapshot creeps as Snap<CNPC> (the snapshot carries no creep
- **Low-level:** ::dota::q::SnapCreeps, one fused pass plus a kind tail.
- **Cost:** one pass; no locks.
- **Thread:** game thread (build from a fresh snapshot).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one pass; no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::WorkerCtx::SnapItems`

```cpp
template <typename... A> void SnapItems(A&&...) const {
```

- **What:** compile guard: item/rune lists are game-thread verb fetches (the snapshot carries no item/rune lanes), so the worker rejects them here.
- **Low-level:** static_assert on instantiation; no code is generated.
- **Cost:** compile time only.
- **Thread:** any (rejected everywhere).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `dota::ctx::WorkerCtx::SnapRunes`

```cpp
template <typename... A> void SnapRunes(A&&...) const {
```

- **What:** compile guard (see SnapItems above: rune lists are game-thread verb fetches too).
- **Low-level:** static_assert on instantiation; no code is generated.
- **Cost:** compile time only.
- **Thread:** any (rejected everywhere).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `dota::ctx::WorkerCtx::Heroes`

```cpp
template <typename... A> void Heroes(A&&...) const {
```

- **What:** compile guard: the worker carries Snap queries only, so any live or branch entry fails here naming the way out.
- **Low-level:** static_assert on instantiation; no code is generated.
- **Cost:** compile time only.
- **Thread:** any (rejected everywhere).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `dota::ctx::WorkerCtx::Units`

```cpp
template <typename... A> void Units(A&&...) const {
```

- **What:** compile guard (see Heroes above).
- **Low-level:** static_assert on instantiation; no code is generated.
- **Cost:** compile time only.
- **Thread:** any (rejected everywhere).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `dota::ctx::WorkerCtx::Creeps`

```cpp
template <typename... A> void Creeps(A&&...) const {
```

- **What:** compile guard (see Heroes above).
- **Low-level:** static_assert on instantiation; no code is generated.
- **Cost:** compile time only.
- **Thread:** any (rejected everywhere).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `dota::ctx::WorkerCtx::Items`

```cpp
template <typename... A> void Items(A&&...) const {
```

- **What:** compile guard (see Heroes above).
- **Low-level:** static_assert on instantiation; no code is generated.
- **Cost:** compile time only.
- **Thread:** any (rejected everywhere).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `dota::ctx::WorkerCtx::Runes`

```cpp
template <typename... A> void Runes(A&&...) const {
```

- **What:** compile guard (see Heroes above).
- **Low-level:** static_assert on instantiation; no code is generated.
- **Cost:** compile time only.
- **Thread:** any (rejected everywhere).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `dota::ctx::WorkerCtx::SimHeroes`

```cpp
template <typename... A> void SimHeroes(A&&...) const {
```

- **What:** compile guard (see Heroes above).
- **Low-level:** static_assert on instantiation; no code is generated.
- **Cost:** compile time only.
- **Thread:** any (rejected everywhere).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `dota::ctx::WorkerCtx::SimUnits`

```cpp
template <typename... A> void SimUnits(A&&...) const {
```

- **What:** compile guard (see Heroes above).
- **Low-level:** static_assert on instantiation; no code is generated.
- **Cost:** compile time only.
- **Thread:** any (rejected everywhere).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `dota::ctx::WorkerCtx::SimCreeps`

```cpp
template <typename... A> void SimCreeps(A&&...) const {
```

- **What:** compile guard (see Heroes above).
- **Low-level:** static_assert on instantiation; no code is generated.
- **Cost:** compile time only.
- **Thread:** any (rejected everywhere).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `dota::ctx::WorkerCtx::SimRunes`

```cpp
template <typename... A> void SimRunes(A&&...) const {
```

- **What:** compile guard (see Heroes above).
- **Low-level:** static_assert on instantiation; no code is generated.
- **Cost:** compile time only.
- **Thread:** any (rejected everywhere).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `dota::ctx::IdleCtx::Orders`

```cpp
template <typename... A> void Orders(A&&...) const {
```

- **What:** compile guard: Orders() is Game-only, so any call from IdleCtx fails here naming the verb and the way out (no callable Orders exists).
- **Low-level:** static_assert on instantiation; no code is generated.
- **Cost:** compile time only.
- **Thread:** any (rejected everywhere).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

## `dota::ctx::InitCtx::Orders`

```cpp
template <typename... A> void Orders(A&&...) const {
```

- **What:** compile guard: Orders() is Game-only, so any call from InitCtx fails here naming the verb and the way out (no callable Orders exists).
- **Low-level:** static_assert on instantiation; no code is generated.
- **Cost:** compile time only.
- **Thread:** any (rejected everywhere).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only.
- **Source:** —
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

## `dota::ctx::IncomingProjectiles`

```cpp
inline fn::Vec<Live<CProjectile>, 64> IncomingProjectiles(CEntity target) noexcept {
```

- **What:** incoming tracking projectiles on a unit as Live handles.
- **Low-level:** Projectiles::IncomingToStream (up to 64 of the 128-entry scan window that IsLive also reads, so every produced handle starts in-window).
- **Cost:** one verb batch + one Vec; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read projectiles.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read projectiles.
- **Price:** Cheap — one verb batch + one Vec; no allocation, no locks.
- **Source:** —
- **Since:** —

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
- **Since:** —

## `dota::ctx::Orders::Submit`

```cpp
template <typename Ctx> inline bool Submit( const Ctx& ctx, const OrderEvent& ev, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, uint32_t ttl_ms = ::dota::detail::kDefaultOrderTtlMs) noexcept {
```

- **What:** submit a composed order event from an owning execution context.
- **Low-level:** Order_Submit verb; the caller's level is checked against the verb's inventoried level from the generated table (a Game verb from a worker fails here with [SAM189-E01], not at the host guard).
- **Cost:** one verb; no allocation, no locks.
- **Thread:** game side only (GameCtx; HookCtx where the hook re-enters).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb; no allocation, no locks.
- **Source:** —
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

## `dota::ctx::GameOrders::Live`

```cpp
bool Live() const noexcept { return gen_ != nullptr && *gen_ != detail::kMovedGen; }
```

- **What:** whether this view still belongs to a live context.
- **Low-level:** borrowed generation compare; no verbs.
- **Cost:** none.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::ctx::GameOrders::Submit`

```cpp
bool Submit( const OrderEvent& ev, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, uint32_t ttl_ms = ::dota::detail::kDefaultOrderTtlMs) const noexcept {
```

- **What:** submit a composed order event.
- **Low-level:** Orders::Submit, dropped with [SAM187-B21] when moved-from.
- **Cost:** one verb; no allocation, no locks.
- **Thread:** game thread only.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameOrders::MoveTo`

```cpp
bool MoveTo( Vector pos, Enum::OrderPriority prio = Enum::OrderPriority::Move, bool queue = false) const noexcept {
```

- **What:** order the local hero to move to a point.
- **Low-level:** Orders::MoveTo, dropped with [SAM187-B21] when moved-from.
- **Cost:** one verb batch; no allocation, no locks.
- **Thread:** game thread only.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb batch; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameOrders::AttackMove`

```cpp
bool AttackMove(Vector pos, bool queue = false) const noexcept {
```

- **What:** order the local hero to attack-move to a point.
- **Low-level:** Orders::AttackMove, dropped with [SAM187-B21] when moved-from.
- **Cost:** one verb batch; no allocation, no locks.
- **Thread:** game thread only.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb batch; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameOrders::Attack`

```cpp
bool Attack( const CNPC& target, Enum::OrderPriority prio = Enum::OrderPriority::Patrol, bool queue = false) const noexcept {
```

- **What:** order the local hero to attack a target.
- **Low-level:** Orders::Attack, dropped with [SAM187-B21] when moved-from.
- **Cost:** one verb batch; no allocation, no locks.
- **Thread:** game thread only.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb batch; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameOrders::Hold`

```cpp
bool Hold(Enum::OrderPriority prio = Enum::OrderPriority::Hold, bool queue = false) const noexcept {
```

- **What:** order the local hero to hold position.
- **Low-level:** Orders::Hold, dropped with [SAM187-B21] when moved-from.
- **Cost:** one verb batch; no allocation, no locks.
- **Thread:** game thread only.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb batch; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameOrders::CastNoTarget`

```cpp
bool CastNoTarget( const CAbility& ab, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) const noexcept {
```

- **What:** cast a no-target ability with the local hero.
- **Low-level:** Orders::CastNoTarget, dropped with [SAM187-B21] when moved-from.
- **Cost:** one verb batch; no allocation, no locks.
- **Thread:** game thread only.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb batch; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameOrders::CastPosition`

```cpp
bool CastPosition( const CAbility& ab, Vector pos, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) const noexcept {
```

- **What:** cast a point-target ability with the local hero.
- **Low-level:** Orders::CastPosition, dropped with [SAM187-B21] when moved-from.
- **Cost:** one verb batch; no allocation, no locks.
- **Thread:** game thread only.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb batch; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameOrders::CastTarget`

```cpp
bool CastTarget( const CAbility& ab, const CNPC& target, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) const noexcept {
```

- **What:** cast a unit-target ability with the local hero.
- **Low-level:** Orders::CastTarget, dropped with [SAM187-B21] when moved-from.
- **Cost:** one verb batch; no allocation, no locks.
- **Thread:** game thread only.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb batch; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::GameOrders::CastSmart`

```cpp
bool CastSmart( const CAbility& ab, const CNPC& target, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, bool queue = false) const noexcept {
```

- **What:** cast an ability picking the targeting mode from its behavior.
- **Low-level:** Orders::CastSmart, dropped with [SAM187-B21] when moved-from.
- **Cost:** one verb batch; no allocation, no locks.
- **Thread:** game thread only.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — one verb batch; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::ctx::Orders`

```cpp
inline GameOrders GameCtx::Orders() const noexcept {
```

- **What:** game-level order verbs bound to this context (the only callable Orders() in the six levels; every other level fails with [SAM114-E45]).
- **Low-level:** ctx::Orders free functions above, dropped when moved-from.
- **Cost:** no allocation, no locks; one verb batch per call at most.
- **Thread:** game thread only.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — no allocation, no locks; one verb batch per call at most.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).