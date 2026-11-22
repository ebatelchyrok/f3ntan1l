// fenv-codegen: net-message catalog (--emit netmsgs) and its self-test.
//
// The catalog joins parsed wire message IDs with the netprops serializer class
// coverage. The join is a coverage report: unresolved questions become counted
// gap rows instead of a fabricated message -> class mapping.

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "discovery.hpp"
#include "emit_commands.hpp"
#include "fentanyl/codegen/emit_netmsgs.hpp"
#include "fentanyl/codegen/emit_netprops.hpp"
#include "fentanyl/codegen/emit_wire_ids.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

namespace {

fentanyl::codegen::WireIdRow MakeWireRow(const char *domain, const char *name,
                                         std::int32_t id) {
  fentanyl::codegen::WireIdRow row;
  row.domain = domain;
  row.name = name;
  row.id = id;
  row.domain_hash = fentanyl::codegen::Fnv1a32(std::string_view(domain));
  row.name_hash = fentanyl::codegen::Fnv1a32(std::string_view(name));
  row.source = "synthetic.fdpb";
  return row;
}

fentanyl::codegen::NetpropRow
MakeNetpropRow(const char *table, const char *name, const char *encoder) {
  fentanyl::codegen::NetpropRow row;
  row.module = "networksystem.dll";
  row.class_name = table;
  row.field_name = name;
  row.field_path = std::string(table) + "." + name;
  row.type = "int32";
  row.encoder = encoder;
  row.class_hash = fentanyl::codegen::Fnv1a32(row.class_name);
  row.field_path_hash = fentanyl::codegen::Fnv1a32(row.field_path);
  return row;
}

} // namespace

int CommandEmitNetMsgs(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated net-message "
                 "catalog under sdk/include (%s); pass --out-dir for a build "
                 "artifact path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  const fs::path wire_dir = FindWireBlobDir(cli);
  std::vector<fentanyl::codegen::WireBlob> blobs;
  std::string error;
  if (!fentanyl::codegen::LoadWireBlobs(wire_dir, blobs, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  if (blobs.empty()) {
    // Without the wire half there is no catalog: the netprop half alone is a
    // different family (--emit netprops).
    std::fprintf(stderr,
                 "[%s] SKIP netmsgs: no FileDescriptorProto blobs in %s; no "
                 "artifact written\n",
                 kTool, fentanyl::codegen::PathForLog(wire_dir).c_str());
    return kExitOk;
  }
  fentanyl::codegen::WireIdTables wire;
  if (!fentanyl::codegen::BuildWireIdTables(blobs, wire, error)) {
    std::fprintf(stderr, "[%s] ERROR: wire id registry is invalid: %s\n", kTool,
                 error.c_str());
    return kExitFailure;
  }
  if (!fentanyl::codegen::ValidateWireIdTables(wire, error)) {
    std::fprintf(stderr, "[%s] ERROR: wire id registry is invalid: %s\n", kTool,
                 error.c_str());
    return kExitFailure;
  }
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  diag.PrintTo(stderr, kTool);
  PrintReportWarnings(pipeline.report);
  const fentanyl::codegen::NetpropTables netprops =
      fentanyl::codegen::BuildNetpropTables(pipeline.normalized);
  const fentanyl::codegen::NetMsgTables tables =
      fentanyl::codegen::BuildNetMsgTables(
          wire, netprops, SourceOf(pipeline.normalized, "schema"));
  for (const auto &[key, count] : wire.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] wire-skip: %s=%llu\n", kTool, key.c_str(),
                   static_cast<unsigned long long>(count));
    }
  }
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] netmsgs-skip: %s=%llu\n", kTool, key.c_str(),
                   static_cast<unsigned long long>(count));
    }
  }
  if (!fentanyl::codegen::ValidateNetMsgTables(tables, error)) {
    std::fprintf(stderr, "[%s] ERROR: net-message catalog is invalid: %s\n",
                 kTool, error.c_str());
    return kExitFailure;
  }
  const auto count_of = [&tables](const char *key) -> unsigned long long {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end()
               ? 0ull
               : static_cast<unsigned long long>(it->second);
  };
  std::size_t bytes = 0;
  if (!fentanyl::codegen::WriteNetMessagesArtifact(tables, cli.out_dir, bytes,
                                                   error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::fprintf(
      stdout,
      "[%s] emit netmsgs: messages=%llu domains=%llu verified=%llu "
      "serializer_messages=%llu classes=%llu class_rows=%llu gaps=%llu "
      "netprops_source=%s\n",
      kTool, count_of("netmsg_messages"), count_of("netmsg_domains"),
      count_of("netmsg_verified_names"), count_of("netmsg_serializer_messages"),
      count_of("netmsg_classes"), count_of("netmsg_class_fields"),
      count_of("netmsg_gaps"), tables.netprop_source.c_str());
  for (const fentanyl::codegen::NetMsgGapRow &gap : tables.gaps) {
    std::fprintf(stdout, "[%s] netmsgs-gap: %s %s=%llu\n", kTool,
                 gap.kind.c_str(), gap.subject.c_str(),
                 static_cast<unsigned long long>(gap.count));
  }
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
               fentanyl::codegen::PathForLog(
                   cli.out_dir / fentanyl::codegen::kNetMsgsArtifactName)
                   .c_str(),
               bytes);
  return kExitOk;
}

void SelfTestNetMsgs(TestState &test, const Cli &cli) {
  // 25. Net-message catalog: wire/class join, verification flags, report-only
  // gaps, tamper rejection, empty-input SKIP and byte stability.
  {
    using namespace fentanyl::codegen;
    WireIdTables wire;
    wire.rows = {
        MakeWireRow(kWireSvcEnum, "svc_ServerInfo", kWireSvcServerInfo),
        MakeWireRow(kWireSvcEnum, "svc_FlattenedSerializer",
                    kWireSvcFlattenedSerializer),
        MakeWireRow(kWireSvcEnum, "svc_ClassInfo", kWireSvcClassInfo),
        MakeWireRow(kWireClcEnum, "clc_ClientInfo", 20),
        MakeWireRow(kWireClcEnum, "clc_BaselineAck", 21),
        MakeWireRow(kWireNetEnum, "net_NOP", 0),
        MakeWireRow(kWireNetEnum, "net_Disconnect", 1),
    };

    NetpropTables netprops;
    netprops.rows = {
        MakeNetpropRow("C_Foo", "m_iHealth", "int"),
        MakeNetpropRow("C_Foo", "m_iMaxHealth", "int"),
        MakeNetpropRow("C_Bar", "m_flTime", ""),
    };
    std::sort(netprops.rows.begin(), netprops.rows.end(),
              [](const NetpropRow &lhs, const NetpropRow &rhs) {
                return std::tie(lhs.class_hash, lhs.field_path_hash) <
                       std::tie(rhs.class_hash, rhs.field_path_hash);
              });

    const NetMsgTables tables = BuildNetMsgTables(wire, netprops, "dump_json");
    const auto count_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.counts.find(key);
      return it == tables.counts.end() ? 0 : it->second;
    };
    const auto gap_of =
        [&tables](std::string_view kind,
                  std::string_view subject) -> const NetMsgGapRow * {
      return FindNetMsgGap(tables, kind, subject);
    };

    test.Check(
        count_of("netmsg_messages") == 7 && count_of("netmsg_domains") == 3 &&
            count_of("netmsg_verified_names") == 3 &&
            count_of("netmsg_serializer_messages") == 2,
        "netmsgs: message catalog counts",
        "messages=" + std::to_string(count_of("netmsg_messages")) +
            " verified=" + std::to_string(count_of("netmsg_verified_names")));
    test.Check(count_of("netmsg_classes") == 2 &&
                   count_of("netmsg_class_fields") == 3,
               "netmsgs: serializer coverage counts",
               "classes=" + std::to_string(count_of("netmsg_classes")) +
                   " rows=" + std::to_string(count_of("netmsg_class_fields")));
    test.Check(tables.netprop_source == "dump_json",
               "netmsgs: netprop source label follows the input");

    const NetMsgRow *flattened =
        FindNetMessage(tables, Fnv1a32(std::string_view{kWireSvcEnum}),
                       kWireSvcFlattenedSerializer);
    const NetMsgRow *server_info = FindNetMessage(
        tables, Fnv1a32(std::string_view{kWireSvcEnum}), kWireSvcServerInfo);
    test.Check(flattened != nullptr && flattened->name_verified &&
                   flattened->serializer_message,
               "netmsgs: svc_FlattenedSerializer is verified and serializer");
    test.Check(server_info != nullptr && server_info->name_verified &&
                   !server_info->serializer_message,
               "netmsgs: svc_ServerInfo is verified but not a serializer");
    const NetMsgRow *clc =
        FindNetMessage(tables, Fnv1a32(std::string_view{kWireClcEnum}), 20);
    test.Check(clc != nullptr && !clc->name_verified &&
                   !clc->serializer_message,
               "netmsgs: CLC names stay unverified");
    test.Check(FindNetMessage(tables, Fnv1a32(std::string_view{kWireNetEnum}),
                              9) == nullptr,
               "netmsgs: unknown id returns null");

    const NetMsgClassRow *foo =
        FindNetMsgClass(tables, Fnv1a32(std::string_view{"C_Foo"}));
    const NetMsgClassRow *bar =
        FindNetMsgClass(tables, Fnv1a32(std::string_view{"C_Bar"}));
    test.Check(foo != nullptr && foo->field_rows == 2 && foo->encoders == 1,
               "netmsgs: class coverage counts rows and distinct encoders",
               foo == nullptr ? std::string("missing")
                              : std::to_string(foo->field_rows) + "/" +
                                    std::to_string(foo->encoders));
    test.Check(bar != nullptr && bar->field_rows == 1 && bar->encoders == 0,
               "netmsgs: a row with no encoder keeps encoders at zero");
    test.Check(FindNetMsgClass(tables, 0xDEADBEEFu) == nullptr,
               "netmsgs: unknown class hash returns null");

    test.Check(gap_of(kNetMsgGapNameUnverified, kWireClcEnum) != nullptr &&
                   gap_of(kNetMsgGapNameUnverified, kWireClcEnum)->count == 2 &&
                   gap_of(kNetMsgGapNameUnverified, kWireNetEnum) != nullptr &&
                   gap_of(kNetMsgGapNameUnverified, kWireNetEnum)->count == 2,
               "netmsgs: unverified names are reported per domain");
    test.Check(
        gap_of(kNetMsgGapCoverageMissing, kNetMsgSubjectAll) == nullptr &&
            gap_of(kNetMsgGapSerializerNoClasses, kWireSvcEnum) == nullptr &&
            gap_of(kNetMsgGapClassesNoMessage, kWireSvcEnum) == nullptr,
        "netmsgs: a complete join reports no coverage gap");

    std::string validation_error;
    test.Check(NetMsgTablesHaveEvidence(tables) &&
                   ValidateNetMsgTables(tables, validation_error),
               "netmsgs: synthetic tables validate", validation_error);
    {
      NetMsgTables tampered = tables;
      for (NetMsgRow &row : tampered.messages) {
        if (row.domain == kWireClcEnum) {
          row.name_verified = true;
          break;
        }
      }
      std::string error;
      test.Check(!ValidateNetMsgTables(tampered, error),
                 "netmsgs: a verified CLC name is rejected", error);
    }
    {
      NetMsgTables tampered = tables;
      for (NetMsgRow &row : tampered.messages) {
        if (row.domain == kWireClcEnum) {
          row.serializer_message = true;
          break;
        }
      }
      std::string error;
      test.Check(!ValidateNetMsgTables(tampered, error),
                 "netmsgs: a serializer flag outside SVC 41/42 is rejected",
                 error);
    }
    {
      NetMsgTables tampered = tables;
      tampered.classes[0].field_rows = 0;
      std::string error;
      test.Check(!ValidateNetMsgTables(tampered, error),
                 "netmsgs: an empty coverage row is rejected", error);
    }
    {
      NetMsgTables tampered = tables;
      tampered.gaps.push_back(tampered.gaps.front());
      std::string error;
      test.Check(!ValidateNetMsgTables(tampered, error),
                 "netmsgs: a duplicated gap row is rejected", error);
    }
    {
      NetMsgTables tampered = tables;
      tampered.messages[0].name_hash ^= 1u;
      std::string error;
      test.Check(!ValidateNetMsgTables(tampered, error),
                 "netmsgs: message hash drift is rejected", error);
    }

    // Wire half alone: the missing serializer coverage is reported, not
    // fabricated.
    {
      NetpropTables empty;
      const NetMsgTables wire_only = BuildNetMsgTables(wire, empty, "none");
      std::string error;
      const NetMsgGapRow *missing = FindNetMsgGap(
          wire_only, kNetMsgGapCoverageMissing, kNetMsgSubjectAll);
      const NetMsgGapRow *serializer_gap =
          FindNetMsgGap(wire_only, kNetMsgGapSerializerNoClasses, kWireSvcEnum);
      test.Check(ValidateNetMsgTables(wire_only, error) && missing != nullptr &&
                     missing->count == wire_only.messages.size() &&
                     serializer_gap != nullptr && serializer_gap->count == 2 &&
                     wire_only.classes.empty(),
                 "netmsgs: absent serializer half becomes a report-only gap",
                 error);
    }
    // Class half without the serializer messages: the decode path is
    // unreachable and that is the gap.
    {
      WireIdTables no_serializer;
      for (const WireIdRow &row : wire.rows) {
        if (row.domain != kWireSvcEnum) {
          no_serializer.rows.push_back(row);
        }
      }
      const NetMsgTables no_svc =
          BuildNetMsgTables(no_serializer, netprops, "dump_json");
      std::string error;
      const NetMsgGapRow *gap =
          FindNetMsgGap(no_svc, kNetMsgGapClassesNoMessage, kWireSvcEnum);
      test.Check(ValidateNetMsgTables(no_svc, error) && gap != nullptr &&
                     gap->count == no_svc.classes.size(),
                 "netmsgs: coverage without the serializer message is a gap",
                 error);
    }
    // No wire half at all: no evidence, no artifact.
    {
      WireIdTables empty_wire;
      NetpropTables empty_props;
      const NetMsgTables none =
          BuildNetMsgTables(empty_wire, empty_props, "none");
      std::string error;
      test.Check(!NetMsgTablesHaveEvidence(none) &&
                     !ValidateNetMsgTables(none, error) &&
                     !RenderNetMessages(none, error, error),
                 "netmsgs: empty inputs carry no evidence and refuse to render",
                 error);
    }

    std::string first_text;
    std::string second_text;
    std::string render_error;
    const bool rendered = RenderNetMessages(tables, first_text, render_error) &&
                          RenderNetMessages(tables, second_text, render_error);
    const auto has = [&first_text](std::string_view needle) {
      return first_text.find(needle) != std::string::npos;
    };
    test.Check(rendered && first_text == second_text && !first_text.empty() &&
                   first_text.back() == '\n' &&
                   (first_text.size() < 2 ||
                    first_text[first_text.size() - 2] != '\n') &&
                   first_text.find('\r') == std::string::npos,
               "netmsgs: double-render byte-identical, LF, one trailing "
               "newline");
    test.Check(rendered && has("namespace dota::netmsgs {") &&
                   has("kNetMsgRegistryVersion = 1u;") &&
                   has("inline constexpr std::size_t kNetMsgCount = 7u;") &&
                   has("struct NetMsgSpec {") &&
                   has("struct NetMsgClassCoverageSpec {") &&
                   has("struct NetMsgGapSpec {") && has("FindNetMessage(") &&
                   has("static_assert(NetMsgVerificationIsPinned(),") &&
                   has("static_assert(NetMsgKeysAreUnique(),") &&
                   has("svc_FlattenedSerializer") &&
                   has("serializer_coverage_missing"),
               "netmsgs: emitted header carries the catalog contract",
               render_error);
    test.Check(rendered && first_text.find("0x180") == std::string::npos &&
                   first_text.find("RVA") == std::string::npos &&
                   first_text.find("vtable") == std::string::npos &&
                   first_text.find("synthetic.fdpb") == std::string::npos,
               "netmsgs: artifact carries no RVAs and no blob file names");
  }
  // Live check: only the wire half is required to build a catalog, so this
  // exercises the real blobs without depending on a dump. A machine without
  // blobs reports the SKIP path instead of a false PASS.
  {
    using namespace fentanyl::codegen;
    const fs::path wire_dir = FindWireBlobDir(cli);
    std::vector<WireBlob> blobs;
    std::string error;
    const bool loaded = LoadWireBlobs(wire_dir, blobs, error);
    if (!loaded || blobs.empty()) {
      test.Check(loaded, "netmsgs: live wire-blob discovery is not an error",
                 error);
      return;
    }
    WireIdTables wire;
    const bool built = BuildWireIdTables(blobs, wire, error);
    if (!built) {
      test.Check(false, "netmsgs: live wire catalog parses", error);
      return;
    }
    const NetMsgTables tables =
        BuildNetMsgTables(wire, NetpropTables{}, "none");
    test.Check(ValidateNetMsgTables(tables, error) &&
                   FindNetMsgGap(tables, kNetMsgGapCoverageMissing,
                                 kNetMsgSubjectAll) != nullptr,
               "netmsgs: live wire catalog validates and reports the missing "
               "serializer half",
               error);
  }
}
