#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_MAP_HPP
#define FENTANYL_CODEGEN_EMIT_MAP_HPP

// `--emit map` -> map_data.gen.hpp.
//
// Port of tools/gen_map_data.py. Inputs are the real Dota 2 VPK bytes:
//
//   * `scripts/ward_locations.txt` in `pak01_dir.vpk`: the
//     `WARD_SUGGESTIONS` / `shapes` KeyValues block. Only observer
//     suggestion zones (`type 0.0`) carry a verified meaning; any other type
//     code is reported and skipped instead of being guessed as a sentry
//     (the current VPK has none, so every emitted `is_sentry` is false).
//   * `resource/overviews/dota.txt` in `pak01_dir.vpk`: minimap `pos_x`
//     bounds used for coordinate validation.
//   * `maps/dota.vpk`: `maps/dota/entities/default_ents.vents_c`. The compiled
//     entity-record payload is probed (RED2 block count, binary-KV3 offsets,
//     GUID/version/params, Shannon entropy, readable targetname fragments) and
//     is not decoded: rune / camp / waypoint / objective positions stay honest
//     empty tables with a WARN and a probe comment, exactly like the
//     reference.
//
// Ward ids are stable FNV-1a hashes of the canonical rounded coordinate key,
// rows are sorted by id, and the emitted header carries kWardSpots plus
// Find/Nearest helpers for every table. Output goes to `--out-dir` only;
// `sdk/include` is refused by the command.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace fentanyl::codegen {

namespace fs = std::filesystem;

// Fallback validation bounds when the overview file is unavailable
// (resource/overviews/dota.txt: pos_x 9472).
inline constexpr double kMapFallbackHalfExtent = 9472.0;
inline constexpr double kMapBoundMargin = 32.0;

struct MapWardSpotRow {
  double x = 0.0;
  double y = 0.0;
  double size_x = 0.0; // suggestion radius, parsed but not emitted
  std::uint32_t id = 0;
  bool is_sentry = false;
};

// Result of parsing the two plain-text VPK inputs (no map VPK required), so
// the KV/type/bounds rules are testable without the game installed.
struct MapWardParseResult {
  std::vector<MapWardSpotRow> wards; // sorted by id
  double half_extent = kMapFallbackHalfExtent;
  double bound = kMapFallbackHalfExtent + kMapBoundMargin;
  std::vector<std::string> warnings;
  std::int64_t shapes_parsed = 0;
  std::int64_t skipped_shapes = 0;
  std::int64_t out_of_bounds = 0;
  std::int64_t dedup_dropped = 0;
  std::string error; // fatal (FNV-1a collision) when non-empty
};

// `has_overview == false` keeps the fallback bounds and warns; `overview_text`
// is otherwise parsed for its `pos_x` half extent.
MapWardParseResult ParseWardLocations(std::string_view ward_text,
                                      std::string_view overview_text,
                                      bool has_overview);

struct MapProbeInfo {
  bool lump_present = false;
  std::size_t size = 0;
  std::size_t red2_blocks = 0;
  std::vector<std::size_t> kv3_offsets;
  bool entity_data = false;
  std::size_t payload_offset = 0;
  std::string guid; // 32 lowercase hex chars
  int version_byte = -1;
  std::vector<std::uint32_t> params;
  std::size_t payload_len = 0;
  double payload_entropy = 0.0; // bits/byte, 0..8
  std::string conclusion;
  std::vector<std::string> name_fragments;
};

struct MapTables {
  bool available = false;      // ward_locations.txt was read and parsed
  std::string source = "none"; // vpk | cache | none
  std::string vpk_dir;         // log-only path
  double half_extent = kMapFallbackHalfExtent;
  double bound = kMapFallbackHalfExtent + kMapBoundMargin;
  std::vector<MapWardSpotRow> wards;
  MapProbeInfo probe;
  bool map_vpk_present = false;
  std::vector<std::pair<std::string, std::size_t>> entity_lumps;
  std::map<std::string, std::int64_t> counts;
  std::map<std::string, std::int64_t> skips;
  std::vector<std::string> warnings;
  std::string error;
};

struct MapOptions {
  fs::path repo_root;
  fs::path vpk_dir;   // explicit --vpk-dir (directory with pak01_dir.vpk)
  fs::path map_vpk;   // explicit --map (default <vpk-dir>/maps/dota.vpk)
  fs::path vpk_cache; // explicit --vpk-cache (fallback plain-file snapshot)
  bool allow_env = true;
};

// Reads the inputs (VPK, else an extracted snapshot) and parses them. Never
// throws: missing inputs become warnings and `available == false`.
MapTables BuildMapTables(const MapOptions &options);

bool RenderMapArtifact(const MapTables &tables, std::string &out,
                       std::string &error);
bool WriteMapArtifact(const MapTables &tables, const fs::path &out_dir,
                      std::size_t &bytes_written, std::string &error);

// ---------------------------------------------------------------------------
// Parity against the committed header
// ---------------------------------------------------------------------------

struct MapParity {
  bool available = false;
  std::string reason;
  std::size_t committed_wards = 0;
  std::size_t emitted_wards = 0;
  std::size_t compared_ward_lines = 0;
  std::size_t mismatched_ward_lines = 0;
  std::size_t missing_ward_lines = 0; // committed only
  std::size_t extra_ward_lines = 0;   // emitted only
  double committed_bound = 0.0;
  double emitted_bound = 0.0;
  std::map<std::string, std::size_t> committed_table_counts; // rune/camp/...
  std::map<std::string, std::size_t> emitted_table_counts;
  std::vector<std::string> mismatches; // human readable, capped
};

// Parses `<committed_dir>/map_data.gen.hpp` and compares the ward row block
// line by line plus the bounds and the empty-table counts.
MapParity CheckCommittedMapParity(const MapTables &tables,
                                  const fs::path &committed_dir);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_MAP_HPP
