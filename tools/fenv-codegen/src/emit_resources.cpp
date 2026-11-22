// `--emit resources` -> resources.gen.hpp.
//
// The collector only reshapes evidence it was given: `panorama/layout/*` path
// strings from the VPK tree or snapshot, the HUD registry's panel ids for the
// cross-reference, and the documented resource-manifest interface identities.
// Identity is the project hash (FNV-1a 32) over those strings; no RVA, no
// vtable slot, no field offset appears anywhere in the tables or the artifact.

#include "fentanyl/codegen/emit_resources.hpp"

#include <algorithm>
#include <cstdio>
#include <map>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>

#include "fentanyl/codegen/emit_domain.hpp" // EscapeCppString
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"

namespace fentanyl::codegen {
namespace {

bool StartsWith(std::string_view text, std::string_view prefix) noexcept {
  return text.size() >= prefix.size() &&
         text.compare(0, prefix.size(), prefix) == 0;
}

bool IsAlnumLower(char c) noexcept {
  return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z');
}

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

bool InterfacePresent(const DumpIR &ir, const std::string &name) {
  for (const ModuleIR &module : ir.modules) {
    for (const std::string &interface_name : module.interfaces) {
      if (interface_name == name) {
        return true;
      }
    }
  }
  return false;
}

// True when `name` is one of the HUD panel literals the registry can carry.
bool IsHudPanelPin(const std::string &name) {
  for (const std::string_view pin : kHudVerifiedPanels) {
    if (name == pin) {
      return true;
    }
  }
  return name == kHudUnverifiedPanel;
}

} // namespace

std::string ResourcePanelKey(std::string_view text) {
  std::string key;
  key.reserve(text.size());
  for (const char c : text) {
    char lower = c;
    if (lower >= 'A' && lower <= 'Z') {
      lower = static_cast<char>(lower - 'A' + 'a');
    }
    if (IsAlnumLower(lower)) {
      key.push_back(lower);
    }
  }
  return key;
}

std::string ResourceLayoutStem(std::string_view path) {
  const std::size_t slash = path.find_last_of('/');
  const std::string_view base =
      slash == std::string_view::npos ? path : path.substr(slash + 1);
  const std::size_t dot = base.find_last_of('.');
  const std::string_view stem =
      dot == std::string_view::npos ? base : base.substr(0, dot);
  return std::string(stem);
}

ResourceTables BuildResourceTables(const DumpIR &ir,
                                   const std::set<std::string> *layout_files,
                                   const HudTables &hud,
                                   const std::string &layout_source) {
  ResourceTables tables;
  tables.layout_source = layout_source;

  const auto interface_it = ir.meta.sources.find("interfaces");
  tables.interface_source =
      interface_it == ir.meta.sources.end() ? "none" : interface_it->second;

  // (1) Pinned manifest identities. The rows are the documented literals; the
  // only per-build input is whether the live DumpIR interface list carries the
  // same name.
  for (const ResourceManifestPin &pin : kResourceManifestPins) {
    ResourceManifestRow row;
    row.name = std::string(pin.name);
    row.name_hash = Fnv1a32(pin.name);
    row.obtain = std::string(pin.obtain);
    row.evidence = std::string(pin.evidence);
    row.in_dump = InterfacePresent(ir, row.name);
    tables.manifests.push_back(std::move(row));
  }
  std::sort(tables.manifests.begin(), tables.manifests.end(),
            [](const ResourceManifestRow &lhs, const ResourceManifestRow &rhs) {
              return lhs.name < rhs.name;
            });

  // (2) HUD panel cross-reference keys. A key that maps to two different
  // panels is ambiguous and links nothing.
  std::map<std::string, std::size_t> panel_by_key;
  std::set<std::string> ambiguous_keys;
  for (std::size_t index = 0; index < hud.panels.size(); ++index) {
    const std::string key = ResourcePanelKey(hud.panels[index].name);
    if (key.empty()) {
      continue;
    }
    const auto inserted = panel_by_key.emplace(key, index);
    if (!inserted.second &&
        hud.panels[inserted.first->second].name != hud.panels[index].name) {
      ambiguous_keys.insert(key);
    }
  }
  for (const std::string &key : ambiguous_keys) {
    panel_by_key.erase(key);
    ++tables.skips["resources_panel_key_ambiguous"];
  }

  // (3) Layout paths: strings only, never parsed.
  if (layout_files != nullptr) {
    for (const std::string &path : *layout_files) {
      if (!StartsWith(path, kResourceLayoutPrefix)) {
        ++tables.skips["resources_layout_outside_prefix"];
        continue;
      }
      if (path.size() == kResourceLayoutPrefix.size()) {
        ++tables.skips["resources_layout_empty_name"];
        continue;
      }
      ResourceLayoutRow row;
      row.path = path;
      row.path_hash = Fnv1a32(std::string_view(path));
      const auto match =
          panel_by_key.find(ResourcePanelKey(ResourceLayoutStem(path)));
      if (match != panel_by_key.end()) {
        row.panel = hud.panels[match->second].name;
        row.panel_id = hud.panels[match->second].id;
      } else {
        ++tables.skips["resources_layout_panel_unmatched"];
      }
      tables.layouts.push_back(std::move(row));
    }
  } else {
    ++tables.skips["resources_layout_input_missing"];
  }
  std::sort(tables.layouts.begin(), tables.layouts.end(),
            [](const ResourceLayoutRow &lhs, const ResourceLayoutRow &rhs) {
              return std::tie(lhs.path, lhs.panel, lhs.panel_id) <
                     std::tie(rhs.path, rhs.panel, rhs.panel_id);
            });
  {
    std::vector<ResourceLayoutRow> deduped;
    deduped.reserve(tables.layouts.size());
    for (const ResourceLayoutRow &row : tables.layouts) {
      if (!deduped.empty() && deduped.back().path == row.path) {
        ++tables.skips["resources_layout_duplicate_rows"];
        continue;
      }
      deduped.push_back(row);
    }
    tables.layouts = std::move(deduped);
  }

  tables.counts["resources_manifests"] = tables.manifests.size();
  tables.counts["resources_layouts"] = tables.layouts.size();
  std::uint64_t linked = 0;
  for (const ResourceLayoutRow &row : tables.layouts) {
    linked += row.panel_id == 0 ? 0u : 1u;
  }
  tables.counts["resources_layouts_panel_linked"] = linked;
  std::uint64_t in_dump = 0;
  for (const ResourceManifestRow &row : tables.manifests) {
    in_dump += row.in_dump ? 1u : 0u;
  }
  tables.counts["resources_manifests_in_dump"] = in_dump;
  return tables;
}

bool ResourceTablesHaveEvidence(const ResourceTables &tables) {
  return !tables.layouts.empty();
}

bool ValidateResourceTables(const ResourceTables &tables, std::string &error) {
  error.clear();
  if (!ResourceTablesHaveEvidence(tables)) {
    error = "resource registry has no collected evidence (no "
            "panorama/layout/* path)";
    return false;
  }
  // Layouts: prefix, hash recompute, sort order, uniqueness, cross-reference
  // integrity.
  for (std::size_t i = 0; i < tables.layouts.size(); ++i) {
    const ResourceLayoutRow &row = tables.layouts[i];
    if (!StartsWith(row.path, kResourceLayoutPrefix) ||
        row.path.size() == kResourceLayoutPrefix.size()) {
      error = "resource layout row " + std::to_string(i) +
              " is not under panorama/layout/";
      return false;
    }
    if (row.path_hash != Fnv1a32(std::string_view(row.path))) {
      error = "resource layout row " + std::to_string(i) +
              " path_hash is not FNV-1a 32(path)";
      return false;
    }
    if (row.panel.empty() != (row.panel_id == 0)) {
      error = "resource layout row " + std::to_string(i) +
              " panel/panel_id must be both set or both empty";
      return false;
    }
    if (!row.panel.empty()) {
      if (row.panel_id != Fnv1a32(std::string_view(row.panel))) {
        error = "resource layout row " + std::to_string(i) +
                " panel_id is not FNV-1a 32(panel)";
        return false;
      }
      if (!IsHudPanelPin(row.panel)) {
        error = "resource layout row " + std::to_string(i) +
                " cross-references a panel the HUD registry cannot carry: " +
                row.panel;
        return false;
      }
      if (ResourcePanelKey(ResourceLayoutStem(row.path)) !=
          ResourcePanelKey(row.panel)) {
        error = "resource layout row " + std::to_string(i) +
                " panel link is not justified by the normalized key of '" +
                ResourceLayoutStem(row.path) + "'";
        return false;
      }
    }
    if (i != 0) {
      const ResourceLayoutRow &prev = tables.layouts[i - 1];
      if (!(std::tie(prev.path, prev.panel, prev.panel_id) <
            std::tie(row.path, row.panel, row.panel_id))) {
        error = "resource layout rows must be sorted by (path, panel, "
                "panel_id)";
        return false;
      }
    }
  }
  // Manifests: exactly the pinned set, pinned acquisition spelling, hash
  // recomputed.
  const std::size_t expected_manifests =
      sizeof(kResourceManifestPins) / sizeof(kResourceManifestPins[0]);
  if (tables.manifests.size() != expected_manifests) {
    error = "resource manifest set must be exactly the pinned literals";
    return false;
  }
  for (std::size_t i = 0; i < tables.manifests.size(); ++i) {
    const ResourceManifestRow &row = tables.manifests[i];
    const ResourceManifestPin *pin = nullptr;
    for (const ResourceManifestPin &candidate : kResourceManifestPins) {
      if (row.name == candidate.name) {
        pin = &candidate;
        break;
      }
    }
    if (pin == nullptr) {
      error = "resource manifest row " + std::to_string(i) +
              " is not a pinned literal: " + row.name;
      return false;
    }
    if (row.obtain != pin->obtain || row.evidence != pin->evidence) {
      error = "resource manifest row " + std::to_string(i) +
              " drifted from its pinned acquisition/evidence";
      return false;
    }
    if (row.name_hash != Fnv1a32(row.name)) {
      error = "resource manifest row " + std::to_string(i) +
              " name_hash is not FNV-1a 32(name)";
      return false;
    }
    if (i != 0 && !(tables.manifests[i - 1].name < row.name)) {
      error = "resource manifest rows must be sorted by name";
      return false;
    }
  }
  return true;
}

bool RenderResources(const ResourceTables &tables, std::string &out,
                     std::string &error) {
  error.clear();
  out.clear();
  if (!ResourceTablesHaveEvidence(tables)) {
    error = "refusing to render an empty resource registry";
    return false;
  }

  const auto count_of = [&tables](const char *key) -> std::uint64_t {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0ull : it->second;
  };

  Append(out,
         "// Auto-generated by fenv-codegen --emit resources (C++20, no "
         "Python).\n"
         "// Do not edit. Registry v1: Panorama layout paths and the resource\n"
         "// manifest identities that own them (NOT schema).\n"
         "//\n"
         "// Layout rows are VPK `panorama/layout/*` path strings, kept "
         "verbatim and\n"
         "// never parsed. `panel`/`panel_id` are a cross-reference into the\n"
         "// dota::hud registry (hud_panels.gen.hpp): the match key is the\n"
         "// lowercase-alphanumeric file stem against the lowercase-"
         "alphanumeric\n"
         "// panel name. A layout that matches no panel keeps panel == \"\" "
         "and\n"
         "// panel_id == 0; nothing is guessed from a name prefix.\n"
         "//\n"
         "// Manifest rows are documented interface literals with their "
         "evidence\n"
         "// label and how the object is obtained. `in_dump` records whether "
         "the\n"
         "// live DumpIR interface list carried the same name; it is "
         "evidence,\n"
         "// not a requirement. No address, table index or field offset of "
         "any\n"
         "// resource object appears here.\n"
         "//\n"
         "// Rows: ");
  Append(out, Decimal(count_of("resources_manifests")));
  Append(out, " manifest identities (");
  Append(out, Decimal(count_of("resources_manifests_in_dump")));
  Append(out, " also in the dump) | ");
  Append(out, Decimal(count_of("resources_layouts")));
  Append(out, " layouts (");
  Append(out, Decimal(count_of("resources_layouts_panel_linked")));
  Append(out, " panel-linked)\n// Layout source: ");
  Append(out, tables.layout_source);
  Append(out, "\n// Interface source: ");
  Append(out, tables.interface_source);
  Append(out, "\n"
              "\n"
              "#pragma once\n"
              "\n"
              "#include <cstddef>\n"
              "#include <cstdint>\n"
              "\n"
              "namespace dota::resources {\n"
              "\n"
              "inline constexpr std::uint32_t kResourceRegistryVersion = ");
  Append(out, Decimal(kResourceRegistryVersion));
  Append(out, "u;\ninline constexpr std::size_t kResourceManifestCount = ");
  Append(out, Decimal(count_of("resources_manifests")));
  Append(out, "u;\ninline constexpr std::size_t kResourceLayoutCount = ");
  Append(out, Decimal(count_of("resources_layouts")));
  Append(out, "u;\ninline constexpr std::size_t kResourcePanelLinkedCount = ");
  Append(out, Decimal(count_of("resources_layouts_panel_linked")));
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
      "constexpr bool ResourceStrLess(const char* lhs, const char* rhs) "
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
      "struct ResourceManifestSpec {\n"
      "    const char* name;\n"
      "    std::uint32_t name_hash;\n"
      "    const char* obtain;    // \"create-interface\" | "
      "\"query-interface-only\" | \"unstated\"\n"
      "    const char* evidence;  // doc citation label\n"
      "    bool in_dump;          // same name present in the live DumpIR "
      "interfaces\n"
      "};\n"
      "\n"
      "inline constexpr ResourceManifestSpec kResourceManifests[] = {\n");
  for (const ResourceManifestRow &row : tables.manifests) {
    Append(out, "    {");
    AppendCppString(out, row.name);
    Append(out, ", 0x");
    Append(out, Hex8(row.name_hash).substr(2));
    Append(out, "u, ");
    AppendCppString(out, row.obtain);
    Append(out, ", ");
    AppendCppString(out, row.evidence);
    Append(out, ", ");
    Append(out, row.in_dump ? "true" : "false");
    Append(out, "},\n");
  }
  Append(out, "};\n"
              "\n"
              "struct ResourceLayoutSpec {\n"
              "    const char* path;       // VPK path string, never parsed\n"
              "    std::uint32_t path_hash;\n"
              "    const char* panel;      // HUD panel name, \"\" when "
              "unlinked\n"
              "    std::uint32_t panel_id; // HUD panel id, 0 when unlinked\n"
              "};\n"
              "\n"
              "inline constexpr ResourceLayoutSpec kResourceLayouts[] = {\n");
  for (const ResourceLayoutRow &row : tables.layouts) {
    Append(out, "    {");
    AppendCppString(out, row.path);
    Append(out, ", 0x");
    Append(out, Hex8(row.path_hash).substr(2));
    Append(out, "u, ");
    AppendCppString(out, row.panel);
    Append(out, ", 0x");
    Append(out, Hex8(row.panel_id).substr(2));
    Append(out, "u},\n");
  }
  Append(
      out,
      "};\n"
      "\n"
      "constexpr const ResourceManifestSpec* FindResourceManifest(\n"
      "    std::uint32_t name_hash) noexcept {\n"
      "    for (const ResourceManifestSpec& spec : kResourceManifests) {\n"
      "        if (spec.name_hash == name_hash) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "constexpr const ResourceLayoutSpec* FindResourceLayout(\n"
      "    std::uint32_t path_hash) noexcept {\n"
      "    for (const ResourceLayoutSpec& spec : kResourceLayouts) {\n"
      "        if (spec.path_hash == path_hash) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "// First layout owned by a HUD panel id; nullptr when no layout links "
      "it.\n"
      "constexpr const ResourceLayoutSpec* FindResourceLayoutForPanel(\n"
      "    std::uint32_t panel_id) noexcept {\n"
      "    if (panel_id == 0u) {\n"
      "        return nullptr;\n"
      "    }\n"
      "    for (const ResourceLayoutSpec& spec : kResourceLayouts) {\n"
      "        if (spec.panel_id == panel_id) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "constexpr bool ResourceHashesMatchStrings() noexcept {\n"
      "    for (const ResourceManifestSpec& spec : kResourceManifests) {\n"
      "        if (spec.name_hash != Fnv1a32(spec.name)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    for (const ResourceLayoutSpec& spec : kResourceLayouts) {\n"
      "        if (spec.path_hash != Fnv1a32(spec.path)) {\n"
      "            return false;\n"
      "        }\n"
      "        const bool unlinked = spec.panel[0] == '\\0';\n"
      "        if (unlinked != (spec.panel_id == 0u)) {\n"
      "            return false;\n"
      "        }\n"
      "        if (!unlinked && spec.panel_id != Fnv1a32(spec.panel)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(ResourceHashesMatchStrings(),\n"
      "              \"resources: hash/string mismatch\");\n"
      "\n"
      "constexpr bool ResourceLayoutsAreSorted() noexcept {\n"
      "    for (std::size_t i = 1; i < kResourceLayoutCount; ++i) {\n"
      "        if (!ResourceStrLess(kResourceLayouts[i - 1].path,\n"
      "                             kResourceLayouts[i].path)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(ResourceLayoutsAreSorted(),\n"
      "              \"resources: layout rows must be sorted by path\");\n"
      "\n"
      "constexpr bool ResourceManifestsAreSorted() noexcept {\n"
      "    for (std::size_t i = 1; i < kResourceManifestCount; ++i) {\n"
      "        if (!ResourceStrLess(kResourceManifests[i - 1].name,\n"
      "                             kResourceManifests[i].name)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(ResourceManifestsAreSorted(),\n"
      "              \"resources: manifest rows must be sorted by name\");\n"
      "\n"
      "}  // namespace dota::resources\n");
  return true;
}

bool WriteResourcesArtifact(const ResourceTables &tables,
                            const fs::path &out_dir, std::size_t &bytes_written,
                            std::string &error) {
  std::string text;
  if (!RenderResources(tables, text, error)) {
    return false;
  }
  if (!WriteFileBytes(out_dir / kResourcesArtifactName, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

const ResourceManifestRow *
FindResourceManifest(const ResourceTables &tables,
                     std::uint32_t name_hash) noexcept {
  for (const ResourceManifestRow &row : tables.manifests) {
    if (row.name_hash == name_hash) {
      return &row;
    }
  }
  return nullptr;
}

const ResourceLayoutRow *FindResourceLayout(const ResourceTables &tables,
                                            std::uint32_t path_hash) noexcept {
  for (const ResourceLayoutRow &row : tables.layouts) {
    if (row.path_hash == path_hash) {
      return &row;
    }
  }
  return nullptr;
}

const ResourceLayoutRow *
FindResourceLayoutForPanel(const ResourceTables &tables,
                           std::uint32_t panel_id) noexcept {
  if (panel_id == 0) {
    return nullptr;
  }
  for (const ResourceLayoutRow &row : tables.layouts) {
    if (row.panel_id == panel_id) {
      return &row;
    }
  }
  return nullptr;
}

} // namespace fentanyl::codegen
