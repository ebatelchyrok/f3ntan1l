#pragma once

#include <cmath>
#include <compare>
#include <cstdint>
#include <type_traits>

namespace dota {

// ==================== Phantom Clock Tags & Typed Timestamps ====================

struct GameClockTag {};   // Match game clock (pauses / pregame aware)
struct EngineClockTag {}; // Monotonic engine simulation clock
struct RealClockTag {};   // Monotonic wall-clock timer for UI/animations

template <typename ClockTag>
struct ClockDuration {
    float seconds = 0.0f;

    constexpr ClockDuration() noexcept = default;
    constexpr explicit ClockDuration(float s) noexcept : seconds(s) {}

    constexpr ClockDuration operator+(ClockDuration o) const noexcept { return ClockDuration{seconds + o.seconds}; }
    constexpr ClockDuration operator-(ClockDuration o) const noexcept { return ClockDuration{seconds - o.seconds}; }
    constexpr ClockDuration operator*(float scale) const noexcept { return ClockDuration{seconds * scale}; }

    template <typename OtherTag>
    requires (!std::is_same_v<ClockTag, OtherTag>)
    ClockDuration operator+(ClockDuration<OtherTag>) const = delete;

    template <typename OtherTag>
    requires (!std::is_same_v<ClockTag, OtherTag>)
    ClockDuration operator-(ClockDuration<OtherTag>) const = delete;

    constexpr auto operator<=>(const ClockDuration&) const = default;
};

template <typename ClockTag>
struct Timestamp {
    float value = 0.0f;

    constexpr Timestamp() noexcept = default;

    // Preserve seamless compatibility with legacy float timestamps only in GameClockTag;
    // EngineTime and RealTime require explicit construction so clocks never mix silently.
    constexpr Timestamp(float v) noexcept requires std::is_same_v<ClockTag, GameClockTag>
        : value(v) {}
    constexpr explicit Timestamp(float v) noexcept requires (!std::is_same_v<ClockTag, GameClockTag>)
        : value(v) {}

    constexpr operator float() const noexcept requires std::is_same_v<ClockTag, GameClockTag> {
        return value;
    }

    constexpr ClockDuration<ClockTag> operator-(Timestamp other) const noexcept {
        return ClockDuration<ClockTag>{value - other.value};
    }

    constexpr Timestamp operator+(ClockDuration<ClockTag> d) const noexcept {
        return Timestamp(value + d.seconds);
    }

    constexpr Timestamp operator-(ClockDuration<ClockTag> d) const noexcept {
        return Timestamp(value - d.seconds);
    }

    constexpr Timestamp& operator+=(ClockDuration<ClockTag> d) noexcept {
        value += d.seconds;
        return *this;
    }

    // Exact-match GameClockTag <-> float interop prevents C2666 overload ambiguity in C++20
    friend constexpr float operator-(float a, Timestamp b) noexcept requires std::is_same_v<ClockTag, GameClockTag> {
        return a - b.value;
    }
    friend constexpr float operator-(Timestamp a, float b) noexcept requires std::is_same_v<ClockTag, GameClockTag> {
        return a.value - b;
    }
    friend constexpr float operator+(float a, Timestamp b) noexcept requires std::is_same_v<ClockTag, GameClockTag> {
        return a + b.value;
    }
    friend constexpr float operator+(Timestamp a, float b) noexcept requires std::is_same_v<ClockTag, GameClockTag> {
        return a.value + b;
    }
    friend constexpr bool operator==(Timestamp a, float b) noexcept requires std::is_same_v<ClockTag, GameClockTag> {
        return a.value == b;
    }
    friend constexpr auto operator<=>(Timestamp a, float b) noexcept requires std::is_same_v<ClockTag, GameClockTag> {
        return a.value <=> b;
    }

    // Hard compile-time errors when mixing incompatible clock domains
    template <typename OtherTag>
    requires (!std::is_same_v<ClockTag, OtherTag>)
    void operator-(Timestamp<OtherTag>) const = delete;

    template <typename OtherTag>
    requires (!std::is_same_v<ClockTag, OtherTag>)
    void operator+(ClockDuration<OtherTag>) const = delete;

    template <typename OtherTag>
    requires (!std::is_same_v<ClockTag, OtherTag>)
    bool operator==(Timestamp<OtherTag>) const = delete;

    template <typename OtherTag>
    requires (!std::is_same_v<ClockTag, OtherTag>)
    auto operator<=>(Timestamp<OtherTag>) const = delete;

    constexpr auto operator<=>(const Timestamp&) const = default;
};

using GameTime   = Timestamp<GameClockTag>;
using EngineTime = Timestamp<EngineClockTag>;
using RealTime   = Timestamp<RealClockTag>;
using GameDur    = ClockDuration<GameClockTag>;
using EngineDur  = ClockDuration<EngineClockTag>;
using RealDur    = ClockDuration<RealClockTag>;

// ==================== Phantom Coordinate Space Tags ====================

struct WorldSpace {};
struct ScreenSpace {};
struct MinimapSpace {};
struct HudLocalSpace {};

template <typename SpaceTag>
struct Point2D {
    float x = 0.0f;
    float y = 0.0f;

    constexpr Point2D() noexcept = default;
    constexpr Point2D(float x_, float y_) noexcept : x(x_), y(y_) {}

    constexpr Point2D operator+(Point2D o) const noexcept { return {x + o.x, y + o.y}; }
    constexpr Point2D operator-(Point2D o) const noexcept { return {x - o.x, y - o.y}; }
    constexpr Point2D operator*(float s) const noexcept { return {x * s, y * s}; }

    float Dist(Point2D o) const noexcept { return std::hypot(x - o.x, y - o.y); }

    template <typename OtherSpace>
    requires (!std::is_same_v<SpaceTag, OtherSpace>)
    void operator+(Point2D<OtherSpace>) const = delete;

    template <typename OtherSpace>
    requires (!std::is_same_v<SpaceTag, OtherSpace>)
    void operator-(Point2D<OtherSpace>) const = delete;

    template <typename OtherSpace>
    requires (!std::is_same_v<SpaceTag, OtherSpace>)
    float Dist(Point2D<OtherSpace>) const = delete;

    constexpr bool operator==(const Point2D&) const noexcept = default;
};

struct WorldPos {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    constexpr WorldPos() noexcept = default;
    constexpr WorldPos(float x_, float y_, float z_ = 0.0f) noexcept : x(x_), y(y_), z(z_) {}

    float Dist2D(WorldPos o) const noexcept { return std::hypot(x - o.x, y - o.y); }
    constexpr Point2D<WorldSpace> XY() const noexcept { return {x, y}; }

    // Точка — не вектор: сложения точек, вычитания точек и масштабирования
    // точки нет (точка минус точка — dota::Delta, точка плюс вектор —
    // свободные операторы в dota/spaces.hpp). Удалено, а не закомментировано,
    // чтобы опечатка ломала сборку, а не считалась покомпонентно.
    constexpr WorldPos operator+(WorldPos) const noexcept = delete;
    constexpr WorldPos operator-(WorldPos) const noexcept = delete;
    constexpr WorldPos operator*(float) const noexcept = delete;
    constexpr bool operator==(const WorldPos&) const noexcept = default;
};

using ScreenPos   = Point2D<ScreenSpace>;
using MinimapPos  = Point2D<MinimapSpace>;
using HudLocalPos = Point2D<HudLocalSpace>;

} // namespace dota
