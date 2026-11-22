// `--emit script-ids` -> script_ids.gen.hpp.
//
// The registry is built by *checking* pinned identities against the two
// committed contracts and emitting only the rows the docs actually carry. The
// artifact therefore never claims a role, a conversion code or a script-facing
// name that its cited doc does not state, and it carries no address, offset,
// slot or callable pointer.

#include "fentanyl/codegen/emit_script_ids.hpp"

#include <algorithm>
#include <cstdio>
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

void Bump(std::map<std::string, std::uint64_t> &counts, std::string_view key) {
  ++counts[std::string(key)];
}

// Selects the loaded text for a doc label. Empty means the file is absent.
const std::string *DocText(const ScriptEvidence &evidence,
                           std::string_view doc) {
  if (doc == kScriptDocScripting) {
    return &evidence.scripting_data;
  }
  if (doc == kScriptDocGameplay) {
    return &evidence.gameplay_core;
  }
  return nullptr;
}

bool IsRoleScope(std::string_view scope) {
  return scope == kScriptScopeBinding || scope == kScriptScopeClassDesc ||
         scope == kScriptScopeObject;
}

bool IsApiScope(std::string_view scope) {
  return scope == kScriptApiAbility || scope == kScriptApiEntry ||
         scope == kScriptApiObject;
}

bool IsVmKind(std::string_view kind) {
  return kind == kScriptVmInterface || kind == kScriptVmClass;
}

} // namespace

ScriptEvidence LoadScriptEvidence(const fs::path &repo_root) {
  ScriptEvidence evidence;
  std::string ignored;
  const fs::path docs = repo_root / "docs" / "ida_contracts";
  if (!ReadTextFileUtf8(docs / "scripting_data.md", evidence.scripting_data,
                        ignored)) {
    evidence.scripting_data.clear();
  }
  if (!ReadTextFileUtf8(docs / "gameplay_core.md", evidence.gameplay_core,
                        ignored)) {
    evidence.gameplay_core.clear();
  }
  return evidence;
}

ScriptIdTables BuildScriptIdTables(const ScriptEvidence &evidence) {
  ScriptIdTables tables;
  tables.scripting_data = !evidence.scripting_data.empty();
  tables.gameplay_core = !evidence.gameplay_core.empty();
  if (!tables.scripting_data) {
    Bump(tables.skips, "script_evidence_scripting_data_missing");
  }
  if (!tables.gameplay_core) {
    Bump(tables.skips, "script_evidence_gameplay_core_missing");
  }

  const auto contains = [](const std::string *text, std::string_view needle) {
    return text != nullptr && !text->empty() &&
           text->find(needle) != std::string::npos;
  };

  // (1) VM identities: an interface name and the script-VM RTTI classes.
  for (const ScriptVmPin &pin : kScriptVmPins) {
    if (!contains(DocText(evidence, pin.doc), pin.name)) {
      Bump(tables.skips, "script_vm_not_in_evidence");
      continue;
    }
    ScriptVmRow row;
    row.kind = std::string(pin.kind);
    row.name = std::string(pin.name);
    row.name_hash = Fnv1a32(pin.name);
    row.evidence = std::string(pin.doc);
    tables.vm.push_back(std::move(row));
  }
  std::sort(tables.vm.begin(), tables.vm.end(),
            [](const ScriptVmRow &lhs, const ScriptVmRow &rhs) {
              return std::tie(lhs.kind, lhs.name) <
                     std::tie(rhs.kind, rhs.name);
            });

  // (2) Binding roles: the doc's own field spellings, hashed by role name.
  for (const ScriptRolePin &pin : kScriptRolePins) {
    if (!contains(DocText(evidence, pin.doc), pin.needle)) {
      Bump(tables.skips, "script_role_not_in_evidence");
      continue;
    }
    ScriptRoleRow row;
    row.scope = std::string(pin.scope);
    row.role = std::string(pin.role);
    row.field = std::string(pin.field);
    row.evidence = std::string(pin.doc);
    row.role_hash = Fnv1a32(pin.role);
    tables.roles.push_back(std::move(row));
  }
  std::sort(tables.roles.begin(), tables.roles.end(),
            [](const ScriptRoleRow &lhs, const ScriptRoleRow &rhs) {
              return std::tie(lhs.scope, lhs.role) <
                     std::tie(rhs.scope, rhs.role);
            });

  // (3) Argument conversion codes: the doc-pinned parameter type tags.
  for (const ScriptParamPin &pin : kScriptParamPins) {
    if (!contains(DocText(evidence, kScriptDocScripting), pin.needle)) {
      Bump(tables.skips, "script_param_not_in_evidence");
      continue;
    }
    ScriptParamRow row;
    row.code = pin.code;
    row.name = std::string(pin.name);
    row.name_hash = Fnv1a32(pin.name);
    row.evidence = std::string(kScriptDocScripting);
    tables.params.push_back(std::move(row));
  }
  std::sort(tables.params.begin(), tables.params.end(),
            [](const ScriptParamRow &lhs, const ScriptParamRow &rhs) {
              return lhs.code < rhs.code;
            });

  // (4) Script-facing names: the verified ability surface and entry names.
  for (const ScriptApiPin &pin : kScriptApiPins) {
    if (!contains(DocText(evidence, pin.doc), pin.needle)) {
      Bump(tables.skips, "script_api_not_in_evidence");
      continue;
    }
    ScriptApiRow row;
    row.scope = std::string(pin.scope);
    row.name = std::string(pin.name);
    row.scope_hash = Fnv1a32(pin.scope);
    row.name_hash = Fnv1a32(pin.name);
    row.evidence = std::string(pin.doc);
    tables.api.push_back(std::move(row));
  }
  std::sort(tables.api.begin(), tables.api.end(),
            [](const ScriptApiRow &lhs, const ScriptApiRow &rhs) {
              return std::tie(lhs.scope, lhs.name) <
                     std::tie(rhs.scope, rhs.name);
            });

  tables.counts["script_vm_identities"] = tables.vm.size();
  tables.counts["script_binding_roles"] = tables.roles.size();
  tables.counts["script_param_codes"] = tables.params.size();
  tables.counts["script_api_names"] = tables.api.size();
  std::uint64_t ability = 0;
  for (const ScriptApiRow &row : tables.api) {
    ability += row.scope == kScriptApiAbility ? 1u : 0u;
  }
  tables.counts["script_api_ability_names"] = ability;
  return tables;
}

bool ScriptIdTablesHaveEvidence(const ScriptIdTables &tables) {
  return !tables.vm.empty() || !tables.roles.empty() ||
         !tables.params.empty() || !tables.api.empty();
}

bool ValidateScriptIdTables(const ScriptIdTables &tables, std::string &error) {
  error.clear();
  if (!ScriptIdTablesHaveEvidence(tables)) {
    error = "script-id registry has no evidence-backed row (no needle found in "
            "docs/ida_contracts/scripting_data.md or gameplay_core.md)";
    return false;
  }
  // Each pinned table must carry rows: a partial registry would silently drop
  // a whole binding surface, so it fails closed instead of rendering.
  if (tables.vm.empty() || tables.roles.empty() || tables.params.empty() ||
      tables.api.empty()) {
    error = "script-id registry: a pinned table is empty (vm=" +
            std::to_string(tables.vm.size()) +
            ", roles=" + std::to_string(tables.roles.size()) +
            ", codes=" + std::to_string(tables.params.size()) +
            ", api=" + std::to_string(tables.api.size()) + ")";
    return false;
  }
  for (std::size_t i = 0; i < tables.vm.size(); ++i) {
    const ScriptVmRow &row = tables.vm[i];
    if (!IsVmKind(row.kind) || row.name.empty()) {
      error = "script vm row " + std::to_string(i) +
              " has an unknown kind or an empty name";
      return false;
    }
    if (row.name_hash != Fnv1a32(row.name)) {
      error = "script vm row " + std::to_string(i) +
              " name_hash is not FNV-1a 32(name)";
      return false;
    }
    if (row.evidence != kScriptDocScripting) {
      error = "script vm row " + std::to_string(i) +
              " cites an unexpected evidence doc";
      return false;
    }
    if (i != 0 && !(std::tie(tables.vm[i - 1].kind, tables.vm[i - 1].name) <
                    std::tie(row.kind, row.name))) {
      error = "script vm rows must be sorted by (kind, name)";
      return false;
    }
  }

  for (std::size_t i = 0; i < tables.roles.size(); ++i) {
    const ScriptRoleRow &row = tables.roles[i];
    if (!IsRoleScope(row.scope) || row.role.empty()) {
      error = "script role row " + std::to_string(i) +
              " has an unknown scope or an empty role";
      return false;
    }
    if (row.role_hash != Fnv1a32(row.role)) {
      error = "script role row " + std::to_string(i) +
              " role_hash is not FNV-1a 32(role)";
      return false;
    }
    if (row.evidence != kScriptDocScripting) {
      error = "script role row " + std::to_string(i) +
              " cites an unexpected evidence doc";
      return false;
    }
    bool pinned = false;
    for (const ScriptRolePin &pin : kScriptRolePins) {
      if (row.scope == pin.scope && row.role == pin.role &&
          row.field == pin.field) {
        pinned = true;
        break;
      }
    }
    if (!pinned) {
      error = "script role row " + std::to_string(i) +
              " is not a pinned (scope, role, field) triple: " + row.scope +
              "/" + row.role;
      return false;
    }
    if (i != 0 &&
        !(std::tie(tables.roles[i - 1].scope, tables.roles[i - 1].role) <
          std::tie(row.scope, row.role))) {
      error = "script role rows must be sorted by (scope, role)";
      return false;
    }
  }

  for (std::size_t i = 0; i < tables.params.size(); ++i) {
    const ScriptParamRow &row = tables.params[i];
    if (row.name.empty()) {
      error = "script param row " + std::to_string(i) + " has an empty name";
      return false;
    }
    if (row.name_hash != Fnv1a32(row.name)) {
      error = "script param row " + std::to_string(i) +
              " name_hash is not FNV-1a 32(name)";
      return false;
    }
    bool pinned = false;
    for (const ScriptParamPin &pin : kScriptParamPins) {
      if (row.code == pin.code && row.name == pin.name) {
        pinned = true;
        break;
      }
    }
    if (!pinned) {
      error = "script param row " + std::to_string(i) +
              " is not a pinned (code, name) pair";
      return false;
    }
    if (i != 0 && !(tables.params[i - 1].code < row.code)) {
      error = "script param codes must be ascending and unique";
      return false;
    }
  }

  for (std::size_t i = 0; i < tables.api.size(); ++i) {
    const ScriptApiRow &row = tables.api[i];
    if (!IsApiScope(row.scope) || row.name.empty()) {
      error = "script api row " + std::to_string(i) +
              " has an unknown scope or an empty name";
      return false;
    }
    if (row.scope_hash != Fnv1a32(row.scope) ||
        row.name_hash != Fnv1a32(row.name)) {
      error = "script api row " + std::to_string(i) +
              " hash is not FNV-1a 32(scope/name)";
      return false;
    }
    bool pinned = false;
    for (const ScriptApiPin &pin : kScriptApiPins) {
      if (row.scope == pin.scope && row.name == pin.name) {
        pinned = true;
        break;
      }
    }
    if (!pinned) {
      error = "script api row " + std::to_string(i) +
              " is not a pinned (scope, name) pair";
      return false;
    }
    if (i != 0 && !(std::tie(tables.api[i - 1].scope, tables.api[i - 1].name) <
                    std::tie(row.scope, row.name))) {
      error = "script api rows must be sorted by (scope, name)";
      return false;
    }
  }
  return true;
}

bool RenderScriptIds(const ScriptIdTables &tables, std::string &out,
                     std::string &error) {
  error.clear();
  out.clear();
  if (!ScriptIdTablesHaveEvidence(tables)) {
    error = "refusing to render an empty script-id registry";
    return false;
  }

  const auto count_of = [&tables](const char *key) -> std::uint64_t {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0ull : it->second;
  };

  Append(out,
         "// Auto-generated by fenv-codegen --emit script-ids (C++20, no "
         "Python).\n"
         "// Do not edit. Registry v1: VScript/Lua binding-surface identity.\n"
         "//\n"
         "// Every row is a name plus its FNV-1a 32 hash and the doc citation "
         "it\n"
         "// came from. Nothing here is callable: no native function "
         "pointer, no\n"
         "// binding-struct field offset, no class-descriptor address and no\n"
         "// virtual-table entry is emitted, and a row is only present when "
         "its\n"
         "// needle exists in the cited file.\n"
         "//\n"
         "// Evidence: docs/ida_contracts/scripting_data.md "
         "(ScriptFunctionBinding_t\n"
         "// roles 2.3, ScriptClassDesc_t/userdata 2.4, m_ArgTypes[] "
         "conversion\n"
         "// codes 2.3, VM RTTI identities 1.1, VScriptManager010 1.1/1.2)\n"
         "// and docs/ida_contracts/gameplay_core.md (verified "
         "script-facing\n"
         "// ability API surface and entry names). Binding entries are not\n"
         "// qword-referenced in the evidence, so no address is claimed for "
         "any\n"
         "// script name here.\n"
         "//\n"
         "// Rows: ");
  Append(out, Decimal(count_of("script_vm_identities")));
  Append(out, " VM identities | ");
  Append(out, Decimal(count_of("script_binding_roles")));
  Append(out, " binding roles | ");
  Append(out, Decimal(count_of("script_param_codes")));
  Append(out, " conversion codes | ");
  Append(out, Decimal(count_of("script_api_names")));
  Append(out, " script names (");
  Append(out, Decimal(count_of("script_api_ability_names")));
  Append(out, " ability-surface)\n// Evidence docs: scripting_data.md=");
  Append(out, tables.scripting_data ? "present" : "absent");
  Append(out, ", gameplay_core.md=");
  Append(out, tables.gameplay_core ? "present" : "absent");
  Append(out, "\n"
              "\n"
              "#pragma once\n"
              "\n"
              "#include <cstddef>\n"
              "#include <cstdint>\n"
              "\n"
              "namespace dota::script {\n"
              "\n"
              "inline constexpr std::uint32_t kScriptIdRegistryVersion = ");
  Append(out, Decimal(kScriptIdRegistryVersion));
  Append(out, "u;\ninline constexpr std::size_t kScriptVmIdentityCount = ");
  Append(out, Decimal(count_of("script_vm_identities")));
  Append(out, "u;\ninline constexpr std::size_t kScriptBindingRoleCount = ");
  Append(out, Decimal(count_of("script_binding_roles")));
  Append(out, "u;\ninline constexpr std::size_t kScriptParamCodeCount = ");
  Append(out, Decimal(count_of("script_param_codes")));
  Append(out, "u;\ninline constexpr std::size_t kScriptApiNameCount = ");
  Append(out, Decimal(count_of("script_api_names")));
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
      "constexpr bool ScriptStrLess(const char* lhs, const char* rhs) "
      "noexcept {\n"
      "    if (lhs == nullptr || rhs == nullptr) {\n"
      "        return lhs != nullptr;\n"
      "    }\n"
      "    std::size_t at = 0;\n"
      "    while (lhs[at] != '\\0' && rhs[at] != '\\0') {\n"
      "        if (lhs[at] != rhs[at]) {\n"
      "            return static_cast<unsigned char>(lhs[at]) <\n"
      "                   static_cast<unsigned char>(rhs[at]);\n"
      "        }\n"
      "        ++at;\n"
      "    }\n"
      "    return lhs[at] == '\\0' && rhs[at] != '\\0';\n"
      "}\n"
      "\n"
      "struct ScriptVmSpec {\n"
      "    const char* kind;      // \"interface\" | \"class\"\n"
      "    const char* name;\n"
      "    std::uint32_t name_hash;\n"
      "    const char* evidence;  // \"scripting_data.md\"\n"
      "};\n"
      "\n"
      "inline constexpr ScriptVmSpec kScriptVmIdentities[] = {\n");
  for (const ScriptVmRow &row : tables.vm) {
    Append(out, "    {");
    AppendCppString(out, row.kind);
    Append(out, ", ");
    AppendCppString(out, row.name);
    Append(out, ", 0x");
    Append(out, Hex8(row.name_hash).substr(2));
    Append(out, "u, ");
    AppendCppString(out, row.evidence);
    Append(out, "},\n");
  }
  Append(out,
         "};\n"
         "\n"
         "// Binding-side role identity. `field` keeps the doc's own spelling "
         "when\n"
         "// the doc names one; offsets are deliberately absent.\n"
         "struct ScriptRoleSpec {\n"
         "    const char* scope;   // function_binding | class_desc | "
         "script_object\n"
         "    const char* role;\n"
         "    const char* field;   // \"\" when the doc names no field\n"
         "    std::uint32_t role_hash;\n"
         "    const char* evidence;\n"
         "};\n"
         "\n"
         "inline constexpr ScriptRoleSpec kScriptBindingRoles[] = {\n");
  for (const ScriptRoleRow &row : tables.roles) {
    Append(out, "    {");
    AppendCppString(out, row.scope);
    Append(out, ", ");
    AppendCppString(out, row.role);
    Append(out, ", ");
    AppendCppString(out, row.field);
    Append(out, ", 0x");
    Append(out, Hex8(row.role_hash).substr(2));
    Append(out, "u, ");
    AppendCppString(out, row.evidence);
    Append(out, "},\n");
  }
  Append(out,
         "};\n"
         "\n"
         "// m_ArgTypes[] conversion tags observed in the binding trampoline. "
         "These\n"
         "// are parameter type codes, not offsets.\n"
         "struct ScriptParamCodeSpec {\n"
         "    std::uint8_t code;\n"
         "    const char* name;\n"
         "    std::uint32_t name_hash;\n"
         "    const char* evidence;\n"
         "};\n"
         "\n"
         "inline constexpr ScriptParamCodeSpec kScriptParamCodes[] = {\n");
  for (const ScriptParamRow &row : tables.params) {
    Append(out, "    {0x");
    Append(out, Hex8(static_cast<std::uint32_t>(row.code)).substr(8));
    Append(out, "u, ");
    AppendCppString(out, row.name);
    Append(out, ", 0x");
    Append(out, Hex8(row.name_hash).substr(2));
    Append(out, "u, ");
    AppendCppString(out, row.evidence);
    Append(out, "},\n");
  }
  Append(out, "};\n"
              "\n"
              "// Script-facing names. Identity only: the evidence states that "
              "binding\n"
              "// entries are not qword-referenced, so no address is claimed.\n"
              "struct ScriptApiSpec {\n"
              "    const char* scope;  // ability | entry | object\n"
              "    const char* name;\n"
              "    std::uint32_t scope_hash;\n"
              "    std::uint32_t name_hash;\n"
              "    const char* evidence;\n"
              "};\n"
              "\n"
              "inline constexpr ScriptApiSpec kScriptApiNames[] = {\n");
  for (const ScriptApiRow &row : tables.api) {
    Append(out, "    {");
    AppendCppString(out, row.scope);
    Append(out, ", ");
    AppendCppString(out, row.name);
    Append(out, ", 0x");
    Append(out, Hex8(row.scope_hash).substr(2));
    Append(out, "u, 0x");
    Append(out, Hex8(row.name_hash).substr(2));
    Append(out, "u, ");
    AppendCppString(out, row.evidence);
    Append(out, "},\n");
  }
  Append(
      out,
      "};\n"
      "\n"
      "constexpr const ScriptVmSpec* FindScriptVmIdentity(\n"
      "    std::uint32_t name_hash) noexcept {\n"
      "    for (const ScriptVmSpec& spec : kScriptVmIdentities) {\n"
      "        if (spec.name_hash == name_hash) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "constexpr const ScriptRoleSpec* FindScriptBindingRole(\n"
      "    std::uint32_t scope_hash, std::uint32_t role_hash) noexcept {\n"
      "    for (const ScriptRoleSpec& spec : kScriptBindingRoles) {\n"
      "        if (Fnv1a32(spec.scope) == scope_hash &&\n"
      "            spec.role_hash == role_hash) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "constexpr const ScriptParamCodeSpec* FindScriptParamCode(\n"
      "    std::uint8_t code) noexcept {\n"
      "    for (const ScriptParamCodeSpec& spec : kScriptParamCodes) {\n"
      "        if (spec.code == code) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "constexpr const ScriptApiSpec* FindScriptApi(\n"
      "    std::uint32_t scope_hash, std::uint32_t name_hash) noexcept {\n"
      "    for (const ScriptApiSpec& spec : kScriptApiNames) {\n"
      "        if (spec.scope_hash == scope_hash &&\n"
      "            spec.name_hash == name_hash) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "constexpr bool ScriptHashesMatchStrings() noexcept {\n"
      "    for (const ScriptVmSpec& spec : kScriptVmIdentities) {\n"
      "        if (spec.name_hash != Fnv1a32(spec.name)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    for (const ScriptRoleSpec& spec : kScriptBindingRoles) {\n"
      "        if (spec.role_hash != Fnv1a32(spec.role)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    for (const ScriptParamCodeSpec& spec : kScriptParamCodes) {\n"
      "        if (spec.name_hash != Fnv1a32(spec.name)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    for (const ScriptApiSpec& spec : kScriptApiNames) {\n"
      "        if (spec.scope_hash != Fnv1a32(spec.scope) ||\n"
      "            spec.name_hash != Fnv1a32(spec.name)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(ScriptHashesMatchStrings(),\n"
      "              \"script ids: hash/string mismatch\");\n"
      "\n"
      "constexpr bool ScriptVmRowsAreSorted() noexcept {\n"
      "    for (std::size_t i = 1; i < kScriptVmIdentityCount; ++i) {\n"
      "        const ScriptVmSpec& prev = kScriptVmIdentities[i - 1];\n"
      "        const ScriptVmSpec& row = kScriptVmIdentities[i];\n"
      "        if (ScriptStrLess(prev.kind, row.kind)) {\n"
      "            continue;\n"
      "        }\n"
      "        if (Fnv1a32(prev.kind) == Fnv1a32(row.kind) &&\n"
      "            ScriptStrLess(prev.name, row.name)) {\n"
      "            continue;\n"
      "        }\n"
      "        return false;\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(ScriptVmRowsAreSorted(),\n"
      "              \"script ids: vm rows must be sorted by (kind, name)\");\n"
      "\n"
      "constexpr bool ScriptRoleRowsAreSorted() noexcept {\n"
      "    for (std::size_t i = 1; i < kScriptBindingRoleCount; ++i) {\n"
      "        const ScriptRoleSpec& prev = kScriptBindingRoles[i - 1];\n"
      "        const ScriptRoleSpec& row = kScriptBindingRoles[i];\n"
      "        if (ScriptStrLess(prev.scope, row.scope)) {\n"
      "            continue;\n"
      "        }\n"
      "        if (Fnv1a32(prev.scope) == Fnv1a32(row.scope) &&\n"
      "            ScriptStrLess(prev.role, row.role)) {\n"
      "            continue;\n"
      "        }\n"
      "        return false;\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(ScriptRoleRowsAreSorted(),\n"
      "              \"script ids: role rows must be sorted by (scope, "
      "role)\");\n"
      "\n"
      "constexpr bool ScriptParamCodesAscend() noexcept {\n"
      "    for (std::size_t i = 1; i < kScriptParamCodeCount; ++i) {\n"
      "        if (kScriptParamCodes[i - 1].code >= kScriptParamCodes[i].code) "
      "{\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(ScriptParamCodesAscend(),\n"
      "              \"script ids: conversion codes must ascend and stay "
      "unique\");\n"
      "\n"
      "constexpr bool ScriptApiRowsAreSorted() noexcept {\n"
      "    for (std::size_t i = 1; i < kScriptApiNameCount; ++i) {\n"
      "        const ScriptApiSpec& prev = kScriptApiNames[i - 1];\n"
      "        const ScriptApiSpec& row = kScriptApiNames[i];\n"
      "        if (ScriptStrLess(prev.scope, row.scope)) {\n"
      "            continue;\n"
      "        }\n"
      "        if (prev.scope_hash == row.scope_hash &&\n"
      "            ScriptStrLess(prev.name, row.name)) {\n"
      "            continue;\n"
      "        }\n"
      "        return false;\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(ScriptApiRowsAreSorted(),\n"
      "              \"script ids: api rows must be sorted by (scope, "
      "name)\");\n"
      "\n"
      "}  // namespace dota::script\n");
  return true;
}

bool WriteScriptIdsArtifact(const ScriptIdTables &tables,
                            const fs::path &out_dir, std::size_t &bytes_written,
                            std::string &error) {
  std::string text;
  if (!RenderScriptIds(tables, text, error)) {
    return false;
  }
  if (!WriteFileBytes(out_dir / kScriptIdsArtifactName, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

const ScriptVmRow *FindScriptVmIdentity(const ScriptIdTables &tables,
                                        std::uint32_t name_hash) noexcept {
  for (const ScriptVmRow &row : tables.vm) {
    if (row.name_hash == name_hash) {
      return &row;
    }
  }
  return nullptr;
}

const ScriptRoleRow *FindScriptBindingRole(const ScriptIdTables &tables,
                                           std::uint32_t scope_hash,
                                           std::uint32_t role_hash) noexcept {
  for (const ScriptRoleRow &row : tables.roles) {
    if (row.role_hash == role_hash && Fnv1a32(row.scope) == scope_hash) {
      return &row;
    }
  }
  return nullptr;
}

const ScriptParamRow *FindScriptParamCode(const ScriptIdTables &tables,
                                          std::uint8_t code) noexcept {
  for (const ScriptParamRow &row : tables.params) {
    if (row.code == code) {
      return &row;
    }
  }
  return nullptr;
}

const ScriptApiRow *FindScriptApi(const ScriptIdTables &tables,
                                  std::uint32_t scope_hash,
                                  std::uint32_t name_hash) noexcept {
  for (const ScriptApiRow &row : tables.api) {
    if (row.scope_hash == scope_hash && row.name_hash == name_hash) {
      return &row;
    }
  }
  return nullptr;
}

} // namespace fentanyl::codegen
