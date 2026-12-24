# API: `sdk/include/dota/damage.hpp`

## `dota::damage::MakeDamageInstance`

```cpp
inline DamageInstance MakeDamageInstance(CNPC attacker, CAbility ability, CNPC victim) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::damage::EvalDamageInstance`

```cpp
inline DamageReport EvalDamageInstance(const DamageInstance &in) noexcept;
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

## `dota::damage::Predict`

```cpp
inline fn::Estimate<Damage> Predict(CNPC src, CAbility spell, CNPC dst) noexcept {
```

- **What:** What: прогноз урона как значение с доверием (план v3 O-07): итог
- **Low-level:** Low-level: EvalDamageInstance, без новых вербов и формул.
- **Cost:** Cost: как один EvalDamage; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей.

## `dota::damage::Predict`

```cpp
inline fn::Estimate<Damage> Predict(CNPC src, const DamageInstance &in, CNPC dst) noexcept {
```

- **What:** What: то же для безабилочного инстанса (чистый/физ/маг урон, снятие здоровья).
- **Low-level:** Low-level: EvalDamageInstance, без новых вербов и формул.
- **Cost:** Cost: как один EvalDamageInstance; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей.

## `dota::damage::RawHealAmount`

```cpp
inline Health RawHealAmount(CAbility spell) noexcept {
```

- **What:** What: плоская величина лечения способности (план v3 A-06, heal-сторона
- **Low-level:** Low-level: CAbility::Special, без новых вербов и формул.
- **Cost:** Cost: до трёх чтений спецов; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей.

## `dota::damage::PredictHeal`

```cpp
inline fn::Estimate<Health> PredictHeal(CNPC src, CAbility spell, CNPC dst) noexcept {
```

- **What:** What: прогноз лечения как значение с доверием — симметрия Predict
- **Low-level:** Low-level: RawHealAmount, без новых вербов и формул.
- **Cost:** Cost: как RawHealAmount; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей.

## `dota::damage::Kills`

```cpp
inline bool Kills(CNPC src, CAbility spell, CNPC dst) noexcept {
```

- **What:** What: убьёт ли каст с учётом регена цели до попадания
- **Low-level:** Low-level: EvalDamage + HealthPrediction::PredictHP на DeliveryDelay кастера.
- **Cost:** Cost: один EvalDamage плюс прогноз HP; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей.

## `dota::damage::EvalDamageInstance`

```cpp
inline DamageReport EvalDamageInstance(const DamageInstance &in) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
