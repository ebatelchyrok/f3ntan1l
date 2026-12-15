# API: `sdk/include/dota/ability_values.hpp`

## `dota::values::FindRow`

```cpp
constexpr const ability_specials::AbilitySpecialRow* FindRow( std::string_view ability, std::string_view key) noexcept {
```

- **What:** What: find the generated specials row for (ability, special) KV names.
- **Low-level:** Low-level: none (pure over generated constexpr tables).
- **Cost:** Cost: one constexpr binary search; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state).

## `dota::values::SampleRun`

```cpp
constexpr float SampleRun(ability_specials::PoolSpan span, uint32_t level, const float* pool) noexcept {
```

- **What:** What: sample one upgrade run at a 1-based level, clamped to the last entry.
- **Low-level:** Low-level: none (pure over generated constexpr pool).
- **Cost:** Cost: O(1); free at runtime after const-eval.
- **Thread:** Thread: any (no shared state).

## `dota::values::Resolve`

```cpp
constexpr float Resolve(const ability_specials::AbilitySpecialRow* row, uint32_t level, Gains gains, const float* pool = ability_specials::kAbilitySpecialValuePool) noexcept {
```

- **What:** What: resolve a specials row at a level with upgrade gains applied.
- **Low-level:** Low-level: none (pure over generated constexpr tables).
- **Cost:** Cost: O(1) span samples; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state).

## `dota::values::At`

```cpp
constexpr float At(std::string_view ability, std::string_view key, uint32_t level) noexcept {
```

- **What:** What: resolve (ability, special) KV names at a level, no upgrades.
- **Low-level:** Low-level: none (pure over generated constexpr tables).
- **Cost:** Cost: one binary search + O(1) samples; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state).

## `dota::values::AtGains`

```cpp
constexpr float AtGains(std::string_view ability, std::string_view key, uint32_t level, Gains gains) noexcept {
```

- **What:** What: resolve (ability, special) KV names at a level with upgrade gains.
- **Low-level:** Low-level: none (pure over generated constexpr tables).
- **Cost:** Cost: one binary search + O(1) samples; free at runtime after const-eval.
- **Thread:** Thread: any (no shared state).
