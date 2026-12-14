#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'lycan' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class LycanApexPredator : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LycanApexPredator;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamageAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageAmp, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageAmp, lvl); }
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
static_assert(sizeof(LycanApexPredator) == sizeof(CAbilityBase) && __is_trivially_copyable(LycanApexPredator), "LycanApexPredator must stay a CAbilityBase-sized trivially copyable wrapper");
class LycanFeralImpulse : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LycanFeralImpulse;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusHpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpRegen, lvl); }
    float MaxLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLevel, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LycanFeralImpulse) == sizeof(CAbilityBase) && __is_trivially_copyable(LycanFeralImpulse), "LycanFeralImpulse must stay a CAbilityBase-sized trivially copyable wrapper");
class LycanHowl : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LycanHowl;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration HowlDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HowlDuration, lvl); }
    float AttackDamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackDamageReduction, lvl); }
    float TotalAttackDamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotalAttackDamageReduction, lvl); }
    float Armor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Armor, lvl); }
    Duration FearDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FearDuration, lvl); }
    float MaxLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLevel, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HowlDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LycanHowl) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LycanHowl), "LycanHowl must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LycanShapeshift : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LycanShapeshift;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BonusNightVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusNightVision, lvl); }
    float TransformationTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TransformationTime, lvl); }
    float CritChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritChance, lvl); }
    float CritMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritMultiplier, lvl); }
    Health HealthBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealthBonus, lvl); }
    bool IsWolfpack(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::IsWolfpack, lvl); }
    Duration KillDurationExtension(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KillDurationExtension, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthBonus, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LycanShapeshift) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LycanShapeshift), "LycanShapeshift must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LycanSummonWolves : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LycanSummonWolves;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float WolfIndex(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WolfIndex, lvl); }
    Duration WolfDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WolfDuration, lvl); }
    float WolfBat(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WolfBat, lvl); }
    Damage WolfDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::WolfDamage, lvl); }
    float WolfHp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WolfHp, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BashChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BashChance, lvl); }
    Duration BashDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BashDuration, lvl); }
    float WolfCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WolfCount, lvl); }
    float BonusLevels(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusLevels, lvl); }
    float GiveWolvesHightail(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GiveWolvesHightail, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WolfDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WolfDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LycanSummonWolves) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LycanSummonWolves), "LycanSummonWolves must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LycanSummonWolvesCriticalStrike : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LycanSummonWolvesCriticalStrike;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MaimChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaimChance, lvl); }
    Duration MaimDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaimDuration, lvl); }
    float MaimMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaimMovementSpeed, lvl); }
    float MaimAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaimAttackSpeed, lvl); }
    Damage MaimDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MaimDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaimDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaimDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LycanSummonWolvesCriticalStrike) == sizeof(CAbilityBase) && __is_trivially_copyable(LycanSummonWolvesCriticalStrike), "LycanSummonWolvesCriticalStrike must stay a CAbilityBase-sized trivially copyable wrapper");
class LycanSummonWolvesHamstring : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::LycanSummonWolvesHamstring;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    Duration RootDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RootDuration, lvl); }
    Damage DamageBoost(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageBoost, lvl); }
    float DamageBoostStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBoostStacks, lvl); }
    Duration DamageBoostDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageBoostDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBoost, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RootDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LycanSummonWolvesHamstring) == sizeof(CAutoCastAbility) && __is_trivially_copyable(LycanSummonWolvesHamstring), "LycanSummonWolvesHamstring must stay a CAutoCastAbility-sized trivially copyable wrapper");
class LycanSummonWolvesHightail : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LycanSummonWolvesHightail;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Evasion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Evasion, lvl); }
    float MinMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinMovespeed_2, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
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
static_assert(sizeof(LycanSummonWolvesHightail) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LycanSummonWolvesHightail), "LycanSummonWolvesHightail must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LycanSummonWolvesInvisibility : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LycanSummonWolvesInvisibility;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration FadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeTime, lvl); }
    Duration FadeDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeDelay, lvl); }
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
static_assert(sizeof(LycanSummonWolvesInvisibility) == sizeof(CAbilityBase) && __is_trivially_copyable(LycanSummonWolvesInvisibility), "LycanSummonWolvesInvisibility must stay a CAbilityBase-sized trivially copyable wrapper");
class LycanWolfBite : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::LycanWolfBite;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle SourceAbility() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceAbility); } // m_hSourceAbility
    Distance AttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRange, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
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
static_assert(sizeof(LycanWolfBite) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(LycanWolfBite), "LycanWolfBite must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
