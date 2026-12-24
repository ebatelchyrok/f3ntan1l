# API: `sdk/include/dota/fight_items.hpp`

## `dota::inv::CanSwap`

```cpp
inline bool CanSwap(CNPC me, CItem item, Enum::InventorySlot to) noexcept {
```

- **What:** What: можно ли переложить предмет (валиден, лежит у me, слот отличается).
- **Low-level:** Low-level: CItem::Slot + CNPC::GetItemInSlot, без новых вербов.
- **Cost:** Cost: до двух чтений инвентаря; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей.

## `dota::inv::Swap`

```cpp
inline bool Swap(CNPC me, Enum::InventorySlot from, Enum::InventorySlot to) noexcept {
```

- **What:** What: переложить предмет из слота в слот (профиль раскладки, kCapOrders).
- **Low-level:** Low-level: CanSwap-гарда, затем CNPC::SwapItems (MoveItem-ордер).
- **Cost:** Cost: гвард плюс один ордер; без аллокаций.
- **Thread:** Thread: game thread, фаза приказов; правило «не парковать нужный в бою

## `dota::fight::Threat`

```cpp
inline float Threat(CHero me, CNPC enemy) noexcept {
```

- **What:** What: угроза врага для выбора цели (больше — опаснее, план §24.11).
- **Low-level:** Low-level: combat::detail_combat::ScoreCandidate с HighestThreat, знак перевёрнут (там lower-is-better); иллюзии, неуязвимые, мёртвые,
- **Cost:** Cost: чтения урона/уровня/позиций; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей.

## `dota::fight::Value`

```cpp
inline float Value(CNPC target, Enum::DamageType type = Enum::DamageType::Physical) noexcept {
```

- **What:** What: оценка убиваемости цели (меньше — легче убить, план §24.11).
- **Low-level:** Low-level: CNPC::EffectiveHP, без новых вербов; тип урона выбирает
- **Cost:** Cost: одно чтение; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей.

## `dota::dodge::IncomingCount`

```cpp
inline size_t IncomingCount(CNPC me, Duration within) noexcept {
```

- **What:** What: число угроз, попадающих в меня за окно (снаряды + атаки, §24.13).
- **Low-level:** Low-level: Projectiles::IncomingToStream +
- **Cost:** Cost: два верба со стековыми буферами до 64 записей; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей.

## `dota::dodge::WorthDodging`

```cpp
inline bool WorthDodging(Damage estimate, Health max_hp, float frac) noexcept {
```

- **What:** What: стоит ли тратить средство уклонения (порог — доля max HP, §24.13).
- **Low-level:** Low-level: чистая арифметика над аргументами, ни во что не lowers.
- **Cost:** Cost: нет; без аллокаций.
- **Thread:** Thread: any.

## `dota::micro::IsControlledBy`

```cpp
inline bool IsControlledBy(CNPC unit, CHero owner) noexcept {
```

- **What:** What: подконтролен ли юнит владельцу (иллюзии/призывы, план §24.15).
- **Low-level:** Low-level: CEntity::Owner (Entity_GetOwner), сравнение handle.
- **Cost:** Cost: один верб; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей.

## `dota::survive::WillSurvive`

```cpp
inline bool WillSurvive(CNPC me, Duration window) noexcept {
```

- **What:** What: проживу ли под этим уроном окно (план §24.24).
- **Low-level:** Low-level: HealthPrediction::PredictHP, без новых вербов; подсказка
- **Cost:** Cost: трекеры снарядов/атак; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей.
