#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'dazzle' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class DazzleBadJuju : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::DazzleBadJuju;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration CooldownReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReduction, lvl); }
    Duration CooldownReductionItems(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReductionItems, lvl); }
    float ManaCostIncreasePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaCostIncreasePct, lvl); }
    Duration ManaCostIncreaseDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ManaCostIncreaseDuration, lvl); }
    float MaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStacks, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ManaCostIncreaseDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DazzleBadJuju) == sizeof(CNoTargetAbility) && __is_trivially_copyable(DazzleBadJuju), "DazzleBadJuju must stay a CNoTargetAbility-sized trivially copyable wrapper");
class DazzleGoodJuju : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DazzleGoodJuju;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration CooldownReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReduction, lvl); }
    Duration ItemCooldownReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ItemCooldownReduction, lvl); }
    float ScepterManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterManaCost, lvl); }
    Duration ScepterCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterCooldown, lvl); }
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
static_assert(sizeof(DazzleGoodJuju) == sizeof(CAbilityBase) && __is_trivially_copyable(DazzleGoodJuju), "DazzleGoodJuju must stay a CAbilityBase-sized trivially copyable wrapper");
class DazzleInnateWeave : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DazzleInnateWeave;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float ArmorChange(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorChange, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    bool AffectsAllies(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::AffectsAllies, lvl); }
    bool AffectsEnemies(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::AffectsEnemies, lvl); }
    float HealAmplificationPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAmplificationPct, lvl); }
    float UltimateAlwaysApplies(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UltimateAlwaysApplies, lvl); }
    float AllyMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllyMultiplier, lvl); }
    float EnemyMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnemyMultiplier, lvl); }
    Health AllyHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::AllyHeal, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAmplificationPct, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DazzleInnateWeave) == sizeof(CAbilityBase) && __is_trivially_copyable(DazzleInnateWeave), "DazzleInnateWeave must stay a CAbilityBase-sized trivially copyable wrapper");
class DazzleNothlBoon : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DazzleNothlBoon;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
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
static_assert(sizeof(DazzleNothlBoon) == sizeof(CAbilityBase) && __is_trivially_copyable(DazzleNothlBoon), "DazzleNothlBoon must stay a CAbilityBase-sized trivially copyable wrapper");
class DazzlePoisonTouch : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::DazzlePoisonTouch;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance EndRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EndRadius, lvl); }
    Distance EndDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EndDistance, lvl); }
    Distance StartRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StartRadius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float Targets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Targets, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSlow, lvl); }
    Distance AttackRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRangeBonus, lvl); }
    float Undispellable(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Undispellable, lvl); }
    Distance SplitRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplitRadius, lvl); }
    Damage SplitDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SplitDamage, lvl); }
    float AttacksToSplit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttacksToSplit, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EndRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::Targets, lvl); }
};
static_assert(sizeof(DazzlePoisonTouch) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(DazzlePoisonTouch), "DazzlePoisonTouch must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class DazzleRainOfVermin : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::DazzleRainOfVermin;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration Interval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Interval, lvl); }
    float HexChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HexChance, lvl); }
    Duration HexDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HexDuration, lvl); }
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
static_assert(sizeof(DazzleRainOfVermin) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(DazzleRainOfVermin), "DazzleRainOfVermin must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class DazzleShadowWave : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::DazzleShadowWave;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = true;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance DamageRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DamageRadius, lvl); }
    float ScepterHealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterHealPct, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Distance BounceRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BounceRadius, lvl); }
    float MaxTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxTargets, lvl); }
    float TooltipMaxTargetsIncDazzle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipMaxTargetsIncDazzle, lvl); }
    float ScepterCdIncrease(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterCdIncrease, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterHealPct, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DamageRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::MaxTargets, lvl); }
};
static_assert(sizeof(DazzleShadowWave) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(DazzleShadowWave), "DazzleShadowWave must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class DazzleShallowGrave : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::DazzleShallowGrave;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance ScepterRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterRadius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float FxHaloHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FxHaloHeight, lvl); }
    float HealAmplify(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAmplify, lvl); }
    float AttackSpeedPerMissingHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedPerMissingHealth, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAmplify, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DazzleShallowGrave) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(DazzleShallowGrave), "DazzleShallowGrave must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class DazzleWeave : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::DazzleWeave;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Vision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Vision, lvl); }
    float ArmorPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorPerSecond, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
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
static_assert(sizeof(DazzleWeave) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(DazzleWeave), "DazzleWeave must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
