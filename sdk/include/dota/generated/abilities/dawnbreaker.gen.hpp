#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'dawnbreaker' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class DawnbreakerBreakOfDawn : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DawnbreakerBreakOfDawn;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DayThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DayThreshold, lvl); }
    float MaxDmgPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxDmgPct, lvl); }
    float MaxVisionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxVisionPct, lvl); }
    float CurrentDmgTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurrentDmgTooltip, lvl); }
    float CurrentVisionTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurrentVisionTooltip, lvl); }
    float HealAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAmp, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAmp, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DawnbreakerBreakOfDawn) == sizeof(CAbilityBase) && __is_trivially_copyable(DawnbreakerBreakOfDawn), "DawnbreakerBreakOfDawn must stay a CAbilityBase-sized trivially copyable wrapper");
class DawnbreakerCelestialHammer : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::DawnbreakerCelestialHammer;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t ProjectileIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nProjectileIndex); } // m_nProjectileIndex
    int32_t ReturnProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nReturnProjectileID); } // m_nReturnProjectileID
    WorldPos EndLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndLocation); } // m_vEndLocation
    float ZCoord() const noexcept { return ReadField<float>(schema::FieldId::m_fZCoord); } // m_fZCoord
    WorldPos LastTrailThinkerLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vLastTrailThinkerLocation); } // m_vLastTrailThinkerLocation
    bool FlareDone() const noexcept { return ReadField<bool>(schema::FieldId::m_bFlareDone); } // m_bFlareDone
    bool StartedCatchAnimation() const noexcept { return ReadField<bool>(schema::FieldId::m_bStartedCatchAnimation); } // m_bStartedCatchAnimation
    bool IsReturning() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsReturning); } // m_bIsReturning
    Handle Thinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker); } // m_hThinker
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    int32_t FXIndexC() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexC); } // m_nFXIndexC
    int32_t FXHammerReturnIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXHammerReturnIndex); } // m_nFXHammerReturnIndex
    int32_t FXHammerProjectileIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXHammerProjectileIndex); } // m_nFXHammerProjectileIndex
    int32_t FXHeroSolarGuardianTrailIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXHeroSolarGuardianTrailIndex); } // m_nFXHeroSolarGuardianTrailIndex
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    Damage HammerDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::HammerDamage, lvl); }
    Distance HammerAoeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HammerAoeRadius, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Distance ProjectileRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileRadius, lvl); }
    Duration FlareDebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FlareDebuffDuration, lvl); }
    Distance FlareRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FlareRadius, lvl); }
    float MoveSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlow, lvl); }
    float TargetsAllies(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TargetsAllies, lvl); }
    Damage BurnDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BurnDamage, lvl); }
    Duration BurnInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnInterval, lvl); }
    Duration PauseDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PauseDuration, lvl); }
    float TravelSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TravelSpeedPct, lvl); }
    float ReturnAnimDistanceThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReturnAnimDistanceThreshold, lvl); }
    Distance HammerSolarGuardianRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HammerSolarGuardianRadius, lvl); }
    float HammerSolarGuardianEffectivenessPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HammerSolarGuardianEffectivenessPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HammerDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HammerAoeRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FlareDebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::TargetsAllies, lvl); }
};
static_assert(sizeof(DawnbreakerCelestialHammer) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(DawnbreakerCelestialHammer), "DawnbreakerCelestialHammer must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class DawnbreakerConverge : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::DawnbreakerConverge;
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
static_assert(sizeof(DawnbreakerConverge) == sizeof(CNoTargetAbility) && __is_trivially_copyable(DawnbreakerConverge), "DawnbreakerConverge must stay a CNoTargetAbility-sized trivially copyable wrapper");
class DawnbreakerFireWreath : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::DawnbreakerFireWreath;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration ShardCastPoint(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardCastPoint, lvl); }
    Damage SwipeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SwipeDamage, lvl); }
    Distance SwipeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SwipeRadius, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance SmashRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SmashRadius, lvl); }
    Damage SmashDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SmashDamage, lvl); }
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    float TotalAttacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotalAttacks, lvl); }
    Duration SmashStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SmashStunDuration, lvl); }
    Duration SweepStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SweepStunDuration, lvl); }
    Duration SelfStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SelfStunDuration, lvl); }
    float SwipeSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SwipeSlow, lvl); }
    Distance SmashDistanceFromHero(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SmashDistanceFromHero, lvl); }
    float AnimationRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AnimationRate, lvl); }
    float TurnRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRate, lvl); }
    float ShardMovementPenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardMovementPenalty, lvl); }
    float MovespeedBonusRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonusRadius, lvl); }
    float MovespeedBonusSelfMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonusSelfMax, lvl); }
    float MovespeedBonusAllyMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonusAllyMax, lvl); }
    Duration MovespeedBonusDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MovespeedBonusDuration, lvl); }
    float ImmunityResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImmunityResist, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SwipeDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SwipeRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SwipeSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DawnbreakerFireWreath) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(DawnbreakerFireWreath), "DawnbreakerFireWreath must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class DawnbreakerLand : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::DawnbreakerLand;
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
static_assert(sizeof(DawnbreakerLand) == sizeof(CNoTargetAbility) && __is_trivially_copyable(DawnbreakerLand), "DawnbreakerLand must stay a CNoTargetAbility-sized trivially copyable wrapper");
class DawnbreakerLuminosity : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DawnbreakerLuminosity;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float AttackCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackCount, lvl); }
    Distance HealRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HealRadius, lvl); }
    float HealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPct, lvl); }
    Health HealFromCreeps(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealFromCreeps, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Duration ProcCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ProcCooldown, lvl); }
    float AlliedHealingPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AlliedHealingPct, lvl); }
    Duration CooldownReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReduction, lvl); }
    float TriggeredByCelestialHammer(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TriggeredByCelestialHammer, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPct, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HealRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DawnbreakerLuminosity) == sizeof(CAbilityBase) && __is_trivially_copyable(DawnbreakerLuminosity), "DawnbreakerLuminosity must stay a CAbilityBase-sized trivially copyable wrapper");
class DawnbreakerSolarGuardian : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::DawnbreakerSolarGuardian;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Handle Thinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker); } // m_hThinker
    bool Jumping() const noexcept { return ReadField<bool>(schema::FieldId::m_bJumping); } // m_bJumping
    Handle TeleportTarget() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTeleportTarget); } // m_hTeleportTarget
    int32_t TPFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTPFXIndex); } // m_nTPFXIndex
    int32_t AoEFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nAoEFXIndex); } // m_nAoEFXIndex
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration AirtimeDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AirtimeDuration, lvl); }
    float AirtimeScepterBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AirtimeScepterBonus, lvl); }
    Duration ScepterChannelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterChannelTime, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration ScepterAuraDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterAuraDuration, lvl); }
    float MissRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MissRate, lvl); }
    Health BaseHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BaseHeal, lvl); }
    Damage BaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseDamage, lvl); }
    Duration PulseInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PulseInterval, lvl); }
    Damage LandDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::LandDamage, lvl); }
    Duration LandStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LandStunDuration, lvl); }
    Distance MaxOffsetDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxOffsetDistance, lvl); }
    float AirtimeScepterMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AirtimeScepterMovementSpeed, lvl); }
    Duration DaytimeDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DaytimeDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseHeal, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AirtimeDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DawnbreakerSolarGuardian) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(DawnbreakerSolarGuardian), "DawnbreakerSolarGuardian must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class DawnbreakerUnbreakable : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DawnbreakerUnbreakable;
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
static_assert(sizeof(DawnbreakerUnbreakable) == sizeof(CAbilityBase) && __is_trivially_copyable(DawnbreakerUnbreakable), "DawnbreakerUnbreakable must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
