# API: `sdk/include/dota/map_farm.hpp`

## `dota::lane::Meet`

```cpp
inline Vector Meet(Enum::LaneId lane) noexcept {
```

- **What:** точка встречи волн на линии (центр будущего столкновения).
- **Low-level:** PredictClash(lane).clash_pos, без новых вербов.
- **Cost:** как PredictClash (скан крипов + кластеризация); без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — как PredictClash (скан крипов + кластеризация); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::lane::Equilibrium`

```cpp
inline LaneClashPredictionAbi Equilibrium(Enum::LaneId lane) noexcept {
```

- **What:** фронт линии и прогноз смещения (валидность — поле is_valid).
- **Low-level:** PredictClash(lane) под именем из плана, без новых вербов.
- **Cost:** как PredictClash (скан крипов + кластеризация); без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — как PredictClash (скан крипов + кластеризация); без аллокаций.
- **Source:** —
- **Since:** —

## `dota::attack::KillWindow`

```cpp
inline fn::Estimate<Duration> KillWindow(CNPC me, CNPC creep) noexcept {
```

- **What:** когда моя следующая атака убьёт крипа (0 — бью сейчас).
- **Low-level:** HealthPrediction::OptimalAttackWaitTime — значение и наличие окна; пусто/неубиваемый — доверие 0.
- **Cost:** чтения урона/здоровья/регена плюс трекеры входящего; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** Duration (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — чтения урона/здоровья/регена плюс трекеры входящего; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::stack::PullTime`

```cpp
inline fn::Estimate<Duration> PullTime(CNPC me, CCampBox camp, float danger = 0.0f) noexcept {
```

- **What:** время подхода героя к центру лагеря (геометрия, без магии).
- **Low-level:** nav::Eta по дистанции до Center() лагеря на моей скорости; опасность — аргумент вызывающей стороны (0 — без скидки).
- **Cost:** чтения двух позиций и скорости; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** Duration (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — чтения двух позиций и скорости; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::courier::DeliveryEta`

```cpp
inline fn::Estimate<Duration> DeliveryEta(CCourier c, Vector dest, float danger = 0.0f) noexcept {
```

- **What:** время доставки курьера в точку (оценка, не обещание).
- **Low-level:** nav::Eta по дистанции на скорости курьера; опасность — аргумент вызывающей стороны (маршрут в обход — на ней же, см. O-16).
- **Cost:** чтения двух позиций и скорости; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** Duration (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — чтения двух позиций и скорости; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::runes::Next`

```cpp
inline fn::Option<map_aware::ObjectiveTimer> Next(CHero me) noexcept {
```

- **What:** ближайшая руна (in == 0 — видна) или ближайший таймер спавна.
- **Low-level:** map_aware::NextObjective под именем из плана, без новых вербов.
- **Cost:** как NextObjective (скан рун, иначе три верба таймеров); без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — как NextObjective (скан рун, иначе три верба таймеров); без аллокаций.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).