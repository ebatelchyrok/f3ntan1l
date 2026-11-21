// Structural parity for `--emit items|abilities|buffs` against the committed
// generated headers.
//
// The emitted artifacts are a semantic port, not a byte mirror: the reference
// emits schema-field getters, deprecated alias rows and (for abilities) a
// per-hero shard split that this slice documents as gaps. Parity therefore
// compares exactly the contract the port must keep:
//   * class count and class-name set,
//   * the `kId` enumerator (ItemId / AbilityId / BuffId),
//   * the behavioral base class,
//   * per-class accessor rows (SpecialKey::X for items/abilities,
//     schema::FieldId::m_* for buffs).
// It never compares formatting or line counts.

#include "fentanyl/codegen/emit_domain.hpp"

#include <algorithm>
#include <cstddef>
#include <fstream>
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
  std::set<std::string> rows;
};

enum class RowMarker { SpecialKey, SchemaField };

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
// substring test would also match `return {};` / `WaitTicks{1};` inside a
// hand-written method body and truncate the class (the committed items header
// carries both), silently dropping the rows that follow.
bool StartsClassClose(std::string_view line) {
  std::size_t at = 0;
  while (at < line.size() && (line[at] == ' ' || line[at] == '\t')) {
    ++at;
  }
  return line.substr(at, 2) == "};";
}

void CollectRows(std::string_view line, RowMarker marker,
                 std::set<std::string> &rows) {
  const std::string_view needle =
      marker == RowMarker::SpecialKey ? "SpecialKey::" : "schema::FieldId::";
  std::size_t at = 0;
  while ((at = line.find(needle, at)) != std::string_view::npos) {
    const std::string ident = ReadIdentAfter(line, at + needle.size());
    if (!ident.empty()) {
      rows.insert(ident);
    }
    at += needle.size();
  }
}

// Parses `kId = ItemId::X;` anywhere on a line.
std::string CollectId(std::string_view line, std::string_view enum_name) {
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

// Splits one declaration line. Returns false when the line does not declare a
// class/struct with a base.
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

bool ParseClassFile(const fs::path &path, std::string_view id_enum,
                    RowMarker marker, std::vector<ParsedClass> &out,
                    std::string &error) {
  std::string text;
  if (!ReadTextFileUtf8(path, text, error)) {
    return false;
  }
  const std::string normalized = NormalizeNewlines(text);
  std::size_t start = 0;
  bool in_block = false;
  bool began_block = false;
  ParsedClass current;
  while (start < normalized.size()) {
    std::size_t end = normalized.find('\n', start);
    if (end == std::string::npos) {
      end = normalized.size();
    }
    std::string_view line(normalized.data() + start, end - start);
    start = end + 1;
    if (!in_block) {
      ParsedClass parsed;
      if (!ParseDeclaration(line, parsed)) {
        continue;
      }
      in_block = true;
      began_block = true;
      current = std::move(parsed);
      const std::size_t brace = line.find('{');
      line.remove_prefix(std::min(brace + 1, line.size()));
      // fall through to body handling below
    }
    // The reference's single-line structs close on the declaration line; a
    // hand-written method body can also contain `};` (items.gen.hpp does), so
    // a plain substring test is only safe on that declaration line.
    const std::size_t close =
        began_block ? line.find("};")
                    : (StartsClassClose(line) ? 0 : std::string_view::npos);
    began_block = false;
    const std::string_view body =
        close == std::string_view::npos ? line : line.substr(0, close);
    if (current.id.empty()) {
      current.id = CollectId(body, id_enum);
    }
    CollectRows(body, marker, current.rows);
    if (close != std::string_view::npos) {
      out.push_back(std::move(current));
      current = ParsedClass();
      in_block = false;
    }
  }
  if (in_block) {
    out.push_back(std::move(current));
  }
  return true;
}

// Committed ability classes live in per-hero shards under abilities/.
bool LoadCommittedClasses(const fs::path &committed_dir,
                          std::string_view artifact_name,
                          std::string_view id_enum, RowMarker marker,
                          std::vector<ParsedClass> &out, std::string &error) {
  out.clear();
  const fs::path file = committed_dir / std::string(artifact_name);
  if (PathIsFile(file)) {
    if (!ParseClassFile(file, id_enum, marker, out, error)) {
      return false;
    }
    if (!out.empty()) {
      return true;
    }
  }
  const fs::path shard_dir = committed_dir / "abilities";
  if (artifact_name != "abilities.gen.hpp" || !PathIsDirectory(shard_dir)) {
    if (out.empty()) {
      error = "cannot read " + PathForLog(file);
      return false;
    }
    return true;
  }
  std::vector<fs::path> shards;
  std::error_code fs_error;
  fs::directory_iterator it(
      shard_dir, fs::directory_options::skip_permission_denied, fs_error);
  const fs::directory_iterator end;
  if (fs_error) {
    error = "cannot list " + PathForLog(shard_dir);
    return false;
  }
  for (; it != end; it.increment(fs_error)) {
    if (fs_error) {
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
  for (const fs::path &shard : shards) {
    if (!ParseClassFile(shard, id_enum, marker, out, error)) {
      return false;
    }
  }
  if (out.empty()) {
    error = "no classes in " + PathForLog(shard_dir);
    return false;
  }
  return true;
}

struct EmittedClass {
  std::string name;
  std::string base;
  std::string id;
  std::set<std::string> rows;
};

DomainClassParity CompareClasses(const std::vector<ParsedClass> &committed,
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
        note(row.name + ": kId committed " + row.id + " vs emitted " + ours.id);
      }
    }
    if (!row.base.empty() && row.base != ours.base) {
      ++parity.base_mismatches;
      if (parity.base_mismatches <= 5) {
        note(row.name + ": base committed " + row.base + " vs emitted " +
             ours.base);
      }
    }
    parity.committed_rows += row.rows.size();
    parity.emitted_rows += ours.rows.size();
    for (const std::string &ident : row.rows) {
      if (ours.rows.find(ident) != ours.rows.end()) {
        ++parity.matched_rows;
      } else {
        ++parity.missing_rows;
      }
    }
    for (const std::string &ident : ours.rows) {
      if (row.rows.find(ident) == row.rows.end()) {
        ++parity.extra_rows;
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

DomainClassParity CheckCommittedItemParity(const DomainTables &tables,
                                           const fs::path &committed_dir) {
  DomainClassParity parity;
  std::vector<ParsedClass> committed;
  std::string error;
  if (!LoadCommittedClasses(committed_dir, "items.gen.hpp", "ItemId",
                            RowMarker::SpecialKey, committed, error)) {
    parity.reason = error;
    return parity;
  }
  std::vector<EmittedClass> emitted;
  for (const DomainItemClass &row : tables.item_classes) {
    std::set<std::string> rows;
    for (const DomainSpecialAccessor &special : row.specials) {
      rows.insert(special.key_ident);
    }
    emitted.push_back({row.cls, row.base, row.ident, std::move(rows)});
  }
  return CompareClasses(committed, emitted, "items");
}

DomainClassParity CheckCommittedAbilityParity(const DomainTables &tables,
                                              const fs::path &committed_dir) {
  DomainClassParity parity;
  std::vector<ParsedClass> committed;
  std::string error;
  if (!LoadCommittedClasses(committed_dir, "abilities.gen.hpp", "AbilityId",
                            RowMarker::SpecialKey, committed, error)) {
    parity.reason = error;
    return parity;
  }
  std::vector<EmittedClass> emitted;
  for (const DomainAbilityClass &row : tables.ability_classes) {
    std::set<std::string> rows;
    for (const DomainSpecialAccessor &special : row.specials) {
      rows.insert(special.key_ident);
    }
    emitted.push_back({row.cls, row.base, row.ident, std::move(rows)});
  }
  return CompareClasses(committed, emitted, "abilities");
}

DomainClassParity CheckCommittedBuffParity(const DomainTables &tables,
                                           const fs::path &committed_dir) {
  DomainClassParity parity;
  std::vector<ParsedClass> committed;
  std::string error;
  if (!LoadCommittedClasses(committed_dir, "buffs.gen.hpp", "BuffId",
                            RowMarker::SchemaField, committed, error)) {
    parity.reason = error;
    return parity;
  }
  std::vector<EmittedClass> emitted;
  for (const DomainBuffStruct &row : tables.buff_structs) {
    std::set<std::string> rows;
    for (const DomainSchemaField &field : row.fields) {
      rows.insert(field.raw_name);
    }
    emitted.push_back({row.cls, "CModifier", row.ident, std::move(rows)});
  }
  return CompareClasses(committed, emitted, "buffs");
}

} // namespace fentanyl::codegen
