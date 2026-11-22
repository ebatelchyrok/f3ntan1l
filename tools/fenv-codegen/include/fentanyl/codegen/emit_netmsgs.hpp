#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_NETMSGS_HPP
#define FENTANYL_CODEGEN_EMIT_NETMSGS_HPP

// `--emit netmsgs` -> net_messages.gen.hpp.
//
// The net-message catalog joins the two halves of the network contract that
// this tool can already read offline:
//
//   * wire IDs — `WireIdTables` parsed from engine2 `FileDescriptorProto`
//     blobs (`--emit netprops` companion, emit_wire_ids.hpp). The domain
//     (`SVC_Messages` / `CLC_Messages` / `NET_Messages`), the enumerator
//     spelling and its number are the message identity;
//   * serializer class coverage — `NetpropTables` built from the project
//     dumper's flattened-serializer rows (emit_netprops.hpp): which classes
//     have serializer rows, how many rows and how many distinct encoders.
//
// The join is a *coverage report*, not a name match: nothing in the evidence
// maps a message ID to a serializer class, so none is invented. The gaps the
// join surfaces are emitted as data rows and never as fabricated values:
//
//   * `serializer_coverage_missing` — the wire catalog exists but no class
//     carries a serializer row at all;
//   * `message_name_unverified` — per domain, how many enumerator names are
//     range-checked only (CLC/NET, and any SVC name outside the pinned three);
//   * `serializer_message_without_class_rows` — the pinned serializer
//     messages (SVC 41/42) are present but the class half is empty, so the
//     decode path has no rows;
//   * `class_rows_without_serializer_message` — class rows exist but the wire
//     catalog lost the serializer messages that introduce them.
//
// The artifact is identity/coverage only: no address, no offset, no blob file
// name (that would make the output machine-dependent) and no decoding code.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "fentanyl/codegen/emit_netprops.hpp"
#include "fentanyl/codegen/emit_wire_ids.hpp"

namespace fentanyl::codegen {

namespace fs = std::filesystem;

inline constexpr char kNetMsgsArtifactName[] = "net_messages.gen.hpp";

// `net_messages.gen.hpp` contract version.
inline constexpr std::uint32_t kNetMsgRegistryVersion = 1;

// Fixed gap vocabulary. A gap row is data, never a build error.
inline constexpr std::string_view kNetMsgGapCoverageMissing =
    "serializer_coverage_missing";
inline constexpr std::string_view kNetMsgGapNameUnverified =
    "message_name_unverified";
inline constexpr std::string_view kNetMsgGapSerializerNoClasses =
    "serializer_message_without_class_rows";
inline constexpr std::string_view kNetMsgGapClassesNoMessage =
    "class_rows_without_serializer_message";

// Subject used by the global gap rows (they are not domain-specific).
inline constexpr std::string_view kNetMsgSubjectAll = "*";

// One catalog row: a wire message identity plus its verification state.
// `name_verified` is true only for the doc-pinned SVC spellings
// (`svc_ServerInfo` 40, `svc_FlattenedSerializer` 41, `svc_ClassInfo` 42);
// `serializer_message` marks the two IDs that introduce serializer data. The
// wire blob label is deliberately not carried: these tables must not depend on
// a file name.
struct NetMsgRow {
  std::string domain;
  std::string name;
  std::int32_t id = 0;
  std::uint32_t domain_hash = 0; // FNV-1a 32(domain)
  std::uint32_t name_hash = 0;   // FNV-1a 32(name)
  bool name_verified = false;
  bool serializer_message = false;
};

// One serializer class coverage row (netprops half).
struct NetMsgClassRow {
  std::string class_name;
  std::uint32_t class_hash = 0; // FNV-1a 32(class_name)
  std::uint32_t field_rows = 0; // serializer rows for this class
  std::uint32_t encoders = 0;   // distinct non-empty encoders among them
};

// One report-only gap row.
struct NetMsgGapRow {
  std::string kind;               // one of the kNetMsgGap* spellings
  std::string subject;            // domain name, or kNetMsgSubjectAll
  std::uint32_t subject_hash = 0; // FNV-1a 32(subject)
  std::uint64_t count = 0;        // rows the gap covers, always > 0
};

struct NetMsgTables {
  std::vector<NetMsgRow> messages;     // sorted by (domain_hash, id, name)
  std::vector<NetMsgClassRow> classes; // sorted by class_hash
  std::vector<NetMsgGapRow> gaps;      // sorted by (kind, subject)
  std::map<std::string, std::uint64_t> counts;
  std::map<std::string, std::uint64_t> skips;
  std::string netprop_source = "none"; // dump_json | manifest_header | none
};

// Joins the two halves. Wire rows that survive are re-sorted and de-duplicated
// by (domain, id); serializer classes are grouped by class hash (a class with
// no row never appears); gaps are derived mechanically. Nothing is fabricated.
NetMsgTables BuildNetMsgTables(const WireIdTables &wire,
                               const NetpropTables &netprops,
                               const std::string &netprop_source);

// True when the wire half carries at least one message. Class coverage alone
// never justifies a net-message catalog.
bool NetMsgTablesHaveEvidence(const NetMsgTables &tables);

// Every invariant the generated header asserts: non-empty message table, hash
// recomputed from the strings, strict sort order, unique (domain, id),
// verification flags limited to the pinned SVC spellings, coverage rows with
// `field_rows > 0` and `encoders <= field_rows`, gaps from the fixed
// vocabulary with a non-empty subject and a positive count.
bool ValidateNetMsgTables(const NetMsgTables &tables, std::string &error);

bool RenderNetMessages(const NetMsgTables &tables, std::string &out,
                       std::string &error);

bool WriteNetMessagesArtifact(const NetMsgTables &tables,
                              const fs::path &out_dir,
                              std::size_t &bytes_written, std::string &error);

// Host mirrors of the generated lookups, used by --self-test.
const NetMsgRow *FindNetMessage(const NetMsgTables &tables,
                                std::uint32_t domain_hash,
                                std::int32_t id) noexcept;
const NetMsgClassRow *FindNetMsgClass(const NetMsgTables &tables,
                                      std::uint32_t class_hash) noexcept;
const NetMsgGapRow *FindNetMsgGap(const NetMsgTables &tables,
                                  std::string_view kind,
                                  std::string_view subject) noexcept;

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_NETMSGS_HPP
