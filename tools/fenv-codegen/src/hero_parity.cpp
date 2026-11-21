// Structural parity for `--emit heroes|units-buildings` against the committed
// generated headers.
//
// Like class_parity.cpp this is a semantic contract, not a byte mirror:
//   * heroes: `generated/heroes/*.gen.hpp` is parsed inside
//     `namespace dota::heroes` only (the Tinker/ArcWarden shards also define
//     their canonical ability classes in `dota::abilities`, which the emitted
//     hero classes do not own). Compared per class: the `kHeroId` enumerator,
//     the hero -> ability getter rows (`abilities::CLS Method`), the hero
//     schema-field rows (`schema::FieldId::m_*`) and the rich-API row set
//     (kSpec/Ultimate/Talents/TalentAt/Facets/Facet/Role/Roles/Complexity plus
//     the hard-coded ArcWarden::ActiveClone);
//   * units-buildings: `units_buildings.gen.hpp`, split by namespace so a class
//     placed in `dota::buildings` instead of `dota::units` is a real mismatch.
//
// Formatting, ordering and the reference's alias rows are outside the contract.

#include "fentanyl/codegen/emit_domain.hpp"

#include <algorithm>
#include <cstddef>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "fentanyl/codegen/text_io.hpp"

namespace fentanyl::codegen {
namespace {

struct ParsedClass {
  std::string name;
  std::string base;
  std::string id;
  bool is_building = false;
  std::set<std::string> rows;
};

// Reads `<prefix>IDENT` at `at`, returning the identifier.
std::string ReadIdentAfter(std::string_view line, std::size_t at) {
  std::string out;
  while (at < line.size()) {
    const char c = line[at];
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
        (c >= '0' && c <= '9') || c == '_') {
      out.push_back(c);
      ++at;
      continue;
    }
    break;
  }
  return out;
}

// True only for a line whose first token is the class-body close. A plain
// substring test would also match `return {};` inside the body.
bool StartsClassClose(std::string_view line) {
  std::size_t at = 0;
  while (at < line.size() && (line[at] == ' ' || line[at] == '\t')) {
    ++at;
  }
  return line.substr(at, 2) == "};";
}

std::vector<std::string> ReadLines(const fs::path &path, std::string &error) {
  std::vector<std::string> lines;
  std::string text;
  if (!ReadTextFileUtf8(path, text, error)) {
    return lines;
  }
  const std::string normalized = NormalizeNewlines(text);
  std::size_t start = 0;
  while (start < normalized.size()) {
    std::size_t end = normalized.find('\n', start);
    if (end == std::string::npos) {
      end = normalized.size();
    }
    lines.emplace_back(normalized.substr(start, end - start));
    start = end + 1;
  }
  return lines;
}

// `class NAME : public BASE {` -> name/base.
bool ParseDeclaration(std::string_view line, ParsedClass &out) {
  std::size_t at = 0;
  if (line.rfind("class ", 0) == 0) {
    at = 6;
  } else if (line.rfind("struct ", 0) == 0) {
    at = 7;
  } else {
    return false;
  }
  const std::size_t colon = line.find(" : ", at);
  if (colon == std::string_view::npos) {
    return false;
  }
  out.name = std::string(line.substr(at, colon - at));
  std::size_t base_start = colon + 3;
  if (line.substr(base_start, 7) == "public ") {
    base_start += 7;
  }
  const std::size_t brace = line.find('{', base_start);
  if (brace == std::string_view::npos) {
    return false;
  }
  std::string_view base_text = line.substr(base_start, brace - base_start);
  while (!base_text.empty() &&
         (base_text.back() == ' ' || base_text.back() == '\t')) {
    base_text.remove_suffix(1);
  }
  out.base = std::string(base_text);
  return !out.name.empty() && !out.base.empty();
}

void CollectFields(std::string_view line, std::set<std::string> &rows) {
  constexpr std::string_view kNeedle = "schema::FieldId::";
  std::size_t at = 0;
  while ((at = line.find(kNeedle, at)) != std::string_view::npos) {
    const std::string ident = ReadIdentAfter(line, at + kNeedle.size());
    if (!ident.empty()) {
      rows.insert("field::" + ident);
    }
    at += kNeedle.size();
  }
}

std::string CollectKId(std::string_view line, std::string_view enum_name) {
  const std::size_t at = line.find("kId");
  if (at == std::string_view::npos) {
    return {};
  }
  const std::size_t enum_at = line.find(enum_name, at);
  if (enum_at == std::string_view::npos) {
    return {};
  }
  std::size_t cursor = enum_at + enum_name.size();
  if (line.substr(cursor, 2) != "::") {
    return {};
  }
  cursor += 2;
  return ReadIdentAfter(line, cursor);
}

std::string CollectHeroId(std::string_view line) {
  constexpr std::string_view kNeedle = "kHeroId";
  const std::size_t at = line.find(kNeedle);
  if (at == std::string_view::npos) {
    return {};
  }
  const std::size_t enum_at = line.find("HeroId::", at);
  if (enum_at == std::string_view::npos) {
    return {};
  }
  return ReadIdentAfter(line, enum_at + std::string_view("HeroId::").size());
}

std::string CollectClassId(std::string_view line) {
  constexpr std::string_view kNeedle = "kClassId";
  const std::size_t at = line.find(kNeedle);
  if (at == std::string_view::npos) {
    return {};
  }
  const std::size_t enum_at = line.find("UnitClassId::", at);
  if (enum_at == std::string_view::npos) {
    return {};
  }
  return ReadIdentAfter(line,
                        enum_at + std::string_view("UnitClassId::").size());
}

const char *const kRichRows[] = {
    "kSpec", "Ultimate", "Talents", "TalentAt",   "Facets",
    "Facet", "Role",     "Roles",   "Complexity", "ActiveClone"};

// Parses one hero shard inside `namespace dota::heroes`.
void ParseHeroShard(const fs::path &path, std::vector<ParsedClass> &out,
                    std::string &error) {
  const std::vector<std::string> lines = ReadLines(path, error);
  bool in_heroes = false;
  bool in_block = false;
  bool began_block = false;
  ParsedClass current;
  for (const std::string &raw : lines) {
    std::string_view line(raw);
    if (line.rfind("namespace ", 0) == 0) {
      in_heroes = line.find("dota::heroes") != std::string_view::npos;
      continue;
    }
    if (line.rfind("} // namespace", 0) == 0) {
      in_heroes = false;
      continue;
    }
    if (!in_heroes) {
      continue;
    }
    if (!in_block) {
      ParsedClass parsed;
      if (!ParseDeclaration(line, parsed) || parsed.base != "CHero") {
        continue;
      }
      in_block = true;
      began_block = true;
      current = std::move(parsed);
    }
    // Comment lines carry method names in prose (the rich-API block names
    // Ultimate/Talents/...), so they can never contribute rows.
    const std::size_t first = line.find_first_not_of(" \t");
    if (first != std::string_view::npos && line.substr(first, 2) == "//") {
      began_block = false;
      continue;
    }
    if (current.id.empty()) {
      current.id = CollectHeroId(line);
    }
    CollectFields(line, current.rows);
    // `abilities::CLS Method(...)` covers both the GetAbility<> getters and the
    // reference's alias rows (`MarchOfTheMachines` forwards to `March`).
    if (line.find("    abilities::") == 0) {
      const std::size_t begin = line.find("abilities::") + 11;
      const std::string cls = ReadIdentAfter(line, begin);
      std::size_t cursor = begin + cls.size();
      while (cursor < line.size() &&
             (line[cursor] == ' ' || line[cursor] == '\t')) {
        ++cursor;
      }
      const std::string method = ReadIdentAfter(line, cursor);
      if (!cls.empty() && !method.empty()) {
        current.rows.insert("ability::" + cls + "::" + method);
      }
    }
    for (const char *rich : kRichRows) {
      if (line.find(rich) != std::string_view::npos) {
        current.rows.insert(std::string("rich::") + rich);
      }
    }
    const bool closed = began_block ? line.find("};") != std::string_view::npos
                                    : StartsClassClose(line);
    began_block = false;
    if (closed) {
      out.push_back(std::move(current));
      current = ParsedClass();
      in_block = false;
    }
  }
}

void ParseUnitsBuildings(const fs::path &path, std::vector<ParsedClass> &out,
                         std::string &error) {
  const std::vector<std::string> lines = ReadLines(path, error);
  bool in_scope = false;
  bool building = false;
  bool in_block = false;
  ParsedClass current;
  for (const std::string &raw : lines) {
    const std::string_view line(raw);
    if (line.rfind("namespace ", 0) == 0) {
      in_scope = line.find("dota::units") != std::string_view::npos ||
                 line.find("dota::buildings") != std::string_view::npos;
      building = line.find("dota::buildings") != std::string_view::npos;
      continue;
    }
    if (line.rfind("} // namespace", 0) == 0) {
      in_scope = false;
      continue;
    }
    if (!in_scope) {
      continue;
    }
    if (!in_block) {
      ParsedClass parsed;
      if (!ParseDeclaration(line, parsed) || parsed.base != "CNPC") {
        continue;
      }
      in_block = true;
      current = std::move(parsed);
      current.is_building = building;
    }
    if (current.id.empty()) {
      current.id = CollectClassId(line);
    }
    CollectFields(line, current.rows);
    if (StartsClassClose(line)) {
      out.push_back(std::move(current));
      current = ParsedClass();
      in_block = false;
    }
  }
}

std::vector<fs::path> SortedShards(const fs::path &dir) {
  std::vector<fs::path> shards;
  if (!PathIsDirectory(dir)) {
    return shards;
  }
  std::error_code error;
  fs::directory_iterator it(dir, fs::directory_options::skip_permission_denied,
                            error);
  const fs::directory_iterator end;
  if (error) {
    return shards;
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
    if (name.size() > 8 && name.compare(name.size() - 8, 8, ".gen.hpp") == 0) {
      shards.push_back(it->path());
    }
  }
  std::sort(shards.begin(), shards.end());
  return shards;
}

struct EmittedClass {
  std::string name;
  std::string base;
  std::string id;
  bool is_building = false;
  std::set<std::string> rows;
};

DomainClassParity Compare(const std::vector<ParsedClass> &committed,
                          const std::vector<EmittedClass> &emitted,
                          std::string_view label) {
  DomainClassParity parity;
  parity.available = true;
  parity.committed_classes = committed.size();
  parity.emitted_classes = emitted.size();

  std::map<std::string, const ParsedClass *> committed_by_name;
  for (const ParsedClass &row : committed) {
    committed_by_name.emplace(row.name, &row);
  }
  std::map<std::string, const EmittedClass *> emitted_by_name;
  for (const EmittedClass &row : emitted) {
    emitted_by_name.emplace(row.name, &row);
  }
  const auto note = [&parity, label](const std::string &text) {
    if (parity.mismatches.size() < 14) {
      parity.mismatches.push_back(std::string(label) + ": " + text);
    }
  };

  for (const ParsedClass &row : committed) {
    const auto found = emitted_by_name.find(row.name);
    if (found == emitted_by_name.end()) {
      ++parity.missing_classes;
      if (parity.missing_classes <= 5) {
        note("committed class " + row.name + " is not emitted");
      }
      continue;
    }
    ++parity.matched_classes;
    const EmittedClass &ours = *found->second;
    if (!row.id.empty() && row.id != ours.id) {
      ++parity.id_mismatches;
      if (parity.id_mismatches <= 5) {
        note(row.name + ": id committed " + row.id + " vs emitted " + ours.id);
      }
    }
    if (!row.base.empty() && row.base != ours.base) {
      ++parity.base_mismatches;
      if (parity.base_mismatches <= 5) {
        note(row.name + ": base committed " + row.base + " vs emitted " +
             ours.base);
      }
    }
    if (row.is_building != ours.is_building) {
      ++parity.building_mismatches;
      if (parity.building_mismatches <= 5) {
        note(row.name + std::string(": namespace committed ") +
             (row.is_building ? "buildings" : "units") + " vs emitted " +
             (ours.is_building ? "buildings" : "units"));
      }
    }
    parity.committed_rows += row.rows.size();
    parity.emitted_rows += ours.rows.size();
    for (const std::string &ident : row.rows) {
      if (ours.rows.find(ident) != ours.rows.end()) {
        ++parity.matched_rows;
        if (ident.rfind("ability::", 0) == 0) {
          ++parity.getter_rows;
        } else if (ident.rfind("rich::", 0) == 0) {
          ++parity.rich_api_rows;
        }
      } else {
        ++parity.missing_rows;
        if (parity.missing_rows <= 6) {
          note(row.name + ": committed row " + ident + " is not emitted");
        }
      }
    }
    for (const std::string &ident : ours.rows) {
      if (row.rows.find(ident) == row.rows.end()) {
        ++parity.extra_rows;
        if (parity.extra_rows <= 6) {
          note(row.name + ": emitted row " + ident + " is not committed");
        }
      }
    }
  }
  for (const EmittedClass &row : emitted) {
    if (committed_by_name.find(row.name) == committed_by_name.end()) {
      ++parity.extra_classes;
      if (parity.extra_classes <= 5) {
        note("emitted class " + row.name + " is not committed");
      }
    }
  }
  return parity;
}

} // namespace

DomainClassParity CheckCommittedHeroParity(const DomainTables &tables,
                                           const fs::path &committed_dir) {
  DomainClassParity parity;
  const fs::path dir = committed_dir / "heroes";
  std::vector<fs::path> shards = SortedShards(dir);
  shards.erase(std::remove_if(shards.begin(), shards.end(),
                              [](const fs::path &path) {
                                return path.filename().string() ==
                                       "all_heroes.gen.hpp";
                              }),
               shards.end());
  if (shards.empty()) {
    parity.reason = "no hero shards in " + PathForLog(dir);
    return parity;
  }

  std::vector<ParsedClass> committed;
  std::string error;
  for (const fs::path &shard : shards) {
    ParseHeroShard(shard, committed, error);
    if (!error.empty()) {
      parity.reason = error;
      return parity;
    }
  }
  if (committed.empty()) {
    parity.reason = "no hero classes in " + PathForLog(dir);
    return parity;
  }

  std::vector<EmittedClass> emitted;
  for (const DomainHeroClass &hero : tables.hero_classes) {
    EmittedClass row;
    row.name = hero.cls;
    row.base = "CHero";
    row.id = hero.ident;
    for (const DomainHeroAbility &getter : hero.abilities) {
      row.rows.insert("ability::" + getter.cls + "::" + getter.method);
    }
    for (const DomainHeroAbility &getter : hero.extra_abilities) {
      row.rows.insert("ability::" + getter.cls + "::" + getter.method);
    }
    for (const DomainSchemaField &field : hero.fields) {
      row.rows.insert("field::" + field.raw_name);
    }
    for (const char *rich : kRichRows) {
      if (std::string_view(rich) == "ActiveClone" && !hero.has_active_clone) {
        continue;
      }
      row.rows.insert(std::string("rich::") + rich);
    }
    emitted.push_back(std::move(row));
  }
  return Compare(committed, emitted, "heroes");
}

DomainClassParity
CheckCommittedUnitsBuildingsParity(const DomainTables &tables,
                                   const fs::path &committed_dir) {
  DomainClassParity parity;
  const fs::path file = committed_dir / "units_buildings.gen.hpp";
  if (!PathIsFile(file)) {
    parity.reason = "cannot read " + PathForLog(file);
    return parity;
  }
  std::vector<ParsedClass> committed;
  std::string error;
  ParseUnitsBuildings(file, committed, error);
  if (!error.empty()) {
    parity.reason = error;
    return parity;
  }
  if (committed.empty()) {
    parity.reason = "no unit classes in " + PathForLog(file);
    return parity;
  }

  std::vector<EmittedClass> emitted;
  for (const DomainUnitClass &unit : tables.unit_structs) {
    EmittedClass row;
    row.name = unit.cls;
    row.base = "CNPC";
    row.id = unit.ident;
    row.is_building = unit.is_building;
    for (const DomainSchemaField &field : unit.fields) {
      row.rows.insert("field::" + field.raw_name);
    }
    emitted.push_back(std::move(row));
  }
  return Compare(committed, emitted, "units-buildings");
}

} // namespace fentanyl::codegen
