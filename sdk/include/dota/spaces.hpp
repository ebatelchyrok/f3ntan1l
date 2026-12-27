#pragma once

#include "dota/detail/spaces_types.hpp"
#include "dota/detail/abi_autogen.hpp"
#include "dota/units.hpp"
#include "fn/strbuf.hpp"

#include <cmath>
#include <optional>
#include <span>

// WAVE3-REMOVED (plan_v3 B2-1, удалено в В3-24/SAM-216): статическая
// поверхность часов dota::Clocks::Game/Engine/Real удалена; время — через
// GameRules::GetGameTime()/EngineTime() и вербы часов пула.
namespace dota::Project {

// What: проецирует мировую точку на экран (пусто, когда точка не видима).
// Low-level: один Render_WorldToScreen verb; без API или верба — пусто.
// Cost: один верб, без аллокаций и блокировок.
// Thread: draw thread.
// Unit: —
// Thread level: Draw
// Phase: —
// Price: Cheap — один верб, без аллокаций и блокировок.
// Source: —
// Since: —
inline std::optional<ScreenPos> ToScreen(WorldPos wp) noexcept {
    if (!detail::g_Api || !detail::g_Api->Render_WorldToScreen) return std::nullopt;
    ScreenPoint sp = detail::g_Api->Render_WorldToScreen(Vec3{wp.x, wp.y, wp.z});
    if (!sp.visible) return std::nullopt;
    return ScreenPos{sp.pos.x, sp.pos.y};
}

// What: переводит точку миникарты в мировые координаты.
// Low-level: один Gui_MinimapToWorld verb; без API или верба — нулевая точка.
// Cost: один верб, без аллокаций и блокировок.
// Thread: draw thread.
// Unit: —
// Thread level: Draw
// Phase: —
// Price: Cheap — один верб, без аллокаций и блокировок.
// Source: —
// Since: —
inline WorldPos ToWorld(MinimapPos mp) noexcept {
    if (!detail::g_Api || !detail::g_Api->Gui_MinimapToWorld) return {};
    Vec3 w = detail::g_Api->Gui_MinimapToWorld(Vec2{mp.x, mp.y});
    return WorldPos{w.x, w.y, w.z};
}

// What: переводит мировую точку в координаты миникарты.
// Low-level: один Gui_WorldToMinimap verb; без API или верба — нулевая точка.
// Cost: один верб, без аллокаций и блокировок.
// Thread: draw thread.
// Unit: —
// Thread level: Draw
// Phase: —
// Price: Cheap — один верб, без аллокаций и блокировок.
// Source: —
// Since: —
inline MinimapPos ToMinimap(WorldPos wp) noexcept {
    if (!detail::g_Api || !detail::g_Api->Gui_WorldToMinimap) return {};
    Vec2 m = detail::g_Api->Gui_WorldToMinimap(Vec3{wp.x, wp.y, wp.z});
    return MinimapPos{m.x, m.y};
}

} // namespace dota::Project

namespace dota {

// SAM-205 (plan_v3 A-10): точка и вектор — разные типы. WorldPos — точка
// (где), WorldVec — смещение (куда и насколько). Точечной арифметики нет:
// точка минус точка — Delta, точка плюс/минус вектор — операторы ниже;
// удалённые операторы WorldPos в detail/spaces_types.hpp ломают сборку.
struct WorldVec {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    constexpr WorldVec() noexcept = default;
    constexpr WorldVec(float x_, float y_, float z_ = 0.0f) noexcept
        : x(x_), y(y_), z(z_) {}
    constexpr explicit WorldVec(WorldPos p) noexcept : x(p.x), y(p.y), z(p.z) {}

    constexpr WorldVec operator+(WorldVec o) const noexcept {
        return {x + o.x, y + o.y, z + o.z};
    }
    constexpr WorldVec operator-(WorldVec o) const noexcept {
        return {x - o.x, y - o.y, z - o.z};
    }
    constexpr WorldVec operator-() const noexcept { return {-x, -y, -z}; }
    constexpr WorldVec operator*(float s) const noexcept {
        return {x * s, y * s, z * s};
    }
    constexpr WorldVec operator/(float s) const noexcept {
        return s != 0.0f ? WorldVec{x / s, y / s, z / s} : WorldVec{};
    }
    constexpr bool operator==(const WorldVec&) const noexcept = default;

    // What: скалярное произведение в плоскости карты (2D: Dot(v,v) ==
    // LengthSqr(v); 3D — Dot3D).
    // Low-level: чистое чтение полей, ни во что не lowers.
    // Cost: без аллокаций; регистры.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — без аллокаций; регистры.
    // Source: —
    // Since: —
    constexpr float Dot(WorldVec o) const noexcept {
        return x * o.x + y * o.y;
    }
    // What: полное 3D скалярное произведение (с учётом высоты).
    // Low-level: чистое чтение полей, ни во что не lowers.
    // Cost: без аллокаций; регистры.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — без аллокаций; регистры.
    // Source: —
    // Since: —
    constexpr float Dot3D(WorldVec o) const noexcept {
        return x * o.x + y * o.y + z * o.z;
    }
    // What: квадрат плоской 2D-длины (для сравнений без корня;
    // LengthSqr == Length()² при любом z; 3D-квадрат — LengthSqr3D).
    // Low-level: чистое чтение полей, ни во что не lowers.
    // Cost: без аллокаций; регистры.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — без аллокаций; регистры.
    // Source: —
    // Since: —
    constexpr float LengthSqr() const noexcept { return x * x + y * y; }
    // What: квадрат полной 3D-длины (с учётом высоты; LengthSqr3D ==
    // Length3D()²; для игровых дистанций используйте LengthSqr).
    // Low-level: чистое чтение полей, ни во что не lowers.
    // Cost: без аллокаций; регистры.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — без аллокаций; регистры.
    // Source: —
    // Since: —
    constexpr float LengthSqr3D() const noexcept {
        return x * x + y * y + z * z;
    }
    // What: длина смещения в юнитах карты (плоская 2D: игровые дистанции
    // плоские, как Dist; Delta(a, b).Length() == Dist(a, b) при любом z).
    // Low-level: std::hypot, ни во что не lowers.
    // Cost: без аллокаций; один корень.
    // Thread: any.
    // Unit: Distance (тип возврата)
    // Thread level: Any
    // Phase: —
    // Price: Cheap — без аллокаций; один корень.
    // Source: —
    // Since: —
    Distance Length() const noexcept {
        return Distance{std::hypot(x, y)};
    }
    // What: 2D-длина смещения в юнитах карты (игровые дистанции плоские).
    // Low-level: std::hypot, ни во что не lowers.
    // Cost: без аллокаций; один корень.
    // Thread: any.
    // Unit: Distance (тип возврата)
    // Thread level: Any
    // Phase: —
    // Price: Cheap — без аллокаций; один корень.
    // Source: —
    // Since: —
    Distance Length2D() const noexcept { return Length(); }
    // What: полная 3D-длина смещения (с учётом высоты; для игровых
    // дистанций используйте Length()).
    // Low-level: std::hypot, ни во что не lowers.
    // Cost: без аллокаций; один корень.
    // Thread: any.
    // Unit: Distance (тип возврата)
    // Thread level: Any
    // Phase: —
    // Price: Cheap — без аллокаций; один корень.
    // Source: —
    // Since: —
    Distance Length3D() const noexcept {
        return Distance{std::hypot(x, y, z)};
    }
};

namespace detail_geom {

// What: проекция p на отрезок [a, b] (2D), зажатая концами отрезка.
// Low-level: чистая арифметика, ни во что не lowers.
// Cost: без аллокаций; регистры.
// Thread: any.
inline WorldPos ClosestOnSegment(WorldPos p, WorldPos a,
                                 WorldPos b) noexcept {
    const float dx = b.x - a.x;
    const float dy = b.y - a.y;
    const float len2 = dx * dx + dy * dy;
    if (!(len2 > 0.0f))
        return a;
    float t = ((p.x - a.x) * dx + (p.y - a.y) * dy) / len2;
    t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    return {a.x + dx * t, a.y + dy * t, a.z + (b.z - a.z) * t};
}

} // namespace detail_geom

// What: смещение от a к b (точка минус точка даёт вектор).
// Low-level: чистая арифметика, ни во что не lowers.
// Cost: без аллокаций; регистры.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; регистры.
// Source: —
// Since: —
inline WorldVec Delta(WorldPos a, WorldPos b) noexcept {
    return WorldVec{b.x - a.x, b.y - a.y, b.z - a.z};
}
// What: точка плюс смещение.
// Low-level: чистая арифметика, ни во что не lowers.
// Cost: без аллокаций; регистры.
// Thread: any.
inline WorldPos operator+(WorldPos p, WorldVec v) noexcept {
    return {p.x + v.x, p.y + v.y, p.z + v.z};
}
// What: точка минус смещение.
// Low-level: чистая арифметика, ни во что не lowers.
// Cost: без аллокаций; регистры.
// Thread: any.
inline WorldPos operator-(WorldPos p, WorldVec v) noexcept {
    return {p.x - v.x, p.y - v.y, p.z - v.z};
}
// What: игровая дистанция между точками в юнитах (2D, как Dist2D).
// Low-level: std::hypot, ни во что не lowers.
// Cost: без аллокаций; один корень.
// Thread: any.
// Unit: Distance (тип возврата)
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; один корень.
// Source: —
// Since: —
inline Distance Dist(WorldPos a, WorldPos b) noexcept {
    return Distance{std::hypot(a.x - b.x, a.y - b.y)};
}
// What: дистанция от точки до отрезка [a, b] в юнитах (2D).
// Low-level: проекция detail_geom::ClosestOnSegment + Dist, ни во что не lowers.
// Cost: без аллокаций; арифметика и один корень.
// Thread: any.
// Unit: Distance (тип возврата)
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; арифметика и один корень.
// Source: —
// Since: —
inline Distance DistToSegment(WorldPos p, WorldPos a, WorldPos b) noexcept {
    return Dist(p, detail_geom::ClosestOnSegment(p, a, b));
}
// What: дистанция от точки до ломаного пути в юнитах (минимум по сегментам;
// пустой путь — Distance{-1} «неизвестно/недостижимо», как
// CalcDistanceBetweenEntityOBB без геометрии; одна точка — Dist до неё).
// Low-level: цикл по сегментам поверх DistToSegment, ни во что не lowers.
// Cost: без аллокаций; O(n) корней по числу сегментов.
// Thread: any.
// Unit: Distance (тип возврата)
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; O(n) корней по числу сегментов.
// Source: —
// Since: —
inline Distance DistToPath(WorldPos p, std::span<const WorldPos> path) noexcept {
    if (path.empty())
        return Distance{-1.0f};
    if (path.size() == 1)
        return Dist(p, path[0]);
    Distance best{DistToSegment(p, path[0], path[1]).units};
    for (size_t i = 1; i + 1 < path.size(); ++i) {
        const Distance d = DistToSegment(p, path[i], path[i + 1]);
        if (d.units < best.units)
            best = d;
    }
    return best;
}

// What: checked-format output (стиль units.hpp): "{}" печатает "(x, y, z)".
// Low-level: Append/AppendFloatFmt на fn::FmtSink; без вербов и аллокаций.
// Cost: без аллокаций; только форматирование чисел.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; только форматирование чисел.
// Source: —
// Since: —
template <typename S>
requires ::fn::FmtSink<S>
void FnFormat(S &sb, int, const WorldPos &p) {
    sb.Append("(");
    sb.AppendFloatFmt(p.x, 1);
    sb.Append(", ");
    sb.AppendFloatFmt(p.y, 1);
    sb.Append(", ");
    sb.AppendFloatFmt(p.z, 1);
    sb.Append(")");
}
// What: checked-format output вектора (тот же вид "(x, y, z)", что у WorldPos).
// Low-level: Append/AppendFloatFmt на fn::FmtSink; без вербов и аллокаций.
// Cost: без аллокаций; только форматирование чисел.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; только форматирование чисел.
// Source: —
// Since: —
template <typename S>
requires ::fn::FmtSink<S>
void FnFormat(S &sb, int, const WorldVec &v) {
    sb.Append("(");
    sb.AppendFloatFmt(v.x, 1);
    sb.Append(", ");
    sb.AppendFloatFmt(v.y, 1);
    sb.Append(", ");
    sb.AppendFloatFmt(v.z, 1);
    sb.Append(")");
}

} // namespace dota
