#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'drow_ranger' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class DrowRangerCreepRally : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DrowRangerCreepRally;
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
static_assert(sizeof(DrowRangerCreepRally) == sizeof(CAbilityBase) && __is_trivially_copyable(DrowRangerCreepRally), "DrowRangerCreepRally must stay a CAbilityBase-sized trivially copyable wrapper");
class DrowRangerFrostArrows : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::DrowRangerFrostArrows;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float FrostArrowsMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FrostArrowsMovementSpeed, lvl); }
    float ShardRegenReductionPctPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardRegenReductionPctPerStack, lvl); }
    float ShardBonusDamagePerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardBonusDamagePerStack, lvl); }
    Duration ShardStackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardStackDuration, lvl); }
    Distance ShardBurstRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardBurstRadius, lvl); }
    float ShardBurstDamagePerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardBurstDamagePerStack, lvl); }
    float ShardBurstMoveSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardBurstMoveSlowPct, lvl); }
    Duration ShardBurstSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardBurstSlowDuration, lvl); }
    float ShardMaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardMaxStacks, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardRegenReductionPctPerStack, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardBurstRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardStackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardBurstMoveSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DrowRangerFrostArrows) == sizeof(CAutoCastAbility) && __is_trivially_copyable(DrowRangerFrostArrows), "DrowRangerFrostArrows must stay a CAutoCastAbility-sized trivially copyable wrapper");
class DrowRangerGlacier : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::DrowRangerGlacier;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    WorldPos SpawnOrigin() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vSpawnOrigin); } // m_vSpawnOrigin
    WorldPos Direction() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vDirection); } // m_vDirection
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance ShardWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardWidth, lvl); }
    float ShardCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardCount, lvl); }
    float ShardSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardSpeed, lvl); }
    Duration ShardDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardDuration, lvl); }
    float ShardAngleStep(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardAngleStep, lvl); }
    Distance ShardDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardDistance, lvl); }
    float TurnRateSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRateSlow, lvl); }
    float EndHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EndHeight, lvl); }
    float HilltopOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HilltopOffset, lvl); }
    Distance RampRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RampRadius, lvl); }
    Distance AttackRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRangeBonus, lvl); }
    float MultishotArrowBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MultishotArrowBonus, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Distance KnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistance, lvl); }
    float KnockbackHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KnockbackHeight, lvl); }
    float ZSpeedOverride(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ZSpeedOverride, lvl); }
    Damage DamageBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageBonus, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBonus, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RampRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRateSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DrowRangerGlacier) == sizeof(CNoTargetAbility) && __is_trivially_copyable(DrowRangerGlacier), "DrowRangerGlacier must stay a CNoTargetAbility-sized trivially copyable wrapper");
class DrowRangerMarksmanship : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DrowRangerMarksmanship;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance DisableRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DisableRange, lvl); }
    float Chance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Chance, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(DrowRangerMarksmanship) == sizeof(CAbilityBase) && __is_trivially_copyable(DrowRangerMarksmanship), "DrowRangerMarksmanship must stay a CAbilityBase-sized trivially copyable wrapper");
class DrowRangerMultishot : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::DrowRangerMultishot;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos StartPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPos); } // m_vStartPos
    int32_t ArrowProjectile() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iArrowProjectile); } // m_iArrowProjectile
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    float ArrowRangeMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArrowRangeMultiplier, lvl); }
    float ArrowDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArrowDamagePct, lvl); }
    float ArrowSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArrowSpeed, lvl); }
    Distance ArrowWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ArrowWidth, lvl); }
    float WaveCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WaveCount, lvl); }
    float ArrowCountPerWave(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArrowCountPerWave, lvl); }
    Distance ArrowRangeBase(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ArrowRangeBase, lvl); }
    float ArrowAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArrowAngle, lvl); }
    float BypassBlock(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BypassBlock, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float MultishotMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MultishotMovespeed, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArrowDamagePct, lvl); }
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
static_assert(sizeof(DrowRangerMultishot) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(DrowRangerMultishot), "DrowRangerMultishot must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class DrowRangerSilence : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::DrowRangerSilence;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance SilenceRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SilenceRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SilenceRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DrowRangerSilence) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(DrowRangerSilence), "DrowRangerSilence must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class DrowRangerTrueshot : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DrowRangerTrueshot;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float TrueshotAgiBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TrueshotAgiBonus, lvl); }
    float TrueshotAgiBonusAlliesPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TrueshotAgiBonusAlliesPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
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
static_assert(sizeof(DrowRangerTrueshot) == sizeof(CAbilityBase) && __is_trivially_copyable(DrowRangerTrueshot), "DrowRangerTrueshot must stay a CAbilityBase-sized trivially copyable wrapper");
class DrowRangerVantagePoint : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DrowRangerVantagePoint;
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
static_assert(sizeof(DrowRangerVantagePoint) == sizeof(CAbilityBase) && __is_trivially_copyable(DrowRangerVantagePoint), "DrowRangerVantagePoint must stay a CAbilityBase-sized trivially copyable wrapper");
class DrowRangerWaveOfSilence : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::DrowRangerWaveOfSilence;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t HeroesHit() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nHeroesHit); } // m_nHeroesHit
    WorldPos StartPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPosition); } // m_vStartPosition
    WorldPos EndPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndPosition); } // m_vEndPosition
    Distance WaveWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::WaveWidth, lvl); }
    float WaveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WaveSpeed, lvl); }
    Duration SilenceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDuration, lvl); }
    Distance KnockbackDistanceMax(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistanceMax, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Duration KnockbackDurationMin(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDurationMin, lvl); }
    float KnockbackHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KnockbackHeight, lvl); }
    Distance WaveLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::WaveLength, lvl); }
    float BonusMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovespeed_2, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float MissChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MissChance, lvl); }
    float GustRevealsInvis(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GustRevealsInvis, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DrowRangerWaveOfSilence) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(DrowRangerWaveOfSilence), "DrowRangerWaveOfSilence must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
