# API: `sdk/include/dota/human_errors.hpp`

## `dota::RequireDistance`

```cpp
template <typename T> constexpr void RequireDistance(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is dota::Distance.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, Distance>.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireDuration`

```cpp
template <typename T> constexpr void RequireDuration(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is dota::Duration.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, Duration>.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireSameUnits`

```cpp
template <typename A, typename B> constexpr void RequireSameUnits(const A &, const B &) noexcept {
```

- **What:** What: guard: fails compilation when A and B use different units.
- **Low-level:** Low-level: static_assert over UnitQuantity<A/B> and same decayed type.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequirePercent`

```cpp
template <typename T> constexpr void RequirePercent(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is dota::Percent.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, Percent>.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireGold`

```cpp
template <typename T> constexpr void RequireGold(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is dota::Gold.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, Gold>.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireAbilityId`

```cpp
template <typename T> constexpr void RequireAbilityId(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is a typed AbilityId.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, AbilityId>.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireItemId`

```cpp
template <typename T> constexpr void RequireItemId(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is a typed ItemId.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, ItemId>.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireBuffId`

```cpp
template <typename T> constexpr void RequireBuffId(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is a typed BuffId.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, BuffId>.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireDomainId`

```cpp
template <typename T> constexpr void RequireDomainId() noexcept {
```

- **What:** What: guard: fails compilation unless T is a domain identifier.
- **Low-level:** Low-level: static_assert over the DomainId<T> concept.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireSameDomainId`

```cpp
template <typename A, typename B> constexpr void RequireSameDomainId(const A &, const B &) noexcept {
```

- **What:** What: guard: fails compilation when A and B are ids of different catalogs.
- **Low-level:** Low-level: static_assert over DomainId<A/B> and same decayed type.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireOrderTarget`

```cpp
template <typename T> constexpr void RequireOrderTarget(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is an order target entity.
- **Low-level:** Low-level: static_assert over the OrderTarget<T> concept.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireGameThread`

```cpp
template <typename Sched> constexpr void RequireGameThread() noexcept {
```

- **What:** What: guard: fails compilation unless Sched can emit orders (game thread).
- **Low-level:** Low-level: static_assert over the GameThreadScheduler<Sched> concept.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** What: guard: fails compilation unless Sched can emit orders (game thread). Low-level: static_assert over the GameThreadScheduler<Sched> concept. Thread: any for the guard itself (constant-evaluated); the guarded verb needs a game-thread scheduler with kCanEmitOrders.
- **Unit:** void (тип возврата)
- **Thread level:** Game
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireVecPolicy`

```cpp
template <typename P> constexpr void RequireVecPolicy() noexcept {
```

- **What:** What: guard: fails compilation unless P is an fn::Vec memory policy.
- **Low-level:** Low-level: static_assert over the VecMemPolicy<P> concept.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireOwnedStorage`

```cpp
template <typename T> constexpr void RequireOwnedStorage() noexcept {
```

- **What:** What: guard: fails compilation when T is a short-lived view.
- **Low-level:** Low-level: static_assert over !ShortView<T>.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequirePluginState`

```cpp
template <typename T> constexpr void RequirePluginState() noexcept {
```

- **What:** What: guard: fails compilation unless T is valid plugin state.
- **Low-level:** Low-level: static_assert over the PluginState<T> concept.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireReloadableState`

```cpp
template <typename T> constexpr void RequireReloadableState() noexcept {
```

- **What:** What: guard: fails compilation unless T survives hot reload.
- **Low-level:** Low-level: static_assert over the ReloadableState<T> concept.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireConfigField`

```cpp
template <typename T> constexpr void RequireConfigField() noexcept {
```

- **What:** What: guard: fails compilation unless T is a plugin config field.
- **Low-level:** Low-level: static_assert over the ConfigField<T> concept.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequirePriorityId`

```cpp
template <typename I> constexpr void RequirePriorityId() noexcept {
```

- **What:** What: guard: fails compilation unless I is a domain identifier.
- **Low-level:** Low-level: static_assert over DomainId<I>.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireSliderUnit`

```cpp
template <typename U> constexpr void RequireSliderUnit() noexcept {
```

- **What:** What: guard: fails compilation unless U is a slider unit.
- **Low-level:** Low-level: static_assert over the SliderUnit<U> concept.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireDamage`

```cpp
template <typename T> constexpr void RequireDamage(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is dota::Damage.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, Damage>.
- **Cost:** Cost: compile time only, no runtime code.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time only, no runtime code.
- **Source:** —
- **Since:** build 11300839

## `dota::RequireSpeed`

```cpp
template <typename T> constexpr void RequireSpeed(const T &) noexcept {
```

- **What:** What: guard: fails compilation unless T is dota::Speed.
- **Low-level:** Low-level: static_assert over std::is_same_v<T, Speed>.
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