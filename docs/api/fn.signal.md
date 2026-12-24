# API: `sdk/include/fn/signal.hpp`

## `fn::SignalUntil::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** What: bind the wait to a receiver (rvalue sender).
- **Low-level:** Low-level: builds Op, no verbs.
- **Cost:** none (Start parks).
- **Thread:** game.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — none (Start parks).
- **Source:** —
- **Since:** —

## `fn::SignalUntil::Connect`

```cpp
template <typename Rcvr> requires std::is_copy_constructible_v<Pred> Op<Rcvr> Connect(Rcvr rcvr) const &noexcept {
```

- **What:** What: bind the wait to a receiver (const access).
- **Low-level:** Low-level: builds Op, no verbs.
- **Cost:** none (Start parks).
- **Thread:** game.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — none (Start parks).
- **Source:** —
- **Since:** —

## `fn::Signal::Get`

```cpp
const T &Get() const noexcept { return value_; }
```

- **What:** What: current value (pull read; no dependency tracking here).
- **Low-level:** Low-level: direct member read; no verbs.
- **Cost:** none.
- **Thread:** owning thread (or any thread the owner synchronizes).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — none.
- **Source:** —
- **Since:** —

## `fn::Signal::Peek`

```cpp
const T &Peek() const noexcept { return value_; }
```

- **What:** What: current value without notifying semantics (same bytes as Get;
- **Low-level:** Low-level: direct member read; no verbs.
- **Cost:** none.
- **Thread:** owning thread (or any thread the owner synchronizes).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — none.
- **Source:** —
- **Since:** —

## `fn::Signal::Version`

```cpp
uint64_t Version() const noexcept { return version_; }
```

- **What:** What: monotonic version, bumped on every accepted Set.
- **Low-level:** Low-level: direct member read; no verbs.
- **Cost:** none.
- **Thread:** owning thread (or any thread the owner synchronizes).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — none.
- **Source:** —
- **Since:** —

## `fn::Signal::VersionSlot`

```cpp
const uint64_t *VersionSlot() const noexcept { return &version_; }
```

- **What:** What: registration address of the version counter for Computed deps.
- **Low-level:** Low-level: address of the instance counter; no verbs.
- **Cost:** none.
- **Thread:** owning thread (or any thread the owner synchronizes).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — none.
- **Source:** —
- **Since:** —

## `fn::Signal::Set`

```cpp
bool Set(T next) {
```

- **What:** What: store a new value; equal values are a no-op (when T is == comparable)
- **Low-level:** Low-level: optional == compare, move-assign, inline observer loop; no verbs.
- **Cost:** O(observers); no allocation, no locks.
- **Thread:** owning thread; observers run inline on the caller.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(observers); no allocation, no locks.
- **Source:** —
- **Since:** —

## `fn::Signal::Subscribe`

```cpp
template <typename F> bool Subscribe(F &&f) {
```

- **What:** What: add an inline observer (runs on every accepted Set). Returns false
- **Low-level:** Low-level: placement copy of the callable into the inline table; no verbs.
- **Cost:** O(1); no allocation, no locks.
- **Thread:** owning thread (subscribe before publishing across threads).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation, no locks.
- **Source:** —
- **Since:** —

## `fn::Signal::Until`

```cpp
template <typename Pred> SignalUntil<T, Pred> Until(Pred pred, uint32_t timeout_ticks = 150) noexcept( std::is_nothrow_move_constructible_v<Pred>) {
```

- **What:** What: awaitable wait for the predicate on the value
- **Low-level:** Low-level: GameTick re-enqueue per tick until ready or budget out.
- **Cost:** one dispatch per tick while parked; no allocation, no locks.
- **Thread:** постановка — игровой тик внутри Task; тик-бюджет 150 ≈ 5 с.
- **Unit:** —
- **Thread level:** Game
- **Phase:** постановка — игровой тик внутри Task; тик-бюджет 150 ≈ 5 с.
- **Price:** Cheap — one dispatch per tick while parked; no allocation, no locks.
- **Source:** —
- **Since:** —

## `fn::Signal::UnsubscribeAll`

```cpp
void UnsubscribeAll() noexcept {
```

- **What:** What: drop all observers (unload/mode-change path).
- **Low-level:** Low-level: destroys inline callables in place; no verbs.
- **Cost:** O(observers); no allocation, no locks.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(observers); no allocation, no locks.
- **Source:** —
- **Since:** —

## `fn::rx::Computed::DependsOn`

```cpp
template <typename U> Computed &DependsOn(const Signal<U> &sig) noexcept {
```

- **What:** What: register a Signal dependency (chainable). Extra slots past
- **Low-level:** Low-level: records the signal version address; no verbs, no evaluation.
- **Cost:** O(1); no allocation, no locks.
- **Thread:** owning thread (register before first Get).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1); no allocation, no locks.
- **Source:** —
- **Since:** —

## `fn::rx::Computed::Get`

```cpp
const T &Get() const {
```

- **What:** What: cached value, recomputed when any dependency version moved since
- **Low-level:** Low-level: version compares, then one evaluator call on drift; no verbs.
- **Cost:** O(deps) when clean; evaluator cost on drift; no locks.
- **Thread:** owning thread; evaluation runs inline on the caller.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(deps) when clean; evaluator cost on drift; no locks.
- **Source:** —
- **Since:** —

## `fn::rx::Computed::Invalidate`

```cpp
void Invalidate() noexcept { has_ = false; }
```

- **What:** What: forget the cache (forces re-evaluation on the next Get).
- **Low-level:** Low-level: clears the evaluated flag; no verbs.
- **Cost:** none.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — none.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).