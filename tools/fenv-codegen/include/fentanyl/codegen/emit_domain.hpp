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
};

const char *ToString(DomainFamily family) noexcept;
// `domain-ids` / `recipes` / `talents` / `facets` (--emit spelling).
const char *DomainFamilyFlag(DomainFamily family) noexcept;
const char *DomainArtifactName(DomainFamily family) noexcept;
bool ParseDomainFamily(std::string_view name, DomainFamily &out) noexcept;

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
  std::size_t recipe_component_slots = 4;     // RecipeSpec::components width
  std::map<std::string, std::string> sources; // vdata|scripts|internal_sdk|none
  std::map<std::string, std::int64_t> counts;
  std::map<std::string, std::int64_t> skips;
};

// Resolves every table from one normalized DumpIR plus the raw VPK snapshot
// that produced its vdata rows (nullptr = no VPK input). Deterministic: input
// order never influences the result.
DomainTables BuildDomainTables(const DumpIR &ir, const VpkSnapshot *snapshot,
                               const DomainOptions &options);

bool RenderDomain(DomainFamily family, const DomainTables &tables,
                  std::string &out, std::string &error);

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
  std::size_t committed_rows = 0; // accessor rows on matched classes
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

// C++ string literal body (quotes/backslashes/control bytes) for facet names.
std::string EscapeCppString(std::string_view text);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_DOMAIN_HPP
