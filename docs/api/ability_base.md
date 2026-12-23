# API: `sdk/include/dota/ability_base.hpp`

## `dota::abilities::RequireStuns`

```cpp
template <typename A> constexpr void RequireStuns() noexcept {
```

- **What:** What: fails compilation with a sentence when A has no stun.
- **Low-level:** Low-level: static_assert over the Stuns<A> concept.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::abilities::RequireHeals`

```cpp
template <typename A> constexpr void RequireHeals() noexcept {
```

- **What:** What: fails compilation with a sentence when A has no heal.
- **Low-level:** Low-level: static_assert over the Heals<A> concept.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::abilities::RequireAoE`

```cpp
template <typename A> constexpr void RequireAoE() noexcept {
```

- **What:** What: fails compilation with a sentence when A has no area shape.
- **Low-level:** Low-level: static_assert over the HasAoE<A> concept.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::abilities::RequireDisables`

```cpp
template <typename A> constexpr void RequireDisables() noexcept {
```

- **What:** What: fails compilation with a sentence when A has no disable.
- **Low-level:** Low-level: static_assert over the Disables<A> concept.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::abilities::RequireNuke`

```cpp
template <typename A> constexpr void RequireNuke() noexcept {
```

- **What:** What: fails compilation with a sentence when A is not a nuke.
- **Low-level:** Low-level: static_assert over the IsNuke<A> concept.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*