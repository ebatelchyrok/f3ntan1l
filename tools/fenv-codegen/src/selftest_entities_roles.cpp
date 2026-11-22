// fenv-codegen: Dota entity class census (--emit entities-roles) and its
// self-test.
//
// Module identity is the mandatory per-module rule: C_DOTA* is client.dll and
// CDOTA* is server.dll. The self-test cross-checks the classification against
// committed struct headers on every machine and prints SKIP for the live-dump
// comparison when no game dump exists.

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "discovery.hpp"
#include "emit_commands.hpp"
#include "fentanyl/codegen/emit_entities_roles.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

int CommandEmitEntitiesRoles(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(
        stderr,
        "[%s] ERROR: refusing to write the generated entities/roles registry "
        "under sdk/include (%s); pass --out-dir for a build artifact path\n",
        kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  diag.PrintTo(stderr, kTool);
  PrintReportWarnings(pipeline.report);
  const fentanyl::codegen::EntitiesRolesTables tables =
      fentanyl::codegen::BuildEntitiesRolesTables(pipeline.normalized);
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] entities-roles-skip: %s=%llu\n", kTool,
                   key.c_str(), static_cast<unsigned long long>(count));
    }
  }
  const auto count_of = [&tables](const char *key) -> unsigned long long {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end()
               ? 0ull
               : static_cast<unsigned long long>(it->second);
  };
  if (!fentanyl::codegen::EntitiesRolesTablesHaveEvidence(tables)) {
    std::fprintf(stderr,
                 "[%s] SKIP entities-roles: no C_DOTA*/CDOTA* class rows "
                 "(schema source '%s'); no artifact written\n",
                 kTool, tables.source.c_str());
    return kExitOk;
  }
  std::string error;
  if (!fentanyl::codegen::ValidateEntitiesRolesTables(tables, error)) {
    std::fprintf(stderr, "[%s] ERROR: entities/roles registry is invalid: %s\n",
                 kTool, error.c_str());
    return kExitFailure;
  }
  std::size_t bytes = 0;
  if (!fentanyl::codegen::WriteEntitiesRolesArtifact(tables, cli.out_dir, bytes,
                                                     error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::fprintf(
      stdout,
      "[%s] emit entities-roles: source=%s classes=%llu client=%llu "
      "server=%llu units=%llu items=%llu abilities=%llu "
      "modifiers=%llu buffs=%llu\n",
      kTool, tables.source.c_str(), count_of("entity_classes"),
      count_of("entity_client_classes"), count_of("entity_server_classes"),
      count_of("entity_unit_classes"), count_of("entity_item_classes"),
      count_of("entity_ability_classes"), count_of("entity_modifier_classes"),
      count_of("entity_buff_classes"));
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
               fentanyl::codegen::PathForLog(
                   cli.out_dir / fentanyl::codegen::kEntitiesRolesArtifactName)
                   .c_str(),
               bytes);
  return kExitOk;
}

namespace {

fs::path CommittedHeader(const fs::path &repo_root,
                         fentanyl::codegen::EntitySide side,
                         const std::string &name) {
  const fs::path root =
      repo_root / "third_party" / "internal-sdk" /
      (side == fentanyl::codegen::EntitySide::Client ? "client" : "server");
  if (side == fentanyl::codegen::EntitySide::Client) {
    return root / "structs" / (name + ".hpp");
  }
  return root / (name + ".hpp");
}

fs::path FindLiveDump(const Cli &cli) {
  const fs::path fenv_dump = FindFenvIrDumpDir(cli);
  if (!fenv_dump.empty()) {
    return fenv_dump;
  }
  return FindRepoDumpDir(cli.repo_root);
}

} // namespace

void SelfTestEntitiesRoles(TestState &test, const Cli &cli) {
  // 26. Entity census: synthetic class rows with the prefix rule, kind/role
  // tags, tamper rejection, an address-free artifact, committed-header parity
  // for a fixed sample, and a live-dump comparison that prints SKIP here.
  {
    using namespace fentanyl::codegen;
    DumpIR synthetic;
    synthetic.meta.sources["schema"] = "dump_json";
    const auto add_class = [&synthetic](const char *name, const char *module) {
      ClassIR row;
      row.name = name;
      row.module = module;
      row.size = 1176; // must never be emitted
      row.parent = "C_BaseEntity";
      synthetic.classes.push_back(row);
    };
    add_class("CDOTA_Unit_Hero_AntiMage", "server.dll");
    add_class("CDOTA_Modifier_Abaddon_BorrowedTime", "server.dll");
    add_class("CDOTA_Item_Aegis", "server.dll");
    add_class("CDOTA_Ability_AntiMage_ManaBreak", "server.dll");
    add_class("CDOTA_Buff_Item", "server.dll");
    add_class("C_DOTA_Unit_Hero_CrystalMaiden", "client.dll");
    add_class("C_DOTA_BaseNPC_Creep_Lane", "client.dll");
    add_class("C_DOTATeam", "client.dll");
    add_class("C_DOTA_PlayerResource", "client.dll");
    add_class("C_DOTA_DataNonSpectator", "client.dll");
    add_class("C_DotaTree", "client.dll"); // mixed case: outside the rule
    add_class("C_Foo", "client.dll");      // not a Dota class
    add_class("CDOTA_Unit_Hero_AntiMage", "server.dll"); // duplicate
    add_class("C_DOTATeam", "server.dll");   // module contradicts the prefix
    add_class("C_DOTA_PlayerResource", "");  // unstated -> duplicate row
    add_class("CDOTA_Thing", "engine2.dll"); // unexpected module

    const EntitiesRolesTables tables = BuildEntitiesRolesTables(synthetic);
    const auto count_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.counts.find(key);
      return it == tables.counts.end() ? 0 : it->second;
    };
    const auto skip_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.skips.find(key);
      return it == tables.skips.end() ? 0 : it->second;
    };

    test.Check(
        count_of("entity_classes") == 10 &&
            count_of("entity_client_classes") == 5 &&
            count_of("entity_server_classes") == 5 &&
            count_of("entity_unit_classes") == 3 &&
            count_of("entity_modifier_classes") == 1 &&
            count_of("entity_item_classes") == 1 &&
            count_of("entity_ability_classes") == 1 &&
            count_of("entity_buff_classes") == 1,
        "entities-roles: synthetic census counts and kind tags",
        "classes=" + std::to_string(count_of("entity_classes")) +
            " client=" + std::to_string(count_of("entity_client_classes")) +
            " server=" + std::to_string(count_of("entity_server_classes")));
    test.Check(skip_of("entity_duplicate_rows") == 2 &&
                   skip_of("entity_module_prefix_mismatch") == 1 &&
                   skip_of("entity_module_unexpected") == 1 &&
                   skip_of("entity_module_unstated") == 1,
               "entities-roles: module/duplicate violations are counted, not "
               "re-homed",
               "dups=" + std::to_string(skip_of("entity_duplicate_rows")) +
                   " mismatch=" +
                   std::to_string(skip_of("entity_module_prefix_mismatch")));

    const EntityClassRow *server_hero = FindEntityClass(
        tables, Fnv1a32(std::string_view{"CDOTA_Unit_Hero_AntiMage"}));
    const EntityClassRow *client_hero = FindEntityClass(
        tables, Fnv1a32(std::string_view{"C_DOTA_Unit_Hero_CrystalMaiden"}));
    const EntityClassRow *team =
        FindEntityClass(tables, Fnv1a32(std::string_view{"C_DOTATeam"}));
    const EntityClassRow *player_data = FindEntityClass(
        tables, Fnv1a32(std::string_view{"C_DOTA_DataNonSpectator"}));
    const EntityClassRow *creep = FindEntityClass(
        tables, Fnv1a32(std::string_view{"C_DOTA_BaseNPC_Creep_Lane"}));
    test.Check(server_hero != nullptr &&
                   server_hero->side == EntitySide::Server &&
                   server_hero->module == "server.dll" &&
                   server_hero->kind == EntityKind::Unit &&
                   server_hero->role == EntityRole::Hero,
               "entities-roles: CDOTA_Unit_Hero_* is a server unit/hero");
    test.Check(client_hero != nullptr &&
                   client_hero->side == EntitySide::Client &&
                   client_hero->module == "client.dll" &&
                   client_hero->role == EntityRole::Hero,
               "entities-roles: C_DOTA_Unit_Hero_* is a client unit/hero");
    test.Check(team != nullptr && team->kind == EntityKind::Team &&
                   team->role == EntityRole::Team,
               "entities-roles: C_DOTATeam is classified without an "
               "underscore");
    test.Check(player_data != nullptr &&
                   player_data->kind == EntityKind::PlayerData &&
                   player_data->role == EntityRole::PlayerData,
               "entities-roles: C_DOTA_DataNonSpectator is player-data");
    test.Check(creep != nullptr && creep->kind == EntityKind::Unit &&
                   creep->role == EntityRole::Creep,
               "entities-roles: BaseNPC_Creep is a unit/creep");
    test.Check(FindEntityClass(tables, Fnv1a32(std::string_view{"C_Foo"})) ==
                       nullptr &&
                   FindEntityClass(tables, Fnv1a32(std::string_view{
                                               "C_DotaTree"})) == nullptr,
               "entities-roles: non-rule classes never enter the census");
    test.Check(FindEntityClass(tables, 0xDEADBEEFu) == nullptr,
               "entities-roles: missing name hash returns null");

    std::string validation_error;
    test.Check(EntitiesRolesTablesHaveEvidence(tables) &&
                   ValidateEntitiesRolesTables(tables, validation_error),
               "entities-roles: synthetic census validates", validation_error);
    {
      EntitiesRolesTables tampered = tables;
      tampered.rows[0].name_hash ^= 1u;
      std::string error;
      test.Check(!ValidateEntitiesRolesTables(tampered, error),
                 "entities-roles: name_hash drift is rejected", error);
    }
    {
      EntitiesRolesTables tampered = tables;
      tampered.rows[0].side = tampered.rows[0].side == EntitySide::Client
                                  ? EntitySide::Server
                                  : EntitySide::Client;
      std::string error;
      test.Check(!ValidateEntitiesRolesTables(tampered, error),
                 "entities-roles: side/prefix disagreement is rejected", error);
    }
    {
      EntitiesRolesTables tampered = tables;
      tampered.rows[0].module = "server.dll";
      if (tampered.rows[0].side == EntitySide::Server) {
        tampered.rows[0].module = "client.dll";
      }
      std::string error;
      test.Check(!ValidateEntitiesRolesTables(tampered, error),
                 "entities-roles: module/side disagreement is rejected", error);
    }
    {
      EntitiesRolesTables tampered = tables;
      tampered.rows[0].role = EntityRole::Item;
      std::string error;
      test.Check(!ValidateEntitiesRolesTables(tampered, error),
                 "entities-roles: role/kind conflict is rejected", error);
    }
    {
      EntitiesRolesTables tampered = tables;
      if (tampered.rows.size() > 1) {
        std::swap(tampered.rows[0], tampered.rows[1]);
      }
      std::string error;
      const bool expect_reject = tampered.rows.size() > 1;
      test.Check(!expect_reject ||
                     !ValidateEntitiesRolesTables(tampered, error),
                 "entities-roles: unsorted rows are rejected", error);
    }
    {
      EntitiesRolesTables empty;
      std::string error;
      test.Check(!EntitiesRolesTablesHaveEvidence(empty) &&
                     !ValidateEntitiesRolesTables(empty, error) &&
                     !RenderEntitiesRoles(empty, error, error),
                 "entities-roles: empty input refuses to render");
    }

    std::string first_text;
    std::string second_text;
    std::string render_error;
    const bool rendered =
        RenderEntitiesRoles(tables, first_text, render_error) &&
        RenderEntitiesRoles(tables, second_text, render_error);
    const auto has = [&first_text](std::string_view needle) {
      return first_text.find(needle) != std::string::npos;
    };
    test.Check(rendered && first_text == second_text && !first_text.empty() &&
                   first_text.back() == '\n' &&
                   (first_text.size() < 2 ||
                    first_text[first_text.size() - 2] != '\n') &&
                   first_text.find('\r') == std::string::npos,
               "entities-roles: double-render byte-identical, LF, one trailing "
               "newline");
    test.Check(rendered && has("namespace dota::entities {") &&
                   has("inline constexpr std::uint32_t "
                       "kEntitiesRolesRegistryVersion = 1u;") &&
                   has("inline constexpr std::size_t kEntityClassCount = "
                       "10u;") &&
                   has("enum class EntitySide : std::uint8_t {") &&
                   has("enum class EntityKind : std::uint8_t {") &&
                   has("enum class EntityRole : std::uint8_t {") &&
                   has("struct EntityClassSpec {") &&
                   has("constexpr const EntityClassSpec* FindEntityClass(") &&
                   has("static_assert(EntityHashesMatchStrings(),") &&
                   has("static_assert(EntityModulesMatchSides(),") &&
                   has("static_assert(EntityRolesMatchKinds(),") &&
                   has("static_assert(EntityIdentitiesAreUnique(),"),
               "entities-roles: emitted header carries the census contract",
               render_error);
    test.Check(rendered &&
                   first_text.find("field_offset") == std::string::npos &&
                   first_text.find("0x180") == std::string::npos &&
                   first_text.find("+0x") == std::string::npos &&
                   first_text.find("1176") == std::string::npos,
               "entities-roles: no sizes, offsets, RVAs or addresses");

    // The prefix rule is cross-checked against the committed module tree:
    // every sample class must exist in exactly the side directory the rule
    // names. This runs on any checkout.
    {
      struct Sample {
        const char *name;
        EntitySide side;
      };
      constexpr Sample kSamples[] = {
          {"CDOTA_Unit_Hero_AntiMage", EntitySide::Server},
          {"CDOTA_Modifier_Abaddon_BorrowedTime", EntitySide::Server},
          {"CDOTA_Item_Aegis", EntitySide::Server},
          {"CDOTA_Ability_AntiMage_ManaBreak", EntitySide::Server},
          {"CDOTA_Buff_Item", EntitySide::Server},
          {"C_DOTA_Unit_Hero_CrystalMaiden", EntitySide::Client},
          {"C_DOTA_BaseNPC_Creep_Lane", EntitySide::Client},
          {"C_DOTATeam", EntitySide::Client},
          {"C_DOTA_PlayerResource", EntitySide::Client},
          {"C_DOTA_DataNonSpectator", EntitySide::Client},
      };
      std::uint64_t found = 0;
      for (const Sample &sample : kSamples) {
        if (PathIsFile(
                CommittedHeader(cli.repo_root, sample.side, sample.name))) {
          ++found;
        }
      }
      test.Check(found == sizeof(kSamples) / sizeof(kSamples[0]),
                 "entities-roles: committed module tree agrees with the "
                 "prefix rule",
                 "found=" + std::to_string(found) + "/" +
                     std::to_string(sizeof(kSamples) / sizeof(kSamples[0])));
    }

    // Live-dump parity against the committed module tree needs game inputs.
    const fs::path dump = FindLiveDump(cli);
    if (dump.empty()) {
      std::fprintf(stdout,
                   "[%s] SKIP entities-roles live parity: no game dump (pass "
                   "--dump-dir); live class rows not compared with the "
                   "committed headers\n",
                   kTool);
    } else {
      LoadOptions options;
      options.repo_root = cli.repo_root;
      options.dump_dir = dump;
      options.allow_env = false;
      DiagSink diag;
      const DumpIR live = LoadIr(options, diag);
      const EntitiesRolesTables live_tables = BuildEntitiesRolesTables(live);
      if (live_tables.rows.empty()) {
        std::fprintf(stdout,
                     "[%s] SKIP entities-roles live parity: %s carries no "
                     "Dota entity class rows\n",
                     kTool, PathForLog(dump).c_str());
      } else {
        std::uint64_t known = 0;
        std::uint64_t unknown = 0;
        for (const EntityClassRow &row : live_tables.rows) {
          if (PathIsFile(CommittedHeader(cli.repo_root, row.side, row.name))) {
            ++known;
          } else {
            ++unknown;
          }
        }
        std::fprintf(stdout,
                     "[%s] entities-roles live parity: rows=%zu "
                     "in_committed_tree=%llu outside=%llu\n",
                     kTool, live_tables.rows.size(),
                     static_cast<unsigned long long>(known),
                     static_cast<unsigned long long>(unknown));
        test.Check(known != 0,
                   "entities-roles: live class rows resolve in the committed "
                   "module tree");
      }
    }
  }
}
