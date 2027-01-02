# API: `sdk/include/dota/snapshot.hpp`

## `dota::SnapshotView::IsValid`

```cpp
bool IsValid() const noexcept { return has_tick; }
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

## `dota::SnapshotView::Size`

```cpp
size_t Size() const noexcept { return cols.count; }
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

## `dota::SnapshotView::Tick`

```cpp
uint32_t Tick() const noexcept { return tick; }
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

## `dota::SnapshotView::IsExpired`

```cpp
bool IsExpired() const noexcept {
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

## `dota::SnapshotView::Release`

```cpp
void Release() noexcept {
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

## `dota::SnapshotAcquire`

```cpp
inline SnapshotView SnapshotAcquire() noexcept {
```

- **What:** захват снапшота в начале тика (SAM-216: канон, spelling World::Snapshot удалён).
- **Low-level:** тик из GameRules_GetTick + читаемые SoA-колонки из World_GetSoAView; при наличии верба дополнительно host-ручка Jobs_SnapshotAcquire (SAM-57: интерфейс, наполнение — задача [5/8]); SDK-счётчик живых снапшотов движется в обоих случаях.
- **Cost:** один верб чтения колонок + инкремент счётчика; без аллокаций.
- **Thread:** игровой поток (воркеры читают готовый вид через Snap-запросы).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один верб чтения колонок + инкремент счётчика; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::SnapshotRelease`

```cpp
inline void SnapshotRelease(SnapshotView& snap) noexcept {
```

- **What:** SDK-точка Jobs_SnapshotRelease — снимает регистрацию, инвалидирует вид.
- **Low-level:** тонкая обёртка над SnapshotView::Release (та же семантика 1:1).
- **Cost:** один декремент счётчика; без аллокаций.
- **Thread:** любой (обычно игровой поток, парой к SnapshotAcquire).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один декремент счётчика; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::AssertSnapshotReadable`

```cpp
inline void AssertSnapshotReadable(const char* op) noexcept {
```

- **What:** запрет чтения мира с воркера вне снапшота.
- **Low-level:** вызывать из воркерного кода перед любым чтением колонок/грида; нарушение ловит debug-assert хоста (FN_ASSERT).
- **Cost:** один atomic-load счётчика; без аллокаций.
- **Thread:** любой (на игровом потоке — no-op).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — один atomic-load счётчика; без аллокаций.
- **Source:** —
- **Since:** —

## `dota::MeasureSnapshotCost`

```cpp
inline SnapshotCost MeasureSnapshotCost(const SnapshotView& snap, size_t grid_cells) noexcept {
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

## `dota::MeasureSnapshotColumns`

```cpp
inline SnapshotColumnReport MeasureSnapshotColumns(const SnapshotView& snap) noexcept {
```

- **What:** раскладывает байты снимка по колонкам (для строки профиля на колонку).
- **Low-level:** чистый sizeof-подсчёт над SoAEntityView, вербов не вызывает.
- **Cost:** O(1), без аллокаций и локов.
- **Thread:** любой; вид должен быть валиден на вызывающем потоке.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::SnapshotChangeReport::changed_fraction`

```cpp
double changed_fraction() const noexcept {
```

- **What:** доля изменившихся ячеек [0,1]; 0 при пустом пересечении видов.
- **Low-level:** чистое деление полей отчёта, вербов не вызывает.
- **Cost:** O(1), без аллокаций и локов.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::CountSnapshotChanges`

```cpp
inline SnapshotChangeReport CountSnapshotChanges(const SnapshotView& prev, const SnapshotView& cur) noexcept {
```

- **What:** считает изменившиеся ячейки между двумя видами (поэлементное !=).
- **Low-level:** прямое чтение SoA-буферов обоих видов, вербов не вызывает.
- **Cost:** O(rows) сравнений, без аллокаций и локов.
- **Thread:** любой; оба вида должны быть валидны на вызывающем потоке.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(rows) сравнений, без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::PlanSnapshotChunks`

```cpp
inline SnapshotChunkPlan PlanSnapshotChunks(size_t total_bytes, size_t chunk_bytes) noexcept {
```

- **What:** считает куски/таблицу/фрагментацию для заданного размера куска.
- **Low-level:** чистая целочисленная арифметика, вербов не вызывает.
- **Cost:** O(1), без аллокаций и локов.
- **Thread:** любой.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::SnapshotScheduler::Enqueue`

```cpp
static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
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

## `dota::SnapshotPool`

```cpp
constexpr SnapshotScheduler SnapshotPool() noexcept { return {}; }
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

## `dota::IsWorkerThread`

```cpp
inline bool IsWorkerThread() noexcept {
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

## `dota::SpatialGrid::Measure`

```cpp
static Bounds Measure(const SoAEntityView& cols) noexcept {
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

## `dota::SpatialGrid::Build`

```cpp
bool Build(const SoAEntityView& cols, std::span<uint32_t> heads, std::span<uint32_t> next) noexcept {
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

## `dota::SpatialGrid::BuildPar`

```cpp
bool BuildPar(const SoAEntityView& cols, std::span<uint32_t> heads, std::span<uint32_t> next, size_t min_batch = 16) noexcept {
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

## `dota::SpatialGrid::IsBuilt`

```cpp
bool IsBuilt() const noexcept { return built_; }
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

## `dota::SpatialGrid::GetBounds`

```cpp
Bounds GetBounds() const noexcept { return bounds_; }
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

## `dota::SpatialGrid::RowsInRadius`

```cpp
size_t RowsInRadius(Vec3 center, float radius, std::span<uint32_t> out) const noexcept {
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

## `dota::SpatialGrid::InRadius`

```cpp
size_t InRadius(Vec3 center, float radius, std::span<Handle> out) const noexcept {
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

## `dota::SpatialGrid::CountInRadius`

```cpp
size_t CountInRadius(Vec3 center, float radius) const noexcept {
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

## `dota::SpatialGrid::InPolygon`

```cpp
size_t InPolygon(const math::Polygon& poly, std::span<Handle> out) const noexcept {
```

- **What:** collect valid handles whose 2D position lies inside the polygon.
- **Low-level:** polygon AABB -> cell range -> math::Contains per row.
- **Cost:** O(cells in AABB); no allocation, no locks.
- **Thread:** any; read-only over the built grid.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(cells in AABB); no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::SpatialGrid::ForEachRowInRadius`

```cpp
public: template <typename EmitFn> size_t ForEachRowInRadius(Vec3 center, float radius, EmitFn&& emit) const noexcept {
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

## `dota::SpatialGrid::CellX`

```cpp
private: uint32_t CellX(float x) const noexcept {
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

## `dota::SpatialGrid::CellY`

```cpp
uint32_t CellY(float y) const noexcept {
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

## `dota::SpatialGrid::CellOf`

```cpp
uint32_t CellOf(float x, float y) const noexcept {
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