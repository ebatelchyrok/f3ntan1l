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
// Class-level metadata shared by --emit items|abilities|buffs
// ---------------------------------------------------------------------------

struct SchemaFieldDef {
  std::string raw_name; // engine `m_*` spelling
  std::string cpp_type; // SDK scalar type
};

// Reference `_CANONICAL_SCHEMA_CPP_TYPES` (single scalar type map).
const char *SchemaCppTypeFor(std::string_view spelling) {
  static const std::map<std::string_view, std::string_view> kTypes = {
      {"bool", "bool"},         {"int8_t", "int8_t"},
      {"uint8_t", "uint8_t"},   {"int16_t", "int16_t"},
      {"uint16_t", "uint16_t"}, {"int32_t", "int32_t"},
      {"uint32_t", "uint32_t"}, {"int64_t", "int64_t"},
      {"uint64_t", "uint64_t"}, {"float", "float"},
      {"double", "double"},     {"Vec2", "Vec2"},
      {"Vec3", "WorldPos"},     {"Vec4", "Vec4"},
      {"QAngle", "QAngle"},     {"Color", "Color"},
      {"CHandle", "Handle"},    {"void*", "uintptr_t"},
  };
  const auto it = kTypes.find(spelling);
  return it == kTypes.end() ? nullptr : it->second.data();
}

// Reference `BLOB_CPP_TYPE_BY_SIZE` (FIELD_BLOB unknown types).
const char *BlobCppTypeForSize(std::string_view size_text) {
  const std::optional<std::int64_t> size = ParseInt(size_text);
  if (!size.has_value()) {
    return nullptr;
  }
  switch (*size) {
  case 1:
    return "uint8_t";
  case 2:
    return "uint16_t";
  case 4:
    return "int32_t";
  case 8:
    return "uint64_t";
  default:
    return nullptr;
  }
}

void MergeFields(std::vector<SchemaFieldDef> &dst,
                 const std::vector<SchemaFieldDef> &src) {
  std::set<std::string> seen;
  for (const SchemaFieldDef &field : dst) {
    seen.insert(field.raw_name);
  }
  for (const SchemaFieldDef &field : src) {
    if (seen.insert(field.raw_name).second) {
      dst.push_back(field);
    }
  }
}

// Port of `parse_schema_fields` for the internal-sdk struct headers: FIELD
// scalars, small FIELD_BLOB integers; FIELD_ARRAY stays a counted skip (the
// reference owns it in the FieldArray registry).
std::vector<SchemaFieldDef>
ParseSchemaFieldsFile(const fs::path &path,
                      std::map<std::string, std::int64_t> &skips) {
  std::vector<SchemaFieldDef> out;
  std::string text;
  std::string error;
  if (!ReadTextFileUtf8(path, text, error)) {
    skips["class_field_header_unreadable"] += 1;
    return out;
  }
  std::set<std::string> seen;
  const auto read_paren_args = [](std::string_view body, std::size_t open,
                                  std::string &first, std::string &second) {
    const std::size_t comma = body.find(',', open);
    if (comma == std::string_view::npos) {
      return false;
    }
    const std::size_t close = body.find(')', comma);
    if (close == std::string_view::npos) {
      return false;
    }
    const auto trim = [](std::string_view value) {
      std::size_t begin = 0;
      std::size_t end = value.size();
      while (begin < end && (value[begin] == ' ' || value[begin] == '\t')) {
        ++begin;
      }
      while (end > begin && (value[end - 1] == ' ' || value[end - 1] == '\t' ||
                             value[end - 1] == '\r')) {
        --end;
      }
      return value.substr(begin, end - begin);
    };
    first = std::string(trim(body.substr(open + 1, comma - open - 1)));
    second = std::string(trim(body.substr(comma + 1, close - comma - 1)));
    return !first.empty() && !second.empty();
  };
  const auto scan = [&](std::string_view needle, bool is_blob) {
    std::size_t at = 0;
    while ((at = text.find(needle, at)) != std::string::npos) {
      const std::size_t open = at + needle.size() - 1; // index of '('
      std::string name;
      std::string type;
      at = open + 1;
      if (!read_paren_args(text, open, name, type)) {
        continue;
      }
      if (name.rfind("m_", 0) != 0) {
        continue; // reference regex requires an m_ field spelling
      }
      if (seen.find(name) != seen.end()) {
        continue;
      }
      const char *mapped =
          is_blob ? BlobCppTypeForSize(type) : SchemaCppTypeFor(type);
      if (mapped == nullptr) {
        skips[std::string(is_blob ? "skip_blob_size:" : "skip_field_type:") +
              type] += 1;
        continue;
      }
      seen.insert(name);
      out.push_back({name, mapped});
    }
  };
  scan("FIELD(", false);
  scan("FIELD_BLOB(", true);
  // Count the fields another registry owns, like the reference does.
  std::size_t at = 0;
  while ((at = text.find("FIELD_ARRAY(", at)) != std::string::npos) {
    skips["skip_field_array"] += 1;
    at += 12;
  }
  return out;
}

// ---------------------------------------------------------------------------
// Reference special-type inference (infer_special_type)
// ---------------------------------------------------------------------------

bool ContainsToken(const std::set<std::string> &tokens,
                   std::string_view token) {
  return tokens.find(std::string(token)) != tokens.end();
}

std::vector<std::string> SpecialTokens(std::string_view key) {
  // re.sub(r"([a-z0-9])([A-Z])", r"\1_\2") then split on [^A-Za-z0-9]+.
  std::string spaced;
  spaced.reserve(key.size() + 8);
  for (std::size_t i = 0; i < key.size(); ++i) {
    const char c = key[i];
    if (i > 0 && c >= 'A' && c <= 'Z' &&
        ((key[i - 1] >= 'a' && key[i - 1] <= 'z') ||
         (key[i - 1] >= '0' && key[i - 1] <= '9'))) {
      spaced.push_back('_');
    }
    spaced.push_back(c);
  }
  std::vector<std::string> tokens;
  std::string part;
  const auto flush = [&tokens, &part]() {
    if (!part.empty()) {
      tokens.push_back(LowerAscii(part));
      part.clear();
    }
  };
  for (const char c : spaced) {
    if (IsAsciiAlnum(c)) {
      part.push_back(c);
    } else {
      flush();
    }
  }
  flush();
  return tokens;
}

const char *InferSpecialType(std::string_view key) {
  if (const char *pinned = CanonicalSpecialTypeFor(key); pinned != nullptr) {
    return pinned;
  }
  const std::vector<std::string> tokens = SpecialTokens(key);
  if (tokens.empty()) {
    return "float";
  }
  const std::set<std::string> tset(tokens.begin(), tokens.end());
  static const std::set<std::string> kBoolPrefixes = {
      "has", "is", "applies", "does", "affects", "can"};
  if (kBoolPrefixes.find(tokens.front()) != kBoolPrefixes.end()) {
    return "bool";
  }
  static const std::set<std::string> kQualifiers = {
      "scepter", "shard",   "hero",  "creep", "base",   "min",     "max",
      "bonus",   "initial", "final", "start", "end",    "total",   "flat",
      "instant", "self",    "enemy", "ally",  "target", "tooltip", "override",
      "ability", "2",       "3",     "4"};
  std::vector<std::string> qual_tail;
  for (const std::string &token : tokens) {
    if (kQualifiers.find(token) == kQualifiers.end()) {
      qual_tail.push_back(token);
    }
  }
  const std::string &qlast =
      qual_tail.empty() ? tokens.back() : qual_tail.back();
  std::string qpair;
  if (qual_tail.size() >= 2) {
    qpair = qual_tail[qual_tail.size() - 2] + "|" + qual_tail.back();
  }
  static const std::set<std::string> kDurationNouns = {
      "duration", "cooldown", "delay", "interval", "lifetime", "castpoint"};
  static const std::set<std::string> kDurationPairs = {
      "channel|time",       "cast|point",       "restore|time",
      "expire|time",        "land|time",        "travel|time",
      "return|time",        "reincarnate|time", "delay|time",
      "think|interval",     "burn|time",        "fade|time",
      "lingering|duration", "stun|time",        "lock|time"};
  if (kDurationNouns.find(qlast) != kDurationNouns.end() ||
      kDurationPairs.find(qpair) != kDurationPairs.end()) {
    if (tset.find("regen") == tset.end() || qlast == "duration") {
      return "Duration";
    }
  }
  bool any_duration = false;
  for (const std::string &noun : kDurationNouns) {
    if (tset.find(noun) != tset.end()) {
      any_duration = true;
      break;
    }
  }
  if (any_duration && tset.find("damage") == tset.end() &&
      tset.find("dmg") == tset.end() && tset.find("radius") == tset.end() &&
      tset.find("aoe") == tset.end() && tset.find("range") == tset.end() &&
      tset.find("distance") == tset.end() && tset.find("width") == tset.end() &&
      tset.find("length") == tset.end() && tset.find("mana") == tset.end() &&
      tset.find("manacost") == tset.end() &&
      tset.find("health") == tset.end() && tset.find("hp") == tset.end() &&
      tset.find("heal") == tset.end() && tset.find("regen") == tset.end()) {
    return "Duration";
  }
  static const std::set<std::string> kGenericExcludes = {"pct",
                                                         "percent",
                                                         "percentage",
                                                         "perc",
                                                         "multiplier",
                                                         "mult",
                                                         "factor",
                                                         "count",
                                                         "chance",
                                                         "amp",
                                                         "amplification",
                                                         "amplify",
                                                         "reduction",
                                                         "reduce",
                                                         "steal",
                                                         "share",
                                                         "threshold",
                                                         "stack",
                                                         "stacks",
                                                         "level",
                                                         "levels",
                                                         "armor",
                                                         "speed",
                                                         "movespeed",
                                                         "rate",
                                                         "ratio",
                                                         "scale",
                                                         "per",
                                                         "growth",
                                                         "incoming",
                                                         "does",
                                                         "full",
                                                         "angle",
                                                         "cone",
                                                         "tooltip",
                                                         "pierces",
                                                         "can",
                                                         "is",
                                                         "has",
                                                         "applies",
                                                         "charges",
                                                         "bounces",
                                                         "gold",
                                                         "xp",
                                                         "stats",
                                                         "status",
                                                         "resist",
                                                         "resistance",
                                                         "str",
                                                         "agi",
                                                         "int",
                                                         "strength",
                                                         "agility",
                                                         "intellect",
                                                         "intelligence",
                                                         "evasion",
                                                         "lifesteal",
                                                         "crit",
                                                         "weight",
                                                         "priority",
                                                         "flag",
                                                         "flags",
                                                         "type",
                                                         "mode",
                                                         "index",
                                                         "max_units",
                                                         "vision_cone",
                                                         "bonus_stats",
                                                         "dynamic_value",
                                                         "interval_count",
                                                         "damage_type",
                                                         "aoe_increase",
                                                         "to"};
  for (const std::string &token : tokens) {
    if (kGenericExcludes.find(token) != kGenericExcludes.end()) {
      return "float";
    }
  }
  static const std::set<std::string> kDistanceNouns = {
      "radius", "aoe", "range", "distance", "dist", "width", "length"};
  if (kDistanceNouns.find(qlast) != kDistanceNouns.end() ||
      LowerAscii(std::string(key)) == "area_of_effect") {
    return "Distance";
  }
  bool any_distance = false;
  for (const std::string &noun : kDistanceNouns) {
    if (tset.find(noun) != tset.end()) {
      any_distance = true;
      break;
    }
  }
  if (any_distance && tset.find("damage") == tset.end() &&
      tset.find("dmg") == tset.end() && tset.find("duration") == tset.end() &&
      tset.find("cooldown") == tset.end() && tset.find("delay") == tset.end() &&
      tset.find("time") == tset.end() && tset.find("interval") == tset.end() &&
      tset.find("mana") == tset.end() && tset.find("manacost") == tset.end() &&
      tset.find("health") == tset.end() && tset.find("hp") == tset.end() &&
      tset.find("heal") == tset.end() && tset.find("regen") == tset.end()) {
    return "Distance";
  }
  const bool absorb =
      LowerAscii(std::string(key)).find("damage_absorb") != std::string::npos;
  if ((qlast == "damage" || qlast == "dmg" || absorb) &&
      tset.find("health") == tset.end() && tset.find("hp") == tset.end() &&
      tset.find("heal") == tset.end() && tset.find("mana") == tset.end() &&
      tset.find("manacost") == tset.end() && tset.find("regen") == tset.end() &&
      tset.find("block") == tset.end()) {
    return "Damage";
  }
  const bool has_damage =
      tset.find("damage") != tset.end() || tset.find("dmg") != tset.end();
  if (has_damage && tset.find("duration") == tset.end() &&
      tset.find("cooldown") == tset.end() && tset.find("delay") == tset.end() &&
      tset.find("time") == tset.end() && tset.find("interval") == tset.end() &&
      tset.find("radius") == tset.end() && tset.find("aoe") == tset.end() &&
      tset.find("range") == tset.end() && tset.find("distance") == tset.end() &&
      tset.find("width") == tset.end() && tset.find("length") == tset.end() &&
      tset.find("mana") == tset.end() && tset.find("manacost") == tset.end() &&
      tset.find("health") == tset.end() && tset.find("hp") == tset.end() &&
      tset.find("heal") == tset.end() && tset.find("regen") == tset.end() &&
      tset.find("block") == tset.end()) {
    return "Damage";
  }
  const bool has_mana =
      tset.find("mana") != tset.end() || tset.find("manacost") != tset.end();
  if (has_mana && tset.find("damage") == tset.end() &&
      tset.find("dmg") == tset.end() && tset.find("duration") == tset.end() &&
      tset.find("cooldown") == tset.end() && tset.find("delay") == tset.end() &&
      tset.find("time") == tset.end() && tset.find("interval") == tset.end() &&
      tset.find("radius") == tset.end() && tset.find("aoe") == tset.end() &&
      tset.find("range") == tset.end() && tset.find("distance") == tset.end() &&
      tset.find("width") == tset.end() && tset.find("length") == tset.end() &&
      tset.find("health") == tset.end() && tset.find("hp") == tset.end() &&
      tset.find("heal") == tset.end() && tset.find("regen") == tset.end() &&
      tset.find("pool") == tset.end() && tset.find("scepter") == tset.end()) {
    static const std::set<std::string> kGain = {
        "restore", "gain", "amount",    "cost",  "manacost",
        "burned",  "burn", "replenish", "bonus", "drain"};
    for (const std::string &token : tokens) {
      if (kGain.find(token) != kGain.end()) {
        return "Mana";
      }
    }
  }
  const bool has_health = tset.find("health") != tset.end() ||
                          tset.find("hp") != tset.end() ||
                          tset.find("heal") != tset.end();
  if (has_health && tset.find("damage") == tset.end() &&
      tset.find("dmg") == tset.end() && tset.find("duration") == tset.end() &&
      tset.find("cooldown") == tset.end() && tset.find("delay") == tset.end() &&
      tset.find("time") == tset.end() && tset.find("interval") == tset.end() &&
      tset.find("radius") == tset.end() && tset.find("aoe") == tset.end() &&
      tset.find("range") == tset.end() && tset.find("distance") == tset.end() &&
      tset.find("width") == tset.end() && tset.find("length") == tset.end() &&
      tset.find("mana") == tset.end() && tset.find("manacost") == tset.end() &&
      tset.find("regen") == tset.end() && tset.find("pool") == tset.end()) {
    static const std::set<std::string> kHeal = {
        "restore", "gain",      "amount", "cost", "sacrifice",
        "lost",    "replenish", "bonus",  "heal", "additive"};
    for (const std::string &token : tokens) {
      if (kHeal.find(token) != kHeal.end()) {
        return "Health";
      }
    }
  }
  return "float";
}

// `classify_ability_base` (reference line 1178).
std::string ClassifyAbilityBase(const std::set<std::string> &flags,
                                bool is_item) {
  const auto has = [&flags](std::string_view flag) {
    return flags.find(std::string(flag)) != flags.end();
  };
  if (has("DOTA_ABILITY_BEHAVIOR_VECTOR_TARGETING")) {
    return is_item ? "CVectorTargetItem" : "CVectorTargetAbility";
  }
  const bool has_unit = has("DOTA_ABILITY_BEHAVIOR_UNIT_TARGET");
  const bool has_point = has("DOTA_ABILITY_BEHAVIOR_POINT");
  const bool has_auto = has("DOTA_ABILITY_BEHAVIOR_AUTOCAST");
  const bool has_toggle = has("DOTA_ABILITY_BEHAVIOR_TOGGLE");
  const bool has_no_target = has("DOTA_ABILITY_BEHAVIOR_NO_TARGET");
  if (has_unit && has_point) {
    return is_item ? "CTargetedPointOrUnitItem" : "CTargetedPointOrUnitAbility";
  }
  if (has_auto && has_unit && !is_item) {
    return "CAutoCastAbility";
  }
  if (has_unit) {
    return is_item ? "CTargetedUnitItem" : "CTargetedUnitAbility";
  }
  if (has_point) {
    return is_item ? "CTargetedPointItem" : "CTargetedPointAbility";
  }
  if (has_toggle) {
    return is_item ? "CToggleItem" : "CToggleAbility";
  }
  if (has_no_target) {
    return is_item ? "CNoTargetItem" : "CNoTargetAbility";
  }
  return is_item ? "CPassiveItem" : "CAbilityBase";
}

const std::set<std::string> &SdkTypeNames() {
  static const std::set<std::string> kNames = {
      "Duration", "Distance", "Damage", "Mana",   "Health", "AngleDeg",
      "WorldPos", "Vec2",     "Vec3",   "QAngle", "Handle"};
  return kNames;
}

const std::set<std::string> &AbilityBaseReserved() {
  static const std::set<std::string> kReserved = [] {
    std::set<std::string> names = SdkTypeNames();
    static const char *const kRows[] = {"h_",
                                        "SubmitOrder",
                                        "CanCastAtPos",
                                        "CanCastOnUnit",
                                        "CastAtPredictedImpl",
                                        "kDefaultCastBuffer",
                                        "Id",
                                        "RawAbility",
                                        "Behavior",
                                        "HasBehavior",
                                        "EffectiveDamage",
                                        "EffectiveDisable",
                                        "Level",
                                        "IsReady",
                                        "IsCastable",
                                        "IsChannelling",
                                        "IsInAbilityPhase",
                                        "IsHidden",
                                        "IsToggled",
                                        "IsAutoCastEnabled",
                                        "CanUpgrade",
                                        "Upgrade",
                                        "Cooldown",
                                        "ManaCost",
                                        "CastRange",
                                        "CastPoint",
                                        "ChannelTime",
                                        "Owner",
                                        "Cast",
                                        "CastSmart",
                                        "ReadSchemaField",
                                        "ReadSpecial",
                                        "CanTrigger",
                                        "Trigger",
                                        "CanCastOn",
                                        "CastOn",
                                        "CanCast",
                                        "CanCastAt",
                                        "CastAt",
                                        "CastAtPredicted",
                                        "CanToggle",
                                        "Toggle",
                                        "CanCastVector",
                                        "CastVector",
                                        "ToggleAutoCast",
                                        "kId",
                                        "kIsNuke",
                                        "kIsDisable",
                                        "kIsShield",
                                        "kIsHealthRestore",
                                        "kIsManaRestore"};
    for (const char *row : kRows) {
      names.insert(row);
    }
    return names;
  }();
  return kReserved;
}

const std::set<std::string> &ItemBaseReserved() {
  static const std::set<std::string> kReserved = [] {
    std::set<std::string> names = AbilityBaseReserved();
    static const char *const kRows[] = {
        "Charges",        "SecondaryCharges", "Slot",
        "InActiveSlot",   "InBackpack",       "InStash",
        "IsTPScrollSlot", "IsNeutralSlot",    "IsItemEnabled"};
    for (const char *row : kRows) {
      names.insert(row);
    }
    return names;
  }();
  return kReserved;
}

const std::set<std::string> &ModifierBaseReserved() {
  static const std::set<std::string> kReserved = [] {
    std::set<std::string> names = SdkTypeNames();
    static const char *const kRows[] = {
        "h_",          "Id",         "ReadSchemaField",  "GetName",
        "GetDuration", "GetDieTime", "GetRemainingTime", "GetStackCount",
        "IsDebuff",    "GetAbility", "GetCaster",        "GetParent",
        "kId"};
    for (const char *row : kRows) {
      names.insert(row);
    }
    return names;
  }();
  return kReserved;
}

// Reference `HERO_BASE_RESERVED`: every CEntity/NPC/CHero method a generated
// schema-field getter, ability getter or rich-API row must never shadow.
const std::set<std::string> &HeroBaseReserved() {
  static const std::set<std::string> kReserved = [] {
    std::set<std::string> names = SdkTypeNames();
    static const char *const kRows[] = {
        "h_", "mod_", "Id", "GetHandle", "HandleRaw", "IsA", "ClassName", "Raw",
        "Schema", "RawSchema", "VCall", "CallVFunc", "Prop", "Field", "Get",
        "SetClient", "AsTrait", "Index", "GetIndex", "Name", "GetClassName",
        "GetUnitName", "Team", "GetTeamNum", "IsSameTeam", "IsAlive",
        "IsDormant", "Health", "GetHealth", "MaxHealth", "GetMaxHealth", "Pos",
        "GetAbsOrigin", "Dist2D", "GetOwner", "SetModel", "SetMeshGroupMask",
        "SetArcanaColorGem", "SetGlow", "GetHeroesInRadius", "ReadSchemaField",
        "Mana", "GetMana", "MaxMana", "GetMaxMana", "GetManaRegen",
        "GetHealthRegen", "GetPhysicalArmor", "GetMagicalResistance",
        "GetStatusResistance", "GetBarrier", "GetModifierProperty",
        "GetModifierPropertyHighest", "EffectiveHP", "QueryCapabilities",
        "MoveSpeed", "GetMoveSpeed", "GetAttackRange", "GetHealthBarOffset",
        "HasState", "IsStunned", "IsSilenced", "IsHexed", "IsInvulnerable",
        "IsAttackImmune", "IsDebuffImmune", "IsRunning", "IsChannellingAbility",
        "IsChanneling", "IsDisabled", "IsVisibleToEnemies", "IsIllusion",
        "IsClone", "BonePos", "Item", "GetItem", "GetItemById",
        "GetAbilityById", "HasModifierById", "GetModifierById", "HasBuff",
        "Has", "GetBuff", "GetAbility", "As", "GetItemByIndex", "Ability",
        "GetAbilityByIndex", "GetAbilityInSlot", "SpellAmplification",
        "HullRadius", "PredictPos", "AllActions", "Buff", "GetModifier",
        "HasModifier", "MoveTo", "Attack", "AttackTarget", "HoldPosition",
        "Stop", "GetCurrentLevel", "GetAbilityPoints", "GetStrengthTotal",
        "GetAgilityTotal", "GetIntellectTotal", "GetRecentDamage",
        "OriginalHero", "GetReplicatingOtherHeroModel", "GetFacetID",
        "PlayerID", "kHeroId",
        // Rich per-hero API rows: schema/ability getters must never claim
        // these names; on a collision they are renamed, never the rich API.
        "Ultimate", "Talents", "TalentAt", "Facets", "Facet", "Role", "Roles",
        "Complexity"};
    for (const char *row : kRows) {
      names.insert(row);
    }
    return names;
  }();
  return kReserved;
}

// Reference `UNIT_BASE_RESERVED` (HERO_BASE_RESERVED + kClassId).
const std::set<std::string> &UnitBaseReserved() {
  static const std::set<std::string> kReserved = [] {
    std::set<std::string> names = HeroBaseReserved();
    names.insert("kClassId");
    return names;
  }();
  return kReserved;
}

// Reference `BUILDING_KEYS`: stripped schema stems that live in
// `dota::buildings` instead of `dota::units`.
bool IsBuildingStem(std::string_view raw) {
  static const std::set<std::string> kKeys = {
      "barracks",
      "filler",
      "fort",
      "fountain",
      "halloffame",
      "lantern",
      "lotuspool",
      "mangotree",
      "neutralitemstash",
      "watch_tower",
      "shop",
      "healer",
      "tower",
      "twin_gate",
      "underlord_portal",
      "xp_fountain",
      "building",
      "holdouttower",
      "rotatablebuilding",
      "aghsfort_watch_tower",
      "aghsfort_aziyog_underlord_portal",
      "templar_gate"};
  return kKeys.find(LowerAscii(std::string(raw))) != kKeys.end();
}

bool IsReservedMethod(std::string_view name, const std::set<std::string> &set) {
  return set.find(std::string(name)) != set.end() ||
         IsCppKeywordOrMacro(name) || StartsWithDigit(name);
}

std::string PickUniqueMethod(std::string candidate, std::string_view prefix,
                             const std::set<std::string> &reserved,
                             std::set<std::string> &used,
                             std::string_view raw_hint) {
  if (IsReservedMethod(candidate, reserved) ||
      used.find(candidate) != used.end()) {
    std::string_view stripped = raw_hint;
    if (stripped.rfind("m_", 0) == 0) {
      stripped.remove_prefix(2);
    }
    candidate = std::string(prefix) + ToPascal(stripped);
    if (candidate == prefix) {
      candidate = std::string(raw_hint);
    }
  }
  const std::string base = candidate;
  int suffix = 2;
  while (IsReservedMethod(candidate, reserved) ||
         used.find(candidate) != used.end()) {
    candidate = base + "_" + std::to_string(suffix);
    ++suffix;
  }
  used.insert(candidate);
  return candidate;
}

// `field_to_method_name` naming for buff fields.
std::string FieldMethodName(std::string_view raw_name,
                            const std::set<std::string> &reserved,
                            std::set<std::string> &used) {
  static const char *const kPrefixes[] = {
      "m_fl", "m_fn", "m_vec", "m_ang", "m_str", "m_isz", "m_un",
      "m_us", "m_ub", "m_ul",  "m_ll",  "m_ch",  "m_sz",  "m_q",
      "m_v",  "m_f",  "m_n",   "m_i",   "m_b",   "m_h",   "m_u",
      "m_e",  "m_p",  "m_s",   "m_c",   "m_"};
  std::string_view stripped = raw_name;
  for (const char *prefix : kPrefixes) {
    const std::string_view view(prefix);
    if (stripped.rfind(view, 0) == 0 && stripped.size() > view.size()) {
      stripped.remove_prefix(view.size());
      break;
    }
  }
  std::vector<std::string> parts;
  std::string part;
  const auto flush = [&parts, &part]() {
    if (!part.empty()) {
      parts.push_back(part);
      part.clear();
    }
  };
  for (const char c : stripped) {
    if (c == '_') {
      flush();
    } else {
      part.push_back(c);
    }
  }
  flush();
  std::string candidate;
  for (std::string &piece : parts) {
    if (!piece.empty()) {
      char first = piece.front();
      if (first >= 'a' && first <= 'z') {
        first = static_cast<char>(first - 'a' + 'A');
      }
      candidate.push_back(first);
      candidate.append(piece.begin() + 1, piece.end());
    }
  }
  if (candidate.empty()) {
    candidate = "Field_" + SanitizeIdent(raw_name);
  }
  return PickUniqueMethod(candidate, "Field_", reserved, used, raw_name);
}

// `hero_ability_method_name`: strip the hero stem prefix, PascalCase the rest.
// `used` is seeded by the caller with the class name and the rich-API rows.
std::string HeroAbilityMethodName(std::string_view hero_cls,
                                  std::string_view hero_snake,
                                  std::string_view ab_raw,
                                  std::set<std::string> &used) {
  std::string s = LowerAscii(std::string(ab_raw));
  const std::string snake_prefix = LowerAscii(std::string(hero_snake)) + "_";
  const std::string cls_prefix = LowerAscii(std::string(hero_cls)) + "_";
  for (const std::string *prefix : {&snake_prefix, &cls_prefix}) {
    if (s.rfind(*prefix, 0) == 0 && s.size() > prefix->size()) {
      s = s.substr(prefix->size());
      break;
    }
  }
  std::string candidate = ToPascal(s);
  if (candidate.empty()) {
    candidate = ToPascal(ab_raw);
  }
  return PickUniqueMethod(candidate, "Ability_", HeroBaseReserved(), used, s);
}

// One `DomainSpecialAccessor` per readable SpecialKey (the reference's
// emit_special_methods, minus the deprecated legacy alias rows).
std::vector<DomainSpecialAccessor> BuildSpecialAccessors(
    const std::vector<std::string> &raw_keys,
    const std::map<std::string, std::string> &raw_to_ident,
    const std::set<std::string> &reserved, std::set<std::string> &used,
    const std::map<std::string, std::string> &canonical_methods,
    std::map<std::string, std::int64_t> &skips) {
  std::vector<DomainSpecialAccessor> out;
  std::set<std::string> seen_keys;
  for (const std::string &raw : raw_keys) {
    if (!seen_keys.insert(raw).second) {
      continue;
    }
    const auto found = raw_to_ident.find(raw);
    if (found == raw_to_ident.end()) {
      skips["special_key_unresolved"] += 1;
      continue;
    }
    const std::string &key_ident = found->second;
    if (canonical_methods.find(key_ident) != canonical_methods.end()) {
      continue; // pinned accessor already emitted
    }
    std::string candidate = SanitizeIdent(ToPascal(raw));
    if (candidate.empty()) {
      candidate = "SpecialValue";
    }
    if (IsReservedMethod(candidate, reserved) ||
        used.find(candidate) != used.end()) {
      candidate += "Value";
    }
    const std::string method =
        PickUniqueMethod(candidate, "Special_", reserved, used, raw);
    DomainSpecialAccessor row;
    row.key_ident = key_ident;
    row.type = InferSpecialType(raw);
    row.method = method;
    out.push_back(std::move(row));
  }
  return out;
}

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

// `item_lookup_keys`: the iname, class stem and alnum-only short name, all
// lowercase (reference order matters for special accessor rows).
std::vector<std::string> ItemLookupKeys(std::string_view cls,
                                        std::string_view iname) {
  std::string short_name = iname.rfind("item_", 0) == 0
                               ? std::string(iname.substr(5))
                               : std::string(iname);
  return {LowerAscii(std::string(iname)), LowerAscii(std::string(cls)),
          NormalizeAlnum(short_name)};
}

// `\bDOTA_ABILITY_BEHAVIOR_[A-Z0-9_]+\b` tokens, unique in file order.
std::vector<std::string> ScanBehaviorTokens(std::string_view text) {
  static constexpr std::string_view kPrefix = "DOTA_ABILITY_BEHAVIOR_";
  std::vector<std::string> out;
  std::set<std::string> seen;
  std::size_t at = 0;
  while ((at = text.find(kPrefix, at)) != std::string_view::npos) {
    std::size_t cursor = at;
    while (cursor < text.size()) {
      const char c = text[cursor];
      const bool ok =
          (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_';
      if (!ok) {
        break;
      }
      ++cursor;
    }
    std::string token(text.substr(at, cursor - at));
    if (seen.insert(token).second) {
      out.push_back(std::move(token));
    }
    at = cursor;
  }
  return out;
}

// VPK `AbilityBehavior` value: `A | B` or whitespace separated.
std::vector<std::string> SplitBehaviorValue(std::string_view value) {
  std::vector<std::string> out;
  std::set<std::string> seen;
  std::string token;
  const auto flush = [&out, &seen, &token]() {
    if (!token.empty()) {
      if (seen.insert(token).second) {
        out.push_back(token);
      }
      token.clear();
    }
  };
  for (const char c : value) {
    if (IsAsciiAlnum(c) || c == '_') {
      token.push_back(c);
    } else {
      flush();
    }
  }
  flush();
  return out;
}

// Union of the behavior/special rows registered under every lookup key.
std::vector<std::string>
AggregateItemStrings(const std::map<std::string, std::vector<std::string>> &src,
                     const std::vector<std::string> &keys) {
  std::vector<std::string> out;
  std::set<std::string> seen;
  for (const std::string &key : keys) {
    const auto found = src.find(key);
    if (found == src.end()) {
      continue;
    }
    for (const std::string &value : found->second) {
      if (seen.insert(value).second) {
        out.push_back(value);
      }
    }
  }
  return out;
}

// `\bWORD\b` search used for the wrapper's role interfaces.
bool ContainsWord(std::string_view text, std::string_view word) {
  std::size_t at = 0;
  while ((at = text.find(word, at)) != std::string_view::npos) {
    const bool left_ok =
        at == 0 || !(IsAsciiAlnum(text[at - 1]) || text[at - 1] == '_');
    const std::size_t end = at + word.size();
    const bool right_ok =
        end >= text.size() || !(IsAsciiAlnum(text[end]) || text[end] == '_');
    if (left_ok && right_ok) {
      return true;
    }
    at = end;
  }
  return false;
}

// LUA_BEHAVIOR_TO_DOTA_FLAG (reference map).
const char *DotaFlagForLuaBehavior(std::string_view behavior) {
  static const std::map<std::string_view, std::string_view> kMap = {
      {"hidden", "DOTA_ABILITY_BEHAVIOR_HIDDEN"},
      {"passive", "DOTA_ABILITY_BEHAVIOR_PASSIVE"},
      {"no_target", "DOTA_ABILITY_BEHAVIOR_NO_TARGET"},
      {"unit_target", "DOTA_ABILITY_BEHAVIOR_UNIT_TARGET"},
      {"point", "DOTA_ABILITY_BEHAVIOR_POINT"},
      {"aoe", "DOTA_ABILITY_BEHAVIOR_AOE"},
      {"channelled", "DOTA_ABILITY_BEHAVIOR_CHANNELLED"},
      {"toggle", "DOTA_ABILITY_BEHAVIOR_TOGGLE"},
      {"autocast", "DOTA_ABILITY_BEHAVIOR_AUTOCAST"},
      {"vector_targeting", "DOTA_ABILITY_BEHAVIOR_VECTOR_TARGETING"},
  };
  const auto it = kMap.find(behavior);
  return it == kMap.end() ? nullptr : it->second.data();
}

// `--lua-lib` tables plus the wrapper snapshot.
struct WrapperAbility {
  std::string raw;
  std::string folder;
  std::vector<std::string> specials;
  std::vector<std::string> behaviors;
  bool is_nuke = false;
  bool is_disable = false;
  bool is_shield = false;
  bool is_health_restore = false;
  bool is_mana_restore = false;
};

struct WrapperInputs {
  bool loaded = false;
  std::vector<std::string> items;  // item_* stems
  std::vector<std::string> heroes; // npc_dota_hero_* stems
  std::vector<WrapperAbility> abilities;
  std::vector<std::string> modifiers; // dump_mod_names.json order
  // Item behavior tokens keyed by item_* stem (reference scans the TS file).
  std::vector<std::pair<std::string, std::vector<std::string>>> item_behaviors;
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
      item_behaviors.emplace_back(stem, ScanBehaviorTokens(text));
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
      ability.folder = hfolder;
      ability.specials = WrapperSpecialValues(text);
      ability.behaviors = ScanBehaviorTokens(text);
      ability.is_nuke = ContainsWord(text, "INuke");
      ability.is_disable = ContainsWord(text, "IDisable");
      ability.is_shield = ContainsWord(text, "IShield");
      ability.is_health_restore = ContainsWord(text, "IHealthRestore");
      ability.is_mana_restore = ContainsWord(text, "IManaRestore");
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
  std::string group; // wrapper hero folder
  std::vector<std::string>
      specials;                    // raw ability special keys, insertion order
  std::set<std::string> behaviors; // DOTA_ABILITY_BEHAVIOR_* tokens
  bool is_nuke = false;
  bool is_disable = false;
  bool is_shield = false;
  bool is_health_restore = false;
  bool is_mana_restore = false;
  std::string base_cls = "CAbilityBase";
  std::uint32_t max_level = 4;
  bool is_ultimate = false;
  bool is_channel = false;
  bool max_level_known = false;
  bool ultimate_known = false;
  bool channel_known = false;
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
  // Insertion order of both maps. The reference keeps them as Python dicts and
  // `build_rich_ability_index` resolves a shared normalized spelling with
  // `setdefault` (first inserted wins), so the order is part of the contract.
  // `ability_map` keys are the class stem for `ensure_ability` rows and the raw
  // spelling for Lua-only rows, exactly like the reference.
  std::vector<std::string> ability_order;
  std::vector<std::string> canonical_ability_order;
  std::set<std::string> known_item_names;
  std::set<std::string> known_item_classes; // lower
  std::set<std::string> known_hero_classes; // lower
  std::set<std::string> known_ability_names;
  std::set<std::string> known_ability_idents; // lower
  std::set<std::string> known_buff_names;
  std::set<std::string> known_buff_idents; // lower

  // Class-level metadata (--emit items|abilities|buffs).
  std::map<std::string, std::vector<std::string>> item_behaviors; // lower key
  std::map<std::string, std::vector<std::string>> item_specials;  // lower key
  std::map<std::string, std::uint32_t> item_costs;                // iname lower
  std::map<std::string, std::vector<SchemaFieldDef>> modifier_fields; // norm

  // Class-level metadata (--emit heroes|units-buildings).
  // Wrapper ability folder -> (engine spelling, generated ability class), in
  // archive order. The reference keys `hero_abilities` by the TS folder (e.g.
  // "AncientApparition") so an ability listed under two folders becomes a
  // getter on both heroes.
  std::map<std::string, std::vector<std::pair<std::string, std::string>>>
      hero_abilities;                                             // folder low
  std::map<std::string, std::vector<SchemaFieldDef>> hero_fields; // cls low
  struct UnitMeta {
    std::string cls;
    std::string engine;
    bool is_building = false;
    std::vector<SchemaFieldDef> fields;
  };
  std::map<std::string, UnitMeta> unit_meta; // cpp cls lower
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
    if (inserted.second) {
      state.canonical_ability_order.emplace_back(inserted.first->first);
    }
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
  if (inserted.second) {
    state.ability_order.push_back(k_low);
  }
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

void AddItemBehaviors(DiscoveryState &state, std::string_view key,
                      const std::vector<std::string> &tokens) {
  if (tokens.empty()) {
    return;
  }
  std::vector<std::string> &dst = state.item_behaviors[std::string(key)];
  std::set<std::string> seen(dst.begin(), dst.end());
  for (const std::string &token : tokens) {
    if (seen.insert(token).second) {
      dst.push_back(token);
    }
  }
}

void AddItemSpecials(DiscoveryState &state, std::string_view key,
                     const std::vector<std::string> &specials) {
  if (specials.empty()) {
    return;
  }
  std::vector<std::string> &dst = state.item_specials[std::string(key)];
  std::set<std::string> seen(dst.begin(), dst.end());
  for (const std::string &special : specials) {
    if (seen.insert(special).second) {
      dst.push_back(special);
    }
  }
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

const char *InferSpecialTypeFor(std::string_view key) noexcept {
  // The heuristic lives in the anonymous namespace above; this is the
  // read-only export `--emit special-kinds` needs (same rules, no state).
  return InferSpecialType(key);
}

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
      // The reference records behavior/specials under the class stem and the
      // item spelling; `GetSpecialValue` tokens were already registered above.
      const auto behavior = std::find_if(
          wrapper.item_behaviors.begin(), wrapper.item_behaviors.end(),
          [&iname](const auto &row) { return row.first == iname; });
      if (behavior != wrapper.item_behaviors.end()) {
        AddItemBehaviors(discovery, LowerAscii(cls), behavior->second);
        AddItemBehaviors(discovery, LowerAscii(iname), behavior->second);
      }
      std::vector<std::string> item_specials;
      for (const auto &[spelling, specials] : wrapper.specials) {
        if (spelling == iname) {
          item_specials = specials;
          break;
        }
      }
      AddItemSpecials(discovery, LowerAscii(cls), item_specials);
      AddItemSpecials(discovery, LowerAscii(iname), item_specials);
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
      AbilityState &meta = EnsureAbility(discovery, ability.raw, ident);
      if (!ability.folder.empty()) {
        if (meta.group.empty()) {
          meta.group = ability.folder;
        }
        // The reference keys `hero_abilities` by the TS folder of every file,
        // so an ability that appears under two hero folders becomes a getter
        // on both heroes even though `meta.hero_folder` keeps the first.
        std::vector<std::pair<std::string, std::string>> &members =
            discovery.hero_abilities[LowerAscii(ability.folder)];
        const bool duplicate = std::any_of(
            members.begin(), members.end(),
            [&meta](const std::pair<std::string, std::string> &row) {
              return row.second == meta.cpp_cls;
            });
        if (!duplicate) {
          members.emplace_back(meta.raw_name, meta.cpp_cls);
        }
      }
      meta.is_nuke = meta.is_nuke || ability.is_nuke;
      meta.is_disable = meta.is_disable || ability.is_disable;
      meta.is_shield = meta.is_shield || ability.is_shield;
      meta.is_health_restore =
          meta.is_health_restore || ability.is_health_restore;
      meta.is_mana_restore = meta.is_mana_restore || ability.is_mana_restore;
      std::set<std::string> seen(meta.specials.begin(), meta.specials.end());
      for (const std::string &special : ability.specials) {
        if (seen.insert(special).second) {
          meta.specials.push_back(special);
        }
      }
      for (const std::string &token : ability.behaviors) {
        meta.behaviors.insert(token);
      }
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
      const std::string modifier = "modifier_" + ToSnake(raw);
      EnsureBuff(discovery, canonical_buff_norms, buff_norms, ident, modifier);
      if (root.filename().string() == "structs") {
        const std::vector<SchemaFieldDef> fields =
            ParseSchemaFieldsFile(root / (stem + ".hpp"), tables.skips);
        if (!fields.empty()) {
          MergeFields(discovery.modifier_fields[NormalizeModifier(modifier)],
                      fields);
        }
      }
    }
    // Hero schema fields: only the `structs` tiers carry FIELD rows; the class
    // set itself was registered above (wrapper/Lua/schema headers).
    if (root.filename().string() == "structs") {
      for (const char *prefix : {"C_DOTA_Unit_Hero_", "CDOTA_Unit_Hero_"}) {
        for (const std::string &stem : SortedHeaderStems(root, prefix, false)) {
          const std::string raw =
              strip_any(stem, {"C_DOTA_Unit_Hero_", "CDOTA_Unit_Hero_"});
          const std::string cls = SanitizeIdent(ToPascal(raw));
          if (cls.empty()) {
            continue;
          }
          const std::vector<SchemaFieldDef> fields =
              ParseSchemaFieldsFile(root / (stem + ".hpp"), tables.skips);
          if (!fields.empty()) {
            MergeFields(discovery.hero_fields[LowerAscii(cls)], fields);
          }
        }
      }
    }
    // Non-hero unit/building classes: reference `unit_by_key` keeps the first
    // stem per C++ class, merges fields from every `structs` tier and decides
    // the namespace from the stripped stem.
    for (const char *prefix :
         {"C_DOTA_BaseNPC_", "CDOTA_BaseNPC_", "C_DOTA_Unit_", "CDOTA_Unit_",
          "C_DOTA_NPC_", "CDOTA_NPC_"}) {
      for (const std::string &stem : SortedHeaderStems(root, prefix, true)) {
        const std::string raw = strip_any(
            stem, {"C_DOTA_BaseNPC_", "CDOTA_BaseNPC_", "C_DOTA_Unit_",
                   "CDOTA_Unit_", "C_DOTA_NPC_", "CDOTA_NPC_"});
        if (raw.empty()) {
          continue;
        }
        const std::string cls = SanitizeIdent(ToPascal(raw));
        if (cls.empty()) {
          continue;
        }
        const std::string key = LowerAscii(cls);
        auto inserted = discovery.unit_meta.try_emplace(key);
        if (inserted.second) {
          inserted.first->second.cls = cls;
          inserted.first->second.engine = stem;
          inserted.first->second.is_building = IsBuildingStem(raw);
        }
        if (root.filename().string() == "structs") {
          const std::vector<SchemaFieldDef> fields =
              ParseSchemaFieldsFile(root / (stem + ".hpp"), tables.skips);
          if (!fields.empty()) {
            MergeFields(inserted.first->second.fields, fields);
          }
        }
      }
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
      const std::string iname_low = LowerAscii(iname);
      const std::string cls_low = LowerAscii(cls);
      if (block != nullptr) {
        const std::string *behavior = block->FindScalar("AbilityBehavior");
        const std::vector<std::string> behavior_tokens =
            behavior == nullptr ? std::vector<std::string>()
                                : SplitBehaviorValue(*behavior);
        const std::vector<std::string> specials = ExtractSpecialKeys(*block);
        for (const std::string &special : specials) {
          RegisterSpecial(discovery, special);
        }
        if (!behavior_tokens.empty()) {
          AddItemBehaviors(discovery, cls_low, behavior_tokens);
          AddItemBehaviors(discovery, short_key, behavior_tokens);
          AddItemBehaviors(discovery, iname_low, behavior_tokens);
          if (const auto alias = canonical_item_aliases.find(short_key);
              alias != canonical_item_aliases.end()) {
            AddItemBehaviors(discovery, alias->second, behavior_tokens);
          }
        }
        if (!specials.empty()) {
          AddItemSpecials(discovery, cls_low, specials);
          AddItemSpecials(discovery, short_key, specials);
          AddItemSpecials(discovery, iname_low, specials);
          if (const auto alias = canonical_item_aliases.find(short_key);
              alias != canonical_item_aliases.end()) {
            AddItemSpecials(discovery, alias->second, specials);
          }
        }
        if (const std::string *cost = block->FindScalar("ItemCost")) {
          if (const std::optional<std::int64_t> parsed = ParseInt(*cost);
              parsed.has_value() && *parsed >= 0) {
            discovery.item_costs[iname_low] =
                static_cast<std::uint32_t>(*parsed);
          }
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
    std::map<std::string, AbilityState *> ab_by_norm;
    for (auto &[key, meta] : discovery.ability_map) {
      (void)key;
      ab_by_norm.emplace(NormalizeAlnum(meta.raw_name), &meta);
      ab_by_norm.emplace(LowerAscii(meta.cpp_cls), &meta);
    }
    for (auto &[cls, meta] : discovery.canonical_abilities) {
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
        if (inserted.second) {
          discovery.canonical_ability_order.push_back(mapping.cls);
        }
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
      std::vector<std::string> specials;
      std::vector<std::string> behavior_tokens;
      if (block != nullptr) {
        specials = ExtractSpecialKeys(*block);
        for (const std::string &special : specials) {
          RegisterSpecial(discovery, special);
        }
        if (const std::string *behavior =
                block->FindScalar("AbilityBehavior")) {
          behavior_tokens = SplitBehaviorValue(*behavior);
        }
      }
      AbilityState *meta = nullptr;
      const auto norm = NormalizeAlnum(aname);
      const auto existing = ab_by_norm.find(norm);
      if (existing != ab_by_norm.end()) {
        meta = existing->second;
      } else {
        const std::string ident = SanitizeIdent(ToPascal(aname));
        if (ident.empty()) {
          continue;
        }
        meta = &EnsureAbility(discovery, aname, ident);
        ab_by_norm[norm] = meta;
        ab_by_norm.emplace(LowerAscii(meta->cpp_cls), meta);
      }
      if (meta == nullptr) {
        continue;
      }
      std::set<std::string> seen(meta->specials.begin(), meta->specials.end());
      for (std::string &special : specials) {
        if (seen.insert(special).second) {
          meta->specials.push_back(std::move(special));
        }
      }
      for (const std::string &token : behavior_tokens) {
        meta->behaviors.insert(token);
      }
      if (block != nullptr) {
        if (const std::string *max_level = block->FindScalar("MaxLevel")) {
          if (const std::optional<std::int64_t> parsed = ParseInt(*max_level);
              parsed.has_value() && *parsed > 0) {
            meta->max_level = static_cast<std::uint32_t>(
                std::min<std::int64_t>(*parsed, 255));
            meta->max_level_known = true;
          }
        }
        if (const std::string *ultimate =
                block->FindScalar("AbilityIsUltimate")) {
          meta->is_ultimate =
              *ultimate == "1" || LowerAscii(*ultimate) == "true";
          meta->ultimate_known = true;
        }
      }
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
    // Lua `behavior` arrays are the other authoritative source of item
    // behavior flags (reference augment_discovery_from_lua).
    for (const auto &[iname, detail] : lua.item_details) {
      std::vector<std::string> flags;
      for (const std::string &behavior : detail.behavior) {
        if (const char *flag = DotaFlagForLuaBehavior(behavior);
            flag != nullptr) {
          flags.emplace_back(flag);
        }
      }
      if (flags.empty()) {
        continue;
      }
      const std::string short_key = NormalizeAlnum(
          iname.rfind("item_", 0) == 0 ? iname.substr(5) : iname);
      AddItemBehaviors(discovery, LowerAscii(iname), flags);
      AddItemBehaviors(discovery, short_key, flags);
    }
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
    std::set<std::string> used_classes;
    for (const CanonicalAbility &ability : CanonicalAbilities()) {
      known_hashes.insert(Fnv1a32(ability.raw));
      used.insert(LowerAscii(ability.ident));
    }
    for (const auto &[ident, aname] : discovery.extra_abilities) {
      known_hashes.insert(Fnv1a32(aname));
      used.insert(LowerAscii(SanitizeIdent(ident)));
    }
    for (const auto &[key, meta] : discovery.ability_map) {
      (void)key;
      used_classes.insert(LowerAscii(meta.cpp_cls));
    }
    for (const CanonicalAbilityClass &mapping : CanonicalAbilityClasses()) {
      used_classes.insert(mapping.norm);
    }
    for (const std::string &aname : lua.abilities) {
      std::vector<std::string> flags;
      const auto detail_it = lua.ability_details.find(aname);
      if (detail_it != lua.ability_details.end()) {
        for (const std::string &behavior : detail_it->second.behavior) {
          if (const char *flag = DotaFlagForLuaBehavior(behavior);
              flag != nullptr) {
            flags.emplace_back(flag);
          }
        }
      }
      const std::string k_low = LowerAscii(aname);
      if (const auto existing = discovery.ability_map.find(k_low);
          existing != discovery.ability_map.end() && flags.size() > 0 &&
          existing->second.behaviors.empty()) {
        existing->second.behaviors.insert(flags.begin(), flags.end());
      }
      if (!known_hashes.insert(Fnv1a32(aname)).second) {
        continue;
      }
      const std::string ident =
          UniqueIdent(ToPascal(aname), used, "Ab_" + aname);
      discovery.extra_abilities.emplace_back(ident, aname);
      if (discovery.ability_map.find(k_low) == discovery.ability_map.end() &&
          aname != "generic_hidden" && aname != "ability_base") {
        const std::string cpp_cls =
            UniqueIdent(ident, used_classes, ident + "_Cls");
        AbilityState meta;
        meta.cpp_cls = cpp_cls;
        meta.enum_ident = ident;
        meta.raw_name = aname;
        meta.behaviors.insert(flags.begin(), flags.end());
        const auto inserted =
            discovery.ability_map.emplace(k_low, std::move(meta));
        if (inserted.second) {
          discovery.ability_order.push_back(k_low);
        }
      }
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

  // ---- Ability base classes + Lua metadata --------------------------------
  // Reference: every ability's behavioral base is classified after discovery.
  std::map<std::string, const LuaAbilityDetail *> lua_ability_by_norm;
  for (const auto &[name, detail] : lua.ability_details) {
    lua_ability_by_norm.emplace(NormalizeAlnum(name), &detail);
  }
  for (auto &[key, meta] : discovery.ability_map) {
    (void)key;
    meta.base_cls = ClassifyAbilityBase(meta.behaviors, false);
    if (meta.behaviors.find("DOTA_ABILITY_BEHAVIOR_CHANNELLED") !=
        meta.behaviors.end()) {
      meta.is_channel = true;
      meta.channel_known = true;
    }
    const auto detail = lua_ability_by_norm.find(NormalizeAlnum(meta.raw_name));
    if (detail != lua_ability_by_norm.end()) {
      const LuaAbilityDetail &lua_ability = *detail->second;
      if (lua_ability.has_max_level) {
        meta.max_level = static_cast<std::uint32_t>(std::min<double>(
            std::max<double>(lua_ability.max_level, 1.0), 255.0));
        meta.max_level_known = true;
      }
      if (!lua_ability.type.empty()) {
        meta.is_ultimate = lua_ability.type == "ultimate";
        meta.ultimate_known = true;
      }
      if (lua_ability.has_channel_time) {
        meta.is_channel = lua_ability.channel_time > 0.0;
        meta.channel_known = true;
      }
    }
    if (!meta.max_level_known) {
      meta.max_level = meta.is_ultimate ? 3 : 4;
    }
  }
  for (auto &[key, meta] : discovery.canonical_abilities) {
    meta.base_cls = ClassifyAbilityBase(meta.behaviors, false);
    // Reference pin: Keen Teleport is point-or-unit even though its VPK
    // behavior mask does not classify as such.
    if (key == "TinkerKeenTeleport") {
      meta.base_cls = "CTargetedPointOrUnitAbility";
    }
    if (meta.behaviors.find("DOTA_ABILITY_BEHAVIOR_CHANNELLED") !=
        meta.behaviors.end()) {
      meta.is_channel = true;
      meta.channel_known = true;
    }
    if (!meta.max_level_known) {
      meta.max_level = meta.is_ultimate ? 3 : 4;
    }
  }
  if (lua.ability_details.empty()) {
    tables.skips["ability_meta_source_missing"] += 1;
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
      const auto schema_it = ir.meta.sources.find("schema");
      source =
          schema_it == ir.meta.sources.end() ? "dump_json" : schema_it->second;
      for (const ClassIR &class_ir : ir.classes) {
        const std::string &name = class_ir.name;
        if (name.find(':') != std::string::npos) {
          continue;
        }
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

  // ---- Item / ability / buff class metadata (--emit items|abilities|buffs)
  // ----
  {
    const auto enum_ident_for = [](const DomainEnum &e,
                                   std::uint32_t hash) -> const std::string * {
      for (const DomainRow &row : e.rows) {
        if (row.hash == hash) {
          return &row.ident;
        }
      }
      return nullptr;
    };
    const auto behaviors_set = [](const std::vector<std::string> &tokens) {
      return std::set<std::string>(tokens.begin(), tokens.end());
    };

    // Items: canonical pins first, then the reference's discovery order.
    {
      std::set<std::string> seen_classes;
      const auto append_item = [&](std::string_view cls, std::string_view iname,
                                   std::string_view base,
                                   const std::vector<std::string> &keys,
                                   const CanonicalItem *canonical,
                                   std::map<std::string, std::int64_t> &skips) {
        DomainItemClass row;
        row.cls = std::string(cls);
        row.iname = std::string(iname);
        row.canonical = canonical != nullptr;
        const std::string iname_low = LowerAscii(row.iname);
        const std::string *ident = nullptr;
        if (canonical != nullptr) {
          // The pin owns the class name; the enum member may share its FNV hash
          // with a data-derived alias (EulsScepter/Cyclone), so resolve by the
          // pinned spelling instead of the hash.
          for (const DomainRow &enum_row : tables.items.rows) {
            if (enum_row.ident == canonical->ident &&
                enum_row.hash == Fnv1a32(canonical->iname)) {
              ident = &enum_row.ident;
              break;
            }
          }
        } else {
          // Data-derived classes own their sanitized class stem as the enum
          // member; a shared FNV hash with a canonical alias must not steal it.
          const std::string expected = SanitizeIdent(row.cls);
          for (const DomainRow &enum_row : tables.items.rows) {
            if (enum_row.ident == expected &&
                enum_row.hash == Fnv1a32(row.iname)) {
              ident = &enum_row.ident;
              break;
            }
          }
          if (ident == nullptr) {
            ident = enum_ident_for(tables.items, Fnv1a32(row.iname));
          }
        }
        if (ident == nullptr) {
          skips["item_class_ident_missing"] += 1;
          return;
        }
        row.ident = *ident;
        const std::vector<std::string> item_keys =
            keys.empty() ? ItemLookupKeys(cls, iname) : keys;
        const std::vector<std::string> behaviors =
            AggregateItemStrings(discovery.item_behaviors, item_keys);
        row.base = behaviors.empty()
                       ? std::string(base)
                       : ClassifyAbilityBase(behaviors_set(behaviors), true);
        if (const auto cost = discovery.item_costs.find(iname_low);
            cost != discovery.item_costs.end()) {
          row.cost = cost->second;
          row.has_cost = true;
        }

        std::set<std::string> used = {row.cls};
        std::map<std::string, std::string> canonical_methods;
        if (canonical != nullptr) {
          for (std::size_t i = 0; i < canonical->special_count; ++i) {
            const CanonicalItemSpecial &special = canonical->specials[i];
            DomainSpecialAccessor accessor;
            accessor.key_ident = special.key;
            accessor.type = special.type;
            accessor.method = special.name;
            accessor.canonical = true;
            row.specials.push_back(std::move(accessor));
            used.insert(canonical->specials[i].name);
            canonical_methods[canonical->specials[i].key] =
                canonical->specials[i].name;
          }
        }
        const std::vector<std::string> specials =
            AggregateItemStrings(discovery.item_specials, item_keys);
        std::vector<DomainSpecialAccessor> generated = BuildSpecialAccessors(
            specials, discovery.special_by_raw, ItemBaseReserved(), used,
            canonical_methods, skips);
        for (DomainSpecialAccessor &accessor : generated) {
          row.specials.push_back(std::move(accessor));
        }
        if (seen_classes.insert(LowerAscii(row.cls)).second) {
          tables.item_classes.push_back(std::move(row));
        }
      };

      for (const CanonicalItem &item : CanonicalItems()) {
        append_item(item.cls, item.iname, item.base,
                    ItemLookupKeys(item.cls, item.iname), &item, tables.skips);
      }
      for (const auto &[cls, iname] : discovery.extra_items) {
        append_item(cls, iname, "CPassiveItem", {}, nullptr, tables.skips);
      }
    }

    // Abilities: the reference emits `ability_map` only; canonical renamed
    // classes live in the hero headers (documented gap).
    for (const auto &[key, meta] : discovery.ability_map) {
      (void)key;
      DomainAbilityClass row;
      row.cls = meta.cpp_cls;
      row.raw = meta.raw_name;
      const std::string *ident =
          enum_ident_for(tables.abilities, Fnv1a32(meta.raw_name));
      if (ident == nullptr) {
        tables.skips["ability_class_ident_missing"] += 1;
        continue;
      }
      row.ident = *ident;
      row.base = meta.base_cls;
      row.group = SanitizeIdent(ToSnake(meta.group));
      row.group = row.group.empty() ? "_shared" : LowerAscii(row.group);
      row.is_nuke = meta.is_nuke;
      row.is_disable = meta.is_disable;
      row.is_shield = meta.is_shield;
      row.is_health_restore = meta.is_health_restore;
      row.is_mana_restore = meta.is_mana_restore;
      row.max_level = static_cast<std::uint8_t>(
          std::min<std::uint32_t>(meta.max_level, 255));
      row.is_ultimate = meta.is_ultimate;
      row.is_channel = meta.is_channel;
      row.max_level_known = meta.max_level_known;
      row.ultimate_known = meta.ultimate_known;
      row.channel_known = meta.channel_known;
      std::set<std::string> used = {row.cls};
      row.specials =
          BuildSpecialAccessors(meta.specials, discovery.special_by_raw,
                                AbilityBaseReserved(), used, {}, tables.skips);
      tables.ability_classes.push_back(std::move(row));
    }

    // Buffs: canonical pins first, then the normalized-modifier order the
    // reference's `for norm in sorted(buff_norm_to_meta)` uses.
    {
      std::set<std::string> canonical_norms;
      std::set<std::string> seen_classes;
      // A field accessor is only emitted when the target schema registry
      // declares the FieldId. The struct tier can be newer than the checked-in
      // registry; such rows are counted instead of becoming a header that
      // cannot compile.
      std::set<std::string> registry_fields;
      const fs::path schema_registry = options.repo_root / "sdk" / "include" /
                                       "dota" / "generated" /
                                       "schema_fields.gen.hpp";
      if (PathIsFile(schema_registry)) {
        std::string text;
        std::string read_error;
        if (ReadTextFileUtf8(schema_registry, text, read_error)) {
          std::size_t at = 0;
          while (at < text.size()) {
            const std::size_t end = text.find('\n', at);
            const std::size_t stop =
                end == std::string::npos ? text.size() : end;
            const std::string_view line(text.data() + at, stop - at);
            const std::size_t marker = line.find(" = ");
            if (marker != std::string_view::npos) {
              std::size_t begin = marker;
              while (begin > 0 && (IsAsciiAlnum(line[begin - 1]) ||
                                   line[begin - 1] == '_')) {
                --begin;
              }
              const std::string_view name = line.substr(begin, marker - begin);
              if (name.rfind("m_", 0) == 0) {
                registry_fields.emplace(name);
              }
            }
            if (end == std::string::npos) {
              break;
            }
            at = end + 1;
          }
        }
      }
      const auto append_buff = [&](std::string_view cls, std::string_view raw,
                                   const std::string *ident,
                                   const std::vector<SchemaFieldDef> &fields) {
        DomainBuffStruct row;
        row.cls = std::string(cls);
        row.raw = std::string(raw);
        row.ident = *ident;
        row.canonical = canonical_norms.find(NormalizeModifier(raw)) !=
                        canonical_norms.end();
        row.fields.clear();
        for (const SchemaFieldDef &field : fields) {
          if (!registry_fields.empty() &&
              registry_fields.find(field.raw_name) == registry_fields.end()) {
            tables.skips["buff_field_not_in_schema_registry"] += 1;
            continue;
          }
          row.fields.push_back({field.raw_name, field.cpp_type, {}});
        }
        std::set<std::string> used = {row.cls};
        for (DomainSchemaField &field : row.fields) {
          field.method =
              FieldMethodName(field.raw_name, ModifierBaseReserved(), used);
        }
        seen_classes.insert(LowerAscii(row.cls));
        tables.buff_structs.push_back(std::move(row));
      };

      for (const CanonicalBuff &buff : CanonicalBuffs()) {
        canonical_norms.insert(NormalizeModifier(buff.raw));
      }
      for (const CanonicalBuff &buff : CanonicalBuffs()) {
        const std::string *ident = nullptr;
        for (const DomainRow &enum_row : tables.buffs.rows) {
          if (enum_row.ident == buff.ident &&
              enum_row.hash == Fnv1a32(buff.raw)) {
            ident = &enum_row.ident;
            break;
          }
        }
        if (ident == nullptr) {
          tables.skips["buff_struct_ident_missing"] += 1;
          continue;
        }
        const auto fields =
            discovery.modifier_fields.find(NormalizeModifier(buff.raw));
        append_buff(buff.cls, buff.raw, ident,
                    fields == discovery.modifier_fields.end()
                        ? std::vector<SchemaFieldDef>()
                        : fields->second);
      }
      struct ExtraBuffMeta {
        std::string cls;
        std::string raw;
        std::vector<SchemaFieldDef> fields;
      };
      std::map<std::string, ExtraBuffMeta> extra_by_norm;
      for (const auto &[ident_text, raw] : discovery.extra_buffs) {
        const std::string norm = NormalizeModifier(raw);
        if (canonical_norms.find(norm) != canonical_norms.end()) {
          continue;
        }
        if (extra_by_norm.find(norm) != extra_by_norm.end()) {
          continue;
        }
        ExtraBuffMeta meta;
        meta.cls = SanitizeIdent(ident_text);
        meta.raw = raw;
        const auto fields = discovery.modifier_fields.find(norm);
        if (fields != discovery.modifier_fields.end()) {
          meta.fields = fields->second;
        }
        extra_by_norm.emplace(norm, std::move(meta));
      }
      for (const auto &[norm, meta] : extra_by_norm) {
        (void)norm;
        if (seen_classes.find(LowerAscii(meta.cls)) != seen_classes.end()) {
          tables.skips["buff_struct_duplicate_class"] += 1;
          continue;
        }
        const std::string *ident =
            enum_ident_for(tables.buffs, Fnv1a32(meta.raw));
        if (ident == nullptr) {
          tables.skips["buff_struct_ident_missing"] += 1;
          continue;
        }
        append_buff(meta.cls, meta.raw, ident, meta.fields);
      }
      // Reference `augment_discovery_from_lua`: a Lua threat/tether modifier
      // whose class ident collided with an existing BuffId gets a `_2`-style
      // unique ident (already in `extra_buffs`) and its own empty struct.
      for (const auto &[enum_ident, raw] : discovery.extra_buffs) {
        const std::string cls = SanitizeIdent(enum_ident);
        if (cls.empty() ||
            seen_classes.find(LowerAscii(cls)) != seen_classes.end()) {
          continue;
        }
        const std::string *ident = enum_ident_for(tables.buffs, Fnv1a32(raw));
        if (ident == nullptr) {
          tables.skips["buff_struct_ident_missing"] += 1;
          continue;
        }
        append_buff(cls, raw, ident, {});
      }
    }
  }

  // ---- Hero classes (--emit heroes) --------------------------------------
  {
    // Reference `build_rich_ability_index`: normalized ability spelling (and
    // lowercase class stem) -> generated ability class, canonical rename
    // applied. `setdefault` semantics: the first registration wins.
    std::map<std::string, std::string> ability_by_norm;
    const auto register_ability = [&ability_by_norm](const AbilityState &meta) {
      const char *canonical =
          LookupCanonicalAbilityClass(LowerAscii(meta.cpp_cls));
      const std::string ret =
          canonical == nullptr ? meta.cpp_cls : std::string(canonical);
      ability_by_norm.emplace(NormalizeAlnum(meta.raw_name), ret);
      ability_by_norm.emplace(LowerAscii(meta.cpp_cls), ret);
    };
    for (const std::string &key : discovery.ability_order) {
      const auto it = discovery.ability_map.find(key);
      if (it != discovery.ability_map.end()) {
        register_ability(it->second);
      }
    }
    for (const std::string &key : discovery.canonical_ability_order) {
      const auto it = discovery.canonical_abilities.find(key);
      if (it != discovery.canonical_abilities.end()) {
        register_ability(it->second);
      }
    }
    const auto ability_class = [&ability_by_norm](std::string_view raw) {
      const auto it = ability_by_norm.find(NormalizeAlnum(raw));
      return it == ability_by_norm.end() ? std::string() : it->second;
    };
    const auto is_ultimate_ability = [&lua](std::string_view ability) {
      const auto it = lua.ability_details.find(std::string(ability));
      return it != lua.ability_details.end() && it->second.type == "ultimate";
    };
    const auto enum_ident_for = [](const DomainEnum &e,
                                   std::uint32_t hash) -> const std::string * {
      for (const DomainRow &enum_row : e.rows) {
        if (enum_row.hash == hash) {
          return &enum_row.ident;
        }
      }
      return nullptr;
    };

    // The reference hard-codes the Tinker / ArcWarden getter rows (short names
    // and the `March()`/`MarchOfTheMachines()` alias cannot be derived from
    // gameplay data), plus the ability raw names those rows already cover.
    struct HeroGetterPin {
      const char *hero;
      const char *cls;
      const char *method;
      const char *alias; // non-empty: forward to a sibling getter
    };
    static constexpr HeroGetterPin kPinnedGetters[] = {
        {"Tinker", "TinkerLaser", "Laser", ""},
        {"Tinker", "TinkerMarch", "March", ""},
        {"Tinker", "TinkerMarch", "MarchOfTheMachines", "March"},
        {"Tinker", "TinkerRearm", "Rearm", ""},
        {"Tinker", "TinkerKeenTeleport", "KeenConveyance", ""},
        {"ArcWarden", "ArcWardenFlux", "Flux", ""},
        {"ArcWarden", "ArcWardenMagneticField", "MagneticField", ""},
        {"ArcWarden", "ArcWardenSparkWraith", "SparkWraith", ""},
        {"ArcWarden", "ArcWardenTempestDouble", "TempestDouble", ""},
    };
    struct HeroSkipPin {
      const char *hero;
      const char *raw;
    };
    static constexpr HeroSkipPin kPinnedSkips[] = {
        {"Tinker", "tinker_laser"},
        {"Tinker", "tinker_march_of_the_machines"},
        {"Tinker", "tinker_rearm"},
        {"Tinker", "tinker_keen_teleport"},
        {"ArcWarden", "arc_warden_flux"},
        {"ArcWarden", "arc_warden_magnetic_field"},
        {"ArcWarden", "arc_warden_spark_wraith"},
        {"ArcWarden", "arc_warden_tempest_double"},
    };

    // Reference `resolve_hero_data_block`: hero block, then unit block with the
    // same engine name, then the synthetic `hero_` infix dropped.
    const auto resolve_block =
        [&scripts](const std::string &engine,
                   std::string &source) -> const KvBlock * {
      if (!engine.empty()) {
        const auto hero = scripts.heroes.find(engine);
        if (hero != scripts.heroes.end()) {
          source = "hero";
          return hero->second;
        }
        const auto unit = scripts.units.find(engine);
        if (unit != scripts.units.end()) {
          source = "unit";
          return unit->second;
        }
        if (engine.rfind("npc_dota_hero_", 0) == 0) {
          const auto infix =
              scripts.units.find("npc_dota_" + engine.substr(14));
          if (infix != scripts.units.end()) {
            source = "unit";
            return infix->second;
          }
        }
      }
      source.clear();
      return nullptr;
    };

    const auto push_role = [](std::vector<std::string> &roles,
                              std::string_view raw) -> bool {
      bool truncated = false;
      std::size_t begin = 0;
      while (begin <= raw.size()) {
        const std::size_t comma = raw.find(',', begin);
        std::string_view part = raw.substr(
            begin, comma == std::string_view::npos ? std::string_view::npos
                                                   : comma - begin);
        while (!part.empty() && (part.front() == ' ' || part.front() == '\t')) {
          part.remove_prefix(1);
        }
        while (!part.empty() && (part.back() == ' ' || part.back() == '\t' ||
                                 part.back() == '\r')) {
          part.remove_suffix(1);
        }
        if (!part.empty()) {
          if (roles.size() >= 8) {
            truncated = true; // reference warns and stops at 8 roles
            break;
          }
          if (std::find(roles.begin(), roles.end(), std::string(part)) ==
              roles.end()) {
            roles.emplace_back(part);
          }
        }
        if (comma == std::string_view::npos) {
          break;
        }
        begin = comma + 1;
      }
      return truncated;
    };

    for (const DomainRow &row : tables.heroes.rows) {
      DomainHeroClass hero;
      hero.cls = row.ident;
      hero.ident = row.ident;
      hero.engine = row.name;
      std::string block_source;
      const KvBlock *block = resolve_block(hero.engine, block_source);
      hero.source = block_source;

      // Role / Complexity: VPK block first, Lua gameplay spec as the fallback.
      const auto hero_detail = lua.hero_details.find(hero.engine);
      const bool have_lua_detail = hero_detail != lua.hero_details.end();
      if (block != nullptr) {
        if (const std::string *role = block->FindScalar("Role")) {
          if (push_role(hero.roles, *role)) {
            tables.skips["hero_roles_truncated"] += 1;
          }
        }
        if (const std::string *complexity = block->FindScalar("Complexity")) {
          hero.complexity = static_cast<int>(ParseInt(*complexity).value_or(0));
        }
      }
      if (hero.roles.empty() && have_lua_detail) {
        push_role(hero.roles, hero_detail->second.role);
      }
      if (hero.complexity == 0 && have_lua_detail &&
          hero_detail->second.has_complexity) {
        hero.complexity = hero_detail->second.complexity;
      }

      // Ultimate: slot 6 wins, else the lowest ultimate-marked slot; the Lua
      // hero spec's authoritative ability list is the last resort.
      std::vector<std::pair<int, std::string>> ultimate_slots;
      if (block != nullptr) {
        for (int slot = 1; slot <= 8; ++slot) {
          const std::string *ability =
              block->FindScalar("Ability" + std::to_string(slot));
          if (ability == nullptr || ability->empty() ||
              *ability == "generic_hidden") {
            continue;
          }
          if (is_ultimate_ability(*ability)) {
            ultimate_slots.emplace_back(slot, *ability);
          }
        }
      }
      std::string ultimate_raw;
      if (!ultimate_slots.empty()) {
        ultimate_raw = ultimate_slots.front().second;
        for (const auto &[slot, ability] : ultimate_slots) {
          if (slot == 6) {
            ultimate_raw = ability;
            break;
          }
        }
      } else if (have_lua_detail) {
        for (const std::string &ability : hero_detail->second.abilities) {
          if (is_ultimate_ability(ability)) {
            ultimate_raw = ability;
            break;
          }
        }
      }
      if (!ultimate_raw.empty()) {
        hero.ultimate_cls = ability_class(ultimate_raw);
      }
      if (!ultimate_raw.empty() && hero.ultimate_cls.empty()) {
        tables.skips["hero_ultimate_class_missing"] += 1;
      }
      if (ultimate_raw.empty()) {
        tables.skips["hero_ultimate_unresolved"] += 1;
      }

      // Getter names are reserved first (fields/extras are renamed instead).
      std::set<std::string> used = {
          hero.cls, "Ultimate", "Talents", "TalentAt",   "Facets",
          "Facet",  "Role",     "Roles",   "Complexity", "kSpec"};
      const bool pinned = std::any_of(
          std::begin(kPinnedGetters), std::end(kPinnedGetters),
          [&hero](const HeroGetterPin &pin) { return hero.cls == pin.hero; });
      hero.pinned_getters = pinned;
      if (hero.cls == "ArcWarden") {
        used.insert("ActiveClone");
        hero.has_active_clone = true;
      }
      if (pinned) {
        for (const HeroGetterPin &pin : kPinnedGetters) {
          if (hero.cls != pin.hero) {
            continue;
          }
          used.insert(pin.method);
          hero.abilities.push_back({pin.cls, pin.method, pin.alias});
        }
      }

      // Hero schema-field getters.
      const auto hero_fields = discovery.hero_fields.find(LowerAscii(hero.cls));
      if (hero_fields != discovery.hero_fields.end()) {
        for (const SchemaFieldDef &field : hero_fields->second) {
          DomainSchemaField getter;
          getter.raw_name = field.raw_name;
          getter.cpp_type = field.cpp_type;
          getter.method =
              FieldMethodName(field.raw_name, HeroBaseReserved(), used);
          hero.fields.push_back(std::move(getter));
        }
      }

      // Hero -> ability getters from the wrapper ability folder (skipping the
      // raw names the pinned rows already cover), sorted by engine spelling.
      const auto members = discovery.hero_abilities.find(LowerAscii(hero.cls));
      if (members != discovery.hero_abilities.end()) {
        std::vector<std::pair<std::string, std::string>> sorted =
            members->second;
        std::sort(sorted.begin(), sorted.end(),
                  [](const auto &lhs, const auto &rhs) {
                    return lhs.first < rhs.first;
                  });
        const std::string hero_snake =
            hero.engine.rfind("npc_dota_hero_", 0) == 0 ? hero.engine.substr(14)
                                                        : ToSnake(hero.cls);
        for (const auto &[raw, cls] : sorted) {
          if (pinned &&
              std::any_of(std::begin(kPinnedSkips), std::end(kPinnedSkips),
                          [&hero, &raw](const HeroSkipPin &skip) {
                            return hero.cls == skip.hero && raw == skip.raw;
                          })) {
            continue;
          }
          std::vector<DomainHeroAbility> &target =
              pinned ? hero.extra_abilities : hero.abilities;
          target.push_back(
              {cls, HeroAbilityMethodName(hero.cls, hero_snake, raw, used),
               ""});
        }
      }

      // Canonical ability classes the reference defines inside the hero shard
      // (their per-hero headers own the pinned class names).
      {
        std::set<std::string> seen_classes;
        const auto collect = [&](const std::vector<DomainHeroAbility> &rows) {
          for (const DomainHeroAbility &getter : rows) {
            if (!seen_classes.insert(getter.cls).second) {
              continue;
            }
            const auto meta = discovery.canonical_abilities.find(getter.cls);
            if (meta == discovery.canonical_abilities.end()) {
              continue;
            }
            DomainAbilityClass ability;
            ability.cls = meta->second.cpp_cls;
            ability.raw = meta->second.raw_name;
            ability.base = meta->second.base_cls;
            const std::string *ident = enum_ident_for(
                tables.abilities, Fnv1a32(meta->second.raw_name));
            if (ident == nullptr) {
              tables.skips["hero_ability_ident_missing"] += 1;
              continue;
            }
            ability.ident = *ident;
            std::set<std::string> ability_used = {ability.cls};
            ability.specials = BuildSpecialAccessors(
                meta->second.specials, discovery.special_by_raw,
                AbilityBaseReserved(), ability_used, {}, tables.skips);
            hero.canonical_abilities.push_back(std::move(ability));
          }
        };
        collect(hero.abilities);
        collect(hero.extra_abilities);
        // Reference alias rows for the pinned canonical classes.
        const auto has_canonical = [&hero](std::string_view cls) {
          return std::any_of(
              hero.canonical_abilities.begin(), hero.canonical_abilities.end(),
              [cls](const DomainAbilityClass &row) { return row.cls == cls; });
        };
        if (hero.cls == "Tinker" && has_canonical("TinkerMarch")) {
          hero.ability_aliases.emplace_back("TinkerMarchOfTheMachines",
                                            "TinkerMarch");
        }
      }

      tables.hero_classes.push_back(std::move(hero));
    }

    // Shard stems: the reference's `h_snake` (engine suffix, else to_snake of
    // the class) with `_2`, `_3`, ... on a collision. Computed here so the
    // renderer stays a pure formatting step.
    std::set<std::string> used_stems;
    for (DomainHeroClass &hero : tables.hero_classes) {
      static constexpr std::string_view kPrefix = "npc_dota_hero_";
      std::string stem = hero.engine.rfind(kPrefix, 0) == 0
                             ? hero.engine.substr(kPrefix.size())
                             : ToSnake(hero.cls);
      if (stem.empty()) {
        stem = ToSnake(hero.cls);
      }
      const std::string base = stem;
      int suffix = 2;
      while (!used_stems.insert(stem).second) {
        stem = base + "_" + std::to_string(suffix);
        ++suffix;
      }
      hero.shard = std::move(stem);
    }
  }

  // ---- Unit / building classes (--emit units-buildings) -------------------
  {
    for (const DomainRow &row : tables.unit_classes.rows) {
      DomainUnitClass unit;
      unit.ident = row.ident;
      unit.cls = row.ident;
      unit.engine = row.name;
      static const char *const kStrip[] = {"C_DOTA_BaseNPC_", "CDOTA_BaseNPC_",
                                           "C_DOTA_Unit_",    "CDOTA_Unit_",
                                           "C_DOTA_NPC_",     "CDOTA_NPC_"};
      std::string raw = row.name;
      for (const char *prefix : kStrip) {
        const std::string view(prefix);
        if (raw.rfind(view, 0) == 0) {
          raw = raw.substr(view.size());
          break;
        }
      }
      unit.is_building = IsBuildingStem(raw);
      const auto meta = discovery.unit_meta.find(LowerAscii(row.ident));
      if (meta != discovery.unit_meta.end()) {
        unit.engine = meta->second.engine;
        unit.is_building = meta->second.is_building;
        std::set<std::string> used = {unit.cls, "kClassId"};
        for (const SchemaFieldDef &field : meta->second.fields) {
          DomainSchemaField getter;
          getter.raw_name = field.raw_name;
          getter.cpp_type = field.cpp_type;
          getter.method =
              FieldMethodName(field.raw_name, UnitBaseReserved(), used);
          unit.fields.push_back(std::move(getter));
        }
      }
      tables.unit_structs.push_back(std::move(unit));
    }
    // Reference `[unit_by_key[k] for k in sorted(unit_by_key)]`: lowercase
    // class order, not the (case-sensitive) UnitClassId identifier order.
    std::sort(tables.unit_structs.begin(), tables.unit_structs.end(),
              [](const DomainUnitClass &lhs, const DomainUnitClass &rhs) {
                return LowerAscii(lhs.cls) < LowerAscii(rhs.cls);
              });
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
  tables.counts["item_classes"] =
      static_cast<std::int64_t>(tables.item_classes.size());
  tables.counts["ability_classes"] =
      static_cast<std::int64_t>(tables.ability_classes.size());
  tables.counts["buff_structs"] =
      static_cast<std::int64_t>(tables.buff_structs.size());
  {
    std::int64_t item_rows = 0;
    for (const DomainItemClass &row : tables.item_classes) {
      item_rows += static_cast<std::int64_t>(row.specials.size());
    }
    std::int64_t ability_rows = 0;
    for (const DomainAbilityClass &row : tables.ability_classes) {
      ability_rows += static_cast<std::int64_t>(row.specials.size());
    }
    std::int64_t buff_rows = 0;
    for (const DomainBuffStruct &row : tables.buff_structs) {
      buff_rows += static_cast<std::int64_t>(row.fields.size());
    }
    tables.counts["item_special_rows"] = item_rows;
    tables.counts["ability_special_rows"] = ability_rows;
    tables.counts["buff_field_rows"] = buff_rows;
  }
  {
    std::int64_t getters = 0;
    std::int64_t rich = 0;
    std::int64_t thin = 0;
    std::int64_t ult_fallbacks = 0;
    std::int64_t hero_field_rows = 0;
    std::int64_t hero_ability_shard_rows = 0;
    for (const DomainHeroClass &hero : tables.hero_classes) {
      getters += static_cast<std::int64_t>(hero.abilities.size());
      getters += static_cast<std::int64_t>(hero.extra_abilities.size());
      hero_field_rows += static_cast<std::int64_t>(hero.fields.size());
      hero_ability_shard_rows +=
          static_cast<std::int64_t>(hero.canonical_abilities.size());
      (hero.source.empty() ? thin : rich) += 1;
      ult_fallbacks += hero.ultimate_cls.empty() ? 1 : 0;
    }
    tables.counts["hero_classes"] =
        static_cast<std::int64_t>(tables.hero_classes.size());
    tables.counts["hero_ability_getters"] = getters;
    tables.counts["hero_field_rows"] = hero_field_rows;
    tables.counts["hero_ability_shard_rows"] = hero_ability_shard_rows;
    tables.counts["hero_rich"] = rich;
    tables.counts["hero_thin"] = thin;
    tables.counts["hero_ult_fallbacks"] = ult_fallbacks;

    std::int64_t unit_fields = 0;
    std::int64_t buildings = 0;
    for (const DomainUnitClass &unit : tables.unit_structs) {
      unit_fields += static_cast<std::int64_t>(unit.fields.size());
      buildings += unit.is_building ? 1 : 0;
    }
    tables.counts["unit_structs"] =
        static_cast<std::int64_t>(tables.unit_structs.size());
    tables.counts["unit_field_rows"] = unit_fields;
    tables.counts["unit_buildings"] = buildings;
    tables.counts["unit_units"] =
        static_cast<std::int64_t>(tables.unit_structs.size()) - buildings;
  }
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
  case DomainFamily::Items:
    return "items";
  case DomainFamily::Abilities:
    return "abilities";
  case DomainFamily::Buffs:
    return "buffs";
  case DomainFamily::Heroes:
    return "heroes";
  case DomainFamily::UnitsBuildings:
    return "units-buildings";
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
  case DomainFamily::Items:
    return "items";
  case DomainFamily::Abilities:
    return "abilities";
  case DomainFamily::Buffs:
    return "buffs";
  case DomainFamily::Heroes:
    return "heroes";
  case DomainFamily::UnitsBuildings:
    return "units-buildings";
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
  case DomainFamily::Items:
    return "items.gen.hpp";
  case DomainFamily::Abilities:
    return "abilities.gen.hpp";
  case DomainFamily::Buffs:
    return "buffs.gen.hpp";
  case DomainFamily::Heroes:
    return "heroes/all_heroes.gen.hpp";
  case DomainFamily::UnitsBuildings:
    return "units_buildings.gen.hpp";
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
  if (name == "items") {
    out = DomainFamily::Items;
    return true;
  }
  if (name == "abilities") {
    out = DomainFamily::Abilities;
    return true;
  }
  if (name == "buffs") {
    out = DomainFamily::Buffs;
    return true;
  }
  if (name == "heroes") {
    out = DomainFamily::Heroes;
    return true;
  }
  if (name == "units-buildings") {
    out = DomainFamily::UnitsBuildings;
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
  case DomainFamily::Items:
    return RenderItems(tables, out, error);
  case DomainFamily::Abilities:
    return RenderAbilities(tables, out, error);
  case DomainFamily::Buffs:
    return RenderBuffs(tables, out, error);
  case DomainFamily::Heroes:
    // The umbrella is the single-file view of the shard set; --emit heroes
    // writes every file through RenderDomainFiles.
    return RenderHeroUmbrella(tables, out, error);
  case DomainFamily::UnitsBuildings:
    return RenderUnitsBuildings(tables, out, error);
  }
  error = "unknown domain family";
  return false;
}

bool RenderDomainFiles(DomainFamily family, const DomainTables &tables,
                       std::vector<DomainArtifactFile> &files,
                       std::string &error) {
  files.clear();
  error.clear();
  if (family != DomainFamily::Heroes) {
    DomainArtifactFile file;
    file.relative_path = DomainArtifactName(family);
    if (!RenderDomain(family, tables, file.text, error)) {
      return false;
    }
    files.push_back(std::move(file));
    return true;
  }
  return RenderHeroShards(tables, files, error);
}

bool WriteDomainArtifact(DomainFamily family, const DomainTables &tables,
                         const fs::path &out_dir, std::size_t &bytes_written,
                         std::string &error) {
  std::vector<DomainArtifactFile> files;
  if (!RenderDomainFiles(family, tables, files, error)) {
    return false;
  }
  bytes_written = 0;
  for (const DomainArtifactFile &file : files) {
    if (!WriteFileBytes(out_dir / file.relative_path, file.text, error)) {
      return false;
    }
    bytes_written += file.text.size();
  }
  return true;
}

} // namespace fentanyl::codegen
