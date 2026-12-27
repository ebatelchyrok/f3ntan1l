#pragma once

#include "dota/scene_gfx_gui.hpp"

namespace dota::nav {

struct ObstacleHandle {
    uint64_t id = 0;
    constexpr explicit operator bool() const noexcept { return id != 0; }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline ObstacleHandle AddCircleBlocker(Vector center, float radius, float duration_sec) noexcept {
    if (!detail::g_Api || !detail::g_Api->Nav_AddCircleBlocker) return {};
    return {detail::g_Api->Nav_AddCircleBlocker(center, radius, duration_sec)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline ObstacleHandle AddCircleBlocker(Vector center, Distance radius, Duration duration) noexcept {
    return AddCircleBlocker(center, radius.units, duration.seconds);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline ObstacleHandle AddSegmentBlocker(Vector p1, Vector p2, float thickness, float duration_sec) noexcept {
    if (!detail::g_Api || !detail::g_Api->Nav_AddSegmentBlocker) return {};
    return {detail::g_Api->Nav_AddSegmentBlocker(p1, p2, thickness, duration_sec)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline ObstacleHandle AddSegmentBlocker(Vector p1, Vector p2, Distance thickness, Duration duration) noexcept {
    return AddSegmentBlocker(p1, p2, thickness.units, duration.seconds);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline ObstacleHandle AddDangerZone(
    const gfx::WorldPolygon& poly,
    float traversal_cost_multiplier,
    float duration_sec) noexcept {
    if (!detail::g_Api || !detail::g_Api->Nav_AddDangerPolygon) return {};
    return {detail::g_Api->Nav_AddDangerPolygon(poly.PrimaryPoints(), traversal_cost_multiplier, duration_sec)};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline ObstacleHandle AddDangerZone(
    const gfx::WorldPolygon& poly,
    float traversal_cost_multiplier,
    Duration duration) noexcept {
    return AddDangerZone(poly, traversal_cost_multiplier, duration.seconds);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void RemoveObstacle(ObstacleHandle h) noexcept {
    if (h.id && detail::g_Api && detail::g_Api->Nav_RemoveObstacle) {
        detail::g_Api->Nav_RemoveObstacle(h.id);
    }
}

/** RAII guard that removes a registered navigation obstacle upon destruction or Reset(). */
class ScopedObstacle {
    ObstacleHandle handle_{};

public:
    constexpr ScopedObstacle() noexcept = default;
    constexpr explicit ScopedObstacle(ObstacleHandle h) noexcept : handle_(h) {}

    ScopedObstacle(const ScopedObstacle&) = delete;
    ScopedObstacle& operator=(const ScopedObstacle&) = delete;

    constexpr ScopedObstacle(ScopedObstacle&& o) noexcept
        : handle_(std::exchange(o.handle_, ObstacleHandle{})) {}

    ScopedObstacle& operator=(ScopedObstacle&& o) noexcept {
        if (this != &o) {
            Reset();
            handle_ = std::exchange(o.handle_, ObstacleHandle{});
        }
        return *this;
    }

    ~ScopedObstacle() noexcept { Reset(); }

    void Reset(ObstacleHandle next = {}) noexcept {
        if (handle_ && handle_.id != next.id) {
            RemoveObstacle(handle_);
        }
        handle_ = next;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr ObstacleHandle Release() noexcept {
        return std::exchange(handle_, ObstacleHandle{});
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr ObstacleHandle Handle() const noexcept { return handle_; }
    constexpr explicit operator bool() const noexcept { return static_cast<bool>(handle_); }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::span<const Vector> FindSafePath(CNPC mover, Vector goal, bool ignore_trees = false) noexcept {
    if (!detail::g_Api || !detail::g_Api->Nav_FindSafePath) return {};
    return detail::g_Api->Nav_FindSafePath(mover.Id(), goal, ignore_trees);
}

} // namespace dota::nav

namespace dota::anim {

enum class Attachment : uint8_t {
    Attack1 = 0,
    Attack2,
    HitLoc,
    Head,
    Origin,
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr std::string_view AttachmentName(Attachment attach) noexcept {
    switch (attach) {
        case Attachment::Attack1: return "attach_attack1";
        case Attachment::Attack2: return "attach_attack2";
        case Attachment::HitLoc:  return "attach_hitloc";
        case Attachment::Head:    return "attach_head";
        case Attachment::Origin:  return "attach_origin";
    }
    return "attach_origin";
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vector EmulateAttachment(
    CNPC unit,
    std::string_view attach_name,
    Enum::GameActivity activity,
    float cycle_0_to_1,
    int32_t variant = 0) noexcept {
    if (!detail::g_Api || !detail::g_Api->Anim_EmulateAttachment) return unit.Pos().ValueOr(Vector{});
    return detail::g_Api->Anim_EmulateAttachment(unit.Id(), attach_name, activity, cycle_0_to_1, variant);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vector EmulateAttachment(
    CNPC unit,
    Attachment attach,
    Enum::GameActivity activity,
    float cycle_0_to_1,
    int32_t variant = 0) noexcept {
    return EmulateAttachment(unit, AttachmentName(attach), activity, cycle_0_to_1, variant);
}

} // namespace dota::anim
