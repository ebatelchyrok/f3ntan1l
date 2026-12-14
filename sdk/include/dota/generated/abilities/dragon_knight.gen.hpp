#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'dragon_knight' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class DragonKnightBreatheFire : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::DragonKnightBreatheFire;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    WorldPos StartPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPos); } // m_vStartPos
    float StartTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStartTime); } // m_fStartTime
    float TotalTime() const noexcept { return ReadField<float>(schema::FieldId::m_fTotalTime); } // m_fTotalTime
    Distance EndRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EndRadius, lvl); }
    Distance StartRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StartRadius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float Reduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Reduction, lvl); }
    float DragonFormBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DragonFormBonusPct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EndRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DragonKnightBreatheFire) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(DragonKnightBreatheFire), "DragonKnightBreatheFire must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class DragonKnightDragonBlood : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DragonKnightDragonBlood;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float HealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    float Armor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Armor, lvl); }
    float RegenAndArmorMultiplierDuringDragonForm(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RegenAndArmorMultiplierDuringDragonForm, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DragonKnightDragonBlood) == sizeof(CAbilityBase) && __is_trivially_copyable(DragonKnightDragonBlood), "DragonKnightDragonBlood must stay a CAbilityBase-sized trivially copyable wrapper");
class DragonKnightDragonTail : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::DragonKnightDragonTail;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Distance Aoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Aoe, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float DamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    Distance DragonCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DragonCastRange, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DragonKnightDragonTail) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(DragonKnightDragonTail), "DragonKnightDragonTail must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class DragonKnightElderDragonForm : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::DragonKnightElderDragonForm;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    bool GainedScepterLevels() const noexcept { return ReadField<bool>(schema::FieldId::m_bGainedScepterLevels); } // m_bGainedScepterLevels
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    Distance BonusAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAttackRange, lvl); }
    Distance BonusAbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAbilityCastRange, lvl); }
    Damage BonusAttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusAttackDamage, lvl); }
    float ModelScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScale, lvl); }
    Duration CorrosiveDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CorrosiveDuration, lvl); }
    float CorrosiveDamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CorrosiveDamagePerSecond, lvl); }
    float RangedSplashDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RangedSplashDamagePct, lvl); }
    Distance RangedSplashRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RangedSplashRadius, lvl); }
    float HealthBarOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthBarOffset, lvl); }
    float MagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistance, lvl); }
    float FlyingMovement(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FlyingMovement, lvl); }
    Duration FrostDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FrostDuration, lvl); }
    float FrostBonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FrostBonusMovementSpeed, lvl); }
    float FrostBonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FrostBonusAttackSpeed, lvl); }
    float FrostHealingReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FrostHealingReduction, lvl); }
    float ScepterBonusLevels(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterBonusLevels, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthBarOffset, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RangedSplashRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DragonKnightElderDragonForm) == sizeof(CNoTargetAbility) && __is_trivially_copyable(DragonKnightElderDragonForm), "DragonKnightElderDragonForm must stay a CNoTargetAbility-sized trivially copyable wrapper");
class DragonKnightFireball : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::DragonKnightFireball;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration BurnInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnInterval, lvl); }
    Duration LingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DragonKnightFireball) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(DragonKnightFireball), "DragonKnightFireball must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class DragonKnightFrostBreath : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DragonKnightFrostBreath;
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
static_assert(sizeof(DragonKnightFrostBreath) == sizeof(CAbilityBase) && __is_trivially_copyable(DragonKnightFrostBreath), "DragonKnightFrostBreath must stay a CAbilityBase-sized trivially copyable wrapper");
class DragonKnightInheritedVigor : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DragonKnightInheritedVigor;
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
static_assert(sizeof(DragonKnightInheritedVigor) == sizeof(CAbilityBase) && __is_trivially_copyable(DragonKnightInheritedVigor), "DragonKnightInheritedVigor must stay a CAbilityBase-sized trivially copyable wrapper");
class DragonKnightWyrmsWrath : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DragonKnightWyrmsWrath;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage MagicDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MagicDamage, lvl); }
    Distance BonusAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAoe, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicDamage, lvl); }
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
static_assert(sizeof(DragonKnightWyrmsWrath) == sizeof(CAbilityBase) && __is_trivially_copyable(DragonKnightWyrmsWrath), "DragonKnightWyrmsWrath must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
