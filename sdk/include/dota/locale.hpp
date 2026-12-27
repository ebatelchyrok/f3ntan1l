#pragma once

// dota/locale.hpp — строки по ключам, запасной язык, форматирование
// чисел/времени (plan_v3 U-24, задача SAM-223).
//
// Контракт пакета: переводы лежат в `locale/<lang>.json` внутри `.f3p`
// (см. tools/f3p.py); `locale/en.json` — основной язык и запасной вариант:
// он обязан покрывать все ключи (проверяет tools/check_locales.py, CI
// красный на пропусках), остальные языки могут отставать — недостающий
// ключ падает в английский текст через Resolve с fell_back=true, хост
// журналит такие падения из locale_warnings отчёта verify.
// Всё header-only и CRT-free: ни одного верба хоста, ни одной аллокации,
// ноль макросов, только dota::/fn:: типы. Новых ABI-вербов нет.

#include "fn/strbuf.hpp"

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace dota::locale {

// ==================== Язык (U-24) ====================

// What: язык встроенного текста и таблиц перевода (без сети, U-26).
// Low-level: чистое enum, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
enum class Lang : uint8_t { Ru = 0, En = 1 };

// What: основной язык пакета — он же запасной при пропусках в переводах.
// Low-level: константа, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
inline constexpr Lang kFallbackLang = Lang::En;

// ==================== Таблицы строк по ключам (U-24) ====================

// What: одна строка перевода: ключ вида "user.cap.orders" и текст.
// Low-level: чистый value-тип, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
struct Entry {
  const char *key = "";
  const char *text = "";
};

// What: текст по ключу в одной таблице; nullptr, если ключа нет.
// Low-level: линейный поиск по малой таблице (ключи пакета — десятки),
// без вербов хоста.
// Cost: O(N) сравнений строк, без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(N) сравнений строк, без аллокаций.
// Source: —
// Since: —
inline const char *FindText(const Entry *table, size_t n,
                            std::string_view key) noexcept {
  if (table == nullptr)
    return nullptr;
  for (size_t i = 0; i < n; ++i) {
    if (table[i].key != nullptr &&
        std::string_view(table[i].key) == key) {
      return table[i].text != nullptr ? table[i].text : "?";
    }
  }
  return nullptr;
}

// What: итог разрешения ключа: текст (никогда null) и флаг падения
// в запасной язык — его хост журналит как предупреждение.
// Low-level: два FindText, без вербов хоста.
// Cost: O(N), без аллокаций.
// Thread: любой поток, любая фаза тика.
struct Resolved {
  const char *text = "?";
  bool fell_back = false;
};

// What: разрешить ключ: сначала активная таблица языка, затем запасная
// (английская, en.json покрывает все ключи). Ключа нет нигде — текст "?",
// fell_back=true (пустой строки в UI не бывает).
// Low-level: два FindText, без вербов хоста.
// Cost: O(N), без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(N), без аллокаций.
// Source: —
// Since: —
inline Resolved Resolve(std::string_view key, const Entry *table, size_t n,
                        const Entry *fallback_table,
                        size_t fallback_n) noexcept {
  if (const char *hit = FindText(table, n, key))
    return {hit, false};
  if (const char *fb = FindText(fallback_table, fallback_n, key))
    return {fb, true};
  return {"?", true};
}

// ==================== Форматирование чисел/времени (U-24) ====================

// What: разделитель групп разрядов: RU — пробел, EN — запятая.
// Low-level: тернарник, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
constexpr char GroupSep(Lang lang) noexcept {
  return lang == Lang::Ru ? ' ' : ',';
}

// What: десятичный разделитель: RU — запятая, EN — точка.
// Low-level: тернарник, без вербов хоста.
// Cost: ноль.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: ноль.
// Source: —
// Since: —
constexpr char DecimalSep(Lang lang) noexcept {
  return lang == Lang::Ru ? ',' : '.';
}

// What: целая часть числа группами по три с языковым разделителем.
// Low-level: стековый буфер цифр, без вербов хоста и CRT.
// Cost: O(цифры), без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(цифры), без аллокаций.
// Source: —
// Since: —
template <size_t N>
void AppendGrouped(::fn::StrBuf<N> &out, uint64_t value, Lang lang) noexcept {
  char digits[24];
  size_t len = 0;
  do {
    digits[len++] = static_cast<char>('0' + value % 10);
    value /= 10;
  } while (value != 0 && len < sizeof(digits));
  const char sep = GroupSep(lang);
  for (size_t i = len; i > 0; --i) {
    out.Append(std::string_view(&digits[i - 1], 1));
    if (i > 1 && (i - 1) % 3 == 0)
      out.Append(std::string_view(&sep, 1));
  }
}

// What: целое со знаком с группировкой ("1 234 567" / "1,234,567").
// Low-level: знак + AppendGrouped, без вербов хоста и CRT.
// Cost: O(цифры), без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(цифры), без аллокаций.
// Source: —
// Since: —
template <size_t N>
void FormatNumber(::fn::StrBuf<N> &out, int64_t value, Lang lang) noexcept {
  if (value < 0) {
    out.Append("-");
    // shortcut: INT64_MIN не встречается в UI-счётчиках; апгрейд — u128.
    AppendGrouped(out, static_cast<uint64_t>(-(value + 1)) + 1ULL, lang);
    return;
  }
  AppendGrouped(out, static_cast<uint64_t>(value), lang);
}

// What: дробное с фиксированной точностью и языковыми разделителями
// ("3,14" / "3.14", "1 234,50" / "1,234.50").
// Low-level: знак + целая часть + округление дроби полувверх,
// без вербов хоста и CRT.
// Cost: O(цифры), без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(цифры), без аллокаций.
// Source: —
// Since: —
template <size_t N>
void FormatNumber(::fn::StrBuf<N> &out, double value, int precision,
                  Lang lang) noexcept {
  if (precision < 0)
    precision = 0;
  if (precision > 6)
    precision = 6;
  if (value < 0) {
    out.Append("-");
    FormatNumber(out, -value, precision, lang);
    return;
  }
  uint64_t scale = 1;
  for (int i = 0; i < precision; ++i)
    scale *= 10;
  const auto total =
      static_cast<uint64_t>(value * static_cast<double>(scale) + 0.5);
  AppendGrouped(out, total / scale, lang);
  if (precision == 0)
    return;
  const char dec = DecimalSep(lang);
  out.Append(std::string_view(&dec, 1));
  uint64_t frac = total % scale;
  uint64_t div = scale / 10;
  while (div > 0) {
    const char ch = static_cast<char>('0' + frac / div);
    out.Append(std::string_view(&ch, 1));
    frac %= div;
    div /= 10;
  }
}

// What: длительность компактными часами "M:SS" / "H:MM:SS" (таймеры, кулдауны).
// Цифры одинаковы в обоих языках; отрицательное — "0:00".
// Low-level: целочисленная арифметика + AppendUInt, без вербов хоста и CRT.
// Cost: O(1), без аллокаций.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
template <size_t N>
void FormatClock(::fn::StrBuf<N> &out, double seconds) noexcept {
  long total = seconds > 0 ? static_cast<long>(seconds) : 0L;
  const long h = total / 3600;
  const long m = (total % 3600) / 60;
  const long s = total % 60;
  if (h > 0) {
    out.AppendUInt(static_cast<uint64_t>(h));
    out.Append(":");
    if (m < 10)
      out.Append("0");
    out.AppendUInt(static_cast<uint64_t>(m));
  } else {
    out.AppendUInt(static_cast<uint64_t>(m));
  }
  out.Append(":");
  if (s < 10)
    out.Append("0");
  out.AppendUInt(static_cast<uint64_t>(s));
}

} // namespace dota::locale
