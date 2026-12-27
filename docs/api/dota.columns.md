# API: `sdk/include/dota/columns.hpp`

## `dota::Unit::Hp`

```cpp
constexpr Health Hp() const noexcept { return Health{}; }
```

- **What:** NTTP key for Column<&Unit::Hp> (health snapshot column).
- **Low-level:** inline tag, never a read path (see ColumnCell).
- **Cost:** zero (compile time).
- **Thread:** any (compile time).
- **Unit:** Health (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** —

## `dota::Unit::MaxHp`

```cpp
constexpr Health MaxHp() const noexcept { return Health{}; }
```

- **What:** NTTP key for Column<&Unit::MaxHp> (max-health snapshot column).
- **Low-level:** inline tag, never a read path (see ColumnCell).
- **Cost:** zero (compile time).
- **Thread:** any (compile time).
- **Unit:** Health (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** —

## `dota::Unit::Mana`

```cpp
constexpr ::dota::Mana Mana() const noexcept { return ::dota::Mana{}; }
```

- **What:** NTTP key for Column<&Unit::Mana> (mana snapshot column).
- **Low-level:** inline tag, never a read path (see ColumnCell).
- **Cost:** zero (compile time).
- **Thread:** any (compile time).
- **Unit:** Mana (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** —

## `dota::Unit::Pos`

```cpp
constexpr WorldPos Pos() const noexcept { return WorldPos{}; }
```

- **What:** NTTP key for Column<&Unit::Pos> (position snapshot column).
- **Low-level:** inline tag, never a read path (see ColumnCell).
- **Cost:** zero (compile time).
- **Thread:** any (compile time).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** —

## `dota::Unit::Team`

```cpp
constexpr Enum::TeamNum Team() const noexcept {
```

- **What:** NTTP key for Column<&Unit::Team> (team snapshot column).
- **Low-level:** inline tag, never a read path (see ColumnCell).
- **Cost:** zero (compile time).
- **Thread:** any (compile time).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** —

## `dota::Unit::Flags`

```cpp
constexpr uint32_t Flags() const noexcept { return 0u; }
```

- **What:** NTTP key for Column<&Unit::Flags> (flags snapshot column).
- **Low-level:** inline tag, never a read path (see ColumnCell).
- **Cost:** zero (compile time).
- **Thread:** any (compile time).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** —

## `dota::Unit::Id`

```cpp
constexpr Handle Id() const noexcept { return Handle{}; }
```

- **What:** NTTP key for Column<&Unit::Id> (handle snapshot column).
- **Low-level:** inline tag, never a read path (see ColumnCell).
- **Cost:** zero (compile time).
- **Thread:** any (compile time).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** —

## `dota::Unit::Armor`

```cpp
constexpr float Armor() const noexcept { return 0.0f; }
```

- **What:** NTTP key for Column<&Unit::Armor> (verb-backed, no snapshot column).
- **Low-level:** inline tag, never a read path (see ColumnCell).
- **Cost:** zero (compile time).
- **Thread:** any (compile time).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** —

## `dota::ColumnLane`

```cpp
template <typename Col> constexpr const typename Col::Value *ColumnLane( const SoAEntityView &v) noexcept {
```

- **What:** typed snapshot lane for a column (borrowed, may be null).
- **Low-level:** maps the column index to the SoAEntityView lane, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** any; the view must outlive the pointer.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::ColumnCell`

```cpp
template <auto Member, typename Expected> constexpr Expected ColumnCell(const SoAEntityView &v, size_t row) noexcept {
```

- **What:** reads one typed snapshot cell; the mandatory check point for the column value type (a wrong Expected or a non-snapshot member fails here, not just at the bare trait).
- **Low-level:** ColumnLane + bounds check, no verbs.
- **Cost:** O(1), no allocation.
- **Thread:** any; the view must outlive the call.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::BitEq`

```cpp
inline bool BitEq(float a, float b) noexcept {
```

- **What:** bitwise float equality (NaN == NaN): snapshot cells never carry a payload in NaN bits, so identical bytes mean "unchanged" while != would re-report a quiet NaN cell on every tick.
- **Low-level:** std::bit_cast, no CRT, no verbs.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::BitEq`

```cpp
inline bool BitEq(const Vec3 &a, const Vec3 &b) noexcept {
```

- **What:** bitwise Vec3 equality (see BitEq: NaN-stable).
- **Low-level:** three u32 compares, no verbs.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** —

## `dota::UpdateColumnTicks`

```cpp
inline size_t UpdateColumnTicks(const SoAEntityView &prev, const SoAEntityView &cur, ColumnMask mask, uint32_t cur_tick, std::span<const uint32_t> prev_ticks, std::span<uint32_t> cell_ticks, uint32_t *col_ticks) noexcept {
```

- **What:** advances per-cell and per-column last-change ticks to cur view. Rows are matched by handle identity, not by index: a mid-list insert, remove or reorder shifts indices but matched rows compare by content and carry their tick to the new index (no false Changed, no missed change).
- **Low-level:** direct SoA reads, one compare + one u32 write (carry or stamp) per cell, only for masked columns; no verbs, no allocations.
- **Cost:** O(rows * subscribed columns) cell work; one linear order pre-scan on the fast path (same handle order), one handle probe per row when the order moved (O(prev.rows * cur.rows) probes total, shared by all lanes). Caller-owned buffers, zero allocs.
- **Thread:** any; both views and prev_ticks must outlive the call.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; both views and prev_ticks must outlive the call.
- **Price:** Heavy — O(rows * subscribed columns) cell work; one linear order pre-scan on the fast path (same handle order), one handle probe per row when the order moved (O(prev.rows * cur.rows) probes total, shared by all lanes). Caller-owned buffers, zero allocs.
- **Source:** —
- **Since:** —

## `dota::IsChanged`

```cpp
inline bool IsChanged(ColumnId col, size_t row, uint32_t since_tick, std::span<const uint32_t> cell_ticks, size_t rows) noexcept {
```

- **What:** true when cell (col, row) changed after since_tick.
- **Low-level:** one u32 compare over the caller-owned tick table.
- **Cost:** O(1), no allocation.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no allocation.
- **Source:** —
- **Since:** —

## `dota::ChangedRows`

```cpp
inline size_t ChangedRows(ColumnId col, uint32_t since_tick, std::span<const uint32_t> cell_ticks, size_t rows, std::span<uint32_t> out_rows) noexcept {
```

- **What:** rows of one column changed after since_tick, in ascending order.
- **Low-level:** linear scan of that column's tick lane, no verbs.
- **Cost:** O(rows), writes <= cap indices.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(rows), writes <= cap indices.
- **Source:** —
- **Since:** —

## `dota::CountAdded`

```cpp
inline size_t CountAdded(const SoAEntityView &prev, const SoAEntityView &cur, std::span<uint32_t> out_rows) noexcept {
```

- **What:** rows present in cur whose handle is absent in prev (spawned/moved in).
- **Low-level:** handle-identity scan over both views, no verbs.
- **Cost:** O(prev.rows * cur.rows) handle compares, writes <= cap.
- **Thread:** any; views must outlive the call.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(prev.rows * cur.rows) handle compares, writes <= cap.
- **Source:** —
- **Since:** —

## `dota::CountRemoved`

```cpp
inline size_t CountRemoved(const SoAEntityView &prev, const SoAEntityView &cur, std::span<uint32_t> out_rows) noexcept {
```

- **What:** prev rows whose handle is absent in cur (despawned/moved out).
- **Low-level:** handle-identity scan over both views, no verbs.
- **Cost:** O(prev.rows * cur.rows) handle compares, writes <= cap indices.
- **Thread:** any; row indices refer to prev.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(prev.rows * cur.rows) handle compares, writes <= cap indices.
- **Source:** —
- **Since:** —

## `dota::ColumnPollGuard::ShouldPoll`

```cpp
bool ShouldPoll(const uint32_t *col_ticks) noexcept {
```

- **What:** true when a subscribed column tick differs from the last poll.
- **Low-level:** up to kColumnCount u32 compares, updates the baseline.
- **Cost:** O(1) (7 compares), no allocation.
- **Thread:** any; col_ticks must hold kColumnCount entries or be null.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; col_ticks must hold kColumnCount entries or be null.
- **Price:** Cheap — O(1) (7 compares), no allocation.
- **Source:** —
- **Since:** —

## `dota::GuardUntilColumns`

```cpp
template <typename ColTicksFn, typename Pred> GuardedPredicate<ColTicksFn, Pred> GuardUntilColumns(ColTicksFn col_ticks, ColumnMask mask, Pred pred) noexcept {
```

- **What:** builds a column-guarded Until predicate (deduction helper).
- **Low-level:** aggregates the tick clock, mask and predicate, no verbs.
- **Cost:** moves three small callables, no allocation.
- **Thread:** any (construction); the predicate polls on the game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — moves three small callables, no allocation.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).