# API: `sdk/include/dota/cast_types.hpp`

## `dota::CastReport::Ok`

```cpp
constexpr bool Ok() const noexcept { return fail == CastFail::Ready; }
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

## `dota::Describe`

```cpp
constexpr const char *Describe(CastError e) noexcept {
```

- **What:** What: human-readable text for the error value (static string, never null).
- **Low-level:** Low-level: pure switch, no host verbs.
- **Cost:** no allocations, no locks, constexpr.
- **Thread:** any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Cheap — no allocations, no locks, constexpr.
- **Source:** —
- **Since:** —

## `fn::ErrorTraits::EmptyOption`

```cpp
static constexpr ::dota::CastError EmptyOption() noexcept { return ::dota::CastError::EmptyOption; }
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

## `fn::ErrorTraits::OutOfMemory`

```cpp
static constexpr ::dota::CastError OutOfMemory() noexcept { return ::dota::CastError::Internal; }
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

## `dota::ToCastError`

```cpp
constexpr CastError ToCastError(CastFail fail) noexcept {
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

## `dota::Describe`

```cpp
constexpr const char *Describe(AbilityState s) noexcept {
```

- **What:** What: human-readable text for the verdict value (static string, never null).
- **Low-level:** Low-level: pure switch, no host verbs.
- **Cost:** no allocations, no locks, constexpr.
- **Thread:** any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Cheap — no allocations, no locks, constexpr.
- **Source:** —
- **Since:** —

## `dota::SpellShield::BlocksSingleTarget`

```cpp
constexpr bool BlocksSingleTarget() const noexcept {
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
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).