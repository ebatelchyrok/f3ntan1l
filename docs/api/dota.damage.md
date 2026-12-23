# API: `sdk/include/dota/damage.hpp`

## `dota::damage::MakeDamageInstance`

```cpp
inline DamageInstance MakeDamageInstance(CNPC attacker, CAbility ability, CNPC victim) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Damage
- **Thread level:** Game
- **Phase:** —
- **Price:** —
- **Source:** kv SpecialKey::Damage; offline fields::DamageType
- **Since:** build 11300839

## `dota::damage::EvalDamageInstance`

```cpp
inline DamageReport EvalDamageInstance(const DamageInstance &in) noexcept;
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
- **Since:** build 11300839

## `dota::damage::EvalDamage`

```cpp
inline DamageReport EvalDamage(CNPC src, CAbility spell, CNPC dst) noexcept {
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
- **Since:** build 11300839

## `dota::damage::EvalAttackDamage`

```cpp
inline Damage EvalAttackDamage(CNPC src, CNPC dst) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Damage (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::damage::TimeToKill`

```cpp
inline Duration TimeToKill(CNPC src, CNPC dst, std::span<const CAbility> spells) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::damage::Predict`

```cpp
inline fn::Estimate<Damage> Predict(CNPC src, CAbility spell, CNPC dst) noexcept {
```

- **What:** What: прогноз урона как значение с доверием (план v3 O-07): итог
- **Low-level:** Low-level: EvalDamageInstance, без новых вербов и формул.
- **Cost:** Cost: как один EvalDamage; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** Damage (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** как один EvalDamage; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::damage::Predict`

```cpp
inline fn::Estimate<Damage> Predict(CNPC src, const DamageInstance &in, CNPC dst) noexcept {
```

- **What:** What: то же для безабилочного инстанса (чистый/физ/маг урон, снятие здоровья).
- **Low-level:** Low-level: EvalDamageInstance, без новых вербов и формул.
- **Cost:** Cost: как один EvalDamageInstance; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** Damage (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** как один EvalDamageInstance; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::damage::RawHealAmount`

```cpp
inline Health RawHealAmount(CAbility spell) noexcept {
```

- **What:** What: плоская величина лечения способности (план v3 A-06, heal-сторона
- **Low-level:** Low-level: CAbility::Special, без новых вербов и формул.
- **Cost:** Cost: до трёх чтений спецов; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** Health
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** до трёх чтений спецов; без аллокаций.
- **Source:** kv SpecialKey::Heal; kv SpecialKey::HealAmount; kv SpecialKey::HealthRestore
- **Since:** build 11300839

## `dota::damage::PredictHeal`

```cpp
inline fn::Estimate<Health> PredictHeal(CNPC src, CAbility spell, CNPC dst) noexcept {
```

- **What:** What: прогноз лечения как значение с доверием — симметрия Predict
- **Low-level:** Low-level: RawHealAmount, без новых вербов и формул.
- **Cost:** Cost: как RawHealAmount; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** Health (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** как RawHealAmount; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::damage::Kills`

```cpp
inline bool Kills(CNPC src, CAbility spell, CNPC dst) noexcept {
```

- **What:** What: убьёт ли каст с учётом регена цели до попадания
- **Low-level:** Low-level: EvalDamage + HealthPrediction::PredictHP на DeliveryDelay кастера.
- **Cost:** Cost: один EvalDamage плюс прогноз HP; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** один EvalDamage плюс прогноз HP; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::damage::EvalDamageInstance`

```cpp
inline DamageReport EvalDamageInstance(const DamageInstance &in) noexcept {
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
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).