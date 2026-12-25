#pragma once

// Static map data facades over the generated VPK tables.
//
// The tables in dota/generated/map_data.gen.hpp are parsed from the Dota 2
// VPK (scripts/ward_locations.txt + maps/dota.vpk probe) by
// tools/gen_map_data.py — no hardcoded coordinates, no runtime cost.
// Tables that the compiled entity lump does not expose in parseable form
// (rune spawns, camp boxes, lane waypoints, objectives) are empty; the
// corresponding Nearest* facades return nullptr. Ward z is 0 (UNVERIFIED:
// ward_locations.txt carries x/y only); distance queries are 2D.

#include "dota/generated/map_data.gen.hpp"

#include <cstddef>
#include <span>

namespace dota::World {

// Views over the generated tables. The returned spans reference constexpr
// storage; they stay valid for the process lifetime.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr std::span<const map_data::MapWardSpot> WardSpots() noexcept {
  return std::span<const map_data::MapWardSpot>(map_data::kWardSpots.data(),
                                                map_data::kWardSpots.size());
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr std::span<const map_data::MapRuneSpawn> RuneSpawns() noexcept {
  return std::span<const map_data::MapRuneSpawn>(map_data::kRuneSpawns.data(),
                                                 map_data::kRuneSpawns.size());
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr std::span<const map_data::MapCampBox> CampBoxes() noexcept {
  return std::span<const map_data::MapCampBox>(map_data::kCampBoxes.data(),
                                               map_data::kCampBoxes.size());
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr std::span<const map_data::MapLaneWaypoint>
LaneWaypoints() noexcept {
  return std::span<const map_data::MapLaneWaypoint>(
      map_data::kLaneWaypoints.data(), map_data::kLaneWaypoints.size());
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr std::span<const map_data::MapObjectiveSpot>
ObjectiveSpots() noexcept {
  return std::span<const map_data::MapObjectiveSpot>(
      map_data::kObjectiveSpots.data(), map_data::kObjectiveSpots.size());
}

// Nearest static entry to p (2D distance) or nullptr when the table is
// empty. Ward lookup is the only populated one today; the rest are honest
// nullptrs until the entity lump format is decoded (see generator probe).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr const map_data::MapWardSpot *NearestWardSpot(Vec3 p) noexcept {
  return map_data::NearestWardSpot(p);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr const map_data::MapRuneSpawn *
NearestRuneSpawn(Vec3 p) noexcept {
  return map_data::NearestRuneSpawn(p);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr const map_data::MapCampBox *NearestCampBox(Vec3 p) noexcept {
  return map_data::NearestCampBox(p);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr const map_data::MapLaneWaypoint *
NearestLaneWaypoint(Vec3 p) noexcept {
  return map_data::NearestLaneWaypoint(p);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr const map_data::MapObjectiveSpot *
NearestObjectiveSpot(Vec3 p) noexcept {
  return map_data::NearestObjectiveSpot(p);
}

// Stable FNV-1a id lookups (nullptr when absent).
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr const map_data::MapWardSpot *
FindWardSpot(uint32_t id) noexcept {
  return map_data::FindWardSpot(id);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr const map_data::MapRuneSpawn *
FindRuneSpawn(uint32_t id) noexcept {
  return map_data::FindRuneSpawn(id);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr const map_data::MapCampBox *FindCampBox(uint32_t id) noexcept {
  return map_data::FindCampBox(id);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr const map_data::MapLaneWaypoint *
FindLaneWaypoint(uint32_t id) noexcept {
  return map_data::FindLaneWaypoint(id);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr const map_data::MapObjectiveSpot *
FindObjectiveSpot(uint32_t id) noexcept {
  return map_data::FindObjectiveSpot(id);
}

} // namespace dota::World
