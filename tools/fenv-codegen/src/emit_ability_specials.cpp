// `--emit ability-specials` / `--emit special-kinds`.
//
// Port of tools/gen_domain_sdk.py:write_ability_specials_header and
// :write_special_kinds_header. See emit_ability_specials.hpp for the contract.
//
// Deliberate, documented deviations from the reference (none reachable on the
// current game data, both keep the artifact compilable):
//   * a numeric token that parses to a non-finite double is counted as a
//     dynamic value instead of being printed as `inff` / `nanf` (the reference
//     would emit the Python `repr()` spelling, which is not a C++ literal);
//   * an `AbilityValues` block nested more than once under the same ability
//     name resolves by sorted key order rather than KV insertion order (the
//     reference's dict keeps the last assignment; both agree on the current
//     scripts, which carry no duplicate ability names).

#include "fentanyl/codegen/emit_ability_specials.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <cstdlib>
#include <memory>
#include <string>
#include <utility>

#include "canonical_tables.hpp"
#include "fentanyl/codegen/kv.hpp"
#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"

namespace fentanyl::codegen {
namespace {

// ---------------------------------------------------------------------------
// Number text
// ---------------------------------------------------------------------------

constexpr std::string_view kHexDigits = "0123456789ABCDEF";

std::string Hex8(std::uint32_t value) {
  std::string text(8, '0');
  for (int i = 7; i >= 0; --i) {
    text[static_cast<std::size_t>(i)] = kHexDigits[value & 0xFu];
    value >>= 4;
  }
  return text;
}

bool IsDigit(char c) { return c >= '0' && c <= '9'; }

// `^[-+]?(?:\d+\.?\d*|\.\d+)(?:[eE][-+]?\d+)?$` - the reference's
// _ABILITY_VALUE_NUM_RE. Returns the parsed double.
bool ParseAbilityNumber(std::string_view text, double &out) {
  std::size_t i = 0;
  const std::size_t n = text.size();
  if (i < n && (text[i] == '+' || text[i] == '-')) {
    ++i;
  }
  std::size_t int_digits = 0;
  while (i < n && IsDigit(text[i])) {
    ++i;
    ++int_digits;
  }
  std::size_t frac_digits = 0;
  if (i < n && text[i] == '.') {
    ++i;
    while (i < n && IsDigit(text[i])) {
      ++i;
      ++frac_digits;
    }
  }
  if (int_digits == 0 && frac_digits == 0) {
    return false;
  }
  if (i < n && (text[i] == 'e' || text[i] == 'E')) {
    ++i;
    if (i < n && (text[i] == '+' || text[i] == '-')) {
      ++i;
    }
    std::size_t exp_digits = 0;
    while (i < n && IsDigit(text[i])) {
      ++i;
      ++exp_digits;
    }
    if (exp_digits == 0) {
      return false;
    }
  }
  if (i != n) {
    return false;
  }
  const std::string owned(text);
  char *end = nullptr;
  const double value = std::strtod(owned.c_str(), &end);
  if (end == nullptr || *end != '\0' || !std::isfinite(value)) {
    return false;
  }
  out = value;
  return true;
}

// `^([+\-=xX*])?([-+]?(?:\d+\.?\d*|\.\d+)(?:[eE][-+]?\d+)?)(%)?$` - the
// reference's _ABILITY_VALUE_DELTA_RE.
struct AbilityDelta {
  char op = '\0'; // 0 = additive, else one of + - = x * with `%` independent
  double value = 0.0;
  bool percent = false;
};

bool ParseAbilityDelta(std::string_view text, AbilityDelta &out) {
  std::size_t i = 0;
  const std::size_t n = text.size();
  AbilityDelta delta;
  if (i < n) {
    const char c = text[i];
    if (c == '+' || c == '-' || c == '=' || c == 'x' || c == 'X' || c == '*') {
      delta.op = c;
      ++i;
    }
  }
  std::string_view number = text.substr(i);
  if (!number.empty() && number.back() == '%') {
    delta.percent = true;
    number.remove_suffix(1);
  }
  if (!ParseAbilityNumber(number, delta.value)) {
    return false;
  }
  out = delta;
  return true;
}

// Python `str.split()` over the tokens of one AbilityValues scalar.
std::vector<std::string> AbilityValueTokens(std::string_view raw) {
  std::string normalized(raw);
  for (char &c : normalized) {
    if (c == ',') {
      c = ' ';
    }
  }
  std::vector<std::string> tokens;
  std::string part;
  const auto flush = [&tokens, &part]() {
    if (!part.empty()) {
      tokens.push_back(std::move(part));
      part.clear();
    }
  };
  for (const char c : normalized) {
    if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\f' ||
        c == '\v') {
      flush();
    } else {
      part.push_back(c);
    }
  }
  flush();
  return tokens;
}

// `_ability_value_base`: false for a runtime expression.
bool ParseAbilityBase(std::string_view raw, std::vector<double> &out) {
  out.clear();
  for (const std::string &token : AbilityValueTokens(raw)) {
    const std::string_view core = token.size() > 1 && token.front() == '='
                                      ? std::string_view(token).substr(1)
                                      : std::string_view(token);
    double value = 0.0;
    if (!ParseAbilityNumber(core, value)) {
      return false;
    }
    out.push_back(value);
  }
  return true;
}

// `_ability_value_deltas`: additive offsets against the base run. false means
// the run is not statically evaluable.
bool ParseAbilityDeltas(std::string_view raw, const std::vector<double> &base,
                        std::vector<double> &out) {
  out.clear();
  const std::vector<std::string> tokens = AbilityValueTokens(raw);
  for (std::size_t i = 0; i < tokens.size(); ++i) {
    AbilityDelta delta;
    if (!ParseAbilityDelta(tokens[i], delta)) {
      return false;
    }
    const char op = delta.op;
    const double base_at =
        base.empty() ? 0.0 : base[i < base.size() ? i : base.size() - 1];
    if (delta.percent) {
      const double amount = base_at * (std::fabs(delta.value) / 100.0);
      out.push_back(op == '-' ? -amount : amount);
    } else if (op == '=') {
      out.push_back(delta.value - base_at);
    } else if (op == 'x' || op == 'X' || op == '*') {
      out.push_back(base_at * delta.value - base_at);
    } else if (op == '-') {
      out.push_back(-delta.value);
    } else {
      out.push_back(delta.value);
    }
  }
  return true;
}

// Python truthiness of a KV entry (`node.get("dynamic_value")`).
bool KvEntryTruthy(const KvEntry &entry) {
  return entry.IsBlock() ? !entry.child->items.empty() : !entry.value.empty();
}

// ---------------------------------------------------------------------------
// VPK AbilityValues discovery
// ---------------------------------------------------------------------------

void CollectAbilityBlocks(const KvBlock &block,
                          std::map<std::string, const KvBlock *> &out) {
  // Reference `_collect_ability_blocks`: a block that carries AbilityBehavior /
  // AbilityValues / AbilitySpecial / ItemCost is an ability root; everything
  // else is a container to recurse into. `npc_dota_hero_*` roots always recurse
  // so their nested ability blocks surface.
  for (const auto &[key, entry] : block.items) {
    if (!entry.IsBlock()) {
      continue;
    }
    const KvBlock &child = *entry.child;
    const bool hero_root = key.rfind("npc_dota_hero_", 0) == 0;
    const bool ability_root = !hero_root && key != "Version" &&
                              key != "ability_base" &&
                              (child.Find("AbilityBehavior") != nullptr ||
                               child.Find("AbilityValues") != nullptr ||
                               child.Find("AbilitySpecial") != nullptr ||
                               child.Find("ItemCost") != nullptr);
    if (ability_root) {
      out[key] = &child;
    } else {
      CollectAbilityBlocks(child, out);
    }
  }
}

bool HasHeroScriptPrefix(std::string_view path) {
  constexpr std::string_view kPrefix = "scripts/npc/heroes/";
  return path.rfind(kPrefix, 0) == 0 && path.size() > 4 &&
         path.substr(path.size() - 4) == ".txt";
}

} // namespace

// ---------------------------------------------------------------------------
// Python repr() of a double
// ---------------------------------------------------------------------------

std::string PythonFloatRepr(double value) {
  if (std::isnan(value)) {
    return "nan";
  }
  if (std::isinf(value)) {
    return value < 0 ? "-inf" : "inf";
  }
  if (value == 0.0) {
    return std::signbit(value) ? "-0.0" : "0.0";
  }
  std::array<char, 64> buffer{};
  const auto converted =
      std::to_chars(buffer.data(), buffer.data() + buffer.size(), value,
                    std::chars_format::scientific);
  if (converted.ec != std::errc()) {
    return "0.0";
  }
  const std::string_view text(
      buffer.data(), static_cast<std::size_t>(converted.ptr - buffer.data()));
  std::string_view rest = text;
  const bool negative = !rest.empty() && rest.front() == '-';
  if (negative) {
    rest.remove_prefix(1);
  }
  const std::size_t exp_at = rest.find('e');
  if (exp_at == std::string_view::npos) {
    return std::string(text);
  }
  std::string digits;
  for (const char c : rest.substr(0, exp_at)) {
    if (c != '.') {
      digits.push_back(c);
    }
  }
  const int exponent = std::atoi(std::string(rest.substr(exp_at + 1)).c_str());
  // CPython keeps 17 significant digits for the shortest repr; strip the
  // trailing zeros ryu never emits but guard anyway.
  while (digits.size() > 1 && digits.back() == '0') {
    digits.pop_back();
  }
  const int decpt = exponent + 1;
  const int ndigits = static_cast<int>(digits.size());
  std::string body;
  if (decpt > -4 && decpt <= 16) {
    if (decpt <= 0) {
      body = "0.";
      body.append(static_cast<std::size_t>(-decpt), '0');
      body += digits;
    } else if (decpt >= ndigits) {
      body = digits;
      body.append(static_cast<std::size_t>(decpt - ndigits), '0');
      body += ".0";
    } else {
      body = digits.substr(0, static_cast<std::size_t>(decpt));
      body += '.';
      body += digits.substr(static_cast<std::size_t>(decpt));
    }
  } else {
    body.push_back(digits[0]);
    if (ndigits > 1) {
      body += '.';
      body += digits.substr(1);
    }
    const int exp_text = decpt - 1;
    body += 'e';
    body += exp_text < 0 ? '-' : '+';
    const int magnitude = exp_text < 0 ? -exp_text : exp_text;
    const std::string digits_text = std::to_string(magnitude);
    if (digits_text.size() < 2) {
      body += '0';
    }
    body += digits_text;
  }
  return negative ? "-" + body : body;
}

std::string CppFloatLiteral(double value) {
  const std::string text = PythonFloatRepr(value);
  if (text.find('e') != std::string::npos ||
      text.find('E') != std::string::npos) {
    return text + "f";
  }
  if (text.find('.') == std::string::npos) {
    return text + ".0f";
  }
  return text + "f";
}

// ---------------------------------------------------------------------------
// AbilitySpecialTables
// ---------------------------------------------------------------------------

AbilitySpecialTables BuildAbilitySpecialTables(const VpkSnapshot &snapshot) {
  AbilitySpecialTables tables;
  tables.source = snapshot.source;

  // Every parsed document must outlive the block pointers below.
  std::vector<std::unique_ptr<KvBlock>> roots;
  const auto parse = [&roots](const std::string &text) -> const KvBlock * {
    roots.push_back(std::make_unique<KvBlock>(ParseKeyValues(text)));
    return roots.back().get();
  };

  std::map<std::string, const KvBlock *> items_blocks;
  std::map<std::string, const KvBlock *> ability_blocks;

  const auto text_of =
      [&snapshot](std::string_view path) -> const std::string * {
    const auto it = snapshot.texts.find(std::string(path));
    return it == snapshot.texts.end() ? nullptr : &it->second;
  };

  if (const std::string *text = text_of("scripts/npc/items.txt")) {
    CollectAbilityBlocks(*parse(*text), items_blocks);
  } else {
    tables.skips["ability_specials_items_missing"] += 1;
  }
  if (const std::string *text = text_of("scripts/npc/npc_abilities.txt")) {
    CollectAbilityBlocks(*parse(*text), ability_blocks);
  } else {
    tables.skips["ability_specials_abilities_missing"] += 1;
  }
  // Per-hero files win over the monolithic npc_heroes.txt, exactly like the
  // reference (`sorted(entries)` for the split files, then `setdefault`).
  for (const auto &[path, text] : snapshot.texts) {
    if (HasHeroScriptPrefix(path)) {
      CollectAbilityBlocks(*parse(text), ability_blocks);
    }
  }
  if (const std::string *text = text_of("scripts/npc/npc_heroes.txt")) {
    CollectAbilityBlocks(*parse(*text), ability_blocks);
  }

  // AbilityValues blocks: items first, then abilities (reference `setdefault`,
  // so the first document wins on a duplicate name).
  std::map<std::string, const KvBlock *> ability_values;
  for (const auto &[name, block] : items_blocks) {
    ability_values.emplace(name, block);
  }
  for (const auto &[name, block] : ability_blocks) {
    ability_values.emplace(name, block);
  }

  struct Run {
    std::uint32_t hash = 0;
    std::vector<double> values;
  };
  struct Row {
    std::uint32_t ability_hash = 0;
    std::uint32_t key_hash = 0;
    std::uint32_t talent_hash = 0;
    std::vector<double> base;
    std::vector<double> talent;
    std::vector<double> scepter;
    std::vector<double> shard;
  };
  std::vector<Row> rows;

  for (const auto &[av_name, av_block] : ability_values) {
    const KvBlock *values_block = av_block->FindBlock("AbilityValues");
    if (values_block == nullptr) {
      continue;
    }
    ++tables.abilities;
    const std::uint32_t ability_hash = Fnv1a32(av_name);
    for (const auto &[key_name, node] : values_block->items) {
      std::vector<double> base;
      std::map<std::string, Run> deltas;
      if (node.IsBlock()) {
        const KvBlock &block = *node.child;
        const KvEntry *dynamic = block.Find("dynamic_value");
        if (dynamic != nullptr && KvEntryTruthy(*dynamic)) {
          ++tables.skipped_dynamic;
          continue;
        }
        if (const KvEntry *value = block.Find("value")) {
          if (value->IsBlock() || !ParseAbilityBase(value->value, base)) {
            ++tables.skipped_dynamic;
            continue;
          }
        }
      } else {
        if (!ParseAbilityBase(node.value, base)) {
          ++tables.skipped_dynamic;
          continue;
        }
      }

      bool ambiguous = false;
      if (node.IsBlock()) {
        for (const auto &[delta_key, delta_node] : node.child->items) {
          if (delta_key.rfind("special_bonus_", 0) != 0) {
            continue;
          }
          if (delta_node.IsBlock()) {
            continue;
          }
          std::string category;
          if (delta_key == "special_bonus_scepter") {
            category = "scepter";
          } else if (delta_key == "special_bonus_shard") {
            category = "shard";
          } else if (delta_key.rfind("special_bonus_facet_", 0) == 0) {
            // Facet-gated delta: owner facet state is not modeled here, so the
            // base run stays alone (reference behaviour).
            continue;
          } else {
            category = "talent";
          }
          if (deltas.find(category) != deltas.end()) {
            ambiguous = true;
            break;
          }
          Run run;
          run.hash = Fnv1a32(delta_key);
          if (!ParseAbilityDeltas(delta_node.value, base, run.values)) {
            ambiguous = true;
            break;
          }
          deltas.emplace(category, std::move(run));
        }
      }
      if (ambiguous) {
        ++tables.skipped_ambiguous;
        continue;
      }
      if (base.empty() && deltas.empty()) {
        continue;
      }
      Row row;
      row.ability_hash = ability_hash;
      row.key_hash = Fnv1a32(key_name);
      if (const auto it = deltas.find("talent"); it != deltas.end()) {
        row.talent_hash = it->second.hash;
        row.talent = std::move(it->second.values);
      }
      if (const auto it = deltas.find("scepter"); it != deltas.end()) {
        row.scepter = std::move(it->second.values);
      }
      if (const auto it = deltas.find("shard"); it != deltas.end()) {
        row.shard = std::move(it->second.values);
      }
      if (!row.talent.empty()) {
        ++tables.talent_rows;
      }
      if (!row.scepter.empty()) {
        ++tables.scepter_rows;
      }
      if (!row.shard.empty()) {
        ++tables.shard_rows;
      }
      row.base = std::move(base);
      rows.push_back(std::move(row));
    }
  }

  std::stable_sort(rows.begin(), rows.end(), [](const Row &a, const Row &b) {
    if (a.ability_hash != b.ability_hash) {
      return a.ability_hash < b.ability_hash;
    }
    return a.key_hash < b.key_hash;
  });

  tables.rows.reserve(rows.size());
  for (const Row &row : rows) {
    AbilitySpecialTableRow out;
    out.ability_hash = row.ability_hash;
    out.key_hash = row.key_hash;
    out.talent_hash = row.talent_hash;
    const auto append = [&tables](const std::vector<double> &run) {
      AbilitySpecialPoolSpan span;
      if (run.empty()) {
        return span;
      }
      span.offset = static_cast<std::uint32_t>(tables.pool.size());
      span.count = static_cast<std::uint16_t>(run.size());
      tables.pool.insert(tables.pool.end(), run.begin(), run.end());
      return span;
    };
    out.base = append(row.base);
    out.talent = append(row.talent);
    out.scepter = append(row.scepter);
    out.shard = append(row.shard);
    tables.rows.push_back(out);
  }
  if (tables.rows.empty()) {
    tables.skips["ability_specials_empty"] += 1;
  }
  return tables;
}

bool RenderAbilitySpecialsArtifact(const AbilitySpecialTables &tables,
                                   std::string &out, std::string &error) {
  error.clear();
  out.clear();
  out += "#pragma once\n\n";
  out += "// Auto-generated by fenv-codegen --emit ability-specials (C++20, no "
         "Python).\n";
  out += "// Port of tools/gen_domain_sdk.py:write_ability_specials_header.\n";
  out += "// Rows are sorted by (ability_hash, key_hash); ability_hash is\n";
  out += "// Hash(Ability_GetName(handle)) and key_hash is the SpecialKey "
         "FNV-1a hash.\n";
  out += "// Each PoolSpan indexes kAbilitySpecialValuePool; count 0 = absent "
         "run.\n";
  out += "// sources: vdata=";
  out += tables.source;
  out += " abilities=";
  out += std::to_string(tables.abilities);
  out += " ledger: dynamic_skipped=";
  out += std::to_string(tables.skipped_dynamic);
  out += " ambiguous_skipped=";
  out += std::to_string(tables.skipped_ambiguous);
  out += "\n\n";
  out += "#include <cstddef>\n";
  out += "#include <cstdint>\n\n";
  out += "namespace dota::ability_specials {\n\n";
  out += "struct PoolSpan {\n";
  out += "    uint32_t offset;\n";
  out += "    uint16_t count;\n";
  out += "};\n\n";
  out += "struct AbilitySpecialRow {\n";
  out += "    uint32_t ability_hash;\n";
  out += "    uint32_t key_hash;\n";
  out += "    uint32_t talent_hash;  // 0 = no talent-gated delta\n";
  out += "    PoolSpan base;         // per-level base values\n";
  out += "    PoolSpan talent;       // additive talent delta (gated by "
         "talent_hash)\n";
  out += "    PoolSpan scepter;      // additive Aghanim's Scepter delta\n";
  out += "    PoolSpan shard;        // additive Aghanim's Shard delta\n";
  out += "};\n\n";
  out += "inline constexpr float kAbilitySpecialValuePool[] = {\n";
  for (std::size_t i = 0; i < tables.pool.size(); i += 8) {
    out += "    ";
    const std::size_t end = std::min(i + 8, tables.pool.size());
    for (std::size_t j = i; j < end; ++j) {
      if (j != i) {
        out += ", ";
      }
      out += CppFloatLiteral(tables.pool[j]);
    }
    out += ",\n";
  }
  out += "};\n\n";
  out += "inline constexpr AbilitySpecialRow kAbilitySpecialRows[] = {\n";
  for (const AbilitySpecialTableRow &row : tables.rows) {
    out += "    {0x";
    out += Hex8(row.ability_hash);
    out += "u, 0x";
    out += Hex8(row.key_hash);
    out += "u, 0x";
    out += Hex8(row.talent_hash);
    out += "u, {";
    out += std::to_string(row.base.offset);
    out += "u, ";
    out += std::to_string(row.base.count);
    out += "u}, {";
    out += std::to_string(row.talent.offset);
    out += "u, ";
    out += std::to_string(row.talent.count);
    out += "u}, {";
    out += std::to_string(row.scepter.offset);
    out += "u, ";
    out += std::to_string(row.scepter.count);
    out += "u}, {";
    out += std::to_string(row.shard.offset);
    out += "u, ";
    out += std::to_string(row.shard.count);
    out += "u}},\n";
  }
  out += "};\n\n";
  out += "inline constexpr size_t kAbilitySpecialRowCount =\n";
  out +=
      "    sizeof(kAbilitySpecialRows) / sizeof(kAbilitySpecialRows[0]);\n\n";
  out += "inline constexpr const AbilitySpecialRow *FindAbilitySpecial(\n";
  out += "    uint32_t ability_hash, uint32_t key_hash) noexcept {\n";
  out += "    size_t lo = 0;\n";
  out += "    size_t hi = kAbilitySpecialRowCount;\n";
  out += "    while (lo < hi) {\n";
  out += "        size_t mid = lo + ((hi - lo) >> 1);\n";
  out += "        const AbilitySpecialRow &row = kAbilitySpecialRows[mid];\n";
  out += "        if (row.ability_hash < ability_hash ||\n";
  out += "            (row.ability_hash == ability_hash && row.key_hash < "
         "key_hash)) {\n";
  out += "            lo = mid + 1;\n";
  out += "        } else if (row.ability_hash == ability_hash &&\n";
  out += "                   row.key_hash == key_hash) {\n";
  out += "            return &row;\n";
  out += "        } else {\n";
  out += "            hi = mid;\n";
  out += "        }\n";
  out += "    }\n";
  out += "    return nullptr;\n";
  out += "}\n\n";
  out += "} // namespace dota::ability_specials\n";
  return true;
}

bool WriteAbilitySpecialsArtifact(const AbilitySpecialTables &tables,
                                  const fs::path &out_dir,
                                  std::size_t &bytes_written,
                                  std::string &error) {
  std::string text;
  if (!RenderAbilitySpecialsArtifact(tables, text, error)) {
    return false;
  }
  const fs::path path = out_dir / "ability_specials.gen.hpp";
  if (!WriteFileBytes(path, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

// ---------------------------------------------------------------------------
// special-kinds
// ---------------------------------------------------------------------------

std::size_t ParseSpecialKindPins(std::string_view text,
                                 std::map<std::uint32_t, std::string> &out) {
  out.clear();
  std::size_t at = 0;
  while ((at = text.find("{0x", at)) != std::string_view::npos) {
    std::size_t cursor = at + 3;
    std::uint32_t hash = 0;
    std::size_t digits = 0;
    while (cursor < text.size() && digits < 8) {
      const char c = text[cursor];
      std::uint32_t nibble = 0;
      if (c >= '0' && c <= '9') {
        nibble = static_cast<std::uint32_t>(c - '0');
      } else if (c >= 'a' && c <= 'f') {
        nibble = static_cast<std::uint32_t>(c - 'a' + 10);
      } else if (c >= 'A' && c <= 'F') {
        nibble = static_cast<std::uint32_t>(c - 'A' + 10);
      } else {
        break;
      }
      hash = (hash << 4) | nibble;
      ++cursor;
      ++digits;
    }
    if (digits != 8) {
      at += 3;
      continue;
    }
    if (cursor >= text.size() || text[cursor] != 'u') {
      at += 3;
      continue;
    }
    ++cursor;
    if (cursor >= text.size() || text[cursor] != ',') {
      at += 3;
      continue;
    }
    ++cursor;
    while (cursor < text.size() &&
           (text[cursor] == ' ' || text[cursor] == '\t')) {
      ++cursor;
    }
    constexpr std::string_view kKindPrefix = "SpecialValueKind::";
    if (text.substr(cursor, kKindPrefix.size()) != kKindPrefix) {
      at += 3;
      continue;
    }
    cursor += kKindPrefix.size();
    std::string kind;
    while (cursor < text.size()) {
      const char c = text[cursor];
      if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
            (c >= '0' && c <= '9') || c == '_')) {
        break;
      }
      kind.push_back(c);
      ++cursor;
    }
    if (cursor < text.size() && text[cursor] == '}' && !kind.empty()) {
      out.emplace(hash, kind);
      at = cursor;
    } else {
      at += 3;
    }
  }
  return out.size();
}

namespace {

const char *KindMemberForType(std::string_view type) {
  if (type == "float") {
    return "Float";
  }
  if (type == "bool") {
    return "Bool";
  }
  if (type == "Duration") {
    return "Duration";
  }
  if (type == "Distance") {
    return "Distance";
  }
  if (type == "Damage") {
    return "Damage";
  }
  if (type == "Mana") {
    return "Mana";
  }
  if (type == "Health") {
    return "Health";
  }
  return nullptr;
}

bool IsKnownKindMember(std::string_view kind) {
  return kind == "Float" || kind == "Bool" || kind == "Duration" ||
         kind == "Distance" || kind == "Damage" || kind == "Mana" ||
         kind == "Health";
}

} // namespace

std::vector<SpecialKindTableRow>
BuildSpecialKindRows(const DomainTables &tables,
                     const std::map<std::uint32_t, std::string> &prev) {
  std::map<std::uint32_t, std::string> by_hash;
  for (const DomainRow &row : tables.special_keys.rows) {
    if (by_hash.find(row.hash) != by_hash.end()) {
      continue;
    }
    std::string kind;
    if (const char *pinned = CanonicalSpecialTypeFor(row.name);
        pinned != nullptr) {
      if (const char *member = KindMemberForType(pinned); member != nullptr) {
        kind = member;
      }
    }
    if (kind.empty()) {
      const auto it = prev.find(row.hash);
      if (it != prev.end() && IsKnownKindMember(it->second)) {
        kind = it->second;
      }
    }
    if (kind.empty()) {
      if (const char *member = KindMemberForType(InferSpecialTypeFor(row.name));
          member != nullptr) {
        kind = member;
      }
    }
    if (kind.empty()) {
      kind = "Float";
    }
    by_hash.emplace(row.hash, std::move(kind));
  }
  std::vector<SpecialKindTableRow> rows;
  rows.reserve(by_hash.size());
  for (const auto &[hash, kind] : by_hash) {
    rows.push_back({hash, kind});
  }
  return rows;
}

bool RenderSpecialKindsArtifact(const std::vector<SpecialKindTableRow> &rows,
                                std::string &out, std::string &error) {
  error.clear();
  out.clear();
  out += "#pragma once\n\n";
  out += "// Auto-generated by fenv-codegen --emit special-kinds (C++20, no "
         "Python).\n";
  out += "// Port of tools/gen_domain_sdk.py:write_special_kinds_header: "
         "SpecialKey\n";
  out += "// value-type table. Canonical pins first, then the previously "
         "generated\n";
  out += "// table, then the naming heuristic.\n\n";
  out += "#include \"dota/generated/domain_ids.gen.hpp\"\n";
  out += "#include \"dota/units.hpp\"\n";
  out += "#include <cstddef>\n";
  out += "#include <cstdint>\n\n";
  out += "namespace dota {\n\n";
  out += "enum class SpecialValueKind : uint8_t {\n";
  out += "    Float = 0,\n";
  out += "    Bool,\n";
  out += "    Duration,\n";
  out += "    Distance,\n";
  out += "    Damage,\n";
  out += "    Mana,\n";
  out += "    Health,\n";
  out += "};\n\n";
  out += "struct SpecialKindEntry {\n";
  out += "    uint32_t hash;\n";
  out += "    SpecialValueKind kind;\n";
  out += "};\n\n";
  out += "inline constexpr SpecialKindEntry kSpecialKinds[] = {\n";
  for (const SpecialKindTableRow &row : rows) {
    out += "    {0x";
    out += Hex8(row.hash);
    out += "u, SpecialValueKind::";
    out += row.kind;
    out += "},\n";
  }
  out += "};\n\n";
  out += "constexpr SpecialValueKind FindSpecialKind(uint32_t h) noexcept {\n";
  out += "    size_t lo = 0;\n";
  out += "    size_t hi = sizeof(kSpecialKinds) / sizeof(kSpecialKinds[0]);\n";
  out += "    while (lo < hi) {\n";
  out += "        size_t mid = lo + ((hi - lo) >> 1);\n";
  out += "        uint32_t k = kSpecialKinds[mid].hash;\n";
  out += "        if (k < h) lo = mid + 1;\n";
  out += "        else if (k > h) hi = mid;\n";
  out += "        else return kSpecialKinds[mid].kind;\n";
  out += "    }\n";
  out += "    return SpecialValueKind::Float;\n";
  out += "}\n\n";
  out += "template <SpecialValueKind K>\n";
  out += "struct SpecialKindType {};\n";
  out += "template <> struct SpecialKindType<SpecialValueKind::Float> { using "
         "Type = float; };\n";
  out += "template <> struct SpecialKindType<SpecialValueKind::Bool> { using "
         "Type = bool; };\n";
  out += "template <> struct SpecialKindType<SpecialValueKind::Duration> { "
         "using Type = Duration; };\n";
  out += "template <> struct SpecialKindType<SpecialValueKind::Distance> { "
         "using Type = Distance; };\n";
  out += "template <> struct SpecialKindType<SpecialValueKind::Damage> { using "
         "Type = Damage; };\n";
  out += "template <> struct SpecialKindType<SpecialValueKind::Mana> { using "
         "Type = Mana; };\n";
  out += "template <> struct SpecialKindType<SpecialValueKind::Health> { using "
         "Type = Health; };\n\n";
  out += "template <SpecialKey Key>\n";
  out +=
      "using SpecialType = typename "
      "SpecialKindType<FindSpecialKind(static_cast<uint32_t>(Key))>::Type;\n\n";
  out += "} // namespace dota\n";
  return true;
}

bool WriteSpecialKindsArtifact(const std::vector<SpecialKindTableRow> &rows,
                               const fs::path &out_dir,
                               std::size_t &bytes_written, std::string &error) {
  std::string text;
  if (!RenderSpecialKindsArtifact(rows, text, error)) {
    return false;
  }
  const fs::path path = out_dir / "special_kinds.gen.hpp";
  if (!WriteFileBytes(path, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

// ---------------------------------------------------------------------------
// Parity
// ---------------------------------------------------------------------------

namespace {

// Returns the text of one `inline constexpr ... [] = { ... };` table, from the
// needle through the closing `};` line.
std::string_view ExtractArrayBlock(std::string_view text,
                                   std::string_view needle) {
  const std::size_t at = text.find(needle);
  if (at == std::string_view::npos) {
    return {};
  }
  const std::size_t end = text.find("\n};", at);
  if (end == std::string_view::npos) {
    return {};
  }
  return text.substr(at, end + 3 - at);
}

std::vector<std::string_view> SplitLines(std::string_view text) {
  std::vector<std::string_view> lines;
  std::size_t start = 0;
  while (start <= text.size()) {
    std::size_t end = text.find('\n', start);
    if (end == std::string_view::npos) {
      end = text.size();
    }
    std::string_view line = text.substr(start, end - start);
    if (!line.empty() && line.back() == '\r') {
      line.remove_suffix(1);
    }
    lines.push_back(line);
    if (end == text.size()) {
      break;
    }
    start = end + 1;
  }
  return lines;
}

std::size_t CountPoolLiterals(std::string_view block) {
  const std::size_t open = block.find('{');
  const std::size_t close = block.rfind('}');
  if (open == std::string_view::npos || close == std::string_view::npos ||
      close <= open) {
    return 0;
  }
  std::size_t count = 0;
  std::size_t cursor = open + 1;
  while (cursor < close) {
    const std::size_t comma = block.find(',', cursor);
    const std::size_t end =
        comma == std::string_view::npos || comma > close ? close : comma;
    std::string_view token = block.substr(cursor, end - cursor);
    const std::size_t first = token.find_first_not_of(" \t\r\n");
    if (first != std::string_view::npos) {
      ++count;
    }
    if (end == close) {
      break;
    }
    cursor = end + 1;
  }
  return count;
}

bool ParseRowLine(std::string_view line, AbilitySpecialTableRow &row) {
  // Exact shape emitted by the reference (and by this tool):
  //   {0xAAAAAAAAu, 0xBBBBBBBBu, 0xCCCCCCCCu, {0u, 3u}, {0u, 0u}, {0u, 0u},
  //   {0u, 0u}},
  std::size_t at = 0;
  const auto expect = [&line, &at](std::string_view literal) {
    while (at < line.size() && (line[at] == ' ' || line[at] == '\t')) {
      ++at;
    }
    if (line.substr(at, literal.size()) != literal) {
      return false;
    }
    at += literal.size();
    return true;
  };
  const auto hex8 = [&line, &at](std::uint32_t &out) {
    out = 0;
    std::size_t digits = 0;
    while (at < line.size() && digits < 8) {
      const char c = line[at];
      std::uint32_t nibble = 0;
      if (c >= '0' && c <= '9') {
        nibble = static_cast<std::uint32_t>(c - '0');
      } else if (c >= 'a' && c <= 'f') {
        nibble = static_cast<std::uint32_t>(c - 'a' + 10);
      } else if (c >= 'A' && c <= 'F') {
        nibble = static_cast<std::uint32_t>(c - 'A' + 10);
      } else {
        return false;
      }
      out = (out << 4) | nibble;
      ++at;
      ++digits;
    }
    return digits == 8;
  };
  const auto decimal = [&line, &at](std::uint32_t &out) {
    out = 0;
    std::size_t digits = 0;
    while (at < line.size() && line[at] >= '0' && line[at] <= '9') {
      out = out * 10 + static_cast<std::uint32_t>(line[at] - '0');
      ++at;
      ++digits;
    }
    return digits != 0;
  };

  AbilitySpecialTableRow parsed;
  if (!expect("{0x") || !hex8(parsed.ability_hash) || !expect("u, 0x") ||
      !hex8(parsed.key_hash) || !expect("u, 0x") || !hex8(parsed.talent_hash)) {
    return false;
  }
  // `u, {` opens the base span; the remaining spans repeat the same shape
  // (`offset u, count u},`), so only the first one carries the leading `u, {`.
  const auto span = [&expect, &decimal](AbilitySpecialPoolSpan &out) {
    std::uint32_t offset = 0;
    std::uint32_t count = 0;
    if (!decimal(offset) || !expect("u, ") || !decimal(count) ||
        !expect("u}")) {
      return false;
    }
    out.offset = offset;
    out.count = static_cast<std::uint16_t>(count);
    return true;
  };
  if (!expect("u, {") || !span(parsed.base) || !expect(", {") ||
      !span(parsed.talent) || !expect(", {") || !span(parsed.scepter) ||
      !expect(", {") || !span(parsed.shard) || !expect("},")) {
    return false;
  }
  row = parsed;
  return true;
}

} // namespace
AbilitySpecialsParity
CheckCommittedAbilitySpecialsParity(const AbilitySpecialTables &tables,
                                    const fs::path &committed_dir) {
  AbilitySpecialsParity parity;
  std::string text;
  std::string error;
  const fs::path path = committed_dir / "ability_specials.gen.hpp";
  if (!PathIsFile(path)) {
    parity.reason = "committed ability_specials.gen.hpp is missing";
    return parity;
  }
  if (!ReadTextFileUtf8(path, text, error)) {
    parity.reason = "cannot read committed ability_specials.gen.hpp: " + error;
    return parity;
  }
  const std::string_view committed(text);
  const std::string_view committed_pool = ExtractArrayBlock(
      committed, "inline constexpr float kAbilitySpecialValuePool[] = {");
  const std::string_view committed_rows = ExtractArrayBlock(
      committed,
      "inline constexpr AbilitySpecialRow kAbilitySpecialRows[] = {");
  if (committed_pool.empty() || committed_rows.empty()) {
    parity.reason = "committed ability_specials.gen.hpp has no pool/row table";
    return parity;
  }

  parity.available = true;
  parity.committed_pool = CountPoolLiterals(committed_pool);
  parity.emitted_pool = tables.pool.size();
  for (const std::string_view line : SplitLines(committed_rows)) {
    AbilitySpecialTableRow row;
    if (ParseRowLine(line, row)) {
      ++parity.committed_rows;
      if (row.talent.count != 0) {
        ++parity.committed_talent_rows;
      }
      if (row.scepter.count != 0) {
        ++parity.committed_scepter_rows;
      }
      if (row.shard.count != 0) {
        ++parity.committed_shard_rows;
      }
    }
  }

  std::string rendered;
  if (!RenderAbilitySpecialsArtifact(tables, rendered, error)) {
    parity.reason = error;
    return parity;
  }
  const std::string_view emitted_pool = ExtractArrayBlock(
      rendered, "inline constexpr float kAbilitySpecialValuePool[] = {");
  const std::string_view emitted_rows = ExtractArrayBlock(
      rendered, "inline constexpr AbilitySpecialRow kAbilitySpecialRows[] = {");
  parity.emitted_rows = tables.rows.size();

  const auto compare = [&parity](std::string_view label, std::string_view a,
                                 std::string_view b) {
    const std::vector<std::string_view> left = SplitLines(a);
    const std::vector<std::string_view> right = SplitLines(b);
    const std::size_t limit = std::max(left.size(), right.size());
    for (std::size_t i = 0; i < limit; ++i) {
      ++parity.compared_lines;
      const std::string_view l = i < left.size() ? left[i] : std::string_view();
      const std::string_view r =
          i < right.size() ? right[i] : std::string_view();
      if (l == r) {
        continue;
      }
      if (parity.mismatched_lines < 16) {
        parity.mismatches.push_back(std::string(label) + " line " +
                                    std::to_string(i + 1) + ": committed `" +
                                    std::string(l) + "` vs emitted `" +
                                    std::string(r) + "`");
      }
      ++parity.mismatched_lines;
    }
  };
  compare("pool", committed_pool, emitted_pool);
  compare("rows", committed_rows, emitted_rows);

  if (parity.committed_rows > parity.emitted_rows) {
    parity.missing_rows = parity.committed_rows - parity.emitted_rows;
  } else {
    parity.extra_rows = parity.emitted_rows - parity.committed_rows;
  }
  return parity;
}

SpecialKindsParity
CheckCommittedSpecialKindsParity(const std::vector<SpecialKindTableRow> &rows,
                                 const fs::path &committed_dir) {
  SpecialKindsParity parity;
  std::string text;
  std::string error;
  const fs::path path = committed_dir / "special_kinds.gen.hpp";
  if (!PathIsFile(path)) {
    parity.reason = "committed special_kinds.gen.hpp is missing";
    return parity;
  }
  if (!ReadTextFileUtf8(path, text, error)) {
    parity.reason = "cannot read committed special_kinds.gen.hpp: " + error;
    return parity;
  }
  const std::string_view committed(text);
  const std::string_view committed_rows = ExtractArrayBlock(
      committed, "inline constexpr SpecialKindEntry kSpecialKinds[] = {");
  if (committed_rows.empty()) {
    parity.reason =
        "committed special_kinds.gen.hpp has no kSpecialKinds table";
    return parity;
  }
  std::map<std::uint32_t, std::string> pins;
  parity.committed_rows = ParseSpecialKindPins(committed_rows, pins);
  parity.emitted_rows = rows.size();
  for (const auto &[hash, kind] : pins) {
    ++parity.committed_kinds[kind];
  }

  std::map<std::uint32_t, std::string> emitted_pins;
  for (const SpecialKindTableRow &row : rows) {
    emitted_pins.emplace(row.hash, row.kind);
  }
  for (const auto &[hash, kind] : pins) {
    const auto it = emitted_pins.find(hash);
    if (it == emitted_pins.end()) {
      ++parity.missing;
      if (parity.mismatches.size() < 16) {
        parity.mismatches.push_back("missing 0x" + Hex8(hash) + " " + kind);
      }
      continue;
    }
    if (it->second == kind) {
      ++parity.matched;
    } else {
      ++parity.kind_mismatches;
      if (parity.mismatches.size() < 16) {
        parity.mismatches.push_back("0x" + Hex8(hash) + " committed " + kind +
                                    " vs emitted " + it->second);
      }
    }
  }
  for (const auto &[hash, kind] : emitted_pins) {
    if (pins.find(hash) == pins.end()) {
      ++parity.extra;
      if (parity.mismatches.size() < 16) {
        parity.mismatches.push_back("extra 0x" + Hex8(hash) + " " + kind);
      }
    }
  }

  std::string rendered;
  if (!RenderSpecialKindsArtifact(rows, rendered, error)) {
    parity.reason = error;
    return parity;
  }
  const std::string_view emitted_rows = ExtractArrayBlock(
      rendered, "inline constexpr SpecialKindEntry kSpecialKinds[] = {");
  const std::vector<std::string_view> left = SplitLines(committed_rows);
  const std::vector<std::string_view> right = SplitLines(emitted_rows);
  const std::size_t limit = std::max(left.size(), right.size());
  for (std::size_t i = 0; i < limit; ++i) {
    ++parity.compared_lines;
    const std::string_view l = i < left.size() ? left[i] : std::string_view();
    const std::string_view r = i < right.size() ? right[i] : std::string_view();
    if (l == r) {
      continue;
    }
    if (parity.mismatches.size() < 16) {
      parity.mismatches.push_back("array line " + std::to_string(i + 1) +
                                  ": committed `" + std::string(l) +
                                  "` vs emitted `" + std::string(r) + "`");
    }
    ++parity.mismatched_lines;
  }
  parity.available = true;
  return parity;
}

} // namespace fentanyl::codegen
