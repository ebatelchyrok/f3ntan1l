# API: `sdk/include/dota/tags.hpp`

## `dota::PluginTag::Mark`

```cpp
void Mark(CNPC target, T value, Duration ttl) noexcept {
```

- **What:** What: mark `target` with `value` for `ttl` of game time (overwrites any
- **Low-level:** Low-level: one GameRules_GetGameTime verb; slot scan, no other verbs.
- **Cost:** Cost: O(Cap) scan; no allocation, no locks.
- **Thread:** Thread: game thread (marks are tick-local plugin state). Thread level: Game Phase: game thread (marks are tick-local plugin state).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (marks are tick-local plugin state).
- **Price:** O(Cap) scan; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::PluginTag::Get`

```cpp
fn::Option<T> Get(CNPC target) noexcept {
```

- **What:** What: live mark on `target` (empty when absent or expired; an expired
- **Low-level:** Low-level: one GameRules_GetGameTime verb; slot scan, no other verbs.
- **Cost:** Cost: O(Cap) scan; no allocation, no locks.
- **Thread:** Thread: game thread (marks are tick-local plugin state). Thread level: Game Phase: game thread (marks are tick-local plugin state).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (marks are tick-local plugin state).
- **Price:** O(Cap) scan; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::PluginTag::Has`

```cpp
bool Has(CNPC target) noexcept { return Get(target).HasValue(); }
```

- **What:** What: true when `target` carries a live (unexpired) mark.
- **Low-level:** Low-level: one GameRules_GetGameTime verb; slot scan, no other verbs.
- **Cost:** Cost: O(Cap) scan; no allocation, no locks.
- **Thread:** Thread: game thread (marks are tick-local plugin state). Thread level: Game Phase: game thread (marks are tick-local plugin state).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (marks are tick-local plugin state).
- **Price:** O(Cap) scan; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::PluginTag::Clear`

```cpp
void Clear(CNPC target) noexcept {
```

- **What:** What: drop the mark on `target` (no-op when absent).
- **Low-level:** Low-level: slot scan only; no verbs.
- **Cost:** Cost: O(Cap) scan; no allocation, no locks.
- **Thread:** Thread: game thread (marks are tick-local plugin state). Thread level: Game Phase: game thread (marks are tick-local plugin state).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (marks are tick-local plugin state).
- **Price:** O(Cap) scan; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::PluginTag::Sweep`

```cpp
void Sweep() noexcept {
```

- **What:** What: reclaim every expired slot (sweep path for idle ticks).
- **Low-level:** Low-level: one GameRules_GetGameTime verb; slot scan, no other verbs.
- **Cost:** Cost: O(Cap) scan; no allocation, no locks.
- **Thread:** Thread: game thread (marks are tick-local plugin state). Thread level: Game Phase: game thread (marks are tick-local plugin state).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (marks are tick-local plugin state).
- **Price:** O(Cap) scan; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::PluginTag::Size`

```cpp
size_t Size() const noexcept {
```

- **What:** What: number of live (unexpired, unreclaimed) slots.
- **Low-level:** Low-level: slot scan only; no verbs, no clock read.
- **Cost:** Cost: O(Cap) scan; no allocation, no locks.
- **Thread:** Thread: any thread (reads instance memory only). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(Cap) scan; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::PluginTag::Now`

```cpp
static float Now() noexcept {
```

- **What:** What: game clock for expiry (single call site for the whole table).
- **Low-level:** Low-level: one GameRules_GetGameTime verb (0.0 when the bridge is absent).
- **Cost:** Cost: one verb; no allocation, no locks.
- **Thread:** Thread: game thread, any tick phase that may read entities. Thread level: Game Phase: game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** one verb; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).