#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'broodmother' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class BroodmotherIncapacitatingBite : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BroodmotherIncapacitatingBite;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MissChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MissChance, lvl); }
    float BonusMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovespeed_2, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage AttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AttackDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackDamage, lvl); }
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
static_assert(sizeof(BroodmotherIncapacitatingBite) == sizeof(CAbilityBase) && __is_trivially_copyable(BroodmotherIncapacitatingBite), "BroodmotherIncapacitatingBite must stay a CAbilityBase-sized trivially copyable wrapper");
class BroodmotherInsatiableHunger : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::BroodmotherInsatiableHunger;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealPct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BatBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BatBonus, lvl); }
    float ShardDamagePerTick(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardDamagePerTick, lvl); }
    Duration ShardDamageTickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardDamageTickInterval, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BroodmotherInsatiableHunger) == sizeof(CNoTargetAbility) && __is_trivially_copyable(BroodmotherInsatiableHunger), "BroodmotherInsatiableHunger must stay a CNoTargetAbility-sized trivially copyable wrapper");
class BroodmotherPoisonSting : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BroodmotherPoisonSting;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    Duration DurationHero(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationHero, lvl); }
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
static_assert(sizeof(BroodmotherPoisonSting) == sizeof(CAbilityBase) && __is_trivially_copyable(BroodmotherPoisonSting), "BroodmotherPoisonSting must stay a CAbilityBase-sized trivially copyable wrapper");
class BroodmotherSilkenBola : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::BroodmotherSilkenBola;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    Distance Aoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Aoe, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Roots(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Roots, lvl); }
    Damage ImpactDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpactDamage, lvl); }
    Damage AttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AttackDamage, lvl); }
    float MissChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MissChance, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamage, lvl); }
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
static_assert(sizeof(BroodmotherSilkenBola) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(BroodmotherSilkenBola), "BroodmotherSilkenBola must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class BroodmotherSpawnSpiderite : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BroodmotherSpawnSpiderite;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration SpideriteDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpideriteDuration, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpideriteDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BroodmotherSpawnSpiderite) == sizeof(CAbilityBase) && __is_trivially_copyable(BroodmotherSpawnSpiderite), "BroodmotherSpawnSpiderite must stay a CAbilityBase-sized trivially copyable wrapper");
class BroodmotherSpawnSpiderlings : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::BroodmotherSpawnSpiderlings;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration SpiderlingDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpiderlingDuration, lvl); }
    Damage DamageBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageBonus, lvl); }
    Health HpBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HpBonus, lvl); }
    float Count(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Count, lvl); }
    float TooltipSpiderlingHp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipSpiderlingHp, lvl); }
    float TooltipSpiderlingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipSpiderlingDamage, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(BroodmotherSpawnSpiderlings) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(BroodmotherSpawnSpiderlings), "BroodmotherSpawnSpiderlings must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class BroodmotherSpidersMilk : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BroodmotherSpidersMilk;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Health KillHealHeroes(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::KillHealHeroes, lvl); }
    float KillCreepsPenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KillCreepsPenalty, lvl); }
    Distance KillHealAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KillHealAoe, lvl); }
    Duration KillHealDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KillHealDuration, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KillHealHeroes, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KillHealDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BroodmotherSpidersMilk) == sizeof(CAbilityBase) && __is_trivially_copyable(BroodmotherSpidersMilk), "BroodmotherSpidersMilk must stay a CAbilityBase-sized trivially copyable wrapper");
class BroodmotherSpinWeb : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::BroodmotherSpinWeb;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Count(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Count, lvl); }
    float HealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    float BonusMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovespeed_2, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    float BonusTurnRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusTurnRate, lvl); }
    float Degen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Degen, lvl); }
    float BreakMoveCap(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BreakMoveCap, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BroodmotherSpinWeb) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(BroodmotherSpinWeb), "BroodmotherSpinWeb must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class BroodmotherSpinWebDestroy : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::BroodmotherSpinWebDestroy;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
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
static_assert(sizeof(BroodmotherSpinWebDestroy) == sizeof(CNoTargetAbility) && __is_trivially_copyable(BroodmotherSpinWebDestroy), "BroodmotherSpinWebDestroy must stay a CNoTargetAbility-sized trivially copyable wrapper");
class BroodmotherStickySnare : public CVectorTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::BroodmotherStickySnare;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CVectorTargetAbility::CVectorTargetAbility;
    WorldPos Endpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndpoint); } // m_vEndpoint
    bool StolenSnareCheck() const noexcept { return ReadField<bool>(schema::FieldId::m_bStolenSnareCheck); } // m_bStolenSnareCheck
    Duration FormationDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FormationDelay, lvl); }
    Duration RootDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RootDuration, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float Count(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Count, lvl); }
    Distance Width(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Width, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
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
static_assert(sizeof(BroodmotherStickySnare) == sizeof(CVectorTargetAbility) && __is_trivially_copyable(BroodmotherStickySnare), "BroodmotherStickySnare must stay a CVectorTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
