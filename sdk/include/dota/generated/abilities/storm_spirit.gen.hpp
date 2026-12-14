#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'storm_spirit' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class StormSpiritBallLightning : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::StormSpiritBallLightning;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    bool HasAutoRemnantTalent() const noexcept { return ReadField<bool>(schema::FieldId::m_bHasAutoRemnantTalent); } // m_bHasAutoRemnantTalent
    float AutoRemnantInterval() const noexcept { return ReadField<float>(schema::FieldId::m_fAutoRemnantInterval); } // m_fAutoRemnantInterval
    int32_t ProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iProjectileID); } // m_iProjectileID
    WorldPos StartLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartLocation); } // m_vStartLocation
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    float DistanceAccumulator() const noexcept { return ReadField<float>(schema::FieldId::m_fDistanceAccumulator); } // m_fDistanceAccumulator
    float TalentDistanceAccumulator() const noexcept { return ReadField<float>(schema::FieldId::m_fTalentDistanceAccumulator); } // m_fTalentDistanceAccumulator
    float BallLightningTravelCostBase(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BallLightningTravelCostBase, lvl); }
    float BallLightningTravelCostPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BallLightningTravelCostPercent, lvl); }
    Distance BallLightningAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BallLightningAoe, lvl); }
    float BallLightningMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BallLightningMoveSpeed, lvl); }
    float BallLightningInitialManaPercentage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BallLightningInitialManaPercentage, lvl); }
    float BallLightningInitialManaBase(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BallLightningInitialManaBase, lvl); }
    Distance BallLightningVisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BallLightningVisionRadius, lvl); }
    Duration BlockerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlockerDuration, lvl); }
    Duration ScepterRemnantInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterRemnantInterval, lvl); }
    Duration AutoRemnantIntervalValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AutoRemnantInterval, lvl); }
    [[deprecated("Use AutoRemnantIntervalValue()")]] Duration Special_AutoRemnantInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AutoRemnantInterval, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlockerDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(StormSpiritBallLightning) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(StormSpiritBallLightning), "StormSpiritBallLightning must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class StormSpiritElectricRave : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::StormSpiritElectricRave;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Charges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Charges, lvl); }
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
static_assert(sizeof(StormSpiritElectricRave) == sizeof(CNoTargetAbility) && __is_trivially_copyable(StormSpiritElectricRave), "StormSpiritElectricRave must stay a CNoTargetAbility-sized trivially copyable wrapper");
class StormSpiritElectricVortex : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::StormSpiritElectricVortex;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance RadiusScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusScepter, lvl); }
    Distance ElectricVortexPullDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ElectricVortexPullDistance, lvl); }
    Distance ElectricVortexPullTetherRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ElectricVortexPullTetherRange, lvl); }
    float ElectricVortexSelfSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ElectricVortexSelfSlow, lvl); }
    Duration ElectricVortexSelfSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ElectricVortexSelfSlowDuration, lvl); }
    Duration AbilityDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    Duration EnemyOverloadDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EnemyOverloadDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusScepter, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ElectricVortexSelfSlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ElectricVortexSelfSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(StormSpiritElectricVortex) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(StormSpiritElectricVortex), "StormSpiritElectricVortex must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class StormSpiritGalvanized : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::StormSpiritGalvanized;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float PermaMpPerKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PermaMpPerKill, lvl); }
    float MpPerKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MpPerKill, lvl); }
    Distance Aoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Aoe, lvl); }
    float ChargesPerDeath(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChargesPerDeath, lvl); }
    float LevelDivisor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LevelDivisor, lvl); }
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
static_assert(sizeof(StormSpiritGalvanized) == sizeof(CAbilityBase) && __is_trivially_copyable(StormSpiritGalvanized), "StormSpiritGalvanized must stay a CAbilityBase-sized trivially copyable wrapper");
class StormSpiritOverload : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::StormSpiritOverload;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t AttackIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iAttackIndex); } // m_iAttackIndex
    Distance OverloadAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::OverloadAoe, lvl); }
    float OverloadMoveSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OverloadMoveSlow, lvl); }
    float OverloadAttackSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OverloadAttackSlow, lvl); }
    Damage OverloadDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::OverloadDamage, lvl); }
    Distance ShardActivationRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardActivationRadius, lvl); }
    float ShardActivationCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardActivationCharges, lvl); }
    Duration ShardActivationDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardActivationDuration, lvl); }
    Mana ShardManacost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ShardManacost, lvl); }
    Duration ShardCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardCooldown, lvl); }
    float ShardAttackSpeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardAttackSpeedBonus, lvl); }
    Distance OverloadCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::OverloadCastRange, lvl); }
    float OverloadBounces(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OverloadBounces, lvl); }
    float OverloadDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OverloadDamagePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OverloadDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardActivationRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardActivationDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OverloadMoveSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(StormSpiritOverload) == sizeof(CAbilityBase) && __is_trivially_copyable(StormSpiritOverload), "StormSpiritOverload must stay a CAbilityBase-sized trivially copyable wrapper");
class StormSpiritStaticRemnant : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::StormSpiritStaticRemnant;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance StaticRemnantRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StaticRemnantRadius, lvl); }
    Damage StaticRemnantDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::StaticRemnantDamage, lvl); }
    Distance StaticRemnantDamageRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StaticRemnantDamageRadius, lvl); }
    Duration StaticRemnantDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StaticRemnantDelay, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    bool IsPointTargeted(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::IsPointTargeted, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float StaticRemnantTravelSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StaticRemnantTravelSpeed, lvl); }
    Distance StaticRemnantVisionRadiusDay(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StaticRemnantVisionRadiusDay, lvl); }
    Distance StaticRemnantVisionRadiusNight(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StaticRemnantVisionRadiusNight, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StaticRemnantDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StaticRemnantRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(StormSpiritStaticRemnant) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(StormSpiritStaticRemnant), "StormSpiritStaticRemnant must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
