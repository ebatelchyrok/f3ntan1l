#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'abyssal_underlord' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class AbyssalUnderlordAbyssalHorde : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbyssalUnderlordAbyssalHorde;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float WarriorHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorHealth, lvl); }
    Damage WarriorDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::WarriorDamage, lvl); }
    float WarriorManaFeedback(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorManaFeedback, lvl); }
    float WarriorManaBreakTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorManaBreakTooltip, lvl); }
    float Explosion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Explosion, lvl); }
    float ArcherHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcherHealth, lvl); }
    Damage ArcherDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ArcherDamage, lvl); }
    float ArcherAuraRadiusTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcherAuraRadiusTooltip, lvl); }
    float ArcherMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcherMoveSpeed, lvl); }
    Duration UnderlingSpawnInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::UnderlingSpawnInterval, lvl); }
    Distance UnderlingSearchRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::UnderlingSearchRadius, lvl); }
    Distance HullRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HullRadius, lvl); }
    float GoldBounty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldBounty, lvl); }
    float XpBounty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::XpBounty, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ArcherAuraRadiusTooltip, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AbyssalUnderlordAbyssalHorde) == sizeof(CAbilityBase) && __is_trivially_copyable(AbyssalUnderlordAbyssalHorde), "AbyssalUnderlordAbyssalHorde must stay a CAbilityBase-sized trivially copyable wrapper");
class AbyssalUnderlordAtrophyAura : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbyssalUnderlordAtrophyAura;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float DamageReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReductionPct, lvl); }
    Damage BonusDamageFromCreep(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamageFromCreep, lvl); }
    Damage BonusDamageFromHero(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamageFromHero, lvl); }
    Duration BonusDamageDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BonusDamageDuration, lvl); }
    float BonusSharedByAlliesPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSharedByAlliesPct, lvl); }
    float CleaveDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CleaveDamagePct, lvl); }
    Distance CleaveStartingWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CleaveStartingWidth, lvl); }
    float CleaveAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CleaveAngle, lvl); }
    Distance CleaveDistanceBase(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CleaveDistanceBase, lvl); }
    float CleaveDistancePerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CleaveDistancePerStack, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamageFromCreep, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BonusDamageDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AbyssalUnderlordAtrophyAura) == sizeof(CAbilityBase) && __is_trivially_copyable(AbyssalUnderlordAtrophyAura), "AbyssalUnderlordAtrophyAura must stay a CAbilityBase-sized trivially copyable wrapper");
class AbyssalUnderlordCancelDarkRift : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::AbyssalUnderlordCancelDarkRift;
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
static_assert(sizeof(AbyssalUnderlordCancelDarkRift) == sizeof(CNoTargetAbility) && __is_trivially_copyable(AbyssalUnderlordCancelDarkRift), "AbyssalUnderlordCancelDarkRift must stay a CNoTargetAbility-sized trivially copyable wrapper");
class AbyssalUnderlordDarkPortal : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::AbyssalUnderlordDarkPortal;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance MinimumDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinimumDistance, lvl); }
    float SpawnPitOnCast(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpawnPitOnCast, lvl); }
    Duration WarpChannelDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WarpChannelDuration, lvl); }
    Distance DistanceFromFountain(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DistanceFromFountain, lvl); }
    float Dps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Dps, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float CastFirestorm(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastFirestorm, lvl); }
    Distance HullRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HullRadius, lvl); }
    float GoldBounty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldBounty, lvl); }
    float XpBounty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::XpBounty, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float ShotSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShotSpeed, lvl); }
    Damage ShotDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ShotDamage, lvl); }
    Duration ShotSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShotSlowDuration, lvl); }
    float ShotMovementSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShotMovementSpeedPct, lvl); }
    Duration ShotCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShotCooldown, lvl); }
    float ShotVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShotVision, lvl); }
    Duration ShotVisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShotVisionDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShotDamage, lvl); }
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
static_assert(sizeof(AbyssalUnderlordDarkPortal) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(AbyssalUnderlordDarkPortal), "AbyssalUnderlordDarkPortal must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class AbyssalUnderlordDarkRift : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::AbyssalUnderlordDarkRift;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    Handle TeleportTarget() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTeleportTarget); } // m_hTeleportTarget
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration TeleportDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TeleportDelay, lvl); }
    Health ScepterHealthBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::ScepterHealthBonus, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterHealthBonus, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AbyssalUnderlordDarkRift) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(AbyssalUnderlordDarkRift), "AbyssalUnderlordDarkRift must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class AbyssalUnderlordFirestorm : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::AbyssalUnderlordFirestorm;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage WaveDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::WaveDamage, lvl); }
    float WaveCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WaveCount, lvl); }
    float ShardWaveCountBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardWaveCountBonus, lvl); }
    Duration WaveInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WaveInterval, lvl); }
    Duration ShardWaveIntervalReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardWaveIntervalReduction, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration WaveDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WaveDuration, lvl); }
    Damage BurnDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BurnDamage, lvl); }
    Duration BurnInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnInterval, lvl); }
    Duration BurnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnDuration, lvl); }
    bool CanTargetUnits(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::CanTargetUnits, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WaveDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WaveDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AbyssalUnderlordFirestorm) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(AbyssalUnderlordFirestorm), "AbyssalUnderlordFirestorm must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class AbyssalUnderlordPitOfMalice : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::AbyssalUnderlordPitOfMalice;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage PitDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::PitDamage, lvl); }
    Duration PitDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PitDuration, lvl); }
    Duration PitInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PitInterval, lvl); }
    Duration EnsnareDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EnsnareDuration, lvl); }
    float SpeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedBonus, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PitDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PitDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AbyssalUnderlordPitOfMalice) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(AbyssalUnderlordPitOfMalice), "AbyssalUnderlordPitOfMalice must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class AbyssalUnderlordRaidBoss : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbyssalUnderlordRaidBoss;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BarrierMaxHealthPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BarrierMaxHealthPct, lvl); }
    float BonusMs(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMs, lvl); }
    float DarkPortalMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DarkPortalMultiplier, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BarrierMaxHealthPct, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AbyssalUnderlordRaidBoss) == sizeof(CAbilityBase) && __is_trivially_copyable(AbyssalUnderlordRaidBoss), "AbyssalUnderlordRaidBoss must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
