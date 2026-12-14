#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'gyrocopter' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class GyrocopterCallDown : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::GyrocopterCallDown;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos Endpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndpoint); } // m_vEndpoint
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Distance TrackingStrikeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TrackingStrikeRadius, lvl); }
    Duration MissileDelayTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MissileDelayTooltip, lvl); }
    Duration StrikeDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StrikeDelay, lvl); }
    float TotalStrikes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotalStrikes, lvl); }
    float StrikeSeparation(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeSeparation, lvl); }
    Duration TrackingStrikeDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TrackingStrikeDelay, lvl); }
    Damage TrackingMissileDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TrackingMissileDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GyrocopterCallDown) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(GyrocopterCallDown), "GyrocopterCallDown must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class GyrocopterChopShop : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::GyrocopterChopShop;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GyrocopterChopShop) == sizeof(CAbilityBase) && __is_trivially_copyable(GyrocopterChopShop), "GyrocopterChopShop must stay a CAbilityBase-sized trivially copyable wrapper");
class GyrocopterFlakCannon : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::GyrocopterFlakCannon;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float MaxAttacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxAttacks, lvl); }
    float AttackEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackEffectiveness, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusNightVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusNightVision, lvl); }
    float AdditionalTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AdditionalTargets, lvl); }
    float ProcAttackModifiers(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcAttackModifiers, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::AdditionalTargets, lvl); }
};
static_assert(sizeof(GyrocopterFlakCannon) == sizeof(CNoTargetAbility) && __is_trivially_copyable(GyrocopterFlakCannon), "GyrocopterFlakCannon must stay a CNoTargetAbility-sized trivially copyable wrapper");
class GyrocopterHomingMissile : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GyrocopterHomingMissile;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle SourceAbility() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceAbility); } // m_hSourceAbility
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Damage HitDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::HitDamage, lvl); }
    float HitsToKillTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HitsToKillTooltip, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float AttackSpeedBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedBonusPct, lvl); }
    Distance MaxDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxDistance, lvl); }
    float PreFlightTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PreFlightTime, lvl); }
    float HitsToKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HitsToKill, lvl); }
    float Acceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Acceleration, lvl); }
    float EnemyVisionTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnemyVisionTime, lvl); }
    Duration ShardDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardDelay, lvl); }
    Distance ShardRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HitDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GyrocopterHomingMissile) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(GyrocopterHomingMissile), "GyrocopterHomingMissile must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class GyrocopterLockOn : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GyrocopterLockOn;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GyrocopterLockOn) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(GyrocopterLockOn), "GyrocopterLockOn must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class GyrocopterRocketBarrage : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::GyrocopterRocketBarrage;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float RocketsPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RocketsPerSecond, lvl); }
    Duration RocketInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RocketInterval, lvl); }
    Duration BarrageDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BarrageDuration, lvl); }
    Damage RocketDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::RocketDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RocketDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BarrageDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GyrocopterRocketBarrage) == sizeof(CNoTargetAbility) && __is_trivially_copyable(GyrocopterRocketBarrage), "GyrocopterRocketBarrage must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
