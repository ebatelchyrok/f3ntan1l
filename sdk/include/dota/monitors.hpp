#pragma once

#include "dota/entities.hpp"

namespace dota::monitors {

struct CCamp {
    uint32_t id         = 0;
    uint8_t  tier       = 0;
    Vector   pos{};
    bool     is_stacked = false;

    constexpr Enum::CampTier Tier() const noexcept { return static_cast<Enum::CampTier>(tier); }
    constexpr bool IsSmall() const noexcept { return Tier() == Enum::CampTier::Small; }
    constexpr bool IsMedium() const noexcept { return Tier() == Enum::CampTier::Medium; }
    constexpr bool IsLarge() const noexcept { return Tier() == Enum::CampTier::Large; }
    constexpr bool IsAncient() const noexcept { return Tier() == Enum::CampTier::Ancient; }

    Distance DistanceTo(Vector pt) const noexcept { return Distance{pos.Dist2D(pt)}; }
    Distance DistanceTo(CEntity ent) const noexcept {
        return ent ? DistanceTo(ent.GetAbsOrigin()) : Distance{0.0f};
    }
};

struct TeleportInfo {
    CHero  hero{};
    Vector start_pos{};
    Vector end_pos{};
    Color  player_color{};
    float  end_game_time = 0.0f;

    float Remaining() const noexcept {
        float now = detail::g_Api && detail::g_Api->GameRules_GetGameTime
                        ? detail::g_Api->GameRules_GetGameTime()
                        : 0.0f;
        float rem = end_game_time - now;
        return rem > 0.0f ? rem : 0.0f;
    }
};

struct RoshanStatus {
    bool                 is_alive         = true;
    float                estimated_hp     = 6000.0f;
    Vector               current_pit_pos{};
    Enum::RoshanLocation location         = Enum::RoshanLocation::TopPit;
    float                min_respawn_time = 0.0f;
    float                max_respawn_time = 0.0f;
};

struct FocusFireAlert {
    CNPC                  victim{};
    std::span<const CNPC> attackers{};
    float                 incoming_lethal_damage_in_1s = 0.0f;
};

struct LinearProjectileEvent {
    CNPC     source{};
    CAbility ability{};
    Vector   origin{};
    Vector   velocity{};
    float    max_dist   = 0.0f;
    float    max_speed  = 0.0f;
    float    fow_radius = 0.0f;
    uint32_t handle_id  = 0;
};

inline RoshanStatus GetRoshanStatus() noexcept {
    RoshanStatus st{};
    if (detail::g_Api && detail::g_Api->Monitors_GetRoshanStatus) {
        RoshanStatusAbi raw{};
        if (detail::g_Api->Monitors_GetRoshanStatus(&raw)) {
            st.is_alive         = raw.is_alive;
            st.estimated_hp     = raw.estimated_hp;
            st.current_pit_pos  = raw.current_pit_pos;
            st.location         = raw.location;
            st.min_respawn_time = raw.min_respawn_time;
            st.max_respawn_time = raw.max_respawn_time;
        }
    }
    return st;
}

// COFF-safe core: writes into caller-provided storage, returns count.
// No shared static buffer: safe under fn::par and re-entrant calls.
// The host-reported count is clamped to the caller buffer before writing.
inline size_t GetActiveTeleportsInto(std::span<TeleportInfo> out) noexcept {
    if (!detail::g_Api || !detail::g_Api->Monitors_GetActiveTeleports || out.empty()) return 0;
    TeleportInfoAbi raw[16]{};
    size_t n = detail::g_Api->Monitors_GetActiveTeleports(raw, 16);
    if (n > 16) n = 16;
    if (n > out.size()) n = out.size();
    for (size_t i = 0; i < n; ++i) {
        out[i] = TeleportInfo{
            CHero(raw[i].hero), raw[i].start_pos, raw[i].end_pos, raw[i].player_color, raw[i].end_game_time};
    }
    return n;
}

// Value variant: fully caller-owned, no aliasing across calls.
inline fn::Vec<TeleportInfo, 16> GetActiveTeleportsStream() noexcept {
    fn::Vec<TeleportInfo, 16> s;
    TeleportInfo buf[16]{};
    const size_t n = GetActiveTeleportsInto(std::span<TeleportInfo>(buf, 16));
    for (size_t i = 0; i < n; ++i) s.Push(buf[i]);
    return s;
}

[[deprecated("Use GetActiveTeleportsInto(out) or GetActiveTeleportsStream(): "
             "shared static buffer is racy under fn::par")]]
inline std::span<const TeleportInfo> GetActiveTeleports() noexcept {
    // legacy: shared static buffer, kept for source compatibility only.
    DOTA_SCRATCH_TLS std::array<TeleportInfo, 16> s_tp{};
    TeleportInfo buf[16]{};
    const size_t n = GetActiveTeleportsInto(std::span<TeleportInfo>(buf, 16));
    for (size_t i = 0; i < n; ++i) s_tp[i] = buf[i];
    return {s_tp.data(), n};
}

// COFF-safe core: writes into caller-provided storage, returns count.
// No shared static buffer: safe under fn::par and re-entrant calls.
// The host-reported count is clamped to the caller buffer before writing.
inline size_t GetNeutralCampsInto(std::span<CCamp> out) noexcept {
    if (!detail::g_Api || !detail::g_Api->Monitors_GetNeutralCamps || out.empty()) return 0;
    CampInfoAbi raw[32]{};
    size_t n = detail::g_Api->Monitors_GetNeutralCamps(raw, 32);
    if (n > 32) n = 32;
    if (n > out.size()) n = out.size();
    for (size_t i = 0; i < n; ++i) {
        out[i] = CCamp{raw[i].id, raw[i].tier, raw[i].pos, raw[i].is_stacked};
    }
    return n;
}

// Value variant: fully caller-owned, no aliasing across calls.
inline fn::Vec<CCamp, 32> GetNeutralCampsStream() noexcept {
    fn::Vec<CCamp, 32> s;
    CCamp buf[32]{};
    const size_t n = GetNeutralCampsInto(std::span<CCamp>(buf, 32));
    for (size_t i = 0; i < n; ++i) s.Push(buf[i]);
    return s;
}

[[deprecated("Use GetNeutralCampsInto(out) or GetNeutralCampsStream(): "
             "shared static buffer is racy under fn::par")]]
inline std::span<const CCamp> GetNeutralCamps() noexcept {
    // legacy: shared static buffer, kept for source compatibility only.
    DOTA_SCRATCH_TLS std::array<CCamp, 32> s_camps{};
    CCamp buf[32]{};
    const size_t n = GetNeutralCampsInto(std::span<CCamp>(buf, 32));
    for (size_t i = 0; i < n; ++i) s_camps[i] = buf[i];
    return {s_camps.data(), n};
}

} // namespace dota::monitors

namespace dota {
using monitors::CCamp;
using monitors::LinearProjectileEvent;
} // namespace dota
