#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'techies' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class TechiesFocusedDetonate : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TechiesFocusedDetonate;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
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
static_assert(sizeof(TechiesFocusedDetonate) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TechiesFocusedDetonate), "TechiesFocusedDetonate must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TechiesLandMines : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::TechiesLandMines;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration ActivationDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SparkActivationDelay, lvl); }
    Distance CastRangeScepterBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeScepterBonus, lvl); }
    float ProximityThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProximityThreshold, lvl); }
    float BuildingDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BuildingDamagePct, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    Damage OuterDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::OuterDamage, lvl); }
    Distance MinDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinDistance, lvl); }
    Distance PlacementRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PlacementRadius, lvl); }
    float MresReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MresReduction, lvl); }
    Duration BurnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnDuration, lvl); }
    float TooltipHealthPips(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipHealthPips, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipHealthPips, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TechiesLandMines) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(TechiesLandMines), "TechiesLandMines must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class TechiesMinefieldSign : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::TechiesMinefieldSign;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Handle Sign() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSign); } // m_hSign
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    int32_t FXHammerIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXHammerIndex); } // m_nFXHammerIndex
    Distance TriggerRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TriggerRadius, lvl); }
    Duration Lifetime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Lifetime, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration MinefieldDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinefieldDuration, lvl); }
    Damage ScepterMoveDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ScepterMoveDamage, lvl); }
    float ScepterMoveAmt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterMoveAmt, lvl); }
    float BonusMineDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMineDamagePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterMoveDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TriggerRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinefieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TechiesMinefieldSign) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(TechiesMinefieldSign), "TechiesMinefieldSign must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class TechiesReactiveTazer : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::TechiesReactiveTazer;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    Damage ShardDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ShardDamage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration DisarmDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DisarmDuration, lvl); }
    float BonusMs(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMs, lvl); }
    Distance ExplosionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ExplosionRadius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ExplosionRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TechiesReactiveTazer) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(TechiesReactiveTazer), "TechiesReactiveTazer must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class TechiesReactiveTazerStop : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TechiesReactiveTazerStop;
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
static_assert(sizeof(TechiesReactiveTazerStop) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TechiesReactiveTazerStop), "TechiesReactiveTazerStop must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TechiesRemoteMines : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::TechiesRemoteMines;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Handle RMine() const noexcept { return ReadField<Handle>(schema::FieldId::m_hRMine); } // m_hRMine
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float MaxMines(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxMines, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ActivationTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActivationTime, lvl); }
    Damage DamageScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageScepter, lvl); }
    Distance RadiusScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusScepter, lvl); }
    Distance CastRangeScepterBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeScepterBonus, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    float ModelScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScale, lvl); }
    Duration DetonateDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DetonateDelay, lvl); }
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
static_assert(sizeof(TechiesRemoteMines) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(TechiesRemoteMines), "TechiesRemoteMines must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class TechiesRemoteMinesSelfDetonate : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TechiesRemoteMinesSelfDetonate;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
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
static_assert(sizeof(TechiesRemoteMinesSelfDetonate) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TechiesRemoteMinesSelfDetonate), "TechiesRemoteMinesSelfDetonate must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TechiesSpoonsStash : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TechiesSpoonsStash;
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
static_assert(sizeof(TechiesSpoonsStash) == sizeof(CAbilityBase) && __is_trivially_copyable(TechiesSpoonsStash), "TechiesSpoonsStash must stay a CAbilityBase-sized trivially copyable wrapper");
class TechiesSqueesScope : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TechiesSqueesScope;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float AttackRangeTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackRangeTooltip, lvl); }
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
static_assert(sizeof(TechiesSqueesScope) == sizeof(CAbilityBase) && __is_trivially_copyable(TechiesSqueesScope), "TechiesSqueesScope must stay a CAbilityBase-sized trivially copyable wrapper");
class TechiesStasisTrap : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::TechiesStasisTrap;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Handle Trap() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTrap); } // m_hTrap
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance ActivationRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ActivationRadius, lvl); }
    Duration ExplodeDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ExplodeDelay, lvl); }
    Distance StunRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StunRadius, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float ActivationTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActivationTime, lvl); }
    Duration FadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeTime, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance CastRangeScepterBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeScepterBonus, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ActivationRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TechiesStasisTrap) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(TechiesStasisTrap), "TechiesStasisTrap must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class TechiesStickyBomb : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::TechiesStickyBomb;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Countdown(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Countdown, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float SecondarySlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SecondarySlow, lvl); }
    Duration SecondarySlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SecondarySlowDuration, lvl); }
    Distance ExplosionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ExplosionRadius, lvl); }
    float StunOnExplosion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StunOnExplosion, lvl); }
    Duration ExplosionStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ExplosionStunDuration, lvl); }
    float Acceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Acceleration, lvl); }
    float PreChaseTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PreChaseTime, lvl); }
    float MaxChaseTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxChaseTime, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(TechiesStickyBomb) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(TechiesStickyBomb), "TechiesStickyBomb must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class TechiesSuicide : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::TechiesSuicide;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    uint32_t SuicideKills() const noexcept { return ReadField<uint32_t>(schema::FieldId::m_unSuicideKills); } // m_unSuicideKills
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float HpDmg(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpDmg, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Health HpCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HpCost, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TechiesSuicide) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(TechiesSuicide), "TechiesSuicide must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
