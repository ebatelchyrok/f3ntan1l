// `--emit netprops` -> include-only netprops.gen.hpp umbrella plus sharded
// netprops/<module>/part-NNN.gen.hpp headers and
// netprops/netprop_types.gen.hpp.
//
// The emitter only reshapes rows the dumper already verified; it never invents
// a table, a type or an encoder. Identity is the project hash (FNV-1a 32) over
// the engine strings, and the artifact excludes storage offsets/offset deltas
// and every address. Each shard's `detail::kNetpropEngineIndices` keeps the
// engine-side indices row-aligned as private data.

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
  // The generated registry has no private engine indices in NetpropSpec, so a
  // row is a duplicate exactly when every *emitted* field matches. Two rows
  // that differ only in priority/change-tag/group/polymorphic count render the
  // same NetpropSpec and would trip the header's distinctness assert.
  return lhs.class_hash == rhs.class_hash &&
         lhs.field_path_hash == rhs.field_path_hash &&
         lhs.serializer_version == rhs.serializer_version &&
         lhs.flags == rhs.flags && lhs.bit_count == rhs.bit_count &&
         lhs.encode_flags == rhs.encode_flags &&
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

namespace {

// Conservative per-row overhead: quoted string bytes are added separately.
// Three row asserts (~780 bytes), the engine-index row and the two comment
// lines keep a live row near 1.2 KB, so the estimate stays above the render.
constexpr std::size_t kNetpropRowOverheadBytes = 1300;

std::string ModuleStem(std::string_view module) {
  std::string_view name = module;
  const std::size_t slash = name.find_last_of("\\/");
  if (slash != std::string_view::npos) {
    name.remove_prefix(slash + 1);
  }
  const std::size_t dot = name.find_last_of('.');
  if (dot != std::string_view::npos) {
    name = name.substr(0, dot);
  }
  std::string stem;
  stem.reserve(name.size());
  for (const char ch : name) {
    if (ch >= 'A' && ch <= 'Z') {
      stem.push_back(static_cast<char>(ch - 'A' + 'a'));
    } else if ((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
               ch == '_') {
      stem.push_back(ch);
    } else {
      stem.push_back('_');
    }
  }
  return stem.empty() ? std::string("unknown") : stem;
}

std::string PartName(std::size_t part) {
  char buffer[16] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "%03u",
                                    static_cast<unsigned>(part));
  return std::string(buffer, written > 0 ? static_cast<std::size_t>(written)
                                         : std::size_t{0});
}

std::string ShardIdent(const NetpropShard &shard) {
  return "shard_" + shard.stem + "_" + PartName(shard.part);
}

std::size_t RowEstimateBytes(const NetpropRow &row) {
  return kNetpropRowOverheadBytes + row.module.size() + row.class_name.size() +
         row.field_name.size() + row.field_path.size() + row.type.size() +
         row.encoder.size() + row.user_group.size() +
         row.change_callback.size();
}

void AppendSpecRow(std::string &out, const NetpropRow &row) {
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

void AppendRowAsserts(std::string &out, const NetpropRow &row,
                      std::size_t index) {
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

void AppendEngineIndexRow(std::string &out, const NetpropRow &row) {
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

std::size_t CountNeedle(std::string_view text, std::string_view needle) {
  if (needle.empty() || text.size() < needle.size()) {
    return 0;
  }
  std::size_t count = 0;
  std::size_t at = text.find(needle);
  while (at != std::string_view::npos) {
    ++count;
    at = text.find(needle, at + needle.size());
  }
  return count;
}

std::size_t CountLines(std::string_view text) {
  if (text.empty()) {
    return 0;
  }
  std::size_t lines = 0;
  for (const char ch : text) {
    if (ch == '\n') {
      ++lines;
    }
  }
  if (text.back() != '\n') {
    ++lines;
  }
  return lines;
}

void CollectIncludes(std::string_view text, std::set<std::string> &out) {
  constexpr std::string_view kPrefix = "#include \"";
  std::size_t at = 0;
  while (at < text.size()) {
    std::size_t end = text.find('\n', at);
    if (end == std::string_view::npos) {
      end = text.size();
    }
    const std::string_view line = text.substr(at, end - at);
    if (line.size() > kPrefix.size() &&
        line.compare(0, kPrefix.size(), kPrefix) == 0) {
      const std::size_t close = line.find('"', kPrefix.size());
      if (close != std::string_view::npos) {
        out.emplace(
            std::string(line.substr(kPrefix.size(), close - kPrefix.size())));
      }
    }
    if (end == text.size()) {
      break;
    }
    at = end + 1;
  }
}

// Contiguous whole-class runs, assigned to the module directory of the run's
// first class, cut when adding the next class would exceed `max_bytes`. Rows
// are already sorted by class_hash, so a class never straddles a boundary.
std::vector<NetpropShard>
PlanShardsByBudget(const std::vector<NetpropRow> &rows, std::size_t max_bytes) {
  std::vector<NetpropShard> shards;
  if (rows.empty()) {
    return shards;
  }
  std::map<std::string, std::size_t> next_part;
  std::map<std::string, std::string> stem_for_module;
  std::set<std::string> used_stems;
  // Two raw modules can sanitize to the same stem (client.dll / client.exe);
  // disambiguate by first appearance so the namespace/file names stay unique.
  const auto stem_of = [&stem_for_module,
                        &used_stems](const std::string &raw) -> std::string {
    const auto known = stem_for_module.find(raw);
    if (known != stem_for_module.end()) {
      return known->second;
    }
    const std::string base = ModuleStem(raw);
    std::string candidate = base;
    std::uint32_t suffix = 2;
    while (!used_stems.insert(candidate).second) {
      candidate = base + "_" + std::to_string(suffix);
      ++suffix;
    }
    stem_for_module.emplace(raw, candidate);
    return candidate;
  };
  std::size_t index = 0;
  bool open = false;
  std::size_t begin = 0;
  std::size_t bytes = 0;
  std::string module;
  std::string stem;
  const auto flush = [&](std::size_t end) {
    NetpropShard shard;
    shard.module = module;
    shard.stem = stem;
    shard.part = next_part[stem]++;
    shard.first_row = begin;
    shard.row_count = end - begin;
    shard.relative_path =
        std::filesystem::path(kNetpropsShardDir) / stem /
        (std::string("part-") + PartName(shard.part) + ".gen.hpp");
    shards.push_back(std::move(shard));
    open = false;
    bytes = 0;
  };

  while (index < rows.size()) {
    const std::uint32_t class_hash = rows[index].class_hash;
    std::size_t class_end = index + 1;
    while (class_end < rows.size() &&
           rows[class_end].class_hash == class_hash) {
      ++class_end;
    }
    std::size_t class_bytes = 0;
    for (std::size_t row_index = index; row_index < class_end; ++row_index) {
      class_bytes += RowEstimateBytes(rows[row_index]);
    }
    const std::string class_module = rows[index].module;
    const std::string class_stem = stem_of(class_module);
    if (open && (class_stem != stem ||
                 (bytes != 0 && bytes + class_bytes > max_bytes))) {
      flush(index);
    }
    if (!open) {
      begin = index;
      bytes = 0;
      module = class_module;
      stem = class_stem;
      open = true;
    }
    bytes += class_bytes;
    index = class_end;
  }
  if (open) {
    flush(rows.size());
  }
  return shards;
}

} // namespace

bool RenderNetpropTypes(std::string &out) {
  out.clear();
  Append(
      out,
      "// Auto-generated by fenv-codegen --emit netprops (C++20, no "
      "Python).\n"
      "// Do not edit. Shared types for the sharded netprop registry.\n"
      "//\n"
      "// Included by the netprops.gen.hpp umbrella and by every shard. Keep\n"
      "// this file definition-only: it carries no rows and no counts.\n"
      "\n"
      "#pragma once\n"
      "\n"
      "#include <cstddef>\n"
      "#include <cstdint>\n"
      "\n"
      "namespace dota::netprops {\n"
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
      "struct NetpropClassRange {\n"
      "    const NetpropSpec* first;\n"
      "    std::size_t count;\n"
      "};\n"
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
      "constexpr bool NetpropKeyLess(const NetpropSpec& row,\n"
      "                              std::uint32_t class_hash,\n"
      "                              std::uint32_t field_path_hash) noexcept "
      "{\n"
      "    return row.class_hash < class_hash ||\n"
      "           (row.class_hash == class_hash &&\n"
      "            row.field_path_hash < field_path_hash);\n"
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
      "}  // namespace detail\n"
      "\n"
      "}  // namespace dota::netprops\n");
  return true;
}

namespace {

void RenderNetpropShard(const NetpropTables &tables, const NetpropShard &shard,
                        std::size_t shard_index, std::size_t shard_total,
                        std::string &out) {
  out.clear();
  std::size_t reserve_bytes = 8192;
  for (std::size_t offset = 0; offset < shard.row_count; ++offset) {
    reserve_bytes += RowEstimateBytes(tables.rows[shard.first_row + offset]);
  }
  out.reserve(reserve_bytes);

  Append(out, "#pragma once\n\n");
  Append(out, "// Auto-generated by fenv-codegen --emit netprops (C++20, no "
              "Python).\n");
  Append(out, "// Do not edit. Shard ");
  Append(out, Decimal(static_cast<std::uint64_t>(shard_index + 1)));
  Append(out, "/");
  Append(out, Decimal(static_cast<std::uint64_t>(shard_total)));
  Append(out, " of the sharded netprop registry (umbrella: "
              "netprops.gen.hpp).\n");
  Append(out, "// module: ");
  Append(out, shard.module.empty() ? "?" : shard.module);
  Append(out, " | stem: netprops/");
  Append(out, shard.stem);
  Append(out, "/ | rows: ");
  Append(out, Decimal(static_cast<std::uint64_t>(shard.row_count)));
  Append(out, " | first_row: ");
  Append(out, Decimal(static_cast<std::uint64_t>(shard.first_row)));
  Append(out, "\n//\n"
              "// Contiguous whole-class run: a serializer class never crosses "
              "a shard\n"
              "// boundary, so FindNetpropByClass keeps one contiguous block. "
              "Identity is\n"
              "// FNV-1a 32 over the engine strings; storage offsets, offset "
              "deltas and\n"
              "// addresses are deliberately absent.\n"
              "\n"
              "#include \"");
  Append(out, kNetpropsTypesArtifactName);
  Append(out, "\"\n\nnamespace dota::netprops::detail::");
  Append(out, ShardIdent(shard));
  Append(out, " {\n\ninline constexpr NetpropSpec kNetpropSpecs[] = {\n");

  for (std::size_t offset = 0; offset < shard.row_count; ++offset) {
    AppendSpecRow(out, tables.rows[shard.first_row + offset]);
  }

  Append(out, "};\n\ninline constexpr std::size_t kNetpropSpecCount = ");
  Append(out, Decimal(static_cast<std::uint64_t>(shard.row_count)));
  Append(out, "u;\n"
              "\n"
              "inline constexpr std::size_t kNetpropSpecTableCount =\n"
              "    sizeof(kNetpropSpecs) / sizeof(kNetpropSpecs[0]);\n"
              "static_assert(kNetpropSpecTableCount == kNetpropSpecCount,\n"
              "              \"netprops-shard: spec count drifted from the "
              "generated pin\");\n"
              "static_assert(kNetpropSpecTableCount > 0u,\n"
              "              \"netprops-shard: empty spec table\");\n"
              "\n");

  for (std::size_t offset = 0; offset < shard.row_count; ++offset) {
    AppendRowAsserts(out, tables.rows[shard.first_row + offset], offset);
  }

  Append(
      out,
      "\n"
      "constexpr bool NetpropShardRowsAreSorted() noexcept {\n"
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
      "static_assert(NetpropShardRowsAreSorted(),\n"
      "              \"netprops-shard: rows must be sorted by (class_hash, "
      "field_path_hash)\");\n"
      "\n"
      "constexpr bool NetpropShardRowsAreDistinct() noexcept {\n"
      "    for (std::size_t i = 1; i < kNetpropSpecCount; ++i) {\n"
      "        if (NetpropSameRow(kNetpropSpecs[i - 1], kNetpropSpecs[i])) "
      "{\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(NetpropShardRowsAreDistinct(),\n"
      "              \"netprops-shard: duplicate row (same emitted "
      "fields)\");\n"
      "\n"
      "inline constexpr detail::NetpropEngineIndices kNetpropEngineIndices[] "
      "= {\n");

  for (std::size_t offset = 0; offset < shard.row_count; ++offset) {
    AppendEngineIndexRow(out, tables.rows[shard.first_row + offset]);
  }

  Append(out, "};\n"
              "static_assert(sizeof(kNetpropEngineIndices) /\n"
              "                      sizeof(kNetpropEngineIndices[0]) ==\n"
              "                  kNetpropSpecCount,\n"
              "              \"netprops-shard: engine index table is not "
              "row-aligned\");\n"
              "\n"
              "}  // namespace dota::netprops::detail::");
  Append(out, ShardIdent(shard));
  Append(out, "\n");
}

void RenderNetpropUmbrella(const NetpropTables &tables,
                           const std::vector<NetpropShard> &shards,
                           std::string &out) {
  out.clear();
  const auto count_of = [&tables](const char *key) -> std::uint64_t {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0 : it->second;
  };
  std::set<std::string> stems;
  for (const NetpropShard &shard : shards) {
    stems.insert(shard.stem);
  }

  Append(out,
         "// Auto-generated by fenv-codegen --emit netprops (C++20, no "
         "Python).\n"
         "// Do not edit. Include-only umbrella for the sharded netprop "
         "registry.\n"
         "//\n"
         "// Source: project-dumper DumpIR `netprops` rows from the\n"
         "// networksystem.dll FlattenedSerializersVersion001 graph\n"
         "// (docs/ida_contracts/netprops_full.md). Per-module split: each\n"
         "// shard lives under netprops/<module>/part-NNN.gen.hpp and carries "
         "its\n"
         "// own rows, row asserts and private engine indices; this umbrella "
         "keeps\n"
         "// only aggregate counts, the shard views and the lookups.\n"
         "//\n"
         "// Including this umbrella pulls every shard (all rows and string "
         "literals):\n"
         "// an MSVC TU that does so needs /bigobj. Include a single shard "
         "header when\n"
         "// only that module/part is needed; shards compile with default "
         "flags.\n"
         "//\n"
         "// Storage offsets, offset deltas and addresses are deliberately "
         "absent:\n"
         "// this is an identity + wire-shape registry, not a memory layout.\n"
         "//\n"
         "// Shards: ");
  Append(out, Decimal(static_cast<std::uint64_t>(shards.size())));
  Append(out, " | module dirs: ");
  Append(out, Decimal(static_cast<std::uint64_t>(stems.size())));
  Append(out, " | Rows: ");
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
              "#include \"");
  Append(out, kNetpropsTypesArtifactName);
  Append(out, "\"\n");
  for (const NetpropShard &shard : shards) {
    Append(out, "#include \"");
    Append(out, shard.relative_path.generic_string());
    Append(out, "\"\n");
  }
  Append(out, "\n"
              "namespace dota::netprops {\n"
              "\n"
              "inline constexpr std::uint32_t kNetpropRegistryVersion = ");
  Append(out, Decimal(kNetpropRegistryVersion));
  Append(out, "u;\ninline constexpr std::size_t kNetpropShardCount = ");
  Append(out, Decimal(static_cast<std::uint64_t>(shards.size())));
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
  Append(out,
         "u;\n"
         "\n"
         "// One shard: a contiguous whole-class run in registry order.\n"
         "struct NetpropShardView {\n"
         "    const NetpropSpec* specs;\n"
         "    std::size_t count;\n"
         "    const detail::NetpropEngineIndices* indices;\n"
         "    const char* module;\n"
         "};\n"
         "\n"
         "inline constexpr NetpropShardView kNetpropShards[kNetpropShardCount] "
         "= {\n");
  for (const NetpropShard &shard : shards) {
    const std::string ident = ShardIdent(shard);
    Append(out, "    {detail::");
    Append(out, ident);
    Append(out, "::kNetpropSpecs, detail::");
    Append(out, ident);
    Append(out, "::kNetpropSpecCount, detail::");
    Append(out, ident);
    Append(out, "::kNetpropEngineIndices, ");
    AppendCppString(out, shard.module);
    Append(out, "},\n");
  }
  Append(
      out,
      "};\n"
      "\n"
      "constexpr std::size_t NetpropShardSpecTotal() noexcept {\n"
      "    std::size_t total = 0;\n"
      "    for (const NetpropShardView& shard : kNetpropShards) {\n"
      "        total += shard.count;\n"
      "    }\n"
      "    return total;\n"
      "}\n"
      "static_assert(NetpropShardSpecTotal() == kNetpropSpecCount,\n"
      "              \"netprops: shard row total drifted from the registry "
      "pin\");\n"
      "static_assert(kNetpropShardCount > 0u,\n"
      "              \"netprops: empty shard table\");\n"
      "static_assert(kNetpropClassCount > 0u,\n"
      "              \"netprops: class count must be positive\");\n"
      "\n"
      "// A shard boundary always falls between two serializer classes, so "
      "the\n"
      "// shard views are strictly increasing in registry key order and no "
      "row is\n"
      "// duplicated across the boundary.\n"
      "constexpr bool NetpropShardsAreOrdered() noexcept {\n"
      "    for (std::size_t shard = 1; shard < kNetpropShardCount; ++shard) "
      "{\n"
      "        const NetpropShardView& prev_shard = kNetpropShards[shard - "
      "1];\n"
      "        const NetpropShardView& next_shard = kNetpropShards[shard];\n"
      "        const NetpropSpec& prev = prev_shard.specs[prev_shard.count - "
      "1];\n"
      "        const NetpropSpec& next = next_shard.specs[0];\n"
      "        if (!NetpropKeyLess(prev, next.class_hash,\n"
      "                            next.field_path_hash)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(NetpropShardsAreOrdered(),\n"
      "              \"netprops: shards must stay in registry order\");\n"
      "\n"
      "constexpr bool NetpropShardsAreDistinct() noexcept {\n"
      "    for (std::size_t shard = 1; shard < kNetpropShardCount; ++shard) "
      "{\n"
      "        const NetpropShardView& prev_shard = kNetpropShards[shard - "
      "1];\n"
      "        const NetpropShardView& next_shard = kNetpropShards[shard];\n"
      "        if (NetpropSameRow(prev_shard.specs[prev_shard.count - 1],\n"
      "                           next_shard.specs[0])) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(NetpropShardsAreDistinct(),\n"
      "              \"netprops: duplicate row across a shard "
      "boundary\");\n"
      "\n"
      "// First row for the key across the shard views. A class never "
      "crosses a\n"
      "// shard boundary, so exactly one shard can hold the key; serializer\n"
      "// permutations inside it stay ordered by serializer_version (the "
      "lowest\n"
      "// version wins).\n"
      "constexpr const NetpropSpec* FindNetprop(\n"
      "    std::uint32_t class_hash, std::uint32_t field_path_hash) noexcept "
      "{\n"
      "    for (const NetpropShardView& shard : kNetpropShards) {\n"
      "        std::size_t low = 0;\n"
      "        std::size_t high = shard.count;\n"
      "        while (low < high) {\n"
      "            const std::size_t mid = low + (high - low) / 2;\n"
      "            if (NetpropKeyLess(shard.specs[mid], class_hash,\n"
      "                               field_path_hash)) {\n"
      "                low = mid + 1;\n"
      "            } else {\n"
      "                high = mid;\n"
      "            }\n"
      "        }\n"
      "        if (low < shard.count &&\n"
      "            shard.specs[low].class_hash == class_hash &&\n"
      "            shard.specs[low].field_path_hash == field_path_hash) {\n"
      "            return &shard.specs[low];\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "constexpr NetpropClassRange FindNetpropByClass(\n"
      "    std::uint32_t class_hash) noexcept {\n"
      "    for (const NetpropShardView& shard : kNetpropShards) {\n"
      "        std::size_t low = 0;\n"
      "        std::size_t high = shard.count;\n"
      "        while (low < high) {\n"
      "            const std::size_t mid = low + (high - low) / 2;\n"
      "            if (shard.specs[mid].class_hash < class_hash) {\n"
      "                low = mid + 1;\n"
      "            } else {\n"
      "                high = mid;\n"
      "            }\n"
      "        }\n"
      "        std::size_t end = low;\n"
      "        while (end < shard.count &&\n"
      "               shard.specs[end].class_hash == class_hash) {\n"
      "            ++end;\n"
      "        }\n"
      "        if (end != low) {\n"
      "            return {&shard.specs[low], end - low};\n"
      "        }\n"
      "    }\n"
      "    return {};\n"
      "}\n"
      "\n"
      "namespace detail {\n"
      "\n"
      "// Private engine indices by registry row index, walked over the "
      "shard\n"
      "// views. Kept out of the public spec so a hint cannot turn into a "
      "memory\n"
      "// access by accident.\n"
      "constexpr const NetpropEngineIndices* NetpropIndicesAt(\n"
      "    std::size_t index) noexcept {\n"
      "    for (const NetpropShardView& shard : kNetpropShards) {\n"
      "        if (index < shard.count) {\n"
      "            return &shard.indices[index];\n"
      "        }\n"
      "        index -= shard.count;\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "}  // namespace detail\n"
      "\n"
      "}  // namespace dota::netprops\n");
}

} // namespace

std::vector<NetpropShard> PlanNetpropShards(const NetpropTables &tables,
                                            std::size_t max_shard_bytes) {
  const std::size_t budget =
      max_shard_bytes == 0 ? kNetpropShardMaxBytes : max_shard_bytes;
  return PlanShardsByBudget(tables.rows, budget);
}

bool RenderNetprops(const NetpropTables &tables, std::string &out,
                    std::string &error) {
  error.clear();
  out.clear();
  if (tables.rows.empty()) {
    error = "refusing to render an empty netprop registry";
    return false;
  }
  const std::vector<NetpropShard> shards = PlanNetpropShards(tables);
  if (shards.empty()) {
    error = "netprop shard plan is empty for a non-empty registry";
    return false;
  }
  RenderNetpropUmbrella(tables, shards, out);
  return true;
}

bool RenderNetpropShardFiles(const NetpropTables &tables,
                             std::vector<NetpropArtifactFile> &files,
                             std::vector<NetpropShard> &shards,
                             std::string &error, std::size_t max_shard_bytes) {
  error.clear();
  files.clear();
  shards.clear();
  if (tables.rows.empty()) {
    error = "refusing to shard an empty netprop registry";
    return false;
  }
  std::size_t budget =
      max_shard_bytes == 0 ? kNetpropShardMaxBytes : max_shard_bytes;
  std::vector<NetpropShard> plan;
  std::vector<NetpropArtifactFile> rendered;
  std::size_t worst_shard = 0;
  for (int attempt = 0; attempt < 8; ++attempt) {
    plan = PlanShardsByBudget(tables.rows, budget);
    if (plan.empty()) {
      error = "netprop shard plan is empty for a non-empty registry";
      return false;
    }
    rendered.clear();
    rendered.reserve(plan.size() + 2);
    NetpropArtifactFile umbrella;
    umbrella.relative_path = kNetpropsArtifactName;
    RenderNetpropUmbrella(tables, plan, umbrella.text);
    rendered.push_back(std::move(umbrella));
    NetpropArtifactFile types;
    types.relative_path = kNetpropsTypesArtifactName;
    RenderNetpropTypes(types.text);
    rendered.push_back(std::move(types));
    worst_shard = 0;
    for (std::size_t index = 0; index < plan.size(); ++index) {
      NetpropArtifactFile shard;
      shard.relative_path = plan[index].relative_path;
      RenderNetpropShard(tables, plan[index], index, plan.size(), shard.text);
      worst_shard = std::max(worst_shard, shard.text.size());
      plan[index].emitted_bytes = shard.text.size();
      rendered.push_back(std::move(shard));
    }
    if (worst_shard <= kNetpropShardHardCapBytes) {
      files = std::move(rendered);
      shards = std::move(plan);
      return true;
    }
    if (budget <= 1) {
      break;
    }
    budget = std::max<std::size_t>(budget * 3 / 4, 1);
  }
  error = "netprop shard exceeds the hard cap (" + std::to_string(worst_shard) +
          " > " + std::to_string(kNetpropShardHardCapBytes) +
          " bytes); split the offending serializer class";
  return false;
}

bool ValidateNetpropsLayout(const NetpropTables &tables,
                            const std::vector<NetpropArtifactFile> &files,
                            const std::vector<NetpropShard> &shards,
                            std::string &error) {
  error.clear();
  if (tables.rows.empty()) {
    error = "netprop layout: empty registry";
    return false;
  }
  if (shards.empty()) {
    error = "netprop layout: no shards";
    return false;
  }
  if (files.size() != shards.size() + 2) {
    error = "netprop layout: expected umbrella + types + one file per shard";
    return false;
  }
  if (files[0].relative_path != kNetpropsArtifactName) {
    error = "netprop layout: first artifact is not " +
            std::string(kNetpropsArtifactName);
    return false;
  }
  if (files[1].relative_path != kNetpropsTypesArtifactName) {
    error = "netprop layout: second artifact is not " +
            std::string(kNetpropsTypesArtifactName);
    return false;
  }
  const std::string &umbrella = files[0].text;
  const std::string &types = files[1].text;
  if (CountLines(umbrella) > kNetpropUmbrellaMaxLines) {
    error = "netprop layout: umbrella exceeds " +
            std::to_string(kNetpropUmbrellaMaxLines) + " lines";
    return false;
  }
  if (umbrella.find("kNetpropSpecs[] = {") != std::string::npos ||
      umbrella.find("static_assert(kNetpropSpecs[") != std::string::npos) {
    error = "netprop layout: umbrella embeds registry rows or row asserts";
    return false;
  }
  if (types.find("struct NetpropSpec {") == std::string::npos) {
    error = "netprop layout: types header is missing NetpropSpec";
    return false;
  }
  if (types.find("static_assert(kNetpropSpecs[") != std::string::npos) {
    error = "netprop layout: types header embeds row asserts";
    return false;
  }

  std::set<std::string> included;
  CollectIncludes(umbrella, included);
  std::set<std::string> seen_paths;
  std::size_t covered = 0;
  for (std::size_t index = 0; index < shards.size(); ++index) {
    const NetpropShard &shard = shards[index];
    const NetpropArtifactFile &file = files[index + 2];
    const std::string path = shard.relative_path.generic_string();
    if (file.relative_path != shard.relative_path) {
      error = "netprop layout: shard file order drifted at " + path;
      return false;
    }
    if (!seen_paths.insert(path).second) {
      error = "netprop layout: duplicate shard path " + path;
      return false;
    }
    if (shard.row_count == 0) {
      error = "netprop layout: empty shard " + path;
      return false;
    }
    if (shard.first_row != covered) {
      error = "netprop layout: shard " + path +
              " does not continue the registry rows";
      return false;
    }
    covered += shard.row_count;
    if (file.text.size() > kNetpropShardHardCapBytes) {
      error = "netprop layout: shard " + path + " is " +
              std::to_string(file.text.size()) + " bytes (hard cap " +
              std::to_string(kNetpropShardHardCapBytes) + ")";
      return false;
    }
    if (file.text.compare(0, 12, "#pragma once") != 0) {
      error = "netprop layout: shard " + path + " has no #pragma once";
      return false;
    }
    if (file.text.find(std::string("#include \"") +
                       std::string(kNetpropsTypesArtifactName) + "\"") ==
        std::string::npos) {
      error = "netprop layout: shard " + path +
              " does not include the shared types header";
      return false;
    }
    const std::string pin =
        "inline constexpr std::size_t kNetpropSpecCount = " +
        std::to_string(shard.row_count) + "u;";
    if (file.text.find(pin) == std::string::npos) {
      error = "netprop layout: shard " + path + " count pin drifted";
      return false;
    }
    if (CountNeedle(file.text, "].class_hash == Fnv1a32(kNetpropSpecs[") !=
        shard.row_count) {
      error = "netprop layout: shard " + path +
              " lost its per-row compile-time asserts";
      return false;
    }
    if (included.find(path) == included.end()) {
      error = "netprop layout: umbrella does not include " + path;
      return false;
    }
  }
  if (covered != tables.rows.size()) {
    error = "netprop layout: shards cover " + std::to_string(covered) + " of " +
            std::to_string(tables.rows.size()) + " rows";
    return false;
  }
  if (included.size() != shards.size() + 1) {
    error = "netprop layout: umbrella includes " +
            std::to_string(included.size()) + " headers, expected " +
            std::to_string(shards.size() + 1);
    return false;
  }
  return true;
}

bool WriteNetpropsArtifact(const NetpropTables &tables,
                           const std::filesystem::path &out_dir,
                           std::size_t &bytes_written, std::string &error,
                           std::vector<NetpropShard> *shards_out,
                           std::size_t *max_shard_bytes_out) {
  std::vector<NetpropArtifactFile> files;
  std::vector<NetpropShard> shards;
  if (!RenderNetpropShardFiles(tables, files, shards, error)) {
    return false;
  }
  if (!ValidateNetpropsLayout(tables, files, shards, error)) {
    return false;
  }
  bytes_written = 0;
  for (const NetpropArtifactFile &file : files) {
    if (!WriteFileBytes(out_dir / file.relative_path, file.text, error)) {
      return false;
    }
    bytes_written += file.text.size();
  }
  if (shards_out != nullptr) {
    *shards_out = shards;
  }
  if (max_shard_bytes_out != nullptr) {
    std::size_t worst = 0;
    for (std::size_t index = 2; index < files.size(); ++index) {
      worst = std::max(worst, files[index].text.size());
    }
    *max_shard_bytes_out = worst;
  }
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
