#include "fentanyl/codegen/json_io.hpp"

#include <charconv>
#include <cstddef>
#include <cstdint>
#include <string>

#include "fentanyl/codegen/utf8.hpp"

namespace fentanyl::codegen {
namespace {

constexpr char kHex[] = "0123456789abcdef";

void AppendUnicodeEscape(std::string &out, std::uint32_t cp) {
  if (cp <= 0xFFFF) {
    out.append("\\u");
    for (int shift = 12; shift >= 0; shift -= 4) {
      out.push_back(kHex[(cp >> shift) & 0xF]);
    }
    return;
  }
  const std::uint32_t adjusted = cp - 0x10000;
  const std::uint32_t high = 0xD800 + (adjusted >> 10);
  const std::uint32_t low = 0xDC00 + (adjusted & 0x3FF);
  AppendUnicodeEscape(out, high);
  AppendUnicodeEscape(out, low);
}

// Python json.dumps(ensure_ascii=True) escaping.
void AppendEscapedString(std::string &out, const std::string &text) {
  out.push_back('"');
  std::size_t i = 0;
  while (i < text.size()) {
    const std::uint8_t c = static_cast<std::uint8_t>(text[i]);
    if (c == '"') {
      out.append("\\\"");
      ++i;
      continue;
    }
    if (c == '\\') {
      out.append("\\\\");
      ++i;
      continue;
    }
    switch (c) {
    case '\b':
      out.append("\\b");
      ++i;
      continue;
    case '\f':
      out.append("\\f");
      ++i;
      continue;
    case '\n':
      out.append("\\n");
      ++i;
      continue;
    case '\r':
      out.append("\\r");
      ++i;
      continue;
    case '\t':
      out.append("\\t");
      ++i;
      continue;
    default:
      break;
    }
    if (c >= 0x20 && c <= 0x7E) {
      out.push_back(static_cast<char>(c));
      ++i;
      continue;
    }
    std::uint32_t cp = 0;
    if (c < 0x80) {
      // Control character: same four-hex-digit form Python uses.
      AppendUnicodeEscape(out, c);
      ++i;
      continue;
    }
    const auto decoded = DecodeUtf8At(text, i);
    if (!decoded.valid) {
      AppendUnicodeEscape(out, 0xFFFD);
      ++i;
      continue;
    }
    cp = decoded.value;
    AppendUnicodeEscape(out, cp);
    i += decoded.length;
  }
  out.push_back('"');
}

void AppendIndent(std::string &out, int depth) {
  out.append(static_cast<std::size_t>(depth) * 2, ' ');
}

void AppendInteger(std::string &out, long long value) {
  char buffer[32];
  const auto result = std::to_chars(buffer, buffer + sizeof(buffer), value);
  out.append(buffer, result.ptr);
}

void AppendUnsigned(std::string &out, unsigned long long value) {
  char buffer[32];
  const auto result = std::to_chars(buffer, buffer + sizeof(buffer), value);
  out.append(buffer, result.ptr);
}

bool RenderValue(const Json &value, int depth, std::string &out,
                 std::string &error) {
  if (value.is_null()) {
    out.append("null");
    return true;
  }
  if (value.is_boolean()) {
    out.append(value.get<bool>() ? "true" : "false");
    return true;
  }
  if (value.is_number_unsigned()) {
    AppendUnsigned(out, value.get<unsigned long long>());
    return true;
  }
  if (value.is_number_integer()) {
    AppendInteger(out, value.get<long long>());
    return true;
  }
  if (value.is_number_float()) {
    error = "manifest v2 allows integers only, found a floating-point value";
    return false;
  }
  if (value.is_string()) {
    AppendEscapedString(out, value.get_ref<const std::string &>());
    return true;
  }
  if (value.is_array()) {
    const auto &items = value.get_ref<const Json::array_t &>();
    if (items.empty()) {
      out.append("[]");
      return true;
    }
    out.append("[\n");
    for (std::size_t i = 0; i < items.size(); ++i) {
      AppendIndent(out, depth + 1);
      if (!RenderValue(items[i], depth + 1, out, error)) {
        return false;
      }
      if (i + 1 != items.size()) {
        out.push_back(',');
      }
      out.push_back('\n');
    }
    AppendIndent(out, depth);
    out.push_back(']');
    return true;
  }
  if (value.is_object()) {
    const auto &items = value.get_ref<const Json::object_t &>();
    if (items.empty()) {
      out.append("{}");
      return true;
    }
    out.append("{\n");
    std::size_t index = 0;
    for (const auto &[key, child] : items) {
      AppendIndent(out, depth + 1);
      AppendEscapedString(out, key);
      out.append(": ");
      if (!RenderValue(child, depth + 1, out, error)) {
        return false;
      }
      if (++index != items.size()) {
        out.push_back(',');
      }
      out.push_back('\n');
    }
    AppendIndent(out, depth);
    out.push_back('}');
    return true;
  }
  error = "unsupported JSON value kind";
  return false;
}

} // namespace

bool RenderJson(const Json &value, std::string &out, std::string &error) {
  out.clear();
  if (!RenderValue(value, 0, out, error)) {
    out.clear();
    return false;
  }
  out.push_back('\n');
  return true;
}

bool ParseJson(std::string_view text, Json &out) {
  auto parsed = Json::parse(text.begin(), text.end(), nullptr, false);
  if (parsed.is_discarded()) {
    return false;
  }
  out = std::move(parsed);
  return true;
}

} // namespace fentanyl::codegen
