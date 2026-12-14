#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'shredder' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class ShredderChakram : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShredderChakram;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos EndLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndLocation); } // m_vEndLocation
    float ZCoord() const noexcept { return ReadField<float>(schema::FieldId::m_fZCoord); } // m_fZCoord
    bool IsReturning() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsReturning); } // m_bIsReturning
    int32_t ProjectileIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nProjectileIndex); } // m_nProjectileIndex
    Handle Thinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker); } // m_hThinker
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    int32_t FXIndexB() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexB); } // m_nFXIndexB
    int32_t FXIndexC() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexC); } // m_nFXIndexC
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Damage PassDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::PassDamage, lvl); }
    Duration CastpointScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CastpointScepter, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Duration DamageInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageInterval, lvl); }
    Distance BreakDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BreakDistance, lvl); }
    float ManaPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaPerSecond, lvl); }
    Duration PassSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PassSlowDuration, lvl); }
    float SlowHealthPercentage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowHealthPercentage, lvl); }
    float SecondChakram(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SecondChakram, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PassDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowHealthPercentage, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PassSlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ShredderChakram) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(ShredderChakram), "ShredderChakram must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class ShredderChakram2 : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShredderChakram2;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Damage PassDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::PassDamage, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float DamagePenaltyTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePenaltyTooltip, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Duration DamageInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageInterval, lvl); }
    Distance BreakDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BreakDistance, lvl); }
    float ManaPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaPerSecond, lvl); }
    Duration PassSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PassSlowDuration, lvl); }
    float SlowHealthPercentage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowHealthPercentage, lvl); }
    Damage ScepterBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ScepterBonusDamage, lvl); }
    float SecondChakram(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SecondChakram, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PassDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowHealthPercentage, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PassSlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ShredderChakram2) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(ShredderChakram2), "ShredderChakram2 must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class ShredderExposureTherapy : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ShredderExposureTherapy;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Mana ManaRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaRestore, lvl); }
    Health HealthRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealthRestore, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRestore, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ShredderExposureTherapy) == sizeof(CAbilityBase) && __is_trivially_copyable(ShredderExposureTherapy), "ShredderExposureTherapy must stay a CAbilityBase-sized trivially copyable wrapper");
class ShredderFlamethrower : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShredderFlamethrower;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance Width(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Width, lvl); }
    Distance Length(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Length, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float MoveSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlowPct, lvl); }
    float BuildingDmgPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BuildingDmgPct, lvl); }
    Duration DebuffLingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffLingerDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ShredderFlamethrower) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ShredderFlamethrower), "ShredderFlamethrower must stay a CNoTargetAbility-sized trivially copyable wrapper");
class ShredderReactiveArmor : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ShredderReactiveArmor;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BonusHpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpRegen, lvl); }
    float StackLimit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackLimit, lvl); }
    Duration StackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    float StacksPerHeroAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StacksPerHeroAttack, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float InitialShield(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InitialShield, lvl); }
    float ShieldPerSec(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShieldPerSec, lvl); }
    float ShieldPerSecPerEnemy(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShieldPerSecPerEnemy, lvl); }
    float MaxShield(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxShield, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance ExplosionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ExplosionRadius, lvl); }
    float BaseExplosion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseExplosion, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ShredderReactiveArmor) == sizeof(CAbilityBase) && __is_trivially_copyable(ShredderReactiveArmor), "ShredderReactiveArmor must stay a CAbilityBase-sized trivially copyable wrapper");
class ShredderReturnChakram : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShredderReturnChakram;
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
static_assert(sizeof(ShredderReturnChakram) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ShredderReturnChakram), "ShredderReturnChakram must stay a CNoTargetAbility-sized trivially copyable wrapper");
class ShredderReturnChakram2 : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShredderReturnChakram2;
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
static_assert(sizeof(ShredderReturnChakram2) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ShredderReturnChakram2), "ShredderReturnChakram2 must stay a CNoTargetAbility-sized trivially copyable wrapper");
class ShredderTimberChain : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShredderTimberChain;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos ProjectileVelocity() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileVelocity); } // m_vProjectileVelocity
    WorldPos CasterStartingLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vCasterStartingLocation); } // m_vCasterStartingLocation
    bool Retract() const noexcept { return ReadField<bool>(schema::FieldId::m_bRetract); } // m_bRetract
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance ChainRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ChainRadius, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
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
static_assert(sizeof(ShredderTimberChain) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(ShredderTimberChain), "ShredderTimberChain must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class ShredderTwistedChakram : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShredderTwistedChakram;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Spread(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Spread, lvl); }
    Duration MinThrowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinThrowDuration, lvl); }
    Duration MaxThrowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxThrowDuration, lvl); }
    Distance MinTargetDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinTargetDistance, lvl); }
    Distance MaxTargetDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxTargetDistance, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Duration PassSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PassSlowDuration, lvl); }
    float SlowHealthPercentage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowHealthPercentage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowHealthPercentage, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinThrowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ShredderTwistedChakram) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(ShredderTwistedChakram), "ShredderTwistedChakram must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class ShredderWhirlingDeath : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShredderWhirlingDeath;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float TreeDamageScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreeDamageScale, lvl); }
    Damage WhirlingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::WhirlingDamage, lvl); }
    Distance WhirlingRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::WhirlingRadius, lvl); }
    float WhirlingTick(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WhirlingTick, lvl); }
    float StatLossPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatLossPct, lvl); }
    float StatLossUniv(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatLossUniv, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreeDamageScale, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::WhirlingRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ShredderWhirlingDeath) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ShredderWhirlingDeath), "ShredderWhirlingDeath must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
