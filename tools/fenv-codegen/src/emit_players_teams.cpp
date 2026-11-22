// `--emit players-teams` -> players_teams.gen.hpp.
//
// Pins the player/team economy field contract (docs/dota_internals/README.md
// "GameRules / players / teams / economy",
// docs/ida_contracts/gameplay_core_full.md section 3.1) against the DumpIR
// field rows. A row is field identity plus wire shape; storage offsets are
// never read and no address enters the artifact.

#include "fentanyl/codegen/emit_players_teams.hpp"

#include <algorithm>
#include <cstdio>
#include <set>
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

void Append(std::string &out, std::string_view text) { out.append(text); }

void AppendCppString(std::string &out, const std::string &value) {
  out.push_back('"');
  out += EscapeCppString(value);
  out.push_back('"');
}

void Bump(std::map<std::string, std::uint64_t> &counts, const char *key) {
  ++counts[key];
}

bool StartsWith(std::string_view text, std::string_view prefix) noexcept {
  return text.size() >= prefix.size() &&
         text.compare(0, prefix.size(), prefix) == 0;
}

bool IsPinnedClass(const std::string &name) {
  for (const std::string_view pinned : kPlayerTeamClasses) {
    if (name == pinned) {
      return true;
    }
  }
  return false;
}

std::string FieldPath(const std::string &class_name,
                      const std::string &field_name) {
  std::string path = class_name;
  path.push_back('.');
  path += field_name;
  return path;
}

WireShape ShapeOf(const CanonicalType &canonical) noexcept {
  switch (canonical.kind) {
  case TypeKind::Primitive:
    if (canonical.cpp == "bool") {
      return WireShape::Bool;
    }
    if (StartsWith(canonical.cpp, "float") ||
        StartsWith(canonical.cpp, "double")) {
      return WireShape::Float;
    }
    return WireShape::Integer;
  case TypeKind::Alias:
  case TypeKind::Enum:
    // Alias/enum widths are data; the scalar family is described by `cpp`.
    if (canonical.cpp == "bool") {
      return WireShape::Bool;
    }
    if (StartsWith(canonical.cpp, "float") ||
        StartsWith(canonical.cpp, "double")) {
      return WireShape::Float;
    }
    if (!canonical.cpp.empty()) {
      return WireShape::Integer;
    }
    return canonical.kind == TypeKind::Enum ? WireShape::Enum
                                            : WireShape::Unknown;
  case TypeKind::Handle:
    return WireShape::Handle;
  case TypeKind::Pointer:
    return WireShape::Pointer;
  case TypeKind::Array:
    return WireShape::Array;
  case TypeKind::Template:
    return WireShape::Container;
  case TypeKind::Rich:
    return WireShape::Struct;
  case TypeKind::Bitfield:
    return WireShape::Bitfield;
  case TypeKind::Empty:
    return WireShape::Empty;
  case TypeKind::Unknown:
    break;
  }
  return WireShape::Unknown;
}

WireShape ElementShapeOf(const CanonicalType &canonical) noexcept {
  if (canonical.kind != TypeKind::Array || canonical.elements.empty()) {
    return WireShape::Unknown;
  }
  return ShapeOf(canonical.elements.front());
}

const char *ShapeLiteral(WireShape shape) noexcept {
  switch (shape) {
  case WireShape::Unknown:
    return "WireShape::Unknown";
  case WireShape::Bool:
    return "WireShape::Bool";
  case WireShape::Integer:
    return "WireShape::Integer";
  case WireShape::Float:
    return "WireShape::Float";
  case WireShape::Handle:
    return "WireShape::Handle";
  case WireShape::Pointer:
    return "WireShape::Pointer";
  case WireShape::Enum:
    return "WireShape::Enum";
  case WireShape::Bitfield:
    return "WireShape::Bitfield";
  case WireShape::Array:
    return "WireShape::Array";
  case WireShape::Container:
    return "WireShape::Container";
  case WireShape::Struct:
    return "WireShape::Struct";
  case WireShape::Empty:
    return "WireShape::Empty";
  }
  return "WireShape::Unknown";
}

} // namespace

const char *ToString(WireShape shape) noexcept {
  switch (shape) {
  case WireShape::Unknown:
    return "unknown";
  case WireShape::Bool:
    return "bool";
  case WireShape::Integer:
    return "integer";
  case WireShape::Float:
    return "float";
  case WireShape::Handle:
    return "handle";
  case WireShape::Pointer:
    return "pointer";
  case WireShape::Enum:
    return "enum";
  case WireShape::Bitfield:
    return "bitfield";
  case WireShape::Array:
    return "array";
  case WireShape::Container:
    return "container";
  case WireShape::Struct:
    return "struct";
  case WireShape::Empty:
    return "empty";
  }
  return "unknown";
}

PlayersTeamsTables BuildPlayersTeamsTables(const DumpIR &ir) {
  PlayersTeamsTables tables;
  const auto source_it = ir.meta.sources.find("schema");
  tables.source =
      source_it == ir.meta.sources.end() ? "none" : source_it->second;

  // Pin resolution index. A field name that resolves to two different shapes
  // is ambiguous and is dropped (and counted) rather than guessed.
  using FieldKey = std::pair<std::string, std::string>;
  std::map<FieldKey, const FieldIR *> fields;
  std::set<FieldKey> conflicted;
  for (const FieldIR &field : ir.fields) {
    if (field.class_name.empty() || field.name.empty()) {
      continue;
    }
    const FieldKey key{field.class_name, field.name};
    const auto inserted = fields.emplace(key, &field);
    if (inserted.second) {
      continue;
    }
    const FieldIR &previous = *inserted.first->second;
    if (previous.type_name != field.type_name ||
        previous.wire_size != field.wire_size ||
        previous.canonical.kind != field.canonical.kind) {
      conflicted.insert(key);
      Bump(tables.skips, "players_team_field_conflict");
    } else {
      Bump(tables.skips, "players_team_duplicate_field_rows");
    }
  }

  std::map<std::string, std::uint64_t> fields_per_class;
  for (const PlayerTeamPin &pin : kPlayerTeamPins) {
    const FieldKey key{std::string(pin.class_name),
                       std::string(pin.field_name)};
    const auto field_it = fields.find(key);
    if (field_it == fields.end()) {
      if (!IsPinnedClass(key.first)) {
        Bump(tables.skips, "players_team_pin_class_not_pinned");
        continue;
      }
      Bump(tables.skips, "players_team_field_missing");
      continue;
    }
    if (conflicted.find(key) != conflicted.end()) {
      Bump(tables.skips, "players_team_field_ambiguous");
      continue;
    }
    const FieldIR &field = *field_it->second;
    if (field.type_name.empty()) {
      Bump(tables.skips, "players_team_type_unstated");
      continue;
    }
    PlayerTeamFieldRow row;
    row.class_name = key.first;
    row.class_hash = Fnv1a32(std::string_view(row.class_name));
    row.field_name = key.second;
    row.field_hash = Fnv1a32(std::string_view(row.field_name));
    row.field_path_hash = Fnv1a32(FieldPath(row.class_name, row.field_name));
    row.type = field.type_name;
    row.shape = ShapeOf(field.canonical);
    row.element_shape = ElementShapeOf(field.canonical);
    row.count = field.canonical.count > 0
                    ? static_cast<std::uint32_t>(field.canonical.count)
                    : 0u;
    if ((row.shape == WireShape::Array) != (row.count != 0)) {
      // The generated header asserts shape/count agreement, so an
      // inconsistent classification is dropped rather than rendered.
      Bump(tables.skips, "players_team_shape_count_mismatch");
      continue;
    }
    row.wire_size =
        field.wire_size > 0 ? static_cast<std::uint32_t>(field.wire_size) : 0u;
    if (row.wire_size == 0) {
      Bump(tables.skips, "players_team_wire_size_unstated");
    }
    row.role = std::string(pin.role);
    row.module = field.module;
    if (row.module.empty()) {
      Bump(tables.skips, "players_team_module_unstated");
    }
    ++fields_per_class[row.class_name];
    tables.rows.push_back(std::move(row));
  }

  std::sort(tables.rows.begin(), tables.rows.end(),
            [](const PlayerTeamFieldRow &lhs, const PlayerTeamFieldRow &rhs) {
              return std::tie(lhs.class_hash, lhs.field_hash) <
                     std::tie(rhs.class_hash, rhs.field_hash);
            });
  {
    std::vector<PlayerTeamFieldRow> deduped;
    deduped.reserve(tables.rows.size());
    for (const PlayerTeamFieldRow &row : tables.rows) {
      if (!deduped.empty() && deduped.back().class_hash == row.class_hash &&
          deduped.back().field_hash == row.field_hash) {
        Bump(tables.skips, "players_team_duplicate_rows");
        continue;
      }
      deduped.push_back(row);
    }
    tables.rows = std::move(deduped);
  }

  for (const std::string_view name : kPlayerTeamClasses) {
    PlayerTeamClassRow row;
    row.name = std::string(name);
    row.name_hash = Fnv1a32(name);
    row.field_count = static_cast<std::uint32_t>(fields_per_class[row.name]);
    tables.classes.push_back(std::move(row));
  }

  tables.counts["players_team_classes"] = tables.classes.size();
  std::uint64_t present = 0;
  for (const PlayerTeamClassRow &row : tables.classes) {
    present += row.field_count != 0 ? 1u : 0u;
  }
  tables.counts["players_team_classes_present"] = present;
  tables.counts["players_team_fields"] = tables.rows.size();
  std::uint64_t wire_known = 0;
  std::uint64_t with_role = 0;
  for (const PlayerTeamFieldRow &row : tables.rows) {
    wire_known += row.wire_size != 0 ? 1u : 0u;
    with_role += row.role.empty() ? 0u : 1u;
  }
  tables.counts["players_team_wire_sizes_known"] = wire_known;
  tables.counts["players_team_roles"] = with_role;
  return tables;
}

bool PlayersTeamsTablesHaveEvidence(const PlayersTeamsTables &tables) {
  return !tables.rows.empty();
}

bool ValidatePlayersTeamsTables(const PlayersTeamsTables &tables,
                                std::string &error) {
  error.clear();
  if (!PlayersTeamsTablesHaveEvidence(tables)) {
    error = "players-teams registry has no resolved pinned field";
    return false;
  }

  // The pin table itself is part of the contract: unique, pinned classes only.
  std::set<std::string> pin_keys;
  for (const PlayerTeamPin &pin : kPlayerTeamPins) {
    if (pin.class_name.empty() || pin.field_name.empty() || pin.role.empty()) {
      error = "players-teams pin table has an empty class/field/role";
      return false;
    }
    if (!IsPinnedClass(std::string(pin.class_name))) {
      error = "players-teams pin class is outside kPlayerTeamClasses";
      return false;
    }
    std::string key =
        FieldPath(std::string(pin.class_name), std::string(pin.field_name));
    if (!pin_keys.insert(key).second) {
      error = "players-teams pin table repeats " + key;
      return false;
    }
  }

  // Class table: exactly the pinned set, in order, with recomputed hashes.
  const std::size_t expected_classes =
      sizeof(kPlayerTeamClasses) / sizeof(kPlayerTeamClasses[0]);
  if (tables.classes.size() != expected_classes) {
    error = "players-teams class table must cover exactly kPlayerTeamClasses";
    return false;
  }
  std::set<std::uint32_t> class_hashes;
  for (std::size_t i = 0; i < tables.classes.size(); ++i) {
    const PlayerTeamClassRow &row = tables.classes[i];
    if (row.name != kPlayerTeamClasses[i]) {
      error = "players-teams class table order must follow kPlayerTeamClasses";
      return false;
    }
    if (row.name_hash != Fnv1a32(std::string_view(row.name))) {
      error = "players-teams class name_hash is not FNV-1a 32(name)";
      return false;
    }
    std::uint64_t expected_fields = 0;
    for (const PlayerTeamFieldRow &field : tables.rows) {
      expected_fields += field.class_name == row.name ? 1u : 0u;
    }
    if (row.field_count != expected_fields) {
      error = "players-teams class field_count disagrees with the row table";
      return false;
    }
    if (!class_hashes.insert(row.name_hash).second) {
      error = "players-teams class name_hash collision in the class table";
      return false;
    }
  }

  std::set<std::uint32_t> path_hashes;
  std::set<std::pair<std::uint32_t, std::uint32_t>> field_keys;
  for (std::size_t i = 0; i < tables.rows.size(); ++i) {
    const PlayerTeamFieldRow &row = tables.rows[i];
    const std::string label = "players-teams row " + std::to_string(i);
    if (!IsPinnedClass(row.class_name) || row.field_name.empty()) {
      error = label + " is not a pinned class field";
      return false;
    }
    if (row.class_hash != Fnv1a32(std::string_view(row.class_name))) {
      error = label + " class_hash is not FNV-1a 32(class_name)";
      return false;
    }
    if (row.field_hash != Fnv1a32(std::string_view(row.field_name))) {
      error = label + " field_hash is not FNV-1a 32(field_name)";
      return false;
    }
    if (row.field_path_hash !=
        Fnv1a32(FieldPath(row.class_name, row.field_name))) {
      error = label + " field_path_hash is not FNV-1a 32(\"class.field\")";
      return false;
    }
    if (row.type.empty() || row.role.empty()) {
      error = label + " has an empty type or role";
      return false;
    }
    if (class_hashes.find(row.class_hash) == class_hashes.end()) {
      error = label + " class hash is absent from the class table";
      return false;
    }
    if ((row.shape == WireShape::Array) != (row.count != 0)) {
      error = label + " array shape disagrees with the element count";
      return false;
    }
    if (i != 0) {
      const PlayerTeamFieldRow &prev = tables.rows[i - 1];
      if (!(std::tie(prev.class_hash, prev.field_hash) <
            std::tie(row.class_hash, row.field_hash))) {
        error = "players-teams rows must be sorted by (class_hash, "
                "field_hash)";
        return false;
      }
    }
    if (!field_keys.insert({row.class_hash, row.field_hash}).second) {
      error = label + " duplicates an earlier (class_hash, field_hash)";
      return false;
    }
    if (!path_hashes.insert(row.field_path_hash).second) {
      error = label + " duplicates an earlier field path hash";
      return false;
    }
  }
  return true;
}

bool RenderPlayersTeams(const PlayersTeamsTables &tables, std::string &out,
                        std::string &error) {
  error.clear();
  out.clear();
  if (!PlayersTeamsTablesHaveEvidence(tables)) {
    error = "refusing to render an empty players-teams registry";
    return false;
  }

  const auto count_of = [&tables](const char *key) -> std::uint64_t {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0ull : it->second;
  };

  Append(
      out,
      "// Auto-generated by fenv-codegen --emit players-teams (C++20, no\n"
      "// Python). Do not edit. Registry v1: pinned player/team schema\n"
      "// fields (identity + wire shape, NOT memory layout).\n"
      "//\n"
      "// Source: DumpIR field rows resolved against the pinned contract in\n"
      "// src/emit_players_teams.cpp (docs/dota_internals/README.md\n"
      "// \"GameRules / players / teams / economy\",\n"
      "// docs/ida_contracts/gameplay_core_full.md section 3.1).\n"
      "//\n"
      "// A row is:\n"
      "//   class_hash      = FNV-1a 32(class_name)\n"
      "//   field_hash      = FNV-1a 32(field_name)\n"
      "//   field_path_hash = FNV-1a 32(\"<class>.<field>\")\n"
      "// plus the dump type spelling, the canonical wire shape (and the\n"
      "// array element shape/count) and the serialized byte width.\n"
      "// Storage offsets, RVAs and addresses are deliberately absent.\n"
      "//\n"
      "// Rows: ");
  Append(out, Decimal(count_of("players_team_fields")));
  Append(out, " | classes present: ");
  Append(out, Decimal(count_of("players_team_classes_present")));
  Append(out, "/");
  Append(out, Decimal(count_of("players_team_classes")));
  Append(out, " | wire sizes known: ");
  Append(out, Decimal(count_of("players_team_wire_sizes_known")));
  Append(out, "\n// Source: ");
  Append(out, tables.source);
  Append(out, "\n"
              "\n"
              "#pragma once\n"
              "\n"
              "#include <cstddef>\n"
              "#include <cstdint>\n"
              "\n"
              "namespace dota::players {\n"
              "\n"
              "inline constexpr std::uint32_t kPlayersTeamsRegistryVersion = ");
  Append(out, Decimal(kPlayersTeamsRegistryVersion));
  Append(out, "u;\ninline constexpr std::size_t kPlayerTeamFieldCount = ");
  Append(out, Decimal(count_of("players_team_fields")));
  Append(out, "u;\ninline constexpr std::size_t kPlayerTeamClassCount = ");
  Append(out, Decimal(count_of("players_team_classes")));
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
      "// FNV-1a 32 over \"<class>.<field>\" without building a temporary.\n"
      "constexpr std::uint32_t PlayerTeamPathHash(const char* class_name,\n"
      "                                           const char* field_name) "
      "noexcept {\n"
      "    if (class_name == nullptr || field_name == nullptr) {\n"
      "        return 0u;\n"
      "    }\n"
      "    std::uint32_t hash = 2166136261u;\n"
      "    for (const char* cursor = class_name; *cursor != '\\0'; ++cursor) "
      "{\n"
      "        hash ^= static_cast<std::uint32_t>(\n"
      "            static_cast<std::uint8_t>(*cursor));\n"
      "        hash *= 16777619u;\n"
      "    }\n"
      "    hash ^= static_cast<std::uint32_t>('.');\n"
      "    hash *= 16777619u;\n"
      "    for (const char* cursor = field_name; *cursor != '\\0'; ++cursor) "
      "{\n"
      "        hash ^= static_cast<std::uint32_t>(\n"
      "            static_cast<std::uint8_t>(*cursor));\n"
      "        hash *= 16777619u;\n"
      "    }\n"
      "    return hash;\n"
      "}\n"
      "\n"
      "constexpr bool PlayerTeamStrEq(const char* lhs, const char* rhs) "
      "noexcept {\n"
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
      "// Canonical wire shape, derived from the project type classification.\n"
      "enum class WireShape : std::uint8_t {\n"
      "    Unknown = 0,\n"
      "    Bool,\n"
      "    Integer,\n"
      "    Float,\n"
      "    Handle,\n"
      "    Pointer,\n"
      "    Enum,\n"
      "    Bitfield,\n"
      "    Array,\n"
      "    Container,\n"
      "    Struct,\n"
      "    Empty,\n"
      "};\n"
      "\n"
      "struct PlayerTeamClassSpec {\n"
      "    const char* name;\n"
      "    std::uint32_t name_hash;\n"
      "    std::uint32_t field_count;\n"
      "};\n"
      "\n"
      "inline constexpr PlayerTeamClassSpec kPlayerTeamClasses[] = {\n");
  for (const PlayerTeamClassRow &row : tables.classes) {
    Append(out, "    {");
    AppendCppString(out, row.name);
    Append(out, ", 0x");
    Append(out, Hex8(row.name_hash).substr(2));
    Append(out, "u, ");
    Append(out, Decimal(row.field_count));
    Append(out, "u},\n");
  }
  Append(out,
         "};\n"
         "\n"
         "struct PlayerTeamFieldSpec {\n"
         "    const char* class_name;\n"
         "    std::uint32_t class_hash;\n"
         "    const char* field_name;\n"
         "    std::uint32_t field_hash;\n"
         "    std::uint32_t field_path_hash;\n"
         "    const char* type;   // dump spelling, verbatim\n"
         "    const char* role;   // pinned contract role\n"
         "    WireShape shape;\n"
         "    WireShape element_shape;  // array element, else Unknown\n"
         "    std::uint32_t count;      // array elements, 0 for non-arrays\n"
         "    std::uint32_t wire_size;  // serialized width, 0 == unknown\n"
         "};\n"
         "\n"
         "inline constexpr PlayerTeamFieldSpec kPlayerTeamFields[] = {\n");
  for (const PlayerTeamFieldRow &row : tables.rows) {
    Append(out, "    {");
    AppendCppString(out, row.class_name);
    Append(out, ", 0x");
    Append(out, Hex8(row.class_hash).substr(2));
    Append(out, "u, ");
    AppendCppString(out, row.field_name);
    Append(out, ", 0x");
    Append(out, Hex8(row.field_hash).substr(2));
    Append(out, "u, 0x");
    Append(out, Hex8(row.field_path_hash).substr(2));
    Append(out, "u, ");
    AppendCppString(out, row.type);
    Append(out, ", ");
    AppendCppString(out, row.role);
    Append(out, ", ");
    Append(out, ShapeLiteral(row.shape));
    Append(out, ", ");
    Append(out, ShapeLiteral(row.element_shape));
    Append(out, ", ");
    Append(out, Decimal(row.count));
    Append(out, "u, ");
    Append(out, Decimal(row.wire_size));
    Append(out, "u},\n");
  }
  Append(
      out,
      "};\n"
      "\n"
      "struct PlayerTeamFieldRange {\n"
      "    const PlayerTeamFieldSpec* first;\n"
      "    std::size_t count;\n"
      "};\n"
      "\n"
      "constexpr const PlayerTeamFieldSpec* FindPlayerTeamField(\n"
      "    std::uint32_t class_hash, std::uint32_t field_hash) noexcept {\n"
      "    for (const PlayerTeamFieldSpec& spec : kPlayerTeamFields) {\n"
      "        if (spec.class_hash == class_hash &&\n"
      "            spec.field_hash == field_hash) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "constexpr const PlayerTeamFieldSpec* FindPlayerTeamFieldByPath(\n"
      "    std::uint32_t field_path_hash) noexcept {\n"
      "    for (const PlayerTeamFieldSpec& spec : kPlayerTeamFields) {\n"
      "        if (spec.field_path_hash == field_path_hash) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "// Rows are sorted by (class_hash, field_hash), so one class is a\n"
      "// contiguous range.\n"
      "constexpr PlayerTeamFieldRange FindPlayerTeamFieldsForClass(\n"
      "    std::uint32_t class_hash) noexcept {\n"
      "    PlayerTeamFieldRange range{nullptr, 0};\n"
      "    for (std::size_t i = 0; i < kPlayerTeamFieldCount; ++i) {\n"
      "        if (kPlayerTeamFields[i].class_hash != class_hash) {\n"
      "            if (range.first != nullptr) {\n"
      "                break;\n"
      "            }\n"
      "            continue;\n"
      "        }\n"
      "        if (range.first == nullptr) {\n"
      "            range.first = &kPlayerTeamFields[i];\n"
      "        }\n"
      "        ++range.count;\n"
      "    }\n"
      "    return range;\n"
      "}\n"
      "\n"
      "constexpr bool PlayerTeamHashesMatchStrings() noexcept {\n"
      "    for (const PlayerTeamClassSpec& spec : kPlayerTeamClasses) {\n"
      "        if (spec.name_hash != Fnv1a32(spec.name)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    for (const PlayerTeamFieldSpec& spec : kPlayerTeamFields) {\n"
      "        if (spec.class_hash != Fnv1a32(spec.class_name) ||\n"
      "            spec.field_hash != Fnv1a32(spec.field_name)) {\n"
      "            return false;\n"
      "        }\n"
      "        if (spec.field_path_hash !=\n"
      "            PlayerTeamPathHash(spec.class_name, spec.field_name)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(PlayerTeamHashesMatchStrings(),\n"
      "              \"players-teams: hash/string mismatch\");\n"
      "\n"
      "constexpr bool PlayerTeamRowsAreSortedAndUnique() noexcept {\n"
      "    for (std::size_t i = 0; i < kPlayerTeamFieldCount; ++i) {\n"
      "        const PlayerTeamFieldSpec& row = kPlayerTeamFields[i];\n"
      "        if (row.class_hash == 0u || row.field_hash == 0u ||\n"
      "            row.field_path_hash == 0u || row.type[0] == '\\0' ||\n"
      "            row.role[0] == '\\0') {\n"
      "            return false;\n"
      "        }\n"
      "        if ((row.shape == WireShape::Array) != (row.count != 0u)) {\n"
      "            return false;\n"
      "        }\n"
      "        for (std::size_t j = i + 1; j < kPlayerTeamFieldCount; ++j) {\n"
      "            const PlayerTeamFieldSpec& other = kPlayerTeamFields[j];\n"
      "            if (other.class_hash == row.class_hash &&\n"
      "                other.field_hash == row.field_hash) {\n"
      "                return false;\n"
      "            }\n"
      "            if (other.field_path_hash == row.field_path_hash) {\n"
      "                return false;\n"
      "            }\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(PlayerTeamRowsAreSortedAndUnique(),\n"
      "              \"players-teams: unsorted or duplicated field row\");\n"
      "\n"
      "constexpr bool PlayerTeamClassesMatchRows() noexcept {\n"
      "    for (const PlayerTeamFieldSpec& row : kPlayerTeamFields) {\n"
      "        bool known = false;\n"
      "        for (const PlayerTeamClassSpec& spec : kPlayerTeamClasses) {\n"
      "            if (row.class_hash == spec.name_hash &&\n"
      "                PlayerTeamStrEq(row.class_name, spec.name)) {\n"
      "                known = true;\n"
      "                break;\n"
      "            }\n"
      "        }\n"
      "        if (!known) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(PlayerTeamClassesMatchRows(),\n"
      "              \"players-teams: row outside the pinned class table\");\n"
      "\n"
      "constexpr std::size_t PlayerTeamPinnedClassCount() noexcept {\n"
      "    return sizeof(kPlayerTeamClasses) /\n"
      "           sizeof(kPlayerTeamClasses[0]);\n"
      "}\n"
      "static_assert(kPlayerTeamClassCount == PlayerTeamPinnedClassCount(),\n"
      "              \"players-teams: class count pin mismatch\");\n"
      "\n"
      "constexpr bool PlayerTeamClassFieldCountsMatch() noexcept {\n"
      "    for (const PlayerTeamClassSpec& spec : kPlayerTeamClasses) {\n"
      "        std::size_t count = 0;\n"
      "        for (const PlayerTeamFieldSpec& row : kPlayerTeamFields) {\n"
      "            if (row.class_hash == spec.name_hash) {\n"
      "                ++count;\n"
      "            }\n"
      "        }\n"
      "        if (count != spec.field_count) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(PlayerTeamClassFieldCountsMatch(),\n"
      "              \"players-teams: class field_count pin mismatch\");\n"
      "\n"
      "}  // namespace dota::players\n");
  return true;
}

bool WritePlayersTeamsArtifact(const PlayersTeamsTables &tables,
                               const fs::path &out_dir,
                               std::size_t &bytes_written, std::string &error) {
  std::string text;
  if (!RenderPlayersTeams(tables, text, error)) {
    return false;
  }
  if (!WriteFileBytes(out_dir / kPlayersTeamsArtifactName, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

const PlayerTeamFieldRow *
FindPlayerTeamField(const PlayersTeamsTables &tables, std::uint32_t class_hash,
                    std::uint32_t field_hash) noexcept {
  for (const PlayerTeamFieldRow &row : tables.rows) {
    if (row.class_hash == class_hash && row.field_hash == field_hash) {
      return &row;
    }
  }
  return nullptr;
}

const PlayerTeamFieldRow *
FindPlayerTeamFieldByPath(const PlayersTeamsTables &tables,
                          std::uint32_t field_path_hash) noexcept {
  for (const PlayerTeamFieldRow &row : tables.rows) {
    if (row.field_path_hash == field_path_hash) {
      return &row;
    }
  }
  return nullptr;
}

} // namespace fentanyl::codegen
