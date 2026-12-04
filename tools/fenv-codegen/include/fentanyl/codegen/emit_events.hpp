#pragma once
#ifndef FENTANYL_CODEGEN_EMIT_EVENTS_HPP
#define FENTANYL_CODEGEN_EMIT_EVENTS_HPP

// Game-event emitters (events + typed payload views).
//
// Input is the normalized DumpIR `events` table, which the loader fills from
// either `resource/game.gameevents` (VPK / VPK snapshot) or the committed
// host/plugin headers. Rules mirror tools/gen_game_events.py (the reference
// generator) so the artifacts stay drop-in compatible with the current
// sdk/include/dota/generated/game_events.gen.hpp and
// game_event_payloads.gen.hpp:
//
//   * GameEventId / GameEventKey enumerators are PascalCase identifiers derived
//     from the dump spelling, deduplicated in Python's `sorted()` order
//     (`_2`, `_3`, ... suffix) with C++ keywords suffixed by `_`;
//   * GameEventKeyType maps the gameevents value spelling (string/bool/byte/
//     short/long/float/uint64/player/int/player_controller) and reports every
//     unmapped spelling instead of guessing;
//   * kGameEventKeys is sorted by (event id, key hash); kGameEventNames and
//     kGameEventKeyNames are sorted by identifier/name;
//   * every event in the table gets a payload View (identity + Entity even when
//     the event carries no keys), plus ViewFor/ViewOf coverage for every
//     GameEventId member;
//   * every event also gets a fire Params struct + Fire() builder (typed,
//     optional per-key fields packed in table key order into the Ex ring).
//
// Everything is rendered from in-memory tables with an explicit sort, so two
// runs over the same IR produce identical bytes. Artifacts are written under
// the caller's output directory only; nothing here may touch sdk/include.

#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "fentanyl/codegen/ir.hpp"

namespace fentanyl::codegen {

enum class EventFamily : std::uint8_t {
  Events = 0,      // game_events.gen.hpp
  Payloads = 1,    // game_event_payloads.gen.hpp
  FireBuilders = 2, // game_event_fire.gen.hpp (typed Fire builders)
};

const char *ToString(EventFamily family) noexcept;
// `events` / `event-payloads` / `event-fire`.
const char *EventFamilyFlag(EventFamily family) noexcept;
const char *EventArtifactName(EventFamily family) noexcept;
bool ParseEventFamily(std::string_view name, EventFamily &out) noexcept;

// gameevents value spelling -> GameEventKeyType enumerator value. The order and
// numeric values match the committed enum exactly.
enum class EventKeyType : std::uint8_t {
  None = 0,
  String = 1,
  Bool = 2,
  Byte = 3,
  Short = 4,
  Long = 5,
  Float = 6,
  UInt64 = 7,
  Player = 8,
};

const char *ToString(EventKeyType type) noexcept;
// `int` shares `Long`, `player_controller` shares `Player`; anything else is
// `None` (counted as `events_unknown_key_type`).
EventKeyType ClassifyEventKeyType(std::string_view spelling) noexcept;

struct EventKeyRow {
  std::string name;     // dump spelling, preserved verbatim
  std::string raw_type; // gameevents value spelling ("short", "string", ...)
  std::string ident;    // GameEventKey enumerator
  std::uint32_t hash = 0;
  EventKeyType type = EventKeyType::None;
};

struct EventEntry {
  std::string name;
  std::string ident; // GameEventId enumerator
  std::uint32_t id = 0;
  std::vector<EventKeyRow> keys; // sorted by (name, raw_type)
};

struct EventTables {
  std::vector<EventEntry> events;        // sorted by (id, name)
  std::vector<std::string> key_names;    // distinct keys, sorted
  std::vector<std::string> key_idents;   // parallel to key_names
  std::vector<std::uint32_t> key_hashes; // parallel to key_names
  std::uint32_t key_slots = 0;           // event/key rows (kGameEventKeys size)
  std::map<std::string, std::int64_t> counts;
  std::map<std::string, std::int64_t> skips;
  // Non-empty when the reference generator would have raised (FNV-1a 32
  // collision between two event ids or two key names). The artifact is not
  // written in that case.
  std::string fatal;
};

// Resolves both artifacts' tables from a normalized DumpIR. Deterministic:
// input order never influences the result.
EventTables BuildEventTables(const DumpIR &ir);

bool RenderEvents(EventFamily family, const EventTables &tables,
                  std::string &out, std::string &error);

// Renders and writes `<out_dir>/<artifact>`. Returns false (with `error`) on
// I/O failure or when the tables are fatally inconsistent; `bytes_written`
// receives the artifact size.
bool WriteEventArtifact(EventFamily family, const EventTables &tables,
                        const std::filesystem::path &out_dir,
                        std::size_t &bytes_written, std::string &error);

// ---------------------------------------------------------------------------
// Parity against the committed headers
// ---------------------------------------------------------------------------

struct EventParity {
  bool available = false;
  std::string reason;
  // Structural counts read from the committed artifact.
  std::size_t committed_events = 0;
  std::size_t committed_keys = 0;
  std::size_t committed_slots = 0;
  std::size_t emitted_events = 0;
  std::size_t emitted_keys = 0;
  std::size_t emitted_slots = 0;
  // Code-line comparison (comment and blank lines ignored): every enum member,
  // spec row, name row, View member, ViewFor specialisation and static_assert
  // must match the committed artifact line for line.
  std::size_t compared_lines = 0;
  std::size_t mismatched_lines = 0;
  std::vector<std::string> mismatches; // human-readable, capped
};

// Reads sdk/include/dota/generated/{game_events,game_event_payloads}.gen.hpp
// read-only and compares them with the rendered artifact. `committed_dir` is
// the `sdk/include/dota/generated` directory.
EventParity
CheckCommittedEventParity(EventFamily family, const EventTables &tables,
                          const std::filesystem::path &committed_dir);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_EMIT_EVENTS_HPP
