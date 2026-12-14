#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'tusk' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class TuskBitterChill : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TuskBitterChill;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float AttackSpeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedSlow, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TuskBitterChill) == sizeof(CAbilityBase) && __is_trivially_copyable(TuskBitterChill), "TuskBitterChill must stay a CAbilityBase-sized trivially copyable wrapper");
class TuskDrinkingBuddies : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::TuskDrinkingBuddies;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    bool IsAltCastState() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsAltCastState); } // m_bIsAltCastState
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float AltCastCastrangePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AltCastCastrangePct, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration PullDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PullDuration, lvl); }
    Distance MinDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinDistance, lvl); }
    Distance MaxDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxDistance, lvl); }
    float MovespeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonus, lvl); }
    float ArmorBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorBonus, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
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
static_assert(sizeof(TuskDrinkingBuddies) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(TuskDrinkingBuddies), "TuskDrinkingBuddies must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class TuskFrozenSigil : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TuskFrozenSigil;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance SigilRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SigilRadius, lvl); }
    Duration SigilDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SigilDuration, lvl); }
    float MoveSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlow, lvl); }
    float AttackSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSlow, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SigilRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SigilDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TuskFrozenSigil) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TuskFrozenSigil), "TuskFrozenSigil must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TuskIceShards : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::TuskIceShards;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t Projectile() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iProjectile); } // m_iProjectile
    WorldPos SpawnOrigin() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vSpawnOrigin); } // m_vSpawnOrigin
    WorldPos Direction() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vDirection); } // m_vDirection
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance ShardWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardWidth, lvl); }
    Damage ShardDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ShardDamage, lvl); }
    float ShardSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardSpeed, lvl); }
    float ShardCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardCount, lvl); }
    Duration ShardDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardDuration, lvl); }
    float ShardAngleStep(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardAngleStep, lvl); }
    Distance ShardDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardDistance, lvl); }
    float TurnRateSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRateSlow, lvl); }
    float AghsShardMoveSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AghsShardMoveSlow, lvl); }
    Damage AghsShardDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AghsShardDamage, lvl); }
    float AghsShardDepth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AghsShardDepth, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRateSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TuskIceShards) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(TuskIceShards), "TuskIceShards must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class TuskIceShardsStop : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TuskIceShardsStop;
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
static_assert(sizeof(TuskIceShardsStop) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TuskIceShardsStop), "TuskIceShardsStop must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TuskLaunchSnowball : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TuskLaunchSnowball;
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
static_assert(sizeof(TuskLaunchSnowball) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TuskLaunchSnowball), "TuskLaunchSnowball must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TuskSnowball : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::TuskSnowball;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    bool SpeakAlly() const noexcept { return ReadField<bool>(schema::FieldId::m_bSpeakAlly); } // m_bSpeakAlly
    bool IsExpired() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsExpired); } // m_bIsExpired
    bool InWindup() const noexcept { return ReadField<bool>(schema::FieldId::m_bInWindup); } // m_bInWindup
    Handle PrimaryTarget() const noexcept { return ReadField<Handle>(schema::FieldId::m_hPrimaryTarget); } // m_hPrimaryTarget
    int32_t ContainedValidUnits() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nContainedValidUnits); } // m_nContainedValidUnits
    bool EndingSnowball() const noexcept { return ReadField<bool>(schema::FieldId::m_bEndingSnowball); } // m_bEndingSnowball
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    int32_t SnowballProjectileHandle() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nSnowballProjectileHandle); } // m_nSnowballProjectileHandle
    float SnowballSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SnowballSpeed, lvl); }
    Distance SnowballRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SnowballRadius, lvl); }
    Damage SnowballDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SnowballDamage, lvl); }
    Damage SnowballDamageBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SnowballDamageBonus, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration StunDurationBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDurationBonus, lvl); }
    Distance SnowballWindupRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SnowballWindupRadius, lvl); }
    Duration SnowballDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SnowballDuration, lvl); }
    float SnowballGrowRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SnowballGrowRate, lvl); }
    float SnowballWindup(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SnowballWindup, lvl); }
    Distance SnowballGrabRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SnowballGrabRadius, lvl); }
    float SnowballSpeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SnowballSpeedBonus, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SnowballDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SnowballRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TuskSnowball) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(TuskSnowball), "TuskSnowball must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class TuskTagTeam : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TuskTagTeam;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TuskTagTeam) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TuskTagTeam), "TuskTagTeam must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TuskWalrusKick : public CVectorTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TuskWalrusKick;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CVectorTargetAbility::CVectorTargetAbility;
    WorldPos Endpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndpoint); } // m_vEndpoint
    int32_t TargetFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTargetFXIndex); } // m_nTargetFXIndex
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float AirTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AirTime, lvl); }
    Distance PushLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PushLength, lvl); }
    float MoveSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Distance SearchRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SearchRadius, lvl); }
    Duration CreepCooldownReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CreepCooldownReductionPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SearchRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TuskWalrusKick) == sizeof(CVectorTargetAbility) && __is_trivially_copyable(TuskWalrusKick), "TuskWalrusKick must stay a CVectorTargetAbility-sized trivially copyable wrapper");
class TuskWalrusPunch : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::TuskWalrusPunch;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float CritMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritMultiplier, lvl); }
    float AirTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AirTime, lvl); }
    Distance PushLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PushLength, lvl); }
    float ProcChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcChance, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(TuskWalrusPunch) == sizeof(CAutoCastAbility) && __is_trivially_copyable(TuskWalrusPunch), "TuskWalrusPunch must stay a CAutoCastAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
