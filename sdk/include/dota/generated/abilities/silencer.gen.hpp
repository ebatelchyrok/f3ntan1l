#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'silencer' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class SilencerBrainDrain : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SilencerBrainDrain;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float PermanentIntStealRange(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PermanentIntStealRange, lvl); }
    float PermanentIntStealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PermanentIntStealAmount, lvl); }
    float SilencedBonusIntStealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SilencedBonusIntStealAmount, lvl); }
    float DamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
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
static_assert(sizeof(SilencerBrainDrain) == sizeof(CAbilityBase) && __is_trivially_copyable(SilencerBrainDrain), "SilencerBrainDrain must stay a CAbilityBase-sized trivially copyable wrapper");
class SilencerCurseOfTheSilent : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SilencerCurseOfTheSilent;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Damage ApplicationDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ApplicationDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Movespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Movespeed_2, lvl); }
    float Undispellable(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Undispellable, lvl); }
    Duration PenaltyDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PenaltyDuration, lvl); }
    float PenaltyMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PenaltyMultiplier, lvl); }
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
static_assert(sizeof(SilencerCurseOfTheSilent) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SilencerCurseOfTheSilent), "SilencerCurseOfTheSilent must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SilencerGlaivesOfWisdom : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::SilencerGlaivesOfWisdom;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    float IntellectDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntellectDamagePct, lvl); }
    float IntSteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntSteal, lvl); }
    Duration IntStealDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IntStealDuration, lvl); }
    Distance BounceRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BounceRange, lvl); }
    float BounceCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BounceCount, lvl); }
    float StacksForSilence(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StacksForSilence, lvl); }
    Duration SilenceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDuration, lvl); }
    Duration DebuffLingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffLingerDuration, lvl); }
    float PurePierceDebuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PurePierceDebuff, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntellectDamagePct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IntStealDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SilencerGlaivesOfWisdom) == sizeof(CAutoCastAbility) && __is_trivially_copyable(SilencerGlaivesOfWisdom), "SilencerGlaivesOfWisdom must stay a CAutoCastAbility-sized trivially copyable wrapper");
class SilencerGlobalSilence : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SilencerGlobalSilence;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration AbilityDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    float ApplyTwice(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ApplyTwice, lvl); }
    Duration FirstDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FirstDuration, lvl); }
    Duration SecondDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SecondDuration, lvl); }
    bool AppliesCurse(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::AppliesCurse, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SilencerGlobalSilence) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SilencerGlobalSilence), "SilencerGlobalSilence must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SilencerIrrepressible : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SilencerIrrepressible;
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
static_assert(sizeof(SilencerIrrepressible) == sizeof(CAbilityBase) && __is_trivially_copyable(SilencerIrrepressible), "SilencerIrrepressible must stay a CAbilityBase-sized trivially copyable wrapper");
class SilencerLastWord : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SilencerLastWord;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float IntMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntMultiplier, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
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
static_assert(sizeof(SilencerLastWord) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SilencerLastWord), "SilencerLastWord must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
