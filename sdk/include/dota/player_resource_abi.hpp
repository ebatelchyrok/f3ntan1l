#pragma once

// Fixed-layout POD payloads for the P2 CDOTA_PlayerResource stat readers.
// No offsets or engine pointers are stored here. `name` is a host-owned
// interned string view when supplied by the live host; mock callers must
// provide storage that outlives the record (string literals are ideal).

#include <cstdint>
#include <string_view>
#include <type_traits>

namespace dota {

enum class PlayerResourceStatValid : uint32_t {
  None = 0,
  Identity = 1u << 0,   // PlayerResourcePlayerData_t identity/state fields
  Draft = 1u << 1,      // PlayerResourcePlayerTeamData_t draft/team-slot fields
  Scoreboard = 1u << 2, // DataTeamPlayer_t streak/multikill/claimed counters
  Utility = 1u << 3,    // DataTeamPlayer_t healing/stuns/kills/pickups
  Spending = 1u << 4,   // DataTeamPlayer_t gold-spent breakdown
  KillMatrix = 1u << 5, // DataTeamPlayer_t kills per opposing team member
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr bool
HasPlayerResourceStatValid(uint32_t mask,
                           PlayerResourceStatValid bit) noexcept {
  return (mask & static_cast<uint32_t>(bit)) != 0u;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr uint32_t Mask(PlayerResourceStatValid bits) noexcept {
  return static_cast<uint32_t>(bits);
}

struct PlayerResourceStatsAbi {
  int32_t player_id = -1;
  uint32_t valid_mask = 0;

  std::string_view name{};
  bool fully_joined = false;
  bool fake_client = false;
  bool broadcaster = false;
  uint32_t broadcaster_channel = 0;
  uint32_t broadcaster_channel_slot = 0;
  int32_t connection_state = 0;

  bool can_repick = false;
  bool has_randomed = false;
  int32_t selected_hero_id = 0;
  int32_t team_slot = -1;
  int32_t custom_buyback_cost = 0;

  int32_t last_hit_streak = 0;
  int32_t last_hit_multikill = 0;
  int32_t nearby_creep_deaths = 0;
  int32_t claimed_denies = 0;
  int32_t claimed_misses = 0;
  int32_t misses = 0;

  float healing = 0.0f;
  float stuns = 0.0f;
  int32_t tower_kills = 0;
  int32_t roshan_kills = 0;
  int32_t rune_pickups = 0;

  int32_t gold_spent_on_support = 0;
  int32_t gold_spent_on_consumables = 0;
  int32_t gold_spent_on_items = 0;
  int32_t gold_spent_on_buybacks = 0;
  int32_t gold_lost_to_death = 0;
  float custom_buyback_cooldown = 0.0f;

  int32_t kills_per_opposing_team_member[24]{};
};

static_assert(std::is_standard_layout_v<PlayerResourceStatsAbi> &&
                  std::is_trivially_copyable_v<PlayerResourceStatsAbi>,
              "PlayerResourceStatsAbi must remain a COFF-safe POD");

struct PlayerResourceSummaryAbi {
  bool valid = false;
  int32_t total_players = 0;
  int32_t team_players = 0;
  bool all_joined = false;
};

static_assert(std::is_standard_layout_v<PlayerResourceSummaryAbi> &&
                  std::is_trivially_copyable_v<PlayerResourceSummaryAbi>,
              "PlayerResourceSummaryAbi must remain a COFF-safe POD");

} // namespace dota
