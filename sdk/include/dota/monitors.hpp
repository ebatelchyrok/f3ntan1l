#pragma once

#include "dota/entities.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace dota::monitors {

struct CCamp {
    uint32_t id         = 0;
    uint8_t  tier       = 0;
    Vector   pos{};
    bool     is_stacked = false;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr Enum::CampTier Tier() const noexcept { return static_cast<Enum::CampTier>(tier); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsSmall() const noexcept { return Tier() == Enum::CampTier::Small; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsMedium() const noexcept { return Tier() == Enum::CampTier::Medium; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsLarge() const noexcept { return Tier() == Enum::CampTier::Large; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool IsAncient() const noexcept { return Tier() == Enum::CampTier::Ancient; }

    // Unit: Distance (тип возврата)
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Distance DistanceTo(Vector pt) const noexcept { return Distance{pos.Dist2D(pt)}; }
    // Unit: Distance (тип возврата)
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Distance DistanceTo(CEntity ent) const noexcept {
        return ent ? DistanceTo(ent.Pos().ValueOr(Vector{})) : Distance{0.0f};
    }
};

struct TeleportInfo {
    CHero  hero{};
    Vector start_pos{};
    Vector end_pos{};
    Color  player_color{};
    float  end_game_time = 0.0f;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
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

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<TeleportInfo, 16> GetActiveTeleportsStream() noexcept {
    fn::Vec<TeleportInfo, 16> s;
    TeleportInfo buf[16]{};
    const size_t n = GetActiveTeleportsInto(std::span<TeleportInfo>(buf, 16));
    for (size_t i = 0; i < n; ++i) s.Push(buf[i]);
    return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<CCamp, 32> GetNeutralCampsStream() noexcept {
    fn::Vec<CCamp, 32> s;
    CCamp buf[32]{};
    const size_t n = GetNeutralCampsInto(std::span<CCamp>(buf, 32));
    for (size_t i = 0; i < n; ++i) s.Push(buf[i]);
    return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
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

// SAM-208 (plan_v3 A-20): имена частиц из дампа. Строки живут только здесь
// (один раз, рядом с хешем); вызовы используют k*-константы, строк в коде нет.
// Значения сверены с путями, которые уже использует репозиторий.
namespace dota {
namespace particles {
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline constexpr Hash32 kDragSelectedRing =
    Hash("particles/ui_mouseactions/drag_selected_ring.vpcf");
} // namespace particles
} // namespace dota

// Канонический дом trackers (SAM-63 §4.3): перенесено из umbrella_parity.hpp.
// Stateful host trackers поверх Trackers_* верб: частицы, недавний урон,
// анимации. Только caller-buffer Into / caller-owned Stream варианты
// (плюс помеченные deprecated legacy на shared static).
namespace dota {
namespace trackers {

// COFF-safe core: writes into caller-provided storage, returns count.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t ActiveParticlesInto(std::span<TrackedParticleAbi> out) noexcept {
  if (!detail::g_Api || !detail::g_Api->Trackers_GetParticles || out.empty())
    return 0;
  size_t n = detail::g_Api->Trackers_GetParticles(out.data(), out.size());
  if (n > out.size())
    n = out.size();
  return n;
}

// Value variant: fully caller-owned, no aliasing across calls.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<TrackedParticleAbi, 128> ActiveParticlesStream() noexcept {
  fn::Vec<TrackedParticleAbi, 128> s;
  s.Reserve(128);
  TrackedParticleAbi buf[128]{};
  const size_t n = ActiveParticlesInto(std::span<TrackedParticleAbi>(buf, 128));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Use ActiveParticlesInto(out) or ActiveParticlesStream(): "
             "shared static buffer is racy under fn::par")]]
inline std::span<const TrackedParticleAbi> ActiveParticles() noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<TrackedParticleAbi, 128> s_buf{};
  const size_t n = ActiveParticlesInto(
      std::span<TrackedParticleAbi>(s_buf.data(), s_buf.size()));
  return {s_buf.data(), n};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<TrackedParticleAbi> FindParticle(int32_t index) noexcept {
  if (index <= 0 || !detail::g_Api ||
      !detail::g_Api->Trackers_GetParticleByIndex)
    return {};
  TrackedParticleAbi out{};
  if (detail::g_Api->Trackers_GetParticleByIndex(index, &out))
    return out;
  return {};
}

// COFF-safe core: writes into caller-provided storage, returns count.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t FindParticlesForInto(CEntity ent,
                                   std::span<TrackedParticleAbi> out) noexcept {
  if (!ent.IsValid() || out.empty())
    return 0;
  TrackedParticleAbi buf[128]{};
  const size_t n = ActiveParticlesInto(std::span<TrackedParticleAbi>(buf, 128));
  size_t count = 0;
  for (size_t i = 0; i < n && count < out.size(); ++i) {
    if (buf[i].entity == ent.Id()) {
      out[count++] = buf[i];
    }
  }
  return count;
}

// Value variant: fully caller-owned, no aliasing across calls.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Vec<TrackedParticleAbi, 64> FindParticlesForStream(CEntity ent) noexcept {
  fn::Vec<TrackedParticleAbi, 64> s;
  TrackedParticleAbi buf[64]{};
  const size_t n =
      FindParticlesForInto(ent, std::span<TrackedParticleAbi>(buf, 64));
  for (size_t i = 0; i < n; ++i)
    s.Push(buf[i]);
  return s;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
[[deprecated("Use FindParticlesForInto(ent, out) or "
             "FindParticlesForStream(ent): shared static buffer is racy "
             "under fn::par")]]
inline std::span<const TrackedParticleAbi>
FindParticlesFor(CEntity ent) noexcept {
  // legacy: shared static buffer, kept for source compatibility only.
  DOTA_SCRATCH_TLS std::array<TrackedParticleAbi, 64> s_filtered{};
  const size_t n = FindParticlesForInto(
      ent, std::span<TrackedParticleAbi>(s_filtered.data(), 64));
  return {s_filtered.data(), n};
}

// SAM-208 (plan_v3 A-20): поиск наблюдаемых частиц по хешу имени.
// Частицы — наблюдаемые факты игры из того же трекера, без строк на вызове:
// имя передаётся готовым Hash32 (particles::k*), полученным из дампа один раз.
// What: все активные частицы с данным хешем имени в caller-буфер.
// Low-level: ActiveParticlesInto + сравнение name_hash, без вербов сверх чтения.
// Cost: O(активных частиц), без аллокаций.
// Thread: игровой поток.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — O(активных частиц), без аллокаций.
// Source: —
// Since: —
inline size_t FindByNameHashInto(Hash32 name_hash, std::span<TrackedParticleAbi> out) noexcept {
  if (out.empty()) return 0;
  TrackedParticleAbi buf[128]{};
  const size_t n = ActiveParticlesInto(std::span<TrackedParticleAbi>(buf, 128));
  size_t count = 0;
  for (size_t i = 0; i < n && count < out.size(); ++i) {
    if (buf[i].name_hash == name_hash) out[count++] = buf[i];
  }
  return count;
}

// What: все активные частицы с данным хешем имени (value-вариант).
// Low-level: FindByNameHashInto в caller-owned Vec, без вербов сверх чтения.
// Cost: одна копия на частицу, без блокировок.
// Thread: игровой поток.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — одна копия на частицу, без блокировок.
// Source: —
// Since: —
inline fn::Vec<TrackedParticleAbi, 128> FindByNameHashStream(Hash32 name_hash) noexcept {
  fn::Vec<TrackedParticleAbi, 128> s;
  TrackedParticleAbi buf[128]{};
  const size_t n = FindByNameHashInto(name_hash, std::span<TrackedParticleAbi>(buf, 128));
  for (size_t i = 0; i < n; ++i) s.Push(buf[i]);
  return s;
}

inline float RecentDamage(CEntity target, Duration window = Duration{2.0f},
                          CEntity attacker = {}) noexcept {
  if (!target.IsValid() || !detail::g_Api ||
      !detail::g_Api->Trackers_GetRecentDamage)
    return 0.0f;
  return detail::g_Api->Trackers_GetRecentDamage(target.Id(), window.seconds,
                                                 attacker.Id());
}

// What: последнее атрибутированное событие урона по цели (attacker,
// inflictor, damage, damagebits из entity_hurt).
// Low-level: Trackers_GetLastDamage, один верб на вызов.
// Cost: один верб; хост линейно просматривает историю урона (<= 512 записей)
// под мьютексом.
// Thread: игровой поток.
// Unit: —
// Thread level: Game
// Phase: —
// Price: один верб; хост линейно просматривает историю урона (<= 512 записей) под мьютексом.
// Source: —
// Since: —
inline fn::Option<DamageEventAbi> LastDamage(CEntity target) noexcept {
  if (!target.IsValid() || !detail::g_Api ||
      !detail::g_Api->Trackers_GetLastDamage)
    return {};
  DamageEventAbi ev{};
  if (detail::g_Api->Trackers_GetLastDamage(target.Id(), &ev))
    return ev;
  return {};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<UnitAnimationStateAbi> UnitAnimation(CEntity unit) noexcept {
  if (!unit.IsValid() || !detail::g_Api ||
      !detail::g_Api->Trackers_GetUnitAnimation)
    return {};
  UnitAnimationStateAbi st{};
  if (detail::g_Api->Trackers_GetUnitAnimation(unit.Id(), &st))
    return st;
  return {};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsAnimating(CEntity unit) noexcept {
  auto anim = UnitAnimation(unit);
  return anim.HasValue() && anim->is_active;
}

} // namespace trackers
} // namespace dota
