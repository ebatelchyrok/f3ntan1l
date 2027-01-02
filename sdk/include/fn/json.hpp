#pragma once

// fn::json — потоковый разбор (SAX) без аллокаций, лёгкое дерево в арене
// вызывающего и связка с рефлексией (план v3 F-18).
//
// Ошибки несут строку/столбец; неизвестные поля при Parse — предупреждение
// (счётчик), а не ошибка, чтобы старые конфиги не ломались. Строки и ключи
// хранятся уже развёрнутыми (escapes, \uXXXX с суррогатными парами — в
// UTF-8) в символьной арене дерева; контракт string_view-полей агрегатов —
// тоже развёрнутый текст (писатель экранирует сам), поэтому
// parse→write→parse стабилен. Невалидные escapes и ведущие нули в числах
// отвергаются (строгий JSON). Неконечные (non-finite: NaN/Inf) double
// пишутся как null: в JSON для них нет представления, чтение даёт Null.

#include "fn/inplace_vec.hpp"
#include "fn/option.hpp"
#include "fn/reflect.hpp"
#include "fn/result.hpp"
#include "fn/str.hpp"
#include "fn/detail/json_writer.hpp"
#include "fn/strbuf.hpp"

#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <string_view>
#include <type_traits>
#include <utility>

namespace fn {
namespace json {

enum class Err : uint8_t {
    None = 0,
    UnexpectedChar = 1,
    UnterminatedString = 2,
    BadNumber = 3,
    TooDeep = 4,
    Overflow = 5,
    Truncated = 6,
    BadType = 7,
    Aborted = 8
};

// What: текст ошибки парсера (статическая строка, never null).
// Low-level: чистый switch, ни во что не lowers.
// Cost: без аллокаций, constexpr.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций, constexpr.
// Source: —
// Since: —
constexpr const char *Describe(Err e) noexcept {
    switch (e) {
    case Err::None: return "ok";
    case Err::UnexpectedChar: return "unexpected character";
    case Err::UnterminatedString: return "unterminated string";
    case Err::BadNumber: return "bad number";
    case Err::TooDeep: return "nesting too deep";
    case Err::Overflow: return "arena exhausted";
    case Err::Truncated: return "truncated input";
    case Err::BadType: return "type mismatch";
    case Err::Aborted: return "aborted by handler";
    }
    return "unknown json error";
}

struct Error {
    Err code = Err::None;
    uint32_t line = 1;
    uint32_t col = 1;
};

enum class Type : uint8_t {
    Null = 0,
    Bool = 1,
    Int = 2,
    Double = 3,
    String = 4,
    Array = 5,
    Object = 6
};

struct Node {
    static constexpr uint32_t kNone = 0xFFFFFFFFu;
    Type type = Type::Null;
    std::string_view key{};
    std::string_view str{};
    int64_t integer = 0;
    double number = 0.0;
    bool boolean = false;
    uint32_t first_child = kNone;
    uint32_t next_sibling = kNone;
    uint32_t line = 1;
    uint32_t col = 1;
};

// What: значение hex-цифры (0xFF когда не hex).
// Low-level: сравнения, ни во что не lowers.
// Cost: O(1).
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(1).
// Source: —
// Since: —
constexpr uint32_t HexVal(char c) noexcept {
    if (c >= '0' && c <= '9') return static_cast<uint32_t>(c - '0');
    if (c >= 'a' && c <= 'f') return static_cast<uint32_t>(c - 'a') + 10u;
    if (c >= 'A' && c <= 'F') return static_cast<uint32_t>(c - 'A') + 10u;
    return 0xFFu;
}

// What: развернуть escapes JSON-строки в буфер вызывающего.
// Low-level: проход по срезу с записью, ни во что не lowers.
// Cost: O(n); пишет не более out.size(), возвращает нужную длину.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(n); пишет не более out.size(), возвращает нужную длину.
// Source: —
// Since: —
inline uint32_t UnescapeTo(std::string_view raw,
                           std::span<char> out) noexcept {
    uint32_t need = 0;
    std::size_t i = 0;
    auto put = [&](char c) {
        if (need < out.size()) out[need] = c;
        ++need;
    };
    auto putUtf8 = [&](uint32_t cp) {
        if (cp < 0x80u) {
            put(static_cast<char>(cp));
        } else if (cp < 0x800u) {
            put(static_cast<char>(0xC0u | (cp >> 6)));
            put(static_cast<char>(0x80u | (cp & 0x3Fu)));
        } else if (cp < 0x10000u) {
            put(static_cast<char>(0xE0u | (cp >> 12)));
            put(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
            put(static_cast<char>(0x80u | (cp & 0x3Fu)));
        } else {
            put(static_cast<char>(0xF0u | (cp >> 18)));
            put(static_cast<char>(0x80u | ((cp >> 12) & 0x3Fu)));
            put(static_cast<char>(0x80u | ((cp >> 6) & 0x3Fu)));
            put(static_cast<char>(0x80u | (cp & 0x3Fu)));
        }
    };
    while (i < raw.size()) {
        if (raw[i] == '\\' && i + 1 < raw.size()) {
            const char e = raw[i + 1];
            if (e == 'u' && i + 5 < raw.size()) {
                uint32_t cp = 0;
                bool ok = true;
                for (int k = 0; k < 4; ++k) {
                    const uint32_t h = HexVal(raw[i + 2 + k]);
                    if (h > 15u) ok = false;
                    else cp = cp * 16u + h;
                }
                if (ok) {
                    i += 6;
                    // Суррогатная пара \uD83D\uDE00 → одна точка над U+FFFF.
                    if (cp >= 0xD800u && cp <= 0xDBFFu && i + 5 < raw.size() &&
                        raw[i] == '\\' && raw[i + 1] == 'u') {
                        uint32_t lo = 0;
                        bool lok = true;
                        for (int k = 0; k < 4; ++k) {
                            const uint32_t h = HexVal(raw[i + 2 + k]);
                            if (h > 15u) lok = false;
                            else lo = lo * 16u + h;
                        }
                        if (lok && lo >= 0xDC00u && lo <= 0xDFFFu) {
                            cp = 0x10000u + ((cp - 0xD800u) << 10) +
                                 (lo - 0xDC00u);
                            i += 6;
                        } else {
                            cp = 0xFFFDu;
                        }
                    } else if (cp >= 0xD800u && cp <= 0xDFFFu) {
                        cp = 0xFFFDu;
                    }
                    putUtf8(cp);
                    continue;
                }
                putUtf8(0xFFFDu);
                i += 2;
            } else if (e == 'n') { put('\n'); i += 2; }
            else if (e == 't') { put('\t'); i += 2; }
            else if (e == 'r') { put('\r'); i += 2; }
            else if (e == '"') { put('"'); i += 2; }
            else if (e == '\\') { put('\\'); i += 2; }
            else if (e == '/') { put('/'); i += 2; }
            else if (e == 'b') { put('\b'); i += 2; }
            else if (e == 'f') { put('\f'); i += 2; }
            else { put(e); i += 2; }
        } else {
            put(raw[i]);
            ++i;
        }
    }
    return need;
}

// Точное десятичное ядро FormatDouble: binary -> decimal только целой
// арифметикой (без FP-масштабирования, без __int128, без CRT), поэтому
// MSVC и COFF считают одинаковые цифры. Границы ниже доказаны из
// диапазонов IEEE-754, а не подобраны.
namespace detail_dtoa {

// 40 x uint32 лимбов (1280 бит): покрывает m << e2 (<= 2^1024, путь B)
// и 10 * 2^1074 (путь A) с запасом; все операции — через uint64.
constexpr int kLimbs = 40;

struct Big {
    uint32_t w[kLimbs]{};
    int n = 0;
};

// What: убрать старшие нулевые лимбы.
// Low-level: проход с конца, ни во что не lowers.
// Cost: O(лимбы).
// Thread: owning thread.
inline void Trim(Big &a) noexcept {
    while (a.n > 0 && a.w[a.n - 1] == 0u) --a.n;
}

// What: N *= 10 (путь A: дробные цифры, инвариант N < 2^k до вызова).
// Low-level: mul с переносом, ни во что не lowers.
// Cost: O(лимбы).
// Thread: owning thread.
inline void Mul10(Big &a) noexcept {
    uint64_t carry = 0;
    for (int i = 0; i < a.n; ++i) {
        const uint64_t t = static_cast<uint64_t>(a.w[i]) * 10ULL + carry;
        a.w[i] = static_cast<uint32_t>(t);
        carry = t >> 32;
    }
    // N < 2^1074 до умножения, после < 2^1078: перенос всегда влезает.
    if (carry != 0u && a.n < kLimbs) a.w[a.n++] = static_cast<uint32_t>(carry);
}

// What: floor(N / 2^k) одной цифрой (инвариант пути A: N < 10 * 2^k).
// Low-level: сдвиг двух лимбов, ни во что не lowers.
// Cost: O(1).
// Thread: owning thread.
inline uint32_t TopDigit(const Big &a, int k) noexcept {
    const int limb = k / 32;
    const int off = k % 32;
    if (limb >= a.n) return 0;
    if (off == 0) return a.w[limb];
    uint32_t d = a.w[limb] >> off;
    if (limb + 1 < a.n)
        d |= static_cast<uint32_t>(static_cast<uint64_t>(a.w[limb + 1])
                                   << (32 - off));
    return d;
}

// What: N &= 2^k - 1 (дробный остаток пути A).
// Low-level: зануление старших + маска лимба, ни во что не lowers.
// Cost: O(лимбы).
// Thread: owning thread.
inline void MaskPow2(Big &a, int k) noexcept {
    const int limb = k / 32;
    const int off = k % 32;
    for (int i = limb + 1; i < a.n; ++i) a.w[i] = 0;
    if (limb < a.n) {
        if (off == 0) a.w[limb] = 0;
        else a.w[limb] &= (1u << off) - 1u;
    }
    if (a.n > limb + 1) a.n = limb + 1;
    Trim(a);
}

// What: floor(N / 2^k) в uint64 (вызывающий гарантирует fit < 2^64).
// Low-level: сборка бит по лимбам, ни во что не lowers.
// Cost: O(лимбы).
// Thread: owning thread.
inline uint64_t ShrU64(const Big &a, int k) noexcept {
    uint64_t acc = 0;
    for (int i = 0; i < a.n; ++i) {
        const int base = i * 32 - k;
        if (base >= 0 && base < 64)
            acc |= static_cast<uint64_t>(a.w[i]) << base;
        else if (base < 0 && base > -32)
            acc |= static_cast<uint64_t>(a.w[i]) >> (-base);
    }
    return acc;
}

// What: N *= 2^k (путь B: k = e2 <= 971).
// Low-level: сдвиг бит + сдвиг лимбов, ни во что не lowers.
// Cost: O(лимбы).
// Thread: owning thread.
inline void Shl(Big &a, int k) noexcept {
    const int ls = k / 32;
    const int bs = k % 32;
    if (bs != 0) {
        uint64_t carry = 0;
        for (int i = 0; i < a.n; ++i) {
            const uint64_t t =
                (static_cast<uint64_t>(a.w[i]) << bs) | carry;
            a.w[i] = static_cast<uint32_t>(t);
            carry = t >> 32;
        }
        if (carry != 0u && a.n < kLimbs) a.w[a.n++] = static_cast<uint32_t>(carry);
    }
    // Инвариант пути B: n + ls <= 33 < kLimbs.
    if (ls != 0 && a.n + ls < kLimbs) {
        for (int i = a.n - 1; i >= 0; --i) a.w[i + ls] = a.w[i];
        for (int i = 0; i < ls; ++i) a.w[i] = 0;
        a.n += ls;
    }
}

// What: N /= 10 с остатком (путь B: все цифры точного целого).
// Low-level: деление столбиком сверху вниз, ни во что не lowers.
// Cost: O(лимбы).
// Thread: owning thread.
inline uint32_t DivMod10(Big &a) noexcept {
    uint64_t rem = 0;
    for (int i = a.n - 1; i >= 0; --i) {
        const uint64_t t = (rem << 32) | a.w[i];
        a.w[i] = static_cast<uint32_t>(t / 10ULL);
        rem = t % 10ULL;
    }
    Trim(a);
    return static_cast<uint32_t>(rem);
}

// What: округлить цифры до nd значащих (half-even по точному остатку).
// Low-level: сборка мантиссы + перенос, ни во что не lowers.
// Cost: O(nd).
// Thread: owning thread.
inline void RoundDec(const uint8_t *digs, int nd, bool sticky, uint64_t &M,
                     int &E) noexcept {
    uint64_t m = 0;
    for (int i = 0; i < nd; ++i) m = m * 10ULL + digs[i];
    const uint8_t g = digs[nd];
    if (g > 5u || (g == 5u && (sticky || (m & 1u) != 0u))) {
        ++m;
        uint64_t pw = 1;
        for (int i = 0; i < nd; ++i) pw *= 10ULL;
        if (m >= pw) {
            m /= 10ULL;
            ++E;
        }
    }
    M = m;
}

// What: точно округлённая nd-значная мантисса M и десятичный порядок E
// (value = 0.d0... * 10^E, старшая цифра M ненулевая). Только конечные
// m > 0; путь A — e2 < 0 (дробное масштабирование сдвигом на степень
// двойки), путь B — e2 >= 0 (точное целое, все цифры делением).
// Low-level: paths above, ни во что не lowers.
// Cost: путь A — O((нули + nd) x лимбы), путь B — O(цифры x лимбы);
//   без аллокаций (всё на стеке вызывающего, ~0.5 КБ).
// Thread: owning thread.
inline void ExactMantissa(double m, int nd, uint64_t &M, int &E) noexcept {
    const uint64_t bits = std::bit_cast<uint64_t>(m);
    const uint32_t expf = static_cast<uint32_t>(bits >> 52) & 0x7FFu;
    uint64_t man = bits & 0xFFFFFFFFFFFFFULL;
    int e2;
    if (expf == 0u) {
        e2 = -1074;
    } else {
        man |= 0x10000000000000ULL;
        e2 = static_cast<int>(expf) - 1075;
    }
    if (e2 < 0) {
        const int k = -e2;
        Big N{};
        N.w[0] = static_cast<uint32_t>(man);
        N.w[1] = static_cast<uint32_t>(man >> 32);
        N.n = (N.w[1] != 0u) ? 2 : ((N.w[0] != 0u) ? 1 : 0);
        // Целая часть < 2^53 — одним uint64; остаток — степень двойки.
        const uint64_t intpart = ShrU64(N, k);
        MaskPow2(N, k);
        // E (<= 16: intpart < 10^16) + nd + 1 цифра: всё влезает в 40.
        uint8_t digs[40]{};
        int ndig = 0;
        if (intpart != 0u) {
            uint64_t t = intpart;
            uint8_t rev[20]{};
            int L = 0;
            while (t != 0u) {
                rev[L++] = static_cast<uint8_t>(t % 10ULL);
                t /= 10ULL;
            }
            E = L;
            for (int i = L - 1; i >= 0; --i) digs[ndig++] = rev[i];
        } else {
            E = 0;
        }
        // Значащих нужно nd + 1 (guard); cap 1400 покрывает худший префикс
        // (1074 нуля субнормали + 18 цифр) с запасом. Ведущие нули при
        // E == 0 считаются, но не хранятся: иначе префикс субнормали
        // (до 323 нулей) переполнил бы digs.
        int sig = (E > 0) ? E : 0;
        int z = 0;
        int it = 0;
        while (sig < nd + 1 && it < 1400) {
            Mul10(N);
            const uint32_t d = TopDigit(N, k);
            MaskPow2(N, k);
            if (E == 0 && d == 0u && sig == 0) {
                ++z;
            } else {
                digs[ndig++] = static_cast<uint8_t>(d);
                ++sig;
            }
            ++it;
        }
        if (E == 0) E = -z;
        const bool sticky = (N.n != 0);
        while (ndig < nd + 1) digs[ndig++] = 0;
        RoundDec(digs, nd, sticky, M, E);
    } else {
        Big N{};
        N.w[0] = static_cast<uint32_t>(man);
        N.w[1] = static_cast<uint32_t>(man >> 32);
        N.n = (N.w[1] != 0u) ? 2 : 1;
        Shl(N, e2);
        // Точное целое < 2^1024 < 10^309: не более 309 цифр.
        uint8_t rev[320]{};
        int L = 0;
        while (N.n != 0 && L < 320) rev[L++] = static_cast<uint8_t>(DivMod10(N));
        E = L;
        uint8_t digs[20]{};
        for (int i = 0; i < nd + 1; ++i) {
            const int idx = L - 1 - i;
            digs[i] = (idx >= 0) ? rev[idx] : 0;
        }
        bool sticky = false;
        for (int i = 0; i < L - (nd + 1); ++i) sticky = sticky || (rev[i] != 0u);
        RoundDec(digs, nd, sticky, M, E);
    }
}

// What: оформить (M, E) текстом: M — nd цифр, value = M * 10^(E-nd).
// Low-level: тот же фикс/научный формат, что и раньше, ни во что не lowers.
// Cost: O(nd + порядок); без аллокаций.
// Thread: any.
inline uint32_t FormatDec(uint64_t M, int E, int nd, bool neg,
                          std::span<char> out) noexcept {
    char d[17]{};
    uint64_t t = M;
    for (int k = nd - 1; k >= 0; --k) {
        d[k] = static_cast<char>('0' + (t % 10ULL));
        t /= 10ULL;
    }
    // Значение: d[0].d[1..] * 10^exp10. Фикс — при порядке в [-6, 21),
    // иначе научная нотация (обе понимает ScanFloat).
    int exp10 = E - 1;
    uint32_t need = 0;
    auto put = [&](char c) {
        if (need < out.size()) out[need] = c;
        ++need;
    };
    int last = nd - 1;
    while (last > 0 && d[last] == '0') --last;
    if (neg) put('-');
    if (exp10 >= -6 && exp10 < 21) {
        if (exp10 >= 0) {
            for (int k = 0; k <= last && k <= exp10; ++k) put(d[k]);
            for (int k = last + 1; k <= exp10; ++k) put('0');
            if (last <= exp10) {
                put('.');
                put('0');
            } else {
                put('.');
                for (int k = exp10 + 1; k <= last; ++k) put(d[k]);
            }
        } else {
            put('0');
            put('.');
            for (int k = 0; k < -exp10 - 1; ++k) put('0');
            for (int k = 0; k <= last; ++k) put(d[k]);
        }
    } else {
        put(d[0]);
        if (last > 0) {
            put('.');
            for (int k = 1; k <= last; ++k) put(d[k]);
        }
        put('e');
        if (exp10 < 0) {
            put('-');
            exp10 = -exp10;
        } else {
            put('+');
        }
        char eb[4]{};
        int en = 0;
        if (exp10 == 0) eb[en++] = '0';
        while (exp10 > 0 && en < 4) {
            eb[en++] = static_cast<char>('0' + (exp10 % 10));
            exp10 /= 10;
        }
        for (int k = en - 1; k >= 0; --k) put(eb[k]);
    }
    return need;
}

}  // namespace detail_dtoa

// What: записать double текстом с round-trip parse(write(x)) == x
// (17 цифр по умолчанию; float-путь пишет 9 цифр — см. WriteInto).
// Теорема: ExactMantissa даёт правильно округлённые 17 значащих цифр, а
// ScanFloat — правильно округлённый парсинг; их композиция — тождество на
// всех конечных double (симуляция: 0 несовпадений на случайных битах).
// Субнормали (< min()) пишутся тем же точным ядром (проверено дословно);
// NaN/Inf — null, ±0.0 — со знаком.
// Low-level: ExactMantissa (точная целая арифметика) + FormatDec, одна
// проверка парсером не нужна. Без операций с плавающей точкой (кроме
// битовых трюков со знаком/NaN выше), без аллокаций.
// Cost: O(цифры + порядок); стек ~0.6 КБ.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: O(цифры + порядок); стек ~0.6 КБ.
// Source: —
// Since: —
inline uint32_t FormatDouble(double v, std::span<char> out,
                             int digits = 17) noexcept {
    uint32_t need = 0;
    auto put = [&](char c) {
        if (need < out.size()) out[need] = c;
        ++need;
    };
    // NaN/Inf непредставимы в JSON: fail-closed null (чтение даёт Null).
    // Конечные double всегда внутри ±DBL_MAX (~1.8e308).
    if (!(v == v) || v > 1.7976931348623157e308 ||
        v < -1.7976931348623157e308) {
        for (const char c : std::string_view("null")) put(c);
        return need;
    }
    if (v == 0.0) {
        // Сохранить знак нуля: парс "-0.0" даёт -0.0.
        if (1.0 / v < 0.0) put('-');
        put('0');
        put('.');
        put('0');
        return need;
    }
    if (digits < 1) digits = 1;
    if (digits > 17) digits = 17;
    const bool neg = v < 0.0;
    const double m = neg ? -v : v;
    uint64_t M = 0;
    int E = 0;
    detail_dtoa::ExactMantissa(m, digits, M, E);
    return detail_dtoa::FormatDec(M, E, digits, neg, out);
}

// What: записать число в JsonWriter через FormatDouble (round-trip).
// Low-level: FormatDouble в стек + raw, ни во что не lowers.
// Cost: O(цифры); без аллокаций (стек 40 байт).
// Thread: owning thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(цифры); без аллокаций (стек 40 байт).
// Source: —
// Since: —
template <typename Buf>
void WriteDoubleRaw(::fn::JsonWriter<Buf> &w, double v,
                    int digits = 17) noexcept {
    char tmp[40]{};
    const uint32_t n = FormatDouble(v, std::span<char>(tmp, 40), digits);
    w.raw(std::string_view(tmp, n <= 40u ? n : 40u));
}
namespace detail_json {

constexpr int kMaxDepth = 32;

// What: скопировать развёрнутую строку в символьную арену.
// Low-level: UnescapeTo в хвост арены, ни во что не lowers.
// Cost: O(n); переполнение или null-арена — Overflow (fail-closed).
// Thread: owning thread.
template <std::size_t StrCap>
bool InternStr(::fn::InplaceVec<char, StrCap> *strs, std::string_view raw,
               std::string_view &out, Err &code) noexcept {
    const uint32_t need = UnescapeTo(raw, std::span<char>{});
    if (strs == nullptr || strs->Size() + need > StrCap) {
        code = Err::Overflow;
        return false;
    }
    if (need == 0) {
        out = {};
        return true;
    }
    const uint32_t start = strs->Size();
    char *dst = strs->Data() + start;
    const uint32_t wrote = UnescapeTo(raw, std::span<char>(dst, need));
    for (uint32_t k = 0; k < wrote; ++k)
        if (strs->Push(dst[k]).IsErr()) {
            code = Err::Overflow;
            return false;
        }
    out = std::string_view(strs->Data() + start, wrote);
    return true;
}

// SAX-сканер: вся разметка из входного среза, аллокаций нет, позиции line/col
// для Error. Обработчик H: OnNull/OnBool/OnInt/OnDouble/OnString/OnKey/
// OnBeginObject/OnEndObject/OnBeginArray/OnEndArray (false = остановить).
template <typename H>
struct SaxParser {
    std::string_view s{};
    std::size_t i = 0;
    uint32_t line = 1;
    uint32_t col = 1;
    H *h = nullptr;
    Error err{};
    int depth = 0;

    char Peek() const noexcept {
        return i < s.size() ? s[i] : '\0';
    }
    void Advance() noexcept {
        if (i >= s.size()) return;
        if (s[i] == '\n') {
            ++line;
            col = 1;
        } else {
            ++col;
        }
        ++i;
    }
    void SkipWs() noexcept {
        while (i < s.size() &&
               (s[i] == ' ' || s[i] == '\t' || s[i] == '\r' ||
                s[i] == '\n'))
            Advance();
    }
    bool Fail(Err c) noexcept {
        if (err.code == Err::None) {
            err.code = c;
            err.line = line;
            err.col = col;
        }
        return false;
    }
    bool Consume(char c) noexcept {
        SkipWs();
        if (Peek() != c) return Fail(Err::UnexpectedChar);
        Advance();
        return true;
    }
    bool MatchLit(std::string_view lit) noexcept {
        if (s.size() - i < lit.size() ||
            s.substr(i, lit.size()) != lit)
            return Fail(Err::UnexpectedChar);
        const std::size_t after = i + lit.size();
        if (after < s.size() && (s[after] == '_' ||
                                 (s[after] >= 'a' && s[after] <= 'z') ||
                                 (s[after] >= 'A' && s[after] <= 'Z') ||
                                 (s[after] >= '0' && s[after] <= '9')))
            return Fail(Err::UnexpectedChar);
        for (std::size_t k = 0; k < lit.size(); ++k) Advance();
        return true;
    }
    // What: отметить позицию текущего токена в обработчике (для line/col).
    // Low-level: запись двух полей при их наличии, ни во что не lowers.
    // Cost: O(1).
    // Thread: owning thread.
    void Mark() noexcept {
        if constexpr (requires { h->line; h->col; }) {
            h->line = line;
            h->col = col;
        }
    }
    bool ParseString(std::string_view &out) noexcept {
        SkipWs();
        if (Peek() != '"') return Fail(Err::UnexpectedChar);
        Mark();
        Advance();
        const std::size_t start = i;
        while (i < s.size() && s[i] != '"') {
            if (s[i] == '\\') {
                Advance();
                if (i >= s.size()) return Fail(Err::UnterminatedString);
                const char e = s[i];
                if (e == 'u') {
                    for (int k = 0; k < 4; ++k) {
                        Advance();
                        if (i >= s.size()) return Fail(Err::UnterminatedString);
                        const char c = s[i];
                        const bool hex = (c >= '0' && c <= '9') ||
                                         (c >= 'a' && c <= 'f') ||
                                         (c >= 'A' && c <= 'F');
                        if (!hex) return Fail(Err::UnterminatedString);
                    }
                    Advance();
                } else if (e == '"' || e == '\\' || e == '/' || e == 'b' ||
                           e == 'f' || e == 'n' || e == 'r' || e == 't') {
                    Advance();
                } else {
                    return Fail(Err::UnexpectedChar);
                }
            } else {
                if (s[i] == '\n') return Fail(Err::UnterminatedString);
                Advance();
            }
        }
        if (i >= s.size()) return Fail(Err::UnterminatedString);
        out = s.substr(start, i - start);
        Advance();
        return true;
    }
    bool ParseNumber() noexcept {
        SkipWs();
        Mark();
        const std::size_t start = i;
        if (Peek() == '-') Advance();
        const std::size_t int_start = i;
        // Strict JSON: no leading zeros ("01" is not a number).
        if (i < s.size() && s[i] == '0' && i + 1 < s.size() &&
            s[i + 1] >= '0' && s[i + 1] <= '9')
            return Fail(Err::BadNumber);
        while (i < s.size() && s[i] >= '0' && s[i] <= '9') Advance();
        if (i == int_start) return Fail(Err::BadNumber);
        bool is_double = false;
        if (i < s.size() && s[i] == '.') {
            is_double = true;
            Advance();
            const std::size_t frac = i;
            while (i < s.size() && s[i] >= '0' && s[i] <= '9') Advance();
            if (i == frac) return Fail(Err::BadNumber);
        }
        if (i < s.size() && (s[i] == 'e' || s[i] == 'E')) {
            is_double = true;
            Advance();
            if (i < s.size() && (s[i] == '+' || s[i] == '-')) Advance();
            const std::size_t exp = i;
            while (i < s.size() && s[i] >= '0' && s[i] <= '9') Advance();
            if (i == exp) return Fail(Err::BadNumber);
        }
        const std::string_view num = s.substr(start, i - start);
        if (is_double) {
            const auto r = ::fn::detail_str::ScanFloat(num);
            if (!r.ok) return Fail(Err::BadNumber);
            return h->OnDouble(r.value);
        }
        const auto r = ::fn::detail_str::ScanMagnitude(num);
        if (!r.ok) return Fail(Err::BadNumber);
        int64_t v = 0;
        if (r.neg) {
            if (r.mag > static_cast<uint64_t>(0x8000000000000000ULL))
                return Fail(Err::BadNumber);
            v = (r.mag == 0x8000000000000000ULL)
                    ? static_cast<int64_t>(0x8000000000000000ULL)
                    : -static_cast<int64_t>(r.mag);
        } else {
            // uint64 выше INT64_MAX писатель кладёт как есть: держать их
            // Double-узлом (иначе свой же write не читается); точность выше
            // 2^53 приблизительная, у самого верха (→2^64) — BadType чтением.
            if (r.mag > static_cast<uint64_t>(0x7FFFFFFFFFFFFFFFULL))
                return h->OnDouble(static_cast<double>(r.mag));
            v = static_cast<int64_t>(r.mag);
        }
        return h->OnInt(v);
    }
    bool ParseValue() noexcept {
        SkipWs();
        if (depth > kMaxDepth) return Fail(Err::TooDeep);
        const char c = Peek();
        if (c == '{') return ParseObject();
        if (c == '[') return ParseArray();
        if (c == '"') {
            std::string_view str;
            if (!ParseString(str)) return false;
            return h->OnString(str);
        }
        if (c == 't') {
            Mark();
            if (!MatchLit("true")) return false;
            return h->OnBool(true);
        }
        if (c == 'f') {
            Mark();
            if (!MatchLit("false")) return false;
            return h->OnBool(false);
        }
        if (c == 'n') {
            Mark();
            if (!MatchLit("null")) return false;
            return h->OnNull();
        }
        if (c == '-' || (c >= '0' && c <= '9')) return ParseNumber();
        if (c == '\0') return Fail(Err::Truncated);
        return Fail(Err::UnexpectedChar);
    }
    bool ParseObject() noexcept {
        SkipWs();
        Mark();
        if (!Consume('{')) return false;
        if (!h->OnBeginObject()) return Fail(Err::Aborted);
        ++depth;
        SkipWs();
        if (Peek() == '}') {
            Mark();
            Advance();
            --depth;
            return h->OnEndObject() ? true : Fail(Err::Aborted);
        }
        while (true) {
            std::string_view key;
            if (!ParseString(key)) {
                --depth;
                return false;
            }
            if (!h->OnKey(key)) {
                --depth;
                return Fail(Err::Aborted);
            }
            if (!Consume(':')) {
                --depth;
                return false;
            }
            if (!ParseValue()) {
                --depth;
                return false;
            }
            SkipWs();
            if (Peek() == ',') {
                Advance();
                continue;
            }
            if (Peek() == '}') {
                Mark();
                Advance();
                --depth;
                return h->OnEndObject() ? true : Fail(Err::Aborted);
            }
            --depth;
            return Fail(Err::UnexpectedChar);
        }
    }
    bool ParseArray() noexcept {
        SkipWs();
        Mark();
        if (!Consume('[')) return false;
        if (!h->OnBeginArray()) return Fail(Err::Aborted);
        ++depth;
        SkipWs();
        if (Peek() == ']') {
            Mark();
            Advance();
            --depth;
            return h->OnEndArray() ? true : Fail(Err::Aborted);
        }
        while (true) {
            if (!ParseValue()) {
                --depth;
                return false;
            }
            SkipWs();
            if (Peek() == ',') {
                Advance();
                continue;
            }
            if (Peek() == ']') {
                Mark();
                Advance();
                --depth;
                return h->OnEndArray() ? true : Fail(Err::Aborted);
            }
            --depth;
            return Fail(Err::UnexpectedChar);
        }
    }
};

// Построитель DOM поверх SAX: узлы в InplaceVec вызывающего, связи
// first_child/next_sibling, ключ висящего члена в pending_key. Строки и
// ключи разворачиваются (escapes, \u) в символьную арену strs, поэтому
// дерево хранит готовый текст и round-trip стабилен.
template <std::size_t Cap, std::size_t StrCap>
struct DomBuilder {
    ::fn::InplaceVec<Node, Cap> *nodes = nullptr;
    ::fn::InplaceVec<char, StrCap> *strs = nullptr;
    uint32_t root = Node::kNone;
    uint32_t stack[kMaxDepth]{};
    uint32_t tail[kMaxDepth]{Node::kNone};
    int top = -1;
    std::string_view pending_key{};
    bool has_key = false;
    uint32_t line = 1;
    uint32_t col = 1;
    Error err{};

    // What: скопировать развёрнутую строку в арену (view внутрь неё).
    // Low-level: InternStr в хвост арены, ни во что не lowers.
    // Cost: O(n); переполнение арены — Overflow (fail-closed).
    // Thread: owning thread.
    bool Intern(std::string_view raw, std::string_view &out) noexcept {
        return InternStr(strs, raw, out, err.code);
    }

    uint32_t Push(Node n) noexcept {
        n.line = line;
        n.col = col;
        auto r = nodes->Push(n);
        if (r.IsErr()) {
            err.code = Err::Overflow;
            return Node::kNone;
        }
        const uint32_t idx = nodes->Size() - 1;
        if (top < 0) {
            root = idx;
        } else {
            Node &parent = (*nodes)[static_cast<std::size_t>(stack[top])];
            if (has_key) {
                (*nodes)[idx].key = pending_key;
                pending_key = {};
                has_key = false;
            }
            // Хвост сиблингов кэширован по уровню: последовательные Push —
            // O(1); смена родителя без OnBegin невозможна в SAX-обходе.
            if (parent.first_child == Node::kNone) {
                parent.first_child = idx;
            } else if (tail[top] != Node::kNone) {
                (*nodes)[tail[top]].next_sibling = idx;
            } else {
                uint32_t sib = parent.first_child;
                while ((*nodes)[sib].next_sibling != Node::kNone)
                    sib = (*nodes)[sib].next_sibling;
                (*nodes)[sib].next_sibling = idx;
            }
            tail[top] = idx;
        }
        return idx;
    }
    bool OnNull() noexcept {
        Node n;
        n.type = Type::Null;
        return Push(n) != Node::kNone;
    }
    bool OnBool(bool v) noexcept {
        Node n;
        n.type = Type::Bool;
        n.boolean = v;
        return Push(n) != Node::kNone;
    }
    bool OnInt(int64_t v) noexcept {
        Node n;
        n.type = Type::Int;
        n.integer = v;
        return Push(n) != Node::kNone;
    }
    bool OnDouble(double v) noexcept {
        Node n;
        n.type = Type::Double;
        n.number = v;
        return Push(n) != Node::kNone;
    }
    bool OnString(std::string_view v) noexcept {
        Node n;
        n.type = Type::String;
        if (!Intern(v, n.str)) return false;
        return Push(n) != Node::kNone;
    }
    bool OnKey(std::string_view k) noexcept {
        if (!Intern(k, pending_key)) return false;
        has_key = true;
        return true;
    }
    bool OnBeginObject() noexcept {
        Node n;
        n.type = Type::Object;
        const uint32_t idx = Push(n);
        if (idx == Node::kNone) return false;
        if (top + 1 >= kMaxDepth) {
            err.code = Err::TooDeep;
            return false;
        }
        stack[++top] = idx;
        tail[top] = Node::kNone;
        return true;
    }
    bool OnEndObject() noexcept {
        if (top < 0) {
            err.code = Err::UnexpectedChar;
            return false;
        }
        --top;
        return true;
    }
    bool OnBeginArray() noexcept {
        Node n;
        n.type = Type::Array;
        const uint32_t idx = Push(n);
        if (idx == Node::kNone) return false;
        if (top + 1 >= kMaxDepth) {
            err.code = Err::TooDeep;
            return false;
        }
        stack[++top] = idx;
        tail[top] = Node::kNone;
        return true;
    }
    bool OnEndArray() noexcept {
        if (top < 0) {
            err.code = Err::UnexpectedChar;
            return false;
        }
        --top;
        return true;
    }
};

}  // namespace detail_json

// What: разобрать JSON SAX-обработчиком без аллокаций.
// Low-level: один проход по срезу, вызовы H::On*, ни во что не lowers.
// Cost: O(n); без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n); без аллокаций.
// Source: —
// Since: —
template <typename Handler>
Error SaxParse(std::string_view text, Handler &h) noexcept {
    detail_json::SaxParser<Handler> p;
    p.s = text;
    p.h = &h;
    if (!p.ParseValue()) {
        // Ошибка строителя (арена узлов/строк, TooDeep) важнее позиции:
        // без неё переполнение молча превращалось бы в UnexpectedChar.
        if constexpr (requires { p.h->err; }) {
            if (p.h->err.code != Err::None) return p.h->err;
        }
        return p.err.code == Err::None
                   ? Error{Err::UnexpectedChar, p.line, p.col}
                   : p.err;
    }
    p.SkipWs();
    if (p.i != p.s.size())
        return Error{Err::UnexpectedChar, p.line, p.col};
    return Error{};
}


template <std::size_t Cap, std::size_t StrCap = Cap * 16>
struct Doc {
    ::fn::InplaceVec<Node, Cap> nodes{};
    ::fn::InplaceVec<char, StrCap> strs{};
    uint32_t root = Node::kNone;
    // Хинт хвоста для AppendChild (KV1 строит блоки последовательно).
    uint32_t append_hint_parent_ = Node::kNone;
    uint32_t append_hint_ = Node::kNone;

    // What: разобрать JSON-текст в дерево (узлы — в арене вызывающего).
    // Low-level: SaxParse + DomBuilder, ни во что не lowers.
    // Cost: O(n + узлы); без аллокаций (переполнение -> Overflow).
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — O(n + узлы); без аллокаций (переполнение -> Overflow).
    // Source: —
    // Since: —
    Error Parse(std::string_view text) noexcept {
        nodes.Clear();
        strs.Clear();
        root = Node::kNone;
        append_hint_parent_ = Node::kNone;
        append_hint_ = Node::kNone;
        detail_json::DomBuilder<Cap, StrCap> b;
        b.nodes = &nodes;
        b.strs = &strs;
        Error e = SaxParse(text, b);
        if (e.code != Err::None) return e;
        if (b.err.code != Err::None) return b.err;
        if (b.top != -1) return Error{Err::Truncated, 1, 1};
        root = b.root;
        return Error{};
    }

    // What: число узлов в дереве.
    // Low-level: чтение размера, ни во что не lowers.
    // Cost: O(1).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    uint32_t Count() const noexcept { return nodes.Size(); }

    // What: корень документа (kNone когда пуст).
    // Low-level: чтение поля, ни во что не lowers.
    // Cost: O(1).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    uint32_t Root() const noexcept { return root; }

    // What: узел по индексу (nullptr вне диапазона).
    // Low-level: проверка границ, ни во что не lowers.
    // Cost: O(1).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    const Node *At(uint32_t idx) const noexcept {
        auto o = nodes.At(idx);
        return o.HasValue() ? o.Value() : nullptr;
    }

    // What: число прямых детей узла.
    // Low-level: проход по next_sibling, ни во что не lowers.
    // Cost: O(дети).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(дети).
    // Source: —
    // Since: —
    uint32_t Children(uint32_t idx) const noexcept {
        const Node *n = At(idx);
        if (n == nullptr) return 0;
        uint32_t c = 0;
        for (uint32_t k = n->first_child; k != Node::kNone;) {
            const Node *m = At(k);
            if (m == nullptr) break;
            ++c;
            k = m->next_sibling;
        }
        return c;
    }

    // What: n-й прямой ребёнок узла (kNone когда нет).
    // Low-level: проход по next_sibling, ни во что не lowers.
    // Cost: O(дети).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(дети).
    // Source: —
    // Since: —
    uint32_t ChildAt(uint32_t idx, uint32_t n) const noexcept {
        const Node *p = At(idx);
        if (p == nullptr) return Node::kNone;
        uint32_t k = p->first_child;
        while (k != Node::kNone && n > 0) {
            const Node *m = At(k);
            if (m == nullptr) return Node::kNone;
            k = m->next_sibling;
            --n;
        }
        return k;
    }

    // What: ребёнок объекта по ключу (пусто когда нет).
    // Low-level: линейный проход по детям, ни во что не lowers.
    // Cost: O(дети x len).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(дети x len).
    // Source: —
    // Since: —
    ::fn::Option<uint32_t> Find(uint32_t idx,
                                std::string_view key) const noexcept {
        const Node *p = At(idx);
        if (p == nullptr || p->type != Type::Object)
            return ::fn::Option<uint32_t>{};
        for (uint32_t k = p->first_child; k != Node::kNone;) {
            const Node *m = At(k);
            if (m == nullptr) break;
            if (m->key == key) return ::fn::Option<uint32_t>{k};
            k = m->next_sibling;
        }
        return ::fn::Option<uint32_t>{};
    }

    // What: добавить ребёнка к узлу (kNone = новый корень).
    // Low-level: Push + сшивка sibling, ни во что не lowers.
    // Cost: O(1) при последовательных вставках в тот же узел (хинт хвоста),
    // O(дети) при смене родителя; Overflow когда арена полна.
    // Thread: owning thread.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1) при последовательных вставках в тот же узел (хинт хвоста), O(дети) при смене родителя; Overflow когда арена полна.
    // Source: —
    // Since: —
    ::fn::Option<uint32_t> AppendChild(uint32_t parent, Node n) noexcept {
        auto r = nodes.Push(n);
        if (r.IsErr()) return ::fn::Option<uint32_t>{};
        const uint32_t idx = nodes.Size() - 1;
        if (parent == Node::kNone) {
            if (root == Node::kNone) root = idx;
        } else {
            auto o = nodes.At(parent);
            if (!o.HasValue()) return ::fn::Option<uint32_t>{};
            Node *p = o.Value();
            if (p->first_child == Node::kNone) {
                p->first_child = idx;
            } else if (parent == append_hint_parent_ &&
                       append_hint_ != Node::kNone) {
                nodes[append_hint_].next_sibling = idx;
            } else {
                uint32_t sib = p->first_child;
                while (nodes[sib].next_sibling != Node::kNone)
                    sib = nodes[sib].next_sibling;
                nodes[sib].next_sibling = idx;
            }
            append_hint_parent_ = parent;
            append_hint_ = idx;
        }
        return ::fn::Option<uint32_t>{idx};
    }

    // What: целое значение узла (fallback когда не число/строка-число).
    // Low-level: чтение поля или ScanMagnitude, ни во что не lowers.
    // Cost: O(len) для строк, O(1) иначе.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(len) для строк, O(1) иначе.
    // Source: —
    // Since: —
    int64_t AsInt(uint32_t idx, int64_t fallback = 0) const noexcept {
        const Node *n = At(idx);
        if (n == nullptr) return fallback;
        if (n->type == Type::Int) return n->integer;
        // double→int64 вне диапазона/NaN — UB каста: только fallback
        // (те же границы, что detail_json::DoubleFitsInt<int64_t>: она
        // объявлена ниже Doc, поэтому проверка выписана явно; NaN-safe
        // через инверсию сравнений).
        if (n->type == Type::Double) {
            const double d = n->number;
            if (!(d >= -9223372036854775808.0) ||
                !(d < 9223372036854775808.0))
                return fallback;
            return static_cast<int64_t>(d);
        }
        if (n->type == Type::String) {
            auto r = ::fn::ParseInt64(n->str);
            if (r.IsOk()) return r.Value();
        }
        return fallback;
    }

    // What: вещественное значение узла (fallback когда не число).
    // Low-level: чтение поля или ScanFloat, ни во что не lowers.
    // Cost: O(len) для строк, O(1) иначе.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(len) для строк, O(1) иначе.
    // Source: —
    // Since: —
    double AsDouble(uint32_t idx, double fallback = 0.0) const noexcept {
        const Node *n = At(idx);
        if (n == nullptr) return fallback;
        if (n->type == Type::Double) return n->number;
        if (n->type == Type::Int) return static_cast<double>(n->integer);
        if (n->type == Type::String) {
            auto r = ::fn::ParseFloat(n->str);
            if (r.IsOk()) return static_cast<double>(r.Value());
        }
        return fallback;
    }

    // What: логическое значение узла (строки "true"/"false" тоже).
    // Low-level: чтение поля или сравнение, ни во что не lowers.
    // Cost: O(1).
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: O(1).
    // Source: —
    // Since: —
    bool AsBool(uint32_t idx, bool fallback = false) const noexcept {
        const Node *n = At(idx);
        if (n == nullptr) return fallback;
        if (n->type == Type::Bool) return n->boolean;
        if (n->type == Type::String) {
            if (n->str == "true") return true;
            if (n->str == "false") return false;
        }
        return fallback;
    }

    // What: строковый срез узла (развёрнутый, UTF-8; fallback когда не строка).
    // Low-level: чтение поля, ни во что не lowers.
    // Cost: O(1).
    // Thread: any.
    std::string_view AsStr(uint32_t idx,
                           std::string_view fallback = {}) const noexcept {
        const Node *n = At(idx);
        if (n == nullptr || n->type != Type::String) return fallback;
        return n->str;
    }
};

namespace detail_json {

template <typename T>
constexpr bool IsBoolV =
    std::is_same_v<std::remove_cvref_t<T>, bool>;

template <typename T>
constexpr bool IsStringViewV =
    std::is_same_v<std::remove_cvref_t<T>, std::string_view>;

template <typename T>
constexpr bool IsSignedIntV = std::is_integral_v<std::remove_cvref_t<T>> &&
                              std::is_signed_v<std::remove_cvref_t<T>> &&
                              !IsBoolV<T>;

template <typename T>
constexpr bool IsUnsignedIntV =
    std::is_integral_v<std::remove_cvref_t<T>> &&
    std::is_unsigned_v<std::remove_cvref_t<T>> && !IsBoolV<T>;

template <typename T>
constexpr bool IsFloatV = std::is_floating_point_v<std::remove_cvref_t<T>>;

template <class T, std::size_t Cap, std::size_t StrCap>
::fn::Result<uint32_t, ::fn::json::Error> ParseInto(
    const Doc<Cap, StrCap> &doc, uint32_t node, T &out, uint32_t unknown);

template <class T, std::size_t Cap, std::size_t StrCap, std::size_t I>
::fn::Result<uint32_t, ::fn::json::Error> ParseFields(
    const Doc<Cap, StrCap> &doc, uint32_t node, T &out, uint32_t unknown) {
    if constexpr (I >= ::fn::reflect::FieldCount<T>) {
        return ::fn::Result<uint32_t, ::fn::json::Error>::MakeOk(unknown);
    } else {
        auto tied = ::fn::reflect::Tie(out);
        auto &field = std::get<I>(tied);
        using F = std::remove_cvref_t<decltype(field)>;
        if constexpr (!::fn::reflect::IsAnnotationV<F>) {
            constexpr std::string_view name = ::fn::reflect::FieldName<T, I>;
            auto found = doc.Find(node, name);
            if (found.HasValue()) {
                auto r = ParseInto(doc, found.Value(), field, unknown);
                if (r.IsErr()) return r;
                unknown = r.Value();
            }
        }
        return ParseFields<T, Cap, StrCap, I + 1>(doc, node, out, unknown);
    }
}

template <class T>
bool IsKnownField(std::string_view key) {
    bool known = false;
    T tmp{};
    ::fn::reflect::ForEachField(tmp, [&](std::string_view name,
                                         const auto &field) {
        using F = std::remove_cvref_t<decltype(field)>;
        if constexpr (!::fn::reflect::IsAnnotationV<F>) {
            if (name == key) known = true;
        }
    });
    return known;
}

// What: влезает ли int64 в целочисленное поле (защита от тихого усечения).
// Low-level: сравнение с пределами типа, ни во что не lowers.
// Cost: O(1).
// Thread: any.
template <class Raw>
constexpr bool FitsInt64(int64_t v) noexcept {
    if constexpr (sizeof(Raw) >= 8) return true;
    return v >= static_cast<int64_t>(std::numeric_limits<Raw>::min()) &&
           v <= static_cast<int64_t>(std::numeric_limits<Raw>::max());
}

// What: влезает ли uint64 в беззнаковое поле.
// Low-level: сравнение с максимумом, ни во что не lowers.
// Cost: O(1).
// Thread: any.
template <class Raw>
constexpr bool FitsUint64(uint64_t v) noexcept {
    if constexpr (sizeof(Raw) >= 8) return true;
    return v <= static_cast<uint64_t>(std::numeric_limits<Raw>::max());
}

// What: безопасен ли double→int каст (конечность + диапазон, NaN — нет).
// Low-level: сравнение с точными границами степеней двойки, ни во что
// не lowers.
// Cost: O(1).
// Thread: any.
template <class Raw>
constexpr bool DoubleFitsInt(double d) noexcept {
    if constexpr (std::is_signed_v<Raw>) {
        if constexpr (sizeof(Raw) >= 8) {
            return d >= -9223372036854775808.0 &&
                   d < 9223372036854775808.0;
        } else {
            return d >=
                       static_cast<double>(
                           std::numeric_limits<Raw>::min()) &&
                   d <= static_cast<double>(
                              std::numeric_limits<Raw>::max());
        }
    } else {
        if constexpr (sizeof(Raw) >= 8) {
            return d >= 0.0 && d < 18446744073709551616.0;
        } else {
            return d >= 0.0 &&
                   d <= static_cast<double>(
                              std::numeric_limits<Raw>::max());
        }
    }
}

// What: влезает ли int64 в базовый тип enum (защита от UB-каста).
// Low-level: сравнение с пределами underlying type, ни во что не lowers.
// Cost: O(1).
// Thread: any.
template <class E>
constexpr bool FitsEnumInt(int64_t v) noexcept {
    using U = std::underlying_type_t<E>;
    if constexpr (std::is_signed_v<U>) {
        return v >= static_cast<int64_t>(std::numeric_limits<U>::min()) &&
               v <= static_cast<int64_t>(std::numeric_limits<U>::max());
    } else {
        return v >= 0 && static_cast<uint64_t>(v) <=
                             static_cast<uint64_t>(
                                 std::numeric_limits<U>::max());
    }
}

template <class T, std::size_t Cap, std::size_t StrCap>
::fn::Result<uint32_t, ::fn::json::Error> ParseInto(
    const Doc<Cap, StrCap> &doc, uint32_t node, T &out, uint32_t unknown) {
    const Node *n = doc.At(node);
    if (n == nullptr)
        return ::fn::Result<uint32_t, ::fn::json::Error>::MakeErr(
            Error{Err::BadType, 1, 1});
    auto bad = [&](const Node *m) {
        return ::fn::Result<uint32_t, ::fn::json::Error>::MakeErr(
            Error{Err::BadType, m->line, m->col});
    };
    using Raw = std::remove_cvref_t<T>;
    if constexpr (::fn::reflect::IsAnnotationV<Raw>) {
        return ::fn::Result<uint32_t, ::fn::json::Error>::MakeOk(unknown);
    } else if constexpr (::fn::reflect::IsSettingV<Raw>) {
        auto sr = ParseInto(doc, node, out.value, unknown);
        if (sr.IsErr()) return sr;
        // Аннотация-предикат проверяется на чтении недоверенного входа:
        // вне Check — BadType, писатели доверенные (свой конфиг).
        if (!::fn::reflect::SettingCheck(out)) return bad(n);
        return sr;
    } else if constexpr (IsBoolV<Raw>) {
        if (n->type == Type::Bool) {
            out = n->boolean;
            return ::fn::Result<uint32_t, ::fn::json::Error>::MakeOk(unknown);
        }
        if (n->type == Type::String) {
            if (n->str == "true") {
                out = true;
                return ::fn::Result<uint32_t,
                                   ::fn::json::Error>::MakeOk(unknown);
            }
            if (n->str == "false") {
                out = false;
                return ::fn::Result<uint32_t,
                                   ::fn::json::Error>::MakeOk(unknown);
            }
        }
        return bad(n);
    } else if constexpr (IsSignedIntV<Raw>) {
        if (n->type == Type::Int) {
            if (!FitsInt64<Raw>(n->integer)) return bad(n);
            out = static_cast<Raw>(n->integer);
            return ::fn::Result<uint32_t, ::fn::json::Error>::MakeOk(unknown);
        }
        if (n->type == Type::Double) {
            if (!DoubleFitsInt<Raw>(n->number)) return bad(n);
            out = static_cast<Raw>(n->number);
            return ::fn::Result<uint32_t, ::fn::json::Error>::MakeOk(unknown);
        }
        if (n->type == Type::String) {
            auto r = ::fn::ParseInt64(n->str);
            if (r.IsOk() && FitsInt64<Raw>(r.Value())) {
                out = static_cast<Raw>(r.Value());
                return ::fn::Result<uint32_t,
                                    ::fn::json::Error>::MakeOk(unknown);
            }
        }
        return bad(n);
    } else if constexpr (IsUnsignedIntV<Raw>) {
        if (n->type == Type::Int) {
            if (n->integer < 0) return bad(n);
            const uint64_t m = static_cast<uint64_t>(n->integer);
            if (!FitsUint64<Raw>(m)) return bad(n);
            out = static_cast<Raw>(m);
            return ::fn::Result<uint32_t, ::fn::json::Error>::MakeOk(unknown);
        }
        if (n->type == Type::Double) {
            if (!DoubleFitsInt<Raw>(n->number)) return bad(n);
            out = static_cast<Raw>(n->number);
            return ::fn::Result<uint32_t, ::fn::json::Error>::MakeOk(unknown);
        }
        if (n->type == Type::String) {
            auto r = ::fn::ParseUInt64(n->str);
            if (r.IsOk() && FitsUint64<Raw>(r.Value())) {
                out = static_cast<Raw>(r.Value());
                return ::fn::Result<uint32_t,
                                    ::fn::json::Error>::MakeOk(unknown);
            }
        }
        return bad(n);
    } else if constexpr (IsFloatV<Raw>) {
        if (n->type == Type::Double) {
            if constexpr (sizeof(Raw) <= 4) {
                // double→float вне диапазона — UB каста: только BadType.
                // Исключение в пол-ulp от максимума: собственный писатель
                // округляет FLT_MAX до 3.40282347e38 (> FLT_MAX как double),
                // ближайшее float к нему — сам FLT_MAX (round-to-nearest),
                // поэтому parse(write(FLT_MAX)) == FLT_MAX; дальше — BadType.
                constexpr double kMax =
                    static_cast<double>(std::numeric_limits<float>::max());
                constexpr double kHalfUlp = 0x1p103;
                const double d = n->number;
                if (d > kMax) {
                    if (d > kMax + kHalfUlp) return bad(n);
                    out = std::numeric_limits<Raw>::max();
                    return ::fn::Result<uint32_t,
                                        ::fn::json::Error>::MakeOk(unknown);
                }
                if (d < -kMax) {
                    if (d < -(kMax + kHalfUlp)) return bad(n);
                    out = -std::numeric_limits<Raw>::max();
                    return ::fn::Result<uint32_t,
                                        ::fn::json::Error>::MakeOk(unknown);
                }
            }
            out = static_cast<Raw>(n->number);
            return ::fn::Result<uint32_t, ::fn::json::Error>::MakeOk(unknown);
        }
        if (n->type == Type::Int) {
            out = static_cast<Raw>(n->integer);
            return ::fn::Result<uint32_t, ::fn::json::Error>::MakeOk(unknown);
        }
        if (n->type == Type::String) {
            if constexpr (sizeof(Raw) <= 4) {
                auto r = ::fn::ParseFloat(n->str);
                if (r.IsOk()) {
                    out = static_cast<Raw>(r.Value());
                    return ::fn::Result<uint32_t,
                                        ::fn::json::Error>::MakeOk(unknown);
                }
            } else {
                auto r = ::fn::ParseDouble(n->str);
                if (r.IsOk()) {
                    out = r.Value();
                    return ::fn::Result<uint32_t,
                                        ::fn::json::Error>::MakeOk(unknown);
                }
            }
        }
        return bad(n);
    } else if constexpr (IsStringViewV<Raw>) {
        if (n->type != Type::String) return bad(n);
        out = n->str;
        return ::fn::Result<uint32_t, ::fn::json::Error>::MakeOk(unknown);
    } else if constexpr (std::is_enum_v<Raw>) {
        if (n->type == Type::Int) {
            if (!FitsEnumInt<Raw>(n->integer)) return bad(n);
            out = static_cast<Raw>(n->integer);
            if (::fn::reflect::EnumNames<Raw>::kCount > 0 &&
                !::fn::reflect::EnumIsValid(out))
                return bad(n);
            return ::fn::Result<uint32_t, ::fn::json::Error>::MakeOk(unknown);
        }
        if (n->type == Type::String) {
            auto o = ::fn::reflect::EnumParse<Raw>(n->str);
            if (!o.HasValue()) return bad(n);
            out = o.Value();
            return ::fn::Result<uint32_t, ::fn::json::Error>::MakeOk(unknown);
        }
        return bad(n);
    } else if constexpr (::fn::reflect::IsOptionV<Raw>) {
        using U = typename Raw::value_type;
        using S = ::fn::reflect::StripSettingT<U>;
        static_assert(!::fn::reflect::IsOptionV<S>,
                      "fn::json: Option<Option<T>> loses data (Some(None) "
                      "writes null, indistinguishable from None); "
                      "restructure the schema [SAM186-E03]");
        if (n->type == Type::Null) {
            out.Reset();
            return ::fn::Result<uint32_t, ::fn::json::Error>::MakeOk(unknown);
        }
        U tmp{};
        auto r = ParseInto(doc, node, tmp, unknown);
        if (r.IsErr()) return r;
        out = std::move(tmp);
        return r;
    } else if constexpr (::fn::reflect::IsVecV<Raw> ||
                         ::fn::reflect::IsInplaceVecV<Raw>) {
        if (n->type != Type::Array) return bad(n);
        out.Clear();
        // Курсор по сиблингам: ChildAt в цикле давал бы O(дети^2).
        for (uint32_t child = doc.ChildAt(node, 0); child != Node::kNone;) {
            typename Raw::value_type tmp{};
            auto r = ParseInto(doc, child, tmp, unknown);
            if (r.IsErr()) return r;
            unknown = r.Value();
            if constexpr (::fn::reflect::IsVecV<Raw>) {
                out.Push(std::move(tmp));
            } else {
                if (out.Push(std::move(tmp)).IsErr())
                    return ::fn::Result<uint32_t, ::fn::json::Error>::MakeErr(
                        Error{Err::Overflow, n->line, n->col});
            }
            const Node *m = doc.At(child);
            if (m == nullptr) break;
            child = m->next_sibling;
        }
        return ::fn::Result<uint32_t, ::fn::json::Error>::MakeOk(unknown);
    } else if constexpr (::fn::reflect::IsEnumMapV<Raw>) {
        if (n->type != Type::Array) return bad(n);
        if (doc.Children(node) != Raw::size())
            return ::fn::Result<uint32_t, ::fn::json::Error>::MakeErr(
                Error{Err::BadType, n->line, n->col});
        uint32_t child = doc.ChildAt(node, 0);
        for (std::size_t k = 0; k < Raw::size(); ++k) {
            using Key =
                typename ::fn::reflect::detail::EnumKeyOf<Raw>::Type;
            if (child == Node::kNone)
                return ::fn::Result<uint32_t, ::fn::json::Error>::MakeErr(
                    Error{Err::BadType, n->line, n->col});
            auto r = ParseInto(doc, child, out[static_cast<Key>(k)], unknown);
            if (r.IsErr()) return r;
            unknown = r.Value();
            const Node *m = doc.At(child);
            if (m == nullptr) break;
            child = m->next_sibling;
        }
        return ::fn::Result<uint32_t, ::fn::json::Error>::MakeOk(unknown);
    } else if constexpr (::fn::Reflectable<Raw>) {
        if (n->type != Type::Object) return bad(n);
        auto r = ParseFields<Raw, Cap, StrCap, 0>(doc, node, out, unknown);
        if (r.IsErr()) return r;
        unknown = r.Value();
        for (uint32_t child = doc.ChildAt(node, 0); child != Node::kNone;) {
            const Node *m = doc.At(child);
            if (m == nullptr) break;
            if (!IsKnownField<T>(m->key)) ++unknown;
            child = m->next_sibling;
        }
        return ::fn::Result<uint32_t, ::fn::json::Error>::MakeOk(unknown);
    } else {
        static_assert(!sizeof(Raw),
                      "fn::json: unsupported field type (add a branch in "
                      "detail_json::ParseInto)");
        return ::fn::Result<uint32_t, ::fn::json::Error>::MakeErr(
            Error{Err::BadType, n->line, n->col});
    }
}

template <typename Buf, class T>
void WriteInto(::fn::JsonWriter<Buf> &w, const T &v) {
    using Raw = std::remove_cvref_t<T>;
    if constexpr (::fn::reflect::IsAnnotationV<Raw>) {
        return;
    } else if constexpr (::fn::reflect::IsSettingV<Raw>) {
        WriteInto(w, v.value);
    } else if constexpr (IsBoolV<Raw>) {
        w.value(v);
    } else if constexpr (IsSignedIntV<Raw>) {
        w.value(static_cast<int64_t>(v));
    } else if constexpr (IsUnsignedIntV<Raw>) {
        w.value(static_cast<uint64_t>(v));
    } else if constexpr (IsFloatV<Raw>) {
        // float — 9 значащих цифр, double — 17: parse(write(x)) == x.
        if constexpr (sizeof(Raw) <= 4)
            ::fn::json::WriteDoubleRaw(w, static_cast<double>(v), 9);
        else
            ::fn::json::WriteDoubleRaw(w, static_cast<double>(v), 17);
    } else if constexpr (IsStringViewV<Raw>) {
        w.value(v);
    } else if constexpr (std::is_enum_v<Raw>) {
        w.value(static_cast<int64_t>(static_cast<std::underlying_type_t<Raw>>(v)));
    } else if constexpr (::fn::reflect::IsOptionV<Raw>) {
        using S =
            ::fn::reflect::StripSettingT<typename Raw::value_type>;
        static_assert(!::fn::reflect::IsOptionV<S>,
                      "fn::json: Option<Option<T>> loses data (Some(None) "
                      "writes null, indistinguishable from None); "
                      "restructure the schema [SAM186-E03]");
        if (!v.HasValue()) w.null();
        else WriteInto(w, v.Value());
    } else if constexpr (::fn::reflect::IsVecV<Raw> ||
                         ::fn::reflect::IsInplaceVecV<Raw>) {
        w.beginArray();
        for (std::size_t i = 0; i < v.Size(); ++i) WriteInto(w, v[i]);
        w.endArray();
    } else if constexpr (::fn::reflect::IsEnumMapV<Raw>) {
        using Key = typename ::fn::reflect::detail::EnumKeyOf<Raw>::Type;
        w.beginArray();
        for (std::size_t i = 0; i < Raw::size(); ++i)
            WriteInto(w, v[static_cast<Key>(i)]);
        w.endArray();
    } else if constexpr (::fn::Reflectable<Raw>) {
        w.beginObject();
        ::fn::reflect::ForEachField(v, [&](std::string_view name,
                                           const auto &field) {
            using F = std::remove_cvref_t<decltype(field)>;
            if constexpr (!::fn::reflect::IsAnnotationV<F>) {
                w.key(name);
                WriteInto(w, field);
            }
        });
        w.endObject();
    } else {
        static_assert(!sizeof(Raw),
                      "fn::json: unsupported field type (add a branch in "
                      "detail_json::WriteInto)");
    }
}

}  // namespace detail_json

// What: разобрать готовое дерево в агрегат (неизвестные поля — счётчик).
// Low-level: ForEachField + Find по ключам, ни во что не lowers.
// Cost: O(поля x дети); без аллокаций.
// Thread: owning thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(поля x дети); без аллокаций.
// Source: —
// Since: —
template <typename T, std::size_t Cap, std::size_t StrCap>
::fn::Result<uint32_t, Error> Parse(const Doc<Cap, StrCap> &doc, T &out) noexcept {
    static_assert(::fn::Reflectable<std::remove_cvref_t<T>>,
                  "fn::json::Parse needs a reflectable aggregate");
    if (doc.root == Node::kNone)
        return ::fn::Result<uint32_t, Error>::MakeErr(
            Error{Err::Truncated, 1, 1});
    return detail_json::ParseInto(doc, doc.root, out, 0);
}

// What: записать агрегат в JSON-строитель (аннотации пропускаются).
// Low-level: только Append-вызовы JsonWriter, ни во что не lowers.
// Cost: O(поля); без аллокаций.
// Вложенность глубже 32 контейнеров — fail-closed: поддерево заменяется
// null и взводится JsonWriter::Overflowed (парсер глубже тоже не принимает,
// см. kMaxDepth; эмит всегда остаётся валидным JSON).
// Thread: owning thread (строитель принадлежит вызывающему).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(поля); без аллокаций. Вложенность глубже 32 контейнеров — fail-closed: поддерево заменяется
// Source: —
// Since: —
template <typename Buf, typename T>
void Write(::fn::JsonWriter<Buf> &w, const T &v) {
    static_assert(::fn::Reflectable<std::remove_cvref_t<T>>,
                  "fn::json::Write needs a reflectable aggregate");
    detail_json::WriteInto(w, v);
}

// What: записать готовое дерево как JSON (для снимков и KV3-тела).
// Low-level: только Append-вызовы JsonWriter, ни во что не lowers.
// Cost: O(узлы); без аллокаций.
// Вложенность глубже 32 контейнеров — fail-closed: поддерево заменяется
// null и взводится JsonWriter::Overflowed (парсер такое дерево не строит,
// но WriteDoc обязан не эмитить битый JSON и на чужом входе).
// Thread: owning thread.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(узлы); без аллокаций. Вложенность глубже 32 контейнеров — fail-closed: поддерево заменяется
// Source: —
// Since: —
template <typename Buf, std::size_t Cap, std::size_t StrCap>
void WriteDoc(::fn::JsonWriter<Buf> &w, const Doc<Cap, StrCap> &doc,
              uint32_t node) {
    const Node *n = doc.At(node);
    if (n == nullptr) {
        w.null();
        return;
    }
    switch (n->type) {
    case Type::Null: w.null(); break;
    case Type::Bool: w.value(n->boolean); break;
    case Type::Int: w.value(n->integer); break;
    case Type::Double: ::fn::json::WriteDoubleRaw(w, n->number, 17); break;
    case Type::String: w.value(n->str); break;
    case Type::Array:
        w.beginArray();
        for (uint32_t k = doc.ChildAt(node, 0); k != Node::kNone;) {
            WriteDoc(w, doc, k);
            const Node *m = doc.At(k);
            if (m == nullptr) break;
            k = m->next_sibling;
        }
        w.endArray();
        break;
    case Type::Object:
        w.beginObject();
        for (uint32_t k = doc.ChildAt(node, 0); k != Node::kNone;) {
            const Node *m = doc.At(k);
            if (m == nullptr) break;
            w.key(m->key);
            WriteDoc(w, doc, k);
            k = m->next_sibling;
        }
        w.endObject();
        break;
    }
}

}  // namespace json
}  // namespace fn
