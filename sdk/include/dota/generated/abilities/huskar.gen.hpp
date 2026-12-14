#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'huskar' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class HuskarBerserkersBlood : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::HuskarBerserkersBlood;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t HealthCost() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nHealthCost); } // m_nHealthCost
    int32_t DebuffCount() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nDebuffCount); } // m_nDebuffCount
    float MaximumAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaximumAttackSpeed, lvl); }
    float MaximumHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaximumHealthRegen, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float AuraEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraEffectiveness, lvl); }
    float MaximumMagicResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaximumMagicResist, lvl); }
    float HpThresholdMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpThresholdMax, lvl); }
    float Activatable(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Activatable, lvl); }
    float ActivationHealthcostPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActivationHealthcostPct, lvl); }
    Duration ActivationCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActivationCooldown, lvl); }
    Duration ActivationDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SparkActivationDelay, lvl); }
    float ActivationHealPctPerDebuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActivationHealPctPerDebuff, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaximumHealthRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HuskarBerserkersBlood) == sizeof(CAbilityBase) && __is_trivially_copyable(HuskarBerserkersBlood), "HuskarBerserkersBlood must stay a CAbilityBase-sized trivially copyable wrapper");
class HuskarBloodMagic : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::HuskarBloodMagic;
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
static_assert(sizeof(HuskarBloodMagic) == sizeof(CAbilityBase) && __is_trivially_copyable(HuskarBloodMagic), "HuskarBloodMagic must stay a CAbilityBase-sized trivially copyable wrapper");
class HuskarBurningSpear : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::HuskarBurningSpear;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    Health MaxHealthCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::MaxHealthCost, lvl); }
    Damage BurnDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BurnDamage, lvl); }
    float BurnDamageMaxPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnDamageMaxPct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealthCost, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HuskarBurningSpear) == sizeof(CAutoCastAbility) && __is_trivially_copyable(HuskarBurningSpear), "HuskarBurningSpear must stay a CAutoCastAbility-sized trivially copyable wrapper");
class HuskarInnerFire : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::HuskarInnerFire;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Health HealthCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealthCost, lvl); }
    Duration DisarmDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DisarmDuration, lvl); }
    Distance KnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistance, lvl); }
    Distance MinKnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinKnockbackDistance, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Duration MinKnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinKnockbackDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float MovementSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowPct, lvl); }
    float HeroDamageHealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HeroDamageHealPct, lvl); }
    float CreepDamageHealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepDamageHealPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthCost, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DisarmDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HuskarInnerFire) == sizeof(CNoTargetAbility) && __is_trivially_copyable(HuskarInnerFire), "HuskarInnerFire must stay a CNoTargetAbility-sized trivially copyable wrapper");
class HuskarInnerVitality : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::HuskarInnerVitality;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Health Heal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Heal, lvl); }
    float AttribBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttribBonus, lvl); }
    float HurtAttribBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HurtAttribBonus, lvl); }
    float HurtPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HurtPercent, lvl); }
    float TooltipAttribBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipAttribBonus, lvl); }
    float TooltipHurtAttribBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipHurtAttribBonus, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Heal, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HuskarInnerVitality) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(HuskarInnerVitality), "HuskarInnerVitality must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class HuskarLifeBreak : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::HuskarLifeBreak;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    int32_t LifeBreakProjectileHandle() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nLifeBreakProjectileHandle); } // m_nLifeBreakProjectileHandle
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    bool Interrupted() const noexcept { return ReadField<bool>(schema::FieldId::m_bInterrupted); } // m_bInterrupted
    Distance CastRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeBonus, lvl); }
    float ChargeSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChargeSpeed, lvl); }
    float HealthDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthDamage, lvl); }
    float HealthCostPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthCostPercent, lvl); }
    float TooltipHealthDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipHealthDamage, lvl); }
    float TooltipHealthCostPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipHealthCostPercent, lvl); }
    float Movespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Movespeed_2, lvl); }
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    Duration AbilityDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    Duration SlowDurationTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDurationTooltip, lvl); }
    Duration TauntDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TauntDuration, lvl); }
    Distance SplashRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRadius, lvl); }
    Distance LifeBreakHealRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LifeBreakHealRadius, lvl); }
    float LifeBreakHealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifeBreakHealPct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float ImmunityResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImmunityResist, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthDamage, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HuskarLifeBreak) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(HuskarLifeBreak), "HuskarLifeBreak must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
