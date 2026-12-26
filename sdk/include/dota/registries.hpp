#pragma once

// Ergonomic read-only facades over the code-generated identity registries.
//
// Covers every DumpIR table the plugins can legally observe without touching
// engine memory directly:
//   globals        engine singletons (CreateInterface / pattern resolvers)
//   entities_roles Dota entity class census (client/server side, kind/role)
//   players_teams  pinned player/team schema fields (GameRules economy)
//   script_ids     VScript binding-surface identity (no callables)
//
// Zero strings in COFF: every lookup is FNV-1a 32 over the engine spelling.
// No new ABI: globals go through the existing Data_*Spec bridge verbs
// (Direct builds fall back to the local constexpr tables); the remaining
// facades (entity classes, players/teams, script ids) are pure constexpr
// table queries, while globals are runtime host reads (see NOTE below).
// Dual-backend safe:
// noexcept only, no STL allocs, no exceptions.

#include "dota/data_host.hpp"
#include "dota/generated/entities_roles.gen.hpp"
#include "dota/generated/players_teams.gen.hpp"
#include "dota/generated/script_ids.gen.hpp"
#include "dota/types.hpp"

// SAM-136: the globals table lives in the host image (host/src/
// data_tables_globals.cpp) and is read through dota/host_data.hpp verbs.
// Opaque declarations live in dota/detail/bridge_def.hpp (out of the
// api-docs scan); the complete row types come from
// dota/generated/globals.gen.hpp (pulled by dota/omni.hpp for full builds).
namespace dota::globals { struct GlobalSpec; enum class GlobalKind : std::uint8_t; }

namespace dota::registries {

// ---- globals ------------------------------------------------------------
// Engine singleton identity: which module owns the symbol, how it was found
// and the declaring class size when the schema census states one.
// Useful for diagnostics, patch-drift checks and host-side tooling;
// plugins never dereference these (no address is stored).
// NOTE: runtime, not constexpr: globals live in the host image and are read
// through the Data_* verbs (SAM-136 data-in-host), so no constant expression
// can call these (same trade-off as defense::* in tactical_intelligence.hpp).

using GlobalKind = globals::GlobalKind;
using GlobalSpec = globals::GlobalSpec;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline const GlobalSpec* FindGlobal(Hash32 name_hash) noexcept {
  return host_data::FindGlobal(static_cast<std::uint32_t>(name_hash));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::size_t GlobalCount() noexcept {
  return host_data::GlobalCount();
}

// ---- entity classes -----------------------------------------------------
// Dota entity class census from the schema dump. Side follows the mandatory
// per-module rule (C_DOTA* -> client, CDOTA* -> server); kind/role are
// suffix tags, never layout guesses.

using EntitySide = entities::EntitySide;
using EntityKind = entities::EntityKind;
using EntityRole = entities::EntityRole;
using EntityClassSpec = entities::EntityClassSpec;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr const EntityClassSpec*
FindEntityClass(Hash32 name_hash) noexcept {
  return entities::FindEntityClass(static_cast<std::uint32_t>(name_hash));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr std::size_t EntityClassCount() noexcept {
  return entities::kEntityClassCount;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr bool EntityRoleAllowsKind(EntityRole role,
                                           EntityKind kind) noexcept {
  return entities::EntityRoleAllowsKind(role, kind);
}

// ---- players & teams ----------------------------------------------------
// Pinned player/team schema fields: class/field/path hashes plus the dump
// type spelling, the canonical wire shape and the serialized byte width.
// The field path hash keys Schema_ReadField chains for economy, KDA,
// buyback, draft, rune, ward and camp state.

using PlayerTeamFieldSpec = players::PlayerTeamFieldSpec;
using PlayerTeamClassSpec = players::PlayerTeamClassSpec;
using WireShape = players::WireShape;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr const PlayerTeamFieldSpec*
FindPlayerTeamField(Hash32 class_hash, Hash32 field_hash) noexcept {
  return players::FindPlayerTeamField(static_cast<std::uint32_t>(class_hash),
                                      static_cast<std::uint32_t>(field_hash));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr const PlayerTeamFieldSpec*
FindPlayerTeamFieldByPath(Hash32 path_hash) noexcept {
  return players::FindPlayerTeamFieldByPath(
      static_cast<std::uint32_t>(path_hash));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr std::size_t PlayerTeamFieldCount() noexcept {
  return players::kPlayerTeamFieldCount;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr std::size_t PlayerTeamClassCount() noexcept {
  return players::kPlayerTeamClassCount;
}

// ---- script ids ---------------------------------------------------------
// VScript binding-surface identity: VM identities, binding roles,
// parameter conversion codes and script-facing names. Identity only:
// nothing here is callable, no function pointer or offset is stored.

using ScriptVmSpec = script::ScriptVmSpec;
using ScriptRoleSpec = script::ScriptRoleSpec;
using ScriptParamCodeSpec = script::ScriptParamCodeSpec;
using ScriptApiSpec = script::ScriptApiSpec;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr std::size_t ScriptVmCount() noexcept {
  return script::kScriptVmIdentityCount;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr std::size_t ScriptBindingRoleCount() noexcept {
  return script::kScriptBindingRoleCount;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr std::size_t ScriptParamCodeCount() noexcept {
  return script::kScriptParamCodeCount;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr std::size_t ScriptApiNameCount() noexcept {
  return script::kScriptApiNameCount;
}

} // namespace dota::registries
