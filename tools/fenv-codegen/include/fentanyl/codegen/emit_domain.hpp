#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_DOMAIN_HPP
#define FENTANYL_CODEGEN_EMIT_DOMAIN_HPP

// Domain-id, recipe, talent and facet emitters.
//
// These four artifacts are the data-driven half of the reference generator
// (tools/gen_domain_sdk.py). The rules are a port of its `write_domain_ids` /
// `write_game_database_header` halves:
//
//   * `domain-ids`  -> domain_ids.gen.hpp: SpecialKey / ItemId / AbilityId /
//                      HeroId / BuffId / UnitClassId / FacetId / TalentId plus
//                      the positional TalentSlot enum. Every member is a
//                      FNV-1a 32 hash of the engine spelling (item_blink,
//                      npc_dota_hero_axe, modifier_x, special_bonus_x, ...),
//                      so no runtime string survives in COFF modules.
//   * `recipes`     -> game_database_recipes.gen.hpp: RecipeSpec + kRecipes,
//                      one row per alternative ItemRequirements set.
//   * `talents`     -> game_database_talents.gen.hpp: HeroTalentSpec +
//                      kHeroTalents from hero Ability10..Ability17 slots.
//   * `facets`      -> game_database_facets.gen.hpp: HeroFacetSpec +
//                      kHeroFacets from the hero/unit `Facets` blocks.
//
// Inputs: the normalized DumpIR vdata table (items/abilities/heroes/units,
// read from the VPK or its extracted snapshot by the loader), the raw VPK
// snapshot for nested KV blocks (AbilityValues, ItemRequirements, Facets) and,
// for BuffId/UnitClassId, the dump schema classes or the committed
// third_party/internal-sdk headers. No input is guessed: a missing block
// increments a skip counter and never invents a member.
//
// The reference generator's CANONICAL_* pin tables (member names, ability class
// renames, item/hero aliases) are ported into canonical_tables.{hpp,cpp}; the
// Lua gameplay dumps (item/ability/hero/threat data) are read by lua_scan.
// Pinned rows are emitted first and can never be renamed by discovery, and the
// self-test fails when a canonical row is missing from the emitted enum.
//
// Artifacts are written under the caller's output directory only; nothing here
// may touch sdk/include.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "fentanyl/codegen/ir.hpp"
#include "fentanyl/codegen/ir_load.hpp"

namespace fentanyl::codegen {

namespace fs = std::filesystem;

enum class DomainFamily : std::uint8_t {
  Ids = 0,
  Recipes = 1,
  Talents = 2,
  Facets = 3,
  Items = 4,
  Abilities = 5,
  Buffs = 6,
  Heroes = 7,
  UnitsBuildings = 8,
};

const char *ToString(DomainFamily family) noexcept;
// `domain-ids` / `recipes` / `talents` / `facets` / `heroes` /
// `units-buildings` (--emit spelling).
const char *DomainFamilyFlag(DomainFamily family) noexcept;
const char *DomainArtifactName(DomainFamily family) noexcept;
bool ParseDomainFamily(std::string_view name, DomainFamily &out) noexcept;

// Reference `infer_special_type()` naming heuristic (after the canonical pins
// and the previously published table): the SDK value-type spelling of a
// SpecialKey raw name ("float", "bool", "Duration", "Distance", "Damage",
// "Mana", "Health"). Pure: no state, no I/O, never returns nullptr.
const char *InferSpecialTypeFor(std::string_view key) noexcept;

// One enumerator: the data spelling it was derived from, the C++ identifier and
// the FNV-1a 32 id stored in the enum.
struct DomainRow {
  std::string name;
  std::string ident;
  std::uint32_t hash = 0;
  // SpecialKey only: the authoritative value type pinned by the reference's
  // CANONICAL_SPECIAL_TYPE_BY_STR (empty when the key is not pinned).
  std::string special_type;
  bool canonical = false; // emitted from a CANONICAL_* pin table
};

struct DomainEnum {
  std::string enum_name; // "ItemId"
  std::string underlying = "uint32_t";
  std::vector<DomainRow> rows; // sorted by ident
};

struct DomainRecipeRow {
  std::uint32_t result_hash = 0; // sorts by result id (RecipesFor contract)
  std::string result_ident;
  std::vector<std::string> component_idents; // build order, resolved
  std::uint16_t consumed_mask = 0;
  std::uint16_t recipe_cost = 0;
};

struct DomainTalentRow {
  std::uint32_t hero_hash = 0; // sorts by hero id (TalentsFor contract)
  std::string hero_ident;
  std::vector<std::string> talent_idents; // Ability10..17 order
};

struct DomainFacetRow {
  std::uint32_t hero_hash = 0; // sorts by (hero id, facet hash)
  std::string hero_ident;
  std::string facet_name;
  std::uint32_t facet_hash = 0;
};

// One generated accessor row: `TYPE Method(int32_t lvl = -1)` reading a
// SpecialKey. `canonical` marks the reference's pinned hand-written accessors
// (CANONICAL_ITEMS), which take no level parameter and must keep their
// spelling.
struct DomainSpecialAccessor {
  std::string key_ident; // SpecialKey enumerator
  std::string type;   // SDK value type ("Distance", "Duration", "float", ...)
  std::string method; // C++ method name
  bool canonical = false;
};

// One schema field row (buff structs). `raw_name` keeps the engine `m_*`
// spelling whose FNV hash keys schema::FieldId.
struct DomainSchemaField {
  std::string raw_name;
  std::string cpp_type;
  std::string method; // generated accessor name
};

// `--emit items`: one class of dota::items (reference write_items_header).
struct DomainItemClass {
  std::string cls;   // C++ class name
  std::string ident; // ItemId enumerator (always an emitted enum member)
  std::string iname; // item_* engine spelling
  std::string base;  // behavioral base class
  std::vector<DomainSpecialAccessor> specials;
  std::uint32_t cost = 0; // VPK ItemCost (0 + has_cost=false when absent)
  bool has_cost = false;
  bool canonical = false;
};

// `--emit abilities`: one class of dota::abilities (reference
// write_abilities_header).
struct DomainAbilityClass {
  std::string cls;   // C++ class name
  std::string ident; // AbilityId enumerator
  std::string raw;   // engine spelling
  std::string base;  // behavioral base class
  std::string group; // wrapper hero folder ("_shared" when absent)
  std::vector<DomainSpecialAccessor> specials;
  bool is_nuke = false;
  bool is_disable = false;
  bool is_shield = false;
  bool is_health_restore = false;
  bool is_mana_restore = false;
  std::uint8_t max_level = 4;
  bool is_ultimate = false;
  bool is_channel = false;
  bool max_level_known = false;
  bool ultimate_known = false;
  bool channel_known = false;
  bool canonical = false;
};

// `--emit buffs`: one struct of dota::buffs (reference write_buffs_header).
struct DomainBuffStruct {
  std::string cls;   // C++ struct name
  std::string ident; // BuffId enumerator
  std::string raw;   // modifier_* engine spelling
  std::vector<DomainSchemaField> fields;
  bool canonical = false;
};

// One hero -> ability getter row (`abilities::CLS Method() const noexcept`).
// `alias` marks the reference's hand-written aliases (Tinker's `March()` /
// `MarchOfTheMachines()` pair), which return another getter instead of a
// separate GetAbility<> call.
struct DomainHeroAbility {
  std::string cls;    // generated ability class in dota::abilities
  std::string method; // C++ method name
  std::string alias;  // non-empty: forward to this sibling getter
};

// `--emit heroes`: one class of dota::heroes (reference write_hero_headers).
struct DomainHeroClass {
  std::string cls;    // C++ class name
  std::string ident;  // HeroId enumerator (== cls for every generated hero)
  std::string engine; // npc_dota_hero_* / npc_dota_* engine spelling
  std::string shard;  // file stem: heroes/<shard>.gen.hpp
  std::string source; // "hero" | "unit" | "" (thin: no data block)
  std::vector<std::string> roles;
  int complexity = 0;
  std::string ultimate_cls; // empty -> CHero::Ultimate()
  // Generic path: every getter. Pinned path: the reference's hand-written rows
  // only, with `extra_abilities` carrying the remaining folder getters.
  std::vector<DomainHeroAbility> abilities;
  std::vector<DomainHeroAbility> extra_abilities;
  bool pinned_getters = false;
  std::vector<DomainSchemaField> fields; // hero schema-field getters
  // Reference-only hand-written extra getter (ArcWarden::ActiveClone); not
  // derivable from gameplay data, rendered verbatim like the reference.
  bool has_active_clone = false;
  // Canonical ability classes the reference defines inside this hero shard
  // (Tinker / ArcWarden), because the generated abilities umbrella excludes
  // the pinned class renames.
  std::vector<DomainAbilityClass> canonical_abilities;
  // (alias, target) rows emitted next to those classes; the reference pins
  // `TinkerMarchOfTheMachines = TinkerMarch`.
  std::vector<std::pair<std::string, std::string>> ability_aliases;
};

// `--emit units-buildings`: one class of dota::units / dota::buildings
// (reference write_units_buildings_header).
struct DomainUnitClass {
  std::string cls;    // C++ class name
  std::string ident;  // UnitClassId enumerator
  std::string engine; // schema class stem the fields came from
  bool is_building = false;
  std::vector<DomainSchemaField> fields;
};

struct DomainOptions {
  fs::path repo_root;   // third_party/internal-sdk fallback
  fs::path dump_dir;    // dump tree carrying internal-sdk/ (reference root)
  fs::path wrapper_zip; // third_party/wrapper-master.zip (empty = discover)
  fs::path lua_lib_dir; // Lua gameplay dumps (empty = discover)
};

struct DomainTables {
  DomainEnum special_keys;
  DomainEnum items;
  DomainEnum abilities;
  DomainEnum heroes;
  DomainEnum buffs;
  DomainEnum unit_classes;
  DomainEnum facets;
  DomainEnum talents; // special_bonus_* ability names
  std::vector<DomainRecipeRow> recipes;
  std::vector<DomainTalentRow> hero_talents;
  std::vector<DomainFacetRow> hero_facets;
  std::vector<DomainItemClass> item_classes;
  std::vector<DomainAbilityClass> ability_classes;
  std::vector<DomainBuffStruct> buff_structs;
  std::vector<DomainHeroClass> hero_classes; // ordered by HeroId identifier
  std::vector<DomainUnitClass>
      unit_structs; // ordered by lowercase UnitClassId identifier
  std::size_t recipe_component_slots = 4;     // RecipeSpec::components width
  std::map<std::string, std::string> sources; // vdata|scripts|internal_sdk|none
  std::map<std::string, std::int64_t> counts;
  std::map<std::string, std::int64_t> skips;
};

// One rendered artifact. Every family except heroes produces exactly one file
// at the output root; heroes produce `heroes/all_heroes.gen.hpp` plus one
// `heroes/<stem>.gen.hpp` per class.
struct DomainArtifactFile {
  fs::path relative_path;
  std::string text;
};

// Resolves every table from one normalized DumpIR plus the raw VPK snapshot
// that produced its vdata rows (nullptr = no VPK input). Deterministic: input
// order never influences the result.
DomainTables BuildDomainTables(const DumpIR &ir, const VpkSnapshot *snapshot,
                               const DomainOptions &options);

bool RenderDomain(DomainFamily family, const DomainTables &tables,
                  std::string &out, std::string &error);

// Renders every artifact file of a family. Same content as RenderDomain for
// the single-file families; the heroes family additionally returns its
// per-hero shards (the umbrella comes first, then the shards by stem).
bool RenderDomainFiles(DomainFamily family, const DomainTables &tables,
                       std::vector<DomainArtifactFile> &files,
                       std::string &error);

bool WriteDomainArtifact(DomainFamily family, const DomainTables &tables,
                         const fs::path &out_dir, std::size_t &bytes_written,
                         std::string &error);

// ---------------------------------------------------------------------------
// Parity against the committed headers (compile-time contract review)
// ---------------------------------------------------------------------------

// One enum parsed out of the committed domain_ids.gen.hpp.
struct CommittedEnum {
  std::string enum_name;
  std::vector<DomainRow> rows; // ident/hash set, name empty
};

// Parses `enum class NAME : TYPE { IDENT = 0xHASHu, ... };` blocks. Returns
// false when the text carries no such block (wrong file / generator change).
bool ParseCommittedDomainEnums(std::string_view text,
                               std::map<std::string, CommittedEnum> &out);

struct DomainParity {
  bool available = false;
  std::string reason;
  std::size_t committed_rows = 0;
  std::size_t emitted_rows = 0;
  std::size_t matched = 0; // same hash on both sides
  std::size_t renamed = 0; // same hash, different enumerator spelling
  std::size_t missing = 0; // committed only (under-approximation)
  std::size_t extra = 0;   // emitted only (would be an invented row)
  std::size_t compared_lines = 0;
  std::size_t mismatched_lines = 0;
  std::vector<std::string> mismatches; // human readable, capped
};

using CommittedEnumMap = std::map<std::string, CommittedEnum>;

// Compares one emitted enum with its committed counterpart. `enum_name` is the
// committed block to compare against ("ItemId", ...). Metrics are per enum.
DomainParity CheckCommittedEnumParity(const DomainEnum &emitted,
                                      const CommittedEnumMap &committed,
                                      std::string_view enum_name);

// Reads <committed_dir>/domain_ids.gen.hpp and compares the requested enums.
// `enum_names` lists the emitted enums to look for; the returned metrics are
// aggregated, and `mismatches` keeps the per-enum first differences.
DomainParity CheckCommittedDomainIdParity(const DomainTables &tables,
                                          const fs::path &committed_dir);

// Reads <committed_dir>/game_database.gen.hpp and compares one fragment.
DomainParity CheckCommittedRecipeParity(const DomainTables &tables,
                                        const fs::path &committed_dir);
DomainParity CheckCommittedTalentParity(const DomainTables &tables,
                                        const fs::path &committed_dir);
DomainParity CheckCommittedFacetParity(const DomainTables &tables,
                                       const fs::path &committed_dir);

// ---------------------------------------------------------------------------
// Class-artifact parity (items / abilities / buffs)
// ---------------------------------------------------------------------------

// Structural parity for a class artifact: class counts, `kId` enumerators,
// behavioral base classes and per-class accessor rows (SpecialKey::X for
// items/abilities, schema::FieldId::m_* for buffs). This is deliberately not a
// line-for-line diff: the emitted headers are a semantic port, so formatting
// and the reference's [[deprecated]] alias rows are compared only as row sets.
struct DomainClassParity {
  bool available = false;
  std::string reason;
  std::size_t committed_classes = 0;
  std::size_t emitted_classes = 0;
  std::size_t matched_classes = 0;
  std::size_t missing_classes = 0;
  std::size_t extra_classes = 0;
  std::size_t id_mismatches = 0;
  std::size_t base_mismatches = 0;
  std::size_t building_mismatches = 0; // units: class placed in wrong namespace
  std::size_t getter_rows = 0;         // heroes: hero->ability getter rows
  std::size_t rich_api_rows = 0;       // heroes: rich-API rows
  std::size_t committed_rows = 0;      // accessor rows on matched classes
  std::size_t emitted_rows = 0;
  std::size_t matched_rows = 0;
  std::size_t missing_rows = 0;
  std::size_t extra_rows = 0;
  std::vector<std::string> mismatches; // human readable, capped
};

DomainClassParity CheckCommittedItemParity(const DomainTables &tables,
                                           const fs::path &committed_dir);
DomainClassParity CheckCommittedAbilityParity(const DomainTables &tables,
                                              const fs::path &committed_dir);
DomainClassParity CheckCommittedBuffParity(const DomainTables &tables,
                                           const fs::path &committed_dir);

// Hero shards: class set, kHeroId, hero->ability getter rows (return class +
// method) and the rich-API row set (kSpec/Ultimate/Talents/TalentAt/Facets/
// Facet/Role/Roles/Complexity) inside `namespace dota::heroes` only. Hero
// schema-field rows are compared through their `schema::FieldId::m_*` ids.
DomainClassParity CheckCommittedHeroParity(const DomainTables &tables,
                                           const fs::path &committed_dir);

// units_buildings.gen.hpp: class set, kClassId, namespace placement
// (dota::units vs dota::buildings) and schema-field row set.
// `base_mismatches` is reused for the CNPC base and
// `building_mismatches` for a class placed in the wrong namespace.
DomainClassParity
CheckCommittedUnitsBuildingsParity(const DomainTables &tables,
                                   const fs::path &committed_dir);

// C++ string literal body (quotes/backslashes/control bytes) for facet names.
std::string EscapeCppString(std::string_view text);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_DOMAIN_HPP
