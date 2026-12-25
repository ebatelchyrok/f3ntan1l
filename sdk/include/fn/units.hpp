#pragma once

// fn::Quantity<Dim, Rep> — строгое количество с размерностью (SAM-166, план v3 F-10).
//
// Разные «валюты» не складываются: Distance + Duration не компилируется
// с коротким текстом [SAM166-E01]; Speed * Duration даёт Distance,
// Distance / Speed даёт Duration. Переход к голому числу — только явный .Raw().
// Цена — ноль: тривиально копируемый value-тип размером sizeof(Rep),
// тот же машинный код, что у голого Rep (сценарий quantity_speed_dist в bench).
//
// Старое → новое (сверка sdk/include/fn, SAM-166):
//   dota::Distance → fn::Distance (Quantity<LengthDim, float>; .units → .Raw())
//   dota::Duration → fn::Duration (Quantity<TimeDim, float>; .seconds → .Raw())
//   dota::Seconds  → fn::Duration (скалярные часы → длительность)
//   dota::Speed    → fn::Speed    (Quantity<SpeedDim, float>; .ups → .Raw())
//   dota::AngleDeg → fn::Angle    (Quantity<AngleDim, float>; .degrees → .Raw())
//   dota::Health   → fn::Hp       (Quantity<HealthDim, int32_t>; .value → .Raw())
//   dota::Mana     → fn::Mana     (Quantity<ManaDim, float>)
//   dota::Gold     → fn::Gold     (Quantity<GoldDim, int32_t>)
//   dota::Stacks   → fn::Charges  (стеки/заряды — одно измерение)
//   dota::Percent  → fn::Percent  (Quantity<PercentDim, float>)
//   (не было)      → fn::Xp       (валюта опыта, Quantity<XpDim, int32_t>)
//   (не было)      → fn::Level    (Refined<int32_t, Range<1, 30>>)
//   dota::Damage   → остаётся в dota:: (боевой домен, вне F-10)
// Литералы: dota::_mp → fn::_mana; тики — только fn::_ticks.
// dota::literals сохраняются для совместимости; в одном TU — один набор
// литералов (суффиксы _u/_s/_ms/_deg/_pct/_hp/_gold совпадают).

#include "fn/refined.hpp"

#include <compare>
#include <cstddef>
#include <cstdint>
#include <type_traits>

namespace fn {

// Пустые теги размерностей: каждое измерение — свой тип, смешать их нельзя.
struct LengthDim {};
struct TimeDim {};
struct SpeedDim {};
struct AngleDim {};
struct HealthDim {};
struct ManaDim {};
struct GoldDim {};
struct XpDim {};
struct ChargesDim {};
struct PercentDim {};

// Именованный концепт: размерность — пустой тег без состояния.
template <typename D>
concept UnitDim = std::is_empty_v<D>;

template <UnitDim Dim, typename Rep>
struct Quantity {
  static_assert(std::is_arithmetic_v<Rep>,
                "[SAM166-E02] fn::Quantity<Dim, Rep> хранит только арифметику "
                "(float/int32_t). Ресурсы игры — готовые алиасы ниже.");

  constexpr Quantity() noexcept = default;

  // What: голое число (единственный явный выход из единицы).
  // Low-level: чистое чтение поля, ни во что не lowers.
  // Cost: 0 байт в .obj; один регистр.
  // Thread: any; constant-evaluated.
  // Unit: —
  // Thread level: Any
  // Phase: —
  // Price: 0 байт в .obj; один регистр.
  // Source: —
  // Since: —
  constexpr Rep Raw() const noexcept { return rep_; }

  constexpr explicit Quantity(Rep v) noexcept : rep_(v) {}

  constexpr Quantity operator+(Quantity o) const noexcept { return Quantity{static_cast<Rep>(rep_ + o.rep_)}; }
  constexpr Quantity operator-(Quantity o) const noexcept { return Quantity{static_cast<Rep>(rep_ - o.rep_)}; }
  constexpr Quantity operator-() const noexcept { return Quantity{static_cast<Rep>(-rep_)}; }
  // Скалярные * и /: для целочисленного Rep арифметика идёт через float,
  // поэтому точна целая часть лишь до 2^24; деление на ноль молча возвращает
  // нулевую единицу (как в dota::units: Distance{}/Duration{}/Speed{}),
  // а не NaN/inf — тихий ноль задокументирован здесь намеренно.
  constexpr Quantity operator*(float k) const noexcept {
    if constexpr (std::is_floating_point_v<Rep>)
      return Quantity{rep_ * static_cast<Rep>(k)};
    else
      return Quantity{static_cast<Rep>(static_cast<float>(rep_) * k)};
  }
  constexpr Quantity operator/(float k) const noexcept {
    if (k == 0.0f)
      return Quantity{};
    if constexpr (std::is_floating_point_v<Rep>)
      return Quantity{rep_ / static_cast<Rep>(k)};
    else
      return Quantity{static_cast<Rep>(static_cast<float>(rep_) / k)};
  }
  constexpr Quantity& operator+=(Quantity o) noexcept { rep_ = static_cast<Rep>(rep_ + o.rep_); return *this; }
  constexpr Quantity& operator-=(Quantity o) noexcept { rep_ = static_cast<Rep>(rep_ - o.rep_); return *this; }
  constexpr Quantity& operator*=(float k) noexcept { *this = *this * k; return *this; }
  constexpr Quantity& operator/=(float k) noexcept { *this = *this / k; return *this; }

  constexpr bool operator==(const Quantity&) const = default;
  constexpr auto operator<=>(const Quantity&) const = default;

  // Смешивание размерностей: только одинаковые Dim/Rep; иначе [SAM166-E01].
  // Нешаблонные операторы выше точнее для совпадающих типов и выигрывают
  // разрешение перегрузки; сюда попадают только смешанные пары.
  template <typename D2, typename R2>
  friend constexpr Quantity operator+(Quantity a, Quantity<D2, R2> b) noexcept {
    static_assert(std::is_same_v<Dim, D2> && std::is_same_v<Rep, R2>,
                  "[SAM166-E01] Нельзя складывать/вычитать разные единицы "
                  "(например Distance с Duration): у результата нет смысла. "
                  "Приведите оба значения к одной единице через .Raw().");
    return Quantity{static_cast<Rep>(a.Raw() + b.Raw())};
  }
  template <typename D2, typename R2>
  friend constexpr Quantity operator-(Quantity a, Quantity<D2, R2> b) noexcept {
    static_assert(std::is_same_v<Dim, D2> && std::is_same_v<Rep, R2>,
                  "[SAM166-E01] Нельзя складывать/вычитать разные единицы "
                  "(например Distance с Duration): у результата нет смысла. "
                  "Приведите оба значения к одной единице через .Raw().");
    return Quantity{static_cast<Rep>(a.Raw() - b.Raw())};
  }

private:
  Rep rep_{};
};

using Distance = Quantity<LengthDim, float>;
using Duration = Quantity<TimeDim, float>;
using Speed = Quantity<SpeedDim, float>;
using Angle = Quantity<AngleDim, float>;
using Hp = Quantity<HealthDim, int32_t>;
using Mana = Quantity<ManaDim, float>;
using Gold = Quantity<GoldDim, int32_t>;
using Xp = Quantity<XpDim, int32_t>;
using Charges = Quantity<ChargesDim, int32_t>;
using Percent = Quantity<PercentDim, float>;

// Уровень героя 1–30: диапазон проверяется при создании (Make → Err,
// MakeChecked<V> — при компиляции).
using Level = Refined<int32_t, Range<1, 30>>;

// Частота серверного тика по умолчанию (SAM-171: единый источник для
// TicksToDuration, литерала _ticks и fn::Tick; точный тикрейт живёт у часов
// хоста, см. B1-13).
inline constexpr float kDefaultTickHz = 30.0f;

// What: тики игрового времени в Duration (дефолт kDefaultTickHz).
// Low-level: чистое constexpr-умножение, ни во что не lowers.
// Cost: 0 байт в .obj; один регистр.
// Thread: any; constant-evaluated.
// Unit: Duration (тип возврата)
// Thread level: Any
// Phase: —
// Price: 0 байт в .obj; один регистр.
// Source: —
// Since: —
constexpr Duration TicksToDuration(int32_t ticks, float tick_dt = 1.0f / kDefaultTickHz) noexcept {
  // Дефолт делит на kDefaultTickHz, а не умножает на 1/Hz: во float
  // ticks*(1/Hz) != ticks/Hz (90 тиков: 3.0000002 против 3.0), а Tick::ToDuration
  // и GameTime::FromTick делят — иначе точное равенство с Tick плывёт на 1 ulp.
  return tick_dt == 1.0f / kDefaultTickHz
             ? Duration{static_cast<float>(ticks) / kDefaultTickHz}
             : Duration{static_cast<float>(ticks) * tick_dt};
}

// Скорость, время, расстояние: Speed * Duration = Distance,
// Distance / Speed = Duration (без приведений типов).
template <typename R>
constexpr Quantity<LengthDim, R> operator*(Quantity<SpeedDim, R> s, Quantity<TimeDim, R> d) noexcept {
  return Quantity<LengthDim, R>{static_cast<R>(s.Raw() * d.Raw())};
}
template <typename R>
constexpr Quantity<LengthDim, R> operator*(Quantity<TimeDim, R> d, Quantity<SpeedDim, R> s) noexcept {
  return s * d;
}
template <typename R>
constexpr Quantity<TimeDim, R> operator/(Quantity<LengthDim, R> d, Quantity<SpeedDim, R> s) noexcept {
  return s.Raw() == R{0} ? Quantity<TimeDim, R>{}
                         : Quantity<TimeDim, R>{static_cast<R>(d.Raw() / s.Raw())};
}

// Недопустимые пары размерностей в * и / (например Distance*Duration,
// Distance/Duration): короткий текст [SAM166-E01] вместо каскада (формат
// SAM-114). Валидные перегрузки выше точнее и выигрывают разрешение
// перегрузки через partial ordering; сюда попадают только пары без смысла.
template <typename D1, typename D2, typename R>
constexpr Quantity<D1, R> operator*(Quantity<D1, R> a, Quantity<D2, R> b) noexcept {
  static_assert(std::is_same_v<D1, SpeedDim> && std::is_same_v<D2, TimeDim>,
                "[SAM166-E01] Нельзя перемножать эти единицы (например Distance "
                "с Duration): у результата нет размерности. Осмысленно только "
                "Speed * Duration = Distance (и Duration * Speed).");
  return Quantity<D1, R>{static_cast<R>(a.Raw() * b.Raw())};
}
template <typename D1, typename D2, typename R>
constexpr Quantity<D2, R> operator/(Quantity<D1, R> a, Quantity<D2, R> b) noexcept {
  static_assert(std::is_same_v<D1, LengthDim> && std::is_same_v<D2, SpeedDim>,
                "[SAM166-E01] Нельзя делить эти единицы (например Distance "
                "на Duration): у результата нет размерности. Осмысленно только "
                "Distance / Speed = Duration; скаляр получается через .Raw().");
  return Quantity<D2, R>{};
}

namespace literals_detail {
// What: значение десятичной строки на компиляции (движок int-литералов
// _ticks/_hp/_gold); переполнение глушится в kCap + 1, не-цифры — в 0.
// Low-level: чистый consteval-цикл без исключений (AGENTS.md §3).
// Cost: только время компиляции; в .obj попадает готовое число.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: только время компиляции; в .obj попадает готовое число.
// Source: —
// Since: —
consteval unsigned long long ParseIntLiteral(const char* s, std::size_t n) noexcept {
  constexpr unsigned long long kCap = static_cast<unsigned long long>(INT32_MAX);
  unsigned long long v = 0;
  for (std::size_t i = 0; i < n; ++i) {
    const unsigned d =
        (s[i] >= '0' && s[i] <= '9') ? static_cast<unsigned>(s[i] - '0') : 0u;
    if (v > (kCap - d) / 10u) return kCap + 1u;
    v = v * 10u + d;
  }
  return v;
}
// What: проверка «строка — непустые десятичные цифры» для int-литералов
// (шестнадцатеричные/разделители отклоняются с [SAM166-E32]).
// Low-level: чистый consteval-цикл, ни во что не lowers.
// Cost: только время компиляции.
// Thread: any; constant-evaluated.
// Unit: —
// Thread level: Any
// Phase: —
// Price: только время компиляции.
// Source: —
// Since: —
consteval bool AllDec(const char* s, std::size_t n) noexcept {
  if (n == 0) return false;
  for (std::size_t i = 0; i < n; ++i)
    if (s[i] < '0' || s[i] > '9') return false;
  return true;
}
} // namespace literals_detail

namespace literals {

consteval Distance operator""_u(long double v) noexcept { return Distance{static_cast<float>(v)}; }
consteval Distance operator""_u(unsigned long long v) noexcept { return Distance{static_cast<float>(v)}; }
consteval Duration operator""_s(long double v) noexcept { return Duration{static_cast<float>(v)}; }
consteval Duration operator""_s(unsigned long long v) noexcept { return Duration{static_cast<float>(v)}; }
consteval Duration operator""_ms(long double v) noexcept { return Duration{static_cast<float>(v / 1000.0L)}; }
consteval Duration operator""_ms(unsigned long long v) noexcept {
  return Duration{static_cast<float>(v) / 1000.0f};
}
consteval Duration operator""_ticks(long double v) noexcept {
  return Duration{static_cast<float>(v) / kDefaultTickHz};
}
// Целочисленные _ticks/_hp/_gold — через посимвольный шаблон: значение вне
// int32 (например 9999999999_ticks) не усекается молча, а даёт [SAM166-E32]
// при компиляции. ULL-перегрузка здесь запрещена: вместе с шаблоном она бы
// всегда выигрывала разрешение перегрузки и гасила проверку. Шестнадцатеричные
// (0x10_ticks) и дробные для int-литералов не поддерживаются — только десятичные.
template <char... Cs>
consteval Duration operator""_ticks() noexcept {
  constexpr char kBuf[] = {Cs..., '\0'};
  static_assert(literals_detail::AllDec(kBuf, sizeof...(Cs)),
                "[SAM166-E32] Литерал _ticks принимает только десятичные цифры "
                "(0x10_ticks запрещён): напишите значение десятичным числом.");
  static_assert(literals_detail::ParseIntLiteral(kBuf, sizeof...(Cs)) <=
                    static_cast<unsigned long long>(INT32_MAX),
                "[SAM166-E32] Литерал _ticks вне диапазона int32: значение "
                "усекалось бы молча. Используйте меньшее число тиков.");
  return TicksToDuration(
      static_cast<int32_t>(literals_detail::ParseIntLiteral(kBuf, sizeof...(Cs))));
}
consteval Angle operator""_deg(long double v) noexcept { return Angle{static_cast<float>(v)}; }
consteval Angle operator""_deg(unsigned long long v) noexcept { return Angle{static_cast<float>(v)}; }
consteval Percent operator""_pct(long double v) noexcept { return Percent{static_cast<float>(v)}; }
consteval Percent operator""_pct(unsigned long long v) noexcept { return Percent{static_cast<float>(v)}; }
template <char... Cs>
consteval Hp operator""_hp() noexcept {
  constexpr char kBuf[] = {Cs..., '\0'};
  static_assert(literals_detail::AllDec(kBuf, sizeof...(Cs)),
                "[SAM166-E32] Литерал _hp принимает только десятичные цифры: "
                "напишите значение десятичным числом.");
  static_assert(literals_detail::ParseIntLiteral(kBuf, sizeof...(Cs)) <=
                    static_cast<unsigned long long>(INT32_MAX),
                "[SAM166-E32] Литерал _hp вне диапазона int32: значение "
                "усекалось бы молча. Используйте меньшее число.");
  return Hp{static_cast<int32_t>(literals_detail::ParseIntLiteral(kBuf, sizeof...(Cs)))};
}
consteval Mana operator""_mana(long double v) noexcept { return Mana{static_cast<float>(v)}; }
consteval Mana operator""_mana(unsigned long long v) noexcept { return Mana{static_cast<float>(v)}; }
template <char... Cs>
consteval Gold operator""_gold() noexcept {
  constexpr char kBuf[] = {Cs..., '\0'};
  static_assert(literals_detail::AllDec(kBuf, sizeof...(Cs)),
                "[SAM166-E32] Литерал _gold принимает только десятичные цифры: "
                "напишите значение десятичным числом.");
  static_assert(literals_detail::ParseIntLiteral(kBuf, sizeof...(Cs)) <=
                    static_cast<unsigned long long>(INT32_MAX),
                "[SAM166-E32] Литерал _gold вне диапазона int32: значение "
                "усекалось бы молча. Используйте меньшее число.");
  return Gold{static_cast<int32_t>(literals_detail::ParseIntLiteral(kBuf, sizeof...(Cs)))};
}

} // namespace literals

namespace unit_checks {
// Нулевая цена и диапазоны при компиляции: в .obj ничего не попадает.
using namespace literals;
static_assert(sizeof(Distance) == 4);
static_assert(sizeof(Duration) == 4);
static_assert(sizeof(Speed) == 4);
static_assert(sizeof(Angle) == 4);
static_assert(sizeof(Hp) == 4);
static_assert(sizeof(Mana) == 4);
static_assert(sizeof(Gold) == 4);
static_assert(sizeof(Xp) == 4);
static_assert(sizeof(Charges) == 4);
static_assert(sizeof(Percent) == 4);
static_assert(sizeof(Level) == 4);
static_assert(std::is_trivially_copyable_v<Distance>);
static_assert(std::is_trivially_copyable_v<Hp>);
static_assert((600_u).Raw() == 600.0f);
static_assert((2_s).Raw() == 2.0f);
static_assert((150_ms).Raw() == 0.15f);
static_assert((3_ticks).Raw() > 0.099f && (3_ticks).Raw() < 0.101f);
static_assert((90_deg).Raw() == 90.0f);
static_assert((25_pct).Raw() == 25.0f);
static_assert((300_hp).Raw() == 300);
static_assert((120_mana).Raw() == 120.0f);
static_assert((500_gold).Raw() == 500);
static_assert((Speed{300.0f} * 2_s) == 600_u);
static_assert((2_s * Speed{300.0f}) == 600_u);
static_assert((600_u / Speed{300.0f}) == 2_s);
} // namespace unit_checks

} // namespace fn
