#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'shadow_shaman' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class ShadowShamanEtherShock : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShadowShamanEtherShock;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance StartRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StartRadius, lvl); }
    Distance EndRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EndRadius, lvl); }
    Distance EndDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EndDistance, lvl); }
    float Targets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Targets, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StartRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::Targets, lvl); }
};
static_assert(sizeof(ShadowShamanEtherShock) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ShadowShamanEtherShock), "ShadowShamanEtherShock must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class ShadowShamanFowlPlay : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ShadowShamanFowlPlay;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration HexDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HexDuration, lvl); }
    float MovespeedBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonusPct_2, lvl); }
    float TotalChickens(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotalChickens, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration DamageReductionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageReductionDuration, lvl); }
    float DamageReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReductionPct, lvl); }
    float LevelsPerChicken(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LevelsPerChicken, lvl); }
    Duration InvulnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InvulnDuration, lvl); }
    float AllyChickenImagesTakeDamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllyChickenImagesTakeDamagePercent, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllyChickenImagesTakeDamagePercent, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HexDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ShadowShamanFowlPlay) == sizeof(CAbilityBase) && __is_trivially_copyable(ShadowShamanFowlPlay), "ShadowShamanFowlPlay must stay a CAbilityBase-sized trivially copyable wrapper");
class ShadowShamanInnatePigletPole : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ShadowShamanInnatePigletPole;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration TooltipDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TooltipDuration, lvl); }
    Duration TooltipCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TooltipCooldown, lvl); }
    float TooltipManacost(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipManacost, lvl); }
    float TooltipMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipMovespeed, lvl); }
    Mana VoodooManacost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::VoodooManacost, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TooltipDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ShadowShamanInnatePigletPole) == sizeof(CAbilityBase) && __is_trivially_copyable(ShadowShamanInnatePigletPole), "ShadowShamanInnatePigletPole must stay a CAbilityBase-sized trivially copyable wrapper");
class ShadowShamanInnateSnakeJar : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ShadowShamanInnateSnakeJar;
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
static_assert(sizeof(ShadowShamanInnateSnakeJar) == sizeof(CAbilityBase) && __is_trivially_copyable(ShadowShamanInnateSnakeJar), "ShadowShamanInnateSnakeJar must stay a CAbilityBase-sized trivially copyable wrapper");
class ShadowShamanMassSerpentWard : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShadowShamanMassSerpentWard;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    float WardCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WardCount, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Distance BonusAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAttackRange, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance SpawnRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SpawnRadius, lvl); }
    float HitsToDestroyTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HitsToDestroyTooltip, lvl); }
    float WardHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WardHealth, lvl); }
    float BonusAttackTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackTargets, lvl); }
    float WardDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WardDamageTooltip, lvl); }
    float MegaWardMultiplierDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MegaWardMultiplierDamage, lvl); }
    float MegaWardMultiplierHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MegaWardMultiplierHealth, lvl); }
    float MegaWardHealthTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MegaWardHealthTooltip, lvl); }
    float MegaWardDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MegaWardDamageTooltip, lvl); }
    float MegaWardModelScaleMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MegaWardModelScaleMultiplier, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WardHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SpawnRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::BonusAttackTargets, lvl); }
};
static_assert(sizeof(ShadowShamanMassSerpentWard) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(ShadowShamanMassSerpentWard), "ShadowShamanMassSerpentWard must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class ShadowShamanSerpentine : public CVectorTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShadowShamanSerpentine;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CVectorTargetAbility::CVectorTargetAbility;
    WorldPos StartPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPosition); } // m_vStartPosition
    WorldPos EndPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndPosition); } // m_vEndPosition
    float Count(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Count, lvl); }
    Distance Length(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Length, lvl); }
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
static_assert(sizeof(ShadowShamanSerpentine) == sizeof(CVectorTargetAbility) && __is_trivially_copyable(ShadowShamanSerpentine), "ShadowShamanSerpentine must stay a CVectorTargetAbility-sized trivially copyable wrapper");
class ShadowShamanShackles : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShadowShamanShackles;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float LongestShackleDuration() const noexcept { return ReadField<float>(schema::FieldId::m_flLongestShackleDuration); } // m_flLongestShackleDuration
    Duration ChannelTimeValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChannelTime, lvl); }
    [[deprecated("Use ChannelTimeValue()")]] Duration Special_ChannelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChannelTime, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    Damage TotalDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TotalDamage, lvl); }
    Duration WardLingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WardLingerDuration, lvl); }
    float BonusTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusTargets, lvl); }
    Distance BonusTargetsSearchRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusTargetsSearchRange, lvl); }
    float BonusTargetChannelTimePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusTargetChannelTimePct, lvl); }
    float HealPercentage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPercentage, lvl); }
    float ScepterShockPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterShockPct, lvl); }
    Distance ScepterShockRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterShockRadius, lvl); }
    Duration ScepterShockInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterShockInterval, lvl); }
    float AltCastOnAllies(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AltCastOnAllies, lvl); }
    Distance AllyBreakRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AllyBreakRange, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotalDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPercentage, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterShockRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WardLingerDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::BonusTargets, lvl); }
};
static_assert(sizeof(ShadowShamanShackles) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ShadowShamanShackles), "ShadowShamanShackles must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class ShadowShamanVoodoo : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShadowShamanVoodoo;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float Movespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Movespeed_2, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageAmp, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageAmp, lvl); }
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
static_assert(sizeof(ShadowShamanVoodoo) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ShadowShamanVoodoo), "ShadowShamanVoodoo must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
