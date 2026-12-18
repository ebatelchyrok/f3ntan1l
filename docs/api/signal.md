# API: `sdk/include/fn/signal.hpp`

## `fn::Signal::Get`

```cpp
const T &Get() const noexcept { return value_; }
```

- **What:** What: current value (pull read; no dependency tracking here).
- **Low-level:** Low-level: direct member read; no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: owning thread (or any thread the owner synchronizes).

## `fn::Signal::Peek`

```cpp
const T &Peek() const noexcept { return value_; }
```

- **What:** What: current value without notifying semantics (same bytes as Get;
- **Low-level:** Low-level: direct member read; no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: owning thread (or any thread the owner synchronizes).

## `fn::Signal::Version`

```cpp
uint64_t Version() const noexcept { return version_; }
```

- **What:** What: monotonic version, bumped on every accepted Set.
- **Low-level:** Low-level: direct member read; no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: owning thread (or any thread the owner synchronizes).

## `fn::Signal::VersionSlot`

```cpp
const uint64_t *VersionSlot() const noexcept { return &version_; }
```

- **What:** What: registration address of the version counter for Computed deps.
- **Low-level:** Low-level: address of the instance counter; no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: owning thread (or any thread the owner synchronizes).

## `fn::Signal::Set`

```cpp
bool Set(T next) {
```

- **What:** What: store a new value; equal values are a no-op (when T is == comparable)
- **Low-level:** Low-level: optional == compare, move-assign, inline observer loop; no verbs.
- **Cost:** Cost: O(observers); no allocation, no locks.
- **Thread:** Thread: owning thread; observers run inline on the caller.

## `fn::Signal::Subscribe`

```cpp
template <typename F> bool Subscribe(F &&f) {
```

- **What:** What: add an inline observer (runs on every accepted Set). Returns false
- **Low-level:** Low-level: placement copy of the callable into the inline table; no verbs.
- **Cost:** Cost: O(1); no allocation, no locks.
- **Thread:** Thread: owning thread (subscribe before publishing across threads).

## `fn::Signal::UnsubscribeAll`

```cpp
void UnsubscribeAll() noexcept {
```

- **What:** What: drop all observers (unload/mode-change path).
- **Low-level:** Low-level: destroys inline callables in place; no verbs.
- **Cost:** Cost: O(observers); no allocation, no locks.
- **Thread:** Thread: owning thread.

## `fn::rx::Computed::DependsOn`

```cpp
template <typename U> Computed &DependsOn(const Signal<U> &sig) noexcept {
```

- **What:** What: register a Signal dependency (chainable). Extra slots past
- **Low-level:** Low-level: records the signal version address; no verbs, no evaluation.
- **Cost:** Cost: O(1); no allocation, no locks.
- **Thread:** Thread: owning thread (register before first Get).

## `fn::rx::Computed::Get`

```cpp
const T &Get() const {
```

- **What:** What: cached value, recomputed when any dependency version moved since
- **Low-level:** Low-level: version compares, then one evaluator call on drift; no verbs.
- **Cost:** Cost: O(deps) when clean; evaluator cost on drift; no locks.
- **Thread:** Thread: owning thread; evaluation runs inline on the caller.

## `fn::rx::Computed::Invalidate`

```cpp
void Invalidate() noexcept { has_ = false; }
```

- **What:** What: forget the cache (forces re-evaluation on the next Get).
- **Low-level:** Low-level: clears the evaluated flag; no verbs.
- **Cost:** Cost: none.
- **Thread:** Thread: owning thread.
