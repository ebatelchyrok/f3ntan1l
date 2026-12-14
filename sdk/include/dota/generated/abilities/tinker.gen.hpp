#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'tinker' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class TinkerDefenseMatrix : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::Tinker_DefenseMatrix;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageAbsorb(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageAbsorb, lvl); }
    float StatusResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResistance, lvl); }
    Duration BarrierDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BarrierDuration, lvl); }
    Duration CooldownReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReduction, lvl); }
    Distance FlickerRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FlickerRange, lvl); }
    float FlickerAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FlickerAngle, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BarrierDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TinkerDefenseMatrix) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(TinkerDefenseMatrix), "TinkerDefenseMatrix must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class TinkerEureka : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TinkerEureka;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float IntPerOneCdr(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntPerOneCdr, lvl); }
    float OnePercentTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OnePercentTooltip, lvl); }
    float MaxCdr(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxCdr, lvl); }
    Duration ItemCooldownTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ItemCooldownTooltip, lvl); }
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
static_assert(sizeof(TinkerEureka) == sizeof(CAbilityBase) && __is_trivially_copyable(TinkerEureka), "TinkerEureka must stay a CAbilityBase-sized trivially copyable wrapper");
class TinkerHeatSeekingMissile : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TinkerHeatSeekingMissile;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    int32_t TargetsKilled() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTargetsKilled); } // m_nTargetsKilled
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    float Targets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Targets, lvl); }
    Distance RadiusExplosion(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusExplosion, lvl); }
    float SplashPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SplashPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::Targets, lvl); }
};
static_assert(sizeof(TinkerHeatSeekingMissile) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TinkerHeatSeekingMissile), "TinkerHeatSeekingMissile must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TinkerInnateKeenTeleportGoldOnDeath : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TinkerInnateKeenTeleportGoldOnDeath;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float GoldOnDeath(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldOnDeath, lvl); }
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
static_assert(sizeof(TinkerInnateKeenTeleportGoldOnDeath) == sizeof(CAbilityBase) && __is_trivially_copyable(TinkerInnateKeenTeleportGoldOnDeath), "TinkerInnateKeenTeleportGoldOnDeath must stay a CAbilityBase-sized trivially copyable wrapper");
class TinkerInnateKeenTeleportXpOnDeath : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TinkerInnateKeenTeleportXpOnDeath;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float XpOnDeath(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::XpOnDeath, lvl); }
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
static_assert(sizeof(TinkerInnateKeenTeleportXpOnDeath) == sizeof(CAbilityBase) && __is_trivially_copyable(TinkerInnateKeenTeleportXpOnDeath), "TinkerInnateKeenTeleportXpOnDeath must stay a CAbilityBase-sized trivially copyable wrapper");
class TinkerShrinkRay : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::TinkerShrinkRay;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float ScaleReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScaleReduction, lvl); }
    float HealthReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthReduction, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStacks, lvl); }
    Distance RadiusExplosion(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusExplosion, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthReduction, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusExplosion, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TinkerShrinkRay) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(TinkerShrinkRay), "TinkerShrinkRay must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class TinkerWarpGrenade : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::TinkerWarpGrenade;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance MaxDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxDistance, lvl); }
    float WarpDistanceFactor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarpDistanceFactor, lvl); }
    float WarpDistancePctTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarpDistancePctTooltip, lvl); }
    float RangeReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RangeReduction, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float MovementSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TinkerWarpGrenade) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(TinkerWarpGrenade), "TinkerWarpGrenade must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
