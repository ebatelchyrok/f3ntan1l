// fenv-codegen — C++20 code-generation foundation for the Fentanyl SDK.
//
// Replaces the Python prototype (tools/fentanyl_codegen) as the production
// entry point for the IR -> manifest stage. It reads only existing inputs
// (schema dump JSON / project-dumper DumpIR, VPK or VPK snapshot, committed
// fallback headers) and writes only its own deterministic manifest. Generated
// SDK headers are intentionally out of scope for this slice: `--emit <family>`
// validates the family and reports what it would produce, then exits with the
// documented "unimplemented" status instead of writing partial artifacts.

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

#include "canonical_tables.hpp"
#include "diag.hpp"
#include "fentanyl/codegen/emit_ability_specials.hpp"
#include "fentanyl/codegen/emit_domain.hpp"
#include "fentanyl/codegen/emit_engine_interfaces.hpp"
#include "fentanyl/codegen/emit_events.hpp"
#include "fentanyl/codegen/emit_game_database.hpp"
#include "fentanyl/codegen/emit_hud.hpp"
#include "fentanyl/codegen/emit_loc.hpp"
#include "fentanyl/codegen/emit_manifest.hpp"
#include "fentanyl/codegen/emit_map.hpp"
#include "fentanyl/codegen/emit_netprops.hpp"
#include "fentanyl/codegen/emit_schema.hpp"
#include "fentanyl/codegen/emit_wire_ids.hpp"
#include "fentanyl/codegen/ir.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/json_io.hpp"
#include "fentanyl/codegen/normalize.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "lua_scan.hpp"

namespace {

using fentanyl::codegen::DumpIR;
using fentanyl::codegen::Json;
using fentanyl::codegen::LoadOptions;
using fentanyl::codegen::NormalizeReport;

constexpr char kTool[] = "fenv-codegen";
constexpr char kVersion[] = "0.4.0";

constexpr int kExitOk = 0;
constexpr int kExitFailure = 1;
constexpr int kExitUsage = 2;
constexpr int kExitUnimplemented = 3;

namespace fs = std::filesystem;

// ---------------------------------------------------------------------------
// CLI
// ---------------------------------------------------------------------------

enum class Action {
  None,
  Help,
  Version,
  SelfTest,
  EmitManifest,
  CheckDrift,
  Emit,
};

struct Cli {
  Action action = Action::None;
  fs::path repo_root;
  fs::path dump_dir;
  fs::path vpk_dir;
  fs::path vpk_cache;
  fs::path map_vpk;
  fs::path out;
  fs::path out_dir;
  fs::path manifest;
  fs::path golden;
  fs::path lua_lib;
  fs::path wrapper_zip;
  std::string family;
  bool allow_env = true;
  std::string error;
};

fs::path FindRepoRoot() {
  std::error_code error;
  const fs::path start = fs::current_path(error);
  if (error) {
    return {};
  }
  fs::path probe = start;
  for (;;) {
    if (fentanyl::codegen::PathIsFile(probe / "tools" / "fentanyl_codegen" /
                                      "PROTOTYPE.md")) {
      return probe;
    }
    const fs::path parent = probe.parent_path();
    if (parent.empty() || parent == probe) {
      break;
    }
    probe = parent;
  }
  return start;
}

bool SetAction(Cli &cli, Action action) {
  if (cli.action != Action::None) {
    cli.error = "only one action flag is allowed";
    return false;
  }
  cli.action = action;
  return true;
}

bool TakeValue(const std::string &argument, const std::string &name, int argc,
               char **argv, int &index, std::string &value) {
  const std::string prefix = name + "=";
  if (argument.rfind(prefix, 0) == 0) {
    value = argument.substr(prefix.size());
    return !value.empty();
  }
  if (argument == name) {
    if (index + 1 >= argc) {
      return false;
    }
    value = argv[++index];
    return true;
  }
  return false;
}

bool ParseCli(int argc, char **argv, Cli &cli) {
  for (int i = 1; i < argc; ++i) {
    const std::string argument = argv[i];
    std::string value;
    if (argument == "--help" || argument == "-h") {
      if (!SetAction(cli, Action::Help)) {
        return false;
      }
      continue;
    }
    if (argument == "--version") {
      if (!SetAction(cli, Action::Version)) {
        return false;
      }
      continue;
    }
    if (argument == "--self-test") {
      if (!SetAction(cli, Action::SelfTest)) {
        return false;
      }
      continue;
    }
    if (argument == "--emit-manifest") {
      if (!SetAction(cli, Action::EmitManifest)) {
        return false;
      }
      continue;
    }
    if (argument == "--check-drift") {
      if (!SetAction(cli, Action::CheckDrift)) {
        return false;
      }
      continue;
    }
    if (argument == "--no-env") {
      cli.allow_env = false;
      continue;
    }
    if (argument == "--allow-env") {
      cli.allow_env = true;
      continue;
    }
    if (TakeValue(argument, "--emit", argc, argv, i, value)) {
      if (!SetAction(cli, Action::Emit)) {
        return false;
      }
      cli.family = value;
      continue;
    }
    if (argument == "--emit") {
      cli.error = "--emit requires a family name";
      return false;
    }
    if (TakeValue(argument, "--repo-root", argc, argv, i, value)) {
      cli.repo_root = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--dump-dir", argc, argv, i, value)) {
      cli.dump_dir = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--vpk-dir", argc, argv, i, value)) {
      cli.vpk_dir = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--vpk-cache", argc, argv, i, value)) {
      cli.vpk_cache = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--map", argc, argv, i, value)) {
      cli.map_vpk = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--lua-lib", argc, argv, i, value)) {
      cli.lua_lib = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--wrapper-zip", argc, argv, i, value)) {
      cli.wrapper_zip = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--out", argc, argv, i, value)) {
      cli.out = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--out-dir", argc, argv, i, value)) {
      cli.out_dir = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--manifest", argc, argv, i, value)) {
      cli.manifest = fs::path(value);
      continue;
    }
    if (TakeValue(argument, "--golden", argc, argv, i, value)) {
      cli.golden = fs::path(value);
      continue;
    }
    cli.error = "unknown argument: " + argument;
    return false;
  }

  if (cli.action == Action::None) {
    cli.action = Action::Help;
  }
  if (cli.repo_root.empty()) {
    cli.repo_root = FindRepoRoot();
  }
  if (cli.out.empty()) {
    cli.out =
        cli.repo_root / "tools" / "fenv-codegen" / "build" / "manifest.json";
  }
  if (cli.out_dir.empty()) {
    cli.out_dir = cli.repo_root / "tools" / "fenv-codegen" / "build" / "out";
  }
  if (cli.manifest.empty()) {
    cli.manifest = cli.out;
  }
  if (cli.golden.empty()) {
    cli.golden = cli.repo_root / "tools" / "fentanyl_codegen" / "tests" /
                 "fixtures" / "golden";
  }
  if (cli.action == Action::Emit && cli.family.empty()) {
    cli.error = "--emit requires a family name";
    return false;
  }
  return true;
}

void PrintUsage(std::FILE *stream) {
  std::fprintf(
      stream,
      "usage: %s [options] <action>\n"
      "\n"
      "actions:\n"
      "  --self-test            golden-fixture semantics + determinism checks\n"
      "  --emit-manifest        load IR, normalize, write manifest v2\n"
      "  --check-drift          fail (exit 1) when the manifest drifted\n"
      "  --emit <family>        schema-fields|schema-arrays|schema-blobs|\n"
      "                         schema-strings|events|event-payloads|loc|\n"
      "                         domain-ids|recipes|talents|facets|items|\n"
      "                         abilities|buffs|heroes|units-buildings|\n"
      "                         ability-specials|special-kinds|map|hud|\n"
      "                         game-database|engine-interfaces|netprops\n"
      "                         write their registry header into --out-dir;\n"
      "                         the remaining families (schema|globals|\n"
      "                         interfaces|vdata) are stubs (exit 3)\n"
      "\n"
      "options:\n"
      "  --repo-root <dir>      repository root (default: discovered from "
      "cwd)\n"
      "  --dump-dir <dir>       schema dump directory (default: discover)\n"
      "  --vpk-dir <dir>        directory with pak01_dir.vpk\n"
      "  --vpk-cache <dir>      extracted VPK snapshot root\n"
      "  --map <path>           explicit maps/dota.vpk (default: --vpk-dir/"
      "maps/dota.vpk)\n"
      "  --lua-lib <dir>        Lua gameplay dump dir (item/ability/hero/"
      "threat data)\n"
      "  --wrapper-zip <path>   wrapper-master.zip snapshot (explicit path; "
      "missing = none)\n"
      "  --out <path>           manifest output (default: tools/fenv-codegen/"
      "build/manifest.json)\n"
      "  --out-dir <dir>        generated schema headers (default: tools/"
      "fenv-codegen/build/out)\n"
      "  --manifest <path>      baseline manifest for --check-drift\n"
      "  --golden <dir>         golden fixture root for --self-test\n"
      "  --no-env               ignore FENTANYL_* environment discovery\n"
      "  --help, --version\n",
      kTool);
}

// ---------------------------------------------------------------------------
// Pipeline helpers
// ---------------------------------------------------------------------------

struct PipelineResult {
  DumpIR normalized;
  NormalizeReport report;
};

LoadOptions MakeLoadOptions(const Cli &cli) {
  LoadOptions options;
  options.repo_root = cli.repo_root;
  options.dump_dir = cli.dump_dir;
  options.vpk_dir = cli.vpk_dir;
  options.vpk_cache = cli.vpk_cache;
  options.allow_env = cli.allow_env;
  return options;
}

PipelineResult RunPipeline(const Cli &cli, fentanyl::codegen::DiagSink &diag) {
  PipelineResult result;
  DumpIR ir = fentanyl::codegen::LoadIr(MakeLoadOptions(cli), diag);
  result.normalized =
      fentanyl::codegen::Normalize(std::move(ir), result.report);
  return result;
}

std::string SourceOf(const DumpIR &ir, const std::string &category) {
  const auto it = ir.meta.sources.find(category);
  return it == ir.meta.sources.end() ? "none" : it->second;
}

void PrintSummary(const DumpIR &ir, std::FILE *stream) {
  std::uint64_t fields = 0;
  std::uint64_t static_fields = 0;
  for (const auto &field : ir.fields) {
    if (field.is_static) {
      ++static_fields;
    } else {
      ++fields;
    }
  }
  std::fprintf(stream,
               "[%s] schema=%s id=0x%08x modules=%zu classes=%zu fields=%llu "
               "static=%llu enums=%zu globals=%zu netprops=%zu vdata=%zu "
               "events=%zu loc=%zu\n",
               kTool, SourceOf(ir, "schema").c_str(),
               static_cast<unsigned>(ir.meta.schema_dump_id), ir.modules.size(),
               ir.classes.size(), static_cast<unsigned long long>(fields),
               static_cast<unsigned long long>(static_fields), ir.enums.size(),
               ir.globals.size(), ir.netprops.size(), ir.vdata.size(),
               ir.events.size(), ir.loc.size());
  std::string sources;
  for (const auto &[key, value] : ir.meta.sources) {
    if (!sources.empty()) {
      sources.push_back(' ');
    }
    sources += key;
    sources.push_back('=');
    sources += value;
  }
  std::fprintf(stream, "[%s] sources: %s\n", kTool, sources.c_str());
}

void PrintReportWarnings(const NormalizeReport &report) {
  if (!report.collisions.empty()) {
    std::fprintf(stderr,
                 "[%s] WARN: %zu FNV-1a collision group(s); see manifest\n",
                 kTool, report.collisions.size());
  }
  for (const std::string &problem : report.problems) {
    std::fprintf(stderr, "[%s] WARN: %s\n", kTool, problem.c_str());
  }
}

bool RenderManifestOrReport(const DumpIR &ir, const NormalizeReport &report,
                            std::string &text) {
  const Json manifest = fentanyl::codegen::BuildManifest(ir, report);
  std::string error;
  if (!fentanyl::codegen::RenderManifest(manifest, text, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return false;
  }
  return true;
}

// ---------------------------------------------------------------------------
// Commands
// ---------------------------------------------------------------------------

int CommandEmitManifest(const Cli &cli) {
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  std::string text;
  if (!RenderManifestOrReport(pipeline.normalized, pipeline.report, text)) {
    return kExitFailure;
  }
  std::string error;
  if (!fentanyl::codegen::WriteFileBytes(cli.out, text, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  diag.PrintTo(stderr, kTool);
  PrintSummary(pipeline.normalized, stdout);
  PrintReportWarnings(pipeline.report);
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
               fentanyl::codegen::PathForLog(cli.out).c_str(), text.size());
  if (SourceOf(pipeline.normalized, "schema") == "none") {
    std::fprintf(stderr,
                 "[%s] WARN: no schema dump or committed manifest header; "
                 "manifest carries header/VPK-only data\n",
                 kTool);
  }
  return kExitOk;
}

int CommandCheckDrift(const Cli &cli) {
  std::string baseline_bytes;
  std::string error;
  if (!fentanyl::codegen::ReadFileBytes(cli.manifest, baseline_bytes, error)) {
    std::fprintf(stderr, "[%s] ERROR: cannot read baseline manifest %s\n",
                 kTool, fentanyl::codegen::PathForLog(cli.manifest).c_str());
    std::fprintf(stderr, "[%s] HINT: run `%s --emit-manifest --out <path>`\n",
                 kTool, kTool);
    return kExitFailure;
  }
  const std::string baseline =
      fentanyl::codegen::NormalizeNewlines(baseline_bytes);

  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  if (SourceOf(pipeline.normalized, "schema") == "none") {
    diag.PrintTo(stderr, kTool);
    std::fprintf(stderr,
                 "[%s] WARN: no schema source found; drift check skipped\n",
                 kTool);
    return kExitOk;
  }

  std::string text;
  if (!RenderManifestOrReport(pipeline.normalized, pipeline.report, text)) {
    return kExitFailure;
  }
  if (text == baseline) {
    diag.PrintTo(stderr, kTool);
    PrintSummary(pipeline.normalized, stdout);
    std::fprintf(stdout, "[%s] manifest OK: %s\n", kTool,
                 fentanyl::codegen::PathForLog(cli.manifest).c_str());
    return kExitOk;
  }

  Json expected;
  if (!fentanyl::codegen::ParseJson(baseline, expected)) {
    std::fprintf(stderr,
                 "[%s] DRIFT DETECTED: baseline is not valid JSON: %s\n", kTool,
                 fentanyl::codegen::PathForLog(cli.manifest).c_str());
    return kExitFailure;
  }
  const Json actual =
      fentanyl::codegen::BuildManifest(pipeline.normalized, pipeline.report);
  const auto diffs = fentanyl::codegen::DiffManifests(expected, actual);
  std::fprintf(stderr, "[%s] DRIFT DETECTED -- manifest differs from %s:\n",
               kTool, fentanyl::codegen::PathForLog(cli.manifest).c_str());
  for (const std::string &row : diffs) {
    std::fprintf(stderr, "  - %s\n", row.c_str());
  }
  std::fprintf(stderr,
               "[%s] ACTION: re-run `%s --emit-manifest` and review the diff "
               "before trusting generated artifacts.\n",
               kTool, kTool);
  return kExitFailure;
}

constexpr std::string_view kEmitFamilies[] = {
    "schema", "netprops",   "globals", "interfaces", "vdata",  "events",
    "loc",    "domain-ids", "recipes", "talents",    "facets", "hud",
};

bool IsKnownFamily(const std::string &family) {
  for (const std::string_view known : kEmitFamilies) {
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

std::string AsciiLower(std::string text) {
  for (char &c : text) {
    if (c >= 'A' && c <= 'Z') {
      c = static_cast<char>(c - 'A' + 'a');
    }
  }
  return text;
}

// Generated schema headers must never land in the shipped SDK tree.
// Both sides are resolved to absolute canonical paths first: a relative
// --repo-root must not be able to bypass the guard just because the out-dir is
// absolute (or vice versa).
bool IsUnderSdkInclude(const fs::path &repo_root, const fs::path &out_dir) {
  std::error_code error;
  const fs::path absolute_out = fs::weakly_canonical(out_dir, error);
  if (error) {
    return false;
  }
  std::error_code root_error;
  const fs::path absolute_root =
      fs::weakly_canonical(repo_root / "sdk" / "include", root_error);
  if (root_error) {
    return false;
  }
  const std::string root = AsciiLower(absolute_root.generic_string());
  const std::string target = AsciiLower(absolute_out.generic_string());
  if (target.size() < root.size() ||
      target.compare(0, root.size(), root) != 0) {
    return false;
  }
  return target.size() == root.size() || target[root.size()] == '/';
}

void PrintSchemaSkips(const fentanyl::codegen::SchemaTables &tables) {
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] schema-skip: %s=%lld\n", kTool, key.c_str(),
                   static_cast<long long>(count));
    }
  }
}

// A schema artifact built from zero rows is not a registry; it is a silent
// failure mode (no dump, unreadable dump, offline-only fenv IR). The emit
// command refuses instead of writing an empty-but-plausible header.
bool SchemaTablesAreEmpty(const fentanyl::codegen::SchemaTables &tables) {
  return tables.scalars.empty() && tables.arrays.empty() &&
         tables.blobs.empty() && tables.strings.empty();
}

long long SchemaRowsForFamily(const fentanyl::codegen::SchemaTables &tables,
                              fentanyl::codegen::SchemaFamily family) {
  const char *key = nullptr;
  switch (family) {
  case fentanyl::codegen::SchemaFamily::Fields:
    key = "schema_fields";
    break;
  case fentanyl::codegen::SchemaFamily::Arrays:
    key = "schema_arrays";
    break;
  case fentanyl::codegen::SchemaFamily::Blobs:
    key = "schema_blobs";
    break;
  case fentanyl::codegen::SchemaFamily::Strings:
    key = "schema_strings";
    break;
  }
  if (key == nullptr) {
    return 0;
  }
  const auto it = tables.counts.find(key);
  return it == tables.counts.end() ? 0 : static_cast<long long>(it->second);
}

int CommandEmitSchema(const Cli &cli, fentanyl::codegen::SchemaFamily family) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write generated schema headers under "
                 "sdk/include (%s); pass --out-dir for a build artifact path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  diag.PrintTo(stderr, kTool);
  PrintReportWarnings(pipeline.report);
  const fentanyl::codegen::SchemaTables tables =
      fentanyl::codegen::BuildSchemaTables(pipeline.normalized);
  PrintSchemaSkips(tables);
  if (SourceOf(pipeline.normalized, "schema") == "none") {
    std::fprintf(stderr,
                 "[%s] WARN: no schema dump or committed manifest header; "
                 "schema registries will be empty\n",
                 kTool);
  }
  if (SchemaTablesAreEmpty(tables)) {
    std::fprintf(stderr,
                 "[%s] ERROR: %s would be empty: no schema rows were derived "
                 "from the available inputs (schema source is '%s'); refusing "
                 "to write an empty registry\n",
                 kTool, cli.family.c_str(),
                 SourceOf(pipeline.normalized, "schema").c_str());
    return kExitFailure;
  }
  const long long requested_rows = SchemaRowsForFamily(tables, family);
  if (requested_rows == 0) {
    std::fprintf(stderr,
                 "[%s] WARN: %s has no rows for this input set; the artifact "
                 "will contain an empty table\n",
                 kTool, cli.family.c_str());
  }
  std::size_t bytes = 0;
  std::string error;
  if (!fentanyl::codegen::WriteSchemaArtifact(family, tables, cli.out_dir,
                                              bytes, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  const auto count_of = [&tables](const char *key) {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0LL : static_cast<long long>(it->second);
  };
  std::fprintf(stdout,
               "[%s] emit %s: fields=%lld arrays=%lld blobs=%lld strings=%lld "
               "enum_forwards=%lld\n",
               kTool, cli.family.c_str(), count_of("schema_fields"),
               count_of("schema_arrays"), count_of("schema_blobs"),
               count_of("schema_strings"), count_of("schema_enum_forwards"));
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
               fentanyl::codegen::PathForLog(
                   cli.out_dir / fentanyl::codegen::SchemaArtifactName(family))
                   .c_str(),
               bytes);
  return kExitOk;
}

void PrintEventSkips(const fentanyl::codegen::EventTables &tables) {
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] events-skip: %s=%lld\n", kTool, key.c_str(),
                   static_cast<long long>(count));
    }
  }
}

int CommandEmitEvents(const Cli &cli, fentanyl::codegen::EventFamily family) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write generated event headers under "
                 "sdk/include (%s); pass --out-dir for a build artifact path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  diag.PrintTo(stderr, kTool);
  PrintReportWarnings(pipeline.report);
  const fentanyl::codegen::EventTables tables =
      fentanyl::codegen::BuildEventTables(pipeline.normalized);
  PrintEventSkips(tables);
  const std::string events_source = SourceOf(pipeline.normalized, "events");
  if (events_source == "none" || pipeline.normalized.events.empty()) {
    std::fprintf(stderr,
                 "[%s] WARN: no gameevents VPK input and no committed header; "
                 "the event artifact will be empty\n",
                 kTool);
  }
  std::size_t bytes = 0;
  std::string error;
  if (!fentanyl::codegen::WriteEventArtifact(family, tables, cli.out_dir, bytes,
                                             error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  const auto count_of = [&tables](const char *key) {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0LL : static_cast<long long>(it->second);
  };
  std::fprintf(
      stdout, "[%s] emit %s: source=%s events=%lld keys=%lld key_slots=%lld\n",
      kTool, cli.family.c_str(), events_source.c_str(), count_of("events"),
      count_of("event_keys"), count_of("event_key_slots"));
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
               fentanyl::codegen::PathForLog(
                   cli.out_dir / fentanyl::codegen::EventArtifactName(family))
                   .c_str(),
               bytes);
  return kExitOk;
}

int CommandEmitLoc(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated localization "
                 "header under sdk/include (%s); pass --out-dir for a build "
                 "artifact path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  diag.PrintTo(stderr, kTool);
  PrintReportWarnings(pipeline.report);
  const fentanyl::codegen::VpkSnapshot snapshot =
      fentanyl::codegen::LoadVpkSnapshot(MakeLoadOptions(cli));
  const fentanyl::codegen::LocTable table =
      fentanyl::codegen::BuildLocTable(pipeline.normalized, &snapshot);
  for (const auto &[key, count] : table.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] loc-skip: %s=%lld\n", kTool, key.c_str(),
                   static_cast<long long>(count));
    }
  }
  if (table.rows.empty()) {
    std::fprintf(stderr,
                 "[%s] WARN: no localization/script inputs and no committed "
                 "loc header; the token artifact will be empty\n",
                 kTool);
  }
  std::size_t bytes = 0;
  std::string error;
  if (!fentanyl::codegen::WriteLocArtifact(table, cli.out_dir, bytes, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  const auto count_of = [&table](const char *key) {
    const auto it = table.counts.find(key);
    return it == table.counts.end() ? 0LL : static_cast<long long>(it->second);
  };
  std::fprintf(stdout,
               "[%s] emit loc: source=%s rebuilt=%s entries=%lld name=%lld "
               "description=%lld icon=%lld\n",
               kTool, table.source.c_str(), table.rebuilt ? "true" : "false",
               count_of("loc_entries"), count_of("loc_name"),
               count_of("loc_description"), count_of("loc_icon"));
  std::fprintf(
      stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
      fentanyl::codegen::PathForLog(cli.out_dir / "loc_tokens.gen.hpp").c_str(),
      bytes);
  return kExitOk;
}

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
  std::fprintf(stdout,
               "[%s] emit game-database: items=%lld abilities=%lld heroes=%lld "
               "threats=%lld poppers=%lld vdata=%s scripts=%s lua=%s\n",
               kTool, count_of("items"), count_of("abilities"),
               count_of("heroes"), count_of("threats"),
               count_of("linkens_poppers"), source_of("vdata").c_str(),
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

int CommandEmitAbilitySpecials(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated ability-specials "
                 "header under sdk/include (%s); pass --out-dir for a build "
                 "artifact path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  const fentanyl::codegen::VpkSnapshot snapshot =
      fentanyl::codegen::LoadVpkSnapshot(MakeLoadOptions(cli));
  const fentanyl::codegen::AbilitySpecialTables tables =
      fentanyl::codegen::BuildAbilitySpecialTables(snapshot);
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] ability-specials-skip: %s=%lld\n", kTool,
                   key.c_str(), static_cast<long long>(count));
    }
  }
  if (tables.rows.empty()) {
    std::fprintf(stderr,
                 "[%s] WARN: no VPK/VPK-snapshot AbilityValues input; the "
                 "ability specials table will be empty\n",
                 kTool);
  }
  std::size_t bytes = 0;
  std::string error;
  if (!fentanyl::codegen::WriteAbilitySpecialsArtifact(tables, cli.out_dir,
                                                       bytes, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::fprintf(
      stdout,
      "[%s] emit ability-specials: source=%s abilities=%zu rows=%zu "
      "floats=%zu talent=%zu scepter=%zu shard=%zu dynamic_skipped=%zu "
      "ambiguous_skipped=%zu\n",
      kTool, tables.source.c_str(), tables.abilities, tables.rows.size(),
      tables.pool.size(), tables.talent_rows, tables.scepter_rows,
      tables.shard_rows, tables.skipped_dynamic, tables.skipped_ambiguous);
  std::fprintf(
      stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
      fentanyl::codegen::PathForLog(cli.out_dir / "ability_specials.gen.hpp")
          .c_str(),
      bytes);
  return kExitOk;
}

int CommandEmitSpecialKinds(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated special-kinds "
                 "header under sdk/include (%s); pass --out-dir for a build "
                 "artifact path\n",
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
  // Cross-run authority, exactly like the reference's
  // load_prev_special_kinds(): a type already published by a generated header
  // survives a heuristic change. An absent file means "nothing pinned yet".
  std::map<std::uint32_t, std::string> prev;
  const fs::path prev_path = cli.out_dir / "special_kinds.gen.hpp";
  std::size_t prev_rows = 0;
  if (fentanyl::codegen::PathIsFile(prev_path)) {
    std::string text;
    std::string error;
    if (fentanyl::codegen::ReadTextFileUtf8(prev_path, text, error)) {
      prev_rows = fentanyl::codegen::ParseSpecialKindPins(text, prev);
    } else {
      std::fprintf(stderr, "[%s] WARN: cannot read previous %s: %s\n", kTool,
                   fentanyl::codegen::PathForLog(prev_path).c_str(),
                   error.c_str());
    }
  }
  const std::vector<fentanyl::codegen::SpecialKindTableRow> rows =
      fentanyl::codegen::BuildSpecialKindRows(tables, prev);
  std::size_t bytes = 0;
  std::string error;
  if (!fentanyl::codegen::WriteSpecialKindsArtifact(rows, cli.out_dir, bytes,
                                                    error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::map<std::string, std::size_t> histogram;
  for (const auto &row : rows) {
    ++histogram[row.kind];
  }
  std::string hist;
  for (const auto &[kind, count] : histogram) {
    if (!hist.empty()) {
      hist += " ";
    }
    hist += kind;
    hist += "=";
    hist += std::to_string(count);
  }
  std::fprintf(stdout,
               "[%s] emit special-kinds: special_keys=%zu pinned=%zu "
               "prev_pins=%zu\n",
               kTool, tables.special_keys.rows.size(), rows.size(), prev_rows);
  std::fprintf(stdout, "[%s] special-kinds histogram: %s\n", kTool,
               hist.c_str());
  std::fprintf(
      stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
      fentanyl::codegen::PathForLog(cli.out_dir / "special_kinds.gen.hpp")
          .c_str(),
      bytes);
  return kExitOk;
}

int CommandEmitMap(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated map-data header "
                 "under sdk/include (%s); pass --out-dir for a build artifact "
                 "path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fentanyl::codegen::MapOptions options;
  options.repo_root = cli.repo_root;
  options.vpk_dir = cli.vpk_dir;
  options.map_vpk = cli.map_vpk;
  options.vpk_cache = cli.vpk_cache;
  options.allow_env = cli.allow_env;
  const fentanyl::codegen::MapTables tables =
      fentanyl::codegen::BuildMapTables(options);
  for (const std::string &warning : tables.warnings) {
    std::fprintf(stderr, "[%s] WARN: %s\n", kTool, warning.c_str());
  }
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] map-skip: %s=%lld\n", kTool, key.c_str(),
                   static_cast<long long>(count));
    }
  }
  if (!tables.error.empty()) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, tables.error.c_str());
    return kExitFailure;
  }
  if (!tables.available) {
    // Same contract as the reference: a machine without the VPK leaves the
    // existing artifact untouched instead of writing an empty registry.
    std::fprintf(stderr,
                 "[%s] WARN: map data unavailable; leaving existing header "
                 "untouched\n",
                 kTool);
    return kExitOk;
  }
  std::size_t bytes = 0;
  std::string error;
  if (!fentanyl::codegen::WriteMapArtifact(tables, cli.out_dir, bytes, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  const auto count_of = [&tables](const char *key) {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0LL : static_cast<long long>(it->second);
  };
  std::fprintf(stdout,
               "[%s] emit map: source=%s wards=%lld runes=%lld camps=%lld "
               "waypoints=%lld objectives=%lld bound=%.1f entity_lumps=%zu\n",
               kTool, tables.source.c_str(), count_of("wards"),
               count_of("runes"), count_of("camps"), count_of("waypoints"),
               count_of("objectives"), tables.bound,
               tables.entity_lumps.size());
  std::fprintf(
      stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
      fentanyl::codegen::PathForLog(cli.out_dir / "map_data.gen.hpp").c_str(),
      bytes);
  return kExitOk;
}

int CommandEmitEngineInterfaces(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated engine interface "
                 "registry under sdk/include (%s); pass --out-dir for a build "
                 "artifact path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  std::string error;
  const fentanyl::codegen::EngineInterfaceRegistry registry =
      fentanyl::codegen::BuildEngineInterfaceRegistry(error);
  if (!error.empty()) {
    std::fprintf(stderr,
                 "[%s] ERROR: engine interface registry is invalid: %s\n",
                 kTool, error.c_str());
    return kExitFailure;
  }
  std::size_t callable = 0;
  std::size_t lookup_only = 0;
  std::size_t status_only = 0;
  std::size_t probes = 0;
  for (const auto &spec : registry.specs) {
    switch (spec.status) {
    case fentanyl::codegen::EngineCallStatus::Callable:
      ++callable;
      break;
    case fentanyl::codegen::EngineCallStatus::LookupOnly:
      ++lookup_only;
      break;
    case fentanyl::codegen::EngineCallStatus::StatusOnly:
      ++status_only;
      break;
    }
    if (spec.vt_probe) {
      ++probes;
    }
  }
  std::size_t bytes = 0;
  if (!fentanyl::codegen::WriteEngineInterfacesArtifact(registry, cli.out_dir,
                                                        bytes, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::fprintf(
      stdout,
      "[%s] emit engine-interfaces: registry=v%u source=%s "
      "descriptors=%zu/%zu callable=%zu lookup_only=%zu "
      "status_only=%zu vt_probes=%zu ladder=%zu\n",
      kTool,
      static_cast<unsigned>(fentanyl::codegen::kEngineInterfaceRegistryVersion),
      registry.source.c_str(), registry.specs.size(),
      fentanyl::codegen::kCommittedEngineInterfaceCount, callable, lookup_only,
      status_only, probes, fentanyl::codegen::kEngineInterfaceLadderSize);
  std::fprintf(
      stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
      fentanyl::codegen::PathForLog(
          cli.out_dir / fentanyl::codegen::kEngineInterfacesArtifactName)
          .c_str(),
      bytes);
  return kExitOk;
}

int CommandEmitHud(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated hud registry "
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
  const fentanyl::codegen::HudTables tables = fentanyl::codegen::BuildHudTables(
      pipeline.normalized, &snapshot.layout_files, snapshot.source);
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] hud-skip: %s=%llu\n", kTool, key.c_str(),
                   static_cast<unsigned long long>(count));
    }
  }
  const auto count_of = [&tables](const char *key) -> unsigned long long {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end()
               ? 0ull
               : static_cast<unsigned long long>(it->second);
  };
  if (!fentanyl::codegen::HudTablesHaveEvidence(tables)) {
    // No RTTI class and no layout path means there is nothing collected to
    // register. Panel-id pins alone are not emitted: that would be a
    // fabricated registry. Leave any existing artifact untouched.
    std::fprintf(stderr,
                 "[%s] SKIP hud: no CDOTA_HUD_* class and no "
                 "panorama/layout/* path (rtti source '%s', layout source "
                 "'%s'); no artifact written\n",
                 kTool, tables.rtti_source.c_str(),
                 tables.layout_source.c_str());
    return kExitOk;
  }
  std::string error;
  if (!fentanyl::codegen::ValidateHudTables(tables, error)) {
    std::fprintf(stderr, "[%s] ERROR: hud registry is invalid: %s\n", kTool,
                 error.c_str());
    return kExitFailure;
  }
  std::size_t bytes = 0;
  if (!fentanyl::codegen::WriteHudArtifact(tables, cli.out_dir, bytes, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::fprintf(stdout,
               "[%s] emit hud: rtti=%s layouts=%s classes=%llu "
               "panels_verified=%llu panels_unverified=%llu layouts=%llu\n",
               kTool, tables.rtti_source.c_str(), tables.layout_source.c_str(),
               count_of("hud_classes"), count_of("hud_panels_verified"),
               count_of("hud_panels_unverified"), count_of("hud_layouts"));
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
               fentanyl::codegen::PathForLog(
                   cli.out_dir / fentanyl::codegen::kHudArtifactName)
                   .c_str(),
               bytes);
  return kExitOk;
}
// Forward declaration: defined after FindFenvIrDumpDir; the wire-ID half of
// CommandEmitNetprops needs it before that point.
fs::path FindWireBlobDir(const Cli &cli);

int CommandEmitNetprops(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated netprop "
                 "registry under sdk/include (%s); pass --out-dir for a build "
                 "artifact path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  diag.PrintTo(stderr, kTool);
  PrintReportWarnings(pipeline.report);
  const fentanyl::codegen::NetpropTables tables =
      fentanyl::codegen::BuildNetpropTables(pipeline.normalized);
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] netprops-skip: %s=%llu\n", kTool, key.c_str(),
                   static_cast<unsigned long long>(count));
    }
  }

  // Wire-ID half: FileDescriptorProto blobs from engine2, parsed — never
  // addressed. A machine without blobs reports SKIP and leaves any existing
  // artifact untouched (exit 0 on the SKIP path, never a false PASS). This
  // half is independent of the serializer rows below: either, both or neither
  // may emit.
  {
    const fs::path wire_dir = FindWireBlobDir(cli);
    std::vector<fentanyl::codegen::WireBlob> blobs;
    std::string wire_error;
    if (!fentanyl::codegen::LoadWireBlobs(wire_dir, blobs, wire_error)) {
      std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, wire_error.c_str());
      return kExitFailure;
    }
    if (blobs.empty()) {
      std::fprintf(stderr,
                   "[%s] SKIP wire-ids: no FileDescriptorProto blobs in %s; "
                   "no artifact written\n",
                   kTool, fentanyl::codegen::PathForLog(wire_dir).c_str());
    } else {
      fentanyl::codegen::WireIdTables wire;
      if (!fentanyl::codegen::BuildWireIdTables(blobs, wire, wire_error)) {
        std::fprintf(stderr, "[%s] ERROR: wire id registry is invalid: %s\n",
                     kTool, wire_error.c_str());
        return kExitFailure;
      }
      if (!fentanyl::codegen::ValidateWireIdTables(wire, wire_error)) {
        std::fprintf(stderr, "[%s] ERROR: wire id registry is invalid: %s\n",
                     kTool, wire_error.c_str());
        return kExitFailure;
      }
      for (const auto &[key, count] : wire.skips) {
        if (count != 0) {
          std::fprintf(stderr, "[%s] wire-skip: %s=%llu\n", kTool, key.c_str(),
                       static_cast<unsigned long long>(count));
        }
      }
      std::size_t wire_bytes = 0;
      if (!fentanyl::codegen::WriteWireIdsArtifact(wire, cli.out_dir,
                                                   wire_bytes, wire_error)) {
        std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, wire_error.c_str());
        return kExitFailure;
      }
      const auto wire_count_of =
          [&wire](const char *key) -> unsigned long long {
        const auto it = wire.counts.find(key);
        return it == wire.counts.end()
                   ? 0ull
                   : static_cast<unsigned long long>(it->second);
      };
      std::fprintf(
          stdout,
          "[%s] emit wire-ids: rows=%llu domains=%llu clc=%llu net=%llu "
          "svc=%llu duplicates=%llu\n",
          kTool, wire_count_of("wire_id_rows"),
          wire_count_of("wire_id_domains"), wire_count_of("wire_id_clc"),
          wire_count_of("wire_id_net"), wire_count_of("wire_id_svc"),
          wire_count_of("wire_id_duplicate_rows"));
      std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
                   fentanyl::codegen::PathForLog(
                       cli.out_dir / fentanyl::codegen::kWireIdsArtifactName)
                       .c_str(),
                   wire_bytes);
    }
  }

  if (tables.rows.empty()) {
    // No live serializer rows means the registry cannot be built. Say SKIP
    // and leave any existing artifact untouched instead of writing an empty
    // table that would look like a successful emit.
    std::fprintf(stderr,
                 "[%s] SKIP netprops: no DumpIR serializer netprop rows "
                 "(schema source '%s'); no artifact written\n",
                 kTool, SourceOf(pipeline.normalized, "schema").c_str());
    return kExitOk;
  }
  std::string error;
  if (!fentanyl::codegen::ValidateNetpropTables(tables, error)) {
    std::fprintf(stderr, "[%s] ERROR: netprop registry is invalid: %s\n", kTool,
                 error.c_str());
    return kExitFailure;
  }
  std::size_t bytes = 0;
  if (!fentanyl::codegen::WriteNetpropsArtifact(tables, cli.out_dir, bytes,
                                                error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  const auto count_of = [&tables](const char *key) -> unsigned long long {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end()
               ? 0ull
               : static_cast<unsigned long long>(it->second);
  };
  std::fprintf(stdout,
               "[%s] emit netprops: rows=%llu classes=%llu field_keys=%llu "
               "encoders=%llu groups=%llu callbacks=%llu duplicates=%llu\n",
               kTool, count_of("netprop_rows"), count_of("netprop_classes"),
               count_of("netprop_field_keys"), count_of("netprop_encoders"),
               count_of("netprop_user_groups"),
               count_of("netprop_change_callbacks"),
               count_of("netprop_duplicate_rows"));
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
               fentanyl::codegen::PathForLog(
                   cli.out_dir / fentanyl::codegen::kNetpropsArtifactName)
                   .c_str(),
               bytes);
  return kExitOk;
}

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

// ---------------------------------------------------------------------------
// Self-test
// ---------------------------------------------------------------------------

struct TestState {
  int checks = 0;
  int failures = 0;

  void Check(bool ok, const std::string &name,
             const std::string &detail = std::string()) {
    ++checks;
    if (ok) {
      std::fprintf(stdout, "[%s] PASS %s\n", kTool, name.c_str());
      return;
    }
    ++failures;
    std::fprintf(stdout, "[%s] FAIL %s", kTool, name.c_str());
    if (!detail.empty()) {
      std::fprintf(stdout, " -- %s", detail.c_str());
    }
    std::fputc('\n', stdout);
  }
};

struct PipelineRun {
  bool ok = false;
  std::string error;
  DumpIR normalized;
  NormalizeReport report;
  Json manifest;
  std::string text;
};

PipelineRun RunOnce(const fs::path &repo_root, const fs::path &dump_dir,
                    const fs::path &vpk_dir, const fs::path &vpk_cache) {
  PipelineRun run;
  LoadOptions options;
  options.repo_root = repo_root;
  options.dump_dir = dump_dir;
  options.vpk_dir = vpk_dir;
  options.vpk_cache = vpk_cache;
  options.allow_env = false;
  fentanyl::codegen::DiagSink diag;
  DumpIR ir = fentanyl::codegen::LoadIr(options, diag);
  run.normalized = fentanyl::codegen::Normalize(std::move(ir), run.report);
  run.manifest = fentanyl::codegen::BuildManifest(run.normalized, run.report);
  run.ok = fentanyl::codegen::RenderManifest(run.manifest, run.text, run.error);
  return run;
}

bool ReadBaseline(const fs::path &path, std::string &out, std::string &error) {
  std::string bytes;
  if (!fentanyl::codegen::ReadFileBytes(path, bytes, error)) {
    return false;
  }
  out = fentanyl::codegen::NormalizeNewlines(bytes);
  return true;
}

bool JsonIsUnsigned(const Json &value, std::uint64_t expected) {
  if (value.is_number_unsigned()) {
    return value.get<std::uint64_t>() == expected;
  }
  if (value.is_number_integer()) {
    return value.get<std::int64_t>() >= 0 &&
           static_cast<std::uint64_t>(value.get<std::int64_t>()) == expected;
  }
  return false;
}

const Json &JsonField(const Json &object, std::string_view key) {
  static const Json kNull;
  if (!object.is_object()) {
    return kNull;
  }
  const auto it = object.find(std::string(key));
  return it == object.end() ? kNull : *it;
}

bool HasDiffRow(const std::vector<std::string> &diffs,
                std::string_view needle) {
  for (const std::string &row : diffs) {
    if (row.find(needle) != std::string::npos) {
      return true;
    }
  }
  return false;
}

// Newest repository dump that carries a dezlock `_all-modules.json` (the same
// shape the loader discovers). Empty when the machine has no dump, in which
// case the schema parity check is skipped instead of failing.
fs::path FindRepoDumpDir(const fs::path &repo_root) {
  const fs::path root = repo_root / "source2-dump" / "schema-dump";
  if (!fentanyl::codegen::PathIsDirectory(root)) {
    return {};
  }
  std::error_code error;
  fs::directory_iterator it(root, error);
  if (error) {
    return {};
  }
  const fs::directory_iterator end;
  fs::path best;
  fs::file_time_type best_time{};
  bool have_best = false;
  for (; it != end; it.increment(error)) {
    if (error) {
      break;
    }
    if (!fentanyl::codegen::PathIsFile(it->path() / "_all-modules.json")) {
      continue;
    }
    std::error_code time_error;
    const fs::file_time_type time = fs::last_write_time(it->path(), time_error);
    if (!have_best || (!time_error && time > best_time)) {
      best = it->path();
      best_time = time;
      have_best = true;
    }
  }
  return best;
}

// Dump directory with a project-dumper `fenv-ir.json`: the only source that
// can carry flattened-serializer netprop rows. Explicit --dump-dir wins, then
// the fenv-schema build output, then the newest schema-dump entry. Empty when
// none exists, in which case the live netprop check reports SKIP.
fs::path FindFenvIrDumpDir(const Cli &cli) {
  if (!cli.dump_dir.empty() &&
      fentanyl::codegen::PathIsFile(cli.dump_dir / "fenv-ir.json")) {
    return cli.dump_dir;
  }
  const fs::path build =
      cli.repo_root / "source2-dump" / "fenv-schema" / "build";
  if (fentanyl::codegen::PathIsFile(build / "fenv-ir.json")) {
    return build;
  }
  const fs::path root = cli.repo_root / "source2-dump" / "schema-dump";
  if (!fentanyl::codegen::PathIsDirectory(root)) {
    return {};
  }
  std::error_code error;
  fs::directory_iterator it(root, error);
  if (error) {
    return {};
  }
  const fs::directory_iterator end;
  fs::path best;
  fs::file_time_type best_time{};
  bool have_best = false;
  for (; it != end; it.increment(error)) {
    if (error) {
      break;
    }
    if (!fentanyl::codegen::PathIsFile(it->path() / "fenv-ir.json")) {
      continue;
    }
    std::error_code time_error;
    const fs::file_time_type time = fs::last_write_time(it->path(), time_error);
    if (!have_best || (!time_error && time > best_time)) {
      best = it->path();
      best_time = time;
      have_best = true;
    }
  }
  return best;
}

// Directory with raw FileDescriptorProto blobs (`wire/*.bin`, `*.fdpb`) —
// the only input that can carry wire message IDs. Explicit --dump-dir wins,
// then the fenv-schema build output, then the newest schema-dump entry.
// Empty when none exists, in which case the wire-ID check reports SKIP.
fs::path FindWireBlobDir(const Cli &cli) {
  if (!cli.dump_dir.empty() &&
      fentanyl::codegen::PathIsDirectory(cli.dump_dir / "wire")) {
    return cli.dump_dir / "wire";
  }
  const fs::path build =
      cli.repo_root / "source2-dump" / "fenv-schema" / "build" / "wire";
  if (fentanyl::codegen::PathIsDirectory(build)) {
    return build;
  }
  const fs::path dump = FindFenvIrDumpDir(cli);
  if (!dump.empty() && fentanyl::codegen::PathIsDirectory(dump / "wire")) {
    return dump / "wire";
  }
  if (!cli.dump_dir.empty()) {
    return cli.dump_dir / "wire";
  }
  if (!dump.empty()) {
    return dump / "wire";
  }
  return cli.repo_root / "source2-dump" / "fenv-schema" / "build" / "wire";
}

int RunSelfTest(const Cli &cli) {
  TestState test;
  using fentanyl::codegen::ClassifyType;
  using fentanyl::codegen::TypeKind;

  // 1. Hash contract.
  test.Check(fentanyl::codegen::kFnv1a32Empty == 0x811C9DC5u,
             "fnv1a32 empty-string vector");
  test.Check(fentanyl::codegen::kFnv1a32A == 0xE40C292Cu,
             "fnv1a32 \"a\" vector");

  // 2. Canonical types (same spellings as the prototype tests).
  const std::map<std::string, std::int32_t> enums = {{"EFoo", 4}};
  struct TypeCase {
    const char *spelling;
    TypeKind kind;
    const char *cpp;
    std::int32_t size;
  };
  const TypeCase type_cases[] = {
      {"int32", TypeKind::Primitive, "int32_t", 4},
      {"float32", TypeKind::Primitive, "float", 4},
      {"float64", TypeKind::Primitive, "double", 8},
      {"Vector", TypeKind::Rich, "Vec3", 12},
      {"Vector2D", TypeKind::Rich, "Vec2", 8},
      {"GameTick_t", TypeKind::Alias, "int32_t", 4},
      {"CHandle< C_Foo >", TypeKind::Handle, "Handle", 8},
      {"C_Foo*", TypeKind::Pointer, "uintptr_t", 8},
      {"bitfield:3", TypeKind::Bitfield, "", -1},
      {"EFoo", TypeKind::Enum, "int32_t", 4},
      {"char[16]", TypeKind::Array, "char[16]", 16},
      {"int32[4]", TypeKind::Array, "int32_t[4]", 16},
      {"CUtlVector< C_Foo >", TypeKind::Template, "", -1},
      {"", TypeKind::Empty, "", -1},
      {"SomeUnknown_t", TypeKind::Unknown, "", -1},
  };
  for (const TypeCase &entry : type_cases) {
    const auto type = ClassifyType(entry.spelling, enums);
    const std::string name = std::string("canonical type: ") + entry.spelling;
    const bool ok = type.kind == entry.kind && type.cpp == entry.cpp &&
                    type.size == entry.size;
    test.Check(ok, name,
               std::string("got kind=") +
                   fentanyl::codegen::ToString(type.kind) + " cpp='" +
                   type.cpp + "' size=" + std::to_string(type.size));
  }
  {
    const auto array = ClassifyType("char[16]", enums);
    test.Check(array.count == 16 && array.elements.size() == 1,
               "canonical type: char array element/count");
    const auto fixed = ClassifyType("int32[4]", enums);
    test.Check(fixed.count == 4 && !fixed.elements.empty() &&
                   fixed.elements.front().cpp == "int32_t",
               "canonical type: fixed array element type");
  }

  // 3. Deterministic JSON writer (Python json.dumps layout).
  {
    Json value = Json::object();
    value["k"] = std::string("a\"b\n\xC3\xA9");
    std::string rendered;
    std::string error;
    const bool ok = fentanyl::codegen::RenderJson(value, rendered, error);
    test.Check(ok && rendered == "{\n  \"k\": \"a\\\"b\\n\\u00e9\"\n}\n",
               "json writer: control/quote/non-ASCII escaping",
               rendered + error);
  }
  {
    Json value = Json::object();
    value["a"] = Json::array();
    value["b"] = Json::object();
    std::string rendered;
    std::string error;
    const bool ok = fentanyl::codegen::RenderJson(value, rendered, error);
    test.Check(ok && rendered == "{\n  \"a\": [],\n  \"b\": {}\n}\n",
               "json writer: empty containers", rendered + error);
  }
  {
    Json value = std::string("\xF0\x9F\x98\x80"); // U+1F600
    std::string rendered;
    std::string error;
    const bool ok = fentanyl::codegen::RenderJson(value, rendered, error);
    test.Check(ok && rendered == "\"\\ud83d\\ude00\"\n",
               "json writer: surrogate pair", rendered + error);
  }

  // 4. Golden fixture: byte-exact manifest + semantics.
  const fs::path golden = cli.golden;
  const PipelineRun first = RunOnce(
      golden, golden / "dump", golden / "missing-vpk", golden / "vpk_cache");
  test.Check(first.ok, "golden: pipeline renders", first.error);
  std::string expected_text;
  std::string read_error;
  const bool read_expected = ReadBaseline(golden / "expected" / "manifest.json",
                                          expected_text, read_error);
  test.Check(read_expected, "golden: expected manifest is readable",
             read_error);
  test.Check(read_expected && first.text == expected_text,
             "golden: manifest matches expected bytes");
  const PipelineRun second = RunOnce(
      golden, golden / "dump", golden / "missing-vpk", golden / "vpk_cache");
  test.Check(second.ok && first.text == second.text,
             "golden: double-run byte-identical");

  if (read_expected) {
    Json expected;
    test.Check(fentanyl::codegen::ParseJson(expected_text, expected),
               "golden: expected manifest parses");
    const Json &schema = JsonField(expected, "schema");
    test.Check(JsonIsUnsigned(JsonField(schema, "kSchemaDumpId"),
                              first.normalized.meta.schema_dump_id),
               "golden: schema fingerprint matches pinned id");
    test.Check(JsonField(schema, "kSchemaDumpIdHex").is_string() &&
                   JsonField(schema, "kSchemaDumpIdHex")
                           .get_ref<const std::string &>() == "0x9ddd2abc",
               "golden: schema fingerprint hex");
  }

  {
    const DumpIR &ir = first.normalized;
    const bool modules_ok = ir.modules.size() == 3 &&
                            ir.modules[0].name == "client.dll" &&
                            ir.modules[1].name == "engine2.dll" &&
                            ir.modules[2].name == "server.dll" &&
                            fentanyl::codegen::ToString(ir.modules[0].build) ==
                                std::string_view("client") &&
                            fentanyl::codegen::ToString(ir.modules[1].build) ==
                                std::string_view("external") &&
                            fentanyl::codegen::ToString(ir.modules[2].build) ==
                                std::string_view("server");
    test.Check(modules_ok, "golden: module order and build classification");
    std::uint64_t fields = 0;
    std::uint64_t static_fields = 0;
    for (const auto &field : ir.fields) {
      (field.is_static ? static_fields : fields) += 1;
    }
    test.Check(ir.classes.size() == 3 && fields == 9 && static_fields == 1 &&
                   ir.netprops.size() == 2,
               "golden: class/field/netprop counts");
    std::uint64_t event_keys = 0;
    for (const auto &event : ir.events) {
      event_keys += event.keys.size();
    }
    test.Check(ir.events.size() == 2 && event_keys == 3,
               "golden: event/key counts");
    test.Check(ir.loc.size() == 4, "golden: localization token count");
    std::map<std::string, std::uint64_t> vdata_by_table;
    for (const auto &entry : ir.vdata) {
      vdata_by_table[entry.table] += 1;
    }
    const bool vdata_ok =
        ir.vdata.size() == 7 && vdata_by_table["items"] == 2 &&
        vdata_by_table["abilities"] == 1 && vdata_by_table["heroes"] == 1 &&
        vdata_by_table["units"] == 1 && vdata_by_table["ability_ids"] == 2;
    test.Check(vdata_ok, "golden: VPK-cache gameplay tables");
    test.Check(SourceOf(ir, "schema") == "dump_json" &&
                   SourceOf(ir, "netprops") == "dump_json" &&
                   SourceOf(ir, "globals") == "dump_json" &&
                   SourceOf(ir, "interfaces") == "none" &&
                   SourceOf(ir, "vdata") == "cache" &&
                   SourceOf(ir, "events") == "vpk" &&
                   SourceOf(ir, "loc") == "vpk",
               "golden: source labels");
    const auto schema_skip = ir.meta.skips.find("interfaces_source_missing");
    const auto nested_skip = ir.meta.skips.find("vdata_nested_blocks_skipped");
    test.Check(
        ir.meta.skips.size() == 2 && schema_skip != ir.meta.skips.end() &&
            schema_skip->second == 1 && nested_skip != ir.meta.skips.end() &&
            nested_skip->second == 1,
        "golden: skip counters");
    test.Check(first.report.collisions.empty() && first.report.problems.empty(),
               "golden: no collisions or problems");
  }
  {
    // Drift explanation path: mutate a count and expect a readable row.
    Json tampered;
    const bool parsed = fentanyl::codegen::ParseJson(expected_text, tampered);
    if (parsed && tampered.contains("counts")) {
      tampered["counts"]["modules"] = 4;
    }
    const auto diffs =
        fentanyl::codegen::DiffManifests(tampered, first.manifest);
    test.Check(parsed && HasDiffRow(diffs, "counts.modules"),
               "golden: drift diff reports count changes");
  }

  // 5. Normalize semantics: exact duplicates dropped, hash collisions kept.
  {
    DumpIR synthetic;
    synthetic.meta.schema_dump_id = 1;
    synthetic.meta.total_classes = 2;
    fentanyl::codegen::FieldIR field;
    field.name = "x";
    field.hash = 5;
    field.module = "m";
    field.class_name = "C";
    field.type_name = "int32";
    fentanyl::codegen::ClassIR class_a;
    class_a.name = "C";
    class_a.hash = 1;
    class_a.module = "m";
    class_a.fields = {field, field};
    fentanyl::codegen::ClassIR class_b;
    class_b.name = "D";
    class_b.hash = 1;
    class_b.module = "m";
    fentanyl::codegen::ModuleIR module;
    module.name = "m";
    module.class_count = 2;
    module.classes = {class_a, class_b};
    synthetic.modules = {module};
    synthetic.classes = {class_a, class_b};
    synthetic.fields = {field, field};

    NormalizeReport report;
    DumpIR normalized =
        fentanyl::codegen::Normalize(std::move(synthetic), report);
    bool collision_ok = report.collisions.size() == 1;
    if (collision_ok) {
      const auto &collision = report.collisions.front();
      collision_ok = collision.kind == "class" && collision.hash == 1 &&
                     collision.names.size() == 2;
    }
    test.Check(collision_ok, "normalize: FNV collision reported, not dropped");
    test.Check(normalized.classes.size() == 2 && normalized.fields.size() == 1,
               "normalize: exact duplicates deduped");
    const auto duplicate = normalized.meta.skips.find("duplicate_fields");
    test.Check(duplicate != normalized.meta.skips.end() &&
                   duplicate->second == 1,
               "normalize: duplicate counter");
  }

  // 6. Missing sources degrade without failing.
  {
    const fs::path empty = golden / "no-such-repo";
    const PipelineRun run =
        RunOnce(empty, empty / "dump", empty / "missing-vpk", empty / "cache");
    test.Check(run.ok && run.normalized.modules.empty() &&
                   SourceOf(run.normalized, "schema") == "none" &&
                   run.manifest.contains("counts"),
               "degraded: missing sources produce an empty manifest");
  }

  // 7. Committed-header fallback path.
  {
    const fs::path fallback = golden.parent_path() / "fallback_repo";
    const PipelineRun run =
        RunOnce(fallback, fallback / "missing-dump", fallback / "missing-vpk",
                fallback / "missing-cache");
    const DumpIR &ir = run.normalized;
    test.Check(run.ok && SourceOf(ir, "schema") == "manifest_header" &&
                   SourceOf(ir, "netprops") == "netprops_header" &&
                   SourceOf(ir, "globals") == "globals_header" &&
                   SourceOf(ir, "events") == "host_header" &&
                   SourceOf(ir, "loc") == "loc_header" &&
                   SourceOf(ir, "vdata") == "none",
               "fallback: source labels");
    test.Check(ir.meta.schema_dump_id == 0x12345678u &&
                   ir.modules.size() == 3 && ir.classes.empty() &&
                   ir.globals.size() == 2 && ir.netprops.size() == 2 &&
                   ir.loc.size() == 2 && ir.events.size() == 1 &&
                   ir.events[0].name == "evt_one",
               "fallback: pinned id and row counts");
    const Json &counts = JsonField(run.manifest, "counts");
    const Json &modules = JsonField(run.manifest, "modules");
    const Json &module_zero =
        modules.is_array() && !modules.empty() ? modules.front() : Json();
    test.Check(
        JsonIsUnsigned(JsonField(counts, "fields"), 9) &&
            JsonField(JsonField(module_zero, "counts"), "fields").is_null() &&
            JsonField(JsonField(module_zero, "counts"), "vtables").is_null(),
        "fallback: unknown per-module detail rendered as null");
  }

  // 8. Schema registries: canonical mapping, fixture shapes, byte stability.
  {
    using fentanyl::codegen::BuildSchemaTables;
    using fentanyl::codegen::SchemaFamily;
    using fentanyl::codegen::SchemaTables;
    const SchemaTables tables = BuildSchemaTables(first.normalized);

    const auto count_of = [&tables](const char *key) -> long long {
      const auto it = tables.counts.find(key);
      return it == tables.counts.end() ? 0 : static_cast<long long>(it->second);
    };
    const auto skip_of = [&tables](const char *key) -> long long {
      const auto it = tables.skips.find(key);
      return it == tables.skips.end() ? 0 : static_cast<long long>(it->second);
    };
    const auto find_scalar = [&tables](std::string_view ident)
        -> const fentanyl::codegen::SchemaScalarField * {
      for (const auto &row : tables.scalars) {
        if (row.ident == ident) {
          return &row;
        }
      }
      return nullptr;
    };
    const auto find_array = [&tables](std::string_view name)
        -> const fentanyl::codegen::SchemaArrayField * {
      for (const auto &row : tables.arrays) {
        if (row.name == name) {
          return &row;
        }
      }
      return nullptr;
    };

    test.Check(
        count_of("schema_fields") == 7 && count_of("schema_arrays") == 1 &&
            count_of("schema_blobs") == 1 && count_of("schema_strings") == 1 &&
            count_of("schema_enum_forwards") == 1,
        "schema: fixture registry counts");
    test.Check(skip_of("schema_static_fields_skipped") == 1 &&
                   find_scalar("m_s_pInstance") == nullptr,
               "schema: static fields stay out of the instance registry");

    const auto *health = find_scalar("m_iHealth");
    test.Check(health != nullptr && health->hash == 0x084CDAD2u &&
                   health->value_type == "int32_t" && health->dump_size == 4,
               "schema: FNV-1a hash and int32 width");
    const auto *origin = find_scalar("m_vecOrigin");
    test.Check(origin != nullptr && origin->value_type == "WorldPos" &&
                   origin->dump_size == 12,
               "schema: Vector maps to WorldPos for scalar fields");
    const auto *owner = find_scalar("m_hOwner");
    test.Check(owner != nullptr && owner->value_type == "Handle" &&
                   owner->dump_size == 4 && owner->dump_size_assertable,
               "schema: CHandle keeps a 4-byte dump width");
    const auto *life = find_scalar("m_lifeState");
    test.Check(life != nullptr && life->is_enum &&
                   life->value_type == "int32_t" &&
                   life->raw_width == "int32_t" &&
                   life->raw_type == "dota::schema_enum::client::EFoo",
               "schema: enum field binds to its module namespace",
               life == nullptr ? std::string("missing") : life->raw_type);

    const auto *name_array = find_array("m_szName");
    test.Check(name_array != nullptr && name_array->element == "char" &&
                   name_array->count == 16 && name_array->stride == 1 &&
                   name_array->dump_bytes == 16 && name_array->is_char_array &&
                   !name_array->handle_wire,
               "schema: char[N] array shape");

    const auto blob = [&tables](std::string_view name)
        -> const fentanyl::codegen::SchemaBlobField * {
      for (const auto &row : tables.blobs) {
        if (row.name == name) {
          return &row;
        }
      }
      return nullptr;
    };
    const auto *items = blob("m_vecItems");
    test.Check(items != nullptr && items->kind == "UtlVector" &&
                   items->size == 24,
               "schema: CUtlVector blob kind and size");

    test.Check(
        tables.strings.size() == 1 && tables.strings[0].hash == 0x6750BACBu &&
            tables.strings[0].kind == "CharArray" &&
            tables.strings[0].capacity == 16 && tables.strings[0].in_line,
        "schema: inline char buffer is a CharArray string trait");

    bool stable = true;
    for (const SchemaFamily family :
         {SchemaFamily::Fields, SchemaFamily::Arrays, SchemaFamily::Blobs,
          SchemaFamily::Strings}) {
      std::string first_text;
      std::string second_text;
      std::string error;
      const bool ok =
          fentanyl::codegen::RenderSchema(family, tables, first_text, error) &&
          fentanyl::codegen::RenderSchema(family, tables, second_text, error);
      if (!ok || first_text != second_text || first_text.empty() ||
          first_text.back() != '\n') {
        stable = false;
      }
    }
    test.Check(stable, "schema: double-render byte-identical per family");

    std::string field_text;
    std::string error;
    const bool rendered = fentanyl::codegen::RenderSchema(
        SchemaFamily::Fields, tables, field_text, error);
    test.Check(rendered &&
                   field_text.find("enum class FieldId : uint32_t {") !=
                       std::string::npos &&
                   field_text.find("FieldTrait<FieldId::m_iHealth>") !=
                       std::string::npos &&
                   field_text.find("namespace dota::schema::blob {") !=
                       std::string::npos,
               "schema: fields artifact layout", error);

    test.Check(IsUnderSdkInclude(cli.repo_root,
                                 cli.repo_root / "sdk" / "include" / "dota") &&
                   !IsUnderSdkInclude(cli.repo_root, cli.repo_root / "tools" /
                                                         "fenv-codegen" /
                                                         "build" / "out"),
               "schema: out-dir guard keeps artifacts out of sdk/include");
    test.Check(
        !IsUnderSdkInclude(cli.repo_root, cli.repo_root / "sdk" / "include2") &&
            !IsUnderSdkInclude(cli.repo_root, cli.repo_root / "sdk"),
        "schema: out-dir guard compares whole path components");

    // A relative --repo-root must not bypass the guard: both sides are made
    // absolute and canonical before the prefix comparison.
    std::error_code cwd_error;
    const fs::path cwd = fs::current_path(cwd_error);
    std::error_code relative_error;
    const fs::path relative_root =
        cwd_error ? fs::path{}
                  : fs::relative(cli.repo_root, cwd, relative_error);
    bool relative_guard_ok = true; // not computable (different drive) = skip
    if (!cwd_error && !relative_error && !relative_root.empty()) {
      relative_guard_ok =
          IsUnderSdkInclude(relative_root,
                            cli.repo_root / "sdk" / "include" / "dota") &&
          IsUnderSdkInclude(relative_root, relative_root / "sdk" / "include") &&
          IsUnderSdkInclude(relative_root, relative_root / "tools" / ".." /
                                               "sdk" / "include" / "dota") &&
          !IsUnderSdkInclude(relative_root,
                             relative_root / "sdk" / "include2") &&
          !IsUnderSdkInclude(relative_root, cli.repo_root / "tools" /
                                                "fenv-codegen" / "build" /
                                                "out");
    }
    test.Check(relative_guard_ok,
               "schema: relative --repo-root cannot bypass the out-dir guard",
               relative_root.generic_string());

    // An empty schema source must be detectable so `--emit schema-*` refuses
    // to write an empty registry instead of succeeding silently.
    DumpIR empty_ir;
    test.Check(SchemaTablesAreEmpty(BuildSchemaTables(empty_ir)) &&
                   !SchemaTablesAreEmpty(tables),
               "schema: empty source is distinguishable from a real registry");
  }

  // 9. Parity against the committed registries (skipped without a dump).
  {
    using namespace fentanyl::codegen;
    fs::path dump = cli.dump_dir;
    if (dump.empty() || !PathIsFile(dump / "_all-modules.json")) {
      dump = FindRepoDumpDir(cli.repo_root);
    }
    const fs::path committed =
        cli.repo_root / "sdk" / "include" / "dota" / "generated";
    if (dump.empty() || !PathIsFile(dump / "_all-modules.json") ||
        !PathIsDirectory(committed)) {
      std::fprintf(stdout,
                   "[%s] SKIP schema parity: no schema dump with "
                   "_all-modules.json (pass --dump-dir)\n",
                   kTool);
    } else {
      LoadOptions options;
      options.repo_root = cli.repo_root;
      options.dump_dir = dump;
      options.allow_env = false;
      DiagSink diag;
      DumpIR ir = LoadIr(options, diag);
      NormalizeReport report;
      DumpIR normalized = Normalize(std::move(ir), report);
      const SchemaTables tables = BuildSchemaTables(normalized);
      const SchemaParity parity = CheckCommittedSchemaParity(tables, committed);

      const auto row = [](const char *label, const SchemaParityFamily &family) {
        return std::string(label) + " " + std::to_string(family.matched) + "/" +
               std::to_string(family.compared) + " (ambiguous " +
               std::to_string(family.ambiguous) + ", missing " +
               std::to_string(family.missing) + ", extra " +
               std::to_string(family.extra) + ", mismatched " +
               std::to_string(family.mismatched) + ")";
      };
      std::string detail;
      if (!parity.available) {
        detail = parity.reason;
      } else {
        detail = row("fields", parity.fields) + ", " +
                 row("arrays", parity.arrays) + ", " +
                 row("blobs", parity.blobs) + ", " +
                 row("strings", parity.strings);
        const SchemaParityFamily *families[] = {&parity.fields, &parity.arrays,
                                                &parity.blobs, &parity.strings};
        for (const SchemaParityFamily *family : families) {
          for (std::size_t i = 0; i < family->mismatches.size() && i < 2; ++i) {
            detail += " | " + family->mismatches[i];
          }
        }
      }
      // A `_all-modules.json` covers every dumped module, so its tables must
      // equal the committed registries: no value mismatch, no missing row, no
      // extra row. Overlap-only success (`matched == compared`) is not
      // enough.
      const bool complete = SourceOf(normalized, "schema") == "dump_json";
      const bool ok =
          parity.available && parity.Compared() > 0 &&
          parity.Matched() == parity.Compared() && parity.Mismatched() == 0 &&
          parity.fields.compared > 0 && parity.arrays.compared > 0 &&
          parity.blobs.compared > 0 && parity.strings.compared > 0 &&
          (!complete || (parity.Missing() == 0 && parity.Extra() == 0));
      if (parity.available) {
        std::fprintf(stdout, "[%s] schema parity: %s\n", kTool, detail.c_str());
      }
      test.Check(ok,
                 "schema: committed-header parity (count/hash/type/stride, "
                 "no missing/extra rows)",
                 detail);
    }
  }

  // 9b. Row-set accounting: overlap-only success is detectable. The golden
  // fixture is a three-class dump, so the committed registries must report
  // thousands of rows the emitted tables do not contain.
  {
    using namespace fentanyl::codegen;
    const fs::path committed =
        cli.repo_root / "sdk" / "include" / "dota" / "generated";
    if (!PathIsDirectory(committed)) {
      std::fprintf(stdout,
                   "[%s] SKIP schema row-set accounting: committed headers "
                   "missing\n",
                   kTool);
    } else {
      const SchemaTables tiny = BuildSchemaTables(first.normalized);
      const SchemaParity parity = CheckCommittedSchemaParity(tiny, committed);
      test.Check(parity.available && parity.Missing() > 0,
                 "schema: parity counts committed rows the dump does not cover",
                 "missing " + std::to_string(parity.Missing()) + ", extra " +
                     std::to_string(parity.Extra()));
    }
  }

  // 10. Game events: canonical mapping, fixture shapes, byte stability.
  {
    using namespace fentanyl::codegen;
    const EventTables tables = BuildEventTables(first.normalized);
    const auto count_of = [&tables](const char *key) -> long long {
      const auto it = tables.counts.find(key);
      return it == tables.counts.end() ? 0 : static_cast<long long>(it->second);
    };
    test.Check(count_of("events") == 2 && count_of("event_keys") == 3 &&
                   count_of("event_key_slots") == 3 && tables.fatal.empty(),
               "events: fixture counts");

    const auto find_event =
        [&tables](std::string_view ident) -> const EventEntry * {
      for (const EventEntry &event : tables.events) {
        if (event.ident == ident) {
          return &event;
        }
      }
      return nullptr;
    };
    const auto *kill = find_event("DotaPlayerKill");
    const auto *test_event = find_event("DotaTestEvent");
    bool key_shape_ok = kill != nullptr && kill->keys.size() == 2 &&
                        kill->keys[0].ident == "PlayerID" &&
                        kill->keys[0].type == EventKeyType::Short &&
                        kill->keys[1].ident == "Target" &&
                        kill->keys[1].type == EventKeyType::Short;
    if (key_shape_ok && test_event != nullptr) {
      key_shape_ok = test_event->keys.size() == 1 &&
                     test_event->keys[0].ident == "Flag" &&
                     test_event->keys[0].type == EventKeyType::Bool;
    } else {
      key_shape_ok = false;
    }
    test.Check(key_shape_ok, "events: fixture event/key/type rows");

    test.Check(ClassifyEventKeyType("int") == EventKeyType::Long &&
                   ClassifyEventKeyType("player_controller") ==
                       EventKeyType::Player &&
                   ClassifyEventKeyType("nonsense") == EventKeyType::None &&
                   ClassifyEventKeyType("uint64") == EventKeyType::UInt64,
               "events: key type map (int/player_controller/unknown)");

    bool stable = true;
    for (const EventFamily family :
         {EventFamily::Events, EventFamily::Payloads}) {
      std::string first_text;
      std::string second_text;
      std::string error;
      const bool rendered = RenderEvents(family, tables, first_text, error) &&
                            RenderEvents(family, tables, second_text, error);
      if (!rendered || first_text != second_text || first_text.empty() ||
          first_text.back() != '\n') {
        stable = false;
      }
    }
    test.Check(stable, "events: double-render byte-identical per family");

    std::string payload_text;
    std::string error;
    const bool payload_rendered =
        RenderEvents(EventFamily::Payloads, tables, payload_text, error);
    const auto payload_has = [&payload_text](std::string_view needle) {
      return payload_text.find(needle) != std::string::npos;
    };
    test.Check(
        payload_rendered && payload_has("namespace DotaPlayerKill {") &&
            payload_has(
                "template <> struct ViewFor<GameEventId::DotaTestEvent>") &&
            payload_has("template <GameEventId Id> using ViewOf = typename "
                        "ViewFor<Id>::Type;") &&
            payload_has("inline constexpr uint32_t kPayloadEventCount = 2u;") &&
            payload_has("inline constexpr uint32_t kPayloadKeySlotCount = 3u;"),
        "events: payload views cover every event (ViewFor/ViewOf)", error);
  }

  // 11. Game events: identifier contract (PascalCase + Python dedup order).
  {
    using namespace fentanyl::codegen;
    DumpIR synthetic;
    EventIR event;
    event.name = "a_b";
    event.hash = Fnv1a32(std::string_view("a_b"));
    event.keys = {{"1up", "byte"},
                  {"class", "long"},
                  {"valid", "short"},
                  {"x-y", "float"},
                  {"x_y", "uint64"}};
    synthetic.events.push_back(event);
    const EventTables tables = BuildEventTables(synthetic);
    bool idents_ok = tables.events.size() == 1 &&
                     tables.events[0].ident == "AB" &&
                     tables.key_idents.size() == 5;
    if (idents_ok) {
      const std::map<std::string, std::string> expected = {
          {"1up", "_1up"}, {"class", "Class"}, {"valid", "Valid"},
          {"x-y", "XY"},   {"x_y", "XY_2"},
      };
      for (std::size_t i = 0; i < tables.key_names.size(); ++i) {
        const auto it = expected.find(tables.key_names[i]);
        if (it == expected.end() || it->second != tables.key_idents[i]) {
          idents_ok = false;
        }
      }
    }
    test.Check(idents_ok,
               "events: PascalCase idents, leading digit and _2 dedup");

    std::string payload_text;
    std::string error;
    const bool rendered =
        RenderEvents(EventFamily::Payloads, tables, payload_text, error);
    test.Check(rendered && payload_text.find(
                               "fn::Option<int64_t> Valid_() const noexcept") !=
                               std::string::npos,
               "events: payload member guard suffixes Valid", error);

    DumpIR colliding;
    EventIR one;
    one.name = "evt_one";
    one.hash = 7;
    EventIR two;
    two.name = "evt_two";
    two.hash = 7;
    colliding.events = {one, two};
    const EventTables collision = BuildEventTables(colliding);
    std::string collision_text;
    test.Check(!collision.fatal.empty() &&
                   !RenderEvents(EventFamily::Events, collision, collision_text,
                                 error),
               "events: event-id collision refuses to emit");
  }

  // 12. Event/payload/loc parity against the committed headers.
  {
    using namespace fentanyl::codegen;
    const fs::path committed =
        cli.repo_root / "sdk" / "include" / "dota" / "generated";
    if (!PathIsFile(committed / "game_events.gen.hpp") ||
        !PathIsFile(committed / "game_event_payloads.gen.hpp")) {
      std::fprintf(stdout,
                   "[%s] SKIP event parity: committed event headers missing\n",
                   kTool);
    } else {
      const PipelineRun run =
          RunOnce(cli.repo_root, cli.dump_dir, cli.vpk_dir, cli.vpk_cache);
      const EventTables tables = BuildEventTables(run.normalized);
      const std::string source = SourceOf(run.normalized, "events");
      const EventParity events_parity =
          CheckCommittedEventParity(EventFamily::Events, tables, committed);
      const EventParity payload_parity =
          CheckCommittedEventParity(EventFamily::Payloads, tables, committed);

      std::string detail =
          "source=" + source + ", events " +
          std::to_string(events_parity.emitted_events) + "/" +
          std::to_string(events_parity.committed_events) + ", keys " +
          std::to_string(events_parity.emitted_keys) + "/" +
          std::to_string(events_parity.committed_keys) + ", slots " +
          std::to_string(events_parity.emitted_slots) + "/" +
          std::to_string(events_parity.committed_slots) +
          ", mismatched lines " +
          std::to_string(events_parity.mismatched_lines) + "+" +
          std::to_string(payload_parity.mismatched_lines);
      for (std::size_t i = 0; i < events_parity.mismatches.size() && i < 2;
           ++i) {
        detail += " | " + events_parity.mismatches[i];
      }
      for (std::size_t i = 0; i < payload_parity.mismatches.size() && i < 2;
           ++i) {
        detail += " | " + payload_parity.mismatches[i];
      }
      // The rendered artifacts are compared line for line regardless of where
      // the input came from: any mismatched line (or count drift, which
      // changes the line set) is a parity failure, not just a report.
      const bool ok =
          events_parity.available && payload_parity.available &&
          tables.fatal.empty() && events_parity.emitted_events > 0 &&
          events_parity.mismatched_lines == 0 &&
          payload_parity.mismatched_lines == 0 &&
          events_parity.emitted_events == events_parity.committed_events &&
          events_parity.emitted_keys == events_parity.committed_keys &&
          events_parity.emitted_slots == events_parity.committed_slots;
      if (events_parity.available) {
        std::fprintf(stdout, "[%s] event parity: %s\n", kTool, detail.c_str());
      }
      test.Check(ok, "events: committed-header parity (ids/keys/types/views)",
                 detail);
    }

    if (!PathIsFile(committed / "loc_tokens.gen.hpp")) {
      std::fprintf(stdout,
                   "[%s] SKIP loc parity: committed loc header missing\n",
                   kTool);
    } else {
      LoadOptions options;
      options.repo_root = cli.repo_root;
      options.dump_dir = cli.dump_dir;
      options.vpk_dir = cli.vpk_dir;
      options.vpk_cache = cli.vpk_cache;
      options.allow_env = false;
      const VpkSnapshot snapshot = LoadVpkSnapshot(options);
      const PipelineRun run =
          RunOnce(cli.repo_root, cli.dump_dir, cli.vpk_dir, cli.vpk_cache);
      const LocTable table = BuildLocTable(run.normalized, &snapshot);
      const LocParity parity = CheckCommittedLocParity(table, committed);
      std::string detail =
          "source=" + table.source + ", rebuilt=" +
          (table.rebuilt ? std::string("true") : std::string("false")) +
          ", rows " + std::to_string(parity.emitted_rows) + "/" +
          std::to_string(parity.committed_rows) + ", missing " +
          std::to_string(parity.missing_rows) + ", extra " +
          std::to_string(parity.extra_rows) + ", mismatched lines " +
          std::to_string(parity.mismatched_lines);
      for (std::size_t i = 0; i < parity.mismatches.size() && i < 3; ++i) {
        detail += " | " + parity.mismatches[i];
      }
      if (parity.available) {
        std::fprintf(stdout, "[%s] loc parity: %s\n", kTool, detail.c_str());
      }
      // A rebuilt table is compared line for line, exactly like the committed
      // fallback: a token/internal-hash/kind drift is a real parity failure,
      // not a count to report and ignore.
      const bool ok = parity.available && parity.reason.empty() &&
                      parity.mismatched_lines == 0 && parity.emitted_rows > 0 &&
                      parity.emitted_rows == parity.committed_rows &&
                      parity.missing_rows == 0 && parity.extra_rows == 0;
      test.Check(ok, "loc: committed-header parity (token/internal/kind)",
                 detail);
    }
  }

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
        first_text.back() == '\n' &&
        first_text.find("inline constexpr std::array<ItemSpec, 1> kItems") !=
            std::string::npos &&
        first_text.find("constexpr const ItemSpec* FindItem(ItemId id)") !=
            std::string::npos;
    test.Check(stable, "game-database: double-render byte-identical",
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
      // comes from the item behavior/team data. Counts must equal the
      // committed header, and the four struct layouts must match line for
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
            game_parity.emitted_poppers == game_parity.committed_poppers;
        const bool overlap =
            game_parity.committed_items == 0 ||
            (game_parity.emitted_items * 2 >= game_parity.committed_items &&
             game_parity.emitted_abilities * 2 >=
                 game_parity.committed_abilities &&
             game_parity.emitted_heroes * 2 >= game_parity.committed_heroes &&
             game_parity.emitted_threats * 2 >= game_parity.committed_threats);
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

  // 16. AbilityValues table + SpecialKey value-type table.
  {
    using namespace fentanyl::codegen;
    // Python repr() contract: the emitted literals must be byte-identical to
    // the reference's `repr()` + `f` spelling (fixed notation for a decimal
    // point in (-4, 16], `.0` for integral values).
    struct ReprCase {
      double value;
      const char *repr;
      const char *literal;
    };
    const ReprCase repr_cases[] = {
        {300.0, "300.0", "300.0f"},
        {5.5, "5.5", "5.5f"},
        {0.25, "0.25", "0.25f"},
        {0.0, "0.0", "0.0f"},
        {-1.0, "-1.0", "-1.0f"},
        {1200.0, "1200.0", "1200.0f"},
        {1.7999999999999998, "1.7999999999999998", "1.7999999999999998f"},
        {0.0001, "0.0001", "0.0001f"},
        {0.00001, "1e-05", "1e-05f"},
        {1e15, "1000000000000000.0", "1000000000000000.0f"},
        {1e16, "1e+16", "1e+16f"},
    };
    std::size_t repr_mismatches = 0;
    std::string repr_detail;
    for (const ReprCase &entry : repr_cases) {
      const std::string repr = PythonFloatRepr(entry.value);
      const std::string literal = CppFloatLiteral(entry.value);
      if (repr == entry.repr && literal == entry.literal) {
        continue;
      }
      if (repr_mismatches == 0) {
        repr_detail = std::string("value ") + std::to_string(entry.value) +
                      ": repr `" + repr + "` (want `" + entry.repr +
                      "`), literal `" + literal + "` (want `" + entry.literal +
                      "`)";
      }
      ++repr_mismatches;
    }
    test.Check(repr_mismatches == 0,
               "ability-specials: float literals match Python repr()",
               repr_detail);

    // One synthetic items.txt exercising every branch of the reference's
    // AbilityValues parser: base runs, scalar n=1, flag-only n=0, talent /
    // scepter / shard delta forms, facet gating and the three skip paths.
    const char *const kItemsFixture =
        "\"items\"\n"
        "{\n"
        "    \"item_fixture\"\n"
        "    {\n"
        "        \"AbilityValues\"\n"
        "        {\n"
        "            \"damage\"     \"10 20 30\"\n"
        "            \"duration\"   \"2.5\"\n"
        "            \"flag_only\"  \"1\"\n"
        "            \"flag_zero\"  \"0\"\n"
        "            \"weird\"     \"1f\"\n"
        "            \"dyn\"\n"
        "            {\n"
        "                \"value\" \"1\"\n"
        "                \"dynamic_value\" \"1\"\n"
        "            }\n"
        "            \"with_talent\"\n"
        "            {\n"
        "                \"value\" \"100\"\n"
        "                \"special_bonus_unique_x\" \"+50\"\n"
        "            }\n"
        "            \"with_pct\"\n"
        "            {\n"
        "                \"value\" \"200\"\n"
        "                \"special_bonus_scepter\" \"+25%\"\n"
        "            }\n"
        "            \"with_shard\"\n"
        "            {\n"
        "                \"value\" \"300 400\"\n"
        "                \"special_bonus_shard\" \"=500\"\n"
        "            }\n"
        "            \"facet_only\"\n"
        "            {\n"
        "                \"value\" \"5\"\n"
        "                \"special_bonus_facet_x\" \"+1\"\n"
        "            }\n"
        "            \"ambiguous\"\n"
        "            {\n"
        "                \"value\" \"5\"\n"
        "                \"special_bonus_unique_a\" \"+1\"\n"
        "                \"special_bonus_unique_b\" \"+2\"\n"
        "            }\n"
        "            \"delta_only\"\n"
        "            {\n"
        "                \"special_bonus_unique_y\" \"x2\"\n"
        "            }\n"
        "        }\n"
        "    }\n"
        "}\n";
    VpkSnapshot fixture;
    fixture.source = "vpk";
    fixture.texts["scripts/npc/items.txt"] = kItemsFixture;
    const AbilitySpecialTables fixture_tables =
        BuildAbilitySpecialTables(fixture);
    const AbilitySpecialTables fixture_tables_again =
        BuildAbilitySpecialTables(fixture);

    std::size_t sorted_violations = 0;
    for (std::size_t i = 1; i < fixture_tables.rows.size(); ++i) {
      const AbilitySpecialTableRow &prev = fixture_tables.rows[i - 1];
      const AbilitySpecialTableRow &cur = fixture_tables.rows[i];
      if (cur.ability_hash < prev.ability_hash ||
          (cur.ability_hash == prev.ability_hash &&
           cur.key_hash <= prev.key_hash)) {
        ++sorted_violations;
      }
    }
    test.Check(
        fixture_tables.rows.size() == 9 && fixture_tables.pool.size() == 15 &&
            fixture_tables.abilities == 1 && fixture_tables.talent_rows == 2 &&
            fixture_tables.scepter_rows == 1 &&
            fixture_tables.shard_rows == 1 &&
            fixture_tables.skipped_dynamic == 2 &&
            fixture_tables.skipped_ambiguous == 1,
        "ability-specials: fixture row/pool/skip accounting",
        "rows=" + std::to_string(fixture_tables.rows.size()) +
            " pool=" + std::to_string(fixture_tables.pool.size()) +
            " abilities=" + std::to_string(fixture_tables.abilities) +
            " talent=" + std::to_string(fixture_tables.talent_rows) +
            " scepter=" + std::to_string(fixture_tables.scepter_rows) +
            " shard=" + std::to_string(fixture_tables.shard_rows) +
            " dynamic=" + std::to_string(fixture_tables.skipped_dynamic) +
            " ambiguous=" + std::to_string(fixture_tables.skipped_ambiguous));
    test.Check(sorted_violations == 0,
               "ability-specials: rows are sorted by (ability, key) hash",
               std::to_string(sorted_violations) + " ordering violation(s)");

    const std::uint32_t fixture_ability = Fnv1a32("item_fixture");
    const auto find_row = [&fixture_tables, fixture_ability](const char *key) {
      const std::uint32_t key_hash = Fnv1a32(key);
      for (const AbilitySpecialTableRow &row : fixture_tables.rows) {
        if (row.ability_hash == fixture_ability && row.key_hash == key_hash) {
          return row;
        }
      }
      return AbilitySpecialTableRow{};
    };
    const auto run_values =
        [&fixture_tables](const AbilitySpecialPoolSpan &span) {
          std::vector<double> values;
          for (std::uint32_t i = 0; i < span.count; ++i) {
            values.push_back(fixture_tables.pool[span.offset + i]);
          }
          return values;
        };
    const AbilitySpecialTableRow damage = find_row("damage");
    const AbilitySpecialTableRow talent = find_row("with_talent");
    const AbilitySpecialTableRow scepter = find_row("with_pct");
    const AbilitySpecialTableRow shard = find_row("with_shard");
    const AbilitySpecialTableRow facet = find_row("facet_only");
    const AbilitySpecialTableRow delta = find_row("delta_only");
    const std::vector<double> damage_base = run_values(damage.base);
    const std::vector<double> talent_run = run_values(talent.talent);
    const std::vector<double> scepter_run = run_values(scepter.scepter);
    const std::vector<double> shard_run = run_values(shard.shard);
    const std::vector<double> delta_run = run_values(delta.talent);
    const bool values_ok =
        damage_base == std::vector<double>({10.0, 20.0, 30.0}) &&
        talent_run == std::vector<double>({50.0}) &&
        talent.talent_hash == Fnv1a32("special_bonus_unique_x") &&
        scepter_run == std::vector<double>({50.0}) &&
        shard_run == std::vector<double>({200.0}) && facet.base.count == 1 &&
        facet.talent.count == 0 && !delta_run.empty() &&
        delta_run.front() == 0.0 &&
        delta.talent_hash == Fnv1a32("special_bonus_unique_y");
    test.Check(values_ok,
               "ability-specials: base runs + additive talent/scepter/shard "
               "deltas",
               "damage=" + std::to_string(damage_base.size()) +
                   " talent=" + std::to_string(talent_run.size()) +
                   " scepter=" + std::to_string(scepter_run.size()) +
                   " shard=" + std::to_string(shard_run.size()) +
                   " delta=" + std::to_string(delta_run.size()) +
                   " facet-base=" + std::to_string(facet.base.count));

    std::string fixture_text;
    std::string fixture_text_again;
    std::string error;
    const bool rendered =
        RenderAbilitySpecialsArtifact(fixture_tables, fixture_text, error) &&
        RenderAbilitySpecialsArtifact(fixture_tables_again, fixture_text_again,
                                      error);
    test.Check(rendered && !fixture_text.empty() &&
                   fixture_text == fixture_text_again,
               "ability-specials: render is byte-stable", error);
    test.Check(fixture_text.find("{0x") != std::string::npos &&
                   fixture_text.compare(fixture_text.size() - 2, 2, "}\n") != 0,
               "ability-specials: header is a complete translation unit");

    // SpecialKey value types: canonical pin, previous table, then heuristic.
    DomainTables kinds;
    kinds.special_keys.enum_name = "SpecialKey";
    kinds.special_keys.rows = {
        {"damage", "Damage", Fnv1a32("damage"), "Damage", true},
        {"radius", "Radius", Fnv1a32("radius"), "Distance", true},
        {"custom_range_thing", "CustomRangeThing",
         Fnv1a32("custom_range_thing"), "", false},
        {"zzz_mystery", "ZzzMystery", Fnv1a32("zzz_mystery"), "", false},
        {"zzz_mystery_alias", "ZzzMysteryAlias", Fnv1a32("zzz_mystery_alias"),
         "", false},
    };
    const std::vector<SpecialKindTableRow> heuristic =
        BuildSpecialKindRows(kinds, {});
    std::map<std::uint32_t, std::string> pins;
    pins[Fnv1a32("zzz_mystery")] = "Bool";
    const std::vector<SpecialKindTableRow> seeded =
        BuildSpecialKindRows(kinds, pins);
    const auto kind_of = [](const std::vector<SpecialKindTableRow> &rows,
                            std::uint32_t hash) {
      for (const SpecialKindTableRow &row : rows) {
        if (row.hash == hash) {
          return row.kind;
        }
      }
      return std::string();
    };
    std::size_t prev_honored = 0;
    std::size_t heuristic_ok = 0;
    if (kind_of(heuristic, Fnv1a32("damage")) == "Damage") {
      ++heuristic_ok;
    }
    if (kind_of(heuristic, Fnv1a32("radius")) == "Distance") {
      ++heuristic_ok;
    }
    if (kind_of(heuristic, Fnv1a32("custom_range_thing")) == "Distance") {
      ++heuristic_ok;
    }
    if (kind_of(heuristic, Fnv1a32("zzz_mystery")) == "Float") {
      ++heuristic_ok;
    }
    if (kind_of(seeded, Fnv1a32("zzz_mystery")) == "Bool") {
      ++prev_honored;
    }
    if (kind_of(seeded, Fnv1a32("damage")) == "Damage") {
      ++prev_honored;
    }
    test.Check(heuristic_ok == 4,
               "special-kinds: canonical pins + naming heuristic",
               std::to_string(heuristic_ok) + "/4");
    test.Check(prev_honored == 2,
               "special-kinds: previous table is authoritative for its hashes",
               std::to_string(prev_honored) + "/2");

    std::string kinds_text;
    std::string kinds_again;
    const bool kinds_rendered =
        RenderSpecialKindsArtifact(seeded, kinds_text, error) &&
        RenderSpecialKindsArtifact(seeded, kinds_again, error);
    std::map<std::uint32_t, std::string> round_trip;
    const std::size_t parsed = ParseSpecialKindPins(kinds_text, round_trip);
    test.Check(kinds_rendered && kinds_text == kinds_again,
               "special-kinds: render is byte-stable", error);
    test.Check(parsed == seeded.size() && round_trip.size() == seeded.size(),
               "special-kinds: pin table round-trips through the parser",
               std::to_string(parsed) + " parsed");
  }

  // 17. Committed-header parity for ability_specials / special_kinds.
  {
    using namespace fentanyl::codegen;
    const fs::path committed =
        cli.repo_root / "sdk" / "include" / "dota" / "generated";
    if (!PathIsFile(committed / "ability_specials.gen.hpp") ||
        !PathIsFile(committed / "special_kinds.gen.hpp")) {
      std::fprintf(stdout,
                   "[%s] SKIP ability-specials/special-kinds parity: committed "
                   "headers missing\n",
                   kTool);
    } else {
      const VpkSnapshot snapshot = LoadVpkSnapshot(MakeLoadOptions(cli));
      const AbilitySpecialTables specials = BuildAbilitySpecialTables(snapshot);
      if (specials.rows.empty()) {
        std::fprintf(stdout,
                     "[%s] SKIP ability-specials parity: pass --vpk-dir/"
                     "--vpk-cache to read the AbilityValues blocks\n",
                     kTool);
      } else {
        const AbilitySpecialsParity parity =
            CheckCommittedAbilitySpecialsParity(specials, committed);
        std::string detail =
            std::to_string(parity.emitted_rows) + "/" +
            std::to_string(parity.committed_rows) + " rows, " +
            std::to_string(parity.emitted_pool) + "/" +
            std::to_string(parity.committed_pool) + " floats, talent " +
            std::to_string(specials.talent_rows) + "/" +
            std::to_string(parity.committed_talent_rows) + ", scepter " +
            std::to_string(specials.scepter_rows) + "/" +
            std::to_string(parity.committed_scepter_rows) + ", shard " +
            std::to_string(specials.shard_rows) + "/" +
            std::to_string(parity.committed_shard_rows) + ", " +
            std::to_string(parity.mismatched_lines) + " mismatched line(s)";
        for (std::size_t i = 0; i < parity.mismatches.size() && i < 4; ++i) {
          detail += " | " + parity.mismatches[i];
        }
        std::fprintf(stdout, "[%s] ability-specials parity: %s\n", kTool,
                     detail.c_str());
        // Exact contract: the committed pool/row text must be reproduced byte
        // for byte (no drift in counts, offsets, ordering or literals).
        test.Check(parity.available && parity.mismatched_lines == 0 &&
                       parity.emitted_rows == parity.committed_rows &&
                       parity.committed_rows == 10210 &&
                       parity.emitted_pool == parity.committed_pool &&
                       parity.committed_pool == 17483 &&
                       specials.talent_rows == 1245 &&
                       specials.scepter_rows == 394 &&
                       specials.shard_rows == 320,
                   "ability-specials: committed-header parity (pool + rows "
                   "byte-exact, 10210 rows / 17483 floats)",
                   detail);
      }

      // The special-kinds table needs the emitted SpecialKey set, i.e. the
      // full domain discovery (VPK scripts + wrapper snapshot + Lua dumps).
      const PipelineRun run =
          RunOnce(cli.repo_root, cli.dump_dir, cli.vpk_dir, cli.vpk_cache);
      DomainOptions options;
      options.repo_root = cli.repo_root;
      options.dump_dir = cli.dump_dir;
      options.lua_lib_dir = cli.lua_lib;
      options.wrapper_zip = cli.wrapper_zip;
      const VpkSnapshot snapshot_for_domain =
          LoadVpkSnapshot(MakeLoadOptions(cli));
      const DomainTables domain =
          BuildDomainTables(run.normalized, &snapshot_for_domain, options);
      if (domain.special_keys.rows.empty()) {
        std::fprintf(stdout,
                     "[%s] SKIP special-kinds parity: no SpecialKey discovery "
                     "input\n",
                     kTool);
      } else {
        // A committed table is the reference's `_PREV_SPECIAL_KINDS`: feeding
        // it back must not move a single kind.
        std::string committed_text;
        std::string committed_read_error;
        std::map<std::uint32_t, std::string> prev;
        if (ReadTextFileUtf8(committed / "special_kinds.gen.hpp",
                             committed_text, committed_read_error)) {
          ParseSpecialKindPins(committed_text, prev);
        }
        const std::vector<SpecialKindTableRow> heuristic =
            BuildSpecialKindRows(domain, {});
        const std::vector<SpecialKindTableRow> seeded =
            BuildSpecialKindRows(domain, prev);
        const SpecialKindsParity parity =
            CheckCommittedSpecialKindsParity(heuristic, committed);
        std::map<std::string, std::size_t> histogram;
        for (const SpecialKindTableRow &row : heuristic) {
          ++histogram[row.kind];
        }
        std::string detail =
            std::to_string(parity.emitted_rows) + "/" +
            std::to_string(parity.committed_rows) + " rows, " +
            std::to_string(parity.matched) + " matched, " +
            std::to_string(parity.missing) + " missing, " +
            std::to_string(parity.extra) + " extra, " +
            std::to_string(parity.kind_mismatches) + " kind mismatch(es), " +
            std::to_string(parity.mismatched_lines) + " mismatched line(s)";
        for (const auto &[kind, count] : histogram) {
          detail += " " + kind + "=" + std::to_string(count);
        }
        for (std::size_t i = 0; i < parity.mismatches.size() && i < 4; ++i) {
          detail += " | " + parity.mismatches[i];
        }
        std::fprintf(stdout, "[%s] special-kinds parity: %s\n", kTool,
                     detail.c_str());
        const bool seed_stable =
            seeded.size() == heuristic.size() &&
            std::equal(
                seeded.begin(), seeded.end(), heuristic.begin(),
                [](const SpecialKindTableRow &a, const SpecialKindTableRow &b) {
                  return a.hash == b.hash && a.kind == b.kind;
                });
        // The SpecialKey set is VPK-derived: without the gameplay scripts
        // only the canonical pins are discovered, so the exact gate is
        // skipped instead of failing on a partial input.
        const bool vpk_inputs = SourceOf(run.normalized, "vdata") == "vpk";
        if (!vpk_inputs) {
          std::fprintf(stdout,
                       "[%s] SKIP special-kinds parity: pass --vpk-dir/"
                       "--vpk-cache to derive the SpecialKey set\n",
                       kTool);
          test.Check(parity.available && parity.kind_mismatches == 0 &&
                         seed_stable,
                     "special-kinds: committed header is parseable and the "
                     "pin table is stable",
                     detail);
        } else {
          test.Check(parity.available && parity.mismatched_lines == 0 &&
                         parity.missing == 0 && parity.extra == 0 &&
                         parity.kind_mismatches == 0 &&
                         parity.committed_rows == 4404 && seed_stable,
                     "special-kinds: committed-header parity (4404 rows, "
                     "byte-exact table, prev-table stable)",
                     detail);
        }
      }
    }
  }

  // 17b. Map-data emitter: ward KV rules, render layout/stability, parity.
  {
    using namespace fentanyl::codegen;
    const char *const kWardFixture =
        "\"WARD_SUGGESTIONS\"\n"
        "{\n"
        "  \"shapes\"\n"
        "  {\n"
        "    \"a\" { \"type\" \"0.0\" \"pos_x\" \"10.5\" \"pos_y\" "
        "\"-20.25\" "
        "\"size_x\" \"1.0\" }\n"
        "    \"bb\" { \"type\" \"1.0\" \"pos_x\" \"1.0\" \"pos_y\" \"2.0\" "
        "\"size_x\" \"0.0\" }\n"
        "    \"ccc\" { \"type\" \"0.0\" \"pos_x\" \"99999.0\" \"pos_y\" "
        "\"0.0\" \"size_x\" \"0.0\" }\n"
        "    \"dddd\" { \"type\" \"0.0\" \"pos_x\" \"10.5\" \"pos_y\" "
        "\"-20.25\" \"size_x\" \"0.0\" }\n"
        "  }\n"
        "}\n";
    const char *const kOverviewFixture = "pos_x -256\npos_y 256\n";
    const MapWardParseResult parsed =
        ParseWardLocations(kWardFixture, kOverviewFixture, true);
    const std::uint32_t expected_id =
        Fnv1a32("ward_spot:10.500:-20.250:observer");
    bool warned_type = false;
    bool warned_oob = false;
    bool warned_dup = false;
    for (const std::string &warning : parsed.warnings) {
      warned_type =
          warned_type || warning.find("unexpected type 1") != std::string::npos;
      warned_oob =
          warned_oob || warning.find("out_of_bounds=1") != std::string::npos;
      warned_dup =
          warned_dup || warning.find("dedup_dropped=1") != std::string::npos;
    }
    std::string parse_detail =
        std::to_string(parsed.wards.size()) +
        " ward(s), skipped=" + std::to_string(parsed.skipped_shapes) +
        ", oob=" + std::to_string(parsed.out_of_bounds) +
        ", dedup=" + std::to_string(parsed.dedup_dropped) +
        ", half=" + std::to_string(parsed.half_extent) +
        ", bound=" + std::to_string(parsed.bound);
    for (const std::string &warning : parsed.warnings) {
      parse_detail += " | " + warning;
    }
    test.Check(parsed.error.empty() && parsed.wards.size() == 1 &&
                   parsed.wards[0].id == expected_id &&
                   parsed.wards[0].x == 10.5 && parsed.wards[0].y == -20.25 &&
                   !parsed.wards[0].is_sentry && parsed.half_extent == 256.0 &&
                   parsed.bound == 288.0 && parsed.skipped_shapes == 1 &&
                   parsed.out_of_bounds == 1 && parsed.dedup_dropped == 1 &&
                   warned_type && warned_oob && warned_dup,
               "map: ward KV type filter, bounds, dedup and FNV id",
               parse_detail);

    MapTables synthetic;
    synthetic.available = true;
    synthetic.half_extent = parsed.half_extent;
    synthetic.bound = parsed.bound;
    synthetic.wards = parsed.wards;
    synthetic.counts["wards"] = 1;
    synthetic.counts["runes"] = 0;
    synthetic.counts["camps"] = 0;
    synthetic.counts["waypoints"] = 0;
    synthetic.counts["objectives"] = 0;
    std::string first_render;
    std::string second_render;
    std::string render_error;
    const bool render_ok =
        RenderMapArtifact(synthetic, first_render, render_error) &&
        RenderMapArtifact(synthetic, second_render, render_error);
    test.Check(render_ok && first_render == second_render,
               "map: render is byte-stable", render_error);
    test.Check(
        first_render.find(
            "inline constexpr std::array<MapWardSpot, 1> kWardSpots = {") !=
                std::string::npos &&
            first_render.find("std::array<MapRuneSpawn, 0> kRuneSpawns "
                              "= {};") != std::string::npos &&
            first_render.find("std::array<MapCampBox, 0> kCampBoxes = "
                              "{};") != std::string::npos &&
            first_render.find(
                "std::array<MapLaneWaypoint, 0> kLaneWaypoints = {};") !=
                std::string::npos &&
            first_render.find("std::array<MapObjectiveSpot, 0> "
                              "kObjectiveSpots = {};") != std::string::npos &&
            first_render.find("constexpr const MapWardSpot* "
                              "FindWardSpot(uint32_t id) noexcept {") !=
                std::string::npos &&
            first_render.find("constexpr const MapWardSpot* "
                              "NearestWardSpot(Vec3 p) noexcept {") !=
                std::string::npos,
        "map: ward tables/helpers and preserved empty tables", render_error);

    // Committed-header parity: 100 wards, the overview bound and zero-sized
    // rune/camp/waypoint/objective tables. Needs the real VPK (or a
    // snapshot).
    const fs::path committed =
        cli.repo_root / "sdk" / "include" / "dota" / "generated";
    if (!PathIsFile(committed / "map_data.gen.hpp")) {
      std::fprintf(stdout,
                   "[%s] SKIP map parity: committed map_data.gen.hpp "
                   "missing\n",
                   kTool);
    } else {
      MapOptions options;
      options.repo_root = cli.repo_root;
      options.vpk_dir = cli.vpk_dir;
      options.vpk_cache = cli.vpk_cache;
      options.map_vpk = cli.map_vpk;
      options.allow_env = cli.allow_env;
      const MapTables tables = BuildMapTables(options);
      if (!tables.available) {
        std::fprintf(stdout,
                     "[%s] SKIP map parity: pass --vpk-dir/--vpk-cache to read "
                     "scripts/ward_locations.txt\n",
                     kTool);
      } else {
        const MapParity parity = CheckCommittedMapParity(tables, committed);
        std::string detail = std::to_string(parity.emitted_wards) + "/" +
                             std::to_string(parity.committed_wards) +
                             " wards, bound " +
                             std::to_string(parity.emitted_bound) + "/" +
                             std::to_string(parity.committed_bound) + ", " +
                             std::to_string(parity.mismatched_ward_lines) +
                             " mismatched ward line(s), empty tables";
        for (const auto &[name, count] : parity.committed_table_counts) {
          detail += " " + name + "=" + std::to_string(count);
        }
        for (std::size_t i = 0; i < parity.mismatches.size() && i < 4; ++i) {
          detail += " | " + parity.mismatches[i];
        }
        std::fprintf(stdout, "[%s] map parity: %s\n", kTool, detail.c_str());
        const bool empty_ok =
            parity.committed_table_counts.size() == 4 &&
            parity.emitted_table_counts.size() == 4 &&
            parity.committed_table_counts.at("runes") == 0 &&
            parity.committed_table_counts.at("camps") == 0 &&
            parity.committed_table_counts.at("waypoints") == 0 &&
            parity.committed_table_counts.at("objectives") == 0 &&
            parity.emitted_table_counts.at("runes") == 0 &&
            parity.emitted_table_counts.at("camps") == 0 &&
            parity.emitted_table_counts.at("waypoints") == 0 &&
            parity.emitted_table_counts.at("objectives") == 0;
        test.Check(parity.available && parity.committed_wards == 100 &&
                       parity.emitted_wards == 100 &&
                       parity.mismatched_ward_lines == 0 &&
                       parity.missing_ward_lines == 0 &&
                       parity.extra_ward_lines == 0 &&
                       parity.committed_bound == 9504.0 &&
                       parity.emitted_bound == 9504.0 && empty_ok,
                   "map: committed-header parity (100 wards, bound 9504, four "
                   "empty tables)",
                   detail);
      }
    }
  }

  // 17. fenv DumpIR (own dumper): flat classes, fields and statics survive.
  {
    using namespace fentanyl::codegen;
    const fs::path root = golden.parent_path() / "fenv_ir";
    const PipelineRun run = RunOnce(root, root / "dump", root / "missing-vpk",
                                    root / "missing-cache");
    const DumpIR &ir = run.normalized;
    const auto skip_of = [&ir](const char *key) -> std::int64_t {
      const auto it = ir.meta.skips.find(key);
      return it == ir.meta.skips.end() ? 0 : it->second;
    };
    std::uint64_t instance_fields = 0;
    std::uint64_t static_fields = 0;
    for (const FieldIR &field : ir.fields) {
      (field.is_static ? static_fields : instance_fields) += 1;
    }
    test.Check(run.ok && SourceOf(ir, "schema") == "dump_json" &&
                   ir.classes.size() == 2 && instance_fields == 3 &&
                   static_fields == 1 && ir.meta.total_fields == 3 &&
                   ir.meta.total_static_fields == 1 &&
                   skip_of("schema_class_details_missing") == 0,
               "fenv-ir: flat classes/fields/statics survive normalization",
               "classes=" + std::to_string(ir.classes.size()) +
                   " fields=" + std::to_string(instance_fields) +
                   " statics=" + std::to_string(static_fields));

    bool attached =
        ir.modules.size() == 1 && ir.modules[0].name == "schemasystem.dll" &&
        ir.modules[0].classes.size() == 2 && ir.modules[0].class_count == 2 &&
        ir.modules[0].field_count == 4;
    const ClassIR *foo = nullptr;
    const ClassIR *bar = nullptr;
    for (const ClassIR &class_ir : ir.classes) {
      if (class_ir.name == "C_Foo") {
        foo = &class_ir;
      } else if (class_ir.name == "C_Bar") {
        bar = &class_ir;
      }
    }
    test.Check(attached && foo != nullptr && bar != nullptr &&
                   foo->fields.size() == 2 && foo->static_fields.size() == 1 &&
                   foo->static_fields[0].name == "s_pInstance" &&
                   foo->static_fields[0].is_static &&
                   foo->static_fields[0].offset == 0 &&
                   foo->static_fields[0].wire_size == 8 &&
                   bar->parent == "C_Foo" && bar->fields.size() == 1,
               "fenv-ir: classes attach to their module", "");
    test.Check(skip_of("static_unnamed") == 1 &&
                   skip_of("static_class_unknown") == 1 &&
                   skip_of("netprops_ir_unmapped") == 0 &&
                   ir.serializer_netprops.size() == 1 &&
                   ir.serializer_netprops[0].table == "C_Foo" &&
                   ir.serializer_netprops[0].name == "m_iHealth" &&
                   ir.serializer_netprops[0].type == "int32" &&
                   ir.serializer_netprops[0].flags == 16,
               "fenv-ir: serializer netprop rows are mapped, not silently "
               "dropped");

    const SchemaTables tables = BuildSchemaTables(ir);
    const auto schema_skip = [&tables](const char *key) -> std::int64_t {
      const auto it = tables.skips.find(key);
      return it == tables.skips.end() ? 0 : it->second;
    };
    test.Check(tables.scalars.size() == 2 && tables.arrays.size() == 1 &&
                   tables.blobs.empty() && tables.strings.size() == 1 &&
                   schema_skip("schema_static_fields_skipped") == 1,
               "fenv-ir: schema registries see the attached rows");
  }

  // 17. fenv DumpIR from the offline PE probe: never a live schema source.
  {
    using namespace fentanyl::codegen;
    const fs::path root = golden.parent_path() / "fenv_ir_static";
    const PipelineRun run = RunOnce(root, root / "dump", root / "missing-vpk",
                                    root / "missing-cache");
    const DumpIR &ir = run.normalized;
    const auto skip_of = [&ir](const char *key) -> std::int64_t {
      const auto it = ir.meta.skips.find(key);
      return it == ir.meta.skips.end() ? 0 : it->second;
    };
    test.Check(run.ok && SourceOf(ir, "schema") == "none" &&
                   ir.classes.empty() && ir.fields.empty() &&
                   ir.enums.empty() && ir.meta.total_fields == 0 &&
                   ir.meta.total_static_fields == 0,
               "fenv-ir static: offline schema rows are not a live source");
    test.Check(skip_of("fenv_ir_static_schema_ignored") == 1 &&
                   skip_of("fenv_static_schema_rows_ignored") == 4,
               "fenv-ir static: ignored schema rows are counted",
               std::to_string(skip_of("fenv_static_schema_rows_ignored")));
    test.Check(ir.modules.size() == 1 && ir.modules[0].name == "engine2.dll" &&
                   ir.modules[0].field_count == -1 &&
                   ir.modules[0].interfaces.size() == 1 &&
                   ir.modules[0].interfaces[0] == "EngineServiceMgr_001",
               "fenv-ir static: probe modules/interfaces are kept");
  }

  // 18. Numeric hardening: float/uint/string -> int64 saturates, never wraps.
  {
    using namespace fentanyl::codegen;
    const fs::path root = golden.parent_path() / "ir_ranges";
    const PipelineRun run = RunOnce(root, root / "dump", root / "missing-vpk",
                                    root / "missing-cache");
    const DumpIR &ir = run.normalized;
    const auto find_field = [&ir](std::string_view name) -> const FieldIR * {
      for (const FieldIR &field : ir.fields) {
        if (field.name == name) {
          return &field;
        }
      }
      return nullptr;
    };
    constexpr std::int32_t kInt32Max = 0x7FFFFFFF;
    constexpr std::int32_t kInt32Min = -0x7FFFFFFF - 1;
    const FieldIR *huge = find_field("m_huge");
    const FieldIR *negative = find_field("m_neg");
    test.Check(run.ok && huge != nullptr && negative != nullptr &&
                   huge->offset == kInt32Max && huge->wire_size == kInt32Max &&
                   negative->offset == kInt32Min &&
                   negative->wire_size == kInt32Min,
               "ir: float->int64 saturates instead of wrapping",
               huge == nullptr ? std::string("missing m_huge")
                               : std::to_string(huge->offset));
    const FieldIR *text = find_field("m_str");
    const FieldIR *unsigned_wide = find_field("m_uint");
    test.Check(
        text != nullptr && text->offset == kInt32Max && text->wire_size == 12,
        "ir: decimal-string->int64 saturates instead of wrapping",
        text == nullptr ? std::string("missing m_str")
                        : "offset=" + std::to_string(text->offset) +
                              " size=" + std::to_string(text->wire_size));
    test.Check(unsigned_wide != nullptr && unsigned_wide->offset == kInt32Max &&
                   unsigned_wide->wire_size == 4,
               "ir: uint64->int64 saturates instead of wrapping",
               unsigned_wide == nullptr
                   ? std::string("missing m_uint")
                   : "offset=" + std::to_string(unsigned_wide->offset) +
                         " size=" + std::to_string(unsigned_wide->wire_size));
  }

  // 19. Engine interface registry (v2): ladder/shape invariants, tamper
  // rejection, byte stability and parity with the committed v1 headers.
  {
    using namespace fentanyl::codegen;
    std::string error;
    const EngineInterfaceRegistry registry =
        BuildEngineInterfaceRegistry(error);
    test.Check(error.empty() && !registry.specs.empty() &&
                   registry.specs.size() == kCommittedEngineInterfaceCount,
               "engine-interfaces: seed builds and matches the committed count",
               error);

    const auto id_key = [](std::string_view module,
                           std::string_view name) -> std::string {
      std::string stem(module);
      if (stem.size() >= 4 && stem.compare(stem.size() - 4, 4, ".dll") == 0) {
        stem.resize(stem.size() - 4);
      }
      stem += "_dll::";
      stem += name;
      return stem;
    };

    bool ladder_ok = true;
    bool ladder_count_ok = true;
    bool hashes_ok = true;
    std::map<std::uint32_t, std::string> ids;
    for (const EngineInterfaceDescriptor &spec : registry.specs) {
      const std::string_view module = spec.module == nullptr
                                          ? std::string_view{}
                                          : std::string_view{spec.module};
      const std::string_view name = spec.names[0] == nullptr
                                        ? std::string_view{}
                                        : std::string_view{spec.names[0]};
      if (spec.names[0] == nullptr || spec.names[1] != nullptr ||
          spec.names[2] != nullptr || spec.names[3] != nullptr) {
        ladder_ok = false;
      }
      std::size_t rungs = 0;
      for (const char *rung : spec.names) {
        if (rung != nullptr) {
          ++rungs;
        }
      }
      if (rungs != 1) {
        ladder_count_ok = false;
      }
      if (spec.module_hash != Fnv1a32(module) ||
          spec.name_hash != Fnv1a32(name) ||
          spec.id != Fnv1a32(id_key(module, name))) {
        hashes_ok = false;
      }
      ids.emplace(spec.id, std::string(module) + "/" + std::string(name));
    }
    test.Check(ladder_ok,
               "engine-interfaces: every ladder is primary-only (rungs 1..3 "
               "null)");
    test.Check(ladder_count_ok,
               "engine-interfaces: every ladder has exactly one rung");
    test.Check(hashes_ok,
               "engine-interfaces: module_hash/name_hash/id recompute from the "
               "strings");
    test.Check(ids.size() == registry.specs.size(),
               "engine-interfaces: ids are unique",
               std::to_string(ids.size()) + "/" +
                   std::to_string(registry.specs.size()));

    // Pinned facts from docs/ida_contracts/interfaces_full.md: four callable
    // interfaces, one lookup-only, three status-only. A seed edit that
    // changes a callability claim has to change this table in the same
    // commit.
    struct EngineExpectation {
      const char *module;
      const char *name;
      EngineFeature feature;
      EngineCallStatus status;
    };
    const EngineExpectation expectations[] = {
        {"schemasystem.dll", "SchemaSystem_001", EngineFeature::Schema,
         EngineCallStatus::Callable},
        {"tier0.dll", "VEngineCvar007", EngineFeature::Cvars,
         EngineCallStatus::LookupOnly},
        {"localize.dll", "Localize_001", EngineFeature::Localization,
         EngineCallStatus::Callable},
        {"inputsystem.dll", "InputSystemVersion001", EngineFeature::Input,
         EngineCallStatus::Callable},
        {"particles.dll", "ParticleSystemMgr003", EngineFeature::Particles,
         EngineCallStatus::Callable},
        {"panorama.dll", "PanoramaUIEngine001", EngineFeature::Panorama,
         EngineCallStatus::StatusOnly},
        {"resourcesystem.dll", "ResourceSystem013", EngineFeature::Resources,
         EngineCallStatus::StatusOnly},
        {"navsystem.dll", "NavSystem001", EngineFeature::Navigation,
         EngineCallStatus::StatusOnly},
    };
    bool pinned_ok =
        registry.specs.size() == sizeof(expectations) / sizeof(expectations[0]);
    std::size_t callable = 0;
    std::size_t lookup_only = 0;
    std::size_t status_only = 0;
    std::size_t probes = 0;
    if (pinned_ok) {
      for (const EngineExpectation &expected : expectations) {
        const EngineInterfaceDescriptor *found = nullptr;
        for (const EngineInterfaceDescriptor &spec : registry.specs) {
          if (spec.module != nullptr && spec.names[0] != nullptr &&
              std::string_view{spec.module} == expected.module &&
              std::string_view{spec.names[0]} == expected.name) {
            found = &spec;
            break;
          }
        }
        if (found == nullptr || found->feature != expected.feature ||
            found->status != expected.status ||
            found->vt_probe !=
                (expected.status != EngineCallStatus::StatusOnly)) {
          pinned_ok = false;
          break;
        }
      }
    }
    for (const EngineInterfaceDescriptor &spec : registry.specs) {
      switch (spec.status) {
      case EngineCallStatus::Callable:
        ++callable;
        break;
      case EngineCallStatus::LookupOnly:
        ++lookup_only;
        break;
      case EngineCallStatus::StatusOnly:
        ++status_only;
        break;
      }
      if (spec.vt_probe) {
        ++probes;
      }
    }
    test.Check(pinned_ok, "engine-interfaces: pinned feature/status/vt_probe");
    test.Check(
        callable == 4 && lookup_only == 1 && status_only == 3 && probes == 5,
        "engine-interfaces: callability split 4/1/3, five vt probes",
        std::to_string(callable) + "/" + std::to_string(lookup_only) + "/" +
            std::to_string(status_only) + " probes=" + std::to_string(probes));

    std::string first_text;
    std::string second_text;
    std::string render_error;
    const bool rendered =
        RenderEngineInterfaces(registry, first_text, render_error) &&
        RenderEngineInterfaces(registry, second_text, render_error);
    const auto has = [&first_text](std::string_view needle) {
      return first_text.find(needle) != std::string::npos;
    };
    test.Check(rendered && first_text == second_text && !first_text.empty() &&
                   first_text.back() == '\n' &&
                   (first_text.size() < 2 ||
                    first_text[first_text.size() - 2] != '\n') &&
                   first_text.find('\r') == std::string::npos,
               "engine-interfaces: double-render byte-identical, LF, one "
               "trailing newline");
    test.Check(
        rendered &&
            has("inline constexpr std::uint32_t "
                "kInterfaceRegistryVersion = 2u;") &&
            has("inline constexpr std::size_t kInterfaceLadderSize = 4u;") &&
            has("inline constexpr std::size_t kInterfaceDescriptorCount = "
                "8u;") &&
            has("struct InterfaceSpec {") &&
            has("const char* names[kInterfaceLadderSize];") &&
            has("].name_hash == Fnv1a32(kInterfaceSpecs[0].names[0])") &&
            has("static_assert(InterfaceIdsAreUnique(),") &&
            has("constexpr const InterfaceSpec* FindInterfaceSpec("),
        "engine-interfaces: emitted header carries the v2 contract",
        render_error);

    {
      EngineInterfaceRegistry tampered = registry;
      tampered.specs[0].name_hash ^= 1u;
      std::string tamper_error;
      test.Check(!ValidateEngineInterfaceRegistry(tampered, tamper_error),
                 "engine-interfaces: name_hash drift is rejected",
                 tamper_error);
    }
    {
      EngineInterfaceRegistry tampered = registry;
      tampered.specs[1].id = tampered.specs[0].id;
      std::string tamper_error;
      test.Check(!ValidateEngineInterfaceRegistry(tampered, tamper_error),
                 "engine-interfaces: duplicate id is rejected", tamper_error);
    }
    {
      EngineInterfaceRegistry tampered = registry;
      tampered.specs[2].names[1] = "UnverifiedFallback001";
      std::string tamper_error;
      test.Check(!ValidateEngineInterfaceRegistry(tampered, tamper_error),
                 "engine-interfaces: an invented fallback rung is rejected",
                 tamper_error);
    }
    {
      EngineInterfaceRegistry tampered = registry;
      tampered.specs.pop_back();
      std::string tamper_error;
      test.Check(!ValidateEngineInterfaceRegistry(tampered, tamper_error),
                 "engine-interfaces: a dropped descriptor is rejected",
                 tamper_error);
    }

    const fs::path committed =
        cli.repo_root / "sdk" / "include" / "dota" / "generated";
    const EngineInterfaceParity parity =
        CheckCommittedEngineInterfaceParity(registry, committed);
    if (!parity.available) {
      std::fprintf(stdout, "[%s] SKIP engine-interfaces parity: %s\n", kTool,
                   parity.reason.c_str());
    } else {
      std::string detail =
          "matched " + std::to_string(parity.matched) + "/" +
          std::to_string(parity.compared) + ", missing " +
          std::to_string(parity.missing) + ", id drift " +
          std::to_string(parity.id_mismatched) + ", hash drift " +
          std::to_string(parity.hash_mismatched) + ", committed enum rows " +
          std::to_string(parity.committed_enum_rows);
      for (std::size_t i = 0; i < parity.mismatches.size() && i < 3; ++i) {
        detail += " | " + parity.mismatches[i];
      }
      std::fprintf(stdout, "[%s] engine-interfaces parity: %s\n", kTool,
                   detail.c_str());
      test.Check(parity.matched == registry.specs.size() &&
                     parity.missing == 0 && parity.id_mismatched == 0 &&
                     parity.hash_mismatched == 0,
                 "engine-interfaces: committed v1 parity (id/module/name hash)",
                 detail);
    }
  }

  // 20. Serializer netprops: registry order, hashes, lookups and byte
  // stability on synthetic rows; the live check reports SKIP when the machine
  // has no DumpIR rows instead of passing on an empty table.
  {
    using namespace fentanyl::codegen;
    const auto make_row =
        [](const char *table, const char *name, const char *type,
           std::uint32_t flags, std::uint32_t bit_count,
           std::uint32_t encode_flags, std::uint32_t priority,
           const char *encoder, const char *user_group, std::int32_t version,
           const char *callback, std::uint32_t tag, std::uint8_t group,
           std::int32_t poly, std::uint32_t offset, const char *path) {
          fenv::NetpropIR row;
          row.module = "networksystem.dll";
          row.table = table;
          row.name = name;
          row.type = type;
          row.flags = flags;
          row.bit_count = bit_count;
          row.encode_flags = encode_flags;
          row.priority = priority;
          row.encoder = encoder;
          row.user_group = user_group;
          row.serializer_version = version;
          row.change_callback = callback;
          row.change_tag = tag;
          row.group_index = group;
          row.polymorphic_count = poly;
          row.offset = offset;
          row.path = path;
          return row;
        };

    DumpIR synthetic;
    synthetic.serializer_netprops.push_back(
        make_row("C_Foo", "m_iHealth", "int32", 0x10u, 8u, 0u, 3u, "int",
                 "default", 0, "", 0u, 0u, 0, 4u, ""));
    synthetic.serializer_netprops.push_back(
        make_row("C_Foo", "m_flMana", "float32", 0u, 12u, 0x01u, 5u, "fixed32",
                 "default", 2, "", 0u, 0u, 0, 8u, "C_Foo.m_flMana"));
    synthetic.serializer_netprops.push_back(
        make_row("C_Foo", "m_flMana", "float32", 0u, 12u, 0x01u, 5u, "fixed32",
                 "default", 1, "", 0u, 0u, 0, 12u, "C_Foo.m_flMana"));
    // Same emitted row, different storage offset: must collapse to one spec.
    synthetic.serializer_netprops.push_back(
        make_row("C_Foo", "m_flMana", "float32", 0u, 12u, 0x01u, 5u, "fixed32",
                 "default", 2, "", 0u, 0u, 0, 40u, "C_Foo.m_flMana"));
    synthetic.serializer_netprops.push_back(
        make_row("C_Bar", "m_bState", "bool", 0x04u, 1u, 0u, 0u, "", "combat",
                 7, "OnState", 0x2Au, 2u, 3, 16u, ""));
    synthetic.serializer_netprops.push_back(make_row("", "m_orphan", "int32",
                                                     0u, 0u, 0u, 0u, "", "", 0,
                                                     "", 0u, 0u, 0, 0u, ""));
    synthetic.serializer_netprops.push_back(make_row("C_Bar", "", "int32", 0u,
                                                     0u, 0u, 0u, "", "", 0, "",
                                                     0u, 0u, 0, 0u, ""));
    synthetic.serializer_netprops.push_back(
        make_row("C_Bar", "m_iBroken", "int32", 0u, 0u, 0u, 0u, "", "", 0, "",
                 0u, 0u, 0, 0u, "C_Baz.m_iBroken"));

    const NetpropTables tables = BuildNetpropTables(synthetic);
    const auto count_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.counts.find(key);
      return it == tables.counts.end() ? 0 : it->second;
    };
    const auto skip_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.skips.find(key);
      return it == tables.skips.end() ? 0 : it->second;
    };

    test.Check(count_of("netprop_rows") == 4 &&
                   count_of("netprop_classes") == 2 &&
                   count_of("netprop_field_keys") == 3 &&
                   count_of("netprop_encoders") == 2 &&
                   count_of("netprop_user_groups") == 2 &&
                   count_of("netprop_change_callbacks") == 1 &&
                   count_of("netprop_duplicate_rows") == 1,
               "netprops: synthetic registry counts and duplicate collapse",
               "rows=" + std::to_string(count_of("netprop_rows")) +
                   " classes=" + std::to_string(count_of("netprop_classes")) +
                   " keys=" + std::to_string(count_of("netprop_field_keys")));
    test.Check(skip_of("netprop_rows_table_empty") == 1 &&
                   skip_of("netprop_rows_field_name_empty") == 1 &&
                   skip_of("netprop_rows_path_mismatch") == 1,
               "netprops: malformed rows are counted, not repaired");

    bool sorted = true;
    for (std::size_t i = 1; i < tables.rows.size(); ++i) {
      const NetpropRow &prev = tables.rows[i - 1];
      const NetpropRow &row = tables.rows[i];
      if (row.class_hash < prev.class_hash ||
          (row.class_hash == prev.class_hash &&
           row.field_path_hash < prev.field_path_hash)) {
        sorted = false;
      }
    }
    test.Check(sorted,
               "netprops: rows sorted by (class_hash, field_path_hash)");

    const std::uint32_t foo_hash = Fnv1a32(std::string_view{"C_Foo"});
    const std::uint32_t bar_hash = Fnv1a32(std::string_view{"C_Bar"});
    const auto *health = FindNetprop(
        tables, foo_hash, Fnv1a32(std::string_view{"C_Foo.m_iHealth"}));
    test.Check(health != nullptr && health->field_path == "C_Foo.m_iHealth" &&
                   health->class_hash == foo_hash &&
                   health->field_path_hash ==
                       Fnv1a32(std::string_view{"C_Foo.m_iHealth"}) &&
                   health->bit_count == 8 && health->priority == 3,
               "netprops: derived path + hashes + private engine index",
               health == nullptr ? std::string("missing") : health->field_path);

    const auto *mana = FindNetprop(tables, foo_hash,
                                   Fnv1a32(std::string_view{"C_Foo.m_flMana"}));
    test.Check(mana != nullptr && mana->serializer_version == 1,
               "netprops: lookup returns the lowest serializer version",
               mana == nullptr ? std::string("missing")
                               : std::to_string(mana->serializer_version));

    const NetpropClassRange foo_rows = FindNetpropByClass(tables, foo_hash);
    bool class_block_ok = foo_rows.first != nullptr && foo_rows.count == 3;
    for (std::size_t i = 0; class_block_ok && i < foo_rows.count; ++i) {
      class_block_ok = foo_rows.first[i].class_hash == foo_hash;
    }
    test.Check(
        class_block_ok,
        "netprops: FindNetpropByClass returns the contiguous class block",
        std::to_string(foo_rows.count));
    test.Check(FindNetpropByClass(tables, bar_hash).count == 1 &&
                   FindNetprop(tables, foo_hash, 0xDEADBEEFu) == nullptr &&
                   FindNetpropByClass(tables, 0xDEADBEEFu).first == nullptr,
               "netprops: missing keys return null/empty ranges");

    std::string validation_error;
    test.Check(ValidateNetpropTables(tables, validation_error),
               "netprops: synthetic tables validate", validation_error);

    {
      NetpropTables tampered = tables;
      tampered.rows[0].class_hash ^= 1u;
      std::string error;
      test.Check(!ValidateNetpropTables(tampered, error),
                 "netprops: class_hash drift is rejected", error);
    }
    {
      NetpropTables tampered = tables;
      tampered.rows[0].field_path_hash ^= 1u;
      std::string error;
      test.Check(!ValidateNetpropTables(tampered, error),
                 "netprops: field_path_hash drift is rejected", error);
    }
    {
      NetpropTables tampered = tables;
      std::swap(tampered.rows[0], tampered.rows[1]);
      std::string error;
      test.Check(!ValidateNetpropTables(tampered, error),
                 "netprops: unsorted rows are rejected", error);
    }
    {
      NetpropTables tampered = tables;
      tampered.rows[0].priority = 0x80u;
      std::string error;
      test.Check(!ValidateNetpropTables(tampered, error),
                 "netprops: priority outside the verified 7 bits is rejected",
                 error);
    }
    {
      NetpropTables tampered = tables;
      tampered.rows.clear();
      std::string error;
      test.Check(!ValidateNetpropTables(tampered, error),
                 "netprops: empty registry is rejected", error);
    }

    std::string first_text;
    std::string second_text;
    std::string render_error;
    const bool rendered = RenderNetprops(tables, first_text, render_error) &&
                          RenderNetprops(tables, second_text, render_error);
    const auto has = [&first_text](std::string_view needle) {
      return first_text.find(needle) != std::string::npos;
    };
    test.Check(rendered && first_text == second_text && !first_text.empty() &&
                   first_text.back() == '\n' &&
                   (first_text.size() < 2 ||
                    first_text[first_text.size() - 2] != '\n') &&
                   first_text.find('\r') == std::string::npos,
               "netprops: double-render byte-identical, LF, one trailing "
               "newline");
    test.Check(
        rendered && has("namespace dota::netprops {") &&
            has("inline constexpr std::uint32_t kNetpropRegistryVersion = "
                "1u;") &&
            has("inline constexpr std::size_t kNetpropSpecCount = 4u;") &&
            has("inline constexpr std::size_t kNetpropClassCount = 2u;") &&
            has("struct NetpropSpec {") &&
            has("constexpr const NetpropSpec* FindNetprop(") &&
            has("constexpr NetpropClassRange FindNetpropByClass(") &&
            has("static_assert(NetpropRowsAreSorted(),") &&
            has("static_assert(NetpropRowsAreDistinct(),") &&
            has("namespace detail {") && has("kNetpropEngineIndices[]") &&
            has("kNetpropEngineIndices) /\n                      "
                "sizeof(kNetpropEngineIndices[0]) ==") &&
            has(": field_path != class.field\");"),
        "netprops: emitted header carries the registry contract", render_error);

    // The public spec must be address-free: no storage offset, no RVA, no
    // engine address. Engine indices exist only in detail::.
    const std::size_t spec_begin = first_text.find("struct NetpropSpec {");
    const std::size_t spec_end = spec_begin == std::string::npos
                                     ? std::string::npos
                                     : first_text.find("};", spec_begin);
    const std::string spec_block =
        spec_begin == std::string::npos || spec_end == std::string::npos
            ? std::string{}
            : first_text.substr(spec_begin, spec_end - spec_begin);
    test.Check(!spec_block.empty() &&
                   spec_block.find("offset") == std::string::npos &&
                   spec_block.find("rva") == std::string::npos &&
                   first_text.find("0x180") == std::string::npos,
               "netprops: public spec carries no offsets/RVAs",
               "spec block: " + spec_block);
  }
  {
    using namespace fentanyl::codegen;
    const fs::path dump = FindFenvIrDumpDir(cli);
    if (dump.empty()) {
      std::fprintf(stdout,
                   "[%s] SKIP netprops live check: no fenv-ir.json dump "
                   "(pass --dump-dir)\n",
                   kTool);
    } else {
      LoadOptions options;
      options.repo_root = cli.repo_root;
      options.dump_dir = dump;
      options.allow_env = false;
      DiagSink diag;
      DumpIR ir = LoadIr(options, diag);
      if (ir.serializer_netprops.empty()) {
        std::fprintf(stdout,
                     "[%s] SKIP netprops live check: %s carries no serializer "
                     "netprop rows\n",
                     kTool, PathForLog(dump / "fenv-ir.json").c_str());
      } else {
        const NetpropTables tables = BuildNetpropTables(ir);
        std::string error;
        std::string first_text;
        std::string second_text;
        const bool valid = ValidateNetpropTables(tables, error);
        const bool rendered = RenderNetprops(tables, first_text, error) &&
                              RenderNetprops(tables, second_text, error);
        bool hashes_ok = !tables.rows.empty();
        for (const NetpropRow &row : tables.rows) {
          if (row.class_hash != Fnv1a32(row.class_name) ||
              row.field_path_hash != Fnv1a32(row.field_path) ||
              row.field_path != row.class_name + "." + row.field_name) {
            hashes_ok = false;
            break;
          }
        }
        std::fprintf(stdout,
                     "[%s] netprops live: rows=%zu classes=%llu keys=%llu "
                     "source=%s\n",
                     kTool, tables.rows.size(),
                     static_cast<unsigned long long>(
                         tables.counts.count("netprop_classes")
                             ? tables.counts.at("netprop_classes")
                             : 0),
                     static_cast<unsigned long long>(
                         tables.counts.count("netprop_field_keys")
                             ? tables.counts.at("netprop_field_keys")
                             : 0),
                     PathForLog(dump / "fenv-ir.json").c_str());
        test.Check(!tables.rows.empty() && valid && hashes_ok && rendered &&
                       first_text == second_text,
                   "netprops: live DumpIR rows build a valid, stable registry",
                   error);
      }
    }
  }

  // 21. Wire message IDs: FileDescriptorProto parsing, pinned ranges, SVC
  // pins, lookups and byte stability on synthetic blobs; the live check
  // reports SKIP when the machine has no blobs instead of passing empty.
  {
    using namespace fentanyl::codegen;
    // Minimal FileDescriptorProto encoder: only the fields the parser reads
    // (file name, enum types, enum names/numbers). Test-only helper.
    struct WireEncoder {
      static void Varint(std::string &out, std::uint64_t value) {
        do {
          unsigned char byte = static_cast<unsigned char>(value & 0x7Full);
          value >>= 7;
          if (value != 0) {
            byte |= 0x80u;
          }
          out.push_back(static_cast<char>(byte));
        } while (value != 0);
      }
      static void Tag(std::string &out, std::uint32_t field,
                      std::uint32_t wire_type) {
        Varint(out, (static_cast<std::uint64_t>(field) << 3) | wire_type);
      }
      static void Len(std::string &out, std::uint32_t field,
                      const std::string &payload) {
        Tag(out, field, 2);
        Varint(out, payload.size());
        out += payload;
      }
      static std::string Value(const std::string &name, std::int32_t number) {
        std::string out;
        Len(out, 1, name);
        Tag(out, 2, 0);
        Varint(out,
               static_cast<std::uint64_t>(static_cast<std::uint32_t>(number)));
        return out;
      }
      static std::string
      Enum(const std::string &name,
           const std::vector<std::pair<std::string, std::int32_t>> &values) {
        std::string out;
        Len(out, 1, name);
        for (const auto &value : values) {
          Len(out, 2, Value(value.first, value.second));
        }
        return out;
      }
      static std::string File(const std::string &name,
                              const std::vector<std::string> &enums) {
        std::string out;
        Len(out, 1, name);
        for (const auto &entry : enums) {
          Len(out, 5, entry);
        }
        return out;
      }
    };

    const std::string svc =
        WireEncoder::Enum("SVC_Messages", {{"svc_ServerInfo", 40},
                                           {"svc_FlattenedSerializer", 41},
                                           {"svc_ClassInfo", 42}});
    const std::string clc = WireEncoder::Enum(
        "CLC_Messages", {{"clc_TestLow", 20}, {"clc_TestHigh", 37}});
    const std::string net = WireEncoder::Enum(
        "NET_Messages", {{"net_TestZero", 0}, {"net_TestFour", 4}});
    const std::string other =
        WireEncoder::Enum("Other_Messages", {{"other_Foo", 1}});
    WireBlob blob;
    blob.source = "synthetic-netmessages.bin";
    blob.bytes = WireEncoder::File("netmessages.proto", {svc, clc, net, other});

    WireIdTables tables;
    std::string build_error;
    test.Check(BuildWireIdTables({blob}, tables, build_error),
               "wire-ids: synthetic blobs parse", build_error);
    const auto count_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.counts.find(key);
      return it == tables.counts.end() ? 0 : it->second;
    };
    const auto skip_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.skips.find(key);
      return it == tables.skips.end() ? 0 : it->second;
    };
    test.Check(
        count_of("wire_id_rows") == 7 && count_of("wire_id_domains") == 3 &&
            count_of("wire_id_clc") == 2 && count_of("wire_id_net") == 2 &&
            count_of("wire_id_svc") == 3 &&
            skip_of("wire_id_domain_skipped") == 1,
        "wire-ids: synthetic counts and unknown-enum skip",
        "rows=" + std::to_string(count_of("wire_id_rows")) +
            " domains=" + std::to_string(count_of("wire_id_domains")));

    bool sorted = true;
    for (std::size_t i = 1; i < tables.rows.size(); ++i) {
      const WireIdRow &prev = tables.rows[i - 1];
      const WireIdRow &row = tables.rows[i];
      if (row.domain_hash < prev.domain_hash ||
          (row.domain_hash == prev.domain_hash && row.id < prev.id)) {
        sorted = false;
      }
    }
    test.Check(sorted, "wire-ids: rows sorted by (domain_hash, id)");

    const std::uint32_t svc_hash = Fnv1a32(std::string_view{"SVC_Messages"});
    const std::uint32_t clc_hash = Fnv1a32(std::string_view{"CLC_Messages"});
    const std::uint32_t net_hash = Fnv1a32(std::string_view{"NET_Messages"});
    const WireIdRow *flat = FindWireId(tables, svc_hash, 41);
    test.Check(flat != nullptr && flat->name == "svc_FlattenedSerializer" &&
                   flat->domain_hash == svc_hash &&
                   flat->name_hash ==
                       Fnv1a32(std::string_view{"svc_FlattenedSerializer"}),
               "wire-ids: SVC pin lookup + hash recomputation",
               flat == nullptr ? std::string("missing") : flat->name);
    const WireIdRow *high = FindWireIdByName(
        tables, clc_hash, Fnv1a32(std::string_view{"clc_TestHigh"}));
    test.Check(high != nullptr && high->id == 37,
               "wire-ids: lookup by name returns the parsed id",
               high == nullptr ? std::string("missing")
                               : std::to_string(high->id));
    test.Check(FindWireId(tables, net_hash, 5) == nullptr &&
                   FindWireId(tables, 0xDEADBEEFu, 40) == nullptr &&
                   FindWireIdByName(tables, svc_hash, 0xDEADBEEFu) == nullptr,
               "wire-ids: missing keys return null");

    std::string validation_error;
    test.Check(ValidateWireIdTables(tables, validation_error),
               "wire-ids: synthetic tables validate", validation_error);

    {
      WireIdTables tampered = tables;
      tampered.rows[0].name_hash ^= 1u;
      std::string error;
      test.Check(!ValidateWireIdTables(tampered, error),
                 "wire-ids: name_hash drift is rejected", error);
    }
    {
      WireIdTables tampered = tables;
      std::swap(tampered.rows[0], tampered.rows[1]);
      std::string error;
      test.Check(!ValidateWireIdTables(tampered, error),
                 "wire-ids: unsorted rows are rejected", error);
    }
    {
      WireIdTables tampered = tables;
      tampered.rows.clear();
      std::string error;
      test.Check(!ValidateWireIdTables(tampered, error),
                 "wire-ids: empty registry is rejected", error);
    }
    {
      // CLC id below the pinned 20-37 range.
      const std::string bad_clc = WireEncoder::Enum(
          "CLC_Messages", {{"clc_TestLow", 20}, {"clc_TestBad", 19}});
      WireBlob bad_blob{"synthetic-bad-range.bin",
                        WireEncoder::File("bad.proto", {bad_clc, svc})};
      WireIdTables bad;
      std::string error;
      const bool built = BuildWireIdTables({bad_blob}, bad, error);
      test.Check(built && !ValidateWireIdTables(bad, error),
                 "wire-ids: id outside the pinned range is rejected", error);
    }
    {
      // SVC enum present but a VERIFIED pin missing.
      const std::string partial_svc =
          WireEncoder::Enum("SVC_Messages", {{"svc_ServerInfo", 40},
                                             {"svc_FlattenedSerializer", 41}});
      WireBlob partial_blob{"synthetic-partial-svc.bin",
                            WireEncoder::File("partial.proto", {partial_svc})};
      WireIdTables partial;
      std::string error;
      const bool built = BuildWireIdTables({partial_blob}, partial, error);
      test.Check(built && !ValidateWireIdTables(partial, error),
                 "wire-ids: missing SVC pin is rejected", error);
    }
    {
      // Same name, two ids across blobs: drift, fail closed at build time.
      const std::string drift_svc =
          WireEncoder::Enum("SVC_Messages", {{"svc_ServerInfo", 41},
                                             {"svc_FlattenedSerializer", 41},
                                             {"svc_ClassInfo", 42}});
      WireBlob drift_blob{"synthetic-drift.bin",
                          WireEncoder::File("drift.proto", {drift_svc})};
      WireIdTables drifted;
      std::string error;
      test.Check(!BuildWireIdTables({blob, drift_blob}, drifted, error),
                 "wire-ids: cross-blob id conflict fails closed", error);
    }
    {
      // Truncated bytes are not a descriptor.
      WireBlob cut{"synthetic-truncated.bin",
                   blob.bytes.substr(0, blob.bytes.size() / 2)};
      WireIdTables broken;
      std::string error;
      test.Check(!BuildWireIdTables({cut}, broken, error),
                 "wire-ids: truncated blob fails closed", error);
    }
    {
      // The same blob twice is one registry plus a duplicate count.
      WireIdTables doubled;
      std::string error;
      const bool built = BuildWireIdTables({blob, blob}, doubled, error);
      const auto doubled_rows = doubled.counts.find("wire_id_rows");
      const auto doubled_dups = doubled.counts.find("wire_id_duplicate_rows");
      test.Check(built && doubled_rows != doubled.counts.end() &&
                     doubled_rows->second == 7 &&
                     doubled_dups != doubled.counts.end() &&
                     doubled_dups->second == 7,
                 "wire-ids: duplicate blobs collapse with a count", error);
    }

    std::string first_text;
    std::string second_text;
    std::string render_error;
    const bool rendered = RenderWireIds(tables, first_text, render_error) &&
                          RenderWireIds(tables, second_text, render_error);
    const auto has = [&first_text](std::string_view needle) {
      return first_text.find(needle) != std::string::npos;
    };
    test.Check(rendered && first_text == second_text && !first_text.empty() &&
                   first_text.back() == '\n' &&
                   (first_text.size() < 2 ||
                    first_text[first_text.size() - 2] != '\n') &&
                   first_text.find('\r') == std::string::npos,
               "wire-ids: double-render byte-identical, LF, one trailing "
               "newline");
    test.Check(
        rendered && has("namespace dota::wire {") &&
            has("inline constexpr std::uint32_t kWireIdRegistryVersion = "
                "1u;") &&
            has("inline constexpr std::size_t kWireMsgSpecCount = 7u;") &&
            has("struct WireMsgSpec {") &&
            has("constexpr const WireMsgSpec* FindWireId(") &&
            has("constexpr const WireMsgSpec* FindWireIdByName(") &&
            has("static_assert(WireMsgRowsAreSorted(),") &&
            has("static_assert(WireMsgRowsAreDistinct(),") &&
            has("svc_FlattenedSerializer=41"),
        "wire-ids: emitted header carries the registry contract", render_error);

    // The public spec is address-free: no offsets, no RVAs, no engine address.
    const std::size_t spec_begin = first_text.find("struct WireMsgSpec {");
    const std::size_t spec_end = spec_begin == std::string::npos
                                     ? std::string::npos
                                     : first_text.find("};", spec_begin);
    const std::string spec_block =
        spec_begin == std::string::npos || spec_end == std::string::npos
            ? std::string{}
            : first_text.substr(spec_begin, spec_end - spec_begin);
    test.Check(!spec_block.empty() &&
                   spec_block.find("offset") == std::string::npos &&
                   spec_block.find("rva") == std::string::npos &&
                   first_text.find("0x180") == std::string::npos,
               "wire-ids: public spec carries no offsets/RVAs",
               "spec block: " + spec_block);
  }
  {
    using namespace fentanyl::codegen;
    const fs::path wire_dir = FindWireBlobDir(cli);
    std::vector<WireBlob> live_blobs;
    std::string load_error;
    if (!LoadWireBlobs(wire_dir, live_blobs, load_error)) {
      test.Check(false, "wire-ids live check: blob load must not fail",
                 load_error);
    } else if (live_blobs.empty()) {
      std::fprintf(stdout,
                   "[%s] SKIP wire-ids live check: no FileDescriptorProto "
                   "blobs in %s\n",
                   kTool, PathForLog(wire_dir).c_str());
    } else {
      WireIdTables live;
      std::string error;
      std::string first_text;
      std::string second_text;
      const bool built = BuildWireIdTables(live_blobs, live, error);
      const bool valid = built && ValidateWireIdTables(live, error);
      const bool rendered = valid && RenderWireIds(live, first_text, error) &&
                            RenderWireIds(live, second_text, error);
      std::fprintf(
          stdout, "[%s] wire-ids live: rows=%llu domains=%llu source=%s\n",
          kTool,
          static_cast<unsigned long long>(live.counts.count("wire_id_rows")
                                              ? live.counts.at("wire_id_rows")
                                              : 0),
          static_cast<unsigned long long>(
              live.counts.count("wire_id_domains")
                  ? live.counts.at("wire_id_domains")
                  : 0),
          PathForLog(wire_dir).c_str());
      test.Check(valid && rendered && first_text == second_text,
                 "wire-ids: live blobs build a valid, stable registry", error);
    }
    }

  // 22. HUD collector: synthetic RTTI/VPK fixtures, pinned panel set,
  // byte stability, empty-input SKIP. HUD is NOT schema: no offsets, no
  // slots, binding by CreateInterface name only.
  {
    using namespace fentanyl::codegen;
    const auto make_class = [](const char *name, const char *parent,
                               const char *module,
                               std::vector<std::string> inheritance = {}) {
      ClassIR row;
      row.name = name;
      row.hash = Fnv1a32(std::string_view(name));
      row.module = module;
      row.parent = parent;
      row.inheritance = std::move(inheritance);
      return row;
    };

    DumpIR synthetic;
    synthetic.meta.sources["schema"] = "dump_json";
    synthetic.classes.push_back(
        make_class("CDOTA_HUD_Root", "CPanel2D", "client.dll"));
    synthetic.classes.push_back(
        make_class("CDOTA_HUD_Chat", "", "client.dll", {"CPanel2D"}));
    synthetic.classes.push_back(
        make_class("CDOTA_HUD_Chat", "", "client.dll", {"CPanel2D"}));
    synthetic.classes.push_back(make_class("CDOTA_Buff", "", "server.dll"));
    synthetic.classes.push_back(make_class("C_Foo", "", "client.dll"));

    const std::set<std::string> layouts = {
        "panorama/layout/hud.xml",
        "panorama/layout/hud_chat.xml",
        "panorama/images/hud_icon_png.vtex_c", // outside prefix, skipped
    };

    const HudTables tables = BuildHudTables(synthetic, &layouts, "cache");
    const auto count_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.counts.find(key);
      return it == tables.counts.end() ? 0 : it->second;
    };
    const auto skip_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.skips.find(key);
      return it == tables.skips.end() ? 0 : it->second;
    };

    test.Check(count_of("hud_classes") == 2 && count_of("hud_panels") == 5 &&
                   count_of("hud_panels_verified") == 4 &&
                   count_of("hud_panels_unverified") == 1 &&
                   count_of("hud_layouts") == 2,
               "hud: synthetic collector counts (classes/panels/layouts)",
               "classes=" + std::to_string(count_of("hud_classes")) +
                   " panels=" + std::to_string(count_of("hud_panels")) +
                   " layouts=" + std::to_string(count_of("hud_layouts")));
    test.Check(skip_of("hud_class_duplicate_rows") == 1 &&
                   skip_of("hud_layout_outside_prefix") == 1,
               "hud: class duplicates and off-prefix paths are counted, not kept");
    test.Check(tables.rtti_source == "dump_json" &&
                   tables.layout_source == "cache",
               "hud: source labels follow the inputs");

    const HudClassRow *root =
        FindHudClass(tables, Fnv1a32(std::string_view{"CDOTA_HUD_Root"}));
    const HudClassRow *chat =
        FindHudClass(tables, Fnv1a32(std::string_view{"CDOTA_HUD_Chat"}));
    test.Check(root != nullptr && root->base == "CPanel2D" &&
                   root->module == "client.dll" &&
                   root->name_hash ==
                       Fnv1a32(std::string_view{"CDOTA_HUD_Root"}),
               "hud: parent-stated base is recorded",
               root == nullptr ? std::string("missing") : root->base);
    test.Check(chat != nullptr && chat->base == "CPanel2D",
               "hud: inheritance-stated base is recorded",
               chat == nullptr ? std::string("missing") : chat->base);
    test.Check(
        FindHudClass(tables, Fnv1a32(std::string_view{"C_Foo"})) == nullptr &&
            FindHudClass(tables, Fnv1a32(std::string_view{"CDOTA_Buff"})) ==
                nullptr,
        "hud: non-HUD classes never enter the registry");

    bool pinned_ok = true;
    for (const std::string_view name : kHudVerifiedPanels) {
      const HudPanelRow *panel = FindHudPanel(tables, Fnv1a32(name));
      pinned_ok = pinned_ok && panel != nullptr && panel->verified &&
                  panel->name_hash == panel->id;
    }
    const HudPanelRow *shop =
        FindHudPanel(tables, Fnv1a32(kHudUnverifiedPanel));
    test.Check(pinned_ok,
               "hud: verified panel pins resolve with verified=true");
    test.Check(shop != nullptr && !shop->verified,
               "hud: shop stays UNVERIFIED (handle-fallback only)",
               shop == nullptr ? std::string("missing shop row")
                               : std::string("verified=") +
                                     (shop->verified ? "true" : "false"));
    test.Check(FindHudPanel(tables, 0xDEADBEEFu) == nullptr,
               "hud: missing panel id returns null");

    const HudLayoutRow *layout = FindHudLayout(
        tables, Fnv1a32(std::string_view{"panorama/layout/hud.xml"}));
    test.Check(layout != nullptr &&
                   layout->path_hash ==
                       Fnv1a32(std::string_view{"panorama/layout/hud.xml"}),
               "hud: layout path lookup by hash",
               layout == nullptr ? std::string("missing") : layout->path);

    // Unstated base is "unknown", never guessed.
    {
      DumpIR unstated;
      unstated.meta.sources["schema"] = "dump_json";
      unstated.classes.push_back(make_class("CDOTA_HUD_X", "", ""));
      const std::set<std::string> one = {"panorama/layout/x.xml"};
      const HudTables partial = BuildHudTables(unstated, &one, "cache");
      test.Check(partial.classes.size() == 1 &&
                     partial.classes[0].base == "unknown",
                 "hud: unstated base stays unknown");
    }

    std::string validation_error;
    test.Check(HudTablesHaveEvidence(tables) &&
                   ValidateHudTables(tables, validation_error),
               "hud: synthetic tables validate", validation_error);
    {
      HudTables tampered = tables;
      tampered.panels[0].verified = false;
      std::string error;
      test.Check(!ValidateHudTables(tampered, error),
                 "hud: a demoted verified panel is rejected", error);
    }
    {
      HudTables tampered = tables;
      for (HudPanelRow &row : tampered.panels) {
        if (row.name == std::string(kHudUnverifiedPanel)) {
          row.verified = true;
        }
      }
      std::string error;
      test.Check(!ValidateHudTables(tampered, error),
                 "hud: a verified shop row is rejected", error);
    }
    {
      HudTables tampered = tables;
      tampered.classes[0].name_hash ^= 1u;
      std::string error;
      test.Check(!ValidateHudTables(tampered, error),
                 "hud: class name_hash drift is rejected", error);
    }
    {
      HudTables tampered = tables;
      if (tampered.classes.size() > 1) {
        std::swap(tampered.classes[0], tampered.classes[1]);
      }
      std::string error;
      const bool expect_reject = tampered.classes.size() > 1;
      test.Check(!expect_reject || !ValidateHudTables(tampered, error),
                 "hud: unsorted class rows are rejected", error);
    }

    // Empty inputs: no evidence, no artifact.
    {
      DumpIR empty;
      const HudTables none = BuildHudTables(empty, nullptr, "none");
      std::string error;
      test.Check(
          !HudTablesHaveEvidence(none) && !ValidateHudTables(none, error) &&
              !RenderHudArtifact(none, error, error),
          "hud: empty inputs carry no evidence and refuse to render", error);
    }

    std::string first_text;
    std::string second_text;
    std::string render_error;
    const bool rendered = RenderHudArtifact(tables, first_text, render_error) &&
                          RenderHudArtifact(tables, second_text, render_error);
    const auto has = [&first_text](std::string_view needle) {
      return first_text.find(needle) != std::string::npos;
    };
    test.Check(rendered && first_text == second_text && !first_text.empty() &&
                   first_text.back() == '\n' &&
                   (first_text.size() < 2 ||
                    first_text[first_text.size() - 2] != '\n') &&
                   first_text.find('\r') == std::string::npos,
               "hud: double-render byte-identical, LF, one trailing newline");
    test.Check(
        rendered && has("namespace dota::hud {") &&
            has("inline constexpr std::uint32_t kHudRegistryVersion = 1u;") &&
            has("inline constexpr std::size_t kHudClassCount = 2u;") &&
            has("inline constexpr std::size_t kHudPanelCount = 5u;") &&
            has("inline constexpr std::size_t kHudLayoutCount = 2u;") &&
            has("struct HudClassSpec {") && has("struct HudPanelSpec {") &&
            has("struct HudLayoutSpec {") &&
            has("constexpr const HudPanelSpec* FindHudPanel(") &&
            has("static_assert(HudIdsAreUnique(),") &&
            has("static_assert(HudHashesMatchStrings(),") &&
            has("PanoramaUIEngine001") && has("CreateInterface"),
        "hud: emitted header carries the registry contract", render_error);

    // The artifact is address-free and slot-free: no RVA, no vtable index,
    // no build-specific slot. Hashes (0x........u) are FNV identity, not
    // addresses; image-base spellings must not appear.
    test.Check(rendered && first_text.find("0x180") == std::string::npos &&
                   first_text.find("vtable") == std::string::npos &&
                   first_text.find("slot ") == std::string::npos &&
                   first_text.find("Slot ") == std::string::npos &&
                   first_text.find("RVA") == std::string::npos &&
                   first_text.find("+0x") == std::string::npos,
               "hud: artifact carries no RVAs, vtables or slot numbers");
    }

  std::fprintf(stdout, "[%s] self-test: %d checks, %d failed\n", kTool,
               test.checks, test.failures);
  return test.failures == 0 ? kExitOk : kExitFailure;
}

} // namespace

int main(int argc, char **argv) {
  Cli cli;
  if (!ParseCli(argc, argv, cli)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, cli.error.c_str());
    PrintUsage(stderr);
    return kExitUsage;
  }
  switch (cli.action) {
  case Action::Help:
    PrintUsage(stdout);
    return kExitOk;
  case Action::Version:
    std::fprintf(stdout, "%s %s (manifest v%u, ir v%u)\n", kTool, kVersion,
                 static_cast<unsigned>(fentanyl::codegen::kManifestVersion),
                 static_cast<unsigned>(fentanyl::codegen::kIrVersion));
    return kExitOk;
  case Action::SelfTest:
    return RunSelfTest(cli);
  case Action::EmitManifest:
    return CommandEmitManifest(cli);
  case Action::CheckDrift:
    return CommandCheckDrift(cli);
  case Action::Emit:
    return CommandEmit(cli);
  case Action::None:
    break;
  }
  PrintUsage(stderr);
  return kExitUsage;
}
