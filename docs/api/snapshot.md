# API: `sdk/include/dota/snapshot.hpp`

## `dota::World::Snapshot`

```cpp
inline SnapshotView Snapshot() noexcept;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::World::SnapshotAcquire`

```cpp
} inline SnapshotView SnapshotAcquire() noexcept;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::World_SnapshotAcquire`

```cpp
inline SnapshotView World_SnapshotAcquire() noexcept;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SnapshotView::IsValid`

```cpp
bool IsValid() const noexcept { return has_tick; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SnapshotView::Size`

```cpp
size_t Size() const noexcept { return cols.count; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SnapshotView::Tick`

```cpp
uint32_t Tick() const noexcept { return tick; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SnapshotView::IsExpired`

```cpp
bool IsExpired() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SnapshotView::Release`

```cpp
void Release() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SnapshotView::Snapshot`

```cpp
private: friend SnapshotView World::Snapshot() noexcept;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::World::Snapshot`

```cpp
inline SnapshotView Snapshot() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::World::World_SnapshotAcquire`

```cpp
} inline SnapshotView World_SnapshotAcquire() noexcept { return World::Snapshot();
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::World::SnapshotAcquire`

```cpp
} inline SnapshotView SnapshotAcquire() noexcept { return World::Snapshot();
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::World::SnapshotRelease`

```cpp
} inline void SnapshotRelease(SnapshotView& snap) noexcept { snap.Release();
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::World::AssertSnapshotReadable`

```cpp
} inline void AssertSnapshotReadable(const char* op) noexcept { if (::dota::detail::g_Api && ::dota::detail::g_Api->Jobs_IsMainThread && !::dota::detail::g_Api->Jobs_IsMainThread()) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::MeasureSnapshotCost`

```cpp
inline SnapshotCost MeasureSnapshotCost(const SnapshotView& snap, size_t grid_cells) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::MeasureSnapshotColumns`

```cpp
inline SnapshotColumnReport MeasureSnapshotColumns(const SnapshotView& snap) noexcept {
```

- **What:** What: раскладывает байты снимка по колонкам (для строки профиля на колонку).
- **Low-level:** Low-level: чистый sizeof-подсчёт над SoAEntityView, вербов не вызывает.
- **Cost:** Cost: O(1), без аллокаций и локов.
- **Thread:** Thread: любой; вид должен быть валиден на вызывающем потоке.

## `dota::SnapshotChangeReport::changed_fraction`

```cpp
double changed_fraction() const noexcept {
```

- **What:** What: доля изменившихся ячеек [0,1]; 0 при пустом пересечении видов.
- **Low-level:** Low-level: чистое деление полей отчёта, вербов не вызывает.
- **Cost:** Cost: O(1), без аллокаций и локов.
- **Thread:** Thread: любой.

## `dota::CountSnapshotChanges`

```cpp
inline SnapshotChangeReport CountSnapshotChanges(const SnapshotView& prev, const SnapshotView& cur) noexcept {
```

- **What:** What: считает изменившиеся ячейки между двумя видами (поэлементное !=).
- **Low-level:** Low-level: прямое чтение SoA-буферов обоих видов, вербов не вызывает.
- **Cost:** Cost: O(rows) сравнений, без аллокаций и локов.
- **Thread:** Thread: любой; оба вида должны быть валидны на вызывающем потоке.

## `dota::PlanSnapshotChunks`

```cpp
inline SnapshotChunkPlan PlanSnapshotChunks(size_t total_bytes, size_t chunk_bytes) noexcept {
```

- **What:** What: считает куски/таблицу/фрагментацию для заданного размера куска.
- **Low-level:** Low-level: чистая целочисленная арифметика, вербов не вызывает.
- **Cost:** Cost: O(1), без аллокаций и локов.
- **Thread:** Thread: любой.

## `dota::SnapshotScheduler::Enqueue`

```cpp
static void Enqueue(void (*fn)(void*) noexcept, void* ctx) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SnapshotPool`

```cpp
constexpr SnapshotScheduler SnapshotPool() noexcept { return {}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::IsWorkerThread`

```cpp
inline bool IsWorkerThread() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SpatialGrid::Measure`

```cpp
static Bounds Measure(const SoAEntityView& cols) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SpatialGrid::Build`

```cpp
bool Build(const SoAEntityView& cols, std::span<uint32_t> heads, std::span<uint32_t> next) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SpatialGrid::BuildPar`

```cpp
bool BuildPar(const SoAEntityView& cols, std::span<uint32_t> heads, std::span<uint32_t> next, size_t min_batch = 16) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SpatialGrid::IsBuilt`

```cpp
bool IsBuilt() const noexcept { return built_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SpatialGrid::GetBounds`

```cpp
Bounds GetBounds() const noexcept { return bounds_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SpatialGrid::RowsInRadius`

```cpp
size_t RowsInRadius(Vec3 center, float radius, std::span<uint32_t> out) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SpatialGrid::InRadius`

```cpp
size_t InRadius(Vec3 center, float radius, std::span<Handle> out) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SpatialGrid::CountInRadius`

```cpp
size_t CountInRadius(Vec3 center, float radius) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SpatialGrid::ForEachRowInRadius`

```cpp
public: template <typename EmitFn> size_t ForEachRowInRadius(Vec3 center, float radius, EmitFn&& emit) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SpatialGrid::CellX`

```cpp
private: uint32_t CellX(float x) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SpatialGrid::CellY`

```cpp
uint32_t CellY(float y) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SpatialGrid::CellOf`

```cpp
uint32_t CellOf(float x, float y) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
