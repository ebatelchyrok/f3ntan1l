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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

## `dota::damage::Predict`

```cpp
inline fn::Estimate<Damage> Predict(CNPC src, CAbility spell, CNPC dst) noexcept {
```

- **What:** прогноз урона как значение с доверием (план v3 O-07): итог EvalDamageInstance плюс честность. Доверие 1.0 — детерминированный исход, 0.0 — невалидный вход; модель — predict::kModelFormula (статика формул, не позиционный трекинг).
- **Low-level:** EvalDamageInstance, без новых вербов и формул.
- **Cost:** как один EvalDamage; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** Damage (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — как один EvalDamage; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::damage::Predict`

```cpp
inline fn::Estimate<Damage> Predict(CNPC src, const DamageInstance &in, CNPC dst) noexcept {
```

- **What:** то же для безабилочного инстанса (чистый/физ/маг урон, снятие здоровья).
- **Low-level:** EvalDamageInstance, без новых вербов и формул.
- **Cost:** как один EvalDamageInstance; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** Damage (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — как один EvalDamageInstance; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::damage::RawHealAmount`

```cpp
inline Health RawHealAmount(CAbility spell) noexcept {
```

- **What:** плоская величина лечения способности (план v3 A-06, heal-сторона Predict): первый положительный спец-ключ из Heal/HealAmount/HealthRestore. Процентные ключи (HealPct и подобные) — другая семантика, не читаются.
- **Low-level:** CAbility::Special, без новых вербов и формул.
- **Cost:** до трёх чтений спецов; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** Health
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — до трёх чтений спецов; без аллокаций.
- **Source:** kv SpecialKey::Heal (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::HealAmount (scripts/npc/npc_abilities.txt + npc_items.txt); kv SpecialKey::HealthRestore (scripts/npc/npc_abilities.txt + npc_items.txt)
- **Since:** —

## `dota::damage::PredictHeal`

```cpp
inline fn::Estimate<Health> PredictHeal(CNPC src, CAbility spell, CNPC dst) noexcept {
```

- **What:** прогноз лечения как значение с доверием — симметрия Predict
- **Low-level:** RawHealAmount, без новых вербов и формул.
- **Cost:** как RawHealAmount; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** Health (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — как RawHealAmount; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::damage::Kills`

```cpp
inline bool Kills(CNPC src, CAbility spell, CNPC dst) noexcept {
```

- **What:** убьёт ли каст с учётом регена цели до попадания (план v3 A-06: finger.Kills(target)).
- **Low-level:** EvalDamage + HealthPrediction::PredictHP на DeliveryDelay кастера.
- **Cost:** один EvalDamage плюс прогноз HP; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — один EvalDamage плюс прогноз HP; без аллокаций.
- **Source:** —
- **Since:** —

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
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).