#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'earth_spirit' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class EarthSpiritBoulderSmash : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::EarthSpiritBoulderSmash;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    int32_t ProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nProjectileID); } // m_nProjectileID
    Handle CursorTarget() const noexcept { return ReadField<Handle>(schema::FieldId::m_hCursorTarget); } // m_hCursorTarget
    bool UsedStone() const noexcept { return ReadField<bool>(schema::FieldId::m_bUsedStone); } // m_bUsedStone
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    bool TargetStone() const noexcept { return ReadField<bool>(schema::FieldId::m_bTargetStone); } // m_bTargetStone
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage RockDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::RockDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance RockSearchAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RockSearchAoe, lvl); }
    float MoveSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlow, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance UnitDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::UnitDistance, lvl); }
    Distance RockDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RockDistance, lvl); }
    float RemnantSmashRadiusTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RemnantSmashRadiusTooltip, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float CreepMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepMultiplier, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RockDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EarthSpiritBoulderSmash) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(EarthSpiritBoulderSmash), "EarthSpiritBoulderSmash must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class EarthSpiritGeomagneticGrip : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::EarthSpiritGeomagneticGrip;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float PullUnitsPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PullUnitsPerSecond, lvl); }
    Damage RockDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::RockDamage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float PullUnitsPerSecondHeroes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PullUnitsPerSecondHeroes, lvl); }
    Distance CastRangeHeroes(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeHeroes, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance TotalPullDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TotalPullDistance, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RockDamage, lvl); }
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
static_assert(sizeof(EarthSpiritGeomagneticGrip) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(EarthSpiritGeomagneticGrip), "EarthSpiritGeomagneticGrip must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class EarthSpiritMagnetize : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::EarthSpiritMagnetize;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance CastRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRadius, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    Duration DamageDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageDuration, lvl); }
    Distance RockSearchRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RockSearchRadius, lvl); }
    Distance RockExplosionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RockExplosionRadius, lvl); }
    Duration DamageInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageInterval, lvl); }
    Duration RockExplosionDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RockExplosionDelay, lvl); }
    Duration SilenceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDuration, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float MagnetizedRocksBuffSelf(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagnetizedRocksBuffSelf, lvl); }
    Duration MagnetizedRocksBuffSelfDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MagnetizedRocksBuffSelfDuration, lvl); }
    Damage MagnetizedRocksBonusSelfDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MagnetizedRocksBonusSelfDamage, lvl); }
    float MagnetizeSelf(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagnetizeSelf, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EarthSpiritMagnetize) == sizeof(CNoTargetAbility) && __is_trivially_copyable(EarthSpiritMagnetize), "EarthSpiritMagnetize must stay a CNoTargetAbility-sized trivially copyable wrapper");
class EarthSpiritPetrify : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::EarthSpiritPetrify;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance Aoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Aoe, lvl); }
    Distance AllyCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AllyCastRange, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(EarthSpiritPetrify) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(EarthSpiritPetrify), "EarthSpiritPetrify must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class EarthSpiritRollingBoulder : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::EarthSpiritRollingBoulder;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    bool OulderSetposBool() const noexcept { return ReadField<bool>(schema::FieldId::m_boulderSetposBool); } // m_boulderSetposBool
    int32_t ProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nProjectileID); } // m_nProjectileID
    WorldPos StartingLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartingLocation); } // m_vStartingLocation
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    WorldPos Dir() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vDir); } // m_vDir
    WorldPos Vel() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vVel); } // m_vVel
    bool UsedStone() const noexcept { return ReadField<bool>(schema::FieldId::m_bUsedStone); } // m_bUsedStone
    bool RolledOverAlliedHero() const noexcept { return ReadField<bool>(schema::FieldId::m_bRolledOverAlliedHero); } // m_bRolledOverAlliedHero
    WorldPos RollDirection() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vRollDirection); } // m_vRollDirection
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration Delay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Delay, lvl); }
    float RockSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RockSpeed, lvl); }
    Distance DistanceValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Distance, lvl); }
    [[deprecated("Use DistanceValue()")]] Distance Special_Distance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Distance, lvl); }
    float RockDistanceMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RockDistanceMultiplier, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration RockBonusDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RockBonusDuration, lvl); }
    float DamageStr(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageStr, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DestroyStone(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DestroyStone, lvl); }
    bool CanRollOverAlliedHeroes(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::CanRollOverAlliedHeroes, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EarthSpiritRollingBoulder) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(EarthSpiritRollingBoulder), "EarthSpiritRollingBoulder must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
