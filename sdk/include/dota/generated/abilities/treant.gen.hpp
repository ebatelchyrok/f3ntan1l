#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'treant' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class TreantEyesInTheForest : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::TreantEyesInTheForest;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance VisionAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionAoe, lvl); }
    float HitsToKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HitsToKill, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MaxEyes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxEyes, lvl); }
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
static_assert(sizeof(TreantEyesInTheForest) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(TreantEyesInTheForest), "TreantEyesInTheForest must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class TreantInnateAttackDamage : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TreantInnateAttackDamage;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float AttackDamagePerLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackDamagePerLevel, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackDamagePerLevel, lvl); }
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
static_assert(sizeof(TreantInnateAttackDamage) == sizeof(CAbilityBase) && __is_trivially_copyable(TreantInnateAttackDamage), "TreantInnateAttackDamage must stay a CAbilityBase-sized trivially copyable wrapper");
class TreantLeechSeed : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::TreantLeechSeed;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Health FlatHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::FlatHeal, lvl); }
    Health LeechHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::LeechHeal, lvl); }
    Damage LeechDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::LeechDamage, lvl); }
    Health MaxHealUnits(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::MaxHealUnits, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float HealingPulseCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealingPulseCount, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeechDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FlatHeal, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TreantLeechSeed) == sizeof(CAutoCastAbility) && __is_trivially_copyable(TreantLeechSeed), "TreantLeechSeed must stay a CAutoCastAbility-sized trivially copyable wrapper");
class TreantLifebombExplode : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TreantLifebombExplode;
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
static_assert(sizeof(TreantLifebombExplode) == sizeof(CAbilityBase) && __is_trivially_copyable(TreantLifebombExplode), "TreantLifebombExplode must stay a CAbilityBase-sized trivially copyable wrapper");
class TreantLivingArmor : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::TreantLivingArmor;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = true;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    float HealPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPerSecond, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance AoeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AoeRadius, lvl); }
    float DamageBlockBase(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBlockBase, lvl); }
    float PassiveResetCd(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PassiveResetCd, lvl); }
    float DamageBlockLoss(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBlockLoss, lvl); }
    float DamageBlockThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBlockThreshold, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBlockBase, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPerSecond, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AoeRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TreantLivingArmor) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(TreantLivingArmor), "TreantLivingArmor must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class TreantNaturesGrasp : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::TreantNaturesGrasp;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    Distance LatchRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LatchRange, lvl); }
    Duration VinesDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VinesDuration, lvl); }
    float CreepPenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepPenalty, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Duration CreationInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CreationInterval, lvl); }
    Duration InitialLatchDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InitialLatchDelay, lvl); }
    Duration VineSpawnInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VineSpawnInterval, lvl); }
    float LatchVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LatchVision, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VinesDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TreantNaturesGrasp) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(TreantNaturesGrasp), "TreantNaturesGrasp must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class TreantNaturesGuise : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TreantNaturesGuise;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float GraceTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GraceTime, lvl); }
    Duration CooldownTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownTime, lvl); }
    float MovementBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementBonus, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float ShardRootTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardRootTime, lvl); }
    float ShardByTreeRootTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardByTreeRootTime, lvl); }
    Damage ShardDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ShardDamage, lvl); }
    float AttackDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackDamagePct, lvl); }
    Duration ShardCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TreantNaturesGuise) == sizeof(CAbilityBase) && __is_trivially_copyable(TreantNaturesGuise), "TreantNaturesGuise must stay a CAbilityBase-sized trivially copyable wrapper");
class TreantOvergrowth : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TreantOvergrowth;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float Undispellable(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Undispellable, lvl); }
    Duration BloomDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BloomDuration, lvl); }
    float StrengthBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrengthBonus, lvl); }
    float SplashPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SplashPct, lvl); }
    Distance SplashRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRadius, lvl); }
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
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
static_assert(sizeof(TreantOvergrowth) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TreantOvergrowth), "TreantOvergrowth must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
