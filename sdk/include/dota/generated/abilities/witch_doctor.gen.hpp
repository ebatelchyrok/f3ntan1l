#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'witch_doctor' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class WitchDoctorDeathWard : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::WitchDoctorDeathWard;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Handle Ward() const noexcept { return ReadField<Handle>(schema::FieldId::m_hWard); } // m_hWard
    int32_t Field_IDamage() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iDamage); } // m_iDamage
    int32_t BounceRadius() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iBounceRadius); } // m_iBounceRadius
    int32_t ProjectileSpeed() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iProjectileSpeed); } // m_iProjectileSpeed
    float WardExpireTime() const noexcept { return ReadField<float>(schema::FieldId::m_fWardExpireTime); } // m_fWardExpireTime
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float AttackRangeTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackRangeTooltip, lvl); }
    Distance BonusAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAttackRange, lvl); }
    Distance BounceRadiusValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BounceRadius, lvl); }
    [[deprecated("Use BounceRadiusValue()")]] Distance Special_BounceRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BounceRadius, lvl); }
    float ScepterLifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterLifesteal, lvl); }
    float BonusAccuracy(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAccuracy, lvl); }
    float InitialTargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InitialTargetCount, lvl); }
    float SecondaryAttackDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SecondaryAttackDamagePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BounceRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterLifesteal, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WitchDoctorDeathWard) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(WitchDoctorDeathWard), "WitchDoctorDeathWard must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class WitchDoctorGrisGris : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::WitchDoctorGrisGris;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DeathGoldLostReductionPctTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DeathGoldLostReductionPctTooltip, lvl); }
    Duration GoldTickIntervalTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::GoldTickIntervalTooltip, lvl); }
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
static_assert(sizeof(WitchDoctorGrisGris) == sizeof(CAbilityBase) && __is_trivially_copyable(WitchDoctorGrisGris), "WitchDoctorGrisGris must stay a CAbilityBase-sized trivially copyable wrapper");
class WitchDoctorInnateMaledictHealReduction : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::WitchDoctorInnateMaledictHealReduction;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float HealthRestorationReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRestorationReduction, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRestorationReduction, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WitchDoctorInnateMaledictHealReduction) == sizeof(CAbilityBase) && __is_trivially_copyable(WitchDoctorInnateMaledictHealReduction), "WitchDoctorInnateMaledictHealReduction must stay a CAbilityBase-sized trivially copyable wrapper");
class WitchDoctorMaledict : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::WitchDoctorMaledict;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusDamageThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamageThreshold, lvl); }
    float Ticks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Ticks, lvl); }
    Duration AbilityDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    float SpreadPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpreadPct, lvl); }
    Distance SpreadRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SpreadRadius, lvl); }
    float SpreadSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpreadSpeed, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WitchDoctorMaledict) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(WitchDoctorMaledict), "WitchDoctorMaledict must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class WitchDoctorParalyzingCask : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::WitchDoctorParalyzingCask;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    int32_t Bounces() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iBounces); } // m_iBounces
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Damage BaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration HeroDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HeroDuration, lvl); }
    Duration CreepDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CreepDuration, lvl); }
    Distance BounceRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BounceRange, lvl); }
    float BouncesValue(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Bounces, lvl); }
    [[deprecated("Use BouncesValue()")]] float Special_Bounces(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Bounces, lvl); }
    Duration BounceDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BounceDelay, lvl); }
    Damage BounceBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BounceBonusDamage, lvl); }
    float CreepDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepDamagePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HeroDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WitchDoctorParalyzingCask) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(WitchDoctorParalyzingCask), "WitchDoctorParalyzingCask must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class WitchDoctorVoodooRestoration : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::WitchDoctorVoodooRestoration;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = true;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
    Health Heal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Heal, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float ManaPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaPerSecond, lvl); }
    float TooltipManaPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipManaPerSecond, lvl); }
    Duration HealInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HealInterval, lvl); }
    bool DoesHealAllAllies(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::DoesHealAllAllies, lvl); }
    bool DoesDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::DoesDamage, lvl); }
    float SelfOnlyHealPercentage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfOnlyHealPercentage, lvl); }
    float BonusHealPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealPercent, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DoesDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Heal, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WitchDoctorVoodooRestoration) == sizeof(CToggleAbility) && __is_trivially_copyable(WitchDoctorVoodooRestoration), "WitchDoctorVoodooRestoration must stay a CToggleAbility-sized trivially copyable wrapper");
class WitchDoctorVoodooSwitcheroo : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::WitchDoctorVoodooSwitcheroo;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float AttackSpeedReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedReduction, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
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
static_assert(sizeof(WitchDoctorVoodooSwitcheroo) == sizeof(CNoTargetAbility) && __is_trivially_copyable(WitchDoctorVoodooSwitcheroo), "WitchDoctorVoodooSwitcheroo must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
