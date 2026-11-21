// `--emit netprops` -> netprops.gen.hpp.
//
// The emitter only reshapes rows the dumper already verified; it never invents
// a table, a type or an encoder. Identity is the project hash (FNV-1a 32) over
// the engine strings, and the artifact excludes storage offsets/offset deltas
// and every address. `detail::kNetpropEngineIndices` keeps the engine-side
// indices row-aligned as private data.

#include "fentanyl/codegen/emit_netprops.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

#include "fentanyl/codegen/emit_domain.hpp" // EscapeCppString
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"

namespace fentanyl::codegen {
namespace {

using Row = NetpropRow;

std::string Hex8(std::uint32_t value) {
  char buffer[16] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "0x%08x", value);
  return std::string(buffer, written > 0 ? static_cast<std::size_t>(written)
                                         : std::size_t{0});
}

std::string Decimal(std::int32_t value) {
  char buffer[16] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "%d", value);
  return std::string(buffer, written > 0 ? static_cast<std::size_t>(written)
                                         : std::size_t{0});
}

std::string Decimal(std::uint32_t value) {
  char buffer[16] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "%u", value);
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

// Registry order: (class_hash, field_path_hash) first, then every emitted
// field as a tie-break so the order is a total order for equal keys
// (serializer permutations legitimately share a field path). The tie-break is
// also what makes exact duplicates adjacent before they are dropped.
bool RowLess(const Row &lhs, const Row &rhs) noexcept {
  return std::tie(lhs.class_hash, lhs.field_path_hash, lhs.serializer_version,
                  lhs.flags, lhs.bit_count, lhs.encode_flags, lhs.priority,
                  lhs.group_index, lhs.change_tag, lhs.polymorphic_count,
                  lhs.class_name, lhs.field_name, lhs.field_path, lhs.type,
                  lhs.encoder, lhs.user_group, lhs.change_callback,
                  lhs.module) <
         std::tie(rhs.class_hash, rhs.field_path_hash, rhs.serializer_version,
                  rhs.flags, rhs.bit_count, rhs.encode_flags, rhs.priority,
                  rhs.group_index, rhs.change_tag, rhs.polymorphic_count,
                  rhs.class_name, rhs.field_name, rhs.field_path, rhs.type,
                  rhs.encoder, rhs.user_group, rhs.change_callback, rhs.module);
}

bool SameRow(const Row &lhs, const Row &rhs) noexcept {
  return lhs.class_hash == rhs.class_hash &&
         lhs.field_path_hash == rhs.field_path_hash &&
         lhs.serializer_version == rhs.serializer_version &&
         lhs.flags == rhs.flags && lhs.bit_count == rhs.bit_count &&
         lhs.encode_flags == rhs.encode_flags && lhs.priority == rhs.priority &&
         lhs.group_index == rhs.group_index &&
         lhs.change_tag == rhs.change_tag &&
         lhs.polymorphic_count == rhs.polymorphic_count &&
         lhs.class_name == rhs.class_name && lhs.field_name == rhs.field_name &&
         lhs.field_path == rhs.field_path && lhs.type == rhs.type &&
         lhs.encoder == rhs.encoder && lhs.user_group == rhs.user_group &&
         lhs.change_callback == rhs.change_callback && lhs.module == rhs.module;
}

bool KeyLess(const Row &row, std::uint32_t class_hash,
             std::uint32_t field_path_hash) noexcept {
  return row.class_hash < class_hash || (row.class_hash == class_hash &&
                                         row.field_path_hash < field_path_hash);
}

void Append(std::string &out, std::string_view text) { out.append(text); }

void AppendCppString(std::string &out, const std::string &value) {
  out.push_back('"');
  out += EscapeCppString(value);
  out.push_back('"');
}

void Bump(std::map<std::string, std::uint64_t> &counts, const char *key) {
  ++counts[key];
}

template <class Member>
std::uint64_t CountDistinctStrings(const std::vector<Row> &rows,
                                   Member member) {
  std::set<std::string> seen;
  for (const Row &row : rows) {
    const std::string &value = member(row);
    if (!value.empty()) {
      seen.insert(value);
    }
  }
  return static_cast<std::uint64_t>(seen.size());
}

} // namespace

NetpropTables BuildNetpropTables(const DumpIR &ir) {
  NetpropTables tables;
  std::vector<Row> rows;
  rows.reserve(ir.serializer_netprops.size());

  for (const fenv::NetpropIR &raw : ir.serializer_netprops) {
    if (raw.table.empty()) {
      Bump(tables.skips, "netprop_rows_table_empty");
      continue;
    }
    if (raw.name.empty()) {
      Bump(tables.skips, "netprop_rows_field_name_empty");
      continue;
    }
    const std::string derived = raw.table + "." + raw.name;
    if (!raw.path.empty() && raw.path != derived) {
      // The dumper contract defines path as "<table>.<name>"; a different
      // string means the row cannot be keyed consistently. Count and drop
      // instead of minting two competing identities for one field.
      Bump(tables.skips, "netprop_rows_path_mismatch");
      continue;
    }

    Row row;
    row.module = raw.module;
    row.class_name = raw.table;
    row.field_name = raw.name;
    row.field_path = derived;
    row.type = raw.type;
    row.encoder = raw.encoder;
    row.user_group = raw.user_group;
    row.change_callback = raw.change_callback;
    row.class_hash = Fnv1a32(row.class_name);
    row.field_path_hash = Fnv1a32(row.field_path);
    row.flags = raw.flags;
    row.bit_count = raw.bit_count;
    row.encode_flags = raw.encode_flags;
    row.priority = raw.priority;
    row.serializer_version = raw.serializer_version;
    row.change_tag = raw.change_tag;
    row.group_index = raw.group_index;
    row.polymorphic_count = raw.polymorphic_count;
    rows.push_back(std::move(row));
  }

  std::sort(rows.begin(), rows.end(), RowLess);
  std::vector<Row> unique;
  unique.reserve(rows.size());
  std::uint64_t duplicates = 0;
  for (Row &row : rows) {
    if (!unique.empty() && SameRow(unique.back(), row)) {
      ++duplicates;
      continue;
    }
    unique.push_back(std::move(row));
  }
  tables.rows = std::move(unique);

  std::set<std::uint32_t> classes;
  std::set<std::pair<std::uint32_t, std::uint32_t>> keys;
  for (const Row &row : tables.rows) {
    classes.insert(row.class_hash);
    keys.emplace(row.class_hash, row.field_path_hash);
  }

  tables.counts["netprop_rows"] =
      static_cast<std::uint64_t>(tables.rows.size());
  tables.counts["netprop_classes"] = static_cast<std::uint64_t>(classes.size());
  tables.counts["netprop_field_keys"] = static_cast<std::uint64_t>(keys.size());
  tables.counts["netprop_encoders"] = CountDistinctStrings(
      tables.rows,
      [](const Row &row) -> const std::string & { return row.encoder; });
  tables.counts["netprop_user_groups"] = CountDistinctStrings(
      tables.rows,
      [](const Row &row) -> const std::string & { return row.user_group; });
  tables.counts["netprop_change_callbacks"] = CountDistinctStrings(
      tables.rows, [](const Row &row) -> const std::string & {
        return row.change_callback;
      });
  if (duplicates != 0) {
    tables.counts["netprop_duplicate_rows"] = duplicates;
  }
  return tables;
}

bool ValidateNetpropTables(const NetpropTables &tables, std::string &error) {
  error.clear();
  if (tables.rows.empty()) {
    error = "netprop registry is empty";
    return false;
  }

  std::map<std::uint32_t, std::string> class_names;
  std::map<std::pair<std::uint32_t, std::uint32_t>, std::string> field_keys;
  for (std::size_t index = 0; index < tables.rows.size(); ++index) {
    const Row &row = tables.rows[index];
    const std::string label = "row " + std::to_string(index) + " (" +
                              (row.field_path.empty() ? "?" : row.field_path) +
                              ")";
    if (row.class_name.empty() || row.field_name.empty() ||
        row.field_path.empty()) {
      error = label + ": class/field/path must be non-empty";
      return false;
    }
    if (row.class_hash != Fnv1a32(row.class_name)) {
      error = label + ": class_hash is not FNV-1a 32(class_name)";
      return false;
    }
    if (row.field_path_hash != Fnv1a32(row.field_path)) {
      error = label + ": field_path_hash is not FNV-1a 32(field_path)";
      return false;
    }
    if (row.field_path != row.class_name + "." + row.field_name) {
      error = label + ": field_path must equal \"<class>.<field>\"";
      return false;
    }
    if (row.priority > 0x7Fu) {
      error = label + ": priority must fit the verified 7 bits";
      return false;
    }
    if (row.polymorphic_count < 0) {
      error = label + ": polymorphic_count must be non-negative";
      return false;
    }
    if (index != 0 && RowLess(row, tables.rows[index - 1])) {
      error = label + ": rows must be sorted by (class_hash, field_path_hash)";
      return false;
    }
    if (index != 0 && SameRow(row, tables.rows[index - 1])) {
      error = label + ": duplicate row";
      return false;
    }

    const auto class_it = class_names.emplace(row.class_hash, row.class_name);
    if (!class_it.second && class_it.first->second != row.class_name) {
      error = label + ": class_hash collision between \"" +
              class_it.first->second + "\" and \"" + row.class_name + "\"";
      return false;
    }
    const auto key = std::make_pair(row.class_hash, row.field_path_hash);
    const auto key_it = field_keys.emplace(key, row.field_path);
    if (!key_it.second && key_it.first->second != row.field_path) {
      error = label + ": field_path_hash collision between \"" +
              key_it.first->second + "\" and \"" + row.field_path + "\"";
      return false;
    }
  }
  return true;
}

bool RenderNetprops(const NetpropTables &tables, std::string &out,
                    std::string &error) {
  error.clear();
  out.clear();
  if (tables.rows.empty()) {
    error = "refusing to render an empty netprop registry";
    return false;
  }

  const auto count_of = [&tables](const char *key) -> std::uint64_t {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0 : it->second;
  };

  Append(out,
         "// Auto-generated by fenv-codegen --emit netprops (C++20, no "
         "Python).\n"
         "// Do not edit. Registry v1: flattened-serializer netprop "
         "fields.\n"
         "//\n"
         "// Source: project-dumper DumpIR `netprops` rows from the\n"
         "// networksystem.dll FlattenedSerializersVersion001 graph\n"
         "// (docs/ida_contracts/netprops_full.md). Identity is FNV-1a 32 over "
         "the\n"
         "// engine strings:\n"
         "//   class_hash      = FNV-1a 32(class_name)\n"
         "//   field_path_hash = FNV-1a 32(field_path), field_path == "
         "\"<class>.<field>\"\n"
         "//\n"
         "// Storage offsets, offset deltas and addresses are deliberately "
         "absent:\n"
         "// this is an identity + wire-shape registry, not a memory layout.\n"
         "// Engine-side indices (priority, change tag, user-group index,\n"
         "// polymorphic count) live in detail::kNetpropEngineIndices as "
         "private\n"
         "// data, aligned by row, and are not part of the lookup contract.\n"
         "//\n"
         "// Rows: ");
  Append(out, Decimal(count_of("netprop_rows")));
  Append(out, " | classes: ");
  Append(out, Decimal(count_of("netprop_classes")));
  Append(out, " | field keys: ");
  Append(out, Decimal(count_of("netprop_field_keys")));
  Append(out, " | encoders: ");
  Append(out, Decimal(count_of("netprop_encoders")));
  Append(out, " | user groups: ");
  Append(out, Decimal(count_of("netprop_user_groups")));
  Append(out, " | change callbacks: ");
  Append(out, Decimal(count_of("netprop_change_callbacks")));
  Append(out, "\n"
              "\n"
              "#pragma once\n"
              "\n"
              "#include <cstddef>\n"
              "#include <cstdint>\n"
              "\n"
              "namespace dota::netprops {\n"
              "\n"
              "inline constexpr std::uint32_t kNetpropRegistryVersion = ");
  Append(out, Decimal(kNetpropRegistryVersion));
  Append(out, "u;\ninline constexpr std::size_t kNetpropSpecCount = ");
  Append(out, Decimal(count_of("netprop_rows")));
  Append(out, "u;\ninline constexpr std::size_t kNetpropClassCount = ");
  Append(out, Decimal(count_of("netprop_classes")));
  Append(out, "u;\ninline constexpr std::size_t kNetpropFieldKeyCount = ");
  Append(out, Decimal(count_of("netprop_field_keys")));
  Append(out, "u;\ninline constexpr std::size_t kNetpropEncoderCount = ");
  Append(out, Decimal(count_of("netprop_encoders")));
  Append(out, "u;\ninline constexpr std::size_t kNetpropUserGroupCount = ");
  Append(out, Decimal(count_of("netprop_user_groups")));
  Append(out,
         "u;\ninline constexpr std::size_t kNetpropChangeCallbackCount = ");
  Append(out, Decimal(count_of("netprop_change_callbacks")));
  Append(
      out,
      "u;\n"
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
      "constexpr std::size_t NetpropStrLen(const char* text) noexcept {\n"
      "    std::size_t length = 0;\n"
      "    if (text != nullptr) {\n"
      "        while (text[length] != '\\0') {\n"
      "            ++length;\n"
      "        }\n"
      "    }\n"
      "    return length;\n"
      "}\n"
      "\n"
      "constexpr bool NetpropStrEq(const char* lhs, const char* rhs) noexcept "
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
      "constexpr bool NetpropPathMatches(const char* class_name,\n"
      "                                  const char* field_name,\n"
      "                                  const char* field_path) noexcept {\n"
      "    if (class_name == nullptr || field_name == nullptr ||\n"
      "        field_path == nullptr) {\n"
      "        return false;\n"
      "    }\n"
      "    std::size_t at = 0;\n"
      "    while (class_name[at] != '\\0') {\n"
      "        if (field_path[at] != class_name[at]) {\n"
      "            return false;\n"
      "        }\n"
      "        ++at;\n"
      "    }\n"
      "    if (field_path[at] != '.') {\n"
      "        return false;\n"
      "    }\n"
      "    ++at;\n"
      "    std::size_t field_at = 0;\n"
      "    while (field_name[field_at] != '\\0') {\n"
      "        if (field_path[at] != field_name[field_at]) {\n"
      "            return false;\n"
      "        }\n"
      "        ++at;\n"
      "        ++field_at;\n"
      "    }\n"
      "    return field_path[at] == '\\0';\n"
      "}\n"
      "\n"
      "// Field serializer flags (field +0xD0; docs/ida_contracts/"
      "netprops_full.md section 6).\n"
      "enum class NetpropFieldFlags : std::uint32_t {\n"
      "    None = 0u,\n"
      "    SkipRecurse = 0x01u,\n"
      "    Fake = 0x04u,\n"
      "    SignedEnum = 0x10u,\n"
      "    Polymorphic = 0x40u,\n"
      "    Dynamic = 0x80u,\n"
      "};\n"
      "\n"
      "constexpr bool HasNetpropFieldFlag(\n"
      "    std::uint32_t flags, NetpropFieldFlags bit) noexcept {\n"
      "    return (flags & static_cast<std::uint32_t>(bit)) != 0u;\n"
      "}\n"
      "\n"
      "// QFE_* quantisation bits from the encoder range probe (section "
      "5.3).\n"
      "enum class NetpropEncodeFlags : std::uint32_t {\n"
      "    None = 0u,\n"
      "    RoundDown = 0x01u,\n"
      "    RoundUp = 0x02u,\n"
      "    Zero = 0x04u,\n"
      "    Integer = 0x08u,\n"
      "};\n"
      "\n"
      "constexpr bool HasNetpropEncodeFlag(\n"
      "    std::uint32_t flags, NetpropEncodeFlags bit) noexcept {\n"
      "    return (flags & static_cast<std::uint32_t>(bit)) != 0u;\n"
      "}\n"
      "\n"
      "struct NetpropSpec {\n"
      "    std::uint32_t class_hash;\n"
      "    std::uint32_t field_path_hash;\n"
      "    const char* module;\n"
      "    const char* class_name;\n"
      "    const char* field_name;\n"
      "    const char* field_path;\n"
      "    const char* type;\n"
      "    const char* encoder;\n"
      "    const char* user_group;\n"
      "    const char* change_callback;\n"
      "    std::uint32_t flags;\n"
      "    std::uint32_t bit_count;\n"
      "    std::uint32_t encode_flags;\n"
      "    std::int32_t serializer_version;\n"
      "};\n"
      "\n"
      "inline constexpr NetpropSpec kNetpropSpecs[] = {\n");

  for (const Row &row : tables.rows) {
    Append(out, "    // ");
    Append(out, row.module.empty() ? "?" : row.module);
    Append(out, " / ");
    Append(out, row.field_path);
    Append(out, " (serializer v");
    Append(out, Decimal(row.serializer_version));
    Append(out, ")\n    // class_hash = FNV-1a 32(\"");
    Append(out, EscapeCppString(row.class_name));
    Append(out, "\"); field_path_hash = FNV-1a 32(\"");
    Append(out, EscapeCppString(row.field_path));
    Append(out, "\")\n    {");
    Append(out, Hex8(row.class_hash));
    Append(out, "u, ");
    Append(out, Hex8(row.field_path_hash));
    Append(out, "u,\n     ");
    AppendCppString(out, row.module);
    Append(out, ",\n     ");
    AppendCppString(out, row.class_name);
    Append(out, ",\n     ");
    AppendCppString(out, row.field_name);
    Append(out, ",\n     ");
    AppendCppString(out, row.field_path);
    Append(out, ",\n     ");
    AppendCppString(out, row.type);
    Append(out, ",\n     ");
    AppendCppString(out, row.encoder);
    Append(out, ",\n     ");
    AppendCppString(out, row.user_group);
    Append(out, ",\n     ");
    AppendCppString(out, row.change_callback);
    Append(out, ",\n     ");
    Append(out, Hex8(row.flags));
    Append(out, "u, ");
    Append(out, Decimal(row.bit_count));
    Append(out, "u, ");
    Append(out, Hex8(row.encode_flags));
    Append(out, "u, ");
    Append(out, Decimal(row.serializer_version));
    Append(out, "},\n");
  }

  Append(out, "};\n"
              "\n"
              "inline constexpr std::size_t kNetpropSpecTableCount =\n"
              "    sizeof(kNetpropSpecs) / sizeof(kNetpropSpecs[0]);\n"
              "static_assert(kNetpropSpecTableCount == kNetpropSpecCount,\n"
              "              \"netprops: spec count drifted from the generated "
              "pin\");\n"
              "static_assert(kNetpropSpecTableCount > 0u,\n"
              "              \"netprops: empty spec table\");\n"
              "static_assert(kNetpropClassCount > 0u,\n"
              "              \"netprops: class count must be positive\");\n"
              "\n");

  for (std::size_t index = 0; index < tables.rows.size(); ++index) {
    const Row &row = tables.rows[index];
    const std::string at = std::to_string(index);
    const std::string label =
        row.module.empty() ? row.field_path : row.module + "/" + row.field_path;
    Append(out, "// ");
    Append(out, label);
    Append(out, "\nstatic_assert(kNetpropSpecs[");
    Append(out, at);
    Append(out, "].class_hash == Fnv1a32(kNetpropSpecs[");
    Append(out, at);
    Append(out, "].class_name),\n              \"netprops ");
    Append(out, label);
    Append(out,
           ": class_hash != FNV(class_name)\");\nstatic_assert(kNetpropSpecs[");
    Append(out, at);
    Append(out, "].field_path_hash == Fnv1a32(kNetpropSpecs[");
    Append(out, at);
    Append(out, "].field_path),\n              \"netprops ");
    Append(out, label);
    Append(out, ": field_path_hash != "
                "FNV(field_path)\");\nstatic_assert(NetpropPathMatches("
                "kNetpropSpecs[");
    Append(out, at);
    Append(out, "].class_name, kNetpropSpecs[");
    Append(out, at);
    Append(out, "].field_name, kNetpropSpecs[");
    Append(out, at);
    Append(out, "].field_path),\n              \"netprops ");
    Append(out, label);
    Append(out, ": field_path != class.field\");\n");
  }

  Append(
      out,
      "\n"
      "constexpr bool NetpropSameRow(const NetpropSpec& lhs,\n"
      "                              const NetpropSpec& rhs) noexcept {\n"
      "    return lhs.class_hash == rhs.class_hash &&\n"
      "           lhs.field_path_hash == rhs.field_path_hash &&\n"
      "           lhs.flags == rhs.flags && lhs.bit_count == rhs.bit_count "
      "&&\n"
      "           lhs.encode_flags == rhs.encode_flags &&\n"
      "           lhs.serializer_version == rhs.serializer_version &&\n"
      "           NetpropStrEq(lhs.module, rhs.module) &&\n"
      "           NetpropStrEq(lhs.class_name, rhs.class_name) &&\n"
      "           NetpropStrEq(lhs.field_name, rhs.field_name) &&\n"
      "           NetpropStrEq(lhs.field_path, rhs.field_path) &&\n"
      "           NetpropStrEq(lhs.type, rhs.type) &&\n"
      "           NetpropStrEq(lhs.encoder, rhs.encoder) &&\n"
      "           NetpropStrEq(lhs.user_group, rhs.user_group) &&\n"
      "           NetpropStrEq(lhs.change_callback, rhs.change_callback);\n"
      "}\n"
      "\n"
      "constexpr bool NetpropRowsAreSorted() noexcept {\n"
      "    for (std::size_t i = 1; i < kNetpropSpecCount; ++i) {\n"
      "        const NetpropSpec& prev = kNetpropSpecs[i - 1];\n"
      "        const NetpropSpec& row = kNetpropSpecs[i];\n"
      "        if (row.class_hash < prev.class_hash) {\n"
      "            return false;\n"
      "        }\n"
      "        if (row.class_hash == prev.class_hash &&\n"
      "            row.field_path_hash < prev.field_path_hash) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(NetpropRowsAreSorted(),\n"
      "              \"netprops: rows must be sorted by (class_hash, "
      "field_path_hash)\");\n"
      "\n"
      "constexpr bool NetpropRowsAreDistinct() noexcept {\n"
      "    for (std::size_t i = 1; i < kNetpropSpecCount; ++i) {\n"
      "        if (NetpropSameRow(kNetpropSpecs[i - 1], kNetpropSpecs[i])) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(NetpropRowsAreDistinct(),\n"
      "              \"netprops: duplicate row (same emitted fields)\");\n"
      "\n"
      "constexpr bool NetpropKeyLess(const NetpropSpec& row,\n"
      "                              std::uint32_t class_hash,\n"
      "                              std::uint32_t field_path_hash) noexcept "
      "{\n"
      "    return row.class_hash < class_hash ||\n"
      "           (row.class_hash == class_hash &&\n"
      "            row.field_path_hash < field_path_hash);\n"
      "}\n"
      "\n"
      "// First row for the key. Serializer permutations may share a path; "
      "they "
      "are\n"
      "// ordered by serializer_version, so the lowest version wins.\n"
      "constexpr const NetpropSpec* FindNetprop(\n"
      "    std::uint32_t class_hash, std::uint32_t field_path_hash) noexcept "
      "{\n"
      "    std::size_t low = 0;\n"
      "    std::size_t high = kNetpropSpecCount;\n"
      "    while (low < high) {\n"
      "        const std::size_t mid = low + (high - low) / 2;\n"
      "        if (NetpropKeyLess(kNetpropSpecs[mid], class_hash, "
      "field_path_hash)) {\n"
      "            low = mid + 1;\n"
      "        } else {\n"
      "            high = mid;\n"
      "        }\n"
      "    }\n"
      "    if (low < kNetpropSpecCount &&\n"
      "        kNetpropSpecs[low].class_hash == class_hash &&\n"
      "        kNetpropSpecs[low].field_path_hash == field_path_hash) {\n"
      "        return &kNetpropSpecs[low];\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "struct NetpropClassRange {\n"
      "    const NetpropSpec* first;\n"
      "    std::size_t count;\n"
      "};\n"
      "\n"
      "constexpr NetpropClassRange FindNetpropByClass(\n"
      "    std::uint32_t class_hash) noexcept {\n"
      "    std::size_t low = 0;\n"
      "    std::size_t high = kNetpropSpecCount;\n"
      "    while (low < high) {\n"
      "        const std::size_t mid = low + (high - low) / 2;\n"
      "        if (kNetpropSpecs[mid].class_hash < class_hash) {\n"
      "            low = mid + 1;\n"
      "        } else {\n"
      "            high = mid;\n"
      "        }\n"
      "    }\n"
      "    std::size_t end = low;\n"
      "    while (end < kNetpropSpecCount &&\n"
      "           kNetpropSpecs[end].class_hash == class_hash) {\n"
      "        ++end;\n"
      "    }\n"
      "    if (end == low) {\n"
      "        return {nullptr, 0u};\n"
      "    }\n"
      "    return {&kNetpropSpecs[low], end - low};\n"
      "}\n"
      "\n"
      "namespace detail {\n"
      "\n"
      "// Private, row-aligned engine indices. These are lookup hints from the "
      "local\n"
      "// serializer graph (not offsets and not addresses); they are not part "
      "of "
      "the\n"
      "// public contract and must not be used to compute memory addresses.\n"
      "struct NetpropEngineIndices {\n"
      "    std::uint32_t priority;\n"
      "    std::uint32_t change_tag;\n"
      "    std::uint8_t group_index;\n"
      "    std::int32_t polymorphic_count;\n"
      "};\n"
      "\n"
      "inline constexpr NetpropEngineIndices kNetpropEngineIndices[] = {\n");

  for (const Row &row : tables.rows) {
    Append(out, "    // ");
    Append(out, row.field_path);
    Append(out, "\n    {");
    Append(out, Decimal(row.priority));
    Append(out, "u, ");
    Append(out, Decimal(row.change_tag));
    Append(out, "u, ");
    Append(out, Decimal(static_cast<std::uint32_t>(row.group_index)));
    Append(out, "u, ");
    Append(out, Decimal(row.polymorphic_count));
    Append(out, "},\n");
  }

  Append(
      out,
      "};\n"
      "static_assert(sizeof(kNetpropEngineIndices) /\n"
      "                      sizeof(kNetpropEngineIndices[0]) ==\n"
      "                  kNetpropSpecCount,\n"
      "              \"netprops: engine index table is not row-aligned\");\n"
      "\n"
      "constexpr const NetpropEngineIndices* NetpropIndicesAt(\n"
      "    std::size_t index) noexcept {\n"
      "    return index < kNetpropSpecCount ? &kNetpropEngineIndices[index]\n"
      "                                     : nullptr;\n"
      "}\n"
      "\n"
      "}  // namespace detail\n"
      "\n"
      "}  // namespace dota::netprops\n");
  return true;
}

bool WriteNetpropsArtifact(const NetpropTables &tables,
                           const std::filesystem::path &out_dir,
                           std::size_t &bytes_written, std::string &error) {
  std::string text;
  if (!RenderNetprops(tables, text, error)) {
    return false;
  }
  if (!WriteFileBytes(out_dir / kNetpropsArtifactName, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

const NetpropRow *FindNetprop(const NetpropTables &tables,
                              std::uint32_t class_hash,
                              std::uint32_t field_path_hash) noexcept {
  std::size_t low = 0;
  std::size_t high = tables.rows.size();
  while (low < high) {
    const std::size_t mid = low + (high - low) / 2;
    if (KeyLess(tables.rows[mid], class_hash, field_path_hash)) {
      low = mid + 1;
    } else {
      high = mid;
    }
  }
  if (low < tables.rows.size() && tables.rows[low].class_hash == class_hash &&
      tables.rows[low].field_path_hash == field_path_hash) {
    return &tables.rows[low];
  }
  return nullptr;
}

NetpropClassRange FindNetpropByClass(const NetpropTables &tables,
                                     std::uint32_t class_hash) noexcept {
  std::size_t low = 0;
  std::size_t high = tables.rows.size();
  while (low < high) {
    const std::size_t mid = low + (high - low) / 2;
    if (tables.rows[mid].class_hash < class_hash) {
      low = mid + 1;
    } else {
      high = mid;
    }
  }
  std::size_t end = low;
  while (end < tables.rows.size() &&
         tables.rows[end].class_hash == class_hash) {
    ++end;
  }
  if (end == low) {
    return {};
  }
  return {&tables.rows[low], end - low};
}

} // namespace fentanyl::codegen
