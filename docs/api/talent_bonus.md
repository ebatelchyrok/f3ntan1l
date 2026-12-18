# API: `sdk/include/dota/talent_bonus.hpp`

## `dota::TalentBonus::ValueAt`

```cpp
float ValueAt(uint32_t level) const noexcept {
```

- **What:** What: talent contribution at 1-based `level` (gains minus base).
- **Low-level:** Low-level: values::AtGains minus values::At (clamped to the last
- **Cost:** Cost: two binary searches + O(1) samples; constant data.
- **Thread:** Thread: any thread; static table data.

## `dota::TalentBonusesFor`

```cpp
inline fn::SmallVec<TalentBonus, 8> TalentBonusesFor(AbilityId talent) noexcept {
```

- **What:** What: every (ability, special) pair the talent boosts (empty when none).
- **Low-level:** Low-level: one linear scan of the generated specials rows matching bound below cannot trigger today; it only keeps the inline storage
- **Cost:** Cost: O(rows) once per call; constant data, thread-safe.
- **Thread:** Cost: O(rows) once per call; constant data, thread-safe. Thread: any thread; static table data.
