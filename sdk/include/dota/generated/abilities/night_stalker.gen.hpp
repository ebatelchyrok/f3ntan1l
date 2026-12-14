#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'night_stalker' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class NightStalkerCripplingFear : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::NightStalkerCripplingFear;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration DurationDay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationDay, lvl); }
    Duration DurationNight(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationNight, lvl); }
    float ManaPctCost(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaPctCost, lvl); }
    Duration ManaInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ManaInterval, lvl); }
    float Toggled(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Toggled, lvl); }
    float Dps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Dps, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    float DeathRefresh(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DeathRefresh, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationDay, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NightStalkerCripplingFear) == sizeof(CNoTargetAbility) && __is_trivially_copyable(NightStalkerCripplingFear), "NightStalkerCripplingFear must stay a CNoTargetAbility-sized trivially copyable wrapper");
class NightStalkerDarkness : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::NightStalkerDarkness;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(NightStalkerDarkness) == sizeof(CNoTargetAbility) && __is_trivially_copyable(NightStalkerDarkness), "NightStalkerDarkness must stay a CNoTargetAbility-sized trivially copyable wrapper");
class NightStalkerHeartOfDarkness : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NightStalkerHeartOfDarkness;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t NightModification() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nNightModification); } // m_nNightModification
    float HpRegenDuringNightPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenDuringNightPct, lvl); }
    float HpRegenDuringDayPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenDuringDayPct, lvl); }
    bool AffectsManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::AffectsManaRegen, lvl); }
    float NighttimeIncrease(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NighttimeIncrease, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenDuringNightPct, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NightStalkerHeartOfDarkness) == sizeof(CAbilityBase) && __is_trivially_copyable(NightStalkerHeartOfDarkness), "NightStalkerHeartOfDarkness must stay a CAbilityBase-sized trivially copyable wrapper");
class NightStalkerHunterInTheNight : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NightStalkerHunterInTheNight;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusMovementSpeedPctNight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedPctNight, lvl); }
    float BonusAttackSpeedNight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeedNight, lvl); }
    float ResetCooldowns(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ResetCooldowns, lvl); }
    float BonusStatusResistNight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStatusResistNight, lvl); }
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
static_assert(sizeof(NightStalkerHunterInTheNight) == sizeof(CAbilityBase) && __is_trivially_copyable(NightStalkerHunterInTheNight), "NightStalkerHunterInTheNight must stay a CAbilityBase-sized trivially copyable wrapper");
class NightStalkerNightReign : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NightStalkerNightReign;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DaytimeStart(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DaytimeStart, lvl); }
    float DaytimeChange(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DaytimeChange, lvl); }
    float RoshanInitialMoveTimerOverride(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RoshanInitialMoveTimerOverride, lvl); }
    float TooltipNighttimeChange(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipNighttimeChange, lvl); }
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
static_assert(sizeof(NightStalkerNightReign) == sizeof(CAbilityBase) && __is_trivially_copyable(NightStalkerNightReign), "NightStalkerNightReign must stay a CAbilityBase-sized trivially copyable wrapper");
class NightStalkerVoid : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::NightStalkerVoid;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance RadiusScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusScepter, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration DurationDay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationDay, lvl); }
    Duration DurationNight(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationNight, lvl); }
    float MovespeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    float AttackspeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackspeedSlow_2, lvl); }
    Damage InvisibleDamagePers(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::InvisibleDamagePers, lvl); }
    Damage InvisibleDamageTickrate(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::InvisibleDamageTickrate, lvl); }
    float MaxLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLevel, lvl); }
    float MaxLevelTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLevelTooltip, lvl); }
    Distance CastRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRadius, lvl); }
    float CastRadiusTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastRadiusTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusScepter, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationDay, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NightStalkerVoid) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(NightStalkerVoid), "NightStalkerVoid must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
