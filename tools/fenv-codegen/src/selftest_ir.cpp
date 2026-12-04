// fenv-codegen: IR loader self-test (fenv DumpIR, offline PE probe IR and the
// numeric hardening contract).
//
// The offline PE probe must never be treated as a live schema source: modules
// and interfaces survive, schema rows do not.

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

#include "fentanyl/codegen/emit_schema.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

void SelfTestIr(TestState &test, const GoldenFixture &fixture) {
  const fs::path &golden = fixture.root;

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
    test.Check(run.ok && SourceOf(ir, "schema") == "fenv_ir" &&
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

  // 17b. Additive IR v2 collections: parse -> adapt -> normalize -> hashes.
  {
    using namespace fentanyl::codegen;
    const fs::path root = golden.parent_path() / "fenv_ir_v2";
    const PipelineRun run = RunOnce(root, root / "dump", root / "missing-vpk",
                                    root / "missing-cache");
    const DumpIR &ir = run.normalized;
    const auto skip_of = [&ir](const char *key) -> std::int64_t {
      const auto it = ir.meta.skips.find(key);
      return it == ir.meta.skips.end() ? 0 : it->second;
    };
    const bool slots_ok =
        ir.slots.size() == 1 &&
        ir.slots[0].class_name == "C_Foo" &&
        ir.slots[0].class_hash == Fnv1a32("C_Foo") &&
        ir.slots[0].name == "GetHealth" &&
        ir.slots[0].hash == Fnv1a32("GetHealth") &&
        ir.slots[0].index == 3 &&
        ir.slots[0].kind == fenv::SlotKind::Virtual;
    const bool accessors_ok =
        ir.static_accessors.size() == 1 &&
        ir.static_accessors[0].field_name == "s_pInstance" &&
        ir.static_accessors[0].field_hash == Fnv1a32("s_pInstance") &&
        ir.static_accessors[0].type_name == "C_Foo*";
    const bool convars_ok =
        ir.convars.size() == 1 && ir.convars[0].name == "dota_test_cvar" &&
        ir.convars[0].hash == Fnv1a32("dota_test_cvar") &&
        ir.convars[0].type_name == "int" &&
        ir.convars[0].default_value == "1" && ir.convars[0].flags == 8192;
    const bool events_ok =
        ir.gameevents_ex.size() == 1 &&
        ir.gameevents_ex[0].name == "player_death" &&
        ir.gameevents_ex[0].id == 42 &&
        ir.gameevents_ex[0].keys.size() == 2 &&
        ir.gameevents_ex[0].keys[0].first == "userid" &&
        ir.gameevents_ex[0].keys[0].second == "short" &&
        ir.gameevents_ex[0].keys[1].first == "victim";
    const bool resources_ok =
        ir.resources.size() == 1 &&
        ir.resources[0].name == "ResourceSystem_001" &&
        ir.resources[0].obtain == "create-interface" &&
        ir.resources[0].in_dump;
    const bool huds_ok = ir.huds.size() == 1 && ir.huds[0].name == "HudRoot" &&
                         ir.huds[0].kind == "panel" &&
                         ir.huds[0].base == "Panel" && ir.huds[0].verified;
    test.Check(run.ok && slots_ok && accessors_ok && convars_ok && events_ok &&
                   resources_ok && huds_ok &&
                   SourceOf(ir, "slots") == "fenv_ir" &&
                   SourceOf(ir, "convars") == "fenv_ir" &&
                   SourceOf(ir, "gameevents_ex") == "fenv_ir" &&
                   SourceOf(ir, "resources") == "fenv_ir" &&
                   SourceOf(ir, "huds") == "fenv_ir",
               "fenv-ir v2: additive collections survive parse/adapt/normalize",
               "slots=" + std::to_string(ir.slots.size()) +
                   " accessors=" + std::to_string(ir.static_accessors.size()) +
                   " convars=" + std::to_string(ir.convars.size()) +
                   " events=" + std::to_string(ir.gameevents_ex.size()) +
                   " resources=" + std::to_string(ir.resources.size()) +
                   " huds=" + std::to_string(ir.huds.size()));
    test.Check(skip_of("slot_unnamed") == 1 &&
                   skip_of("convar_unnamed") == 1 &&
                   skip_of("duplicate_slots") == 1,
               "fenv-ir v2: unnamed rows are counted and exact duplicates are "
               "deduped",
               "slot_unnamed=" + std::to_string(skip_of("slot_unnamed")) +
                   " convar_unnamed=" + std::to_string(skip_of("convar_unnamed")) +
                   " duplicate_slots=" + std::to_string(skip_of("duplicate_slots")));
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
  // 18b. Mirror scope: only (module, class) pairs declared via SCHEMA_CLASS
  // in <dump>/internal-sdk survive; the rest is filtered with loud skips.
  {
    using namespace fentanyl::codegen;
    const fs::path root = golden.parent_path() / "scope";
    const PipelineRun run = RunOnce(root, root / "dump", root / "missing-vpk",
                                    root / "missing-cache");
    const DumpIR &ir = run.normalized;
    const auto skip_of = [&ir](const char *key) -> std::int64_t {
      const auto it = ir.meta.skips.find(key);
      return it == ir.meta.skips.end() ? 0 : it->second;
    };
    bool has_in_scope = false;
    bool has_out_scope = false;
    for (const ClassIR &cls : ir.classes) {
      if (cls.name == "C_InScope") {
        has_in_scope = true;
      } else if (cls.name == "C_OutScope") {
        has_out_scope = true;
      }
    }
    const bool module_trimmed =
        ir.modules.size() == 1 && ir.modules[0].name == "client.dll" &&
        ir.modules[0].class_count == 1 && ir.modules[0].field_count == 1;
    test.Check(run.ok && SourceOf(ir, "schema") == "dump_json" &&
                   has_in_scope && !has_out_scope && ir.classes.size() == 1 &&
                   ir.fields.size() == 1 &&
                   ir.fields[0].name == "m_nValue" && module_trimmed &&
                   skip_of("class_out_of_scope") == 1 &&
                   skip_of("field_out_of_scope") == 1 &&
                   skip_of("mirror_scope_missing") == 0,
               "ir: mirror scope keeps SCHEMA_CLASS rows, drops the rest");
  }
}
