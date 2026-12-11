# API: `sdk/include/dota/par_query.hpp`

## `dota::SnapRow::Pos`

```cpp
Vec3 Pos() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SnapRow::Hp`

```cpp
float Hp() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SnapRow::MaxHp`

```cpp
float MaxHp() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SnapRow::Mana`

```cpp
float Mana() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SnapRow::Team`

```cpp
uint8_t Team() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SnapRow::Flags`

```cpp
uint32_t Flags() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SnapRow::Id`

```cpp
Handle Id() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SnapRow::Alive`

```cpp
bool Alive() const noexcept { return (Flags() & SoAEntityView::kFlagAlive) != 0u; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SnapRow::IsHero`

```cpp
bool IsHero() const noexcept { return (Flags() & SoAEntityView::kFlagHero) != 0u; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParQuery::batch`

```cpp
ParQuery<T, Pred> batch(size_t b) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParQuery::filter`

```cpp
template <typename F> auto filter(F f) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParQuery::count`

```cpp
size_t count() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParQuery::count_if`

```cpp
template <typename Pred2> size_t count_if(Pred2 extra) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParQuery::collect_into`

```cpp
size_t collect_into(std::span<T> out) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParQuery::collect`

```cpp
::fn::Vec<T> collect() const {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParQuery::collect_sender`

```cpp
auto collect_sender() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParQuery::reduce`

```cpp
template <typename IdentityT, typename MapFn, typename ReduceFn> IdentityT reduce(IdentityT init, MapFn map_fn, ReduceFn reduce_fn) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParQuery::find_index`

```cpp
template <typename Pred2> ::fn::Option<size_t> find_index(Pred2 extra) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParQuery::any`

```cpp
template <typename Pred2> bool any(Pred2 extra) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParQuery::min_by`

```cpp
template <typename ScoreFn> ::fn::Option<T> min_by(ScoreFn score_fn) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParQuery::max_by`

```cpp
template <typename ScoreFn> ::fn::Option<T> max_by(ScoreFn score_fn) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParQuery::map`

```cpp
template <typename MapFn> auto map(MapFn map_fn) const noexcept;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParQuery::UsesPool`

```cpp
private: bool UsesPool() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParQuery::CountSeq`

```cpp
size_t CountSeq() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParQuery::BatchCount`

```cpp
size_t BatchCount() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParQuery::Chunk`

```cpp
size_t Chunk(size_t batches) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::MappedQuery::collect_into`

```cpp
size_t collect_into(std::span<U> out) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::MappedQuery::collect`

```cpp
::fn::Vec<U> collect() const {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::MappedQuery::collect_sender`

```cpp
auto collect_sender() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::MappedQuery::reduce`

```cpp
template <typename IdentityT, typename ReduceFn> IdentityT reduce(IdentityT init, ReduceFn reduce_fn) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::MappedQuery::UsesPool`

```cpp
private: bool UsesPool() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::MappedQuery::BatchCount`

```cpp
size_t BatchCount() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::MappedQuery::Chunk`

```cpp
size_t Chunk(size_t batches) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::map`

```cpp
template <typename T, typename Pred> template <typename MapFn> inline auto ParQuery<T, Pred>::map(MapFn map_fn) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::ParFromSpan`

```cpp
template <typename T> inline ParQuery<T, IdentityPred<T>> ParFromSpan( std::span<const T> items, size_t min_batch = ::fn::par::kDefaultMinBatch) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::FillSnapRows`

```cpp
inline void FillSnapRows(const SnapshotView& snap, ::fn::Vec<SnapRow>& out) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::FillSnapRowsPar`

```cpp
inline void FillSnapRowsPar(const SnapshotView& snap, ::fn::Vec<SnapRow>& out) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::SnapRowsInRadius`

```cpp
inline size_t SnapRowsInRadius(const SnapshotView& snap, const SpatialGrid& grid, Vec3 center, float radius, ::fn::Vec<SnapRow>& out) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::par_partition_sender`

```cpp
template <typename T, typename PredFn> inline auto par_partition_sender(std::span<const T> in, std::span<T> out, PredFn pred_fn, size_t min_batch = ::fn::par::kDefaultMinBatch) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::par_count_if_sender`

```cpp
template <typename T, typename PredFn> inline auto par_count_if_sender(std::span<const T> items, PredFn pred_fn, size_t min_batch = ::fn::par::kDefaultMinBatch) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::par`

```cpp
template <typename TUnit, size_t MaxCap> inline ParQuery<TUnit, IdentityPred<TUnit>> UnitStream<TUnit, MaxCap>::par() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `dota::par`

```cpp
template <typename T, size_t MaxCap> inline ParQuery<T, IdentityPred<T>> ObjectStream<T, MaxCap>::par() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
