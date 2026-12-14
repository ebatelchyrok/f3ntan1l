#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'luna' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class LunaEclipse : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LunaEclipse;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    bool IsScepterCast() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsScepterCast); } // m_bIsScepterCast
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Beams(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Beams, lvl); }
    Duration BeamInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BeamInterval, lvl); }
    Duration BeamIntervalScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BeamIntervalScepter, lvl); }
    float HitCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HitCount, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration AbilityDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    Duration NightDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::NightDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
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
static_assert(sizeof(LunaEclipse) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LunaEclipse), "LunaEclipse must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LunaLucentBeam : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::LunaLucentBeam;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage BeamDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BeamDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float GlaivesFired(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GlaivesFired, lvl); }
    Distance GlaivesAttackRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::GlaivesAttackRadius, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration DamageBuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageBuffDuration, lvl); }
    float DamageBuffPerBeam(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBuffPerBeam, lvl); }
    Distance LucentBeamBounceRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LucentBeamBounceRange, lvl); }
    float LucentBeamAdditionalTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LucentBeamAdditionalTargets, lvl); }
    float DamageBuffFromEclipsePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBuffFromEclipsePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BeamDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::GlaivesAttackRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::LucentBeamAdditionalTargets, lvl); }
};
static_assert(sizeof(LunaLucentBeam) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(LunaLucentBeam), "LunaLucentBeam must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class LunaLunarBlessing : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LunaLunarBlessing;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Damage SelfBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SelfBonusDamage, lvl); }
    float BonusNightVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusNightVision, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LunaLunarBlessing) == sizeof(CAbilityBase) && __is_trivially_copyable(LunaLunarBlessing), "LunaLunarBlessing must stay a CAbilityBase-sized trivially copyable wrapper");
class LunaLunarGrace : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LunaLunarGrace;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    float NightMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NightMultiplier, lvl); }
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
static_assert(sizeof(LunaLunarGrace) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LunaLunarGrace), "LunaLunarGrace must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LunaLunarOrbit : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LunaLunarOrbit;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = true;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance RotatingGlaivesMovementRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RotatingGlaivesMovementRadius, lvl); }
    Distance RotatingGlaivesHitRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RotatingGlaivesHitRadius, lvl); }
    Duration RotatingGlaivesDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RotatingGlaivesDuration, lvl); }
    float RotatingGlaives(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RotatingGlaives, lvl); }
    float RotatingGlaivesMovementRadiusExpandSpeedScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RotatingGlaivesMovementRadiusExpandSpeedScale, lvl); }
    Damage RotatingGlaivesCollisionDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::RotatingGlaivesCollisionDamage, lvl); }
    float RotatingGlaivesSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RotatingGlaivesSpeed, lvl); }
    float RotatingGlaiveCollisionSpeedDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RotatingGlaiveCollisionSpeedDamageTooltip, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float RotatingGlaivesDamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RotatingGlaivesDamageReduction, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RotatingGlaivesCollisionDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RotatingGlaivesMovementRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RotatingGlaivesDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LunaLunarOrbit) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LunaLunarOrbit), "LunaLunarOrbit must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LunaMoonGlaive : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LunaMoonGlaive;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t AttackIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iAttackIndex); } // m_iAttackIndex
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    float Bounces(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Bounces, lvl); }
    float DamageReductionPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReductionPercent, lvl); }
    float EffectivenessReductionPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EffectivenessReductionPercent, lvl); }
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
static_assert(sizeof(LunaMoonGlaive) == sizeof(CAbilityBase) && __is_trivially_copyable(LunaMoonGlaive), "LunaMoonGlaive must stay a CAbilityBase-sized trivially copyable wrapper");
class LunaSelemenesFavor : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LunaSelemenesFavor;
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
static_assert(sizeof(LunaSelemenesFavor) == sizeof(CAbilityBase) && __is_trivially_copyable(LunaSelemenesFavor), "LunaSelemenesFavor must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
