#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'tiny' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class TinyAvalanche : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::TinyAvalanche;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos TargetLoc() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTargetLoc); } // m_vTargetLoc
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage AvalancheDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AvalancheDamage, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    Duration TotalDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TotalDuration, lvl); }
    float TickCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickCount, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AvalancheDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TotalDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TinyAvalanche) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(TinyAvalanche), "TinyAvalanche must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class TinyCraggyExterior : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TinyCraggyExterior;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float MaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStacks, lvl); }
    float DamageReductionPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReductionPerStack, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TinyCraggyExterior) == sizeof(CAbilityBase) && __is_trivially_copyable(TinyCraggyExterior), "TinyCraggyExterior must stay a CAbilityBase-sized trivially copyable wrapper");
class TinyGrow : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TinyGrow;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float AttackSpeedReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedReduction, lvl); }
    Damage TossBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TossBonusDamage, lvl); }
    float MoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeed, lvl); }
    float LandMovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LandMovementSlow, lvl); }
    float LandAttackSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LandAttackSlow, lvl); }
    Duration LandDebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LandDebuffDuration, lvl); }
    float LandRadiusTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LandRadiusTooltip, lvl); }
    float LandTossDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LandTossDamageTooltip, lvl); }
    float LandTreeDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LandTreeDamageTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LandRadiusTooltip, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LandDebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LandMovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TinyGrow) == sizeof(CAbilityBase) && __is_trivially_copyable(TinyGrow), "TinyGrow must stay a CAbilityBase-sized trivially copyable wrapper");
class TinyInsurmountable : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TinyInsurmountable;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float StrToSlowResistPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrToSlowResistPct, lvl); }
    float StrToStatusResistPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrToStatusResistPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrToSlowResistPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TinyInsurmountable) == sizeof(CAbilityBase) && __is_trivially_copyable(TinyInsurmountable), "TinyInsurmountable must stay a CAbilityBase-sized trivially copyable wrapper");
class TinyRocksteady : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TinyRocksteady;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MaxAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxAttackSpeed, lvl); }
    float AttackSpeedToDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedToDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedToDamage, lvl); }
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
static_assert(sizeof(TinyRocksteady) == sizeof(CAbilityBase) && __is_trivially_copyable(TinyRocksteady), "TinyRocksteady must stay a CAbilityBase-sized trivially copyable wrapper");
class TinyToss : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::TinyToss;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage TossDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TossDamage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance GrabRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::GrabRadius, lvl); }
    float TossLandDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TossLandDamagePct, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TossDamage, lvl); }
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
static_assert(sizeof(TinyToss) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(TinyToss), "TinyToss must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class TinyTossTree : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::TinyTossTree;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    Distance SplashRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRadius, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TinyTossTree) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(TinyTossTree), "TinyTossTree must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class TinyTreeChannel : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::TinyTreeChannel;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    Distance SplashRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRadius, lvl); }
    Distance TreeGrabRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TreeGrabRadius, lvl); }
    Duration Interval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Interval, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TinyTreeChannel) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(TinyTreeChannel), "TinyTreeChannel must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class TinyTreeGrab : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::TinyTreeGrab;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle StolenTree() const noexcept { return ReadField<Handle>(schema::FieldId::m_hStolenTree); } // m_hStolenTree
    Distance SplashWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashWidth, lvl); }
    float AttackCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackCount, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Damage BonusDamageBuildings(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamageBuildings, lvl); }
    Distance AttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRange, lvl); }
    Distance SplashRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRange, lvl); }
    float SplashPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SplashPct, lvl); }
    float BatIncrease(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BatIncrease, lvl); }
    float SpeedReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedReduction, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(TinyTreeGrab) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(TinyTreeGrab), "TinyTreeGrab must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
