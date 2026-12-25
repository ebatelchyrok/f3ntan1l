# API: `sdk/include/dota/tactical_intelligence.hpp`

## `dota::prediction::SmoothedVelocity::TrackSlot::Clear`

```cpp
void Clear() noexcept {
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

## `dota::prediction::SmoothedVelocity::TrackSlot::Push`

```cpp
void Push(float t, Vec3 pos) noexcept {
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

## `dota::prediction::SmoothedVelocity::TrackSlot::Oldest`

```cpp
const Sample& Oldest() const noexcept { return samples[head]; }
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

## `dota::prediction::SmoothedVelocity::TrackSlot::Newest`

```cpp
const Sample& Newest() const noexcept {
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

## `dota::prediction::SmoothedVelocity::FindSlot`

```cpp
TrackSlot* FindSlot(uint64_t unit_raw) noexcept {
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

## `dota::prediction::SmoothedVelocity::FindSlot`

```cpp
const TrackSlot* FindSlot(uint64_t unit_raw) const noexcept {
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

## `dota::prediction::SmoothedVelocity::FindOrAllocSlot`

```cpp
TrackSlot* FindOrAllocSlot(uint64_t unit_raw) noexcept {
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

## `dota::prediction::SmoothedVelocity::Reset`

```cpp
void Reset() noexcept {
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

## `dota::prediction::SmoothedVelocity::SampleUnit`

```cpp
void SampleUnit(const CNPC& unit, float now_time) noexcept {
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

## `dota::prediction::SmoothedVelocity::PredictPos`

```cpp
Vector PredictPos(const CNPC& target, Duration lead) const noexcept {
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

## `dota::aim::GlobalVelocityTracker`

```cpp
inline SmoothedVelocity& GlobalVelocityTracker() noexcept {
```

- **What:** What: долгоживущий трекер скоростей (TLS-синглтон истории, не per-call scratch).
- **Low-level:** Low-level: TLS-экземпляр SmoothedVelocity; воркеры fn::par берут свой локальный.
- **Cost:** без аллокаций; возврат ссылки.
- **Thread:** game thread (выборка позиций сущностей — только игровой поток).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — без аллокаций; возврат ссылки.
- **Source:** —
- **Since:** —

## `dota::aim::PredictPos`

```cpp
inline Vector PredictPos(const CNPC& target, Duration lead) noexcept {
```

- **What:** What: прогноз позиции цели с лидом по сглаженной скорости трекера.
- **Low-level:** Low-level: чтение GlobalVelocityTracker; без вербов.
- **Cost:** без аллокаций; чтение истории скоростей.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — без аллокаций; чтение истории скоростей.
- **Source:** —
- **Since:** —

## `dota::aim::DiscReachPoint`

```cpp
inline ReachLanding DiscReachPoint(Vector disc_center, Distance reach_radius, Vector target) noexcept {
```

- **What:** What: точка диска радиуса reach, ближайшая к цели (цель внутри — остаток 0).
- **Low-level:** Low-level: чистая 2D-геометрия; без вербов.
- **Cost:** без аллокаций; один корень.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; один корень.
- **Source:** —
- **Since:** —

## `dota::defense::ItemSaveKinds`

```cpp
inline Enum::SaveKind ItemSaveKinds(ItemId id) noexcept {
```

- **What:** What: маска сейв-видов предмета из хостовой таблицы.
- **Low-level:** Low-level: верб host_data::ItemSaveKinds; таблица живёт в образе хоста.
- **Cost:** чтение таблицы, без аллокаций.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Costly — чтение таблицы, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::defense::ItemPushDistance`

```cpp
inline Distance ItemPushDistance(ItemId id) noexcept {
```

- **What:** What: дальность отброса/вытеснения сейв-предмета из хостовой таблицы.
- **Low-level:** Low-level: верб host_data::ItemPushDistance; таблица живёт в образе хоста.
- **Cost:** чтение таблицы, без аллокаций.
- **Thread:** game thread.
- **Unit:** Distance (тип возврата)
- **Thread level:** Game
- **Phase:** —
- **Price:** Costly — чтение таблицы, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::defense::TetherBreakRange`

```cpp
inline Distance TetherBreakRange(BuffId tether_buff) noexcept {
```

- **What:** What: дистанция разрыва тетер-баффа из хостовой таблицы.
- **Low-level:** Low-level: верб host_data::TetherBreakRange; таблица живёт в образе хоста.
- **Cost:** чтение таблицы, без аллокаций.
- **Thread:** game thread.
- **Unit:** Distance (тип возврата)
- **Thread level:** Game
- **Phase:** —
- **Price:** Costly — чтение таблицы, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::defense::WillTetherBreak`

```cpp
inline bool WillTetherBreak(ItemId save_item, BuffId tether_buff, Distance current_dist) noexcept {
```

- **What:** What: разорвёт ли пуш сейва тетер (текущая дистанция + пуш за гранью разрыва).
- **Low-level:** Low-level: два хостовых верба (TetherBreakRange, ItemPushDistance); чистая арифметика.
- **Cost:** два чтения таблицы, без аллокаций.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Costly — два чтения таблицы, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::defense::ThreatCounterMask`

```cpp
inline Enum::SaveKind ThreatCounterMask(BuffId threat_buff) noexcept {
```

- **What:** What: маска контров угрозы (дефолтный широкий набор без строки в таблице).
- **Low-level:** Low-level: поиск FindThreat в хостовой таблице + дефолт; без вербов движка.
- **Cost:** чтение таблицы, без аллокаций.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Costly — чтение таблицы, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::defense::SaveCounters`

```cpp
inline bool SaveCounters(ItemId save_item, BuffId threat_buff) noexcept {
```

- **What:** What: контрит ли сейв угрозу (пересечение масок видов непусто).
- **Low-level:** Low-level: два хостовых верба масок + побитовое И.
- **Cost:** два чтения таблицы, без аллокаций.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Costly — два чтения таблицы, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::defense::EvaluateCycloneLaunch`

```cpp
constexpr CycloneDecision EvaluateCycloneLaunch( fn::Option<float> cast_point_rem, bool has_threat_marker) noexcept {
```

- **What:** What: вердикт запуска циклона по остатку каст-поинта и маркеру угрозы.
- **Low-level:** Low-level: чистое сравнение опциона и флага; без вербов.
- **Cost:** без аллокаций; сравнения.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; сравнения.
- **Source:** —
- **Since:** —

## `dota::defense::SaveFireWindow::Contains`

```cpp
constexpr bool Contains(float rem_sec) const noexcept {
```

- **What:** What: попадает ли остаток секунд в окно выстрела сейва.
- **Low-level:** Low-level: сравнение двух границ; без вербов.
- **Cost:** без аллокаций; сравнения.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; сравнения.
- **Source:** —
- **Since:** —

## `dota::defense::ComputeSaveFireWindow`

```cpp
constexpr SaveFireWindow ComputeSaveFireWindow( float prep_time_sec, float catch_radius = 0.0f, float projectile_speed = 0.0f, bool always_open = false) noexcept {
```

- **What:** What: окно выстрела сейва из времени подготовки и догона снаряда.
- **Low-level:** Low-level: чистая арифметика окна; без вербов.
- **Cost:** без аллокаций; арифметика.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; арифметика.
- **Source:** —
- **Since:** —

## `dota::defense::PerThreatLockTable::ClampTtl`

```cpp
static constexpr float ClampTtl(float ttl_sec) noexcept {
```

- **What:** What: кламп TTL лока в рабочий диапазон [0.40, 6.00] c.
- **Low-level:** Low-level: два сравнения; без вербов.
- **Cost:** без аллокаций; сравнения.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций; сравнения.
- **Source:** —
- **Since:** —

## `dota::defense::PerThreatLockTable::Clear`

```cpp
void Clear() noexcept {
```

- **What:** What: сброс таблицы локов (все слоты неактивны).
- **Low-level:** Low-level: проход по фиксированному массиву слотов; без вербов.
- **Cost:** без аллокаций; до 32 записей.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — без аллокаций; до 32 записей.
- **Source:** —
- **Since:** —

## `dota::saves::PickSafeEscapeDest`

```cpp
inline fn::Option<Vector> PickSafeEscapeDest( const CNPC& me, Vector threat_origin, Distance push_dist) noexcept {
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

## `dota::saves::TurnThenSelfPush`

```cpp
inline Task<bool> TurnThenSelfPush(CHero me, CItem push_item, Vector threat_origin) noexcept {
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

## `dota::timing::InvulnPrediction::WillEvade`

```cpp
constexpr bool WillEvade() const noexcept { return status != InvulnStatus::Safe; }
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

## `dota::timing::EscapeReadiness`

```cpp
inline float EscapeReadiness(const CNPC& target, Duration window) noexcept {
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

## `dota::timing::WillBeInvulnIn`

```cpp
inline InvulnPrediction WillBeInvulnIn(const CNPC& target, Duration window) noexcept {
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

## `dota::timing::EvaluateArrivalWatchdog`

```cpp
constexpr WatchdogResult EvaluateArrivalWatchdog( float now_time, float initial_promise_time, bool is_estimated, bool is_reachable, float live_eta_sec, float grace_sec = 0.5f, float hold_threshold_sec = 1.5f, float max_hold_sec = 4.0f) noex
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
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).