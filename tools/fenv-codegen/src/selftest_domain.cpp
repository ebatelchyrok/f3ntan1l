// fenv-codegen: domain identifiers and their derived registries
// (--emit domain-ids|recipes|talents|facets|items|abilities|buffs|heroes|
// units-buildings) plus their self-test.
//
// Readings come from VPK tables, Lua script trees and the wrapper archive;
// every row is FNV-identified and address-free.

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "emit_commands.hpp"
#include "fentanyl/codegen/emit_domain.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "canonical_tables.hpp"
#include "fnv.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

int CommandEmitDomain(const Cli &cli, fentanyl::codegen::DomainFamily family) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write generated domain headers under "
                 "sdk/include (%s); pass --out-dir for a build artifact path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  diag.PrintTo(stderr, kTool);
  PrintReportWarnings(pipeline.report);
  const fentanyl::codegen::VpkSnapshot snapshot =
      fentanyl::codegen::LoadVpkSnapshot(MakeLoadOptions(cli));
  fentanyl::codegen::DomainOptions options;
  options.repo_root = cli.repo_root;
  options.dump_dir = cli.dump_dir;
  options.lua_lib_dir = cli.lua_lib;
  options.wrapper_zip = cli.wrapper_zip;
  const fentanyl::codegen::DomainTables tables =
      fentanyl::codegen::BuildDomainTables(pipeline.normalized, &snapshot,
                                           options);
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] domain-skip: %s=%lld\n", kTool, key.c_str(),
                   static_cast<long long>(count));
    }
  }
  const auto count_of = [&tables](const char *key) -> long long {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0 : static_cast<long long>(it->second);
  };
  const auto source_of = [&tables](const char *key) -> std::string {
    const auto it = tables.sources.find(key);
    return it == tables.sources.end() ? std::string("none") : it->second;
  };
  if (family == fentanyl::codegen::DomainFamily::Ids) {
    std::fprintf(stdout,
                 "[%s] emit domain-ids: vdata=%s scripts=%s buff=%s "
                 "unit_class=%s special_keys=%lld items=%lld abilities=%lld "
                 "heroes=%lld buffs=%lld unit_classes=%lld facets=%lld "
                 "talents=%lld\n",
                 kTool, source_of("vdata").c_str(),
                 source_of("scripts").c_str(), source_of("buff").c_str(),
                 source_of("unit_class").c_str(), count_of("special_keys"),
                 count_of("items"), count_of("abilities"), count_of("heroes"),
                 count_of("buffs"), count_of("unit_classes"),
                 count_of("facets"), count_of("talents"));
  } else if (family == fentanyl::codegen::DomainFamily::Recipes) {
    std::fprintf(stdout, "[%s] emit recipes: rows=%lld component_slots=%zu\n",
                 kTool, count_of("recipes"), tables.recipe_component_slots);
  } else if (family == fentanyl::codegen::DomainFamily::Talents) {
    std::fprintf(stdout, "[%s] emit talents: heroes=%lld talents=%lld\n", kTool,
                 count_of("hero_talents"), count_of("talents"));
  } else if (family == fentanyl::codegen::DomainFamily::Facets) {
    std::fprintf(stdout, "[%s] emit facets: rows=%lld facets=%lld\n", kTool,
                 count_of("hero_facets"), count_of("facets"));
  } else if (family == fentanyl::codegen::DomainFamily::Items) {
    std::fprintf(stdout,
                 "[%s] emit items: classes=%lld special_rows=%lld "
                 "scripts=%s wrapper=%s\n",
                 kTool, count_of("item_classes"), count_of("item_special_rows"),
                 source_of("scripts").c_str(), source_of("wrapper").c_str());
  } else if (family == fentanyl::codegen::DomainFamily::Abilities) {
    std::fprintf(stdout,
                 "[%s] emit abilities: classes=%lld special_rows=%lld "
                 "scripts=%s wrapper=%s lua=%s\n",
                 kTool, count_of("ability_classes"),
                 count_of("ability_special_rows"), source_of("scripts").c_str(),
                 source_of("wrapper").c_str(), source_of("lua").c_str());
  } else if (family == fentanyl::codegen::DomainFamily::Heroes) {
    std::fprintf(
        stdout,
        "[%s] emit heroes: classes=%lld getters=%lld rich=%lld "
        "thin=%lld ult_fallbacks=%lld field_rows=%lld "
        "shard_abilities=%lld scripts=%s wrapper=%s lua=%s\n",
        kTool, count_of("hero_classes"), count_of("hero_ability_getters"),
        count_of("hero_rich"), count_of("hero_thin"),
        count_of("hero_ult_fallbacks"), count_of("hero_field_rows"),
        count_of("hero_ability_shard_rows"), source_of("scripts").c_str(),
        source_of("wrapper").c_str(), source_of("lua").c_str());
  } else if (family == fentanyl::codegen::DomainFamily::UnitsBuildings) {
    std::fprintf(stdout,
                 "[%s] emit units-buildings: classes=%lld units=%lld "
                 "buildings=%lld field_rows=%lld unit_class=%s\n",
                 kTool, count_of("unit_structs"), count_of("unit_units"),
                 count_of("unit_buildings"), count_of("unit_field_rows"),
                 source_of("unit_class").c_str());
  } else {
    std::fprintf(stdout,
                 "[%s] emit buffs: structs=%lld field_rows=%lld buff=%s "
                 "wrapper=%s\n",
                 kTool, count_of("buff_structs"), count_of("buff_field_rows"),
                 source_of("buff").c_str(), source_of("wrapper").c_str());
  }
  std::size_t bytes = 0;
  std::string error;
  if (!fentanyl::codegen::WriteDomainArtifact(family, tables, cli.out_dir,
                                              bytes, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
               fentanyl::codegen::PathForLog(
                   cli.out_dir / fentanyl::codegen::DomainArtifactName(family))
                   .c_str(),
               bytes);
  return kExitOk;
}

void SelfTestDomain(TestState &test, const GoldenFixture &fixture) {
  const fs::path &golden = fixture.root;
  const PipelineRun &first = fixture.run;

  // 13. Domain tables: golden fixture shapes, ids and determinism.
  {
    using namespace fentanyl::codegen;
    LoadOptions options;
    options.repo_root = golden;
    options.dump_dir = golden / "dump";
    options.vpk_cache = golden / "vpk_cache";
    options.allow_env = false;
    const VpkSnapshot snapshot = LoadVpkSnapshot(options);
    DomainOptions domain_options;
    domain_options.repo_root = golden;
    // Hermetic: no machine wrapper archive and no Lua lib; the ported
    // fallback tables and canonical pins still apply, deterministically.
    domain_options.wrapper_zip = golden / "no-wrapper.zip";
    domain_options.lua_lib_dir = golden / "no-lua-lib";
    const DomainTables tables =
        BuildDomainTables(first.normalized, &snapshot, domain_options);

    const auto count_of = [&tables](const char *key) -> long long {
      const auto it = tables.counts.find(key);
      return it == tables.counts.end() ? 0 : static_cast<long long>(it->second);
    };
    test.Check(count_of("items") == 49 && count_of("abilities") == 10 &&
                   count_of("heroes") == 10 &&
                   count_of("special_keys") == 121 && count_of("buffs") == 34 &&
                   count_of("talents") == 0 && count_of("facets") == 0 &&
                   count_of("recipes") == 0 && count_of("hero_talents") == 0 &&
                   count_of("hero_facets") == 0,
               "domain: fixture table counts (canonical pins + fallback data)");
    std::size_t canonical_rows = 0;
    for (const DomainRow &row : tables.items.rows) {
      canonical_rows += row.canonical ? 1 : 0;
    }
    std::size_t canonical_heroes = 0;
    for (const DomainRow &row : tables.heroes.rows) {
      canonical_heroes += row.canonical ? 1 : 0;
    }
    std::size_t canonical_buffs = 0;
    for (const DomainRow &row : tables.buffs.rows) {
      canonical_buffs += row.canonical ? 1 : 0;
    }
    std::size_t canonical_specials = 0;
    for (const DomainRow &row : tables.special_keys.rows) {
      canonical_specials += row.canonical ? 1 : 0;
    }
    test.Check(canonical_rows == CanonicalItems().size() &&
                   canonical_heroes == CanonicalHeroes().size() &&
                   canonical_buffs == CanonicalBuffs().size() &&
                   canonical_specials == CanonicalSpecialKeys().size(),
               "domain: every canonical pin survives into the fixture enums");

    const auto find_row = [](const DomainEnum &e,
                             std::uint32_t hash) -> const DomainRow * {
      for (const DomainRow &row : e.rows) {
        if (row.hash == hash) {
          return &row;
        }
      }
      return nullptr;
    };
    const DomainRow *blink = find_row(tables.items, 0x8D18B05Fu);
    const DomainRow *axe = find_row(tables.heroes, 0x5FC1F74Fu);
    const DomainRow *blink_range = find_row(tables.special_keys, 0xDA0CDCEFu);
    test.Check(blink != nullptr && blink->ident == "Blink" && axe != nullptr &&
                   axe->ident == "Axe" && axe->name == "npc_dota_hero_axe" &&
                   blink_range != nullptr && blink_range->ident == "BlinkRange",
               "domain: known-answer ids (item_blink/axe/blink_range)");
    const DomainRow *recipe =
        find_row(tables.items, Fnv1a32(std::string_view("item_recipe_blink")));
    test.Check(recipe == nullptr,
               "domain: item_recipe_* scrolls stay out of ItemId (reference)");
    const DomainRow *blink_recipe =
        find_row(tables.items, Fnv1a32(std::string_view("item_blink")));
    test.Check(blink_recipe != nullptr && blink_recipe->canonical &&
                   blink_recipe->name == "item_blink",
               "domain: canonical item alias keeps the pinned spelling");

    bool stable = true;
    for (const DomainFamily family :
         {DomainFamily::Ids, DomainFamily::Recipes, DomainFamily::Talents,
          DomainFamily::Facets, DomainFamily::Items, DomainFamily::Abilities,
          DomainFamily::Buffs, DomainFamily::Heroes,
          DomainFamily::UnitsBuildings}) {
      std::string first_text;
      std::string second_text;
      std::string error;
      if (!RenderDomain(family, tables, first_text, error) ||
          !RenderDomain(family, tables, second_text, error) ||
          first_text != second_text || first_text.empty() ||
          first_text.back() != '\n') {
        stable = false;
      }
    }
    test.Check(stable, "domain: double-render byte-identical per family");

    // Hero shards: umbrella first, then one file per hero class, all stable
    // and all ending in exactly one LF.
    {
      std::vector<DomainArtifactFile> first_files;
      std::vector<DomainArtifactFile> second_files;
      std::string error;
      bool ok =
          RenderDomainFiles(DomainFamily::Heroes, tables, first_files, error) &&
          RenderDomainFiles(DomainFamily::Heroes, tables, second_files,
                            error) &&
          first_files.size() == tables.hero_classes.size() + 1 &&
          first_files.size() == second_files.size();
      for (std::size_t i = 0; ok && i < first_files.size(); ++i) {
        ok = first_files[i].relative_path == second_files[i].relative_path &&
             first_files[i].text == second_files[i].text &&
             !first_files[i].text.empty() && first_files[i].text.back() == '\n';
      }
      test.Check(ok, "heroes: umbrella + per-hero shards, byte-identical",
                 std::to_string(first_files.size()) + " file(s)");
    }
    test.Check(!tables.hero_classes.empty() && !tables.item_classes.empty() &&
                   !tables.ability_classes.empty() &&
                   !tables.buff_structs.empty(),
               "domain: fixture class tables are non-empty");

    const DomainTables again =
        BuildDomainTables(first.normalized, &snapshot, domain_options);
    std::string first_text;
    std::string second_text;
    std::string error;
    test.Check(RenderDomain(DomainFamily::Ids, tables, first_text, error) &&
                   RenderDomain(DomainFamily::Ids, again, second_text, error) &&
                   first_text == second_text,
               "domain: rebuild is byte-identical");
  }

  // 14. Domain semantics on a synthetic script tree.
  {
    using namespace fentanyl::codegen;
    DumpIR synthetic;
    synthetic.meta.sources["vdata"] = "cache";
    const auto vdata = [](const char *table, const char *name) {
      VDataEntryIR entry;
      entry.table = table;
      entry.name = name;
      entry.hash = Fnv1a32(std::string_view(name));
      return entry;
    };
    synthetic.vdata = {
        vdata("items", "item_a"),
        vdata("items", "item_b"),
        vdata("items", "item_c"),
        vdata("items", "item_recipe_c"),
        vdata("abilities", "ability_x"),
        vdata("abilities", "special_bonus_str_10"),
        vdata("heroes", "npc_dota_hero_z"),
        vdata("units", "npc_dota_unit_z"),
        vdata("ability_ids", "special_bonus_str_10"),
        vdata("ability_ids", "special_bonus_agi_10"),
    };
    VpkSnapshot snapshot;
    snapshot.source = "cache";
    snapshot.texts["scripts/npc/items.txt"] = R"KV(
"DOTAAbilities"
{
    "item_a" { "ItemCost" "100" }
    "item_b" { "ItemCost" "200" }
    "item_c" { "ItemCost" "300" }
    "item_recipe_c"
    {
        "ItemResult"   "item_c"
        "ItemCost"     "50"
        "ItemRequirements"
        {
            "01" "item_a;item_b*"
            "02" "item_a"
        }
    }
}
)KV";
    snapshot.texts["scripts/npc/npc_abilities.txt"] = R"KV(
"DOTAAbilities"
{
    "ability_x"
    {
        "AbilityBehavior" "DOTA_ABILITY_BEHAVIOR_NO_TARGET"
        "AbilityValues" { "damage" "10" "radius" "5" }
    }
    "special_bonus_str_10" { "AbilityValues" { "value" "10" } }
}
)KV";
    snapshot.texts["scripts/npc/npc_heroes.txt"] = R"KV(
"DOTAHeroes"
{
    "npc_dota_hero_axe"
    {
        "Ability10" "special_bonus_str_10"
        "Ability11" "generic_hidden"
        "Ability12" "ability_x"
        "Ability13" "missing_ability"
        "Facets"
        {
            "z_facet_one" "1"
            "z_facet_two" "1"
        }
    }
}
)KV";
    snapshot.texts["scripts/npc/npc_units.txt"] = R"KV(
"DOTAUnits"
{
    "npc_dota_unit_z"
    {
        "BaseClass" "npc_dota_creature"
        "Facets" { "unit_facet" "1" }
    }
}
)KV";
    snapshot.texts["scripts/npc/npc_ability_ids.txt"] = R"KV(
"DOTAAbilityIDs"
{
    "special_bonus_agi_10" "900"
}
)KV";

    DomainOptions options;
    options.repo_root =
        golden / "no-such-repo"; // keep the real internal-sdk out
    options.wrapper_zip = golden / "no-wrapper.zip";
    options.lua_lib_dir = golden / "no-lua-lib";
    const DomainTables tables =
        BuildDomainTables(synthetic, &snapshot, options);
    const auto count_of = [&tables](const char *key) -> long long {
      const auto it = tables.counts.find(key);
      return it == tables.counts.end() ? 0 : static_cast<long long>(it->second);
    };
    const auto skip_of = [&tables](const char *key) -> long long {
      const auto it = tables.skips.find(key);
      return it == tables.skips.end() ? 0 : static_cast<long long>(it->second);
    };
    test.Check(count_of("items") == 52 && count_of("abilities") == 12 &&
                   count_of("talents") == 2 && count_of("facets") == 3 &&
                   count_of("special_keys") == 121,
               "domain: synthetic enum membership",
               "items=" + std::to_string(count_of("items")) +
                   " abilities=" + std::to_string(count_of("abilities")) +
                   " talents=" + std::to_string(count_of("talents")) +
                   " facets=" + std::to_string(count_of("facets")) +
                   " special_keys=" + std::to_string(count_of("special_keys")));

    bool recipe_ok = tables.recipes.size() == 2;
    if (recipe_ok) {
      const DomainRecipeRow &first_row = tables.recipes.front();
      recipe_ok = first_row.result_ident == "C" &&
                  first_row.component_idents.size() == 1 &&
                  first_row.component_idents[0] == "A" &&
                  first_row.consumed_mask == 0x0000u &&
                  first_row.recipe_cost == 50 &&
                  tables.recipes[1].component_idents.size() == 2 &&
                  tables.recipes[1].component_idents[0] == "A" &&
                  tables.recipes[1].component_idents[1] == "B" &&
                  tables.recipes[1].consumed_mask == 0x0002u;
    }
    test.Check(recipe_ok,
               "domain: recipe components/consumed mask/recipe cost");
    test.Check(tables.recipe_component_slots == 4,
               "domain: RecipeSpec keeps the reference's four slots");

    bool talents_ok =
        tables.hero_talents.size() == 1 &&
        tables.hero_talents[0].hero_ident == "Axe" &&
        tables.hero_talents[0].talent_idents.size() == 2 &&
        tables.hero_talents[0].talent_idents[0] == "SpecialBonusStr10" &&
        tables.hero_talents[0].talent_idents[1] == "AbilityX";
    test.Check(talents_ok, "domain: Ability10..17 talent extraction");
    test.Check(skip_of("hero_talents_ability_unresolved") == 1,
               "domain: unresolved talent slot is counted");

    bool facets_ok = tables.hero_facets.size() == 2;
    if (facets_ok) {
      std::size_t z_one = 0;
      std::size_t z_two = 0;
      for (const DomainFacetRow &row : tables.hero_facets) {
        if (row.hero_ident != "Axe") {
          continue;
        }
        if (row.facet_name == "z_facet_one" &&
            row.facet_hash == Fnv1a32(std::string_view("z_facet_one"))) {
          ++z_one;
        }
        if (row.facet_name == "z_facet_two" &&
            row.facet_hash == Fnv1a32(std::string_view("z_facet_two"))) {
          ++z_two;
        }
      }
      facets_ok = z_one == 1 && z_two == 1;
    }
    test.Check(facets_ok, "domain: hero facet rows and FNV name hash");

    const auto find_item_class =
        [&tables](std::string_view cls) -> const DomainItemClass * {
      for (const DomainItemClass &row : tables.item_classes) {
        if (row.cls == cls) {
          return &row;
        }
      }
      return nullptr;
    };
    const auto find_ability_class =
        [&tables](std::string_view cls) -> const DomainAbilityClass * {
      for (const DomainAbilityClass &row : tables.ability_classes) {
        if (row.cls == cls) {
          return &row;
        }
      }
      return nullptr;
    };
    const auto has_special = [](const std::vector<DomainSpecialAccessor> &rows,
                                std::string_view key) {
      for (const DomainSpecialAccessor &row : rows) {
        if (row.key_ident == key) {
          return true;
        }
      }
      return false;
    };
    const DomainItemClass *blink_class = find_item_class("BlinkDagger");
    const DomainItemClass *item_c = find_item_class("C");
    bool item_classes_ok = blink_class != nullptr && blink_class->canonical &&
                           blink_class->ident == "Blink" &&
                           blink_class->base == "CTargetedPointItem" &&
                           has_special(blink_class->specials, "BlinkRange") &&
                           item_c != nullptr &&
                           item_c->base == "CPassiveItem" && item_c->has_cost &&
                           item_c->cost == 300;
    test.Check(item_classes_ok,
               "domain: item class pins/base classification/ItemCost");

    const DomainAbilityClass *ability_x = find_ability_class("AbilityX");
    bool ability_classes_ok =
        ability_x != nullptr && ability_x->ident == "AbilityX" &&
        ability_x->base == "CNoTargetAbility" && !ability_x->is_nuke &&
        ability_x->max_level == 4 &&
        has_special(ability_x->specials, "Damage") &&
        has_special(ability_x->specials, "Radius") &&
        ability_x->group == "_shared";
    test.Check(ability_classes_ok,
               "domain: ability class base/behavior/specials/max_level");

    bool buff_struct_ok = false;
    for (const DomainBuffStruct &row : tables.buff_structs) {
      if (row.cls == "FountainAura") {
        buff_struct_ok = row.ident == "Modifier_FountainAuraBuff" &&
                         row.canonical && row.fields.empty();
      }
    }
    test.Check(buff_struct_ok, "domain: buff struct pin and BuffId");

    std::string items_text;
    std::string classes_text;
    std::string buffs_text;
    std::string error;
    test.Check(RenderDomain(DomainFamily::Items, tables, items_text, error) &&
                   items_text.find("class BlinkDagger : public "
                                   "CTargetedPointItem {") !=
                       std::string::npos &&
                   items_text.find("static constexpr ItemId kId = "
                                   "ItemId::Blink;") != std::string::npos &&
                   items_text.find("Distance MaxBlinkRange() const noexcept") !=
                       std::string::npos,
               "domain: items artifact layout", error);
    test.Check(
        RenderDomain(DomainFamily::Abilities, tables, classes_text, error) &&
            classes_text.find("class AbilityX : public CNoTargetAbility {") !=
                std::string::npos &&
            classes_text.find("static constexpr bool kIsNuke = false;") !=
                std::string::npos,
        "domain: abilities artifact layout", error);
    test.Check(RenderDomain(DomainFamily::Buffs, tables, buffs_text, error) &&
                   buffs_text.find("struct FountainAura : CModifier") !=
                       std::string::npos,
               "domain: buffs artifact layout", error);

    std::string text;
    const bool rendered = RenderDomain(DomainFamily::Ids, tables, text, error);
    test.Check(rendered &&
                   text.find("enum class TalentId : uint32_t {") !=
                       std::string::npos &&
                   text.find("    Slot7 = 7,  // hero block Ability17\n") !=
                       std::string::npos,
               "domain: TalentId and positional TalentSlot layout", error);

    std::string recipes_text;
    std::string talents_text;
    test.Check(
        RenderDomain(DomainFamily::Recipes, tables, recipes_text, error) &&
            recipes_text.find("{ItemId::C, {ItemId::A, ItemId::B, ItemId{}, "
                              "ItemId{}}, 2, 0x0002u, 50u},") !=
                std::string::npos,
        "domain: recipe row layout matches the reference", error);
    test.Check(
        RenderDomain(DomainFamily::Talents, tables, talents_text, error) &&
            talents_text.find(
                "{HeroId::Axe, {AbilityId::SpecialBonusStr10, "
                "AbilityId::AbilityX, AbilityId{}, AbilityId{}, "
                "AbilityId{}, AbilityId{}, AbilityId{}, AbilityId{}}, "
                "2},") != std::string::npos,
        "domain: talent row layout matches the reference", error);
  }
}
