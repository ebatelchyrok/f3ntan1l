#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'legion_commander' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class LegionCommanderDuel : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::LegionCommanderDuel;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Damage RewardDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::RewardDamage, lvl); }
    float TriggerPtaOnVictory(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TriggerPtaOnVictory, lvl); }
    float DuelRefreshOnVictory(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DuelRefreshOnVictory, lvl); }
    float DamageReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReductionPct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float TeamDuel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TeamDuel, lvl); }
    float TeamDuelDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TeamDuelDamagePct, lvl); }
    Distance TeamDuelRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TeamDuelRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RewardDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TeamDuelRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LegionCommanderDuel) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(LegionCommanderDuel), "LegionCommanderDuel must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class LegionCommanderMomentOfCourage : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LegionCommanderMomentOfCourage;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float TriggerAttacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TriggerAttacks, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Damage SecondaryAttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SecondaryAttackDamage, lvl); }
    float HpLeechPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpLeechPercent, lvl); }
    float CritMult(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritMult, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SecondaryAttackDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LegionCommanderMomentOfCourage) == sizeof(CAbilityBase) && __is_trivially_copyable(LegionCommanderMomentOfCourage), "LegionCommanderMomentOfCourage must stay a CAbilityBase-sized trivially copyable wrapper");
class LegionCommanderOutfightThem : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LegionCommanderOutfightThem;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Armor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Armor, lvl); }
    float AllyFactor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllyFactor, lvl); }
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
static_assert(sizeof(LegionCommanderOutfightThem) == sizeof(CAbilityBase) && __is_trivially_copyable(LegionCommanderOutfightThem), "LegionCommanderOutfightThem must stay a CAbilityBase-sized trivially copyable wrapper");
class LegionCommanderOverwhelmingOdds : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LegionCommanderOverwhelmingOdds;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Distance DuelRadiusBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DuelRadiusBonus, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float DamagePerHero(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerHero, lvl); }
    float DamagePerUnit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerUnit, lvl); }
    float BonusArmorHeroes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmorHeroes, lvl); }
    float BonusArmorCreeps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmorCreeps, lvl); }
    float BonusAttackSpeedCreeps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeedCreeps, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Damage ShieldCountsNonHeroDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ShieldCountsNonHeroDamage, lvl); }
    float ShieldPerDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShieldPerDamagePct, lvl); }
    Duration ShieldDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration_2, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LegionCommanderOverwhelmingOdds) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LegionCommanderOverwhelmingOdds), "LegionCommanderOverwhelmingOdds must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LegionCommanderPressTheAttack : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::LegionCommanderPressTheAttack;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = true;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float HpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float MoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeed, lvl); }
    Duration ImmunityDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ImmunityDuration, lvl); }
    float ImmunityResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImmunityResist, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LegionCommanderPressTheAttack) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(LegionCommanderPressTheAttack), "LegionCommanderPressTheAttack must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
