# API: `sdk/include/dota/ability_traits.hpp`

## `dota::traits::TargetOf`

```cpp
constexpr Target TargetOf(Enum::AbilityBehavior behavior) noexcept {
```

- **What:** What: map behavior flags to the targeting kind (mirrors the K6 generator rule).
- **Low-level:** Low-level: none (pure over Enum::AbilityBehavior bits).
- **Cost:** Cost: O(1) bit tests; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) bit tests; free at runtime after const-eval.
- **Source:** —
- **Since:** build 11300839

## `dota::traits::SpecOf`

```cpp
constexpr const db::AbilitySpec* SpecOf(AbilityId id) noexcept {
```

- **What:** What: generated spec row for an ability, nullptr when unknown.
- **Low-level:** Low-level: none (pure over generated constexpr table).
- **Cost:** Cost: one constexpr binary search; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one constexpr binary search; free at runtime after const-eval.
- **Source:** db::AbilitySpec
- **Since:** build 11300839

## `dota::traits::TargetOfAbility`

```cpp
constexpr Target TargetOfAbility(AbilityId id) noexcept {
```

- **What:** What: targeting kind of an ability; unknown ids read as Passive.
- **Low-level:** Low-level: none (pure over generated constexpr table).
- **Cost:** Cost: one constexpr binary search; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one constexpr binary search; free at runtime after const-eval.
- **Source:** —
- **Since:** build 11300839

## `dota::traits::TargetOfItem`

```cpp
constexpr Target TargetOfItem(ItemId id) noexcept {
```

- **What:** What: targeting kind of an item; unknown ids read as Passive.
- **Low-level:** Low-level: none (pure over generated constexpr table).
- **Cost:** Cost: one constexpr binary search; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one constexpr binary search; free at runtime after const-eval.
- **Source:** —
- **Since:** build 11300839

## `dota::traits::AcceptsUnitTarget`

```cpp
constexpr bool AcceptsUnitTarget(Enum::AbilityBehavior behavior) noexcept {
```

- **What:** What: true when the behavior flags accept a unit target.
- **Low-level:** Low-level: none (pure over Enum::AbilityBehavior bits).
- **Cost:** Cost: O(1); free at runtime after const-eval.
- **Thread:** Thread: any (no shared state). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1); free at runtime after const-eval.
- **Source:** —
- **Since:** build 11300839

## `dota::traits::AcceptsPointTarget`

```cpp
constexpr bool AcceptsPointTarget(Enum::AbilityBehavior behavior) noexcept {
```

- **What:** What: true when the behavior flags accept a point target.
- **Low-level:** Low-level: none (pure over Enum::AbilityBehavior bits).
- **Cost:** Cost: O(1); free at runtime after const-eval.
- **Thread:** Thread: any (no shared state). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1); free at runtime after const-eval.
- **Source:** —
- **Since:** build 11300839

## `dota::traits::DamageTypeOf`

```cpp
constexpr Enum::DamageType DamageTypeOf(AbilityId id) noexcept {
```

- **What:** What: damage type of an ability; unknown ids read as zero (no damage).
- **Low-level:** Low-level: none (pure over generated constexpr table).
- **Cost:** Cost: one constexpr binary search; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state). Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** one constexpr binary search; free at runtime after const-eval.
- **Source:** offline fields::DamageType
- **Since:** build 11300839

## `dota::traits::PiercesImmunityOf`

```cpp
constexpr bool PiercesImmunityOf(AbilityId id) noexcept {
```

- **What:** What: true when the ability pierces spell immunity; false when unknown.
- **Low-level:** Low-level: none (pure over generated constexpr table).
- **Cost:** Cost: one constexpr binary search; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one constexpr binary search; free at runtime after const-eval.
- **Source:** —
- **Since:** build 11300839

## `dota::traits::IsChannelledAbility`

```cpp
constexpr bool IsChannelledAbility(AbilityId id) noexcept {
```

- **What:** What: true when the ability is channelled; false when unknown.
- **Low-level:** Low-level: none (pure over generated constexpr table).
- **Cost:** Cost: one constexpr binary search; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one constexpr binary search; free at runtime after const-eval.
- **Source:** —
- **Since:** build 11300839

## `dota::traits::HasScepterUpgradeOf`

```cpp
constexpr bool HasScepterUpgradeOf(AbilityId id) noexcept {
```

- **What:** What: true when the ability has an Aghanim's Scepter upgrade; false when unknown.
- **Low-level:** Low-level: none (pure over generated constexpr table).
- **Cost:** Cost: one constexpr binary search; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one constexpr binary search; free at runtime after const-eval.
- **Source:** —
- **Since:** build 11300839

## `dota::traits::HasShardUpgradeOf`

```cpp
constexpr bool HasShardUpgradeOf(AbilityId id) noexcept {
```

- **What:** What: true when the ability has an Aghanim's Shard upgrade; false when unknown.
- **Low-level:** Low-level: none (pure over generated constexpr table).
- **Cost:** Cost: one constexpr binary search; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one constexpr binary search; free at runtime after const-eval.
- **Source:** —
- **Since:** build 11300839

## `dota::traits::ItemSavesAs`

```cpp
constexpr bool ItemSavesAs(ItemId id, Enum::SaveKind kind) noexcept {
```

- **What:** What: true when the item carries the given save kind (dispel/reflect/immune).
- **Low-level:** Low-level: none (pure over generated constexpr table).
- **Cost:** Cost: one constexpr binary search; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one constexpr binary search; free at runtime after const-eval.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).