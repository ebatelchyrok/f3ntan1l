# API: `sdk/include/dota/cast_types.hpp`

## `dota::CastReport::Ok`

```cpp
constexpr bool Ok() const noexcept { return fail == CastFail::Ready; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Describe`

```cpp
constexpr const char *Describe(CastError e) noexcept {
```

- **What:** What: human-readable text for the error value (static string, never null).
- **Low-level:** Low-level: pure switch, no host verbs.
- **Cost:** Cost: no allocations, no locks, constexpr.
- **Thread:** Thread: any thread, any tick phase.

## `dota::ToCastError`

```cpp
} namespace dota { constexpr CastError ToCastError(CastFail fail) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Describe`

```cpp
constexpr const char *Describe(AbilityState s) noexcept {
```

- **What:** What: human-readable text for the verdict value (static string, never null).
- **Low-level:** Low-level: pure switch, no host verbs.
- **Cost:** Cost: no allocations, no locks, constexpr.
- **Thread:** Thread: any thread, any tick phase.

## `dota::SpellShield::BlocksSingleTarget`

```cpp
constexpr bool BlocksSingleTarget() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
