#pragma once
#ifndef FENTANYL_CODEGEN_LUA_VALUES_HPP
#define FENTANYL_CODEGEN_LUA_VALUES_HPP

// Rich Lua gameplay-dump reader: the value half of the reference generator's
// `_parse_lua_table_src` (tools/gen_domain_sdk.py).
//
// lua_scan only records the *keys* of ItemData.ITEMS / AbilityData.ABILITIES /
// HeroData.HEROES / ThreatData.* because the domain-id enums need nothing more.
// The data-driven game database (ItemSpec / AbilitySpec / HeroSpec /
// ThreatSpec) needs the values as well, so this reader builds a small generic
// value tree for the same tables:
//
//   * `| nil | bool | number | string | table`
//   * a table is a source-ordered list of `key = value` fields plus the
//     positional entries of a list literal, exactly like the reference parser
//     (list literals become lists, mixed tables expose their positional run as
//     the `_array` field);
//   * long strings / long comments are skipped like the reference, and a
//     malformed literal never throws (the reader reports `false`).
//
// Values are only interpreted by the caller; nothing is guessed.

#include <cstdint>
#include <filesystem>
#include <map>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace fentanyl::codegen {

namespace fs = std::filesystem;

struct LuaValue {
  enum class Kind : std::uint8_t { Nil, Bool, Number, String, Table };

  Kind kind = Kind::Nil;
  bool boolean = false;
  double number = 0.0;
  std::string string;
  std::vector<std::pair<std::string, LuaValue>> fields; // keyed entries
  std::vector<LuaValue> items;                          // positional entries

  bool IsNil() const noexcept { return kind == Kind::Nil; }
  bool IsNumber() const noexcept { return kind == Kind::Number; }
  bool IsString() const noexcept { return kind == Kind::String; }
  bool IsTable() const noexcept { return kind == Kind::Table; }

  // Python `isinstance(value, list)`: a table literal with no keyed entries.
  bool IsList() const noexcept { return kind == Kind::Table && fields.empty(); }

  // Keyed lookup (first match, source order); nullptr when absent.
  const LuaValue *Find(std::string_view key) const;

  // Python truthiness: nil/false/0/""/empty table are false.
  bool Truthy() const noexcept;

  // `_num_first` / `_num_max`: a number, or the first/largest numeric entry of
  // a positional list. Bools and keyed tables fall back to `fallback`.
  double FirstNumber(double fallback = 0.0) const;
  double MaxNumber(double fallback = 0.0) const;

  // Scalar string value (empty when the value is not a string).
  std::string AsString() const;

  // A single string or the quoted strings of a positional list.
  std::vector<std::string> StringArray() const;

  // Positional entries: the list literal, or the `_array` run of a mixed table.
  const std::vector<LuaValue> &Positions() const;
};

// Parses one Lua table literal (`{ ... }`) at the start of `src`.
bool ParseLuaValue(std::string_view src, LuaValue &out);

// Extracts `variable = { ... }` from `text` and parses the table body.
bool ExtractLuaTableValue(std::string_view text, std::string_view variable,
                          LuaValue &out);

// The gameplay tables the reference reads in `parse_lua_game_dumps`, keyed by
// engine spelling. Empty maps mean the file/table was absent (never guessed).
struct LuaGameDatabase {
  std::map<std::string, LuaValue> items;         // ItemData.ITEMS
  std::map<std::string, LuaValue> save_geometry; // ItemData.SAVE_GEOMETRY
  std::map<std::string, LuaValue> abilities;     // AbilityData.ABILITIES
  std::map<std::string, LuaValue> heroes;        // HeroData.HEROES
  std::map<std::string, std::vector<std::string>> save_kinds; // SAVE_KIND
  std::map<std::string, LuaValue> threat_profiles;            // THREAT_PROFILE
  std::map<std::string, double> tether_ranges;     // THREAT_TETHER_RANGE
  std::map<std::string, LuaValue> threats_on_self; // THREATS_ON_SELF
  std::vector<std::string> files;                  // dump files actually read
  std::string source = "none";                     // lua | none
};

// Loads every rich table from `lua_lib_dir` (empty/absent dir = empty tables).
LuaGameDatabase LoadLuaGameDatabase(const fs::path &lua_lib_dir);

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_LUA_VALUES_HPP
