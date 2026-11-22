// fenv-codegen: pinned player/team schema fields (--emit players-teams) and
// its self-test.
//
// The registry is field identity plus wire shape. Storage offsets are never
// read; the committed struct headers are used by the self-test only, as an
// independent pin/wire-size cross-check.

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "discovery.hpp"
#include "emit_commands.hpp"
#include "fentanyl/codegen/emit_players_teams.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

int CommandEmitPlayersTeams(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(
        stderr,
        "[%s] ERROR: refusing to write the generated players/teams registry "
        "under sdk/include (%s); pass --out-dir for a build artifact path\n",
        kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  diag.PrintTo(stderr, kTool);
  PrintReportWarnings(pipeline.report);
  const fentanyl::codegen::PlayersTeamsTables tables =
      fentanyl::codegen::BuildPlayersTeamsTables(pipeline.normalized);
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] players-teams-skip: %s=%llu\n", kTool,
                   key.c_str(), static_cast<unsigned long long>(count));
    }
  }
  const auto count_of = [&tables](const char *key) -> unsigned long long {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end()
               ? 0ull
               : static_cast<unsigned long long>(it->second);
  };
  if (!fentanyl::codegen::PlayersTeamsTablesHaveEvidence(tables)) {
    std::fprintf(stderr,
                 "[%s] SKIP players-teams: no schema field rows for the "
                 "pinned player/team classes (schema source '%s'); no "
                 "artifact written\n",
                 kTool, tables.source.c_str());
    return kExitOk;
  }
  std::string error;
  if (!fentanyl::codegen::ValidatePlayersTeamsTables(tables, error)) {
    std::fprintf(stderr, "[%s] ERROR: players/teams registry is invalid: %s\n",
                 kTool, error.c_str());
    return kExitFailure;
  }
  std::size_t bytes = 0;
  if (!fentanyl::codegen::WritePlayersTeamsArtifact(tables, cli.out_dir, bytes,
                                                    error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  std::fprintf(stdout,
               "[%s] emit players-teams: source=%s fields=%llu classes=%llu "
               "classes_present=%llu wire_sizes_known=%llu\n",
               kTool, tables.source.c_str(), count_of("players_team_fields"),
               count_of("players_team_classes"),
               count_of("players_team_classes_present"),
               count_of("players_team_wire_sizes_known"));
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
               fentanyl::codegen::PathForLog(
                   cli.out_dir / fentanyl::codegen::kPlayersTeamsArtifactName)
                   .c_str(),
               bytes);
  return kExitOk;
}

namespace {

std::string TrimAscii(std::string_view text) {
  std::size_t begin = 0;
  std::size_t end = text.size();
  while (begin < end &&
         (text[begin] == ' ' || text[begin] == '\t' || text[begin] == '\r')) {
    ++begin;
  }
  while (end > begin && (text[end - 1] == ' ' || text[end - 1] == '\t' ||
                         text[end - 1] == '\r')) {
    --end;
  }
  return std::string(text.substr(begin, end - begin));
}

bool ParseLastParenNumber(std::string_view line, std::uint32_t &value) {
  const std::size_t close = line.rfind(')');
  if (close == std::string_view::npos) {
    return false;
  }
  std::size_t at = close;
  while (at > 0 && line[at - 1] >= '0' && line[at - 1] <= '9') {
    --at;
  }
  if (at == close || at == 0 || line[at - 1] != '(') {
    return false;
  }
  std::uint64_t parsed = 0;
  for (std::size_t i = at; i < close; ++i) {
    parsed = parsed * 10 + static_cast<std::uint64_t>(line[i] - '0');
    if (parsed > 0xFFFFFFFFull) {
      return false;
    }
  }
  value = static_cast<std::uint32_t>(parsed);
  return true;
}

// Reads `FIELD`/`FIELD_ARRAY`/`FIELD_BLOB` names and the trailing comment
// width from a committed dezlock struct header. The comment width is the data
// the header states; a missing/odd line is skipped, never guessed.
bool ReadCommittedFields(const fs::path &path,
                         std::map<std::string, std::uint32_t> &fields,
                         std::string &error) {
  fields.clear();
  std::string text;
  if (!fentanyl::codegen::ReadTextFileUtf8(path, text, error)) {
    return false;
  }
  std::size_t index = 0;
  while (index <= text.size()) {
    const std::size_t end = text.find('\n', index);
    const std::size_t line_end = end == std::string::npos ? text.size() : end;
    std::string_view line(text.data() + index, line_end - index);
    index = end == std::string::npos ? text.size() + 1 : end + 1;

    const std::size_t macro = line.find("FIELD");
    if (macro == std::string_view::npos) {
      continue;
    }
    const std::size_t open = line.find('(', macro);
    if (open == std::string_view::npos) {
      continue;
    }
    std::size_t comma = line.find(',', open + 1);
    if (comma == std::string_view::npos) {
      comma = line.find(')', open + 1);
    }
    if (comma == std::string_view::npos) {
      continue;
    }
    const std::string name = TrimAscii(line.substr(open + 1, comma - open - 1));
    if (name.empty() || name.find(' ') != std::string::npos) {
      continue;
    }
    std::uint32_t size = 0;
    if (!ParseLastParenNumber(line, size)) {
      size = 0;
    }
    fields.emplace(name, size);
  }
  return true;
}

fs::path StructHeader(const fs::path &repo_root, const std::string &name) {
  return repo_root / "third_party" / "internal-sdk" / "client" / "structs" /
         (name + ".hpp");
}

fs::path FindLiveDump(const Cli &cli) {
  const fs::path fenv_dump = FindFenvIrDumpDir(cli);
  if (!fenv_dump.empty()) {
    return fenv_dump;
  }
  return FindRepoDumpDir(cli.repo_root);
}

} // namespace

void SelfTestPlayersTeams(TestState &test, const Cli &cli) {
  // 25. Player/team pins: synthetic field rows resolve into hashed wire-shape
  // rows, the pin table agrees with the committed struct headers (always
  // available), and a live dump cross-check prints SKIP when no game dump
  // exists on this machine.
  {
    using namespace fentanyl::codegen;
    DumpIR synthetic;
    synthetic.meta.sources["schema"] = "dump_json";
    std::uint32_t offset_seed = 0x100;
    const auto add_field =
        [&synthetic, &offset_seed](const char *class_name, const char *name,
                                   const char *type, std::int32_t wire_size) {
          FieldIR field;
          field.class_name = class_name;
          field.name = name;
          field.hash = Fnv1a32(std::string_view(name));
          field.type_name = type;
          field.canonical = ClassifyType(type, {});
          field.offset = static_cast<std::int32_t>(offset_seed);
          offset_seed += 0x20;
          field.wire_size = wire_size;
          field.module = "client.dll";
          synthetic.fields.push_back(field);
        };
    add_field("C_DOTA_PlayerResource", "m_vecPlayerTeamData",
              "C_UtlVectorEmbeddedNetworkVar< "
              "PlayerResourcePlayerTeamData_t >",
              104);
    add_field("C_DOTA_PlayerResource", "m_nPrimaryEventIndex", "int8", 1);
    add_field("C_DOTATeam", "m_szTag", "char[33]", 33);
    add_field("C_DOTATeam", "m_iHeroKills", "int32", 4);
    add_field("DataTeamPlayer_t", "m_iReliableGold", "int32", 4);
    add_field("DataTeamPlayer_t", "m_flBuybackCooldownTime", "GameTime_t", 4);
    add_field("DataTeamPlayer_t", "m_iPlayerSteamID", "uint64", 8);
    add_field("C_DOTA_DataNonSpectator", "m_bWorldTreeState", "uint64[256]",
              2048);
    add_field("C_DOTA_DataNonSpectator", "m_vecDataTeam",
              "C_UtlVectorEmbeddedNetworkVar< DataTeamPlayer_t >", 104);

    const PlayersTeamsTables tables = BuildPlayersTeamsTables(synthetic);
    const auto count_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.counts.find(key);
      return it == tables.counts.end() ? 0 : it->second;
    };
    const auto skip_of = [&tables](const char *key) -> std::uint64_t {
      const auto it = tables.skips.find(key);
      return it == tables.skips.end() ? 0 : it->second;
    };
    const std::uint64_t pin_count =
        sizeof(kPlayerTeamPins) / sizeof(kPlayerTeamPins[0]);

    test.Check(count_of("players_team_fields") == 9 &&
                   count_of("players_team_classes") == 4 &&
                   count_of("players_team_classes_present") == 4 &&
                   count_of("players_team_wire_sizes_known") == 9 &&
                   count_of("players_team_roles") == 9,
               "players-teams: synthetic pins resolve to 9 wire-shape rows",
               "fields=" + std::to_string(count_of("players_team_fields")) +
                   " classes_present=" +
                   std::to_string(count_of("players_team_classes_present")));
    test.Check(skip_of("players_team_field_missing") == pin_count - 9 &&
                   skip_of("players_team_wire_size_unstated") == 0 &&
                   skip_of("players_team_type_unstated") == 0,
               "players-teams: unpinned fields are counted, not fabricated",
               "missing=" +
                   std::to_string(skip_of("players_team_field_missing")));

    const std::uint32_t team_hash = Fnv1a32(std::string_view{"C_DOTATeam"});
    const PlayerTeamFieldRow *tag = FindPlayerTeamField(
        tables, team_hash, Fnv1a32(std::string_view{"m_szTag"}));
    const PlayerTeamFieldRow *gold = FindPlayerTeamField(
        tables, Fnv1a32(std::string_view{"DataTeamPlayer_t"}),
        Fnv1a32(std::string_view{"m_iReliableGold"}));
    const PlayerTeamFieldRow *buyback = FindPlayerTeamFieldByPath(
        tables,
        Fnv1a32(std::string_view{"DataTeamPlayer_t.m_flBuybackCooldownTime"}));
    const PlayerTeamFieldRow *vector = FindPlayerTeamField(
        tables, Fnv1a32(std::string_view{"C_DOTA_PlayerResource"}),
        Fnv1a32(std::string_view{"m_vecPlayerTeamData"}));
    const PlayerTeamFieldRow *trees = FindPlayerTeamField(
        tables, Fnv1a32(std::string_view{"C_DOTA_DataNonSpectator"}),
        Fnv1a32(std::string_view{"m_bWorldTreeState"}));

    test.Check(tag != nullptr && tag->shape == WireShape::Array &&
                   tag->element_shape == WireShape::Integer &&
                   tag->count == 33 && tag->wire_size == 33,
               "players-teams: char[33] resolves to array/integer/count 33");
    test.Check(gold != nullptr && gold->shape == WireShape::Integer &&
                   gold->wire_size == 4 && gold->role == "economy",
               "players-teams: gold pin keeps role and wire width");
    test.Check(buyback != nullptr && buyback->shape == WireShape::Float &&
                   buyback->role == "buyback" && buyback->wire_size == 4,
               "players-teams: GameTime_t alias resolves to float");
    test.Check(vector != nullptr && vector->shape == WireShape::Container &&
                   vector->count == 0 && vector->wire_size == 104,
               "players-teams: embedded vector resolves to container");
    test.Check(trees != nullptr && trees->shape == WireShape::Array &&
                   trees->count == 256 && trees->wire_size == 2048,
               "players-teams: uint64[256] keeps the element count");
    test.Check(FindPlayerTeamField(tables, team_hash, 0xDEADBEEFu) == nullptr &&
                   FindPlayerTeamFieldByPath(tables, 0xDEADBEEFu) == nullptr,
               "players-teams: missing hashes return null");

    std::string validation_error;
    test.Check(PlayersTeamsTablesHaveEvidence(tables) &&
                   ValidatePlayersTeamsTables(tables, validation_error),
               "players-teams: synthetic table validates", validation_error);
    {
      PlayersTeamsTables tampered = tables;
      tampered.rows[0].field_path_hash ^= 1u;
      std::string error;
      test.Check(!ValidatePlayersTeamsTables(tampered, error),
                 "players-teams: path-hash drift is rejected", error);
    }
    {
      PlayersTeamsTables tampered = tables;
      tampered.classes[0].field_count += 1;
      std::string error;
      test.Check(!ValidatePlayersTeamsTables(tampered, error),
                 "players-teams: class field_count drift is rejected", error);
    }
    {
      PlayersTeamsTables tampered = tables;
      if (tampered.rows.size() > 1) {
        std::swap(tampered.rows[0], tampered.rows[1]);
      }
      std::string error;
      const bool expect_reject = tampered.rows.size() > 1;
      test.Check(!expect_reject || !ValidatePlayersTeamsTables(tampered, error),
                 "players-teams: unsorted rows are rejected", error);
    }
    {
      PlayersTeamsTables empty;
      std::string error;
      test.Check(!PlayersTeamsTablesHaveEvidence(empty) &&
                     !ValidatePlayersTeamsTables(empty, error) &&
                     !RenderPlayersTeams(empty, error, error),
                 "players-teams: empty input refuses to render");
    }
    {
      PlayersTeamsTables tampered = tables;
      for (PlayerTeamFieldRow &row : tampered.rows) {
        if (row.field_name == "m_szTag") {
          row.shape = WireShape::Integer;
        }
      }
      std::string error;
      test.Check(!ValidatePlayersTeamsTables(tampered, error),
                 "players-teams: array/count disagreement is rejected", error);
    }

    std::string first_text;
    std::string second_text;
    std::string render_error;
    const bool rendered =
        RenderPlayersTeams(tables, first_text, render_error) &&
        RenderPlayersTeams(tables, second_text, render_error);
    const auto has = [&first_text](std::string_view needle) {
      return first_text.find(needle) != std::string::npos;
    };
    test.Check(rendered && first_text == second_text && !first_text.empty() &&
                   first_text.back() == '\n' &&
                   (first_text.size() < 2 ||
                    first_text[first_text.size() - 2] != '\n') &&
                   first_text.find('\r') == std::string::npos,
               "players-teams: double-render byte-identical, LF, one trailing "
               "newline");
    test.Check(rendered && has("namespace dota::players {") &&
                   has("inline constexpr std::uint32_t "
                       "kPlayersTeamsRegistryVersion = 1u;") &&
                   has("inline constexpr std::size_t kPlayerTeamFieldCount = "
                       "9u;") &&
                   has("enum class WireShape : std::uint8_t {") &&
                   has("struct PlayerTeamClassSpec {") &&
                   has("struct PlayerTeamFieldSpec {") &&
                   has("constexpr const PlayerTeamFieldSpec* "
                       "FindPlayerTeamField(") &&
                   has("FindPlayerTeamFieldByPath(") &&
                   has("static_assert(PlayerTeamHashesMatchStrings(),") &&
                   has("static_assert(PlayerTeamRowsAreSortedAndUnique(),") &&
                   has("PlayerTeamPathHash(spec.class_name, "
                       "spec.field_name)"),
               "players-teams: emitted header carries the registry contract",
               render_error);
    test.Check(rendered && first_text.find("0x180") == std::string::npos &&
                   first_text.find("+0x") == std::string::npos &&
                   first_text.find("field_offset") == std::string::npos &&
                   first_text.find("vtable_rva") == std::string::npos,
               "players-teams: no storage offsets, RVAs or addresses");

    // Pin/wire-size parity against the committed dezlock struct headers. This
    // runs on every machine (the headers are committed); a missing header is a
    // real failure, not a skip.
    {
      std::map<std::string, std::map<std::string, std::uint32_t>> headers;
      std::uint64_t pin_headers = 0;
      std::uint64_t pins_seen = 0;
      std::uint64_t wire_matches = 0;
      std::uint64_t wire_mismatches = 0;
      std::string error;
      for (const std::string_view class_name : kPlayerTeamClasses) {
        std::map<std::string, std::uint32_t> sizes;
        if (!ReadCommittedFields(
                StructHeader(cli.repo_root, std::string(class_name)), sizes,
                error)) {
          continue;
        }
        ++pin_headers;
        headers.emplace(std::string(class_name), std::move(sizes));
      }
      for (const PlayerTeamPin &pin : kPlayerTeamPins) {
        const auto header_it = headers.find(std::string(pin.class_name));
        if (header_it == headers.end()) {
          continue;
        }
        const auto size_it =
            header_it->second.find(std::string(pin.field_name));
        if (size_it == header_it->second.end()) {
          continue;
        }
        ++pins_seen;
        const PlayerTeamFieldRow *emitted = FindPlayerTeamField(
            tables, Fnv1a32(pin.class_name), Fnv1a32(pin.field_name));
        if (emitted == nullptr || size_it->second == 0) {
          continue;
        }
        if (emitted->wire_size == size_it->second) {
          ++wire_matches;
        } else {
          ++wire_mismatches;
        }
      }
      test.Check(pin_headers == 4 && pins_seen == pin_count,
                 "players-teams: every pin is present in its committed "
                 "struct header",
                 "headers=" + std::to_string(pin_headers) +
                     " pins_seen=" + std::to_string(pins_seen) + "/" +
                     std::to_string(pin_count));
      test.Check(wire_matches == 9 && wire_mismatches == 0,
                 "players-teams: emitted wire widths match the committed "
                 "headers",
                 "matches=" + std::to_string(wire_matches) +
                     " mismatches=" + std::to_string(wire_mismatches));
    }

    // Live-dump parity needs game inputs; it prints SKIP here.
    const fs::path dump = FindLiveDump(cli);
    if (dump.empty()) {
      std::fprintf(stdout,
                   "[%s] SKIP players-teams live parity: no game dump (pass "
                   "--dump-dir); live field rows not compared with the "
                   "committed headers\n",
                   kTool);
    } else {
      LoadOptions options;
      options.repo_root = cli.repo_root;
      options.dump_dir = dump;
      options.allow_env = false;
      DiagSink diag;
      const DumpIR live = LoadIr(options, diag);
      const PlayersTeamsTables live_tables = BuildPlayersTeamsTables(live);
      if (live_tables.rows.empty()) {
        std::fprintf(stdout,
                     "[%s] SKIP players-teams live parity: %s carries no "
                     "pinned player/team field rows\n",
                     kTool, PathForLog(dump).c_str());
      } else {
        std::uint64_t matched = 0;
        std::uint64_t mismatched = 0;
        std::string error;
        for (const PlayerTeamFieldRow &row : live_tables.rows) {
          std::map<std::string, std::uint32_t> sizes;
          if (!ReadCommittedFields(StructHeader(cli.repo_root, row.class_name),
                                   sizes, error)) {
            continue;
          }
          const auto it = sizes.find(row.field_name);
          if (it == sizes.end() || it->second == 0) {
            continue;
          }
          if (it->second == row.wire_size) {
            ++matched;
          } else {
            ++mismatched;
          }
        }
        std::fprintf(stdout,
                     "[%s] players-teams live parity: rows=%zu matched=%llu "
                     "mismatched=%llu\n",
                     kTool, live_tables.rows.size(),
                     static_cast<unsigned long long>(matched),
                     static_cast<unsigned long long>(mismatched));
        test.Check(matched != 0 && mismatched == 0,
                   "players-teams: live field rows match the committed "
                   "headers");
      }
    }
  }
}
