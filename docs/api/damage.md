# API: `sdk/include/dota/damage.hpp`

## `dota::damage::MakeDamageInstance`

```cpp
inline DamageInstance MakeDamageInstance(CNPC attacker, CAbility ability, CNPC victim) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::damage::EvalDamage`

```cpp
inline DamageReport EvalDamage(CNPC src, CAbility spell, CNPC dst) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::damage::EvalAttackDamage`

```cpp
inline Damage EvalAttackDamage(CNPC src, CNPC dst) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::damage::TimeToKill`

```cpp
inline Duration TimeToKill(CNPC src, CNPC dst, std::span<const CAbility> spells) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::damage::EvalDamageInstance`

```cpp
inline DamageReport EvalDamageInstance(const DamageInstance &in) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
