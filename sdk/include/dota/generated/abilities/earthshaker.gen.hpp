#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'earthshaker' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class EarthshakerAftershock : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::EarthshakerAftershock;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance AftershockRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AftershockRange, lvl); }
    Damage AftershockDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AftershockDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AftershockDamage, lvl); }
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
static_assert(sizeof(EarthshakerAftershock) == sizeof(CAbilityBase) && __is_trivially_copyable(EarthshakerAftershock), "EarthshakerAftershock must stay a CAbilityBase-sized trivially copyable wrapper");
class EarthshakerEchoSlam : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::EarthshakerEchoSlam;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance EchoSlamDamageRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EchoSlamDamageRange, lvl); }
    Damage EchoSlamInitialDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::EchoSlamInitialDamage, lvl); }
    Distance EchoSlamEchoSearchRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EchoSlamEchoSearchRange, lvl); }
    Distance EchoSlamEchoRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EchoSlamEchoRange, lvl); }
    Damage EchoSlamEchoDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::EchoSlamEchoDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EchoSlamDamageRange, lvl); }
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
static_assert(sizeof(EarthshakerEchoSlam) == sizeof(CNoTargetAbility) && __is_trivially_copyable(EarthshakerEchoSlam), "EarthshakerEchoSlam must stay a CNoTargetAbility-sized trivially copyable wrapper");
class EarthshakerEnchantTotem : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::EarthshakerEnchantTotem;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance ScepterCleaveDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterCleaveDistance, lvl); }
    Distance DistanceScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DistanceScepter, lvl); }
    float TotemDamagePercentage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotemDamagePercentage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float ScepterHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterHeight, lvl); }
    float ScepterHeightArcbuffer(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterHeightArcbuffer, lvl); }
    float ScepterAccelerationZ(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterAccelerationZ, lvl); }
    float ScepterAccelerationHorizontal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterAccelerationHorizontal, lvl); }
    Duration ScepterLeapDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterLeapDuration, lvl); }
    float ScepterCleavePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterCleavePct, lvl); }
    Distance ScepterCleaveStartingWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterCleaveStartingWidth, lvl); }
    Distance ScepterCleaveEndingWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterCleaveEndingWidth, lvl); }
    Distance BonusAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAttackRange, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotemDamagePercentage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterLeapDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EarthshakerEnchantTotem) == sizeof(CNoTargetAbility) && __is_trivially_copyable(EarthshakerEnchantTotem), "EarthshakerEnchantTotem must stay a CNoTargetAbility-sized trivially copyable wrapper");
class EarthshakerFissure : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::EarthshakerFissure;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance FissureRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FissureRadius, lvl); }
    Damage FissureDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FissureDamage, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration FissureDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FissureDuration, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration ShardAftershockStunDurationPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardAftershockStunDurationPct, lvl); }
    Duration FreePathingLingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FreePathingLingerDuration, lvl); }
    Distance FreePathingApplicationRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FreePathingApplicationRadius, lvl); }
    Distance FissureMaxDistanceMoved(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FissureMaxDistanceMoved, lvl); }
    float FreePathingAllAllies(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FreePathingAllAllies, lvl); }
    Distance EchoesRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EchoesRadius, lvl); }
    float EchoesDamageMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EchoesDamageMultiplier, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FissureDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FissureRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FissureDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EarthshakerFissure) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(EarthshakerFissure), "EarthshakerFissure must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class EarthshakerSlugger : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::EarthshakerSlugger;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance ProjectileBodyWidthHero(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileBodyWidthHero, lvl); }
    Distance ProjectileBodyWidthCreep(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileBodyWidthCreep, lvl); }
    Distance ProjectileBodyInitialImpactRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileBodyInitialImpactRadius, lvl); }
    float ProjectileBodySpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProjectileBodySpeed, lvl); }
    float ProjectileBodyOnKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProjectileBodyOnKill, lvl); }
    Distance ProjectileBodyDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileBodyDistance, lvl); }
    float ProjectileBodyVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProjectileBodyVision, lvl); }
    Damage ProjectileBodyDamageCreep(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ProjectileBodyDamageCreep, lvl); }
    Damage ProjectileBodyDamageHero(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ProjectileBodyDamageHero, lvl); }
    float ProjectileBodyDamageAdditionalPercentHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProjectileBodyDamageAdditionalPercentHealth, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProjectileBodyDamageCreep, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProjectileBodyDamageAdditionalPercentHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileBodyInitialImpactRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EarthshakerSlugger) == sizeof(CAbilityBase) && __is_trivially_copyable(EarthshakerSlugger), "EarthshakerSlugger must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
