#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'ancient_apparition' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class AncientApparitionChillingTouch : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::AncientApparitionChillingTouch;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Distance AttackRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRangeBonus, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float AttacksAsMagic(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttacksAsMagic, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(AncientApparitionChillingTouch) == sizeof(CAutoCastAbility) && __is_trivially_copyable(AncientApparitionChillingTouch), "AncientApparitionChillingTouch must stay a CAutoCastAbility-sized trivially copyable wrapper");
class AncientApparitionColdFeet : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::AncientApparitionColdFeet;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance AreaOfEffect(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AreaOfEffect, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Distance BreakDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BreakDistance, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float Leash(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Leash, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AncientApparitionColdFeet) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(AncientApparitionColdFeet), "AncientApparitionColdFeet must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class AncientApparitionDeathRime : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AncientApparitionDeathRime;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float CastSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastSlow, lvl); }
    float StrengthDecrease(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrengthDecrease, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AncientApparitionDeathRime) == sizeof(CAbilityBase) && __is_trivially_copyable(AncientApparitionDeathRime), "AncientApparitionDeathRime must stay a CAbilityBase-sized trivially copyable wrapper");
class AncientApparitionIceAge : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::AncientApparitionIceAge;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float HealthDegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthDegen, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthDegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AncientApparitionIceAge) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(AncientApparitionIceAge), "AncientApparitionIceAge must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class AncientApparitionIceBlast : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::AncientApparitionIceBlast;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos Target() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTarget); } // m_vTarget
    WorldPos StartPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPos); } // m_vStartPos
    WorldPos LastTempViewer() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vLastTempViewer); } // m_vLastTempViewer
    int32_t TrackerProjectile() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iTrackerProjectile); } // m_iTrackerProjectile
    Distance PathRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PathRadius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance RadiusMin(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusMin, lvl); }
    Distance RadiusGrow(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusGrow, lvl); }
    Distance RadiusMax(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusMax, lvl); }
    Duration FrostbiteDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FrostbiteDuration, lvl); }
    float KillPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KillPct, lvl); }
    Duration ColdFeetStunDurationPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ColdFeetStunDurationPct, lvl); }
    Distance TargetSightRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TargetSightRadius, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PathRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FrostbiteDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::TargetSightRadius, lvl); }
};
static_assert(sizeof(AncientApparitionIceBlast) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(AncientApparitionIceBlast), "AncientApparitionIceBlast must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class AncientApparitionIceBlastRelease : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::AncientApparitionIceBlastRelease;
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
static_assert(sizeof(AncientApparitionIceBlastRelease) == sizeof(CNoTargetAbility) && __is_trivially_copyable(AncientApparitionIceBlastRelease), "AncientApparitionIceBlastRelease must stay a CNoTargetAbility-sized trivially copyable wrapper");
class AncientApparitionIceVortex : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::AncientApparitionIceVortex;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DragSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DragSpeed, lvl); }
    float MovementSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedPct, lvl); }
    float SpellResistPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellResistPct, lvl); }
    Distance VisionAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionAoe, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    Duration VortexDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VortexDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VortexDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AncientApparitionIceVortex) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(AncientApparitionIceVortex), "AncientApparitionIceVortex must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
