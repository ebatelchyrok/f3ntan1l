// fenv-codegen: schema surfaces (--emit script-surface / --emit blob-surface)
// and their self-test.
//
// The two surfaces are the fail-closed gate: a dump that drops a referenced
// field, or changes a pinned BLOB size, fails regen loudly (non-zero exit)
// instead of emitting a stale id.

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "discovery.hpp"
#include "emit_commands.hpp"
#include "fentanyl/codegen/emit_blob_surface.hpp"
#include "fentanyl/codegen/emit_schema.hpp"
#include "fentanyl/codegen/emit_script_surface.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

namespace {

// The 26 dump fields the committed script surface resolves, with the SDK
// value spelling the reference registry uses. Mirrors the current dump so
// the synthetic self-test IR carries representative scalar shapes.
struct SyntheticSurfaceField {
  const char *raw;
  const char *cpp;
  std::int32_t size;
  bool is_vector;
};

constexpr SyntheticSurfaceField kSyntheticSurfaceFields[] = {
    {"m_flAgility", "float", 4, false},
    {"m_flAssembledTime", "float", 4, false},
    {"m_flAttackPoint", "float", 4, false},
    {"m_bAuraApplyToCaster", "bool", 1, false},
    {"m_bAuraApplyToParent", "bool", 1, false},
    {"m_bAutoCastState", "bool", 1, false},
    {"m_fAbilityChargeRestoreTimeRemaining", "float", 4, false},
    {"m_flCreationTime", "float", 4, false},
    {"m_iCurrentXP", "int32_t", 4, false},
    {"m_nDamageType", "int32_t", 4, false},
    {"m_iDayTimeVisionRange", "int32_t", 4, false},
    {"m_bGamePaused", "bool", 1, false},
    {"m_flIntellect", "float", 4, false},
    {"m_flLastCastClickTime", "float", 4, false},
    {"m_iNightTimeVisionRange", "int32_t", 4, false},
    {"night_vision", "int32_t", 4, false},
    {"m_iPrimaryAttribute", "int32_t", 4, false},
    {"m_flProjectileSpeed", "float", 4, false},
    {"m_iProjectileSpeed", "int32_t", 4, false},
    {"m_bRecipe", "bool", 1, false},
    {"m_flRespawnTime", "float", 4, false},
    {"m_bSellable", "bool", 1, false},
    {"m_flStrength", "float", 4, false},
    {"m_bToggleState", "bool", 1, false},
    {"m_vVelocity", "Vector", 12, true},
    {"m_bIsWaitingToSpawn", "bool", 1, false},
};

fentanyl::codegen::DumpIR SyntheticSurfaceIr() {
  using namespace fentanyl::codegen;
  DumpIR ir;
  for (const SyntheticSurfaceField &field : kSyntheticSurfaceFields) {
    FieldIR row;
    row.name = field.raw;
    row.hash = Fnv1a32(field.raw);
    row.type_name = field.cpp;
    row.canonical.kind =
        field.is_vector ? TypeKind::Rich : TypeKind::Primitive;
    row.canonical.cpp = field.is_vector ? "Vector" : field.cpp;
    row.canonical.size = field.size;
    row.wire_size = field.size;
    row.module = "server.dll";
    row.class_name = "C_DOTA_BaseNPC";
    ir.fields.push_back(row);
  }
  return ir;
}

void PrintSurfaceSkips(
    const std::map<std::string, std::int64_t> &skips, const char *prefix) {
  for (const auto &[key, count] : skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] %s-skip: %s=%lld\n", kTool, prefix,
                   key.c_str(), static_cast<long long>(count));
    }
  }
}

} // namespace

int CommandEmitScriptSurface(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated script surface "
                 "under sdk/include (%s); pass --out-dir for a build artifact "
                 "path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  diag.PrintTo(stderr, kTool);
  PrintReportWarnings(pipeline.report);
  const fentanyl::codegen::SchemaTables schema =
      fentanyl::codegen::BuildSchemaTables(pipeline.normalized);
  const fentanyl::codegen::ScriptSurfaceOverrides overrides =
      fentanyl::codegen::LoadScriptSurfaceOverrides(cli.repo_root);
  const std::vector<std::string> referenced =
      fentanyl::codegen::ScanScriptSurfaceReferences(cli.repo_root);
  fentanyl::codegen::ScriptSurfaceTables tables;
  std::string error;
  if (!fentanyl::codegen::BuildScriptSurfaceTables(schema, overrides,
                                                   referenced, tables, error)) {
    std::fprintf(stderr, "[%s] ERROR: script-surface: %s\n", kTool,
                 error.c_str());
    return kExitFailure;
  }
  PrintSurfaceSkips(tables.skips, "script-surface");
  std::size_t bytes = 0;
  if (!fentanyl::codegen::WriteScriptSurfaceArtifact(tables, cli.out_dir, bytes,
                                                     error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::fprintf(stdout, "[%s] emit script-surface: entries=%zu\n", kTool,
               tables.entries.size());
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
               fentanyl::codegen::PathForLog(
                   cli.out_dir /
                   fentanyl::codegen::kScriptSurfaceArtifactName)
                   .c_str(),
               bytes);
  return kExitOk;
}

int CommandEmitBlobSurface(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated blob surface "
                 "under sdk/include (%s); pass --out-dir for a build artifact "
                 "path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  diag.PrintTo(stderr, kTool);
  PrintReportWarnings(pipeline.report);
  fentanyl::codegen::BlobSurfaceTables tables;
  std::string error;
  if (!fentanyl::codegen::BuildBlobSurfaceTables(pipeline.normalized, tables,
                                                 error)) {
    std::fprintf(stderr, "[%s] ERROR: blob-surface: %s\n", kTool,
                 error.c_str());
    return kExitFailure;
  }
  PrintSurfaceSkips(tables.skips, "blob-surface");
  std::size_t bytes = 0;
  if (!fentanyl::codegen::WriteBlobSurfaceArtifact(tables, cli.out_dir, bytes,
                                                   error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::fprintf(stdout, "[%s] emit blob-surface: entries=%zu\n", kTool,
               tables.entries.size());
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
               fentanyl::codegen::PathForLog(
                   cli.out_dir / fentanyl::codegen::kBlobSurfaceArtifactName)
                   .c_str(),
               bytes);
  return kExitOk;
}

void SelfTestScriptSurface(TestState &test, const Cli &cli) {
  // 26. Script surface: fail-closed alias resolution over the normalized
  // scalar registry, deterministic rendering and byte parity with the
  // committed header.
  using namespace fentanyl::codegen;
  {
    // Derivation mirrors field_to_method_name (prefix strip + PascalCase).
    DumpIR ir;
    const auto add_scalar = [&ir](const char *raw, const char *cpp,
                                  std::int32_t size) {
      FieldIR row;
      row.name = raw;
      row.hash = Fnv1a32(raw);
      row.type_name = cpp;
      row.canonical.kind = TypeKind::Primitive;
      row.canonical.cpp = cpp;
      row.canonical.size = size;
      row.wire_size = size;
      row.module = "server.dll";
      row.class_name = "C_DOTA_BaseNPC";
      ir.fields.push_back(row);
    };
    add_scalar("m_flAttackPoint", "float", 4);
    add_scalar("m_iProjectileSpeed", "int32_t", 4);
    add_scalar("m_flProjectileSpeed", "float", 4);
    const SchemaTables schema = BuildSchemaTables(ir);
    ScriptSurfaceOverrides overrides;
    overrides.loaded = true;
    overrides.aliases["m_iProjectileSpeed"] = "ProjectileSpeedInt";
    overrides.ordered.emplace_back("m_iProjectileSpeed", "ProjectileSpeedInt");
    overrides.aliases["m_flProjectileSpeed"] = "ProjectileSpeed";
    overrides.ordered.emplace_back("m_flProjectileSpeed", "ProjectileSpeed");
    std::vector<std::string> referenced = {"AttackPoint", "ProjectileSpeed",
                                           "ProjectileSpeedInt"};
    ScriptSurfaceTables tables;
    std::string error;
    const bool ok = BuildScriptSurfaceTables(schema, overrides, referenced,
                                             tables, error);
    test.Check(ok && tables.entries.size() == 3, "script-surface: resolves",
               error);
    bool order_ok = ok && tables.entries.size() == 3 &&
                    tables.entries[0].alias == "AttackPoint" &&
                    tables.entries[1].alias == "ProjectileSpeed" &&
                    tables.entries[2].alias == "ProjectileSpeedInt";
    test.Check(order_ok, "script-surface: sorted by alias, override wins");
    bool ident_ok = order_ok && tables.entries[0].ident == "m_flAttackPoint" &&
                    tables.entries[1].ident == "m_flProjectileSpeed" &&
                    tables.entries[2].ident == "m_iProjectileSpeed" &&
                    tables.entries[2].hash == Fnv1a32("m_iProjectileSpeed");
    test.Check(ident_ok, "script-surface: FieldId ident + FNV-1a hash");
  }
  {
    // Fail-closed paths: each bad input set fails with an explanation.
    DumpIR ir;
    FieldIR row;
    row.name = "m_flAttackPoint";
    row.type_name = "float";
    row.canonical.kind = TypeKind::Primitive;
    row.canonical.cpp = "float";
    row.canonical.size = 4;
    row.wire_size = 4;
    ir.fields.push_back(row);
    const SchemaTables schema = BuildSchemaTables(ir);

    ScriptSurfaceOverrides overrides;
    overrides.loaded = true;
    overrides.aliases["m_flMissing"] = "Missing";
    overrides.ordered.emplace_back("m_flMissing", "Missing");
    ScriptSurfaceTables tables;
    std::string error;
    test.Check(!BuildScriptSurfaceTables(schema, overrides, {"AttackPoint"},
                                         tables, error) &&
                   !error.empty(),
               "script-surface: override without a dump field fails");

    {
      ScriptSurfaceOverrides good;
      good.loaded = true;
      std::string nested_error;
      test.Check(!BuildScriptSurfaceTables(schema, good, {"Nope"}, tables,
                                           nested_error) &&
                     !nested_error.empty(),
                 "script-surface: referenced alias without a field fails");
    }
    {
      ScriptSurfaceOverrides bad_ident;
      bad_ident.loaded = true;
      bad_ident.aliases["m_flAttackPoint"] = "9lives";
    bad_ident.ordered.emplace_back("m_flAttackPoint", "9lives");
      std::string nested_error;
      test.Check(!BuildScriptSurfaceTables(schema, bad_ident, {"AttackPoint"},
                                           tables, nested_error) &&
                     !nested_error.empty(),
                 "script-surface: non-identifier alias fails");
    }
    {
      ScriptSurfaceOverrides api;
      api.loaded = true;
      api.aliases["m_flAttackPoint"] = "Read";
    api.ordered.emplace_back("m_flAttackPoint", "Read");
      std::string nested_error;
      test.Check(!BuildScriptSurfaceTables(schema, api, {"AttackPoint"}, tables,
                                           nested_error) &&
                     !nested_error.empty(),
                 "script-surface: API-symbol alias fails");
    }
    {
      // A used alias whose override names no dump field fails before any
      // sharing check runs (fail-closed ordering: missing fields first).
      DumpIR two;
      two.fields.push_back(row);
      const SchemaTables two_schema = BuildSchemaTables(two);
      ScriptSurfaceOverrides both;
      both.loaded = true;
      both.aliases["m_flImaginary"] = "AttackPoint";
    both.ordered.emplace_back("m_flImaginary", "AttackPoint");
      std::string nested_error;
      test.Check(!BuildScriptSurfaceTables(two_schema, both,
                                           {"PointA", "AttackPoint"}, tables,
                                           nested_error),
                 "script-surface: override of missing field fails first");
    }
    {
      // Missing alias data and empty dumps fail instead of guessing.
      ScriptSurfaceOverrides missing;
      std::string nested_error;
      test.Check(!BuildScriptSurfaceTables(schema, missing, {"AttackPoint"},
                                           tables, nested_error),
                 "script-surface: missing alias JSON fails");
      DumpIR empty_ir;
      ScriptSurfaceOverrides good;
      good.loaded = true;
      test.Check(!BuildScriptSurfaceTables(BuildSchemaTables(empty_ir), good,
                                           {"AttackPoint"}, tables,
                                           nested_error),
                 "script-surface: empty dump fails");
      test.Check(!BuildScriptSurfaceTables(schema, good, {}, tables,
                                           nested_error),
                 "script-surface: no live reference fails");
    }
  }
  {
    // Empty tables never render; rendering is deterministic.
    ScriptSurfaceTables empty;
    std::string first_text;
    std::string second_text;
    std::string error;
    test.Check(!RenderScriptSurface(empty, first_text, error) && !error.empty(),
               "script-surface: empty tables refuse to render");
    const DumpIR ir = SyntheticSurfaceIr();
    const SchemaTables schema = BuildSchemaTables(ir);
    const ScriptSurfaceOverrides overrides =
        LoadScriptSurfaceOverrides(cli.repo_root);
    test.Check(overrides.loaded, "script-surface: alias JSON loads",
               overrides.error);
    const std::vector<std::string> referenced =
        ScanScriptSurfaceReferences(cli.repo_root);
    ScriptSurfaceTables tables;
    const bool built = BuildScriptSurfaceTables(schema, overrides, referenced,
                                                tables, error);
    test.Check(built, "script-surface: synthetic dump + live scan resolves",
               error + " (refs=" + std::to_string(referenced.size()) + ")");
    const bool rendered =
        built && RenderScriptSurface(tables, first_text, error) &&
        RenderScriptSurface(tables, second_text, error);
    test.Check(rendered && first_text == second_text && !first_text.empty() &&
                   first_text.back() == '\n',
               "script-surface: double-render byte-identical", error);
  }
  {
    // Byte parity with the committed header (no dump needed: the synthetic
    // dump carries every committed raw field, the scan is the live repo).
    const DumpIR ir = SyntheticSurfaceIr();
    const SchemaTables schema = BuildSchemaTables(ir);
    const ScriptSurfaceOverrides overrides =
        LoadScriptSurfaceOverrides(cli.repo_root);
    const std::vector<std::string> referenced =
        ScanScriptSurfaceReferences(cli.repo_root);
    ScriptSurfaceTables tables;
    std::string error;
    std::string rendered;
    const bool built = BuildScriptSurfaceTables(schema, overrides, referenced,
                                                tables, error) &&
                       RenderScriptSurface(tables, rendered, error);
    std::string committed;
    std::string read_error;
    const bool read = ReadTextFileUtf8(
        cli.repo_root / "sdk" / "include" / "dota" / "generated" /
            kScriptSurfaceArtifactName,
        committed, read_error);
    test.Check(built && read && NormalizeNewlines(rendered) ==
                                    NormalizeNewlines(committed),
               "script-surface: byte-identical to the committed header",
               built ? (read ? ("entries=" +
                                std::to_string(tables.entries.size()))
                             : read_error)
                     : error);
    const ScriptSurfaceParity parity = CheckCommittedScriptSurfaceParity(
        tables, cli.repo_root / "sdk" / "include" / "dota" / "generated");
    std::string detail;
    if (parity.available) {
      detail = "matched " + std::to_string(parity.matched) + "/" +
               std::to_string(parity.committed) + " missing " +
               std::to_string(parity.missing) + " extra " +
               std::to_string(parity.extra) + " mismatched " +
               std::to_string(parity.mismatched);
      for (const std::string &mismatch : parity.mismatches) {
        detail += " | " + mismatch;
      }
    } else {
      detail = parity.reason;
    }
    test.Check(parity.available && parity.mismatched == 0 &&
                   parity.missing == 0 && parity.extra == 0 &&
                   parity.matched == parity.committed && parity.committed > 0,
               "script-surface: committed-header parity (no drift)", detail);
  }
  {
    // Dump-backed parity (skipped without a dump): a full dump must resolve
    // every committed row with no missing/extra rows.
    fs::path dump = cli.dump_dir;
    if (dump.empty() || !PathIsFile(dump / "_all-modules.json")) {
      dump = FindRepoDumpDir(cli.repo_root);
    }
    const fs::path committed =
        cli.repo_root / "sdk" / "include" / "dota" / "generated";
    if (dump.empty() || !PathIsFile(dump / "_all-modules.json") ||
        !PathIsDirectory(committed)) {
      std::fprintf(stdout,
                   "[%s] SKIP script-surface parity: no schema dump with "
                   "_all-modules.json (pass --dump-dir)\n",
                   kTool);
    } else {
      LoadOptions options;
      options.repo_root = cli.repo_root;
      options.dump_dir = dump;
      options.allow_env = false;
      DiagSink diag;
      DumpIR loaded = LoadIr(options, diag);
      NormalizeReport report;
      DumpIR normalized = Normalize(std::move(loaded), report);
      const SchemaTables schema = BuildSchemaTables(normalized);
      const ScriptSurfaceOverrides overrides =
          LoadScriptSurfaceOverrides(cli.repo_root);
      const std::vector<std::string> referenced =
          ScanScriptSurfaceReferences(cli.repo_root);
      ScriptSurfaceTables tables;
      std::string error;
      const bool built = BuildScriptSurfaceTables(schema, overrides, referenced,
                                                  tables, error);
      const ScriptSurfaceParity parity =
          built ? CheckCommittedScriptSurfaceParity(tables, committed)
                : ScriptSurfaceParity();
      std::string detail = built ? ("matched " +
                                    std::to_string(parity.matched) + "/" +
                                    std::to_string(parity.committed) +
                                    " missing " + std::to_string(parity.missing) +
                                    " extra " + std::to_string(parity.extra) +
                                    " mismatched " +
                                    std::to_string(parity.mismatched))
                                 : error;
      const bool complete =
          built && SourceOf(normalized, "schema") == "dump_json";
      const bool ok =
          built && parity.available && parity.mismatched == 0 &&
          parity.matched == parity.committed && parity.committed > 0 &&
          (!complete || (parity.missing == 0 && parity.extra == 0));
      if (parity.available) {
        std::fprintf(stdout, "[%s] script-surface parity: %s\n", kTool,
                     detail.c_str());
      }
      test.Check(ok, "script-surface: dump-backed committed parity", detail);
    }
  }
}

void SelfTestBlobSurface(TestState &test, const Cli &cli) {
  // 27. Blob surface: pinned (alias, raw, size) rows resolve against dump
  // wire sizes, fail closed on rename/size drift, and render byte-identical
  // to the committed header.
  using namespace fentanyl::codegen;
  const auto blob_ir = [](std::int32_t size) {
    DumpIR ir;
    FieldIR row;
    row.name = "m_CurrentQueuedOrder";
    row.hash = Fnv1a32("m_CurrentQueuedOrder");
    row.type_name = "CUtlVector<CUtlVector<...>>";
    row.canonical.kind = TypeKind::Unknown;
    row.wire_size = size;
    row.module = "server.dll";
    row.class_name = "C_DOTA_BaseNPC";
    ir.fields.push_back(row);
    return ir;
  };
  {
    BlobSurfaceTables tables;
    std::string error;
    test.Check(BuildBlobSurfaceTables(blob_ir(64), tables, error) &&
                   tables.entries.size() == 1 &&
                   tables.entries[0].alias == "CurrentQueuedOrder" &&
                   tables.entries[0].raw_name == "m_CurrentQueuedOrder" &&
                   tables.entries[0].size == 64,
               "blob-surface: 64B pin resolves", error);
  }
  {
    // Rename/size drift fails closed with an explanation.
    BlobSurfaceTables tables;
    std::string error;
    test.Check(!BuildBlobSurfaceTables(blob_ir(72), tables, error) &&
                   error.find("changed size") != std::string::npos,
               "blob-surface: size drift fails");
    DumpIR renamed;
    FieldIR row;
    row.name = "m_CurrentQueuedOrder2";
    row.wire_size = 64;
    renamed.fields.push_back(row);
    test.Check(!BuildBlobSurfaceTables(renamed, tables, error) &&
                   error.find("lost schema field") != std::string::npos,
               "blob-surface: rename fails");
    DumpIR empty_ir;
    test.Check(!BuildBlobSurfaceTables(empty_ir, tables, error),
               "blob-surface: empty dump fails");
  }
  {
    // Rendering is deterministic and byte-identical to the committed header
    // (the text depends only on the pins, the dump only gates admission).
    BlobSurfaceTables tables;
    std::string error;
    std::string first_text;
    std::string second_text;
    const bool built = BuildBlobSurfaceTables(blob_ir(64), tables, error);
    const bool rendered =
        built && RenderBlobSurface(tables, first_text, error) &&
        RenderBlobSurface(tables, second_text, error);
    test.Check(rendered && first_text == second_text && !first_text.empty() &&
                   first_text.back() == '\n',
               "blob-surface: double-render byte-identical", error);
    std::string committed;
    std::string read_error;
    const bool read = ReadTextFileUtf8(
        cli.repo_root / "sdk" / "include" / "dota" / "generated" /
            kBlobSurfaceArtifactName,
        committed, read_error);
    test.Check(rendered && read && NormalizeNewlines(first_text) ==
                                       NormalizeNewlines(committed),
               "blob-surface: byte-identical to the committed header",
               rendered ? (read ? std::string() : read_error) : error);
    BlobSurfaceTables empty;
    test.Check(!RenderBlobSurface(empty, first_text, error) && !error.empty(),
               "blob-surface: empty tables refuse to render");
    const BlobSurfaceParity parity = CheckCommittedBlobSurfaceParity(
        tables, cli.repo_root / "sdk" / "include" / "dota" / "generated");
    test.Check(parity.available && parity.mismatched == 0 &&
                   parity.missing == 0 && parity.extra == 0 &&
                   parity.matched == parity.committed && parity.committed > 0,
               "blob-surface: committed-header parity (no drift)",
               parity.available
                   ? ("matched " + std::to_string(parity.matched) + "/" +
                      std::to_string(parity.committed))
                   : parity.reason);
  }
}
