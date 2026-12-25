# API: `sdk/include/fn/speculate.hpp`

## `fn::exec::first_satisfying`

```cpp
template <typename Pred> constexpr FirstSatisfying<std::decay_t<Pred>> first_satisfying(Pred&& p) noexcept {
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

## `fn::exec::first_above`

```cpp
constexpr FirstAbove first_above(float cutoff) noexcept {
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

## `fn::exec::speculate_variant`

```cpp
template <typename Fn> constexpr Speculative<std::decay_t<Fn>> speculate_variant(Fn&& f, ::fn::StopSource* s = nullptr) noexcept {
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

## `fn::exec::speculate`

```cpp
template <typename Policy, typename... Vs> inline SpecOutcome speculate(Policy pol, size_t wave, const Vs&... vs) noexcept {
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

## `fn::exec::speculate`

```cpp
template <typename Policy, typename... Vs> inline SpecOutcome speculate(Policy pol, const Vs&... vs) noexcept {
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

## `fn::exec::RunSnapWaves`

```cpp
template <typename Policy, typename Tuple, size_t... I> inline SpecOutcome RunSnapWaves(Policy pol, const ::dota::SnapshotView& snap, const Tuple& tup, size_t wave, std::index_sequence<I...>) noexcept {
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

## `fn::exec::speculate_sender`

```cpp
template <typename Policy, typename... Vs> inline auto speculate_sender(Policy pol, size_t wave, const Vs&... vs) noexcept {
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

## `fn::exec::speculate_sender`

```cpp
template <typename Policy, typename... Vs> inline auto speculate_sender(Policy pol, const Vs&... vs) noexcept {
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

## `fn::exec::speculate_snapshot`

```cpp
template <typename Policy, typename... Vs> inline SpecOutcome speculate_snapshot(Policy pol, const ::dota::SnapshotView& snap, size_t wave, const Vs&... vs) noexcept {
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

## `fn::exec::speculate_snapshot`

```cpp
template <typename Policy, typename... Vs> inline SpecOutcome speculate_snapshot(Policy pol, const ::dota::SnapshotView& snap, const Vs&... vs) noexcept {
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

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).