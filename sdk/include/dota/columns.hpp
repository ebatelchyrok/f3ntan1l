#pragma once

// SAM-173 [plan v3 B1-6, D-07/D-08]: typed snapshot columns.
//
// A Column is compile-time metadata over a snapshot cell: value type, unit,
// column index, schema hash (IR) and stream level. The `&dota::Unit::Armor`
// spelling is only a key: at runtime there is a column number known at
// compile time. Per-cell last-change ticks live in caller-owned buffers and
// advance in UpdateColumnTicks (one compare + one u32 write per cell, only
// for subscribed columns); Changed/Added/Removed read them without touching
// the game. No ABI change (no new X() verbs): this header builds on the
// SAM-162 COW ring column order (host/src/snapshot_ring.hpp kSnapColumns)
// without duplicating its storage.

#include "dota/field_traits.hpp"
#include "dota/generated/schema_field_traits.gen.hpp"
#include "dota/types.hpp"
#include "dota/units.hpp"
#include "fn/crt.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>
#include <utility>

namespace dota {

// Snapshot stream level (IR #IrThreadLevel: Any | ReadPhase | Game | Draw).
// SoA columns are readable from workers via SnapshotView; verb-backed fields
// (Armor in V1) need the game thread.
enum class Stream : uint8_t { Any = 0, ReadPhase = 1, Game = 2, Draw = 3 };

// Column index in SoAEntityView. The order MUST match the host COW ring
// (host/src/snapshot_ring.hpp kSnapColumns: handles, positions, healths,
// max_healths, manas, teams, flags); pinned by static_assert in
// host/src/schema_bridge.cpp (the single host TU including this header).
enum class ColumnId : uint8_t {
  Handles = 0,
  Positions = 1,
  Healths = 2,
  MaxHealths = 3,
  Manas = 4,
  Teams = 5,
  Flags = 6,
  Count = 7,
};

inline constexpr uint32_t kColumnCount =
    static_cast<uint32_t>(ColumnId::Count);
// Sentinel "column number" for fields without a snapshot column yet
// (Armor in V1, lands in wave 2): not a valid cell_ticks index.
inline constexpr uint32_t kNoColumn = kColumnCount;
// Subscription mask bit for column c: (1u << c). Only masked columns are
// compared and written by UpdateColumnTicks (D-07: the subscriber list is
// owned by codegen in wave 2; V1 callers pass it explicitly).
using ColumnMask = uint32_t;
inline constexpr ColumnMask kAllSnapshotColumns =
    (kColumnCount >= 32u ? ~0u : ((1u << kColumnCount) - 1u));

// Minimal snapshot-row facade. The accessors are NTTP keys for Column<...>
// (defined constexpr bodies returning neutral defaults: MSVC rejects
// pointers to deleted functions with C2280, and declared-only methods risk
// an undefined symbol at the COFF audit if ever called; the snapshot owns
// the data, these are never a read path — read through ColumnCell).
// 8-byte trivially copyable handle, no vtable (AGENTS.md section 4).
// V1 hand-written (8 keys); the subscriber list and any further keys are
// wave-2 codegen-owned per the task text.
struct Unit {
  Handle h_{};

  constexpr Unit() noexcept = default;
  constexpr explicit Unit(Handle h) noexcept : h_(h) {}

  constexpr bool operator==(const Unit &) const noexcept = default;

  // What: NTTP key for Column<&Unit::Hp> (health snapshot column).
  // Low-level: inline tag, never a read path (see ColumnCell).
  // Cost: zero (compile time).
  // Thread: any (compile time).
  constexpr Health Hp() const noexcept { return Health{}; }
  // What: NTTP key for Column<&Unit::MaxHp> (max-health snapshot column).
  // Low-level: inline tag, never a read path (see ColumnCell).
  // Cost: zero (compile time).
  // Thread: any (compile time).
  constexpr Health MaxHp() const noexcept { return Health{}; }
  // What: NTTP key for Column<&Unit::Mana> (mana snapshot column).
  // Low-level: inline tag, never a read path (see ColumnCell).
  // Cost: zero (compile time).
  // Thread: any (compile time).
  constexpr ::dota::Mana Mana() const noexcept { return ::dota::Mana{}; }
  // What: NTTP key for Column<&Unit::Pos> (position snapshot column).
  // Low-level: inline tag, never a read path (see ColumnCell).
  // Cost: zero (compile time).
  // Thread: any (compile time).
  constexpr WorldPos Pos() const noexcept { return WorldPos{}; }
  // What: NTTP key for Column<&Unit::Team> (team snapshot column).
  // Low-level: inline tag, never a read path (see ColumnCell).
  // Cost: zero (compile time).
  // Thread: any (compile time).
  constexpr Enum::TeamNum Team() const noexcept {
    return Enum::TeamNum::None;
  }
  // What: NTTP key for Column<&Unit::Flags> (flags snapshot column).
  // Low-level: inline tag, never a read path (see ColumnCell).
  // Cost: zero (compile time).
  // Thread: any (compile time).
  constexpr uint32_t Flags() const noexcept { return 0u; }
  // What: NTTP key for Column<&Unit::Id> (handle snapshot column).
  // Low-level: inline tag, never a read path (see ColumnCell).
  // Cost: zero (compile time).
  // Thread: any (compile time).
  constexpr Handle Id() const noexcept { return Handle{}; }
  // What: NTTP key for Column<&Unit::Armor> (verb-backed, no snapshot column).
  // Low-level: inline tag, never a read path (see ColumnCell).
  // Cost: zero (compile time).
  // Thread: any (compile time).
  constexpr float Armor() const noexcept { return 0.0f; }
};

static_assert(sizeof(Unit) == 8, "dota::Unit must stay an 8-byte handle");
static_assert(std::is_trivially_copyable_v<Unit>,
              "dota::Unit must stay trivially copyable");

// Typed column descriptor: Column<&Unit::Hp>::Value is the snapshot cell
// type, kColumn its index, kSchemaHash the IR field hash, kStream the read
// level. Unknown members hit the primary template's static_assert.
template <auto Member> struct Column {
  static_assert(sizeof(Member) == 0,
                "[SAM173-E02] Column: this member is not a snapshot column "
                "(V1 knows the 7 SoA columns through dota::Unit::"
                "Hp/MaxHp/Mana/Pos/Team/Flags/Id plus metadata-only "
                "dota::Unit::Armor; other members land with codegen).");
};

template <> struct Column<&Unit::Hp> {
  using Value = float;
  using Units = Health;
  static constexpr ColumnId kColumn = ColumnId::Healths;
  static constexpr bool kInSnapshot = true;
  static constexpr schema::FieldId kSchemaField = schema::FieldId::m_iHealth;
  static constexpr Hash32 kSchemaHash =
      static_cast<Hash32>(kSchemaField);
  static constexpr Stream kStream = Stream::Any;
  static_assert(schema::FieldTrait<kSchemaField>::kKnown,
                "[SAM173-IR] m_iHealth left the IR schema dump");
  // Dual pin (D-10): the IR field is int32, the snapshot lane is float by
  // design (normalized at scene build); drift on either side must fail.
  static_assert(
      std::is_same_v<typename schema::FieldTrait<kSchemaField>::ValueType,
                     int32_t>,
      "[SAM173-IR] m_iHealth type drifted from int32; the snapshot lane "
      "stays float, fix the normalization, not this pin");
  static_assert(
      std::is_same_v<Value, std::remove_cv_t<std::remove_pointer_t<decltype(
                                std::declval<SoAEntityView>().healths)>>>,
      "[SAM173-IR] snapshot health lane type drifted from float; Column "
      "Value must track SoAEntityView");
};

template <> struct Column<&Unit::MaxHp> {
  using Value = float;
  using Units = Health;
  static constexpr ColumnId kColumn = ColumnId::MaxHealths;
  static constexpr bool kInSnapshot = true;
  static constexpr schema::FieldId kSchemaField =
      schema::FieldId::m_iMaxHealth;
  static constexpr Hash32 kSchemaHash =
      static_cast<Hash32>(kSchemaField);
  static constexpr Stream kStream = Stream::Any;
  static_assert(schema::FieldTrait<kSchemaField>::kKnown,
                "[SAM173-IR] m_iMaxHealth left the IR schema dump");
  // Dual pin (D-10): the IR field is int32, the snapshot lane is float by
  // design (normalized at scene build); drift on either side must fail.
  static_assert(
      std::is_same_v<typename schema::FieldTrait<kSchemaField>::ValueType,
                     int32_t>,
      "[SAM173-IR] m_iMaxHealth type drifted from int32; the snapshot lane "
      "stays float, fix the normalization, not this pin");
  static_assert(
      std::is_same_v<Value, std::remove_cv_t<std::remove_pointer_t<decltype(
                                std::declval<SoAEntityView>().max_healths)>>>,
      "[SAM173-IR] snapshot max-health lane type drifted from float; Column "
      "Value must track SoAEntityView");
};

template <> struct Column<&Unit::Mana> {
  using Value = float;
  using Units = ::dota::Mana;
  static constexpr ColumnId kColumn = ColumnId::Manas;
  static constexpr bool kInSnapshot = true;
  static constexpr schema::FieldId kSchemaField = schema::FieldId::m_flMana;
  static constexpr Hash32 kSchemaHash =
      static_cast<Hash32>(kSchemaField);
  static constexpr Stream kStream = Stream::Any;
  static_assert(schema::FieldTrait<kSchemaField>::kKnown,
                "[SAM173-IR] m_flMana left the IR schema dump");
  static_assert(
      std::is_same_v<Value,
                     typename schema::FieldTrait<kSchemaField>::ValueType>,
      "[SAM173-IR] snapshot mana cell type drifted from schema");
  static_assert(
      std::is_same_v<Value, std::remove_cv_t<std::remove_pointer_t<decltype(
                                std::declval<SoAEntityView>().manas)>>>,
      "[SAM173-IR] snapshot mana lane type drifted from float; Column "
      "Value must track SoAEntityView");
};

template <> struct Column<&Unit::Pos> {
  using Value = Vec3;
  using Units = WorldPos;
  static constexpr ColumnId kColumn = ColumnId::Positions;
  static constexpr bool kInSnapshot = true;
  static constexpr schema::FieldId kSchemaField =
      schema::FieldId::m_vecOrigin;
  static constexpr Hash32 kSchemaHash =
      static_cast<Hash32>(kSchemaField);
  static constexpr Stream kStream = Stream::Any;
  static_assert(schema::FieldTrait<kSchemaField>::kKnown,
                "[SAM173-IR] m_vecOrigin left the IR schema dump");
  // Dual pin (D-10): the IR field is WorldPos, the snapshot lane is Vec3
  // (layout-compatible {x, y, z} floats, converted at the SoA boundary);
  // drift on either side must fail.
  static_assert(
      std::is_same_v<typename schema::FieldTrait<kSchemaField>::ValueType,
                     WorldPos>,
      "[SAM173-IR] m_vecOrigin type drifted from WorldPos; the snapshot "
      "lane stays Vec3, fix the conversion, not this pin");
  static_assert(
      std::is_same_v<Value, std::remove_cv_t<std::remove_pointer_t<decltype(
                                std::declval<SoAEntityView>().positions)>>>,
      "[SAM173-IR] snapshot position lane type drifted from Vec3; Column "
      "Value must track SoAEntityView");
};

template <> struct Column<&Unit::Team> {
  using Value = uint8_t;
  using Units = Enum::TeamNum;
  static constexpr ColumnId kColumn = ColumnId::Teams;
  static constexpr bool kInSnapshot = true;
  static constexpr schema::FieldId kSchemaField =
      schema::FieldId::m_iTeamNum;
  static constexpr Hash32 kSchemaHash =
      static_cast<Hash32>(kSchemaField);
  static constexpr Stream kStream = Stream::Any;
  static_assert(
      std::is_same_v<Value,
                     typename schema::FieldTrait<kSchemaField>::ValueType>,
      "[SAM173-IR] snapshot team cell type drifted from schema");
  static_assert(
      std::is_same_v<Value, std::remove_cv_t<std::remove_pointer_t<decltype(
                                std::declval<SoAEntityView>().teams)>>>,
      "[SAM173-IR] snapshot team lane type drifted from uint8_t; Column "
      "Value must track SoAEntityView");
};

template <> struct Column<&Unit::Flags> {
  using Value = uint32_t;
  using Units = uint32_t;
  static constexpr ColumnId kColumn = ColumnId::Flags;
  static constexpr bool kInSnapshot = true;
  // No kSchemaField/kSchemaHash by design: the flags lane is a host-computed
  // synthetic (kFlagAlive/Dormant/Illusion/Clone/Hero in SoAEntityView), not
  // a single IR netvar, so there is no schema field to pin.
  static_assert(
      std::is_same_v<Value, std::remove_cv_t<std::remove_pointer_t<decltype(
                                std::declval<SoAEntityView>().flags)>>>,
      "[SAM173-IR] snapshot flags lane type drifted from uint32_t; Column "
      "Value must track SoAEntityView");
  static constexpr Stream kStream = Stream::Any;
};

template <> struct Column<&Unit::Id> {
  using Value = Handle;
  using Units = Handle;
  static constexpr ColumnId kColumn = ColumnId::Handles;
  static constexpr bool kInSnapshot = true;
  // No kSchemaField/kSchemaHash by design: the id lane is the entity handle
  // (snapshot row identity), not an IR netvar, so there is no schema field
  // to pin.
  static_assert(
      std::is_same_v<Value, std::remove_cv_t<std::remove_pointer_t<decltype(
                                std::declval<SoAEntityView>().handles)>>>,
      "[SAM173-IR] snapshot handle lane type drifted from Handle; Column "
      "Value must track SoAEntityView");
  static constexpr Stream kStream = Stream::Any;
};

template <> struct Column<&Unit::Armor> {
  using Value = float;
  using Units = float;
  // No snapshot column in V1 (SoA carries 7 columns; armor rides the
  // NPC_GetPhysicalArmor verb). Reserved index 7, wave 2 storage.
  static constexpr uint32_t kColumn = kNoColumn;
  static constexpr bool kInSnapshot = false;
  static constexpr schema::FieldId kSchemaField =
      schema::FieldId::m_flPhysicalArmorValue;
  static constexpr Hash32 kSchemaHash =
      static_cast<Hash32>(kSchemaField);
  static constexpr Stream kStream = Stream::Game;
  static_assert(schema::FieldTrait<kSchemaField>::kKnown,
                "[SAM173-IR] m_flPhysicalArmorValue left the IR dump");
  static_assert(
      std::is_same_v<Value,
                     typename schema::FieldTrait<kSchemaField>::ValueType>,
      "[SAM173-IR] armor value type drifted from schema");
};

// What: pins the snapshot cell type of a column at compile time.
// Low-level: pure type trait, no codegen.
// Cost: zero at runtime.
// Thread: any (compile time).
template <typename Col, typename Expected> struct CheckColumnValue {
  static_assert(
      std::is_same_v<typename Col::Value, Expected>,
      "[SAM173-E01] Column value-type mismatch: this column's Value is not "
      "Expected (read the column's Value alias and fix the reader type).");
  static constexpr bool kOk = true;
};

// What: typed snapshot lane for a column (borrowed, may be null).
// Low-level: maps the column index to the SoAEntityView lane, no verbs.
// Cost: O(1), no allocation.
// Thread: any; the view must outlive the pointer.
template <typename Col>
constexpr const typename Col::Value *ColumnLane(
    const SoAEntityView &v) noexcept {
  // uint32_t compare: kColumn is ColumnId for snapshot columns but a plain
  // index (kNoColumn) for verb-backed ones.
  constexpr uint32_t kCol = static_cast<uint32_t>(Col::kColumn);
  if constexpr (kCol == static_cast<uint32_t>(ColumnId::Handles))
    return v.handles;
  else if constexpr (kCol == static_cast<uint32_t>(ColumnId::Positions))
    return v.positions;
  else if constexpr (kCol == static_cast<uint32_t>(ColumnId::Healths))
    return v.healths;
  else if constexpr (kCol == static_cast<uint32_t>(ColumnId::MaxHealths))
    return v.max_healths;
  else if constexpr (kCol == static_cast<uint32_t>(ColumnId::Manas))
    return v.manas;
  else if constexpr (kCol == static_cast<uint32_t>(ColumnId::Teams))
    return v.teams;
  else if constexpr (kCol == static_cast<uint32_t>(ColumnId::Flags))
    return v.flags;
  else
    return nullptr; // non-snapshot column (Armor): no lane
}

// What: reads one typed snapshot cell; the mandatory check point for the
// column value type (a wrong Expected or a non-snapshot member fails here,
// not just at the bare trait).
// Low-level: ColumnLane + bounds check, no verbs.
// Cost: O(1), no allocation.
// Thread: any; the view must outlive the call.
template <auto Member, typename Expected>
constexpr Expected ColumnCell(const SoAEntityView &v, size_t row) noexcept {
  using Col = Column<Member>;
  static_assert(CheckColumnValue<Col, Expected>::kOk,
                "[SAM173-E01] ColumnCell value-type mismatch: this column's "
                "Value is not Expected (read the column's Value alias and "
                "fix the reader type).");
  static_assert(Col::kInSnapshot,
                "[SAM173-E03] ColumnCell: this column has no snapshot lane "
                "(verb-backed field, read it on the game thread, not from "
                "the snapshot).");
  const Expected *lane = ColumnLane<Col>(v);
  if (lane == nullptr || row >= v.count) {
    FN_ASSERT(false, "columns: ColumnCell out of range or missing lane");
    return Expected{};
  }
  return lane[row];
}

// What: bitwise float equality (NaN == NaN): snapshot cells never carry a
// payload in NaN bits, so identical bytes mean "unchanged" while != would
// re-report a quiet NaN cell on every tick.
// Low-level: std::bit_cast, no CRT, no verbs.
// Cost: O(1). Thread: any.
inline bool BitEq(float a, float b) noexcept {
  return std::bit_cast<uint32_t>(a) == std::bit_cast<uint32_t>(b);
}

// What: bitwise Vec3 equality (see BitEq: NaN-stable).
// Low-level: three u32 compares, no verbs. Cost: O(1). Thread: any.
inline bool BitEq(const Vec3 &a, const Vec3 &b) noexcept {
  return BitEq(a.x, b.x) && BitEq(a.y, b.y) && BitEq(a.z, b.z);
}

// What: advances per-cell and per-column last-change ticks to cur view.
// Rows are matched by handle identity, not by index: a mid-list insert or
// remove shifts indices but matched rows compare equal (no false Changed).
// Stateless content diff: the caller rotates prev to cur after every tick
// (comparing the same content twice re-reports it).
// Removed rows keep their old ticks: no valid Changed query for them.
// Low-level: direct SoA reads, one compare + one u32 write per cell, only
// for masked columns; no verbs, no allocations.
// Cost: O(rows * subscribed columns) on the fast path (same handle order,
// one linear pre-scan); O(prev.rows * cur.rows) handle probes when the
// order moved. Caller-owned buffers, zero allocs.
// Thread: any; both views must outlive the call.
inline size_t UpdateColumnTicks(const SoAEntityView &prev,
                               const SoAEntityView &cur, ColumnMask mask,
                               uint32_t cur_tick,
                               std::span<uint32_t> cell_ticks,
                               uint32_t *col_ticks) noexcept {
  const size_t rows = cur.count;
  if (cell_ticks.size() < rows * kColumnCount) {
    FN_ASSERT(false, "columns: cell_ticks too small");
    return 0;
  }
  if (col_ticks == nullptr) {
    FN_ASSERT(false, "columns: col_ticks is null");
    return 0;
  }
  if (rows == 0) {
    // No cells to stamp. Membership loss still moves the lanes (parity with
    // the ring COW col_tick, which dirties on any byte-count change).
    if (prev.count != 0) {
      for (uint32_t c = 0; c < kColumnCount; ++c) {
        if ((mask & (1u << c)) != 0)
          col_ticks[c] = cur_tick;
      }
    }
    return 0;
  }
  if (prev.count == 0) {
    // No prev cells (legitimately empty, lanes may be null): every cur row
    // is added — stamp all subscribed lanes, no comparison, no assert.
    uint32_t *ticks0 = cell_ticks.data();
    size_t per_row = 0;
    for (uint32_t c = 0; c < kColumnCount; ++c) {
      if ((mask & (1u << c)) == 0)
        continue;
      col_ticks[c] = cur_tick;
      ++per_row;
    }
    for (size_t i = 0; i < rows; ++i) {
      for (uint32_t c = 0; c < kColumnCount; ++c) {
        if ((mask & (1u << c)) != 0)
          ticks0[i * kColumnCount + c] = cur_tick;
      }
    }
    return rows * per_row;
  }
  // Fast path: identical handle order (the common tick). One linear
  // pre-scan, then the budgeted one-compare-plus-one-write per cell.
  bool same_order = (prev.count == rows) && (prev.handles != nullptr) &&
                    (cur.handles != nullptr);
  for (size_t i = 0; same_order && i < rows; ++i)
    same_order = (prev.handles[i] == cur.handles[i]);
  // Resolves the prev row for cur row i: handle match, or the index
  // fallback when either side has no handle lane. SIZE_MAX: added row.
  auto prev_row = [&](size_t i) noexcept -> size_t {
    if (prev.handles != nullptr && cur.handles != nullptr) {
      for (size_t j = 0; j < prev.count; ++j) {
        if (prev.handles[j] == cur.handles[i])
          return j;
      }
      return SIZE_MAX;
    }
    return i < prev.count ? i : SIZE_MAX;
  };
  size_t changed = 0;
  // One generic per-cell step: a single compare per cell, one u32 write on
  // change; an added row stamps every subscribed lane (everything is new).
  auto step = [&](auto eq, uint32_t col, uint32_t *ticks,
                  bool &dirty) noexcept {
    for (size_t i = 0; i < rows; ++i) {
      const size_t j = same_order ? i : prev_row(i);
      if (j == SIZE_MAX || !eq(i, j)) {
        ticks[i * kColumnCount + col] = cur_tick;
        dirty = true;
        ++changed;
      }
    }
  };
  // A lane with a missing side cannot be compared: assert in debug, and
  // stamp every cur cell (unknown content is a change, never a silence).
  // Both sides missing means the column is absent in both views: skip.
  auto missing_lane = [&](bool prev_null, bool cur_null, uint32_t col,
                          uint32_t *ticks, bool &dirty) noexcept -> bool {
    if (!prev_null && !cur_null)
      return false;
    if (prev_null && cur_null)
      return true;
    FN_ASSERT(false, "columns: column lane missing on one side");
    for (size_t i = 0; i < rows; ++i)
      ticks[i * kColumnCount + col] = cur_tick;
    dirty = true;
    changed += rows;
    return true;
  };
  uint32_t *ticks = cell_ticks.data();
  for (uint32_t c = 0; c < kColumnCount; ++c) {
    if ((mask & (1u << c)) == 0)
      continue;
    bool dirty = false;
    switch (static_cast<ColumnId>(c)) {
    case ColumnId::Handles:
      if (!missing_lane(prev.handles == nullptr, cur.handles == nullptr, c,
                        ticks, dirty))
        step(
            [&](size_t i, size_t j) noexcept {
              return prev.handles[j] == cur.handles[i];
            },
            c, ticks, dirty);
      break;
    case ColumnId::Positions:
      if (!missing_lane(prev.positions == nullptr, cur.positions == nullptr,
                        c, ticks, dirty))
        step(
            [&](size_t i, size_t j) noexcept {
              return BitEq(prev.positions[j], cur.positions[i]);
            },
            c, ticks, dirty);
      break;
    case ColumnId::Healths:
      if (!missing_lane(prev.healths == nullptr, cur.healths == nullptr, c,
                        ticks, dirty))
        step(
            [&](size_t i, size_t j) noexcept {
              return BitEq(prev.healths[j], cur.healths[i]);
            },
            c, ticks, dirty);
      break;
    case ColumnId::MaxHealths:
      if (!missing_lane(prev.max_healths == nullptr, cur.max_healths == nullptr,
                        c, ticks, dirty))
        step(
            [&](size_t i, size_t j) noexcept {
              return BitEq(prev.max_healths[j], cur.max_healths[i]);
            },
            c, ticks, dirty);
      break;
    case ColumnId::Manas:
      if (!missing_lane(prev.manas == nullptr, cur.manas == nullptr, c,
                        ticks, dirty))
        step(
            [&](size_t i, size_t j) noexcept {
              return BitEq(prev.manas[j], cur.manas[i]);
            },
            c, ticks, dirty);
      break;
    case ColumnId::Teams:
      if (!missing_lane(prev.teams == nullptr, cur.teams == nullptr, c,
                        ticks, dirty))
        step(
            [&](size_t i, size_t j) noexcept {
              return prev.teams[j] == cur.teams[i];
            },
            c, ticks, dirty);
      break;
    case ColumnId::Flags:
      if (!missing_lane(prev.flags == nullptr, cur.flags == nullptr, c,
                        ticks, dirty))
        step(
            [&](size_t i, size_t j) noexcept {
              return prev.flags[j] == cur.flags[i];
            },
            c, ticks, dirty);
      break;
    case ColumnId::Count:
      break;
    }
    if (dirty)
      col_ticks[c] = cur_tick;
  }
  // Membership is column content too: a count change dirties every
  // subscribed lane (parity with the ring COW col_tick, which dirties on
  // any byte-count change). Per-cell stamps above stay precise.
  if (prev.count != rows) {
    for (uint32_t c = 0; c < kColumnCount; ++c) {
      if ((mask & (1u << c)) != 0)
        col_ticks[c] = cur_tick;
    }
  }
  return changed;
}

// What: true when cell (col, row) changed after since_tick.
// Low-level: one u32 compare over the caller-owned tick table.
// Cost: O(1), no allocation.
// Thread: any.
inline bool IsChanged(ColumnId col, size_t row, uint32_t since_tick,
                      std::span<const uint32_t> cell_ticks,
                      size_t rows) noexcept {
  const uint32_t c = static_cast<uint32_t>(col);
  if (c >= kColumnCount || row >= rows)
    return false;
  if (cell_ticks.size() < rows * kColumnCount)
    return false;
  const uint32_t t = cell_ticks[row * kColumnCount + c];
  return t != since_tick && (t - since_tick) < 0x80000000u;
}

// What: rows of one column changed after since_tick, in ascending order.
// Low-level: linear scan of that column's tick lane, no verbs.
// Cost: O(rows), writes <= cap indices.
// Thread: any.
inline size_t ChangedRows(ColumnId col, uint32_t since_tick,
                          std::span<const uint32_t> cell_ticks, size_t rows,
                          std::span<uint32_t> out_rows) noexcept {
  const uint32_t c = static_cast<uint32_t>(col);
  if (c >= kColumnCount || rows == 0 || out_rows.empty())
    return 0;
  if (cell_ticks.size() < rows * kColumnCount)
    return 0;
  size_t n = 0;
  for (size_t i = 0; i < rows && n < out_rows.size(); ++i) {
    const uint32_t t = cell_ticks[i * kColumnCount + c];
    if (t != since_tick && (t - since_tick) < 0x80000000u)
      out_rows[n++] = static_cast<uint32_t>(i);
  }
  return n;
}

// What: rows present in cur whose handle is absent in prev (spawned/moved in).
// Low-level: handle-identity scan over both views, no verbs.
// Cost: O(prev.rows * cur.rows) handle compares, writes <= cap.
// Thread: any; views must outlive the call.
inline size_t CountAdded(const SoAEntityView &prev, const SoAEntityView &cur,
                         std::span<uint32_t> out_rows) noexcept {
  if (cur.handles == nullptr || out_rows.empty() || cur.count == 0)
    return 0;
  size_t n = 0;
  for (size_t i = 0; i < cur.count && n < out_rows.size(); ++i) {
    bool found = false;
    if (prev.handles != nullptr) {
      for (size_t j = 0; j < prev.count; ++j) {
        if (prev.handles[j] == cur.handles[i]) {
          found = true;
          break;
        }
      }
    }
    if (!found)
      out_rows[n++] = static_cast<uint32_t>(i);
  }
  return n;
}

// What: prev rows whose handle is absent in cur (despawned/moved out).
// Low-level: handle-identity scan over both views, no verbs.
// Cost: O(prev.rows * cur.rows) handle compares, writes <= cap indices.
// Thread: any; row indices refer to prev.
inline size_t CountRemoved(const SoAEntityView &prev,
                           const SoAEntityView &cur,
                           std::span<uint32_t> out_rows) noexcept {
  if (prev.handles == nullptr || out_rows.empty() || prev.count == 0)
    return 0;
  size_t n = 0;
  for (size_t i = 0; i < prev.count && n < out_rows.size(); ++i) {
    bool found = false;
    if (cur.handles != nullptr) {
      for (size_t j = 0; j < cur.count; ++j) {
        if (cur.handles[j] == prev.handles[i]) {
          found = true;
          break;
        }
      }
    }
    if (!found)
      out_rows[n++] = static_cast<uint32_t>(i);
  }
  return n;
}

// Until stub (wave-2 wiring into WaitUntil::Dispatch): remembers the last
// per-column ticks it saw and reports whether a subscribed column moved, so
// an Until predicate over column expressions re-evaluates only on change.
struct ColumnPollGuard {
  ColumnMask mask = kAllSnapshotColumns;
  uint32_t seen[kColumnCount]{};
  bool primed_ = false;

  // What: true when a subscribed column tick differs from the last poll.
  // The first poll is always true: even a never-moved clock must run the
  // predicate once (an Until without an initial evaluation never fires).
  // Low-level: up to kColumnCount u32 compares, updates the baseline.
  // Cost: O(1) (7 compares), no allocation.
  // Thread: any; col_ticks must hold kColumnCount entries or be null.
  bool ShouldPoll(const uint32_t *col_ticks) noexcept {
    if (col_ticks == nullptr)
      return true; // no clock: evaluate, never skip blindly
    if (!primed_) {
      primed_ = true;
      for (uint32_t c = 0; c < kColumnCount; ++c) {
        if ((mask & (1u << c)) == 0)
          continue;
        seen[c] = col_ticks[c];
      }
      return true; // first poll: evaluate at least once
    }
    bool moved = false;
    for (uint32_t c = 0; c < kColumnCount; ++c) {
      if ((mask & (1u << c)) == 0)
        continue;
      if (col_ticks[c] != seen[c])
        moved = true;
      seen[c] = col_ticks[c];
    }
    return moved;
  }
};

// What: wraps an Until predicate so it runs only when subscribed columns move.
// Low-level: ColumnPollGuard over a caller-provided tick clock, then the
// user predicate; composes with dota::WaitUntil unchanged.
// Cost: 7 compares per poll plus the predicate only on change.
// Thread: game thread (WaitUntil sender); guard is called from the poll.
template <typename ColTicksFn, typename Pred> struct GuardedPredicate {
  ColTicksFn col_ticks;
  Pred pred;
  ColumnPollGuard guard;

  bool operator()() noexcept {
    return guard.ShouldPoll(col_ticks()) && pred();
  }
};

// What: builds a column-guarded Until predicate (deduction helper).
// Low-level: aggregates the tick clock, mask and predicate, no verbs.
// Cost: moves three small callables, no allocation.
// Thread: any (construction); the predicate polls on the game thread.
template <typename ColTicksFn, typename Pred>
GuardedPredicate<ColTicksFn, Pred>
GuardUntilColumns(ColTicksFn col_ticks, ColumnMask mask, Pred pred) noexcept {
  return GuardedPredicate<ColTicksFn, Pred>{col_ticks, pred, {mask, {}}};
}

} // namespace dota
