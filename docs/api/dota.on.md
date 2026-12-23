# API: `sdk/include/dota/on.hpp`

## `dota::ev::Killed::From`

```cpp
static constexpr Killed From(const GameEventExAbi *raw) noexcept {
```

- **What:** What: wrap the raw ring slot as this event (Valid checks the id).
- **Low-level:** Low-level: pointer wrap; no verbs.
- **Cost:** Cost: O(1); no allocation, no locks.
- **Thread:** Thread: any (build or game thread). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1); no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ev::KilledHero::From`

```cpp
static constexpr KilledHero From(const GameEventExAbi *raw) noexcept {
```

- **What:** What: wrap the raw ring slot as this event (Valid checks the id).
- **Low-level:** Low-level: pointer wrap; no verbs.
- **Cost:** Cost: O(1); no allocation, no locks.
- **Thread:** Thread: any (build or game thread). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1); no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ev::BeginCast::From`

```cpp
static constexpr BeginCast From(const GameEventExAbi *raw) noexcept {
```

- **What:** What: wrap the raw ring slot as this event (Valid checks the id).
- **Low-level:** Low-level: pointer wrap; no verbs.
- **Cost:** Cost: O(1); no allocation, no locks.
- **Thread:** Thread: any (build or game thread). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1); no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ev::NonPlayerBeginCast::From`

```cpp
static constexpr NonPlayerBeginCast From( const GameEventExAbi *raw) noexcept {
```

- **What:** What: wrap the raw ring slot as this event (Valid checks the id).
- **Low-level:** Low-level: pointer wrap; no verbs.
- **Cost:** Cost: O(1); no allocation, no locks.
- **Thread:** Thread: any (build or game thread). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1); no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::ev::Spawned::From`

```cpp
static constexpr Spawned From(const GameEventExAbi *raw) noexcept {
```

- **What:** What: wrap the raw ring slot as this event (Valid checks the id).
- **Low-level:** Low-level: pointer wrap; no verbs.
- **Cost:** Cost: O(1); no allocation, no locks.
- **Thread:** Thread: any (build or game thread). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1); no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::Dispatcher::Build`

```cpp
template <typename... Ons> bool Build(const Ons &...ons) {
```

- **What:** What: build the routing table from erased subscriptions (sorts once by
- **Low-level:** Low-level: copies Subs, insertion sort; no verbs.
- **Cost:** Cost: O(n^2) build, n <= 32; no allocation, no locks.
- **Thread:** Thread: build thread (usually OnLoad). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n^2) build, n <= 32; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::Dispatcher::Add`

```cpp
bool Add(const Sub &s) noexcept {
```

- **What:** What: append one row (re-sorts; prefer Build for the one-time setup).
- **Low-level:** Low-level: slot copy plus insertion sort; no verbs.
- **Cost:** Cost: O(n^2), n <= 32; no allocation, no locks.
- **Thread:** Thread: build thread (usually OnLoad). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n^2), n <= 32; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::Dispatcher::Poll`

```cpp
size_t Poll(uint64_t &cursor) {
```

- **What:** What: route every event newer than cursor (advances it past everything
- **Low-level:** Low-level: one Events_CopyGameExSince drain plus one linear pass per
- **Cost:** Cost: O(subs x batch); no heap (stack batch buffers); no locks.
- **Thread:** Thread: game thread, any tick phase that may read entities. Thread level: Game Phase: game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** O(subs x batch); no heap (stack batch buffers); no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::Dispatcher::Size`

```cpp
size_t Size() const noexcept { return n_; }
```

- **What:** What: installed row count.
- **Low-level:** Low-level: member read; no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: any thread (reads instance memory only). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

## `dota::Dispatcher::Drops`

```cpp
uint64_t Drops(size_t i) const noexcept {
```

- **What:** What: drops counted for row i (Up overflow and Batch overflow; Latest
- **Low-level:** What: drops counted for row i (Up overflow and Batch overflow; Latest Low-level: member read; no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: any thread (reads instance memory only). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).