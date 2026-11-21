// Shared builder for the four domain artifacts plus the deterministic dispatch.
//
// Everything here is a port of the data-driven halves of
// tools/gen_domain_sdk.py:
//
//   `discover_sources`     -> canonical pins, special keys, item/ability/hero/
//                             unit ids, modifier (BuffId) and unit-class
//                             discovery, ItemRequirements recipe graph, hero
//                             Facets.
//   `write_domain_ids`     -> enumerator spelling and dedup rules.
//   `write_game_database_` -> RecipeSpec / HeroTalentSpec / HeroFacetSpec rows.
//
// The reference's CANONICAL_* pin tables live in canonical_tables.{hpp,cpp};
// the Lua gameplay dumps and the wrapper snapshot are read by lua_scan.cpp and
// wrapper_archive.cpp. Any input that is absent or unparsable increments a skip
// counter.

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

#include "canonical_tables.hpp"
#include "domain_render.hpp"
#include "fentanyl/codegen/json_io.hpp"
#include "fentanyl/codegen/kv.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"
#include "lua_scan.hpp"
#include "wrapper_archive.hpp"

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
    // The reference collects `_collect_ability_blocks` (blocks that carry
    // AbilityBehavior/AbilityValues/AbilitySpecial/ItemCost), not every child.
    CollectAbilityBlocks(*table, scripts.items);
    any = !scripts.items.empty() || any;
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

// ---------------------------------------------------------------------------
// Reference-discovery helpers (tools/gen_domain_sdk.py: discover_sources)
// ---------------------------------------------------------------------------

// `re.sub(r"[^a-z0-9]", "", s.lower())` (norm_key / modifier normalization).
std::string NormalizeAlnum(std::string_view text) {
  std::string out;
  out.reserve(text.size());
  for (const char c : text) {
    if (IsAsciiAlnum(c)) {
      out.push_back(c >= 'A' && c <= 'Z' ? static_cast<char>(c - 'A' + 'a')
                                         : c);
    }
  }
  return out;
}

std::string NormalizeModifier(std::string_view modifier) {
  static constexpr std::string_view kPrefix = "modifier_";
  if (modifier.rfind(kPrefix, 0) == 0) {
    modifier.remove_prefix(kPrefix.size());
  }
  return NormalizeAlnum(modifier);
}

std::string StripUnderscores(std::string_view text) {
  std::string out;
  out.reserve(text.size());
  for (const char c : text) {
    if (c != '_') {
      out.push_back(c);
    }
  }
  return out;
}

// Sorted header stems of one internal-sdk directory (Python
// `sorted(glob(...))`).
std::vector<std::string> SortedHeaderStems(const fs::path &dir,
                                           std::string_view prefix,
                                           bool skip_heroes) {
  std::vector<std::string> stems;
  if (!PathIsDirectory(dir)) {
    return stems;
  }
  std::error_code error;
  fs::directory_iterator it(dir, fs::directory_options::skip_permission_denied,
                            error);
  const fs::directory_iterator end;
  if (error) {
    return stems;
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
    if (skip_heroes && (stem.find("_Hero_") != std::string::npos ||
                        (stem.size() >= 5 &&
                         stem.compare(stem.size() - 5, 5, "_Hero") == 0))) {
      continue;
    }
    stems.push_back(stem);
  }
  std::sort(stems.begin(), stems.end());
  return stems;
}

// `--lua-lib` tables plus the wrapper snapshot.
struct WrapperAbility {
  std::string raw;
  std::vector<std::string> specials;
};

struct WrapperInputs {
  bool loaded = false;
  std::vector<std::string> items;  // item_* stems
  std::vector<std::string> heroes; // npc_dota_hero_* stems
  std::vector<WrapperAbility> abilities;
  std::vector<std::string> modifiers; // dump_mod_names.json order
  // (block spelling, GetSpecialValue tokens) in archive-path order: ability
  // files sort before item files, and the reference registers specials in that
  // same order (it decides the `_2` suffixes of colliding spellings).
  std::vector<std::pair<std::string, std::vector<std::string>>> specials;
  bool Load(const fs::path &zip_path,
            std::map<std::string, std::int64_t> &skips);
};

// `GetSpecialValue("name")` tokens in file order (reference regex).
std::vector<std::string> WrapperSpecialValues(std::string_view text) {
  std::vector<std::string> out;
  static constexpr std::string_view kNeedle = "GetSpecialValue(";
  std::size_t at = 0;
  while ((at = text.find(kNeedle, at)) != std::string_view::npos) {
    std::size_t cursor = at + kNeedle.size();
    if (cursor >= text.size() ||
        (text[cursor] != '"' && text[cursor] != '\'')) {
      at = cursor;
      continue;
    }
    const char quote = text[cursor];
    ++cursor;
    const std::size_t start = cursor;
    while (cursor < text.size() &&
           (IsAsciiAlnum(text[cursor]) || text[cursor] == '_')) {
      ++cursor;
    }
    if (cursor > start && cursor < text.size() && text[cursor] == quote) {
      out.emplace_back(text.substr(start, cursor - start));
      ++cursor;
    }
    at = cursor;
  }
  return out;
}

// `@WrapperClass("name")` (reference regex), empty when absent.
std::string WrapperClassName(std::string_view text) {
  static constexpr std::string_view kNeedle = "@WrapperClass(";
  const std::size_t at = text.find(kNeedle);
  if (at == std::string_view::npos) {
    return {};
  }
  std::size_t cursor = at + kNeedle.size();
  if (cursor >= text.size() || text[cursor] != '"') {
    return {};
  }
  ++cursor;
  const std::size_t start = cursor;
  while (cursor < text.size() && text[cursor] != '"') {
    ++cursor;
  }
  return cursor >= text.size()
             ? std::string()
             : std::string(text.substr(start, cursor - start));
}

std::string PathStem(std::string_view name) {
  const std::size_t slash = name.rfind('/');
  const std::string_view base =
      slash == std::string_view::npos ? name : name.substr(slash + 1);
  const std::size_t dot = base.rfind('.');
  return std::string(dot == std::string_view::npos ? base
                                                   : base.substr(0, dot));
}

bool WrapperInputs::Load(const fs::path &zip_path,
                         std::map<std::string, std::int64_t> &skips) {
  WrapperArchive archive;
  std::string error;
  if (zip_path.empty() || !PathIsFile(zip_path) ||
      !archive.Load(zip_path, error)) {
    skips["wrapper_archive_missing"] += 1;
    return false;
  }
  std::vector<std::string> names = archive.names();
  std::sort(names.begin(), names.end());
  static constexpr std::string_view kWrapperHeroPrefix =
      "wrapper-master/wrapper/Objects/Heroes/";
  static constexpr std::string_view kWrapperItemPrefix =
      "wrapper-master/wrapper/Objects/Items/";
  static constexpr std::string_view kWrapperAbilityPrefix =
      "wrapper-master/wrapper/Objects/Abilities/";
  for (const std::string &name : names) {
    if (name.size() < 3 || name.compare(name.size() - 3, 3, ".ts") != 0) {
      continue;
    }
    if (name.rfind(kWrapperHeroPrefix, 0) == 0) {
      const std::string stem = PathStem(name);
      if (stem.rfind("npc_dota_hero_", 0) == 0) {
        heroes.push_back(stem);
      }
      continue;
    }
    if (name.rfind(kWrapperItemPrefix, 0) == 0) {
      const std::string stem = PathStem(name);
      if (stem.rfind("item_", 0) != 0) {
        continue;
      }
      std::string text;
      if (!archive.ReadText(name, text, error)) {
        skips["wrapper_archive_entry_error"] += 1;
        continue;
      }
      specials.emplace_back(stem, WrapperSpecialValues(text));
      items.push_back(stem);
      continue;
    }
    if (name.rfind(kWrapperAbilityPrefix, 0) == 0) {
      const std::string stem = PathStem(name);
      // Reference: hfolder = parts[4]; folders under Base are skipped.
      const std::size_t start = kWrapperAbilityPrefix.size();
      const std::size_t slash = name.find('/', start);
      if (slash == std::string::npos) {
        continue;
      }
      const std::string hfolder = name.substr(start, slash - start);
      if (hfolder == "Base") {
        continue;
      }
      std::string text;
      if (!archive.ReadText(name, text, error)) {
        skips["wrapper_archive_entry_error"] += 1;
        continue;
      }
      WrapperAbility ability;
      const std::string annotated = WrapperClassName(text);
      ability.raw = annotated.empty() ? stem : annotated;
      ability.specials = WrapperSpecialValues(text);
      specials.emplace_back(ability.raw, ability.specials);
      abilities.push_back(std::move(ability));
    }
  }
  // dump_mod_names.json: [[name, ...], ...] in JSON order.
  const auto *json_entry =
      archive.Find("wrapper-master/tools/dumps/dump_mod_names.json");
  if (json_entry != nullptr) {
    std::string text;
    if (archive.ReadText("wrapper-master/tools/dumps/dump_mod_names.json", text,
                         error)) {
      Json document;
      if (ParseJson(text, document) && document.is_array()) {
        for (const Json &row : document) {
          if (!row.is_array() || row.empty() || !row.front().is_string()) {
            continue;
          }
          const std::string value = row.front().get<std::string>();
          if (value.rfind("modifier_", 0) == 0) {
            modifiers.push_back(value);
          }
        }
      }
    }
  } else {
    skips["wrapper_mod_names_missing"] += 1;
  }
  loaded = true;
  return true;
}

// ---------------------------------------------------------------------------
// Reference discovery state
// ---------------------------------------------------------------------------

struct AbilityState {
  std::string cpp_cls;
  std::string enum_ident;
  std::string raw_name;
};

struct DiscoveryState {
  std::vector<std::pair<std::string, std::string>> special_keys; // ident, raw
  std::map<std::string, std::string> special_by_raw;
  std::set<std::string> special_used; // lowercase enumerators

  std::vector<std::pair<std::string, std::string>> extra_items; // cls, iname
  std::vector<std::pair<std::string, std::string>>
      extra_abilities; // ident, raw
  std::vector<std::pair<std::string, std::string>> talent_abilities;
  std::vector<std::pair<std::string, std::string>> extra_heroes; // cls, hname
  std::vector<std::pair<std::string, std::string>> extra_buffs;  // ident, raw

  std::map<std::string, AbilityState> ability_map;         // cpp cls lower
  std::map<std::string, AbilityState> canonical_abilities; // canonical cls
  std::set<std::string> known_item_names;
  std::set<std::string> known_item_classes; // lower
  std::set<std::string> known_hero_classes; // lower
  std::set<std::string> known_ability_names;
  std::set<std::string> known_ability_idents; // lower
  std::set<std::string> known_buff_names;
  std::set<std::string> known_buff_idents; // lower
};

const char *LookupCanonicalAbilityClass(std::string_view k_low) {
  for (const CanonicalAbilityClass &row : CanonicalAbilityClasses()) {
    if (k_low == row.norm) {
      return row.cls;
    }
  }
  return nullptr;
}

void SeedCanonicalSpecialKeys(DiscoveryState &state) {
  for (const CanonicalSpecialKey &row : CanonicalSpecialKeys()) {
    const std::string raw = row.raw;
    const auto existing = state.special_by_raw.find(raw);
    if (existing != state.special_by_raw.end()) {
      // Same raw spelling already pinned: intentional same-hash alias.
      if (existing->second != row.ident) {
        state.special_keys.emplace_back(row.ident, raw);
      }
      state.special_used.insert(LowerAscii(row.ident));
      continue;
    }
    const std::string low = LowerAscii(row.ident);
    if (state.special_used.find(low) != state.special_used.end()) {
      continue; // name taken by another raw string: pin-only, never rename
    }
    state.special_used.insert(low);
    state.special_keys.emplace_back(row.ident, raw);
    state.special_by_raw[raw] = row.ident;
  }
}

void RegisterSpecial(DiscoveryState &state, std::string_view raw) {
  if (state.special_by_raw.find(std::string(raw)) !=
      state.special_by_raw.end()) {
    return;
  }
  std::string candidate = SanitizeIdent(ToPascal(raw));
  if (candidate.empty()) {
    candidate = "SpecialValue";
  }
  std::string ident = candidate;
  int suffix = 2;
  while (state.special_used.find(LowerAscii(ident)) !=
         state.special_used.end()) {
    ident = candidate + "_" + std::to_string(suffix);
    ++suffix;
  }
  state.special_used.insert(LowerAscii(ident));
  state.special_keys.emplace_back(ident, std::string(raw));
  state.special_by_raw[std::string(raw)] = ident;
}

std::string UniqueIdent(std::string_view candidate, std::set<std::string> &used,
                        std::string_view prefix) {
  std::string ident = SanitizeIdent(candidate);
  if (ident.empty()) {
    ident = std::string(prefix);
  }
  if (used.insert(LowerAscii(ident)).second) {
    return ident;
  }
  int suffix = 2;
  for (;;) {
    std::string next = ident + "_" + std::to_string(suffix);
    if (used.insert(LowerAscii(next)).second) {
      return next;
    }
    ++suffix;
  }
}

AbilityState &EnsureAbility(DiscoveryState &state, std::string_view raw_name,
                            std::string_view enum_ident) {
  const std::string cpp_cls = SanitizeIdent(ToPascal(raw_name));
  const std::string k_low = LowerAscii(cpp_cls);
  if (const char *canonical_cls = LookupCanonicalAbilityClass(k_low);
      canonical_cls != nullptr) {
    const auto inserted = state.canonical_abilities.try_emplace(
        canonical_cls, AbilityState{canonical_cls, std::string(enum_ident),
                                    std::string(raw_name)});
    return inserted.first->second;
  }
  const std::string raw(raw_name);
  const std::string ident(enum_ident);
  if (state.known_ability_names.find(raw) == state.known_ability_names.end() &&
      state.known_ability_idents.find(LowerAscii(ident)) ==
          state.known_ability_idents.end()) {
    state.known_ability_names.insert(raw);
    state.known_ability_idents.insert(LowerAscii(ident));
    state.extra_abilities.emplace_back(ident, raw);
  }
  std::string ab_enum = ident;
  for (const CanonicalAbility &canonical : CanonicalAbilities()) {
    if (LowerAscii(ToPascal(canonical.ident)) == k_low ||
        StripUnderscores(canonical.raw) == k_low) {
      ab_enum = canonical.ident;
      break;
    }
  }
  const auto inserted =
      state.ability_map.try_emplace(k_low, AbilityState{cpp_cls, ab_enum, raw});
  return inserted.first->second;
}

// `ensure_buff`: canonical modifiers keep their pin, data-derived ones dedup on
// the normalized modifier spelling (`[^a-z0-9]` removed after the prefix).
void EnsureBuff(DiscoveryState &state,
                const std::map<std::string, std::string> &canonical_norms,
                std::set<std::string> &seen_norms, std::string_view enum_ident,
                std::string_view modifier) {
  const std::string norm = NormalizeModifier(modifier);
  if (canonical_norms.find(norm) != canonical_norms.end()) {
    return;
  }
  if (!seen_norms.insert(norm).second) {
    return;
  }
  const std::string raw(modifier);
  const std::string ident(enum_ident);
  if (state.known_buff_names.find(raw) != state.known_buff_names.end() ||
      state.known_buff_idents.find(LowerAscii(ident)) !=
          state.known_buff_idents.end()) {
    return;
  }
  state.known_buff_names.insert(raw);
  state.known_buff_idents.insert(LowerAscii(ident));
  state.extra_buffs.emplace_back(ident, raw);
}

// Internal-sdk roots in the reference order (dump base first, then the
// checked-in client structs).
std::vector<fs::path> DiscoveryRoots(const DomainOptions &options) {
  std::vector<fs::path> roots;
  fs::path dump = options.dump_dir;
  if (dump.empty()) {
    dump = options.repo_root / "third_party";
  }
  const fs::path base =
      PathIsDirectory(dump / "internal-sdk") ? dump / "internal-sdk" : dump;
  for (const char *sub :
       {"client/structs", "client", "server/structs", "server"}) {
    const fs::path candidate = base / sub;
    if (PathIsDirectory(candidate)) {
      roots.push_back(candidate);
    }
  }
  const fs::path checked_in =
      options.repo_root / "third_party" / "internal-sdk" / "client" / "structs";
  if (PathIsDirectory(checked_in)) {
    bool present = false;
    for (const fs::path &root : roots) {
      if (root.lexically_normal() == checked_in.lexically_normal()) {
        present = true;
        break;
      }
    }
    if (!present) {
      roots.push_back(checked_in);
    }
  }
  return roots;
}

fs::path ResolveWrapperZip(const DomainOptions &options) {
  // An explicit path is authoritative (a missing file means "no wrapper
  // snapshot"), so hermetic tests can suppress the repository archive.
  if (!options.wrapper_zip.empty()) {
    return PathIsFile(options.wrapper_zip) ? options.wrapper_zip : fs::path();
  }
  const fs::path candidates[] = {
      options.repo_root / "third_party" / "wrapper-master.zip",
      options.repo_root / "tools" / "wrapper-master.zip",
      options.repo_root / "wrapper-master.zip",
  };
  for (const fs::path &candidate : candidates) {
    if (!candidate.empty() && PathIsFile(candidate)) {
      return candidate;
    }
  }
  return {};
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

// ---------------------------------------------------------------------------
// Builder
// ---------------------------------------------------------------------------

// `re.sub(r"[^A-Za-z0-9]", "_", raw)` (reference Lua prefix spelling; unlike
// sanitize_ident it keeps a leading digit and never appends a keyword guard).
std::string ReplaceNonAlnum(std::string_view text) {
  std::string out;
  out.reserve(text.size());
  for (const char c : text) {
    out.push_back(IsAsciiAlnum(c) ? c : '_');
  }
  return out;
}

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

  // ---- Canonical pins (reference CANONICAL_* tables) ----------------------
  DiscoveryState discovery;
  SeedCanonicalSpecialKeys(discovery);
  std::map<std::string, std::string> canonical_buff_norms;
  for (const CanonicalItem &item : CanonicalItems()) {
    discovery.known_item_classes.insert(LowerAscii(item.cls));
  }
  for (const CanonicalHero &hero : CanonicalHeroes()) {
    discovery.known_hero_classes.insert(LowerAscii(hero.cls));
  }
  for (const CanonicalAbility &ability : CanonicalAbilities()) {
    discovery.known_ability_names.insert(ability.raw);
    discovery.known_ability_idents.insert(LowerAscii(ability.ident));
  }
  for (const CanonicalBuff &buff : CanonicalBuffs()) {
    discovery.known_buff_names.insert(buff.raw);
    discovery.known_buff_idents.insert(LowerAscii(buff.ident));
    canonical_buff_norms[NormalizeModifier(buff.raw)] = buff.cls;
  }
  std::map<std::string, std::string> canonical_item_aliases;
  for (const CanonicalItem &item : CanonicalItems()) {
    const std::string iname = item.iname;
    const std::string short_key =
        NormalizeAlnum(iname.rfind("item_", 0) == 0 ? iname.substr(5) : iname);
    canonical_item_aliases[short_key] = LowerAscii(item.cls);
    canonical_item_aliases[LowerAscii(iname)] = LowerAscii(item.cls);
  }

  // ---- Wrapper snapshot (TS object names + dump_mod_names.json) ----------
  WrapperInputs wrapper;
  wrapper.Load(ResolveWrapperZip(options), tables.skips);
  tables.sources["wrapper"] = wrapper.loaded ? "wrapper_zip" : "none";
  std::set<std::string> buff_norms;
  if (wrapper.loaded) {
    // Specials are registered in archive-path order, matching the reference.
    for (const auto &[spelling, specials] : wrapper.specials) {
      (void)spelling;
      for (const std::string &special : specials) {
        RegisterSpecial(discovery, special);
      }
    }
    for (const std::string &iname : wrapper.items) {
      const std::string cls = SanitizeIdent(ToPascal(iname.substr(5)));
      if (cls.empty()) {
        continue;
      }
      if (discovery.known_item_classes.insert(LowerAscii(cls)).second) {
        discovery.known_item_names.insert(iname);
        discovery.extra_items.emplace_back(cls, iname);
      }
    }
    for (const WrapperAbility &ability : wrapper.abilities) {
      const std::string ident = SanitizeIdent(ToPascal(ability.raw));
      if (ident.empty()) {
        continue;
      }
      EnsureAbility(discovery, ability.raw, ident);
    }
    for (const std::string &hname : wrapper.heroes) {
      const std::string cls = SanitizeIdent(ToPascal(hname.substr(14)));
      if (cls.empty()) {
        continue;
      }
      if (discovery.known_hero_classes.insert(LowerAscii(cls)).second) {
        discovery.extra_heroes.emplace_back(cls, hname);
      }
    }
    for (const std::string &modifier : wrapper.modifiers) {
      const std::string ident =
          SanitizeIdent("Modifier_" + ToPascal(modifier.substr(9)));
      EnsureBuff(discovery, canonical_buff_norms, buff_norms, ident, modifier);
    }
  }

  // ---- Internal-sdk schema classes ---------------------------------------
  const std::vector<fs::path> roots = DiscoveryRoots(options);
  const auto strip_any = [](std::string_view stem,
                            std::initializer_list<std::string_view> prefixes) {
    return StripAnyPrefix(stem, prefixes);
  };
  for (const fs::path &root : roots) {
    for (const char *prefix : {"C_DOTA_Item_", "CDOTA_Item_"}) {
      for (const std::string &stem : SortedHeaderStems(root, prefix, false)) {
        const std::string raw =
            strip_any(stem, {"C_DOTA_Item_", "CDOTA_Item_"});
        const std::string cls = SanitizeIdent(ToPascal(raw));
        if (cls.empty() ||
            !discovery.known_item_classes.insert(LowerAscii(cls)).second) {
          continue;
        }
        const std::string iname = "item_" + ToSnake(raw);
        discovery.known_item_names.insert(iname);
        discovery.extra_items.emplace_back(cls, iname);
      }
    }
    for (const char *prefix : {"C_DOTA_Unit_Hero_", "CDOTA_Unit_Hero_"}) {
      for (const std::string &stem : SortedHeaderStems(root, prefix, false)) {
        const std::string raw =
            strip_any(stem, {"C_DOTA_Unit_Hero_", "CDOTA_Unit_Hero_"});
        const std::string cls = SanitizeIdent(ToPascal(raw));
        if (cls.empty() ||
            !discovery.known_hero_classes.insert(LowerAscii(cls)).second) {
          continue;
        }
        discovery.extra_heroes.emplace_back(cls,
                                            "npc_dota_hero_" + ToSnake(raw));
      }
    }
    for (const char *prefix : {"C_DOTA_Ability_", "CDOTA_Ability_"}) {
      for (const std::string &stem : SortedHeaderStems(root, prefix, false)) {
        const std::string raw =
            strip_any(stem, {"C_DOTA_Ability_", "CDOTA_Ability_"});
        const std::string aname = LowerAscii(raw);
        const std::string ident = SanitizeIdent(ToPascal(raw));
        if (aname.empty() || ident.empty()) {
          continue;
        }
        EnsureAbility(discovery, aname, ident);
      }
    }
    for (const std::string &stem :
         SortedHeaderStems(root, "CDOTA_Modifier_", false)) {
      const std::string raw = StripPrefix(stem, "CDOTA_Modifier_");
      if (raw.empty()) {
        continue;
      }
      const std::string ident = SanitizeIdent("Modifier_" + ToPascal(raw));
      EnsureBuff(discovery, canonical_buff_norms, buff_norms, ident,
                 "modifier_" + ToSnake(raw));
    }
  }
  tables.sources["buff"] =
      !roots.empty() ? "sdk_header" : (wrapper.loaded ? "wrapper_zip" : "none");

  // ---- VPK gameplay scripts (dictionary order like the reference) --------
  std::map<std::string, const VDataEntryIR *> vdata_items;
  std::map<std::string, const VDataEntryIR *> vdata_abilities;
  for (const VDataEntryIR &entry : ir.vdata) {
    if (entry.table == "items") {
      vdata_items[entry.name] = &entry;
    } else if (entry.table == "abilities") {
      vdata_abilities[entry.name] = &entry;
    } else if (entry.table == "heroes") {
      // HeroId is the wrapper/header/Lua class set, exactly like the
      // reference; the VPK roster only feeds talents/facets lookups.
    } else if (entry.table == "units") {
      // Units are discovered from the script tree below (Facets).
    } else if (entry.table == "ability_ids") {
      // npc_ability_ids.txt is read from the scripts for the talent set.
    } else {
      tables.skips["vdata_unknown_table"] += 1;
    }
  }
  if (ir.vdata.empty()) {
    tables.skips["vdata_source_missing"] += 1;
  }

  // Items: script blocks that carry Ability*/ItemCost (reference
  // `_collect_ability_blocks`); fall back to the loader's vdata table.
  {
    std::vector<std::string> item_order;
    if (!scripts.items.empty()) {
      item_order.reserve(scripts.items.size());
      for (const auto &[name, block] : scripts.items) {
        (void)block;
        item_order.push_back(name);
      }
    } else {
      item_order.reserve(vdata_items.size());
      for (const auto &[name, entry] : vdata_items) {
        (void)entry;
        item_order.push_back(name);
      }
    }
    for (const std::string &iname : item_order) {
      if (iname.rfind("item_", 0) != 0) {
        tables.skips["domain_ids_item_out_of_namespace"] += 1;
        continue;
      }
      const std::string short_key = NormalizeAlnum(iname.substr(5));
      const std::string cls = SanitizeIdent(ToPascal(iname.substr(5)));
      if (cls.empty()) {
        tables.skips["domain_ids_item_ident_empty"] += 1;
        continue;
      }
      const KvBlock *block = nullptr;
      const auto found = scripts.items.find(iname);
      if (found != scripts.items.end()) {
        block = found->second;
      }
      if (block != nullptr) {
        for (const std::string &special : ExtractSpecialKeys(*block)) {
          RegisterSpecial(discovery, special);
        }
      }
      if (iname.rfind("item_recipe_", 0) == 0) {
        continue; // reference excludes recipe scrolls from `extra_items`
      }
      if (discovery.known_item_classes.find(LowerAscii(cls)) !=
              discovery.known_item_classes.end() ||
          canonical_item_aliases.find(short_key) !=
              canonical_item_aliases.end()) {
        continue;
      }
      discovery.known_item_names.insert(iname);
      discovery.known_item_classes.insert(LowerAscii(cls));
      discovery.extra_items.emplace_back(cls, iname);
    }
  }

  // Abilities: script blocks (special_bonus_* go to the talent list).
  {
    std::vector<std::string> ability_order;
    if (!scripts.abilities.empty()) {
      ability_order.reserve(scripts.abilities.size());
      for (const auto &[name, block] : scripts.abilities) {
        (void)block;
        ability_order.push_back(name);
      }
    } else {
      ability_order.reserve(vdata_abilities.size());
      for (const auto &[name, entry] : vdata_abilities) {
        (void)entry;
        ability_order.push_back(name);
      }
    }

    // Index existing abilities by normalized raw name and class stem.
    std::map<std::string, const AbilityState *> ab_by_norm;
    for (const auto &[key, meta] : discovery.ability_map) {
      (void)key;
      ab_by_norm.emplace(NormalizeAlnum(meta.raw_name), &meta);
      ab_by_norm.emplace(LowerAscii(meta.cpp_cls), &meta);
    }
    for (const auto &[cls, meta] : discovery.canonical_abilities) {
      (void)cls;
      ab_by_norm.emplace(NormalizeAlnum(meta.raw_name), &meta);
      ab_by_norm.emplace(LowerAscii(meta.cpp_cls), &meta);
    }
    for (const CanonicalAbility &canonical : CanonicalAbilities()) {
      const std::string normalized = NormalizeAlnum(canonical.raw);
      for (const CanonicalAbilityClass &mapping : CanonicalAbilityClasses()) {
        if (mapping.norm != normalized ||
            discovery.canonical_abilities.find(mapping.cls) !=
                discovery.canonical_abilities.end()) {
          continue;
        }
        const auto inserted = discovery.canonical_abilities.try_emplace(
            mapping.cls,
            AbilityState{mapping.cls, canonical.ident, canonical.raw});
        ab_by_norm.emplace(normalized, &inserted.first->second);
        ab_by_norm.emplace(LowerAscii(mapping.cls), &inserted.first->second);
        break;
      }
    }

    for (const std::string &aname : ability_order) {
      if (aname == "ability_base" || aname == "Version") {
        continue;
      }
      const auto block_it = scripts.abilities.find(aname);
      const KvBlock *block =
          block_it == scripts.abilities.end() ? nullptr : block_it->second;
      if (aname.rfind("special_bonus_", 0) == 0) {
        const std::string ident = SanitizeIdent(ToPascal(aname));
        if (!ident.empty()) {
          discovery.talent_abilities.emplace_back(ident, aname);
        }
        continue; // the reference never registers talent AbilityValues keys
      }
      if (block != nullptr) {
        for (const std::string &special : ExtractSpecialKeys(*block)) {
          RegisterSpecial(discovery, special);
        }
      }
      if (ab_by_norm.find(NormalizeAlnum(aname)) != ab_by_norm.end()) {
        continue;
      }
      const std::string ident = SanitizeIdent(ToPascal(aname));
      if (ident.empty()) {
        continue;
      }
      AbilityState &meta = EnsureAbility(discovery, aname, ident);
      ab_by_norm[NormalizeAlnum(aname)] = &meta;
      ab_by_norm.emplace(LowerAscii(meta.cpp_cls), &meta);
    }

    // Complete the talent set from npc_ability_ids.txt (many talents have no
    // definition block but hero slots still reference them).
    std::set<std::uint32_t> talent_hashes;
    for (const auto &[ident, raw] : discovery.talent_abilities) {
      (void)ident;
      talent_hashes.insert(Fnv1a32(raw));
    }
    const auto add_talent = [&discovery,
                             &talent_hashes](const std::string &name) {
      if (name.rfind("special_bonus_", 0) != 0) {
        return;
      }
      if (!talent_hashes.insert(Fnv1a32(name)).second) {
        return;
      }
      const std::string ident = SanitizeIdent(ToPascal(name));
      if (!ident.empty()) {
        discovery.talent_abilities.emplace_back(ident, name);
      }
    };
    if (!scripts.ability_ids.empty()) {
      for (const auto &[name, numeric_id] : scripts.ability_ids) {
        (void)numeric_id;
        add_talent(name);
      }
    } else {
      for (const VDataEntryIR &entry : ir.vdata) {
        if (entry.table == "ability_ids") {
          add_talent(entry.name);
        }
      }
    }
  }

  // ---- Lua gameplay dumps (item/ability/hero/threat data) ----------------
  const fs::path lua_dir = options.lua_lib_dir.empty()
                               ? ResolveLuaLibDir(options.repo_root, fs::path())
                               : options.lua_lib_dir;
  const LuaGameData lua = LoadLuaGameData(lua_dir);
  tables.sources["lua"] = lua.source;
  if (lua.files.empty() && lua.items.empty() && lua.abilities.empty() &&
      lua.heroes.empty() && lua.modifiers.empty()) {
    tables.skips["lua_source_missing"] += 1;
  }
  {
    std::set<std::uint32_t> known_hashes;
    std::set<std::string> used;
    for (const CanonicalItem &item : CanonicalItems()) {
      known_hashes.insert(Fnv1a32(item.iname));
      used.insert(LowerAscii(item.ident));
    }
    for (const auto &[cls, iname] : discovery.extra_items) {
      known_hashes.insert(Fnv1a32(iname));
      used.insert(LowerAscii(SanitizeIdent(cls)));
    }
    for (const std::string &iname : lua.items) {
      if (iname.rfind("item_", 0) != 0) {
        continue;
      }
      if (!known_hashes.insert(Fnv1a32(iname)).second) {
        continue;
      }
      const std::string raw = iname.substr(5);
      const std::string cls =
          UniqueIdent(ToPascal(raw), used, "Item_" + ReplaceNonAlnum(raw));
      discovery.extra_items.emplace_back(cls, iname);
    }
  }
  {
    std::set<std::uint32_t> known_hashes;
    std::set<std::string> used;
    for (const CanonicalHero &hero : CanonicalHeroes()) {
      known_hashes.insert(Fnv1a32(hero.raw));
      used.insert(LowerAscii(hero.ident));
    }
    for (const auto &[cls, hname] : discovery.extra_heroes) {
      known_hashes.insert(Fnv1a32(hname));
      used.insert(LowerAscii(SanitizeIdent(cls)));
    }
    for (const std::string &hname : lua.heroes) {
      if (hname.rfind("npc_dota_hero_", 0) != 0) {
        continue;
      }
      if (!known_hashes.insert(Fnv1a32(hname)).second) {
        continue;
      }
      const std::string raw = hname.substr(14);
      const std::string cls = UniqueIdent(ToPascal(raw), used, "Hero_" + raw);
      discovery.extra_heroes.emplace_back(cls, hname);
    }
  }
  {
    std::set<std::uint32_t> known_hashes;
    std::set<std::string> used;
    for (const CanonicalAbility &ability : CanonicalAbilities()) {
      known_hashes.insert(Fnv1a32(ability.raw));
      used.insert(LowerAscii(ability.ident));
    }
    for (const auto &[ident, aname] : discovery.extra_abilities) {
      known_hashes.insert(Fnv1a32(aname));
      used.insert(LowerAscii(SanitizeIdent(ident)));
    }
    for (const std::string &aname : lua.abilities) {
      if (!known_hashes.insert(Fnv1a32(aname)).second) {
        continue;
      }
      const std::string ident =
          UniqueIdent(ToPascal(aname), used, "Ab_" + aname);
      discovery.extra_abilities.emplace_back(ident, aname);
    }
  }
  {
    std::set<std::uint32_t> known_hashes;
    std::set<std::string> used;
    for (const CanonicalBuff &buff : CanonicalBuffs()) {
      known_hashes.insert(Fnv1a32(buff.raw));
      used.insert(LowerAscii(buff.ident));
    }
    for (const auto &[ident, modifier] : discovery.extra_buffs) {
      known_hashes.insert(Fnv1a32(modifier));
      used.insert(LowerAscii(SanitizeIdent(ident)));
    }
    for (const std::string &modifier : lua.modifiers) {
      if (modifier.rfind("modifier_", 0) != 0) {
        continue;
      }
      if (!known_hashes.insert(Fnv1a32(modifier)).second) {
        continue;
      }
      const std::string ident = UniqueIdent(
          "Modifier_" + ToPascal(modifier.substr(9)), used, "Modifier_Custom");
      discovery.extra_buffs.emplace_back(ident, modifier);
    }
  }

  // ---- SpecialKey --------------------------------------------------------
  {
    std::set<std::pair<std::string, std::string>> canonical_pins;
    for (const CanonicalSpecialKey &row : CanonicalSpecialKeys()) {
      canonical_pins.emplace(row.ident, row.raw);
    }
    for (const auto &[ident, raw] : discovery.special_keys) {
      DomainRow row;
      row.name = raw;
      row.ident = ident;
      row.hash = Fnv1a32(raw);
      if (const char *type = CanonicalSpecialTypeFor(raw); type != nullptr) {
        row.special_type = type;
      }
      row.canonical = canonical_pins.find({ident, raw}) != canonical_pins.end();
      tables.special_keys.rows.push_back(std::move(row));
    }
    if (tables.special_keys.rows.empty()) {
      tables.skips["special_key_source_missing"] += 1;
    }
    SortEnum(tables.special_keys);
  }

  // ---- ItemId ------------------------------------------------------------
  {
    std::set<std::string> seen;
    for (const CanonicalItem &item : CanonicalItems()) {
      seen.insert(LowerAscii(item.ident));
      tables.items.rows.push_back(
          {item.iname, item.ident, Fnv1a32(item.iname), {}, true});
    }
    for (const auto &[cls, iname] : discovery.extra_items) {
      const std::string ident = SanitizeIdent(cls);
      if (ident.empty()) {
        tables.skips["domain_ids_item_ident_empty"] += 1;
        continue;
      }
      if (!seen.insert(LowerAscii(ident)).second) {
        tables.skips["domain_ids_duplicate_item_ident"] += 1;
        continue;
      }
      tables.items.rows.push_back({iname, ident, Fnv1a32(iname)});
    }
    SortEnum(tables.items);
  }

  // ---- AbilityId + TalentId ---------------------------------------------
  {
    std::set<std::string> seen_idents;
    for (const CanonicalAbility &ability : CanonicalAbilities()) {
      seen_idents.insert(LowerAscii(ability.ident));
      tables.abilities.rows.push_back(
          {ability.raw, ability.ident, Fnv1a32(ability.raw), {}, true});
    }
    for (const auto &[enum_ident, aname] : discovery.extra_abilities) {
      const std::string ident = SanitizeIdent(enum_ident);
      if (ident.empty()) {
        tables.skips["domain_ids_ability_ident_empty"] += 1;
        continue;
      }
      if (!seen_idents.insert(LowerAscii(ident)).second) {
        tables.skips["domain_ids_duplicate_ability_ident"] += 1;
        continue;
      }
      tables.abilities.rows.push_back({aname, ident, Fnv1a32(aname)});
    }
    std::set<std::uint32_t> seen_hashes;
    for (const CanonicalAbility &ability : CanonicalAbilities()) {
      seen_hashes.insert(Fnv1a32(ability.raw));
    }
    for (const auto &[enum_ident, aname] : discovery.extra_abilities) {
      (void)enum_ident;
      seen_hashes.insert(Fnv1a32(aname));
    }
    for (const auto &[enum_ident, aname] : discovery.talent_abilities) {
      const std::string ident = SanitizeIdent(enum_ident);
      if (ident.empty()) {
        tables.skips["domain_ids_talent_ident_empty"] += 1;
        continue;
      }
      if (seen_idents.find(LowerAscii(ident)) != seen_idents.end()) {
        tables.skips["domain_ids_talent_ident_taken"] += 1;
        continue;
      }
      const std::uint32_t hash = Fnv1a32(aname);
      if (seen_hashes.find(hash) != seen_hashes.end()) {
        tables.skips["domain_ids_talent_hash_taken"] += 1;
        continue;
      }
      seen_hashes.insert(hash);
      seen_idents.insert(LowerAscii(ident));
      tables.abilities.rows.push_back({aname, ident, hash});
    }
    SortEnum(tables.abilities);

    // TalentId is the SpecialBonus* subset of the final AbilityId enum, so the
    // two enums can never disagree on a talent row.
    for (const DomainRow &row : tables.abilities.rows) {
      if (row.ident.rfind("SpecialBonus", 0) == 0) {
        tables.talents.rows.push_back(row);
      }
    }
    if (tables.talents.rows.empty()) {
      tables.skips["talents_source_missing"] += 1;
    }
  }

  // ---- HeroId -----------------------------------------------------------
  {
    std::set<std::string> seen;
    for (const CanonicalHero &hero : CanonicalHeroes()) {
      seen.insert(LowerAscii(hero.ident));
      tables.heroes.rows.push_back(
          {hero.raw, hero.ident, Fnv1a32(hero.raw), {}, true});
    }
    for (const auto &[cls, hname] : discovery.extra_heroes) {
      const std::string ident = SanitizeIdent(cls);
      if (ident.empty()) {
        tables.skips["domain_ids_hero_ident_empty"] += 1;
        continue;
      }
      if (!seen.insert(LowerAscii(ident)).second) {
        tables.skips["domain_ids_duplicate_hero_ident"] += 1;
        continue;
      }
      tables.heroes.rows.push_back({hname, ident, Fnv1a32(hname)});
    }
    SortEnum(tables.heroes);
  }

  // ---- BuffId -----------------------------------------------------------
  {
    std::set<std::string> seen;
    for (const CanonicalBuff &buff : CanonicalBuffs()) {
      seen.insert(LowerAscii(buff.ident));
      tables.buffs.rows.push_back(
          {buff.raw, buff.ident, Fnv1a32(buff.raw), {}, true});
    }
    for (const auto &[enum_ident, modifier] : discovery.extra_buffs) {
      const std::string ident = SanitizeIdent(enum_ident);
      if (ident.empty()) {
        tables.skips["domain_ids_buff_ident_empty"] += 1;
        continue;
      }
      if (!seen.insert(LowerAscii(ident)).second) {
        tables.skips["domain_ids_duplicate_buff_ident"] += 1;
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

  // ---- FacetId: every `Facets` key of every hero and unit block ----------
  {
    std::set<std::string> facet_names;
    for (const auto &[name, block] : scripts.heroes) {
      (void)name;
      const KvBlock *facets = block->FindBlock("Facets");
      if (facets == nullptr) {
        continue;
      }
      for (const auto &[facet_name, entry] : facets->items) {
        (void)entry;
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
        (void)entry;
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

  // ---- Recipe graph from ItemRequirements --------------------------------
  {
    std::size_t slots = 4;
    for (const auto &[name, block] : scripts.items) {
      (void)name;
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
        (void)entry;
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
