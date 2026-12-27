# API: `sdk/include/dota/talent_bonus.hpp`

## `dota::TalentBonus::ValueAt`

```cpp
float ValueAt(uint32_t level) const noexcept {
```

- **What:** talent contribution at 1-based `level` (gains minus base).
- **Low-level:** values::AtGains minus values::At (clamped to the last table entry, same as the free functions).
- **Cost:** two binary searches + O(1) samples; constant data.
- **Thread:** any thread; static table data.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — two binary searches + O(1) samples; constant data.
- **Source:** kv SpecialKey (npc_abilities.txt / npc_items.txt AbilitySpecial)
- **Since:** —

## `dota::TalentBonusesFor`

```cpp
inline fn::SmallVec<TalentBonus, 8> TalentBonusesFor(AbilityId talent) noexcept {
```

- **What:** every (ability, special) pair the talent boosts (empty when none).
- **Low-level:** one linear scan of the generated specials rows matching talent_hash; no verbs, no allocation beyond the inline SmallVec.
- **Cost:** O(rows) once per call; constant data, thread-safe.
- **Thread:** any thread; static table data.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(rows) once per call; constant data, thread-safe.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).