#pragma once
#ifndef FENTANYL_CODEGEN_LUA_SCAN_HPP
#define FENTANYL_CODEGEN_LUA_SCAN_HPP

// Lua gameplay-dump reader (port of tools/gen_domain_sdk.py
// `_extract_lua_table` / `_parse_lua_table_src` / `parse_lua_game_dumps`).
//
// The reference generator augments VPK discovery with the umbrella lib's
// generated gameplay tables:
//
//   item_data.lua     ItemData.ITEMS            item_* names
//   ability_data.lua  AbilityData.ABILITIES     ability names
//   hero_data.lua     HeroData.HEROES           npc_dota_hero_* names
//   threat_data.lua   ThreatData.THREAT_PROFILE / THREATS_ON_SELF /
//                     THREAT_TETHER_RANGE       modifier_* names
//
// Only the top-level keys of those tables are needed for domain ids, so this
// scanner extracts the named table and walks its literal syntax (tables,
// strings, numbers, identifiers, comments, `[ "... " ] =` keys) recording only
// the keys. Values are skipped structurally, never interpreted.
//
// When no Lua lib exists the reference falls back to its embedded FALLBACK_*
// tables (ported in canonical_tables.cpp); the result is identical in shape.

#include <filesystem>
#include <map>
#include <string>
#include <vector>

namespace fentanyl::codegen {

namespace fs = std::filesystem;

// The reference reads ability metadata (type/max_level/channel_time/behavior)
// out of AbilityData.ABILITIES; those values feed AbilitySpec and, for this
// port, the ability class metadata. Only those four fields are interpreted.
struct LuaAbilityDetail {
  std::string type; // "ultimate", "basic", ...
  bool has_max_level = false;
  double max_level = 0.0;
  bool has_channel_time = false;
  double channel_time = 0.0;
  std::vector<std::string> behavior; // string or string-array value
};

// The reference reads a hero's gameplay spec (role / complexity / abilities)
// out of HeroData.HEROES; those three fields feed the per-hero rich API
// (`Role`/`Roles`/`Complexity`/`Ultimate` fallbacks).
struct LuaHeroDetail {
  std::string role; // raw comma separated spelling ("Carry,Nuker,...")
  bool has_complexity = false;
  int complexity = 0;
  std::vector<std::string> abilities; // authoritative ability list
};

struct LuaGameData {
  std::vector<std::string> items;     // sorted unique, item_* only
  std::vector<std::string> abilities; // sorted unique
  std::vector<std::string> heroes;    // sorted unique, npc_dota_hero_* only
  std::vector<std::string> modifiers; // sorted unique, modifier_* only
  std::map<std::string, LuaAbilityDetail> ability_details; // keyed by name
  std::map<std::string, LuaAbilityDetail> item_details;    // keyed by name
  std::map<std::string, LuaHeroDetail> hero_details;       // keyed by name
  std::vector<std::string> files; // Lua files actually read
  std::string source = "none";    // lua | fallback | none
};

// `AbilityData.ABILITIES` entries with the four interpreted fields, keyed by
// the ability engine spelling. Entries whose values are not literals carry
// only the fields that were readable.
std::map<std::string, LuaAbilityDetail>
ExtractLuaAbilityDetails(std::string_view text, std::string_view variable);

// `HeroData.HEROES` entries with the three fields the reference reads
// (role / complexity / abilities), keyed by the hero engine spelling.
std::map<std::string, LuaHeroDetail>
ExtractLuaHeroDetails(std::string_view text, std::string_view variable);

// Loads every available dump from `lua_lib_dir` (empty = fallback tables only).
LuaGameData LoadLuaGameData(const fs::path &lua_lib_dir);

// Default discovery, mirroring resolve_lua_lib_dir: explicit option, then
// $FENTANYL_LUA_LIB_DIR, then <repo>/third_party/lua-lib, then the umbrella
// lib location. Empty when none exists.
fs::path ResolveLuaLibDir(const fs::path &repo_root,
                          const fs::path &explicit_dir);

// Exposed for the self-test: extracts `var = { ... }` and returns its keys.
bool ExtractLuaTableKeys(std::string_view text, std::string_view variable,
                         std::vector<std::string> &keys);

// `var = { ... }` extraction shared with the rich value reader (lua_values):
// returns the source slice of the table literal, `{` .. matching `}`.
bool ExtractLuaTableBody(std::string_view text, std::string_view variable,
                         std::string_view &body);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_LUA_SCAN_HPP
