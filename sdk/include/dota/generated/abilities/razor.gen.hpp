#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'razor' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class RazorDynamo : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::RazorDynamo;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float SpellAmpDamageDivisor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmpDamageDivisor, lvl); }
    float SpellAmpMult(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmpMult, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmpDamageDivisor, lvl); }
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
static_assert(sizeof(RazorDynamo) == sizeof(CAbilityBase) && __is_trivially_copyable(RazorDynamo), "RazorDynamo must stay a CAbilityBase-sized trivially copyable wrapper");
class RazorEyeOfTheStorm : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::RazorEyeOfTheStorm;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StrikeInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StrikeInterval, lvl); }
    float ArmorReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorReduction, lvl); }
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
static_assert(sizeof(RazorEyeOfTheStorm) == sizeof(CNoTargetAbility) && __is_trivially_copyable(RazorEyeOfTheStorm), "RazorEyeOfTheStorm must stay a CNoTargetAbility-sized trivially copyable wrapper");
class RazorPlasmaField : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::RazorPlasmaField;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageMax(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageMax, lvl); }
    Damage DamageMin(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageMin, lvl); }
    float TotalAbilityTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotalAbilityTime, lvl); }
    float SlowMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMin, lvl); }
    float SlowMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMax, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration SecondRingDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SecondRingDelay, lvl); }
    float SecondRingReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SecondRingReduction, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageMax, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMin, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RazorPlasmaField) == sizeof(CNoTargetAbility) && __is_trivially_copyable(RazorPlasmaField), "RazorPlasmaField must stay a CNoTargetAbility-sized trivially copyable wrapper");
class RazorStaticLink : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::RazorStaticLink;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    int32_t LinkIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iLinkIndex); } // m_iLinkIndex
    bool IsAltCastState() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsAltCastState); } // m_bIsAltCastState
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance DrainLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DrainLength, lvl); }
    Duration DrainDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DrainDuration, lvl); }
    float DrainRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DrainRate, lvl); }
    Distance DrainRangeBuffer(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DrainRangeBuffer, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    float AttackSpeedFactor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedFactor, lvl); }
    float MoveSpeedFactor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeedFactor, lvl); }
    float PullSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PullSpeed, lvl); }
    Distance MinPullRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinPullRange, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DrainDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RazorStaticLink) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(RazorStaticLink), "RazorStaticLink must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class RazorStormSurge : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::RazorStormSurge;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float StrikePctChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikePctChance, lvl); }
    float StrikeTargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeTargetCount, lvl); }
    Damage StrikeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::StrikeDamage, lvl); }
    float StrikeMoveSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeMoveSlowPct, lvl); }
    Duration StrikeSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StrikeSlowDuration, lvl); }
    Distance StrikeSearchRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StrikeSearchRadius, lvl); }
    float StrikeInternalCd(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeInternalCd, lvl); }
    float StrikeCdReductionDuringStorm(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeCdReductionDuringStorm, lvl); }
    float HitTargetsInsideEyeOfTheStorm(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HitTargetsInsideEyeOfTheStorm, lvl); }
    float EyeOfTheStormChanceMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EyeOfTheStormChanceMultiplier, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StrikeSearchRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StrikeSlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeMoveSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::HitTargetsInsideEyeOfTheStorm, lvl); }
};
static_assert(sizeof(RazorStormSurge) == sizeof(CAbilityBase) && __is_trivially_copyable(RazorStormSurge), "RazorStormSurge must stay a CAbilityBase-sized trivially copyable wrapper");
class RazorUnstableCurrent : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::RazorUnstableCurrent;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MovespeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedPct, lvl); }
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
static_assert(sizeof(RazorUnstableCurrent) == sizeof(CAbilityBase) && __is_trivially_copyable(RazorUnstableCurrent), "RazorUnstableCurrent must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
