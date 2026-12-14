#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'primal_beast' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class PrimalBeastColossal : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PrimalBeastColossal;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float HpPerThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpPerThreshold, lvl); }
    float BaseSlowResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseSlowResist, lvl); }
    Distance BaseAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BaseAoe, lvl); }
    float SlowResistancePerThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistancePerThreshold, lvl); }
    float AoePerThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AoePerThreshold, lvl); }
    float CurrentSlowResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurrentSlowResistance, lvl); }
    Distance CurrentAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CurrentAoe, lvl); }
    float TrampleBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TrampleBonus, lvl); }
    float ModelScalePerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScalePerStack, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseSlowResist, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PrimalBeastColossal) == sizeof(CAbilityBase) && __is_trivially_copyable(PrimalBeastColossal), "PrimalBeastColossal must stay a CAbilityBase-sized trivially copyable wrapper");
class PrimalBeastInnateSlowResistancePerTime : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PrimalBeastInnateSlowResistancePerTime;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float SlowResistancePerUpgrade(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistancePerUpgrade, lvl); }
    float UpgradeRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UpgradeRate, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistancePerUpgrade, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PrimalBeastInnateSlowResistancePerTime) == sizeof(CAbilityBase) && __is_trivially_copyable(PrimalBeastInnateSlowResistancePerTime), "PrimalBeastInnateSlowResistancePerTime must stay a CAbilityBase-sized trivially copyable wrapper");
class PrimalBeastInnateStatusResistancePerTime : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PrimalBeastInnateStatusResistancePerTime;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float StatusResistancePerUpgrade(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResistancePerUpgrade, lvl); }
    float UpgradeRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UpgradeRate, lvl); }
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
static_assert(sizeof(PrimalBeastInnateStatusResistancePerTime) == sizeof(CAbilityBase) && __is_trivially_copyable(PrimalBeastInnateStatusResistancePerTime), "PrimalBeastInnateStatusResistancePerTime must stay a CAbilityBase-sized trivially copyable wrapper");
class PrimalBeastOnslaught : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::PrimalBeastOnslaught;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos StartPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPos); } // m_vStartPos
    int32_t ProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nProjectileID); } // m_nProjectileID
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance MaxDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxDistance, lvl); }
    float ChargeSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChargeSpeed, lvl); }
    Damage KnockbackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::KnockbackDamage, lvl); }
    Distance KnockbackRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackRadius, lvl); }
    float ChargeupTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChargeupTime, lvl); }
    Distance KnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistance, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    float MaxChargeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxChargeTime, lvl); }
    float TurnRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRate, lvl); }
    float BasePower(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BasePower, lvl); }
    float MovementTurnRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementTurnRate, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KnockbackDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PrimalBeastOnslaught) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(PrimalBeastOnslaught), "PrimalBeastOnslaught must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class PrimalBeastOnslaughtRelease : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PrimalBeastOnslaughtRelease;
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
static_assert(sizeof(PrimalBeastOnslaughtRelease) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PrimalBeastOnslaughtRelease), "PrimalBeastOnslaughtRelease must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PrimalBeastPulverize : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::PrimalBeastPulverize;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration ChannelTimeValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChannelTime, lvl); }
    [[deprecated("Use ChannelTimeValue()")]] Duration Special_ChannelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChannelTime, lvl); }
    Distance SplashRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRadius, lvl); }
    Duration Interval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Interval, lvl); }
    float Ministun(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Ministun, lvl); }
    Distance CastRangeValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    [[deprecated("Use CastRangeValue()")]] Distance Special_CastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    float AnimationRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AnimationRate, lvl); }
    float PierceImmunity(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PierceImmunity, lvl); }
    float BonusDamagePerHit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePerHit, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(PrimalBeastPulverize) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(PrimalBeastPulverize), "PrimalBeastPulverize must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class PrimalBeastRockThrow : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::PrimalBeastRockThrow;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t FXPreview() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXPreview); } // m_nFXPreview
    Damage BaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseDamage, lvl); }
    Distance ImpactRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Distance FragmentImpactRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FragmentImpactRadius, lvl); }
    Distance MinRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinRange, lvl); }
    Duration MinTravelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinTravelTime, lvl); }
    Duration MaxTravelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxTravelTime, lvl); }
    float DamageStrPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageStrPct, lvl); }
    Duration BounceTravelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BounceTravelTime, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Distance FragmentImpactDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FragmentImpactDistance, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PrimalBeastRockThrow) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(PrimalBeastRockThrow), "PrimalBeastRockThrow must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class PrimalBeastTrample : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PrimalBeastTrample;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance EffectRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EffectRadius, lvl); }
    Distance StepDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StepDistance, lvl); }
    Damage BaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseDamage, lvl); }
    Damage AttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AttackDamage, lvl); }
    float BonusMagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMagicResistance, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float Unslowable(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Unslowable, lvl); }
    float ProcAttackModifiers(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcAttackModifiers, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EffectRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Unslowable, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PrimalBeastTrample) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PrimalBeastTrample), "PrimalBeastTrample must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PrimalBeastUproar : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PrimalBeastUproar;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    int32_t UproarStatus() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iUproarStatus); } // m_iUproarStatus
    bool UpdateIcons() const noexcept { return ReadField<bool>(schema::FieldId::m_bUpdateIcons); } // m_bUpdateIcons
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float BonusDamagePerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePerStack, lvl); }
    float StackLimit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackLimit, lvl); }
    Damage DamageLimit(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageLimit, lvl); }
    Duration StackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    float MoveSlowPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlowPerStack, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Damage DamageMin(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageMin, lvl); }
    Damage DamageMax(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageMax, lvl); }
    float RoaredBonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RoaredBonusAttackSpeed, lvl); }
    float RoaredBonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RoaredBonusArmor, lvl); }
    Duration RoarDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RoarDuration, lvl); }
    float ShouldDispell(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShouldDispell, lvl); }
    float ProjectilesPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProjectilesPerStack, lvl); }
    Distance ProjectileDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileDistance, lvl); }
    Distance ProjectileWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileWidth, lvl); }
    Damage ProjectileDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ProjectileDamage, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float SplinterAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SplinterAngle, lvl); }
    float MaxSplitAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSplitAmount, lvl); }
    Duration SplitDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SplitDelay, lvl); }
    Duration ProjectileBreakDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ProjectileBreakDuration, lvl); }
    float ProjectileWaves(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProjectileWaves, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePerStack, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlowPerStack, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PrimalBeastUproar) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PrimalBeastUproar), "PrimalBeastUproar must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
