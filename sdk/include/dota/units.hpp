#pragma once

#include "dota/detail/spaces_types.hpp"
#include "dota/types.hpp"

// NOTE: <cmath> здесь был избыточен (в заголовке нет ни одного std::-вызова;
// Vec-математика с <cmath> живёт в dota/types.hpp, который включён выше).
// fn:: T2-заголовки тянут Duration отсюда, не из <cmath>.

#include <compare>
#include <cstdint>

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

    constexpr float Sqr() const noexcept { return units * units; }
    constexpr bool IsPositive() const noexcept { return units > 0.0f; }
    constexpr explicit operator bool() const noexcept { return IsPositive(); }
    constexpr Distance Clamp(Distance lo, Distance hi) const noexcept {
        return units < lo.units ? lo : (units > hi.units ? hi : *this);
    }

    constexpr bool operator==(const Distance&) const = default;
    constexpr auto operator<=>(const Distance&) const = default;
    friend constexpr bool operator==(Distance a, float b) noexcept { return a.units == b; }
    friend constexpr auto operator<=>(Distance a, float b) noexcept { return a.units <=> b; }
};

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

    constexpr bool IsPositive() const noexcept { return seconds > 0.0f; }
    constexpr explicit operator bool() const noexcept { return IsPositive(); }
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

    constexpr bool IsPositive() const noexcept { return value > 0.0f; }
    constexpr float RatioTo(Mana max_val) const noexcept { return max_val.value > 0.0f ? (value / max_val.value) : 0.0f; }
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

    constexpr bool IsPositive() const noexcept { return value > 0; }
    constexpr float RatioTo(Health max_val) const noexcept {
        return max_val.value > 0 ? (static_cast<float>(value) / static_cast<float>(max_val.value)) : 0.0f;
    }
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

    constexpr bool IsPositive() const noexcept { return value > 0.0f; }
    constexpr float RatioTo(Damage max_val) const noexcept { return max_val.value > 0.0f ? (value / max_val.value) : 0.0f; }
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
    static constexpr Percent FromRatio(float r) noexcept { return Percent{r * 100.0f}; }

    constexpr Percent operator+(Percent o) const noexcept { return Percent{value + o.value}; }
    constexpr Percent operator-(Percent o) const noexcept { return Percent{value - o.value}; }
    constexpr Percent operator*(float k) const noexcept { return Percent{value * k}; }
    constexpr Percent operator/(float k) const noexcept { return k != 0.0f ? Percent{value / k} : Percent{}; }
    constexpr Percent& operator+=(Percent o) noexcept { value += o.value; return *this; }
    constexpr Percent& operator-=(Percent o) noexcept { value -= o.value; return *this; }
    constexpr Percent& operator*=(float k) noexcept { value *= k; return *this; }
    constexpr Percent& operator/=(float k) noexcept { value = (k != 0.0f) ? (value / k) : 0.0f; return *this; }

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

    constexpr bool IsPositive() const noexcept { return amount > 0; }
    constexpr explicit operator bool() const noexcept { return IsPositive(); }

    constexpr bool operator==(const Gold&) const = default;
    constexpr auto operator<=>(const Gold&) const = default;
    friend constexpr bool operator==(Gold a, int32_t b) noexcept { return a.amount == b; }
    friend constexpr auto operator<=>(Gold a, int32_t b) noexcept { return a.amount <=> b; }
};

// Modifier stack count: integral strong type (SAM-91), same shape as Health.
struct Stacks {
    int32_t count = 0;

    constexpr Stacks() noexcept = default;
    constexpr explicit Stacks(int32_t c) noexcept : count(c) {}

    constexpr Stacks operator+(Stacks o) const noexcept { return Stacks{count + o.count}; }
    constexpr Stacks operator-(Stacks o) const noexcept { return Stacks{count - o.count}; }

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

} // namespace dota
