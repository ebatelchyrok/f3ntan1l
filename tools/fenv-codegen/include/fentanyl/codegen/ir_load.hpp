#pragma once
#ifndef FENTANYL_CODEGEN_IR_LOAD_HPP
#define FENTANYL_CODEGEN_IR_LOAD_HPP

// IR loading with the prototype's source precedence:
//
//   1. `<dump>/_all-modules.json` (dezlock dump v1) or `<dump>/fenv-ir.json`
//      (the project dumper's fenv::DumpIR, format_version validated against
//      fenv/ir.hpp);
//   2. committed `third_party/internal-sdk/_schema_manifest.hpp` (+
//      `_netprops.hpp`/`_globals.hpp`) when no dump exists on the machine;
//   3. VPK-derived tables read from `pak01_dir.vpk` (explicit/env) or an
//      extracted snapshot (`--vpk-cache`, `$FENTANYL_VPK_CACHE`,
//      `source2-dump/vpk`);
//   4. committed generated headers for events/localization when no VPK exists.
//
// Missing inputs are warnings plus skip counters; the loader never raises and
// never invents values.

#include <filesystem>
#include <map>
#include <set>
#include <string>

#include "diag.hpp"
#include "fentanyl/codegen/ir.hpp"

namespace fentanyl::codegen {

namespace fs = std::filesystem;

struct LoadOptions {
  fs::path repo_root; // repository root for implicit discovery
  fs::path dump_dir;  // explicit --dump-dir (empty = discover)
  fs::path vpk_dir;   // explicit --vpk-dir (empty = discover)
  fs::path vpk_cache; // explicit --vpk-cache (empty = discover)
  bool allow_env = true;
};

// Loads, classifies and assembles the IR. Deterministic: no wall-clock,
// locale or unordered-container data influences the result.
DumpIR LoadIr(const LoadOptions &options, DiagSink &diag);

// Raw VPK/VPK-snapshot inputs for the event and localization emitters.
//
// `texts` holds the wanted files (localization, gameplay scripts, per-hero
// files, gameevents), decoded exactly like the IR loader reads them.
// `image_files` holds every `panorama/images/...` path in the tree; the
// localization emitter needs it to verify conventional icon assets against the
// real archive instead of assuming they exist. `layout_files` holds every
// `panorama/layout/...` path; the HUD collector needs the same path-only
// view for the offline layout list. Both are collected regardless of the
// text whitelist.
struct VpkSnapshot {
  std::map<std::string, std::string> texts;
  std::set<std::string> image_files;
  std::set<std::string> layout_files;
  std::string source = "none"; // vpk | cache | none
};

// Resolves the same VPK dir / snapshot the IR loader would use. Never fails:
// missing inputs yield `source == "none"` with empty containers.
VpkSnapshot LoadVpkSnapshot(const LoadOptions &options);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_IR_LOAD_HPP
