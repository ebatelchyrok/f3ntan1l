#pragma once
#ifndef FENTANYL_CODEGEN_SURFACE_DETAIL_HPP
#define FENTANYL_CODEGEN_SURFACE_DETAIL_HPP

// Shared derivation rules for the schema surface emitters (src-local).
//
// Both surfaces name schema fields by their dump spelling, so both need the
// same two reference-generator rules: the FieldId identifier
// (schema_field_ident: dump spelling, `_`-suffixed on a keyword/macro clash)
// and, for the script surface, the default alias derivation
// (field_to_method_name with empty reserved/used sets: longest-prefix strip
// plus PascalCase). This header is the single C++ spelling of those rules.

#include <string>
#include <string_view>

namespace fentanyl::codegen::surface_detail {

// FIELD_PREFIXES in tools/gen_domain_sdk.py (longest match wins; the table is
// already ordered longest-first within each initial letter).
inline constexpr std::string_view kFieldPrefixes[] = {
    "m_fl", "m_fn", "m_vec", "m_ang", "m_str", "m_isz", "m_un",
    "m_us", "m_ub", "m_ul", "m_ll",  "m_ch",  "m_sz",  "m_q",
    "m_v",  "m_f",  "m_n",  "m_i",   "m_b",   "m_h",   "m_u",
    "m_e",  "m_p",  "m_s",  "m_c",   "m_",
};

// CPP_KEYWORDS_AND_WIN_MACROS in tools/gen_domain_sdk.py (the spelling the
// reference schema_field_ident consults).
inline constexpr std::string_view kKeywordsAndMacros[] = {
    "alignas", "alignof", "and",      "and_eq",   "asm",      "auto",
    "bitand",  "bitor",   "bool",     "break",    "case",     "catch",
    "char",    "char8_t", "char16_t", "char32_t", "class",    "compl",
    "concept", "const",   "consteval", "constexpr", "constinit", "const_cast",
    "continue", "co_await", "co_return", "co_yield", "decltype", "default",
    "delete",  "do",      "double",   "dynamic_cast", "else", "enum",
    "explicit", "export", "extern",   "false",    "float",    "for",
    "friend",  "goto",    "if",       "inline",   "int",      "long",
    "mutable", "namespace", "new",    "noexcept", "not",      "not_eq",
    "nullptr", "operator", "or",      "or_eq",    "private",  "protected",
    "public",  "register", "reinterpret_cast", "requires", "return", "short",
    "signed",  "sizeof",  "static",   "static_assert", "static_cast", "struct",
    "switch",  "template", "this",    "thread_local", "throw", "true",
    "try",     "typedef", "typeid",   "typename", "union",    "unsigned",
    "using",   "virtual", "void",     "volatile", "wchar_t",  "while",
    "xor",     "xor_eq",  "min",      "max",      "near",     "far",
    "IN",      "OUT",     "OPTIONAL", "TRUE",     "FALSE",    "DELETE",
    "ERROR",   "interface", "small",  "DOMAIN",   "STRICT",   "VOID",
};

inline bool IsKeywordOrMacro(std::string_view name) noexcept {
  for (const std::string_view keyword : kKeywordsAndMacros) {
    if (keyword == name) {
      return true;
    }
  }
  return false;
}

inline bool IsIdentChar(char c) noexcept {
  return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
         (c >= '0' && c <= '9') || c == '_';
}

inline bool IsValidIdent(std::string_view text) noexcept {
  if (text.empty()) {
    return false;
  }
  const char first = text.front();
  const bool first_ok = (first >= 'A' && first <= 'Z') ||
                        (first >= 'a' && first <= 'z') || first == '_';
  if (!first_ok) {
    return false;
  }
  for (const char c : text) {
    if (!IsIdentChar(c)) {
      return false;
    }
  }
  return true;
}

// schema_field_ident(): the dump spelling, `_`-suffixed on a keyword clash,
// never renamed.
inline std::string SurfaceFieldIdent(std::string_view name) {
  std::string ident(name);
  if (IsKeywordOrMacro(name)) {
    ident.push_back('_');
  }
  return ident;
}

// field_to_method_name() with empty reserved/used sets (the reference calls it
// once per raw field with fresh sets, so no cross-field uniqueness applies at
// derivation time; collisions are filtered by the caller instead).
inline std::string DeriveDefaultAlias(std::string_view raw) {
  std::string_view stem = raw;
  for (const std::string_view prefix : kFieldPrefixes) {
    if (stem.size() > prefix.size() &&
        stem.substr(0, prefix.size()) == prefix) {
      stem = stem.substr(prefix.size());
      break;
    }
  }
  // PascalCase over `_`-separated parts (re.split(r"_+", s) minus empties).
  std::string alias;
  std::size_t i = 0;
  while (i < stem.size()) {
    while (i < stem.size() && stem[i] == '_') {
      ++i;
    }
    const std::size_t begin = i;
    while (i < stem.size() && stem[i] != '_') {
      ++i;
    }
    if (i == begin) {
      break;
    }
    {
      char head = stem[begin];
      if (head >= 'a' && head <= 'z') {
        head = static_cast<char>(head - 'a' + 'A');
      }
      alias.push_back(head);
      alias.append(stem.substr(begin + 1, i - begin - 1));
    }
  }
  if (alias.empty()) {
    return "Field_" + std::string(raw);
  }
  // Empty reserved/used sets: only the keyword/macro guard and the
  // leading-digit guard from pick_unique_method can fire.
  if (IsKeywordOrMacro(alias) ||
      (alias.front() >= '0' && alias.front() <= '9')) {
    std::string_view stripped = raw;
    if (stripped.size() > 2 && stripped[0] == 'm' && stripped[1] == '_') {
      stripped.remove_prefix(2);
    }
    std::string fallback = "Field_";
    bool part_open = false;
    for (std::size_t k = 0; k <= stripped.size(); ++k) {
      const bool sep = k == stripped.size() || stripped[k] == '_';
      if (sep) {
        part_open = false;
        continue;
      }
      if (!part_open) {
        char head = stripped[k];
        if (head >= 'a' && head <= 'z') {
          head = static_cast<char>(head - 'a' + 'A');
        }
        fallback.push_back(head);
        part_open = true;
      } else {
        fallback.push_back(stripped[k]);
      }
    }
    return fallback;
  }
  return alias;
}

} // namespace fentanyl::codegen::surface_detail

#endif // FENTANYL_CODEGEN_SURFACE_DETAIL_HPP
