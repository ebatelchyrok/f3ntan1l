// `--emit entities-roles` -> entities_roles.gen.hpp.
//
// Entity class census with the mandatory per-module identity rule:
// `C_DOTA*` belongs to client.dll, `CDOTA*` to server.dll. Kind/role tags are
// derived from the class-name suffix only; no layout, size, offset or address
// is read or emitted.

#include "fentanyl/codegen/emit_entities_roles.hpp"

#include <algorithm>
#include <cstdio>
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

// Splits the mandatory prefix rule; `rest` never keeps the separator.
bool ClassifySide(const std::string &name, EntitySide &side,
                  std::string_view &rest) noexcept {
  if (StartsWith(name, kEntityClientPrefix)) {
    side = EntitySide::Client;
    rest = std::string_view(name).substr(kEntityClientPrefix.size());
  } else if (StartsWith(name, kEntityServerPrefix)) {
    side = EntitySide::Server;
    rest = std::string_view(name).substr(kEntityServerPrefix.size());
  } else {
    return false;
  }
  if (!rest.empty() && rest.front() == '_') {
    rest.remove_prefix(1);
  }
  return true;
}

void ClassifyRole(std::string_view rest, EntityKind &kind, EntityRole &role) {
  for (const EntityRoleRule &rule : kEntityRoleRules) {
    const bool matched =
        rule.exact ? rest == rule.match : StartsWith(rest, rule.match);
    if (matched) {
      kind = rule.kind;
      role = rule.role;
      return;
    }
  }
  kind = EntityKind::Entity;
  role = EntityRole::Other;
}

const char *SideLiteral(EntitySide side) noexcept {
  return side == EntitySide::Client ? "EntitySide::Client"
                                    : "EntitySide::Server";
}

const char *KindLiteral(EntityKind kind) noexcept {
  switch (kind) {
  case EntityKind::Unit:
    return "EntityKind::Unit";
  case EntityKind::Item:
    return "EntityKind::Item";
  case EntityKind::Ability:
    return "EntityKind::Ability";
  case EntityKind::Modifier:
    return "EntityKind::Modifier";
  case EntityKind::Buff:
    return "EntityKind::Buff";
  case EntityKind::PlayerData:
    return "EntityKind::PlayerData";
  case EntityKind::PlayerResource:
    return "EntityKind::PlayerResource";
  case EntityKind::PlayerController:
    return "EntityKind::PlayerController";
  case EntityKind::Team:
    return "EntityKind::Team";
  case EntityKind::World:
    return "EntityKind::World";
  case EntityKind::Entity:
    break;
  }
  return "EntityKind::Entity";
}

const char *RoleLiteral(EntityRole role) noexcept {
  switch (role) {
  case EntityRole::Hero:
    return "EntityRole::Hero";
  case EntityRole::Creep:
    return "EntityRole::Creep";
  case EntityRole::Building:
    return "EntityRole::Building";
  case EntityRole::Courier:
    return "EntityRole::Courier";
  case EntityRole::Ward:
    return "EntityRole::Ward";
  case EntityRole::Npc:
    return "EntityRole::Npc";
  case EntityRole::Unit:
    return "EntityRole::Unit";
  case EntityRole::Item:
    return "EntityRole::Item";
  case EntityRole::Ability:
    return "EntityRole::Ability";
  case EntityRole::Modifier:
    return "EntityRole::Modifier";
  case EntityRole::Buff:
    return "EntityRole::Buff";
  case EntityRole::PlayerData:
    return "EntityRole::PlayerData";
  case EntityRole::PlayerResource:
    return "EntityRole::PlayerResource";
  case EntityRole::PlayerController:
    return "EntityRole::PlayerController";
  case EntityRole::Team:
    return "EntityRole::Team";
  case EntityRole::Tree:
    return "EntityRole::Tree";
  case EntityRole::Other:
    break;
  }
  return "EntityRole::Other";
}

const char *KindCountKey(EntityKind kind) noexcept {
  switch (kind) {
  case EntityKind::Unit:
    return "entity_unit_classes";
  case EntityKind::Item:
    return "entity_item_classes";
  case EntityKind::Ability:
    return "entity_ability_classes";
  case EntityKind::Modifier:
    return "entity_modifier_classes";
  case EntityKind::Buff:
    return "entity_buff_classes";
  case EntityKind::PlayerData:
    return "entity_player_data_classes";
  case EntityKind::PlayerResource:
    return "entity_player_resource_classes";
  case EntityKind::PlayerController:
    return "entity_player_controller_classes";
  case EntityKind::Team:
    return "entity_team_classes";
  case EntityKind::World:
    return "entity_world_classes";
  case EntityKind::Entity:
    break;
  }
  return "entity_other_classes";
}

} // namespace

const char *ToString(EntitySide side) noexcept {
  return side == EntitySide::Client ? "client" : "server";
}

const char *ToString(EntityKind kind) noexcept {
  switch (kind) {
  case EntityKind::Unit:
    return "unit";
  case EntityKind::Item:
    return "item";
  case EntityKind::Ability:
    return "ability";
  case EntityKind::Modifier:
    return "modifier";
  case EntityKind::Buff:
    return "buff";
  case EntityKind::PlayerData:
    return "player-data";
  case EntityKind::PlayerResource:
    return "player-resource";
  case EntityKind::PlayerController:
    return "player-controller";
  case EntityKind::Team:
    return "team";
  case EntityKind::World:
    return "world";
  case EntityKind::Entity:
    break;
  }
  return "entity";
}

const char *ToString(EntityRole role) noexcept {
  switch (role) {
  case EntityRole::Hero:
    return "hero";
  case EntityRole::Creep:
    return "creep";
  case EntityRole::Building:
    return "building";
  case EntityRole::Courier:
    return "courier";
  case EntityRole::Ward:
    return "ward";
  case EntityRole::Npc:
    return "npc";
  case EntityRole::Unit:
    return "unit";
  case EntityRole::Item:
    return "item";
  case EntityRole::Ability:
    return "ability";
  case EntityRole::Modifier:
    return "modifier";
  case EntityRole::Buff:
    return "buff";
  case EntityRole::PlayerData:
    return "player-data";
  case EntityRole::PlayerResource:
    return "player-resource";
  case EntityRole::PlayerController:
    return "player-controller";
  case EntityRole::Team:
    return "team";
  case EntityRole::Tree:
    return "tree";
  case EntityRole::Other:
    break;
  }
  return "other";
}

EntitiesRolesTables BuildEntitiesRolesTables(const DumpIR &ir) {
  EntitiesRolesTables tables;
  const auto source_it = ir.meta.sources.find("schema");
  tables.source =
      source_it == ir.meta.sources.end() ? "none" : source_it->second;

  for (const ClassIR &class_ir : ir.classes) {
    if (class_ir.name.empty()) {
      Bump(tables.skips, "entity_class_name_empty");
      continue;
    }
    EntitySide side = EntitySide::Client;
    std::string_view rest;
    if (!ClassifySide(class_ir.name, side, rest)) {
      // Not a Dota entity class; the census only covers C_DOTA*/CDOTA*.
      continue;
    }
    const std::string expected_module = std::string(
        side == EntitySide::Client ? kEntityClientModule : kEntityServerModule);
    std::string module = expected_module;
    if (class_ir.module.empty()) {
      Bump(tables.skips, "entity_module_unstated");
    } else {
      const std::string stem = ModuleStem(class_ir.module);
      if (stem == "client" || stem == "server") {
        const bool client_module = stem == "client";
        if (client_module != (side == EntitySide::Client)) {
          // The prefix rule and the dump disagree; identity is per-module
          // mandatory, so the row is dropped instead of silently re-homed.
          Bump(tables.skips, "entity_module_prefix_mismatch");
          continue;
        }
      } else {
        Bump(tables.skips, "entity_module_unexpected");
        continue;
      }
    }

    EntityClassRow row;
    row.name = class_ir.name;
    row.name_hash = Fnv1a32(std::string_view(row.name));
    row.module = module;
    row.side = side;
    ClassifyRole(rest, row.kind, row.role);
    if (!EntityRoleAllowsKind(row.role, row.kind)) {
      Bump(tables.skips, "entity_role_kind_conflict");
      continue;
    }
    tables.rows.push_back(std::move(row));
  }

  std::sort(tables.rows.begin(), tables.rows.end(),
            [](const EntityClassRow &lhs, const EntityClassRow &rhs) {
              return std::tie(lhs.name_hash, lhs.name, lhs.module) <
                     std::tie(rhs.name_hash, rhs.name, rhs.module);
            });
  {
    std::vector<EntityClassRow> deduped;
    deduped.reserve(tables.rows.size());
    for (const EntityClassRow &row : tables.rows) {
      if (!deduped.empty() && deduped.back().name == row.name &&
          deduped.back().module == row.module) {
        Bump(tables.skips, "entity_duplicate_rows");
        continue;
      }
      deduped.push_back(row);
    }
    tables.rows = std::move(deduped);
  }

  tables.counts["entity_classes"] = tables.rows.size();
  std::uint64_t client_rows = 0;
  std::uint64_t server_rows = 0;
  for (const EntityClassRow &row : tables.rows) {
    client_rows += row.side == EntitySide::Client ? 1u : 0u;
    server_rows += row.side == EntitySide::Server ? 1u : 0u;
    Bump(tables.counts, KindCountKey(row.kind));
  }
  tables.counts["entity_client_classes"] = client_rows;
  tables.counts["entity_server_classes"] = server_rows;
  return tables;
}

bool EntitiesRolesTablesHaveEvidence(const EntitiesRolesTables &tables) {
  return !tables.rows.empty();
}

bool ValidateEntitiesRolesTables(const EntitiesRolesTables &tables,
                                 std::string &error) {
  error.clear();
  if (!EntitiesRolesTablesHaveEvidence(tables)) {
    error = "entities-roles registry has no Dota entity class row";
    return false;
  }
  for (std::size_t i = 0; i < tables.rows.size(); ++i) {
    const EntityClassRow &row = tables.rows[i];
    const std::string label = "entities-roles row " + std::to_string(i);
    EntitySide side = EntitySide::Client;
    std::string_view rest;
    if (!ClassifySide(row.name, side, rest)) {
      error = label + " is not a C_DOTA*/CDOTA* class";
      return false;
    }
    if (row.side != side) {
      error = label + " side disagrees with the class-name prefix rule";
      return false;
    }
    const std::string expected_module = std::string(
        side == EntitySide::Client ? kEntityClientModule : kEntityServerModule);
    if (row.module != expected_module) {
      error = label + " module disagrees with the per-module identity rule";
      return false;
    }
    if (row.name_hash != Fnv1a32(std::string_view(row.name))) {
      error = label + " name_hash is not FNV-1a 32(name)";
      return false;
    }
    EntityKind kind = EntityKind::Entity;
    EntityRole role = EntityRole::Other;
    ClassifyRole(rest, kind, role);
    if (row.kind != kind || row.role != role) {
      error = label + " kind/role disagrees with the suffix rule";
      return false;
    }
    if (!EntityRoleAllowsKind(row.role, row.kind)) {
      error = label + " role cannot belong to its kind";
      return false;
    }
    if (i != 0) {
      const EntityClassRow &prev = tables.rows[i - 1];
      if (!(std::tie(prev.name_hash, prev.name, prev.module) <
            std::tie(row.name_hash, row.name, row.module))) {
        error = "entities-roles rows must be sorted by (name_hash, name, "
                "module)";
        return false;
      }
      if (row.name == prev.name && row.module == prev.module) {
        error = label + " duplicates an earlier (name, module) identity";
        return false;
      }
    }
  }
  return true;
}

bool RenderEntitiesRoles(const EntitiesRolesTables &tables, std::string &out,
                         std::string &error) {
  error.clear();
  out.clear();
  if (!EntitiesRolesTablesHaveEvidence(tables)) {
    error = "refusing to render an empty entities-roles registry";
    return false;
  }

  const auto count_of = [&tables](const char *key) -> std::uint64_t {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0ull : it->second;
  };

  Append(out,
         "// Auto-generated by fenv-codegen --emit entities-roles (C++20, no\n"
         "// Python). Do not edit. Registry v1: Dota entity class census.\n"
         "//\n"
         "// Module identity follows the mandatory per-module rule\n"
         "// (docs/dota_internals/README.md \"GameRules / players / teams /\n"
         "// economy\"): C_DOTA* -> client.dll, CDOTA* -> server.dll. A row\n"
         "// whose stated module contradicted the rule was dropped, not\n"
         "// re-homed.\n"
         "//\n"
         "// kind/role are suffix tags (Unit_Hero_* -> unit/hero,\n"
         "// CDOTA_Modifier_* -> modifier/modifier, ...). No size, offset, "
         "vtable\n"
         "// slot or address is read or emitted.\n"
         "//\n"
         "// Rows: ");
  Append(out, Decimal(count_of("entity_classes")));
  Append(out, " | client: ");
  Append(out, Decimal(count_of("entity_client_classes")));
  Append(out, " | server: ");
  Append(out, Decimal(count_of("entity_server_classes")));
  Append(out, "\n// Source: ");
  Append(out, tables.source);
  Append(out,
         "\n"
         "\n"
         "#pragma once\n"
         "\n"
         "#include <cstddef>\n"
         "#include <cstdint>\n"
         "\n"
         "namespace dota::entities {\n"
         "\n"
         "inline constexpr std::uint32_t kEntitiesRolesRegistryVersion = ");
  Append(out, Decimal(kEntitiesRolesRegistryVersion));
  Append(out, "u;\ninline constexpr std::size_t kEntityClassCount = ");
  Append(out, Decimal(count_of("entity_classes")));
  Append(out, "u;\n\n"
              "inline constexpr const char* kEntityClientModule = ");
  AppendCppString(out, std::string(kEntityClientModule));
  Append(out, ";\ninline constexpr const char* kEntityServerModule = ");
  AppendCppString(out, std::string(kEntityServerModule));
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
      "constexpr bool EntityStrEq(const char* lhs, const char* rhs) noexcept "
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
      "enum class EntitySide : std::uint8_t {\n"
      "    Client = 0,\n"
      "    Server = 1,\n"
      "};\n"
      "\n"
      "enum class EntityKind : std::uint8_t {\n"
      "    Unit = 0,\n"
      "    Item = 1,\n"
      "    Ability = 2,\n"
      "    Modifier = 3,\n"
      "    Buff = 4,\n"
      "    PlayerData = 5,\n"
      "    PlayerResource = 6,\n"
      "    PlayerController = 7,\n"
      "    Team = 8,\n"
      "    World = 9,\n"
      "    Entity = 10,\n"
      "};\n"
      "\n"
      "enum class EntityRole : std::uint8_t {\n"
      "    Hero = 0,\n"
      "    Creep = 1,\n"
      "    Building = 2,\n"
      "    Courier = 3,\n"
      "    Ward = 4,\n"
      "    Npc = 5,\n"
      "    Unit = 6,\n"
      "    Item = 7,\n"
      "    Ability = 8,\n"
      "    Modifier = 9,\n"
      "    Buff = 10,\n"
      "    PlayerData = 11,\n"
      "    PlayerResource = 12,\n"
      "    PlayerController = 13,\n"
      "    Team = 14,\n"
      "    Tree = 15,\n"
      "    Other = 16,\n"
      "};\n"
      "\n"
      "constexpr bool EntityRoleAllowsKind(EntityRole role,\n"
      "                                    EntityKind kind) noexcept {\n"
      "    switch (role) {\n"
      "    case EntityRole::Hero:\n"
      "    case EntityRole::Creep:\n"
      "    case EntityRole::Building:\n"
      "    case EntityRole::Courier:\n"
      "    case EntityRole::Ward:\n"
      "    case EntityRole::Npc:\n"
      "    case EntityRole::Unit:\n"
      "        return kind == EntityKind::Unit;\n"
      "    case EntityRole::Item:\n"
      "        return kind == EntityKind::Item;\n"
      "    case EntityRole::Ability:\n"
      "        return kind == EntityKind::Ability;\n"
      "    case EntityRole::Modifier:\n"
      "        return kind == EntityKind::Modifier;\n"
      "    case EntityRole::Buff:\n"
      "        return kind == EntityKind::Buff;\n"
      "    case EntityRole::PlayerData:\n"
      "        return kind == EntityKind::PlayerData;\n"
      "    case EntityRole::PlayerResource:\n"
      "        return kind == EntityKind::PlayerResource;\n"
      "    case EntityRole::PlayerController:\n"
      "        return kind == EntityKind::PlayerController;\n"
      "    case EntityRole::Team:\n"
      "        return kind == EntityKind::Team;\n"
      "    case EntityRole::Tree:\n"
      "        return kind == EntityKind::World;\n"
      "    case EntityRole::Other:\n"
      "        return true;\n"
      "    }\n"
      "    return false;\n"
      "}\n"
      "\n"
      "struct EntityClassSpec {\n"
      "    const char* name;\n"
      "    std::uint32_t name_hash;\n"
      "    const char* module;  // client.dll | server.dll, from the prefix\n"
      "    EntitySide side;\n"
      "    EntityKind kind;\n"
      "    EntityRole role;\n"
      "};\n"
      "\n"
      "inline constexpr EntityClassSpec kEntityClasses[] = {\n");
  for (const EntityClassRow &row : tables.rows) {
    Append(out, "    {");
    AppendCppString(out, row.name);
    Append(out, ", 0x");
    Append(out, Hex8(row.name_hash).substr(2));
    Append(out, "u, ");
    AppendCppString(out, row.module);
    Append(out, ", ");
    Append(out, SideLiteral(row.side));
    Append(out, ", ");
    Append(out, KindLiteral(row.kind));
    Append(out, ", ");
    Append(out, RoleLiteral(row.role));
    Append(out, "},\n");
  }
  Append(
      out,
      "};\n"
      "\n"
      "constexpr const EntityClassSpec* FindEntityClass(\n"
      "    std::uint32_t name_hash) noexcept {\n"
      "    for (const EntityClassSpec& spec : kEntityClasses) {\n"
      "        if (spec.name_hash == name_hash) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "constexpr bool EntityHashesMatchStrings() noexcept {\n"
      "    for (const EntityClassSpec& spec : kEntityClasses) {\n"
      "        if (spec.name_hash != Fnv1a32(spec.name)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(EntityHashesMatchStrings(),\n"
      "              \"entities-roles: hash/string mismatch\");\n"
      "\n"
      "constexpr bool EntityModulesMatchSides() noexcept {\n"
      "    for (const EntityClassSpec& spec : kEntityClasses) {\n"
      "        const char* expected = spec.side == EntitySide::Client\n"
      "                                   ? kEntityClientModule\n"
      "                                   : kEntityServerModule;\n"
      "        if (!EntityStrEq(spec.module, expected)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(EntityModulesMatchSides(),\n"
      "              \"entities-roles: module/side mismatch\");\n"
      "\n"
      "constexpr bool EntityRolesMatchKinds() noexcept {\n"
      "    for (const EntityClassSpec& spec : kEntityClasses) {\n"
      "        if (!EntityRoleAllowsKind(spec.role, spec.kind)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(EntityRolesMatchKinds(),\n"
      "              \"entities-roles: role/kind mismatch\");\n"
      "\n"
      "constexpr bool EntityIdentitiesAreUnique() noexcept {\n"
      "    for (std::size_t i = 0; i < kEntityClassCount; ++i) {\n"
      "        for (std::size_t j = i + 1; j < kEntityClassCount; ++j) {\n"
      "            if (EntityStrEq(kEntityClasses[i].name,\n"
      "                            kEntityClasses[j].name) &&\n"
      "                EntityStrEq(kEntityClasses[i].module,\n"
      "                            kEntityClasses[j].module)) {\n"
      "                return false;\n"
      "            }\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(EntityIdentitiesAreUnique(),\n"
      "              \"entities-roles: duplicated (name, module) identity\");\n"
      "\n"
      "}  // namespace dota::entities\n");
  return true;
}

bool WriteEntitiesRolesArtifact(const EntitiesRolesTables &tables,
                                const fs::path &out_dir,
                                std::size_t &bytes_written,
                                std::string &error) {
  std::string text;
  if (!RenderEntitiesRoles(tables, text, error)) {
    return false;
  }
  if (!WriteFileBytes(out_dir / kEntitiesRolesArtifactName, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

const EntityClassRow *FindEntityClass(const EntitiesRolesTables &tables,
                                      std::uint32_t name_hash) noexcept {
  for (const EntityClassRow &row : tables.rows) {
    if (row.name_hash == name_hash) {
      return &row;
    }
  }
  return nullptr;
}

} // namespace fentanyl::codegen
