#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'bloodseeker' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class BloodseekerBloodBath : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::BloodseekerBloodBath;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration Delay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Delay, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration SilenceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDuration, lvl); }
    Health Heal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Heal, lvl); }
    float StrongDispelCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrongDispelCount, lvl); }
    Duration DelayPlusCastpointTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DelayPlusCastpointTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Heal, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BloodseekerBloodBath) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(BloodseekerBloodBath), "BloodseekerBloodBath must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class BloodseekerBloodMist : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::BloodseekerBloodMist;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float HpCostPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpCostPerSecond, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BarrierDecayPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BarrierDecayPct, lvl); }
    float VoracityBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VoracityBonusPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BloodseekerBloodMist) == sizeof(CToggleAbility) && __is_trivially_copyable(BloodseekerBloodMist), "BloodseekerBloodMist must stay a CToggleAbility-sized trivially copyable wrapper");
class BloodseekerBloodrage : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::BloodseekerBloodrage;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    float SpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmp, lvl); }
    float DamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    float MaxHealthDmgPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealthDmgPct, lvl); }
    float ThirstThresholdBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ThirstThresholdBonus, lvl); }
    bool CanSilence(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::CanSilence, lvl); }
    float BaseDamageAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamageAmp, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealthDmgPct, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BloodseekerBloodrage) == sizeof(CNoTargetAbility) && __is_trivially_copyable(BloodseekerBloodrage), "BloodseekerBloodrage must stay a CNoTargetAbility-sized trivially copyable wrapper");
class BloodseekerRupture : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::BloodseekerRupture;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float HpPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpPct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MovementDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementDamagePct, lvl); }
    Damage DamageCapAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageCapAmount, lvl); }
    float Knockback(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Knockback, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementDamagePct, lvl); }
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
static_assert(sizeof(BloodseekerRupture) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(BloodseekerRupture), "BloodseekerRupture must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class BloodseekerSanguivore : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BloodseekerSanguivore;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Health BaseHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BaseHeal, lvl); }
    float HealHpPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealHpPct, lvl); }
    float CreepLifestealReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepLifestealReductionPct, lvl); }
    float DenyLifestealReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DenyLifestealReductionPct, lvl); }
    Distance HalfBonusAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HalfBonusAoe, lvl); }
    float BarrierDecayPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BarrierDecayPct, lvl); }
    float MaxShieldPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxShieldPct, lvl); }
    float PureDamageLifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PureDamageLifestealPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PureDamageLifestealPct, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseHeal, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepLifestealReductionPct, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BloodseekerSanguivore) == sizeof(CAbilityBase) && __is_trivially_copyable(BloodseekerSanguivore), "BloodseekerSanguivore must stay a CAbilityBase-sized trivially copyable wrapper");
class BloodseekerThirst : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BloodseekerThirst;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float MinBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinBonusPct, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    float ActiveMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActiveMovementSpeed, lvl); }
    Duration ActiveDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActiveDuration, lvl); }
    float InactivePenaltyPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InactivePenaltyPct, lvl); }
    float SanguivoreMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SanguivoreMultiplier, lvl); }
    float MaxBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxBonusPct, lvl); }
    float VisibilityThresholdPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VisibilityThresholdPct, lvl); }
    float InvisThresholdPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InvisThresholdPct, lvl); }
    Duration LingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActiveDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BloodseekerThirst) == sizeof(CAbilityBase) && __is_trivially_copyable(BloodseekerThirst), "BloodseekerThirst must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
