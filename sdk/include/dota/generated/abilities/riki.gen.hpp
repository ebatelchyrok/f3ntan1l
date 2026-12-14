#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'riki' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class RikiBackstab : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::RikiBackstab;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration FadeDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeDelay, lvl); }
    float InvisMovespeedBonusPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InvisMovespeedBonusPercent, lvl); }
    float BonusXpKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusXpKill, lvl); }
    float BonusXpAssist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusXpAssist, lvl); }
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
static_assert(sizeof(RikiBackstab) == sizeof(CAbilityBase) && __is_trivially_copyable(RikiBackstab), "RikiBackstab must stay a CAbilityBase-sized trivially copyable wrapper");
class RikiBlinkStrike : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::RikiBlinkStrike;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float SlowPctTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPctTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RikiBlinkStrike) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(RikiBlinkStrike), "RikiBlinkStrike must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class RikiInnateBackstab : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::RikiInnateBackstab;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamageMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageMultiplier, lvl); }
    float AllyMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllyMultiplier, lvl); }
    float BackstabAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BackstabAngle, lvl); }
    float BonusPotency(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusPotency, lvl); }
    float BonusXpKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusXpKill, lvl); }
    float BonusXpAssist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusXpAssist, lvl); }
    float BonusXpAssistOther(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusXpAssistOther, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageMultiplier, lvl); }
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
static_assert(sizeof(RikiInnateBackstab) == sizeof(CAbilityBase) && __is_trivially_copyable(RikiInnateBackstab), "RikiInnateBackstab must stay a CAbilityBase-sized trivially copyable wrapper");
class RikiPermanentInvisibility : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::RikiPermanentInvisibility;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration FadeDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeDelay, lvl); }
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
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
static_assert(sizeof(RikiPermanentInvisibility) == sizeof(CAbilityBase) && __is_trivially_copyable(RikiPermanentInvisibility), "RikiPermanentInvisibility must stay a CAbilityBase-sized trivially copyable wrapper");
class RikiPoisonDart : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::RikiPoisonDart;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Damage WakeDamageLimit(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::WakeDamageLimit, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RikiPoisonDart) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(RikiPoisonDart), "RikiPoisonDart must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class RikiSmokeScreen : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::RikiSmokeScreen;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration AbilityDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    float MissRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MissRate, lvl); }
    float BlockTargeting(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlockTargeting, lvl); }
    float ArmorReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorReduction, lvl); }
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
static_assert(sizeof(RikiSmokeScreen) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(RikiSmokeScreen), "RikiSmokeScreen must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class RikiTricksOfTheTrade : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::RikiTricksOfTheTrade;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float AttackCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackCount, lvl); }
    float SpeedPerAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedPerAttack, lvl); }
    Duration IntervalTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IntervalTargets, lvl); }
    Damage AttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AttackDamage, lvl); }
    float BaseAttackDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseAttackDamagePct, lvl); }
    float AgilityPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AgilityPct, lvl); }
    float Dispel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Dispel, lvl); }
    float PocketRikiEnabled(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PocketRikiEnabled, lvl); }
    float ScepterMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterMovespeed, lvl); }
    Duration ScepterBonusDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterBonusDuration, lvl); }
    float ScepterBonusAttacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterBonusAttacks, lvl); }
    float CdPerKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CdPerKill, lvl); }
    float CreepAgilityMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepAgilityMultiplier, lvl); }
    Duration CooldownReductionPerCreepKill(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReductionPerCreepKill, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterBonusDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::IntervalTargets, lvl); }
};
static_assert(sizeof(RikiTricksOfTheTrade) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(RikiTricksOfTheTrade), "RikiTricksOfTheTrade must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
