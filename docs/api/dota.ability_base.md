# API: `sdk/include/dota/ability_base.hpp`

## `dota::abilities::RequireStuns`

```cpp
template <typename A> constexpr void RequireStuns() noexcept {
```

- **What:** fails compilation with a sentence when A has no stun.
- **Low-level:** 
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::abilities::RequireHeals`

```cpp
template <typename A> constexpr void RequireHeals() noexcept {
```

- **What:** fails compilation with a sentence when A has no heal.
- **Low-level:** 
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::abilities::RequireAoE`

```cpp
template <typename A> constexpr void RequireAoE() noexcept {
```

- **What:** fails compilation with a sentence when A has no area shape.
- **Low-level:** 
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::abilities::RequireDisables`

```cpp
template <typename A> constexpr void RequireDisables() noexcept {
```

- **What:** fails compilation with a sentence when A has no disable.
- **Low-level:** 
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::abilities::RequireNuke`

```cpp
template <typename A> constexpr void RequireNuke() noexcept {
```

- **What:** fails compilation with a sentence when A is not a nuke.
- **Low-level:** 
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).