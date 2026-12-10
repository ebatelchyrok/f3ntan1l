#pragma once

#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>
#include <string_view>

#include "fn/crt.hpp"
#include "fn/mem.hpp"
#include "fn/vec.hpp"

namespace fn {

// ---- fixed-point float core: rounded, deterministic, no CRT ----
// Domain clamped to +-999999999999 (game values never exceed it).
struct FloatSink {
  std::span<char> out{};
  size_t need = 0;
  constexpr void put(char c) noexcept {
    if (need < out.size()) out[need] = c;
    ++need;
  }
};

// Returns bytes that WOULD be written; compare with out.size().
constexpr size_t FormatFloat(float v, int precision,
                             std::span<char> out) noexcept {
  if (precision < 0) precision = 0;
  if (precision > 6) precision = 6;
  FloatSink s{out};
  if (v != v) { s.put('n'); s.put('a'); s.put('n'); return s.need; }
  if (v > 3.4028235e38f) { s.put('i'); s.put('n'); s.put('f'); return s.need; }
  if (v < -3.4028235e38f) { s.put('-'); s.put('i'); s.put('n'); s.put('f'); return s.need; }
  bool neg = v < 0.0f;
  float av = neg ? -v : v;
  if (av > 999999999999.0f) av = 999999999999.0f;
  int64_t scale = 1;
  for (int i = 0; i < precision; ++i) scale *= 10;
  int64_t total = static_cast<int64_t>(av * static_cast<float>(scale) + 0.5f);
  int64_t ipart = precision > 0 ? total / scale : total;
  int64_t frac = precision > 0 ? total % scale : 0;
  if (neg) s.put('-');
  if (ipart == 0) { s.put('0'); }
  else {
    char rev[20]{};
    int n = 0;
    while (ipart > 0 && n < 20) {
      rev[n++] = static_cast<char>('0' + (ipart % 10));
      ipart /= 10;
    }
    for (int i = n - 1; i >= 0; --i) s.put(rev[i]);
  }
  if (precision > 0) {
    s.put('.');
    int64_t div = scale / 10;
    while (div > 0) {
      s.put(static_cast<char>('0' + ((frac / div) % 10)));
      div /= 10;
    }
  }
  return s.need;
}

namespace detail_fmt_smoke {
constexpr bool Eq(float v, int prec, const char* want) {
  char buf[32]{};
  size_t n = ::fn::FormatFloat(v, prec, std::span<char>(buf, 32));
  size_t w = 0;
  while (want[w] != '\0') ++w;
  if (n != w) return false;
  for (size_t i = 0; i < n; ++i) { if (buf[i] != want[i]) return false; }
  return true;
}
constexpr bool Run() {
  return Eq(1.25f, 2, "1.25") && Eq(2.5f, 0, "3") && Eq(-0.5f, 1, "-0.5") &&
         Eq(123.456f, 1, "123.5") && Eq(0.0f, 2, "0.00") &&
         Eq(9.999f, 2, "10.00");
}
} // namespace detail_fmt_smoke

static_assert(::fn::detail_fmt_smoke::Run(), "fn::FormatFloat smoke");

// ==================== 7. STRING BUILDER & COMPACT SSO STRING ====================
template <size_t InlineCap = 128>
class StrBuf {
    static_assert(InlineCap > 0, "fn::StrBuf requires InlineCap > 0 (empty buffer cannot hold the NUL)");

    char   buf_[InlineCap]{};
    size_t len_ = 0;

public:
    constexpr StrBuf() noexcept = default;

    StrBuf& Append(std::string_view sv) noexcept {
        size_t avail = (InlineCap - 1) - len_;
        size_t copy_n = sv.size() < avail ? sv.size() : avail;
        if (copy_n > 0) {
            std::memmove(buf_ + len_, sv.data(), copy_n); // memmove: self-append overlaps
            len_ += copy_n;
            buf_[len_] = '\0';
        }
        return *this;
    }

    StrBuf& AppendUInt(uint64_t val) noexcept {
        char tmp[24]{};
        int pos = 23;
        do {
            tmp[pos--] = static_cast<char>('0' + (val % 10));
            val /= 10;
        } while (val > 0);
        return Append(std::string_view(&tmp[pos + 1], static_cast<size_t>(23 - pos)));
    }

    StrBuf& AppendInt(int64_t val) noexcept {
        if (val < 0) {
            Append("-");
            return AppendUInt(0ULL - static_cast<uint64_t>(val));
        }
        return AppendUInt(static_cast<uint64_t>(val));
    }

    StrBuf& AppendFloatFmt(float val, int precision = 2) noexcept {
        char tmp[32]{};
        size_t n = FormatFloat(val, precision, std::span<char>(tmp, 32));
        return Append(std::string_view(tmp, n < 32 ? n : 32));
    }
    StrBuf& AppendFloat(float val, int decimals = 2) noexcept {
        if (val < 0.0f) {
            Append("-");
            val = -val;
        }
        int64_t ipart = static_cast<int64_t>(val);
        AppendInt(ipart);
        if (decimals > 0) {
            Append(".");
            float frac = val - static_cast<float>(ipart);
            for (int i = 0; i < decimals; ++i) {
                frac *= 10.0f;
                int d = static_cast<int>(frac) % 10;
                char ch = static_cast<char>('0' + (d < 0 ? 0 : d));
                Append(std::string_view(&ch, 1));
            }
        }
        return *this;
    }

    template <typename... Args>
    StrBuf& Format(const char* fmt, Args... args) noexcept {
        const CrtApi* crt = detail::LoadCrt();
        if (crt && crt->FormatStr && len_ + 1 < InlineCap) {
            int32_t wrote = crt->FormatStr(buf_ + len_, InlineCap - len_, fmt, args...);
            if (wrote > 0) {
                len_ += static_cast<size_t>(wrote);
                if (len_ >= InlineCap) len_ = InlineCap - 1;
                buf_[len_] = '\0';
            }
        }
        return *this;
    }

    void Clear() noexcept { len_ = 0; buf_[0] = '\0'; }
    constexpr bool             Empty() const noexcept { return len_ == 0; }
    constexpr size_t           Size() const noexcept { return len_; }
    constexpr std::string_view View() const noexcept { return {buf_, len_}; }
    constexpr const char*      CStr() const noexcept { return buf_; }
    constexpr operator std::string_view() const noexcept { return View(); }

    StrBuf& operator<<(std::string_view sv) noexcept { return Append(sv); }
    StrBuf& operator<<(const char* s) noexcept { return Append(s ? std::string_view(s) : std::string_view{}); }
    StrBuf& operator<<(int32_t v) noexcept { return AppendInt(static_cast<int64_t>(v)); }
    StrBuf& operator<<(int64_t v) noexcept { return AppendInt(v); }
    StrBuf& operator<<(uint32_t v) noexcept { return AppendUInt(static_cast<uint64_t>(v)); }
    StrBuf& operator<<(uint64_t v) noexcept { return AppendUInt(v); }
    StrBuf& operator<<(float v) noexcept { return AppendFloat(v); }
    StrBuf& operator<<(double v) noexcept { return AppendFloat(static_cast<float>(v)); }
};

class Str {
    Vec<char, 32, QuotaPolicy> chars_{};

public:
    Str() noexcept { chars_.Push('\0'); }
    explicit Str(std::string_view sv) { Append(sv); }

    void Append(std::string_view sv) {
        const size_t keep = chars_.Size() > 0 ? static_cast<size_t>(chars_.Size()) - 1u : 0u;
        FN_ASSERT(keep + sv.size() + 1u <= static_cast<size_t>(UINT32_MAX), "fn::Str::Append size overflow");
        // Self-append borrows our storage: stash offset/len, indices survive realloc.
        size_t off = 0;
        bool self = false;
        if (!sv.empty() && chars_.Size() > 0) {
            const uintptr_t base = reinterpret_cast<uintptr_t>(chars_.begin());
            const uintptr_t addr = reinterpret_cast<uintptr_t>(sv.data());
            if (addr >= base && addr < base + chars_.Size()) {
                self = true;
                off = static_cast<size_t>(addr - base);
            }
        }
        const size_t len = sv.size();
        if (chars_.Size() > 0) chars_.Pop();
        chars_.Reserve(static_cast<uint32_t>(keep + len + 1u));
        if (self) {
            for (size_t k = 0; k < len; ++k) chars_.Push(chars_.begin()[off + k]);
        } else {
            for (char c : sv) chars_.Push(c);
        }
        chars_.Push('\0');
    }

    std::string_view View() const noexcept {
        return chars_.Size() > 0 ? std::string_view(chars_.begin(), chars_.Size() - 1) : std::string_view{};
    }
    const char* CStr() const noexcept { return chars_.Size() > 0 ? chars_.begin() : ""; }
    size_t      Size() const noexcept { return chars_.Size() > 0 ? chars_.Size() - 1 : 0; }
    operator std::string_view() const noexcept { return View(); }
};

} // namespace fn
