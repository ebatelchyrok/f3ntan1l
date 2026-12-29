# API: `sdk/include/dota/on.hpp`

## `dota::ev::Killed::From`

```cpp
static constexpr Killed From(const GameEventExAbi *raw) noexcept {
```

- **What:** wrap the raw ring slot as this event (Valid checks the id).
- **Low-level:** pointer wrap; no verbs.
- **Cost:** O(1); no allocation, no locks.
- **Thread:** any (build or game thread).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1); no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::ev::KilledHero::From`

```cpp
static constexpr KilledHero From(const GameEventExAbi *raw) noexcept {
```

- **What:** wrap the raw ring slot as this event (Valid checks the id).
- **Low-level:** pointer wrap; no verbs.
- **Cost:** O(1); no allocation, no locks.
- **Thread:** any (build or game thread).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1); no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::ev::BeginCast::From`

```cpp
static constexpr BeginCast From(const GameEventExAbi *raw) noexcept {
```

- **What:** wrap the raw ring slot as this event (Valid checks the id).
- **Low-level:** pointer wrap; no verbs.
- **Cost:** O(1); no allocation, no locks.
- **Thread:** any (build or game thread).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1); no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::ev::NonPlayerBeginCast::From`

```cpp
static constexpr NonPlayerBeginCast From( const GameEventExAbi *raw) noexcept {
```

- **What:** wrap the raw ring slot as this event (Valid checks the id).
- **Low-level:** pointer wrap; no verbs.
- **Cost:** O(1); no allocation, no locks.
- **Thread:** any (build or game thread).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1); no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::ev::Spawned::From`

```cpp
static constexpr Spawned From(const GameEventExAbi *raw) noexcept {
```

- **What:** wrap the raw ring slot as this event (Valid checks the id).
- **Low-level:** pointer wrap; no verbs.
- **Cost:** O(1); no allocation, no locks.
- **Thread:** any (build or game thread).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1); no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::On::Erase`

```cpp
Sub Erase() const noexcept {
```

- **What:** erase to an untyped table row (borrows the bound On's predicate
- **Low-level:** fills one Sub (event id, side, priority, trampolines); no verbs.
- **Cost:** O(1) struct fill; no allocation, no locks.
- **Thread:** build thread (usually OnLoad); Poll runs on the game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1) struct fill; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::On::Bind`

```cpp
constexpr On Bind(Self *self) const noexcept {
```

- **What:** bind the handler instance (no subscription happens yet; the returned bound On owns the predicate/fold storage, so keep that bound copy — auto bound = on.Bind(&self).Where(...) — alive for the table's lifetime, then hand bound.Erase() to Dispatcher::Build).
- **Low-level:** records the instance pointer; no verbs.
- **Cost:** O(1); no allocation, no locks.
- **Thread:** build thread (usually OnLoad).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::On::Where`

```cpp
template <typename F> constexpr auto Where(F f) const {
```

- **What:** keep only events passing f: bool(GameEventView) or bool(const Ev&).
- **Low-level:** stores f in the descriptor; evaluated per event in Poll.
- **Cost:** O(1) to add; one call per candidate event in Poll.
- **Thread:** build thread (usually OnLoad).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(1) to add; one call per candidate event in Poll.
- **Source:** —
- **Since:** —

## `dota::On::Enemy`

```cpp
constexpr On Enemy() const noexcept {
```

- **What:** keep only events on units hostile to the local hero (no local hero means no match). Cancels AnySide.
- **Low-level:** records the side; Poll compares CNPC teams.
- **Cost:** O(1) to add; two Team verbs per candidate event in Poll.
- **Thread:** build thread (usually OnLoad).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(1) to add; two Team verbs per candidate event in Poll.
- **Source:** —
- **Since:** —

## `dota::On::Ally`

```cpp
constexpr On Ally() const noexcept {
```

- **What:** keep only events on units allied to the local hero (no local hero means no match). Cancels Enemy.
- **Low-level:** records the side; Poll compares CNPC teams.
- **Cost:** O(1) to add; two Team verbs per candidate event in Poll.
- **Thread:** build thread (usually OnLoad).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(1) to add; two Team verbs per candidate event in Poll.
- **Source:** —
- **Since:** —

## `dota::On::AnySide`

```cpp
constexpr On AnySide() const noexcept {
```

- **What:** drop the Enemy/Ally filter (the default).
- **Low-level:** records Side::Any; no verbs.
- **Cost:** O(1); no allocation, no locks.
- **Thread:** build thread (usually OnLoad).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::On::Priority`

```cpp
constexpr On Priority(int p) const noexcept {
```

- **What:** dispatch order among subscriptions to the same event (higher runs first; ties keep Build order). Default 500 (the Hook_Subscribe default).
- **Low-level:** records the priority; Build sorts on it once.
- **Cost:** O(1); no allocation, no locks.
- **Thread:** build thread (usually OnLoad).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::On::Latest`

```cpp
constexpr On<Ev, Handler, policy::Latest, Pred> Latest() const noexcept {
```

- **What:** Latest delivery for this subscription (last match per Poll).
- **Low-level:** swaps the policy tag; keeps predicate, side, priority.
- **Cost:** O(1); no allocation, no locks.
- **Thread:** build thread (usually OnLoad).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::On::Up`

```cpp
template <size_t N> constexpr On<Ev, Handler, policy::Up<N>, Pred> Up() const noexcept {
```

- **What:** Up<N> delivery for this subscription (first N matches per Poll, the rest counted as drops).
- **Low-level:** swaps the policy tag; keeps predicate, side, priority.
- **Cost:** O(1); no allocation, no locks.
- **Thread:** build thread (usually OnLoad).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::On::Batch`

```cpp
constexpr On<Ev, Handler, policy::Batch, Pred> Batch() const noexcept {
```

- **What:** Batch delivery for this subscription (one call with the whole Poll batch; needs a batch handler void (const Ev*, size_t)).
- **Low-level:** swaps the policy tag; keeps predicate, side, priority.
- **Cost:** O(1); no allocation, no locks.
- **Thread:** build thread (usually OnLoad).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::On::Coalesce`

```cpp
constexpr On<Ev, Handler, policy::Coalesced, Pred> Coalesce() const noexcept {
```

- **What:** coalesce the Poll batch per entity (the latest match per entity wins; one handler call per distinct entity, in order of its last match).
- **Low-level:** swaps the policy tag; keeps predicate, side, priority.
- **Cost:** O(n^2) entity compare over the batch matches in Poll.
- **Thread:** build thread (usually OnLoad).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n^2) entity compare over the batch matches in Poll.
- **Source:** —
- **Since:** —

## `dota::On::Merge`

```cpp
template <typename F> constexpr auto Merge(F f) const {
```

- **What:** Merge delivery for this subscription (fold the Poll batch with fold(acc, next) from the first match; one handler call with the result).
- **Low-level:** stores the fold in the descriptor; Poll folds left to right.
- **Cost:** O(1) to add; one fold call per matched event past the first.
- **Thread:** build thread (usually OnLoad).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) to add; one fold call per matched event past the first.
- **Source:** —
- **Since:** —

## `dota::Dispatcher::Build`

```cpp
template <typename... Ons> bool Build(const Ons &...ons) {
```

- **What:** build the routing table from erased subscriptions (sorts once by event id, then priority desc, stable). Takes bound.Erase() rows and
- **Low-level:** copies Subs, insertion sort; no verbs.
- **Cost:** O(n^2) build, n <= 32; no allocation, no locks.
- **Thread:** build thread (usually OnLoad).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n^2) build, n <= 32; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::Dispatcher::Add`

```cpp
bool Add(const Sub &s) noexcept {
```

- **What:** append one row (re-sorts; prefer Build for the one-time setup).
- **Low-level:** slot copy plus insertion sort; no verbs.
- **Cost:** O(n^2), n <= 32; no allocation, no locks.
- **Thread:** build thread (usually OnLoad).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n^2), n <= 32; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::Dispatcher::Poll`

```cpp
size_t Poll(uint64_t &cursor) {
```

- **What:** route every event newer than cursor (advances it past everything delivered, like events::Listen). Returns the handler-call count.
- **Low-level:** one Events_CopyGameExSince drain plus one linear pass per subscription; side checks read teams, handlers run inline.
- **Cost:** O(subs x batch); no heap (stack batch buffers); no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — O(subs x batch); no heap (stack batch buffers); no locks.
- **Source:** —
- **Since:** —

## `dota::Dispatcher::Size`

```cpp
size_t Size() const noexcept { return n_; }
```

- **What:** installed row count.
- **Low-level:** member read; no verbs.
- **Cost:** none.
- **Thread:** any thread (reads instance memory only).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `dota::Dispatcher::Drops`

```cpp
uint64_t Drops(size_t i) const noexcept {
```

- **What:** drops counted for row i (Up overflow and Batch overflow; Latest and Merge skips are delivery, not drops, and are not counted).
- **Low-level:** member read; no verbs.
- **Cost:** none.
- **Thread:** any thread (reads instance memory only).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).