#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'leshrac' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class LeshracChronopticNourishment : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LeshracChronopticNourishment;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float ManaPctPerHit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaPctPerHit, lvl); }
    float CreepPenaltyReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepPenaltyReductionPct, lvl); }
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
static_assert(sizeof(LeshracChronopticNourishment) == sizeof(CAbilityBase) && __is_trivially_copyable(LeshracChronopticNourishment), "LeshracChronopticNourishment must stay a CAbilityBase-sized trivially copyable wrapper");
class LeshracDefilement : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LeshracDefilement;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float AoePerInt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AoePerInt, lvl); }
    Distance CurrentAoeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CurrentAoeBonus, lvl); }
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
static_assert(sizeof(LeshracDefilement) == sizeof(CAbilityBase) && __is_trivially_copyable(LeshracDefilement), "LeshracDefilement must stay a CAbilityBase-sized trivially copyable wrapper");
class LeshracDiabolicEdict : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LeshracDiabolicEdict;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float NumExplosions(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NumExplosions, lvl); }
    float TowerBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TowerBonus, lvl); }
    bool AffectsBuildings(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::AffectsBuildings, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Targets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Targets, lvl); }
    Duration AbilityDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::Targets, lvl); }
};
static_assert(sizeof(LeshracDiabolicEdict) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LeshracDiabolicEdict), "LeshracDiabolicEdict must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LeshracGreaterLightningStorm : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LeshracGreaterLightningStorm;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SelfMovementSpeedBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfMovementSpeedBonusPct, lvl); }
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
static_assert(sizeof(LeshracGreaterLightningStorm) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LeshracGreaterLightningStorm), "LeshracGreaterLightningStorm must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LeshracLightningStorm : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::LeshracLightningStorm;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float JumpCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::JumpCount, lvl); }
    Duration JumpDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::JumpDelay, lvl); }
    float MovespeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float BounceTwice(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BounceTwice, lvl); }
    Duration PulseNovaLightningInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PulseNovaLightningInterval, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LeshracLightningStorm) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(LeshracLightningStorm), "LeshracLightningStorm must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class LeshracPulseNova : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::LeshracPulseNova;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float ManaCostPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaCostPerSecond, lvl); }
    float DamageResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageResistance, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(LeshracPulseNova) == sizeof(CToggleAbility) && __is_trivially_copyable(LeshracPulseNova), "LeshracPulseNova must stay a CToggleAbility-sized trivially copyable wrapper");
class LeshracSplitEarth : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::LeshracSplitEarth;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    float ShardMaxCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardMaxCount, lvl); }
    Distance ShardRadiusIncrease(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardRadiusIncrease, lvl); }
    Duration ShardSecondaryDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardSecondaryDelay, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration Delay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Delay, lvl); }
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
static_assert(sizeof(LeshracSplitEarth) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(LeshracSplitEarth), "LeshracSplitEarth must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
