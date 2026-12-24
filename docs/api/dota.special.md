# API: `sdk/include/dota/special.hpp`

## `dota::Special::Data`

```cpp
constexpr const SpecialData* Data() const noexcept { return data_; }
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

## `dota::Special::AtLevel`

```cpp
T AtLevel(uint32_t n) const noexcept { return sample(data_ ? data_->base : SpecialSpan{}, n); }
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

## `dota::Special::Base`

```cpp
T Base() const noexcept { return sample(data_ ? data_->base : SpecialSpan{}, level()); }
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

## `dota::Special::Scepter`

```cpp
fn::Option<T> Scepter() const noexcept {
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

## `dota::Special::Shard`

```cpp
fn::Option<T> Shard() const noexcept {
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

## `dota::Special::WithTalent`

```cpp
T WithTalent() const noexcept {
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

## `dota::Special::sample`

```cpp
private: static T sample(SpecialSpan s, uint32_t n) noexcept {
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

## `dota::Special::add`

```cpp
static T add(SpecialSpan base, SpecialSpan delta, uint32_t lvl) noexcept {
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

## `dota::Special::level`

```cpp
uint32_t level() const noexcept {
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

## `dota::HasScepterData`

```cpp
constexpr bool HasScepterData(AbilityId id) noexcept {
```

- **What:** What: true when the generated specials table carries a scepter delta for `id`.
- **Low-level:** Low-level: linear scan of ability_specials::kAbilitySpecialRows; no verbs.
- **Cost:** O(row count), no allocation, no locks.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(row count), no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::HasShardData`

```cpp
constexpr bool HasShardData(AbilityId id) noexcept {
```

- **What:** What: true when the generated specials table carries a shard delta for `id`.
- **Low-level:** Low-level: linear scan of ability_specials::kAbilitySpecialRows; no verbs.
- **Cost:** O(row count), no allocation, no locks.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(row count), no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::UpgradedAbility::Id`

```cpp
constexpr AbilityId Id() const noexcept { return id_; }
```

- **What:** What: ability id carried by this upgrade view.
- **Low-level:** Low-level: field read; no verbs.
- **Cost:** no allocation; constant data.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation; constant data.
- **Source:** —
- **Since:** —

## `dota::UpgradedAbility::UsesScepter`

```cpp
constexpr bool UsesScepter() const noexcept { return scepter_; }
```

- **What:** What: whether this view applies the scepter gain.
- **Low-level:** Low-level: field read; no verbs.
- **Cost:** no allocation; constant data.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation; constant data.
- **Source:** —
- **Since:** —

## `dota::UpgradedAbility::UsesShard`

```cpp
constexpr bool UsesShard() const noexcept { return shard_; }
```

- **What:** What: whether this view applies the shard gain.
- **Low-level:** Low-level: field read; no verbs.
- **Cost:** no allocation; constant data.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — no allocation; constant data.
- **Source:** —
- **Since:** —

## `dota::UpgradedAbility::SpecialRaw`

```cpp
constexpr float SpecialRaw(SpecialKey key, uint32_t level) const noexcept {
```

- **What:** What: table value of one special at 1-based `level` with the view's gains.
- **Low-level:** Low-level: values::AtGains over the generated specials table; no verbs.
- **Cost:** O(row scan), no allocation.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(row scan), no allocation.
- **Source:** —
- **Since:** —

## `dota::UpgradedAbility::Special`

```cpp
template <SpecialKey Key> constexpr SpecialType<Key> Special(uint32_t level) const noexcept {
```

- **What:** What: typed table value of one special at 1-based `level` with the view's gains.
- **Low-level:** Low-level: SpecialRaw plus SpecialFromFloat conversion; no verbs.
- **Cost:** O(row scan), no allocation.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(row scan), no allocation.
- **Source:** —
- **Since:** —

## `dota::UpgradedAbility::Special`

```cpp
constexpr float Special(SpecialKey key, uint32_t level) const noexcept {
```

- **What:** What: table value of one special at 1-based `level` with the view's gains.
- **Low-level:** Low-level: SpecialRaw over the generated specials table; no verbs.
- **Cost:** O(row scan), no allocation.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(row scan), no allocation.
- **Source:** —
- **Since:** —

## `dota::UpgradedAbility::Cooldown`

```cpp
constexpr Duration Cooldown(uint32_t level) const noexcept {
```

- **What:** What: table cooldown at 1-based `level` with the view's gains.
- **Low-level:** Low-level: SpecialRaw on the AbilityCooldown special; no verbs.
- **Cost:** O(row scan), no allocation.
- **Thread:** any thread.
- **Unit:** Duration
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(row scan), no allocation.
- **Source:** kv SpecialKey::AbilityCooldown (scripts/npc/npc_abilities.txt + npc_items.txt)
- **Since:** —

## `dota::UpgradedAbility::Upgraded`

```cpp
bool Upgraded() const noexcept {
```

- **What:** What: whether the owner currently carries the matching scepter/shard upgrade.
- **Low-level:** Low-level: Ability_GetOwnerNPC plus NPC_HasScepter/NPC_HasShard verbs.
- **Cost:** up to three verbs, no allocation.
- **Thread:** any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any tick phase that may read entities.
- **Price:** Costly — up to three verbs, no allocation.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).