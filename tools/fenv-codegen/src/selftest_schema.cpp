// fenv-codegen: schema registries (--emit schema-*) and their self-test.
//
// The registry emitter refuses to write an empty-but-plausible header and to
// write under sdk/include; the self-test pins the canonical mapping, the
// fixture shapes, byte stability and (when a dump is present) parity against
// the committed registries.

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

#include "discovery.hpp"
#include "emit_commands.hpp"
#include "fentanyl/codegen/emit_schema.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

namespace {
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
} // namespace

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

void SelfTestSchema(TestState &test, const Cli &cli,
                    const GoldenFixture &fixture) {
  const PipelineRun &first = fixture.run;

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
        const char *names[4] = {"fields", "arrays", "blobs", "strings"};
        for (std::size_t fi = 0; fi < 4; ++fi) {
          const SchemaParityFamily *family = families[fi];
          for (std::size_t i = 0; i < family->mismatches.size() && i < 2; ++i) {
            detail += " | " + family->mismatches[i];
          }
          for (const std::string &n : family->missing_names) {
            detail += std::string(" | ") + names[fi] + "-missing:" + n;
          }
          for (const std::string &n : family->extra_names) {
            detail += std::string(" | ") + names[fi] + "-extra:" + n;
          }
        }
      }
      // A `_all-modules.json` covers every dumped module, so its tables must
      // equal the committed registries: no value mismatch, no missing row, no
      // extra row. Overlap-only success (`matched == compared`) is not
      // enough. The project's own live dump is a different row universe by
      // design (fuller schema, majority votes resolve shared names
      // differently), so its parity stays report-only: the numbers print
      // every run, but only availability and overlap gate the check.
      const bool complete = SourceOf(normalized, "schema") == "dump_json";
      const bool overlap =
          parity.available && parity.Compared() > 0 &&
          parity.fields.compared > 0 && parity.arrays.compared > 0 &&
          parity.blobs.compared > 0 && parity.strings.compared > 0;
      const bool strict =
          overlap && parity.Matched() == parity.Compared() &&
          parity.Mismatched() == 0 && parity.Missing() == 0 &&
          parity.Extra() == 0;
      const bool ok = complete ? strict : overlap;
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
}
