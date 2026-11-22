#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_ENTITIES_ROLES_HPP
#define FENTANYL_CODEGEN_EMIT_ENTITIES_ROLES_HPP

// `--emit entities-roles` -> entities_roles.gen.hpp.
//
// Entity class census: every DumpIR class row whose name belongs to the Dota
// entity surface, with the module identity split by the mandatory per-module
// rule (docs/dota_internals/README.md "GameRules / players / teams / economy"):
//
//   C_DOTA*  -> client.dll  (client netvar wrapper)
//   CDOTA*   -> server.dll  (server entity)
//
// The rule is authoritative; a row whose stated module contradicts it is
// dropped and counted rather than silently re-homed. Each row also carries a
// `kind` (unit/item/ability/modifier/buff/player-data/...) and a `role`
// (hero/creep/building/courier/ward/npc/...), both derived from the class name
// suffix only — never from a guessed layout. No RVA, vtable slot, size or field
// offset is read or emitted.
//
// The generated header exposes `FindEntityClass` over the FNV-1a 32 name hash
// and compile-time assertions on the hashes, the (name, module) identity, the
// side/module agreement and the role/kind compatibility.
//
// The emitter refuses to invent rows: no matching class row means the caller
// reports SKIP instead of writing a plausible-but-empty artifact.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "fentanyl/codegen/ir.hpp"

namespace fentanyl::codegen {

namespace fs = std::filesystem;

inline constexpr char kEntitiesRolesArtifactName[] = "entities_roles.gen.hpp";

// `entities_roles.gen.hpp` contract version.
inline constexpr std::uint32_t kEntitiesRolesRegistryVersion = 1;

// Prefixes are checked without the separating underscore: `C_DOTATeam` is a
// client class too, `CDOTA_Buff` is a server class.
inline constexpr std::string_view kEntityClientPrefix = "C_DOTA";
inline constexpr std::string_view kEntityServerPrefix = "CDOTA";
inline constexpr std::string_view kEntityClientModule = "client.dll";
inline constexpr std::string_view kEntityServerModule = "server.dll";

enum class EntitySide : std::uint8_t {
  Client = 0,
  Server = 1,
};

enum class EntityKind : std::uint8_t {
  Unit = 0,
  Item = 1,
  Ability = 2,
  Modifier = 3,
  Buff = 4,
  PlayerData = 5,
  PlayerResource = 6,
  PlayerController = 7,
  Team = 8,
  World = 9,
  Entity = 10,
};

enum class EntityRole : std::uint8_t {
  Hero = 0,
  Creep = 1,
  Building = 2,
  Courier = 3,
  Ward = 4,
  Npc = 5,
  Unit = 6,
  Item = 7,
  Ability = 8,
  Modifier = 9,
  Buff = 10,
  PlayerData = 11,
  PlayerResource = 12,
  PlayerController = 13,
  Team = 14,
  Tree = 15,
  Other = 16,
};

// One suffix rule. The match is applied to the class name with the side prefix
// and one optional leading underscore removed; `exact` requires the whole
// remainder to equal `match`, otherwise it is a prefix match. The first match
// wins, so narrower rules come first.
struct EntityRoleRule {
  std::string_view match;
  bool exact = false;
  EntityKind kind = EntityKind::Entity;
  EntityRole role = EntityRole::Other;
};

inline constexpr EntityRoleRule kEntityRoleRules[] = {
    // Units: narrowest suffixes first.
    {"Unit_Hero_", false, EntityKind::Unit, EntityRole::Hero},
    {"BaseNPC_Hero", false, EntityKind::Unit, EntityRole::Hero},
    {"Unit_Building", false, EntityKind::Unit, EntityRole::Building},
    {"BaseNPC_Building", false, EntityKind::Unit, EntityRole::Building},
    {"BaseNPC_Barracks", false, EntityKind::Unit, EntityRole::Building},
    {"BaseNPC_Fort", false, EntityKind::Unit, EntityRole::Building},
    {"BaseNPC_Tower", false, EntityKind::Unit, EntityRole::Building},
    {"BaseNPC_HoldoutTower", false, EntityKind::Unit, EntityRole::Building},
    {"BaseNPC_Watch_Tower", false, EntityKind::Unit, EntityRole::Building},
    {"BaseNPC_SDKTower", false, EntityKind::Unit, EntityRole::Building},
    {"Unit_Courier", false, EntityKind::Unit, EntityRole::Courier},
    {"BaseNPC_Courier", false, EntityKind::Unit, EntityRole::Courier},
    {"Unit_Creep", false, EntityKind::Unit, EntityRole::Creep},
    {"BaseNPC_Creep", false, EntityKind::Unit, EntityRole::Creep},
    {"Unit_Ward", false, EntityKind::Unit, EntityRole::Ward},
    {"BaseNPC_Trap_Ward", false, EntityKind::Unit, EntityRole::Ward},
    {"BaseNPC", false, EntityKind::Unit, EntityRole::Npc},
    {"Unit_", false, EntityKind::Unit, EntityRole::Unit},
    // Gameplay object families.
    {"Item_", false, EntityKind::Item, EntityRole::Item},
    {"Ability_", false, EntityKind::Ability, EntityRole::Ability},
    {"Modifier_", false, EntityKind::Modifier, EntityRole::Modifier},
    {"Modifer_", false, EntityKind::Modifier, EntityRole::Modifier},
    {"Buff", true, EntityKind::Buff, EntityRole::Buff},
    {"Buff_", false, EntityKind::Buff, EntityRole::Buff},
    // Player/team data entities.
    {"PlayerResource", true, EntityKind::PlayerResource,
     EntityRole::PlayerResource},
    {"PlayerResource_", false, EntityKind::PlayerResource,
     EntityRole::PlayerResource},
    {"PlayerController", true, EntityKind::PlayerController,
     EntityRole::PlayerController},
    {"PlayerController_", false, EntityKind::PlayerController,
     EntityRole::PlayerController},
    {"Team", true, EntityKind::Team, EntityRole::Team},
    {"DataNonSpectator", true, EntityKind::PlayerData, EntityRole::PlayerData},
    {"DataSpectator", true, EntityKind::PlayerData, EntityRole::PlayerData},
    // World objects.
    {"Tree", true, EntityKind::World, EntityRole::Tree},
};

const char *ToString(EntitySide side) noexcept;
const char *ToString(EntityKind kind) noexcept;
const char *ToString(EntityRole role) noexcept;

// True when `role` can belong to `kind` under the emitted enum contract.
constexpr bool EntityRoleAllowsKind(EntityRole role, EntityKind kind) noexcept {
  switch (role) {
  case EntityRole::Hero:
  case EntityRole::Creep:
  case EntityRole::Building:
  case EntityRole::Courier:
  case EntityRole::Ward:
  case EntityRole::Npc:
  case EntityRole::Unit:
    return kind == EntityKind::Unit;
  case EntityRole::Item:
    return kind == EntityKind::Item;
  case EntityRole::Ability:
    return kind == EntityKind::Ability;
  case EntityRole::Modifier:
    return kind == EntityKind::Modifier;
  case EntityRole::Buff:
    return kind == EntityKind::Buff;
  case EntityRole::PlayerData:
    return kind == EntityKind::PlayerData;
  case EntityRole::PlayerResource:
    return kind == EntityKind::PlayerResource;
  case EntityRole::PlayerController:
    return kind == EntityKind::PlayerController;
  case EntityRole::Team:
    return kind == EntityKind::Team;
  case EntityRole::Tree:
    return kind == EntityKind::World;
  case EntityRole::Other:
    return true;
  }
  return false;
}

struct EntityClassRow {
  std::string name;
  std::uint32_t name_hash = 0; // FNV-1a 32(name)
  std::string module;          // canonical side module from the prefix rule
  EntitySide side = EntitySide::Client;
  EntityKind kind = EntityKind::Entity;
  EntityRole role = EntityRole::Other;
};

struct EntitiesRolesTables {
  // Sorted by (name_hash, name, module); exact duplicates dropped and counted.
  std::vector<EntityClassRow> rows;
  std::map<std::string, std::uint64_t> counts;
  std::map<std::string, std::uint64_t> skips;
  std::string source = "none";
};

// Classifies every Dota entity class row. A contradicting stated module is a
// skip, not a re-home. Missing module is counted and filled from the rule.
EntitiesRolesTables BuildEntitiesRolesTables(const DumpIR &ir);

bool EntitiesRolesTablesHaveEvidence(const EntitiesRolesTables &tables);

// Hashes recompute, rows are sorted and unique, every row's side matches the
// prefix rule and its module, and role/kind agree.
bool ValidateEntitiesRolesTables(const EntitiesRolesTables &tables,
                                 std::string &error);

bool RenderEntitiesRoles(const EntitiesRolesTables &tables, std::string &out,
                         std::string &error);

bool WriteEntitiesRolesArtifact(const EntitiesRolesTables &tables,
                                const fs::path &out_dir,
                                std::size_t &bytes_written, std::string &error);

// Host mirror of the generated lookup, used by --self-test.
const EntityClassRow *FindEntityClass(const EntitiesRolesTables &tables,
                                      std::uint32_t name_hash) noexcept;

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_ENTITIES_ROLES_HPP
