#pragma once

// Stack string for COFF/.obj plugins (T1).
// SmallString<N> owns N bytes inline (N-1 usable plus the NUL): no heap,
// no exceptions/RTTI/TLS. Appends past capacity truncate and latch the
// Truncated() flag instead of growing. Same append vocabulary as
// fn::StrBuf (Append/AppendInt/AppendUInt/AppendFloatFmt/operator<<) so
// generic format sinks accept either; the checked Format() entry point
// lives in fn/format.hpp (FormatTo works over both sinks).

#include "fn/crt.hpp"
#include "fn/strbuf.hpp"

#include <cstddef>
#include <cstring>
#include <span>
#include <string_view>
#include <type_traits>

namespace fn {

template <size_t N> class SmallString {
  static_assert(N > 1, "fn::SmallString requires N > 1 (one byte for the NUL)");

  char buf_[N]{};
  size_t len_ = 0;
  bool trunc_ = false;

public:
  constexpr SmallString() noexcept = default;

  explicit SmallString(std::string_view sv) noexcept { Append(sv); }

  SmallString &Append(std::string_view sv) noexcept {
    const size_t avail = (N - 1) - len_;
    const size_t copy_n = sv.size() < avail ? sv.size() : avail;
    if (copy_n < sv.size())
      trunc_ = true;
    if (copy_n > 0) {
      std::memmove(buf_ + len_, sv.data(), copy_n); // memmove: self-append overlaps
      len_ += copy_n;
      buf_[len_] = '\0';
    }
    return *this;
  }

  SmallString &AppendUInt(uint64_t val) noexcept {
    char tmp[24]{};
    int pos = 23;
    do {
      tmp[pos--] = static_cast<char>('0' + (val % 10));
      val /= 10;
    } while (val > 0);
    return Append(std::string_view(&tmp[pos + 1], static_cast<size_t>(23 - pos)));
  }

  SmallString &AppendInt(int64_t val) noexcept {
    if (val < 0) {
      Append("-");
      return AppendUInt(0ULL - static_cast<uint64_t>(val));
    }
    return AppendUInt(static_cast<uint64_t>(val));
  }

  SmallString &AppendFloatFmt(float val, int precision = 2) noexcept {
    char tmp[32]{};
    size_t n = FormatFloat(val, precision, std::span<char>(tmp, 32));
    return Append(std::string_view(tmp, n < 32 ? n : 32));
  }

  // Checked formatting: "{…}" holes verified by FmtString at compile time;
  // overflow truncates and latches Truncated() instead of growing.
  template <typename... A>
  SmallString &Format(FmtString<std::type_identity_t<A>...> fmt,
                      const A &...args) noexcept {
    AppendFmt(*this, fmt, args...);
    return *this;
  }

  void Clear() noexcept {
    len_ = 0;
    trunc_ = false;
    buf_[0] = '\0';
  }
  constexpr bool Truncated() const noexcept { return trunc_; }
  constexpr bool Empty() const noexcept { return len_ == 0; }
  constexpr size_t Size() const noexcept { return len_; }
  constexpr size_t MaxSize() const noexcept { return N - 1; }
  constexpr std::string_view View() const noexcept { return {buf_, len_}; }
  constexpr const char *CStr() const noexcept { return buf_; }
  constexpr operator std::string_view() const noexcept { return View(); }

  constexpr bool operator==(const SmallString &o) const noexcept {
    return View() == o.View();
  }
  constexpr bool operator==(std::string_view sv) const noexcept {
    return View() == sv;
  }

  SmallString &operator<<(std::string_view sv) noexcept { return Append(sv); }
  SmallString &operator<<(const char *s) noexcept {
    return Append(s ? std::string_view(s) : std::string_view{});
  }
  SmallString &operator<<(int32_t v) noexcept {
    return AppendInt(static_cast<int64_t>(v));
  }
  SmallString &operator<<(int64_t v) noexcept { return AppendInt(v); }
  SmallString &operator<<(uint32_t v) noexcept {
    return AppendUInt(static_cast<uint64_t>(v));
  }
  SmallString &operator<<(uint64_t v) noexcept { return AppendUInt(v); }
  SmallString &operator<<(float v) noexcept { return AppendFloatFmt(v); }
  SmallString &operator<<(double v) noexcept {
    return AppendFloatFmt(static_cast<float>(v));
  }
  SmallString &operator<<(bool v) noexcept {
    return Append(v ? "true" : "false");
  }
};

namespace detail_smoke {

// SmallString is a literal type (no owning destructor), so default-state
// construction is checked at compile time; append/truncate/format behavior
// is runtime-covered in Suite 128.
static_assert(SmallString<5>{}.Empty());
static_assert(SmallString<5>{}.Size() == 0);
static_assert(!SmallString<5>{}.Truncated());
static_assert(SmallString<5>{}.MaxSize() == 4);
static_assert(SmallString<5>{} == SmallString<5>{});

} // namespace detail_smoke

} // namespace fn
