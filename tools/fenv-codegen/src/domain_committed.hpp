#pragma once
#ifndef FENTANYL_CODEGEN_DOMAIN_COMMITTED_HPP
#define FENTANYL_CODEGEN_DOMAIN_COMMITTED_HPP

// Read-only helpers for comparing a generated domain fragment with the
// committed sdk/include/dota/generated headers. Everything here tolerates the
// exact spelling the reference generator emits (four-space indent, `ItemId::X`
// references, `{ItemId{}, ...}` padding, `0x0000u` masks, `"name"` literals).

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "fentanyl/codegen/emit_domain.hpp"
#include "fentanyl/codegen/text_io.hpp"

namespace fentanyl::codegen::domain_detail {

// Drops `//` comments and blank lines; keeps the remaining code surface.
inline std::vector<std::string> CodeLines(std::string_view text) {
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
    const std::size_t first = line.find_first_not_of(" \t");
    const std::string_view trimmed = first == std::string_view::npos
                                         ? std::string_view()
                                         : line.substr(first);
    if (!trimmed.empty() && trimmed.rfind("//", 0) != 0) {
      lines.emplace_back(trimmed);
    }
    if (end == text.size()) {
      break;
    }
    start = end + 1;
  }
  return lines;
}

// `std::size_t` from `std::array<RecipeSpec, 138>` style text.
inline std::size_t FindArraySize(std::string_view text,
                                 std::string_view needle) {
  const std::size_t at = text.find(needle);
  if (at == std::string_view::npos) {
    return 0;
  }
  std::size_t cursor = at + needle.size();
  std::size_t value = 0;
  bool any = false;
  while (cursor < text.size() && text[cursor] >= '0' && text[cursor] <= '9') {
    value = value * 10 + static_cast<std::size_t>(text[cursor] - '0');
    any = true;
    ++cursor;
  }
  return any ? value : 0;
}

// Code lines of one `struct NAME { ... };` block.
inline std::vector<std::string> StructBlockLines(std::string_view text,
                                                 std::string_view name) {
  std::vector<std::string> lines;
  const std::string needle = "struct " + std::string(name) + " {";
  const std::size_t at = text.find(needle);
  if (at == std::string_view::npos) {
    return lines;
  }
  std::size_t start = text.find('\n', at);
  if (start == std::string_view::npos) {
    return lines;
  }
  ++start;
  while (start < text.size()) {
    std::size_t end = text.find('\n', start);
    if (end == std::string_view::npos) {
      end = text.size();
    }
    const std::string_view line = text.substr(start, end - start);
    const std::size_t first = line.find_first_not_of(" \t");
    const std::string_view trimmed = first == std::string_view::npos
                                         ? std::string_view()
                                         : line.substr(first);
    if (trimmed.rfind("};", 0) == 0) {
      lines.emplace_back(trimmed);
      break;
    }
    if (!trimmed.empty() && trimmed.rfind("//", 0) != 0) {
      lines.emplace_back(trimmed);
    }
    if (end == text.size()) {
      break;
    }
    start = end + 1;
  }
  return lines;
}

inline bool LoadCommittedEnums(const fs::path &committed_dir,
                               CommittedEnumMap &out, std::string &error) {
  std::string text;
  if (!ReadTextFileUtf8(committed_dir / "domain_ids.gen.hpp", text, error)) {
    return false;
  }
  if (!ParseCommittedDomainEnums(NormalizeNewlines(text), out)) {
    error = "no enum class blocks in domain_ids.gen.hpp";
    return false;
  }
  return true;
}

inline std::map<std::string, std::uint32_t>
IdentHashes(const CommittedEnum &e) {
  std::map<std::string, std::uint32_t> out;
  for (const DomainRow &row : e.rows) {
    out.emplace(row.ident, row.hash);
  }
  return out;
}

inline std::map<std::string, std::uint32_t> IdentHashes(const DomainEnum &e) {
  std::map<std::string, std::uint32_t> out;
  for (const DomainRow &row : e.rows) {
    out.emplace(row.ident, row.hash);
  }
  return out;
}

// ---------------------------------------------------------------- tokenizer

inline void SkipWs(std::string_view text, std::size_t &pos) {
  while (pos < text.size() &&
         (text[pos] == ' ' || text[pos] == '\t' || text[pos] == '\r')) {
    ++pos;
  }
}

inline bool Expect(std::string_view text, std::size_t &pos, char expected) {
  SkipWs(text, pos);
  if (pos >= text.size() || text[pos] != expected) {
    return false;
  }
  ++pos;
  return true;
}

inline bool ReadIdent(std::string_view text, std::size_t &pos,
                      std::string &out) {
  SkipWs(text, pos);
  std::size_t begin = pos;
  while (pos < text.size()) {
    const char c = text[pos];
    const bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                    (c >= '0' && c <= '9') || c == '_';
    if (!ok) {
      break;
    }
    ++pos;
  }
  if (pos == begin) {
    return false;
  }
  out.assign(text.substr(begin, pos - begin));
  return true;
}

inline bool ReadUnsigned(std::string_view text, std::size_t &pos,
                         std::uint32_t &out) {
  SkipWs(text, pos);
  std::uint32_t value = 0;
  std::size_t digits = 0;
  std::size_t index = pos;
  while (index < text.size() && text[index] >= '0' && text[index] <= '9') {
    value = value * 10 + static_cast<std::uint32_t>(text[index] - '0');
    ++index;
    ++digits;
  }
  if (digits == 0) {
    return false;
  }
  pos = index;
  if (pos < text.size() && (text[pos] == 'u' || text[pos] == 'U')) {
    ++pos;
  }
  out = value;
  return true;
}

inline bool ReadHex(std::string_view text, std::size_t &pos,
                    std::uint32_t &out) {
  SkipWs(text, pos);
  if (pos + 2 > text.size() || text[pos] != '0' ||
      (text[pos + 1] != 'x' && text[pos + 1] != 'X')) {
    return false;
  }
  std::size_t index = pos + 2;
  std::uint32_t value = 0;
  std::size_t digits = 0;
  while (index < text.size()) {
    const char c = text[index];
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
    value = value * 16 + digit;
    ++index;
    ++digits;
  }
  if (digits == 0) {
    return false;
  }
  if (index < text.size() && (text[index] == 'u' || text[index] == 'U')) {
    ++index;
  }
  pos = index;
  out = value;
  return true;
}

inline bool ReadQuoted(std::string_view text, std::size_t &pos,
                       std::string &out) {
  if (!Expect(text, pos, '"')) {
    return false;
  }
  std::string value;
  while (pos < text.size()) {
    const char c = text[pos++];
    if (c == '\\' && pos < text.size()) {
      const char escaped = text[pos++];
      switch (escaped) {
      case 'n':
        value.push_back('\n');
        break;
      case 'r':
        value.push_back('\r');
        break;
      case 't':
        value.push_back('\t');
        break;
      case 'x': {
        if (pos + 2 <= text.size()) {
          unsigned byte = 0;
          bool ok = true;
          for (int k = 0; k < 2; ++k) {
            const char h = text[pos + static_cast<std::size_t>(k)];
            unsigned digit = 0;
            if (h >= '0' && h <= '9') {
              digit = static_cast<unsigned>(h - '0');
            } else if (h >= 'a' && h <= 'f') {
              digit = static_cast<unsigned>(h - 'a' + 10);
            } else if (h >= 'A' && h <= 'F') {
              digit = static_cast<unsigned>(h - 'A' + 10);
            } else {
              ok = false;
            }
            byte = byte * 16 + digit;
          }
          if (ok) {
            value.push_back(static_cast<char>(byte));
            pos += 2;
          }
        }
        break;
      }
      default:
        value.push_back(escaped);
        break;
      }
      continue;
    }
    if (c == '"') {
      out = std::move(value);
      return true;
    }
    value.push_back(c);
  }
  return false;
}

// `EnumName::Member`.
inline bool ReadEnumRef(std::string_view text, std::size_t &pos,
                        std::string_view enum_name, std::string &out) {
  SkipWs(text, pos);
  if (text.substr(pos, enum_name.size()) != enum_name) {
    return false;
  }
  pos += enum_name.size();
  if (!Expect(text, pos, ':')) {
    return false;
  }
  if (!Expect(text, pos, ':')) {
    return false;
  }
  return ReadIdent(text, pos, out);
}

struct SpecRow {
  std::string owner;                // ItemId / HeroId member
  std::vector<std::string> members; // ItemId / AbilityId members
  std::uint32_t count = 0;
  std::uint32_t value0 = 0; // consumed mask or facet name hash
  std::uint32_t value1 = 0; // recipe cost
  std::string name;         // facet name literal
};

// `{Member::A, Member::B, Member{}, ...}` padding-aware member list.
inline bool ReadMemberList(std::string_view line, std::size_t &pos,
                           std::string_view member_enum,
                           std::vector<std::string> &members) {
  if (!Expect(line, pos, '{')) {
    return false;
  }
  members.clear();
  for (;;) {
    SkipWs(line, pos);
    if (pos < line.size() && line[pos] == '}') {
      ++pos;
      return true;
    }
    const std::size_t pad_end = pos + member_enum.size() + 2;
    const bool padding = pad_end <= line.size() &&
                         line.substr(pos, member_enum.size()) == member_enum &&
                         line[pos + member_enum.size()] == '{' &&
                         line[pos + member_enum.size() + 1] == '}';
    if (padding) {
      pos = pad_end;
    } else {
      std::string ident;
      if (!ReadEnumRef(line, pos, member_enum, ident)) {
        return false;
      }
      members.push_back(std::move(ident));
    }
    SkipWs(line, pos);
    if (pos < line.size() && line[pos] == ',') {
      ++pos;
      continue;
    }
    if (pos < line.size() && line[pos] == '}') {
      ++pos;
      return true;
    }
    return false;
  }
}

// Parses `{Owner::X, {Member::A, Member{}, ...}, N, 0x0000u, 0u},` and its
// talent (`...}, 3},`) and facet (`{Owner::X, 0xHASHu, "name"},`) variants.
inline bool ParseSpecRow(std::string_view line, std::string_view owner_enum,
                         std::string_view member_enum, SpecRow &out) {
  std::size_t pos = 0;
  if (!Expect(line, pos, '{')) {
    return false;
  }
  if (!ReadEnumRef(line, pos, owner_enum, out.owner)) {
    return false;
  }
  if (!Expect(line, pos, ',')) {
    return false;
  }
  SkipWs(line, pos);
  if (pos < line.size() && line[pos] == '0') {
    // Facet row: {HeroId::X, 0xHASHu, "name"},
    std::uint32_t hash = 0;
    if (!ReadHex(line, pos, hash) || !Expect(line, pos, ',') ||
        !ReadQuoted(line, pos, out.name)) {
      return false;
    }
    out.value0 = hash;
    return Expect(line, pos, '}');
  }
  if (!ReadMemberList(line, pos, member_enum, out.members)) {
    return false;
  }
  if (!Expect(line, pos, ',') || !ReadUnsigned(line, pos, out.count)) {
    return false;
  }
  SkipWs(line, pos);
  if (pos < line.size() && line[pos] == ',') {
    ++pos;
    std::uint32_t mask = 0;
    if (!ReadHex(line, pos, mask)) {
      return false;
    }
    out.value0 = mask;
    if (!Expect(line, pos, ',') || !ReadUnsigned(line, pos, out.value1)) {
      return false;
    }
  }
  return Expect(line, pos, '}');
}

} // namespace fentanyl::codegen::domain_detail

#endif // FENTANYL_CODEGEN_DOMAIN_COMMITTED_HPP
