// `--emit script-surface` -> script_surface.gen.hpp.
//
// Faithful C++ port of tools/gen_domain_sdk.py::collect_script_surface_aliases
// plus write_script_surface: default-alias derivation, JSON overrides, live
// hand-written source scan and fail-closed resolution against the normalized
// scalar registry.

#include "fentanyl/codegen/emit_script_surface.hpp"

#include <algorithm>
#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "fentanyl/codegen/json_io.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "surface_detail.hpp"

namespace fentanyl::codegen {
namespace {

// The header's own API inside dota::fields: references to these are not
// schema-field aliases (SCRIPT_SURFACE_API_SYMBOLS in the reference).
constexpr std::string_view kApiSymbols[] = {
    "Read",          "TryRead",        "Write",           "FindSurfaceField",
    "IsScriptVisible", "SurfaceFieldInfo", "kSurfaceFields", "kSurfaceFieldCount",
};

bool IsApiSymbol(std::string_view name) {
  for (const std::string_view symbol : kApiSymbols) {
    if (symbol == name) {
      return true;
    }
  }
  return false;
}

// SCRIPT_SURFACE_SCAN_ROOTS in the reference.
constexpr std::string_view kScanRoots[] = {
    "sdk/include",
    "host/src",
    "plugins",
    "tests",
};

constexpr std::string_view kSourceSuffixes[] = {
    ".hpp",
    ".h",
    ".cpp",
    ".inl",
};

bool HasSourceSuffix(const fs::path &path) {
  const std::string suffix = path.extension().generic_string();
  for (const std::string_view wanted : kSourceSuffixes) {
    if (suffix == wanted) {
      return true;
    }
  }
  return false;
}

bool HasGeneratedComponent(const fs::path &path) {
  for (const auto &part : path) {
    if (part == "generated") {
      return true;
    }
  }
  return false;
}

// `fields::([A-Za-z_][A-Za-z0-9_]*)` over ASCII text (errors="ignore"
// semantics: the loaded text is already UTF-8 sanitized).
void CollectFieldRefs(const std::string &text, std::set<std::string> &out) {
  constexpr std::string_view kNeedle = "fields::";
  std::size_t at = 0;
  while (at < text.size()) {
    const std::size_t found = text.find(kNeedle, at);
    if (found == std::string::npos) {
      break;
    }
    std::size_t begin = found + kNeedle.size();
    std::size_t end = begin;
    while (end < text.size()) {
      const char c = text[end];
      const bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                      (c >= '0' && c <= '9') || c == '_';
      if (!ok) {
        break;
      }
      ++end;
    }
    const bool head_ok = begin < end &&
                         ((text[begin] >= 'A' && text[begin] <= 'Z') ||
                          (text[begin] >= 'a' && text[begin] <= 'z') ||
                          text[begin] == '_');
    if (head_ok) {
      out.insert(text.substr(begin, end - begin));
      // A stray `fields::` with no identifier (line break, punctuation) would
      // otherwise rescan the same spot forever.
      at = end;
    } else {
      at = begin;
    }
  }
}

void Bump(std::map<std::string, std::int64_t> &counts, std::string_view key) {
  ++counts[std::string(key)];
}

std::string JoinNames(const std::vector<std::string> &names) {
  std::string out;
  for (std::size_t i = 0; i < names.size(); ++i) {
    if (i != 0) {
      out += ", ";
    }
    out += names[i];
  }
  return out;
}

bool ParseCommittedScriptSurface(const std::string &text,
                                 std::map<std::string, std::string> &alias_ident,
                                 std::map<std::string, std::string> &alias_raw) {
  // `inline constexpr schema::FieldId <Alias> = schema::FieldId::<Ident>;`
  constexpr std::string_view kDecl = "inline constexpr schema::FieldId ";
  constexpr std::string_view kEq = " = schema::FieldId::";
  std::size_t at = 0;
  while (at < text.size()) {
    const std::size_t decl = text.find(kDecl, at);
    if (decl == std::string::npos) {
      break;
    }
    std::size_t alias_begin = decl + kDecl.size();
    std::size_t alias_end = alias_begin;
    while (alias_end < text.size() &&
           surface_detail::IsIdentChar(text[alias_end])) {
      ++alias_end;
    }
    if (alias_end == alias_begin || text.compare(alias_end, kEq.size(), kEq) != 0) {
      at = alias_begin;
      continue;
    }
    const std::string alias = text.substr(alias_begin, alias_end - alias_begin);
    std::size_t ident_begin = alias_end + kEq.size();
    std::size_t ident_end = ident_begin;
    while (ident_end < text.size() &&
           surface_detail::IsIdentChar(text[ident_end])) {
      ++ident_end;
    }
    if (ident_end == ident_begin || text.compare(ident_end, 1, ";") != 0) {
      at = ident_begin;
      continue;
    }
    alias_ident[alias] = text.substr(ident_begin, ident_end - ident_begin);
    at = ident_end + 1;
  }
  // `{schema::FieldTrait<<Alias>>::kHash, <Alias>,
  //   schema::FieldTrait<<Alias>>::kIsEnum, "<raw>"},`
  constexpr std::string_view kRowTrait = "schema::FieldTrait<";
  at = 0;
  while (at < text.size()) {
    const std::size_t row = text.find("{schema::FieldTrait<", at);
    if (row == std::string::npos) {
      break;
    }
    std::size_t alias_begin = row + std::string_view("{schema::FieldTrait<").size();
    std::size_t alias_end = alias_begin;
    while (alias_end < text.size() &&
           surface_detail::IsIdentChar(text[alias_end])) {
      ++alias_end;
    }
    if (alias_end == alias_begin ||
        text.compare(alias_end, 1, ">") != 0) {
      at = alias_begin;
      continue;
    }
    const std::string alias = text.substr(alias_begin, alias_end - alias_begin);
    const std::size_t quote = text.find('"', alias_end);
    if (quote == std::string::npos) {
      at = alias_end;
      continue;
    }
    const std::size_t quote_end = text.find('"', quote + 1);
    if (quote_end == std::string::npos) {
      at = quote + 1;
      continue;
    }
    alias_raw[alias] = text.substr(quote + 1, quote_end - quote - 1);
    at = quote_end + 1;
  }
  (void)kRowTrait;
  return !alias_ident.empty();
}

} // namespace

ScriptSurfaceOverrides LoadScriptSurfaceOverrides(const fs::path &repo_root) {
  ScriptSurfaceOverrides overrides;
  const fs::path path =
      repo_root / "tools" / "script_surface_aliases.json";
  std::string text;
  std::string error;
  if (!ReadTextFileUtf8(path, text, error)) {
    overrides.error = "missing script surface alias data: " + PathForLog(path);
    return overrides;
  }
  // nlohmann::json sorts object keys (std::map), which would destroy the
  // JSON document order the reference generator relies on (Python dict
  // order): `night_vision -> ModifierNightVision` must free the derived
  // `NightVision` alias before `m_iNightTimeVisionRange -> NightVision`
  // claims it. Parse with ordered_json so iteration is document order.
  const nlohmann::ordered_json odoc = nlohmann::ordered_json::parse(
      text.begin(), text.end(), nullptr, false);
  if (odoc.is_discarded() || !odoc.is_object()) {
    overrides.error = PathForLog(path) + ": invalid JSON object";
    return overrides;
  }
  const auto it = odoc.find("aliases");
  if (it == odoc.end() || !it->is_object()) {
    overrides.error =
        PathForLog(path) + ": 'aliases' must be a JSON object";
    return overrides;
  }
  for (const auto &[key, value] : it->items()) {
    if (!value.is_string()) {
      overrides.error =
          PathForLog(path) + ": aliases must map strings to strings";
      return overrides;
    }
    overrides.ordered.emplace_back(key,
                                   value.get_ref<const std::string &>());
    overrides.aliases[key] = value.get_ref<const std::string &>();
  }
  overrides.loaded = true;
  return overrides;
}

std::vector<std::string>
ScanScriptSurfaceReferences(const fs::path &repo_root) {
  std::set<std::string> used;
  for (const std::string_view root_name : kScanRoots) {
    const fs::path root = repo_root / root_name;
    std::error_code error;
    if (!fs::is_directory(root, error) || error) {
      continue;
    }
    std::error_code iter_error;
    fs::recursive_directory_iterator it(root, iter_error);
    const fs::recursive_directory_iterator end;
    while (it != end) {
      const fs::path path = it->path();
      std::error_code entry_error;
      const bool is_file = it->is_regular_file(entry_error);
      if (!entry_error && is_file && HasSourceSuffix(path) &&
          !HasGeneratedComponent(path)) {
        std::string text;
        std::string read_error;
        if (ReadTextFileUtf8(path, text, read_error)) {
          CollectFieldRefs(NormalizeNewlines(text), used);
        }
      }
      it.increment(iter_error);
      if (iter_error) {
        break;
      }
    }
  }
  std::vector<std::string> out;
  for (const std::string &alias : used) {
    if (!IsApiSymbol(alias)) {
      out.push_back(alias);
    }
  }
  return out;
}

bool BuildScriptSurfaceTables(const SchemaTables &schema,
                              const ScriptSurfaceOverrides &overrides,
                              const std::vector<std::string> &referenced,
                              ScriptSurfaceTables &tables, std::string &error) {
  tables = ScriptSurfaceTables();
  error.clear();

  if (!overrides.loaded) {
    error = overrides.error.empty()
                ? "script surface alias data is unavailable"
                : overrides.error;
    return false;
  }

  // Dump fields with a usable identity (the normalized scalar registry).
  std::map<std::string, std::string> ident_by_raw; // raw dump name -> ident
  for (const SchemaScalarField &field : schema.scalars) {
    if (field.name.empty() || field.ident.empty()) {
      continue;
    }
    if (!ident_by_raw.emplace(field.name, field.ident).second) {
      Bump(tables.skips, "script_surface_dump_name_collision");
    }
  }
  if (ident_by_raw.empty()) {
    error = "script surface has no schema fields: no dump or unreadable dump";
    return false;
  }
  if (referenced.empty()) {
    error = "script surface has no live fields::<Alias> reference in "
            "sdk/include, host/src, plugins or tests";
    return false;
  }

  // An override that names no dump field fails regen (a removed/renamed field
  // can never silently read 0 at runtime).
  std::vector<std::string> lost;
  for (const auto &[raw, alias] : overrides.ordered) {
    if (ident_by_raw.find(raw) == ident_by_raw.end()) {
      lost.push_back(raw);
      (void)alias;
    }
  }
  if (!lost.empty()) {
    std::sort(lost.begin(), lost.end());
    error = "tools/script_surface_aliases.json references fields missing "
            "from this dump: " +
            JoinNames(lost);
    return false;
  }

  // Default aliases (unique only), then overrides.
  std::map<std::string, std::vector<std::string>> derived;
  for (const auto &[raw, ident] : ident_by_raw) {
    (void)ident;
    derived[surface_detail::DeriveDefaultAlias(raw)].push_back(raw);
  }
  std::map<std::string, std::string> alias_to_raw;
  for (const auto &[alias, raws] : derived) {
    if (raws.size() == 1) {
      alias_to_raw.emplace(alias, raws.front());
    } else {
      Bump(tables.skips, "script_surface_derived_alias_collision");
    }
  }
  for (const auto &[raw, alias] : overrides.ordered) {
    if (!surface_detail::IsValidIdent(alias)) {
      error = "tools/script_surface_aliases.json: alias is not a C++ "
              "identifier: " +
              alias;
      return false;
    }
    if (IsApiSymbol(alias)) {
      error = "tools/script_surface_aliases.json: alias collides with "
              "generated API: " +
              alias;
      return false;
    }
    const auto occupied = alias_to_raw.find(alias);
    if (occupied != alias_to_raw.end() && occupied->second != raw) {
      error = "tools/script_surface_aliases.json: alias " + alias +
              " already names " + occupied->second;
      return false;
    }
    for (const auto &[derived_alias, raws] : derived) {
      const bool names_raw =
          std::find(raws.begin(), raws.end(), raw) != raws.end();
      if (names_raw) {
        alias_to_raw.erase(derived_alias);
      }
    }
    alias_to_raw[alias] = raw;
  }

  // Only referenced aliases are emitted; an unresolvable reference fails.
  std::set<std::string> used_set(referenced.begin(), referenced.end());
  std::vector<std::string> unresolved;
  for (const std::string &alias : used_set) {
    if (alias_to_raw.find(alias) == alias_to_raw.end()) {
      unresolved.push_back(alias);
    }
  }
  if (!unresolved.empty()) {
    std::sort(unresolved.begin(), unresolved.end());
    error = "script surface aliases have no backing schema field: " +
            JoinNames(unresolved);
    return false;
  }

  std::vector<std::string> ordered(used_set.begin(), used_set.end());
  std::sort(ordered.begin(), ordered.end());
  std::map<std::string, std::string> raw_owner;
  for (const std::string &alias : ordered) {
    const std::string &raw = alias_to_raw[alias];
    const auto owner = raw_owner.find(raw);
    if (owner != raw_owner.end()) {
      error = "script surface aliases share one schema field: " +
              owner->second + " and " + alias + " -> " + raw;
      return false;
    }
    raw_owner.emplace(raw, alias);
    ScriptSurfaceEntry entry;
    entry.alias = alias;
    entry.ident = ident_by_raw[raw];
    entry.raw_name = raw;
    entry.hash = Fnv1a32(raw);
    tables.entries.push_back(std::move(entry));
  }
  if (tables.entries.empty()) {
    error = "script surface resolved to no rows";
    return false;
  }
  tables.counts["script_surface_entries"] = tables.entries.size();
  return true;
}

bool RenderScriptSurface(const ScriptSurfaceTables &tables, std::string &out,
                         std::string &error) {
  error.clear();
  out.clear();
  if (tables.entries.empty()) {
    error = "refusing to render an empty script surface";
    return false;
  }
  for (std::size_t i = 1; i < tables.entries.size(); ++i) {
    if (!(tables.entries[i - 1].alias < tables.entries[i].alias)) {
      error = "script surface entries must be sorted by alias";
      return false;
    }
  }

  out += "#pragma once\n";
  out += "\n";
  out += "// Auto-generated by tools/gen_domain_sdk.py — script-visible schema "
         "fields.\n";
  out += "//\n";
  out += "// The alias set is data-driven: names are derived from the dump "
         "field\n";
  out += "// names with the ergonomic overrides in "
         "tools/script_surface_aliases.json,\n";
  out += "// and only aliases referenced by hand-written sources are emitted. "
         "A\n";
  out += "// dump that drops a referenced field fails regen instead of "
         "silently\n";
  out += "// reading 0 at runtime.\n";
  out += "\n";
  out += "#include \"dota/generated/schema_fields.gen.hpp\"\n";
  out += "#include \"dota/field_traits.hpp\"\n";
  out += "#include <optional>\n";
  out += "\n";
  out += "namespace dota::fields {\n";
  out += "\n";
  for (const ScriptSurfaceEntry &entry : tables.entries) {
    out += "inline constexpr schema::FieldId ";
    out += entry.alias;
    out += " = schema::FieldId::";
    out += entry.ident;
    out += ";\n";
    out += "static_assert(schema::FieldTrait<";
    out += entry.alias;
    out += ">::kKnown);\n";
  }
  out += "\n";
  out += "// ---- compile-time registry "
         "-------------------------------------------\n";
  out += "// Every script-visible alias with its field hash, id, enum flag "
         "and\n";
  out += "// dump spelling. Intended for menus, debug HUDs and tooling that "
         "must\n";
  out += "// enumerate the typed surface without re-hardcoding names.\n";
  out += "struct SurfaceFieldInfo {\n";
  out += "  Hash32 hash;\n";
  out += "  schema::FieldId id;\n";
  out += "  bool is_enum;\n";
  out += "  const char *raw_name;\n";
  out += "};\n";
  out += "\n";
  out += "inline constexpr SurfaceFieldInfo kSurfaceFields[] = {\n";
  for (const ScriptSurfaceEntry &entry : tables.entries) {
    out += "    {schema::FieldTrait<";
    out += entry.alias;
    out += ">::kHash, ";
    out += entry.alias;
    out += ", schema::FieldTrait<";
    out += entry.alias;
    out += ">::kIsEnum, \"";
    out += entry.raw_name;
    out += "\"},\n";
  }
  out += "};\n";
  out += "inline constexpr uint32_t kSurfaceFieldCount =\n";
  out += "    static_cast<uint32_t>(sizeof(kSurfaceFields) / "
         "sizeof(kSurfaceFields[0]));\n";
  out += "\n";
  out += "[[nodiscard]] inline constexpr const SurfaceFieldInfo *\n";
  out += "FindSurfaceField(Hash32 name_hash) noexcept {\n";
  out += "  for (uint32_t i = 0; i < kSurfaceFieldCount; ++i) {\n";
  out += "    if (kSurfaceFields[i].hash == name_hash)\n";
  out += "      return kSurfaceFields + i;\n";
  out += "  }\n";
  out += "  return nullptr;\n";
  out += "}\n";
  out += "\n";
  out += "// True when Id is part of the generated script surface. "
         "Compile-time\n";
  out += "// friendly: usable in static_assert and if constexpr.\n";
  out += "template <schema::FieldId Id>\n";
  out += "[[nodiscard]] inline constexpr bool IsScriptVisible() noexcept {\n";
  out += "  for (uint32_t i = 0; i < kSurfaceFieldCount; ++i) {\n";
  out += "    if (kSurfaceFields[i].id == Id)\n";
  out += "      return true;\n";
  out += "  }\n";
  out += "  return false;\n";
  out += "}\n";
  out += "\n";
  out += "// ---- ergonomic typed accessors "
         "---------------------------------------\n";
  out += "// Compile-time safe: FieldTrait<Id> fixes the return type and "
         "rejects\n";
  out += "// stale ids. ObjectT is normally CEntity/CNPC/CHero or any "
         "CObject.\n";
  out += "\n";
  out += "template <schema::FieldId Id, typename ObjectT>\n";
  out += "[[nodiscard]] inline typename schema::FieldTrait<Id>::ValueType\n";
  out += "Read(const ObjectT &object) noexcept {\n";
  out += "  static_assert(schema::FieldTrait<Id>::kKnown, \"unknown schema "
         "FieldId\");\n";
  out += "  return object.template Read<Id>();\n";
  out += "}\n";
  out += "\n";
  out += "template <schema::FieldId Id, typename ObjectT>\n";
  out += "[[nodiscard]] inline std::optional<typename "
         "schema::FieldTrait<Id>::ValueType>\n";
  out += "TryRead(const ObjectT &object) noexcept {\n";
  out += "  static_assert(schema::FieldTrait<Id>::kKnown, \"unknown schema "
         "FieldId\");\n";
  out += "  return object.template TryRead<Id>();\n";
  out += "}\n";
  out += "\n";
  out += "template <schema::FieldId Id, typename ObjectT>\n";
  out += "[[nodiscard]] inline bool\n";
  out += "Write(const ObjectT &object,\n";
  out += "      const typename schema::FieldTrait<Id>::ValueType &value) "
         "noexcept {\n";
  out += "  static_assert(schema::FieldTrait<Id>::kKnown, \"unknown schema "
         "FieldId\");\n";
  out += "  return object.template WriteClientField<Id>(value);\n";
  out += "}\n";
  out += "\n";
  out += "} // namespace dota::fields\n";
  return true;
}

bool WriteScriptSurfaceArtifact(const ScriptSurfaceTables &tables,
                                const fs::path &out_dir,
                                std::size_t &bytes_written, std::string &error) {
  std::string text;
  if (!RenderScriptSurface(tables, text, error)) {
    return false;
  }
  if (!WriteFileBytes(out_dir / kScriptSurfaceArtifactName, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

ScriptSurfaceParity CheckCommittedScriptSurfaceParity(
    const ScriptSurfaceTables &tables, const fs::path &committed_dir) {
  ScriptSurfaceParity parity;
  std::string text;
  std::string error;
  if (!ReadTextFileUtf8(committed_dir / kScriptSurfaceArtifactName, text,
                        error)) {
    parity.reason = "cannot read " + PathForLog(committed_dir /
                                                 kScriptSurfaceArtifactName) +
                    ": " + error;
    return parity;
  }
  const std::string normalized = NormalizeNewlines(text);
  std::map<std::string, std::string> committed_ident;
  std::map<std::string, std::string> committed_raw;
  if (!ParseCommittedScriptSurface(normalized, committed_ident, committed_raw)) {
    parity.reason = "no script surface rows in the committed header";
    return parity;
  }
  parity.available = true;
  parity.committed = committed_ident.size();
  parity.emitted = tables.entries.size();
  std::map<std::string, const ScriptSurfaceEntry *> emitted_by_alias;
  for (const ScriptSurfaceEntry &entry : tables.entries) {
    emitted_by_alias.emplace(entry.alias, &entry);
  }
  for (const auto &[alias, entry] : emitted_by_alias) {
    const auto ident_it = committed_ident.find(alias);
    const auto raw_it = committed_raw.find(alias);
    if (ident_it == committed_ident.end() ||
        raw_it == committed_raw.end()) {
      ++parity.extra;
      continue;
    }
    const bool ident_ok = ident_it->second == entry->ident;
    const bool raw_ok = raw_it->second == entry->raw_name;
    const bool hash_ok = Fnv1a32(entry->raw_name) == entry->hash;
    if (ident_ok && raw_ok && hash_ok) {
      ++parity.matched;
    } else {
      ++parity.mismatched;
      if (parity.mismatches.size() < 8) {
        parity.mismatches.push_back(
            alias + ": emitted ident=" + entry->ident + " raw=" +
            entry->raw_name + " vs committed ident=" + ident_it->second +
            " raw=" + raw_it->second);
      }
    }
  }
  for (const auto &[alias, ident] : committed_ident) {
    (void)ident;
    if (emitted_by_alias.find(alias) == emitted_by_alias.end()) {
      ++parity.missing;
    }
  }
  return parity;
}

} // namespace fentanyl::codegen
