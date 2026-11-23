// fenv-codegen: wire message IDs (FileDescriptorProto parsing) self-test.
//
// Pinned CLI/NET/SVC ranges, name and id lookups, byte stability on synthetic
// blobs; the live check reports SKIP when the machine has no blobs.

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
#include "fentanyl/codegen/emit_wire_ids.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

void SelfTestWireIds(TestState &test, const Cli &cli) {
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
        "NET_Messages", {{"net_TestZero", 0}, {"net_TestHigh", 15}});
    const std::string bidir = WireEncoder::Enum(
        "Bidirectional_Messages",
        {{"bi_TestLow", 16}, {"bi_TestHigh", 19}});
    const std::string dota_cm = WireEncoder::Enum(
        "EDotaClientMessages",
        {{"DOTA_CM_TestLow", 301}, {"DOTA_CM_TestHigh", 835}});
    const std::string base_client = WireEncoder::Enum(
        "EBaseClientMessages",
        {{"CM_TestLow", 280}, {"CM_TestHigh", 300}});
    const std::string client_ui = WireEncoder::Enum(
        "EClientUIEvent",
        {{"EClientUIEvent_TestLow", 0}, {"EClientUIEvent_TestHigh", 2}});
    const std::string dota_um = WireEncoder::Enum(
        "EDotaUserMessages",
        {{"DOTA_UM_TestLow", 464}, {"DOTA_UM_TestHigh", 638}});
    const std::string dota_gc = WireEncoder::Enum(
        "EDOTAGCMsg",
        {{"k_EMsg_TestLow", 7000}, {"k_EMsg_TestHigh", 9130}});
    const std::string svc_lowfreq = WireEncoder::Enum(
        "SVC_Messages_LowFrequency", {{"svc_TestLowFreq", 600}});
    const std::string other =
        WireEncoder::Enum("Other_Messages", {{"other_Foo", 1}});
    WireBlob blob;
    blob.source = "synthetic-netmessages.bin";
    blob.bytes = WireEncoder::File("netmessages.proto", {svc, clc, net, bidir,
                                                           dota_cm, base_client,
                                                           client_ui, dota_um,
                                                           dota_gc, svc_lowfreq,
                                                           other});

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
        count_of("wire_id_rows") == 20 && count_of("wire_id_domains") == 10 &&
            count_of("wire_id_clc") == 2 && count_of("wire_id_net") == 2 &&
            count_of("wire_id_svc") == 3 && count_of("wire_id_bidir") == 2 &&
            count_of("wire_id_dota_cm") == 2 &&
            count_of("wire_id_base_client") == 2 &&
            count_of("wire_id_client_ui") == 2 &&
            count_of("wire_id_dota_um") == 2 && count_of("wire_id_dota_gc") == 2 &&
            count_of("wire_id_svc_lowfreq") == 1 &&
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
    const std::uint32_t dota_gc_hash = Fnv1a32(std::string_view{"EDOTAGCMsg"});
    const WireIdRow *gc_high =
        FindWireId(tables, dota_gc_hash, 9130);
    test.Check(gc_high != nullptr && gc_high->name == "k_EMsg_TestHigh",
               "wire-ids: DotaGC high-end lookup",
               gc_high == nullptr ? std::string("missing") : gc_high->name);
    const std::uint32_t bidir_hash =
        Fnv1a32(std::string_view{"Bidirectional_Messages"});
    const WireIdRow *bi_high = FindWireIdByName(
        tables, bidir_hash, Fnv1a32(std::string_view{"bi_TestHigh"}));
    test.Check(bi_high != nullptr && bi_high->id == 19,
               "wire-ids: Bidirectional lookup by name returns the parsed id",
               bi_high == nullptr ? std::string("missing")
                                   : std::to_string(bi_high->id));
    // NET 5 is a real message (net_StringCmd); 2 is an unused number inside
    // the 0-15 range, 16 is above it. Both return null from the synthetic
    // tables, which only carry 0 and 15.
    test.Check(FindWireId(tables, net_hash, 16) == nullptr &&
                   FindWireId(tables, net_hash, 5) == nullptr &&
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
                     doubled_rows->second == 20 &&
                     doubled_dups != doubled.counts.end() &&
                     doubled_dups->second == 20,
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
                "2u;") &&
            has("inline constexpr std::size_t kWireMsgSpecCount = 20u;") &&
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
}
