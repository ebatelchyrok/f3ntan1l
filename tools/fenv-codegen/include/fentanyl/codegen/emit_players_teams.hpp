#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_PLAYERS_TEAMS_HPP
#define FENTANYL_CODEGEN_EMIT_PLAYERS_TEAMS_HPP

// `--emit players-teams` -> players_teams.gen.hpp.
//
// The player/team economy surface is schema (docs/dota_internals/README.md
// "GameRules / players / teams / economy", docs/ida_contracts/
// gameplay_core_full.md section 3.1). The emitter pins the field names that
// contract is built on and resolves each pin against the DumpIR field rows:
//
//   class                      pins
//   C_DOTA_PlayerResource      player/team/broadcaster vectors, event index
//   C_DOTATeam                 team score, tournament/logo identity, tags
//   DataTeamPlayer_t           gold, KDA, buyback, support, steam id
//   C_DOTA_DataNonSpectator    team data, world/rune/ward/draft state
//
// A row is field identity plus wire shape: `class.field` hashes, the dump type
// spelling, the canonical type-kind shape, the array element shape/count and
// the serialized byte width. Storage offsets are never read or emitted, and no
// RVA, vtable slot or address appears anywhere. The generated header exposes
// `FindPlayerTeamField` (class+field hash), `FindPlayerTeamFieldByPath`
// (`class.field` hash) and a per-class range, plus compile-time assertions on
// the hashes and the pinned class set.
//
// The emitter refuses to invent rows: no matching field row means the caller
// reports SKIP instead of writing a plausible-but-empty artifact.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "fentanyl/codegen/ir.hpp"

namespace fentanyl::codegen {

namespace fs = std::filesystem;

inline constexpr char kPlayersTeamsArtifactName[] = "players_teams.gen.hpp";

// `players_teams.gen.hpp` contract version.
inline constexpr std::uint32_t kPlayersTeamsRegistryVersion = 1;

// One pinned field: the class it lives on, the engine field spelling and the
// contract role the field serves. The pin list is hand-verified against
// third_party/internal-sdk/client/structs/ and the docs above.
struct PlayerTeamPin {
  std::string_view class_name;
  std::string_view field_name;
  std::string_view role;
};

// Pinned classes, in emitted class-table order.
inline constexpr std::string_view kPlayerTeamClasses[] = {
    "C_DOTA_PlayerResource",
    "C_DOTATeam",
    "DataTeamPlayer_t",
    "C_DOTA_DataNonSpectator",
};

// Pinned fields. Names keep the exact committed-header spelling.
inline constexpr PlayerTeamPin kPlayerTeamPins[] = {
    // C_DOTA_PlayerResource
    {"C_DOTA_PlayerResource", "m_vecPlayerTeamData", "player-team-data"},
    {"C_DOTA_PlayerResource", "m_vecPlayerData", "player-data"},
    {"C_DOTA_PlayerResource", "m_vecBrodcasterData", "broadcaster-data"},
    {"C_DOTA_PlayerResource", "m_nPrimaryEventIndex", "event-index"},
    {"C_DOTA_PlayerResource", "m_bWasDataUpdateCreated", "state-flag"},
    // C_DOTATeam
    {"C_DOTATeam", "m_iHeroKills", "team-score"},
    {"C_DOTATeam", "m_iTowerKills", "team-score"},
    {"C_DOTATeam", "m_iBarracksKills", "team-score"},
    {"C_DOTATeam", "m_unTournamentTeamID", "team-identity"},
    {"C_DOTATeam", "m_ulTeamLogo", "team-identity"},
    {"C_DOTATeam", "m_ulTeamBaseLogo", "team-identity"},
    {"C_DOTATeam", "m_ulTeamBannerLogo", "team-identity"},
    {"C_DOTATeam", "m_szTag", "team-identity"},
    {"C_DOTATeam", "m_bTeamComplete", "team-flag"},
    {"C_DOTATeam", "m_bTeamIsHomeTeam", "team-flag"},
    {"C_DOTATeam", "m_bTeamCanSeeExactRoshanTimer", "team-flag"},
    {"C_DOTATeam", "m_bTeamCanSeeNextPowerRune", "team-flag"},
    {"C_DOTATeam", "m_CustomHealthbarColor", "team-visual"},
    // DataTeamPlayer_t
    {"DataTeamPlayer_t", "m_iReliableGold", "economy"},
    {"DataTeamPlayer_t", "m_iUnreliableGold", "economy"},
    {"DataTeamPlayer_t", "m_iTotalEarnedGold", "economy"},
    {"DataTeamPlayer_t", "m_iTotalEarnedXP", "economy"},
    {"DataTeamPlayer_t", "m_iNetWorth", "economy"},
    {"DataTeamPlayer_t", "m_nCurrentMadstone", "economy"},
    {"DataTeamPlayer_t", "m_iLastHitCount", "kda"},
    {"DataTeamPlayer_t", "m_iDenyCount", "kda"},
    {"DataTeamPlayer_t", "m_iLastHitStreak", "kda"},
    {"DataTeamPlayer_t", "m_iLastHitMultikill", "kda"},
    {"DataTeamPlayer_t", "m_nKillsPerOpposingTeamMember", "kda"},
    {"DataTeamPlayer_t", "m_fStuns", "kda"},
    {"DataTeamPlayer_t", "m_fHealing", "kda"},
    {"DataTeamPlayer_t", "m_flHeroDamage", "kda"},
    {"DataTeamPlayer_t", "m_flTowerDamage", "kda"},
    {"DataTeamPlayer_t", "m_flBuybackCooldownTime", "buyback"},
    {"DataTeamPlayer_t", "m_flBuybackGoldLimitTime", "buyback"},
    {"DataTeamPlayer_t", "m_flBuybackCostTime", "buyback"},
    {"DataTeamPlayer_t", "m_flCustomBuybackCooldown", "buyback"},
    {"DataTeamPlayer_t", "m_iPlayerSteamID", "identity"},
    {"DataTeamPlayer_t", "m_hCameraTarget", "handle"},
    {"DataTeamPlayer_t", "m_iWardsPurchased", "support"},
    {"DataTeamPlayer_t", "m_iObserverWardsPlaced", "support"},
    {"DataTeamPlayer_t", "m_iSentryWardsPlaced", "support"},
    {"DataTeamPlayer_t", "m_iCampsStacked", "support"},
    {"DataTeamPlayer_t", "m_iRunePickups", "support"},
    {"DataTeamPlayer_t", "m_bIsNewPlayer", "player-flag"},
    {"DataTeamPlayer_t", "m_bIsGuidePlayer", "player-flag"},
    // C_DOTA_DataNonSpectator
    {"C_DOTA_DataNonSpectator", "m_vecDataTeam", "player-team-data"},
    {"C_DOTA_DataNonSpectator", "m_bWorldTreeState", "world-state"},
    {"C_DOTA_DataNonSpectator", "m_bNPCVisibleState", "world-state"},
    {"C_DOTA_DataNonSpectator", "m_vPossibleWardPlacement", "ward-state"},
    {"C_DOTA_DataNonSpectator", "m_vPossibleWardRadii", "ward-state"},
    {"C_DOTA_DataNonSpectator", "m_nNextPowerRuneType", "rune-state"},
    {"C_DOTA_DataNonSpectator", "m_nNextPowerRuneSpawnIndex", "rune-state"},
    {"C_DOTA_DataNonSpectator", "m_hNextPowerRuneSpawner", "rune-state"},
    {"C_DOTA_DataNonSpectator", "m_vecKnownCampStacks", "camp-state"},
    {"C_DOTA_DataNonSpectator", "m_vecKnownClearCamps", "camp-state"},
    {"C_DOTA_DataNonSpectator", "m_vecNeutralStashItems", "neutral-items"},
    {"C_DOTA_DataNonSpectator", "m_iSuggestedLanes", "draft-state"},
    {"C_DOTA_DataNonSpectator", "m_iSuggestedLaneWeights", "draft-state"},
    {"C_DOTA_DataNonSpectator", "m_bSuggestedLaneRoam", "draft-state"},
    {"C_DOTA_DataNonSpectator", "m_bSuggestedLaneJungle", "draft-state"},
    {"C_DOTA_DataNonSpectator", "m_nCaptainInspectedHeroID", "draft-state"},
    {"C_DOTA_DataNonSpectator", "m_nFeaturedPlayerID", "draft-state"},
};

// Wire shape of a field, derived from the canonical type classification (never
// from a guessed C++ type).
enum class WireShape : std::uint8_t {
  Unknown = 0,
  Bool,
  Integer,
  Float,
  Handle,
  Pointer,
  Enum,
  Bitfield,
  Array,
  Container,
  Struct,
  Empty,
};

const char *ToString(WireShape shape) noexcept;

struct PlayerTeamFieldRow {
  std::string class_name;
  std::uint32_t class_hash = 0; // FNV-1a 32(class_name)
  std::string field_name;
  std::uint32_t field_hash = 0;      // FNV-1a 32(field_name)
  std::uint32_t field_path_hash = 0; // FNV-1a 32("class.field")
  std::string type;                  // dump type spelling, verbatim
  WireShape shape = WireShape::Unknown;
  WireShape element_shape = WireShape::Unknown; // array element, else Unknown
  std::uint32_t count = 0;     // array element count, 0 for non-arrays
  std::uint32_t wire_size = 0; // serialized width, 0 when unknown
  std::string role;            // pin role from kPlayerTeamPins
  std::string module;          // owning module when stated
};

struct PlayerTeamClassRow {
  std::string name;
  std::uint32_t name_hash = 0;
  std::uint32_t field_count = 0; // emitted pinned fields for this class
};

struct PlayersTeamsTables {
  // Sorted by (class_hash, field_hash); the class table follows
  // kPlayerTeamClasses order.
  std::vector<PlayerTeamFieldRow> rows;
  std::vector<PlayerTeamClassRow> classes;
  std::map<std::string, std::uint64_t> counts;
  std::map<std::string, std::uint64_t> skips;
  std::string source = "none";
};

// Resolves every pin against `ir.fields`. A missing class/field/type is counted
// in `skips`, never invented. Exact duplicate pin resolutions collapse and are
// counted.
PlayersTeamsTables BuildPlayersTeamsTables(const DumpIR &ir);

bool PlayersTeamsTablesHaveEvidence(const PlayersTeamsTables &tables);

// Hashes recompute, `class.field` paths recompute, rows are sorted and unique,
// every row belongs to a pinned class, the pin table itself is unique and the
// array/non-array shape agrees with the element count.
bool ValidatePlayersTeamsTables(const PlayersTeamsTables &tables,
                                std::string &error);

bool RenderPlayersTeams(const PlayersTeamsTables &tables, std::string &out,
                        std::string &error);

bool WritePlayersTeamsArtifact(const PlayersTeamsTables &tables,
                               const fs::path &out_dir,
                               std::size_t &bytes_written, std::string &error);

// Host mirrors of the generated lookups, used by --self-test.
const PlayerTeamFieldRow *
FindPlayerTeamField(const PlayersTeamsTables &tables, std::uint32_t class_hash,
                    std::uint32_t field_hash) noexcept;
const PlayerTeamFieldRow *
FindPlayerTeamFieldByPath(const PlayersTeamsTables &tables,
                          std::uint32_t field_path_hash) noexcept;

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_PLAYERS_TEAMS_HPP
