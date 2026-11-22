#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_SCRIPT_SURFACE_HPP
#define FENTANYL_CODEGEN_EMIT_SCRIPT_SURFACE_HPP

// `--emit script-surface` -> script_surface.gen.hpp.
//
// The script-visible field surface (dota::fields). The alias set is
// data-driven exactly like the reference generator
// (tools/gen_domain_sdk.py::collect_script_surface_aliases):
//
//   1. every schema field name derives a default alias with the same
//      prefix-stripping rules generated entity accessors use
//      (m_flAttackPoint -> AttackPoint); a default alias that is not unique
//      across the dump is dropped;
//   2. the ergonomic/disambiguating overrides in
//      tools/script_surface_aliases.json replace the default for their raw
//      field (an override that names no dump field fails regen);
//   3. only aliases referenced by hand-written sources
//      (`fields::<Alias>` under sdk/include, host/src, plugins and tests,
//      excluding `generated/` trees and the header's own API symbols) are
//      emitted; a referenced alias with no backing schema field fails regen.
//
// A removed/renamed dump field therefore breaks generation instead of silently
// reading 0 at runtime, and the surface cannot drift from the code that
// actually uses it. Documented choice (per the task): live source scan over
// the reference generator's four roots rather than reusing the JSON file as
// the emitted set — the JSON holds overrides only, so treating it as the
// allowlist would drop the derived rows and wrongly emit unreferenced ones.
//
// Resolution input is the normalized DumpIR scalar registry
// (BuildSchemaTables): FieldId identifiers and hashes are FNV-1a 32 of the
// dump spelling. Everything is sorted by alias, so two runs over the same
// dump and the same sources produce identical bytes. Artifacts are written
// under the caller's output directory only; nothing here may touch
// sdk/include.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

#include "fentanyl/codegen/emit_schema.hpp"

namespace fentanyl::codegen {

namespace fs = std::filesystem;

inline constexpr char kScriptSurfaceArtifactName[] = "script_surface.gen.hpp";

// One emitted script-visible alias: `Alias` with the dump spelling `raw_name`
// and the schema FieldId enumerator `ident` (the dump spelling, `_`-suffixed
// on a keyword clash). `hash` is FNV-1a 32 of the dump spelling — the same
// value as FieldTrait<Id>::kHash for that field.
struct ScriptSurfaceEntry {
  std::string alias;
  std::string ident;
  std::string raw_name;
  std::uint32_t hash = 0;
};

struct ScriptSurfaceTables {
  std::vector<ScriptSurfaceEntry> entries; // sorted by alias
  std::map<std::string, std::int64_t> counts; // family -> emitted rows
  std::map<std::string, std::int64_t> skips;  // counter -> occurrences
};

// Raw dump name -> preferred alias, from tools/script_surface_aliases.json.
// `aliases_out` stays empty and `error` explains when the file is missing or
// malformed (fail-closed: regen never proceeds on a guessed table).
struct ScriptSurfaceOverrides {
  std::map<std::string, std::string> aliases; // raw dump name -> alias
  // Document order of the JSON object (Python dict order in the reference).
  // Application order matters: an override frees the derived alias of its raw
  // field before a later override may claim that alias for another field.
  // Iterating `aliases` (std::map, sorted) would break that sequencing.
  std::vector<std::pair<std::string, std::string>> ordered; // (raw, alias)
  bool loaded = false;
  std::string error;
};

ScriptSurfaceOverrides LoadScriptSurfaceOverrides(const fs::path &repo_root);

// Every `fields::<Alias>` reference in hand-written sources (the four scan
// roots, `generated/` trees excluded, header API symbols excluded), sorted.
std::vector<std::string>
ScanScriptSurfaceReferences(const fs::path &repo_root);

// Resolves the surface from the normalized schema tables plus the alias data.
// Returns false (with `error`, non-zero exit at the command level) when the
// inputs are degenerate: no usable dump field, no live reference, an override
// with no backing field, a referenced alias with no backing field, or two
// aliases sharing one schema field.
bool BuildScriptSurfaceTables(const SchemaTables &schema,
                              const ScriptSurfaceOverrides &overrides,
                              const std::vector<std::string> &referenced,
                              ScriptSurfaceTables &tables, std::string &error);

// Renders script_surface.gen.hpp byte-identical to the reference generator's
// text for the same entry set (same banner, same row shapes, LF, one trailing
// newline). False when the tables are empty.
bool RenderScriptSurface(const ScriptSurfaceTables &tables, std::string &out,
                         std::string &error);

// Renders and writes `<out_dir>/script_surface.gen.hpp`. Returns false (with
// `error`) on I/O failure; `bytes_written` receives the artifact size.
bool WriteScriptSurfaceArtifact(const ScriptSurfaceTables &tables,
                                const fs::path &out_dir,
                                std::size_t &bytes_written, std::string &error);

// ---------------------------------------------------------------------------
// Parity against the committed header
// ---------------------------------------------------------------------------

struct ScriptSurfaceParity {
  bool available = false;
  std::string reason;
  std::size_t committed = 0;
  std::size_t emitted = 0;
  std::size_t matched = 0;
  // Rows on one side only. `missing` = committed alias with no emitted
  // counterpart, `extra` = emitted alias absent from the committed header.
  std::size_t missing = 0;
  std::size_t extra = 0;
  // Value mismatches on rows present on both sides (alias -> ident/raw/hash).
  std::size_t mismatched = 0;
  std::vector<std::string> mismatches; // human-readable, capped
};

// Reads sdk/include/dota/generated/script_surface.gen.hpp read-only and
// compares every row. `committed_dir` is the `sdk/include/dota/generated`
// directory.
ScriptSurfaceParity CheckCommittedScriptSurfaceParity(
    const ScriptSurfaceTables &tables, const fs::path &committed_dir);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_SCRIPT_SURFACE_HPP
