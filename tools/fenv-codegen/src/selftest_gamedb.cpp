// fenv-codegen: the Lua-backed game database (--emit game-database) and its
// self-test.
//
// The hermetic half pins the Lua value reader and the emitter against inline
// dumps; the live half reports SKIP (never PASS) when the machine has no Lua
// gameplay dumps.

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

#include "canonical_tables.hpp"
#include "emit_commands.hpp"
#include "fentanyl/codegen/emit_domain.hpp"
#include "fentanyl/codegen/emit_game_database.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "lua_scan.hpp"
#include "lua_values.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

int CommandEmitGameDatabase(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated game database "
                 "under sdk/include (%s); pass --out-dir for a build artifact "
                 "path\n",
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
  const fentanyl::codegen::DomainTables domain =
      fentanyl::codegen::BuildDomainTables(pipeline.normalized, &snapshot,
                                           options);
  const fs::path lua_dir =
      fentanyl::codegen::ResolveLuaLibDir(cli.repo_root, cli.lua_lib);
  const fentanyl::codegen::LuaGameDatabase lua =
      fentanyl::codegen::LoadLuaGameDatabase(lua_dir);
  const fentanyl::codegen::GameDatabaseTables tables =
      fentanyl::codegen::BuildGameDatabaseTables(domain, lua);
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] game-database-skip: %s=%lld\n", kTool,
                   key.c_str(), static_cast<long long>(count));
    }
  }
  if (lua.source != "lua") {
    std::fprintf(stderr,
                 "[%s] WARN: no Lua gameplay dumps found (--lua-lib / "
                 "FENTANYL_LUA_LIB_DIR); the game database tables will be "
                 "empty\n",
                 kTool);
  }
  const auto count_of = [&tables](const char *key) -> long long {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0 : static_cast<long long>(it->second);
  };
  const auto source_of = [&tables](const char *key) -> std::string {
    const auto it = tables.sources.find(key);
    return it == tables.sources.end() ? std::string("none") : it->second;
  };
  std::fprintf(
      stdout,
      "[%s] emit game-database: items=%lld abilities=%lld heroes=%lld "
      "threats=%lld poppers=%lld recipes=%lld talents=%lld facets=%lld "
      "vdata=%s scripts=%s lua=%s\n",
      kTool, count_of("items"), count_of("abilities"), count_of("heroes"),
      count_of("threats"), count_of("linkens_poppers"), count_of("recipes"),
      count_of("talents"), count_of("facets"), source_of("vdata").c_str(),
      source_of("scripts").c_str(), source_of("lua").c_str());
  std::size_t bytes = 0;
  std::string error;
  if (!fentanyl::codegen::WriteGameDatabaseArtifact(tables, cli.out_dir, bytes,
                                                    error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::fprintf(
      stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
      fentanyl::codegen::PathForLog(cli.out_dir / "game_database.gen.hpp")
          .c_str(),
      bytes);
  return kExitOk;
}

void SelfTestGameDatabase(TestState &test, const Cli &cli) {
  // 15. Lua value reader and the game-database emitter (hermetic).
  {
    using namespace fentanyl::codegen;
    // Rich literal: keyed fields, list values, mixed `_array`, comments and
    // escapes - the reference's `_parse_lua_table_src` semantics.
    const char *const kLuaText =
        "-- header comment\n"
        "ItemData.ITEMS = {\n"
        "  [\"item_blink\"] = { id = 1, cost = 2250.5, active = true,\n"
        "    behavior = { \"point\", \"root_disables\" },\n"
        "    note = \"a\\\"b\", tags = { \"x\", \"y\" } },\n"
        "  mixed = { 10, 20, name = \"m\" },\n"
        "}\n";
    LuaValue items;
    const bool parsed =
        ExtractLuaTableValue(kLuaText, "ItemData.ITEMS", items) &&
        items.IsTable() && items.fields.size() == 2;
    const LuaValue *blink = parsed ? items.Find("item_blink") : nullptr;
    const LuaValue *mixed = parsed ? items.Find("mixed") : nullptr;
    const LuaValue *behavior =
        blink != nullptr ? blink->Find("behavior") : nullptr;
    const LuaValue *note = blink != nullptr ? blink->Find("note") : nullptr;
    const LuaValue *tags = blink != nullptr ? blink->Find("tags") : nullptr;
    const bool lua_values_ok =
        parsed && blink != nullptr && blink->IsTable() &&
        blink->Find("cost") != nullptr &&
        blink->Find("cost")->FirstNumber() == 2250.5 &&
        blink->Find("active") != nullptr && blink->Find("active")->Truthy() &&
        behavior != nullptr && behavior->IsList() &&
        behavior->StringArray().size() == 2 &&
        behavior->StringArray()[1] == "root_disables" && note != nullptr &&
        note->AsString() == "a\"b" && tags != nullptr && tags->IsList() &&
        tags->StringArray().size() == 2 && mixed != nullptr &&
        mixed->IsTable() && !mixed->IsList() &&
        mixed->Positions().size() == 2 &&
        mixed->Positions()[1].FirstNumber() == 20.0 &&
        mixed->Find("name") != nullptr &&
        mixed->Find("name")->AsString() == "m";
    test.Check(lua_values_ok,
               "lua values: keyed/list/mixed tables, numbers, escapes");
    LuaValue number_list;
    const bool number_ok = ParseLuaValue("{ 5, 7.5, 3 }", number_list) &&
                           number_list.FirstNumber(-1.0) == 5.0 &&
                           number_list.MaxNumber(-1.0) == 7.5 &&
                           LuaValue{}.FirstNumber(4.0) == 4.0 &&
                           !LuaValue{}.Truthy();
    test.Check(number_ok, "lua values: _num_first/_num_max/truthiness");
    LuaValue single;
    test.Check(ParseLuaValue("\"only\"", single) &&
                   single.StringArray().size() == 1 &&
                   single.StringArray()[0] == "only",
               "lua values: single string behaves like a one-element list");

    // Fixture tables (section 13): ItemId/AbilityId/HeroId/BuffId are known.
    LuaGameDatabase lua;
    lua.source = "lua";
    ParseLuaValue("{ id = 1, cost = 2250, purchasable = false, active = true, "
                  "behavior = { \"point\", \"root_disables\" }, cooldown = 15, "
                  "cast_range = 1200 }",
                  lua.items["item_blink"]);
    ParseLuaValue("{ range = 1200, enemy_push = 900, self_push = 1100 }",
                  lua.save_geometry["item_blink"]);
    lua.save_kinds["item_blink"] = {"displacement_blink"};
    ParseLuaValue(
        "{ id = 7, behavior = { \"no_target\" }, active = true, "
        "cooldown = { 10, 8 }, mana = { 50, 60 }, damage_type = \"magical\", "
        "values = { damage = { 100, 200 }, radius = 350, "
        "projectile_speed = 900 } }",
        lua.abilities["ability_x"]);
    ParseLuaValue("{ id = 2, primary_attribute = \"str\", "
                  "attack_type = \"melee\", attack_range = 150, "
                  "move_speed = 310, str_base = 25, str_gain = 3.2 }",
                  lua.heroes["npc_dota_hero_axe"]);
    ParseLuaValue(
        "{ school = \"magical\", damage_type = \"magical\", delivery = "
        "\"spell\", targeted = true, primary_harm = \"damage\", "
        "timing = \"pre_cast\", severity = \"lethal\" }",
        lua.threat_profiles["modifier_fountain_aura_buff"]);
    lua.tether_ranges["modifier_fountain_aura_buff"] = 700.0;

    // Minimal domain enums so the builder resolves exactly these four names.
    DomainTables fixture;
    fixture.items.enum_name = "ItemId";
    fixture.abilities.enum_name = "AbilityId";
    fixture.heroes.enum_name = "HeroId";
    fixture.buffs.enum_name = "BuffId";
    const auto add_row = [](DomainEnum &table, std::string_view name,
                            std::string_view ident) {
      DomainRow row;
      row.name = std::string(name);
      row.ident = std::string(ident);
      row.hash = Fnv1a32(name);
      table.rows.push_back(std::move(row));
    };
    add_row(fixture.items, "item_blink", "Blink");
    add_row(fixture.abilities, "ability_x", "AbilityX");
    add_row(fixture.heroes, "npc_dota_hero_axe", "Axe");
    add_row(fixture.buffs, "modifier_fountain_aura_buff",
            "Modifier_FountainAuraBuff");
    // A modifier that only exists in the reference's FALLBACK_THREATS, used
    // by the "no Lua dumps" check below.
    add_row(fixture.buffs, "modifier_skywrath_mage_mystic_flare",
            "SkywrathMageMysticFlare");
    fixture.recipes.push_back(
        {Fnv1a32("item_blink"), "Blink", {"Blink"}, 0x0001u, 50u});
    fixture.hero_talents.push_back(
        {Fnv1a32("npc_dota_hero_axe"), "Axe", {"AbilityX"}});
    fixture.hero_facets.push_back({Fnv1a32("npc_dota_hero_axe"), "Axe",
                                   "hermit_facet", Fnv1a32("hermit_facet")});

    const GameDatabaseTables game = BuildGameDatabaseTables(fixture, lua);
    const auto has_member = [](const std::vector<std::string> &members,
                               std::string_view name) {
      return std::find(members.begin(), members.end(), name) != members.end();
    };
    const bool item_ok =
        game.items.size() == 1 && game.items[0].ident == "Blink" &&
        game.items[0].cost == 2250 && game.items[0].numeric_id == 1 &&
        !game.items[0].purchasable && game.items[0].active &&
        game.items[0].is_root_disabled && !game.items[0].is_channel &&
        has_member(game.items[0].save_kinds, "DisplacementBlink") &&
        has_member(game.items[0].behavior, "Item") &&
        has_member(game.items[0].behavior, "Point") &&
        game.items[0].push_distance == 900.0 &&
        game.items[0].self_push_distance == 1100.0 &&
        game.items[0].cooldown == 15.0 && game.items[0].cast_range == 1200.0;
    test.Check(item_ok,
               "game-database: ItemSpec fields/behavior/save geometry");
    const bool ability_ok =
        game.abilities.size() == 1 && game.abilities[0].ident == "AbilityX" &&
        game.abilities[0].numeric_id == 7 && game.abilities[0].is_active &&
        !game.abilities[0].is_ultimate && game.abilities[0].max_level == 4 &&
        game.abilities[0].damage_type == "Magical" &&
        has_member(game.abilities[0].behavior, "NoTarget") &&
        game.abilities[0].cooldown == 10.0 &&
        game.abilities[0].cooldown_max == 10.0 &&
        game.abilities[0].mana_cost == 60.0 &&
        game.abilities[0].damage == 200.0 &&
        game.abilities[0].radius == 350.0 &&
        game.abilities[0].projectile_speed == 900.0 &&
        game.abilities[0].is_nuke;
    test.Check(ability_ok, "game-database: AbilitySpec values/max_level/nuke");
    const bool hero_ok =
        game.heroes.size() == 1 && game.heroes[0].ident == "Axe" &&
        game.heroes[0].primary_attr == "Strength" && game.heroes[0].is_melee &&
        game.heroes[0].move_speed == 310 &&
        game.heroes[0].attack_range == 150 &&
        game.heroes[0].vision_day == 1800 &&
        game.heroes[0].vision_night == 800 && game.heroes[0].str_base == 25.0 &&
        game.heroes[0].str_gain == 3.2;
    test.Check(hero_ok, "game-database: HeroSpec attributes/defaults");
    const bool threat_ok =
        game.threats.size() == 1 &&
        game.threats[0].ident == "Modifier_FountainAuraBuff" &&
        has_member(game.threats[0].counter_mask, "Invuln") &&
        has_member(game.threats[0].counter_mask, "MagicImmune") &&
        has_member(game.threats[0].counter_mask, "MagicBarrier") &&
        has_member(game.threats[0].counter_mask, "ReflectTarget") &&
        game.threats[0].timing == "PreCast" &&
        game.threats[0].delivery == "Spell" &&
        game.threats[0].damage_type == "Magical" && game.threats[0].is_lethal &&
        game.threats[0].is_targeted && game.threats[0].lotus_reflectable &&
        game.threats[0].tether_break_range == 700.0;
    test.Check(threat_ok, "game-database: ThreatSpec counters/timing/tether");
    const bool domain_blocks_ok =
        game.recipes.size() == 1 && game.recipes[0].result_ident == "Blink" &&
        game.recipes[0].component_idents.size() == 1 &&
        game.recipes[0].consumed_mask == 0x0001u &&
        game.hero_talents.size() == 1 &&
        game.hero_talents[0].talent_idents.size() == 1 &&
        game.hero_talents[0].talent_idents[0] == "AbilityX" &&
        game.hero_facets.size() == 1 &&
        game.hero_facets[0].facet_name == "hermit_facet" &&
        game.hero_facets[0].facet_hash == Fnv1a32("hermit_facet");
    test.Check(
        domain_blocks_ok,
        "game-database: resolved recipe/talent/facet rows are preserved");
    test.Check(game.linkens_poppers.empty(),
               "game-database: point-target item is not a Linken's popper");

    LuaGameDatabase popper = lua;
    ParseLuaValue("{ id = 1, cost = 2250, active = true, "
                  "behavior = { \"unit_target\" }, "
                  "target_team = { \"enemy\" } }",
                  popper.items["item_blink"]);
    const GameDatabaseTables popper_tables =
        BuildGameDatabaseTables(fixture, popper);
    test.Check(popper_tables.linkens_poppers.size() == 1 &&
                   popper_tables.linkens_poppers[0] == "Blink",
               "game-database: active enemy unit-target item is a popper");

    std::string first_text;
    std::string second_text;
    std::string render_error;
    const bool stable =
        RenderGameDatabase(game, first_text, render_error) &&
        RenderGameDatabase(game, second_text, render_error) &&
        first_text == second_text && !first_text.empty() &&
        first_text.find('\r') == std::string::npos &&
        first_text.back() == '\n' &&
        (first_text.size() == 1 || first_text[first_text.size() - 2] != '\n') &&
        first_text.find("inline constexpr std::array<ItemSpec, 1> kItems") !=
            std::string::npos &&
        first_text.find(
            "inline constexpr std::array<RecipeSpec, 1> kRecipes") !=
            std::string::npos &&
        first_text.find(
            "inline constexpr std::array<HeroTalentSpec, 1> kHeroTalents") !=
            std::string::npos &&
        first_text.find(
            "inline constexpr std::array<HeroFacetSpec, 1> kHeroFacets") !=
            std::string::npos &&
        first_text.find("constexpr const ItemSpec* FindItem(ItemId id)") !=
            std::string::npos &&
        first_text.find("RecipesFor(ItemId result)") != std::string::npos &&
        first_text.find("TalentsFor(HeroId hero)") != std::string::npos &&
        first_text.find("FacetsFor(HeroId hero)") != std::string::npos &&
        first_text.find("FindFacet(HeroId hero, uint32_t name_hash)") !=
            std::string::npos &&
        first_text.find("HasTalent(HeroId hero, AbilityId talent)") !=
            std::string::npos;
    test.Check(stable,
               "game-database: composite double-render byte-identical, LF, one "
               "trailing newline",
               render_error);

    // No Lua dumps: no inventory may be invented, and the skip counter says
    // so. ThreatData is the one table the reference seeds with embedded
    // fallbacks; LoadLuaGameDatabase applies them even when no dump directory
    // exists.
    const LuaGameDatabase no_lua = LoadLuaGameDatabase(fs::path{});
    const GameDatabaseTables empty = BuildGameDatabaseTables(fixture, no_lua);
    const auto skip_of = [&empty](const char *key) -> long long {
      const auto it = empty.skips.find(key);
      return it == empty.skips.end() ? 0 : static_cast<long long>(it->second);
    };
    test.Check(empty.items.empty() && empty.abilities.empty() &&
                   empty.heroes.empty() && empty.linkens_poppers.empty() &&
                   skip_of("game_database_lua_missing") == 1 &&
                   empty.threats.size() == 1 &&
                   empty.threats[0].ident == "SkywrathMageMysticFlare" &&
                   empty.threats[0].timing == "PostApply" &&
                   empty.threats[0].delivery == "Spell",
               "game-database: missing Lua dumps are counted, never guessed",
               "fallback threats=" + std::to_string(empty.threats.size()));
  }

  // 16. Lua gameplay metadata + domain parity against the committed headers.
  {
    using namespace fentanyl::codegen;
    const char *const kLuaFixture =
        "AbilityData.ABILITIES = {\n"
        "  [\"ability_x\"] = { type = \"ultimate\", max_level = 3, "
        "channel_time = 1.5, behavior = { \"point\", \"channelled\" } },\n"
        "  [\"ability_y\"] = { type = \"basic\", max_level = 4, "
        "behavior = \"no_target\" },\n"
        "}\n";
    const std::map<std::string, LuaAbilityDetail> details =
        ExtractLuaAbilityDetails(kLuaFixture, "AbilityData.ABILITIES");
    const auto x = details.find("ability_x");
    const auto y = details.find("ability_y");
    const bool lua_ok =
        details.size() == 2 && x != details.end() && y != details.end() &&
        x->second.type == "ultimate" && x->second.has_max_level &&
        x->second.max_level == 3.0 && x->second.has_channel_time &&
        x->second.channel_time == 1.5 && x->second.behavior.size() == 2 &&
        y->second.type == "basic" && y->second.behavior.size() == 1 &&
        y->second.behavior[0] == "no_target";
    test.Check(lua_ok, "domain: Lua ability type/max_level/channel/behavior");
  }
  {
    using namespace fentanyl::codegen;
    const fs::path committed =
        cli.repo_root / "sdk" / "include" / "dota" / "generated";
    if (!PathIsFile(committed / "domain_ids.gen.hpp") ||
        !PathIsFile(committed / "game_database.gen.hpp")) {
      std::fprintf(stdout,
                   "[%s] SKIP domain parity: committed domain headers "
                   "missing\n",
                   kTool);
    } else {
      const PipelineRun run =
          RunOnce(cli.repo_root, cli.dump_dir, cli.vpk_dir, cli.vpk_cache);
      const VpkSnapshot snapshot = LoadVpkSnapshot(MakeLoadOptions(cli));
      DomainOptions options;
      options.repo_root = cli.repo_root;
      options.dump_dir = cli.dump_dir;
      options.lua_lib_dir = cli.lua_lib;
      options.wrapper_zip = cli.wrapper_zip;
      const DomainTables tables =
          BuildDomainTables(run.normalized, &snapshot, options);
      const DomainParity ids = CheckCommittedDomainIdParity(tables, committed);
      const DomainParity recipes =
          CheckCommittedRecipeParity(tables, committed);
      const DomainParity talents =
          CheckCommittedTalentParity(tables, committed);
      const DomainParity facets = CheckCommittedFacetParity(tables, committed);

      const auto parity_row = [](const char *label, const DomainParity &p) {
        return std::string(label) + " " + std::to_string(p.matched) + "/" +
               std::to_string(p.committed_rows) + " (emitted " +
               std::to_string(p.emitted_rows) + ", missing " +
               std::to_string(p.missing) + ", extra " +
               std::to_string(p.extra) + ", renamed " +
               std::to_string(p.renamed) + ")";
      };
      std::string detail = "source vdata=" + SourceOf(run.normalized, "vdata") +
                           ", " + parity_row("ids", ids) + ", " +
                           parity_row("recipes", recipes) + ", " +
                           parity_row("talents", talents) + ", " +
                           parity_row("facets", facets);
      for (const DomainParity *p : {&ids, &recipes, &talents, &facets}) {
        const std::size_t limit =
            p == &ids ? p->mismatches.size() : std::size_t{4};
        for (std::size_t i = 0; i < p->mismatches.size() && i < limit; ++i) {
          detail += " | " + p->mismatches[i];
        }
      }
      std::fprintf(stdout, "[%s] domain parity: %s\n", kTool, detail.c_str());

      // Hard invariant: every CANONICAL_* pin is present with its exact
      // enumerator and FNV(spelling). A missing or renamed pin fails here; it
      // is never just reported.
      std::size_t missing_pins = 0;
      std::string first_missing_pin;
      const auto require_row = [&missing_pins, &first_missing_pin](
                                   const DomainEnum &e, std::string_view ident,
                                   std::string_view raw) {
        const std::uint32_t hash = Fnv1a32(raw);
        for (const DomainRow &row : e.rows) {
          if (row.hash == hash && row.ident == ident) {
            return;
          }
        }
        if (missing_pins == 0) {
          first_missing_pin = std::string(ident) + " (" + std::string(raw) +
                              ") is missing from " + e.enum_name;
        }
        ++missing_pins;
      };
      for (const CanonicalSpecialKey &row : CanonicalSpecialKeys()) {
        require_row(tables.special_keys, row.ident, row.raw);
      }
      for (const CanonicalItem &row : CanonicalItems()) {
        require_row(tables.items, row.ident, row.iname);
      }
      for (const CanonicalAbility &row : CanonicalAbilities()) {
        require_row(tables.abilities, row.ident, row.raw);
      }
      for (const CanonicalHero &row : CanonicalHeroes()) {
        require_row(tables.heroes, row.ident, row.raw);
      }
      for (const CanonicalBuff &row : CanonicalBuffs()) {
        require_row(tables.buffs, row.ident, row.raw);
      }
      std::size_t canonical_total = 0;
      std::size_t unpinned_types = 0;
      for (const DomainRow &row : tables.special_keys.rows) {
        if (!row.canonical) {
          continue;
        }
        ++canonical_total;
        const char *type = CanonicalSpecialTypeFor(row.name);
        if (type != nullptr && row.special_type != type) {
          ++unpinned_types;
        }
      }
      test.Check(missing_pins == 0,
                 "domain: every canonical pin is present in the emitted enums",
                 first_missing_pin);
      test.Check(
          unpinned_types == 0,
          "domain: canonical SpecialKey rows carry the pinned value type",
          std::to_string(unpinned_types) + " of " +
              std::to_string(canonical_total) + " typed pin(s) drifted");

      // Hard invariant: an emitted id is exactly FNV-1a 32 of the spelling it
      // was derived from. Nothing in these artifacts is a hand-written hash.
      std::size_t hash_mismatches = 0;
      for (const DomainEnum *e :
           {&tables.special_keys, &tables.items, &tables.abilities,
            &tables.heroes, &tables.buffs, &tables.unit_classes, &tables.facets,
            &tables.talents}) {
        for (const DomainRow &row : e->rows) {
          if (row.hash != Fnv1a32(row.name)) {
            ++hash_mismatches;
          }
        }
      }
      test.Check(hash_mismatches == 0,
                 "domain: emitted ids are FNV(spelling) for every member");

      // Availability is per artifact: without a VPK/dump the script-derived
      // tables stay empty and the parity reason says so.
      const bool ids_available = ids.available && !tables.items.rows.empty();
      const bool recipes_available =
          recipes.available && !tables.recipes.empty();
      const bool talents_available =
          talents.available && !tables.hero_talents.empty();
      const bool facets_available =
          facets.available && !tables.hero_facets.empty();
      const auto source_is = [&tables](const char *key, const char *value) {
        const auto it = tables.sources.find(key);
        return it != tables.sources.end() && it->second == value;
      };
      const bool full_inputs = SourceOf(run.normalized, "vdata") == "vpk" &&
                               source_is("wrapper", "wrapper_zip") &&
                               source_is("lua", "lua");
      if (!ids_available || !recipes_available || !talents_available ||
          !facets_available) {
        std::fprintf(stdout,
                     "[%s] SKIP domain parity: pass --vpk-dir/--vpk-cache (or "
                     "--dump-dir) to derive the gameplay tables\n",
                     kTool);
        test.Check(ids.available && recipes.available,
                   "domain: committed headers are parseable", detail);
      } else if (full_inputs) {
        // Complete inputs (VPK scripts + wrapper snapshot + Lua dumps): the
        // emitted enums must equal the committed ones exactly - same counts,
        // same idents, no missing/extra/renamed row. This is the parity gate.
        const bool ok =
            missing_pins == 0 && hash_mismatches == 0 && ids.missing == 0 &&
            ids.extra == 0 && ids.renamed == 0 && recipes.missing == 0 &&
            recipes.extra == 0 && talents.missing == 0 && talents.extra == 0 &&
            facets.missing == 0 && facets.extra == 0;
        test.Check(ok,
                   "domain: committed-header parity (exact counts, no "
                   "renamed/missing rows)",
                   detail);
      } else {
        // Partial inputs: count drift is reported rather than failed, but
        // both sides must still overlap substantially and no hash may be
        // invented.
        const auto reasonable_overlap = [](const DomainParity &p) {
          return p.committed_rows == 0 || p.matched * 2 >= p.committed_rows;
        };
        const bool ok =
            ids.matched > 0 && recipes.matched > 0 && talents.matched > 0 &&
            facets.matched > 0 && reasonable_overlap(ids) &&
            reasonable_overlap(recipes) && reasonable_overlap(talents) &&
            reasonable_overlap(facets) && hash_mismatches == 0 &&
            missing_pins == 0;
        test.Check(ok,
                   "domain: committed-header drift report (counts/hashes/rows)",
                   detail);
      }

      // Game database: ItemSpec/AbilitySpec/HeroSpec/ThreatSpec rows derive
      // from the Lua dumps filtered through the domain enums; kLinkensPoppers
      // comes from the item behavior/team data. Recipes, talents and facets
      // reuse the resolved VPK-backed domain rows. All eight counts must equal
      // the committed header, and the seven struct layouts must match line for
      // line.
      const fs::path lua_dir = ResolveLuaLibDir(cli.repo_root, cli.lua_lib);
      const LuaGameDatabase lua_db = LoadLuaGameDatabase(lua_dir);
      const GameDatabaseTables game_db =
          BuildGameDatabaseTables(tables, lua_db);
      const GameDatabaseParity game_parity =
          CheckCommittedGameDatabaseParity(game_db, committed);
      std::string game_detail;
      if (!game_parity.available) {
        game_detail = game_parity.reason;
      } else {
        const auto count_row = [](const char *label, std::size_t emitted,
                                  std::size_t committed_size) {
          return std::string(label) + " " + std::to_string(emitted) + "/" +
                 std::to_string(committed_size);
        };
        game_detail = "lua=" + lua_db.source + ", " +
                      count_row("items", game_parity.emitted_items,
                                game_parity.committed_items) +
                      ", " +
                      count_row("abilities", game_parity.emitted_abilities,
                                game_parity.committed_abilities) +
                      ", " +
                      count_row("heroes", game_parity.emitted_heroes,
                                game_parity.committed_heroes) +
                      ", " +
                      count_row("threats", game_parity.emitted_threats,
                                game_parity.committed_threats) +
                      ", " +
                      count_row("poppers", game_parity.emitted_poppers,
                                game_parity.committed_poppers) +
                      ", " +
                      count_row("recipes", game_parity.emitted_recipes,
                                game_parity.committed_recipes) +
                      ", " +
                      count_row("talents", game_parity.emitted_talents,
                                game_parity.committed_talents) +
                      ", " +
                      count_row("facets", game_parity.emitted_facets,
                                game_parity.committed_facets) +
                      ", struct-mismatched-lines " +
                      std::to_string(game_parity.mismatched_struct_lines);
        for (std::size_t i = 0; i < game_parity.mismatches.size() && i < 4;
             ++i) {
          game_detail += " | " + game_parity.mismatches[i];
        }
      }
      std::fprintf(stdout, "[%s] game-database parity: %s\n", kTool,
                   game_detail.c_str());
      if (lua_db.source != "lua" || !game_parity.available) {
        std::fprintf(stdout,
                     "[%s] SKIP game-database parity: pass --lua-lib "
                     "(FENTANYL_LUA_LIB_DIR) with the gameplay dumps\n",
                     kTool);
      } else {
        const bool exact =
            game_parity.mismatched_struct_lines == 0 &&
            game_parity.emitted_items == game_parity.committed_items &&
            game_parity.emitted_abilities == game_parity.committed_abilities &&
            game_parity.emitted_heroes == game_parity.committed_heroes &&
            game_parity.emitted_threats == game_parity.committed_threats &&
            game_parity.emitted_poppers == game_parity.committed_poppers &&
            game_parity.emitted_recipes == game_parity.committed_recipes &&
            game_parity.emitted_talents == game_parity.committed_talents &&
            game_parity.emitted_facets == game_parity.committed_facets;
        const bool overlap =
            game_parity.committed_items == 0 ||
            (game_parity.emitted_items * 2 >= game_parity.committed_items &&
             game_parity.emitted_abilities * 2 >=
                 game_parity.committed_abilities &&
             game_parity.emitted_heroes * 2 >= game_parity.committed_heroes &&
             game_parity.emitted_threats * 2 >= game_parity.committed_threats &&
             // Composite recipe/talent/facet rows resolve from VPK vdata
             // only; in degraded mode (no VPK) emitted is 0 as "no
             // evidence", not drift. A zero-emitted column is vacuously
             // satisfied; a partially-resolved one still needs overlap.
             (game_parity.emitted_recipes == 0 ||
              game_parity.emitted_recipes * 2 >=
                  game_parity.committed_recipes) &&
             (game_parity.emitted_talents == 0 ||
              game_parity.emitted_talents * 2 >=
                  game_parity.committed_talents) &&
             (game_parity.emitted_facets == 0 ||
              game_parity.emitted_facets * 2 >= game_parity.committed_facets));
        test.Check(full_inputs ? exact : overlap,
                   full_inputs
                       ? "game-database: committed counts + struct parity"
                       : "game-database: committed count drift report",
                   game_detail);
      }

      // Class artifacts (items/abilities/buffs): counts, kId, base class and
      // per-class accessor rows. Formatting and the reference's deprecated
      // alias rows are deliberately outside this contract.
      const DomainClassParity item_classes =
          CheckCommittedItemParity(tables, committed);
      const DomainClassParity ability_classes =
          CheckCommittedAbilityParity(tables, committed);
      const DomainClassParity buff_structs =
          CheckCommittedBuffParity(tables, committed);
      const auto class_row = [](const char *label, const DomainClassParity &p) {
        return std::string(label) + " " + std::to_string(p.matched_classes) +
               "/" + std::to_string(p.committed_classes) +
               " classes (emitted " + std::to_string(p.emitted_classes) +
               ", missing " + std::to_string(p.missing_classes) + ", extra " +
               std::to_string(p.extra_classes) + ", ids " +
               std::to_string(p.id_mismatches) + ", bases " +
               std::to_string(p.base_mismatches) + ", rows " +
               std::to_string(p.matched_rows) + "/" +
               std::to_string(p.committed_rows) + ", row-missing " +
               std::to_string(p.missing_rows) + ", row-extra " +
               std::to_string(p.extra_rows) + ")";
      };
      std::string class_detail = class_row("items", item_classes) + ", " +
                                 class_row("abilities", ability_classes) +
                                 ", " + class_row("buffs", buff_structs);
      for (const DomainClassParity *p :
           {&item_classes, &ability_classes, &buff_structs}) {
        for (std::size_t i = 0; i < p->mismatches.size() && i < 4; ++i) {
          class_detail += " | " + p->mismatches[i];
        }
      }
      std::fprintf(stdout, "[%s] domain class parity: %s\n", kTool,
                   class_detail.c_str());
      const bool class_headers_available = item_classes.available &&
                                           ability_classes.available &&
                                           buff_structs.available;
      if (!class_headers_available) {
        std::fprintf(stdout,
                     "[%s] SKIP domain class parity: committed item/ability/"
                     "buff headers are not parseable\n",
                     kTool);
      } else {
        const auto class_overlap = [](const DomainClassParity &p) {
          return p.matched_classes > 0 && p.matched_rows > 0 &&
                 p.matched_classes * 2 >= p.committed_classes;
        };
        const bool exact =
            item_classes.missing_classes == 0 &&
            item_classes.extra_classes == 0 && item_classes.missing_rows == 0 &&
            item_classes.extra_rows == 0 &&
            ability_classes.missing_classes == 0 &&
            ability_classes.extra_classes == 0 &&
            ability_classes.missing_rows == 0 &&
            ability_classes.extra_rows == 0 &&
            buff_structs.missing_classes == 0 &&
            buff_structs.extra_classes == 0 && buff_structs.missing_rows == 0 &&
            buff_structs.extra_rows == 0;
        const bool ok = full_inputs
                            ? exact && item_classes.id_mismatches == 0 &&
                                  ability_classes.id_mismatches == 0 &&
                                  buff_structs.id_mismatches == 0 &&
                                  item_classes.base_mismatches == 0 &&
                                  ability_classes.base_mismatches == 0
                            : item_classes.matched_classes > 0 &&
                                  ability_classes.matched_classes > 0 &&
                                  buff_structs.matched_classes > 0 &&
                                  class_overlap(item_classes) &&
                                  class_overlap(ability_classes) &&
                                  class_overlap(buff_structs) &&
                                  item_classes.id_mismatches == 0 &&
                                  ability_classes.id_mismatches == 0 &&
                                  buff_structs.id_mismatches == 0;
        test.Check(ok,
                   full_inputs
                       ? "domain: class parity (exact classes/ids/bases/rows)"
                       : "domain: class parity drift report "
                         "(classes/ids/bases/rows)",
                   class_detail);
      }

      // Hero and unit/building classes: class set, ids, hero->ability getter
      // rows, rich-API rows, unit namespace placement and schema-field rows.
      const DomainClassParity hero_parity =
          CheckCommittedHeroParity(tables, committed);
      const DomainClassParity units_parity =
          CheckCommittedUnitsBuildingsParity(tables, committed);
      const auto table_count = [&tables](const char *key) -> long long {
        const auto it = tables.counts.find(key);
        return it == tables.counts.end() ? 0
                                         : static_cast<long long>(it->second);
      };
      std::string hero_detail =
          class_row("heroes", hero_parity) + " getters " +
          std::to_string(hero_parity.getter_rows) + ", rich-api " +
          std::to_string(hero_parity.rich_api_rows) + ", " +
          class_row("units-buildings", units_parity) +
          ", tables heroes=" + std::to_string(table_count("hero_classes")) +
          " rich=" + std::to_string(table_count("hero_rich")) +
          " thin=" + std::to_string(table_count("hero_thin")) +
          " getters=" + std::to_string(table_count("hero_ability_getters")) +
          " units=" + std::to_string(table_count("unit_structs")) +
          " unit-fields=" + std::to_string(table_count("unit_field_rows"));
      for (const DomainClassParity *p : {&hero_parity, &units_parity}) {
        for (std::size_t i = 0; i < p->mismatches.size() && i < 4; ++i) {
          hero_detail += " | " + p->mismatches[i];
        }
      }
      std::fprintf(stdout, "[%s] domain hero/unit parity: %s\n", kTool,
                   hero_detail.c_str());
      if (!hero_parity.available || !units_parity.available) {
        std::fprintf(stdout,
                     "[%s] SKIP domain hero/unit parity: committed hero or "
                     "unit headers are not parseable\n",
                     kTool);
      } else {
        const auto rows_exact = [](const DomainClassParity &p) {
          return p.missing_classes == 0 && p.extra_classes == 0 &&
                 p.missing_rows == 0 && p.extra_rows == 0 &&
                 p.id_mismatches == 0 && p.base_mismatches == 0;
        };
        const bool counts_exact =
            hero_parity.matched_classes == hero_parity.committed_classes &&
            units_parity.matched_classes == units_parity.committed_classes;
        const bool ok =
            full_inputs
                ? rows_exact(hero_parity) && rows_exact(units_parity) &&
                      units_parity.building_mismatches == 0 && counts_exact &&
                      table_count("hero_classes") == 132 &&
                      table_count("hero_rich") == 131 &&
                      table_count("hero_thin") == 1 &&
                      table_count("hero_ult_fallbacks") == 5 &&
                      static_cast<long long>(hero_parity.getter_rows) ==
                          table_count("hero_ability_getters") &&
                      table_count("unit_structs") == 111
                : hero_parity.matched_classes > 0 &&
                      units_parity.matched_classes > 0 &&
                      hero_parity.id_mismatches == 0 &&
                      units_parity.id_mismatches == 0;
        test.Check(ok,
                   full_inputs
                       ? "domain: hero/unit parity (classes/ids/getters/"
                         "rich-api/fields/namespaces)"
                       : "domain: hero/unit parity drift report",
                   hero_detail);
      }
    }
  }
}
