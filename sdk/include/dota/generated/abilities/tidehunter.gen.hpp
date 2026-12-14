#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'tidehunter' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class TidehunterAnchorSmash : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TidehunterAnchorSmash;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance AdditionalRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AdditionalRange, lvl); }
    Damage AttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AttackDamage, lvl); }
    float DamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReduction, lvl); }
    Duration ReductionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ReductionDuration, lvl); }
    float TargetsBuildings(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TargetsBuildings, lvl); }
    float BuildingPctDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BuildingPctDamage, lvl); }
    float SmashOnAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SmashOnAttack, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ReductionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::TargetsBuildings, lvl); }
};
static_assert(sizeof(TidehunterAnchorSmash) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TidehunterAnchorSmash), "TidehunterAnchorSmash must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TidehunterArmOfTheDeep : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::TidehunterArmOfTheDeep;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance ProjectileWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileWidth, lvl); }
    float DamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    Duration DurationPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationPct, lvl); }
    float RangePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RangePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationPct, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TidehunterArmOfTheDeep) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(TidehunterArmOfTheDeep), "TidehunterArmOfTheDeep must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class TidehunterBlubber : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TidehunterBlubber;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage DamageCleanse(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageCleanse, lvl); }
    float SmashOnPurge(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SmashOnPurge, lvl); }
    Duration DamageResetInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageResetInterval, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageCleanse, lvl); }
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
static_assert(sizeof(TidehunterBlubber) == sizeof(CAbilityBase) && __is_trivially_copyable(TidehunterBlubber), "TidehunterBlubber must stay a CAbilityBase-sized trivially copyable wrapper");
class TidehunterDeadInTheWater : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::TidehunterDeadInTheWater;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float AttacksToDestroy(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttacksToDestroy, lvl); }
    float MaxMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxMovementSpeed, lvl); }
    Distance ChainLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ChainLength, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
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
static_assert(sizeof(TidehunterDeadInTheWater) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(TidehunterDeadInTheWater), "TidehunterDeadInTheWater must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class TidehunterGush : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::TidehunterGush;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance AoeScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AoeScepter, lvl); }
    Damage GushDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::GushDamage, lvl); }
    float SpeedScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedScepter, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    float NegativeArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NegativeArmor, lvl); }
    Duration CooldownScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownScepter, lvl); }
    Distance CastRangeScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeScepter, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GushDamage, lvl); }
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
static_assert(sizeof(TidehunterGush) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(TidehunterGush), "TidehunterGush must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class TidehunterKrakenShell : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TidehunterKrakenShell;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReduction, lvl); }
    float BonusReductionPerKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusReductionPerKill, lvl); }
    float CreepReductionPenaltyPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepReductionPenaltyPct, lvl); }
    float ActivePctEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActivePctEffectiveness, lvl); }
    float ActiveMoveSpeedPenaltyPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActiveMoveSpeedPenaltyPct, lvl); }
    Duration ActiveDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActiveDuration, lvl); }
    Damage DamageCleanse(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageCleanse, lvl); }
    Duration DamageResetInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageResetInterval, lvl); }
    float SmashOnPurge(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SmashOnPurge, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageCleanse, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActiveDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TidehunterKrakenShell) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TidehunterKrakenShell), "TidehunterKrakenShell must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TidehunterKrillEater : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TidehunterKrillEater;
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
static_assert(sizeof(TidehunterKrillEater) == sizeof(CAbilityBase) && __is_trivially_copyable(TidehunterKrillEater), "TidehunterKrillEater must stay a CAbilityBase-sized trivially copyable wrapper");
class TidehunterRavage : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TidehunterRavage;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    bool AwardedKillEater() const noexcept { return ReadField<bool>(schema::FieldId::m_bAwardedKillEater); } // m_bAwardedKillEater
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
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
static_assert(sizeof(TidehunterRavage) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TidehunterRavage), "TidehunterRavage must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
