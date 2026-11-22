// fenv-codegen: the --emit family router.
//
// Family lookup order is part of the CLI contract: schema families, event
// families, then the named emitters, then domain families, then the stub
// families that exit with kExitUnimplemented.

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
#include "fentanyl/codegen/emit_events.hpp"
#include "fentanyl/codegen/emit_schema.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "pipeline.hpp"

namespace {
constexpr std::string_view kEmitFamilies[] = {
    "schema", "netprops",   "globals", "interfaces", "vdata",  "events",
    "loc",    "domain-ids", "recipes", "talents",    "facets", "hud",
};

// BEGIN feat/cg-batch2 families (resources | script-ids | netmsgs).
//
// Kept in a separate list so the shared kEmitFamilies block stays untouched
// while parallel batches add their own families; the lead can fold these in.
constexpr std::string_view kRegistryEmitFamilies[] = {
    "resources",
    "script-ids",
    "netmsgs",
};
// END feat/cg-batch2 families.

bool IsKnownFamily(const std::string &family) {
  for (const std::string_view known : kEmitFamilies) {
    if (family == known) {
      return true;
    }
  }
  for (const std::string_view known : kRegistryEmitFamilies) {
    if (family == known) {
      return true;
    }
  }
  return false;
}

std::uint64_t FamilyRowCount(const DumpIR &ir, const std::string &family) {
  if (family == "schema") {
    return ir.modules.size();
  }
  if (family == "netprops") {
    return ir.netprops.size();
  }
  if (family == "globals") {
    return ir.globals.size();
  }
  if (family == "interfaces") {
    std::uint64_t total = 0;
    for (const auto &module : ir.modules) {
      total += module.interfaces.size();
    }
    return total;
  }
  if (family == "vdata") {
    return ir.vdata.size();
  }
  if (family == "events") {
    return ir.events.size();
  }
  if (family == "loc") {
    return ir.loc.size();
  }
  return 0;
}
} // namespace

int CommandEmit(const Cli &cli) {
  fentanyl::codegen::SchemaFamily schema_family =
      fentanyl::codegen::SchemaFamily::Fields;
  if (fentanyl::codegen::ParseSchemaFamily(cli.family, schema_family)) {
    return CommandEmitSchema(cli, schema_family);
  }
  fentanyl::codegen::EventFamily event_family =
      fentanyl::codegen::EventFamily::Events;
  if (fentanyl::codegen::ParseEventFamily(cli.family, event_family)) {
    return CommandEmitEvents(cli, event_family);
  }
  if (cli.family == "loc") {
    return CommandEmitLoc(cli);
  }
  if (cli.family == "ability-specials") {
    return CommandEmitAbilitySpecials(cli);
  }
  if (cli.family == "special-kinds") {
    return CommandEmitSpecialKinds(cli);
  }
  if (cli.family == "map") {
    return CommandEmitMap(cli);
  }
  if (cli.family == "game-database") {
    return CommandEmitGameDatabase(cli);
  }
  if (cli.family == "engine-interfaces") {
    return CommandEmitEngineInterfaces(cli);
  }
  if (cli.family == "hud") {
    return CommandEmitHud(cli);
  }
  if (cli.family == "netprops") {
    return CommandEmitNetprops(cli);
  }
  // BEGIN feat/cg-batch2 routing (resources | script-ids | netmsgs).
  if (cli.family == "resources") {
    return CommandEmitResources(cli);
  }
  if (cli.family == "script-ids") {
    return CommandEmitScriptIds(cli);
  }
  if (cli.family == "netmsgs") {
    return CommandEmitNetMsgs(cli);
  }
  // END feat/cg-batch2 routing.
  if (cli.family == "script-surface") {
    return CommandEmitScriptSurface(cli);
  }
  if (cli.family == "blob-surface") {
    return CommandEmitBlobSurface(cli);
  }
  if (cli.family == "globals") {
    return CommandEmitGlobals(cli);
  }
  if (cli.family == "players-teams") {
    return CommandEmitPlayersTeams(cli);
  }
  if (cli.family == "entities-roles") {
    return CommandEmitEntitiesRoles(cli);
  }
  if (cli.family == "schema-enums") {
    return CommandEmitSchemaEnums(cli);
  }
  if (cli.family == "protobuf-fields") {
    return CommandEmitProtobufFields(cli);
  }
  fentanyl::codegen::DomainFamily domain_family =
      fentanyl::codegen::DomainFamily::Ids;
  if (fentanyl::codegen::ParseDomainFamily(cli.family, domain_family)) {
    return CommandEmitDomain(cli, domain_family);
  }
  if (!IsKnownFamily(cli.family)) {
    std::fprintf(stderr, "[%s] ERROR: unknown emit family '%s'\n", kTool,
                 cli.family.c_str());
    PrintUsage(stderr);
    return kExitUsage;
  }
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  diag.PrintTo(stderr, kTool);
  PrintSummary(pipeline.normalized, stdout);
  PrintReportWarnings(pipeline.report);
  std::fprintf(stdout,
               "[%s] emit %s: %llu IR row(s) available; this foundation slice "
               "writes no generated headers (exit %d)\n",
               kTool, cli.family.c_str(),
               static_cast<unsigned long long>(
                   FamilyRowCount(pipeline.normalized, cli.family)),
               kExitUnimplemented);
  return kExitUnimplemented;
}
