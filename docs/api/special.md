# API: `sdk/include/dota/special.hpp`

## `dota::HasScepterData`

```cpp
constexpr bool HasScepterData(AbilityId id) noexcept {
```

- **What:** What: true when the generated specials table carries a scepter delta for `id`.
- **Low-level:** below and the typed accessors can never disagree. Low-level: linear scan of ability_specials::kAbilitySpecialRows; no verbs.
- **Cost:** Cost: O(row count), no allocation, no locks.
- **Thread:** Thread: any thread.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(row count), no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::HasShardData`

```cpp
constexpr bool HasShardData(AbilityId id) noexcept {
```

- **What:** What: true when the generated specials table carries a shard delta for `id`.
- **Low-level:** Low-level: linear scan of ability_specials::kAbilitySpecialRows; no verbs.
- **Cost:** Cost: O(row count), no allocation, no locks.
- **Thread:** Thread: any thread.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(row count), no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::UpgradedAbility::Id`

```cpp
constexpr AbilityId Id() const noexcept { return id_; }
```

- **What:** What: ability id carried by this upgrade view.
- **Low-level:** Low-level: field read; no verbs.
- **Cost:** Cost: no allocation; constant data.
- **Thread:** Thread: any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; constant data.
- **Source:** —
- **Since:** build 11300839

## `dota::UpgradedAbility::UsesScepter`

```cpp
constexpr bool UsesScepter() const noexcept { return scepter_; }
```

- **What:** What: whether this view applies the scepter gain.
- **Low-level:** Low-level: field read; no verbs.
- **Cost:** Cost: no allocation; constant data.
- **Thread:** Thread: any thread.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; constant data.
- **Source:** —
- **Since:** build 11300839

## `dota::UpgradedAbility::UsesShard`

```cpp
constexpr bool UsesShard() const noexcept { return shard_; }
```

- **What:** What: whether this view applies the shard gain.
- **Low-level:** Low-level: field read; no verbs.
- **Cost:** Cost: no allocation; constant data.
- **Thread:** Thread: any thread.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; constant data.
- **Source:** —
- **Since:** build 11300839

## `dota::UpgradedAbility::SpecialRaw`

```cpp
constexpr float SpecialRaw(SpecialKey key, uint32_t level) const noexcept {
```

- **What:** What: table value of one special at 1-based `level` with the view's gains.
- **Low-level:** Low-level: values::AtGains over the generated specials table; no verbs.
- **Cost:** Cost: O(row scan), no allocation.
- **Thread:** Thread: any thread.
- **Unit:** float
- **Thread level:** Any
- **Phase:** —
- **Price:** O(row scan), no allocation.
- **Source:** kv SpecialKey (npc_abilities.txt / npc_items.txt AbilitySpecial)
- **Since:** build 11300839

## `dota::UpgradedAbility::Special`

```cpp
template <SpecialKey Key> constexpr SpecialType<Key> Special(uint32_t level) const noexcept {
```

- **What:** What: typed table value of one special at 1-based `level` with the view's gains.
- **Low-level:** Low-level: SpecialRaw plus SpecialFromFloat conversion; no verbs.
- **Cost:** Cost: O(row scan), no allocation.
- **Thread:** Thread: any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(row scan), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::UpgradedAbility::Special`

```cpp
constexpr float Special(SpecialKey key, uint32_t level) const noexcept {
```

- **What:** What: table value of one special at 1-based `level` with the view's gains.
- **Low-level:** Low-level: SpecialRaw over the generated specials table; no verbs.
- **Cost:** Cost: O(row scan), no allocation.
- **Thread:** Thread: any thread.
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(row scan), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::UpgradedAbility::Cooldown`

```cpp
constexpr Duration Cooldown(uint32_t level) const noexcept {
```

- **What:** What: table cooldown at 1-based `level` with the view's gains.
- **Low-level:** Low-level: SpecialRaw on the AbilityCooldown special; no verbs.
- **Cost:** Cost: O(row scan), no allocation.
- **Thread:** Thread: any thread.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(row scan), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::UpgradedAbility::Upgraded`

```cpp
bool Upgraded() const noexcept {
```

- **What:** What: whether the owner currently carries the matching scepter/shard upgrade.
- **Low-level:** Low-level: Ability_GetOwnerNPC plus NPC_HasScepter/NPC_HasShard verbs.
- **Cost:** Cost: up to three verbs, no allocation.
- **Thread:** Thread: any tick phase that may read entities.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** any tick phase that may read entities.
- **Price:** up to three verbs, no allocation.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*