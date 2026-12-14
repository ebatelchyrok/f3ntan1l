#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'grimstroke' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class GrimstrokeDarkArtistry : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::GrimstrokeDarkArtistry;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos CastDir() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vCastDir); } // m_vCastDir
    WorldPos VectorTargetEndpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vVectorTargetEndpoint); } // m_vVectorTargetEndpoint
    WorldPos StartLoc() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartLoc); } // m_vStartLoc
    WorldPos CursorPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vCursorPosition); } // m_vCursorPosition
    WorldPos VectorCastTargetDirection() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vVectorCastTargetDirection); } // m_vVectorCastTargetDirection
    float TimeRemaining() const noexcept { return ReadField<float>(schema::FieldId::m_fTimeRemaining); } // m_fTimeRemaining
    float StartTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStartTime); } // m_fStartTime
    float TotalTime() const noexcept { return ReadField<float>(schema::FieldId::m_fTotalTime); } // m_fTotalTime
    int32_t ProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nProjectileID); } // m_nProjectileID
    WorldPos ProjectileDir() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileDir); } // m_vProjectileDir
    int32_t TargetsHit() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTargetsHit); } // m_nTargetsHit
    int32_t TargetHeroesHit() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTargetHeroesHit); } // m_nTargetHeroesHit
    int32_t RealHeroesHit() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nRealHeroesHit); } // m_nRealHeroesHit
    int32_t VisibleHeroesHit() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nVisibleHeroesHit); } // m_nVisibleHeroesHit
    float DmgMultiplierTalent() const noexcept { return ReadField<float>(schema::FieldId::m_fDmgMultiplierTalent); } // m_fDmgMultiplierTalent
    bool IsAltCastState() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsAltCastState); } // m_bIsAltCastState
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    int32_t FXIndexB() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexB); } // m_nFXIndexB
    int32_t CurvePathPreviewFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nCurvePathPreviewFXIndex); } // m_nCurvePathPreviewFXIndex
    int32_t ReflectedCurvePathPreviewFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nReflectedCurvePathPreviewFXIndex); } // m_nReflectedCurvePathPreviewFXIndex
    Distance EndRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EndRadius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance StartRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StartRadius, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float ReflectedStroke(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReflectedStroke, lvl); }
    float BonusDamagePerHero(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePerHero, lvl); }
    float BonusDamagePerCreep(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePerCreep, lvl); }
    float MovementSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowPct, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float VectorMinCosFacingAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VectorMinCosFacingAngle, lvl); }
    float VectorStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VectorStrength, lvl); }
    float VectorMaxTravelTimeMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VectorMaxTravelTimeMultiplier, lvl); }
    float VectorAcceptableRadianToSnapVelocity(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VectorAcceptableRadianToSnapVelocity, lvl); }
    float VectorDistanceToStartForceTurning(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VectorDistanceToStartForceTurning, lvl); }
    float VectorDegTurnDivisor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VectorDegTurnDivisor, lvl); }
    float VectorDegTurnMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VectorDegTurnMax, lvl); }
    Distance VectorReticleDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VectorReticleDistance, lvl); }
    Distance VectorReticleRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VectorReticleRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EndRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GrimstrokeDarkArtistry) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(GrimstrokeDarkArtistry), "GrimstrokeDarkArtistry must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class GrimstrokeDarkPortrait : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GrimstrokeDarkPortrait;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration IllusionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    float ImagesDoDamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesDoDamagePercent, lvl); }
    float IllusionEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionEffectiveness, lvl); }
    float ImagesDoDamagePercentTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesDoDamagePercentTooltip, lvl); }
    float ImagesTakeDamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesTakeDamagePercent, lvl); }
    float ImagesTakeDamagePercentTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesTakeDamagePercentTooltip, lvl); }
    float ImagesMovespeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesMovespeedBonus, lvl); }
    float ImmunityResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImmunityResist, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesDoDamagePercent, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GrimstrokeDarkPortrait) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(GrimstrokeDarkPortrait), "GrimstrokeDarkPortrait must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class GrimstrokeInkCreature : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GrimstrokeInkCreature;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    float SpawnTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpawnTime, lvl); }
    Duration LatchDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LatchDuration, lvl); }
    float DestroyAttacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DestroyAttacks, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float EnemyVisionTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnemyVisionTime, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    Distance InfectionSearchRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::InfectionSearchRadius, lvl); }
    Damage PopDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::PopDamage, lvl); }
    float ReturnProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReturnProjectileSpeed, lvl); }
    float LatchedUnitOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LatchedUnitOffset, lvl); }
    float LatchedUnitOffsetShort(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LatchedUnitOffsetShort, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::InfectionSearchRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LatchDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GrimstrokeInkCreature) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(GrimstrokeInkCreature), "GrimstrokeInkCreature must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class GrimstrokeInkOver : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GrimstrokeInkOver;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage TotalDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TotalDamage, lvl); }
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    float MoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeed, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotalDamage, lvl); }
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
static_assert(sizeof(GrimstrokeInkOver) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(GrimstrokeInkOver), "GrimstrokeInkOver must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class GrimstrokeInkTrail : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::GrimstrokeInkTrail;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float DamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReduction, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GrimstrokeInkTrail) == sizeof(CAbilityBase) && __is_trivially_copyable(GrimstrokeInkTrail), "GrimstrokeInkTrail must stay a CAbilityBase-sized trivially copyable wrapper");
class GrimstrokeReturn : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::GrimstrokeReturn;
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
static_assert(sizeof(GrimstrokeReturn) == sizeof(CNoTargetAbility) && __is_trivially_copyable(GrimstrokeReturn), "GrimstrokeReturn must stay a CNoTargetAbility-sized trivially copyable wrapper");
class GrimstrokeSoulChain : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GrimstrokeSoulChain;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration ChainDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChainDuration, lvl); }
    Distance ChainLatchRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ChainLatchRadius, lvl); }
    Distance ChainBreakDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ChainBreakDistance, lvl); }
    float LeashLimitMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeashLimitMultiplier, lvl); }
    Distance LeashRadiusBuffer(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LeashRadiusBuffer, lvl); }
    Duration CreepDurationPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CreepDurationPct, lvl); }
    Damage BonusReflectedSpellDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusReflectedSpellDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusReflectedSpellDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ChainLatchRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChainDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GrimstrokeSoulChain) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(GrimstrokeSoulChain), "GrimstrokeSoulChain must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class GrimstrokeSpiritWalk : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GrimstrokeSpiritWalk;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float MovespeedBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonusPct_2, lvl); }
    Damage MaxDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MaxDamage, lvl); }
    float MaxStun(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStun, lvl); }
    float DamagePerTick(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerTick, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    float TickDpsTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickDpsTooltip, lvl); }
    Duration MaxThresholdDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxThresholdDuration, lvl); }
    bool CanEndEarly(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::CanEndEarly, lvl); }
    float ShardBonusDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardBonusDamagePct, lvl); }
    float ShardHealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardHealPct, lvl); }
    float ShardCreepPenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardCreepPenalty, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardHealPct, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GrimstrokeSpiritWalk) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(GrimstrokeSpiritWalk), "GrimstrokeSpiritWalk must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
