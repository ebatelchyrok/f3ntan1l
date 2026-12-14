# API: `sdk/include/fn/speculate.hpp`

## `fn::exec::first_satisfying`

```cpp
template <typename Pred> constexpr FirstSatisfying<std::decay_t<Pred>> first_satisfying(Pred&& p) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::first_above`

```cpp
constexpr FirstAbove first_above(float cutoff) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::exec::speculate_variant`

```cpp
template <typename Fn> constexpr Speculative<std::decay_t<Fn>> speculate_variant(Fn&& f, ::fn::StopSource* s = nullptr) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
