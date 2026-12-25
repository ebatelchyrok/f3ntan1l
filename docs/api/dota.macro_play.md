# API: `sdk/include/dota/macro_play.hpp`

## `dota::gank::EtaTo`

```cpp
inline fn::Estimate<Duration> EtaTo(CNPC me, Vector dest, float danger = 0.0f) noexcept {
```

- **What:** время подхода героя к точке (геометрия, без магии).
- **Low-level:** 
- **Cost:** чтения позиции и скорости; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** Duration (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — чтения позиции и скорости; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::gank::EtaTo`

```cpp
inline fn::Estimate<Duration> EtaTo(CNPC me, CHero target, float danger = 0.0f) noexcept {
```

- **What:** время подхода героя к цели ганка (позиция цели, без предсказания).
- **Low-level:** 
- **Cost:** чтения двух позиций и скорости; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** Duration (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — чтения двух позиций и скорости; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::death::KeepsBuyback`

```cpp
inline bool KeepsBuyback(CPlayer me, Gold cost) noexcept {
```

- **What:** останется ли выкуп после покупки на сумму cost (план §24.18).
- **Low-level:** 
- **Cost:** нет; без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::economy::TeamNetWorth`

```cpp
inline Gold TeamNetWorth(Enum::TeamNum team) noexcept {
```

- **What:** суммарный нетворс команды (план §24.20, разница сетей).
- **Low-level:** 
- **Cost:** один верб economies + скан до 24 записей; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** Gold (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — один верб economies + скан до 24 записей; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::economy::Lead`

```cpp
inline Gold Lead() noexcept {
```

- **What:** лидерство по нетворсу (Radiant минус Dire, план §24.20).
- **Low-level:** 
- **Cost:** два скана economies; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** Gold (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — два скана economies; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::draft::SpecOf`

```cpp
inline const db::HeroSpec *SpecOf(HeroId hero) noexcept {
```

- **What:** статическая строка героя для оценки состава (план §24.21).
- **Low-level:** 
- **Cost:** один поиск по таблице; без аллокаций.
- **Thread:** any; строки хоста иммутабельны.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — один поиск по таблице; без аллокаций.
- **Source:** db::HeroSpec
- **Since:** —

## `dota::push::DefendersNear`

```cpp
inline size_t DefendersNear(Vector pos, Distance radius) noexcept {
```

- **What:** сколько живых видимых врагов рядом с точкой пуша (план §24.23).
- **Low-level:** 
- **Cost:** скан героев + фильтры; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — скан героев + фильтры; без аллокаций.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).