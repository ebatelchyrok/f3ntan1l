# API: `sdk/include/dota/columns.hpp`

## `dota::Unit::Hp`

```cpp
constexpr Health Hp() const noexcept { return Health{}; }
```

- **What:** What: NTTP key for Column<&Unit::Hp> (health snapshot column).
- **Low-level:** Low-level: inline tag, never a read path (see ColumnCell).
- **Cost:** Cost: zero (compile time).
- **Thread:** Thread: any (compile time). Thread level: Any
- **Unit:** Health (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** build 11300839

## `dota::Unit::MaxHp`

```cpp
constexpr Health MaxHp() const noexcept { return Health{}; }
```

- **What:** What: NTTP key for Column<&Unit::MaxHp> (max-health snapshot column).
- **Low-level:** Low-level: inline tag, never a read path (see ColumnCell).
- **Cost:** Cost: zero (compile time).
- **Thread:** Thread: any (compile time). Thread level: Any
- **Unit:** Health (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** build 11300839

## `dota::Unit::Mana`

```cpp
constexpr ::dota::Mana Mana() const noexcept { return ::dota::Mana{}; }
```

- **What:** What: NTTP key for Column<&Unit::Mana> (mana snapshot column).
- **Low-level:** Low-level: inline tag, never a read path (see ColumnCell).
- **Cost:** Cost: zero (compile time).
- **Thread:** Thread: any (compile time). Thread level: Any
- **Unit:** Mana (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** build 11300839

## `dota::Unit::Pos`

```cpp
constexpr WorldPos Pos() const noexcept { return WorldPos{}; }
```

- **What:** What: NTTP key for Column<&Unit::Pos> (position snapshot column).
- **Low-level:** Low-level: inline tag, never a read path (see ColumnCell).
- **Cost:** Cost: zero (compile time).
- **Thread:** Thread: any (compile time). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** build 11300839

## `dota::Unit::Team`

```cpp
constexpr Enum::TeamNum Team() const noexcept {
```

- **What:** What: NTTP key for Column<&Unit::Team> (team snapshot column).
- **Low-level:** Low-level: inline tag, never a read path (see ColumnCell).
- **Cost:** Cost: zero (compile time).
- **Thread:** Thread: any (compile time). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** build 11300839

## `dota::Unit::Flags`

```cpp
constexpr uint32_t Flags() const noexcept { return 0u; }
```

- **What:** What: NTTP key for Column<&Unit::Flags> (flags snapshot column).
- **Low-level:** Low-level: inline tag, never a read path (see ColumnCell).
- **Cost:** Cost: zero (compile time).
- **Thread:** Thread: any (compile time). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** build 11300839

## `dota::Unit::Id`

```cpp
constexpr Handle Id() const noexcept { return Handle{}; }
```

- **What:** What: NTTP key for Column<&Unit::Id> (handle snapshot column).
- **Low-level:** Low-level: inline tag, never a read path (see ColumnCell).
- **Cost:** Cost: zero (compile time).
- **Thread:** Thread: any (compile time). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** build 11300839

## `dota::Unit::Armor`

```cpp
constexpr float Armor() const noexcept { return 0.0f; }
```

- **What:** What: NTTP key for Column<&Unit::Armor> (verb-backed, no snapshot column).
- **Low-level:** Low-level: inline tag, never a read path (see ColumnCell).
- **Cost:** Cost: zero (compile time).
- **Thread:** Thread: any (compile time). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (compile time).
- **Source:** —
- **Since:** build 11300839

## `dota::ColumnLane`

```cpp
template <typename Col> constexpr const typename Col::Value *ColumnLane( const SoAEntityView &v) noexcept {
```

- **What:** What: typed snapshot lane for a column (borrowed, may be null).
- **Low-level:** Low-level: maps the column index to the SoAEntityView lane, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any; the view must outlive the pointer. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::ColumnCell`

```cpp
template <auto Member, typename Expected> constexpr Expected ColumnCell(const SoAEntityView &v, size_t row) noexcept {
```

- **What:** What: reads one typed snapshot cell; the mandatory check point for the
- **Low-level:** Low-level: ColumnLane + bounds check, no verbs.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any; the view must outlive the call. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::BitEq`

```cpp
inline bool BitEq(float a, float b) noexcept {
```

- **What:** What: bitwise float equality (NaN == NaN): snapshot cells never carry a
- **Low-level:** Low-level: std::bit_cast, no CRT, no verbs.
- **Cost:** Cost: O(1).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::BitEq`

```cpp
inline bool BitEq(const Vec3 &a, const Vec3 &b) noexcept {
```

- **What:** What: bitwise Vec3 equality (see BitEq: NaN-stable).
- **Low-level:** Low-level: three u32 compares, no verbs.
- **Cost:** Cost: O(1).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `dota::UpdateColumnTicks`

```cpp
inline size_t UpdateColumnTicks(const SoAEntityView &prev, const SoAEntityView &cur, ColumnMask mask, uint32_t cur_tick, std::span<const uint32_t> prev_ticks, std::span<uint32_t> cell_ticks, uint32_t *col_ticks) noexcept {
```

- **What:** What: advances per-cell and per-column last-change ticks to cur view.
- **Low-level:** Low-level: direct SoA reads, one compare + one u32 write (carry or stamp)
- **Cost:** Cost: O(rows * subscribed columns) cell work; one linear order pre-scan
- **Thread:** Thread: any; both views and prev_ticks must outlive the call. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; both views and prev_ticks must outlive the call.
- **Price:** O(rows * subscribed columns) cell work; one linear order pre-scan
- **Source:** —
- **Since:** build 11300839

## `dota::IsChanged`

```cpp
inline bool IsChanged(ColumnId col, size_t row, uint32_t since_tick, std::span<const uint32_t> cell_ticks, size_t rows) noexcept {
```

- **What:** What: true when cell (col, row) changed after since_tick.
- **Low-level:** Low-level: one u32 compare over the caller-owned tick table.
- **Cost:** Cost: O(1), no allocation.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::ChangedRows`

```cpp
inline size_t ChangedRows(ColumnId col, uint32_t since_tick, std::span<const uint32_t> cell_ticks, size_t rows, std::span<uint32_t> out_rows) noexcept {
```

- **What:** What: rows of one column changed after since_tick, in ascending order.
- **Low-level:** Low-level: linear scan of that column's tick lane, no verbs.
- **Cost:** Cost: O(rows), writes <= cap indices.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(rows), writes <= cap indices.
- **Source:** —
- **Since:** build 11300839

## `dota::CountAdded`

```cpp
inline size_t CountAdded(const SoAEntityView &prev, const SoAEntityView &cur, std::span<uint32_t> out_rows) noexcept {
```

- **What:** What: rows present in cur whose handle is absent in prev (spawned/moved in).
- **Low-level:** Low-level: handle-identity scan over both views, no verbs.
- **Cost:** Cost: O(prev.rows * cur.rows) handle compares, writes <= cap.
- **Thread:** Thread: any; views must outlive the call. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(prev.rows * cur.rows) handle compares, writes <= cap.
- **Source:** —
- **Since:** build 11300839

## `dota::CountRemoved`

```cpp
inline size_t CountRemoved(const SoAEntityView &prev, const SoAEntityView &cur, std::span<uint32_t> out_rows) noexcept {
```

- **What:** What: prev rows whose handle is absent in cur (despawned/moved out).
- **Low-level:** Low-level: handle-identity scan over both views, no verbs.
- **Cost:** Cost: O(prev.rows * cur.rows) handle compares, writes <= cap indices.
- **Thread:** Thread: any; row indices refer to prev. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(prev.rows * cur.rows) handle compares, writes <= cap indices.
- **Source:** —
- **Since:** build 11300839

## `dota::ColumnPollGuard::ShouldPoll`

```cpp
bool ShouldPoll(const uint32_t *col_ticks) noexcept {
```

- **What:** What: true when a subscribed column tick differs from the last poll.
- **Low-level:** Low-level: up to kColumnCount u32 compares, updates the baseline.
- **Cost:** Cost: O(1) (7 compares), no allocation.
- **Thread:** Thread: any; col_ticks must hold kColumnCount entries or be null. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** any; col_ticks must hold kColumnCount entries or be null.
- **Price:** O(1) (7 compares), no allocation.
- **Source:** —
- **Since:** build 11300839

## `dota::GuardUntilColumns`

```cpp
template <typename ColTicksFn, typename Pred> GuardedPredicate<ColTicksFn, Pred> GuardUntilColumns(ColTicksFn col_ticks, ColumnMask mask, Pred pred) noexcept {
```

- **What:** What: builds a column-guarded Until predicate (deduction helper).
- **Low-level:** Low-level: aggregates the tick clock, mask and predicate, no verbs.
- **Cost:** Cost: moves three small callables, no allocation.
- **Thread:** Thread: any (construction); the predicate polls on the game thread. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** moves three small callables, no allocation.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).