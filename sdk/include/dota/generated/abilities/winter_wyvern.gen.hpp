#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'winter_wyvern' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class WinterWyvernArcticBurn : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::WinterWyvernArcticBurn;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance AttackRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRangeBonus, lvl); }
    float PercentDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PercentDamage, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    Duration DamageDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageDuration, lvl); }
    float MoveSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlow, lvl); }
    float ProjectileSpeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProjectileSpeedBonus, lvl); }
    Distance TreeDestructionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TreeDestructionRadius, lvl); }
    float AttackPoint(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackPoint, lvl); }
    float MaxAttacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxAttacks, lvl); }
    float ManaCostScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaCostScepter, lvl); }
    float MovementScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementScepter, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PercentDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TreeDestructionRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WinterWyvernArcticBurn) == sizeof(CNoTargetAbility) && __is_trivially_copyable(WinterWyvernArcticBurn), "WinterWyvernArcticBurn must stay a CNoTargetAbility-sized trivially copyable wrapper");
class WinterWyvernColdEmbrace : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::WinterWyvernColdEmbrace;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = true;
    static constexpr bool kIsManaRestore = true;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Health HealAdditive(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealAdditive, lvl); }
    float HealPercentage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPercentage, lvl); }
    float RestorePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RestorePct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration ShardCooldownReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardCooldownReduction, lvl); }
    Distance ShardSplinterRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardSplinterRange, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    bool CanTargetBuildings(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::CanTargetBuildings, lvl); }
    float DamageBuffPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBuffPct, lvl); }
    Duration DamageBuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageBuffDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBuffPct, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAdditive, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WinterWyvernColdEmbrace) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(WinterWyvernColdEmbrace), "WinterWyvernColdEmbrace must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class WinterWyvernDragonSight : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::WinterWyvernDragonSight;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float AttackRangePerDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackRangePerDamage, lvl); }
    float DamagePerTenAttackRangeTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerTenAttackRangeTooltip, lvl); }
    Distance AttackRangeMin(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRangeMin, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackRangePerDamage, lvl); }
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
static_assert(sizeof(WinterWyvernDragonSight) == sizeof(CAbilityBase) && __is_trivially_copyable(WinterWyvernDragonSight), "WinterWyvernDragonSight must stay a CAbilityBase-sized trivially copyable wrapper");
class WinterWyvernEldwurmScholar : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::WinterWyvernEldwurmScholar;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float SharePercentage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SharePercentage, lvl); }
    float ThreeTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ThreeTooltip, lvl); }
    float ManaToXpPercentage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaToXpPercentage, lvl); }
    float XpGainRange(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::XpGainRange, lvl); }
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
static_assert(sizeof(WinterWyvernEldwurmScholar) == sizeof(CAbilityBase) && __is_trivially_copyable(WinterWyvernEldwurmScholar), "WinterWyvernEldwurmScholar must stay a CAbilityBase-sized trivially copyable wrapper");
class WinterWyvernEssenceOfTheBlueheart : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::WinterWyvernEssenceOfTheBlueheart;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float RestorePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RestorePct, lvl); }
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
static_assert(sizeof(WinterWyvernEssenceOfTheBlueheart) == sizeof(CAbilityBase) && __is_trivially_copyable(WinterWyvernEssenceOfTheBlueheart), "WinterWyvernEssenceOfTheBlueheart must stay a CAbilityBase-sized trivially copyable wrapper");
class WinterWyvernSplinterBlast : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::WinterWyvernSplinterBlast;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance SplitRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplitRadius, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float ProjectileMaxTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProjectileMaxTime, lvl); }
    float BonusMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovespeed_2, lvl); }
    float MovespeedSlowTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlowTooltip, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float SecondaryProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SecondaryProjectileSpeed, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplitRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlowTooltip, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WinterWyvernSplinterBlast) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(WinterWyvernSplinterBlast), "WinterWyvernSplinterBlast must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class WinterWyvernWintersCurse : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::WinterWyvernWintersCurse;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float DamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReduction, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration MaxDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxDuration, lvl); }
    Duration BonusDurationPerHero(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BonusDurationPerHero, lvl); }
    Duration BonusDurationPerCreep(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BonusDurationPerCreep, lvl); }
    float TransferOnDeath(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TransferOnDeath, lvl); }
    Duration TransferDurationPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TransferDurationPct, lvl); }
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
static_assert(sizeof(WinterWyvernWintersCurse) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(WinterWyvernWintersCurse), "WinterWyvernWintersCurse must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
