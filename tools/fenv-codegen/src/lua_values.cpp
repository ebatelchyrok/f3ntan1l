// Rich Lua gameplay-dump reader. See lua_values.hpp for the contract.

#include "lua_values.hpp"

#include <cmath>
#include <cstddef>
#include <string>
#include <string_view>
#include <utility>

#include "fentanyl/codegen/text_io.hpp"
#include "lua_fallback.hpp"
#include "lua_scan.hpp"

namespace fentanyl::codegen {
namespace {

constexpr std::size_t kMaxDepth = 96;

bool IsIdentStart(char c) noexcept {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_';
}

bool IsIdentChar(char c) noexcept {
  return IsIdentStart(c) || (c >= '0' && c <= '9');
}

bool IsDigit(char c) noexcept { return c >= '0' && c <= '9'; }

std::string NumberKey(double value) {
  if (std::isfinite(value) && value == std::trunc(value) && value >= -9.0e15 &&
      value <= 9.0e15) {
    return std::to_string(static_cast<long long>(value));
  }
  return std::to_string(value);
}

// Recursive-descent port of `_parse_lua_table_src`.
class ValueParser {
public:
  explicit ValueParser(std::string_view source) : source_(source) {}

  bool ParseDocument(LuaValue &out) { return ParseValue(out, 0); }

private:
  bool AtEnd() const noexcept { return pos_ >= source_.size(); }
  char Peek() const noexcept { return source_[pos_]; }
  std::size_t Position() const noexcept { return pos_; }
  void Restore(std::size_t at) noexcept { pos_ = at; }
  void Advance() noexcept { ++pos_; }

  bool Consume(char expected) noexcept {
    if (!AtEnd() && Peek() == expected) {
      Advance();
      return true;
    }
    return false;
  }

  void SkipLineComment() {
    while (!AtEnd() && Peek() != '\n') {
      Advance();
    }
  }

  void SkipBlockComment() {
    const std::size_t close = source_.find("]]", pos_);
    pos_ = close == std::string_view::npos ? source_.size() : close + 2;
  }

  // Python `skip_ws`: whitespace, `,`, `;` and comments.
  void SkipSpace() {
    while (!AtEnd()) {
      const char c = Peek();
      if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == ',' ||
          c == ';') {
        Advance();
        continue;
      }
      if (c == '-' && pos_ + 1 < source_.size() && source_[pos_ + 1] == '-') {
        if (pos_ + 3 < source_.size() && source_[pos_ + 2] == '[' &&
            source_[pos_ + 3] == '[') {
          SkipBlockComment();
        } else {
          SkipLineComment();
        }
        continue;
      }
      break;
    }
  }

  bool ParseString(std::string &out) {
    const char quote = Peek();
    Advance();
    out.clear();
    while (!AtEnd()) {
      const char c = Peek();
      if (c == '\\' && pos_ + 1 < source_.size()) {
        out.push_back(source_[pos_ + 1]);
        pos_ += 2;
        continue;
      }
      if (c == quote) {
        Advance();
        return true;
      }
      out.push_back(c);
      Advance();
    }
    return false;
  }

  // `-?(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?` - the reference's number regex.
  // Only consumes when the whole pattern matches at `pos_`.
  bool TryParseNumber(double &out) {
    std::size_t index = pos_;
    const std::size_t size = source_.size();
    bool negative = false;
    if (index < size && source_[index] == '-') {
      negative = true;
      ++index;
    }
    std::size_t int_digits = 0;
    while (index < size && IsDigit(source_[index])) {
      ++index;
      ++int_digits;
    }
    std::size_t frac_digits = 0;
    if (index < size && source_[index] == '.') {
      ++index;
      while (index < size && IsDigit(source_[index])) {
        ++index;
        ++frac_digits;
      }
    }
    if (int_digits == 0 && frac_digits == 0) {
      return false;
    }
    bool has_exponent = false;
    int exponent = 0;
    bool exponent_negative = false;
    if (index < size && (source_[index] == 'e' || source_[index] == 'E')) {
      ++index;
      if (index < size && (source_[index] == '+' || source_[index] == '-')) {
        exponent_negative = source_[index] == '-';
        ++index;
      }
      std::size_t exp_digits = 0;
      while (index < size && IsDigit(source_[index])) {
        exponent = exponent * 10 + (source_[index] - '0');
        if (exponent > 100000) {
          exponent = 100000;
        }
        ++index;
        ++exp_digits;
      }
      if (exp_digits == 0) {
        return false; // not a number: the `e` belongs to the next token
      }
      has_exponent = true;
    }

    // Manual value construction keeps the result locale independent.
    double value = 0.0;
    std::size_t cursor = pos_;
    if (negative) {
      ++cursor;
    }
    bool fraction = false;
    double scale = 0.1;
    for (; cursor < index; ++cursor) {
      const char c = source_[cursor];
      if (c == '.') {
        fraction = true;
        continue;
      }
      if (!IsDigit(c)) {
        break; // exponent marker; handled below
      }
      if (fraction) {
        value += static_cast<double>(c - '0') * scale;
        scale *= 0.1;
      } else {
        value = value * 10.0 + static_cast<double>(c - '0');
      }
    }
    if (has_exponent) {
      double factor = 1.0;
      for (int i = 0; i < exponent && i < 400; ++i) {
        factor *= 10.0;
      }
      value = exponent_negative ? value / factor : value * factor;
    }
    out = negative ? -value : value;
    pos_ = index;
    return true;
  }

  bool ParseTable(LuaValue &out, int depth) {
    if (depth > static_cast<int>(kMaxDepth)) {
      pos_ = source_.size();
      return false;
    }
    if (!Consume('{')) {
      return false;
    }
    out = LuaValue{};
    out.kind = LuaValue::Kind::Table;
    std::vector<LuaValue> positional;
    bool have_keys = false;
    for (;;) {
      SkipSpace();
      if (AtEnd()) {
        return false;
      }
      if (Peek() == '}') {
        Advance();
        break;
      }
      if (Peek() == '[') {
        Advance();
        SkipSpace();
        LuaValue key;
        ParseValue(key, depth + 1);
        SkipSpace();
        Consume(']');
        SkipSpace();
        Consume('='); // a bare `[expr]` entry still stores its value
        LuaValue value;
        ParseValue(value, depth + 1);
        std::string name;
        if (key.kind == LuaValue::Kind::String) {
          name = key.string;
        } else if (key.kind == LuaValue::Kind::Number) {
          name = NumberKey(key.number);
        } else if (key.kind == LuaValue::Kind::Bool) {
          name = key.boolean ? "true" : "false";
        } else {
          continue;
        }
        out.fields.emplace_back(std::move(name), std::move(value));
        have_keys = true;
        continue;
      }
      if (IsIdentStart(Peek())) {
        const std::size_t saved = pos_;
        std::string name;
        while (!AtEnd() && IsIdentChar(Peek())) {
          name.push_back(Peek());
          Advance();
        }
        SkipSpace();
        if (Consume('=')) {
          LuaValue value;
          ParseValue(value, depth + 1);
          out.fields.emplace_back(std::move(name), std::move(value));
          have_keys = true;
          continue;
        }
        Restore(saved); // a bare token is a positional value
      }
      LuaValue value;
      ParseValue(value, depth + 1);
      positional.push_back(std::move(value));
    }
    if (have_keys && !positional.empty()) {
      LuaValue array;
      array.kind = LuaValue::Kind::Table;
      array.items = std::move(positional);
      out.fields.emplace_back("_array", std::move(array));
    } else if (!have_keys) {
      out.items = std::move(positional);
    }
    return true;
  }

  bool ParseValue(LuaValue &out, int depth) {
    if (depth > static_cast<int>(kMaxDepth)) {
      pos_ = source_.size();
      out = LuaValue{};
      return false;
    }
    SkipSpace();
    if (AtEnd()) {
      out = LuaValue{};
      return false;
    }
    const char c = Peek();
    if (c == '{') {
      return ParseTable(out, depth);
    }
    if (c == '"' || c == '\'') {
      out = LuaValue{};
      out.kind = LuaValue::Kind::String;
      return ParseString(out.string);
    }
    double number = 0.0;
    if (TryParseNumber(number)) {
      out = LuaValue{};
      out.kind = LuaValue::Kind::Number;
      out.number = number;
      return true;
    }
    if (IsIdentStart(c)) {
      const std::size_t start = pos_;
      while (!AtEnd() && (IsIdentChar(Peek()) || Peek() == '.')) {
        Advance();
      }
      const std::string_view token = source_.substr(start, Position() - start);
      out = LuaValue{};
      if (token == "true") {
        out.kind = LuaValue::Kind::Bool;
        out.boolean = true;
        return true;
      }
      if (token == "false") {
        out.kind = LuaValue::Kind::Bool;
        out.boolean = false;
        return true;
      }
      if (token == "nil") {
        return true;
      }
      out.kind = LuaValue::Kind::String;
      out.string.assign(token);
      return true;
    }
    Advance(); // unknown punctuation: consume one byte and resynchronize
    out = LuaValue{};
    return true;
  }

  std::string_view source_;
  std::size_t pos_ = 0;
};

const std::vector<LuaValue> &EmptyValues() {
  static const std::vector<LuaValue> empty;
  return empty;
}

void LoadTable(const fs::path &dir, const char *file, const char *variable,
               std::map<std::string, LuaValue> &out,
               std::vector<std::string> &files) {
  std::string text;
  std::string error;
  if (!ReadTextFileUtf8(dir / file, text, error)) {
    return;
  }
  LuaValue table;
  if (!ExtractLuaTableValue(text, variable, table) || !table.IsTable()) {
    return;
  }
  if (table.fields.empty() && table.items.empty()) {
    return;
  }
  for (auto &[key, value] : table.fields) {
    if (key.empty() || key == "_array") {
      continue;
    }
    out.insert_or_assign(key, std::move(value));
  }
  bool recorded = false;
  for (const std::string &seen : files) {
    recorded = recorded || seen == file;
  }
  if (!recorded) {
    files.emplace_back(file);
  }
}

// Seeds `out` from an embedded Lua source snippet (offline fallbacks).
void SeedTable(std::string_view lua_source, std::string_view variable,
               std::map<std::string, LuaValue> &out) {
  LuaValue table;
  if (!ExtractLuaTableValue(lua_source, variable, table) || !table.IsTable()) {
    return;
  }
  for (auto &[key, value] : table.fields) {
    if (key.empty() || key == "_array") {
      continue;
    }
    out.insert_or_assign(key, std::move(value));
  }
}

} // namespace

const LuaValue *LuaValue::Find(std::string_view key) const {
  for (const auto &[name, value] : fields) {
    if (name == key) {
      return &value;
    }
  }
  return nullptr;
}

bool LuaValue::Truthy() const noexcept {
  switch (kind) {
  case Kind::Nil:
    return false;
  case Kind::Bool:
    return boolean;
  case Kind::Number:
    return number != 0.0;
  case Kind::String:
    return !string.empty();
  case Kind::Table:
    return !fields.empty() || !items.empty();
  }
  return false;
}

double LuaValue::FirstNumber(double fallback) const {
  if (kind == Kind::Number) {
    return number;
  }
  for (const LuaValue &value : Positions()) {
    if (value.kind == Kind::Number) {
      return value.number;
    }
  }
  return fallback;
}

double LuaValue::MaxNumber(double fallback) const {
  if (kind == Kind::Number) {
    return number;
  }
  bool any = false;
  double best = fallback;
  for (const LuaValue &value : Positions()) {
    if (value.kind != Kind::Number) {
      continue;
    }
    if (!any || value.number > best) {
      best = value.number;
      any = true;
    }
  }
  return any ? best : fallback;
}

std::string LuaValue::AsString() const {
  return kind == Kind::String ? string : std::string();
}

std::vector<std::string> LuaValue::StringArray() const {
  std::vector<std::string> out;
  if (kind == Kind::String) {
    if (!string.empty()) {
      out.push_back(string);
    }
    return out;
  }
  for (const LuaValue &value : Positions()) {
    if (value.kind == Kind::String && !value.string.empty()) {
      out.push_back(value.string);
    }
  }
  return out;
}

const std::vector<LuaValue> &LuaValue::Positions() const {
  if (kind != Kind::Table) {
    return EmptyValues();
  }
  if (items.empty()) {
    if (const LuaValue *array = Find("_array");
        array != nullptr && array->kind == Kind::Table) {
      return array->items;
    }
  }
  return items;
}

bool ParseLuaValue(std::string_view src, LuaValue &out) {
  ValueParser parser(src);
  return parser.ParseDocument(out);
}

bool ExtractLuaTableValue(std::string_view text, std::string_view variable,
                          LuaValue &out) {
  std::string_view body;
  if (!ExtractLuaTableBody(text, variable, body)) {
    return false;
  }
  return ParseLuaValue(body, out);
}

LuaGameDatabase LoadLuaGameDatabase(const fs::path &lua_lib_dir) {
  LuaGameDatabase data;
  // The reference seeds ThreatData with its embedded fallbacks before
  // overlaying the dump, so a modifier that is only in the fallback still
  // becomes a row.
  SeedTable(FallbackThreatProfileLua(), "ThreatData.THREAT_PROFILE",
            data.threat_profiles);
  {
    LuaValue tether;
    if (ExtractLuaTableValue(FallbackThreatTetherRangeLua(),
                             "ThreatData.THREAT_TETHER_RANGE", tether) &&
        tether.IsTable()) {
      for (const auto &[key, value] : tether.fields) {
        if (!key.empty() && value.kind == LuaValue::Kind::Number) {
          data.tether_ranges.insert_or_assign(key, value.number);
        }
      }
    }
  }
  if (lua_lib_dir.empty() || !PathIsDirectory(lua_lib_dir)) {
    return data;
  }
  LoadTable(lua_lib_dir, "item_data.lua", "ItemData.ITEMS", data.items,
            data.files);
  LoadTable(lua_lib_dir, "item_data.lua", "ItemData.SAVE_GEOMETRY",
            data.save_geometry, data.files);
  LoadTable(lua_lib_dir, "ability_data.lua", "AbilityData.ABILITIES",
            data.abilities, data.files);
  LoadTable(lua_lib_dir, "hero_data.lua", "HeroData.HEROES", data.heroes,
            data.files);

  // ThreatData.*: SAVE_KIND values are string lists, THREAT_TETHER_RANGE is a
  // name -> number map; both use the same literal reader.
  std::map<std::string, LuaValue> raw;
  LoadTable(lua_lib_dir, "threat_data.lua", "ThreatData.SAVE_KIND", raw,
            data.files);
  for (auto &[key, value] : raw) {
    data.save_kinds.insert_or_assign(key, value.StringArray());
  }
  raw.clear();
  LoadTable(lua_lib_dir, "threat_data.lua", "ThreatData.THREAT_PROFILE",
            data.threat_profiles, data.files);
  raw.clear();
  LoadTable(lua_lib_dir, "threat_data.lua", "ThreatData.THREAT_TETHER_RANGE",
            raw, data.files);
  for (const auto &[key, value] : raw) {
    if (value.kind == LuaValue::Kind::Number) {
      data.tether_ranges.insert_or_assign(key, value.number);
    }
  }
  raw.clear();
  LoadTable(lua_lib_dir, "threat_data.lua", "ThreatData.THREATS_ON_SELF", raw,
            data.files);
  data.threats_on_self = std::move(raw);

  data.source = data.files.empty() ? "none" : "lua";
  return data;
}

} // namespace fentanyl::codegen
