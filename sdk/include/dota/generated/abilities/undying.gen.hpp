#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'undying' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class UndyingCeaselessDirge : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::UndyingCeaselessDirge;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration RespawnDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RespawnDelay, lvl); }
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
static_assert(sizeof(UndyingCeaselessDirge) == sizeof(CAbilityBase) && __is_trivially_copyable(UndyingCeaselessDirge), "UndyingCeaselessDirge must stay a CAbilityBase-sized trivially copyable wrapper");
class UndyingDecay : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::UndyingDecay;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DecayDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DecayDamage, lvl); }
    float StrSteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrSteal, lvl); }
    Duration DecayDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DecayDuration, lvl); }
    float StrScaleUp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrScaleUp, lvl); }
    float CreepDamageMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepDamageMultiplier, lvl); }
    Duration ShardBuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardBuffDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DecayDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DecayDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UndyingDecay) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(UndyingDecay), "UndyingDecay must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class UndyingFleshGolem : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::UndyingFleshGolem;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Handle SourceAbility() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceAbility); } // m_hSourceAbility
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float DamageAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageAmp, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float StrPercentage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrPercentage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MovementBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementBonus, lvl); }
    float SpawnZombieOnAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpawnZombieOnAttack, lvl); }
    Duration ZombieDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ZombieDuration, lvl); }
    float ZombieSpawnPadding(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ZombieSpawnPadding, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageAmp, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UndyingFleshGolem) == sizeof(CNoTargetAbility) && __is_trivially_copyable(UndyingFleshGolem), "UndyingFleshGolem must stay a CNoTargetAbility-sized trivially copyable wrapper");
class UndyingSoulRip : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::UndyingSoulRip;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = true;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float DamagePerUnit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerUnit, lvl); }
    float MaxUnits(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxUnits, lvl); }
    Health TombstoneHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::TombstoneHeal, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerUnit, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TombstoneHeal, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UndyingSoulRip) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(UndyingSoulRip), "UndyingSoulRip must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class UndyingTombstone : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::UndyingTombstone;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float TombstoneHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TombstoneHealth, lvl); }
    float HitsToDestroyTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HitsToDestroyTooltip, lvl); }
    float HealthThresholdPctTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthThresholdPctTooltip, lvl); }
    Duration ZombieInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ZombieInterval, lvl); }
    float ZombieDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ZombieDamageTooltip, lvl); }
    Damage ZombieBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ZombieBonusDamage, lvl); }
    float ZombieHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ZombieHealth, lvl); }
    float BunkerUnits(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BunkerUnits, lvl); }
    float BunkerHealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BunkerHealPct, lvl); }
    Distance TombstoneGrabRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TombstoneGrabRadius, lvl); }
    float TombstoneBunkerCd(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TombstoneBunkerCd, lvl); }
    float TombstoneStunPenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TombstoneStunPenalty, lvl); }
    Duration ZombieDamageInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ZombieDamageInterval, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ZombieDamageTooltip, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TombstoneHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UndyingTombstone) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(UndyingTombstone), "UndyingTombstone must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class UndyingTombstoneGrab : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::UndyingTombstoneGrab;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance GrabRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::GrabRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::GrabRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UndyingTombstoneGrab) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(UndyingTombstoneGrab), "UndyingTombstoneGrab must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class UndyingTombstoneUnitGrab : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::UndyingTombstoneUnitGrab;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle Field_HOwner() const noexcept { return ReadField<Handle>(schema::FieldId::m_hOwner); } // m_hOwner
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
static_assert(sizeof(UndyingTombstoneUnitGrab) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(UndyingTombstoneUnitGrab), "UndyingTombstoneUnitGrab must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class UndyingTombstoneZombieAura : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::UndyingTombstoneZombieAura;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float HealthThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthThreshold, lvl); }
    Duration ZombieInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ZombieInterval, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthThreshold, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UndyingTombstoneZombieAura) == sizeof(CAbilityBase) && __is_trivially_copyable(UndyingTombstoneZombieAura), "UndyingTombstoneZombieAura must stay a CAbilityBase-sized trivially copyable wrapper");
class UndyingTombstoneZombieDeathstrike : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::UndyingTombstoneZombieDeathstrike;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float HealthThresholdPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthThresholdPct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BonusMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMoveSpeed, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthThresholdPct, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UndyingTombstoneZombieDeathstrike) == sizeof(CAbilityBase) && __is_trivially_copyable(UndyingTombstoneZombieDeathstrike), "UndyingTombstoneZombieDeathstrike must stay a CAbilityBase-sized trivially copyable wrapper");
class UndyingZombieMaster : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::UndyingZombieMaster;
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
static_assert(sizeof(UndyingZombieMaster) == sizeof(CAbilityBase) && __is_trivially_copyable(UndyingZombieMaster), "UndyingZombieMaster must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
