// fenv-codegen: map data (--emit map) and its self-test.
//
// Ward/runes/camps/waypoints/objectives are read from the map VPK; a machine
// without it leaves any existing artifact untouched instead of writing an empty
// registry.

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "emit_commands.hpp"
#include "fentanyl/codegen/emit_map.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

int CommandEmitMap(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated map-data header "
                 "under sdk/include (%s); pass --out-dir for a build artifact "
                 "path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fentanyl::codegen::MapOptions options;
  options.repo_root = cli.repo_root;
  options.vpk_dir = cli.vpk_dir;
  options.map_vpk = cli.map_vpk;
  options.vpk_cache = cli.vpk_cache;
  options.allow_env = cli.allow_env;
  const fentanyl::codegen::MapTables tables =
      fentanyl::codegen::BuildMapTables(options);
  for (const std::string &warning : tables.warnings) {
    std::fprintf(stderr, "[%s] WARN: %s\n", kTool, warning.c_str());
  }
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] map-skip: %s=%lld\n", kTool, key.c_str(),
                   static_cast<long long>(count));
    }
  }
  if (!tables.error.empty()) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, tables.error.c_str());
    return kExitFailure;
  }
  if (!tables.available) {
    // Same contract as the reference: a machine without the VPK leaves the
    // existing artifact untouched instead of writing an empty registry.
    std::fprintf(stderr,
                 "[%s] WARN: map data unavailable; leaving existing header "
                 "untouched\n",
                 kTool);
    return kExitOk;
  }
  std::size_t bytes = 0;
  std::string error;
  if (!fentanyl::codegen::WriteMapArtifact(tables, cli.out_dir, bytes, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  const auto count_of = [&tables](const char *key) {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0LL : static_cast<long long>(it->second);
  };
  std::fprintf(stdout,
               "[%s] emit map: source=%s wards=%lld runes=%lld camps=%lld "
               "waypoints=%lld objectives=%lld bound=%.1f entity_lumps=%zu\n",
               kTool, tables.source.c_str(), count_of("wards"),
               count_of("runes"), count_of("camps"), count_of("waypoints"),
               count_of("objectives"), tables.bound,
               tables.entity_lumps.size());
  std::fprintf(
      stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
      fentanyl::codegen::PathForLog(cli.out_dir / "map_data.gen.hpp").c_str(),
      bytes);
  return kExitOk;
}

void SelfTestMap(TestState &test, const Cli &cli) {
  // 17b. Map-data emitter: ward KV rules, render layout/stability, parity.
  {
    using namespace fentanyl::codegen;
    const char *const kWardFixture =
        "\"WARD_SUGGESTIONS\"\n"
        "{\n"
        "  \"shapes\"\n"
        "  {\n"
        "    \"a\" { \"type\" \"0.0\" \"pos_x\" \"10.5\" \"pos_y\" "
        "\"-20.25\" "
        "\"size_x\" \"1.0\" }\n"
        "    \"bb\" { \"type\" \"1.0\" \"pos_x\" \"1.0\" \"pos_y\" \"2.0\" "
        "\"size_x\" \"0.0\" }\n"
        "    \"ccc\" { \"type\" \"0.0\" \"pos_x\" \"99999.0\" \"pos_y\" "
        "\"0.0\" \"size_x\" \"0.0\" }\n"
        "    \"dddd\" { \"type\" \"0.0\" \"pos_x\" \"10.5\" \"pos_y\" "
        "\"-20.25\" \"size_x\" \"0.0\" }\n"
        "  }\n"
        "}\n";
    const char *const kOverviewFixture = "pos_x -256\npos_y 256\n";
    const MapWardParseResult parsed =
        ParseWardLocations(kWardFixture, kOverviewFixture, true);
    const std::uint32_t expected_id =
        Fnv1a32("ward_spot:10.500:-20.250:observer");
    bool warned_type = false;
    bool warned_oob = false;
    bool warned_dup = false;
    for (const std::string &warning : parsed.warnings) {
      warned_type =
          warned_type || warning.find("unexpected type 1") != std::string::npos;
      warned_oob =
          warned_oob || warning.find("out_of_bounds=1") != std::string::npos;
      warned_dup =
          warned_dup || warning.find("dedup_dropped=1") != std::string::npos;
    }
    std::string parse_detail =
        std::to_string(parsed.wards.size()) +
        " ward(s), skipped=" + std::to_string(parsed.skipped_shapes) +
        ", oob=" + std::to_string(parsed.out_of_bounds) +
        ", dedup=" + std::to_string(parsed.dedup_dropped) +
        ", half=" + std::to_string(parsed.half_extent) +
        ", bound=" + std::to_string(parsed.bound);
    for (const std::string &warning : parsed.warnings) {
      parse_detail += " | " + warning;
    }
    test.Check(parsed.error.empty() && parsed.wards.size() == 1 &&
                   parsed.wards[0].id == expected_id &&
                   parsed.wards[0].x == 10.5 && parsed.wards[0].y == -20.25 &&
                   !parsed.wards[0].is_sentry && parsed.half_extent == 256.0 &&
                   parsed.bound == 288.0 && parsed.skipped_shapes == 1 &&
                   parsed.out_of_bounds == 1 && parsed.dedup_dropped == 1 &&
                   warned_type && warned_oob && warned_dup,
               "map: ward KV type filter, bounds, dedup and FNV id",
               parse_detail);

    MapTables synthetic;
    synthetic.available = true;
    synthetic.half_extent = parsed.half_extent;
    synthetic.bound = parsed.bound;
    synthetic.wards = parsed.wards;
    synthetic.counts["wards"] = 1;
    synthetic.counts["runes"] = 0;
    synthetic.counts["camps"] = 0;
    synthetic.counts["waypoints"] = 0;
    synthetic.counts["objectives"] = 0;
    std::string first_render;
    std::string second_render;
    std::string render_error;
    const bool render_ok =
        RenderMapArtifact(synthetic, first_render, render_error) &&
        RenderMapArtifact(synthetic, second_render, render_error);
    test.Check(render_ok && first_render == second_render,
               "map: render is byte-stable", render_error);
    test.Check(
        first_render.find(
            "inline constexpr std::array<MapWardSpot, 1> kWardSpots = {") !=
                std::string::npos &&
            first_render.find("std::array<MapRuneSpawn, 0> kRuneSpawns "
                              "= {};") != std::string::npos &&
            first_render.find("std::array<MapCampBox, 0> kCampBoxes = "
                              "{};") != std::string::npos &&
            first_render.find(
                "std::array<MapLaneWaypoint, 0> kLaneWaypoints = {};") !=
                std::string::npos &&
            first_render.find("std::array<MapObjectiveSpot, 0> "
                              "kObjectiveSpots = {};") != std::string::npos &&
            first_render.find("constexpr const MapWardSpot* "
                              "FindWardSpot(uint32_t id) noexcept {") !=
                std::string::npos &&
            first_render.find("constexpr const MapWardSpot* "
                              "NearestWardSpot(Vec3 p) noexcept {") !=
                std::string::npos,
        "map: ward tables/helpers and preserved empty tables", render_error);

    // Committed-header parity: 100 wards, the overview bound and zero-sized
    // rune/camp/waypoint/objective tables. Needs the real VPK (or a
    // snapshot).
    const fs::path committed =
        cli.repo_root / "sdk" / "include" / "dota" / "generated";
    if (!PathIsFile(committed / "map_data.gen.hpp")) {
      std::fprintf(stdout,
                   "[%s] SKIP map parity: committed map_data.gen.hpp "
                   "missing\n",
                   kTool);
    } else {
      MapOptions options;
      options.repo_root = cli.repo_root;
      options.vpk_dir = cli.vpk_dir;
      options.vpk_cache = cli.vpk_cache;
      options.map_vpk = cli.map_vpk;
      options.allow_env = cli.allow_env;
      const MapTables tables = BuildMapTables(options);
      if (!tables.available) {
        std::fprintf(stdout,
                     "[%s] SKIP map parity: pass --vpk-dir/--vpk-cache to read "
                     "scripts/ward_locations.txt\n",
                     kTool);
      } else {
        const MapParity parity = CheckCommittedMapParity(tables, committed);
        std::string detail = std::to_string(parity.emitted_wards) + "/" +
                             std::to_string(parity.committed_wards) +
                             " wards, bound " +
                             std::to_string(parity.emitted_bound) + "/" +
                             std::to_string(parity.committed_bound) + ", " +
                             std::to_string(parity.mismatched_ward_lines) +
                             " mismatched ward line(s), empty tables";
        for (const auto &[name, count] : parity.committed_table_counts) {
          detail += " " + name + "=" + std::to_string(count);
        }
        for (std::size_t i = 0; i < parity.mismatches.size() && i < 4; ++i) {
          detail += " | " + parity.mismatches[i];
        }
        std::fprintf(stdout, "[%s] map parity: %s\n", kTool, detail.c_str());
        const bool empty_ok =
            parity.committed_table_counts.size() == 4 &&
            parity.emitted_table_counts.size() == 4 &&
            parity.committed_table_counts.at("runes") == 0 &&
            parity.committed_table_counts.at("camps") == 0 &&
            parity.committed_table_counts.at("waypoints") == 0 &&
            parity.committed_table_counts.at("objectives") == 0 &&
            parity.emitted_table_counts.at("runes") == 0 &&
            parity.emitted_table_counts.at("camps") == 0 &&
            parity.emitted_table_counts.at("waypoints") == 0 &&
            parity.emitted_table_counts.at("objectives") == 0;
        test.Check(parity.available && parity.committed_wards == 100 &&
                       parity.emitted_wards == 100 &&
                       parity.mismatched_ward_lines == 0 &&
                       parity.missing_ward_lines == 0 &&
                       parity.extra_ward_lines == 0 &&
                       parity.committed_bound == 9504.0 &&
                       parity.emitted_bound == 9504.0 && empty_ok,
                   "map: committed-header parity (100 wards, bound 9504, four "
                   "empty tables)",
                   detail);
      }
    }
  }
}
