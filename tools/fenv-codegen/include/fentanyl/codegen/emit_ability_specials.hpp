#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_ABILITY_SPECIALS_HPP
#define FENTANYL_CODEGEN_EMIT_ABILITY_SPECIALS_HPP

// `--emit ability-specials` / `--emit special-kinds`.
//
// Port of two reference artifacts that live next to the domain emitters:
//
//   * `ability-specials` -> ability_specials.gen.hpp: the VPK AbilityValues
//     table (tools/gen_domain_sdk.py:write_ability_specials_header). Inputs are
//     the VPK gameplay scripts the IR loader already reads: `items.txt`,
//     `npc_abilities.txt`, the per-hero files and the monolithic
//     `npc_heroes.txt`. One row per (ability, key) with the per-level base run
//     plus the talent / scepter / shard delta runs resolved to additive
//     offsets against one shared float pool. Rows are sorted by
//     (ability_hash, key_hash) so the host binary-searches with no runtime
//     string.
//
//   * `special-kinds` -> special_kinds.gen.hpp: the SpecialKey value-type table
//     (tools/gen_domain_sdk.py:write_special_kinds_header). One sorted
//     (hash, SpecialValueKind) row per distinct SpecialKey hash. The type is
//     the canonical pin (CANONICAL_SPECIAL_TYPE_BY_STR), else the pin already
//     published by a previously generated header, else the naming heuristic.
//     The previous header is an explicit input, exactly like the reference:
//     `load_prev_special_kinds()` reads `<out_dir>/special_kinds.gen.hpp` so a
//     deliberate type survives a heuristic change.
//
// Neither writer may touch sdk/include: artifacts go to the caller's --out-dir.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "fentanyl/codegen/emit_domain.hpp"
#include "fentanyl/codegen/ir_load.hpp"

namespace fentanyl::codegen {

namespace fs = std::filesystem;

// ---------------------------------------------------------------------------
// AbilityValues table
// ---------------------------------------------------------------------------

// Span into the shared pool; `count == 0` means the run is absent.
struct AbilitySpecialPoolSpan {
  std::uint32_t offset = 0;
  std::uint16_t count = 0;
};

struct AbilitySpecialTableRow {
  std::uint32_t ability_hash = 0;
  std::uint32_t key_hash = 0;
  std::uint32_t talent_hash = 0; // 0 = no talent-gated delta
  AbilitySpecialPoolSpan base;
  AbilitySpecialPoolSpan talent;
  AbilitySpecialPoolSpan scepter;
  AbilitySpecialPoolSpan shard;
};

struct AbilitySpecialTables {
  // Doubles, not floats: the reference prints `repr()` of the Python float, so
  // the literal text carries the double value (e.g. 1.7999999999999998f) even
  // though the SDK pool element is a float.
  std::vector<double> pool;
  std::vector<AbilitySpecialTableRow> rows; // sorted (ability_hash, key_hash)
  std::size_t abilities = 0;                // blocks carrying AbilityValues
  std::size_t talent_rows = 0;
  std::size_t scepter_rows = 0;
  std::size_t shard_rows = 0;
  std::size_t skipped_dynamic = 0;   // runtime expression / non-numeric value
  std::size_t skipped_ambiguous = 0; // conflicting special_bonus_* delta runs
  std::size_t unparsable_blocks = 0; // AbilityValues that are not blocks
  std::string source = "none";       // vpk | cache | none
  std::map<std::string, std::int64_t> skips;
};

// Builds the table from the VPK / VPK-snapshot gameplay scripts. Deterministic:
// ability names are visited in sorted order and rows end up sorted by
// (ability_hash, key_hash), so input file order never influences the pool.
AbilitySpecialTables BuildAbilitySpecialTables(const VpkSnapshot &snapshot);

bool RenderAbilitySpecialsArtifact(const AbilitySpecialTables &tables,
                                   std::string &out, std::string &error);
bool WriteAbilitySpecialsArtifact(const AbilitySpecialTables &tables,
                                  const fs::path &out_dir,
                                  std::size_t &bytes_written,
                                  std::string &error);

// ---------------------------------------------------------------------------
// SpecialKey value-type table
// ---------------------------------------------------------------------------

// One `{0xHASHu, SpecialValueKind::KIND}` row; `kind` keeps the member
// spelling ("Float", "Bool", "Duration", "Distance", "Damage", "Mana",
// "Health").
struct SpecialKindTableRow {
  std::uint32_t hash = 0;
  std::string kind;
};

// Parses the rows of a previously generated special_kinds.gen.hpp
// (hash -> SpecialValueKind member). Returns the number of rows read.
std::size_t ParseSpecialKindPins(std::string_view text,
                                 std::map<std::uint32_t, std::string> &out);

// One row per distinct SpecialKey hash, sorted by hash. Mirrors
// `write_special_kinds_header`: canonical pin, then `prev` (the previously
// generated table), then the naming heuristic.
std::vector<SpecialKindTableRow>
BuildSpecialKindRows(const DomainTables &tables,
                     const std::map<std::uint32_t, std::string> &prev);

bool RenderSpecialKindsArtifact(const std::vector<SpecialKindTableRow> &rows,
                                std::string &out, std::string &error);
bool WriteSpecialKindsArtifact(const std::vector<SpecialKindTableRow> &rows,
                               const fs::path &out_dir,
                               std::size_t &bytes_written, std::string &error);

// ---------------------------------------------------------------------------
// Python-compatible number text
// ---------------------------------------------------------------------------

// Shortest round-trip `repr()` of a double: fixed notation for a decimal point
// in (-4, 16], scientific otherwise, `.0` for integral values. This is what
// makes the emitted literals byte-identical to the reference's.
std::string PythonFloatRepr(double value);

// `repr(value)` plus the `f` suffix, adding `.0` when the text has neither a
// fraction nor an exponent (`300.0f`, `0.25f`, `1.7999999999999998f`).
std::string CppFloatLiteral(double value);

// ---------------------------------------------------------------------------
// Parity against the committed headers
// ---------------------------------------------------------------------------

struct AbilitySpecialsParity {
  bool available = false;
  std::string reason;
  std::size_t committed_rows = 0;
  std::size_t emitted_rows = 0;
  std::size_t committed_pool = 0;
  std::size_t emitted_pool = 0;
  std::size_t committed_talent_rows = 0;
  std::size_t committed_scepter_rows = 0;
  std::size_t committed_shard_rows = 0;
  std::size_t compared_lines = 0;
  std::size_t mismatched_lines = 0;
  std::size_t missing_rows = 0;        // committed only
  std::size_t extra_rows = 0;          // emitted only
  std::vector<std::string> mismatches; // human readable, capped
};

// Parses `<committed_dir>/ability_specials.gen.hpp` and compares the pool and
// row tables line by line (this also proves the float literal formatting).
AbilitySpecialsParity
CheckCommittedAbilitySpecialsParity(const AbilitySpecialTables &tables,
                                    const fs::path &committed_dir);

struct SpecialKindsParity {
  bool available = false;
  std::string reason;
  std::size_t committed_rows = 0;
  std::size_t emitted_rows = 0;
  std::size_t matched = 0;
  std::size_t missing = 0; // committed only
  std::size_t extra = 0;   // emitted only
  std::size_t kind_mismatches = 0;
  std::size_t compared_lines = 0;
  std::size_t mismatched_lines = 0;
  std::vector<std::string> mismatches;                // human readable, capped
  std::map<std::string, std::size_t> committed_kinds; // kind -> rows
};

// Parses `<committed_dir>/special_kinds.gen.hpp` and compares the
// `kSpecialKinds[]` table (row text and kind histogram).
SpecialKindsParity
CheckCommittedSpecialKindsParity(const std::vector<SpecialKindTableRow> &rows,
                                 const fs::path &committed_dir);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_ABILITY_SPECIALS_HPP
