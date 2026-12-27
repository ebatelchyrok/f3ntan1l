# API: `sdk/include/dota/tags.hpp`

## `dota::PluginTag::Mark`

```cpp
void Mark(CNPC target, T value, Duration ttl) noexcept {
```

- **What:** mark `target` with `value` for `ttl` of game time (overwrites any previous mark on the same unit; when full, the most-expired slot is reused so a stale mark never blocks a live one).
- **Low-level:** one GameRules_GetGameTime verb; slot scan, no other verbs.
- **Cost:** O(Cap) scan; no allocation, no locks.
- **Thread:** game thread (marks are tick-local plugin state).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (marks are tick-local plugin state).
- **Price:** Cheap — O(Cap) scan; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::PluginTag::Get`

```cpp
fn::Option<T> Get(CNPC target) noexcept {
```

- **What:** live mark on `target` (empty when absent or expired; an expired slot is reclaimed on read).
- **Low-level:** one GameRules_GetGameTime verb; slot scan, no other verbs.
- **Cost:** O(Cap) scan; no allocation, no locks.
- **Thread:** game thread (marks are tick-local plugin state).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (marks are tick-local plugin state).
- **Price:** Cheap — O(Cap) scan; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::PluginTag::Has`

```cpp
bool Has(CNPC target) noexcept { return Get(target).HasValue(); }
```

- **What:** true when `target` carries a live (unexpired) mark.
- **Low-level:** one GameRules_GetGameTime verb; slot scan, no other verbs.
- **Cost:** O(Cap) scan; no allocation, no locks.
- **Thread:** game thread (marks are tick-local plugin state).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (marks are tick-local plugin state).
- **Price:** Cheap — O(Cap) scan; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::PluginTag::Clear`

```cpp
void Clear(CNPC target) noexcept {
```

- **What:** drop the mark on `target` (no-op when absent).
- **Low-level:** slot scan only; no verbs.
- **Cost:** O(Cap) scan; no allocation, no locks.
- **Thread:** game thread (marks are tick-local plugin state).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (marks are tick-local plugin state).
- **Price:** Cheap — O(Cap) scan; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::PluginTag::Sweep`

```cpp
void Sweep() noexcept {
```

- **What:** reclaim every expired slot (sweep path for idle ticks).
- **Low-level:** one GameRules_GetGameTime verb; slot scan, no other verbs.
- **Cost:** O(Cap) scan; no allocation, no locks.
- **Thread:** game thread (marks are tick-local plugin state).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread (marks are tick-local plugin state).
- **Price:** Cheap — O(Cap) scan; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::PluginTag::Size`

```cpp
size_t Size() const noexcept {
```

- **What:** number of live (unexpired, unreclaimed) slots.
- **Low-level:** slot scan only; no verbs, no clock read.
- **Cost:** O(Cap) scan; no allocation, no locks.
- **Thread:** any thread (reads instance memory only).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(Cap) scan; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::PluginTag::Now`

```cpp
static float Now() noexcept {
```

- **What:** game clock for expiry (single call site for the whole table).
- **Low-level:** one GameRules_GetGameTime verb (0.0 when the bridge is absent).
- **Cost:** one verb; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — one verb; no allocation, no locks.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).