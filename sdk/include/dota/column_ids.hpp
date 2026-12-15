#pragma once

// SAM-173 [plan v3 B1-6]: snapshot column numbers (light header).
//
// Split from dota/columns.hpp so snapshot consumers (dota/snapshot.hpp and
// everything above it) do not pay for the 4 MB generated schema registry:
// this header is only the ColumnId vocabulary, the tick engine and the
// Column descriptors stay in dota/columns.hpp. No ABI change (compile-time
// indices only, no new X() verbs).

#include <cstdint>

namespace dota {

// Column index in SoAEntityView. The order MUST match the host COW ring
// (host/src/snapshot_ring.hpp kSnapColumns: handles, positions, healths,
// max_healths, manas, teams, flags); pinned by static_assert in
// host/src/schema_bridge.cpp (the single host TU including
// dota/columns.hpp).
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

} // namespace dota
