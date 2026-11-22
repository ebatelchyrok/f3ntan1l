// `--emit netmsgs` -> net_messages.gen.hpp.
//
// Joins the parsed wire-message identities with the serializer class coverage
// the netprop half already publishes. Both inputs are offline artifacts of this
// tool; the join is a coverage report, so a gap is emitted as a counted row
// instead of being closed with a guess.

#include "fentanyl/codegen/emit_netmsgs.hpp"

#include <algorithm>
#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>

#include "fentanyl/codegen/emit_domain.hpp" // EscapeCppString
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"

namespace fentanyl::codegen {
namespace {

std::string Hex8(std::uint32_t value) {
  char buffer[16] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "0x%08x", value);
  return std::string(buffer, written > 0 ? static_cast<std::size_t>(written)
                                         : std::size_t{0});
}

std::string Decimal(std::uint64_t value) {
  char buffer[24] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "%llu",
                                    static_cast<unsigned long long>(value));
  return std::string(buffer, written > 0 ? static_cast<std::size_t>(written)
                                         : std::size_t{0});
}

std::string SignedDecimal(std::int64_t value) {
  char buffer[24] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "%lld",
                                    static_cast<long long>(value));
  return std::string(buffer, written > 0 ? static_cast<std::size_t>(written)
                                         : std::size_t{0});
}

void Append(std::string &out, std::string_view text) { out.append(text); }

void AppendCppString(std::string &out, const std::string &value) {
  out.push_back('"');
  out += EscapeCppString(value);
  out.push_back('"');
}

void Bump(std::map<std::string, std::uint64_t> &counts, std::string_view key) {
  ++counts[std::string(key)];
}

// The only name/ID pairs the docs pin; every other wire name is range-checked
// evidence and is reported as unverified instead of being trusted.
struct PinnedSvcName {
  std::int32_t id;
  std::string_view name;
};

constexpr PinnedSvcName kPinnedSvcNames[] = {
    {kWireSvcServerInfo, "svc_ServerInfo"},
    {kWireSvcFlattenedSerializer, "svc_FlattenedSerializer"},
    {kWireSvcClassInfo, "svc_ClassInfo"},
};

const PinnedSvcName *FindPinnedSvcName(std::int32_t id, std::string_view name) {
  for (const PinnedSvcName &pin : kPinnedSvcNames) {
    if (pin.id == id && pin.name == name) {
      return &pin;
    }
  }
  return nullptr;
}

bool IsSerializerMessageId(std::int32_t id) {
  return id == kWireSvcFlattenedSerializer || id == kWireSvcClassInfo;
}

bool SameMessage(const NetMsgRow &lhs, const NetMsgRow &rhs) {
  return lhs.domain == rhs.domain && lhs.id == rhs.id && lhs.name == rhs.name &&
         lhs.name_verified == rhs.name_verified &&
         lhs.serializer_message == rhs.serializer_message;
}

bool IsGapKind(std::string_view kind) {
  return kind == kNetMsgGapCoverageMissing ||
         kind == kNetMsgGapNameUnverified ||
         kind == kNetMsgGapSerializerNoClasses ||
         kind == kNetMsgGapClassesNoMessage;
}

} // namespace

NetMsgTables BuildNetMsgTables(const WireIdTables &wire,
                               const NetpropTables &netprops,
                               const std::string &netprop_source) {
  NetMsgTables tables;
  tables.netprop_source = netprop_source;

  // (1) Message catalog: wire identity plus its verification state.
  for (const WireIdRow &row : wire.rows) {
    NetMsgRow out;
    out.domain = row.domain;
    out.name = row.name;
    out.id = row.id;
    out.domain_hash = Fnv1a32(std::string_view(row.domain));
    out.name_hash = Fnv1a32(std::string_view(row.name));
    const PinnedSvcName *pin = FindPinnedSvcName(row.id, row.name);
    // Only the pinned spelling counts as verified, and only in its domain.
    out.name_verified = pin != nullptr && row.domain == kWireSvcEnum;
    out.serializer_message = out.name_verified && IsSerializerMessageId(row.id);
    tables.messages.push_back(std::move(out));
  }
  std::sort(tables.messages.begin(), tables.messages.end(),
            [](const NetMsgRow &lhs, const NetMsgRow &rhs) {
              return std::tie(lhs.domain_hash, lhs.id, lhs.domain, lhs.name) <
                     std::tie(rhs.domain_hash, rhs.id, rhs.domain, rhs.name);
            });
  {
    std::vector<NetMsgRow> deduped;
    deduped.reserve(tables.messages.size());
    for (const NetMsgRow &row : tables.messages) {
      if (!deduped.empty() && SameMessage(deduped.back(), row)) {
        Bump(tables.skips, "netmsg_duplicate_rows");
        continue;
      }
      deduped.push_back(row);
    }
    tables.messages = std::move(deduped);
  }

  // (2) Serializer class coverage from the netprop rows. Grouping is by
  // (class_hash, class_name), so two different classes can never be merged
  // into one coverage row.
  {
    std::map<std::pair<std::uint32_t, std::string>, std::size_t> index_by_key;
    std::vector<std::set<std::string>> encoders_by_class;
    for (const NetpropRow &row : netprops.rows) {
      const std::pair<std::uint32_t, std::string> key{row.class_hash,
                                                      row.class_name};
      const auto inserted = index_by_key.emplace(key, tables.classes.size());
      if (inserted.second) {
        NetMsgClassRow coverage;
        coverage.class_name = row.class_name;
        coverage.class_hash = row.class_hash;
        tables.classes.push_back(std::move(coverage));
        encoders_by_class.emplace_back();
      }
      NetMsgClassRow &coverage = tables.classes[inserted.first->second];
      ++coverage.field_rows;
      if (!row.encoder.empty()) {
        encoders_by_class[inserted.first->second].insert(row.encoder);
      }
    }
    for (std::size_t index = 0; index < tables.classes.size(); ++index) {
      tables.classes[index].encoders =
          static_cast<std::uint32_t>(encoders_by_class[index].size());
    }
  }
  std::sort(tables.classes.begin(), tables.classes.end(),
            [](const NetMsgClassRow &lhs, const NetMsgClassRow &rhs) {
              return std::tie(lhs.class_hash, lhs.class_name) <
                     std::tie(rhs.class_hash, rhs.class_name);
            });

  // (3) Report-only gaps: every row states only what the two halves show.
  std::uint64_t serializer_messages = 0;
  for (const NetMsgRow &row : tables.messages) {
    serializer_messages += row.serializer_message ? 1u : 0u;
  }
  if (tables.messages.empty()) {
    Bump(tables.skips, "netmsg_wire_catalog_empty");
  } else if (tables.classes.empty()) {
    NetMsgGapRow gap;
    gap.kind = std::string(kNetMsgGapCoverageMissing);
    gap.subject = std::string(kNetMsgSubjectAll);
    gap.subject_hash = Fnv1a32(kNetMsgSubjectAll);
    gap.count = tables.messages.size();
    tables.gaps.push_back(std::move(gap));
    if (serializer_messages != 0) {
      NetMsgGapRow detail;
      detail.kind = std::string(kNetMsgGapSerializerNoClasses);
      detail.subject = std::string(kWireSvcEnum);
      detail.subject_hash = Fnv1a32(std::string_view(kWireSvcEnum));
      detail.count = serializer_messages;
      tables.gaps.push_back(std::move(detail));
    }
  } else if (serializer_messages == 0) {
    NetMsgGapRow gap;
    gap.kind = std::string(kNetMsgGapClassesNoMessage);
    gap.subject = std::string(kWireSvcEnum);
    gap.subject_hash = Fnv1a32(std::string_view(kWireSvcEnum));
    gap.count = tables.classes.size();
    tables.gaps.push_back(std::move(gap));
  }
  // Unverified spellings are a per-domain count, never a silent assumption.
  {
    std::map<std::string, std::uint64_t> unverified;
    for (const NetMsgRow &row : tables.messages) {
      if (!row.name_verified) {
        ++unverified[row.domain];
      }
    }
    for (const auto &[domain, count] : unverified) {
      NetMsgGapRow gap;
      gap.kind = std::string(kNetMsgGapNameUnverified);
      gap.subject = domain;
      gap.subject_hash = Fnv1a32(std::string_view(domain));
      gap.count = count;
      tables.gaps.push_back(std::move(gap));
    }
  }
  std::sort(tables.gaps.begin(), tables.gaps.end(),
            [](const NetMsgGapRow &lhs, const NetMsgGapRow &rhs) {
              return std::tie(lhs.kind, lhs.subject, lhs.subject_hash) <
                     std::tie(rhs.kind, rhs.subject, rhs.subject_hash);
            });

  std::set<std::string> domains;
  std::uint64_t verified = 0;
  for (const NetMsgRow &row : tables.messages) {
    domains.insert(row.domain);
    verified += row.name_verified ? 1u : 0u;
  }
  std::uint64_t class_fields = 0;
  for (const NetMsgClassRow &row : tables.classes) {
    class_fields += row.field_rows;
  }
  tables.counts["netmsg_messages"] = tables.messages.size();
  tables.counts["netmsg_domains"] = domains.size();
  tables.counts["netmsg_verified_names"] = verified;
  tables.counts["netmsg_serializer_messages"] = serializer_messages;
  tables.counts["netmsg_classes"] = tables.classes.size();
  tables.counts["netmsg_class_fields"] = class_fields;
  tables.counts["netmsg_gaps"] = tables.gaps.size();
  return tables;
}

bool NetMsgTablesHaveEvidence(const NetMsgTables &tables) {
  return !tables.messages.empty();
}

bool ValidateNetMsgTables(const NetMsgTables &tables, std::string &error) {
  error.clear();
  if (!NetMsgTablesHaveEvidence(tables)) {
    error = "net-message catalog is empty (no wire message ID was parsed)";
    return false;
  }
  for (std::size_t i = 0; i < tables.messages.size(); ++i) {
    const NetMsgRow &row = tables.messages[i];
    const std::string label = "netmsg row " + std::to_string(i) + " (" +
                              (row.domain.empty() ? "?" : row.domain) + "." +
                              (row.name.empty() ? "?" : row.name) + ")";
    if (row.domain.empty() || row.name.empty()) {
      error = label + ": domain/name must be non-empty";
      return false;
    }
    if (row.domain_hash != Fnv1a32(row.domain) ||
        row.name_hash != Fnv1a32(row.name)) {
      error = label + ": hashes are not FNV-1a 32(domain/name)";
      return false;
    }
    if (row.name_verified) {
      const PinnedSvcName *pin = FindPinnedSvcName(row.id, row.name);
      if (pin == nullptr || row.domain != kWireSvcEnum) {
        error = label + ": verification is only allowed for the pinned SVC "
                        "spellings";
        return false;
      }
    }
    if (row.serializer_message &&
        (!row.name_verified || !IsSerializerMessageId(row.id))) {
      error = label + ": a serializer message must be a pinned SVC 41/42 row";
      return false;
    }
    if (i != 0) {
      const NetMsgRow &prev = tables.messages[i - 1];
      if (!(std::tie(prev.domain_hash, prev.id, prev.domain, prev.name) <
            std::tie(row.domain_hash, row.id, row.domain, row.name))) {
        error = label + ": rows must be sorted by (domain_hash, id, name)";
        return false;
      }
      if (prev.domain_hash == row.domain_hash && prev.id == row.id) {
        error = label + ": duplicate (domain, id)";
        return false;
      }
    }
  }
  for (std::size_t i = 0; i < tables.classes.size(); ++i) {
    const NetMsgClassRow &row = tables.classes[i];
    const std::string label = "netmsg class " + std::to_string(i) + " (" +
                              (row.class_name.empty() ? "?" : row.class_name) +
                              ")";
    if (row.class_name.empty()) {
      error = label + ": class name must be non-empty";
      return false;
    }
    if (row.class_hash != Fnv1a32(row.class_name)) {
      error = label + ": class_hash is not FNV-1a 32(class_name)";
      return false;
    }
    if (row.field_rows == 0) {
      error = label + ": a coverage row must carry at least one serializer row";
      return false;
    }
    if (row.encoders > row.field_rows) {
      error = label + ": encoder count cannot exceed the row count";
      return false;
    }
    if (i != 0) {
      const NetMsgClassRow &prev = tables.classes[i - 1];
      if (!(std::tie(prev.class_hash, prev.class_name) <
            std::tie(row.class_hash, row.class_name))) {
        error = label + ": rows must be sorted by (class_hash, class_name)";
        return false;
      }
      if (prev.class_hash == row.class_hash) {
        error =
            label + ": duplicate class_hash would make the lookup ambiguous";
        return false;
      }
    }
  }
  for (std::size_t i = 0; i < tables.gaps.size(); ++i) {
    const NetMsgGapRow &row = tables.gaps[i];
    const std::string label = "netmsg gap " + std::to_string(i) + " (" +
                              row.kind + "/" +
                              (row.subject.empty() ? "?" : row.subject) + ")";
    if (!IsGapKind(row.kind)) {
      error = label + ": unknown gap kind";
      return false;
    }
    if (row.subject.empty()) {
      error = label + ": subject must be non-empty";
      return false;
    }
    if (row.subject_hash != Fnv1a32(row.subject)) {
      error = label + ": subject_hash is not FNV-1a 32(subject)";
      return false;
    }
    if (row.count == 0) {
      error = label + ": a gap must cover at least one row";
      return false;
    }
    if (i != 0) {
      const NetMsgGapRow &prev = tables.gaps[i - 1];
      if (!(std::tie(prev.kind, prev.subject, prev.subject_hash) <
            std::tie(row.kind, row.subject, row.subject_hash))) {
        error = label + ": gaps must be sorted by (kind, subject)";
        return false;
      }
    }
  }
  return true;
}

bool RenderNetMessages(const NetMsgTables &tables, std::string &out,
                       std::string &error) {
  error.clear();
  out.clear();
  if (!NetMsgTablesHaveEvidence(tables)) {
    error = "refusing to render an empty net-message catalog";
    return false;
  }

  const auto count_of = [&tables](const char *key) -> std::uint64_t {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0ull : it->second;
  };

  Append(out,
         "// Auto-generated by fenv-codegen --emit netmsgs (C++20, no "
         "Python).\n"
         "// Do not edit. Registry v1: net-message catalog joined with "
         "serializer\n"
         "// class coverage.\n"
         "//\n"
         "// Message rows are wire IDs parsed from engine2 "
         "FileDescriptorProto\n"
         "// blobs (the --emit netprops companion): domain, enumerator "
         "spelling\n"
         "// and number. Only the doc-pinned SVC spellings are marked "
         "verified --\n"
         "// svc_ServerInfo 40, svc_FlattenedSerializer 41, svc_ClassInfo "
         "42;\n"
         "// every other name is range-checked evidence and stays "
         "name_verified ==\n"
         "// false. No blob file name is recorded: it is machine-dependent.\n"
         "//\n"
         "// Class rows are the netprops serializer classes that actually "
         "carry\n"
         "// rows (field_rows, distinct encoders). The two halves are NOT "
         "name-\n"
         "// matched: the evidence contains no message -> class mapping, so "
         "none\n"
         "// is invented.\n"
         "//\n"
         "// Gap rows are report-only data (never a build error):\n"
         "//   serializer_coverage_missing -- wire catalog present, no "
         "serializer\n"
         "//       class row at all;\n"
         "//   serializer_message_without_class_rows -- SVC 41/42 present but "
         "the\n"
         "//       class half is empty;\n"
         "//   class_rows_without_serializer_message -- class rows exist but "
         "the\n"
         "//       catalog lost SVC 41/42;\n"
         "//   message_name_unverified -- one row per domain holding names "
         "the\n"
         "//       docs do not pin.\n"
         "//\n"
         "// Rows: ");
  Append(out, Decimal(count_of("netmsg_messages")));
  Append(out, " messages | ");
  Append(out, Decimal(count_of("netmsg_domains")));
  Append(out, " domains | ");
  Append(out, Decimal(count_of("netmsg_verified_names")));
  Append(out, " verified names | ");
  Append(out, Decimal(count_of("netmsg_serializer_messages")));
  Append(out, " serializer messages | ");
  Append(out, Decimal(count_of("netmsg_classes")));
  Append(out, " serializer classes (");
  Append(out, Decimal(count_of("netmsg_class_fields")));
  Append(out, " rows) | ");
  Append(out, Decimal(count_of("netmsg_gaps")));
  Append(out, " gaps\n// Serializer source: ");
  Append(out, tables.netprop_source);
  Append(out, "\n"
              "\n"
              "#pragma once\n"
              "\n"
              "#include <array>\n"
              "#include <cstddef>\n"
              "#include <cstdint>\n"
              "\n"
              "namespace dota::netmsgs {\n"
              "\n"
              "inline constexpr std::uint32_t kNetMsgRegistryVersion = ");
  Append(out, Decimal(kNetMsgRegistryVersion));
  Append(out, "u;\ninline constexpr std::size_t kNetMsgCount = ");
  Append(out, Decimal(count_of("netmsg_messages")));
  Append(out, "u;\ninline constexpr std::size_t kNetMsgClassCoverageCount = ");
  Append(out, Decimal(count_of("netmsg_classes")));
  Append(out, "u;\ninline constexpr std::size_t kNetMsgGapCount = ");
  Append(out, Decimal(count_of("netmsg_gaps")));
  Append(
      out,
      "u;\n"
      "\n"
      "// Pinned serializer-message IDs (docs/ida_contracts/netprops_full.md\n"
      "// section 2.7; also asserted by the wire-ID registry).\n"
      "inline constexpr std::int32_t kNetMsgSvcServerInfo = ");
  Append(out, SignedDecimal(kWireSvcServerInfo));
  Append(out, ";\ninline constexpr std::int32_t kNetMsgSvcFlattenedSerializer "
              "= ");
  Append(out, SignedDecimal(kWireSvcFlattenedSerializer));
  Append(out, ";\ninline constexpr std::int32_t kNetMsgSvcClassInfo = ");
  Append(out, SignedDecimal(kWireSvcClassInfo));
  Append(
      out,
      ";\n"
      "\n"
      "// FNV-1a 32 over UTF-8 bytes: the project hash (dota::Hash32), same\n"
      "// algorithm as tools/schema_manifest.py:fnv1a_32.\n"
      "constexpr std::uint32_t Fnv1a32(const char* text) noexcept {\n"
      "    if (text == nullptr) {\n"
      "        return 0u;\n"
      "    }\n"
      "    std::uint32_t hash = 2166136261u;\n"
      "    for (const char* cursor = text; *cursor != '\\0'; ++cursor) {\n"
      "        hash ^= static_cast<std::uint32_t>(\n"
      "            static_cast<std::uint8_t>(*cursor));\n"
      "        hash *= 16777619u;\n"
      "    }\n"
      "    return hash;\n"
      "}\n"
      "\n"
      "constexpr bool NetMsgStrEq(const char* lhs, const char* rhs) noexcept "
      "{\n"
      "    if (lhs == nullptr || rhs == nullptr) {\n"
      "        return lhs == rhs;\n"
      "    }\n"
      "    std::size_t at = 0;\n"
      "    while (lhs[at] != '\\0' && rhs[at] != '\\0') {\n"
      "        if (lhs[at] != rhs[at]) {\n"
      "            return false;\n"
      "        }\n"
      "        ++at;\n"
      "    }\n"
      "    return lhs[at] == rhs[at];\n"
      "}\n"
      "\n"
      "struct NetMsgSpec {\n"
      "    std::uint32_t domain_hash;\n"
      "    std::int32_t id;\n"
      "    std::uint32_t name_hash;\n"
      "    const char* domain;\n"
      "    const char* name;\n"
      "    bool name_verified;       // doc-pinned spelling (SVC 40/41/42)\n"
      "    bool serializer_message;  // SVC 41/42: introduces serializer data\n"
      "};\n"
      "\n"
      "// std::array keeps an empty table (0 messages cannot happen, but the\n"
      "// declaration stays well-formed) and makes the count self-describing.\n"
      "inline constexpr std::array<NetMsgSpec, ");
  Append(out, Decimal(count_of("netmsg_messages")));
  Append(out, "u> kNetMessages = {{\n");
  for (const NetMsgRow &row : tables.messages) {
    Append(out, "    // ");
    Append(out, row.domain);
    Append(out, " / ");
    Append(out, row.name);
    Append(out, " = ");
    Append(out, SignedDecimal(row.id));
    Append(out, "\n    {0x");
    Append(out, Hex8(row.domain_hash).substr(2));
    Append(out, "u, ");
    Append(out, SignedDecimal(row.id));
    Append(out, ", 0x");
    Append(out, Hex8(row.name_hash).substr(2));
    Append(out, "u,\n     ");
    AppendCppString(out, row.domain);
    Append(out, ",\n     ");
    AppendCppString(out, row.name);
    Append(out, ", ");
    Append(out, row.name_verified ? "true" : "false");
    Append(out, ", ");
    Append(out, row.serializer_message ? "true" : "false");
    Append(out, "},\n");
  }
  Append(out,
         "}};\n"
         "static_assert(kNetMessages.size() == kNetMsgCount,\n"
         "              \"netmsgs: message table size drifted from the "
         "pin\");\n"
         "\n"
         "// Serializer class coverage from the netprops half: a class appears "
         "only\n"
         "// when it actually carries serializer rows. The table is empty (and "
         "the\n"
         "// gap rows say so) when the serializer half was not collected.\n"
         "struct NetMsgClassCoverageSpec {\n"
         "    std::uint32_t class_hash;\n"
         "    std::uint32_t field_rows;\n"
         "    std::uint32_t encoders;\n"
         "    const char* class_name;\n"
         "};\n"
         "\n"
         "inline constexpr std::array<NetMsgClassCoverageSpec, ");
  Append(out, Decimal(count_of("netmsg_classes")));
  Append(out, "u> kNetMsgClassCoverage = {{\n");
  for (const NetMsgClassRow &row : tables.classes) {
    Append(out, "    {0x");
    Append(out, Hex8(row.class_hash).substr(2));
    Append(out, "u, ");
    Append(out, Decimal(row.field_rows));
    Append(out, "u, ");
    Append(out, Decimal(row.encoders));
    Append(out, "u, ");
    AppendCppString(out, row.class_name);
    Append(out, "},\n");
  }
  Append(out,
         "}};\n"
         "static_assert(kNetMsgClassCoverage.size() == "
         "kNetMsgClassCoverageCount,\n"
         "              \"netmsgs: coverage table size drifted from the "
         "pin\");\n"
         "\n"
         "// Report-only gaps. Data, not errors: a consumer must treat every "
         "row\n"
         "// as \"this coverage question is open\", never as a decoded value. "
         "An\n"
         "// empty table means the join closed every question it can see.\n"
         "struct NetMsgGapSpec {\n"
         "    const char* kind;\n"
         "    const char* subject;  // domain name, or \"*\"\n"
         "    std::uint32_t subject_hash;\n"
         "    std::uint64_t count;\n"
         "};\n"
         "\n"
         "inline constexpr std::array<NetMsgGapSpec, ");
  Append(out, Decimal(count_of("netmsg_gaps")));
  Append(out, "u> kNetMsgGaps = {{\n");
  for (const NetMsgGapRow &row : tables.gaps) {
    Append(out, "    {");
    AppendCppString(out, row.kind);
    Append(out, ", ");
    AppendCppString(out, row.subject);
    Append(out, ", 0x");
    Append(out, Hex8(row.subject_hash).substr(2));
    Append(out, "u, ");
    Append(out, Decimal(row.count));
    Append(out, "ull},\n");
  }
  Append(
      out,
      "}};\n"
      "static_assert(kNetMsgGaps.size() == kNetMsgGapCount,\n"
      "              \"netmsgs: gap table size drifted from the pin\");\n"
      "\n"
      "constexpr const NetMsgSpec* FindNetMessage(std::uint32_t domain_hash,\n"
      "                                           std::int32_t id) "
      "noexcept {\n"
      "    for (const NetMsgSpec& spec : kNetMessages) {\n"
      "        if (spec.domain_hash == domain_hash && spec.id == id) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "constexpr const NetMsgClassCoverageSpec* FindNetMsgClass(\n"
      "    std::uint32_t class_hash) noexcept {\n"
      "    for (const NetMsgClassCoverageSpec& spec : kNetMsgClassCoverage) "
      "{\n"
      "        if (spec.class_hash == class_hash) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "constexpr const NetMsgGapSpec* FindNetMsgGap(\n"
      "    std::uint32_t kind_hash, std::uint32_t subject_hash) noexcept {\n"
      "    for (const NetMsgGapSpec& spec : kNetMsgGaps) {\n"
      "        if (Fnv1a32(spec.kind) == kind_hash &&\n"
      "            spec.subject_hash == subject_hash) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "constexpr bool NetMsgHashesMatchStrings() noexcept {\n"
      "    for (const NetMsgSpec& spec : kNetMessages) {\n"
      "        if (spec.domain_hash != Fnv1a32(spec.domain) ||\n"
      "            spec.name_hash != Fnv1a32(spec.name)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    for (const NetMsgClassCoverageSpec& spec : kNetMsgClassCoverage) {\n"
      "        if (spec.class_hash != Fnv1a32(spec.class_name)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    for (const NetMsgGapSpec& spec : kNetMsgGaps) {\n"
      "        if (spec.subject_hash != Fnv1a32(spec.subject)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(NetMsgHashesMatchStrings(),\n"
      "              \"netmsgs: hash/string mismatch\");\n"
      "\n"
      "// Verification is only ever claimed for the pinned SVC spellings, and "
      "the\n"
      "// serializer flag only for SVC 41/42.\n"
      "constexpr bool NetMsgVerificationIsPinned() noexcept {\n"
      "    for (const NetMsgSpec& spec : kNetMessages) {\n"
      "        if (spec.serializer_message &&\n"
      "            (!spec.name_verified ||\n"
      "             (spec.id != kNetMsgSvcFlattenedSerializer &&\n"
      "              spec.id != kNetMsgSvcClassInfo))) {\n"
      "            return false;\n"
      "        }\n"
      "        if (!spec.name_verified) {\n"
      "            continue;\n"
      "        }\n"
      "        const bool pinned_name =\n"
      "            (spec.id == kNetMsgSvcServerInfo &&\n"
      "             NetMsgStrEq(spec.name, \"svc_ServerInfo\")) ||\n"
      "            (spec.id == kNetMsgSvcFlattenedSerializer &&\n"
      "             NetMsgStrEq(spec.name, \"svc_FlattenedSerializer\")) ||\n"
      "            (spec.id == kNetMsgSvcClassInfo &&\n"
      "             NetMsgStrEq(spec.name, \"svc_ClassInfo\"));\n"
      "        if (!pinned_name || !NetMsgStrEq(spec.domain, "
      "\"SVC_Messages\")) "
      "{\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(NetMsgVerificationIsPinned(),\n"
      "              \"netmsgs: unpinned verification claim\");\n"
      "\n"
      "constexpr bool NetMsgKeysAreUnique() noexcept {\n"
      "    for (std::size_t i = 1; i < kNetMsgCount; ++i) {\n"
      "        const NetMsgSpec& prev = kNetMessages[i - 1];\n"
      "        const NetMsgSpec& row = kNetMessages[i];\n"
      "        if (prev.domain_hash > row.domain_hash) {\n"
      "            return false;\n"
      "        }\n"
      "        if (prev.domain_hash == row.domain_hash && prev.id >= row.id) "
      "{\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(NetMsgKeysAreUnique(),\n"
      "              \"netmsgs: rows must be sorted by (domain_hash, id) and "
      "unique\");\n"
      "\n"
      "constexpr bool NetMsgCoverageIsWellFormed() noexcept {\n"
      "    for (std::size_t i = 0; i < kNetMsgClassCoverageCount; ++i) {\n"
      "        if (kNetMsgClassCoverage[i].field_rows == 0u) {\n"
      "            return false;\n"
      "        }\n"
      "        if (kNetMsgClassCoverage[i].encoders >\n"
      "            kNetMsgClassCoverage[i].field_rows) {\n"
      "            return false;\n"
      "        }\n"
      "        if (i != 0 &&\n"
      "            kNetMsgClassCoverage[i - 1].class_hash >=\n"
      "                kNetMsgClassCoverage[i].class_hash) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(NetMsgCoverageIsWellFormed(),\n"
      "              \"netmsgs: class coverage rows must be sorted, unique and "
      "non-empty\");\n"
      "\n"
      "constexpr bool NetMsgGapsAreWellFormed() noexcept {\n"
      "    for (std::size_t i = 0; i < kNetMsgGapCount; ++i) {\n"
      "        if (kNetMsgGaps[i].count == 0ull) {\n"
      "            return false;\n"
      "        }\n"
      "        if (kNetMsgGaps[i].subject[0] == '\\0') {\n"
      "            return false;\n"
      "        }\n"
      "        if (i != 0 &&\n"
      "            Fnv1a32(kNetMsgGaps[i - 1].kind) ==\n"
      "                Fnv1a32(kNetMsgGaps[i].kind) &&\n"
      "            kNetMsgGaps[i - 1].subject_hash ==\n"
      "                kNetMsgGaps[i].subject_hash) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(NetMsgGapsAreWellFormed(),\n"
      "              \"netmsgs: gap rows must be unique and positive\");\n"
      "\n"
      "}  // namespace dota::netmsgs\n");
  return true;
}

bool WriteNetMessagesArtifact(const NetMsgTables &tables,
                              const fs::path &out_dir,
                              std::size_t &bytes_written, std::string &error) {
  std::string text;
  if (!RenderNetMessages(tables, text, error)) {
    return false;
  }
  if (!WriteFileBytes(out_dir / kNetMsgsArtifactName, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

const NetMsgRow *FindNetMessage(const NetMsgTables &tables,
                                std::uint32_t domain_hash,
                                std::int32_t id) noexcept {
  for (const NetMsgRow &row : tables.messages) {
    if (row.domain_hash == domain_hash && row.id == id) {
      return &row;
    }
  }
  return nullptr;
}

const NetMsgClassRow *FindNetMsgClass(const NetMsgTables &tables,
                                      std::uint32_t class_hash) noexcept {
  for (const NetMsgClassRow &row : tables.classes) {
    if (row.class_hash == class_hash) {
      return &row;
    }
  }
  return nullptr;
}

const NetMsgGapRow *FindNetMsgGap(const NetMsgTables &tables,
                                  std::string_view kind,
                                  std::string_view subject) noexcept {
  const std::uint32_t subject_hash = Fnv1a32(subject);
  for (const NetMsgGapRow &row : tables.gaps) {
    if (row.kind == kind && row.subject_hash == subject_hash) {
      return &row;
    }
  }
  return nullptr;
}

} // namespace fentanyl::codegen
