#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_GAME_DATABASE_HPP
#define FENTANYL_CODEGEN_EMIT_GAME_DATABASE_HPP

// `--emit game-database` -> game_database.gen.hpp.
//
// Port of the data-driven core of
// tools/gen_domain_sdk.py:write_game_database_header:
//
//   * `db::ItemSpec`   + `kItems`          (ItemData.ITEMS +
//   ItemData.SAVE_GEOMETRY
//                                           + ThreatData.SAVE_KIND)
//   * `kLinkensPoppers`                    (active unit-target items, curated
//                                           priority order)
//   * `db::AbilitySpec` + `kAbilities`     (AbilityData.ABILITIES values plus
//   the
//                                           ThreatData disable hints)
//   * `db::HeroSpec`   + `kHeroes`         (HeroData.HEROES)
//   * `db::ThreatSpec` + `kThreats`        (ThreatData.THREAT_PROFILE /
//                                           THREAT_TETHER_RANGE /
//                                           THREATS_ON_SELF)
//   * `db::RecipeSpec` + `kRecipes`        (resolved item recipe graph)
//   * `db::HeroTalentSpec` + `kHeroTalents` (Ability10..17 per hero)
//   * `db::HeroFacetSpec` + `kHeroFacets`  (hero/unit Facets blocks)
//   * the `Find*` / classification / recipe / talent / facet helpers that only
//     read those tables.
//
// The recipe/talent/facet blocks share their renderers with `--emit recipes`,
// `--emit talents` and `--emit facets`; the composite artifact does not
// maintain a second copy of the row-formatting rules.
//
// Inputs: the resolved DomainTables (ItemId / AbilityId / HeroId / BuffId
// enumerators, themselves derived from VPK scripts + schema classes + wrapper
// snapshot) and the Lua gameplay dumps (lua_values). A Lua name whose FNV hash
// is missing from the corresponding enum is dropped and counted in `skips`;
// nothing is guessed or emitted with an unresolved id.
//
// Artifacts are written under the caller's output directory only; nothing here
// may touch sdk/include.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

#include "fentanyl/codegen/emit_domain.hpp"
#include "lua_values.hpp"

namespace fentanyl::codegen {

namespace fs = std::filesystem;

struct GameDatabaseItemRow {
  std::uint32_t hash = 0; // FNV-1a 32(item_*); rows sort by it
  std::string ident;      // ItemId enumerator
  std::uint32_t numeric_id = 0;
  std::uint32_t cost = 0;
  std::uint32_t neutral_tier = 0;
  bool purchasable = true;
  bool active = false;
  bool is_channel = false;
  bool is_root_disabled = false;
  std::vector<std::string> save_kinds; // Enum::SaveKind members, source order
  std::vector<std::string> behavior;   // Enum::AbilityBehavior members
  double cast_range = 0.0;
  double cast_point = 0.0;
  double cooldown = 0.0;
  double mana_cost = 0.0;
  double push_distance = 0.0;
  double self_push_distance = 0.0;
};

struct GameDatabaseAbilityRow {
  std::uint32_t hash = 0;
  std::string ident; // AbilityId enumerator
  std::uint32_t numeric_id = 0;
  std::vector<std::string> behavior;
  // Enum::DamageType member ("Physical"/"Magical"/"Pure"); empty means the
  // reference's `static_cast<Enum::DamageType>(0)`.
  std::string damage_type;
  std::uint32_t max_level = 4;
  bool is_ultimate = false;
  bool is_active = false;
  bool is_channel = false;
  bool pierces_immunity = false;
  bool has_scepter = false;
  bool has_shard = false;
  bool is_innate = false;
  bool is_stun_or_disable = false;
  bool is_nuke = false;
  bool is_shield = false;
  bool is_heal = false;
  bool is_mana_restore = false;
  double cast_range = 0.0;
  double cast_range_max = 0.0;
  double cast_point = 0.0;
  double cooldown = 0.0;
  double cooldown_max = 0.0;
  double mana_cost = 0.0;
  double channel_time = 0.0;
  double damage = 0.0;
  double radius = 0.0;
  double projectile_speed = 0.0;
  double stun_duration = 0.0;
};

struct GameDatabaseHeroRow {
  std::uint32_t hash = 0;
  std::string ident; // HeroId enumerator
  std::uint32_t numeric_id = 0;
  std::string primary_attr; // HeroAttr member spelling
  bool is_melee = false;
  std::uint32_t attack_range = 150;
  std::uint32_t move_speed = 300;
  std::uint32_t attack_speed_base = 100;
  std::uint32_t projectile_speed = 0;
  std::uint32_t vision_day = 1800;
  std::uint32_t vision_night = 800;
  double attack_point = 0.4;
  double attack_rate = 1.7;
  double turn_rate = 0.6;
  double armor_base = 0.0;
  double attack_min = 25.0;
  double attack_max = 35.0;
  double str_base = 20.0;
  double str_gain = 2.5;
  double agi_base = 20.0;
  double agi_gain = 2.5;
  double int_base = 20.0;
  double int_gain = 2.5;
};

struct GameDatabaseThreatRow {
  std::uint32_t hash = 0;
  std::string ident;                     // BuffId enumerator
  std::vector<std::string> counter_mask; // Enum::SaveKind members
  std::string timing;                    // ThreatTiming member spelling
  std::string delivery;                  // ThreatDelivery member spelling
  std::string damage_type;               // "" -> static_cast<DamageType>(0)
  double tether_break_range = 0.0;
  bool pierces_immunity = false;
  bool is_lethal = false;
  bool is_positional = false;
  bool is_targeted = false;
  bool lotus_reflectable = false;
  bool breaks_channel = false;
};

struct GameDatabaseTables {
  std::vector<GameDatabaseItemRow> items;        // sorted by hash
  std::vector<std::string> linkens_poppers;      // priority order
  std::vector<GameDatabaseAbilityRow> abilities; // sorted by hash
  std::vector<GameDatabaseHeroRow> heroes;       // sorted by hash
  std::vector<GameDatabaseThreatRow> threats;    // sorted by hash
  std::vector<DomainRecipeRow> recipes;      // sorted by result/component id
  std::vector<DomainTalentRow> hero_talents; // sorted by hero id
  std::vector<DomainFacetRow> hero_facets;   // sorted by hero/facet hash
  std::size_t recipe_component_slots = 4;
  std::map<std::string, std::int64_t> counts;
  std::map<std::string, std::int64_t> skips;
  std::map<std::string, std::string> sources; // domain vdata/scripts/lua
};

// Resolves the eight tables from the domain enums, VPK-backed domain rows and
// Lua gameplay dumps. Deterministic: enumeration order never influences the
// result.
GameDatabaseTables BuildGameDatabaseTables(const DomainTables &domain,
                                           const LuaGameDatabase &lua);

bool RenderGameDatabase(const GameDatabaseTables &tables, std::string &out,
                        std::string &error);

bool WriteGameDatabaseArtifact(const GameDatabaseTables &tables,
                               const fs::path &out_dir,
                               std::size_t &bytes_written, std::string &error);

// Counts of the eight committed arrays vs the emitted ones. Row content is not
// diffed here: the reference emits the rows from the same inputs with the same
// typed structs, but formatting/float spelling is not a contract; the counts
// and the deterministic double render are.
struct GameDatabaseParity {
  bool available = false;
  std::string reason;
  std::size_t committed_items = 0;
  std::size_t emitted_items = 0;
  std::size_t committed_abilities = 0;
  std::size_t emitted_abilities = 0;
  std::size_t committed_heroes = 0;
  std::size_t emitted_heroes = 0;
  std::size_t committed_threats = 0;
  std::size_t emitted_threats = 0;
  std::size_t committed_poppers = 0;
  std::size_t emitted_poppers = 0;
  std::size_t committed_recipes = 0;
  std::size_t emitted_recipes = 0;
  std::size_t committed_talents = 0;
  std::size_t emitted_talents = 0;
  std::size_t committed_facets = 0;
  std::size_t emitted_facets = 0;
  std::size_t mismatched_struct_lines = 0; // struct ABI drift
  std::vector<std::string> mismatches;     // human readable, capped
};

// Reads <committed_dir>/game_database.gen.hpp and compares array counts plus
// all seven emitted spec struct layouts.
GameDatabaseParity
CheckCommittedGameDatabaseParity(const GameDatabaseTables &tables,
                                 const fs::path &committed_dir);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_GAME_DATABASE_HPP
