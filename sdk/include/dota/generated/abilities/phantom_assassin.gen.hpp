#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'phantom_assassin' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class PhantomAssassinBlur : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PhantomAssassinBlur;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration FadeDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeDuration, lvl); }
    float BreakOnAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BreakOnAttack, lvl); }
    float ManacostReductionDuringBlurPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManacostReductionDuringBlurPct, lvl); }
    Duration BuffDurationAfterBreak(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BuffDurationAfterBreak, lvl); }
    float ManacostReductionAfterBlurPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManacostReductionAfterBlurPct, lvl); }
    float ActiveMovespeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActiveMovespeedBonus, lvl); }
    float ImmediateCast(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImmediateCast, lvl); }
    float PurgeOnCast(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PurgeOnCast, lvl); }
    Duration CooldownRefundPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownRefundPct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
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
static_assert(sizeof(PhantomAssassinBlur) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PhantomAssassinBlur), "PhantomAssassinBlur must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PhantomAssassinCoupDeGrace : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PhantomAssassinCoupDeGrace;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float CritChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritChance, lvl); }
    float DaggerCritChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DaggerCritChance, lvl); }
    float CritBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritBonus, lvl); }
    float AttacksToProc(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttacksToProc, lvl); }
    float AttacksToProcCreeps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttacksToProcCreeps, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float TwoTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TwoTooltip, lvl); }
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
static_assert(sizeof(PhantomAssassinCoupDeGrace) == sizeof(CAbilityBase) && __is_trivially_copyable(PhantomAssassinCoupDeGrace), "PhantomAssassinCoupDeGrace must stay a CAbilityBase-sized trivially copyable wrapper");
class PhantomAssassinFanOfKnives : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PhantomAssassinFanOfKnives;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float PctHealthDamageInitial(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PctHealthDamageInitial, lvl); }
    float PctHealthDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PctHealthDamage, lvl); }
    float Degen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Degen, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage MaxDamageInitial(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MaxDamageInitial, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PctHealthDamageInitial, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PctHealthDamageInitial, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PhantomAssassinFanOfKnives) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PhantomAssassinFanOfKnives), "PhantomAssassinFanOfKnives must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PhantomAssassinImmaterial : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PhantomAssassinImmaterial;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Evasion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Evasion, lvl); }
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
static_assert(sizeof(PhantomAssassinImmaterial) == sizeof(CAbilityBase) && __is_trivially_copyable(PhantomAssassinImmaterial), "PhantomAssassinImmaterial must stay a CAbilityBase-sized trivially copyable wrapper");
class PhantomAssassinPhantomStrike : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::PhantomAssassinPhantomStrike;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float CreepLifestealPenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepLifestealPenalty, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepLifestealPenalty, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PhantomAssassinPhantomStrike) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(PhantomAssassinPhantomStrike), "PhantomAssassinPhantomStrike must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class PhantomAssassinStiflingDagger : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::PhantomAssassinStiflingDagger;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float DaggerSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DaggerSpeed, lvl); }
    Damage BaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseDamage, lvl); }
    float AttackFactor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackFactor, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float MoveSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlow, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float AttackFactorTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackFactorTooltip, lvl); }
    float DaggerRecastTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DaggerRecastTime, lvl); }
    float DaggerSecondaryReduce(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DaggerSecondaryReduce, lvl); }
    float ExtraDaggers(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExtraDaggers, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PhantomAssassinStiflingDagger) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(PhantomAssassinStiflingDagger), "PhantomAssassinStiflingDagger must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
