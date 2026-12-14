#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'crystal_maiden' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class CrystalMaidenBlueheartFloe : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::CrystalMaidenBlueheartFloe;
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
static_assert(sizeof(CrystalMaidenBlueheartFloe) == sizeof(CAbilityBase) && __is_trivially_copyable(CrystalMaidenBlueheartFloe), "CrystalMaidenBlueheartFloe must stay a CAbilityBase-sized trivially copyable wrapper");
class CrystalMaidenBrillianceAura : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::CrystalMaidenBrillianceAura;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BaseManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseManaRegen, lvl); }
    float ProximityManaRegenTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProximityManaRegenTooltip, lvl); }
    float ManaRegenAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegenAmp, lvl); }
    float ProximityBonusFactor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProximityBonusFactor, lvl); }
    Distance ProximityBonusRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProximityBonusRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProximityBonusRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(CrystalMaidenBrillianceAura) == sizeof(CAbilityBase) && __is_trivially_copyable(CrystalMaidenBrillianceAura), "CrystalMaidenBrillianceAura must stay a CAbilityBase-sized trivially copyable wrapper");
class CrystalMaidenCrystalClone : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::CrystalMaidenCrystalClone;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance HopDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HopDistance, lvl); }
    Duration HopDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HopDuration, lvl); }
    Duration CloneDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CloneDuration, lvl); }
    Distance FrostbiteRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FrostbiteRadius, lvl); }
    Duration AnimDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AnimDelay, lvl); }
    float CloneHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CloneHealth, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CloneHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FrostbiteRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HopDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(CrystalMaidenCrystalClone) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(CrystalMaidenCrystalClone), "CrystalMaidenCrystalClone must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class CrystalMaidenCrystalNova : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::CrystalMaidenCrystalNova;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage NovaDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::NovaDamage, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration AbilityCastPoint(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCastPoint, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float MovespeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    float AttackspeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackspeedSlow_2, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    float PhysicalBarrierAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PhysicalBarrierAmount, lvl); }
    float PhysicalBarrierSelfAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PhysicalBarrierSelfAmount, lvl); }
    Duration PhysicalBarrierDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PhysicalBarrierDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NovaDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(CrystalMaidenCrystalNova) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(CrystalMaidenCrystalNova), "CrystalMaidenCrystalNova must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class CrystalMaidenFreezingField : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::CrystalMaidenFreezingField;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance ExplosionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ExplosionRadius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration AbilityChannelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChannelTime, lvl); }
    Duration AbilityCastPoint(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCastPoint, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration AbilityDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    Duration ExplosionIntervalTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ExplosionIntervalTooltip, lvl); }
    float NumExplosions(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NumExplosions, lvl); }
    float MovespeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    float AttackSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSlow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Distance ExplosionMinDist(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ExplosionMinDist, lvl); }
    Distance ExplosionMaxDist(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ExplosionMaxDist, lvl); }
    Duration FrostbiteDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FrostbiteDelay, lvl); }
    float ShardBonusExplosion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardBonusExplosion, lvl); }
    float ShardSelfMovementSpeedSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardSelfMovementSpeedSlowPct, lvl); }
    bool CanMove(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::CanMove, lvl); }
    Distance SelfCastRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SelfCastRangeBonus, lvl); }
    Distance AoeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AoeBonus, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(CrystalMaidenFreezingField) == sizeof(CNoTargetAbility) && __is_trivially_copyable(CrystalMaidenFreezingField), "CrystalMaidenFreezingField must stay a CNoTargetAbility-sized trivially copyable wrapper");
class CrystalMaidenFreezingFieldStop : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::CrystalMaidenFreezingFieldStop;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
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
static_assert(sizeof(CrystalMaidenFreezingFieldStop) == sizeof(CNoTargetAbility) && __is_trivially_copyable(CrystalMaidenFreezingFieldStop), "CrystalMaidenFreezingFieldStop must stay a CNoTargetAbility-sized trivially copyable wrapper");
class CrystalMaidenFrostbite : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::CrystalMaidenFrostbite;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration AbilityCastPoint(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCastPoint, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float CreepMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepMultiplier, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(CrystalMaidenFrostbite) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(CrystalMaidenFrostbite), "CrystalMaidenFrostbite must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class CrystalMaidenLetItGo : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::CrystalMaidenLetItGo;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration AbilityCastPoint(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCastPoint, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance PathRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PathRadius, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PathRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(CrystalMaidenLetItGo) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(CrystalMaidenLetItGo), "CrystalMaidenLetItGo must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
