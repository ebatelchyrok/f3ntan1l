# API: `sdk/include/dota/query.hpp`

## `dota::UnitStream::WhereTracked`

```cpp
template <typename Pred, typename Apply> UnitStream &WhereTracked(Pred &&pred, Apply &&apply) noexcept {
```

- **What:** What: records the FilterSpec projection while keeping the chain fused (plain Where() clears fusion).
- **Low-level:** Low-level: Where() plus FilterSpec apply; flips fuse_ok_ back when it was set.
- **Cost:** O(1) bookkeeping, no allocation.
- **Thread:** any; pure chain builder.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) bookkeeping, no allocation.
- **Source:** —
- **Since:** —

## `dota::UnitStream::Fused`

```cpp
public: bool Fused() const noexcept { return fuse_ok_; }
```

- **What:** What: reports whether the chain is still fully fused.
- **Low-level:** Low-level: reads fuse_ok_.
- **Cost:** O(1) field read.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) field read.
- **Source:** —
- **Since:** —

## `dota::UnitStream::Spec`

```cpp
const FilterSpec &Spec() const noexcept { return spec_; }
```

- **What:** What: returns the recorded filter projection for the fused path.
- **Low-level:** Low-level: reads spec_.
- **Cost:** O(1) field read.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) field read.
- **Source:** —
- **Since:** —

## `dota::UnitStream::FilterSnapshotRows`

```cpp
size_t FilterSnapshotRows(const SoAEntityView &view, uint32_t *out_rows, size_t cap, const SpatialGrid *grid = nullptr) const noexcept {
```

- **What:** What: runs one fused filter pass over snapshot SoA columns into row indices.
- **Low-level:** Low-level: simd::SnapshotFilterRows (host AVX2/SSE2 verb, else grid, else SSE2).
- **Cost:** no allocation; one pass over columns.
- **Thread:** any; reads a tick snapshot, emits nothing.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; reads a tick snapshot, emits nothing.
- **Price:** Cheap — no allocation; one pass over columns.
- **Source:** —
- **Since:** —

## `dota::UnitStream::FilterSnapshot`

```cpp
fn::FrameSpan<uint32_t> FilterSnapshot(const SnapshotView &snap, std::span<uint32_t> out, const SpatialGrid *grid = nullptr) const noexcept {
```

- **What:** What: same fused pass, result as tick-bound indices into the caller buffer.
- **Low-level:** Low-level: FilterSnapshotRows plus tick-bound fn::FrameSpan.
- **Cost:** no allocation beyond the caller buffer.
- **Thread:** tick-bound result; emits nothing.
- **Unit:** —
- **Thread level:** Any
- **Phase:** tick-bound result; emits nothing.
- **Price:** Cheap — no allocation beyond the caller buffer.
- **Source:** —
- **Since:** —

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
- **Since:** —

## `dota::UnitStream::Push`

```cpp
bool Push(TUnit u) noexcept {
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

## `dota::UnitStream::Overflowed`

```cpp
bool Overflowed() const noexcept { return overflowed_; }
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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

## `dota::UnitStream::Empty`

```cpp
bool Empty() const noexcept { return count_ == 0; }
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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

## `dota::ObjectStream::Push`

```cpp
bool Push(const T &obj) noexcept {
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

## `dota::ObjectStream::Overflowed`

```cpp
bool Overflowed() const noexcept { return overflowed_; }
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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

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
- **Since:** —

## `dota::ObjectStream::Empty`

```cpp
bool Empty() const noexcept { return count_ == 0; }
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
- **Since:** —

## `dota::AbilitiesStream`

```cpp
inline UnitStream<CAbility, 64> CNPC::AbilitiesStream() const noexcept {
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

## `dota::ItemsStream`

```cpp
inline UnitStream<CItem, 64> CNPC::ItemsStream() const noexcept {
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

## `dota::ModifiersStream`

```cpp
inline UnitStream<CModifier, 64> CNPC::ModifiersStream() const noexcept {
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

## `dota::GetHeroesInRadiusStream`

```cpp
inline UnitStream<CHero, 64> CEntity::GetHeroesInRadiusStream(float radius, Enum::TeamType type, bool omit_illusions, bool omit_dormant) const noexcept {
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

## `dota::GetHeroesInRadiusStream`

```cpp
inline UnitStream<CHero, 64> CEntity::GetHeroesInRadiusStream(Distance radius, Enum::TeamType type, bool omit_illusions, bool omit_dormant) const noexcept {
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

## `dota::SelectedUnitsStream`

```cpp
inline UnitStream<CNPC, 64> CPlayer::SelectedUnitsStream() const noexcept {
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

## `dota::Heroes::GetLocal`

```cpp
inline CHero GetLocal() noexcept {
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

## `dota::Heroes::GetTempestDouble`

```cpp
inline CHero GetTempestDouble() noexcept {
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

## `dota::Heroes::GetAllInto`

```cpp
inline size_t GetAllInto(std::span<CHero> out) noexcept {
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

## `dota::Heroes::All`

```cpp
inline UnitStream<CHero, 32> All() noexcept {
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

## `dota::Heroes::GetAll`

```cpp
[[deprecated( )]] inline std::span<const CHero> GetAll() noexcept {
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

## `dota::Heroes::InRadiusInto`

```cpp
inline size_t InRadiusInto(Vector pos, float radius, Enum::TeamNum team, Enum::TeamType type, std::span<CHero> out, bool omit_illusions = false, bool omit_dormant = true) noexcept {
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

## `dota::Heroes::InRadiusInto`

```cpp
inline size_t InRadiusInto(Vector pos, Distance radius, Enum::TeamNum team, Enum::TeamType type, std::span<CHero> out, bool omit_illusions = false, bool omit_dormant = true) noexcept {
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

## `dota::Heroes::InRadiusStream`

```cpp
inline UnitStream<CHero, 32> InRadiusStream(Vector pos, float radius, Enum::TeamNum team, Enum::TeamType type, bool omit_illusions = false, bool omit_dormant = true) noexcept {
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

## `dota::Heroes::InRadiusStream`

```cpp
inline UnitStream<CHero, 32> InRadiusStream(Vector pos, Distance radius, Enum::TeamNum team, Enum::TeamType type, bool omit_illusions = false, bool omit_dormant = true) noexcept {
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

## `dota::Heroes::InRadius`

```cpp
[[deprecated( )]] inline std::span<const CHero> InRadius(Vector pos, float radius, Enum::TeamNum team, Enum::TeamType type, bool omit_illusions = false, bool omit_dormant = true) noexcept {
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

## `dota::Heroes::InRadius`

```cpp
[[deprecated( )]] inline std::span<const CHero> InRadius(Vector pos, Distance radius, Enum::TeamNum team, Enum::TeamType type, bool omit_illusions = false, bool omit_dormant = true) noexcept {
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

## `dota::CustomEntities::GetTempestDouble`

```cpp
inline CHero GetTempestDouble(CAbility ) noexcept {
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

## `dota::CustomEntities::GetSpiritBear`

```cpp
inline CNPC GetSpiritBear(CAbility ) noexcept {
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

## `dota::Entities::Heroes`

```cpp
inline UnitStream<CHero, 32> Heroes() noexcept { return ::dota::Heroes::All(); }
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

## `dota::Entities::ByClassId`

```cpp
inline UnitStream<CNPC, 64> ByClassId(UnitClassId class_id) noexcept {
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

## `dota::Entities::OfClass`

```cpp
template <typename UnitT, size_t Cap = 64> inline UnitStream<UnitT, Cap> OfClass() noexcept {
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

## `dota::Entities::Creeps`

```cpp
inline UnitStream<CNPC, 64> Creeps() noexcept {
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

## `dota::Entities::LaneCreeps`

```cpp
inline UnitStream<CNPC, 64> LaneCreeps() noexcept {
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

## `dota::Entities::NeutralCreeps`

```cpp
inline UnitStream<CNPC, 64> NeutralCreeps() noexcept {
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

## `dota::Entities::Towers`

```cpp
inline UnitStream<CNPC, 64> Towers() noexcept {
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

## `dota::Entities::Buildings`

```cpp
inline UnitStream<CNPC, 64> Buildings() noexcept {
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

## `dota::Entities::Couriers`

```cpp
inline UnitStream<CCourier, 32> Couriers() noexcept {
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

## `dota::Entities::ControllableUnits`

```cpp
inline UnitStream<CNPC, 64> ControllableUnits(Enum::UnitRole role_mask = Enum::kAllUnitRoles) noexcept {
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

## `dota::Engine::IsInGame`

```cpp
inline bool IsInGame() noexcept {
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

## `dota::Engine::ExecuteCommand`

```cpp
inline void ExecuteCommand(std::string_view cmd) noexcept {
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

## `dota::ConCommand::Run`

```cpp
inline void Run(Enum::ConCommandId id) noexcept {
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

## `dota::ConCommand::Run`

```cpp
inline void Run(Enum::ConCommandId id, std::string_view args) noexcept {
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

## `dota::GameRules::GetGameTime`

```cpp
inline float GetGameTime() noexcept {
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

## `dota::GameRules::GetDOTATime`

```cpp
inline float GetDOTATime(bool pregame = false, bool negative = false) noexcept {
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

## `dota::GameRules::GetPing`

```cpp
inline float GetPing() noexcept {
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

## `dota::GameRules::GetTick`

```cpp
inline uint32_t GetTick() noexcept {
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

## `dota::GameRules::MinutePhase`

```cpp
inline Duration MinutePhase() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::GameRules::State`

```cpp
inline Enum::GameState State() noexcept {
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

## `dota::GameRules::IsGameInProgress`

```cpp
inline bool IsGameInProgress() noexcept {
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

## `dota::GameRules::Mode`

```cpp
inline Enum::GameMode Mode() noexcept {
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

## `dota::GameRules::IsDaytime`

```cpp
inline bool IsDaytime() noexcept {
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

## `dota::GameRules::IsNightstalkerNight`

```cpp
inline bool IsNightstalkerNight() noexcept {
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

## `dota::GameRules::IsNighttime`

```cpp
inline bool IsNighttime() noexcept {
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

## `dota::GameRules::TimeOfDay`

```cpp
inline float TimeOfDay() noexcept {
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

## `dota::GameRules::NextBountyRuneIn`

```cpp
inline Duration NextBountyRuneIn() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::GameRules::NextPowerRuneIn`

```cpp
inline Duration NextPowerRuneIn() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::GameRules::NextLotusIn`

```cpp
inline Duration NextLotusIn() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::GameRules::NextWisdomIn`

```cpp
inline Duration NextWisdomIn() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::GameRules::GlyphCooldown`

```cpp
inline Duration GlyphCooldown(Enum::TeamNum team = Enum::TeamNum::None) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::GameRules::ScanCooldown`

```cpp
inline Duration ScanCooldown(Enum::TeamNum team = Enum::TeamNum::None) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::GameRules::ScanCharges`

```cpp
inline int32_t ScanCharges(Enum::TeamNum team = Enum::TeamNum::None) noexcept {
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

## `dota::GameRules::IsPaused`

```cpp
inline bool IsPaused() noexcept {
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

## `dota::GameRules::MatchId`

```cpp
inline uint64_t MatchId() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_unMatchID64 (server)
- **Since:** —

## `dota::GameRules::FrameTime`

```cpp
inline Duration FrameTime() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Duration (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** —

## `dota::GameRules::RulesObject`

```cpp
inline CObject RulesObject() noexcept {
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

## `dota::GameRules::GamePausedFlag`

```cpp
inline bool GamePausedFlag() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bGamePaused (server)
- **Since:** —

## `dota::GameRules::PausingPlayerId`

```cpp
inline int32_t PausingPlayerId() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_pausingPlayerId (server)
- **Since:** —

## `dota::GameRules::UnpausingPlayerId`

```cpp
inline int32_t UnpausingPlayerId() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_unpausingPlayerId (server)
- **Since:** —

## `dota::GameRules::PausesRemaining`

```cpp
inline fn::Option<int32_t> PausesRemaining(uint32_t player_id) noexcept {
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

## `dota::GameRules::LastPauseTime`

```cpp
inline fn::Option<float> LastPauseTime(uint32_t player_id) noexcept {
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

## `dota::GameRules::HeroPickPhase`

```cpp
inline schema_enum::server::DOTA_HeroPickState HeroPickPhase() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nHeroPickState (server)
- **Since:** —

## `dota::GameRules::HeroPickStateTransitionTime`

```cpp
inline float HeroPickStateTransitionTime() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_flHeroPickStateTransitionTime (server)
- **Since:** —

## `dota::GameRules::AllDraftPhase`

```cpp
inline int32_t AllDraftPhase() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nAllDraftPhase (server)
- **Since:** —

## `dota::GameRules::AllDraftRadiantFirst`

```cpp
inline bool AllDraftRadiantFirst() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bAllDraftRadiantFirst (server)
- **Since:** —

## `dota::GameRules::AbilityDraftPhase`

```cpp
inline int32_t AbilityDraftPhase() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nAbilityDraftPhase (server)
- **Since:** —

## `dota::GameRules::AbilityDraftRound`

```cpp
inline int32_t AbilityDraftRound() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nAbilityDraftRoundNumber (server)
- **Since:** —

## `dota::GameRules::AbilityDraftAdvanceSteps`

```cpp
inline int32_t AbilityDraftAdvanceSteps() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nAbilityDraftAdvanceSteps (server)
- **Since:** —

## `dota::GameRules::AbilityDraftPlayerTracker`

```cpp
inline int32_t AbilityDraftPlayerTracker() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nAbilityDraftPlayerTracker (server)
- **Since:** —

## `dota::GameRules::AbilityDraftCurrentPlayerPicked`

```cpp
inline bool AbilityDraftCurrentPlayerPicked() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bAbilityDraftCurrentPlayerHasPicked (server)
- **Since:** —

## `dota::GameRules::IsPlayerDraft`

```cpp
inline bool IsPlayerDraft() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_bIsPlayerDraft (server)
- **Since:** —

## `dota::GameRules::PlayerDraftPhase`

```cpp
inline schema_enum::server::DOTA_PlayerDraftState PlayerDraftPhase() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_ePlayerDraftState (server)
- **Since:** —

## `dota::GameRules::PlayerDraftPick`

```cpp
inline int32_t PlayerDraftPick() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nPlayerDraftPick (server)
- **Since:** —

## `dota::GameRules::PlayerDraftActiveTeam`

```cpp
inline int32_t PlayerDraftActiveTeam() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_nPlayerDraftActiveTeam (server)
- **Since:** —

## `dota::GameRules::PlayerDraftChooseTime`

```cpp
inline float PlayerDraftChooseTime() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_fPlayerDraftChooseTime (server)
- **Since:** —

## `dota::GameRules::PlayerDraftTimeBank`

```cpp
inline fn::Option<float> PlayerDraftTimeBank(uint32_t team_index) noexcept {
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

## `dota::GameRules::DecodeMatchVote`

```cpp
inline schema_enum::server::DOTAMatchVote DecodeMatchVote(int32_t raw_vote) noexcept {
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

## `dota::Teams::Score`

```cpp
inline int32_t Score(Handle team) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iScore (server)
- **Since:** —

## `dota::Teams::HeroKills`

```cpp
inline int32_t HeroKills(Handle team) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iHeroKills (server)
- **Since:** —

## `dota::Teams::TowerKills`

```cpp
inline int32_t TowerKills(Handle team) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iTowerKills (server)
- **Since:** —

## `dota::Teams::BarracksKills`

```cpp
inline int32_t BarracksKills(Handle team) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline FieldId::m_iBarracksKills (server)
- **Since:** —

## `dota::Teams::TeamStats::OfInto`

```cpp
static bool OfInto(Enum::TeamNum team, TeamStats *out) noexcept {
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

## `dota::Teams::TeamStats::IsValid`

```cpp
constexpr bool IsValid() const noexcept { return abi_.valid; }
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

## `dota::Teams::TeamStats::Team`

```cpp
constexpr Enum::TeamNum Team() const noexcept { return abi_.team; }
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

## `dota::Teams::TeamStats::Entity`

```cpp
constexpr dota::Handle Entity() const noexcept { return abi_.team_entity; }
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

## `dota::Teams::TeamStats::ReadMask`

```cpp
constexpr uint8_t ReadMask() const noexcept { return abi_.read_mask; }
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

## `dota::Teams::TeamStats::ScoreValue`

```cpp
constexpr int32_t ScoreValue() const noexcept { return abi_.score; }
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

## `dota::Teams::TeamStats::HeroKillsValue`

```cpp
constexpr int32_t HeroKillsValue() const noexcept { return abi_.hero_kills; }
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

## `dota::Teams::TeamStats::TowerKillsValue`

```cpp
constexpr int32_t TowerKillsValue() const noexcept {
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

## `dota::Teams::TeamStats::BarracksKillsValue`

```cpp
constexpr int32_t BarracksKillsValue() const noexcept {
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

## `dota::Teams::TeamStats::NameHash`

```cpp
constexpr Hash32 NameHash() const noexcept { return abi_.name_hash; }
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

## `dota::Teams::TeamStats::Abi`

```cpp
constexpr const dota::TeamStatsAbi &Abi() const noexcept { return abi_; }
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

## `dota::Teams::Stats`

```cpp
inline TeamStats Stats(Enum::TeamNum team) noexcept {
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

## `dota::Teams::StatsInto`

```cpp
inline bool StatsInto(Enum::TeamNum team, TeamStats *out) noexcept {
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

## `dota::Enemies`

```cpp
template <typename TUnit, size_t MaxCap> inline UnitStream<TUnit, MaxCap> & UnitStream<TUnit, MaxCap>::Enemies() noexcept {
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

## `dota::Allies`

```cpp
template <typename TUnit, size_t MaxCap> inline UnitStream<TUnit, MaxCap> &UnitStream<TUnit, MaxCap>::Allies() noexcept {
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

## `dota::World::LocalHero`

```cpp
[[deprecated( )]] inline CHero LocalHero() noexcept { return ::dota::Heroes::GetLocal(); }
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

## `dota::World::Me`

```cpp
[[deprecated( )]] inline CHero Me() noexcept { return ::dota::Heroes::GetLocal(); }
```

- **What:** What: Local hero as an untyped handle (short sugar over LocalHero()).
- **Low-level:** Low-level: Heroes::GetLocal, same verb as LocalHero().
- **Cost:** one verb per call; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — one verb per call; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::World::Me`

```cpp
template <typename HeroT> [[deprecated( )]] inline fn::Option<HeroT> Me() noexcept {
```

- **What:** What: Local hero narrowed to a generated hero type (heroes::Lion, ...);
- **Low-level:** Low-level: LocalHero() plus the runtime-name-hash check of As<HeroT>().
- **Cost:** one verb per call; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities. NOTE (SAM-198 fix 4): [[deprecated]] sits after the template-head — MSVC 19.44 rejects the attribute before `template <...>` (C2059).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities. NOTE (SAM-198 fix 4): [[deprecated]] sits after the template-head — MSVC 19.44 rejects the attribute before `template <...>` (C2059).
- **Price:** Cheap — one verb per call; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::World::Heroes`

```cpp
[[deprecated()]] inline UnitStream<CHero, 32> Heroes() noexcept {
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

## `dota::World::Creeps`

```cpp
[[deprecated()]] inline UnitStream<CNPC, 64> Creeps() noexcept {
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

## `dota::World::LaneCreeps`

```cpp
[[deprecated()]] inline UnitStream<CNPC, 64> LaneCreeps() noexcept {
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

## `dota::World::NeutralCreeps`

```cpp
[[deprecated()]] inline UnitStream<CNPC, 64> NeutralCreeps() noexcept {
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

## `dota::World::Towers`

```cpp
[[deprecated()]] inline UnitStream<CNPC, 64> Towers() noexcept {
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

## `dota::World::Buildings`

```cpp
[[deprecated()]] inline UnitStream<CNPC, 64> Buildings() noexcept {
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

## `dota::World::OfClass`

```cpp
template <typename UnitT, size_t Cap = 64> [[deprecated()]] inline UnitStream<UnitT, Cap> OfClass() noexcept {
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

## `dota::World::ControllableUnits`

```cpp
[[deprecated()]] inline UnitStream<CNPC, 64> ControllableUnits(Enum::UnitRole role_mask = Enum::kAllUnitRoles) noexcept {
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

## `dota::World::Trees`

```cpp
[[deprecated()]] inline ObjectStream<CTree, 128> Trees() noexcept {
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

## `dota::World::TempTrees`

```cpp
[[deprecated()]] inline ObjectStream<CTree, 128> TempTrees() noexcept {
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

## `dota::World::Runes`

```cpp
[[deprecated()]] inline ObjectStream<CRune, 32> Runes() noexcept {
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

## `dota::World::DroppedItems`

```cpp
[[deprecated()]] inline ObjectStream<CPhysicalItem, 64> DroppedItems() noexcept {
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

## `dota::World::Thinkers`

```cpp
[[deprecated()]] inline ObjectStream<CThinker, 64> Thinkers() noexcept {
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

## `dota::World::Wards`

```cpp
[[deprecated()]] inline ObjectStream<CWard, 64> Wards() noexcept {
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

## `dota::World::Couriers`

```cpp
[[deprecated()]] inline UnitStream<CCourier, 32> Couriers() noexcept {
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

## `dota::World::Watchers`

```cpp
[[deprecated()]] inline UnitStream<CWatcher, 32> Watchers() noexcept {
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

## `dota::World::LotusPools`

```cpp
[[deprecated()]] inline UnitStream<CLotusPool, 16> LotusPools() noexcept {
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

## `dota::World::WisdomShrines`

```cpp
[[deprecated()]] inline UnitStream<CWisdomShrine, 16> WisdomShrines() noexcept {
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

## `dota::World::TwinGates`

```cpp
[[deprecated()]] inline UnitStream<CTwinGate, 16> TwinGates() noexcept {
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

## `dota::World::Tormentors`

```cpp
[[deprecated()]] inline UnitStream<CTormentor, 16> Tormentors() noexcept {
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

## `dota::World::AlliedFountainPos`

```cpp
inline Vector AlliedFountainPos(CEntity me) noexcept {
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

## `dota::World::EnemyHeroesNearCount`

```cpp
inline size_t EnemyHeroesNearCount(Vector pos, CEntity me, Distance danger_radius) noexcept {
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

## `dota::World::HasIncomingEnemyTeleportNear`

```cpp
inline bool HasIncomingEnemyTeleportNear(Vector pos, CEntity me, Distance danger_radius) noexcept {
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

## `dota::World::GroundZ`

```cpp
inline float GroundZ(Vector pos) noexcept {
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

## `dota::World::HasLineOfSight`

```cpp
inline bool HasLineOfSight(Vector from, Vector to) noexcept {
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

## `dota::World::TreesInRadius`

```cpp
inline ObjectStream<CTree, 128> TreesInRadius(Vector pos, Distance radius) noexcept {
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

## `dota::World::VisionRangeOf`

```cpp
inline int32_t VisionRangeOf(const CNPC &unit) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** offline fields::DayVision (server); offline fields::NightVision (server)
- **Since:** —

## `dota::World::IsPointVisible`

```cpp
inline bool IsPointVisible(Vector pos, Enum::TeamNum team = Enum::TeamNum::None) noexcept {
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

## `dota::World::NearestHeroToCursor`

```cpp
inline CHero NearestHeroToCursor(Enum::TeamType side = Enum::TeamType::Enemy) noexcept {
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

## `dota::Census::ClassesInto`

```cpp
inline size_t ClassesInto(std::span<ClassCensusEntryAbi> out) noexcept {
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

## `dota::Census::ClassesValue`

```cpp
inline fn::Vec<ClassCensusEntryAbi, 32> ClassesValue() noexcept {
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

## `dota::Census::Get`

```cpp
inline bool Get(WorldCensusAbi *out) noexcept {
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

## `dota::Census::ClassCount`

```cpp
inline uint32_t ClassCount() noexcept {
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

## `dota::Census::HasClass`

```cpp
inline bool HasClass(Hash32 class_hash) noexcept {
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

## `dota::Census::EntitiesInto`

```cpp
inline size_t EntitiesInto(Hash32 class_hash, std::span<Handle> out) noexcept {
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

## `dota::GetSelectedUnitsStream`

```cpp
inline UnitStream<CNPC, 64> Player::GetSelectedUnitsStream() noexcept {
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