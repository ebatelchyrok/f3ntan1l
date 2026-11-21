#include "fentanyl/codegen/emit_loc.hpp"

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "fentanyl/codegen/kv.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"

// Byte-for-byte port of tools/gen_localization.py's SDK table construction
// (`_render_sdk_header` + the `main()` collection stage), with the committed
// loc_tokens.gen.hpp as the fallback source.

namespace fentanyl::codegen {
namespace {

constexpr std::string_view kLocalizationFiles[] = {
    "resource/localization/abilities_english.txt",
    "resource/localization/dota_english.txt",
};
constexpr std::string_view kItemsFile = "scripts/npc/items.txt";
constexpr std::string_view kAbilitiesFile = "scripts/npc/npc_abilities.txt";
constexpr std::string_view kHeroesFile = "scripts/npc/npc_heroes.txt";
constexpr std::string_view kHeroPrefix = "scripts/npc/heroes/npc_dota_hero_";

constexpr std::string_view kLocPrefixes[] = {
    "DOTA_Tooltip_ability_",       "DOTA_Tooltip_Ability_",
    "DOTA_Tooltip_item_",          "DOTA_Tooltip_Ability_item_",
    "DOTA_Tooltip_npc_dota_hero_", "npc_dota_hero_",
};

constexpr std::string_view kIconFields[] = {
    "image_inventory", "icon", "abilityicon", "minimapicon", "itemicon",
};

enum class Category : std::uint8_t { Item = 0, Ability = 1, Hero = 2 };

std::string LowerAscii(std::string_view text) {
  std::string out;
  out.reserve(text.size());
  for (const char c : text) {
    out.push_back(
        static_cast<char>((c >= 'A' && c <= 'Z') ? (c - 'A' + 'a') : c));
  }
  return out;
}

bool EndsWith(std::string_view text, std::string_view suffix) {
  return text.size() >= suffix.size() &&
         text.compare(text.size() - suffix.size(), suffix.size(), suffix) == 0;
}

bool HasNonAscii(std::string_view text) {
  for (const char c : text) {
    if (static_cast<unsigned char>(c) >= 0x80) {
      return true;
    }
  }
  return false;
}

bool IsIconField(std::string_view lowered) {
  for (const std::string_view field : kIconFields) {
    if (lowered == field) {
      return true;
    }
  }
  return false;
}

bool HasLocPrefix(std::string_view key) {
  for (const std::string_view prefix : kLocPrefixes) {
    if (key.starts_with(prefix)) {
      return true;
    }
  }
  return false;
}

// `_normalize_icon_path`: trim, lowercase, `\` -> `/`, schemes dropped, no
// leading slash.
std::string NormalizeIconPath(std::string_view value) {
  std::size_t begin = 0;
  std::size_t end = value.size();
  const auto space = [](char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\f' ||
           c == '\v';
  };
  while (begin < end && space(value[begin])) {
    ++begin;
  }
  while (end > begin && space(value[end - 1])) {
    --end;
  }
  std::string lowered = LowerAscii(value.substr(begin, end - begin));
  for (char &c : lowered) {
    if (c == '\\') {
      c = '/';
    }
  }
  for (const std::string_view scheme : {"s2r://", "file://"}) {
    if (lowered.starts_with(scheme)) {
      lowered.erase(0, scheme.size());
    }
  }
  std::size_t slash = 0;
  while (slash < lowered.size() && lowered[slash] == '/') {
    ++slash;
  }
  return lowered.substr(slash);
}

// `_collect_prefixed`: every prefixed scalar anywhere in the tree, last value
// wins (the KV map already collapses duplicate keys that way).
void CollectPrefixed(const KvBlock &block,
                     std::map<std::string, std::string> &out) {
  for (const auto &[key, entry] : block.items) {
    if (entry.IsBlock()) {
      CollectPrefixed(*entry.child, out);
    } else if (HasLocPrefix(key)) {
      out[key] = entry.value;
    }
  }
}

std::vector<std::string> NameCandidates(Category category,
                                        const std::string &internal) {
  std::vector<std::string> candidates;
  if (category == Category::Item) {
    candidates.push_back("DOTA_Tooltip_Ability_" + internal);
    candidates.push_back("DOTA_Tooltip_ability_" + internal);
    if (internal.starts_with("item_")) {
      const std::string bare = internal.substr(5);
      candidates.push_back("DOTA_Tooltip_item_" + bare);
      candidates.push_back("DOTA_Tooltip_Ability_item_" + bare);
    }
    return candidates;
  }
  if (category == Category::Hero) {
    const std::string bare =
        internal.starts_with("npc_dota_hero_")
            ? internal.substr(std::string_view("npc_dota_hero_").size())
            : internal;
    candidates.push_back(internal + ":n");
    candidates.push_back(internal + "__en:n");
    candidates.push_back(internal);
    candidates.push_back("DOTA_Tooltip_npc_dota_hero_" + bare);
    return candidates;
  }
  candidates.push_back("DOTA_Tooltip_ability_" + internal);
  candidates.push_back("DOTA_Tooltip_Ability_" + internal);
  return candidates;
}

std::vector<std::string> DescCandidates(Category category,
                                        const std::string &internal) {
  std::vector<std::string> candidates;
  if (category == Category::Hero) {
    candidates.push_back(internal + "_hype");
    candidates.push_back(internal + "_npedesc1");
    return candidates;
  }
  if (category == Category::Item && internal.starts_with("item_")) {
    const std::string bare = internal.substr(5);
    candidates.push_back("DOTA_Tooltip_ability_" + internal + "_Description");
    candidates.push_back("DOTA_Tooltip_Ability_" + internal + "_Description");
    candidates.push_back("DOTA_Tooltip_item_" + bare + "_Description");
    return candidates;
  }
  candidates.push_back("DOTA_Tooltip_ability_" + internal + "_Description");
  candidates.push_back("DOTA_Tooltip_Ability_" + internal + "_Description");
  return candidates;
}

std::string ConventionalIcon(Category category, const std::string &internal) {
  switch (category) {
  case Category::Item: {
    const std::string bare =
        internal.starts_with("item_") ? internal.substr(5) : internal;
    return "panorama/images/items/" + bare + "_png.vtex_c";
  }
  case Category::Ability:
    return "panorama/images/spellicons/" + internal + "_png.vtex_c";
  case Category::Hero:
    return "panorama/images/heroes/" + internal + "_png.vtex_c";
  }
  return {};
}

// `_explicit_icon`: first path-like icon field of the script entry, else the
// hero `Model` fallback. KV blocks keep keys ordered (project contract), so a
// multi-icon entry resolves in key order rather than document order.
std::string ExplicitIcon(const KvEntry *entry, bool hero_fallback_model) {
  if (entry == nullptr || !entry->IsBlock()) {
    return {};
  }
  std::string model;
  for (const auto &[key, value] : entry->child->items) {
    if (value.IsBlock()) {
      continue;
    }
    if (value.value.find('/') == std::string::npos) {
      continue;
    }
    const std::string lowered = LowerAscii(key);
    if (IsIconField(lowered)) {
      const std::string normalized = NormalizeIconPath(value.value);
      if (!normalized.empty()) {
        return normalized;
      }
    } else if (hero_fallback_model && lowered == "model" && model.empty()) {
      const std::string normalized = NormalizeIconPath(value.value);
      if (!normalized.empty()) {
        model = normalized;
      }
    }
  }
  return model;
}

struct Scripts {
  std::vector<std::unique_ptr<KvBlock>> owned;
  const KvBlock *items = nullptr;
  const KvBlock *abilities = nullptr;
  std::map<std::string, const KvEntry *> heroes; // first source wins
  std::map<std::string, const KvEntry *> hero_defs;

  const KvBlock *Parse(std::string_view text) {
    owned.push_back(std::make_unique<KvBlock>(ParseKeyValues(text)));
    return owned.back().get();
  }
};

void LoadScripts(const std::map<std::string, std::string> &texts, Scripts &out,
                 std::map<std::string, std::int64_t> &skips) {
  const auto parse_dotabilities =
      [&out, &texts, &skips](std::string_view full) -> const KvBlock * {
    const auto it = texts.find(std::string(full));
    if (it == texts.end()) {
      skips["loc_file_missing"] += 1;
      return nullptr;
    }
    const KvBlock *root = out.Parse(it->second);
    return root == nullptr ? nullptr : root->FindBlock("DOTAAbilities");
  };
  out.items = parse_dotabilities(kItemsFile);
  out.abilities = parse_dotabilities(kAbilitiesFile);

  const auto heroes_it = texts.find(std::string(kHeroesFile));
  if (heroes_it == texts.end()) {
    skips["loc_file_missing"] += 1;
  } else {
    const KvBlock *root = out.Parse(heroes_it->second);
    if (const KvBlock *block = root->FindBlock("DOTAHeroes");
        block != nullptr) {
      for (const auto &[name, entry] : block->items) {
        out.heroes.emplace(name, &entry);
      }
    }
  }
  for (const auto &[full, text] : texts) {
    if (!full.starts_with(kHeroPrefix) || !EndsWith(full, ".txt")) {
      continue;
    }
    const KvBlock *root = out.Parse(text);
    const KvBlock *block = root->FindBlock("DOTAHeroes");
    if (block == nullptr) {
      continue;
    }
    for (const auto &[hero_name, hero_entry] : block->items) {
      if (hero_name.empty() || hero_name.front() == '#') {
        continue;
      }
      if (!hero_entry.IsBlock()) {
        continue;
      }
      out.heroes.emplace(hero_name, &hero_entry);
      const KvEntry *defs = hero_entry.child->Find("AbilityDefinitions");
      if (defs == nullptr || !defs->IsBlock()) {
        continue;
      }
      for (const auto &[ability_name, ability_entry] : defs->child->items) {
        if (ability_name.empty()) {
          continue;
        }
        out.hero_defs.emplace(ability_name, &ability_entry);
      }
    }
  }
}

const KvEntry *LookupEntry(const Scripts &scripts, Category category,
                           const std::string &internal) {
  if (category == Category::Item) {
    return scripts.items == nullptr ? nullptr : scripts.items->Find(internal);
  }
  if (category == Category::Ability) {
    if (scripts.abilities != nullptr) {
      if (const KvEntry *hit = scripts.abilities->Find(internal);
          hit != nullptr) {
        return hit;
      }
    }
    const auto it = scripts.hero_defs.find(internal);
    return it == scripts.hero_defs.end() ? nullptr : it->second;
  }
  const auto it = scripts.heroes.find(internal);
  return it == scripts.heroes.end() ? nullptr : it->second;
}

bool HasLocalizationText(const std::map<std::string, std::string> &texts) {
  for (const std::string_view full : kLocalizationFiles) {
    if (texts.find(std::string(full)) != texts.end()) {
      return true;
    }
  }
  return false;
}

void SortRows(std::vector<LocRow> &rows) {
  std::stable_sort(
      rows.begin(), rows.end(), [](const LocRow &lhs, const LocRow &rhs) {
        const std::uint64_t left =
            (static_cast<std::uint64_t>(lhs.kind) << 32) | lhs.internal_hash;
        const std::uint64_t right =
            (static_cast<std::uint64_t>(rhs.kind) << 32) | rhs.internal_hash;
        return left < right;
      });
}

void CountKinds(const std::vector<LocRow> &rows, LocTable &table) {
  std::int64_t names = 0;
  std::int64_t descriptions = 0;
  std::int64_t icons = 0;
  for (const LocRow &row : rows) {
    switch (row.kind) {
    case static_cast<std::uint8_t>(LocKind::Name):
      ++names;
      break;
    case static_cast<std::uint8_t>(LocKind::Description):
      ++descriptions;
      break;
    case static_cast<std::uint8_t>(LocKind::Icon):
      ++icons;
      break;
    default:
      table.skips["loc_unknown_kind"] += 1;
      break;
    }
  }
  table.counts["loc_entries"] = static_cast<std::int64_t>(rows.size());
  table.counts["loc_name"] = names;
  table.counts["loc_description"] = descriptions;
  table.counts["loc_icon"] = icons;
}

LocTable BuildFromSnapshot(const VpkSnapshot &snapshot) {
  LocTable table;
  table.rebuilt = true;
  table.source = snapshot.source;

  // --- localization token hashes -----------------------------------------
  std::map<std::string, std::string> collected;
  for (const std::string_view full : kLocalizationFiles) {
    const auto it = snapshot.texts.find(std::string(full));
    if (it == snapshot.texts.end()) {
      table.skips["loc_file_missing"] += 1;
      continue;
    }
    CollectPrefixed(ParseKeyValues(it->second), collected);
  }
  std::set<std::uint32_t> token_hashes;
  for (const auto &[token, value] : collected) {
    if (value.empty()) {
      table.skips["loc_skipped_empty"] += 1;
      continue;
    }
    if (HasNonAscii(value)) {
      table.skips["loc_skipped_non_ascii"] += 1;
      continue;
    }
    token_hashes.insert(Fnv1a32(token));
  }

  // --- gameplay scripts ---------------------------------------------------
  Scripts scripts;
  LoadScripts(snapshot.texts, scripts, table.skips);

  std::map<std::string, Category> internals;
  if (scripts.items != nullptr) {
    for (const auto &[name, entry] : scripts.items->items) {
      (void)entry;
      internals.emplace(name, name.starts_with("item_") ? Category::Item
                                                        : Category::Ability);
    }
  }
  if (scripts.abilities != nullptr) {
    for (const auto &[name, entry] : scripts.abilities->items) {
      (void)entry;
      internals.emplace(name, Category::Ability);
    }
  }
  for (const auto &[name, entry] : scripts.heroes) {
    (void)entry;
    if (name.empty() || name.front() == '#') {
      continue;
    }
    internals.emplace(name, Category::Hero);
  }
  for (const auto &[name, entry] : scripts.hero_defs) {
    (void)entry;
    if (name.empty()) {
      continue;
    }
    internals.emplace(name, Category::Ability);
  }

  std::vector<LocRow> rows;
  std::map<std::uint32_t, std::string> by_icon;
  for (const auto &[internal, category] : internals) {
    const std::uint32_t internal_hash = Fnv1a32(internal);

    bool found_name = false;
    for (const std::string &candidate : NameCandidates(category, internal)) {
      const std::uint32_t hash = Fnv1a32(candidate);
      if (token_hashes.find(hash) != token_hashes.end()) {
        rows.push_back(LocRow{hash, internal_hash,
                              static_cast<std::uint8_t>(LocKind::Name)});
        found_name = true;
        break;
      }
    }
    if (!found_name) {
      table.skips["loc_missing_name"] += 1;
    }

    bool found_description = false;
    for (const std::string &candidate : DescCandidates(category, internal)) {
      const std::uint32_t hash = Fnv1a32(candidate);
      if (token_hashes.find(hash) != token_hashes.end()) {
        rows.push_back(LocRow{hash, internal_hash,
                              static_cast<std::uint8_t>(LocKind::Description)});
        found_description = true;
        break;
      }
    }
    if (!found_description) {
      table.skips["loc_missing_description"] += 1;
    }

    const KvEntry *entry = LookupEntry(scripts, category, internal);
    const std::string explicit_path =
        ExplicitIcon(entry, category == Category::Hero);
    std::string icon_path;
    if (!explicit_path.empty() && !EndsWith(explicit_path, ".vmdl")) {
      icon_path = explicit_path;
    } else {
      const std::string conventional = ConventionalIcon(category, internal);
      if (!conventional.empty() && snapshot.image_files.find(conventional) !=
                                       snapshot.image_files.end()) {
        icon_path = conventional;
      } else if (!explicit_path.empty()) {
        icon_path = explicit_path;
      }
    }
    if (icon_path.empty()) {
      table.skips["loc_missing_icon"] += 1;
      continue;
    }
    const std::uint32_t icon_hash = Fnv1a32(icon_path);
    if (icon_hash == 0) {
      table.skips["loc_icon_hash_zero"] += 1;
      continue;
    }
    const auto existing = by_icon.find(icon_hash);
    if (existing != by_icon.end() && existing->second != icon_path) {
      table.skips["loc_icon_hash_collision"] += 1;
      continue;
    }
    by_icon[icon_hash] = icon_path;
    rows.push_back(LocRow{icon_hash, internal_hash,
                          static_cast<std::uint8_t>(LocKind::Icon)});
  }

  SortRows(rows);
  table.rows = std::move(rows);
  CountKinds(table.rows, table);
  return table;
}

LocTable BuildFromHeaderRows(const DumpIR &ir) {
  LocTable table;
  table.rows.reserve(ir.loc.size());
  for (const LocTokenIR &row : ir.loc) {
    table.rows.push_back(LocRow{row.hash, row.internal_hash, row.kind});
  }
  SortRows(table.rows);
  table.source = "loc_header";
  std::map<std::string, std::string>::const_iterator source =
      ir.meta.sources.find("loc");
  if (source != ir.meta.sources.end()) {
    table.source = source->second;
  }
  CountKinds(table.rows, table);
  return table;
}

// ---------------------------------------------------------------------------
// Committed-header parity helpers
// ---------------------------------------------------------------------------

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

bool ParseHex8(std::string_view text, std::size_t &cursor,
               std::uint32_t &value) {
  if (cursor + 2 > text.size() || text[cursor] != '0' ||
      (text[cursor + 1] != 'x' && text[cursor + 1] != 'X')) {
    return false;
  }
  cursor += 2;
  std::uint32_t result = 0;
  std::size_t digits = 0;
  while (cursor < text.size()) {
    const char c = text[cursor];
    std::uint32_t digit = 0;
    if (c >= '0' && c <= '9') {
      digit = static_cast<std::uint32_t>(c - '0');
    } else if (c >= 'a' && c <= 'f') {
      digit = static_cast<std::uint32_t>(c - 'a' + 10);
    } else if (c >= 'A' && c <= 'F') {
      digit = static_cast<std::uint32_t>(c - 'A' + 10);
    } else {
      break;
    }
    result = (result << 4) | digit;
    ++cursor;
    ++digits;
  }
  if (digits == 0 || digits > 8) {
    return false;
  }
  value = result;
  return true;
}

// `{0x%08xu, 0x%08xu, %du},` rows of the committed kEntries table.
std::vector<LocRow> ParseCommittedRows(std::string_view text) {
  std::vector<LocRow> rows;
  std::size_t start = 0;
  while (start < text.size()) {
    std::size_t end = text.find('\n', start);
    if (end == std::string_view::npos) {
      end = text.size();
    }
    std::string_view line = text.substr(start, end - start);
    std::size_t cursor = 0;
    while (cursor < line.size() &&
           (line[cursor] == ' ' || line[cursor] == '\t')) {
      ++cursor;
    }
    LocRow row;
    if (line.substr(cursor).starts_with("{0x")) {
      ++cursor; // '{'
      if (ParseHex8(line, cursor, row.token) && cursor < line.size() &&
          line[cursor] == 'u') {
        ++cursor;
        if (cursor + 1 < line.size() && line[cursor] == ',' &&
            line[cursor + 1] == ' ') {
          cursor += 2;
          if (ParseHex8(line, cursor, row.internal_hash) &&
              cursor < line.size() && line[cursor] == 'u') {
            ++cursor;
            if (cursor + 1 < line.size() && line[cursor] == ',' &&
                line[cursor + 1] == ' ') {
              cursor += 2;
              std::uint32_t kind = 0;
              std::size_t digits = 0;
              while (cursor < line.size() && line[cursor] >= '0' &&
                     line[cursor] <= '9') {
                kind =
                    kind * 10 + static_cast<std::uint32_t>(line[cursor] - '0');
                ++cursor;
                ++digits;
              }
              if (digits > 0 && cursor < line.size() && line[cursor] == 'u') {
                ++cursor;
                if (cursor < line.size() && line[cursor] == '}') {
                  row.kind = static_cast<std::uint8_t>(kind);
                  rows.push_back(row);
                }
              }
            }
          }
        }
      }
    }
    if (end == text.size()) {
      break;
    }
    start = end + 1;
  }
  return rows;
}

bool RowLess(const LocRow &lhs, const LocRow &rhs) {
  if (lhs.kind != rhs.kind) {
    return lhs.kind < rhs.kind;
  }
  if (lhs.internal_hash != rhs.internal_hash) {
    return lhs.internal_hash < rhs.internal_hash;
  }
  if (lhs.token != rhs.token) {
    return lhs.token < rhs.token;
  }
  return false;
}

std::string RowText(const LocRow &row) {
  char buffer[64];
  std::snprintf(buffer, sizeof(buffer), "{0x%08x, 0x%08x, %u}", row.token,
                row.internal_hash, static_cast<unsigned>(row.kind));
  return buffer;
}

} // namespace

const char *ToString(LocKind kind) noexcept {
  switch (kind) {
  case LocKind::Name:
    return "Name";
  case LocKind::Description:
    return "Description";
  case LocKind::Icon:
    return "Icon";
  }
  return "Name";
}

LocTable BuildLocTable(const DumpIR &ir, const VpkSnapshot *snapshot) {
  if (snapshot != nullptr && snapshot->source != "none" &&
      HasLocalizationText(snapshot->texts)) {
    return BuildFromSnapshot(*snapshot);
  }
  // Only the committed header rows carry the (token, internal, kind) triple the
  // SDK table needs; raw VPK token rows do not, and a partial rebuild would be
  // wrong instead of incomplete.
  const auto source = ir.meta.sources.find("loc");
  const std::string label =
      source == ir.meta.sources.end() ? "none" : source->second;
  if (label == "loc_header") {
    return BuildFromHeaderRows(ir);
  }
  LocTable table;
  table.source = "none";
  table.skips["loc_source_missing"] += 1;
  return table;
}

bool RenderLoc(const LocTable &table, std::string &out, std::string &error) {
  (void)error;
  out.clear();
  out += "// Auto-generated by tools/fenv-codegen (--emit loc). Do not edit.\n";
  out += "// Token index into the host localization table (host::loc::Find)\n";
  out +=
      "// plus icon-path hashes resolved host-side via host::loc::FindIcon.\n";
  out += "// SDK side only ever handles hashes; icon paths stay host-only.\n";
  out += "// CRT-free: <array>/<cstdint> only beside domain_ids.\n";
  out += "#pragma once\n";
  out += "\n";
  out += "#include <array>\n";
  out += "#include <cstdint>\n";
  out += "\n";
  out += "#include \"dota/generated/domain_ids.gen.hpp\"\n";
  out += "\n";
  out += "namespace dota::loc {\n";
  out += "\n";
  out += "// FNV-1a 32 of the full localization token string, e.g.\n";
  out += "// Hash(\"DOTA_Tooltip_Ability_item_blink\"). 0 = no entry.\n";
  out += "using TokenId = uint32_t;\n";
  out += "\n";
  out += "enum class Kind : uint8_t {\n";
  out += "    Name = 0,\n";
  out += "    Description = 1,\n";
  out += "    Icon = 2,\n";
  out += "};\n";
  out += "\n";
  out += "struct Entry {\n";
  out += "    TokenId token;  // loc token hash (Name/Description)\n";
  out += "                    // or icon-path hash (Icon)\n";
  out += "    uint32_t internal_hash;  // Hash(\"item_blink\") etc.\n";
  out += "    uint8_t kind;\n";
  out += "};\n";
  out += "\n";
  const std::string declaration = "inline constexpr std::array<Entry, " +
                                  std::to_string(table.rows.size()) +
                                  "> kEntries = {";
  if (table.rows.empty()) {
    out += declaration;
    out += "};\n";
  } else {
    out += declaration;
    out += "\n";
    out += "{\n";
    for (const LocRow &row : table.rows) {
      out += "    {";
      char buffer[48];
      std::snprintf(buffer, sizeof(buffer), "0x%08xu, 0x%08xu, %uu},",
                    row.token, row.internal_hash,
                    static_cast<unsigned>(row.kind));
      out += buffer;
      out += "\n";
    }
    out += "}};\n";
  }
  out += "\n";
  out += "constexpr TokenId FindByKind(Kind kind, uint32_t internal_hash) "
         "noexcept {\n";
  out += "    const uint64_t want = (static_cast<uint64_t>(kind) << 32u) |\n";
  out += "                            static_cast<uint64_t>(internal_hash);\n";
  out += "    size_t lo = 0;\n";
  out += "    size_t hi = kEntries.size();\n";
  out += "    while (lo < hi) {\n";
  out += "        const size_t mid = lo + (hi - lo) / 2;\n";
  out += "        const uint64_t cur =\n";
  out += "            (static_cast<uint64_t>(kEntries[mid].kind) << 32u) |\n";
  out += "            static_cast<uint64_t>(kEntries[mid].internal_hash);\n";
  out += "        if (cur < want) {\n";
  out += "            lo = mid + 1;\n";
  out += "        } else if (want < cur) {\n";
  out += "            hi = mid;\n";
  out += "        } else {\n";
  out += "            return kEntries[mid].token;\n";
  out += "        }\n";
  out += "    }\n";
  out += "    return 0u;\n";
  out += "}\n";
  out += "\n";
  out += "constexpr uint32_t IconPathHash(ItemId id) noexcept {\n";
  out += "    return FindByKind(Kind::Icon, static_cast<uint32_t>(id));\n";
  out += "}\n";
  out += "\n";
  out += "constexpr uint32_t IconPathHash(HeroId id) noexcept {\n";
  out += "    return FindByKind(Kind::Icon, static_cast<uint32_t>(id));\n";
  out += "}\n";
  out += "\n";
  out += "constexpr uint32_t IconPathHash(AbilityId id) noexcept {\n";
  out += "    return FindByKind(Kind::Icon, static_cast<uint32_t>(id));\n";
  out += "}\n";
  out += "\n";
  out += "}  // namespace dota::loc\n";
  return true;
}

bool WriteLocArtifact(const LocTable &table,
                      const std::filesystem::path &out_dir,
                      std::size_t &bytes_written, std::string &error) {
  std::string text;
  if (!RenderLoc(table, text, error)) {
    return false;
  }
  if (!WriteFileBytes(out_dir / "loc_tokens.gen.hpp", text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

LocParity CheckCommittedLocParity(const LocTable &table,
                                  const std::filesystem::path &committed_dir) {
  LocParity parity;
  const std::filesystem::path path = committed_dir / "loc_tokens.gen.hpp";
  std::string committed;
  std::string error;
  if (!ReadTextFileUtf8(path, committed, error)) {
    parity.reason = "cannot read " + PathForLog(path);
    return parity;
  }
  committed = NormalizeNewlines(committed);

  std::vector<LocRow> expected = ParseCommittedRows(committed);
  std::vector<LocRow> actual = table.rows;
  std::stable_sort(expected.begin(), expected.end(), RowLess);
  std::stable_sort(actual.begin(), actual.end(), RowLess);
  parity.committed_rows = expected.size();
  parity.emitted_rows = actual.size();

  std::size_t i = 0;
  std::size_t j = 0;
  while (i < expected.size() && j < actual.size()) {
    if (!RowLess(expected[i], actual[j]) && !RowLess(actual[j], expected[i])) {
      ++parity.compared_rows;
      ++parity.matched_rows;
      ++i;
      ++j;
      continue;
    }
    if (RowLess(expected[i], actual[j])) {
      ++parity.missing_rows;
      if (parity.mismatches.size() < 8) {
        parity.mismatches.push_back("missing " + RowText(expected[i]));
      }
      ++i;
    } else {
      ++parity.extra_rows;
      if (parity.mismatches.size() < 8) {
        parity.mismatches.push_back("extra " + RowText(actual[j]));
      }
      ++j;
    }
  }
  for (; i < expected.size(); ++i) {
    ++parity.missing_rows;
    if (parity.mismatches.size() < 8) {
      parity.mismatches.push_back("missing " + RowText(expected[i]));
    }
  }
  for (; j < actual.size(); ++j) {
    ++parity.extra_rows;
    if (parity.mismatches.size() < 8) {
      parity.mismatches.push_back("extra " + RowText(actual[j]));
    }
  }

  std::string emitted;
  if (!RenderLoc(table, emitted, error)) {
    parity.reason = error;
    return parity;
  }
  emitted = NormalizeNewlines(emitted);
  const std::vector<std::string> expected_lines = CodeLines(committed);
  const std::vector<std::string> actual_lines = CodeLines(emitted);
  parity.compared_lines = expected_lines.size();
  if (expected_lines.size() != actual_lines.size()) {
    parity.mismatches.push_back(
        "line count: committed " + std::to_string(expected_lines.size()) +
        " vs emitted " + std::to_string(actual_lines.size()));
  }
  const std::size_t shared =
      std::min(expected_lines.size(), actual_lines.size());
  for (std::size_t line = 0; line < shared; ++line) {
    if (expected_lines[line] == actual_lines[line]) {
      continue;
    }
    parity.mismatched_lines += 1;
    if (parity.mismatches.size() < 8) {
      parity.mismatches.push_back("line " + std::to_string(line + 1) +
                                  ": committed `" + expected_lines[line] +
                                  "` vs emitted `" + actual_lines[line] + "`");
    }
  }
  parity.mismatched_lines += expected_lines.size() - shared;
  parity.available = true;
  return parity;
}

} // namespace fentanyl::codegen
