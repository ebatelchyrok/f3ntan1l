// fenv-codegen: game events, event payloads, fire builders, loc tokens
// (--emit events|event-payloads|event-fire|loc) plus their self-test.
//
// Events and loc are both VPK-text registries rebuilt into deterministic
// headers; the parity block covers events, payloads, fire and loc together.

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
#include "fentanyl/codegen/emit_events.hpp"
#include "fentanyl/codegen/emit_loc.hpp"
#include "fentanyl/codegen/ir_load.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "pipeline.hpp"
#include "selftest.hpp"

namespace {
void PrintEventSkips(const fentanyl::codegen::EventTables &tables) {
  for (const auto &[key, count] : tables.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] events-skip: %s=%lld\n", kTool, key.c_str(),
                   static_cast<long long>(count));
    }
  }
}
} // namespace

int CommandEmitEvents(const Cli &cli, fentanyl::codegen::EventFamily family) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write generated event headers under "
                 "sdk/include (%s); pass --out-dir for a build artifact path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  diag.PrintTo(stderr, kTool);
  PrintReportWarnings(pipeline.report);
  const fentanyl::codegen::EventTables tables =
      fentanyl::codegen::BuildEventTables(pipeline.normalized);
  PrintEventSkips(tables);
  const std::string events_source = SourceOf(pipeline.normalized, "events");
  if (events_source == "none" || pipeline.normalized.events.empty()) {
    std::fprintf(stderr,
                 "[%s] WARN: no gameevents VPK input and no committed header; "
                 "the event artifact will be empty\n",
                 kTool);
  }
  std::size_t bytes = 0;
  std::string error;
  if (!fentanyl::codegen::WriteEventArtifact(family, tables, cli.out_dir, bytes,
                                             error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  const auto count_of = [&tables](const char *key) {
    const auto it = tables.counts.find(key);
    return it == tables.counts.end() ? 0LL : static_cast<long long>(it->second);
  };
  std::fprintf(
      stdout, "[%s] emit %s: source=%s events=%lld keys=%lld key_slots=%lld\n",
      kTool, cli.family.c_str(), events_source.c_str(), count_of("events"),
      count_of("event_keys"), count_of("event_key_slots"));
  std::fprintf(stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
               fentanyl::codegen::PathForLog(
                   cli.out_dir / fentanyl::codegen::EventArtifactName(family))
                   .c_str(),
               bytes);
  return kExitOk;
}

int CommandEmitLoc(const Cli &cli) {
  if (IsUnderSdkInclude(cli.repo_root, cli.out_dir)) {
    std::fprintf(stderr,
                 "[%s] ERROR: refusing to write the generated localization "
                 "header under sdk/include (%s); pass --out-dir for a build "
                 "artifact path\n",
                 kTool, fentanyl::codegen::PathForLog(cli.out_dir).c_str());
    return kExitUsage;
  }
  fentanyl::codegen::DiagSink diag;
  PipelineResult pipeline = RunPipeline(cli, diag);
  diag.PrintTo(stderr, kTool);
  PrintReportWarnings(pipeline.report);
  const fentanyl::codegen::VpkSnapshot snapshot =
      fentanyl::codegen::LoadVpkSnapshot(MakeLoadOptions(cli));
  const fentanyl::codegen::LocTable table =
      fentanyl::codegen::BuildLocTable(pipeline.normalized, &snapshot);
  for (const auto &[key, count] : table.skips) {
    if (count != 0) {
      std::fprintf(stderr, "[%s] loc-skip: %s=%lld\n", kTool, key.c_str(),
                   static_cast<long long>(count));
    }
  }
  if (table.rows.empty()) {
    std::fprintf(stderr,
                 "[%s] WARN: no localization/script inputs and no committed "
                 "loc header; the token artifact will be empty\n",
                 kTool);
  }
  std::size_t bytes = 0;
  std::string error;
  if (!fentanyl::codegen::WriteLocArtifact(table, cli.out_dir, bytes, error)) {
    std::fprintf(stderr, "[%s] ERROR: %s\n", kTool, error.c_str());
    return kExitFailure;
  }
  const auto count_of = [&table](const char *key) {
    const auto it = table.counts.find(key);
    return it == table.counts.end() ? 0LL : static_cast<long long>(it->second);
  };
  std::fprintf(stdout,
               "[%s] emit loc: source=%s rebuilt=%s entries=%lld name=%lld "
               "description=%lld icon=%lld\n",
               kTool, table.source.c_str(), table.rebuilt ? "true" : "false",
               count_of("loc_entries"), count_of("loc_name"),
               count_of("loc_description"), count_of("loc_icon"));
  std::fprintf(
      stdout, "[%s] wrote %s (%zu bytes)\n", kTool,
      fentanyl::codegen::PathForLog(cli.out_dir / "loc_tokens.gen.hpp").c_str(),
      bytes);
  return kExitOk;
}

void SelfTestEvents(TestState &test, const Cli &cli,
                    const GoldenFixture &fixture) {
  const PipelineRun &first = fixture.run;

  // 10. Game events: canonical mapping, fixture shapes, byte stability.
  {
    using namespace fentanyl::codegen;
    const EventTables tables = BuildEventTables(first.normalized);
    const auto count_of = [&tables](const char *key) -> long long {
      const auto it = tables.counts.find(key);
      return it == tables.counts.end() ? 0 : static_cast<long long>(it->second);
    };
    test.Check(count_of("events") == 2 && count_of("event_keys") == 3 &&
                   count_of("event_key_slots") == 3 && tables.fatal.empty(),
               "events: fixture counts");

    const auto find_event =
        [&tables](std::string_view ident) -> const EventEntry * {
      for (const EventEntry &event : tables.events) {
        if (event.ident == ident) {
          return &event;
        }
      }
      return nullptr;
    };
    const auto *kill = find_event("DotaPlayerKill");
    const auto *test_event = find_event("DotaTestEvent");
    bool key_shape_ok = kill != nullptr && kill->keys.size() == 2 &&
                        kill->keys[0].ident == "PlayerID" &&
                        kill->keys[0].type == EventKeyType::Short &&
                        kill->keys[1].ident == "Target" &&
                        kill->keys[1].type == EventKeyType::Short;
    if (key_shape_ok && test_event != nullptr) {
      key_shape_ok = test_event->keys.size() == 1 &&
                     test_event->keys[0].ident == "Flag" &&
                     test_event->keys[0].type == EventKeyType::Bool;
    } else {
      key_shape_ok = false;
    }
    test.Check(key_shape_ok, "events: fixture event/key/type rows");

    test.Check(ClassifyEventKeyType("int") == EventKeyType::Long &&
                   ClassifyEventKeyType("player_controller") ==
                       EventKeyType::Player &&
                   ClassifyEventKeyType("nonsense") == EventKeyType::None &&
                   ClassifyEventKeyType("uint64") == EventKeyType::UInt64,
               "events: key type map (int/player_controller/unknown)");

    bool stable = true;
    for (const EventFamily family :
         {EventFamily::Events, EventFamily::Payloads,
          EventFamily::FireBuilders}) {
      std::string first_text;
      std::string second_text;
      std::string error;
      const bool rendered = RenderEvents(family, tables, first_text, error) &&
                            RenderEvents(family, tables, second_text, error);
      if (!rendered || first_text != second_text || first_text.empty() ||
          first_text.back() != '\n') {
        stable = false;
      }
    }
    test.Check(stable, "events: double-render byte-identical per family");

    std::string payload_text;
    std::string error;
    const bool payload_rendered =
        RenderEvents(EventFamily::Payloads, tables, payload_text, error);
    const auto payload_has = [&payload_text](std::string_view needle) {
      return payload_text.find(needle) != std::string::npos;
    };
    test.Check(
        payload_rendered && payload_has("namespace DotaPlayerKill {") &&
            payload_has(
                "template <> struct ViewFor<GameEventId::DotaTestEvent>") &&
            payload_has("template <GameEventId Id> using ViewOf = typename "
                        "ViewFor<Id>::Type;") &&
            payload_has("inline constexpr uint32_t kPayloadEventCount = 2u;") &&
            payload_has("inline constexpr uint32_t kPayloadKeySlotCount = 3u;"),
        "events: payload views cover every event (ViewFor/ViewOf)", error);

    std::string fire_text;
    const bool fire_rendered =
        RenderEvents(EventFamily::FireBuilders, tables, fire_text, error);
    const auto fire_has = [&fire_text](std::string_view needle) {
      return fire_text.find(needle) != std::string::npos;
    };
    test.Check(
        fire_rendered && fire_has("namespace DotaPlayerKill {") &&
            fire_has("struct Params {") &&
            fire_has("fn::Option<int64_t> PlayerID{};") &&
            fire_has("fn::Option<bool> Flag{};") &&
            fire_has("inline bool Fire(const Params& params) noexcept") &&
            fire_has("MakeValue(GameEventKey::PlayerID, "
                     "params.PlayerID.Value(), GameEventKeyType::Short)") &&
            fire_has("MakeBool(GameEventKey::Flag, params.Flag.Value())") &&
            fire_has("return ::dota::events::Fire(") &&
            fire_has("static_assert(payload::DotaPlayerKill::kKeyCount == "
                     "kKeyCount,") &&
            fire_has("inline constexpr uint32_t kFireEventCount = 2u;") &&
            fire_has("inline constexpr uint32_t kFireKeySlotCount = 3u;"),
        "events: fire builders cover every event (Params/Fire/pack)",
        error);
  }

  // 11. Game events: identifier contract (PascalCase + Python dedup order).
  {
    using namespace fentanyl::codegen;
    DumpIR synthetic;
    EventIR event;
    event.name = "a_b";
    event.hash = Fnv1a32(std::string_view("a_b"));
    event.keys = {{"1up", "byte"},
                  {"class", "long"},
                  {"valid", "short"},
                  {"x-y", "float"},
                  {"x_y", "uint64"}};
    synthetic.events.push_back(event);
    const EventTables tables = BuildEventTables(synthetic);
    bool idents_ok = tables.events.size() == 1 &&
                     tables.events[0].ident == "AB" &&
                     tables.key_idents.size() == 5;
    if (idents_ok) {
      const std::map<std::string, std::string> expected = {
          {"1up", "_1up"}, {"class", "Class"}, {"valid", "Valid"},
          {"x-y", "XY"},   {"x_y", "XY_2"},
      };
      for (std::size_t i = 0; i < tables.key_names.size(); ++i) {
        const auto it = expected.find(tables.key_names[i]);
        if (it == expected.end() || it->second != tables.key_idents[i]) {
          idents_ok = false;
        }
      }
    }
    test.Check(idents_ok,
               "events: PascalCase idents, leading digit and _2 dedup");

    std::string payload_text;
    std::string error;
    const bool rendered =
        RenderEvents(EventFamily::Payloads, tables, payload_text, error);
    test.Check(rendered && payload_text.find(
                               "fn::Option<int64_t> Valid_() const noexcept") !=
                               std::string::npos,
               "events: payload member guard suffixes Valid", error);

    DumpIR colliding;
    EventIR one;
    one.name = "evt_one";
    one.hash = 7;
    EventIR two;
    two.name = "evt_two";
    two.hash = 7;
    colliding.events = {one, two};
    const EventTables collision = BuildEventTables(colliding);
    std::string collision_text;
    test.Check(!collision.fatal.empty() &&
                   !RenderEvents(EventFamily::Events, collision, collision_text,
                                 error),
               "events: event-id collision refuses to emit");
  }

  // 12. Event/payload/loc parity against the committed headers.
  {
    using namespace fentanyl::codegen;
    const fs::path committed =
        cli.repo_root / "sdk" / "include" / "dota" / "generated";
    if (!PathIsFile(committed / "game_events.gen.hpp") ||
        !PathIsFile(committed / "game_event_payloads.gen.hpp") ||
        !PathIsFile(committed / "game_event_fire.gen.hpp")) {
      std::fprintf(stdout,
                   "[%s] SKIP event parity: committed event headers missing\n",
                   kTool);
    } else {
      const PipelineRun run =
          RunOnce(cli.repo_root, cli.dump_dir, cli.vpk_dir, cli.vpk_cache);
      const EventTables tables = BuildEventTables(run.normalized);
      const std::string source = SourceOf(run.normalized, "events");
      const EventParity events_parity =
          CheckCommittedEventParity(EventFamily::Events, tables, committed);
      const EventParity payload_parity =
          CheckCommittedEventParity(EventFamily::Payloads, tables, committed);
      const EventParity fire_parity = CheckCommittedEventParity(
          EventFamily::FireBuilders, tables, committed);

      std::string detail =
          "source=" + source + ", events " +
          std::to_string(events_parity.emitted_events) + "/" +
          std::to_string(events_parity.committed_events) + ", keys " +
          std::to_string(events_parity.emitted_keys) + "/" +
          std::to_string(events_parity.committed_keys) + ", slots " +
          std::to_string(events_parity.emitted_slots) + "/" +
          std::to_string(events_parity.committed_slots) +
          ", mismatched lines " +
          std::to_string(events_parity.mismatched_lines) + "+" +
          std::to_string(payload_parity.mismatched_lines) + "+" +
          std::to_string(fire_parity.mismatched_lines);
      for (std::size_t i = 0; i < events_parity.mismatches.size() && i < 2;
           ++i) {
        detail += " | " + events_parity.mismatches[i];
      }
      for (std::size_t i = 0; i < payload_parity.mismatches.size() && i < 2;
           ++i) {
        detail += " | " + payload_parity.mismatches[i];
      }
      for (std::size_t i = 0; i < fire_parity.mismatches.size() && i < 2;
           ++i) {
        detail += " | " + fire_parity.mismatches[i];
      }
      // The rendered artifacts are compared line for line regardless of where
      // the input came from: any mismatched line (or count drift, which
      // changes the line set) is a parity failure, not just a report.
      const bool ok =
          events_parity.available && payload_parity.available &&
          fire_parity.available && tables.fatal.empty() &&
          events_parity.emitted_events > 0 &&
          events_parity.mismatched_lines == 0 &&
          payload_parity.mismatched_lines == 0 &&
          fire_parity.mismatched_lines == 0 &&
          events_parity.emitted_events == events_parity.committed_events &&
          events_parity.emitted_keys == events_parity.committed_keys &&
          events_parity.emitted_slots == events_parity.committed_slots &&
          fire_parity.emitted_events == fire_parity.committed_events &&
          fire_parity.emitted_slots == fire_parity.committed_slots;
      if (events_parity.available) {
        std::fprintf(stdout, "[%s] event parity: %s\n", kTool, detail.c_str());
      }
      test.Check(
          ok,
          "events: committed-header parity (ids/keys/types/views/builders)",
          detail);
    }

    if (!PathIsFile(committed / "loc_tokens.gen.hpp")) {
      std::fprintf(stdout,
                   "[%s] SKIP loc parity: committed loc header missing\n",
                   kTool);
    } else {
      LoadOptions options;
      options.repo_root = cli.repo_root;
      options.dump_dir = cli.dump_dir;
      options.vpk_dir = cli.vpk_dir;
      options.vpk_cache = cli.vpk_cache;
      options.allow_env = false;
      const VpkSnapshot snapshot = LoadVpkSnapshot(options);
      const PipelineRun run =
          RunOnce(cli.repo_root, cli.dump_dir, cli.vpk_dir, cli.vpk_cache);
      const LocTable table = BuildLocTable(run.normalized, &snapshot);
      const LocParity parity = CheckCommittedLocParity(table, committed);
      std::string detail =
          "source=" + table.source + ", rebuilt=" +
          (table.rebuilt ? std::string("true") : std::string("false")) +
          ", rows " + std::to_string(parity.emitted_rows) + "/" +
          std::to_string(parity.committed_rows) + ", missing " +
          std::to_string(parity.missing_rows) + ", extra " +
          std::to_string(parity.extra_rows) + ", mismatched lines " +
          std::to_string(parity.mismatched_lines);
      for (std::size_t i = 0; i < parity.mismatches.size() && i < 3; ++i) {
        detail += " | " + parity.mismatches[i];
      }
      if (parity.available) {
        std::fprintf(stdout, "[%s] loc parity: %s\n", kTool, detail.c_str());
      }
      // A rebuilt table is compared line for line, exactly like the committed
      // fallback: a token/internal-hash/kind drift is a real parity failure,
      // not a count to report and ignore.
      const bool ok = parity.available && parity.reason.empty() &&
                      parity.mismatched_lines == 0 && parity.emitted_rows > 0 &&
                      parity.emitted_rows == parity.committed_rows &&
                      parity.missing_rows == 0 && parity.extra_rows == 0;
      test.Check(ok, "loc: committed-header parity (token/internal/kind)",
                 detail);
    }
  }
}
