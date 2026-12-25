#pragma once

#include "dota/detail/spaces_types.hpp"
#include "dota/types.hpp"
#include "fn/opaque.hpp"
#include "fn/strbuf.hpp"

// NOTE: <cmath> здесь был избыточен (в заголовке нет ни одного std::-вызова;
// Vec-математика с <cmath> живёт в dota/types.hpp, который включён выше).
// fn:: T2-заголовки тянут Duration отсюда, не из <cmath>.

#include <compare>
#include <cstdint>
#include <type_traits>

namespace dota {

struct Distance {
    float units = 0.0f;

    constexpr Distance() noexcept = default;
    constexpr explicit Distance(float u) noexcept : units(u) {}

    constexpr Distance operator+(Distance o) const noexcept { return Distance{units + o.units}; }
    constexpr Distance operator-(Distance o) const noexcept { return Distance{units - o.units}; }
    constexpr Distance operator*(float k) const noexcept { return Distance{units * k}; }
    constexpr Distance operator/(float k) const noexcept { return k != 0.0f ? Distance{units / k} : Distance{}; }
    constexpr Distance& operator+=(Distance o) noexcept { units += o.units; return *this; }
    constexpr Distance& operator-=(Distance o) noexcept { units -= o.units; return *this; }
    constexpr Distance& operator*=(float k) noexcept { units *= k; return *this; }
    constexpr Distance& operator/=(float k) noexcept { units = (k != 0.0f) ? (units / k) : 0.0f; return *this; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr float Sqr() const noexcept { return units * units; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsPositive() const noexcept { return units > 0.0f; }
    constexpr explicit operator bool() const noexcept { return IsPositive(); }
    // Unit: Distance (тип возврата)
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr Distance Clamp(Distance lo, Distance hi) const noexcept {
        return units < lo.units ? lo : (units > hi.units ? hi : *this);
    }

    constexpr bool operator==(const Distance&) const = default;
    constexpr auto operator<=>(const Distance&) const = default;
    friend constexpr bool operator==(Distance a, float b) noexcept { return a.units == b; }
    friend constexpr auto operator<=>(Distance a, float b) noexcept { return a.units <=> b; }
};

// Declared before Speed: the Distance/Speed/Duration algebra below has
// constexpr bodies, so it needs the complete type, not a forward declaration.
struct Duration {
    float seconds = 0.0f;

    constexpr Duration() noexcept = default;
    constexpr explicit Duration(float s) noexcept : seconds(s) {}
    constexpr Duration(GameDur d) noexcept : seconds(d.seconds) {}
    // Scalar-clock projection (SAM-62 §3.1): the only Seconds conversion.
    constexpr explicit Duration(Seconds s) noexcept : seconds(s.value()) {}
    constexpr Seconds ToSeconds() const noexcept { return Seconds{seconds}; }

    constexpr Duration operator+(Duration o) const noexcept { return Duration{seconds + o.seconds}; }
    constexpr Duration operator-(Duration o) const noexcept { return Duration{seconds - o.seconds}; }
    constexpr Duration operator*(float k) const noexcept { return Duration{seconds * k}; }
    constexpr Duration operator/(float k) const noexcept { return k != 0.0f ? Duration{seconds / k} : Duration{}; }
    constexpr Duration& operator+=(Duration o) noexcept { seconds += o.seconds; return *this; }
    constexpr Duration& operator-=(Duration o) noexcept { seconds -= o.seconds; return *this; }
    constexpr Duration& operator*=(float k) noexcept { seconds *= k; return *this; }
    constexpr Duration& operator/=(float k) noexcept { seconds = (k != 0.0f) ? (seconds / k) : 0.0f; return *this; }
    constexpr operator GameDur() const noexcept { return GameDur{seconds}; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsPositive() const noexcept { return seconds > 0.0f; }
    constexpr explicit operator bool() const noexcept { return IsPositive(); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr int32_t ToTicks(float tick_dt = 1.0f / 30.0f) const noexcept {
        if (tick_dt <= 0.0f) return 0;
        float t = seconds / tick_dt;
        return static_cast<int32_t>(t >= 0.0f ? (t + 0.5f) : (t - 0.5f));
    }

    constexpr bool operator==(const Duration&) const = default;
    constexpr auto operator<=>(const Duration&) const = default;
    friend constexpr bool operator==(Duration a, float b) noexcept { return a.seconds == b; }
    friend constexpr auto operator<=>(Duration a, float b) noexcept { return a.seconds <=> b; }
};

// Velocity in units/s (SAM-137/K3): the `speed`/`movespeed` special kind.
// Lives next to Distance (not in types.hpp): the unit algebra below
// (Distance/Speed, Speed*Duration) belongs to this header.
struct Speed {
    float ups = 0.0f;

    constexpr Speed() noexcept = default;
    constexpr explicit Speed(float v) noexcept : ups(v) {}

    constexpr Speed operator+(Speed o) const noexcept { return Speed{ups + o.ups}; }
    constexpr Speed operator-(Speed o) const noexcept { return Speed{ups - o.ups}; }
    constexpr Speed operator*(float k) const noexcept { return Speed{ups * k}; }
    constexpr Speed operator/(float k) const noexcept { return k != 0.0f ? Speed{ups / k} : Speed{}; }
    constexpr Speed& operator+=(Speed o) noexcept { ups += o.ups; return *this; }
    constexpr Speed& operator-=(Speed o) noexcept { ups -= o.ups; return *this; }
    constexpr Speed& operator*=(float k) noexcept { ups *= k; return *this; }
    constexpr Speed& operator/=(float k) noexcept { ups = (k != 0.0f) ? (ups / k) : 0.0f; return *this; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsPositive() const noexcept { return ups > 0.0f; }
    constexpr explicit operator bool() const noexcept { return IsPositive(); }

    constexpr bool operator==(const Speed&) const = default;
    constexpr auto operator<=>(const Speed&) const = default;
    friend constexpr bool operator==(Speed a, float b) noexcept { return a.ups == b; }
    friend constexpr auto operator<=>(Speed a, float b) noexcept { return a.ups <=> b; }
};

constexpr Duration operator/(Distance d, Speed s) noexcept {
    return s.ups != 0.0f ? Duration{d.units / s.ups} : Duration{};
}
constexpr Distance operator*(Speed s, Duration d) noexcept {
    return Distance{s.ups * d.seconds};
}
constexpr Distance operator*(Duration d, Speed s) noexcept { return s * d; }

struct AngleDeg {
    float degrees = 0.0f;

    constexpr AngleDeg() noexcept = default;
    constexpr explicit AngleDeg(float deg) noexcept : degrees(deg) {}

    // Opaque-angle projections (SAM-62 §3.1): the only Radians conversions.
    constexpr explicit AngleDeg(Radians r) noexcept
        : degrees(r.value() * (180.0f / 3.1415926535f)) {}
    constexpr Radians AsRadians() const noexcept {
      return Radians{degrees * (3.1415926535f / 180.0f)};
    }
    constexpr AngleDeg operator-() const noexcept { return AngleDeg{-degrees}; }
    constexpr AngleDeg operator+(AngleDeg o) const noexcept { return AngleDeg{degrees + o.degrees}; }
    constexpr AngleDeg operator-(AngleDeg o) const noexcept { return AngleDeg{degrees - o.degrees}; }
    constexpr AngleDeg operator*(float k) const noexcept { return AngleDeg{degrees * k}; }
    constexpr AngleDeg operator/(float k) const noexcept { return k != 0.0f ? AngleDeg{degrees / k} : AngleDeg{}; }
    constexpr AngleDeg& operator+=(AngleDeg o) noexcept { degrees += o.degrees; return *this; }
    constexpr AngleDeg& operator-=(AngleDeg o) noexcept { degrees -= o.degrees; return *this; }
    constexpr AngleDeg& operator*=(float k) noexcept { degrees *= k; return *this; }
    constexpr AngleDeg& operator/=(float k) noexcept { degrees = (k != 0.0f) ? (degrees / k) : 0.0f; return *this; }

    // Unit: AngleDeg (тип возврата)
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr AngleDeg Normalized() const noexcept {
        float d = degrees;
        if (!(d >= -1e9f && d <= 1e9f)) return AngleDeg{};
        if (d >= -180.0f && d <= 180.0f) return AngleDeg{d};
        float shifted = (d + 180.0f) / 360.0f;
        int64_t q = static_cast<int64_t>(shifted);
        if (shifted < static_cast<float>(q)) --q;
        float res = d - static_cast<float>(q) * 360.0f;
        if (res > 180.0f) res -= 360.0f;
        if (res < -180.0f) res += 360.0f;
        return AngleDeg{res};
    }

    // Unit: AngleDeg (тип возврата)
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr AngleDeg DeltaTo(AngleDeg target) const noexcept {
        return (target - *this).Normalized();
    }

    constexpr bool operator==(const AngleDeg&) const = default;
    constexpr auto operator<=>(const AngleDeg&) const = default;
    friend constexpr bool operator==(AngleDeg a, float b) noexcept { return a.degrees == b; }
    friend constexpr auto operator<=>(AngleDeg a, float b) noexcept { return a.degrees <=> b; }
};

struct Mana {
    float value = 0.0f;

    constexpr Mana() noexcept = default;
    constexpr explicit Mana(float v) noexcept : value(v) {}

    constexpr Mana operator+(Mana o) const noexcept { return Mana{value + o.value}; }
    constexpr Mana operator-(Mana o) const noexcept { return Mana{value - o.value}; }
    constexpr Mana operator*(float k) const noexcept { return Mana{value * k}; }
    constexpr Mana operator/(float k) const noexcept { return k != 0.0f ? Mana{value / k} : Mana{}; }
    constexpr Mana& operator+=(Mana o) noexcept { value += o.value; return *this; }
    constexpr Mana& operator-=(Mana o) noexcept { value -= o.value; return *this; }
    constexpr Mana& operator*=(float k) noexcept { value *= k; return *this; }
    constexpr Mana& operator/=(float k) noexcept { value = (k != 0.0f) ? (value / k) : 0.0f; return *this; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsPositive() const noexcept { return value > 0.0f; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr float RatioTo(Mana max_val) const noexcept { return max_val.value > 0.0f ? (value / max_val.value) : 0.0f; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr float PctOf(Mana max_val) const noexcept { return RatioTo(max_val) * 100.0f; }

    constexpr bool operator==(const Mana&) const = default;
    constexpr auto operator<=>(const Mana&) const = default;
    friend constexpr bool operator==(Mana a, float b) noexcept { return a.value == b; }
    friend constexpr auto operator<=>(Mana a, float b) noexcept { return a.value <=> b; }
};

struct Health {
    int32_t value = 0;

    constexpr Health() noexcept = default;
    constexpr explicit Health(int32_t v) noexcept : value(v) {}

    constexpr Health operator+(Health o) const noexcept { return Health{value + o.value}; }
    constexpr Health operator-(Health o) const noexcept { return Health{value - o.value}; }
    constexpr Health operator*(float k) const noexcept { return Health{static_cast<int32_t>(static_cast<float>(value) * k)}; }
    constexpr Health operator/(float k) const noexcept { return k != 0.0f ? Health{static_cast<int32_t>(static_cast<float>(value) / k)} : Health{}; }
    constexpr Health& operator+=(Health o) noexcept { value += o.value; return *this; }
    constexpr Health& operator-=(Health o) noexcept { value -= o.value; return *this; }
    constexpr Health& operator*=(float k) noexcept { value = static_cast<int32_t>(static_cast<float>(value) * k); return *this; }
    constexpr Health& operator/=(float k) noexcept { value = (k != 0.0f) ? static_cast<int32_t>(static_cast<float>(value) / k) : 0; return *this; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsPositive() const noexcept { return value > 0; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr float RatioTo(Health max_val) const noexcept {
        return max_val.value > 0 ? (static_cast<float>(value) / static_cast<float>(max_val.value)) : 0.0f;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr float PctOf(Health max_val) const noexcept { return RatioTo(max_val) * 100.0f; }

    constexpr bool operator==(const Health&) const = default;
    constexpr auto operator<=>(const Health&) const = default;
    friend constexpr bool operator==(Health a, int32_t b) noexcept { return a.value == b; }
    friend constexpr auto operator<=>(Health a, int32_t b) noexcept { return a.value <=> b; }
};

struct Damage {
    float value = 0.0f;

    constexpr Damage() noexcept = default;
    constexpr explicit Damage(float v) noexcept : value(v) {}

    constexpr Damage operator+(Damage o) const noexcept { return Damage{value + o.value}; }
    constexpr Damage operator-(Damage o) const noexcept { return Damage{value - o.value}; }
    constexpr Damage operator*(float k) const noexcept { return Damage{value * k}; }
    constexpr Damage operator/(float k) const noexcept { return k != 0.0f ? Damage{value / k} : Damage{}; }
    constexpr Damage& operator+=(Damage o) noexcept { value += o.value; return *this; }
    constexpr Damage& operator-=(Damage o) noexcept { value -= o.value; return *this; }
    constexpr Damage& operator*=(float k) noexcept { value *= k; return *this; }
    constexpr Damage& operator/=(float k) noexcept { value = (k != 0.0f) ? (value / k) : 0.0f; return *this; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsPositive() const noexcept { return value > 0.0f; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr float RatioTo(Damage max_val) const noexcept { return max_val.value > 0.0f ? (value / max_val.value) : 0.0f; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr float PctOf(Damage max_val) const noexcept { return RatioTo(max_val) * 100.0f; }

    constexpr bool operator==(const Damage&) const = default;
    constexpr auto operator<=>(const Damage&) const = default;
    friend constexpr bool operator==(Damage a, float b) noexcept { return a.value == b; }
    friend constexpr auto operator<=>(Damage a, float b) noexcept { return a.value <=> b; }
};

// Semantic tag for `*_percent` / `*Pct` KV specials (SAM-62 §2.3, P8):
// a 0..100 percentage, never a raw ratio. Reads through ReadSpecial<Percent>
// and SpecialKindType<SpecialValueKind::Percent>::Type.
struct Percent {
    float value = 0.0f;

    constexpr Percent() noexcept = default;
    constexpr explicit Percent(float v) noexcept : value(v) {}

    constexpr float ToRatio() const noexcept { return value / 100.0f; }
    // Unit: Percent (тип возврата)
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr Percent FromRatio(float r) noexcept { return Percent{r * 100.0f}; }

    constexpr Percent operator+(Percent o) const noexcept { return Percent{value + o.value}; }
    constexpr Percent operator-(Percent o) const noexcept { return Percent{value - o.value}; }
    constexpr Percent operator*(float k) const noexcept { return Percent{value * k}; }
    constexpr Percent operator/(float k) const noexcept { return k != 0.0f ? Percent{value / k} : Percent{}; }
    constexpr Percent& operator+=(Percent o) noexcept { value += o.value; return *this; }
    constexpr Percent& operator-=(Percent o) noexcept { value -= o.value; return *this; }
    constexpr Percent& operator*=(float k) noexcept { value *= k; return *this; }
    constexpr Percent& operator/=(float k) noexcept { value = (k != 0.0f) ? (value / k) : 0.0f; return *this; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsPositive() const noexcept { return value > 0.0f; }
    constexpr explicit operator bool() const noexcept { return IsPositive(); }

    constexpr bool operator==(const Percent&) const = default;
    constexpr auto operator<=>(const Percent&) const = default;
    friend constexpr bool operator==(Percent a, float b) noexcept { return a.value == b; }
    friend constexpr auto operator<=>(Percent a, float b) noexcept { return a.value <=> b; }
};

struct Gold {
    int32_t amount = 0;

    constexpr Gold() noexcept = default;
    constexpr explicit Gold(int32_t a) noexcept : amount(a) {}

    constexpr Gold operator+(Gold o) const noexcept { return Gold{amount + o.amount}; }
    constexpr Gold operator-(Gold o) const noexcept { return Gold{amount - o.amount}; }
    constexpr Gold operator*(float k) const noexcept {
        return Gold{static_cast<int32_t>(static_cast<float>(amount) * k)};
    }
    constexpr Gold operator/(float k) const noexcept {
        return k != 0.0f ? Gold{static_cast<int32_t>(static_cast<float>(amount) / k)} : Gold{};
    }
    constexpr Gold& operator+=(Gold o) noexcept { amount += o.amount; return *this; }
    constexpr Gold& operator-=(Gold o) noexcept { amount -= o.amount; return *this; }
    constexpr Gold& operator*=(float k) noexcept {
        amount = static_cast<int32_t>(static_cast<float>(amount) * k);
        return *this;
    }
    constexpr Gold& operator/=(float k) noexcept {
        amount = (k != 0.0f) ? static_cast<int32_t>(static_cast<float>(amount) / k) : 0;
        return *this;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsPositive() const noexcept { return amount > 0; }
    constexpr explicit operator bool() const noexcept { return IsPositive(); }

    constexpr bool operator==(const Gold&) const = default;
    constexpr auto operator<=>(const Gold&) const = default;
    friend constexpr bool operator==(Gold a, int32_t b) noexcept { return a.amount == b; }
    friend constexpr auto operator<=>(Gold a, int32_t b) noexcept { return a.amount <=> b; }
};

// Доменные индексы как fn::Opaque (SAM-166): индекс игрока и индекс сущности —
// разные типы, перепутать их в сигнатуре нельзя (только явный .Raw()).
// HeroId и AbilitySlot уже закрыты существующими enum class (см. dota/types.hpp
// и generated/domain_ids.gen.hpp) и дубликатов-обёрток не получают.
struct PlayerSlotTag {};
struct EntIndexTag {};
using PlayerSlot = fn::Opaque<int32_t, PlayerSlotTag>;
using EntIndex = fn::Opaque<int32_t, EntIndexTag>;
static_assert(sizeof(PlayerSlot) == 4);
static_assert(sizeof(EntIndex) == 4);
static_assert(std::is_trivially_copyable_v<PlayerSlot>);
static_assert(std::is_trivially_copyable_v<EntIndex>);

// Modifier stack count: integral strong type (SAM-91), same shape as Health.
struct Stacks {
    int32_t count = 0;

    constexpr Stacks() noexcept = default;
    constexpr explicit Stacks(int32_t c) noexcept : count(c) {}

    constexpr Stacks operator+(Stacks o) const noexcept { return Stacks{count + o.count}; }
    constexpr Stacks operator-(Stacks o) const noexcept { return Stacks{count - o.count}; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsPositive() const noexcept { return count > 0; }
    constexpr explicit operator bool() const noexcept { return IsPositive(); }

    constexpr bool operator==(const Stacks&) const = default;
    constexpr auto operator<=>(const Stacks&) const = default;
    friend constexpr bool operator==(Stacks a, int32_t b) noexcept { return a.count == b; }
    friend constexpr auto operator<=>(Stacks a, int32_t b) noexcept { return a.count <=> b; }
};

namespace literals {

consteval Distance operator""_u(long double v) noexcept { return Distance{static_cast<float>(v)}; }
consteval Distance operator""_u(unsigned long long v) noexcept { return Distance{static_cast<float>(v)}; }
consteval Speed operator""_ups(long double v) noexcept { return Speed{static_cast<float>(v)}; }
consteval Speed operator""_ups(unsigned long long v) noexcept { return Speed{static_cast<float>(v)}; }
// Longhand alias for the task text (`500_units`); same unit, no new semantics.
consteval Distance operator""_units(long double v) noexcept { return Distance{static_cast<float>(v)}; }
consteval Distance operator""_units(unsigned long long v) noexcept { return Distance{static_cast<float>(v)}; }

consteval Duration operator""_s(long double v) noexcept { return Duration{static_cast<float>(v)}; }
consteval Duration operator""_s(unsigned long long v) noexcept { return Duration{static_cast<float>(v)}; }
consteval Duration operator""_ms(long double v) noexcept { return Duration{static_cast<float>(v / 1000.0L)}; }
consteval Duration operator""_ms(unsigned long long v) noexcept { return Duration{static_cast<float>(v) * 0.001f}; }

consteval AngleDeg operator""_deg(long double v) noexcept { return AngleDeg{static_cast<float>(v)}; }
consteval AngleDeg operator""_deg(unsigned long long v) noexcept { return AngleDeg{static_cast<float>(v)}; }

consteval Mana     operator""_mp(long double v) noexcept { return Mana{static_cast<float>(v)}; }
consteval Mana     operator""_mp(unsigned long long v) noexcept { return Mana{static_cast<float>(v)}; }
consteval Health   operator""_hp(unsigned long long v) noexcept { return Health{static_cast<int32_t>(v)}; }
consteval Damage   operator""_dmg(long double v) noexcept { return Damage{static_cast<float>(v)}; }
consteval Damage   operator""_dmg(unsigned long long v) noexcept { return Damage{static_cast<float>(v)}; }

consteval Percent  operator""_pct(long double v) noexcept { return Percent{static_cast<float>(v)}; }
consteval Percent  operator""_pct(unsigned long long v) noexcept { return Percent{static_cast<float>(v)}; }
constexpr Gold     operator""_gold(unsigned long long v) noexcept { return Gold{static_cast<int32_t>(v)}; }

} // namespace literals

namespace k3_checks {
// Compile-time QA (SAM-137/K3): size, trivial copyability, arithmetic,
// comparisons, the _ups literal and the Distance/Speed/Duration algebra.
using namespace literals;
static_assert(sizeof(Speed) == 4);
static_assert(sizeof(Distance) == 4);
static_assert(std::is_trivially_copyable_v<Speed>);
static_assert(Speed{300.0f} == 300_ups);
static_assert(300_ups == 300.0f);
static_assert((100_ups + 200_ups) == 300_ups);
static_assert((300_ups - 100_ups) == 200_ups);
static_assert((150_ups * 2.0f) == 300_ups);
static_assert((600_u / 300_ups) == 2_s);
static_assert((300_ups * 2_s) == 600_u);
static_assert((2_s * 300_ups) == 600_u);
} // namespace k3_checks

// Checked-format output for game units (SAM-128): ADL FnFormat overloads
// with the same suffixes as the literals above, so fn::Format("{}",
// 900_u) prints "900.0u". One generic overload per unit covers every
// FmtSink (fn::StrBuf, fn::SmallString). '{:.N}' overrides the default
// precision; integer units (Health/Gold/Stacks) ignore it.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename S>
requires ::fn::FmtSink<S>
void FnFormat(S &sb, int prec, const Distance &d) {
  sb.AppendFloatFmt(d.units, prec < 0 ? 1 : prec);
  sb.Append("u");
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename S>
requires ::fn::FmtSink<S>
void FnFormat(S &sb, int prec, const Duration &d) {
  sb.AppendFloatFmt(d.seconds, prec < 0 ? 2 : prec);
  sb.Append("s");
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename S>
requires ::fn::FmtSink<S>
void FnFormat(S &sb, int prec, const Speed &d) {
  sb.AppendFloatFmt(d.ups, prec < 0 ? 0 : prec);
  sb.Append("u/s");
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename S>
requires ::fn::FmtSink<S>
void FnFormat(S &sb, int prec, const AngleDeg &d) {
  sb.AppendFloatFmt(d.degrees, prec < 0 ? 1 : prec);
  sb.Append("deg");
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename S>
requires ::fn::FmtSink<S>
void FnFormat(S &sb, int prec, const Mana &d) {
  sb.AppendFloatFmt(d.value, prec < 0 ? 0 : prec);
  sb.Append("mp");
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename S>
requires ::fn::FmtSink<S>
void FnFormat(S &sb, int, const Health &d) {
  sb.AppendInt(d.value);
  sb.Append("hp");
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename S>
requires ::fn::FmtSink<S>
void FnFormat(S &sb, int prec, const Damage &d) {
  sb.AppendFloatFmt(d.value, prec < 0 ? 0 : prec);
  sb.Append("dmg");
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename S>
requires ::fn::FmtSink<S>
void FnFormat(S &sb, int prec, const Percent &d) {
  sb.AppendFloatFmt(d.value, prec < 0 ? 1 : prec);
  sb.Append("%");
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename S>
requires ::fn::FmtSink<S>
void FnFormat(S &sb, int, const Gold &d) {
  sb.AppendInt(d.amount);
  sb.Append("gold");
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename S>
requires ::fn::FmtSink<S>
void FnFormat(S &sb, int, const Stacks &d) {
  sb.AppendInt(d.count);
  sb.Append("x");
}

} // namespace dota
