#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_LOC_HPP
#define FENTANYL_CODEGEN_EMIT_LOC_HPP

// Localization token-index emitter (loc_tokens.gen.hpp).
//
// The SDK table is not the host localization table: it maps a domain id
// (ItemId/HeroId/AbilityId, i.e. the FNV-1a 32 of the internal script name) to
// the hash of the token that resolves its display name / description, plus the
// hash of the resolved icon path. Rules mirror tools/gen_localization.py:
//
//   * internals come from scripts/npc/items.txt, npc_abilities.txt,
//     npc_heroes.txt and per-hero files (`AbilityDefinitions`);
//   * a name/description row is emitted only when one of the category-specific
//     token candidates exists in the localization files;
//   * an icon row is emitted from the first explicit icon field of the script
//     entry, else from a conventional panorama asset verified to exist in the
//     VPK tree, else from a hero `Model` fallback; nothing is invented;
//   * rows are sorted by (kind, internal hash),
//   `Kind::{Name,Description,Icon}`.
//
// The committed loc_tokens.gen.hpp is the fallback source when no VPK/VPK
// snapshot is available; its rows already carry (token, internal, kind).
//
// Everything is rendered from in-memory tables with an explicit sort, so two
// runs over the same inputs produce identical bytes. Artifacts are written
// under the caller's output directory only; nothing here may touch sdk/include.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <vector>

#include "fentanyl/codegen/ir.hpp"
#include "fentanyl/codegen/ir_load.hpp"

namespace fentanyl::codegen {

enum class LocKind : std::uint8_t {
  Name = 0,
  Description = 1,
  Icon = 2,
};

const char *ToString(LocKind kind) noexcept;

struct LocRow {
  std::uint32_t token = 0;         // loc token hash (Name/Description) or icon
  std::uint32_t internal_hash = 0; // FNV-1a 32 of the internal script name
  std::uint8_t kind = 0;           // LocKind as stored in the SDK table
};

struct LocTable {
  std::vector<LocRow> rows; // sorted by (kind, internal_hash)
  std::string source;       // vpk | cache | loc_header | none
  // Set when the snapshot carried the localization/script inputs and the table
  // was rebuilt from them; false when the rows come from the committed header.
  bool rebuilt = false;
  std::map<std::string, std::int64_t> counts;
  std::map<std::string, std::int64_t> skips;
};

// Builds the table from `snapshot` when it carries localization text (the
// reference generator's own precondition), otherwise from the DumpIR rows
// (which the loader reads from the committed header when no VPK exists).
LocTable BuildLocTable(const DumpIR &ir, const VpkSnapshot *snapshot);

bool RenderLoc(const LocTable &table, std::string &out, std::string &error);

bool WriteLocArtifact(const LocTable &table,
                      const std::filesystem::path &out_dir,
                      std::size_t &bytes_written, std::string &error);

// ---------------------------------------------------------------------------
// Parity against the committed header
// ---------------------------------------------------------------------------

struct LocParity {
  bool available = false;
  std::string reason;
  std::size_t committed_rows = 0;
  std::size_t emitted_rows = 0;
  std::size_t compared_rows = 0;
  std::size_t matched_rows = 0;
  // Rows present in one table only (reported as token/internal/kind).
  std::size_t missing_rows = 0;
  std::size_t extra_rows = 0;
  // Code-line comparison (comment and blank lines ignored).
  std::size_t compared_lines = 0;
  std::size_t mismatched_lines = 0;
  std::vector<std::string> mismatches; // human-readable, capped
};

// Reads sdk/include/dota/generated/loc_tokens.gen.hpp read-only and compares
// every (token, internal hash, kind) row plus the code lines.
LocParity CheckCommittedLocParity(const LocTable &table,
                                  const std::filesystem::path &committed_dir);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_LOC_HPP
