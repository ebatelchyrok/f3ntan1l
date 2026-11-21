// Lua gameplay-dump reader. See lua_scan.hpp for the contract.

#include "lua_scan.hpp"

#include <algorithm>
#include <cstdlib>
#include <set>
#include <string_view>
#include <utility>

#include "canonical_tables.hpp"
#include "fentanyl/codegen/text_io.hpp"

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

// ---------------------------------------------------------------------------
// `var = { ... }` extraction (reference `_extract_lua_table`)
// ---------------------------------------------------------------------------

bool FindTableBody(std::string_view text, std::string_view variable,
                   std::string_view &body) {
  std::size_t at = 0;
  while ((at = text.find(variable, at)) != std::string_view::npos) {
    std::size_t cursor = at + variable.size();
    while (cursor < text.size() &&
           (text[cursor] == ' ' || text[cursor] == '\t' ||
            text[cursor] == '\r' || text[cursor] == '\n')) {
      ++cursor;
    }
    if (cursor < text.size() && text[cursor] == '=') {
      ++cursor;
      while (cursor < text.size() &&
             (text[cursor] == ' ' || text[cursor] == '\t' ||
              text[cursor] == '\r' || text[cursor] == '\n')) {
        ++cursor;
      }
      if (cursor < text.size() && text[cursor] == '{') {
        const std::size_t start = cursor;
        int depth = 0;
        char quote = '\0';
        while (cursor < text.size()) {
          const char c = text[cursor];
          if (quote != '\0') {
            if (c == '\\' && cursor + 1 < text.size()) {
              cursor += 2;
              continue;
            }
            if (c == quote) {
              quote = '\0';
            }
            ++cursor;
            continue;
          }
          if (c == '-' && cursor + 1 < text.size() && text[cursor + 1] == '-') {
            if (cursor + 3 < text.size() && text[cursor + 2] == '[' &&
                text[cursor + 3] == '[') {
              const std::size_t close = text.find("]]", cursor + 4);
              cursor =
                  close == std::string_view::npos ? text.size() : close + 2;
              continue;
            }
            const std::size_t newline = text.find('\n', cursor);
            cursor =
                newline == std::string_view::npos ? text.size() : newline + 1;
            continue;
          }
          if (c == '"' || c == '\'') {
            quote = c;
          } else if (c == '{') {
            ++depth;
          } else if (c == '}') {
            --depth;
            if (depth == 0) {
              body = text.substr(start, cursor + 1 - start);
              return true;
            }
          }
          ++cursor;
        }
        return false; // unbalanced table
      }
    }
    at += variable.size();
  }
  return false;
}

// ---------------------------------------------------------------------------
// Literal walker: records top-level keys, skips values structurally
// ---------------------------------------------------------------------------

class TableWalker {
public:
  explicit TableWalker(std::string_view source) : source_(source) {}

  bool TopLevelKeys(std::vector<std::string> &keys) {
    SkipSpace();
    if (!Consume('{')) {
      return false;
    }
    for (;;) {
      SkipSpace();
      if (AtEnd()) {
        return false;
      }
      if (Peek() == '}') {
        Advance();
        return true;
      }
      if (Peek() == '[') {
        Advance();
        SkipSpace();
        std::string key;
        const bool key_is_string = ParseKey(key);
        SkipSpace();
        Consume(']');
        SkipSpace();
        Consume('=');
        if (key_is_string && !key.empty()) {
          keys.push_back(std::move(key));
        }
        SkipValue();
        continue;
      }
      if (IsIdentStart(Peek())) {
        const std::size_t start = Position();
        while (!AtEnd() && IsIdentChar(Peek())) {
          Advance();
        }
        std::string name(source_.substr(start, Position() - start));
        const std::size_t saved = Position();
        SkipSpace();
        if (!AtEnd() && Peek() == '=') {
          Advance();
          keys.push_back(std::move(name));
          SkipValue();
          continue;
        }
        Restore(saved);
        SkipValue();
        continue;
      }
      SkipValue();
    }
  }

  // Key plus the raw source slice of its value (unparsed), in table order.
  // Used by the ability-detail reader, which interprets only selected fields.
  bool
  TopLevelSpans(std::vector<std::pair<std::string, std::string_view>> &out) {
    SkipSpace();
    if (!Consume('{')) {
      return false;
    }
    for (;;) {
      SkipSpace();
      if (AtEnd()) {
        return false;
      }
      if (Peek() == '}') {
        Advance();
        return true;
      }
      std::string key;
      bool have_key = false;
      if (Peek() == '[') {
        Advance();
        SkipSpace();
        have_key = ParseKey(key);
        SkipSpace();
        Consume(']');
        SkipSpace();
        if (!Consume('=')) {
          SkipValue();
          continue;
        }
      } else if (IsIdentStart(Peek())) {
        const std::size_t start = Position();
        while (!AtEnd() && IsIdentChar(Peek())) {
          Advance();
        }
        key.assign(source_.substr(start, Position() - start));
        have_key = true;
        SkipSpace();
        if (!Consume('=')) {
          SkipValue();
          continue;
        }
      } else {
        SkipValue();
        continue;
      }
      SkipSpace();
      const std::size_t begin = Position();
      SkipValue();
      if (have_key && !key.empty()) {
        out.emplace_back(std::move(key),
                         source_.substr(begin, Position() - begin));
      }
    }
  }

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

  // Quoted or bare key inside `[...]`; returns true when the key is textual.
  bool ParseKey(std::string &key) {
    if (AtEnd()) {
      return false;
    }
    if (Peek() == '"' || Peek() == '\'') {
      return ParseString(key);
    }
    const std::size_t start = Position();
    while (!AtEnd() &&
           (IsIdentChar(Peek()) || Peek() == '.' || Peek() == '-')) {
      Advance();
    }
    if (Position() == start) {
      return false;
    }
    key = std::string(source_.substr(start, Position() - start));
    return false; // numeric / bare keys are not string table keys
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

  void SkipToken() {
    if (IsDigit(Peek()) || Peek() == '-' || Peek() == '.' || Peek() == '+') {
      while (!AtEnd()) {
        const char c = Peek();
        if (IsDigit(c) || c == '.' || c == 'e' || c == 'E' || c == '-' ||
            c == '+' || c == 'x' || c == 'X' || (c >= 'a' && c <= 'f') ||
            (c >= 'A' && c <= 'F')) {
          Advance();
          continue;
        }
        break;
      }
      return;
    }
    const std::size_t start = Position();
    while (!AtEnd() && (IsIdentChar(Peek()) || Peek() == '.')) {
      Advance();
    }
    if (Position() == start && !AtEnd()) {
      Advance(); // unknown punctuation: consume one byte and resynchronize
    }
  }

  void SkipValue() { SkipValueAt(0); }

  void SkipValueAt(int depth) {
    if (depth > static_cast<int>(kMaxDepth)) {
      pos_ = source_.size();
      return;
    }
    SkipSpace();
    if (AtEnd()) {
      return;
    }
    const char c = Peek();
    if (c == '{') {
      Advance();
      for (;;) {
        SkipSpace();
        if (AtEnd()) {
          return;
        }
        if (Peek() == '}') {
          Advance();
          return;
        }
        if (Peek() == '[') {
          Advance();
          SkipSpace();
          std::string ignored;
          ParseKey(ignored);
          SkipSpace();
          Consume(']');
          SkipSpace();
          Consume('=');
          SkipValueAt(depth + 1);
          continue;
        }
        if (IsIdentStart(Peek())) {
          const std::size_t start = Position();
          while (!AtEnd() && IsIdentChar(Peek())) {
            Advance();
          }
          const std::size_t saved = Position();
          SkipSpace();
          if (!AtEnd() && Peek() == '=') {
            Advance();
            SkipValueAt(depth + 1);
            continue;
          }
          Restore(saved);
          (void)start;
          SkipValueAt(depth + 1);
          continue;
        }
        SkipValueAt(depth + 1);
      }
    }
    if (c == '"' || c == '\'') {
      std::string ignored;
      ParseString(ignored);
      return;
    }
    SkipToken();
  }

  std::string_view source_;
  std::size_t pos_ = 0;
};

// ---------------------------------------------------------------------------
// Ability detail: the four literal fields the reference reads from
// AbilityData.ABILITIES (type / max_level / channel_time / behavior)
// ---------------------------------------------------------------------------

std::string_view TrimLua(std::string_view text) {
  while (!text.empty() && (text.front() == ' ' || text.front() == '\t' ||
                           text.front() == '\r' || text.front() == '\n')) {
    text.remove_prefix(1);
  }
  while (!text.empty() && (text.back() == ' ' || text.back() == '\t' ||
                           text.back() == '\r' || text.back() == '\n')) {
    text.remove_suffix(1);
  }
  return text;
}

bool ParseLuaNumber(std::string_view text, double &out) {
  text = TrimLua(text);
  if (text.empty()) {
    return false;
  }
  std::size_t index = 0;
  bool negative = false;
  if (text[index] == '+' || text[index] == '-') {
    negative = text[index] == '-';
    ++index;
  }
  double value = 0.0;
  bool digits = false;
  while (index < text.size() && text[index] >= '0' && text[index] <= '9') {
    value = value * 10.0 + static_cast<double>(text[index] - '0');
    ++index;
    digits = true;
  }
  if (index < text.size() && text[index] == '.') {
    ++index;
    double scale = 0.1;
    while (index < text.size() && text[index] >= '0' && text[index] <= '9') {
      value += static_cast<double>(text[index] - '0') * scale;
      scale *= 0.1;
      ++index;
      digits = true;
    }
  }
  if (!digits) {
    return false;
  }
  // Exponent (rare in the gameplay dumps, but valid Lua).
  if (index < text.size() && (text[index] == 'e' || text[index] == 'E')) {
    ++index;
    bool exp_negative = false;
    if (index < text.size() && (text[index] == '+' || text[index] == '-')) {
      exp_negative = text[index] == '-';
      ++index;
    }
    int exponent = 0;
    bool exp_digits = false;
    while (index < text.size() && text[index] >= '0' && text[index] <= '9') {
      exponent = exponent * 10 + (text[index] - '0');
      ++index;
      exp_digits = true;
    }
    if (exp_digits) {
      double factor = 1.0;
      for (int i = 0; i < exponent && i < 400; ++i) {
        factor *= 10.0;
      }
      value = exp_negative ? value / factor : value * factor;
    }
  }
  out = negative ? -value : value;
  return true;
}

bool ParseLuaStringLiteral(std::string_view text, std::string &out) {
  text = TrimLua(text);
  if (text.size() < 2 || (text.front() != '"' && text.front() != '\'')) {
    return false;
  }
  const char quote = text.front();
  out.clear();
  std::size_t index = 1;
  while (index < text.size()) {
    const char c = text[index];
    if (c == '\\' && index + 1 < text.size()) {
      out.push_back(text[index + 1]);
      index += 2;
      continue;
    }
    if (c == quote) {
      return true;
    }
    out.push_back(c);
    ++index;
  }
  return false;
}

// Quoted strings inside a Lua table literal, in source order.
std::vector<std::string> ParseLuaStringArray(std::string_view text) {
  std::vector<std::string> out;
  std::size_t index = 0;
  while (index < text.size()) {
    const char c = text[index];
    if (c != '"' && c != '\'') {
      ++index;
      continue;
    }
    const char quote = c;
    ++index;
    std::string value;
    while (index < text.size()) {
      const char inner = text[index];
      if (inner == '\\' && index + 1 < text.size()) {
        value.push_back(text[index + 1]);
        index += 2;
        continue;
      }
      if (inner == quote) {
        ++index;
        break;
      }
      value.push_back(inner);
      ++index;
    }
    out.push_back(std::move(value));
  }
  return out;
}

void ApplyAbilityDetailField(std::string_view key, std::string_view value,
                             LuaAbilityDetail &detail) {
  if (key == "type") {
    ParseLuaStringLiteral(value, detail.type);
  } else if (key == "max_level") {
    if (ParseLuaNumber(value, detail.max_level)) {
      detail.has_max_level = true;
    }
  } else if (key == "channel_time") {
    if (ParseLuaNumber(value, detail.channel_time)) {
      detail.has_channel_time = true;
    }
  } else if (key == "behavior") {
    const std::string_view trimmed = TrimLua(value);
    if (!trimmed.empty() && trimmed.front() == '{') {
      detail.behavior = ParseLuaStringArray(trimmed);
    } else {
      std::string single;
      if (ParseLuaStringLiteral(trimmed, single) && !single.empty()) {
        detail.behavior.push_back(std::move(single));
      }
    }
  }
}

// `int(str(raw).strip())` for the hero complexity value: Lua numbers and
// quoted integers are both accepted, anything else leaves the field unset.
bool ParseLuaInt(std::string_view text, int &out) {
  const std::string_view trimmed = TrimLua(text);
  if (trimmed.empty()) {
    return false;
  }
  double number = 0.0;
  if (ParseLuaNumber(trimmed, number)) {
    out = static_cast<int>(number);
    return true;
  }
  std::string literal;
  if (!ParseLuaStringLiteral(trimmed, literal)) {
    return false;
  }
  const std::string_view digits = TrimLua(literal);
  if (digits.empty()) {
    return false;
  }
  std::size_t index = 0;
  bool negative = false;
  if (digits[index] == '+' || digits[index] == '-') {
    negative = digits[index] == '-';
    ++index;
  }
  long long value = 0;
  bool any = false;
  while (index < digits.size() && digits[index] >= '0' &&
         digits[index] <= '9') {
    value = value * 10 + (digits[index] - '0');
    ++index;
    any = true;
  }
  if (!any || index != digits.size()) {
    return false;
  }
  out = static_cast<int>(negative ? -value : value);
  return true;
}

void ApplyHeroDetailField(std::string_view key, std::string_view value,
                          LuaHeroDetail &detail) {
  if (key == "role") {
    ParseLuaStringLiteral(value, detail.role);
  } else if (key == "complexity") {
    detail.has_complexity = ParseLuaInt(value, detail.complexity);
  } else if (key == "abilities") {
    const std::string_view trimmed = TrimLua(value);
    if (!trimmed.empty() && trimmed.front() == '{') {
      detail.abilities = ParseLuaStringArray(trimmed);
    } else {
      std::string single;
      if (ParseLuaStringLiteral(trimmed, single) && !single.empty()) {
        detail.abilities.push_back(std::move(single));
      }
    }
  }
}

void InsertAll(std::set<std::string> &dst,
               const std::vector<std::string> &src) {
  for (const std::string &value : src) {
    if (!value.empty()) {
      dst.insert(value);
    }
  }
}

void InsertFallback(std::set<std::string> &dst,
                    std::span<const char *const> values) {
  for (const char *value : values) {
    if (value != nullptr && value[0] != '\0') {
      dst.insert(value);
    }
  }
}

fs::path HomeDirectory() {
  const char *profile = std::getenv("USERPROFILE");
  if (profile != nullptr && profile[0] != '\0') {
    return fs::path(profile);
  }
  const char *home = std::getenv("HOME");
  if (home != nullptr && home[0] != '\0') {
    return fs::path(home);
  }
  return {};
}

} // namespace

bool ExtractLuaTableBody(std::string_view text, std::string_view variable,
                         std::string_view &body) {
  body = {};
  return FindTableBody(text, variable, body);
}

bool ExtractLuaTableKeys(std::string_view text, std::string_view variable,
                         std::vector<std::string> &keys) {
  keys.clear();
  std::string_view body;
  if (!FindTableBody(text, variable, body)) {
    return false;
  }
  TableWalker walker(body);
  return walker.TopLevelKeys(keys);
}

std::map<std::string, LuaAbilityDetail>
ExtractLuaAbilityDetails(std::string_view text, std::string_view variable) {
  std::map<std::string, LuaAbilityDetail> out;
  std::string_view body;
  if (!FindTableBody(text, variable, body)) {
    return out;
  }
  TableWalker walker(body);
  std::vector<std::pair<std::string, std::string_view>> entries;
  if (!walker.TopLevelSpans(entries)) {
    return out;
  }
  for (const auto &[ability, value] : entries) {
    LuaAbilityDetail detail;
    const std::string_view trimmed = TrimLua(value);
    if (!trimmed.empty() && trimmed.front() == '{') {
      TableWalker fields(trimmed);
      std::vector<std::pair<std::string, std::string_view>> field_spans;
      if (fields.TopLevelSpans(field_spans)) {
        for (const auto &[key, field_value] : field_spans) {
          ApplyAbilityDetailField(key, field_value, detail);
        }
      }
    }
    out.emplace(ability, std::move(detail));
  }
  return out;
}

std::map<std::string, LuaHeroDetail>
ExtractLuaHeroDetails(std::string_view text, std::string_view variable) {
  std::map<std::string, LuaHeroDetail> out;
  std::string_view body;
  if (!FindTableBody(text, variable, body)) {
    return out;
  }
  TableWalker walker(body);
  std::vector<std::pair<std::string, std::string_view>> entries;
  if (!walker.TopLevelSpans(entries)) {
    return out;
  }
  for (const auto &[hero, value] : entries) {
    LuaHeroDetail detail;
    const std::string_view trimmed = TrimLua(value);
    if (!trimmed.empty() && trimmed.front() == '{') {
      TableWalker fields(trimmed);
      std::vector<std::pair<std::string, std::string_view>> field_spans;
      if (fields.TopLevelSpans(field_spans)) {
        for (const auto &[key, field_value] : field_spans) {
          ApplyHeroDetailField(key, field_value, detail);
        }
      }
    }
    out.emplace(hero, std::move(detail));
  }
  return out;
}

fs::path ResolveLuaLibDir(const fs::path &repo_root,
                          const fs::path &explicit_dir) {
  if (!explicit_dir.empty() && PathIsDirectory(explicit_dir)) {
    return explicit_dir;
  }
  const char *env_dir = std::getenv("FENTANYL_LUA_LIB_DIR");
  if (env_dir != nullptr && env_dir[0] != '\0') {
    const fs::path candidate(env_dir);
    if (PathIsDirectory(candidate)) {
      return candidate;
    }
  }
  const fs::path local = repo_root / "third_party" / "lua-lib";
  if (PathIsDirectory(local)) {
    return local;
  }
  const fs::path home = HomeDirectory();
  if (!home.empty()) {
    const fs::path umbrella =
        home / "AppData" / "Roaming" / "FolzzVJYm" / "scripts" / "lib";
    if (PathIsDirectory(umbrella)) {
      return umbrella;
    }
  }
  return {};
}

LuaGameData LoadLuaGameData(const fs::path &lua_lib_dir) {
  LuaGameData data;
  std::set<std::string> items;
  std::set<std::string> abilities;
  std::set<std::string> heroes;
  std::set<std::string> modifiers;

  // The reference seeds every table with its embedded fallback data.
  InsertFallback(items, FallbackLuaItems());
  InsertFallback(heroes, FallbackLuaHeroes());
  InsertFallback(modifiers, FallbackLuaModifiers());

  const bool have_dir = !lua_lib_dir.empty() && PathIsDirectory(lua_lib_dir);
  if (have_dir) {
    const auto load = [&lua_lib_dir, &data](const char *file, const char *var,
                                            std::set<std::string> &dst) {
      std::string text;
      std::string error;
      if (!ReadTextFileUtf8(lua_lib_dir / file, text, error)) {
        return false;
      }
      std::vector<std::string> keys;
      if (!ExtractLuaTableKeys(text, var, keys)) {
        return false;
      }
      InsertAll(dst, keys);
      data.files.emplace_back(file);
      return true;
    };
    load("item_data.lua", "ItemData.ITEMS", items);
    {
      std::string text;
      std::string error;
      if (ReadTextFileUtf8(lua_lib_dir / "item_data.lua", text, error)) {
        data.item_details = ExtractLuaAbilityDetails(text, "ItemData.ITEMS");
      }
    }
    load("ability_data.lua", "AbilityData.ABILITIES", abilities);
    {
      std::string text;
      std::string error;
      if (ReadTextFileUtf8(lua_lib_dir / "ability_data.lua", text, error)) {
        data.ability_details =
            ExtractLuaAbilityDetails(text, "AbilityData.ABILITIES");
      }
    }
    load("hero_data.lua", "HeroData.HEROES", heroes);
    {
      std::string text;
      std::string error;
      if (ReadTextFileUtf8(lua_lib_dir / "hero_data.lua", text, error)) {
        data.hero_details = ExtractLuaHeroDetails(text, "HeroData.HEROES");
      }
    }
    std::set<std::string> threat_profiles;
    std::set<std::string> tether_ranges;
    std::set<std::string> threats_on_self;
    load("threat_data.lua", "ThreatData.THREAT_PROFILE", threat_profiles);
    load("threat_data.lua", "ThreatData.THREAT_TETHER_RANGE", tether_ranges);
    load("threat_data.lua", "ThreatData.THREATS_ON_SELF", threats_on_self);
    modifiers.insert(threat_profiles.begin(), threat_profiles.end());
    modifiers.insert(tether_ranges.begin(), tether_ranges.end());
    modifiers.insert(threats_on_self.begin(), threats_on_self.end());
  }

  const auto keep_prefix = [](std::set<std::string> &src,
                              std::string_view prefix) {
    std::vector<std::string> kept;
    kept.reserve(src.size());
    for (const std::string &value : src) {
      if (value.rfind(prefix, 0) == 0) {
        kept.push_back(value);
      }
    }
    src.clear();
    src.insert(kept.begin(), kept.end());
  };
  keep_prefix(items, "item_");
  keep_prefix(heroes, "npc_dota_hero_");
  keep_prefix(modifiers, "modifier_");

  data.items.assign(items.begin(), items.end());
  data.abilities.assign(abilities.begin(), abilities.end());
  data.heroes.assign(heroes.begin(), heroes.end());
  data.modifiers.assign(modifiers.begin(), modifiers.end());
  if (!data.files.empty()) {
    data.source = "lua";
  } else if (!items.empty() || !heroes.empty() || !modifiers.empty()) {
    data.source = "fallback";
  }
  return data;
}

} // namespace fentanyl::codegen
