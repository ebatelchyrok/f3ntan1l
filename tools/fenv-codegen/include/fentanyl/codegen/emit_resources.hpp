#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_RESOURCES_HPP
#define FENTANYL_CODEGEN_EMIT_RESOURCES_HPP

// `--emit resources` -> resources.gen.hpp.
//
// Panorama layout paths plus the resource-manifest identities that own them.
// The registry is a string table, exactly like the HUD collector: no RVA, no
// vtable slot, no field offset and no structural parse of any layout file
// appears here.
//
// Inputs (all offline):
//
//   1. VPK / VPK-snapshot `panorama/layout/*` paths (path strings only). The
//      same set the HUD collector consumes, so both registries describe one
//      snapshot.
//   2. The HUD registry rows (`HudTables`): every layout path is cross-
//      referenced against the panel ids by a normalized key (lowercase ASCII
//      alphanumerics of the file stem vs. of the panel name). A layout whose
//      key matches no panel stays unlinked (`panel_id == 0`); nothing is
//      guessed from a name prefix.
//   3. The documented resource-manifest interface identities, pinned as
//      literals with their evidence label and how the object is obtained:
//        * `ResourceSystem013`           -- `create-interface`
//          (interfaces_full.md 8, InterfaceReg node);
//        * `ResourceManifestRegistry001` -- `query-interface-only`
//          (interfaces_full.md 8.1: no InterfaceReg node, reachable through
//          `ResourceSystem013` slot 2 / `this+0x38`);
//        * `ResourceHandleUtils001`      -- `query-interface-only`
//          (same QueryInterface body);
//        * `ResourceCompilerSystem001`   -- `unstated` (listed in the
//          vscript.dll module metadata, scripting_data.md 5.1; no acquisition
//          path was established, so none is claimed).
//      `in_dump` records whether the live DumpIR interface list carries the
//      same name; it is evidence, never a requirement.
//
// The emitter refuses to invent an artifact: no collected `panorama/layout/*`
// path means the caller reports SKIP, even though the manifest pins are known
// from the docs (the same rule the HUD collector applies to panel pins).

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "fentanyl/codegen/emit_hud.hpp"
#include "fentanyl/codegen/ir.hpp"

namespace fentanyl::codegen {

namespace fs = std::filesystem;

inline constexpr char kResourcesArtifactName[] = "resources.gen.hpp";

// `resources.gen.hpp` contract version.
inline constexpr std::uint32_t kResourceRegistryVersion = 1;

// VPK subtree that carries Panorama layout files (shared with the HUD
// collector; the paths are kept verbatim and never parsed).
inline constexpr std::string_view kResourceLayoutPrefix = "panorama/layout/";

// How a pinned resource interface is obtained. The spelling is part of the
// generated contract; it is never inferred per build.
inline constexpr std::string_view kResourceObtainCreateInterface =
    "create-interface";
inline constexpr std::string_view kResourceObtainQueryInterface =
    "query-interface-only";
inline constexpr std::string_view kResourceObtainUnstated = "unstated";

// One documented interface identity plus its evidence and acquisition path.
struct ResourceManifestPin {
  std::string_view name;
  std::string_view obtain;
  std::string_view evidence;
};

// Pinned set: exactly these rows are emitted, in this (already sorted) order.
inline constexpr ResourceManifestPin kResourceManifestPins[] = {
    {"ResourceCompilerSystem001", kResourceObtainUnstated,
     "scripting_data.md 5.1"},
    {"ResourceHandleUtils001", kResourceObtainQueryInterface,
     "interfaces_full.md 8.1"},
    {"ResourceManifestRegistry001", kResourceObtainQueryInterface,
     "interfaces_full.md 8.1"},
    {"ResourceSystem013", kResourceObtainCreateInterface,
     "interfaces_full.md 8"},
};

// One emitted manifest row.
struct ResourceManifestRow {
  std::string name;
  std::uint32_t name_hash = 0; // FNV-1a 32(name)
  std::string obtain;          // one of the kResourceObtain* spellings
  std::string evidence;        // doc citation label, never a build claim
  bool in_dump = false;        // DumpIR interface list carries the same name
};

// One layout row: the VPK path string plus its HUD panel cross-reference.
struct ResourceLayoutRow {
  std::string path;            // VPK path string, never parsed
  std::uint32_t path_hash = 0; // FNV-1a 32(path)
  std::string panel;           // matched HUD panel name, "" when unlinked
  std::uint32_t panel_id =
      0; // HUD panel id (FNV-1a 32(panel)), 0 when unlinked
};

struct ResourceTables {
  std::vector<ResourceManifestRow> manifests; // sorted by name, pinned set
  std::vector<ResourceLayoutRow> layouts;     // sorted by path
  std::map<std::string, std::uint64_t> counts;
  std::map<std::string, std::uint64_t> skips;
  std::string layout_source = "none";    // vpk | cache | none
  std::string interface_source = "none"; // dump_json | manifest_header | none
};

// Lowercase-ASCII-alphanumeric key used for the layout <-> panel cross
// reference. `hud_chat.xml` -> `hudchat`, `HudChat` -> `hudchat`.
std::string ResourcePanelKey(std::string_view text);

// File stem of a layout path (basename without its last extension), used only
// to build the cross-reference key.
std::string ResourceLayoutStem(std::string_view path);

// Builds the registry: pins the documented manifest rows, collects the
// `panorama/layout/*` paths and cross-references each one against `hud`.
// `hud.panels` supplies the ids; a path that matches no panel stays unlinked
// and is counted. Missing inputs become skip counters; nothing is invented.
ResourceTables BuildResourceTables(const DumpIR &ir,
                                   const std::set<std::string> *layout_files,
                                   const HudTables &hud,
                                   const std::string &layout_source);

// True when at least one layout path was collected. The pinned manifest rows
// alone never justify an artifact.
bool ResourceTablesHaveEvidence(const ResourceTables &tables);

// Every invariant the generated header asserts: layout prefix, hash recomputed
// from the string, strict sort order, no duplicate path, panel cross-reference
// limited to real HUD registry rows with `panel_id == FNV-1a 32(panel)` and a
// link justified by the normalized stem/panel key, and the manifest table equal
// to the pinned set with its pinned acquisition path.
bool ValidateResourceTables(const ResourceTables &tables, std::string &error);

bool RenderResources(const ResourceTables &tables, std::string &out,
                     std::string &error);

bool WriteResourcesArtifact(const ResourceTables &tables,
                            const fs::path &out_dir, std::size_t &bytes_written,
                            std::string &error);

// Host mirrors of the generated lookups, used by --self-test.
const ResourceManifestRow *
FindResourceManifest(const ResourceTables &tables,
                     std::uint32_t name_hash) noexcept;
const ResourceLayoutRow *FindResourceLayout(const ResourceTables &tables,
                                            std::uint32_t path_hash) noexcept;
// First layout whose `panel_id` matches; nullptr when the panel owns no layout.
const ResourceLayoutRow *
FindResourceLayoutForPanel(const ResourceTables &tables,
                           std::uint32_t panel_id) noexcept;

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_RESOURCES_HPP
