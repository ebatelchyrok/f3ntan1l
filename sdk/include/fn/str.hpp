#pragma once

// fn:: string utilities for COFF/.obj plugins.
// Header-only, no allocations, no CRT/STL strings, independent of
// CrtApi::FormatStr. All views borrow the caller buffer.

#include "fn/core_stl.hpp"

#include <cstdint>
#include <limits>
#include <span>
#include <string_view>
#include <type_traits>

namespace fn {

enum class ParseError : uint8_t { Empty = 0, InvalidChar = 1, Overflow = 2 };

// ---- trimming / matching (constexpr, view-only) ----

constexpr std::string_view
TrimLeft(std::string_view s, std::string_view chars = " \t\r\n") noexcept {
  size_t i = 0;
  while (i < s.size() && chars.find(s[i]) != std::string_view::npos)
    ++i;
  return s.substr(i);
}

constexpr std::string_view
TrimRight(std::string_view s, std::string_view chars = " \t\r\n") noexcept {
  size_t n = s.size();
  while (n > 0 && chars.find(s[n - 1]) != std::string_view::npos)
    --n;
  return s.substr(0, n);
}

constexpr std::string_view Trim(std::string_view s,
                                std::string_view chars = " \t\r\n") noexcept {
  return TrimRight(TrimLeft(s, chars), chars);
}

constexpr bool StartsWith(std::string_view s,
                          std::string_view prefix) noexcept {
  if (prefix.size() > s.size())
    return false;
  for (size_t i = 0; i < prefix.size(); ++i) {
    if (s[i] != prefix[i])
      return false;
  }
  return true;
}

constexpr bool EndsWith(std::string_view s, std::string_view suffix) noexcept {
  if (suffix.size() > s.size())
    return false;
  const size_t off = s.size() - suffix.size();
  for (size_t i = 0; i < suffix.size(); ++i) {
    if (s[off + i] != suffix[i])
      return false;
  }
  return true;
}

// ---- split ----

// Calls visit once per segment. Empty segments are skipped unless
// keep_empty is set. Never allocates.
template <typename Visit>
inline void Split(std::string_view s, char delim, Visit &&visit,
                  bool keep_empty = false) {
  size_t beg = 0;
  for (size_t i = 0; i <= s.size(); ++i) {
    if (i == s.size() || s[i] == delim) {
      std::string_view seg = s.substr(beg, i - beg);
      if (!seg.empty() || keep_empty)
        visit(seg);
      beg = i + 1;
    }
  }
}

// ---- parsing ----

namespace detail_str {

constexpr bool IsDigit(char c) noexcept { return c >= '0' && c <= '9'; }

struct RawInt {
  bool ok = false;
  uint64_t mag = 0;
  bool neg = false;
  ParseError err = ParseError::Empty;
};

// Strict unsigned-magnitude scan: optional sign, ASCII digits only.
constexpr RawInt ScanMagnitude(std::string_view s) noexcept {
  RawInt r{};
  if (s.empty()) {
    r.err = ParseError::Empty;
    return r;
  }
  size_t i = 0;
  if (s[0] == '+' || s[0] == '-') {
    r.neg = (s[0] == '-');
    i = 1;
  }
  if (i >= s.size() || !IsDigit(s[i])) {
    r.err = ParseError::InvalidChar;
    return r;
  }
  uint64_t mag = 0;
  for (; i < s.size(); ++i) {
    if (!IsDigit(s[i])) {
      r.err = ParseError::InvalidChar;
      return r;
    }
    const uint64_t d = static_cast<uint64_t>(s[i] - '0');
    if (mag > (0xFFFFFFFFFFFFFFFFULL - d) / 10ULL) {
      r.err = ParseError::Overflow;
      return r;
    }
    mag = mag * 10ULL + d;
  }
  r.ok = true;
  r.mag = mag;
  r.err = ParseError::Empty;
  return r;
}

struct RawFloat {
  bool ok = false;
  double value = 0.0;
  ParseError err = ParseError::Empty;
};

// Strict float scan: [sign] digits [. digits] [(e|E) [sign] digits].
// At least one digit overall. No inf/nan spellings, no hex.
constexpr RawFloat ScanFloat(std::string_view s) noexcept {
  RawFloat r{};
  if (s.empty()) {
    r.err = ParseError::Empty;
    return r;
  }
  size_t i = 0;
  bool neg = false;
  if (s[0] == '+' || s[0] == '-') {
    neg = (s[0] == '-');
    i = 1;
  }
  double int_part = 0.0;
  size_t int_digits = 0;
  while (i < s.size() && IsDigit(s[i])) {
    int_part = int_part * 10.0 + static_cast<double>(s[i] - '0');
    ++i;
    ++int_digits;
  }
  double frac_part = 0.0;
  double frac_div = 1.0;
  size_t frac_digits = 0;
  if (i < s.size() && s[i] == '.') {
    ++i;
    while (i < s.size() && IsDigit(s[i])) {
      frac_part = frac_part * 10.0 + static_cast<double>(s[i] - '0');
      frac_div *= 10.0;
      ++i;
      ++frac_digits;
    }
  }
  if (int_digits == 0 && frac_digits == 0) {
    r.err = ParseError::InvalidChar;
    return r;
  }
  double v = int_part + frac_part / frac_div;
  if (i < s.size() && (s[i] == 'e' || s[i] == 'E')) {
    ++i;
    bool exp_neg = false;
    if (i < s.size() && (s[i] == '+' || s[i] == '-')) {
      exp_neg = (s[i] == '-');
      ++i;
    }
    if (i >= s.size() || !IsDigit(s[i])) {
      r.err = ParseError::InvalidChar;
      return r;
    }
    int exp = 0;
    for (; i < s.size(); ++i) {
      if (!IsDigit(s[i])) {
        r.err = ParseError::InvalidChar;
        return r;
      }
      exp = exp * 10 + (s[i] - '0');
      if (exp > 9999) {
        r.err = ParseError::Overflow;
        return r;
      }
    }
    double scale = 1.0;
    for (int k = 0; k < exp; ++k) {
      scale *= 10.0;
      if (scale > 1e308) {
        r.err = ParseError::Overflow;
        return r;
      }
    }
    v = exp_neg ? v / scale : v * scale;
  } else if (i != s.size()) {
    r.err = ParseError::InvalidChar;
    return r;
  }
  if (v > 1e308) {
    r.err = ParseError::Overflow;
    return r;
  }
  r.ok = true;
  r.value = neg ? -v : v;
  return r;
}

} // namespace detail_str

// constexpr-friendly raw results for compile-time smoke.
constexpr bool ParseIntRawOk(std::string_view s, int32_t &out) noexcept {
  detail_str::RawInt r = detail_str::ScanMagnitude(s);
  if (!r.ok)
    return false;
  if (!r.neg &&
      r.mag > static_cast<uint64_t>(std::numeric_limits<int32_t>::max()))
    return false;
  if (r.neg &&
      r.mag > static_cast<uint64_t>(std::numeric_limits<int32_t>::max()) + 1ULL)
    return false;
  int64_t v = static_cast<int64_t>(r.mag);
  if (r.neg) {
    out = (r.mag ==
           static_cast<uint64_t>(std::numeric_limits<int32_t>::max()) + 1ULL)
              ? std::numeric_limits<int32_t>::min()
              : static_cast<int32_t>(-v);
  } else {
    out = static_cast<int32_t>(v);
  }
  return true;
}

constexpr bool ParseUIntRawOk(std::string_view s, uint32_t &out) noexcept {
  detail_str::RawInt r = detail_str::ScanMagnitude(s);
  if (!r.ok || r.neg)
    return false;
  if (r.mag > static_cast<uint64_t>(std::numeric_limits<uint32_t>::max()))
    return false;
  out = static_cast<uint32_t>(r.mag);
  return true;
}

constexpr bool ParseFloatRawOk(std::string_view s, float &out) noexcept {
  detail_str::RawFloat r = detail_str::ScanFloat(s);
  if (!r.ok)
    return false;
  double v = r.value;
  if (v > static_cast<double>(std::numeric_limits<float>::max()) ||
      v < -static_cast<double>(std::numeric_limits<float>::max())) {
    return false;
  }
  out = static_cast<float>(v);
  return true;
}

inline Result<int32_t, ParseError> ParseInt(std::string_view s) noexcept {
  detail_str::RawInt r = detail_str::ScanMagnitude(s);
  if (!r.ok)
    return Result<int32_t, ParseError>::MakeErr(r.err);
  if (!r.neg &&
      r.mag > static_cast<uint64_t>(std::numeric_limits<int32_t>::max())) {
    return Result<int32_t, ParseError>::MakeErr(ParseError::Overflow);
  }
  if (r.neg &&
      r.mag >
          static_cast<uint64_t>(std::numeric_limits<int32_t>::max()) + 1ULL) {
    return Result<int32_t, ParseError>::MakeErr(ParseError::Overflow);
  }
  int64_t v = static_cast<int64_t>(r.mag);
  if (r.neg) {
    if (r.mag ==
        static_cast<uint64_t>(std::numeric_limits<int32_t>::max()) + 1ULL) {
      return Result<int32_t, ParseError>::MakeOk(
          std::numeric_limits<int32_t>::min());
    }
    return Result<int32_t, ParseError>::MakeOk(static_cast<int32_t>(-v));
  }
  return Result<int32_t, ParseError>::MakeOk(static_cast<int32_t>(v));
}

inline Result<uint32_t, ParseError> ParseUInt(std::string_view s) noexcept {
  detail_str::RawInt r = detail_str::ScanMagnitude(s);
  if (!r.ok)
    return Result<uint32_t, ParseError>::MakeErr(r.err);
  if (r.neg ||
      r.mag > static_cast<uint64_t>(std::numeric_limits<uint32_t>::max())) {
    return Result<uint32_t, ParseError>::MakeErr(r.neg ? ParseError::InvalidChar
                                                       : ParseError::Overflow);
  }
  return Result<uint32_t, ParseError>::MakeOk(static_cast<uint32_t>(r.mag));
}

inline Result<int64_t, ParseError> ParseInt64(std::string_view s) noexcept {
  detail_str::RawInt r = detail_str::ScanMagnitude(s);
  if (!r.ok)
    return Result<int64_t, ParseError>::MakeErr(r.err);
  const uint64_t hi =
      static_cast<uint64_t>(std::numeric_limits<int64_t>::max());
  if (!r.neg && r.mag > hi) {
    return Result<int64_t, ParseError>::MakeErr(ParseError::Overflow);
  }
  if (r.neg && r.mag > hi + 1ULL) {
    return Result<int64_t, ParseError>::MakeErr(ParseError::Overflow);
  }
  int64_t v = static_cast<int64_t>(r.mag);
  if (r.neg) {
    if (r.mag == hi + 1ULL) {
      return Result<int64_t, ParseError>::MakeOk(
          std::numeric_limits<int64_t>::min());
    }
    return Result<int64_t, ParseError>::MakeOk(-v);
  }
  return Result<int64_t, ParseError>::MakeOk(v);
}

inline Result<uint64_t, ParseError> ParseUInt64(std::string_view s) noexcept {
  detail_str::RawInt r = detail_str::ScanMagnitude(s);
  if (!r.ok)
    return Result<uint64_t, ParseError>::MakeErr(r.err);
  if (r.neg) {
    return Result<uint64_t, ParseError>::MakeErr(ParseError::InvalidChar);
  }
  return Result<uint64_t, ParseError>::MakeOk(r.mag);
}

inline Result<float, ParseError> ParseFloat(std::string_view s) noexcept {
  detail_str::RawFloat r = detail_str::ScanFloat(s);
  if (!r.ok)
    return Result<float, ParseError>::MakeErr(r.err);
  if (r.value > static_cast<double>(std::numeric_limits<float>::max()) ||
      r.value < -static_cast<double>(std::numeric_limits<float>::max())) {
    return Result<float, ParseError>::MakeErr(ParseError::Overflow);
  }
  return Result<float, ParseError>::MakeOk(static_cast<float>(r.value));
}

inline Result<double, ParseError> ParseDouble(std::string_view s) noexcept {
  detail_str::RawFloat r = detail_str::ScanFloat(s);
  if (!r.ok)
    return Result<double, ParseError>::MakeErr(r.err);
  return Result<double, ParseError>::MakeOk(r.value);
}

// ---- case conversion ----

constexpr char ToLowerChar(char c) noexcept {
  return (c >= 'A' && c <= 'Z') ? static_cast<char>(c + ('a' - 'A')) : c;
}

constexpr char ToUpperChar(char c) noexcept {
  return (c >= 'a' && c <= 'z') ? static_cast<char>(c - ('a' - 'A')) : c;
}

// In-place ASCII case conversion over a caller-owned buffer.
inline void ToLower(std::span<char> s) noexcept {
  for (char &c : s)
    c = ToLowerChar(c);
}

inline void ToUpper(std::span<char> s) noexcept {
  for (char &c : s)
    c = ToUpperChar(c);
}

// Copying conversion into a caller-provided buffer. Returns bytes written.
inline size_t ToLowerCopy(std::string_view src, std::span<char> dst) noexcept {
  const size_t n = src.size() < dst.size() ? src.size() : dst.size();
  for (size_t i = 0; i < n; ++i)
    dst[i] = ToLowerChar(src[i]);
  return n;
}

inline size_t ToUpperCopy(std::string_view src, std::span<char> dst) noexcept {
  const size_t n = src.size() < dst.size() ? src.size() : dst.size();
  for (size_t i = 0; i < n; ++i)
    dst[i] = ToUpperChar(src[i]);
  return n;
}

// ---- owned split / join over caller buffers (no heap) ----

// Splits s on delim into out[], returns segment count (may exceed
// out.size(); only the first out.size() are stored — compare with the
// return to detect truncation). Empty segments skipped unless keep_empty.
inline size_t SplitTo(std::string_view s, char delim,
                      std::span<std::string_view> out,
                      bool keep_empty = false) noexcept {
  size_t total = 0;
  size_t beg = 0;
  for (size_t i = 0; i <= s.size(); ++i) {
    if (i == s.size() || s[i] == delim) {
      std::string_view seg = s.substr(beg, i - beg);
      if (!seg.empty() || keep_empty) {
        if (total < out.size())
          out[total] = seg;
        ++total;
      }
      beg = i + 1;
    }
  }
  return total;
}

// Joins parts with delim into out[], returns bytes that WOULD be written
// (compare with out.size() to detect truncation; always NUL-safe: never
// writes past out.size(), never NUL-terminates — views only).
// ---- fixed-point float formatting (no CRT, rounded, deterministic) ----

inline size_t Join(std::span<const std::string_view> parts, char delim,
                   std::span<char> out) noexcept {
  size_t need = 0;
  for (size_t p = 0; p < parts.size(); ++p) {
    if (p > 0) {
      if (need < out.size())
        out[need] = delim;
      ++need;
    }
    for (char c : parts[p]) {
      if (need < out.size())
        out[need] = c;
      ++need;
    }
  }
  return need;
}

// ---- minimal JSON writer over any StrBuf (HUD, configs, snapshots) ----
template <typename Buf>
struct JsonWriter {
  Buf* b_ = nullptr;
  uint8_t depth_ = 0;
  bool first_[8]{};
  bool expect_value_ = false;

  JsonWriter() noexcept = default;
  explicit JsonWriter(Buf& b) noexcept { reset(b); }

  void reset(Buf& b) noexcept { b_ = &b; depth_ = 0; first_[0] = true; expect_value_ = false; }

  void preValue() noexcept {
    if (b_ == nullptr) return;
    if (expect_value_) { expect_value_ = false; return; }
    if (!first_[depth_]) b_->Append(",");
    first_[depth_] = false;
  }

  void key(std::string_view k) noexcept {
    if (b_ == nullptr) return;
    preValue();
    appendQuoted(k);
    b_->Append(":");
    expect_value_ = true;
  }
  void beginObject() noexcept { if (b_ == nullptr) return; preValue(); b_->Append("{"); if (depth_ < 7) { ++depth_; first_[depth_] = true; } }
  void endObject() noexcept { if (b_ == nullptr) return; if (depth_ > 0) --depth_; b_->Append("}"); }
  void beginArray() noexcept { if (b_ == nullptr) return; preValue(); b_->Append("["); if (depth_ < 7) { ++depth_; first_[depth_] = true; } }
  void endArray() noexcept { if (b_ == nullptr) return; if (depth_ > 0) --depth_; b_->Append("]"); }
  void value(std::string_view v) noexcept { if (b_ == nullptr) return; preValue(); appendQuoted(v); }
  void value(int64_t v) noexcept { if (b_ == nullptr) return; preValue(); b_->AppendInt(v); }
  void value(uint64_t v) noexcept { if (b_ == nullptr) return; preValue(); b_->AppendUInt(v); }
  void value(int32_t v) noexcept { value(static_cast<int64_t>(v)); }
  void value(uint32_t v) noexcept { value(static_cast<uint64_t>(v)); }
  void value(float v, int prec = 2) noexcept { if (b_ == nullptr) return; preValue(); b_->AppendFloatFmt(v, prec); }
  void value(double v, int prec = 2) noexcept { value(static_cast<float>(v), prec); }
  void value(bool v) noexcept { if (b_ == nullptr) return; preValue(); b_->Append(v ? "true" : "false"); }
  void null() noexcept { if (b_ == nullptr) return; preValue(); b_->Append("null"); }
  void raw(std::string_view already_json) noexcept { if (b_ == nullptr) return; preValue(); b_->Append(already_json); }

  void appendQuoted(std::string_view s) noexcept {
    static constexpr char kH[] = "0123456789abcdef";
    b_->Append("\"");
    for (char c : s) {
      if (c == '"') b_->Append("\\\"");
      else if (c == '\\') b_->Append("\\\\");
      else if (c == '\n') b_->Append("\\n");
      else if (c == '\r') b_->Append("\\r");
      else if (c == '\t') b_->Append("\\t");
      else if (static_cast<unsigned char>(c) < 0x20) {
        b_->Append("\\u00");
        b_->Append(std::string_view(&kH[(c >> 4) & 0xF], 1));
        b_->Append(std::string_view(&kH[c & 0xF], 1));
      } else {
        b_->Append(std::string_view(&c, 1));
      }
    }
    b_->Append("\"");
  }
};

} // namespace fn

// Compile-time smoke: trimming, matching, and raw integer parsing.
static_assert(::fn::Trim("  ab  ") == "ab", "fn::Trim smoke");
static_assert(::fn::TrimLeft("--ab--", "-") == "ab--", "fn::TrimLeft smoke");
static_assert(::fn::TrimRight("--ab--", "-") == "--ab", "fn::TrimRight smoke");
static_assert(::fn::StartsWith("abcdef", "abc"), "fn::StartsWith smoke");
static_assert(::fn::EndsWith("abcdef", "def"), "fn::EndsWith smoke");
static_assert(!::fn::StartsWith("ab", "abc"), "fn::StartsWith length guard");
static_assert(::fn::ToLowerChar('Q') == 'q' && ::fn::ToUpperChar('q') == 'Q',
              "fn:: case char smoke");

namespace fn::detail_smoke {

constexpr bool StrParseSmoke() {
  int32_t i = 0;
  uint32_t u = 0;
  float f = 0.0f;
  if (!::fn::ParseIntRawOk("42", i) || i != 42)
    return false;
  if (!::fn::ParseIntRawOk("-7", i) || i != -7)
    return false;
  if (::fn::ParseIntRawOk("", i))
    return false;
  if (::fn::ParseIntRawOk("12x", i))
    return false;
  if (!::fn::ParseUIntRawOk("4294967295", u) || u != 4294967295u)
    return false;
  if (::fn::ParseUIntRawOk("-1", u))
    return false;
  if (!::fn::ParseFloatRawOk("1.25", f) || f != 1.25f)
    return false;
  if (!::fn::ParseFloatRawOk("-0.5", f) || f != -0.5f)
    return false;
  return true;
}

} // namespace fn::detail_smoke

static_assert(::fn::detail_smoke::StrParseSmoke(), "fn:: parse smoke");
