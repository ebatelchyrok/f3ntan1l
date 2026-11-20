#pragma once

#include "dota/entities.hpp"
#include "dota/monitors.hpp"

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>

namespace dota {

namespace detail_pred {

struct Config {
    static constexpr float kDefaultMinSpeed     = 1.0f;
    static constexpr float kDefaultRangedSpeed  = 1100.0f;
    static constexpr float kDefaultTowerRange   = 900.0f;
    static constexpr float kPostHitEpsilonSec   = 0.033f;
    static constexpr float kLookaheadWindowSec  = 4.0f;
    static constexpr float kNoWindowSentinelSec = -1.0f;
};

constexpr float ClampF(float v, float lo, float hi) noexcept {
    return v < lo ? lo : (v > hi ? hi : v);
}

inline float NowGameTime() noexcept {
    return (detail::g_Api && detail::g_Api->GameRules_GetGameTime)
               ? detail::g_Api->GameRules_GetGameTime()
               : 0.0f;
}

inline bool AreHostileOrUnknown(CEntity a, CEntity b) noexcept {
    if (!a || !b) return true;
    Enum::TeamNum ta = a.GetTeamNum();
    Enum::TeamNum tb = b.GetTeamNum();
    if (ta == Enum::TeamNum::None || tb == Enum::TeamNum::None) return true;
    return ta != tb;
}

inline bool AreAlliedOrUnknown(CEntity a, CEntity b) noexcept {
    if (!a || !b) return false;
    Enum::TeamNum ta = a.GetTeamNum();
    Enum::TeamNum tb = b.GetTeamNum();
    if (ta == Enum::TeamNum::None || tb == Enum::TeamNum::None) return true;
    return ta == tb;
}

inline bool IsAbilityDisableOrNuke(Handle ability_handle) noexcept {
    if (!ability_handle.IsValid() || !detail::g_Api) return false;
    if (detail::g_Api->Traits_ClassifyAbility) {
        TraitDescriptor desc{};
        if (detail::g_Api->Traits_ClassifyAbility(ability_handle, &desc)) {
            if (desc.is_disable || desc.is_nuke || desc.raw_damage > 0.0f) return true;
        }
    }
    if (detail::g_Api->Data_EvalAbilitySpecial) {
        if (detail::g_Api->Data_EvalAbilitySpecial(ability_handle, static_cast<Hash32>(SpecialKey::Damage), -1) > 0.0f) {
            return true;
        }
        static constexpr Hash32 kAbilityDamageHash = Hash("abilitydamage");
        if (detail::g_Api->Data_EvalAbilitySpecial(ability_handle, kAbilityDamageHash, -1) > 0.0f) {
            return true;
        }
    }
    return false;
}

} // namespace detail_pred

class TrackingProjectile {
    TrackingProjectileAbi raw_{};

public:
    constexpr TrackingProjectile() noexcept = default;
    constexpr TrackingProjectile(const TrackingProjectileAbi& abi) noexcept : raw_(abi) {}

    constexpr const TrackingProjectileAbi& Raw() const noexcept { return raw_; }
    constexpr bool IsValid() const noexcept {
        return raw_.handle_id != 0u || raw_.source.IsValid() || raw_.target.IsValid();
    }
    constexpr explicit operator bool() const noexcept { return IsValid(); }
    constexpr bool operator==(const TrackingProjectile&) const noexcept = default;

    constexpr uint32_t Id() const noexcept { return raw_.handle_id; }
    CNPC               Source() const noexcept { return CNPC(raw_.source); }
    CNPC               Target() const noexcept { return CNPC(raw_.target); }
    CAbility           Ability() const noexcept { return CAbility(raw_.ability); }
    constexpr Vector   Pos() const noexcept { return raw_.pos; }
    constexpr Vector   TargetPos() const noexcept { return raw_.target_pos; }
    constexpr float    Speed() const noexcept { return raw_.speed; }
    constexpr bool     IsAttack() const noexcept { return raw_.is_attack; }
    constexpr bool     IsDodgeable() const noexcept { return raw_.dodgeable; }

    bool IsEvaded() const noexcept {
        if (!IsValid() || !raw_.dodgeable) return false;
        if (!raw_.target.IsValid()) return true;
        CNPC tgt = Target();
        return !tgt.IsAlive() || tgt.IsInvulnerable();
    }

    Distance DistanceTo(CEntity ent) const noexcept {
        return ent ? Distance{raw_.pos.Dist2D(ent.GetAbsOrigin())} : Distance{0.0f};
    }

    Distance DistanceTo(Vector pos) const noexcept {
        return Distance{raw_.pos.Dist2D(pos)};
    }

    Duration RemainingTime() const noexcept {
        if (raw_.speed <= detail_pred::Config::kDefaultMinSpeed) return Duration{0.0f};
        CNPC tgt = Target();
        Vector dst = tgt ? tgt.GetAbsOrigin() : raw_.target_pos;
        return Duration{raw_.pos.Dist2D(dst) / raw_.speed};
    }

    float LaunchTime() const noexcept {
        if (!IsValid()) return 0.0f;
        float now = detail_pred::NowGameTime();
        if (raw_.speed > detail_pred::Config::kDefaultMinSpeed && raw_.source.IsValid()) {
            float elapsed = Source().GetAbsOrigin().Dist2D(raw_.pos) / raw_.speed;
            float est = now - elapsed;
            return est > 0.0f ? est : 0.0f;
        }
        return now;
    }

    float ImpactTime() const noexcept {
        if (!IsValid()) return 0.0f;
        return detail_pred::NowGameTime() + RemainingTime().seconds;
    }

    Damage EstimatedDamage() const noexcept {
        if (raw_.is_attack) {
            CNPC src = Source();
            CNPC tgt = Target();
            if (!src) return Damage{0.0f};
            return tgt ? src.EstimatedAttackDamageTo(tgt, true) : src.AttackDamageAvg();
        }
        if (raw_.ability.IsValid() && detail::g_Api) {
            if (raw_.target.IsValid() && detail::g_Api->Traits_CalcEffectiveDamage) {
                float eff = detail::g_Api->Traits_CalcEffectiveDamage(raw_.ability, raw_.target);
                if (eff > 0.0f) return Damage{eff};
            }
            if (detail::g_Api->Traits_ClassifyAbility) {
                TraitDescriptor desc{};
                if (detail::g_Api->Traits_ClassifyAbility(raw_.ability, &desc) && desc.raw_damage > 0.0f) {
                    return Damage{desc.raw_damage};
                }
            }
            if (detail::g_Api->Data_EvalAbilitySpecial) {
                float d = detail::g_Api->Data_EvalAbilitySpecial(
                    raw_.ability, static_cast<Hash32>(SpecialKey::Damage), -1);
                if (d <= 0.0f) {
                    static constexpr Hash32 kAbilityDamageHash = Hash("abilitydamage");
                    d = detail::g_Api->Data_EvalAbilitySpecial(raw_.ability, kAbilityDamageHash, -1);
                }
                if (d > 0.0f) return Damage{d};
            }
        }
        return Damage{0.0f};
    }
};

class LinearProjectile {
    LinearProjectileEventAbi raw_{};

public:
    constexpr LinearProjectile() noexcept = default;
    constexpr LinearProjectile(const LinearProjectileEventAbi& abi) noexcept : raw_(abi) {}
    constexpr LinearProjectile(const LinearProjectileEvent& ev) noexcept
        : raw_{ev.source.Id(), ev.ability.Id(), ev.origin, ev.velocity,
               ev.max_dist, ev.max_speed, ev.fow_radius, ev.handle_id} {}

    constexpr const LinearProjectileEventAbi& Raw() const noexcept { return raw_; }
    constexpr bool IsValid() const noexcept {
        return raw_.handle_id != 0u || raw_.max_dist > 0.0f || raw_.source.IsValid();
    }
    constexpr explicit operator bool() const noexcept { return IsValid(); }
    constexpr bool operator==(const LinearProjectile&) const noexcept = default;

    constexpr uint32_t HandleId() const noexcept { return raw_.handle_id; }
    CNPC               Source() const noexcept { return CNPC(raw_.source); }
    CAbility           Ability() const noexcept { return CAbility(raw_.ability); }
    constexpr Vector   Origin() const noexcept { return raw_.origin; }
    constexpr Vector   Velocity() const noexcept { return raw_.velocity; }
    float              Speed() const noexcept {
        return raw_.max_speed > 0.0f ? raw_.max_speed : raw_.velocity.Length2D();
    }
    constexpr Distance MaxDist() const noexcept { return Distance{raw_.max_dist}; }
    constexpr Distance FoWRadius() const noexcept { return Distance{raw_.fow_radius}; }

    Vector EndPos() const noexcept {
        return raw_.origin.Extend2D(raw_.origin + raw_.velocity, raw_.max_dist);
    }

    bool WillHit(const CNPC& unit, Distance extra_pad = Distance{32.0f}) const noexcept {
        if (!unit || raw_.max_dist <= 0.0f) return false;
        const Vector a = raw_.origin;
        const Vector b = EndPos();
        const float vx = b.x - a.x;
        const float vy = b.y - a.y;
        const float len_sq = vx * vx + vy * vy;

        const Vector p = unit.GetAbsOrigin();
        float t = 0.0f;
        if (len_sq > 1e-5f) {
            t = ((p.x - a.x) * vx + (p.y - a.y) * vy) / len_sq;
            t = detail_pred::ClampF(t, 0.0f, 1.0f);
        }

        const float cx = a.x + vx * t;
        const float cy = a.y + vy * t;
        const float dx = p.x - cx;
        const float dy = p.y - cy;
        float hit_r = raw_.fow_radius + extra_pad.units;
        if (hit_r < 0.0f) hit_r = 0.0f;
        return (dx * dx + dy * dy) <= (hit_r * hit_r);
    }
};

namespace Projectiles {

inline std::span<const TrackingProjectile> Tracking() noexcept {
    static constexpr size_t kCap = 128;
    DOTA_SCRATCH_TLS std::array<TrackingProjectileAbi, kCap> s_raw{};
    DOTA_SCRATCH_TLS std::array<TrackingProjectile, kCap>    s_out{};
    if (!detail::g_Api || !detail::g_Api->Projectiles_GetTracking) return {};
    size_t n = detail::g_Api->Projectiles_GetTracking(s_raw.data(), kCap);
    if (n > kCap) n = kCap;
    for (size_t i = 0; i < n; ++i) s_out[i] = TrackingProjectile(s_raw[i]);
    return {s_out.data(), n};
}

inline std::span<const LinearProjectile> Linear() noexcept {
    static constexpr size_t kCap = 128;
    DOTA_SCRATCH_TLS std::array<LinearProjectileEventAbi, kCap> s_raw{};
    DOTA_SCRATCH_TLS std::array<LinearProjectile, kCap>         s_out{};
    if (!detail::g_Api || !detail::g_Api->Projectiles_GetLinear) return {};
    size_t n = detail::g_Api->Projectiles_GetLinear(s_raw.data(), kCap);
    if (n > kCap) n = kCap;
    for (size_t i = 0; i < n; ++i) s_out[i] = LinearProjectile(s_raw[i]);
    return {s_out.data(), n};
}

inline std::span<const TrackingProjectile> IncomingTo(CEntity target) noexcept {
    static constexpr size_t kCap = 64;
    DOTA_SCRATCH_TLS std::array<TrackingProjectile, kCap> s_in{};
    if (!target) return {};
    size_t count = 0;
    for (const auto& proj : Tracking()) {
        if (proj.Target().Id() == target.Id()) {
            s_in[count++] = proj;
            if (count >= kCap) break;
        }
    }
    return {s_in.data(), count};
}

inline bool HasIncomingDisableOrNuke(CEntity target) noexcept {
    if (!target) return false;
    for (const auto& proj : IncomingTo(target)) {
        if (proj.IsEvaded() || proj.IsAttack()) continue;
        if (!detail_pred::AreHostileOrUnknown(proj.Source(), target)) continue;
        if (detail_pred::IsAbilityDisableOrNuke(proj.Ability().Id()) || proj.EstimatedDamage().value > 0.0f) {
            return true;
        }
    }
    const CNPC unit(target.Id());
    if (unit) {
        for (const auto& lp : Linear()) {
            if (!detail_pred::AreHostileOrUnknown(lp.Source(), target)) continue;
            if (!lp.WillHit(unit)) continue;
            if (detail_pred::IsAbilityDisableOrNuke(lp.Ability().Id())) {
                return true;
            }
        }
    }
    return false;
}

} // namespace Projectiles

struct AttackRecord {
    AttackEventAbi raw_{};

    constexpr AttackRecord() noexcept = default;
    constexpr AttackRecord(const AttackEventAbi& abi) noexcept : raw_(abi) {}

    constexpr const AttackEventAbi& Raw() const noexcept { return raw_; }
    constexpr bool IsValid() const noexcept {
        return raw_.source.IsValid() || raw_.target.IsValid();
    }
    constexpr explicit operator bool() const noexcept { return IsValid(); }
    constexpr bool operator==(const AttackRecord&) const noexcept = default;

    CNPC               Source() const noexcept { return CNPC(raw_.source); }
    CNPC               Target() const noexcept { return CNPC(raw_.target); }
    constexpr float    StartTime() const noexcept { return raw_.start_time; }
    constexpr Duration AttackPoint() const noexcept { return Duration{raw_.attack_point}; }
    constexpr bool     IsRanged() const noexcept { return raw_.is_ranged; }
    constexpr bool     IsCrit() const noexcept { return raw_.is_crit; }

    float ProjectileSpeed() const noexcept {
        if (!raw_.is_ranged) return 0.0f;
        float flight = raw_.impact_time - (raw_.start_time + raw_.attack_point);
        float dist = raw_.source_pos.Dist2D(raw_.target_pos);
        if (dist <= 1.0f && raw_.source.IsValid() && raw_.target.IsValid()) {
            dist = Source().DistanceTo(Target()).units;
        }
        if (flight > 1e-4f && dist > 1.0f) return dist / flight;
        if (raw_.source.IsValid()) return Source().ProjectileSpeed();
        return detail_pred::Config::kDefaultRangedSpeed;
    }

    Damage EstimatedDamage() const noexcept {
        if (raw_.damage > 0.0f) return Damage{raw_.damage};
        CNPC src = Source();
        CNPC tgt = Target();
        if (src && tgt) return src.EstimatedAttackDamageTo(tgt, true);
        return Damage{0.0f};
    }

    float LandingTime() const noexcept {
        if (raw_.impact_time > 0.0f) return raw_.impact_time;
        float t = raw_.start_time + raw_.attack_point;
        if (raw_.is_ranged) {
            float spd = ProjectileSpeed();
            if (spd > detail_pred::Config::kDefaultMinSpeed) {
                float dist = raw_.source_pos.Dist2D(raw_.target_pos);
                if (dist <= 1.0f && raw_.source.IsValid() && raw_.target.IsValid()) {
                    dist = Source().DistanceTo(Target()).units;
                }
                t += dist / spd;
            }
        }
        return t;
    }

    Duration RemainingTime() const noexcept {
        float rem = LandingTime() - detail_pred::NowGameTime();
        return Duration{rem > 0.0f ? rem : 0.0f};
    }
};

namespace AttackTracker {

inline std::span<const AttackRecord> ActiveAttacks() noexcept {
    static constexpr size_t kCap = 128;
    DOTA_SCRATCH_TLS std::array<AttackEventAbi, kCap> s_raw{};
    DOTA_SCRATCH_TLS std::array<AttackRecord, kCap>   s_out{};
    if (!detail::g_Api || !detail::g_Api->Attacks_GetActive) return {};
    size_t n = detail::g_Api->Attacks_GetActive(s_raw.data(), kCap);
    if (n > kCap) n = kCap;
    for (size_t i = 0; i < n; ++i) s_out[i] = AttackRecord(s_raw[i]);
    return {s_out.data(), n};
}

inline std::span<const AttackRecord> IncomingAttacksOn(CEntity target) noexcept {
    static constexpr size_t kCap = 64;
    DOTA_SCRATCH_TLS std::array<AttackRecord, kCap> s_in{};
    if (!target) return {};
    size_t count = 0;
    for (const auto& atk : ActiveAttacks()) {
        if (atk.Target().Id() == target.Id()) {
            s_in[count++] = atk;
            if (count >= kCap) break;
        }
    }
    return {s_in.data(), count};
}

} // namespace AttackTracker

namespace HealthPrediction {

inline Damage IncomingDamage(const CNPC& target, Duration ahead) noexcept {
    if (!target || ahead.seconds <= 0.0f) return Damage{0.0f};
    if (detail::g_Api && detail::g_Api->HealthPred_IncomingDamage) {
        return Damage{detail::g_Api->HealthPred_IncomingDamage(target.Id(), ahead.seconds)};
    }
    float total = 0.0f;
    const float now = detail_pred::NowGameTime();
    for (const auto& proj : Projectiles::IncomingTo(target)) {
        if (proj.IsEvaded()) continue;
        if (proj.RemainingTime() <= ahead) {
            total += proj.EstimatedDamage().value;
        }
    }
    for (const auto& atk : AttackTracker::IncomingAttacksOn(target)) {
        float rem = atk.LandingTime() - now;
        if (rem >= 0.0f && rem <= ahead.seconds) {
            total += atk.EstimatedDamage().value;
        }
    }
    return Damage{total};
}

inline float PredictHP(const CNPC& target, Duration ahead) noexcept {
    if (!target) return 0.0f;
    if (detail::g_Api && detail::g_Api->HealthPred_PredictHP) {
        return detail::g_Api->HealthPred_PredictHP(target.Id(), ahead.seconds);
    }
    float dt = ahead.seconds > 0.0f ? ahead.seconds : 0.0f;
    float hp = static_cast<float>(target.GetHealth()) + target.GetHealthRegen() * dt - IncomingDamage(target, ahead).value;
    return hp > 0.0f ? hp : 0.0f;
}

inline bool CanKillWithAttack(
    const CNPC& attacker,
    const CNPC& target,
    Damage safety_margin = Damage{2.0f}) noexcept {
    if (!attacker || !target || !target.IsAlive() || target.IsDormant() ||
        target.IsInvulnerable() || target.IsAttackImmune()) {
        return false;
    }
    const float eff_dmg = (attacker.EstimatedAttackDamageTo(target, true) - safety_margin).value;
    if (eff_dmg <= 0.0f) return false;
    const float pred_hp = PredictHP(target, attacker.AttackLandingTime(target));
    return pred_hp > 0.0f && pred_hp <= eff_dmg;
}

inline Duration OptimalAttackWaitTime(
    const CNPC& attacker,
    const CNPC& target,
    Damage safety_margin = Damage{2.0f}) noexcept {
    if (!attacker || !target || !target.IsAlive() || target.IsDormant() ||
        target.IsInvulnerable() || target.IsAttackImmune()) {
        return Duration{detail_pred::Config::kNoWindowSentinelSec};
    }

    const float eff_dmg = (attacker.EstimatedAttackDamageTo(target, true) - safety_margin).value;
    if (eff_dmg <= 0.0f) return Duration{detail_pred::Config::kNoWindowSentinelSec};

    const Duration my_land = attacker.AttackLandingTime(target);
    const float hp_at_land = PredictHP(target, my_land);
    if (hp_at_land > 0.0f && hp_at_land <= eff_dmg) {
        return Duration{0.0f};
    }
    if (hp_at_land <= 0.0f) {
        return Duration{detail_pred::Config::kNoWindowSentinelSec};
    }

    std::array<float, 32> hit_times{};
    size_t hit_count = 0;
    const float now = detail_pred::NowGameTime();

    auto push_time = [&](float dt) noexcept {
        if (dt <= 0.0f || dt > detail_pred::Config::kLookaheadWindowSec || hit_count >= hit_times.size()) return;
        hit_times[hit_count++] = dt;
    };
    for (const auto& proj : Projectiles::IncomingTo(target)) {
        if (!proj.IsEvaded()) push_time(proj.RemainingTime().seconds);
    }
    for (const auto& atk : AttackTracker::IncomingAttacksOn(target)) {
        push_time(atk.LandingTime() - now);
    }

    for (size_t i = 1; i < hit_count; ++i) {
        float key = hit_times[i];
        size_t j = i;
        while (j > 0 && hit_times[j - 1] > key) {
            hit_times[j] = hit_times[j - 1];
            --j;
        }
        hit_times[j] = key;
    }

    for (size_t i = 0; i < hit_count; ++i) {
        float check_dt = hit_times[i] + detail_pred::Config::kPostHitEpsilonSec;
        if (check_dt < my_land.seconds) continue;
        float hp_after = PredictHP(target, Duration{check_dt});
        if (hp_after > 0.0f && hp_after <= eff_dmg) {
            float wait = check_dt - my_land.seconds;
            return Duration{wait > 0.0f ? wait : 0.0f};
        }
        if (hp_after <= 0.0f) break;
    }

    return Duration{detail_pred::Config::kNoWindowSentinelSec};
}

inline bool CanLastHitAfterTowerHit(const CNPC& attacker, const CNPC& creep) noexcept {
    if (!attacker || !creep || !creep.IsAlive() || creep.IsDormant() ||
        creep.IsInvulnerable() || creep.IsAttackImmune()) {
        return false;
    }

    static constexpr Hash32 kTowerTargetField = Hash("m_hTowerAttackTarget");
    float tower_dmg = 0.0f;

    for (const auto& proj : Projectiles::IncomingTo(creep)) {
        CNPC src = proj.Source();
        if (proj.IsAttack() && src && src.IsTower()) {
            tower_dmg = proj.EstimatedDamage().value;
            if (tower_dmg <= 0.0f) tower_dmg = src.EstimatedAttackDamageTo(creep, false).value;
            break;
        }
    }

    if (tower_dmg <= 0.0f) {
        for (const auto& atk : AttackTracker::IncomingAttacksOn(creep)) {
            CNPC src = atk.Source();
            if (src && src.IsTower()) {
                tower_dmg = atk.EstimatedDamage().value;
                if (tower_dmg <= 0.0f) tower_dmg = src.EstimatedAttackDamageTo(creep, false).value;
                break;
            }
        }
    }

    if (tower_dmg <= 0.0f && detail::g_Api && detail::g_Api->World_GetTowers) {
        DOTA_SCRATCH_TLS std::array<Handle, 32> s_towers{};
        size_t n = detail::g_Api->World_GetTowers(s_towers.data(), s_towers.size());
        if (n > s_towers.size()) n = s_towers.size();

        CNPC best_tower{};
        float best_dist_sq = 1e18f;
        for (size_t i = 0; i < n; ++i) {
            CNPC tw(s_towers[i]);
            if (!tw || !tw.IsAlive()) continue;
            if (!detail_pred::AreHostileOrUnknown(tw, creep)) continue;
            if (tw.ReadSchemaField<Handle>(kTowerTargetField) == creep.Id()) {
                best_tower = tw;
                break;
            }
            float rng = static_cast<float>(tw.GetAttackRange());
            if (rng <= 0.0f) rng = detail_pred::Config::kDefaultTowerRange;
            float d2 = tw.GetAbsOrigin().DistanceSqr2D(creep.GetAbsOrigin());
            if (d2 <= rng * rng && d2 < best_dist_sq) {
                best_dist_sq = d2;
                best_tower = tw;
            }
        }
        if (best_tower) {
            tower_dmg = best_tower.EstimatedAttackDamageTo(creep, false).value;
        }
    }

    if (tower_dmg <= 0.0f) return false;
    const float hp_after_tower = static_cast<float>(creep.GetHealth()) - tower_dmg;
    const float my_dmg = attacker.EstimatedAttackDamageTo(creep, true).value;
    return hp_after_tower > 0.0f && hp_after_tower <= my_dmg;
}

} // namespace HealthPrediction

namespace Aggro {

inline std::span<const CNPC> UnitsTargeting(const CNPC& unit) noexcept {
    static constexpr size_t kCap = 64;
    DOTA_SCRATCH_TLS std::array<CNPC, kCap> s_attackers{};
    if (!unit) return {};

    size_t count = 0;
    auto push_unique = [&](const CNPC& src) noexcept {
        if (!src || count >= kCap) return;
        for (size_t i = 0; i < count; ++i) {
            if (s_attackers[i].Id() == src.Id()) return;
        }
        s_attackers[count++] = src;
    };

    for (const auto& atk : AttackTracker::ActiveAttacks()) {
        if (atk.Target().Id() == unit.Id()) {
            push_unique(atk.Source());
        }
    }
    for (const auto& proj : Projectiles::IncomingTo(unit)) {
        if (proj.IsAttack() && !proj.IsEvaded()) {
            push_unique(proj.Source());
        }
    }
    if (detail::g_Api && detail::g_Api->World_GetTowers) {
        static constexpr Hash32 kTowerTargetField = Hash("m_hTowerAttackTarget");
        DOTA_SCRATCH_TLS std::array<Handle, 32> s_towers{};
        size_t n = detail::g_Api->World_GetTowers(s_towers.data(), s_towers.size());
        if (n > s_towers.size()) n = s_towers.size();
        for (size_t i = 0; i < n; ++i) {
            CNPC tw(s_towers[i]);
            if (tw && tw.IsAlive() && tw.ReadSchemaField<Handle>(kTowerTargetField) == unit.Id()) {
                push_unique(tw);
            }
        }
    }
    return {s_attackers.data(), count};
}

inline bool IsTargetedByTower(const CNPC& unit) noexcept {
    if (!unit) return false;
    for (const auto& src : UnitsTargeting(unit)) {
        if (src.IsTower()) return true;
    }
    return false;
}

inline bool TriggerCreepAggro(const CNPC& me, const CNPC& enemy_hero) noexcept {
    if (!me || !enemy_hero || !me.IsAlive()) return false;
    if (!detail_pred::AreHostileOrUnknown(me, enemy_hero)) return false;
    if (!detail::g_Api || !detail::g_Api->Order_Submit) return false;

    OrderEvent ev{};
    ev.order        = Enum::UnitOrder::AttackTarget;
    ev.issuer       = me.Id();
    ev.target_unit  = enemy_hero.Id();
    ev.target_pos   = enemy_hero.GetAbsOrigin();
    ev.execute_fast = true;
    detail::g_Api->Order_Submit(
        ev, static_cast<int32_t>(Enum::OrderPriority::StandardCast), detail::kDefaultOrderTtlMs);
    return true;
}

inline bool DropTowerAggro(const CNPC& me, const CNPC& allied_unit) noexcept {
    if (!me || !allied_unit || !me.IsAlive() || !allied_unit.IsAlive()) return false;
    if (allied_unit.Id() == me.Id() || !detail_pred::AreAlliedOrUnknown(me, allied_unit)) return false;
    if (!detail::g_Api || !detail::g_Api->Order_Submit) return false;

    OrderEvent ev{};
    ev.order        = Enum::UnitOrder::AttackTarget;
    ev.issuer       = me.Id();
    ev.target_unit  = allied_unit.Id();
    ev.target_pos   = allied_unit.GetAbsOrigin();
    ev.execute_fast = true;
    detail::g_Api->Order_Submit(
        ev, static_cast<int32_t>(Enum::OrderPriority::EscapeMove), detail::kDefaultOrderTtlMs);
    return true;
}

inline bool DropCreepAggro(const CNPC& me, const CNPC& allied_creep) noexcept {
    return DropTowerAggro(me, allied_creep);
}

} // namespace Aggro

} // namespace dota
