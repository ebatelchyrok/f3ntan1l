#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'chen' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class ChenDivineFavor : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ChenDivineFavor;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float Armor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Armor, lvl); }
    float HealRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealRate, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float HealAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAmp, lvl); }
    float CreepBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepBonus, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealRate, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ChenDivineFavor) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ChenDivineFavor), "ChenDivineFavor must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class ChenHandOfGod : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ChenHandOfGod;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = true;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Health HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealAmount, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration HotDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HotDuration, lvl); }
    float HealPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPerSecond, lvl); }
    float AncientCreepsScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AncientCreepsScepter, lvl); }
    bool DoesPurge(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::DoesPurge, lvl); }
    float FullHealOnChenAndCreeps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FullHealOnChenAndCreeps, lvl); }
    Duration AbilityChannelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChannelTime, lvl); }
    Distance DebuffImmuneRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DebuffImmuneRadius, lvl); }
    float DebuffImmuneResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DebuffImmuneResist, lvl); }
    float NearbyHotBoost(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NearbyHotBoost, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DebuffImmuneRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HotDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ChenHandOfGod) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ChenHandOfGod), "ChenHandOfGod must stay a CNoTargetAbility-sized trivially copyable wrapper");
class ChenHolyPersuasion : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ChenHolyPersuasion;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float MaxUnits(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxUnits, lvl); }
    float LevelReq(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LevelReq, lvl); }
    float GoldPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldPct, lvl); }
    float CurrentHpPctTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurrentHpPctTooltip, lvl); }
    float CreepAbilityLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepAbilityLevel, lvl); }
    float UnsummonTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UnsummonTime, lvl); }
    Duration UnsummonCooldownReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::UnsummonCooldownReduction, lvl); }
    Duration TeleportDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TeleportDelay, lvl); }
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
static_assert(sizeof(ChenHolyPersuasion) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ChenHolyPersuasion), "ChenHolyPersuasion must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class ChenInnateCheckForTeamChange : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ChenInnateCheckForTeamChange;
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
static_assert(sizeof(ChenInnateCheckForTeamChange) == sizeof(CAbilityBase) && __is_trivially_copyable(ChenInnateCheckForTeamChange), "ChenInnateCheckForTeamChange must stay a CAbilityBase-sized trivially copyable wrapper");
class ChenMartyrdom : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ChenMartyrdom;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    int32_t Value() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nValue); } // m_nValue
    float CurrentHpPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurrentHpPct, lvl); }
    float BaseValue(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseValue, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    float HealFactor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealFactor, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealFactor, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ChenMartyrdom) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ChenMartyrdom), "ChenMartyrdom must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class ChenPenitence : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ChenPenitence;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    Distance SelfAttackRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SelfAttackRangeBonus, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(ChenPenitence) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ChenPenitence), "ChenPenitence must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class ChenSummonConvert : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ChenSummonConvert;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float SummonCentaurs(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SummonCentaurs, lvl); }
    float SummonWolves(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SummonWolves, lvl); }
    float SummonHellbears(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SummonHellbears, lvl); }
    float SummonTrolls(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SummonTrolls, lvl); }
    float SummonSatyrs(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SummonSatyrs, lvl); }
    float SummonFrogs(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SummonFrogs, lvl); }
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
static_assert(sizeof(ChenSummonConvert) == sizeof(CAbilityBase) && __is_trivially_copyable(ChenSummonConvert), "ChenSummonConvert must stay a CAbilityBase-sized trivially copyable wrapper");
class ChenTestOfFaith : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ChenTestOfFaith;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageMin(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageMin, lvl); }
    Damage DamageMax(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageMax, lvl); }
    Health HealMin(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealMin, lvl); }
    Health HealMax(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealMax, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageMin, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealMin, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ChenTestOfFaith) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ChenTestOfFaith), "ChenTestOfFaith must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class ChenTestOfFaithTeleport : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ChenTestOfFaithTeleport;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration HeroTeleportDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HeroTeleportDelay, lvl); }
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
static_assert(sizeof(ChenTestOfFaithTeleport) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ChenTestOfFaithTeleport), "ChenTestOfFaithTeleport must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
