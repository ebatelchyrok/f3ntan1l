#pragma once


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

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  SmallString &Append(std::string_view sv) noexcept {
    const size_t avail = (N - 1) - len_;
    const size_t copy_n = sv.size() < avail ? sv.size() : avail;
    if (copy_n < sv.size())
      trunc_ = true;
    if (copy_n > 0) {
      std::memmove(buf_ + len_, sv.data(), copy_n);
      len_ += copy_n;
      buf_[len_] = '\0';
    }
    return *this;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  SmallString &AppendUInt(uint64_t val) noexcept {
    char tmp[24]{};
    int pos = 23;
    do {
      tmp[pos--] = static_cast<char>('0' + (val % 10));
      val /= 10;
    } while (val > 0);
    return Append(std::string_view(&tmp[pos + 1], static_cast<size_t>(23 - pos)));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  SmallString &AppendInt(int64_t val) noexcept {
    if (val < 0) {
      Append("-");
      return AppendUInt(0ULL - static_cast<uint64_t>(val));
    }
    return AppendUInt(static_cast<uint64_t>(val));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  SmallString &AppendFloatFmt(float val, int precision = 2) noexcept {
    char tmp[32]{};
    size_t n = FormatFloat(val, precision, std::span<char>(tmp, 32));
    return Append(std::string_view(tmp, n < 32 ? n : 32));
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  template <typename... A>
  SmallString &Format(FmtString<std::type_identity_t<A>...> fmt,
                      const A &...args) noexcept {
    AppendFmt(*this, fmt, args...);
    return *this;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void Clear() noexcept {
    len_ = 0;
    trunc_ = false;
    buf_[0] = '\0';
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Truncated() const noexcept { return trunc_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr bool Empty() const noexcept { return len_ == 0; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t Size() const noexcept { return len_; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr size_t MaxSize() const noexcept { return N - 1; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  constexpr std::string_view View() const noexcept { return {buf_, len_}; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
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
  template <typename T>
  requires(!std::is_convertible_v<T, std::string_view>)
  SmallString &operator<<(const T &v) noexcept {
    FormatValue(*this, 2, v);
    return *this;
  }
};

} // namespace fn
