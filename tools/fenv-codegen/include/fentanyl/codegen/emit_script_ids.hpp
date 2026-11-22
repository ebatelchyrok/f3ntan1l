#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_SCRIPT_IDS_HPP
#define FENTANYL_CODEGEN_EMIT_SCRIPT_IDS_HPP

// `--emit script-ids` -> script_ids.gen.hpp.
//
// The VScript / Lua binding-surface registry: identity only. Every row is a
// *name* (a VM interface, a binding role, an `m_ArgTypes[]` conversion code or
// a script-facing API entry) plus its FNV-1a 32 hash and the doc citation it
// came from. Nothing here is callable and nothing here invokes a binding: no
// native function pointer, no `ScriptFunctionBinding_t` byte offset, no
// `ScriptClassDesc_t` address and no vtable slot is emitted, and the generated
// header declares no trampoline.
//
// Evidence comes from two committed contracts:
//
//   * docs/ida_contracts/scripting_data.md -- `ScriptFunctionBinding_t` field
//     roles (§2.3, V1 trampoline `0x180011700`), `ScriptClassDesc_t` and
//     script-object roles (§2.4), the observed argument conversion codes
//     (§2.3), the VM RTTI identities (§1.1) and `VScriptManager010`
//     (§1.1/§1.2);
//   * docs/ida_contracts/gameplay_core.md -- the verified script-facing
//     ability API surface and the per-ability entry names (§7).
//
// A pinned row is emitted only when its needle is actually present in the
// cited file; a row that disappeared from the doc is dropped and counted,
// never re-synthesized. Both docs absent means SKIP (no artifact). Offsets
// appearing inside a needle are documentation text only and are never copied
// into the artifact.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <vector>

namespace fentanyl::codegen {

namespace fs = std::filesystem;

inline constexpr char kScriptIdsArtifactName[] = "script_ids.gen.hpp";

// `script_ids.gen.hpp` contract version.
inline constexpr std::uint32_t kScriptIdRegistryVersion = 1;

// Doc labels, used as the `evidence` spelling in the registry and as the key
// that selects which loaded text a needle is checked against.
inline constexpr std::string_view kScriptDocScripting = "scripting_data.md";
inline constexpr std::string_view kScriptDocGameplay = "gameplay_core.md";

// Role scopes (binding-side identity).
inline constexpr std::string_view kScriptScopeBinding = "function_binding";
inline constexpr std::string_view kScriptScopeClassDesc = "class_desc";
inline constexpr std::string_view kScriptScopeObject = "script_object";

// API scopes (script-facing identity).
inline constexpr std::string_view kScriptApiAbility = "ability";
inline constexpr std::string_view kScriptApiEntry = "entry";
inline constexpr std::string_view kScriptApiObject = "object";

// VM identity kinds.
inline constexpr std::string_view kScriptVmInterface = "interface";
inline constexpr std::string_view kScriptVmClass = "class";

// One pinned `ScriptFunctionBinding_t` / `ScriptClassDesc_t` / userdata role.
// `field` is the doc's own field spelling ("" when the doc names none);
// `needle` is the doc phrase that must exist for the row to be emitted.
struct ScriptRolePin {
  std::string_view scope;
  std::string_view role;
  std::string_view field;
  std::string_view doc;
  std::string_view needle;
};

inline constexpr ScriptRolePin kScriptRolePins[] = {
    {kScriptScopeBinding, "script_name", "m_pszScriptName", kScriptDocScripting,
     "m_pszScriptName"},
    {kScriptScopeBinding, "has_return_value", "m_bHasReturnValue",
     kScriptDocScripting, "m_bHasReturnValue"},
    {kScriptScopeBinding, "optional_arg_count", "", kScriptDocScripting,
     "optional-argument count"},
    {kScriptScopeBinding, "arg_count", "m_nArgCount", kScriptDocScripting,
     "m_nArgCount"},
    {kScriptScopeBinding, "arg_types", "m_ArgTypes", kScriptDocScripting,
     "m_ArgTypes"},
    {kScriptScopeBinding, "class_desc", "m_pScriptClassDesc",
     kScriptDocScripting, "m_pScriptClassDesc"},
    {kScriptScopeBinding, "native_fn", "", kScriptDocScripting,
     "native implementation"},
    {kScriptScopeBinding, "user_data", "m_pUserData", kScriptDocScripting,
     "m_pUserData"},
    {kScriptScopeBinding, "is_method_flag", "", kScriptDocScripting,
     "bit 0 == is-method"},
    {kScriptScopeClassDesc, "class_name", "m_pszClassname", kScriptDocScripting,
     "m_pszClassname"},
    {kScriptScopeClassDesc, "base_desc", "m_pBaseDesc", kScriptDocScripting,
     "m_pBaseDesc"},
    {kScriptScopeClassDesc, "function_count", "m_nFunctionCount",
     kScriptDocScripting, "m_nFunctionCount"},
    {kScriptScopeClassDesc, "functions", "m_pFunctions", kScriptDocScripting,
     "m_pFunctions"},
    {kScriptScopeObject, "type_marker", "", kScriptDocScripting,
     "type identity marker"},
    {kScriptScopeObject, "native_object", "", kScriptDocScripting,
     "native C++ object"},
    {kScriptScopeObject, "class_desc", "", kScriptDocScripting,
     "userdata+0x10"},
    {kScriptScopeObject, "instance_name", "", kScriptDocScripting,
     "SetInstanceName writes 63 bytes"},
};

// One observed `m_ArgTypes[]` conversion code (V1: the trampoline's conversion
// switch). `code` is a parameter-type tag, not an offset.
struct ScriptParamPin {
  std::uint8_t code = 0;
  std::string_view name;
  std::string_view needle;
};

inline constexpr ScriptParamPin kScriptParamPins[] = {
    {0x00u, "null", "`0x00`"},
    {0x03u, "vector", "`0x03`"},
    {0x05u, "int32", "`0x05`"},
    {0x08u, "bool", "`0x08`"},
    {0x0Du, "int32_default_neg1", "`0x0D`"},
    {0x0Eu, "vector_flat", "`0x0E`"},
    {0x1Eu, "nullable", "`0x1E`"},
    {0x1Fu, "script_object", "`0x1F`"},
    {0x22u, "number", "`0x22`"},
    {0x25u, "int64", "`0x25`"},
    {0x26u, "string_token", "`0x26`"},
    {0x27u, "qangle", "`0x27`"},
};

// One script-facing name. `scope` is `ability` (the verified
// `CDOTABaseAbility_BotScript` surface), `entry` (per-ability entry names) or
// `object` (the script-object liveness helper). Identity only: the doc states
// that binding entries are not qword-referenced, so no address is claimed.
struct ScriptApiPin {
  std::string_view scope;
  std::string_view name;
  std::string_view doc;
  std::string_view needle;
};

inline constexpr ScriptApiPin kScriptApiPins[] = {
    {kScriptApiAbility, "GetCooldown", kScriptDocGameplay, "::GetCooldown,"},
    {kScriptApiAbility, "GetCooldownTimeRemaining", kScriptDocGameplay,
     "::GetCooldownTimeRemaining,"},
    {kScriptApiAbility, "GetCurrentCharges", kScriptDocGameplay,
     "::GetCurrentCharges,"},
    {kScriptApiAbility, "GetSecondaryCharges", kScriptDocGameplay,
     "::GetSecondaryCharges,"},
    {kScriptApiAbility, "GetCastPoint", kScriptDocGameplay, "::GetCastPoint,"},
    {kScriptApiAbility, "GetCastRange", kScriptDocGameplay, "::GetCastRange,"},
    {kScriptApiAbility, "GetBehavior", kScriptDocGameplay, "::GetBehavior,"},
    {kScriptApiAbility, "IsFullyCastable", kScriptDocGameplay,
     "::IsFullyCastable,"},
    {kScriptApiAbility, "GetManaCost", kScriptDocGameplay, "::GetManaCost,"},
    {kScriptApiAbility, "GetEstimatedDamageToTarget", kScriptDocGameplay,
     "::GetEstimatedDamageToTarget,"},
    {kScriptApiAbility, "IsInAbilityPhase", kScriptDocGameplay,
     "::IsInAbilityPhase,"},
    {kScriptApiAbility, "GetChannelTime", kScriptDocGameplay,
     "::GetChannelTime"},
    {kScriptApiEntry, "OnSpellStart", kScriptDocGameplay,
     "CDOTA_Item_JumpBoots::OnSpellStart"},
    {kScriptApiEntry, "Activate", kScriptDocGameplay, "BlinkDagger.Activate"},
    {kScriptApiEntry, "UpdateOnRemove", kScriptDocGameplay,
     "CDOTABaseAbility::UpdateOnRemove"},
    {kScriptApiObject, "IsNull", kScriptDocScripting, "IsNull()"},
};

// VM identities: the manager interface name plus the script-VM RTTI classes.
struct ScriptVmPin {
  std::string_view kind;
  std::string_view name;
  std::string_view doc;
};

inline constexpr ScriptVmPin kScriptVmPins[] = {
    {kScriptVmInterface, "VScriptManager010", kScriptDocScripting},
    {kScriptVmClass, "CLuaDbg", kScriptDocScripting},
    {kScriptVmClass, "CLuaDbgInspector", kScriptDocScripting},
    {kScriptVmClass, "CLuaDBGp", kScriptDocScripting},
    {kScriptVmClass, "CLuaVM", kScriptDocScripting},
    {kScriptVmClass, "CNopVM", kScriptDocScripting},
    {kScriptVmClass, "CScriptManager", kScriptDocScripting},
    {kScriptVmClass, "IScriptDebugger", kScriptDocScripting},
    {kScriptVmClass, "IScriptManager", kScriptDocScripting},
    {kScriptVmClass, "IScriptVM", kScriptDocScripting},
};

// The two committed contracts, LF-normalized. An absent doc stays empty.
struct ScriptEvidence {
  std::string scripting_data;
  std::string gameplay_core;
};

// Reads `<repo_root>/docs/ida_contracts/{scripting_data,gameplay_core}.md`.
// Never fails on absence: a missing doc stays empty and its absence surfaces as
// skipped pins plus a SKIP at the command level.
ScriptEvidence LoadScriptEvidence(const fs::path &repo_root);

// One emitted VM identity row.
struct ScriptVmRow {
  std::string kind; // interface | class
  std::string name;
  std::uint32_t name_hash = 0; // FNV-1a 32(name)
  std::string evidence;        // doc label
};

// One emitted binding-role row (name and scope only; the doc field spelling is
// carried, offsets never are).
struct ScriptRoleRow {
  std::string scope;
  std::string role;
  std::string field; // "" when the doc names no field
  std::string evidence;
  std::uint32_t role_hash = 0; // FNV-1a 32(role)
};

// One emitted argument conversion code row.
struct ScriptParamRow {
  std::uint8_t code = 0;
  std::string name;
  std::uint32_t name_hash = 0; // FNV-1a 32(name)
  std::string evidence;
};

// One emitted script-facing API row.
struct ScriptApiRow {
  std::string scope;
  std::string name;
  std::uint32_t scope_hash = 0; // FNV-1a 32(scope)
  std::uint32_t name_hash = 0;  // FNV-1a 32(name)
  std::string evidence;
};

struct ScriptIdTables {
  std::vector<ScriptVmRow> vm;        // sorted by (kind, name)
  std::vector<ScriptRoleRow> roles;   // sorted by (scope, role)
  std::vector<ScriptParamRow> params; // sorted by code
  std::vector<ScriptApiRow> api;      // sorted by (scope, name)
  std::map<std::string, std::uint64_t> counts;
  std::map<std::string, std::uint64_t> skips;
  bool scripting_data = false; // scripting_data.md was loaded
  bool gameplay_core = false;  // gameplay_core.md was loaded
};

// Emits every pinned row whose needle is present in its cited doc. Rows whose
// doc is absent or whose needle is missing are skipped and counted.
ScriptIdTables BuildScriptIdTables(const ScriptEvidence &evidence);

// True when at least one row survived the evidence check.
bool ScriptIdTablesHaveEvidence(const ScriptIdTables &tables);

// Every invariant the generated header asserts: non-empty tables, hashes
// recomputed from the strings, fixed scope/kind vocabularies, sorted order,
// no duplicate key, ascending unique conversion codes, and every row still
// matching its pin (scope/role/field/evidence).
bool ValidateScriptIdTables(const ScriptIdTables &tables, std::string &error);

bool RenderScriptIds(const ScriptIdTables &tables, std::string &out,
                     std::string &error);

bool WriteScriptIdsArtifact(const ScriptIdTables &tables,
                            const fs::path &out_dir, std::size_t &bytes_written,
                            std::string &error);

// Host mirrors of the generated lookups, used by --self-test.
const ScriptVmRow *FindScriptVmIdentity(const ScriptIdTables &tables,
                                        std::uint32_t name_hash) noexcept;
const ScriptRoleRow *FindScriptBindingRole(const ScriptIdTables &tables,
                                           std::uint32_t scope_hash,
                                           std::uint32_t role_hash) noexcept;
const ScriptParamRow *FindScriptParamCode(const ScriptIdTables &tables,
                                          std::uint8_t code) noexcept;
const ScriptApiRow *FindScriptApi(const ScriptIdTables &tables,
                                  std::uint32_t scope_hash,
                                  std::uint32_t name_hash) noexcept;

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_SCRIPT_IDS_HPP
