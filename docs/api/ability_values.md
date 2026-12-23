# API: `sdk/include/dota/ability_values.hpp`

## `dota::values::FindRow`

```cpp
constexpr const ability_specials::AbilitySpecialRow* FindRow( uint32_t ability_hash, uint32_t key_hash) noexcept {
```

- **What:** What: find the generated specials row for a pre-hashed (ability, key) pair.
- **Low-level:** Low-level: none (pure over generated constexpr tables).
- **Cost:** Cost: one constexpr binary search; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one constexpr binary search; free at runtime after const-eval.
- **Source:** —
- **Since:** build 11300839

## `dota::values::FindRow`

```cpp
constexpr const ability_specials::AbilitySpecialRow* FindRow( AbilityId ability, SpecialKey key) noexcept {
```

- **What:** What: find the generated specials row for an ability and special key.
- **Low-level:** Low-level: none (pure over generated constexpr tables).
- **Cost:** Cost: one constexpr binary search; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one constexpr binary search; free at runtime after const-eval.
- **Source:** —
- **Since:** build 11300839

## `dota::values::FindRow`

```cpp
constexpr const ability_specials::AbilitySpecialRow* FindRow( ItemId item, SpecialKey key) noexcept {
```

- **What:** What: find the generated specials row for an item and special key.
- **Low-level:** Low-level: none (pure over generated constexpr tables).
- **Cost:** Cost: one constexpr binary search; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one constexpr binary search; free at runtime after const-eval.
- **Source:** —
- **Since:** build 11300839

## `dota::values::SampleRun`

```cpp
constexpr float SampleRun(ability_specials::PoolSpan span, uint32_t level, const float* pool) noexcept {
```

- **What:** What: sample one upgrade run at a 1-based level, clamped to the last entry.
- **Low-level:** Low-level: none (pure over generated constexpr pool).
- **Cost:** Cost: O(1); free at runtime after const-eval.
- **Thread:** Thread: any (no shared state).
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1); free at runtime after const-eval.
- **Source:** —
- **Since:** build 11300839

## `dota::values::Resolve`

```cpp
constexpr float Resolve(const ability_specials::AbilitySpecialRow* row, uint32_t level, Gains gains, const float* pool = ability_specials::kAbilitySpecialValuePool) noexcept {
```

- **What:** What: resolve a specials row at a level with upgrade gains applied.
- **Low-level:** Low-level: none (pure over generated constexpr tables).
- **Cost:** Cost: O(1) span samples; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state).
- **Unit:** float (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) span samples; free at runtime after const-eval.
- **Source:** —
- **Since:** build 11300839

## `dota::values::At`

```cpp
constexpr float At(AbilityId ability, SpecialKey key, uint32_t level) noexcept {
```

- **What:** What: resolve an ability special at a level, no upgrades.
- **Low-level:** Low-level: none (pure over generated constexpr tables).
- **Cost:** Cost: one binary search + O(1) samples; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state).
- **Unit:** float
- **Thread level:** Any
- **Phase:** —
- **Price:** one binary search + O(1) samples; free at runtime after const-eval.
- **Source:** kv SpecialKey (npc_abilities.txt / npc_items.txt AbilitySpecial)
- **Since:** build 11300839

## `dota::values::At`

```cpp
constexpr float At(ItemId item, SpecialKey key, uint32_t level) noexcept {
```

- **What:** What: resolve an item special at a level, no upgrades.
- **Low-level:** Low-level: none (pure over generated constexpr tables).
- **Cost:** Cost: one binary search + O(1) samples; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state).
- **Unit:** float
- **Thread level:** Any
- **Phase:** —
- **Price:** one binary search + O(1) samples; free at runtime after const-eval.
- **Source:** kv SpecialKey (npc_abilities.txt / npc_items.txt AbilitySpecial)
- **Since:** build 11300839

## `dota::values::AtGains`

```cpp
constexpr float AtGains(AbilityId ability, SpecialKey key, uint32_t level, Gains gains) noexcept {
```

- **What:** What: resolve an ability special at a level with upgrade gains.
- **Low-level:** Low-level: none (pure over generated constexpr tables).
- **Cost:** Cost: one binary search + O(1) samples; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state).
- **Unit:** float
- **Thread level:** Any
- **Phase:** —
- **Price:** one binary search + O(1) samples; free at runtime after const-eval.
- **Source:** kv SpecialKey (npc_abilities.txt / npc_items.txt AbilitySpecial)
- **Since:** build 11300839

## `dota::values::AtGains`

```cpp
constexpr float AtGains(ItemId item, SpecialKey key, uint32_t level, Gains gains) noexcept {
```

- **What:** What: resolve an item special at a level with upgrade gains.
- **Low-level:** Low-level: none (pure over generated constexpr tables).
- **Cost:** Cost: one binary search + O(1) samples; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state).
- **Unit:** float
- **Thread level:** Any
- **Phase:** —
- **Price:** one binary search + O(1) samples; free at runtime after const-eval.
- **Source:** kv SpecialKey (npc_abilities.txt / npc_items.txt AbilitySpecial)
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*