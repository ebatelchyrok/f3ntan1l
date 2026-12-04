#include "fentanyl/codegen/emit_schema_enums.hpp"

// Schema enum registry (DumpIR enums -> dota::schema_enum::* headers).
//
// The rules are the reference generator's (tools/gen_domain_sdk.py
// write_schema_enums / parse_all_schema_enums / _schema_enum_width) applied
// to DumpIR enum rows instead of the decompiled internal-sdk headers:
//   * sanitize (`::` -> `_`, non-alnum -> `_`, keyword -> `_`-suffixed);
//   * deny exact names and prefixes 1:1;
//   * shared:: dedupe of member-identical client/server enums;
//   * _Client/_Server suffix on conflicting client/server names;
//   * width normalization (int32_t / uint32_t / original).
//
// No input order leaks: every table is sorted before emission.

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <tuple>
#include <utility>
#include <vector>

#include "fentanyl/codegen/text_io.hpp"
#include "fnv.hpp"

namespace fentanyl::codegen {
namespace {

// The reference generator's CPP_KEYWORDS_AND_MACROS set: a sanitized enum
// name that collides gets a `_` suffix, never a rename.
constexpr std::string_view kCppKeywords[] = {
    "alignas",       "alignof",     "and",
    "and_eq",        "asm",         "auto",
    "bitand",        "bitor",       "bool",
    "break",         "case",        "catch",
    "char",          "char8_t",     "char16_t",
    "char32_t",      "class",       "compl",
    "concept",       "const",       "consteval",
    "constexpr",     "constinit",   "const_cast",
    "continue",      "co_await",    "co_return",
    "co_yield",      "decltype",    "default",
    "delete",        "do",          "double",
    "dynamic_cast",  "else",        "enum",
    "explicit",      "export",      "extern",
    "false",         "float",       "for",
    "friend",        "goto",        "if",
    "inline",        "int",         "long",
    "mutable",       "namespace",   "new",
    "noexcept",      "not",         "not_eq",
    "nullptr",       "operator",    "or",
    "or_eq",         "private",     "protected",
    "public",        "register",    "reinterpret_cast",
    "requires",      "return",      "short",
    "signed",        "sizeof",      "static",
    "static_assert", "static_cast", "struct",
    "switch",        "template",    "this",
    "thread_local",  "throw",       "true",
    "try",           "typedef",     "typeid",
    "typename",      "union",       "unsigned",
    "using",         "virtual",     "void",
    "volatile",      "wchar_t",     "while",
    "xor",           "xor_eq",      "min",
    "max",           "near",        "far",
    "interface",     "IN",          "OUT",
    "DELETE",        "VOID",        "Yield",
    "small",         "relative",    "absolute",
    "ignore",        "ERROR",       "NULL",
};

bool IsCppKeyword(std::string_view name) {
  for (const std::string_view keyword : kCppKeywords) {
    if (keyword == name) {
      return true;
    }
  }
  return false;
}

std::string_view TrimAscii(std::string_view text) {
  std::size_t begin = 0;
  std::size_t end = text.size();
  while (begin < end &&
         (text[begin] == ' ' || text[begin] == '\t' || text[begin] == '\n' ||
          text[begin] == '\r' || text[begin] == '\f' || text[begin] == '\v')) {
    ++begin;
  }
  while (end > begin && (text[end - 1] == ' ' || text[end - 1] == '\t' ||
                         text[end - 1] == '\n' || text[end - 1] == '\r' ||
                         text[end - 1] == '\f' || text[end - 1] == '\v')) {
    --end;
  }
  return text.substr(begin, end - begin);
}

bool IsValidIdentifier(std::string_view text) {
  if (text.empty()) {
    return false;
  }
  const char first = text.front();
  if (!((first >= 'A' && first <= 'Z') || (first >= 'a' && first <= 'z') ||
        first == '_')) {
    return false;
  }
  for (const char c : text) {
    if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
          (c >= '0' && c <= '9') || c == '_')) {
      return false;
    }
  }
  return true;
}

bool IsDeniedExact(std::string_view name) {
  for (const SchemaEnumDenyExact &entry : kSchemaEnumDenyExact) {
    if (entry.name == name) {
      return true;
    }
  }
  return false;
}

bool IsDeniedPrefix(std::string_view name) {
  for (const SchemaEnumDenyPrefix &entry : kSchemaEnumDenyPrefixes) {
    if (name.size() >= entry.prefix.size() &&
        name.substr(0, entry.prefix.size()) == entry.prefix) {
      return true;
    }
  }
  return false;
}

bool MembersEqual(const std::vector<SchemaEnumMember> &lhs,
                  const std::vector<SchemaEnumMember> &rhs) {
  if (lhs.size() != rhs.size()) {
    return false;
  }
  for (std::size_t i = 0; i < lhs.size(); ++i) {
    if (lhs[i].name != rhs[i].name || lhs[i].value != rhs[i].value) {
      return false;
    }
  }
  return true;
}

// Deterministic tie-break when the same (module, name) appears twice:
// smaller member list (by size, then by name/value rows) wins.
bool MembersLess(const std::vector<SchemaEnumMember> &lhs,
                 const std::vector<SchemaEnumMember> &rhs) {
  if (lhs.size() != rhs.size()) {
    return lhs.size() < rhs.size();
  }
  for (std::size_t i = 0; i < lhs.size(); ++i) {
    if (lhs[i].name != rhs[i].name) {
      return lhs[i].name < rhs[i].name;
    }
    if (lhs[i].value != rhs[i].value) {
      return lhs[i].value < rhs[i].value;
    }
  }
  return false;
}

// Canonical key for module stems: dump spells "client.dll", headers and the
// reference generator use "client".
std::string ModuleStemOf(const std::string &name) {
  std::string stem = ModuleStem(name);
  if (stem.empty()) {
    return name;
  }
  return stem;
}

void AppendU64(std::string &out, std::uint64_t value) {
  char buffer[24] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "%llu",
                                    static_cast<unsigned long long>(value));
  if (written > 0) {
    out.append(buffer, static_cast<std::size_t>(written));
  }
}

void AppendI64(std::string &out, std::int64_t value) {
  char buffer[24] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "%lld",
                                    static_cast<long long>(value));
  if (written > 0) {
    out.append(buffer, static_cast<std::size_t>(written));
  }
}

// Parses one `enum [class] Name : underlying { ... };` block out of a header.
// Mirrors _parse_schema_enums_file: C++ implicit increment (first defaults
// to 0), first occurrence of a member name wins, `//` comments stripped.
bool ParseEnumBlock(std::string_view header, std::size_t &at,
                    std::string &raw_name, std::string &underlying,
                    std::vector<SchemaEnumMember> &members,
                    std::map<std::string, std::int64_t> &skips) {
  const std::size_t enum_at = header.find("enum", at);
  if (enum_at == std::string_view::npos) {
    // No further block: consume the tail so the caller's
    // `while (at < text.size())` loop terminates instead of rescanning
    // the same position forever.
    at = header.size();
    return false;
  }
  std::size_t cursor = enum_at + 4;
  const auto skip_space = [&header](std::size_t &pos) {
    while (pos < header.size() &&
           (header[pos] == ' ' || header[pos] == '\t' || header[pos] == '\n' ||
            header[pos] == '\r')) {
      ++pos;
    }
  };
  skip_space(cursor);
  constexpr std::string_view kClass = "class";
  if (header.substr(cursor, kClass.size()) == kClass &&
      (cursor + kClass.size() >= header.size() ||
       header[cursor + kClass.size()] == ' ' ||
       header[cursor + kClass.size()] == '\t' ||
       header[cursor + kClass.size()] == '\n' ||
       header[cursor + kClass.size()] == '\r')) {
    cursor += kClass.size();
    skip_space(cursor);
  }
  std::string name;
  while (cursor < header.size() &&
         ((header[cursor] >= 'A' && header[cursor] <= 'Z') ||
          (header[cursor] >= 'a' && header[cursor] <= 'z') ||
          (header[cursor] >= '0' && header[cursor] <= '9') ||
          header[cursor] == '_' || header[cursor] == ':')) {
    name.push_back(header[cursor]);
    ++cursor;
  }
  name = std::string(TrimAscii(name));
  skip_space(cursor);
  if (cursor >= header.size() || header[cursor] != ':') {
    at = enum_at + 4;
    return false;
  }
  ++cursor;
  skip_space(cursor);
  std::string width;
  while (cursor < header.size() &&
         ((header[cursor] >= 'A' && header[cursor] <= 'Z') ||
          (header[cursor] >= 'a' && header[cursor] <= 'z') ||
          (header[cursor] >= '0' && header[cursor] <= '9') ||
          header[cursor] == '_')) {
    width.push_back(header[cursor]);
    ++cursor;
  }
  skip_space(cursor);
  if (cursor >= header.size() || header[cursor] != '{') {
    at = enum_at + 4;
    return false;
  }
  const std::size_t body_begin = cursor + 1;
  const std::size_t body_end = header.find("};", body_begin);
  if (body_end == std::string_view::npos) {
    at = header.size();
    return false;
  }
  const std::string_view body =
      header.substr(body_begin, body_end - body_begin);
  std::vector<SchemaEnumMember> rows;
  std::set<std::string> seen;
  std::int64_t current = -1;
  std::size_t line_begin = 0;
  while (line_begin <= body.size()) {
    const std::size_t line_end = body.find('\n', line_begin);
    const std::string_view raw_line = body.substr(
        line_begin,
        (line_end == std::string_view::npos ? body.size() : line_end) -
            line_begin);
    std::string line(raw_line);
    const std::size_t comment = line.find("//");
    if (comment != std::string::npos) {
      line.erase(comment);
    }
    line = std::string(TrimAscii(line));
    while (!line.empty() &&
           (line.back() == ',' || line.back() == ';' || line.back() == ' ' ||
            line.back() == '\t' || line.back() == '\r')) {
      line.pop_back();
    }
    line = std::string(TrimAscii(line));
    if (!line.empty()) {
      std::string member;
      std::size_t pos = 0;
      while (pos < line.size() &&
             ((line[pos] >= 'A' && line[pos] <= 'Z') ||
              (line[pos] >= 'a' && line[pos] <= 'z') ||
              (line[pos] >= '0' && line[pos] <= '9') || line[pos] == '_')) {
        member.push_back(line[pos]);
        ++pos;
      }
      if (!member.empty() && seen.insert(member).second) {
        while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t')) {
          ++pos;
        }
        if (pos < line.size() && line[pos] == '=') {
          ++pos;
          while (pos < line.size() && (line[pos] == ' ' || line[pos] == '\t')) {
            ++pos;
          }
          std::string num = line.substr(pos);
          num = std::string(TrimAscii(num));
          bool negative = false;
          if (!num.empty() && (num[0] == '+' || num[0] == '-')) {
            negative = num[0] == '-';
            num.erase(0, 1);
          }
          int base = 10;
          if (num.size() > 2 && num[0] == '0' &&
              (num[1] == 'x' || num[1] == 'X')) {
            base = 16;
            num.erase(0, 2);
          }
          std::uint64_t magnitude = 0;
          bool ok = !num.empty();
          for (const char c : num) {
            int digit = -1;
            if (c >= '0' && c <= '9') {
              digit = c - '0';
            } else if (base == 16 && c >= 'a' && c <= 'f') {
              digit = c - 'a' + 10;
            } else if (base == 16 && c >= 'A' && c <= 'F') {
              digit = c - 'A' + 10;
            } else {
              ok = false;
              break;
            }
            if (digit >= base) {
              ok = false;
              break;
            }
            magnitude = magnitude * static_cast<std::uint64_t>(base) +
                        static_cast<std::uint64_t>(digit);
          }
          if (ok) {
            current = negative ? -static_cast<std::int64_t>(magnitude)
                               : static_cast<std::int64_t>(magnitude);
          } else {
            ++skips["schema_enum_member_line"];
            current += 1;
            if (line_end == std::string_view::npos) {
              break;
            }
            line_begin = line_end + 1;
            continue;
          }
        } else if (pos != 0 && pos != line.size()) {
          ++skips["schema_enum_member_line"];
          if (line_end == std::string_view::npos) {
            break;
          }
          line_begin = line_end + 1;
          continue;
        } else {
          current += 1; // C++ implicit increment (first defaults to 0)
        }
        SchemaEnumMember row;
        row.name = member;
        row.value = current;
        rows.push_back(std::move(row));
      }
    }
    if (line_end == std::string_view::npos) {
      break;
    }
    line_begin = line_end + 1;
  }
  raw_name = name;
  underlying = width;
  members = std::move(rows);
  at = body_end + 2;
  return !raw_name.empty();
}

} // namespace

std::string SanitizeSchemaEnumName(std::string_view raw) {
  std::string out;
  out.reserve(raw.size());
  for (std::size_t i = 0; i < raw.size(); ++i) {
    const char c = raw[i];
    if (c == ':' && i + 1 < raw.size() && raw[i + 1] == ':') {
      out.push_back('_');
      ++i;
      continue;
    }
    if ((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
        (c >= '0' && c <= '9') || c == '_') {
      out.push_back(c);
    } else {
      out.push_back('_');
    }
  }
  if (!out.empty() && out[0] >= '0' && out[0] <= '9') {
    out.insert(out.begin(), '_');
  }
  if (IsCppKeyword(out)) {
    out.push_back('_');
  }
  return out;
}

std::string SchemaEnumWidth(const std::vector<SchemaEnumMember> &members,
                            std::string_view original) {
  if (members.empty()) {
    return "uint32_t";
  }
  std::int64_t min_value = members.front().value;
  std::int64_t max_value = members.front().value;
  for (const SchemaEnumMember &member : members) {
    min_value = std::min(min_value, member.value);
    max_value = std::max(max_value, member.value);
  }
  if (min_value < 0) {
    if (min_value >= -(1LL << 31)) {
      return "int32_t";
    }
    return std::string(original);
  }
  if (max_value <= 0xFFFFFFFFLL) {
    return "uint32_t";
  }
  return std::string(original);
}

bool ParseSchemaEnumsFile(const fs::path &path,
                          std::vector<SchemaEnumDecl> &out,
                          std::map<std::string, std::int64_t> &skips,
                          std::string &error) {
  std::string text;
  if (!ReadTextFileUtf8(path, text, error)) {
    return false;
  }
  std::size_t at = 0;
  while (at < text.size()) {
    std::string raw_name;
    std::string underlying;
    std::vector<SchemaEnumMember> members;
    if (!ParseEnumBlock(text, at, raw_name, underlying, members, skips)) {
      if (at >= text.size()) {
        break;
      }
      continue;
    }
    const std::string name = SanitizeSchemaEnumName(raw_name);
    if (members.empty()) {
      ++skips["schema_enum_denied:empty"];
      continue;
    }
    if (IsDeniedExact(name)) {
      ++skips["schema_enum_denied:exact"];
      continue;
    }
    if (IsDeniedPrefix(name)) {
      ++skips["schema_enum_denied:prefix"];
      continue;
    }
    if (!IsValidIdentifier(name)) {
      ++skips["schema_enum_name_invalid"];
      continue;
    }
    SchemaEnumDecl decl;
    decl.name = name;
    decl.underlying = underlying.empty() ? "int32_t" : underlying;
    decl.members = std::move(members);
    out.push_back(std::move(decl));
  }
  return true;
}

SchemaEnumTables BuildSchemaEnumTables(const DumpIR &ir,
                                       const fs::path &repo_root) {
  (void)repo_root;
  SchemaEnumTables tables;
  // module stem -> sanitized name -> (underlying, members list in dump order)
  std::map<std::string,
           std::map<std::string,
                    std::pair<std::string, std::vector<SchemaEnumMember>>>>
      by_module;
  std::map<std::string, std::int64_t> skips;
  for (const EnumIR &enum_ir : ir.enums) {
    if (enum_ir.name.empty()) {
      ++skips["schema_enum_unnamed"];
      continue;
    }
    const std::string module = ModuleStemOf(enum_ir.module);
    if (module.empty() || !IsValidIdentifier(module)) {
      ++skips["schema_enum_module_invalid"];
      continue;
    }
    const std::string name = SanitizeSchemaEnumName(enum_ir.name);
    if (enum_ir.values.empty()) {
      ++skips["schema_enum_denied:empty"];
      continue;
    }
    if (IsDeniedExact(name)) {
      ++skips["schema_enum_denied:exact"];
      continue;
    }
    if (IsDeniedPrefix(name)) {
      ++skips["schema_enum_denied:prefix"];
      continue;
    }
    if (!IsValidIdentifier(name)) {
      ++skips["schema_enum_name_invalid"];
      continue;
    }
    std::vector<SchemaEnumMember> members;
    members.reserve(enum_ir.values.size());
    std::set<std::string> seen;
    for (const EnumValueIR &value : enum_ir.values) {
      if (value.name.empty() || !seen.insert(value.name).second) {
        continue;
      }
      SchemaEnumMember row;
      row.name = value.name;
      row.value = value.value;
      members.push_back(std::move(row));
    }
    if (members.empty()) {
      ++skips["schema_enum_denied:empty"];
      continue;
    }
    // Dump widths: dezlock carries byte widths; the fenv DumpIR path uses
    // size 0 ("unknown width") and falls back to the int32_t default.
    std::string underlying = "int32_t";
    if (enum_ir.size == 1) {
      underlying = "uint8_t";
    } else if (enum_ir.size == 2) {
      underlying = "int16_t";
    } else if (enum_ir.size == 4) {
      underlying = "int32_t";
    } else if (enum_ir.size == 8) {
      underlying = "int64_t";
    }
    const auto inserted =
        by_module[module].emplace(name, std::make_pair(underlying, members));
    if (!inserted.second) {
      // Same (module, name) twice: keep the entry whose members sort first
      // (deterministic), count the collision.
      ++skips["schema_enum_duplicate"];
      auto &existing = inserted.first->second;
      if (MembersLess(members, existing.second)) {
        existing = std::make_pair(underlying, members);
      }
    }
  }

  // Shared dedupe + _Client/_Server conflict suffix, mirroring the
  // reference generator exactly.
  const auto client_it = by_module.find("client");
  const auto server_it = by_module.find("server");
  std::map<std::string, std::pair<std::string, std::vector<SchemaEnumMember>>>
      shared;
  if (client_it != by_module.end() && server_it != by_module.end()) {
    for (const auto &[name, client_decl] : client_it->second) {
      const auto server_decl = server_it->second.find(name);
      if (server_decl != server_it->second.end() &&
          MembersEqual(client_decl.second, server_decl->second.second)) {
        shared[name] = client_decl;
      }
    }
  }

  std::map<std::string, std::vector<SchemaEnumDecl>> per_module;
  for (const auto &[module, decls] : by_module) {
    for (const auto &[name, decl] : decls) {
      if (module == "client" && shared.count(name) != 0) {
        continue;
      }
      if (module == "server" && shared.count(name) != 0) {
        continue;
      }
      std::string emit_name = name;
      if ((module == "client" || module == "server") &&
          client_it != by_module.end() && server_it != by_module.end() &&
          client_it->second.count(name) != 0 &&
          server_it->second.count(name) != 0 && shared.count(name) == 0) {
        emit_name = name + (module == "client" ? "_Client" : "_Server");
      }
      SchemaEnumDecl out_decl;
      out_decl.name = emit_name;
      out_decl.underlying = SchemaEnumWidth(decl.second, decl.first);
      out_decl.members = decl.second;
      per_module[module].push_back(std::move(out_decl));
    }
  }
  for (const auto &[name, decl] : shared) {
    SchemaEnumDecl out_decl;
    out_decl.name = name;
    out_decl.underlying = SchemaEnumWidth(decl.second, decl.first);
    out_decl.members = decl.second;
    per_module["shared"].push_back(std::move(out_decl));
  }

  std::int64_t emitted = 0;
  std::int64_t denied = 0;
  for (const auto &[key, count] : skips) {
    (void)key;
    denied += count;
  }
  for (auto &[module, decls] : per_module) {
    std::sort(decls.begin(), decls.end(),
              [](const SchemaEnumDecl &lhs, const SchemaEnumDecl &rhs) {
                return lhs.name < rhs.name;
              });
    // Same-namespace uniqueness: fail-safe by keeping the first (sorted)
    // row instead of emitting a broken header.
    std::vector<SchemaEnumDecl> deduped;
    deduped.reserve(decls.size());
    std::set<std::string> seen;
    for (SchemaEnumDecl &decl : decls) {
      if (!seen.insert(decl.name).second) {
        ++skips["schema_enum_duplicate_emit_name"];
        continue;
      }
      deduped.push_back(std::move(decl));
    }
    emitted += static_cast<std::int64_t>(deduped.size());
    SchemaEnumModule out_module;
    out_module.module = module;
    out_module.enums = std::move(deduped);
    tables.modules.push_back(std::move(out_module));
  }
  std::sort(tables.modules.begin(), tables.modules.end(),
            [](const SchemaEnumModule &lhs, const SchemaEnumModule &rhs) {
              return lhs.module < rhs.module;
            });
  const bool from_ir = !ir.enums.empty();
  const auto schema_it = ir.meta.sources.find("schema");
  const std::string schema_source =
      schema_it == ir.meta.sources.end() ? "dump_json" : schema_it->second;
  tables.source = from_ir ? schema_source : "none";
  tables.counts["schema_enum_emitted"] = emitted;
  tables.counts["schema_enum_modules"] =
      static_cast<std::int64_t>(tables.modules.size());
  tables.skips = std::move(skips);
  tables.skips["schema_enum_denied"] = denied;
  (void)emitted;
  return tables;
}

bool LoadCommittedSchemaEnums(const fs::path &repo_root, SchemaEnumTables &out,
                              std::string &error) {
  error.clear();
  out = SchemaEnumTables{};
  const fs::path root = repo_root / "third_party" / "internal-sdk";
  if (!PathIsDirectory(root)) {
    error =
        "third_party/internal-sdk directory is missing: " + PathForLog(root);
    return false;
  }
  std::map<std::string,
           std::map<std::string,
                    std::pair<std::string, std::vector<SchemaEnumMember>>>>
      by_module;
  std::map<std::string, std::int64_t> skips;
  std::error_code iter_error;
  fs::recursive_directory_iterator it(
      root, fs::directory_options::skip_permission_denied, iter_error);
  const fs::recursive_directory_iterator end;
  if (iter_error) {
    error = "cannot iterate " + PathForLog(root);
    return false;
  }
  std::vector<fs::path> enum_files;
  for (; it != end; it.increment(iter_error)) {
    if (iter_error) {
      iter_error.clear();
      continue;
    }
    std::error_code file_error;
    if (!it->is_regular_file(file_error) || file_error) {
      continue;
    }
    if (it->path().filename() != "_enums.hpp") {
      continue;
    }
    enum_files.push_back(it->path());
  }
  std::sort(enum_files.begin(), enum_files.end());
  for (const fs::path &path : enum_files) {
    // Module stem: parent directory name, sanitized like the reference.
    std::string stem = path.parent_path().filename().generic_string();
    for (char &c : stem) {
      if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
            (c >= '0' && c <= '9') || c == '_')) {
        c = '_';
      }
    }
    if (!stem.empty() && stem[0] >= '0' && stem[0] <= '9') {
      stem.insert(stem.begin(), '_');
    }
    if (stem.empty() || !IsValidIdentifier(stem)) {
      ++skips["schema_enum_module_invalid"];
      continue;
    }
    std::vector<SchemaEnumDecl> decls;
    if (!ParseSchemaEnumsFile(path, decls, skips, error)) {
      return false;
    }
    for (SchemaEnumDecl &decl : decls) {
      std::vector<SchemaEnumMember> members = decl.members;
      const auto inserted = by_module[stem].emplace(
          decl.name, std::make_pair(decl.underlying, members));
      if (!inserted.second) {
        ++skips["schema_enum_duplicate"];
        auto &existing = inserted.first->second;
        if (MembersLess(members, existing.second)) {
          existing = std::make_pair(decl.underlying, members);
        }
      }
    }
  }

  const auto client_it = by_module.find("client");
  const auto server_it = by_module.find("server");
  std::map<std::string, std::pair<std::string, std::vector<SchemaEnumMember>>>
      shared;
  if (client_it != by_module.end() && server_it != by_module.end()) {
    for (const auto &[name, client_decl] : client_it->second) {
      const auto server_decl = server_it->second.find(name);
      if (server_decl != server_it->second.end() &&
          MembersEqual(client_decl.second, server_decl->second.second)) {
        shared[name] = client_decl;
      }
    }
  }
  std::map<std::string, std::vector<SchemaEnumDecl>> per_module;
  for (const auto &[module, decls] : by_module) {
    for (const auto &[name, decl] : decls) {
      if (module == "client" && shared.count(name) != 0) {
        continue;
      }
      if (module == "server" && shared.count(name) != 0) {
        continue;
      }
      std::string emit_name = name;
      if ((module == "client" || module == "server") &&
          client_it != by_module.end() && server_it != by_module.end() &&
          client_it->second.count(name) != 0 &&
          server_it->second.count(name) != 0 && shared.count(name) == 0) {
        emit_name = name + (module == "client" ? "_Client" : "_Server");
      }
      SchemaEnumDecl out_decl;
      out_decl.name = emit_name;
      out_decl.underlying = SchemaEnumWidth(decl.second, decl.first);
      out_decl.members = decl.second;
      per_module[module].push_back(std::move(out_decl));
    }
  }
  for (const auto &[name, decl] : shared) {
    SchemaEnumDecl out_decl;
    out_decl.name = name;
    out_decl.underlying = SchemaEnumWidth(decl.second, decl.first);
    out_decl.members = decl.second;
    per_module["shared"].push_back(std::move(out_decl));
  }

  std::int64_t emitted = 0;
  for (auto &[module, decls] : per_module) {
    std::sort(decls.begin(), decls.end(),
              [](const SchemaEnumDecl &lhs, const SchemaEnumDecl &rhs) {
                return lhs.name < rhs.name;
              });
    std::vector<SchemaEnumDecl> deduped;
    deduped.reserve(decls.size());
    std::set<std::string> seen;
    for (SchemaEnumDecl &decl : decls) {
      if (!seen.insert(decl.name).second) {
        ++skips["schema_enum_duplicate_emit_name"];
        continue;
      }
      deduped.push_back(std::move(decl));
    }
    emitted += static_cast<std::int64_t>(deduped.size());
    SchemaEnumModule out_module;
    out_module.module = module;
    out_module.enums = std::move(deduped);
    out.modules.push_back(std::move(out_module));
  }
  std::sort(out.modules.begin(), out.modules.end(),
            [](const SchemaEnumModule &lhs, const SchemaEnumModule &rhs) {
              return lhs.module < rhs.module;
            });
  std::int64_t denied = 0;
  for (const auto &[key, count] : skips) {
    if (key.rfind("schema_enum_denied", 0) == 0) {
      denied += count;
    }
  }
  out.source = out.modules.empty() ? "none" : "committed_headers";
  out.counts["schema_enum_emitted"] = emitted;
  out.counts["schema_enum_modules"] =
      static_cast<std::int64_t>(out.modules.size());
  out.skips = std::move(skips);
  out.skips["schema_enum_denied"] = denied;
  return true;
}

bool RenderSchemaEnumsModule(const SchemaEnumModule &module, std::string &out,
                             std::string &error) {
  (void)error;
  out.clear();
  out += "#pragma once\n";
  out += "\n";
  out += "// Auto-generated by fenv-codegen --emit schema-enums (C++20, no "
         "Python).\n";
  out += "// Schema enums (";
  out += module.module;
  out += "). No automatic `using` into dota::Enum: curate aliases by hand.\n";
  out += "\n";
  out += "#include <cstdint>\n";
  out += "\n";
  out += "namespace dota::schema_enum::";
  out += module.module;
  out += " {\n";
  out += "\n";
  for (const SchemaEnumDecl &decl : module.enums) {
    out += "enum class ";
    out += decl.name;
    out += " : ";
    out += decl.underlying;
    out += " {\n";
    for (const SchemaEnumMember &member : decl.members) {
      out += "    ";
      out += member.name;
      out += " = ";
      AppendI64(out, member.value);
      out += ",\n";
    }
    out += "};\n";
    out += "inline constexpr size_t k";
    out += decl.name;
    out += "MemberCount = ";
    AppendU64(out, decl.members.size());
    out += ";\n";
    out += "static_assert(sizeof(";
    out += decl.name;
    out += ") == sizeof(";
    out += decl.underlying;
    out += "), \"";
    out += decl.name;
    out += " width\");\n";
    out += "\n";
  }
  out += "} // namespace dota::schema_enum::";
  out += module.module;
  out += "\n";
  return true;
}

bool RenderSchemaEnumsUmbrella(const SchemaEnumTables &tables, std::string &out,
                               std::string &error) {
  (void)error;
  out.clear();
  out += "#pragma once\n";
  out += "\n";
  out += "// Auto-generated by fenv-codegen --emit schema-enums (C++20, no "
         "Python).\n";
  out += "// Domain-useful engine schema enums. No automatic `using` into\n";
  out += "// dota::Enum: curate aliases by hand into "
         "sdk/include/dota/enum_aliases.hpp.\n";
  out += "\n";
  for (const SchemaEnumModule &module : tables.modules) {
    out += "#include \"dota/generated/schema_enums_";
    out += module.module;
    out += ".gen.hpp\"\n";
  }
  out += "\n";
  return true;
}

bool WriteSchemaEnumsArtifacts(const SchemaEnumTables &tables,
                               const fs::path &out_dir,
                               std::size_t &umbrella_bytes,
                               std::string &error) {
  umbrella_bytes = 0;
  if (tables.modules.empty()) {
    error = "refusing to write an empty schema-enum registry";
    return false;
  }
  for (const SchemaEnumModule &module : tables.modules) {
    std::string text;
    if (!RenderSchemaEnumsModule(module, text, error)) {
      return false;
    }
    const std::string name = std::string(kSchemaEnumsArtifactPrefix) +
                             module.module +
                             std::string(kSchemaEnumsArtifactSuffix);
    if (!WriteFileBytes(out_dir / name, text, error)) {
      return false;
    }
  }
  std::string umbrella;
  if (!RenderSchemaEnumsUmbrella(tables, umbrella, error)) {
    return false;
  }
  if (!WriteFileBytes(out_dir / kSchemaEnumsUmbrellaName, umbrella, error)) {
    return false;
  }
  umbrella_bytes = umbrella.size();
  return true;
}

// ---------------------------------------------------------------------------
// Parity
// ---------------------------------------------------------------------------

namespace {

bool ParseCommittedEnumsHeader(const std::string &text,
                               const std::string &module,
                               std::map<std::string, SchemaEnumParityEnum> &out,
                               std::string &error) {
  (void)error;
  std::size_t at = 0;
  while (at < text.size()) {
    const std::size_t enum_at = text.find("enum class ", at);
    if (enum_at == std::string::npos) {
      break;
    }
    std::size_t cursor = enum_at + 11;
    std::string name;
    while (cursor < text.size() &&
           ((text[cursor] >= 'A' && text[cursor] <= 'Z') ||
            (text[cursor] >= 'a' && text[cursor] <= 'z') ||
            (text[cursor] >= '0' && text[cursor] <= '9') ||
            text[cursor] == '_')) {
      name.push_back(text[cursor]);
      ++cursor;
    }
    while (cursor < text.size() &&
           (text[cursor] == ' ' || text[cursor] == '\t')) {
      ++cursor;
    }
    if (cursor >= text.size() || text[cursor] != ':') {
      at = enum_at + 11;
      continue;
    }
    ++cursor;
    while (cursor < text.size() &&
           (text[cursor] == ' ' || text[cursor] == '\t')) {
      ++cursor;
    }
    std::string width;
    while (cursor < text.size() &&
           ((text[cursor] >= 'A' && text[cursor] <= 'Z') ||
            (text[cursor] >= 'a' && text[cursor] <= 'z') ||
            (text[cursor] >= '0' && text[cursor] <= '9') ||
            text[cursor] == '_')) {
      width.push_back(text[cursor]);
      ++cursor;
    }
    const std::size_t body_begin = text.find('{', cursor);
    const std::size_t body_end = body_begin == std::string::npos
                                     ? std::string::npos
                                     : text.find("};", body_begin);
    if (body_begin == std::string::npos || body_end == std::string::npos) {
      at = enum_at + 11;
      continue;
    }
    const std::string_view body = std::string_view(text).substr(
        body_begin + 1, body_end - body_begin - 1);
    std::size_t members = 0;
    std::size_t scan = 0;
    while (scan < body.size()) {
      const std::size_t eq = body.find('=', scan);
      if (eq == std::string_view::npos) {
        break;
      }
      ++members;
      const std::size_t comma = body.find(',', eq);
      if (comma == std::string_view::npos) {
        break;
      }
      scan = comma + 1;
    }
    SchemaEnumParityEnum row;
    row.fqn = "dota::schema_enum::" + module + "::" + name;
    row.width = width;
    row.members = members;
    out[row.fqn] = std::move(row);
    at = body_end + 2;
  }
  return true;
}

} // namespace

SchemaEnumParity CheckCommittedSchemaEnumParity(const SchemaEnumTables &tables,
                                                const fs::path &committed_dir) {
  SchemaEnumParity parity;
  std::map<std::string, SchemaEnumParityEnum> committed;
  bool saw_umbrella = false;
  {
    std::error_code iter_error;
    fs::directory_iterator it(committed_dir, iter_error);
    const fs::directory_iterator end;
    if (iter_error) {
      parity.available = false;
      parity.reason = "cannot read committed dir " + PathForLog(committed_dir);
      return parity;
    }
    for (; it != end; it.increment(iter_error)) {
      if (iter_error) {
        break;
      }
      const std::string name = it->path().filename().generic_string();
      if (name == kSchemaEnumsUmbrellaName) {
        saw_umbrella = true;
        continue;
      }
      constexpr std::string_view kPrefix = "schema_enums_";
      constexpr std::string_view kSuffix = ".gen.hpp";
      if (name.size() <= kPrefix.size() + kSuffix.size() ||
          name.substr(0, kPrefix.size()) != kPrefix ||
          name.substr(name.size() - kSuffix.size()) != kSuffix) {
        continue;
      }
      const std::string module = name.substr(
          kPrefix.size(), name.size() - kPrefix.size() - kSuffix.size());
      std::string text;
      std::string error;
      if (!ReadTextFileUtf8(it->path(), text, error)) {
        parity.available = false;
        parity.reason = "cannot read committed " + PathForLog(it->path());
        return parity;
      }
      if (!ParseCommittedEnumsHeader(text, module, committed, error)) {
        parity.available = false;
        parity.reason = error;
        return parity;
      }
    }
  }
  if (!saw_umbrella && committed.empty()) {
    parity.available = false;
    parity.reason =
        "no committed schema_enums headers in " + PathForLog(committed_dir);
    return parity;
  }
  parity.available = true;
  std::map<std::string, const SchemaEnumDecl *> emitted;
  std::map<std::string, std::string> emitted_width;
  for (const SchemaEnumModule &module : tables.modules) {
    for (const SchemaEnumDecl &decl : module.enums) {
      const std::string fqn =
          "dota::schema_enum::" + module.module + "::" + decl.name;
      emitted[fqn] = &decl;
      emitted_width[fqn] = decl.underlying;
    }
  }
  parity.committed = committed.size();
  parity.emitted = emitted.size();
  std::set<std::string> committed_keys;
  for (const auto &[fqn, row] : committed) {
    (void)row;
    committed_keys.insert(fqn);
  }
  std::vector<std::string> emitted_keys;
  emitted_keys.reserve(emitted.size());
  for (const auto &[fqn, decl] : emitted) {
    (void)decl;
    emitted_keys.push_back(fqn);
  }
  for (const std::string &key : emitted_keys) {
    if (committed_keys.count(key) == 0) {
      ++parity.extra;
      if (parity.mismatches.size() < 12) {
        parity.mismatches.push_back("extra: " + key);
      }
    }
  }
  {
    std::set<std::string> emitted_set(emitted_keys.begin(), emitted_keys.end());
    for (const std::string &key : committed_keys) {
      if (emitted_set.count(key) == 0) {
        ++parity.missing;
        if (parity.mismatches.size() < 12) {
          parity.mismatches.push_back("missing: " + key);
        }
      }
    }
  }
  for (const auto &[fqn, decl_ptr] : emitted) {
    const auto found = committed.find(fqn);
    if (found == committed.end()) {
      continue;
    }
    ++parity.compared;
    const bool ok = found->second.members == decl_ptr->members.size() &&
                    found->second.width == emitted_width[fqn];
    if (ok) {
      ++parity.matched;
    } else {
      ++parity.mismatched;
      if (parity.mismatches.size() < 12) {
        parity.mismatches.push_back(fqn + ": members/width mismatch (dump=" +
                                    std::to_string(decl_ptr->members.size()) +
                                    "/" + emitted_width[fqn] + ", committed=" +
                                    std::to_string(found->second.members) +
                                    "/" + found->second.width + ")");
      }
    }
  }
  return parity;
}

} // namespace fentanyl::codegen
