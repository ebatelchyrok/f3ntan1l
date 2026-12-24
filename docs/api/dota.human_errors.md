# API: `sdk/include/dota/human_errors.hpp`

## `dota::RequireDistance`

```cpp
template <typename T> constexpr void RequireDistance(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is dota::Distance.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, Distance>.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequireDuration`

```cpp
template <typename T> constexpr void RequireDuration(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is dota::Duration.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, Duration>.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequireSameUnits`

```cpp
template <typename A, typename B> constexpr void RequireSameUnits(const A &, const B &) noexcept {
```

- **What:** What: guard: fails compilation when A and B use different units.
- **Low-level:** Low-level: static_assert over UnitQuantity<A/B> and same decayed type.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequirePercent`

```cpp
template <typename T> constexpr void RequirePercent(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is dota::Percent.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, Percent>.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequireGold`

```cpp
template <typename T> constexpr void RequireGold(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is dota::Gold.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, Gold>.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequireAbilityId`

```cpp
template <typename T> constexpr void RequireAbilityId(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is a typed AbilityId.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, AbilityId>.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequireItemId`

```cpp
template <typename T> constexpr void RequireItemId(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is a typed ItemId.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, ItemId>.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequireBuffId`

```cpp
template <typename T> constexpr void RequireBuffId(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is a typed BuffId.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, BuffId>.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequireDomainId`

```cpp
template <typename T> constexpr void RequireDomainId() noexcept {
```

- **What:** What: guard: fails compilation unless T is a domain identifier.
- **Low-level:** Low-level: static_assert over the DomainId<T> concept.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequireSameDomainId`

```cpp
template <typename A, typename B> constexpr void RequireSameDomainId(const A &, const B &) noexcept {
```

- **What:** What: guard: fails compilation when A and B are ids of different catalogs.
- **Low-level:** Low-level: static_assert over DomainId<A/B> and same decayed type.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequireOrderTarget`

```cpp
template <typename T> constexpr void RequireOrderTarget(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is an order target entity.
- **Low-level:** Low-level: static_assert over the OrderTarget<T> concept.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequireGameThread`

```cpp
template <typename Sched> constexpr void RequireGameThread() noexcept {
```

- **What:** What: guard: fails compilation unless Sched can emit orders (game thread).
- **Low-level:** Low-level: static_assert over the GameThreadScheduler<Sched> concept.
- **Cost:** compile time only, no runtime code.
- **Thread:** any for the guard itself (constant-evaluated); the guarded verb needs a game-thread scheduler with kCanEmitOrders.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequireVecPolicy`

```cpp
template <typename P> constexpr void RequireVecPolicy() noexcept {
```

- **What:** What: guard: fails compilation unless P is an fn::Vec memory policy.
- **Low-level:** Low-level: static_assert over the VecMemPolicy<P> concept.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequireOwnedStorage`

```cpp
template <typename T> constexpr void RequireOwnedStorage() noexcept {
```

- **What:** What: guard: fails compilation when T is a short-lived view.
- **Low-level:** Low-level: static_assert over !ShortView<T>.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequirePluginState`

```cpp
template <typename T> constexpr void RequirePluginState() noexcept {
```

- **What:** What: guard: fails compilation unless T is valid plugin state.
- **Low-level:** Low-level: static_assert over the PluginState<T> concept.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequireReloadableState`

```cpp
template <typename T> constexpr void RequireReloadableState() noexcept {
```

- **What:** What: guard: fails compilation unless T survives hot reload.
- **Low-level:** Low-level: static_assert over the ReloadableState<T> concept.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequireConfigField`

```cpp
template <typename T> constexpr void RequireConfigField() noexcept {
```

- **What:** What: guard: fails compilation unless T is a plugin config field.
- **Low-level:** Low-level: static_assert over the ConfigField<T> concept.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequirePriorityId`

```cpp
template <typename I> constexpr void RequirePriorityId() noexcept {
```

- **What:** What: guard: fails compilation unless I is a domain identifier.
- **Low-level:** Low-level: static_assert over DomainId<I>.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequireSliderUnit`

```cpp
template <typename U> constexpr void RequireSliderUnit() noexcept {
```

- **What:** What: guard: fails compilation unless U is a slider unit.
- **Low-level:** Low-level: static_assert over the SliderUnit<U> concept.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequireDamage`

```cpp
template <typename T> constexpr void RequireDamage(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is dota::Damage.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, Damage>.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

## `dota::RequireSpeed`

```cpp
template <typename T> constexpr void RequireSpeed(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is dota::Speed.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, Speed>.
- **Cost:** compile time only, no runtime code.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time only, no runtime code.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).