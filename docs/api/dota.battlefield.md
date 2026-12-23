# API: `sdk/include/dota/battlefield.hpp`

## `dota::attack::CycleOf`

```cpp
inline Cycle CycleOf(CNPC unit) noexcept {
```

- **What:** What: фазы цикла атаки юнита (точка, интервал, снаряд, дальность).
- **Low-level:** Low-level: CNPC::AttackPoint / SecondsPerAttack / ProjectileSpeed /
- **Cost:** Cost: до четырёх вербов чтения; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** до четырёх вербов чтения; без аллокаций.
- **Source:** db::HeroSpec
- **Since:** build 11300839

## `dota::attack::LandsAfter`

```cpp
inline Duration LandsAfter(const Cycle &c, Distance dist) noexcept {
```

- **What:** What: время от начала замаха до попадания по цели на дистанции.
- **Low-level:** Low-level: чистая арифметика над Cycle (point + dist/speed); ближний бой —
- **Cost:** Cost: нет; без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** нет; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::vision::SegmentBlockedByTree`

```cpp
inline bool SegmentBlockedByTree(Vector from, Vector to, Vector tree, float radius) noexcept {
```

- **What:** What: пересекает ли отрезок взгляда круг дерева (2D, синтетическая карта).
- **Low-level:** Low-level: чистая геометрия отрезок-круг, ни во что не lowers.
- **Cost:** Cost: нет; без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::vision::CoveredByWard`

```cpp
inline bool CoveredByWard(Vector pos, Vector ward_pos, Distance ward_range) noexcept {
```

- **What:** What: покрывает ли вард точку своим радиусом (2D, синтетическая карта).
- **Low-level:** Low-level: чистая проверка дистанции, ни во что не lowers.
- **Cost:** Cost: нет; без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::vision::TrueSightAt`

```cpp
inline Distance TrueSightAt(Vector pos, Enum::TeamNum team) noexcept {
```

- **What:** What: максимальный радиус истинного зрения сентри своей команды над точкой.
- **Low-level:** Low-level: World_GetWards в стековый буфер + CWard::TrueSightRadius; 0 без
- **Cost:** Cost: один верб + скан до 64 вардов; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** Distance (тип возврата)
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** один верб + скан до 64 вардов; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::vision::ObservedAt`

```cpp
inline bool ObservedAt(Vector pos, Enum::TeamNum team) noexcept {
```

- **What:** What: видна ли точка команде: герои (обзор + линия) или свой observer-вард.
- **Low-level:** Low-level: World::IsPointVisible + скан World_GetWards на observer-покрытие.
- **Cost:** Cost: как IsPointVisible плюс один верб и скан до 64 вардов; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** как IsPointVisible плюс один верб и скан до 64 вардов; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::mapobj::SecondsIntoPeriod`

```cpp
inline float SecondsIntoPeriod(float now_sec, float period_sec) noexcept {
```

- **What:** What: секунд с начала текущего периода (чистая математика окна).
- **Low-level:** Low-level: fmod-подобная арифметика, ни во что не lowers; период <= 0 — 0.
- **Cost:** Cost: нет; без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::mapobj::NextWindowIn`

```cpp
inline Duration NextWindowIn(float now_sec, float period_sec, float phase_sec) noexcept {
```

- **What:** What: секунд до ближайшей границы окна с фазой (0 — граница сейчас).
- **Low-level:** Low-level: чистая арифметика над SecondsIntoPeriod, ни во что не lowers.
- **Cost:** Cost: нет; без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** нет; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::mapobj::WindowOpen`

```cpp
inline bool WindowOpen(float now_sec, float period_sec, float phase_sec, float width_sec) noexcept {
```

- **What:** What: открыто ли окно [phase, phase + width) сейчас (стак/пулл по фазе).
- **Low-level:** Low-level: чистая арифметика периодов, ни во что не lowers.
- **Cost:** Cost: нет; без аллокаций.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** нет; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::mapobj::NearestCamp`

```cpp
inline fn::Option<monitors::CCamp> NearestCamp(Vector pos) noexcept {
```

- **What:** What: ближайший нейтральный лагерь к точке (пусто — лагеря неизвестны).
- **Low-level:** Low-level: monitors::GetNeutralCampsInto в стековый буфер, выбор минимума.
- **Cost:** Cost: один верб + скан до 32 лагерей; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** один верб + скан до 32 лагерей; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::clones::KindOf`

```cpp
inline Kind KindOf(CNPC unit) noexcept {
```

- **What:** What: кто перед нами по данным игры: герой, иллюзия, призванный, клон.
- **Low-level:** Low-level: NPC_IsIllusion / m_bIsSummoned / NPC_IsClone / m_bIsRealHero,
- **Cost:** Cost: до четырёх чтений; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** до четырёх чтений; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::clones::OutgoingFactor`

```cpp
inline float OutgoingFactor(CNPC unit) noexcept {
```

- **What:** What: множитель исходящего урона юнита (иллюзии бьют слабее).
- **Low-level:** Low-level: NPC_GetModifierProperty ILLUSION/TOTAL/OUTGOING; нет свойств —
- **Cost:** Cost: до трёх вербов; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** до трёх вербов; без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::clones::IncomingFactor`

```cpp
inline float IncomingFactor(CNPC unit) noexcept {
```

- **What:** What: множитель входящего урона юнита (иллюзии получают больше).
- **Low-level:** Low-level: NPC_GetModifierProperty INCOMING_ILLUSION/INCOMING; нет — 1.0.
- **Cost:** Cost: до двух вербов; без аллокаций.
- **Thread:** Thread: game thread, любая фаза чтения сущностей. Thread level: Game Phase: game thread, любая фаза чтения сущностей.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, любая фаза чтения сущностей.
- **Price:** до двух вербов; без аллокаций.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).