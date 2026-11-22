// fenv-codegen: serializer netprops and the wire-ID half of
// --emit netprops, plus their self-test.
//
// netprops needs live DumpIR serializer rows; wire ids need engine2
// FileDescriptorProto blobs. Either half may SKIP independently and neither ever
// reports a false PASS on empty input.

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
#include "fentanyl/codegen/emit_netprops.hpp"
#include "fentanyl/codegen/emit_wire_ids.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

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

void SelfTestNetprops(TestState &test, const Cli &cli) {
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
}
