# API: `sdk/include/dota/units.hpp`

## `dota::Distance::Sqr`

```cpp
constexpr float Sqr() const noexcept { return units * units; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Distance::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return units > 0.0f; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Distance::Clamp`

```cpp
constexpr Distance Clamp(Distance lo, Distance hi) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Duration::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return seconds > 0.0f; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Duration::ToTicks`

```cpp
constexpr int32_t ToTicks(float tick_dt = 1.0f / 30.0f) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Speed::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return ups > 0.0f; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AngleDeg::Normalized`

```cpp
constexpr AngleDeg Normalized() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::AngleDeg::DeltaTo`

```cpp
constexpr AngleDeg DeltaTo(AngleDeg target) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Mana::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return value > 0.0f; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Mana::RatioTo`

```cpp
constexpr float RatioTo(Mana max_val) const noexcept { return max_val.value > 0.0f ? (value / max_val.value) : 0.0f; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Mana::PctOf`

```cpp
constexpr float PctOf(Mana max_val) const noexcept { return RatioTo(max_val) * 100.0f; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Health::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return value > 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Health::RatioTo`

```cpp
constexpr float RatioTo(Health max_val) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Health::PctOf`

```cpp
constexpr float PctOf(Health max_val) const noexcept { return RatioTo(max_val) * 100.0f; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Damage::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return value > 0.0f; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Damage::RatioTo`

```cpp
constexpr float RatioTo(Damage max_val) const noexcept { return max_val.value > 0.0f ? (value / max_val.value) : 0.0f; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Damage::PctOf`

```cpp
constexpr float PctOf(Damage max_val) const noexcept { return RatioTo(max_val) * 100.0f; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Percent::FromRatio`

```cpp
static constexpr Percent FromRatio(float r) noexcept { return Percent{r * 100.0f}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Percent::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return value > 0.0f; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Gold::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return amount > 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::Stacks::IsPositive`

```cpp
constexpr bool IsPositive() const noexcept { return count > 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
