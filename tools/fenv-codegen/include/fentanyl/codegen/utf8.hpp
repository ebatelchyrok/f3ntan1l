#pragma once
#ifndef FENTANYL_CODEGEN_UTF8_HPP
#define FENTANYL_CODEGEN_UTF8_HPP

// Minimal UTF-8 handling shared by the text loaders and the manifest writer.
//
// The prototype reads every text input with Python's `utf-8` codec and
// `errors="ignore"`, i.e. invalid sequences are dropped before they can reach
// the manifest. SanitizeUtf8 reproduces that: strictly valid sequences are
// copied verbatim, invalid bytes are skipped one at a time (resynchronising
// like Python's decoder). The decoder also rejects overlongs, UTF-16 surrogates
// and code points above U+10FFFF.

#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>

namespace fentanyl::codegen {

struct Utf8CodePoint {
  std::uint32_t value = 0;
  std::size_t length = 0;
  bool valid = false;
};

inline Utf8CodePoint DecodeUtf8At(std::string_view text, std::size_t at) {
  if (at >= text.size()) {
    return {};
  }
  const auto byte = [&text](std::size_t index) {
    return static_cast<std::uint8_t>(text[index]);
  };
  const std::uint8_t lead = byte(at);
  if (lead < 0x80) {
    return {lead, 1, true};
  }
  std::size_t need = 0;
  std::uint32_t value = 0;
  if ((lead & 0xE0) == 0xC0) {
    need = 1;
    value = lead & 0x1F;
  } else if ((lead & 0xF0) == 0xE0) {
    need = 2;
    value = lead & 0x0F;
  } else if ((lead & 0xF8) == 0xF0) {
    need = 3;
    value = lead & 0x07;
  } else {
    return {};
  }
  if (need > text.size() - at - 1) {
    return {};
  }
  for (std::size_t i = 1; i <= need; ++i) {
    const std::uint8_t cont = byte(at + i);
    if ((cont & 0xC0) != 0x80) {
      return {};
    }
    value = (value << 6) | (cont & 0x3F);
  }
  if ((need == 1 && value < 0x80) || (need == 2 && value < 0x800) ||
      (need == 3 && value < 0x10000) || value > 0x10FFFF ||
      (value >= 0xD800 && value <= 0xDFFF)) {
    return {};
  }
  return {value, need + 1, true};
}

inline std::string SanitizeUtf8(std::string_view raw) {
  std::string out;
  out.reserve(raw.size());
  std::size_t i = 0;
  while (i < raw.size()) {
    const auto decoded = DecodeUtf8At(raw, i);
    if (!decoded.valid) {
      ++i; // errors="ignore": drop the offending byte, keep scanning.
      continue;
    }
    out.append(raw.substr(i, decoded.length));
    i += decoded.length;
  }
  return out;
}

} // namespace fentanyl::codegen

#endif // FENTANYL_CODEGEN_UTF8_HPP
