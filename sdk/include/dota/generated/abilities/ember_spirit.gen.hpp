#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'ember_spirit' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class EmberSpiritActivateFireRemnant : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::EmberSpiritActivateFireRemnant;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t ProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nProjectileID); } // m_nProjectileID
    WorldPos StartLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartLocation); } // m_vStartLocation
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    QAngle ProjectileAngles() const noexcept { return ReadField<QAngle>(schema::FieldId::m_ProjectileAngles); } // m_ProjectileAngles
    Handle RemnantToKill() const noexcept { return ReadField<Handle>(schema::FieldId::m_hRemnantToKill); } // m_hRemnantToKill
    bool ProjectileStarted() const noexcept { return ReadField<bool>(schema::FieldId::m_bProjectileStarted); } // m_bProjectileStarted
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    float SpeedMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedMultiplier, lvl); }
    float MaxCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxCharges, lvl); }
    Duration ChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChargeRestoreTime, lvl); }
    float ScepterManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterManaCost, lvl); }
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
static_assert(sizeof(EmberSpiritActivateFireRemnant) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(EmberSpiritActivateFireRemnant), "EmberSpiritActivateFireRemnant must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class EmberSpiritFireRemnant : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::EmberSpiritFireRemnant;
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
    float SpeedMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedMultiplier, lvl); }
    float ScepterSpeedMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterSpeedMultiplier, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    Distance ScepterRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterRange, lvl); }
    float ScepterMaxCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterMaxCharges, lvl); }
    Distance ShardChargeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardChargeRadius, lvl); }
    float ApplyImmolationToRemnant(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ApplyImmolationToRemnant, lvl); }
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
static_assert(sizeof(EmberSpiritFireRemnant) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(EmberSpiritFireRemnant), "EmberSpiritFireRemnant must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class EmberSpiritFlameGuard : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::EmberSpiritFlameGuard;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance PassiveRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PassiveRadius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance ActiveRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ActiveRadius, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    Duration LingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float ShieldPctAbsorb(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShieldPctAbsorb, lvl); }
    float AbsorbAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbsorbAmount, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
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
static_assert(sizeof(EmberSpiritFlameGuard) == sizeof(CNoTargetAbility) && __is_trivially_copyable(EmberSpiritFlameGuard), "EmberSpiritFlameGuard must stay a CNoTargetAbility-sized trivially copyable wrapper");
class EmberSpiritSearingChains : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::EmberSpiritSearingChains;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    float UnitCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UnitCount, lvl); }
    float RemnantChains(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RemnantChains, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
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
static_assert(sizeof(EmberSpiritSearingChains) == sizeof(CNoTargetAbility) && __is_trivially_copyable(EmberSpiritSearingChains), "EmberSpiritSearingChains must stay a CNoTargetAbility-sized trivially copyable wrapper");
class EmberSpiritSleightOfFist : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::EmberSpiritSleightOfFist;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos CastLoc() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vCastLoc); } // m_vCastLoc
    int32_t HeroesKilled() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nHeroesKilled); } // m_nHeroesKilled
    int32_t FXMarkerIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXMarkerIndex); } // m_nFXMarkerIndex
    Handle DoubleHitEntity() const noexcept { return ReadField<Handle>(schema::FieldId::m_hDoubleHitEntity); } // m_hDoubleHitEntity
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage BonusHeroDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusHeroDamage, lvl); }
    float AttackEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackEffectiveness, lvl); }
    Duration AttackInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AttackInterval, lvl); }
    Damage CreepDamagePenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CreepDamagePenalty, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    float MinEnemiesForDoubleSleight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinEnemiesForDoubleSleight, lvl); }
    Damage SecondAttackDamagePenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SecondAttackDamagePenalty, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHeroDamage, lvl); }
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
static_assert(sizeof(EmberSpiritSleightOfFist) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(EmberSpiritSleightOfFist), "EmberSpiritSleightOfFist must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
