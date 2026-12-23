# API: `sdk/include/dota/macro_play.hpp`

## `dota::gank::EtaTo`

```cpp
inline fn::Estimate<Duration> EtaTo(CNPC me, Vector dest, float danger = 0.0f) noexcept {
```

- **What:** What: время подхода героя к точке (геометрия, без магии).
- **Low-level:** Low-level: nav::Eta по дистанции до точки на моей скорости; опасность —
- **Cost:** Cost: чтения позиции и скорости; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** Duration (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** чтения позиции и скорости; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::gank::EtaTo`

```cpp
inline fn::Estimate<Duration> EtaTo(CNPC me, CHero target, float danger = 0.0f) noexcept {
```

- **What:** What: время подхода героя к цели ганка (позиция цели, без предсказания).
- **Low-level:** Low-level: EtaTo до позиции цели; пустая/мёртвая цель — доверие 0.
- **Cost:** Cost: чтения двух позиций и скорости; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** Duration (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** чтения двух позиций и скорости; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::death::KeepsBuyback`

```cpp
inline bool KeepsBuyback(CPlayer me, Gold cost) noexcept {
```

- **What:** What: останется ли выкуп после покупки на сумму cost (план §24.18).
- **Low-level:** Low-level: чистая арифметика над CPlayer::TotalGold/BuybackCost.
- **Cost:** What: останется ли выкуп после покупки на сумму cost (план §24.18). Low-level: чистая арифметика над CPlayer::TotalGold/BuybackCost. Cost: нет; без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::economy::TeamNetWorth`

```cpp
inline Gold TeamNetWorth(Enum::TeamNum team) noexcept {
```

- **What:** What: суммарный нетворс команды (план §24.20, разница сетей).
- **Low-level:** Low-level: Players::AllInto со стековым буфером, сумма NetWorth по команде.
- **Cost:** Cost: один верб economies + скан до 24 записей; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** Gold (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** один верб economies + скан до 24 записей; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::economy::Lead`

```cpp
inline Gold Lead() noexcept {
```

- **What:** What: лидерство по нетворсу (Radiant минус Dire, план §24.20).
- **Low-level:** Low-level: два TeamNetWorth; прогноз графика — на вызывающей стороне.
- **Cost:** Cost: два скана economies; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** Gold (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** два скана economies; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::draft::SpecOf`

```cpp
inline const db::HeroSpec *SpecOf(HeroId hero) noexcept {
```

- **What:** What: статическая строка героя для оценки состава (план §24.21).
- **Low-level:** Low-level: host_data::FindHero, без новых вербов; null когда нет.
- **Cost:** Cost: один поиск по таблице; без аллокаций.
- **Thread:** Thread: any; строки хоста иммутабельны. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** один поиск по таблице; без аллокаций.
- **Source:** db::HeroSpec
- **Since:** build 11300839

## `dota::push::DefendersNear`

```cpp
inline size_t DefendersNear(Vector pos, Distance radius) noexcept {
```

- **What:** What: сколько живых видимых врагов рядом с точкой пуша (план §24.23).
- **Low-level:** Low-level: World::EnemyHeroesNearCount от локального героя; без него — 0.
- **Cost:** Cost: скан героев + фильтры; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** скан героев + фильтры; без аллокаций.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).