#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_HUD_HPP
#define FENTANYL_CODEGEN_EMIT_HUD_HPP

// `--emit hud` -> hud_panels.gen.hpp.
//
// HUD is NOT schema (docs/dota_internals/README.md UI section,
// docs/ida_contracts/interfaces_full.md section 7): there is no per-field
// class layout to dump. The collector combines three offline sources:
//
//   1. RTTI scan: DumpIR class rows whose name starts with `CDOTA_HUD_`.
//      A base of `CPanel2D` is recorded only when the row's own
//      parent/inheritance strings say so; otherwise the base is `unknown`.
//      No vtable index, no RVA, no field offset is ever recorded.
//   2. Panel-id literals: the IDA-verified ids `DotaHud`, `HudChat`,
//      `Minimap`, `scoreboard`. `shop` is UNVERIFIED (absent from the client
//      strings) and is emitted only as an explicitly unverified
//      handle-fallback row, never as a verified panel.
//   3. VPK layout list: `panorama/layout/*` paths collected offline from the
//      VPK tree or an extracted snapshot (path strings only, never parsed
//      into panel semantics).
//
// Binding is by `CreateInterface` name only
// (`PanoramaUIEngine001`, `PanoramaUIClient001`,
// `PanoramaUIEngineInternal`, `PanoramaTextServices001`; the generated
// header carries the names as strings for the host resolver). The
// 150-slot `CUIEngineSource2` table was never enumerated, so find-panel /
// set-text stay STATUS-ONLY: the header exposes identity rows and no call
// slots.
//
// The emitter refuses to invent rows: when the RTTI scan finds no
// `CDOTA_HUD_*` class AND no `panorama/layout/*` path was collected, the
// tables are empty and the caller reports SKIP instead of writing a
// panel-id-only artifact. Output goes to `--out-dir` only; `sdk/include`
// is refused by the command.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "fentanyl/codegen/ir.hpp"

namespace fentanyl::codegen {

namespace fs = std::filesystem;

inline constexpr char kHudArtifactName[] = "hud_panels.gen.hpp";

// `hud_panels.gen.hpp` contract version.
inline constexpr std::uint32_t kHudRegistryVersion = 1;

// RTTI class-name prefix that marks a HUD panel class (client build).
inline constexpr std::string_view kHudClassPrefix = "CDOTA_HUD_";

// Expected direct base for HUD panel classes. Recorded per row only when the
// input row states it; never assumed.
inline constexpr std::string_view kHudPanelBase = "CPanel2D";

// VPK subtree that carries Panorama layout files (path strings only).
inline constexpr std::string_view kHudLayoutPrefix = "panorama/layout/";

// Pinned panel ids from docs/dota_internals/README.md (IDA-verified client
// strings). `shop` is intentionally absent: it never appeared in the client
// strings and stays an UNVERIFIED handle-fallback.
inline constexpr std::string_view kHudVerifiedPanels[] = {
    "DotaHud",
    "HudChat",
    "Minimap",
    "scoreboard",
};
inline constexpr std::string_view kHudUnverifiedPanel = "shop";

// `CreateInterface` names that own Panorama binding. The generated header
// repeats them as plain strings for the host resolver; no vtable slot or
// address is associated with any of them here.
inline constexpr std::string_view kHudBindInterfaces[] = {
    "PanoramaUIEngine001",
    "PanoramaUIClient001",
    "PanoramaUIEngineInternal",
    "PanoramaTextServices001",
};

// One RTTI class row: identity only, no layout.
struct HudClassRow {
  std::string name;
  std::uint32_t name_hash = 0; // FNV-1a 32(name)
  std::string base;            // "CPanel2D" when stated, else "unknown"
  std::string module;          // owning module when known, else ""
};

// One panel-id row. `verified == false` marks the UNVERIFIED handle-fallback
// (`shop`); verified rows are the pinned IDA literals.
struct HudPanelRow {
  std::string name;
  std::uint32_t id = 0;        // FNV-1a 32(name), the dota::Hash32 panel key
  std::uint32_t name_hash = 0; // FNV-1a 32(name), same value as id
  bool verified = false;
};

// One VPK layout path row: the path string and its hash, nothing parsed.
struct HudLayoutRow {
  std::string path;
  std::uint32_t path_hash = 0; // FNV-1a 32(path)
};

struct HudTables {
  // Sorted by name/path; exact duplicates dropped and counted.
  std::vector<HudClassRow> classes;
  std::vector<HudPanelRow> panels; // verified pins + unverified fallback
  std::vector<HudLayoutRow> layouts;
  std::map<std::string, std::uint64_t> counts;
  std::map<std::string, std::uint64_t> skips;
  std::string rtti_source = "none";   // dump_json | manifest_header | none
  std::string layout_source = "none"; // vpk | cache | none
};

// Scans `ir.classes` for the `CDOTA_HUD_` prefix and collects
// `panorama/layout/*` paths from `layout_files`. Panel rows always cover the
// pinned literals (verified) plus the `shop` fallback (unverified). Missing
// inputs become skip counters; nothing is invented.
HudTables BuildHudTables(const DumpIR &ir,
                         const std::set<std::string> *layout_files,
                         const std::string &layout_source);

// True when at least one collected evidence row exists (class or layout).
// Panel-id pins alone never justify an artifact.
bool HudTablesHaveEvidence(const HudTables &tables);

// Every invariant the generated header asserts: non-empty evidence, hashes
// recomputed from the strings, strict sort order, no duplicate rows, pinned
// panel set exactly {verified pins + shop fallback}, shop never verified, no
// row carries an address or slot.
bool ValidateHudTables(const HudTables &tables, std::string &error);

bool RenderHudArtifact(const HudTables &tables, std::string &out,
                       std::string &error);

bool WriteHudArtifact(const HudTables &tables, const fs::path &out_dir,
                      std::size_t &bytes_written, std::string &error);

// Host mirrors of the generated lookups, used by --self-test.
const HudPanelRow *FindHudPanel(const HudTables &tables,
                                std::uint32_t id) noexcept;
const HudClassRow *FindHudClass(const HudTables &tables,
                                std::uint32_t name_hash) noexcept;
const HudLayoutRow *FindHudLayout(const HudTables &tables,
                                  std::uint32_t path_hash) noexcept;

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_HUD_HPP
