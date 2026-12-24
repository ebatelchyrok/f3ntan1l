# API: `sdk/include/dota/fight_items.hpp`

## `dota::inv::CanSwap`

```cpp
inline bool CanSwap(CNPC me, CItem item, Enum::InventorySlot to) noexcept {
```

- **What:** What: можно ли переложить предмет (валиден, лежит у me, слот отличается).
- **Low-level:** Low-level: CItem::Slot + CNPC::GetItemInSlot, без новых вербов.
- **Cost:** до двух чтений инвентаря; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — до двух чтений инвентаря; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::inv::Swap`

```cpp
inline bool Swap(CNPC me, Enum::InventorySlot from, Enum::InventorySlot to) noexcept {
```

- **What:** What: переложить предмет из слота в слот (профиль раскладки, kCapOrders).
- **Low-level:** Low-level: CanSwap-гарда, затем CNPC::SwapItems (MoveItem-ордер).
- **Cost:** гвард плюс один ордер; без аллокаций.
- **Thread:** game thread, фаза приказов; правило «не парковать нужный в бою предмет в рюкзак» — на вызывающей стороне (см. страницу области 24.6).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, фаза приказов; правило «не парковать нужный в бою предмет в рюкзак» — на вызывающей стороне (см. страницу области 24.6).
- **Price:** Cheap — гвард плюс один ордер; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::fight::Threat`

```cpp
inline float Threat(CHero me, CNPC enemy) noexcept {
```

- **What:** What: угроза врага для выбора цели (больше — опаснее, план §24.11).
- **Low-level:** Low-level: combat::detail_combat::ScoreCandidate с HighestThreat,
- **Cost:** чтения урона/уровня/позиций; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — чтения урона/уровня/позиций; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::fight::Value`

```cpp
inline float Value(CNPC target, Enum::DamageType type = Enum::DamageType::Physical) noexcept {
```

- **What:** What: оценка убиваемости цели (меньше — легче убить, план §24.11).
- **Low-level:** Low-level: CNPC::EffectiveHP, без новых вербов; тип урона выбирает
- **Cost:** одно чтение; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — одно чтение; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::dodge::IncomingCount`

```cpp
inline size_t IncomingCount(CNPC me, Duration within) noexcept {
```

- **What:** What: число угроз, попадающих в меня за окно (снаряды + атаки, §24.13).
- **Low-level:** Low-level: Projectiles::IncomingToStream +
- **Cost:** два верба со стековыми буферами до 64 записей; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — два верба со стековыми буферами до 64 записей; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::dodge::WorthDodging`

```cpp
inline bool WorthDodging(Damage estimate, Health max_hp, float frac) noexcept {
```

- **What:** What: стоит ли тратить средство уклонения (порог — доля max HP, §24.13).
- **Low-level:** Low-level: чистая арифметика над аргументами, ни во что не lowers.
- **Cost:** нет; без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::micro::IsControlledBy`

```cpp
inline bool IsControlledBy(CNPC unit, CHero owner) noexcept {
```

- **What:** What: подконтролен ли юнит владельцу (иллюзии/призывы, план §24.15).
- **Low-level:** Low-level: CEntity::GetOwner (Entity_GetOwner), сравнение handle.
- **Cost:** один верб; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — один верб; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::survive::WillSurvive`

```cpp
inline bool WillSurvive(CNPC me, Duration window) noexcept {
```

- **What:** What: проживу ли под этим уроном окно (план §24.24).
- **Low-level:** Low-level: HealthPrediction::PredictHP, без новых вербов; подсказка
- **Cost:** трекеры снарядов/атак; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — трекеры снарядов/атак; без аллокаций.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).