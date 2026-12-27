#pragma once


#include "fn/result.hpp"

#include <bit>
#include <cstdint>
#include <limits>
#include <span>
#include <string_view>
#include <type_traits>

namespace fn {

// Plan-v3 canonical string view (F-04): non-owning borrowed text for every API
// taking names, chat lines and KV values. Same layout as std::string_view,
// so it converts at call sites without copies; new APIs spell fn::StringView.
using StringView = std::string_view;

enum class ParseError : uint8_t { Empty = 0, InvalidChar = 1, Overflow = 2 };

// What: human-readable text for the error value (static string, never null).
// Low-level: pure switch, no host verbs.
// Cost: no allocations, no locks, constexpr.
// Thread: any thread, any tick phase.
// Unit: —
// Thread level: Any
// Phase: any thread, any tick phase.
// Price: Cheap — no allocations, no locks, constexpr.
// Source: —
// Since: —
constexpr const char* Describe(ParseError e) noexcept {
  switch (e) {
  case ParseError::Empty: return "empty input";
  case ParseError::InvalidChar: return "invalid character";
  case ParseError::Overflow: return "value out of range";
  }
  return "unknown ParseError";
}

template <> struct ErrorTraits<ParseError> {
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr ParseError EmptyOption() noexcept { return ParseError::Empty; }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  static constexpr ParseError OutOfMemory() noexcept { return ParseError::Overflow; }
};


// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr std::string_view
TrimLeft(std::string_view s, std::string_view chars = " \t\r\n") noexcept {
  size_t i = 0;
  while (i < s.size() && chars.find(s[i]) != std::string_view::npos)
    ++i;
  return s.substr(i);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr std::string_view
TrimRight(std::string_view s, std::string_view chars = " \t\r\n") noexcept {
  size_t n = s.size();
  while (n > 0 && chars.find(s[n - 1]) != std::string_view::npos)
    --n;
  return s.substr(0, n);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr std::string_view Trim(std::string_view s,
                                std::string_view chars = " \t\r\n") noexcept {
  return TrimRight(TrimLeft(s, chars), chars);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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


// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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


namespace detail_str {

constexpr bool IsDigit(char c) noexcept { return c >= '0' && c <= '9'; }

struct RawInt {
  bool ok = false;
  uint64_t mag = 0;
  bool neg = false;
  ParseError err = ParseError::Empty;
};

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

// What: беззнаковое целое на стеке для точного decimal->double (≤ 2560 бит).
// Low-level: little-endian uint32 лимбы, только целочисленная арифметика,
// ни во что не lowers (CRT-free, COFF-safe).
// Cost: O(лимбы) на операцию.
// Thread: any.
struct FlBig {
  uint32_t w[80]{};
  int n = 0;
};

// What: убрать старшие нулевые лимбы.
// Low-level: проход с конца, ни во что не lowers.
// Cost: O(лимбы).
// Thread: owning thread.
constexpr void FlTrim(FlBig &a) noexcept {
  while (a.n > 0 && a.w[a.n - 1] == 0u) --a.n;
}

// What: a *= 10.
// Low-level: mul с переносом в uint64, ни во что не lowers.
// Cost: O(лимбы).
// Thread: owning thread.
constexpr void FlMul10(FlBig &a) noexcept {
  uint64_t carry = 0;
  for (int i = 0; i < a.n; ++i) {
    const uint64_t t = static_cast<uint64_t>(a.w[i]) * 10ULL + carry;
    a.w[i] = static_cast<uint32_t>(t);
    carry = t >> 32;
  }
  if (carry != 0u && a.n < 80) a.w[a.n++] = static_cast<uint32_t>(carry);
}

// What: точное битовое длина (0 для нуля).
// Low-level: сканирование старшего лимба, ни во что не lowers.
// Cost: O(лимбы).
// Thread: any.
constexpr int FlBitLen(const FlBig &a) noexcept {
  if (a.n == 0) return 0;
  uint32_t top = a.w[a.n - 1];
  int b = 0;
  while (top != 0u) {
    ++b;
    top >>= 1;
  }
  return (a.n - 1) * 32 + b;
}

// What: сравнение беззнаковых (1/0/-1).
// Low-level: сравнение длин затем лимбов сверху, ни во что не lowers.
// Cost: O(лимбы).
// Thread: any.
constexpr int FlCmp(const FlBig &a, const FlBig &b) noexcept {
  if (a.n != b.n) return (a.n < b.n) ? -1 : 1;
  for (int i = a.n - 1; i >= 0; --i) {
    if (a.w[i] != b.w[i]) return (a.w[i] < b.w[i]) ? -1 : 1;
  }
  return 0;
}

// What: бит i (0 за пределами).
// Low-level: прямой доступ к лимбу, ни во что не lowers.
// Cost: O(1).
// Thread: any.
constexpr uint32_t FlBit(const FlBig &a, int i) noexcept {
  if (i < 0) return 0;
  const int limb = i / 32;
  if (limb >= a.n) return 0;
  return (a.w[limb] >> (i % 32)) & 1u;
}

// What: есть ли ненулевой бит ниже i (строгий интервал [0, i)).
// Low-level: маски + сканирование, ни во что не lowers.
// Cost: O(лимбы).
// Thread: any.
constexpr bool FlAnyBelow(const FlBig &a, int i) noexcept {
  if (i <= 0) return false;
  const int limb = i / 32;
  const int off = i % 32;
  for (int k = 0; k < limb && k < a.n; ++k) {
    if (a.w[k] != 0u) return true;
  }
  if (limb < a.n && off != 0) {
    const uint32_t mask = (1u << off) - 1u;
    if ((a.w[limb] & mask) != 0u) return true;
  }
  return false;
}

// What: 64 бита начиная с позиции drop (младшие — drop).
// Low-level: сборка по лимбам, ни во что не lowers.
// Cost: O(лимбы).
// Thread: any.
constexpr uint64_t FlShrToU64(const FlBig &a, int drop) noexcept {
  uint64_t acc = 0;
  for (int i = 0; i < a.n; ++i) {
    const int base = i * 32 - drop;
    if (base >= 0 && base < 64)
      acc |= static_cast<uint64_t>(a.w[i]) << base;
    else if (base < 0 && base > -32)
      acc |= static_cast<uint64_t>(a.w[i]) >> (-base);
  }
  return acc;
}

// What: a <<= s (s >= 0).
// Low-level: сдвиг бит + сдвиг лимбов, ни во что не lowers.
// Cost: O(лимбы).
// Thread: owning thread.
constexpr void FlShl(FlBig &a, int s) noexcept {
  if (s <= 0 || a.n == 0) return;
  const int ls = s / 32;
  const int bs = s % 32;
  if (bs != 0) {
    uint64_t carry = 0;
    for (int i = 0; i < a.n; ++i) {
      const uint64_t t = (static_cast<uint64_t>(a.w[i]) << bs) | carry;
      a.w[i] = static_cast<uint32_t>(t);
      carry = t >> 32;
    }
    if (carry != 0u && a.n < 80) a.w[a.n++] = static_cast<uint32_t>(carry);
  }
  if (ls != 0 && a.n + ls < 80) {
    for (int i = a.n - 1; i >= 0; --i) a.w[i + ls] = a.w[i];
    for (int i = 0; i < ls; ++i) a.w[i] = 0;
    a.n += ls;
  }
}

// What: a >>= 1.
// Low-level: сдвиг с переносом сверху, ни во что не lowers.
// Cost: O(лимбы).
// Thread: owning thread.
constexpr void FlShr1(FlBig &a) noexcept {
  uint32_t carry = 0;
  for (int i = a.n - 1; i >= 0; --i) {
    const uint32_t next = (a.w[i] & 1u) ? 0x80000000u : 0u;
    a.w[i] = (a.w[i] >> 1) | carry;
    carry = next;
  }
  FlTrim(a);
}

// What: a -= b (требуется a >= b).
// Low-level: заём в uint64, ни во что не lowers.
// Cost: O(лимбы).
// Thread: owning thread.
constexpr void FlSub(FlBig &a, const FlBig &b) noexcept {
  uint64_t borrow = 0;
  for (int i = 0; i < a.n; ++i) {
    const uint64_t bv = (i < b.n) ? static_cast<uint64_t>(b.w[i]) : 0ULL;
    const uint64_t av = static_cast<uint64_t>(a.w[i]);
    uint64_t t = av - bv - borrow;
    a.w[i] = static_cast<uint32_t>(t);
    borrow = (av < bv + borrow) ? 1ULL : 0ULL;
  }
  FlTrim(a);
}

// What: точное частное и остаток (q = a / b, r = a % b; b > 0).
// Low-level: двоичное деление столбиком (сдвиг-вычитание), только целые
// операции, ни во что не lowers.
// Cost: O(биты x лимбы); делитель ≤ 42 лимбов, делимое ≤ 60.
// Thread: owning thread.
constexpr void FlDivMod(const FlBig &a, const FlBig &b, FlBig &q,
                        FlBig &r) noexcept {
  q = FlBig{};
  r = a;
  const int lb = FlBitLen(b);
  int lr = FlBitLen(r);
  if (lb == 0 || lr < lb) return;
  FlBig d = b;
  FlShl(d, lr - lb);
  for (int i = lr - lb; i >= 0; --i) {
    if (FlCmp(r, d) >= 0) {
      FlSub(r, d);
      const int limb = i / 32;
      if (limb < 80) {
        if (limb >= q.n) {
          for (int k = q.n; k <= limb; ++k) q.w[k] = 0;
          q.n = limb + 1;
        }
        q.w[limb] |= (1u << (i % 32));
      }
    }
    FlShr1(d);
  }
  FlTrim(q);
}

// What: правильно округлённое (half-even) значение точного
// V = (X + f) * 2^-S, где X > 0 целое, а дробный хвост 0 <= f < 1 приходит
// флагом rem (ненулевой остаток деления выше). Возвращает биты мантиссы и
// порядка (без знака) либо признак переполнения.
// Low-level: старшие 54 бита + guard/sticky из целой арифметики выше
// (rem идёт в sticky); субнормали — округлением целого m = V * 2^1074.
// Перенос через степень двойки (X = 2^L - 1, f > 0) закрывается естественным
// переполнением мантиссы в e2 + 1; граница нормаль/субнормаль — возвратом
// m == 2^52 (минимальная нормаль). Ни во что не lowers.
// Cost: O(лимбы).
// Thread: any.
constexpr uint64_t FlRoundBits(const FlBig &x, int s, bool rem,
                               bool *over) noexcept {
  const int L = FlBitLen(x);
  int e2 = (L - 1) - s;
  if (e2 > 1023) {
    *over = true;
    return 0;
  }
  if (e2 >= -1022) {
    // Нормаль: старшие 54 бита + guard/sticky, затем half-even до 53.
    const int drop = L - 54;
    uint64_t hi;
    bool guard = false, sticky = rem;
    if (drop <= 0) {
      hi = FlShrToU64(x, 0) << (-drop);
    } else {
      hi = FlShrToU64(x, drop);
      guard = FlBit(x, drop - 1) != 0u;
      sticky = sticky || FlAnyBelow(x, drop - 1);
    }
    uint64_t m = hi >> 1;
    const bool g = (hi & 1u) != 0u;
    if (g && (guard || sticky || ((m & 1u) != 0u))) {
      ++m;
      if (m == (1ULL << 53)) {
        m >>= 1;
        ++e2;
        if (e2 > 1023) {
          *over = true;
          return 0;
        }
      }
    }
    *over = false;
    return (static_cast<uint64_t>(e2 + 1023) << 52) |
           (m & 0x000FFFFFFFFFFFFFULL);
  }
  // Субнормаль или ноль: m = round(V * 2^1074) целым. Живые вызовы с rem
  // из E < 0 всегда попадают в ветку t < 0 (доказано в ScanFloat: там
  // субнормаль влечёт сдвиг > 1074); при E >= 0 значение >= 1 и rem идёт
  // в sticky нормальной ветки выше, сюда не попадает.
  const int t = 1074 - s;
  uint64_t m;
  if (t >= 0) {
    FlBig y = x;
    FlShl(y, t);
    m = FlShrToU64(y, 0);
  } else {
    const int drop2 = -t;
    m = FlShrToU64(x, drop2);
    const bool g2 = FlBit(x, drop2 - 1) != 0u;
    const bool s2 = FlAnyBelow(x, drop2 - 1) || rem;
    if (g2 && (s2 || ((m & 1u) != 0u))) ++m;
  }
  *over = false;
  if (m >= (1ULL << 52)) return (static_cast<uint64_t>(1) << 52);
  return m & 0x000FFFFFFFFFFFFFULL;
}

// What: разобрать десятичное число в double с единственным округлением
// (correctly rounded, half-even). Границы ошибок — как раньше (Empty,
// InvalidChar, Overflow при exp > 9999 и вне диапазона double); накопление
// в double заменено точной целой арифметикой, поэтому parse(write(x)) == x.
// Low-level: значащие цифры (≤64, отброшенный хвост — липкий sticky для
// точного tie) + точный 10^E через FlBig; округление — FlRoundBits.
// Без операций с плавающей точкой, без аллокаций.
// Cost: обычно O(цифры); худший случай (сотни в показателе) — тысячи
// операций с лимбами, стек ~0.6 КБ.
// Thread: any.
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
  // Значащие цифры (ведущие нули пропускаются), значение = D * 10^exp10.
  // За 64 цифрами хранится только липкий хвост (sticky): отброшенные цифры
  // целой части компенсируются ростом exp10 (иначе теряется порядок),
  // отброшенные цифры дробной части уже учтены в exp10; ненулевой хвост
  // идёт в sticky точного округления (иначе неверный tie на длинных
  // десятичных строках — субнормали, малые степени двойки).
  uint8_t dig[64]{};
  int nsig = 0;
  bool any = false;
  bool tail = false;
  int exp10 = 0;
  while (i < s.size() && IsDigit(s[i])) {
    any = true;
    const uint8_t d = static_cast<uint8_t>(s[i] - '0');
    if (nsig == 0 && d == 0) {
      // Ведущий нуль целой части: ни цифры, ни порядка.
    } else if (nsig < 64) {
      dig[nsig++] = d;
    } else {
      // Отброшенная цифра целой части: порядок растёт, ненулевая — sticky.
      ++exp10;
      if (d != 0) tail = true;
    }
    ++i;
  }
  if (i < s.size() && s[i] == '.') {
    ++i;
    while (i < s.size() && IsDigit(s[i])) {
      any = true;
      const uint8_t d = static_cast<uint8_t>(s[i] - '0');
      if (nsig == 0 && d == 0) {
        // Ведущий нуль дробной части: только порядок.
        --exp10;
      } else {
        if (nsig < 64) {
          dig[nsig++] = d;
        } else if (d != 0) {
          tail = true;
        }
        --exp10;
      }
      ++i;
    }
  }
  if (!any) {
    r.err = ParseError::InvalidChar;
    return r;
  }
  int exp = 0;
  bool exp_neg = false;
  if (i < s.size() && (s[i] == 'e' || s[i] == 'E')) {
    ++i;
    if (i < s.size() && (s[i] == '+' || s[i] == '-')) {
      exp_neg = (s[i] == '-');
      ++i;
    }
    if (i >= s.size() || !IsDigit(s[i])) {
      r.err = ParseError::InvalidChar;
      return r;
    }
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
    exp10 += exp_neg ? -exp : exp;
  } else if (i != s.size()) {
    r.err = ParseError::InvalidChar;
    return r;
  }
  if (nsig == 0) {
    // Все цифры — нули: знаковый ноль (точнее старого поведения, где
    // гигантский показатель давал Overflow даже для "0e-9999").
    r.ok = true;
    r.value = neg ? -0.0 : 0.0;
    return r;
  }
  // P ~ десятичный порядок значения: вне [10^-326, 10^309] ответ известен
  // без точной арифметики (границы доказаны выше через 10^(P-1) <= V < 10^P
  // и DBL_MAX < 10^309, min_subnormal/2 > 10^-326).
  const int porder = nsig + exp10;
  if (porder > 309) {
    r.err = ParseError::Overflow;
    return r;
  }
  if (porder <= -326) {
    r.ok = true;
    r.value = neg ? -0.0 : 0.0;
    return r;
  }
  // Точное значение D * 10^exp10 в FlBig, затем единственное округление.
  bool over = false;
  uint64_t bits = 0;
  if (exp10 >= 0) {
    FlBig x{};
    x.w[0] = 0;
    x.n = 1;
    for (int k = 0; k < nsig; ++k) {
      FlMul10(x);
      uint64_t carry = dig[k];
      for (int j = 0; j < x.n; ++j) {
        const uint64_t t = static_cast<uint64_t>(x.w[j]) + carry;
        x.w[j] = static_cast<uint32_t>(t);
        carry = t >> 32;
        if (carry == 0u) break;
      }
      if (carry != 0u && x.n < 80) x.w[x.n++] = static_cast<uint32_t>(carry);
    }
    FlTrim(x);
    for (int k = 0; k < exp10; ++k) FlMul10(x);
    // Округлить точное целое (S = 0); отброшенные за 64 цифрами разряды
    // идут липким хвостом (rem): иначе tie превращается в неверное чётное.
    bits = FlRoundBits(x, 0, tail, &over);
  } else {
    const int k = -exp10;
    // D как целое.
    FlBig d{};
    d.w[0] = 0;
    d.n = 1;
    for (int j = 0; j < nsig; ++j) {
      FlMul10(d);
      uint64_t carry = dig[j];
      for (int q = 0; q < d.n; ++q) {
        const uint64_t t = static_cast<uint64_t>(d.w[q]) + carry;
        d.w[q] = static_cast<uint32_t>(t);
        carry = t >> 32;
        if (carry == 0u) break;
      }
      if (carry != 0u && d.n < 80) d.w[d.n++] = static_cast<uint32_t>(carry);
    }
    FlTrim(d);
    // 10^k точное (k <= 390 из границы porder выше).
    FlBig p10{};
    p10.w[0] = 1;
    p10.n = 1;
    for (int j = 0; j < k; ++j) FlMul10(p10);
    // Сдвиг выбран так, чтобы частное имело ≥ 62 бита: Q >= 2^62 > 0.
    const int bitlen = FlBitLen(d);
    int shift = 64 + 4 * k - bitlen;
    if (shift < 0) shift = 0;
    FlBig num = d;
    FlShl(num, shift);
    FlBig q{}, qr{};
    FlDivMod(num, p10, q, qr);
    // V = (Q + R/10^k) * 2^-shift: остаток деления и отброшенный хвост
    // идут в sticky внутри.
    bits = FlRoundBits(q, shift, qr.n != 0 || tail, &over);
  }
  if (over) {
    r.err = ParseError::Overflow;
    return r;
  }
  r.ok = true;
  r.value = std::bit_cast<double>(bits | (neg ? 0x8000000000000000ULL : 0ULL));
  return r;
}

} // namespace detail_str

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr bool ParseUIntRawOk(std::string_view s, uint32_t &out) noexcept {
  detail_str::RawInt r = detail_str::ScanMagnitude(s);
  if (!r.ok || r.neg)
    return false;
  if (r.mag > static_cast<uint64_t>(std::numeric_limits<uint32_t>::max()))
    return false;
  out = static_cast<uint32_t>(r.mag);
  return true;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Result<uint64_t, ParseError> ParseUInt64(std::string_view s) noexcept {
  detail_str::RawInt r = detail_str::ScanMagnitude(s);
  if (!r.ok)
    return Result<uint64_t, ParseError>::MakeErr(r.err);
  if (r.neg) {
    return Result<uint64_t, ParseError>::MakeErr(ParseError::InvalidChar);
  }
  return Result<uint64_t, ParseError>::MakeOk(r.mag);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Result<double, ParseError> ParseDouble(std::string_view s) noexcept {
  detail_str::RawFloat r = detail_str::ScanFloat(s);
  if (!r.ok)
    return Result<double, ParseError>::MakeErr(r.err);
  return Result<double, ParseError>::MakeOk(r.value);
}


// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr char ToLowerChar(char c) noexcept {
  return (c >= 'A' && c <= 'Z') ? static_cast<char>(c + ('a' - 'A')) : c;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr char ToUpperChar(char c) noexcept {
  return (c >= 'a' && c <= 'z') ? static_cast<char>(c - ('a' - 'A')) : c;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void ToLower(std::span<char> s) noexcept {
  for (char &c : s)
    c = ToLowerChar(c);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void ToUpper(std::span<char> s) noexcept {
  for (char &c : s)
    c = ToUpperChar(c);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t ToLowerCopy(std::string_view src, std::span<char> dst) noexcept {
  const size_t n = src.size() < dst.size() ? src.size() : dst.size();
  for (size_t i = 0; i < n; ++i)
    dst[i] = ToLowerChar(src[i]);
  return n;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t ToUpperCopy(std::string_view src, std::span<char> dst) noexcept {
  const size_t n = src.size() < dst.size() ? src.size() : dst.size();
  for (size_t i = 0; i < n; ++i)
    dst[i] = ToUpperChar(src[i]);
  return n;
}


// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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


// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

template <typename Buf>
struct JsonWriter {
  // Глубина запятых покрывает kJsonMaxDepth = 32 (как парсер fn::json).
  // Глубже — fail-closed: поддерево заменяется null, взводится Overflowed,
  // лишние begin/end проглатываются до баланса; эмит всегда валидный JSON.
  static constexpr uint8_t kJsonMaxDepth = 32;
  Buf* b_ = nullptr;
  uint8_t depth_ = 0;
  bool first_[33]{};
  bool expect_value_ = false;
  bool overflow_ = false;
  uint32_t clipped_ = 0;

  JsonWriter() noexcept = default;
  explicit JsonWriter(Buf& b) noexcept { reset(b); }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void reset(Buf& b) noexcept { b_ = &b; depth_ = 0; first_[0] = true; expect_value_ = false; overflow_ = false; clipped_ = 0; }

  // What: было ли отсечение слишком глубокого поддерева (см. класс).
  // Low-level: чтение липкого флага (сбрасывается только reset),
  // ни во что не lowers.
  // Cost: O(1).
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1).
  // Source: —
  // Since: —
  bool Overflowed() const noexcept { return overflow_; }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void preValue() noexcept {
    if (b_ == nullptr) return;
    if (expect_value_) { expect_value_ = false; return; }
    if (!first_[depth_]) b_->Append(",");
    first_[depth_] = false;
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void key(std::string_view k) noexcept {
    if (b_ == nullptr || clipped_ != 0) return;
    preValue();
    appendQuoted(k);
    b_->Append(":");
    expect_value_ = true;
  }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void beginObject() noexcept { beginComposite("{"); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void endObject() noexcept { endComposite("}"); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void beginArray() noexcept { beginComposite("["); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void endArray() noexcept { endComposite("]"); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void value(std::string_view v) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); appendQuoted(v); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void value(int64_t v) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->AppendInt(v); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void value(uint64_t v) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->AppendUInt(v); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void value(int32_t v) noexcept { value(static_cast<int64_t>(v)); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void value(uint32_t v) noexcept { value(static_cast<uint64_t>(v)); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void value(float v, int prec = 2) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->AppendFloatFmt(v, prec); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void value(double v, int prec = 2) noexcept { value(static_cast<float>(v), prec); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void value(bool v) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->Append(v ? "true" : "false"); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void null() noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->Append("null"); }
  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
  void raw(std::string_view already_json) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->Append(already_json); }

  // What: открыть контейнер или null-заглушку за лимитом глубины.
  // Low-level: запятая родителя + "{" / "[" либо "null" + проглатывание.
  // Cost: O(1) + Append.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1) + Append.
  // Source: —
  // Since: —
  void beginComposite(std::string_view open) noexcept {
    if (b_ == nullptr) return;
    if (clipped_ != 0) {
      if (clipped_ != 0xFFFFFFFFu) ++clipped_;
      return;
    }
    preValue();
    if (depth_ < kJsonMaxDepth) {
      b_->Append(open);
      ++depth_;
      first_[depth_] = true;
      return;
    }
    // Лимит глубины: null-заглушка вместо поддерева, дальше — проглатывание
    // до парного закрытия (clipped_ считает вложенные открытия обоих видов).
    b_->Append("null");
    overflow_ = true;
    clipped_ = 1;
  }
  // What: закрыть контейнер (за лимитом — проглотить до баланса).
  // Low-level: счётчик clipped_ либо "}" / "]" + depth--.
  // Cost: O(1) + Append.
  // Thread: owning thread.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: O(1) + Append.
  // Source: —
  // Since: —
  void endComposite(std::string_view close) noexcept {
    if (b_ == nullptr) return;
    if (clipped_ != 0) {
      --clipped_;
      return;
    }
    if (depth_ > 0) --depth_;
    b_->Append(close);
  }

  // Unit: —
  // Thread level: —
  // Phase: —
  // Price: —
  // Source: —
  // Since: —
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
