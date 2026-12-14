#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'furion' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class FurionArborealMight : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::FurionArborealMight;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance AreaOfEffect(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AreaOfEffect, lvl); }
    float MaxTrees(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxTrees, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float TreesPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreesPerStack, lvl); }
    float DamagePerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerStack, lvl); }
    float ArmorPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorPerStack, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerStack, lvl); }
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
static_assert(sizeof(FurionArborealMight) == sizeof(CNoTargetAbility) && __is_trivially_copyable(FurionArborealMight), "FurionArborealMight must stay a CNoTargetAbility-sized trivially copyable wrapper");
class FurionCurseOfTheForest : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::FurionCurseOfTheForest;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float TreantDamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreantDamagePerSecond, lvl); }
    float TreantSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreantSlow, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(FurionCurseOfTheForest) == sizeof(CAbilityBase) && __is_trivially_copyable(FurionCurseOfTheForest), "FurionCurseOfTheForest must stay a CAbilityBase-sized trivially copyable wrapper");
class FurionFecundity : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::FurionFecundity;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration TreeSproutDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TreeSproutDelay, lvl); }
    Duration TreeDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TreeDuration, lvl); }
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
static_assert(sizeof(FurionFecundity) == sizeof(CAbilityBase) && __is_trivially_copyable(FurionFecundity), "FurionFecundity must stay a CAbilityBase-sized trivially copyable wrapper");
class FurionForceOfNature : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::FurionForceOfNature;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance AreaOfEffect(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AreaOfEffect, lvl); }
    float MaxTreants(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxTreants, lvl); }
    Duration TreantDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TreantDuration, lvl); }
    float TreantHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreantHealth, lvl); }
    Damage TreantDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TreantDamage, lvl); }
    Damage TreantBonusHeroDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TreantBonusHeroDamage, lvl); }
    float TreantArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreantArmor, lvl); }
    float TreantMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreantMovespeed, lvl); }
    float TreantVisionDay(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreantVisionDay, lvl); }
    float TreantVisionNight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreantVisionNight, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float TreantGoldBountyMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreantGoldBountyMin, lvl); }
    float TreantGoldBountyMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreantGoldBountyMax, lvl); }
    float TreantXpBounty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreantXpBounty, lvl); }
    float Treewalking(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Treewalking, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreantDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreantHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TreantDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(FurionForceOfNature) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(FurionForceOfNature), "FurionForceOfNature must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class FurionGreaterSprout : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::FurionGreaterSprout;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    Distance VisionRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRange, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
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
static_assert(sizeof(FurionGreaterSprout) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(FurionGreaterSprout), "FurionGreaterSprout must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class FurionHedgerow : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::FurionHedgerow;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance HedgeWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HedgeWidth, lvl); }
    Distance HedgeLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HedgeLength, lvl); }
    Distance HedgeRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HedgeRange, lvl); }
    float MaxHits(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHits, lvl); }
    float MovementSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowPct, lvl); }
    float DamagePerTick(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerTick, lvl); }
    Duration DamageTickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageTickInterval, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(FurionHedgerow) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(FurionHedgerow), "FurionHedgerow must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class FurionSpiritOfTheForest : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::FurionSpiritOfTheForest;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamagePerTreePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerTreePct, lvl); }
    Distance RadiusBase(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusBase, lvl); }
    float Multiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Multiplier, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerTreePct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusBase, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(FurionSpiritOfTheForest) == sizeof(CAbilityBase) && __is_trivially_copyable(FurionSpiritOfTheForest), "FurionSpiritOfTheForest must stay a CAbilityBase-sized trivially copyable wrapper");
class FurionSprout : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::FurionSprout;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    int32_t ShardCount() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iShardCount); } // m_iShardCount
    Handle SourceAbility() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceAbility); } // m_hSourceAbility
    Distance VisionRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRange, lvl); }
    Damage SproutDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SproutDamage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance SproutDamageRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SproutDamageRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SproutDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SproutDamageRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(FurionSprout) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(FurionSprout), "FurionSprout must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class FurionTeleportation : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::FurionTeleportation;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t FXIndexStart() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexStart); } // m_nFXIndexStart
    int32_t FXIndexEnd() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexEnd); } // m_nFXIndexEnd
    int32_t FXIndexEndTeam() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexEndTeam); } // m_nFXIndexEndTeam
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float Barrier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Barrier, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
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
static_assert(sizeof(FurionTeleportation) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(FurionTeleportation), "FurionTeleportation must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class FurionWrathOfNature : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::FurionWrathOfNature;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float MaxTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxTargets, lvl); }
    float DamagePercentAdd(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePercentAdd, lvl); }
    Duration JumpDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::JumpDelay, lvl); }
    Damage KillDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::KillDamage, lvl); }
    Duration KillDamageDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KillDamageDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration ScepterMinEntangleDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterMinEntangleDuration, lvl); }
    Duration ScepterMaxEntangleDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterMaxEntangleDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KillDamageDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::MaxTargets, lvl); }
};
static_assert(sizeof(FurionWrathOfNature) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(FurionWrathOfNature), "FurionWrathOfNature must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
