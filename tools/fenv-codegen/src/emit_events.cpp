#include "fentanyl/codegen/emit_events.hpp"

#include <algorithm>
#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"

// Byte-for-byte port of the two plugin-side renderers in
// tools/gen_game_events.py (`_render_sdk_header`, `_render_payload_header`).
// Identifier assignment, ordering and line layout are part of the contract:
// the parity check compares every code line with the committed artifacts.

namespace fentanyl::codegen {
namespace {

constexpr std::string_view kEventsSource = "resource/game.gameevents";

// Python's `str.isupper()`-driven PascalCase, restricted to the ASCII alphabet
// the dumps actually contain (non-ASCII stays byte-identical).
std::string PascalCase(std::string_view name) {
  std::string out;
  std::string part;
  const auto flush = [&out, &part]() {
    if (part.empty()) {
      return;
    }
    char first = part.front();
    if (first >= 'a' && first <= 'z') {
      first = static_cast<char>(first - 'a' + 'A');
    }
    out.push_back(first);
    out.append(part.begin() + 1, part.end());
    part.clear();
  };
  for (const char c : name) {
    const bool alnum = (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') ||
                       (c >= 'A' && c <= 'Z');
    if (alnum) {
      part.push_back(c);
    } else {
      flush();
    }
  }
  flush();
  if (out.empty()) {
    return "_";
  }
  return out;
}

bool IsCppKeyword(std::string_view ident) {
  static const std::set<std::string_view> kKeywords = {
      "alignas",       "alignof",     "and",
      "and_eq",        "asm",         "auto",
      "bitand",        "bitor",       "bool",
      "break",         "case",        "catch",
      "char",          "char8_t",     "char16_t",
      "char32_t",      "class",       "compl",
      "concept",       "const",       "consteval",
      "constexpr",     "constinit",   "const_cast",
      "continue",      "co_await",    "co_return",
      "co_yield",      "decltype",    "default",
      "delete",        "do",          "double",
      "dynamic_cast",  "else",        "enum",
      "explicit",      "export",      "extern",
      "false",         "float",       "for",
      "friend",        "goto",        "if",
      "inline",        "int",         "long",
      "mutable",       "namespace",   "new",
      "noexcept",      "not",         "not_eq",
      "nullptr",       "operator",    "or",
      "or_eq",         "private",     "protected",
      "public",        "register",    "reinterpret_cast",
      "requires",      "return",      "short",
      "signed",        "sizeof",      "static",
      "static_assert", "static_cast", "struct",
      "switch",        "template",    "this",
      "thread_local",  "throw",       "true",
      "try",           "typedef",     "typeid",
      "typename",      "union",       "unsigned",
      "using",         "virtual",     "void",
      "volatile",      "wchar_t",     "while",
      "xor",           "xor_eq",
  };
  return kKeywords.find(ident) != kKeywords.end();
}

// tools/gen_game_events.py `_dedup_idents`: originals processed in sorted
// order, `_2`/`_3` suffix on collisions, keyword and leading-digit guards.
std::map<std::string, std::string>
DedupIdents(const std::map<std::string, std::string> &want) {
  std::set<std::string> used;
  std::map<std::string, std::string> result;
  for (const auto &[original, desired] : want) {
    std::string base = desired.empty() ? "_" : desired;
    if (!base.empty() && base.front() >= '0' && base.front() <= '9') {
      base.insert(base.begin(), '_');
    }
    if (IsCppKeyword(base)) {
      base.push_back('_');
    }
    std::string ident = base;
    int suffix = 2;
    while (used.find(ident) != used.end()) {
      ident = base + "_" + std::to_string(suffix);
      ++suffix;
    }
    used.insert(ident);
    result[original] = ident;
  }
  return result;
}

// Python `"\\x%02x" % ord(ch)`: per code point, so a non-ASCII code point keeps
// every hex digit Python would print.
std::string CppEscape(std::string_view value) {
  std::string out;
  out.reserve(value.size());
  std::size_t index = 0;
  while (index < value.size()) {
    const unsigned char byte = static_cast<unsigned char>(value[index]);
    std::uint32_t code_point = byte;
    std::size_t width = 1;
    if (byte >= 0xF0) {
      width = 4;
      code_point = byte & 0x07u;
    } else if (byte >= 0xE0) {
      width = 3;
      code_point = byte & 0x0Fu;
    } else if (byte >= 0xC0) {
      width = 2;
      code_point = byte & 0x1Fu;
    }
    if (width > 1) {
      if (index + width > value.size()) {
        width = 1;
        code_point = byte;
      } else {
        for (std::size_t k = 1; k < width; ++k) {
          code_point = (code_point << 6) |
                       (static_cast<unsigned char>(value[index + k]) & 0x3Fu);
        }
      }
    }
    if (width > 1) {
      char buffer[16];
      const int written =
          std::snprintf(buffer, sizeof(buffer), "\\x%02x", code_point);
      if (written > 0) {
        out.append(buffer, static_cast<std::size_t>(written));
      }
      index += width;
      continue;
    }
    const char c = value[index];
    switch (c) {
    case '\\':
      out += "\\\\";
      break;
    case '"':
      out += "\\\"";
      break;
    case '\n':
      out += "\\n";
      break;
    case '\r':
      out += "\\r";
      break;
    case '\t':
      out += "\\t";
      break;
    default:
      if (byte >= 0x20 && byte <= 0x7E) {
        out.push_back(c);
      } else {
        char buffer[16];
        const int written = std::snprintf(buffer, sizeof(buffer), "\\x%02x",
                                          static_cast<unsigned>(byte));
        if (written > 0) {
          out.append(buffer, static_cast<std::size_t>(written));
        }
      }
      break;
    }
    ++index;
  }
  return out;
}

void AppendHex8(std::string &out, std::uint32_t value) {
  char buffer[16];
  const int written = std::snprintf(buffer, sizeof(buffer), "0x%08x",
                                    static_cast<unsigned>(value));
  if (written > 0) {
    out.append(buffer, static_cast<std::size_t>(written));
  }
  out.push_back('u');
}

// dota::events::payload member names that would shadow View itself.
bool PayloadMemberGuard(std::string_view ident) {
  return ident == "Valid" || ident == "Entity" || ident == "From" ||
         ident == "View" || ident == "Raw";
}

std::string OptionType(std::string_view raw_type) {
  if (raw_type == "string") {
    return "fn::Option<Hash32>";
  }
  if (raw_type == "float") {
    return "fn::Option<float>";
  }
  if (raw_type == "bool") {
    return "fn::Option<bool>";
  }
  if (raw_type == "byte") {
    return "fn::Option<uint8_t>";
  }
  return "fn::Option<int64_t>";
}

std::string ReadExpr(std::string_view raw_type, std::string_view ident) {
  if (raw_type == "string") {
    return "detail::ReadString(raw_, k" + std::string(ident) + ")";
  }
  if (raw_type == "float") {
    return "detail::ReadFloat(raw_, k" + std::string(ident) + ")";
  }
  if (raw_type == "bool") {
    return "detail::ReadBool(raw_, k" + std::string(ident) + ")";
  }
  if (raw_type == "byte") {
    return "detail::ReadByte(raw_, k" + std::string(ident) + ")";
  }
  return "detail::ReadInt(raw_, k" + std::string(ident) + ")";
}

const char *kPayloadDetailPrelude =
    "namespace detail {\n"
    "\n"
    "constexpr const GameEventValueAbi* FindPayloadSlot(\n"
    "    const GameEventExAbi* ev, GameEventKey key) noexcept {\n"
    "    if (ev == nullptr)\n"
    "        return nullptr;\n"
    "    const uint32_t want = static_cast<uint32_t>(key);\n"
    "    uint8_t n = ev->value_count;\n"
    "    if (n > kMaxGameEventValues)\n"
    "        n = kMaxGameEventValues;\n"
    "    for (uint8_t k = 0; k < n; ++k) {\n"
    "        if (ev->values[k].key_hash == want)\n"
    "            return &ev->values[k];\n"
    "    }\n"
    "    return nullptr;\n"
    "}\n"
    "\n"
    "constexpr bool IsIntCarried(uint8_t t) noexcept {\n"
    "    return t != static_cast<uint8_t>(GameEventKeyType::Float) &&\n"
    "           t != static_cast<uint8_t>(GameEventKeyType::String) &&\n"
    "           t != static_cast<uint8_t>(GameEventKeyType::None);\n"
    "}\n"
    "\n"
    "inline fn::Option<Hash32> ReadString(const GameEventExAbi* ev, "
    "GameEventKey key) noexcept {\n"
    "    const GameEventValueAbi* slot = FindPayloadSlot(ev, key);\n"
    "    if (slot == nullptr ||\n"
    "        slot->type != static_cast<uint8_t>(GameEventKeyType::String))\n"
    "        return {};\n"
    "    return fn::Option<Hash32>{static_cast<Hash32>(slot->i)};\n"
    "}\n"
    "\n"
    "inline fn::Option<float> ReadFloat(const GameEventExAbi* ev, "
    "GameEventKey key) noexcept {\n"
    "    const GameEventValueAbi* slot = FindPayloadSlot(ev, key);\n"
    "    if (slot == nullptr ||\n"
    "        slot->type != static_cast<uint8_t>(GameEventKeyType::Float))\n"
    "        return {};\n"
    "    return fn::Option<float>{slot->f};\n"
    "}\n"
    "\n"
    "inline fn::Option<bool> ReadBool(const GameEventExAbi* ev, "
    "GameEventKey key) noexcept {\n"
    "    const GameEventValueAbi* slot = FindPayloadSlot(ev, key);\n"
    "    if (slot == nullptr ||\n"
    "        slot->type != static_cast<uint8_t>(GameEventKeyType::Bool))\n"
    "        return {};\n"
    "    return fn::Option<bool>{slot->i != 0};\n"
    "}\n"
    "\n"
    "inline fn::Option<uint8_t> ReadByte(const GameEventExAbi* ev, "
    "GameEventKey key) noexcept {\n"
    "    const GameEventValueAbi* slot = FindPayloadSlot(ev, key);\n"
    "    if (slot == nullptr ||\n"
    "        slot->type != static_cast<uint8_t>(GameEventKeyType::Byte))\n"
    "        return {};\n"
    "    return fn::Option<uint8_t>{static_cast<uint8_t>(slot->i)};\n"
    "}\n"
    "\n"
    "// short/long/int/uint64/player/player_controller all ride the\n"
    "// int64 slot; Float/String/None are rejected instead of aliased.\n"
    "inline fn::Option<int64_t> ReadInt(const GameEventExAbi* ev, "
    "GameEventKey key) noexcept {\n"
    "    const GameEventValueAbi* slot = FindPayloadSlot(ev, key);\n"
    "    if (slot == nullptr || !IsIntCarried(slot->type))\n"
    "        return {};\n"
    "    return fn::Option<int64_t>{slot->i};\n"
    "}\n"
    "\n"
    "}  // namespace detail\n"
    "\n";

bool RenderEventsHeader(const EventTables &tables, std::string &out) {
  out.clear();
  out +=
      "// Auto-generated by tools/fenv-codegen (--emit events). Do not edit.\n";
  out += "// Typed game-event ids/keys parsed from the Dota 2 VPK\n";
  out += "// (";
  out += kEventsSource;
  out += ").\n";
  out += "// Plugin ABI surface: all constexpr, no dynamic init, COFF-safe.\n";
  out += "#pragma once\n";
  out += "\n";
  out += "#include <array>\n";
  out += "#include <cstdint>\n";
  out += "#include <string_view>\n";
  out += "\n";
  out += "namespace dota::game_events {\n";
  out += "\n";
  out += "enum class GameEventId : uint32_t {\n";
  for (const EventEntry &event : tables.events) {
    out += "    ";
    out += event.ident;
    out += " = ";
    AppendHex8(out, event.id);
    out += ",  // \"";
    out += event.name;
    out += "\"\n";
  }
  out += "};\n";
  out += "\n";
  out += "enum class GameEventKey : uint32_t {\n";
  for (std::size_t i = 0; i < tables.key_names.size(); ++i) {
    out += "    ";
    out += tables.key_idents[i];
    out += " = ";
    AppendHex8(out, tables.key_hashes[i]);
    out += ",  // \"";
    out += tables.key_names[i];
    out += "\"\n";
  }
  out += "};\n";
  out += "\n";
  out += "enum class GameEventKeyType : uint8_t {\n";
  out += "    None = 0,\n";
  out += "    String = 1,\n";
  out += "    Bool = 2,\n";
  out += "    Byte = 3,\n";
  out += "    Short = 4,\n";
  out += "    Long = 5,\n";
  out += "    Float = 6,\n";
  out += "    UInt64 = 7,\n";
  out += "    Player = 8,\n";
  out += "};\n";
  out += "\n";
  out += "struct GameEventKeySpec {\n";
  out += "    uint32_t event_id;\n";
  out += "    uint32_t key_hash;\n";
  out += "    GameEventKeyType type;\n";
  out += "};\n";
  out += "\n";

  std::vector<const EventEntry *> by_id;
  by_id.reserve(tables.events.size());
  for (const EventEntry &event : tables.events) {
    by_id.push_back(&event);
  }

  std::string declaration = "inline constexpr std::array<GameEventKeySpec, " +
                            std::to_string(tables.key_slots) +
                            "> kGameEventKeys = {";
  if (tables.key_slots == 0) {
    out += declaration;
    out += "};\n";
  } else {
    out += declaration;
    out += "\n";
    out += "{\n";
    // The reference generator sorts spec rows by (event id, key hash), which is
    // not the per-event name order the payload views use.
    std::vector<std::pair<const EventEntry *, const EventKeyRow *>> specs;
    specs.reserve(tables.key_slots);
    for (const EventEntry *event : by_id) {
      for (const EventKeyRow &key : event->keys) {
        specs.emplace_back(event, &key);
      }
    }
    std::stable_sort(
        specs.begin(), specs.end(),
        [](const std::pair<const EventEntry *, const EventKeyRow *> &lhs,
           const std::pair<const EventEntry *, const EventKeyRow *> &rhs) {
          if (lhs.first->id != rhs.first->id) {
            return lhs.first->id < rhs.first->id;
          }
          return lhs.second->hash < rhs.second->hash;
        });
    for (const auto &[event, key] : specs) {
      out += "    {";
      AppendHex8(out, event->id);
      out += ", ";
      AppendHex8(out, key->hash);
      out += ", GameEventKeyType::";
      out += ToString(key->type);
      out += "},  // ";
      out += event->name;
      out += " / ";
      out += key->name;
      out += "\n";
    }
    out += "}};\n";
  }
  out += "\n";
  out += "struct GameEventNameEntry {\n";
  out += "    GameEventId id;\n";
  out += "    const char* name;\n";
  out += "};\n";
  out += "\n";
  declaration = "inline constexpr std::array<GameEventNameEntry, " +
                std::to_string(tables.events.size()) + "> kGameEventNames = {";
  if (tables.events.empty()) {
    out += declaration;
    out += "};\n";
  } else {
    out += declaration;
    out += "\n";
    out += "{\n";
    for (const EventEntry &event : tables.events) {
      out += "    {GameEventId::";
      out += event.ident;
      out += ", \"";
      out += CppEscape(event.name);
      out += "\"},\n";
    }
    out += "}};\n";
  }
  out += "\n";
  out += "struct GameEventKeyNameEntry {\n";
  out += "    GameEventKey key;\n";
  out += "    const char* name;\n";
  out += "};\n";
  out += "\n";
  declaration = "inline constexpr std::array<GameEventKeyNameEntry, " +
                std::to_string(tables.key_names.size()) +
                "> kGameEventKeyNames = {";
  if (tables.key_names.empty()) {
    out += declaration;
    out += "};\n";
  } else {
    out += declaration;
    out += "\n";
    out += "{\n";
    for (std::size_t i = 0; i < tables.key_names.size(); ++i) {
      out += "    {GameEventKey::";
      out += tables.key_idents[i];
      out += ", \"";
      out += CppEscape(tables.key_names[i]);
      out += "\"},\n";
    }
    out += "}};\n";
  }
  out += "\n";
  out +=
      "constexpr const GameEventKeySpec* FindGameEventKey(GameEventId event,\n";
  out += "                                                 GameEventKey key) "
         "noexcept {\n";
  out += "    const uint32_t want_event = static_cast<uint32_t>(event);\n";
  out += "    const uint32_t want_key = static_cast<uint32_t>(key);\n";
  out += "    for (const auto& spec : kGameEventKeys) {\n";
  out +=
      "        if (spec.event_id == want_event && spec.key_hash == want_key)\n";
  out += "            return &spec;\n";
  out += "    }\n";
  out += "    return nullptr;\n";
  out += "}\n";
  out += "\n";
  out += "constexpr std::string_view GameEventName(GameEventId event) noexcept "
         "{\n";
  out += "    for (const auto& entry : kGameEventNames) {\n";
  out += "        if (entry.id == event)\n";
  out += "            return std::string_view(entry.name);\n";
  out += "    }\n";
  out += "    return std::string_view{};\n";
  out += "}\n";
  out += "\n";
  out += "constexpr std::string_view GameEventKeyName(GameEventKey key) "
         "noexcept {\n";
  out += "    for (const auto& entry : kGameEventKeyNames) {\n";
  out += "        if (entry.key == key)\n";
  out += "            return std::string_view(entry.name);\n";
  out += "    }\n";
  out += "    return std::string_view{};\n";
  out += "}\n";
  out += "\n";
  out += "}  // namespace dota::game_events\n";
  return true;
}

bool RenderPayloadHeader(const EventTables &tables, std::string &out,
                         std::string &error) {
  out.clear();
  // Every event gets a View; the payload namespace mirrors GameEventId.
  std::vector<const EventEntry *> selected;
  selected.reserve(tables.events.size());
  for (const EventEntry &event : tables.events) {
    selected.push_back(&event);
  }
  std::sort(selected.begin(), selected.end(),
            [](const EventEntry *lhs, const EventEntry *rhs) {
              return lhs->ident < rhs->ident;
            });
  if (selected.size() != tables.events.size()) {
    error = "payload coverage mismatch";
    return false;
  }

  out += "// Auto-generated by tools/fenv-codegen (--emit event-payloads). Do "
         "not edit.\n";
  out += "// Typed payload views over GameEventExAbi for all " +
         std::to_string(selected.size()) + " Dota game events\n";
  out += "// (" + std::to_string(tables.key_slots) + " key slots, " +
         std::to_string(tables.key_names.size()) +
         " distinct keys). Use payload::ViewFor<GameEventId::X>::Type\n";
  out += "// or events::From<payload::DotaPlayerKill::View>(view).\n";
  out += "// Plugin ABI surface: all constexpr/inline, no dynamic init,\n";
  out += "// no strings, no CRT, COFF-safe. No new ABI: views only read\n";
  out += "// GameEventExAbi payloads posted through the existing Ex ring.\n";
  out += "#pragma once\n";
  out += "\n";
  out += "#include <cstdint>\n";
  out += "#include <type_traits>\n";
  out += "\n";
  out += "#include \"dota/generated/game_events.gen.hpp\"\n";
  out += "#include \"dota/types.hpp\"\n";
  out += "#include \"fn/core_stl.hpp\"\n";
  out += "\n";
  out += "namespace dota::events::payload {\n";
  out += "\n";
  out += "// game_events enums live in dota::game_events; events.hpp only\n";
  out += "// re-exports them after this header, so import them here.\n";
  out += "using game_events::GameEventId;\n";
  out += "using game_events::GameEventKey;\n";
  out += "using game_events::GameEventKeyType;\n";
  out += "\n";
  out += kPayloadDetailPrelude;

  for (const EventEntry *event : selected) {
    out += "namespace ";
    out += event->ident;
    out += " {\n";
    out += "inline constexpr GameEventId kEvent = GameEventId::";
    out += event->ident;
    out += ";\n";
    out += "inline constexpr uint32_t kKeyCount = " +
           std::to_string(event->keys.size()) + "u;\n";
    for (const EventKeyRow &key : event->keys) {
      out += "inline constexpr GameEventKey k";
      out += key.ident;
      out += " = GameEventKey::";
      out += key.ident;
      out += ";\n";
    }
    out += "\n";
    out += "struct View {\n";
    out += "    const GameEventExAbi* raw_ = nullptr;\n";
    out += "    constexpr View() noexcept = default;\n";
    out += "    constexpr explicit View(const GameEventExAbi* raw) noexcept\n";
    out += "        : raw_(raw) {}\n";
    out += "    static constexpr View From(const GameEventExAbi* raw) noexcept "
           "{\n";
    out += "        return View(raw);\n";
    out += "    }\n";
    out += "    constexpr bool Valid() const noexcept {\n";
    out += "        return raw_ != nullptr &&\n";
    out += "               raw_->name == static_cast<uint32_t>(kEvent);\n";
    out += "    }\n";
    out += "    constexpr Handle Entity() const noexcept {\n";
    out += "        return raw_ != nullptr ? raw_->entity : Handle{};\n";
    out += "    }\n";
    for (const EventKeyRow &key : event->keys) {
      std::string method = key.ident;
      if (PayloadMemberGuard(method)) {
        method.push_back('_');
      }
      out += "    " + OptionType(key.raw_type) + " " + method +
             "() const noexcept { return " + ReadExpr(key.raw_type, key.ident) +
             "; }\n";
    }
    out += "};\n";
    out += "\n";
    out += "static_assert(std::is_trivially_copyable_v<View>);\n";
    out += "\n";
    out += "}  // namespace ";
    out += event->ident;
    out += "\n";
    out += "\n";
  }

  out += "template <GameEventId Id> struct ViewFor;\n";
  out += "\n";
  for (const EventEntry *event : selected) {
    out += "template <> struct ViewFor<GameEventId::";
    out += event->ident;
    out += "> { using Type = ";
    out += event->ident;
    out += "::View; };\n";
  }
  out += "\n";
  out +=
      "template <GameEventId Id> using ViewOf = typename ViewFor<Id>::Type;\n";
  out += "\n";
  out += "inline constexpr uint32_t kPayloadEventCount = " +
         std::to_string(selected.size()) + "u;\n";
  out += "inline constexpr uint32_t kPayloadKeySlotCount = " +
         std::to_string(tables.key_slots) + "u;\n";
  out += "\n";
  for (const EventEntry *event : selected) {
    out += "static_assert(std::is_same_v<ViewFor<GameEventId::";
    out += event->ident;
    out += ">::Type, ";
    out += event->ident;
    out += "::View>);\n";
  }
  out += "\n";
  out += "}  // namespace dota::events::payload\n";
  return true;
}

// Maps a gameevents value spelling to the Params field type. Mirrors
// OptionType(): every int-carried spelling shares int64_t, exactly like the
// payload View reads it.
std::string FireParamType(std::string_view raw_type) {
  if (raw_type == "string") {
    return "Hash32";
  }
  if (raw_type == "float") {
    return "float";
  }
  if (raw_type == "bool") {
    return "bool";
  }
  if (raw_type == "byte") {
    return "uint8_t";
  }
  return "int64_t";
}

// Emits the slot-pack expression for one optional field. String/Float/Bool
// go through the dedicated Make* helpers (Float cannot pass through the
// int64 MakeValue); every int-carried spelling keeps its own
// GameEventKeyType tag so a round-trip reads back with the spec type.
std::string FirePackExpr(std::string_view raw_type, std::string_view ident,
                         std::string_view field) {
  const std::string key = "GameEventKey::" + std::string(ident);
  const std::string val = "params." + std::string(field) + ".Value()";
  if (raw_type == "string") {
    return "MakeStringHash(" + key + ", " + val + ")";
  }
  if (raw_type == "float") {
    return "MakeFloat(" + key + ", " + val + ")";
  }
  if (raw_type == "bool") {
    return "MakeBool(" + key + ", " + val + ")";
  }
  std::string tag = "Long";
  if (raw_type == "byte") {
    tag = "Byte";
  } else if (raw_type == "short") {
    tag = "Short";
  } else if (raw_type == "uint64") {
    tag = "UInt64";
  } else if (raw_type == "player" || raw_type == "player_controller") {
    tag = "Player";
  }
  return "MakeValue(" + key + ", " + val + ", GameEventKeyType::" + tag + ")";
}

// A Params field must not hide the entity member or the struct/Fire names;
// key idents that would do that (or collide with View method names, kept
// identical so View and Params agree) get the same trailing-underscore guard.
bool FireMemberGuard(std::string_view ident) {
  return PayloadMemberGuard(ident) || ident == "Params" || ident == "Fire" ||
         ident == "entity";
}

bool RenderFireHeader(const EventTables &tables, std::string &out,
                      std::string &error) {
  (void)error;
  out.clear();
  // Every event gets a Fire builder; namespaces mirror GameEventId, exactly
  // like the payload views, so fire::<Event> and payload::<Event> agree.
  std::vector<const EventEntry *> selected;
  selected.reserve(tables.events.size());
  for (const EventEntry &event : tables.events) {
    selected.push_back(&event);
  }
  std::sort(selected.begin(), selected.end(),
            [](const EventEntry *lhs, const EventEntry *rhs) {
              return lhs->ident < rhs->ident;
            });

  out += "// Auto-generated by tools/fenv-codegen (--emit event-fire). Do "
         "not edit.\n";
  out += "// Typed Fire builders over GameEventExAbi for all " +
         std::to_string(selected.size()) + " Dota game events\n";
  out += "// (" + std::to_string(tables.key_slots) + " key slots, " +
         std::to_string(tables.key_names.size()) +
         " distinct keys). Use fire::<Event>::Fire({...}) to post.\n";
  out += "// Plugin ABI surface: all constexpr/inline, no dynamic init,\n";
  out += "// no strings, no CRT, COFF-safe. No new ABI: builders pack slots\n";
  out += "// and call the existing events::Fire bridge verb.\n";
  out += "#pragma once\n";
  out += "\n";
  out += "#include <cstdint>\n";
  out += "#include <span>\n";
  out += "\n";
  out += "#include \"dota/events.hpp\"\n";
  out += "#include \"dota/generated/game_event_payloads.gen.hpp\"\n";
  out += "\n";
  out += "namespace dota::events::fire {\n";
  out += "\n";

  for (const EventEntry *event : selected) {
    out += "namespace ";
    out += event->ident;
    out += " {\n";
    out += "inline constexpr GameEventId kEvent = GameEventId::";
    out += event->ident;
    out += ";\n";
    out += "inline constexpr uint32_t kKeyCount = " +
           std::to_string(event->keys.size()) + "u;\n";
    out += "static_assert(kKeyCount <= kMaxGameEventValues,\n";
    out += "              \"fire: event exceeds Ex ring payload slots\");\n";
    for (const EventKeyRow &key : event->keys) {
      std::string field = key.ident;
      if (FireMemberGuard(field)) {
        field.push_back('_');
      }
      out += "inline constexpr GameEventKey k";
      out += field;
      out += " = GameEventKey::";
      out += key.ident;
      out += ";\n";
    }
    out += "struct Params {\n";
    out += "    Handle entity{};\n";
    for (const EventKeyRow &key : event->keys) {
      std::string field = key.ident;
      if (FireMemberGuard(field)) {
        field.push_back('_');
      }
      out += "    fn::Option<" + FireParamType(key.raw_type) + "> " + field +
             "{};\n";
    }
    out += "};\n";
    if (event->keys.empty()) {
      out += "inline bool Fire(const Params& params) noexcept {\n";
      out += "    return ::dota::events::Fire(kEvent, params.entity, {});\n";
      out += "}\n";
    } else {
      out += "inline bool Fire(const Params& params) noexcept {\n";
      out += "    GameEventValueAbi slots[kKeyCount]{};\n";
      out += "    size_t n = 0;\n";
      for (const EventKeyRow &key : event->keys) {
        std::string field = key.ident;
        if (FireMemberGuard(field)) {
          field.push_back('_');
        }
        out += "    if (params." + field + ".HasValue()) {\n";
        out += "        slots[n] = " +
               FirePackExpr(key.raw_type, key.ident, field) + ";\n";
        out += "        ++n;\n";
        out += "    }\n";
      }
      out += "    return ::dota::events::Fire(\n";
      out += "        kEvent, params.entity,\n";
      out += "        std::span<const GameEventValueAbi>(slots, n));\n";
      out += "}\n";
    }
    // Compile-time cross-check: the fire builder and the payload view of one
    // event always cover the same keys. A VPK drift that changes one table
    // without regenerating the other fails the build, not a match at runtime.
    out += "static_assert(payload::";
    out += event->ident;
    out += "::kKeyCount == kKeyCount,\n";
    out += "              \"fire/payload key drift: regenerate\");\n";
    out += "\n";
    out += "}  // namespace ";
    out += event->ident;
    out += "\n";
    out += "\n";
  }

  out += "inline constexpr uint32_t kFireEventCount = " +
         std::to_string(selected.size()) + "u;\n";
  out += "inline constexpr uint32_t kFireKeySlotCount = " +
         std::to_string(tables.key_slots) + "u;\n";
  out += "\n";
  out += "}  // namespace dota::events::fire\n";
  return true;
}

// ---------------------------------------------------------------------------
// Committed-header parity helpers
// ---------------------------------------------------------------------------

// Drops `//` comment lines and blank lines; the remainder is the artifact's
// code surface.
std::vector<std::string> CodeLines(std::string_view text) {
  std::vector<std::string> lines;
  std::size_t start = 0;
  while (start < text.size()) {
    std::size_t end = text.find('\n', start);
    if (end == std::string_view::npos) {
      end = text.size();
    }
    std::string_view line = text.substr(start, end - start);
    if (!line.empty() && line.back() == '\r') {
      line.remove_suffix(1);
    }
    std::size_t first = 0;
    while (first < line.size() && (line[first] == ' ' || line[first] == '\t')) {
      ++first;
    }
    const std::string_view trimmed = line.substr(first);
    if (!trimmed.empty() && !trimmed.starts_with("//")) {
      lines.emplace_back(trimmed);
    }
    if (end == text.size()) {
      break;
    }
    start = end + 1;
  }
  return lines;
}

std::size_t CountEnumMembers(std::string_view text, std::string_view start,
                             std::string_view stop) {
  const std::size_t from = text.find(start);
  if (from == std::string_view::npos) {
    return 0;
  }
  const std::size_t to = text.find(stop, from + start.size());
  if (to == std::string_view::npos) {
    return 0;
  }
  const std::string_view body =
      text.substr(from + start.size(), to - from - start.size());
  std::size_t count = 0;
  std::size_t index = 0;
  while (index < body.size()) {
    const std::size_t end = body.find('\n', index);
    const std::string_view line =
        body.substr(index, end == std::string_view::npos ? body.size() - index
                                                         : end - index);
    const std::size_t eq = line.find(" = 0x");
    if (eq != std::string_view::npos && eq > 0) {
      count += 1;
    }
    if (end == std::string_view::npos) {
      break;
    }
    index = end + 1;
  }
  return count;
}

std::size_t FindArraySize(std::string_view text, std::string_view needle) {
  const std::size_t at = text.find(needle);
  if (at == std::string_view::npos) {
    return 0;
  }
  std::size_t cursor = at + needle.size();
  std::size_t value = 0;
  bool any = false;
  while (cursor < text.size() && text[cursor] >= '0' && text[cursor] <= '9') {
    value = value * 10 + static_cast<std::size_t>(text[cursor] - '0');
    any = true;
    ++cursor;
  }
  return any ? value : 0;
}

} // namespace

const char *ToString(EventFamily family) noexcept {
  switch (family) {
  case EventFamily::Events:
    return "events";
  case EventFamily::Payloads:
    return "payloads";
  case EventFamily::FireBuilders:
    return "fire-builders";
  }
  return "events";
}

const char *EventFamilyFlag(EventFamily family) noexcept {
  switch (family) {
  case EventFamily::Events:
    return "events";
  case EventFamily::Payloads:
    return "event-payloads";
  case EventFamily::FireBuilders:
    return "event-fire";
  }
  return "events";
}

const char *EventArtifactName(EventFamily family) noexcept {
  switch (family) {
  case EventFamily::Events:
    return "game_events.gen.hpp";
  case EventFamily::Payloads:
    return "game_event_payloads.gen.hpp";
  case EventFamily::FireBuilders:
    return "game_event_fire.gen.hpp";
  }
  return "game_events.gen.hpp";
}

bool ParseEventFamily(std::string_view name, EventFamily &out) noexcept {
  if (name == "events") {
    out = EventFamily::Events;
    return true;
  }
  if (name == "event-payloads") {
    out = EventFamily::Payloads;
    return true;
  }
  if (name == "event-fire") {
    out = EventFamily::FireBuilders;
    return true;
  }
  return false;
}

const char *ToString(EventKeyType type) noexcept {
  switch (type) {
  case EventKeyType::None:
    return "None";
  case EventKeyType::String:
    return "String";
  case EventKeyType::Bool:
    return "Bool";
  case EventKeyType::Byte:
    return "Byte";
  case EventKeyType::Short:
    return "Short";
  case EventKeyType::Long:
    return "Long";
  case EventKeyType::Float:
    return "Float";
  case EventKeyType::UInt64:
    return "UInt64";
  case EventKeyType::Player:
    return "Player";
  }
  return "None";
}

EventKeyType ClassifyEventKeyType(std::string_view spelling) noexcept {
  if (spelling == "string") {
    return EventKeyType::String;
  }
  if (spelling == "bool") {
    return EventKeyType::Bool;
  }
  if (spelling == "byte") {
    return EventKeyType::Byte;
  }
  if (spelling == "short") {
    return EventKeyType::Short;
  }
  if (spelling == "long" || spelling == "int") {
    return EventKeyType::Long;
  }
  if (spelling == "float") {
    return EventKeyType::Float;
  }
  if (spelling == "uint64") {
    return EventKeyType::UInt64;
  }
  if (spelling == "player" || spelling == "player_controller") {
    return EventKeyType::Player;
  }
  return EventKeyType::None;
}

EventTables BuildEventTables(const DumpIR &ir) {
  EventTables tables;

  // Distinct key spellings first: identifiers are assigned over the union so
  // game_events.gen.hpp and game_event_payloads.gen.hpp always agree.
  std::vector<const EventIR *> unique_events;
  std::set<std::string> key_name_set;
  std::map<std::string, std::string> want_event_idents;
  std::map<std::string, std::string> want_key_idents;
  std::set<std::string> seen_names;
  unique_events.reserve(ir.events.size());
  for (const EventIR &event : ir.events) {
    if (!seen_names.insert(event.name).second) {
      tables.skips["duplicate_events"] += 1;
      continue;
    }
    unique_events.push_back(&event);
    want_event_idents[event.name] = PascalCase(event.name);
    for (const auto &[key, raw_type] : event.keys) {
      (void)raw_type;
      key_name_set.insert(key);
    }
  }
  for (const std::string &key : key_name_set) {
    want_key_idents[key] = PascalCase(key);
  }
  const std::map<std::string, std::string> event_idents =
      DedupIdents(want_event_idents);
  const std::map<std::string, std::string> key_idents =
      DedupIdents(want_key_idents);

  std::vector<EventEntry> events;
  events.reserve(unique_events.size());
  for (const EventIR *source : unique_events) {
    EventEntry event;
    event.name = source->name;
    event.id = source->hash;
    event.ident = event_idents.at(source->name);
    for (const auto &[key, raw_type] : source->keys) {
      EventKeyRow row;
      row.name = key;
      row.raw_type = raw_type;
      row.hash = Fnv1a32(key);
      row.type = ClassifyEventKeyType(raw_type);
      if (row.type == EventKeyType::None) {
        tables.skips["events_unknown_key_type"] += 1;
      }
      const auto ident = key_idents.find(key);
      row.ident = ident == key_idents.end() ? PascalCase(key) : ident->second;
      event.keys.push_back(std::move(row));
    }
    std::stable_sort(event.keys.begin(), event.keys.end(),
                     [](const EventKeyRow &lhs, const EventKeyRow &rhs) {
                       return lhs.name < rhs.name;
                     });
    tables.key_slots += static_cast<std::uint32_t>(event.keys.size());
    events.push_back(std::move(event));
  }
  std::sort(events.begin(), events.end(),
            [](const EventEntry &lhs, const EventEntry &rhs) {
              if (lhs.id != rhs.id) {
                return lhs.id < rhs.id;
              }
              return lhs.name < rhs.name;
            });

  // The reference generator raises on a hash collision; refuse to emit instead
  // of silently dropping an identifier.
  for (std::size_t i = 1; i < events.size(); ++i) {
    if (events[i].id == events[i - 1].id) {
      tables.fatal = "FNV-1a collision: \"" + events[i - 1].name + "\" and \"" +
                     events[i].name + "\" share the event id";
      break;
    }
  }
  tables.events = std::move(events);

  for (const std::string &key : key_name_set) {
    tables.key_names.push_back(key);
    tables.key_idents.push_back(key_idents.at(key));
    tables.key_hashes.push_back(Fnv1a32(key));
  }
  {
    std::map<std::uint32_t, std::string> seen_hashes;
    for (std::size_t i = 0; i < tables.key_names.size(); ++i) {
      const auto [it, inserted] =
          seen_hashes.emplace(tables.key_hashes[i], tables.key_names[i]);
      if (!inserted && tables.fatal.empty()) {
        tables.fatal = "FNV-1a collision: \"" + it->second + "\" and \"" +
                       tables.key_names[i] + "\" share the key hash";
      }
    }
  }

  tables.counts["events"] = static_cast<std::int64_t>(tables.events.size());
  tables.counts["event_keys"] =
      static_cast<std::int64_t>(tables.key_names.size());
  tables.counts["event_key_slots"] =
      static_cast<std::int64_t>(tables.key_slots);
  return tables;
}

bool RenderEvents(EventFamily family, const EventTables &tables,
                  std::string &out, std::string &error) {
  error.clear();
  if (!tables.fatal.empty()) {
    error = tables.fatal;
    out.clear();
    return false;
  }
  switch (family) {
  case EventFamily::Events:
    return RenderEventsHeader(tables, out);
  case EventFamily::Payloads:
    return RenderPayloadHeader(tables, out, error);
  case EventFamily::FireBuilders:
    return RenderFireHeader(tables, out, error);
  }
  error = "unknown event family";
  return false;
}

bool WriteEventArtifact(EventFamily family, const EventTables &tables,
                        const std::filesystem::path &out_dir,
                        std::size_t &bytes_written, std::string &error) {
  std::string text;
  if (!RenderEvents(family, tables, text, error)) {
    return false;
  }
  if (!WriteFileBytes(out_dir / EventArtifactName(family), text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

EventParity
CheckCommittedEventParity(EventFamily family, const EventTables &tables,
                          const std::filesystem::path &committed_dir) {
  EventParity parity;
  const std::filesystem::path path = committed_dir / EventArtifactName(family);
  std::string committed;
  std::string error;
  if (!ReadTextFileUtf8(path, committed, error)) {
    parity.reason = "cannot read " + PathForLog(path);
    return parity;
  }
  committed = NormalizeNewlines(committed);

  std::string emitted;
  if (!RenderEvents(family, tables, emitted, error)) {
    parity.reason = error;
    return parity;
  }
  emitted = NormalizeNewlines(emitted);

  const std::vector<std::string> expected = CodeLines(committed);
  const std::vector<std::string> actual = CodeLines(emitted);
  parity.compared_lines = expected.size();
  if (expected.size() != actual.size()) {
    parity.mismatches.push_back("line count: committed " +
                                std::to_string(expected.size()) +
                                " vs emitted " + std::to_string(actual.size()));
  }
  const std::size_t shared = std::min(expected.size(), actual.size());
  for (std::size_t i = 0; i < shared; ++i) {
    if (expected[i] == actual[i]) {
      continue;
    }
    parity.mismatched_lines += 1;
    if (parity.mismatches.size() < 8) {
      parity.mismatches.push_back("line " + std::to_string(i + 1) +
                                  ": committed `" + expected[i] +
                                  "` vs emitted `" + actual[i] + "`");
    }
  }
  parity.mismatched_lines += expected.size() - shared;

  if (family == EventFamily::Events) {
    parity.committed_events = CountEnumMembers(
        committed, "enum class GameEventId : uint32_t {", "};");
    parity.committed_keys = CountEnumMembers(
        committed, "enum class GameEventKey : uint32_t {", "};");
    parity.committed_slots =
        FindArraySize(committed, "std::array<GameEventKeySpec, ");
    parity.emitted_events = tables.events.size();
    parity.emitted_keys = tables.key_names.size();
    parity.emitted_slots = tables.key_slots;
  } else if (family == EventFamily::Payloads) {
    parity.committed_events = FindArraySize(committed, "kPayloadEventCount = ");
    parity.committed_slots =
        FindArraySize(committed, "kPayloadKeySlotCount = ");
    parity.emitted_events = tables.events.size();
    parity.emitted_slots = tables.key_slots;
  } else {
    parity.committed_events = FindArraySize(committed, "kFireEventCount = ");
    parity.committed_slots =
        FindArraySize(committed, "kFireKeySlotCount = ");
    parity.emitted_events = tables.events.size();
    parity.emitted_slots = tables.key_slots;
  }
  parity.available = true;
  return parity;
}

} // namespace fentanyl::codegen
