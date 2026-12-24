# API: `sdk/include/dota/talent_bonus.hpp`

## `dota::TalentBonus::ValueAt`

```cpp
float ValueAt(uint32_t level) const noexcept {
```

- **What:** What: talent contribution at 1-based `level` (gains minus base).
- **Low-level:** Low-level: values::AtGains minus values::At (clamped to the last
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

- **What:** What: every (ability, special) pair the talent boosts (empty when none).
- **Low-level:** Low-level: one linear scan of the generated specials rows matching
- **Cost:** O(rows) once per call; constant data, thread-safe.
- **Thread:** any thread; static table data.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(rows) once per call; constant data, thread-safe.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).