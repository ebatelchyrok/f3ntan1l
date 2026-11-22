// fenv-codegen: serializer netprops and the wire-ID half of
// --emit netprops, plus their self-test.
//
// netprops needs live DumpIR serializer rows; wire ids need engine2
// FileDescriptorProto blobs. Either half may SKIP independently and neither
// ever reports a false PASS on empty input.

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

namespace {

std::size_t CountShardRowAsserts(std::string_view text) {
  constexpr std::string_view kNeedle = "].class_hash == Fnv1a32(kNetpropSpecs[";
  std::size_t count = 0;
  std::size_t at = text.find(kNeedle);
  while (at != std::string_view::npos) {
    ++count;
    at = text.find(kNeedle, at + kNeedle.size());
  }
  return count;
}

} // namespace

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
  std::size_t max_shard_bytes = 0;
  std::vector<fentanyl::codegen::NetpropShard> shards;
  if (!fentanyl::codegen::WriteNetpropsArtifact(
          tables, cli.out_dir, bytes, error, &shards, &max_shard_bytes)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  for (const fentanyl::codegen::NetpropShard &shard : shards) {
    std::fprintf(
        stdout, "[%s] netprop-shard: %s rows=%zu bytes=%zu\n", kTool,
        fentanyl::codegen::PathForLog(cli.out_dir / shard.relative_path)
            .c_str(),
        shard.row_count, shard.emitted_bytes);
  }
  const auto count_of = [&tables](const char *key) -> unsigned long long {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end()
               ? 0ull
               : static_cast<unsigned long long>(it->second);
  };
  std::fprintf(
      stdout,
      "[%s] emit netprops: rows=%llu classes=%llu field_keys=%llu "
      "encoders=%llu groups=%llu callbacks=%llu duplicates=%llu "
      "shards=%zu max_shard_bytes=%zu\n",
      kTool, count_of("netprop_rows"), count_of("netprop_classes"),
      count_of("netprop_field_keys"), count_of("netprop_encoders"),
      count_of("netprop_user_groups"), count_of("netprop_change_callbacks"),
      count_of("netprop_duplicate_rows"), shards.size(), max_shard_bytes);
  std::fprintf(stdout,
               "[%s] wrote %s (%zu bytes incl. umbrella/types/shards)\n", kTool,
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
           std::int32_t poly, std::uint32_t offset, const char *path,
           const char *module = "networksystem.dll") {
          fenv::NetpropIR row;
          row.module = module;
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
    // Same emitted fields, different private engine priority: the generated
    // NetpropSpec has no priority member, so this must collapse to one row.
    synthetic.serializer_netprops.push_back(
        make_row("C_Foo", "m_iHealth", "int32", 0x10u, 8u, 0u, 4u, "int",
                 "default", 0, "", 0u, 0u, 0, 12u, ""));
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
                   count_of("netprop_duplicate_rows") == 2,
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

    std::vector<NetpropArtifactFile> first_files;
    std::vector<NetpropArtifactFile> second_files;
    std::vector<NetpropShard> first_shards;
    std::vector<NetpropShard> second_shards;
    std::string render_error;
    const bool rendered = RenderNetpropShardFiles(tables, first_files,
                                                  first_shards, render_error) &&
                          RenderNetpropShardFiles(tables, second_files,
                                                  second_shards, render_error);
    bool same_files = rendered && first_files.size() == second_files.size() &&
                      first_shards.size() == second_shards.size();
    for (std::size_t i = 0; same_files && i < first_files.size(); ++i) {
      same_files =
          first_files[i].relative_path == second_files[i].relative_path &&
          first_files[i].text == second_files[i].text;
    }
    test.Check(
        rendered && same_files && !first_files.empty() &&
            first_files.front().text.back() == '\n' &&
            first_files.front().text.find('\r') == std::string::npos,
        "netprops: double render is byte-identical (umbrella, types, shards)");
    test.Check(rendered && first_files.size() == 3 &&
                   first_shards.size() == 1 && first_shards[0].first_row == 0 &&
                   first_shards[0].row_count == 4 &&
                   first_shards[0].stem == "networksystem" &&
                   first_shards[0].part == 0,
               "netprops: synthetic registry renders umbrella + types + one "
               "module shard",
               rendered ? std::to_string(first_files.size()) + " files / " +
                              std::to_string(first_shards.size()) + " shards"
                        : render_error);

    std::string layout_error;
    test.Check(rendered && ValidateNetpropsLayout(tables, first_files,
                                                  first_shards, layout_error),
               "netprops: sharded layout passes the structural gate",
               layout_error);

    const std::string umbrella_text =
        first_files.empty() ? std::string() : first_files[0].text;
    const std::string types_text =
        first_files.size() < 2 ? std::string() : first_files[1].text;
    const std::string shard_text =
        first_files.size() < 3 ? std::string() : first_files[2].text;
    const auto umbrella_has = [&umbrella_text](std::string_view needle) {
      return umbrella_text.find(needle) != std::string::npos;
    };
    test.Check(
        rendered && umbrella_has("namespace dota::netprops {") &&
            umbrella_has("kNetpropRegistryVersion = 2u;") &&
            umbrella_has("kNetpropSpecCount = 4u;") &&
            umbrella_has("kNetpropShardCount = 1u;") &&
            umbrella_has("struct NetpropShardView {") &&
            umbrella_has("constexpr const NetpropSpec* FindNetprop(") &&
            umbrella_has("constexpr NetpropClassRange FindNetpropByClass(") &&
            umbrella_has("NetpropShardSpecTotal() == kNetpropSpecCount") &&
            umbrella_has("NetpropShardsAreOrdered()") &&
            umbrella_has("NetpropShardsAreDistinct()") &&
            umbrella_has("NetpropIndicesAt(") &&
            umbrella_has("#include \"netprops/netprop_types.gen.hpp\"") &&
            umbrella_has(
                "#include \"netprops/networksystem/part-000.gen.hpp\"") &&
            umbrella_text.find("struct NetpropSpec {") == std::string::npos &&
            umbrella_text.find("static_assert(kNetpropSpecs[") ==
                std::string::npos,
        "netprops: umbrella is include-only and carries the shard contract",
        render_error);
    test.Check(rendered &&
                   types_text.find("namespace dota::netprops {") !=
                       std::string::npos &&
                   types_text.find("struct NetpropSpec {") !=
                       std::string::npos &&
                   types_text.find("struct NetpropEngineIndices {") !=
                       std::string::npos &&
                   types_text.find("constexpr bool NetpropSameRow(") !=
                       std::string::npos,
               "netprops: shared types header owns NetpropSpec and helpers",
               render_error);
    test.Check(
        rendered &&
            shard_text.compare(0, std::string("#pragma once").size(),
                               "#pragma once") == 0 &&
            shard_text.find("#include \"netprops/netprop_types.gen.hpp\"") !=
                std::string::npos &&
            shard_text.find(
                "namespace dota::netprops::detail::shard_networksystem_000 "
                "{") != std::string::npos &&
            shard_text.find("inline constexpr std::size_t kNetpropSpecCount = "
                            "4u;") != std::string::npos &&
            shard_text.find("static_assert(NetpropShardRowsAreSorted(),") !=
                std::string::npos &&
            shard_text.find("static_assert(NetpropShardRowsAreDistinct(),") !=
                std::string::npos &&
            shard_text.find("kNetpropEngineIndices[] = {") !=
                std::string::npos &&
            shard_text.find(": field_path != class.field\");") !=
                std::string::npos,
        "netprops: shard carries its count pin, row asserts and engine indices",
        render_error);
    test.Check(rendered &&
                   std::count(shard_text.begin(), shard_text.end(), '\n') > 0 &&
                   CountShardRowAsserts(shard_text) == 4,
               "netprops: every shard row keeps its three compile-time asserts",
               std::to_string(CountShardRowAsserts(shard_text)));

    // Public spec must stay address-free: no storage offset, no RVA, no engine
    // address. Engine indices exist only in detail::.
    const std::size_t spec_begin = types_text.find("struct NetpropSpec {");
    const std::size_t spec_end = spec_begin == std::string::npos
                                     ? std::string::npos
                                     : types_text.find("};", spec_begin);
    const std::string spec_block =
        spec_begin == std::string::npos || spec_end == std::string::npos
            ? std::string{}
            : types_text.substr(spec_begin, spec_end - spec_begin);
    test.Check(!spec_block.empty() &&
                   spec_block.find("offset") == std::string::npos &&
                   spec_block.find("rva") == std::string::npos &&
                   (first_files.size() < 3 ||
                    first_files[2].text.find("0x180") == std::string::npos),
               "netprops: public spec carries no offsets/RVAs",
               "spec block: " + spec_block);

    // Per-module directory + part split: a small budget must cut at class
    // boundaries while both module directories survive.
    {
      DumpIR multi;
      multi.serializer_netprops.push_back(
          make_row("C_CliA", "m_a", "int32", 0u, 8u, 0u, 0u, "", "", 0, "", 0u,
                   0u, 0, 0u, "", "client.dll"));
      multi.serializer_netprops.push_back(
          make_row("C_CliA", "m_b", "int32", 0u, 8u, 0u, 0u, "", "", 0, "", 0u,
                   0u, 0, 0u, "", "client.dll"));
      multi.serializer_netprops.push_back(
          make_row("C_CliB", "m_c", "int32", 0u, 8u, 0u, 0u, "", "", 0, "", 0u,
                   0u, 0, 0u, "", "client.dll"));
      multi.serializer_netprops.push_back(
          make_row("C_AnimA", "m_d", "int32", 0u, 8u, 0u, 0u, "", "", 0, "", 0u,
                   0u, 0, 0u, "", "animationsystem.dll"));
      multi.serializer_netprops.push_back(
          make_row("C_AnimB", "m_e", "int32", 0u, 8u, 0u, 0u, "", "", 0, "", 0u,
                   0u, 0, 0u, "", "animationsystem.dll"));
      const NetpropTables multi_tables = BuildNetpropTables(multi);
      std::vector<NetpropArtifactFile> multi_files;
      std::vector<NetpropShard> multi_shards;
      std::string multi_error;
      const bool multi_rendered = RenderNetpropShardFiles(
          multi_tables, multi_files, multi_shards, multi_error, 2048u);
      std::size_t covered = 0;
      bool coverage_ok = multi_rendered && !multi_shards.empty();
      bool whole_classes = true;
      std::set<std::string> stems;
      for (std::size_t i = 0; coverage_ok && i < multi_shards.size(); ++i) {
        const std::string path =
            multi_files[i + 2].relative_path.generic_string();
        const std::string prefix =
            "netprops/" + multi_shards[i].stem + "/part-";
        coverage_ok = multi_shards[i].first_row == covered &&
                      multi_shards[i].row_count != 0 &&
                      path.rfind(prefix, 0) == 0 &&
                      path.size() > prefix.size() + 8 &&
                      path.compare(path.size() - 8, 8, ".gen.hpp") == 0;
        covered += multi_shards[i].row_count;
        stems.insert(multi_shards[i].stem);
        if (i != 0) {
          whole_classes =
              whole_classes &&
              multi_tables.rows[multi_shards[i].first_row].class_hash !=
                  multi_tables.rows[multi_shards[i].first_row - 1].class_hash;
        }
      }
      test.Check(coverage_ok && covered == multi_tables.rows.size() &&
                     multi_shards.size() >= 2 && stems.size() == 2 &&
                     stems.count("client") == 1 &&
                     stems.count("animationsystem") == 1 && whole_classes,
                 "netprops: small budget splits per module at class boundaries",
                 multi_rendered
                     ? std::to_string(multi_shards.size()) + " shards / " +
                           std::to_string(covered) + " rows"
                     : multi_error);
      std::string multi_layout_error;
      test.Check(multi_rendered &&
                     ValidateNetpropsLayout(multi_tables, multi_files,
                                            multi_shards, multi_layout_error),
                 "netprops: multi-module split passes the structural gate",
                 multi_layout_error);
    }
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
        const bool valid = ValidateNetpropTables(tables, error);
        std::vector<NetpropArtifactFile> files;
        std::vector<NetpropShard> shards;
        const bool rendered =
            RenderNetpropShardFiles(tables, files, shards, error);
        std::string umbrella_first;
        std::string umbrella_second;
        const bool umbrella_stable =
            RenderNetprops(tables, umbrella_first, error) &&
            RenderNetprops(tables, umbrella_second, error) &&
            umbrella_first == umbrella_second && !files.empty();
        const bool layout_ok =
            rendered && ValidateNetpropsLayout(tables, files, shards, error);
        bool hashes_ok = !tables.rows.empty();
        for (const NetpropRow &row : tables.rows) {
          if (row.class_hash != Fnv1a32(row.class_name) ||
              row.field_path_hash != Fnv1a32(row.field_path) ||
              row.field_path != row.class_name + "." + row.field_name) {
            hashes_ok = false;
            break;
          }
        }
        std::size_t covered = 0;
        std::size_t max_shard_bytes = 0;
        bool coverage_ok = rendered && !shards.empty();
        for (std::size_t i = 0; coverage_ok && i < shards.size(); ++i) {
          coverage_ok = shards[i].first_row == covered &&
                        shards[i].row_count != 0 &&
                        shards[i].emitted_bytes <= kNetpropShardHardCapBytes;
          covered += shards[i].row_count;
          max_shard_bytes = std::max(max_shard_bytes, shards[i].emitted_bytes);
        }
        coverage_ok = coverage_ok && covered == tables.rows.size();
        std::fprintf(stdout,
                     "[%s] netprops live: rows=%zu classes=%llu keys=%llu "
                     "shards=%zu max_shard_bytes=%zu source=%s\n",
                     kTool, tables.rows.size(),
                     static_cast<unsigned long long>(
                         tables.counts.count("netprop_classes")
                             ? tables.counts.at("netprop_classes")
                             : 0),
                     static_cast<unsigned long long>(
                         tables.counts.count("netprop_field_keys")
                             ? tables.counts.at("netprop_field_keys")
                             : 0),
                     shards.size(), max_shard_bytes,
                     PathForLog(dump / "fenv-ir.json").c_str());
        test.Check(!tables.rows.empty() && valid && hashes_ok && rendered &&
                       layout_ok && coverage_ok && umbrella_stable,
                   "netprops: live DumpIR rows build a valid, stable sharded "
                   "registry",
                   error);
      }
    }
  }
}
