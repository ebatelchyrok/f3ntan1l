# API: `sdk/include/dota/battlefield.hpp`

## `dota::attack::CycleOf`

```cpp
inline Cycle CycleOf(CNPC unit) noexcept {
```

- **What:** фазы цикла атаки юнита (точка, интервал, снаряд, дальность).
- **Low-level:** CNPC::AttackPoint / SecondsPerAttack / ProjectileSpeed / IsRanged; hero fallbacks inside those already read db::HeroSpec.
- **Cost:** до четырёх вербов чтения; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — до четырёх вербов чтения; без аллокаций.
- **Source:** db::HeroSpec
- **Since:** —

## `dota::attack::LandsAfter`

```cpp
inline Duration LandsAfter(const Cycle &c, Distance dist) noexcept {
```

- **What:** время от начала замаха до попадания по цели на дистанции.
- **Low-level:** чистая арифметика над Cycle (point + dist/speed); ближний бой — только point. Тот же состав, что CNPC::AttackLandingTime.
- **Cost:** нет; без аллокаций.
- **Thread:** any.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::vision::SegmentBlockedByTree`

```cpp
inline bool SegmentBlockedByTree(Vector from, Vector to, Vector tree, float radius) noexcept {
```

- **What:** пересекает ли отрезок взгляда круг дерева (2D, синтетическая карта).
- **Low-level:** чистая геометрия отрезок-круг, ни во что не lowers.
- **Cost:** нет; без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::vision::CoveredByWard`

```cpp
inline bool CoveredByWard(Vector pos, Vector ward_pos, Distance ward_range) noexcept {
```

- **What:** покрывает ли вард точку своим радиусом (2D, синтетическая карта).
- **Low-level:** чистая проверка дистанции, ни во что не lowers.
- **Cost:** нет; без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::vision::TrueSightAt`

```cpp
inline Distance TrueSightAt(Vector pos, Enum::TeamNum team) noexcept {
```

- **What:** максимальный радиус истинного зрения сентри своей команды над точкой.
- **Low-level:** World_GetWards в стековый буфер + CWard::TrueSightRadius; 0 без верба или вне покрытия.
- **Cost:** один верб + скан до 64 вардов; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** Distance (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — один верб + скан до 64 вардов; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::vision::ObservedAt`

```cpp
inline bool ObservedAt(Vector pos, Enum::TeamNum team) noexcept {
```

- **What:** видна ли точка команде: герои (обзор + линия) или свой observer-вард.
- **Low-level:** World::IsPointVisible + скан World_GetWards на observer-покрытие.
- **Cost:** как IsPointVisible плюс один верб и скан до 64 вардов; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — как IsPointVisible плюс один верб и скан до 64 вардов; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::mapobj::SecondsIntoPeriod`

```cpp
inline float SecondsIntoPeriod(float now_sec, float period_sec) noexcept {
```

- **What:** секунд с начала текущего периода (чистая математика окна).
- **Low-level:** fmod-подобная арифметика, ни во что не lowers; период <= 0 — 0.
- **Cost:** нет; без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::mapobj::NextWindowIn`

```cpp
inline Duration NextWindowIn(float now_sec, float period_sec, float phase_sec) noexcept {
```

- **What:** секунд до ближайшей границы окна с фазой (0 — граница сейчас).
- **Low-level:** чистая арифметика над SecondsIntoPeriod, ни во что не lowers.
- **Cost:** нет; без аллокаций.
- **Thread:** any.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::mapobj::WindowOpen`

```cpp
inline bool WindowOpen(float now_sec, float period_sec, float phase_sec, float width_sec) noexcept {
```

- **What:** открыто ли окно [phase, phase + width) сейчас (стак/пулл по фазе).
- **Low-level:** чистая арифметика периодов, ни во что не lowers.
- **Cost:** нет; без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::mapobj::NearestCamp`

```cpp
inline fn::Option<monitors::CCamp> NearestCamp(Vector pos) noexcept {
```

- **What:** ближайший нейтральный лагерь к точке (пусто — лагеря неизвестны).
- **Low-level:** monitors::GetNeutralCampsInto в стековый буфер, выбор минимума.
- **Cost:** один верб + скан до 32 лагерей; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — один верб + скан до 32 лагерей; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::clones::KindOf`

```cpp
inline Kind KindOf(CNPC unit) noexcept {
```

- **What:** кто перед нами по данным игры: герой, иллюзия, призванный, клон.
- **Low-level:** NPC_IsIllusion / m_bIsSummoned / NPC_IsClone / m_bIsRealHero, без новых вербов.
- **Cost:** до четырёх чтений; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — до четырёх чтений; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::clones::OutgoingFactor`

```cpp
inline float OutgoingFactor(CNPC unit) noexcept {
```

- **What:** множитель исходящего урона юнита (иллюзии бьют слабее).
- **Low-level:** NPC_GetModifierProperty ILLUSION/TOTAL/OUTGOING; нет свойств — 1.0. Знак и масштаб — конвенция модификаторов (проценты, 100 = норма).
- **Cost:** до трёх вербов; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — до трёх вербов; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::clones::IncomingFactor`

```cpp
inline float IncomingFactor(CNPC unit) noexcept {
```

- **What:** множитель входящего урона юнита (иллюзии получают больше).
- **Low-level:** NPC_GetModifierProperty INCOMING_ILLUSION/INCOMING; нет — 1.0.
- **Cost:** до двух вербов; без аллокаций.
- **Thread:** game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** Cheap — до двух вербов; без аллокаций.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).