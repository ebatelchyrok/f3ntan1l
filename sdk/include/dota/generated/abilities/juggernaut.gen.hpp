#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'juggernaut' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class JuggernautBladeDance : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::JuggernautBladeDance;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BladeDanceCritChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BladeDanceCritChance, lvl); }
    float BladeDanceCritMult(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BladeDanceCritMult, lvl); }
    float BladeDanceLifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BladeDanceLifesteal, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BladeDanceLifesteal, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(JuggernautBladeDance) == sizeof(CAbilityBase) && __is_trivially_copyable(JuggernautBladeDance), "JuggernautBladeDance must stay a CAbilityBase-sized trivially copyable wrapper");
class JuggernautBladeform : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::JuggernautBladeform;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStacks, lvl); }
    float StackGainTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackGainTime, lvl); }
    float AgiBonusPctPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AgiBonusPctPerStack, lvl); }
    float MovementSpeedPctPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedPctPerStack, lvl); }
    Duration LingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(JuggernautBladeform) == sizeof(CAbilityBase) && __is_trivially_copyable(JuggernautBladeform), "JuggernautBladeform must stay a CAbilityBase-sized trivially copyable wrapper");
class JuggernautBladeFury : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::JuggernautBladeFury;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance BladeFuryRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BladeFuryRadius, lvl); }
    Damage BladeFuryDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BladeFuryDamage, lvl); }
    Damage BladeFuryDamageTick(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BladeFuryDamageTick, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float BonusMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovespeed_2, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    bool CanCrit(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::CanCrit, lvl); }
    Distance BladeFuryOuterRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BladeFuryOuterRadius, lvl); }
    float ScepterAttackDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterAttackDamagePct, lvl); }
    float ImmunityResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImmunityResist, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BladeFuryDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BladeFuryRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(JuggernautBladeFury) == sizeof(CNoTargetAbility) && __is_trivially_copyable(JuggernautBladeFury), "JuggernautBladeFury must stay a CNoTargetAbility-sized trivially copyable wrapper");
class JuggernautDuelist : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::JuggernautDuelist;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float FrontAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FrontAngle, lvl); }
    Damage FrontDamageIncrease(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FrontDamageIncrease, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FrontDamageIncrease, lvl); }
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
static_assert(sizeof(JuggernautDuelist) == sizeof(CAbilityBase) && __is_trivially_copyable(JuggernautDuelist), "JuggernautDuelist must stay a CAbilityBase-sized trivially copyable wrapper");
class JuggernautHealingWard : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::JuggernautHealingWard;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = true;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Health HealingWardHealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealingWardHealAmount, lvl); }
    Distance HealingWardAuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HealingWardAuraRadius, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float HealingWardMovespeedTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealingWardMovespeedTooltip, lvl); }
    Health HealingWardBonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealingWardBonusHealth, lvl); }
    float HealingWardHitsToKillTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealingWardHitsToKillTooltip, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealingWardHealAmount, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HealingWardAuraRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(JuggernautHealingWard) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(JuggernautHealingWard), "JuggernautHealingWard must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class JuggernautInnateMaskCritLifesteal : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::JuggernautInnateMaskCritLifesteal;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float LifestealFlatTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealFlatTooltip, lvl); }
    float BladeDanceLifestealConsumedTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BladeDanceLifestealConsumedTooltip, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealFlatTooltip, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(JuggernautInnateMaskCritLifesteal) == sizeof(CAbilityBase) && __is_trivially_copyable(JuggernautInnateMaskCritLifesteal), "JuggernautInnateMaskCritLifesteal must stay a CAbilityBase-sized trivially copyable wrapper");
class JuggernautInnateMaskSpinCrit : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::JuggernautInnateMaskSpinCrit;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float ManaReductionOnHitTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaReductionOnHitTooltip, lvl); }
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
static_assert(sizeof(JuggernautInnateMaskSpinCrit) == sizeof(CAbilityBase) && __is_trivially_copyable(JuggernautInnateMaskSpinCrit), "JuggernautInnateMaskSpinCrit must stay a CAbilityBase-sized trivially copyable wrapper");
class JuggernautOmniSlash : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::JuggernautOmniSlash;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance OmniSlashRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::OmniSlashRadius, lvl); }
    float AttackRateMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackRateMultiplier, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float Dispel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Dispel, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::OmniSlashRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(JuggernautOmniSlash) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(JuggernautOmniSlash), "JuggernautOmniSlash must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class JuggernautSwiftSlash : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::JuggernautSwiftSlash;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle SourceAbility() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceAbility); } // m_hSourceAbility
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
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
static_assert(sizeof(JuggernautSwiftSlash) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(JuggernautSwiftSlash), "JuggernautSwiftSlash must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
