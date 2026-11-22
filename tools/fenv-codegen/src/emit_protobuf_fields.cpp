#include "fentanyl/codegen/emit_protobuf_fields.hpp"

// Protobuf field constants (dump `_protobuf/*.hpp` -> dota::proto::*_fields).
//
// The rules are the reference generator's
// (tools/gen_domain_sdk.py write_protobuf_fields_header) applied to the dump
// tree: `sdk/client/_protobuf` + `sdk/server/_protobuf`, first file wins per
// basename (sorted scan), `namespace <Msg>_fields { constexpr int ...; }`
// rows only. Duplicate message namespaces keep the first; duplicate const
// names within a message are `_`-suffixed until unique.
//
// No input order leaks: basenames are sorted, namespaces are sorted before
// emission, consts keep dump order (deduped deterministically).

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <map>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "fentanyl/codegen/text_io.hpp"

namespace fentanyl::codegen {
namespace {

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

bool IsValidIdentChar(char c) {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
         (c >= '0' && c <= '9') || c == '_';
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
    if (!IsValidIdentChar(c)) {
      return false;
    }
  }
  return true;
}

bool IsIdentCharForConst(char c) {
  return IsValidIdentChar(c);
}

std::int64_t ParseSigned(const std::string &text, bool &ok) {
  std::string num = text;
  while (!num.empty() &&
         (num.back() == ' ' || num.back() == '\t' || num.back() == '\r')) {
    num.pop_back();
  }
  std::size_t at = 0;
  while (at < num.size() && (num[at] == ' ' || num[at] == '\t')) {
    ++at;
  }
  bool negative = false;
  if (at < num.size() && (num[at] == '+' || num[at] == '-')) {
    negative = num[at] == '-';
    ++at;
  }
  int base = 10;
  if (at + 2 <= num.size() && num[at] == '0' &&
      (num[at + 1] == 'x' || num[at + 1] == 'X')) {
    base = 16;
    at += 2;
  }
  std::uint64_t magnitude = 0;
  bool any = false;
  for (; at < num.size(); ++at) {
    const char c = num[at];
    int digit = -1;
    if (c >= '0' && c <= '9') {
      digit = c - '0';
    } else if (base == 16 && c >= 'a' && c <= 'f') {
      digit = c - 'a' + 10;
    } else if (base == 16 && c >= 'A' && c <= 'F') {
      digit = c - 'A' + 10;
    } else {
      ok = false;
      return 0;
    }
    if (digit >= base) {
      ok = false;
      return 0;
    }
    magnitude = magnitude * static_cast<std::uint64_t>(base) +
                static_cast<std::uint64_t>(digit);
    any = true;
  }
  if (!any) {
    ok = false;
    return 0;
  }
  ok = true;
  if (!negative) {
    return static_cast<std::int64_t>(magnitude);
  }
  if (magnitude == 9223372036854775808ull) {
    return -9223372036854775807LL - 1;
  }
  return -static_cast<std::int64_t>(magnitude);
}

void AppendI32(std::string &out, std::int32_t value) {
  char buffer[24] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "%d",
                                    static_cast<int>(value));
  if (written > 0) {
    out.append(buffer, static_cast<std::size_t>(written));
  }
}

void AppendU64(std::string &out, std::uint64_t value) {
  char buffer[24] = {};
  const int written = std::snprintf(buffer, sizeof(buffer), "%llu",
                                    static_cast<unsigned long long>(value));
  if (written > 0) {
    out.append(buffer, static_cast<std::size_t>(written));
  }
}

// Parses every `namespace <X>_fields { ... }` block; each block contributes
// its `constexpr int <name> = <value>;` rows (first occurrence wins per
// name before `_`-suffix dedupe, mirroring the reference generator).
void ParseMessageBlocks(const std::string &text,
                        std::vector<ProtobufMessage> &out,
                        std::map<std::string, std::int64_t> &skips) {
  std::size_t at = 0;
  while (at < text.size()) {
    const std::size_t ns_at = text.find("namespace", at);
    if (ns_at == std::string::npos) {
      break;
    }
    std::size_t cursor = ns_at + 9;
    while (cursor < text.size() &&
           (text[cursor] == ' ' || text[cursor] == '\t' ||
            text[cursor] == '\n' || text[cursor] == '\r')) {
      ++cursor;
    }
    std::string ns;
    while (cursor < text.size() && IsIdentCharForConst(text[cursor])) {
      ns.push_back(text[cursor]);
      ++cursor;
    }
    while (cursor < text.size() &&
           (text[cursor] == ' ' || text[cursor] == '\t' ||
            text[cursor] == '\n' || text[cursor] == '\r')) {
      ++cursor;
    }
    if (ns.empty() || ns.size() < 8 ||
        ns.substr(ns.size() - 7) != "_fields" || cursor >= text.size() ||
        text[cursor] != '{') {
      at = ns_at + 9;
      continue;
    }
    // Find the matching close brace (no nesting inside these blocks).
    const std::size_t body_begin = cursor + 1;
    const std::size_t body_end = text.find('}', body_begin);
    if (body_end == std::string::npos) {
      break;
    }
    const std::string_view body =
        std::string_view(text).substr(body_begin, body_end - body_begin);
    ProtobufMessage message;
    message.ns = ns;
    std::set<std::string> seen;
    std::size_t scan = 0;
    while (scan < body.size()) {
      const std::size_t decl = body.find("constexpr", scan);
      if (decl == std::string_view::npos) {
        break;
      }
      std::size_t pos = decl + 9;
      while (pos < body.size() &&
             (body[pos] == ' ' || body[pos] == '\t' ||
              body[pos] == '\n' || body[pos] == '\r')) {
        ++pos;
      }
      constexpr std::string_view kInt = "int";
      if (body.substr(pos, kInt.size()) != kInt) {
        scan = decl + 9;
        continue;
      }
      pos += kInt.size();
      while (pos < body.size() &&
             (body[pos] == ' ' || body[pos] == '\t' ||
              body[pos] == '\n' || body[pos] == '\r')) {
        ++pos;
      }
      std::string cname;
      while (pos < body.size() && IsIdentCharForConst(body[pos])) {
        cname.push_back(body[pos]);
        ++pos;
      }
      while (pos < body.size() &&
             (body[pos] == ' ' || body[pos] == '\t' ||
              body[pos] == '\n' || body[pos] == '\r')) {
        ++pos;
      }
      if (cname.empty() || pos >= body.size() || body[pos] != '=') {
        scan = decl + 9;
        continue;
      }
      ++pos;
      const std::size_t semi = body.find(';', pos);
      if (semi == std::string_view::npos) {
        break;
      }
      const std::string value_text =
          std::string(body.substr(pos, semi - pos));
      bool ok = false;
      const std::int64_t parsed = ParseSigned(value_text, ok);
      if (!ok || parsed < -2147483648LL || parsed > 2147483647LL) {
        ++skips["protobuf_const_unparsable"];
        scan = semi + 1;
        continue;
      }
      std::string safe = SanitizeProtobufIdent(cname);
      if (!IsValidIdentifier(safe)) {
        ++skips["protobuf_const_name_invalid"];
        scan = semi + 1;
        continue;
      }
      if (!seen.insert(safe).second) {
        // Same name twice in one message (reference behavior is
        // first-wins-then-suffix; the pre-suffix set tracks that).
        ++skips["protobuf_const_duplicate"];
      }
      std::string unique = safe;
      while (true) {
        bool taken = false;
        for (const ProtobufFieldConst &row : message.consts) {
          if (row.name == unique) {
            taken = true;
            break;
          }
        }
        if (!taken) {
          break;
        }
        unique.push_back('_');
      }
      ProtobufFieldConst row;
      row.name = unique;
      row.value = static_cast<std::int32_t>(parsed);
      message.consts.push_back(std::move(row));
      scan = semi + 1;
    }
    if (message.consts.empty()) {
      ++skips["protobuf_message_empty"];
    } else {
      out.push_back(std::move(message));
    }
    at = body_end + 1;
  }
}

} // namespace

std::string SanitizeProtobufIdent(std::string_view raw) {
  std::string out;
  out.reserve(raw.size());
  for (const char c : raw) {
    if (IsValidIdentChar(c)) {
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

bool ParseProtobufFieldsFile(const fs::path &path,
                             std::vector<ProtobufMessage> &out,
                             std::map<std::string, std::int64_t> &skips,
                             std::string &error) {
  std::string text;
  if (!ReadTextFileUtf8(path, text, error)) {
    return false;
  }
  ParseMessageBlocks(text, out, skips);
  return true;
}

ProtobufFieldTables BuildProtobufFieldTables(const fs::path &dump_dir,
                                             const fs::path &repo_root) {
  (void)repo_root;
  ProtobufFieldTables tables;
  tables.source = "none";
  if (dump_dir.empty()) {
    ++tables.skips["protobuf_input_missing"];
    tables.counts["protobuf_messages"] = 0;
    tables.counts["protobuf_consts"] = 0;
    return tables;
  }
  // dump_dir/sdk/{client,server}/_protobuf/*.hpp, sorted, first wins.
  std::map<std::string, fs::path> target_files;
  for (const char *side : {"client", "server"}) {
    const fs::path dir = dump_dir / "sdk" / side / "_protobuf";
    if (!PathIsDirectory(dir)) {
      continue;
    }
    std::error_code iter_error;
    fs::directory_iterator it(dir, iter_error);
    const fs::directory_iterator end;
    if (iter_error) {
      ++tables.skips["protobuf_dir_unreadable"];
      continue;
    }
    for (; it != end; it.increment(iter_error)) {
      if (iter_error) {
        iter_error.clear();
        continue;
      }
      std::error_code file_error;
      if (!it->is_regular_file(file_error) || file_error) {
        continue;
      }
      if (it->path().extension() != ".hpp") {
        continue;
      }
      const std::string base = it->path().filename().generic_string();
      if (target_files.count(base) == 0) {
        target_files[base] = it->path();
      } else {
        ++tables.skips["protobuf_basename_duplicate"];
      }
    }
  }
  if (target_files.empty()) {
    ++tables.skips["protobuf_input_missing"];
    tables.counts["protobuf_messages"] = 0;
    tables.counts["protobuf_consts"] = 0;
    return tables;
  }
  tables.source = "dump_sdk_protobuf";
  std::set<std::string> seen_namespaces;
  for (const auto &[base, path] : target_files) {
    (void)base;
    std::vector<ProtobufMessage> parsed;
    std::string error;
    if (!ParseProtobufFieldsFile(path, parsed, tables.skips, error)) {
      ++tables.skips["protobuf_file_unreadable"];
      continue;
    }
    for (ProtobufMessage &message : parsed) {
      if (!seen_namespaces.insert(message.ns).second) {
        ++tables.skips["protobuf_namespace_duplicate"];
        continue;
      }
      tables.messages.push_back(std::move(message));
    }
  }
  std::sort(tables.messages.begin(), tables.messages.end(),
            [](const ProtobufMessage &lhs, const ProtobufMessage &rhs) {
              return lhs.ns < rhs.ns;
            });
  std::int64_t consts = 0;
  for (const ProtobufMessage &message : tables.messages) {
    consts += static_cast<std::int64_t>(message.consts.size());
  }
  tables.counts["protobuf_messages"] =
      static_cast<std::int64_t>(tables.messages.size());
  tables.counts["protobuf_consts"] = consts;
  return tables;
}

bool ProtobufFieldTablesHaveEvidence(const ProtobufFieldTables &tables) {
  return !tables.messages.empty();
}

bool RenderProtobufFields(const ProtobufFieldTables &tables, std::string &out,
                          std::string &error) {
  (void)error;
  out.clear();
  if (!ProtobufFieldTablesHaveEvidence(tables)) {
    error = "refusing to render an empty protobuf field registry";
    return false;
  }
  out += "#pragma once\n";
  out += "\n";
  out += "// Auto-generated by fenv-codegen --emit protobuf-fields (C++20, no "
         "Python).\n";
  out += "// ALL protobuf message field constants.\n";
  out += "\n";
  out += "namespace dota::proto {\n";
  out += "\n";
  for (const ProtobufMessage &message : tables.messages) {
    out += "namespace ";
    out += message.ns;
    out += " {\n";
    for (const ProtobufFieldConst &row : message.consts) {
      out += "    inline constexpr int ";
      out += row.name;
      out += " = ";
      AppendI32(out, row.value);
      out += ";\n";
    }
    out += "} // namespace ";
    out += message.ns;
    out += "\n";
    out += "\n";
  }
  out += "} // namespace dota::proto\n";
  return true;
}

bool WriteProtobufFieldsArtifact(const ProtobufFieldTables &tables,
                                 const fs::path &out_dir,
                                 std::size_t &bytes_written,
                                 std::string &error) {
  bytes_written = 0;
  std::string text;
  if (!RenderProtobufFields(tables, text, error)) {
    return false;
  }
  if (!WriteFileBytes(out_dir / kProtobufFieldsArtifactName, text, error)) {
    return false;
  }
  bytes_written = text.size();
  return true;
}

// ---------------------------------------------------------------------------
// Parity
// ---------------------------------------------------------------------------

namespace {

bool ParseCommittedProtobuf(const std::string &text,
                            std::map<std::string, ProtobufMessage> &out) {
  std::size_t at = 0;
  while (at < text.size()) {
    const std::size_t ns_at = text.find("namespace", at);
    if (ns_at == std::string::npos) {
      break;
    }
    std::size_t cursor = ns_at + 9;
    while (cursor < text.size() &&
           (text[cursor] == ' ' || text[cursor] == '\t' ||
            text[cursor] == '\n' || text[cursor] == '\r')) {
      ++cursor;
    }
    std::string ns;
    while (cursor < text.size() && IsIdentCharForConst(text[cursor])) {
      ns.push_back(text[cursor]);
      ++cursor;
    }
    while (cursor < text.size() &&
           (text[cursor] == ' ' || text[cursor] == '\t' ||
            text[cursor] == '\n' || text[cursor] == '\r')) {
      ++cursor;
    }
    if (ns.empty() || ns == "proto" || cursor >= text.size() ||
        text[cursor] != '{') {
      at = ns_at + 9;
      continue;
    }
    const std::size_t body_begin = cursor + 1;
    // Match the closing brace of the message namespace: the committed file
    // has one `} // namespace <ns>` per message and a final
    // `} // namespace dota::proto`, so the first `}` at line start wins.
    std::size_t body_end = std::string::npos;
    std::size_t scan = body_begin;
    while (scan < text.size()) {
      const std::size_t close = text.find('}', scan);
      if (close == std::string::npos) {
        break;
      }
      body_end = close;
      break;
    }
    if (body_end == std::string::npos) {
      break;
    }
    if (ns.size() >= 7 && ns.substr(ns.size() - 7) == "_fields") {
      const std::string_view body =
          std::string_view(text).substr(body_begin, body_end - body_begin);
      ProtobufMessage message;
      message.ns = ns;
      std::size_t decl = 0;
      while (decl < body.size()) {
        const std::size_t line_at = body.find("inline constexpr int ", decl);
        if (line_at == std::string_view::npos) {
          break;
        }
        std::size_t pos = line_at + 21;
        std::string cname;
        while (pos < body.size() && IsIdentCharForConst(body[pos])) {
          cname.push_back(body[pos]);
          ++pos;
        }
        while (pos < body.size() &&
               (body[pos] == ' ' || body[pos] == '\t')) {
          ++pos;
        }
        if (cname.empty() || pos >= body.size() || body[pos] != '=') {
          decl = line_at + 21;
          continue;
        }
        ++pos;
        const std::size_t semi = body.find(';', pos);
        if (semi == std::string_view::npos) {
          break;
        }
        bool ok = false;
        const std::int64_t parsed =
            ParseSigned(std::string(body.substr(pos, semi - pos)), ok);
        if (ok && parsed >= -2147483648LL && parsed <= 2147483647LL) {
          ProtobufFieldConst row;
          row.name = cname;
          row.value = static_cast<std::int32_t>(parsed);
          message.consts.push_back(std::move(row));
        }
        decl = semi + 1;
      }
      out[ns] = std::move(message);
    }
    at = body_end + 1;
  }
  return true;
}

} // namespace

ProtobufParity
CheckCommittedProtobufParity(const ProtobufFieldTables &tables,
                             const fs::path &committed_path) {
  ProtobufParity parity;
  std::string text;
  std::string error;
  if (!ReadTextFileUtf8(committed_path, text, error)) {
    parity.available = false;
    parity.reason = "cannot read committed " + PathForLog(committed_path);
    return parity;
  }
  std::map<std::string, ProtobufMessage> committed;
  ParseCommittedProtobuf(text, committed);
  if (committed.empty()) {
    parity.available = false;
    parity.reason =
        "no protobuf message namespaces in " + PathForLog(committed_path);
    return parity;
  }
  parity.available = true;
  std::map<std::string, const ProtobufMessage *> emitted;
  for (const ProtobufMessage &message : tables.messages) {
    emitted[message.ns] = &message;
  }
  parity.committed = committed.size();
  parity.emitted = emitted.size();
  std::set<std::string> committed_keys;
  for (const auto &[ns, message] : committed) {
    (void)message;
    committed_keys.insert(ns);
  }
  for (const auto &[ns, message] : emitted) {
    (void)message;
    if (committed_keys.count(ns) == 0) {
      ++parity.extra;
    }
  }
  {
    std::set<std::string> emitted_set;
    for (const auto &[ns, message] : emitted) {
      (void)message;
      emitted_set.insert(ns);
    }
    for (const std::string &key : committed_keys) {
      if (emitted_set.count(key) == 0) {
        ++parity.missing;
      }
    }
  }
  for (const auto &[ns, message] : emitted) {
    const auto it = committed.find(ns);
    if (it == committed.end()) {
      continue;
    }
    ++parity.compared;
    bool ok = it->second.consts.size() == message->consts.size();
    if (ok) {
      for (std::size_t i = 0; i < message->consts.size(); ++i) {
        if (it->second.consts[i].name != message->consts[i].name ||
            it->second.consts[i].value != message->consts[i].value) {
          ok = false;
          break;
        }
      }
    }
    if (ok) {
      ++parity.matched;
    } else {
      ++parity.mismatched;
      if (parity.mismatches.size() < 12) {
        parity.mismatches.push_back(
            ns + ": consts mismatch (dump=" +
            std::to_string(message->consts.size()) + ", committed=" +
            std::to_string(it->second.consts.size()) + ")");
      }
    }
  }
  return parity;
}

} // namespace fentanyl::codegen
