# API: `sdk/include/fn/signal.hpp`

## `fn::SignalUntil::Connect`

```cpp
template <typename Rcvr> Op<Rcvr> Connect(Rcvr rcvr) && noexcept {
```

- **What:** bind the wait to a receiver (rvalue sender).
- **Low-level:** builds Op, no verbs.
- **Cost:** none (Start parks).
- **Thread:** game.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** none (Start parks).
- **Source:** —
- **Since:** —

## `fn::SignalUntil::Connect`

```cpp
template <typename Rcvr> requires std::is_copy_constructible_v<Pred> Op<Rcvr> Connect(Rcvr rcvr) const &noexcept {
```

- **What:** bind the wait to a receiver (const access).
- **Low-level:** builds Op, no verbs.
- **Cost:** none (Start parks).
- **Thread:** game.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** none (Start parks).
- **Source:** —
- **Since:** —

## `fn::Signal::Get`

```cpp
const T &Get() const noexcept { return value_; }
```

- **What:** current value (pull read; no dependency tracking here).
- **Low-level:** direct member read; no verbs.
- **Cost:** none.
- **Thread:** owning thread (or any thread the owner synchronizes).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `fn::Signal::Peek`

```cpp
const T &Peek() const noexcept { return value_; }
```

- **What:** current value without notifying semantics (same bytes as Get; spells "I intentionally bypass observers" at the call site).
- **Low-level:** direct member read; no verbs.
- **Cost:** none.
- **Thread:** owning thread (or any thread the owner synchronizes).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `fn::Signal::Version`

```cpp
uint64_t Version() const noexcept { return version_; }
```

- **What:** monotonic version, bumped on every accepted Set.
- **Low-level:** direct member read; no verbs.
- **Cost:** none.
- **Thread:** owning thread (or any thread the owner synchronizes).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `fn::Signal::VersionSlot`

```cpp
const uint64_t *VersionSlot() const noexcept { return &version_; }
```

- **What:** registration address of the version counter for Computed deps.
- **Low-level:** address of the instance counter; no verbs.
- **Cost:** none.
- **Thread:** owning thread (or any thread the owner synchronizes).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

## `fn::Signal::Set`

```cpp
bool Set(T next) {
```

- **What:** store a new value; equal values are a no-op (when T is == comparable) and observers run only on change. Returns true when observers ran.
- **Low-level:** optional == compare, move-assign, inline observer loop; no verbs.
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

- **What:** add an inline observer (runs on every accepted Set). Returns false when the table is full; the observer is dropped (PanicAbort in dev via FN_ASSERT, silent drop in release — check the return on hot paths).
- **Low-level:** placement copy of the callable into the inline table; no verbs.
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

- **What:** awaitable wait for the predicate on the value (`co_await sig.Until([](const T& v) { return v > 3; })` from a
- **Low-level:** GameTick re-enqueue per tick until ready or budget out.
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

- **What:** drop all observers (unload/mode-change path).
- **Low-level:** destroys inline callables in place; no verbs.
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

- **What:** register a Signal dependency (chainable). Extra slots past kMaxDeps trip FN_ASSERT in dev and are ignored in release.
- **Low-level:** records the signal version address; no verbs, no evaluation.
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

- **What:** cached value, recomputed when any dependency version moved since the last evaluation (first Get always evaluates).
- **Low-level:** version compares, then one evaluator call on drift; no verbs.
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

- **What:** forget the cache (forces re-evaluation on the next Get).
- **Low-level:** clears the evaluated flag; no verbs.
- **Cost:** none.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).