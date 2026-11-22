// fenv-codegen: VScript/Lua binding-surface registry (--emit script-ids) and
// its self-test.
//
// The registry is doc-backed identity only: a row exists only when its needle
// is present in docs/ida_contracts/scripting_data.md or gameplay_core.md. No
// binding is invoked, no trampoline address, struct offset or vtable slot is
// emitted.

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "emit_commands.hpp"
#include "fentanyl/codegen/emit_script_ids.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

namespace {

// A compact stand-in for the committed contracts: the needles the pinned rows
// require, spelled exactly as the real docs spell them.
std::string SyntheticScriptingDoc() {
  return "# Scripting & gameplay-data layer\n"
         "\n"
         "| RTTI: `IScriptManager`, `CScriptManager`, `CNopVM`, `IScriptVM`, "
         "`CLuaVM`, `IScriptDebugger`, `CLuaDbg`, `CLuaDbgInspector`, "
         "`CLuaDBGp`, `CSHA1` | see `.data` names | V1 |\n"
         "| `VScriptManager010` registration node | `0x180146988` = {factory, "
         "\"VScriptManager010\", next} | V1 |\n"
         "\n"
         "| Offset | Type | Field |\n"
         "|---|---|---|\n"
         "| `+0x00` | `const char*` | `m_pszScriptName` (used verbatim in "
         "error "
         "strings) |\n"
         "| `+0x18` | `bool` | `m_bHasReturnValue` -- if set, a "
         "`ScriptVariant_t*` return slot is passed |\n"
         "| `+0x19` | `int8` | optional-argument count. If bit `0x80` is set "
         "the "
         "field is ignored |\n"
         "| `+0x1A` | `int8` | `m_nArgCount` (hard limit 16) |\n"
         "| `+0x1B` | `uint8[16]` | `m_ArgTypes[]` -- one param type code per "
         "declared argument |\n"
         "| `+0x30` | `const void*` | `m_pScriptClassDesc` (compare-only "
         "identity for methods) |\n"
         "| `+0x38` | `void*` fn | native implementation, signature `(void* "
         "user, void* obj, ScriptVariant_t* args, int nargs, ScriptVariant_t* "
         "ret)` |\n"
         "| `+0x40` | `void*` | `m_pUserData` -- passed as `user` |\n"
         "| `+0x48` | `uint32` | flags; **bit 0 == is-method** (first Lua arg "
         "is "
         "the bound object) |\n"
         "\n"
         "ScriptClassDesc_t\n"
         "  +0x00  const char*            m_pszClassname          // v4[0]\n"
         "  +0x18  ScriptClassDesc_t*     m_pBaseDesc             // a2[3], "
         "recursed\n"
         "  +0x20  int32                  m_nFunctionCount        // "
         "*((int*)a2+8)\n"
         "  +0x28  ScriptFunctionBinding_t** m_pFunctions         // a2[5]\n"
         "\n"
         "script object userdata (0x58 bytes)\n"
         "  +0x00  void*   type identity marker  (sub_180012470 - unique per "
         "class)\n"
         "  +0x08  void*   native C++ object     // NULL == \"deleted from "
         "C++\"\n"
         "  +0x10  ScriptClassDesc_t*\n"
         "  +0x18  char    name[64]              // SetInstanceName writes 63 "
         "bytes + NUL at +0x57\n"
         "\n"
         "The identity compare is `userdata+0x10 == "
         "binding->m_pScriptClassDesc`, not `typeid`.\n"
         "\n"
         "| Code | Meaning (observed conversion) |\n"
         "|---|---|\n"
         "| `0x00` | null |\n"
         "| `0x03` | `Vector` (3 floats) |\n"
         "| `0x05` | `int32` |\n"
         "| `0x08` | `bool`/`char` (single byte) |\n"
         "| `0x0D` | `int32`, default `-1` when the Lua value is 0 |\n"
         "| `0x0E` | `Vector` flattened to 12-byte blob |\n"
         "| `0x1E` | \"null-ish\" (accepts nil, string, handle) |\n"
         "| `0x1F` | script object (userdata) |\n"
         "| `0x22` | **numeric** -- the generic Lua double |\n"
         "| `0x26` | string -> `CUtlStringToken` |\n"
         "| `0x27` | `QAngle` |\n"
         "| `0x25` | int64 |\n"
         "\n"
         "and no longer exists. (Use :IsNull() to detect this.)\n";
}

std::string SyntheticGameplayDoc() {
  return "# Gameplay core contracts\n"
         "\n"
         "- CDOTABaseAbility_BotScript::GetCooldown, "
         "::GetCooldownTimeRemaining, ::GetCurrentCharges, "
         "::GetSecondaryCharges, ::GetCastPoint, ::GetCastRange, "
         "::GetBehavior, ::IsFullyCastable, ::GetManaCost, "
         "::GetEstimatedDamageToTarget, ::IsInAbilityPhase, ::GetChannelTime "
         "- the script-facing API surface.\n"
         "- CDOTABaseAbility::UpdateOnRemove, "
         "CDOTA_Item_JumpBoots::OnSpellStart, DOTA_Item.BlinkDagger.Activate "
         "etc. - per-ability Lua/OnSpellStart entry names.\n";
}

} // namespace

int CommandEmitScriptIds(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated script-id "
                 "registry under sdk/include (%s); pass --out-dir for a build "
                 "artifact path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  // This family is doc-backed identity: it needs no dump, no VPK and no live
  // process, only the two committed contracts.
  const fentanyl::codegen::ScriptEvidence evidence =
      fentanyl::codegen::LoadScriptEvidence(cli.repo_root);
  const fentanyl::codegen::ScriptIdTables tables =
      fentanyl::codegen::BuildScriptIdTables(evidence);
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] script-ids-skip: %s=%llu\n", kTool,
                   key.c_str(), static_cast<unsigned long long>(count));
    }
  }
  const auto count_of = [&tables](const char *key) -> unsigned long long {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end()
               ? 0ull
               : static_cast<unsigned long long>(it->second);
  };
  if (!fentanyl::codegen::ScriptIdTablesHaveEvidence(tables)) {
    std::fprintf(stderr,
                 "[%s] SKIP script-ids: no pinned row is backed by "
                 "docs/ida_contracts (scripting_data.md %s, gameplay_core.md "
                 "%s); no artifact written\n",
                 kTool, tables.scripting_data ? "present" : "missing",
                 tables.gameplay_core ? "present" : "missing");
    return kExitOk;
  }
  // Both contracts are required: one doc alone would drop a whole table.
  if (!tables.scripting_data || !tables.gameplay_core) {
    std::fprintf(stderr,
                 "[%s] SKIP script-ids: both docs/ida_contracts/scripting_"
                 "data.md and gameplay_core.md are required (scripting_data.md "
                 "%s, gameplay_core.md %s); no artifact written\n",
                 kTool, tables.scripting_data ? "present" : "missing",
                 tables.gameplay_core ? "present" : "missing");
    return kExitOk;
  }
  std::string error;
  if (!fentanyl::codegen::ValidateScriptIdTables(tables, error)) {
    std::fprintf(stderr, "[%s] ERROR: script-id registry is invalid: %s\n",
                 kTool, error.c_str());
    return kExitFailure;
  }
  std::size_t bytes = 0;
  if (!fentanyl::codegen::WriteScriptIdsArtifact(tables, cli.out_dir, bytes,
                                                 error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::fprintf(stdout,
               "[%s] emit script-ids: vm=%llu roles=%llu codes=%llu api=%llu "
               "(ability=%llu)\n",
               kTool, count_of("script_vm_identities"),
               count_of("script_binding_roles"), count_of("script_param_codes"),
               count_of("script_api_names"),
               count_of("script_api_ability_names"));
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
               fentanyl::codegen::PathForLog(
                   cli.out_dir / fentanyl::codegen::kScriptIdsArtifactName)
                   .c_str(),
               bytes);
  return kExitOk;
}

void SelfTestScriptIds(TestState &test, const Cli &cli) {
  // 24. Script-id registry: pinned rows survive only when their needle exists
  // in the cited doc, lookups resolve, tampering is rejected and the artifact
  // is byte-stable and address-free.
  {
    using namespace fentanyl::codegen;
    ScriptEvidence evidence;
    evidence.scripting_data = SyntheticScriptingDoc();
    evidence.gameplay_core = SyntheticGameplayDoc();
    const ScriptIdTables tables = BuildScriptIdTables(evidence);

    const auto count_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.counts.find(key);
      return it == tables.counts.end() ? 0 : it->second;
    };
    const std::size_t role_pins =
        sizeof(kScriptRolePins) / sizeof(kScriptRolePins[0]);
    const std::size_t param_pins =
        sizeof(kScriptParamPins) / sizeof(kScriptParamPins[0]);
    const std::size_t api_pins =
        sizeof(kScriptApiPins) / sizeof(kScriptApiPins[0]);
    const std::size_t vm_pins =
        sizeof(kScriptVmPins) / sizeof(kScriptVmPins[0]);

    test.Check(
        count_of("script_vm_identities") == vm_pins &&
            count_of("script_binding_roles") == role_pins &&
            count_of("script_param_codes") == param_pins &&
            count_of("script_api_names") == api_pins,
        "script-ids: every pinned row is backed by the synthetic docs",
        "vm=" + std::to_string(count_of("script_vm_identities")) +
            " roles=" + std::to_string(count_of("script_binding_roles")) +
            " codes=" + std::to_string(count_of("script_param_codes")) +
            " api=" + std::to_string(count_of("script_api_names")));
    test.Check(count_of("script_api_ability_names") == 12 &&
                   tables.scripting_data && tables.gameplay_core,
               "script-ids: ability surface count and doc flags");

    const ScriptVmRow *manager = FindScriptVmIdentity(
        tables, Fnv1a32(std::string_view{"VScriptManager010"}));
    const ScriptVmRow *lua_vm =
        FindScriptVmIdentity(tables, Fnv1a32(std::string_view{"CLuaVM"}));
    test.Check(manager != nullptr &&
                   manager->kind == std::string(kScriptVmInterface),
               "script-ids: VScriptManager010 resolves as an interface");
    test.Check(lua_vm != nullptr &&
                   lua_vm->kind == std::string(kScriptVmClass) &&
                   lua_vm->name_hash == Fnv1a32(std::string_view{"CLuaVM"}),
               "script-ids: CLuaVM resolves as a VM class");
    test.Check(FindScriptVmIdentity(tables, 0xDEADBEEFu) == nullptr,
               "script-ids: unknown identity hash returns null");

    const ScriptRoleRow *script_name =
        FindScriptBindingRole(tables, Fnv1a32(kScriptScopeBinding),
                              Fnv1a32(std::string_view{"script_name"}));
    test.Check(
        script_name != nullptr && script_name->field == "m_pszScriptName",
        "script-ids: binding script_name keeps the doc field spelling",
        script_name == nullptr ? std::string("missing") : script_name->field);
    test.Check(FindScriptBindingRole(tables, Fnv1a32(kScriptScopeBinding),
                                     Fnv1a32(std::string_view{"functions"})) ==
                   nullptr,
               "script-ids: a role lookup never crosses scopes");

    const ScriptParamRow *number = FindScriptParamCode(tables, 0x22u);
    const ScriptParamRow *qangle = FindScriptParamCode(tables, 0x27u);
    test.Check(number != nullptr && number->name == "number" &&
                   qangle != nullptr && qangle->name == "qangle",
               "script-ids: conversion codes resolve by value");
    test.Check(FindScriptParamCode(tables, 0x7Fu) == nullptr,
               "script-ids: unknown conversion code returns null");

    const ScriptApiRow *cooldown =
        FindScriptApi(tables, Fnv1a32(kScriptApiAbility),
                      Fnv1a32(std::string_view{"GetCooldown"}));
    const ScriptApiRow *spell_start =
        FindScriptApi(tables, Fnv1a32(kScriptApiEntry),
                      Fnv1a32(std::string_view{"OnSpellStart"}));
    test.Check(cooldown != nullptr && spell_start != nullptr,
               "script-ids: ability surface and entry names resolve");
    test.Check(FindScriptApi(tables, Fnv1a32(kScriptApiEntry),
                             Fnv1a32(std::string_view{"GetCooldown"})) ==
                   nullptr,
               "script-ids: an ability name is not an entry name");

    std::string validation_error;
    test.Check(ScriptIdTablesHaveEvidence(tables) &&
                   ValidateScriptIdTables(tables, validation_error),
               "script-ids: synthetic tables validate", validation_error);
    {
      ScriptIdTables tampered = tables;
      tampered.roles[0].scope = "not_a_scope";
      std::string error;
      test.Check(!ValidateScriptIdTables(tampered, error),
                 "script-ids: an unknown role scope is rejected", error);
    }
    {
      ScriptIdTables tampered = tables;
      tampered.roles[0].field = "m_NotTheDocField";
      std::string error;
      test.Check(!ValidateScriptIdTables(tampered, error),
                 "script-ids: a role that drifted from its pin is rejected",
                 error);
    }
    {
      ScriptIdTables tampered = tables;
      if (tampered.params.size() > 1) {
        std::swap(tampered.params[0], tampered.params[1]);
      }
      std::string error;
      test.Check(!ValidateScriptIdTables(tampered, error),
                 "script-ids: unsorted conversion codes are rejected", error);
    }
    {
      ScriptIdTables tampered = tables;
      tampered.api[0].name_hash ^= 1u;
      std::string error;
      test.Check(!ValidateScriptIdTables(tampered, error),
                 "script-ids: api hash drift is rejected", error);
    }
    {
      ScriptIdTables tampered = tables;
      tampered.api.push_back(tampered.api.front());
      std::string error;
      test.Check(!ValidateScriptIdTables(tampered, error),
                 "script-ids: a duplicated api row is rejected", error);
    }

    // Partial evidence: a needle that vanished is dropped and counted, never
    // re-synthesized.
    {
      ScriptEvidence partial;
      partial.scripting_data = SyntheticScriptingDoc();
      partial.gameplay_core = SyntheticGameplayDoc();
      const std::string needle = "m_pUserData";
      const std::size_t at = partial.scripting_data.find(needle);
      partial.scripting_data.erase(at, needle.size());
      const ScriptIdTables dropped = BuildScriptIdTables(partial);
      const auto skip_of = [&dropped](const char *key) -> std::uint64_t {
        const auto it = dropped.skips.find(key);
        return it == dropped.skips.end() ? 0 : it->second;
      };
      test.Check(skip_of("script_role_not_in_evidence") == 1 &&
                     dropped.roles.size() + 1 == role_pins,
                 "script-ids: a dropped needle is counted, not invented");
    }

    // Absent docs: no evidence, no artifact.
    {
      const ScriptIdTables none = BuildScriptIdTables(ScriptEvidence{});
      std::string error;
      test.Check(!ScriptIdTablesHaveEvidence(none) &&
                     !ValidateScriptIdTables(none, error) &&
                     !RenderScriptIds(none, error, error),
                 "script-ids: absent docs carry no evidence and refuse to "
                 "render",
                 error);
    }
    // One doc alone would drop a whole pinned table: fail closed instead of
    // rendering a partial binding surface.
    {
      ScriptEvidence half;
      half.gameplay_core = SyntheticGameplayDoc();
      const ScriptIdTables only_api = BuildScriptIdTables(half);
      std::string error;
      test.Check(ScriptIdTablesHaveEvidence(only_api) &&
                     !ValidateScriptIdTables(only_api, error),
                 "script-ids: a single-doc registry fails closed", error);
    }

    std::string first_text;
    std::string second_text;
    std::string render_error;
    const bool rendered = RenderScriptIds(tables, first_text, render_error) &&
                          RenderScriptIds(tables, second_text, render_error);
    const auto has = [&first_text](std::string_view needle) {
      return first_text.find(needle) != std::string::npos;
    };
    test.Check(rendered && first_text == second_text && !first_text.empty() &&
                   first_text.back() == '\n' &&
                   (first_text.size() < 2 ||
                    first_text[first_text.size() - 2] != '\n') &&
                   first_text.find('\r') == std::string::npos,
               "script-ids: double-render byte-identical, LF, one trailing "
               "newline");
    test.Check(rendered && has("namespace dota::script {") &&
                   has("kScriptIdRegistryVersion = 1u;") &&
                   has("struct ScriptVmSpec {") &&
                   has("struct ScriptRoleSpec {") &&
                   has("struct ScriptParamCodeSpec {") &&
                   has("struct ScriptApiSpec {") &&
                   has("FindScriptBindingRole(") && has("FindScriptApi(") &&
                   has("static_assert(ScriptHashesMatchStrings(),") &&
                   has("static_assert(ScriptParamCodesAscend(),") &&
                   has("VScriptManager010"),
               "script-ids: emitted header carries the registry contract",
               render_error);
    test.Check(rendered && first_text.find("0x180") == std::string::npos &&
                   first_text.find("RVA") == std::string::npos &&
                   first_text.find("vtable") == std::string::npos &&
                   first_text.find("+0x") == std::string::npos,
               "script-ids: artifact carries no addresses, offsets or slots");
  }
  // Live evidence: the committed docs must still back a valid registry. A
  // machine without the docs reports the SKIP path instead of a false PASS.
  {
    using namespace fentanyl::codegen;
    const ScriptEvidence live = LoadScriptEvidence(cli.repo_root);
    const ScriptIdTables tables = BuildScriptIdTables(live);
    std::string error;
    if (!live.scripting_data.empty() || !live.gameplay_core.empty()) {
      test.Check(ScriptIdTablesHaveEvidence(tables) &&
                     ValidateScriptIdTables(tables, error),
                 "script-ids: committed docs back a valid registry", error);
    } else {
      test.Check(!ScriptIdTablesHaveEvidence(tables) &&
                     !RenderScriptIds(tables, error, error),
                 "script-ids: missing docs carry no evidence (SKIP path)",
                 error);
    }
  }
}
