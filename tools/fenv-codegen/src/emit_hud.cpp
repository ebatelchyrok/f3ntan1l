// `--emit hud` -> hud_panels.gen.hpp.
//
// The collector only reshapes evidence it was given: DumpIR class rows with
// the `CDOTA_HUD_` prefix, the pinned panel-id literals, and
// `panorama/layout/*` path strings from the VPK tree or snapshot. Identity
// is the project hash (FNV-1a 32) over the engine strings; no RVA, no vtable
// slot, no field offset appears anywhere in the tables or the artifact.

#include "fentanyl/codegen/emit_hud.hpp"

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

bool StartsWith(std::string_view text, std::string_view prefix) noexcept {
  return text.size() >= prefix.size() &&
         text.compare(0, prefix.size(), prefix) == 0;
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

void Bump(std::map<std::string, std::uint64_t> &counts, const char *key) {
  ++counts[key];
}

void Append(std::string &out, std::string_view text) { out.append(text); }

void AppendCppString(std::string &out, const std::string &value) {
  out.push_back('"');
  out += EscapeCppString(value);
  out.push_back('"');
}

// Base attribution: only the row's own parent/inheritance strings count.
// Anything else is "unknown" — never guessed from the class name.
std::string HudBaseOf(const ClassIR &row) {
  if (row.parent == kHudPanelBase) {
    return std::string(kHudPanelBase);
  }
  for (const std::string &base : row.inheritance) {
    if (base == kHudPanelBase) {
      return std::string(kHudPanelBase);
    }
  }
  for (const std::string &base : row.inheritance) {
    if (base == "CPanel2D" || base == "Panel2D") {
      return std::string(kHudPanelBase);
    }
  }
  return "unknown";
}

} // namespace

HudTables BuildHudTables(const DumpIR &ir,
                         const std::set<std::string> *layout_files,
                         const std::string &layout_source) {
  HudTables tables;
  tables.layout_source = layout_source;

  const auto source_it = ir.meta.sources.find("schema");
  tables.rtti_source =
      source_it == ir.meta.sources.end() ? "none" : source_it->second;

  // (1) RTTI scan: CDOTA_HUD_* class rows over the stated base.
  for (const ClassIR &row : ir.classes) {
    if (row.name.empty() || !StartsWith(row.name, kHudClassPrefix)) {
      continue;
    }
    HudClassRow out;
    out.name = row.name;
    out.name_hash = Fnv1a32(std::string_view(row.name));
    out.base = HudBaseOf(row);
    out.module = row.module;
    if (out.base == "unknown") {
      ++tables.skips["hud_class_base_unstated"];
    }
    if (row.module.empty()) {
      ++tables.skips["hud_class_module_unstated"];
    }
    tables.classes.push_back(std::move(out));
  }
  std::sort(tables.classes.begin(), tables.classes.end(),
            [](const HudClassRow &lhs, const HudClassRow &rhs) {
              return std::tie(lhs.name, lhs.base, lhs.module) <
                     std::tie(rhs.name, rhs.base, rhs.module);
            });
  {
    std::vector<HudClassRow> deduped;
    deduped.reserve(tables.classes.size());
    for (const HudClassRow &row : tables.classes) {
      if (!deduped.empty() && deduped.back().name == row.name &&
          deduped.back().base == row.base &&
          deduped.back().module == row.module) {
        ++tables.skips["hud_class_duplicate_rows"];
        continue;
      }
      deduped.push_back(row);
    }
    tables.classes = std::move(deduped);
  }

  // (2) Panel-id literals: verified pins plus the UNVERIFIED shop fallback.
  for (const std::string_view name : kHudVerifiedPanels) {
    HudPanelRow row;
    row.name = std::string(name);
    row.id = Fnv1a32(name);
    row.name_hash = row.id;
    row.verified = true;
    tables.panels.push_back(std::move(row));
  }
  {
    HudPanelRow shop;
    shop.name = std::string(kHudUnverifiedPanel);
    shop.id = Fnv1a32(kHudUnverifiedPanel);
    shop.name_hash = shop.id;
    shop.verified = false;
    tables.panels.push_back(std::move(shop));
  }
  std::sort(tables.panels.begin(), tables.panels.end(),
            [](const HudPanelRow &lhs, const HudPanelRow &rhs) {
              return lhs.name < rhs.name;
            });

  // (3) VPK panorama/layout/* paths: strings only, never parsed. The input
  // is a set, so paths are unique by construction; the sort below only
  // pins the deterministic order.
  if (layout_files != nullptr) {
    for (const std::string &path : *layout_files) {
      if (!StartsWith(path, kHudLayoutPrefix)) {
        ++tables.skips["hud_layout_outside_prefix"];
        continue;
      }
      if (path.size() == kHudLayoutPrefix.size()) {
        ++tables.skips["hud_layout_empty_name"];
        continue;
      }
      HudLayoutRow row;
      row.path = path;
      row.path_hash = Fnv1a32(std::string_view(path));
      tables.layouts.push_back(std::move(row));
    }
  } else {
    ++tables.skips["hud_layout_input_missing"];
  }
  std::sort(tables.layouts.begin(), tables.layouts.end(),
            [](const HudLayoutRow &lhs, const HudLayoutRow &rhs) {
              return lhs.path < rhs.path;
            });

  tables.counts["hud_classes"] = tables.classes.size();
  tables.counts["hud_panels"] = tables.panels.size();
  std::uint64_t verified = 0;
  for (const HudPanelRow &row : tables.panels) {
    verified += row.verified ? 1u : 0u;
  }
  tables.counts["hud_panels_verified"] = verified;
  tables.counts["hud_panels_unverified"] =
      tables.panels.size() - static_cast<std::size_t>(verified);
  tables.counts["hud_layouts"] = tables.layouts.size();
  return tables;
}

bool HudTablesHaveEvidence(const HudTables &tables) {
  return !tables.classes.empty() || !tables.layouts.empty();
}

bool ValidateHudTables(const HudTables &tables, std::string &error) {
  error.clear();
  if (!HudTablesHaveEvidence(tables)) {
    error = "hud registry has no collected evidence (no CDOTA_HUD_* class "
            "and no panorama/layout/* path)";
    return false;
  }
  // A class-less table cannot be emitted: a zero-size C array is not
  // compilable (and std::array would change the header contract), so
  // layouts alone are not sufficient evidence for an artifact.
  if (tables.classes.empty()) {
    error = "hud registry has no CDOTA_HUD_* class (layouts alone cannot "
            "produce a compilable registry)";
    return false;
  }
  // Classes: hash recompute, sort order, no duplicates.
  for (std::size_t i = 0; i < tables.classes.size(); ++i) {
    const HudClassRow &row = tables.classes[i];
    if (row.name.empty() || !StartsWith(row.name, kHudClassPrefix)) {
      error = "hud class row " + std::to_string(i) + " is not CDOTA_HUD_*";
      return false;
    }
    if (row.name_hash != Fnv1a32(std::string_view(row.name))) {
      error = "hud class row " + std::to_string(i) +
              " name_hash is not FNV-1a 32(name)";
      return false;
    }
    if (i != 0) {
      const HudClassRow &prev = tables.classes[i - 1];
      const bool ordered = std::tie(prev.name, prev.base, prev.module) <
                           std::tie(row.name, row.base, row.module);
      if (!ordered) {
        error = "hud class rows must be sorted by (name, base, module)";
        return false;
      }
    }
  }
  // Panels: exact pinned set, shop present but never verified.
  const std::size_t expected_panels =
      sizeof(kHudVerifiedPanels) / sizeof(kHudVerifiedPanels[0]) + 1;
  if (tables.panels.size() != expected_panels) {
    error = "hud panel set must be the pinned literals plus the shop fallback";
    return false;
  }
  bool shop_seen = false;
  for (std::size_t i = 0; i < tables.panels.size(); ++i) {
    const HudPanelRow &row = tables.panels[i];
    if (row.id != Fnv1a32(std::string_view(row.name)) ||
        row.name_hash != row.id) {
      error = "hud panel row " + std::to_string(i) +
              " id/name_hash is not FNV-1a 32(name)";
      return false;
    }
    if (row.name == kHudUnverifiedPanel) {
      shop_seen = true;
      if (row.verified) {
        error = "hud panel 'shop' must stay UNVERIFIED (handle-fallback)";
        return false;
      }
      continue;
    }
    bool pinned = false;
    for (const std::string_view name : kHudVerifiedPanels) {
      if (row.name == name) {
        pinned = true;
        break;
      }
    }
    if (!pinned || !row.verified) {
      error = "hud panel row " + std::to_string(i) +
              " is not a pinned verified literal";
      return false;
    }
    if (i != 0 && !(tables.panels[i - 1].name < row.name)) {
      error = "hud panel rows must be sorted by name";
      return false;
    }
  }
  if (!shop_seen) {
    error = "hud panel set is missing the shop handle-fallback row";
    return false;
  }
  // Layouts: prefix, hash recompute, sort order, no duplicates.
  for (std::size_t i = 0; i < tables.layouts.size(); ++i) {
    const HudLayoutRow &row = tables.layouts[i];
    if (!StartsWith(row.path, kHudLayoutPrefix) ||
        row.path.size() == kHudLayoutPrefix.size()) {
      error = "hud layout row " + std::to_string(i) +
              " is not under panorama/layout/";
      return false;
    }
    if (row.path_hash != Fnv1a32(std::string_view(row.path))) {
      error = "hud layout row " + std::to_string(i) +
              " path_hash is not FNV-1a 32(path)";
      return false;
    }
    if (i != 0 && !(tables.layouts[i - 1].path < row.path)) {
      error = "hud layout rows must be sorted by path";
      return false;
    }
  }
  return true;
}

bool RenderHudArtifact(const HudTables &tables, std::string &out,
                       std::string &error) {
  error.clear();
  out.clear();
  if (!HudTablesHaveEvidence(tables)) {
    error = "refusing to render an empty hud registry";
    return false;
  }
  // Last gate before the artifact: a class-less table would emit a
  // zero-size C array, which does not compile. Layouts alone stay evidence
  // (HaveEvidence) but never produce bytes.
  if (tables.classes.empty()) {
    error = "refusing to render a class-less hud registry (layouts alone "
            "cannot produce a compilable artifact)";
    return false;
  }

  const auto count_of = [&tables](const char *key) -> std::uint64_t {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0ull : it->second;
  };

  Append(out,
         "// Auto-generated by fenv-codegen --emit hud (C++20, no Python).\n"
         "// Do not edit. Registry v1: HUD panel identity (NOT schema).\n"
         "//\n"
         "// HUD is NOT schema (docs/dota_internals/README.md UI section,\n"
         "// docs/ida_contracts/interfaces_full.md section 7). This registry\n"
         "// combines three offline sources and records identity only:\n"
         "//   (1) RTTI scan for CDOTA_HUD_* classes over CPanel2D (DumpIR\n"
         "//       class rows; base recorded only when the row states it);\n"
         "//   (2) pinned panel-id literals (DotaHud/HudChat/Minimap/\n"
         "//       scoreboard VERIFIED; shop UNVERIFIED handle-fallback);\n"
         "//   (3) VPK panorama/layout/* paths (strings only, never parsed).\n"
         "//\n"
         "// Binding is by CreateInterface name only (kPanoramaBindInterfaces\n"
         "// below). No addresses, no table indices and no field offsets\n"
         "// appear here: find-panel / set-text live in the unenumerated\n"
         "// 150-entry CUIEngineSource2 table and stay STATUS-ONLY.\n"
         "//\n"
         "// Rows: ");
  Append(out, Decimal(count_of("hud_classes")));
  Append(out, " classes | ");
  Append(out, Decimal(count_of("hud_panels_verified")));
  Append(out, " verified panels + ");
  Append(out, Decimal(count_of("hud_panels_unverified")));
  Append(out, " unverified fallback | ");
  Append(out, Decimal(count_of("hud_layouts")));
  Append(out, " layouts\n// RTTI source: ");
  Append(out, tables.rtti_source);
  Append(out, "\n// Layout source: ");
  Append(out, tables.layout_source);
  Append(out, "\n"
              "\n"
              "#pragma once\n"
              "\n"
              "#include <cstddef>\n"
              "#include <cstdint>\n"
              "\n"
              "namespace dota::hud {\n"
              "\n"
              "inline constexpr std::uint32_t kHudRegistryVersion = ");
  Append(out, Decimal(kHudRegistryVersion));
  Append(out, "u;\ninline constexpr std::size_t kHudClassCount = ");
  Append(out, Decimal(count_of("hud_classes")));
  Append(out, "u;\ninline constexpr std::size_t kHudPanelCount = ");
  Append(out, Decimal(count_of("hud_panels")));
  Append(out, "u;\ninline constexpr std::size_t kHudLayoutCount = ");
  Append(out, Decimal(count_of("hud_layouts")));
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
      "// CreateInterface owners for Panorama binding. Acquisition only:\n"
      "// `CreateInterface(name)` from panorama.dll; nothing is callable\n"
      "// through this registry.\n"
      "inline constexpr const char* kPanoramaBindInterfaces[] = {\n");
  for (const std::string_view name : kHudBindInterfaces) {
    Append(out, "    ");
    AppendCppString(out, std::string(name));
    Append(out, ",\n");
  }
  Append(
      out,
      "};\n"
      "inline constexpr std::size_t kPanoramaBindInterfaceCount =\n"
      "    sizeof(kPanoramaBindInterfaces) /\n"
      "    sizeof(kPanoramaBindInterfaces[0]);\n"
      "\n"
      "struct HudClassSpec {\n"
      "    const char* name;\n"
      "    std::uint32_t name_hash;\n"
      "    const char* base;  // \"CPanel2D\" when stated, else \"unknown\"\n"
      "    const char* module;\n"
      "};\n"
      "\n"
      "inline constexpr HudClassSpec kHudClasses[] = {\n");
  for (const HudClassRow &row : tables.classes) {
    Append(out, "    {");
    AppendCppString(out, row.name);
    Append(out, ", 0x");
    Append(out, Hex8(row.name_hash).substr(2));
    Append(out, "u, ");
    AppendCppString(out, row.base);
    Append(out, ", ");
    AppendCppString(out, row.module);
    Append(out, "},\n");
  }
  Append(
      out,
      "};\n"
      "\n"
      "struct HudPanelSpec {\n"
      "    const char* name;\n"
      "    std::uint32_t id;  // FNV-1a 32(name), the dota::Hash32 panel key\n"
      "    bool verified;     // false == UNVERIFIED handle-fallback\n"
      "};\n"
      "\n"
      "inline constexpr HudPanelSpec kHudPanels[] = {\n");
  for (const HudPanelRow &row : tables.panels) {
    Append(out, "    {");
    AppendCppString(out, row.name);
    Append(out, ", 0x");
    Append(out, Hex8(row.id).substr(2));
    Append(out, "u, ");
    Append(out, row.verified ? "true" : "false");
    Append(out, "},\n");
  }
  Append(out, "};\n"
              "\n"
              "struct HudLayoutSpec {\n"
              "    const char* path;  // VPK path string, never parsed\n"
              "    std::uint32_t path_hash;\n"
              "};\n"
              "\n"
              "inline constexpr HudLayoutSpec kHudLayouts[] = {\n");
  for (const HudLayoutRow &row : tables.layouts) {
    Append(out, "    {");
    AppendCppString(out, row.path);
    Append(out, ", 0x");
    Append(out, Hex8(row.path_hash).substr(2));
    Append(out, "u},\n");
  }
  Append(
      out,
      "};\n"
      "\n"
      "constexpr const HudClassSpec* FindHudClass(std::uint32_t name_hash) "
      "noexcept {\n"
      "    for (const HudClassSpec& spec : kHudClasses) {\n"
      "        if (spec.name_hash == name_hash) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "constexpr const HudPanelSpec* FindHudPanel(std::uint32_t id) "
      "noexcept {\n"
      "    for (const HudPanelSpec& spec : kHudPanels) {\n"
      "        if (spec.id == id) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "constexpr const HudLayoutSpec* FindHudLayout(std::uint32_t path_hash) "
      "noexcept {\n"
      "    for (const HudLayoutSpec& spec : kHudLayouts) {\n"
      "        if (spec.path_hash == path_hash) {\n"
      "            return &spec;\n"
      "        }\n"
      "    }\n"
      "    return nullptr;\n"
      "}\n"
      "\n"
      "constexpr bool HudIdsAreUnique() noexcept {\n"
      "    for (std::size_t i = 0; i < kHudPanelCount; ++i) {\n"
      "        for (std::size_t j = i + 1; j < kHudPanelCount; ++j) {\n"
      "            if (kHudPanels[i].id == kHudPanels[j].id) {\n"
      "                return false;\n"
      "            }\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(HudIdsAreUnique(), \"hud: duplicated panel id\");\n"
      "\n"
      "constexpr bool HudHashesMatchStrings() noexcept {\n"
      "    for (const HudClassSpec& spec : kHudClasses) {\n"
      "        if (spec.name_hash != Fnv1a32(spec.name)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    for (const HudPanelSpec& spec : kHudPanels) {\n"
      "        if (spec.id != Fnv1a32(spec.name)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    for (const HudLayoutSpec& spec : kHudLayouts) {\n"
      "        if (spec.path_hash != Fnv1a32(spec.path)) {\n"
      "            return false;\n"
      "        }\n"
      "    }\n"
      "    return true;\n"
      "}\n"
      "static_assert(HudHashesMatchStrings(),\n"
      "              \"hud: hash/string mismatch\");\n"
      "\n"
      "}  // namespace dota::hud\n");
  return true;
}

bool WriteHudArtifact(const HudTables &tables, const fs::path &out_dir,
                      std::size_t &bytes_written, std::string &error) {
  std::string text;
  if (!RenderHudArtifact(tables, text, error)) {
    return false;
  }
  if (!WriteFileBytes(out_dir / kHudArtifactName, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

const HudPanelRow *FindHudPanel(const HudTables &tables,
                                std::uint32_t id) noexcept {
  for (const HudPanelRow &row : tables.panels) {
    if (row.id == id) {
      return &row;
    }
  }
  return nullptr;
}

const HudClassRow *FindHudClass(const HudTables &tables,
                                std::uint32_t name_hash) noexcept {
  for (const HudClassRow &row : tables.classes) {
    if (row.name_hash == name_hash) {
      return &row;
    }
  }
  return nullptr;
}

const HudLayoutRow *FindHudLayout(const HudTables &tables,
                                  std::uint32_t path_hash) noexcept {
  for (const HudLayoutRow &row : tables.layouts) {
    if (row.path_hash == path_hash) {
      return &row;
    }
  }
  return nullptr;
}

} // namespace fentanyl::codegen
