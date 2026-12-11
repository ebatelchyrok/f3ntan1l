# API: `sdk/include/dota/traits.hpp`

## `dota::traits::INuke::Hash`

```cpp
static constexpr Hash32 kAbilityDamageKey = Hash();
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::traits::INuke::EffectiveDamage`

```cpp
float EffectiveDamage(CNPC target) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::traits::INuke::EffectiveDamageTyped`

```cpp
Damage EffectiveDamageTyped(CNPC target) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::traits::INuke::TimeToImpact`

```cpp
float TimeToImpact(Vector target_pos) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::traits::IDisable::EffectiveDuration`

```cpp
float EffectiveDuration(CNPC target) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::traits::IDisable::EffectiveDurationTyped`

```cpp
Duration EffectiveDurationTyped(CNPC target) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::traits::IShieldOrSave::AbsorbCapacity`

```cpp
float AbsorbCapacity() const noexcept { return absorb_capacity; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::traits::IShieldOrSave::AbsorbCapacityTyped`

```cpp
Health AbsorbCapacityTyped() const noexcept { return Health{static_cast<int32_t>(absorb_capacity)}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::traits::IDisplacement::MaxReach`

```cpp
float MaxReach() const noexcept { return max_reach; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::traits::IDisplacement::MaxReachTyped`

```cpp
Distance MaxReachTyped() const noexcept { return Distance{max_reach}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::traits::IDisplacement::DodgesProjectiles`

```cpp
bool DodgesProjectiles() const noexcept { return dodges_projectiles; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::traits::IHeal::EffectiveHeal`

```cpp
float EffectiveHeal(CNPC target) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::traits::IHeal::EffectiveHealTyped`

```cpp
Health EffectiveHealTyped(CNPC target) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::traits::IManaRestore::Amount`

```cpp
float Amount() const noexcept { return base_mana; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::traits::IManaRestore::AmountTyped`

```cpp
Mana AmountTyped() const noexcept { return Mana{base_mana}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
