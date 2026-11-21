// Shared builder for the four domain artifacts plus the deterministic dispatch.
//
// Everything here is a port of the data-driven halves of
// tools/gen_domain_sdk.py:
//
//   `discover_sources`     -> special keys, item/ability/hero/unit ids,
//                             modifier (BuffId) and unit-class discovery,
//                             ItemRequirements recipe graph, hero Facets.
//   `write_domain_ids`     -> enumerator spelling and dedup rules.
//   `write_game_database_` -> RecipeSpec / HeroTalentSpec / HeroFacetSpec rows.
//
// The CANONICAL_* pin tables of the reference stay unported (they live only in
// the Python file); this builder derives the same id *set* from the data. Any
// input that is absent or unparsable increments a skip counter.

#include "fentanyl/codegen/emit_domain.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "domain_render.hpp"
#include "fentanyl/codegen/kv.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"

namespace fentanyl::codegen {
namespace {

// ---------------------------------------------------------------------------
// Identifier helpers (port of fnv1a_32 / sanitize_ident / to_pascal / to_snake)
// ---------------------------------------------------------------------------

bool IsAsciiAlnum(char c) noexcept {
  return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') ||
         (c >= 'A' && c <= 'Z');
}

// Python `s[0].isdigit()` for the ASCII spellings the scripts contain.
bool StartsWithDigit(std::string_view text) noexcept {
  return !text.empty() && text.front() >= '0' && text.front() <= '9';
}

// tools/gen_domain_sdk.py:CPP_KEYWORDS_AND_MACROS (C++ keywords plus the
// Windows macros its enum members must not shadow).
bool IsCppKeywordOrMacro(std::string_view ident) {
  static const std::set<std::string_view> kReserved = {
      "alignas",
      "alignof",
      "and",
      "and_eq",
      "asm",
      "auto",
      "bitand",
      "bitor",
      "bool",
      "break",
      "case",
      "catch",
      "char",
      "char8_t",
      "char16_t",
      "char32_t",
      "class",
      "compl",
      "concept",
      "const",
      "consteval",
      "constexpr",
      "constinit",
      "const_cast",
      "continue",
      "co_await",
      "co_return",
      "co_yield",
      "decltype",
      "default",
      "delete",
      "do",
      "double",
      "dynamic_cast",
      "else",
      "enum",
      "explicit",
      "export",
      "extern",
      "false",
      "float",
      "for",
      "friend",
      "goto",
      "if",
      "inline",
      "int",
      "long",
      "mutable",
      "namespace",
      "new",
      "noexcept",
      "not",
      "not_eq",
      "nullptr",
      "operator",
      "or",
      "or_eq",
      "private",
      "protected",
      "public",
      "register",
      "reinterpret_cast",
      "requires",
      "return",
      "short",
      "signed",
      "sizeof",
      "static",
      "static_assert",
      "static_cast",
      "struct",
      "switch",
      "template",
      "this",
      "thread_local",
      "throw",
      "true",
      "try",
      "typedef",
      "typeid",
      "typename",
      "union",
      "unsigned",
      "using",
      "virtual",
      "void",
      "volatile",
      "wchar_t",
      "while",
      "xor",
      "xor_eq",
      // Windows macros the reference also guards against.
      "min",
      "max",
      "near",
      "far",
      "interface",
      "IN",
      "OUT",
      "DELETE",
      "VOID",
      "Yield",
      "small",
      "relative",
      "absolute",
      "ignore",
      "ERROR",
      "NULL",
  };
  return kReserved.find(ident) != kReserved.end();
}

// `re.sub(r"[^A-Za-z0-9_]", "_", s)`, leading digit and keyword guards.
std::string SanitizeIdent(std::string_view text) {
  std::string out;
  out.reserve(text.size() + 1);
  for (const char c : text) {
    const bool keep = IsAsciiAlnum(c) || c == '_';
    out.push_back(keep ? c : '_');
  }
  if (StartsWithDigit(out)) {
    out.insert(out.begin(), '_');
  }
  if (IsCppKeywordOrMacro(out)) {
    out.push_back('_');
  }
  return out;
}

// `to_pascal`: split on non-alphanumerics, upper-case each part's first byte.
std::string ToPascal(std::string_view text) {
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
  for (const char c : text) {
    if (IsAsciiAlnum(c)) {
      part.push_back(c);
    } else {
      flush();
    }
  }
  flush();
  if (StartsWithDigit(out)) {
    out.insert(out.begin(), '_');
  }
  return out;
}

// `to_snake`: camel boundary insertion, non-alnum runs to `_`, trim, lower.
std::string ToSnake(std::string_view text) {
  std::string s1;
  s1.reserve(text.size() + 4);
  for (std::size_t i = 0; i < text.size(); ++i) {
    const char c = text[i];
    const bool prev_lower_or_digit =
        i > 0 && ((text[i - 1] >= 'a' && text[i - 1] <= 'z') ||
                  (text[i - 1] >= '0' && text[i - 1] <= '9'));
    if (prev_lower_or_digit && c >= 'A' && c <= 'Z') {
      s1.push_back('_');
    }
    s1.push_back(c);
  }
  std::string out;
  out.reserve(s1.size());
  bool pending_separator = false;
  for (const char c : s1) {
    if (IsAsciiAlnum(c)) {
      if (pending_separator && !out.empty()) {
        out.push_back('_');
      }
      pending_separator = false;
      out.push_back(c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a')
                                         : c);
    } else {
      pending_separator = true;
    }
  }
  return out;
}

std::string LowerAscii(std::string text) {
  for (char &c : text) {
    if (c >= 'A' && c <= 'Z') {
      c = static_cast<char>(c - 'A' + 'a');
    }
  }
  return text;
}

// Python `re.match(r"^[A-Za-z_][A-Za-z0-9_]*$", k)`.
bool IsIdentifierSpelling(std::string_view text) {
  if (text.empty()) {
    return false;
  }
  const char first = text.front();
  if (!((first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z') ||
        first == '_')) {
    return false;
  }
  for (const char c : text) {
    if (!IsAsciiAlnum(c) && c != '_') {
      return false;
    }
  }
  return true;
}

// `int(str(value))` with the reference's try/except -> 0 fallback.
std::optional<std::int64_t> ParseInt(std::string_view text) {
  std::size_t begin = 0;
  std::size_t end = text.size();
  while (begin < end && (text[begin] == ' ' || text[begin] == '\t' ||
                         text[begin] == '\n' || text[begin] == '\r')) {
    ++begin;
  }
  while (end > begin && (text[end - 1] == ' ' || text[end - 1] == '\t' ||
                         text[end - 1] == '\n' || text[end - 1] == '\r')) {
    --end;
  }
  if (begin == end) {
    return std::nullopt;
  }
  bool negative = false;
  if (text[begin] == '+' || text[begin] == '-') {
    negative = text[begin] == '-';
    ++begin;
  }
  if (begin == end) {
    return std::nullopt;
  }
  std::int64_t value = 0;
  for (std::size_t i = begin; i < end; ++i) {
    const char c = text[i];
    if (c < '0' || c > '9') {
      return std::nullopt;
    }
    if (value > (0x7FFFFFFF - (c - '0')) / 10) {
      return std::nullopt; // out of the uint16 range the artifact stores
    }
    value = value * 10 + (c - '0');
  }
  return negative ? -value : value;
}

std::uint16_t ToU16(std::int64_t value) {
  if (value <= 0) {
    return 0;
  }
  return static_cast<std::uint16_t>(std::min<std::int64_t>(value, 0xFFFF));
}

// ---------------------------------------------------------------------------
// Script inputs (VPK / VPK snapshot)
// ---------------------------------------------------------------------------

constexpr std::string_view kItemsFile = "scripts/npc/items.txt";
constexpr std::string_view kAbilitiesFile = "scripts/npc/npc_abilities.txt";
constexpr std::string_view kHeroesFile = "scripts/npc/npc_heroes.txt";
constexpr std::string_view kUnitsFile = "scripts/npc/npc_units.txt";
constexpr std::string_view kAbilityIdsFile = "scripts/npc/npc_ability_ids.txt";
constexpr std::string_view kHeroPrefix = "scripts/npc/heroes/npc_dota_hero_";

// `ABILITY_SPECIAL_META_KEYS` from the reference generator.
bool IsAbilitySpecialMetaKey(std::string_view key) {
  static const std::set<std::string_view> kMeta = {
      "var_type",
      "LinkedSpecialBonus",
      "LinkedSpecialBonusOperation",
      "LinkedSpecialBonusField",
      "CalculateSpellDamageTooltip",
      "RequiresScepter",
      "RequiresShard",
      "levelkey",
      "ad_linked_abilities",
      "ad_linked_ability",
  };
  return kMeta.find(key) != kMeta.end();
}

// `_extract_kv_special_keys`: AbilityValues keys plus every AbilitySpecial
// sub-block key that is not generator metadata.
std::vector<std::string> ExtractSpecialKeys(const KvBlock &block) {
  std::vector<std::string> out;
  std::set<std::string> seen;
  const KvBlock *values = block.FindBlock("AbilityValues");
  if (values != nullptr) {
    for (const auto &[key, entry] : values->items) {
      (void)entry;
      // Nested `{ value ... }` entries still name a special; the reference
      // iterates the dict keys regardless of their value shape.
      if (!IsIdentifierSpelling(key)) {
        continue;
      }
      if (seen.insert(key).second) {
        out.push_back(key);
      }
    }
  }
  const KvBlock *special = block.FindBlock("AbilitySpecial");
  if (special != nullptr) {
    for (const auto &[sub_name, sub] : special->items) {
      (void)sub_name;
      if (!sub.IsBlock()) {
        continue;
      }
      for (const auto &[key, entry] : sub.child->items) {
        (void)entry;
        if (IsAbilitySpecialMetaKey(key) || !IsIdentifierSpelling(key)) {
          continue;
        }
        if (seen.insert(key).second) {
          out.push_back(key);
        }
      }
    }
  }
  return out;
}

struct Scripts {
  std::vector<std::unique_ptr<KvBlock>> owned;
  std::map<std::string, const KvBlock *> items;     // item_* blocks
  std::map<std::string, const KvBlock *> abilities; // ability blocks
  std::map<std::string, const KvBlock *> heroes;    // engine name -> block
  std::map<std::string, const KvBlock *> units;     // engine name -> block
  std::map<std::string, std::string> ability_ids;   // ability name -> id
  std::vector<const KvBlock *> ability_blocks;      // items + abilities

  const KvBlock *Parse(const std::string &text) {
    owned.push_back(std::make_unique<KvBlock>(ParseKeyValues(text)));
    return owned.back().get();
  }
};

// `_collect_ability_blocks` recursion.
void CollectAbilityBlocks(const KvBlock &block,
                          std::map<std::string, const KvBlock *> &out) {
  for (const auto &[key, entry] : block.items) {
    if (!entry.IsBlock()) {
      continue;
    }
    const KvBlock *child = entry.child.get();
    const bool is_hero_root = key.rfind("npc_dota_hero_", 0) == 0;
    const bool is_ability_block = !is_hero_root && key != "Version" &&
                                  key != "ability_base" &&
                                  (child->Find("AbilityBehavior") != nullptr ||
                                   child->Find("AbilityValues") != nullptr ||
                                   child->Find("AbilitySpecial") != nullptr ||
                                   child->Find("ItemCost") != nullptr);
    if (is_ability_block) {
      out[key] = child;
    } else {
      CollectAbilityBlocks(*child, out);
    }
  }
}

// Collects the scalar leaves of npc_ability_ids.txt (nested blocks flatten).
void CollectAbilityIds(const KvBlock &block,
                       std::map<std::string, std::string> &out) {
  for (const auto &[key, entry] : block.items) {
    if (entry.IsBlock()) {
      CollectAbilityIds(*entry.child, out);
    } else {
      out[key] = entry.value;
    }
  }
}

bool LoadScripts(const VpkSnapshot &snapshot, Scripts &scripts,
                 std::map<std::string, std::int64_t> &skips) {
  bool any = false;
  const auto find_text =
      [&snapshot](std::string_view path) -> const std::string * {
    const auto it = snapshot.texts.find(std::string(path));
    return it == snapshot.texts.end() ? nullptr : &it->second;
  };

  if (const std::string *text = find_text(kItemsFile)) {
    const KvBlock *root = scripts.Parse(*text);
    const KvBlock *table = root->FindBlock("DOTAAbilities");
    if (table == nullptr) {
      table = root;
      skips["scripts_items_section_missing"] += 1;
    }
    for (const auto &[name, entry] : table->items) {
      if (!entry.IsBlock() || name.empty() || name.front() == '#') {
        continue;
      }
      scripts.items[name] = entry.child.get();
      any = true;
    }
  } else {
    skips["scripts_items_missing"] += 1;
  }

  if (const std::string *text = find_text(kAbilitiesFile)) {
    const KvBlock *root = scripts.Parse(*text);
    CollectAbilityBlocks(*root, scripts.abilities);
    any = !scripts.abilities.empty() || any;
  } else {
    skips["scripts_abilities_missing"] += 1;
  }

  // Per-hero files win over the monolithic roster (reference `heroes_raw`).
  for (const auto &[path, text] : snapshot.texts) {
    if (path.rfind(std::string(kHeroPrefix), 0) != 0 || path.size() < 4 ||
        path.compare(path.size() - 4, 4, ".txt") != 0) {
      continue;
    }
    const KvBlock *root = scripts.Parse(text);
    CollectAbilityBlocks(*root, scripts.abilities);
    const KvBlock *roster = root->FindBlock("DOTAHeroes");
    if (roster == nullptr) {
      roster = root;
    }
    for (const auto &[name, entry] : roster->items) {
      if (!entry.IsBlock() || name.empty() || name.front() == '#') {
        continue;
      }
      scripts.heroes.emplace(name, entry.child.get());
      any = true;
    }
  }
  if (const std::string *text = find_text(kHeroesFile)) {
    const KvBlock *root = scripts.Parse(*text);
    CollectAbilityBlocks(*root, scripts.abilities);
    const KvBlock *roster = root->FindBlock("DOTAHeroes");
    if (roster == nullptr) {
      roster = root;
      skips["scripts_heroes_section_missing"] += 1;
    }
    for (const auto &[name, entry] : roster->items) {
      if (!entry.IsBlock() || name.empty() || name.front() == '#') {
        continue;
      }
      scripts.heroes.emplace(name, entry.child.get()); // per-hero files win
      any = true;
    }
  } else {
    skips["scripts_heroes_missing"] += 1;
  }

  if (const std::string *text = find_text(kUnitsFile)) {
    const KvBlock *root = scripts.Parse(*text);
    const KvBlock *table = root->FindBlock("DOTAUnits");
    if (table == nullptr) {
      table = root;
      skips["scripts_units_section_missing"] += 1;
    }
    for (const auto &[name, entry] : table->items) {
      if (!entry.IsBlock() || name.empty() || name.front() == '#') {
        continue;
      }
      const KvBlock *block = entry.child.get();
      if (block->Find("BaseClass") == nullptr &&
          name.rfind("npc_dota_", 0) != 0) {
        continue;
      }
      scripts.units[name] = block;
      any = true;
    }
  } else {
    skips["scripts_units_missing"] += 1;
  }

  if (const std::string *text = find_text(kAbilityIdsFile)) {
    const KvBlock *root = scripts.Parse(*text);
    const KvBlock *table = root->FindBlock("DOTAAbilityIDs");
    CollectAbilityIds(table == nullptr ? *root : *table, scripts.ability_ids);
    any = any || !scripts.ability_ids.empty();
  } else {
    skips["scripts_ability_ids_missing"] += 1;
  }

  // Every item/ability block seen anywhere (npc_abilities.txt, hero
  // AbilityDefinitions, per-hero files) feeds the SpecialKey enum.
  scripts.ability_blocks.clear();
  for (const auto &[name, block] : scripts.items) {
    (void)name;
    scripts.ability_blocks.push_back(block);
  }
  for (const auto &[name, block] : scripts.abilities) {
    (void)name;
    scripts.ability_blocks.push_back(block);
  }

  return any;
}

// ---------------------------------------------------------------------------
// Schema classes (BuffId / UnitClassId)
// ---------------------------------------------------------------------------

struct ClassCandidate {
  std::string stem;
  int rank = 0;
};

// Collects `<prefix>*.hpp` stems from one internal-sdk directory.
void ScanHeaderClasses(const fs::path &dir, std::string_view prefix, int rank,
                       bool skip_heroes, std::vector<ClassCandidate> &out) {
  if (!PathIsDirectory(dir)) {
    return;
  }
  std::error_code error;
  fs::directory_iterator it(dir, fs::directory_options::skip_permission_denied,
                            error);
  const fs::directory_iterator end;
  if (error) {
    return;
  }
  for (; it != end; it.increment(error)) {
    if (error) {
      break;
    }
    std::error_code file_error;
    if (!it->is_regular_file(file_error) || file_error) {
      continue;
    }
    const std::string name = it->path().filename().string();
    if (name.size() <= prefix.size() + 4 ||
        name.rfind(std::string(prefix), 0) != 0 ||
        name.compare(name.size() - 4, 4, ".hpp") != 0) {
      continue;
    }
    const std::string stem = name.substr(0, name.size() - 4);
    if (skip_heroes &&
        (stem.find("_Hero_") != std::string::npos ||
         stem.size() >= 5 && stem.compare(stem.size() - 5, 5, "_Hero") == 0)) {
      continue;
    }
    out.push_back({stem, rank});
  }
}

std::string StripPrefix(std::string_view text, std::string_view prefix) {
  if (text.rfind(prefix, 0) == 0) {
    return std::string(text.substr(prefix.size()));
  }
  return std::string(text);
}

std::string StripAnyPrefix(std::string_view text,
                           std::initializer_list<std::string_view> prefixes) {
  for (const std::string_view prefix : prefixes) {
    if (text.rfind(prefix, 0) == 0) {
      return std::string(text.substr(prefix.size()));
    }
  }
  return std::string(text);
}

// ---------------------------------------------------------------------------
// Enum assembly
// ---------------------------------------------------------------------------

// Keeps `GameEventId`-style byte stability: rows sorted by (ident, name).
void SortEnum(DomainEnum &e) {
  std::sort(e.rows.begin(), e.rows.end(),
            [](const DomainRow &lhs, const DomainRow &rhs) {
              if (lhs.ident != rhs.ident) {
                return lhs.ident < rhs.ident;
              }
              return lhs.name < rhs.name;
            });
}

std::string HeroIdent(std::string_view engine_name) {
  static constexpr std::string_view kPrefix = "npc_dota_hero_";
  return SanitizeIdent(ToPascal(StripPrefix(engine_name, kPrefix)));
}

} // namespace

// ---------------------------------------------------------------------------
// Committed-header parsing (parity)
// ---------------------------------------------------------------------------

namespace {

std::string_view TrimView(std::string_view text) {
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
  return text.substr(begin, end - begin);
}

bool ParseCommittedValue(std::string_view raw, std::uint32_t &value) {
  while (!raw.empty() && (raw.front() == ' ' || raw.front() == '\t')) {
    raw.remove_prefix(1);
  }
  while (!raw.empty() &&
         (raw.back() == ',' || raw.back() == ' ' || raw.back() == '\t')) {
    raw.remove_suffix(1);
  }
  if (!raw.empty() && (raw.back() == 'u' || raw.back() == 'U')) {
    raw.remove_suffix(1);
  }
  if (raw.size() > 2 && raw[0] == '0' && (raw[1] == 'x' || raw[1] == 'X')) {
    std::uint64_t result = 0;
    for (std::size_t i = 2; i < raw.size(); ++i) {
      const char c = raw[i];
      std::uint32_t digit = 0;
      if (c >= '0' && c <= '9') {
        digit = static_cast<std::uint32_t>(c - '0');
      } else if (c >= 'a' && c <= 'f') {
        digit = static_cast<std::uint32_t>(c - 'a' + 10);
      } else if (c >= 'A' && c <= 'F') {
        digit = static_cast<std::uint32_t>(c - 'A' + 10);
      } else {
        return false;
      }
      result = result * 16 + digit;
      if (result > 0xFFFFFFFFull) {
        return false;
      }
    }
    value = static_cast<std::uint32_t>(result);
    return true;
  }
  std::uint64_t result = 0;
  if (raw.empty()) {
    return false;
  }
  for (const char c : raw) {
    if (c < '0' || c > '9') {
      return false;
    }
    result = result * 10 + static_cast<std::uint64_t>(c - '0');
    if (result > 0xFFFFFFFFull) {
      return false;
    }
  }
  value = static_cast<std::uint32_t>(result);
  return true;
}

} // namespace

bool ParseCommittedDomainEnums(std::string_view text,
                               std::map<std::string, CommittedEnum> &out) {
  out.clear();
  std::size_t start = 0;
  while (start < text.size()) {
    std::size_t end = text.find('\n', start);
    if (end == std::string_view::npos) {
      end = text.size();
    }
    std::string_view line = text.substr(start, end - start);
    const std::string_view trimmed = TrimView(line);
    constexpr std::string_view kEnum = "enum class ";
    if (trimmed.rfind(kEnum, 0) == 0) {
      std::size_t cursor = kEnum.size();
      std::string name;
      while (cursor < trimmed.size() &&
             (IsAsciiAlnum(trimmed[cursor]) || trimmed[cursor] == '_')) {
        name.push_back(trimmed[cursor]);
        ++cursor;
      }
      const std::size_t brace = trimmed.find('{', cursor);
      if (!name.empty() && brace != std::string_view::npos) {
        CommittedEnum parsed;
        parsed.enum_name = name;
        // Body runs to the closing `};` of this enum.
        std::size_t body_start = start + (end - start) + 1;
        while (body_start < text.size()) {
          std::size_t body_end = text.find('\n', body_start);
          if (body_end == std::string_view::npos) {
            body_end = text.size();
          }
          const std::string_view body_line =
              TrimView(text.substr(body_start, body_end - body_start));
          if (body_line.rfind("};", 0) == 0) {
            break;
          }
          if (!body_line.empty() && body_line.rfind("//", 0) != 0) {
            const std::size_t eq = body_line.find('=');
            if (eq != std::string_view::npos) {
              const std::string_view ident = TrimView(body_line.substr(0, eq));
              bool ident_ok = !ident.empty() && !StartsWithDigit(ident);
              for (const char c : ident) {
                if (!IsAsciiAlnum(c) && c != '_') {
                  ident_ok = false;
                }
              }
              std::uint32_t value = 0;
              if (ident_ok &&
                  ParseCommittedValue(body_line.substr(eq + 1), value)) {
                DomainRow row;
                row.ident = std::string(ident);
                row.hash = value;
                parsed.rows.push_back(std::move(row));
              }
            }
          }
          if (body_end == text.size()) {
            break;
          }
          body_start = body_end + 1;
        }
        out[name] = std::move(parsed);
      }
    }
    if (end == text.size()) {
      break;
    }
    start = end + 1;
  }
  return !out.empty();
}

std::string EscapeCppString(std::string_view text) {
  std::string out;
  out.reserve(text.size());
  for (const char raw : text) {
    const unsigned char byte = static_cast<unsigned char>(raw);
    switch (raw) {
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
      if (byte < 0x20 || byte == 0x7F) {
        static constexpr char kHex[] = "0123456789abcdef";
        out += "\\x";
        out.push_back(kHex[(byte >> 4) & 0xF]);
        out.push_back(kHex[byte & 0xF]);
      } else {
        out.push_back(raw);
      }
      break;
    }
  }
  return out;
}

// ---------------------------------------------------------------------------
// Builder
// ---------------------------------------------------------------------------

DomainTables BuildDomainTables(const DumpIR &ir, const VpkSnapshot *snapshot,
                               const DomainOptions &options) {
  DomainTables tables;
  tables.special_keys.enum_name = "SpecialKey";
  tables.items.enum_name = "ItemId";
  tables.abilities.enum_name = "AbilityId";
  tables.heroes.enum_name = "HeroId";
  tables.buffs.enum_name = "BuffId";
  tables.unit_classes.enum_name = "UnitClassId";
  tables.facets.enum_name = "FacetId";
  tables.talents.enum_name = "TalentId";

  Scripts scripts;
  const bool have_scripts = snapshot != nullptr && !snapshot->texts.empty() &&
                            LoadScripts(*snapshot, scripts, tables.skips);
  tables.sources["vdata"] = ir.meta.sources.count("vdata") != 0
                                ? ir.meta.sources.at("vdata")
                                : "none";
  tables.sources["scripts"] =
      have_scripts ? (snapshot->source.empty() ? "none" : snapshot->source)
                   : "none";
  if (!have_scripts) {
    tables.skips["scripts_source_missing"] += 1;
  }

  // ---- Name sources: DumpIR vdata first, script blocks as the fallback.
  std::map<std::string, const VDataEntryIR *> vdata_items;
  std::map<std::string, const VDataEntryIR *> vdata_abilities;
  std::map<std::string, const VDataEntryIR *> vdata_heroes;
  std::map<std::string, const VDataEntryIR *> vdata_units;
  std::map<std::string, const VDataEntryIR *> vdata_ability_ids;
  for (const VDataEntryIR &entry : ir.vdata) {
    if (entry.table == "items") {
      vdata_items[entry.name] = &entry;
    } else if (entry.table == "abilities") {
      vdata_abilities[entry.name] = &entry;
    } else if (entry.table == "heroes") {
      vdata_heroes[entry.name] = &entry;
    } else if (entry.table == "units") {
      vdata_units[entry.name] = &entry;
    } else if (entry.table == "ability_ids") {
      vdata_ability_ids[entry.name] = &entry;
    } else {
      tables.skips["vdata_unknown_table"] += 1;
    }
  }
  if (ir.vdata.empty()) {
    tables.skips["vdata_source_missing"] += 1;
  }

  // Name sources are the union of the DumpIR vdata table and the script tree:
  // the loader's vdata covers items/npc_abilities.txt, while hero ability
  // definitions (AbilityDefinitions) and per-hero rosters only exist in the raw
  // scripts, so neither source alone is complete.
  std::set<std::string> item_names;
  for (const auto &[name, entry] : vdata_items) {
    (void)entry;
    item_names.insert(name);
  }
  for (const auto &[name, block] : scripts.items) {
    (void)block;
    item_names.insert(name);
  }

  std::set<std::string> ability_names;
  for (const auto &[name, entry] : vdata_abilities) {
    (void)entry;
    ability_names.insert(name);
  }
  for (const auto &[name, block] : scripts.abilities) {
    (void)block;
    ability_names.insert(name);
  }

  std::set<std::string> hero_names;
  for (const auto &[name, entry] : vdata_heroes) {
    (void)entry;
    hero_names.insert(name);
  }
  for (const auto &[name, block] : scripts.heroes) {
    (void)block;
    hero_names.insert(name);
  }

  std::set<std::string> unit_names;
  for (const auto &[name, entry] : vdata_units) {
    (void)entry;
    unit_names.insert(name);
  }
  for (const auto &[name, block] : scripts.units) {
    (void)block;
    unit_names.insert(name);
  }

  std::set<std::string> talent_names;
  for (const std::string &name : ability_names) {
    if (name.rfind("special_bonus_", 0) == 0) {
      talent_names.insert(name);
    }
  }
  for (const auto &[name, id] : scripts.ability_ids) {
    (void)id;
    if (name.rfind("special_bonus_", 0) == 0) {
      talent_names.insert(name);
    }
  }
  for (const auto &[name, entry] : vdata_ability_ids) {
    (void)entry;
    if (name.rfind("special_bonus_", 0) == 0) {
      talent_names.insert(name);
    }
  }
  if (talent_names.empty()) {
    tables.skips["talents_source_missing"] += 1;
  }

  // ---- ItemId: every item_* block (recipes included: the committed enum has
  // one member per item_recipe_* scroll too).
  {
    std::set<std::string> seen;
    for (const std::string &name : item_names) {
      if (name.rfind("item_", 0) != 0) {
        tables.skips["domain_ids_item_out_of_namespace"] += 1;
        continue;
      }
      const std::string ident = SanitizeIdent(ToPascal(name.substr(5)));
      if (ident.empty()) {
        tables.skips["domain_ids_item_ident_empty"] += 1;
        continue;
      }
      if (!seen.insert(LowerAscii(ident)).second) {
        tables.skips["domain_ids_duplicate_item_ident"] += 1;
        continue;
      }
      tables.items.rows.push_back({name, ident, Fnv1a32(name)});
    }
    // Schema item classes add the items the current script tree no longer
    // carries (the reference's `extra_items`); the ident dedup above keeps the
    // script spelling authoritative when both exist.
    std::vector<ClassCandidate> item_classes;
    if (!ir.classes.empty()) {
      for (const ClassIR &class_ir : ir.classes) {
        if (class_ir.name.rfind("C_DOTA_Item_", 0) == 0 ||
            class_ir.name.rfind("CDOTA_Item_", 0) == 0) {
          item_classes.push_back({class_ir.name, 0});
        }
      }
    } else {
      const fs::path sdk_root =
          options.repo_root / "third_party" / "internal-sdk";
      const char *dirs[] = {"client/structs", "client", "server/structs",
                            "server"};
      for (int d = 0; d < 4; ++d) {
        ScanHeaderClasses(sdk_root / dirs[d], "C_DOTA_Item_", d, false,
                          item_classes);
        ScanHeaderClasses(sdk_root / dirs[d], "CDOTA_Item_", d, false,
                          item_classes);
      }
    }
    std::sort(item_classes.begin(), item_classes.end(),
              [](const ClassCandidate &lhs, const ClassCandidate &rhs) {
                if (lhs.rank != rhs.rank) {
                  return lhs.rank < rhs.rank;
                }
                return lhs.stem < rhs.stem;
              });
    for (const ClassCandidate &candidate : item_classes) {
      const std::string raw =
          StripAnyPrefix(candidate.stem, {"C_DOTA_Item_", "CDOTA_Item_"});
      const std::string ident = SanitizeIdent(ToPascal(raw));
      if (ident.empty()) {
        continue;
      }
      if (!seen.insert(LowerAscii(ident)).second) {
        continue;
      }
      // `item_blink`/`item_manta` are canonical aliases of the schema classes
      // BlinkDagger/MantaStyle; the reference resolves those through its
      // CANONICAL_ITEMS pin table, which this port does not carry. They stay
      // data-derived members and parity reports them as extras.
      const std::string name = "item_" + ToSnake(raw);
      tables.items.rows.push_back({name, ident, Fnv1a32(name)});
    }
    SortEnum(tables.items);
  }

  // ---- AbilityId: regular abilities, then special_bonus_* talents appended
  // exactly like the reference (hash/ident conflict -> drop with a counter).
  {
    std::set<std::string> seen_idents;
    std::set<std::uint32_t> seen_hashes;
    for (const std::string &name : ability_names) {
      if (name == "ability_base" || name == "Version" ||
          name.rfind("special_bonus_", 0) == 0) {
        continue;
      }
      const std::string ident = SanitizeIdent(ToPascal(name));
      if (ident.empty()) {
        tables.skips["domain_ids_ability_ident_empty"] += 1;
        continue;
      }
      if (!seen_idents.insert(LowerAscii(ident)).second) {
        tables.skips["domain_ids_duplicate_ability_ident"] += 1;
        continue;
      }
      seen_hashes.insert(Fnv1a32(name));
      tables.abilities.rows.push_back({name, ident, Fnv1a32(name)});
    }
    // Schema ability classes cover abilities the current script tree dropped
    // (the reference's `extra_abilities`); `aname = raw.lower()`.
    std::vector<ClassCandidate> ability_classes;
    if (!ir.classes.empty()) {
      for (const ClassIR &class_ir : ir.classes) {
        if (class_ir.name.rfind("C_DOTA_Ability_", 0) == 0 ||
            class_ir.name.rfind("CDOTA_Ability_", 0) == 0) {
          ability_classes.push_back({class_ir.name, 0});
        }
      }
    } else {
      const fs::path sdk_root =
          options.repo_root / "third_party" / "internal-sdk";
      const char *dirs[] = {"client/structs", "client", "server/structs",
                            "server"};
      for (int d = 0; d < 4; ++d) {
        ScanHeaderClasses(sdk_root / dirs[d], "C_DOTA_Ability_", d, false,
                          ability_classes);
        ScanHeaderClasses(sdk_root / dirs[d], "CDOTA_Ability_", d, false,
                          ability_classes);
      }
    }
    std::sort(ability_classes.begin(), ability_classes.end(),
              [](const ClassCandidate &lhs, const ClassCandidate &rhs) {
                if (lhs.rank != rhs.rank) {
                  return lhs.rank < rhs.rank;
                }
                return lhs.stem < rhs.stem;
              });
    for (const ClassCandidate &candidate : ability_classes) {
      const std::string raw =
          StripAnyPrefix(candidate.stem, {"C_DOTA_Ability_", "CDOTA_Ability_"});
      const std::string ident = SanitizeIdent(ToPascal(raw));
      if (ident.empty()) {
        continue;
      }
      if (!seen_idents.insert(LowerAscii(ident)).second) {
        continue;
      }
      const std::string name = LowerAscii(raw);
      const std::uint32_t hash = Fnv1a32(name);
      seen_hashes.insert(hash);
      tables.abilities.rows.push_back({name, ident, hash});
    }
    SortEnum(tables.abilities);
    for (const std::string &name : talent_names) {
      const std::string ident = SanitizeIdent(ToPascal(name));
      if (ident.empty()) {
        tables.skips["domain_ids_talent_ident_empty"] += 1;
        continue;
      }
      const std::uint32_t hash = Fnv1a32(name);
      if (!seen_idents.insert(LowerAscii(ident)).second) {
        tables.skips["domain_ids_talent_ident_taken"] += 1;
        continue;
      }
      if (!seen_hashes.insert(hash).second) {
        tables.skips["domain_ids_talent_hash_taken"] += 1;
        continue;
      }
      tables.abilities.rows.push_back({name, ident, hash});
    }
    // TalentId: the same members the reference folds into AbilityId.
    std::set<std::string> talent_idents;
    for (const std::string &name : talent_names) {
      const std::string ident = SanitizeIdent(ToPascal(name));
      if (ident.empty()) {
        continue;
      }
      if (!talent_idents.insert(LowerAscii(ident)).second) {
        tables.skips["domain_ids_duplicate_talent_ident"] += 1;
        continue;
      }
      tables.talents.rows.push_back({name, ident, Fnv1a32(name)});
    }
    SortEnum(tables.talents);
  }

  // ---- HeroId: the VPK roster plus schema hero classes the roster misses
  // (the reference's `extra_heroes`).
  {
    std::set<std::string> seen;
    for (const std::string &name : hero_names) {
      const std::string ident = HeroIdent(name);
      if (ident.empty()) {
        tables.skips["domain_ids_hero_ident_empty"] += 1;
        continue;
      }
      if (!seen.insert(LowerAscii(ident)).second) {
        tables.skips["domain_ids_duplicate_hero_ident"] += 1;
        continue;
      }
      tables.heroes.rows.push_back({name, ident, Fnv1a32(name)});
    }
    std::vector<ClassCandidate> hero_classes;
    const fs::path sdk_root =
        options.repo_root / "third_party" / "internal-sdk";
    const char *hero_dirs[] = {"client/structs", "client", "server/structs",
                               "server"};
    for (int d = 0; d < 4; ++d) {
      ScanHeaderClasses(sdk_root / hero_dirs[d], "C_DOTA_Unit_Hero_", d, false,
                        hero_classes);
      ScanHeaderClasses(sdk_root / hero_dirs[d], "CDOTA_Unit_Hero_", d, false,
                        hero_classes);
    }
    for (const ClassCandidate &candidate : hero_classes) {
      const std::string raw = StripAnyPrefix(
          candidate.stem, {"C_DOTA_Unit_Hero_", "CDOTA_Unit_Hero_"});
      const std::string engine_name = "npc_dota_hero_" + ToSnake(raw);
      const std::string ident = SanitizeIdent(ToPascal(raw));
      if (ident.empty()) {
        continue;
      }
      if (!seen.insert(LowerAscii(ident)).second) {
        continue;
      }
      tables.heroes.rows.push_back({engine_name, ident, Fnv1a32(engine_name)});
    }
    SortEnum(tables.heroes);
  }

  // ---- BuffId: schema modifier classes (dump) or internal-sdk headers.
  {
    std::vector<ClassCandidate> candidates;
    std::string source = "none";
    const fs::path sdk_root =
        options.repo_root / "third_party" / "internal-sdk";
    if (!ir.classes.empty()) {
      source = "dump_json";
      for (const ClassIR &class_ir : ir.classes) {
        const std::string prefix = "CDOTA_Modifier_";
        if (class_ir.name.rfind(prefix, 0) != 0) {
          continue;
        }
        candidates.push_back({class_ir.name, 0});
      }
    }
    if (candidates.empty()) {
      ScanHeaderClasses(sdk_root / "client" / "structs", "CDOTA_Modifier_", 0,
                        false, candidates);
      ScanHeaderClasses(sdk_root / "client", "CDOTA_Modifier_", 1, false,
                        candidates);
      ScanHeaderClasses(sdk_root / "server" / "structs", "CDOTA_Modifier_", 2,
                        false, candidates);
      ScanHeaderClasses(sdk_root / "server", "CDOTA_Modifier_", 3, false,
                        candidates);
      source = candidates.empty() ? "none" : "sdk_header";
    }
    tables.sources["buff"] = source;
    std::sort(candidates.begin(), candidates.end(),
              [](const ClassCandidate &lhs, const ClassCandidate &rhs) {
                if (lhs.rank != rhs.rank) {
                  return lhs.rank < rhs.rank;
                }
                return lhs.stem < rhs.stem;
              });
    // The reference deduplicates on the normalized modifier string.
    std::set<std::string> seen_norm;
    for (const ClassCandidate &candidate : candidates) {
      const std::string raw = StripPrefix(candidate.stem, "CDOTA_Modifier_");
      if (raw.empty()) {
        tables.skips["domain_ids_buff_raw_empty"] += 1;
        continue;
      }
      const std::string modifier = "modifier_" + ToSnake(raw);
      const std::string norm = [&modifier]() {
        std::string out;
        for (const char c : modifier) {
          if (IsAsciiAlnum(c)) {
            out.push_back(
                static_cast<char>(c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c));
          }
        }
        return out;
      }();
      if (!seen_norm.insert(norm).second) {
        tables.skips["domain_ids_duplicate_buff_norm"] += 1;
        continue;
      }
      const std::string ident = SanitizeIdent("Modifier_" + ToPascal(raw));
      if (ident.empty()) {
        tables.skips["domain_ids_buff_ident_empty"] += 1;
        continue;
      }
      tables.buffs.rows.push_back({modifier, ident, Fnv1a32(modifier)});
    }
    if (tables.buffs.rows.empty()) {
      tables.skips["buff_source_missing"] += 1;
    }
    SortEnum(tables.buffs);
  }

  // ---- UnitClassId: non-hero schema unit/building classes.
  {
    std::vector<ClassCandidate> candidates;
    std::string source = "none";
    const auto wanted = [](const std::string &name) {
      static const std::set<std::string> kPrefixes = {
          "C_DOTA_BaseNPC_", "CDOTA_BaseNPC_", "C_DOTA_Unit_",
          "CDOTA_Unit_",     "C_DOTA_NPC_",    "CDOTA_NPC_",
      };
      for (const std::string &prefix : kPrefixes) {
        if (name.rfind(prefix, 0) == 0) {
          return true;
        }
      }
      return false;
    };
    if (!ir.classes.empty()) {
      source = "dump_json";
      for (const ClassIR &class_ir : ir.classes) {
        const std::string &name = class_ir.name;
        if (!wanted(name) || name.find("_Hero_") != std::string::npos ||
            (name.size() >= 5 &&
             name.compare(name.size() - 5, 5, "_Hero") == 0)) {
          continue;
        }
        candidates.push_back({name, 0});
      }
    }
    if (candidates.empty()) {
      const fs::path sdk_root =
          options.repo_root / "third_party" / "internal-sdk";
      const char *patterns[] = {
          "C_DOTA_BaseNPC_", "CDOTA_BaseNPC_", "C_DOTA_Unit_",
          "CDOTA_Unit_",     "C_DOTA_NPC_",    "CDOTA_NPC_",
      };
      const char *dirs[] = {"client/structs", "client", "server/structs",
                            "server"};
      for (int d = 0; d < 4; ++d) {
        for (const char *prefix : patterns) {
          ScanHeaderClasses(sdk_root / dirs[d], prefix, d, true, candidates);
        }
      }
      source = candidates.empty() ? "none" : "sdk_header";
    }
    tables.sources["unit_class"] = source;
    std::sort(candidates.begin(), candidates.end(),
              [](const ClassCandidate &lhs, const ClassCandidate &rhs) {
                if (lhs.rank != rhs.rank) {
                  return lhs.rank < rhs.rank;
                }
                return lhs.stem < rhs.stem;
              });
    std::map<std::string, std::size_t> by_ident; // lower ident -> row index
    for (const ClassCandidate &candidate : candidates) {
      static const std::set<std::string> kStrip = {
          "C_DOTA_BaseNPC_", "CDOTA_BaseNPC_", "C_DOTA_Unit_",
          "CDOTA_Unit_",     "C_DOTA_NPC_",    "CDOTA_NPC_",
      };
      std::string raw = candidate.stem;
      for (const std::string &prefix : kStrip) {
        if (raw.rfind(prefix, 0) == 0) {
          raw = raw.substr(prefix.size());
          break;
        }
      }
      const std::string ident = SanitizeIdent(ToPascal(raw));
      if (ident.empty()) {
        tables.skips["domain_ids_unit_ident_empty"] += 1;
        continue;
      }
      const std::string key = LowerAscii(ident);
      const auto it = by_ident.find(key);
      if (it == by_ident.end()) {
        by_ident[key] = tables.unit_classes.rows.size();
        tables.unit_classes.rows.push_back(
            {candidate.stem, ident, Fnv1a32(candidate.stem)});
        continue;
      }
      // The reference's client pass keeps the `C_DOTA_*` spelling.
      DomainRow &row = tables.unit_classes.rows[it->second];
      if (row.name.rfind("CDOTA_", 0) == 0 &&
          candidate.stem.rfind("C_DOTA_", 0) == 0) {
        row.name = candidate.stem;
        row.hash = Fnv1a32(candidate.stem);
      } else {
        tables.skips["domain_ids_duplicate_unit_ident"] += 1;
      }
    }
    if (tables.unit_classes.rows.empty()) {
      tables.skips["unit_class_source_missing"] += 1;
    }
    SortEnum(tables.unit_classes);
  }

  // ---- SpecialKey: AbilityValues / AbilitySpecial keys from every
  // item/ability block (including ability definitions nested in hero files).
  {
    std::set<std::string> seen_strings;
    std::set<std::string> seen_idents;
    for (const KvBlock *block : scripts.ability_blocks) {
      for (const std::string &key : ExtractSpecialKeys(*block)) {
        if (!seen_strings.insert(key).second) {
          continue;
        }
        std::string ident = SanitizeIdent(ToPascal(key));
        if (ident.empty()) {
          tables.skips["domain_ids_special_ident_empty"] += 1;
          continue;
        }
        const std::string base = ident;
        int suffix = 2;
        while (!seen_idents.insert(LowerAscii(ident)).second) {
          ident = base + "_" + std::to_string(suffix);
          ++suffix;
        }
        tables.special_keys.rows.push_back({key, ident, Fnv1a32(key)});
      }
    }
    if (tables.special_keys.rows.empty()) {
      tables.skips["special_key_source_missing"] += 1;
    }
    SortEnum(tables.special_keys);
  }

  // ---- FacetId: every `Facets` key of every hero and unit block.
  {
    std::set<std::string> facet_names;
    for (const auto &[name, block] : scripts.heroes) {
      (void)name;
      const KvBlock *facets = block->FindBlock("Facets");
      if (facets == nullptr) {
        continue;
      }
      for (const auto &[facet_name, entry] : facets->items) {
        if (!facet_name.empty()) {
          facet_names.insert(facet_name);
        }
      }
    }
    for (const auto &[name, block] : scripts.units) {
      (void)name;
      const KvBlock *facets = block->FindBlock("Facets");
      if (facets == nullptr) {
        continue;
      }
      for (const auto &[facet_name, entry] : facets->items) {
        if (!facet_name.empty()) {
          facet_names.insert(facet_name);
        }
      }
    }
    std::set<std::string> seen;
    for (const std::string &name : facet_names) {
      std::string ident = SanitizeIdent(ToPascal(name));
      if (ident.empty()) {
        ident = "Facet";
      }
      const std::string base = ident;
      int suffix = 2;
      while (!seen.insert(LowerAscii(ident)).second) {
        ident = base + "_" + std::to_string(suffix);
        ++suffix;
      }
      tables.facets.rows.push_back({name, ident, Fnv1a32(name)});
    }
    if (tables.facets.rows.empty()) {
      tables.skips["facets_source_missing"] += 1;
    }
    SortEnum(tables.facets);
  }

  // ---- Lookup maps now that the enums are final.
  const auto ident_by_hash = [](const DomainEnum &e) {
    std::map<std::uint32_t, std::string> out;
    for (const DomainRow &row : e.rows) {
      out.emplace(row.hash, row.ident);
    }
    return out;
  };
  const std::map<std::uint32_t, std::string> item_idents =
      ident_by_hash(tables.items);
  const std::map<std::uint32_t, std::string> ability_idents =
      ident_by_hash(tables.abilities);
  const std::map<std::uint32_t, std::string> hero_idents =
      ident_by_hash(tables.heroes);

  // ---- Recipe graph from ItemRequirements (reference rules: every key under
  // ItemRequirements is one alternative build path, `*` marks a consumed
  // component, ItemCost is the recipe price).
  {
    std::size_t slots = 4;
    for (const auto &[name, block] : scripts.items) {
      const KvBlock *requirements = block->FindBlock("ItemRequirements");
      const std::string *result_name = block->FindScalar("ItemResult");
      if (requirements == nullptr || result_name == nullptr ||
          result_name->rfind("item_", 0) != 0 ||
          result_name->rfind("item_recipe_", 0) == 0) {
        continue;
      }
      const auto result_ident = item_idents.find(Fnv1a32(*result_name));
      if (result_ident == item_idents.end()) {
        tables.skips["recipes_result_unresolved"] += 1;
        continue;
      }
      std::int64_t recipe_cost = 0;
      if (const std::string *cost = block->FindScalar("ItemCost")) {
        recipe_cost = ParseInt(*cost).value_or(0);
      }
      std::vector<std::pair<std::vector<std::string>, std::uint32_t>> alts;
      for (const auto &[alt_key, alt] : requirements->items) {
        (void)alt_key;
        if (alt.IsBlock()) {
          tables.skips["recipes_alt_non_scalar"] += 1;
          continue;
        }
        std::vector<std::string> components;
        std::uint32_t mask = 0;
        std::size_t begin = 0;
        while (begin <= alt.value.size()) {
          const std::size_t end = alt.value.find(';', begin);
          const std::string_view raw =
              TrimView(std::string_view(alt.value).substr(
                  begin,
                  end == std::string::npos ? std::string::npos : end - begin));
          std::string part(raw);
          if (!part.empty()) {
            if (part.back() == '*') {
              if (components.size() < 32) {
                mask |= 1u << components.size();
              }
              part = std::string(
                  TrimView(std::string_view(part).substr(0, part.size() - 1)));
            }
            if (!part.empty()) {
              components.push_back(std::move(part));
            }
          }
          if (end == std::string::npos) {
            break;
          }
          begin = end + 1;
        }
        if (components.empty()) {
          tables.skips["recipes_alt_empty"] += 1;
          continue;
        }
        alts.emplace_back(std::move(components), mask);
      }
      for (auto &[components, mask] : alts) {
        std::vector<std::string> idents;
        bool resolved = true;
        for (const std::string &component : components) {
          const auto it = item_idents.find(Fnv1a32(component));
          if (it == item_idents.end()) {
            resolved = false;
            break;
          }
          idents.push_back(it->second);
        }
        if (!resolved || idents.empty()) {
          tables.skips["recipes_component_unresolved"] += 1;
          continue;
        }
        std::uint32_t truncated = mask;
        if (truncated >= (1u << 16)) {
          tables.skips["recipes_consumed_mask_truncated"] += 1;
          truncated &= 0xFFFFu;
        }
        slots = std::max(slots, idents.size());
        DomainRecipeRow row;
        row.result_hash = Fnv1a32(*result_name);
        row.result_ident = result_ident->second;
        row.component_idents = std::move(idents);
        row.consumed_mask = static_cast<std::uint16_t>(truncated);
        row.recipe_cost = ToU16(recipe_cost);
        tables.recipes.push_back(std::move(row));
      }
    }
    // db::RecipesFor() scans for a contiguous run of `result`, so rows are
    // sorted by (result hash, component identifiers) like the reference.
    std::sort(tables.recipes.begin(), tables.recipes.end(),
              [](const DomainRecipeRow &lhs, const DomainRecipeRow &rhs) {
                if (lhs.result_hash != rhs.result_hash) {
                  return lhs.result_hash < rhs.result_hash;
                }
                return lhs.component_idents < rhs.component_idents;
              });
    if (tables.recipes.empty()) {
      tables.skips["recipes_source_missing"] += 1;
    }
    tables.recipe_component_slots = slots;
  }

  // ---- Hero talents and facets from the data block backing each hero id.
  {
    for (const DomainRow &hero : tables.heroes.rows) {
      const std::string &engine_name = hero.name;
      const auto find_block =
          [&scripts](const std::string &name) -> const KvBlock * {
        const auto it = scripts.heroes.find(name);
        if (it != scripts.heroes.end()) {
          return it->second;
        }
        const auto unit = scripts.units.find(name);
        return unit == scripts.units.end() ? nullptr : unit->second;
      };
      const KvBlock *block = find_block(engine_name);
      if (block == nullptr && engine_name.rfind("npc_dota_hero_", 0) == 0) {
        block = find_block("npc_dota_" + engine_name.substr(14));
      }
      if (block == nullptr) {
        tables.skips["heroes_without_script_block"] += 1;
        continue;
      }
      std::vector<std::string> talents;
      for (int slot = 10; slot <= 17; ++slot) {
        const std::string key = "Ability" + std::to_string(slot);
        const std::string *ability = block->FindScalar(key);
        if (ability == nullptr || ability->empty() ||
            *ability == "generic_hidden") {
          continue;
        }
        const auto it = ability_idents.find(Fnv1a32(*ability));
        if (it == ability_idents.end()) {
          tables.skips["hero_talents_ability_unresolved"] += 1;
          continue;
        }
        talents.push_back(it->second);
      }
      if (!talents.empty()) {
        tables.hero_talents.push_back(
            {hero.hash, hero.ident, std::move(talents)});
      }
      const KvBlock *facets = block->FindBlock("Facets");
      if (facets == nullptr) {
        continue;
      }
      for (const auto &[facet_name, entry] : facets->items) {
        if (facet_name.empty()) {
          continue;
        }
        tables.hero_facets.push_back(
            {hero.hash, hero.ident, facet_name, Fnv1a32(facet_name)});
      }
    }
    // db::TalentsFor()/FacetsFor() scan by hero id: sort by hash first.
    std::sort(tables.hero_talents.begin(), tables.hero_talents.end(),
              [](const DomainTalentRow &lhs, const DomainTalentRow &rhs) {
                if (lhs.hero_hash != rhs.hero_hash) {
                  return lhs.hero_hash < rhs.hero_hash;
                }
                return lhs.hero_ident < rhs.hero_ident;
              });
    std::sort(tables.hero_facets.begin(), tables.hero_facets.end(),
              [](const DomainFacetRow &lhs, const DomainFacetRow &rhs) {
                if (lhs.hero_hash != rhs.hero_hash) {
                  return lhs.hero_hash < rhs.hero_hash;
                }
                if (lhs.facet_hash != rhs.facet_hash) {
                  return lhs.facet_hash < rhs.facet_hash;
                }
                return lhs.hero_ident < rhs.hero_ident;
              });
    if (tables.hero_talents.empty()) {
      tables.skips["hero_talents_source_missing"] += 1;
    }
    if (tables.hero_facets.empty()) {
      tables.skips["hero_facets_source_missing"] += 1;
    }
  }

  tables.counts["special_keys"] =
      static_cast<std::int64_t>(tables.special_keys.rows.size());
  tables.counts["items"] = static_cast<std::int64_t>(tables.items.rows.size());
  tables.counts["abilities"] =
      static_cast<std::int64_t>(tables.abilities.rows.size());
  tables.counts["heroes"] =
      static_cast<std::int64_t>(tables.heroes.rows.size());
  tables.counts["buffs"] = static_cast<std::int64_t>(tables.buffs.rows.size());
  tables.counts["unit_classes"] =
      static_cast<std::int64_t>(tables.unit_classes.rows.size());
  tables.counts["facets"] =
      static_cast<std::int64_t>(tables.facets.rows.size());
  tables.counts["talents"] =
      static_cast<std::int64_t>(tables.talents.rows.size());
  tables.counts["recipes"] = static_cast<std::int64_t>(tables.recipes.size());
  tables.counts["hero_talents"] =
      static_cast<std::int64_t>(tables.hero_talents.size());
  tables.counts["hero_facets"] =
      static_cast<std::int64_t>(tables.hero_facets.size());
  return tables;
}

// ---------------------------------------------------------------------------
// Dispatch
// ---------------------------------------------------------------------------

const char *ToString(DomainFamily family) noexcept {
  switch (family) {
  case DomainFamily::Ids:
    return "ids";
  case DomainFamily::Recipes:
    return "recipes";
  case DomainFamily::Talents:
    return "talents";
  case DomainFamily::Facets:
    return "facets";
  }
  return "ids";
}

const char *DomainFamilyFlag(DomainFamily family) noexcept {
  switch (family) {
  case DomainFamily::Ids:
    return "domain-ids";
  case DomainFamily::Recipes:
    return "recipes";
  case DomainFamily::Talents:
    return "talents";
  case DomainFamily::Facets:
    return "facets";
  }
  return "domain-ids";
}

const char *DomainArtifactName(DomainFamily family) noexcept {
  switch (family) {
  case DomainFamily::Ids:
    return "domain_ids.gen.hpp";
  case DomainFamily::Recipes:
    return "game_database_recipes.gen.hpp";
  case DomainFamily::Talents:
    return "game_database_talents.gen.hpp";
  case DomainFamily::Facets:
    return "game_database_facets.gen.hpp";
  }
  return "domain_ids.gen.hpp";
}

bool ParseDomainFamily(std::string_view name, DomainFamily &out) noexcept {
  if (name == "domain-ids") {
    out = DomainFamily::Ids;
    return true;
  }
  if (name == "recipes") {
    out = DomainFamily::Recipes;
    return true;
  }
  if (name == "talents") {
    out = DomainFamily::Talents;
    return true;
  }
  if (name == "facets") {
    out = DomainFamily::Facets;
    return true;
  }
  return false;
}

bool RenderDomain(DomainFamily family, const DomainTables &tables,
                  std::string &out, std::string &error) {
  error.clear();
  switch (family) {
  case DomainFamily::Ids:
    return RenderDomainIds(tables, out, error);
  case DomainFamily::Recipes:
    return RenderRecipes(tables, out, error);
  case DomainFamily::Talents:
    return RenderTalents(tables, out, error);
  case DomainFamily::Facets:
    return RenderFacets(tables, out, error);
  }
  error = "unknown domain family";
  return false;
}

bool WriteDomainArtifact(DomainFamily family, const DomainTables &tables,
                         const fs::path &out_dir, std::size_t &bytes_written,
                         std::string &error) {
  std::string text;
  if (!RenderDomain(family, tables, text, error)) {
    return false;
  }
  if (!WriteFileBytes(out_dir / DomainArtifactName(family), text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

} // namespace fentanyl::codegen
