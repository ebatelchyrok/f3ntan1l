# API: `sdk/include/dota/map_farm.hpp`

## `dota::lane::Meet`

```cpp
inline Vector Meet(Enum::LaneId lane) noexcept {
```

- **What:** What: точка встречи волн на линии (центр будущего столкновения).
- **Low-level:** Low-level: PredictClash(lane).clash_pos, без новых вербов.
- **Cost:** Cost: как PredictClash (скан крипов + кластеризация); без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** как PredictClash (скан крипов + кластеризация); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::lane::Equilibrium`

```cpp
inline LaneClashPredictionAbi Equilibrium(Enum::LaneId lane) noexcept {
```

- **What:** What: фронт линии и прогноз смещения (валидность — поле is_valid).
- **Low-level:** Low-level: PredictClash(lane) под именем из плана, без новых вербов.
- **Cost:** Cost: как PredictClash (скан крипов + кластеризация); без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** как PredictClash (скан крипов + кластеризация); без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::attack::KillWindow`

```cpp
inline fn::Estimate<Duration> KillWindow(CNPC me, CNPC creep) noexcept {
```

- **What:** What: когда моя следующая атака убьёт крипа (0 — бью сейчас).
- **Low-level:** Low-level: HealthPrediction::OptimalAttackWaitTime — значение и наличие
- **Cost:** Cost: чтения урона/здоровья/регена плюс трекеры входящего; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** Duration (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** чтения урона/здоровья/регена плюс трекеры входящего; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::stack::PullTime`

```cpp
inline fn::Estimate<Duration> PullTime(CNPC me, CCampBox camp, float danger = 0.0f) noexcept {
```

- **What:** What: время подхода героя к центру лагеря (геометрия, без магии).
- **Low-level:** Low-level: nav::Eta по дистанции до Center() лагеря на моей скорости;
- **Cost:** Cost: чтения двух позиций и скорости; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** Duration (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** чтения двух позиций и скорости; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::courier::DeliveryEta`

```cpp
inline fn::Estimate<Duration> DeliveryEta(CCourier c, Vector dest, float danger = 0.0f) noexcept {
```

- **What:** What: время доставки курьера в точку (оценка, не обещание).
- **Low-level:** Low-level: nav::Eta по дистанции на скорости курьера; опасность —
- **Cost:** Cost: чтения двух позиций и скорости; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** Duration (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** чтения двух позиций и скорости; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::runes::Next`

```cpp
inline fn::Option<map_aware::ObjectiveTimer> Next(CHero me) noexcept {
```

- **What:** What: ближайшая руна (in == 0 — видна) или ближайший таймер спавна.
- **Low-level:** Low-level: map_aware::NextObjective под именем из плана, без новых вербов.
- **Cost:** Cost: как NextObjective (скан рун, иначе три верба таймеров); без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** как NextObjective (скан рун, иначе три верба таймеров); без аллокаций.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).