#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'enigma' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class EnigmaBlackHole : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::EnigmaBlackHole;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Handle Thinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker); } // m_hThinker
    Handle Thinker2() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker2); } // m_hThinker2
    float PullSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PullSpeed, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    float PullRotateSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PullRotateSpeed, lvl); }
    float AnimationRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AnimationRate, lvl); }
    float ScepterPctDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterPctDamage, lvl); }
    Distance ScepterRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterRadius, lvl); }
    float ScepterDragSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterDragSpeed, lvl); }
    float ScepterPullRotateSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterPullRotateSpeed, lvl); }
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
static_assert(sizeof(EnigmaBlackHole) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(EnigmaBlackHole), "EnigmaBlackHole must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class EnigmaDemonicConversion : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::EnigmaDemonicConversion;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    float SpawnCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpawnCount, lvl); }
    float SplitAttackCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SplitAttackCount, lvl); }
    float EidelonMaxHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EidelonMaxHealth, lvl); }
    float LifeExtension(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifeExtension, lvl); }
    Damage EidelonBaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::EidelonBaseDamage, lvl); }
    Damage EidolonDamageSpread(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::EidolonDamageSpread, lvl); }
    Damage EidolonBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::EidolonBonusDamage, lvl); }
    float EidolonBonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EidolonBonusAttackSpeed, lvl); }
    float EidelonBaseMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EidelonBaseMovespeed, lvl); }
    float CreepMaxLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepMaxLevel, lvl); }
    float EidolonMagicResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EidolonMagicResist, lvl); }
    Distance EidolonAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EidolonAttackRange, lvl); }
    float AlliedDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AlliedDamagePct, lvl); }
    float SelfModelscale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfModelscale, lvl); }
    float SpawnOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpawnOffset, lvl); }
    float CurrentHealthPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurrentHealthPct, lvl); }
    float EidolonXpBounty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EidolonXpBounty, lvl); }
    float EidolonGoldBountyMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EidolonGoldBountyMin, lvl); }
    float EidolonGoldBountyMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EidolonGoldBountyMax, lvl); }
    float NonSplittingBountyReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NonSplittingBountyReduction, lvl); }
    float DamageThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
    Duration DamageResetInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageResetInterval, lvl); }
    float EidolonSpawns(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EidolonSpawns, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EidelonBaseDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EidelonMaxHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EnigmaDemonicConversion) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(EnigmaDemonicConversion), "EnigmaDemonicConversion must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class EnigmaEventHorizon : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::EnigmaEventHorizon;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float SpeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedBonus, lvl); }
    float VisionCone(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VisionCone, lvl); }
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
static_assert(sizeof(EnigmaEventHorizon) == sizeof(CAbilityBase) && __is_trivially_copyable(EnigmaEventHorizon), "EnigmaEventHorizon must stay a CAbilityBase-sized trivially copyable wrapper");
class EnigmaGravityWell : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::EnigmaGravityWell;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance MaxDist(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxDist, lvl); }
    Distance MinDist(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinDist, lvl); }
    float DamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReduction, lvl); }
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
static_assert(sizeof(EnigmaGravityWell) == sizeof(CAbilityBase) && __is_trivially_copyable(EnigmaGravityWell), "EnigmaGravityWell must stay a CAbilityBase-sized trivially copyable wrapper");
class EnigmaMalefice : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::EnigmaMalefice;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float Field_FlDuration() const noexcept { return ReadField<float>(schema::FieldId::m_flDuration); } // m_flDuration
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration ShardBonusStunDurationTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardBonusStunDurationTooltip, lvl); }
    float StunInstances(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StunInstances, lvl); }
    float EidolonSpawnsPerTick(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EidolonSpawnsPerTick, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EnigmaMalefice) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(EnigmaMalefice), "EnigmaMalefice must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class EnigmaMidnightPulse : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::EnigmaMidnightPulse;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage BaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseDamage, lvl); }
    float DamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePercent, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamage, lvl); }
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
static_assert(sizeof(EnigmaMidnightPulse) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(EnigmaMidnightPulse), "EnigmaMidnightPulse must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class EnigmaSplittingImage : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::EnigmaSplittingImage;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamageThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
    Duration DamageResetInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageResetInterval, lvl); }
    float EidolonSpawns(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EidolonSpawns, lvl); }
    float NonSplittingBountyReductionTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NonSplittingBountyReductionTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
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
static_assert(sizeof(EnigmaSplittingImage) == sizeof(CAbilityBase) && __is_trivially_copyable(EnigmaSplittingImage), "EnigmaSplittingImage must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
