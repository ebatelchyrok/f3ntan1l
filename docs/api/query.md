# API: `sdk/include/dota/query.hpp`

## `dota::UnitStream::WhereTracked`

```cpp
template <typename Pred, typename Apply> UnitStream &WhereTracked(Pred &&pred, Apply &&apply) noexcept {
```

- **What:** What: records the FilterSpec projection while keeping the chain fused (plain Where() clears fusion).
- **Low-level:** Low-level: Where() plus FilterSpec apply; flips fuse_ok_ back when it was set.
- **Cost:** Cost: O(1) bookkeeping, no allocation.
- **Thread:** Thread: any; pure chain builder.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) bookkeeping, no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::UnitStream::Fused`

```cpp
public: bool Fused() const noexcept { return fuse_ok_; }
```

- **What:** What: reports whether the chain is still fully fused.
- **Low-level:** Low-level: reads fuse_ok_.
- **Cost:** Cost: O(1) field read.
- **Thread:** Thread: any.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) field read.
- **Source:** —
- **Since:** build 11300839

## `dota::UnitStream::Spec`

```cpp
const FilterSpec &Spec() const noexcept { return spec_; }
```

- **What:** What: returns the recorded filter projection for the fused path.
- **Low-level:** Low-level: reads spec_.
- **Cost:** Cost: O(1) field read.
- **Thread:** Thread: any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) field read.
- **Source:** —
- **Since:** build 11300839

## `dota::UnitStream::FilterSnapshotRows`

```cpp
size_t FilterSnapshotRows(const SoAEntityView &view, uint32_t *out_rows, size_t cap, const SpatialGrid *grid = nullptr) const noexcept {
```

- **What:** What: runs one fused filter pass over snapshot SoA columns into row indices.
- **Low-level:** Low-level: simd::SnapshotFilterRows (host AVX2/SSE2 verb, else grid, else SSE2).
- **Cost:** Cost: no allocation; one pass over columns.
- **Thread:** Thread: any; reads a tick snapshot, emits nothing.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one pass over columns.
- **Source:** —
- **Since:** build 11300839

## `dota::UnitStream::FilterSnapshot`

```cpp
fn::FrameSpan<uint32_t> FilterSnapshot(const SnapshotView &snap, std::span<uint32_t> out, const SpatialGrid *grid = nullptr) const noexcept {
```

- **What:** What: same fused pass, result as tick-bound indices into the caller buffer.
- **Low-level:** Low-level: FilterSnapshotRows plus tick-bound fn::FrameSpan.
- **Cost:** Cost: no allocation beyond the caller buffer.
- **Thread:** Thread: tick-bound result; emits nothing.
- **Unit:** uint32_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation beyond the caller buffer.
- **Source:** —
- **Since:** build 11300839

## `dota::UnitStream::MinOptionBy`

```cpp
template <typename ScoreFn> fn::Option<TUnit> MinOptionBy(ScoreFn &&score_fn) const noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::Push`

```cpp
bool Push(TUnit u) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::UnitStream::Overflowed`

```cpp
bool Overflowed() const noexcept { return overflowed_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::UnitStream::EnemiesOf`

```cpp
UnitStream &EnemiesOf(CEntity me) noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::AlliesOf`

```cpp
UnitStream &AlliesOf(CEntity me) noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::Enemies`

```cpp
inline UnitStream &Enemies() noexcept;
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
- **Since:** build 11300839

## `dota::UnitStream::Allies`

```cpp
inline UnitStream &Allies() noexcept;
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
- **Since:** build 11300839

## `dota::UnitStream::InRadius`

```cpp
UnitStream &InRadius(Vector center, float radius) noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::InRadius`

```cpp
UnitStream &InRadius(Vector center, Distance radius) noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::InRadiusOf`

```cpp
UnitStream &InRadiusOf(CEntity center_ent, Distance radius) noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::ExcludeIllusions`

```cpp
UnitStream &ExcludeIllusions() noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::Exclude`

```cpp
UnitStream &Exclude(CEntity other) noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::Alive`

```cpp
UnitStream &Alive() noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::NotDormant`

```cpp
UnitStream &NotDormant() noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::VisibleToEnemies`

```cpp
UnitStream &VisibleToEnemies() noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::CanBeAttacked`

```cpp
UnitStream &CanBeAttacked() noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::Stunned`

```cpp
UnitStream &Stunned() noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::Channeling`

```cpp
UnitStream &Channeling() noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::BelowHealthPct`

```cpp
UnitStream &BelowHealthPct(float pct_0_to_1) noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::WithBuff`

```cpp
template <typename BuffT> UnitStream &WithBuff() noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::WithoutBuff`

```cpp
template <typename BuffT> UnitStream &WithoutBuff() noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::Where`

```cpp
template <typename Pred> UnitStream &Where(Pred &&pred) noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::First`

```cpp
fn::Option<TUnit> First() const noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::ClosestTo`

```cpp
fn::Option<TUnit> ClosestTo(Vector pt) const noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::ClosestTo`

```cpp
fn::Option<TUnit> ClosestTo(CEntity ref) const noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::LowestHP`

```cpp
fn::Option<TUnit> LowestHP() const noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::LowestEffectiveHP`

```cpp
fn::Option<TUnit> LowestEffectiveHP( Enum::DamageType dmg_type = Enum::DamageType::Magical) const noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::HighestBounty`

```cpp
fn::Option<TUnit> HighestBounty() const noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::BestBy`

```cpp
template <typename ScoreFn> std::optional<TUnit> BestBy(ScoreFn &&score_fn) const noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::MinBy`

```cpp
template <typename ScoreFn> TUnit MinBy(ScoreFn &&score_fn) const noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::ToVec`

```cpp
fn::TempVec<TUnit> ToVec() const {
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
- **Since:** build 11300839

## `dota::UnitStream::Collect`

```cpp
std::span<const TUnit> Collect() const noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::Data`

```cpp
const TUnit *Data() const noexcept { return items_.data(); }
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
- **Since:** build 11300839

## `dota::UnitStream::Data`

```cpp
TUnit *Data() noexcept { return items_.data(); }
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
- **Since:** build 11300839

## `dota::UnitStream::AsSpan`

```cpp
std::span<const TUnit> AsSpan() const noexcept {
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
- **Since:** build 11300839

## `dota::UnitStream::AsMutSpan`

```cpp
std::span<TUnit> AsMutSpan() noexcept { return {items_.data(), count_}; }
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
- **Since:** build 11300839

## `dota::UnitStream::begin`

```cpp
auto begin() const noexcept { return items_.begin(); }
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
- **Since:** build 11300839

## `dota::UnitStream::end`

```cpp
auto end() const noexcept { return items_.begin() + count_; }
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
- **Since:** build 11300839

## `dota::UnitStream::Size`

```cpp
size_t Size() const noexcept { return count_; }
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
- **Since:** build 11300839

## `dota::UnitStream::Empty`

```cpp
bool Empty() const noexcept { return count_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::UnitStream::par`

```cpp
ParQuery<TUnit, IdentityPred<TUnit>> par() const noexcept;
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
- **Since:** build 11300839

## `dota::ObjectStream::ExtractPos`

```cpp
static Vector ExtractPos(const T &obj) noexcept {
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
- **Since:** build 11300839

## `dota::ObjectStream::MinOptionBy`

```cpp
template <typename ScoreFn> fn::Option<T> MinOptionBy(ScoreFn &&score_fn) const noexcept {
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
- **Since:** build 11300839

## `dota::ObjectStream::Push`

```cpp
bool Push(const T &obj) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::ObjectStream::Overflowed`

```cpp
bool Overflowed() const noexcept { return overflowed_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::ObjectStream::Where`

```cpp
template <typename Pred> ObjectStream &Where(Pred &&pred) noexcept {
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
- **Since:** build 11300839

## `dota::ObjectStream::InRadius`

```cpp
ObjectStream &InRadius(Vector center, float radius) noexcept {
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
- **Since:** build 11300839

## `dota::ObjectStream::InRadius`

```cpp
ObjectStream &InRadius(Vector center, Distance radius) noexcept {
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
- **Since:** build 11300839

## `dota::ObjectStream::InRadiusOf`

```cpp
ObjectStream &InRadiusOf(CEntity center_ent, Distance radius) noexcept {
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
- **Since:** build 11300839

## `dota::ObjectStream::ClosestTo`

```cpp
fn::Option<T> ClosestTo(Vector pt) const noexcept {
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
- **Since:** build 11300839

## `dota::ObjectStream::ClosestTo`

```cpp
fn::Option<T> ClosestTo(CEntity ref) const noexcept {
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
- **Since:** build 11300839

## `dota::ObjectStream::First`

```cpp
fn::Option<T> First() const noexcept {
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
- **Since:** build 11300839

## `dota::ObjectStream::Collect`

```cpp
std::span<const T> Collect() const noexcept {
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
- **Since:** build 11300839

## `dota::ObjectStream::Data`

```cpp
const T *Data() const noexcept { return items_.data(); }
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
- **Since:** build 11300839

## `dota::ObjectStream::Data`

```cpp
T *Data() noexcept { return items_.data(); }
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
- **Since:** build 11300839

## `dota::ObjectStream::AsSpan`

```cpp
std::span<const T> AsSpan() const noexcept { return {items_.data(), count_}; }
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
- **Since:** build 11300839

## `dota::ObjectStream::AsMutSpan`

```cpp
std::span<T> AsMutSpan() noexcept { return {items_.data(), count_}; }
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
- **Since:** build 11300839

## `dota::ObjectStream::begin`

```cpp
auto begin() const noexcept { return items_.begin(); }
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
- **Since:** build 11300839

## `dota::ObjectStream::end`

```cpp
auto end() const noexcept { return items_.begin() + count_; }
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
- **Since:** build 11300839

## `dota::ObjectStream::Size`

```cpp
size_t Size() const noexcept { return count_; }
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
- **Since:** build 11300839

## `dota::ObjectStream::Empty`

```cpp
bool Empty() const noexcept { return count_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `dota::ObjectStream::par`

```cpp
ParQuery<T, IdentityPred<T>> par() const noexcept;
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
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*