// fenv-codegen: core contract checks + the manifest/drift commands.
//
// Covers the hash and canonical-type contracts, the deterministic JSON writer,
// the golden fixture (byte-exact manifest), normalize semantics, degraded
// sources and the committed-header fallback path. Order matters: RunSelfTest
// calls these groups in the original block order.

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

#include "commands.hpp"
#include "fentanyl/codegen/emit_manifest.hpp"
#include "fentanyl/codegen/ir.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/json_io.hpp"
#include "fentanyl/codegen/normalize.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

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

void SelfTestCore(TestState &test, const GoldenFixture &fixture) {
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
  const fs::path &golden = fixture.root;
  const PipelineRun &first = fixture.run;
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
}
