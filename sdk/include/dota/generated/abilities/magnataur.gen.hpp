#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'magnataur' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class MagnataurEmpower : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::MagnataurEmpower;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float ShouldSelfCast(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShouldSelfCast, lvl); }
    Duration EmpowerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EmpowerDuration, lvl); }
    float BonusDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePct, lvl); }
    float CleaveDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CleaveDamagePct, lvl); }
    Distance CleaveStartingWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CleaveStartingWidth, lvl); }
    Distance CleaveEndingWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CleaveEndingWidth, lvl); }
    Distance CleaveDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CleaveDistance, lvl); }
    Distance SecondaryCleaveDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SecondaryCleaveDistance, lvl); }
    float SelfMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfMultiplier, lvl); }
    float AlwaysOn(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AlwaysOn, lvl); }
    Duration SelfMultiplierBonusStackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SelfMultiplierBonusStackDuration, lvl); }
    float SelfMultiplierBonusMaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfMultiplierBonusMaxStacks, lvl); }
    float SelfMultiplierBonusPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfMultiplierBonusPerStack, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EmpowerDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MagnataurEmpower) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(MagnataurEmpower), "MagnataurEmpower must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class MagnataurGreaterShockwave : public CVectorTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MagnataurGreaterShockwave;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CVectorTargetAbility::CVectorTargetAbility;
    Distance Length(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Length, lvl); }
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
static_assert(sizeof(MagnataurGreaterShockwave) == sizeof(CVectorTargetAbility) && __is_trivially_copyable(MagnataurGreaterShockwave), "MagnataurGreaterShockwave must stay a CVectorTargetAbility-sized trivially copyable wrapper");
class MagnataurHornToss : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MagnataurHornToss;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration AirDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AirDuration, lvl); }
    float AirHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AirHeight, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float PullOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PullOffset, lvl); }
    float DestinationOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DestinationOffset, lvl); }
    float PullAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PullAngle, lvl); }
    float HornTossSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HornTossSlowPct, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AirDuration, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HornTossSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MagnataurHornToss) == sizeof(CNoTargetAbility) && __is_trivially_copyable(MagnataurHornToss), "MagnataurHornToss must stay a CNoTargetAbility-sized trivially copyable wrapper");
class MagnataurReversePolarity : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MagnataurReversePolarity;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    WorldPos PullLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vPullLocation); } // m_vPullLocation
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance PullRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PullRadius, lvl); }
    Damage PolarityDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::PolarityDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance PushRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PushRadius, lvl); }
    Distance MaxKnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxKnockbackDistance, lvl); }
    float KnockbackHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KnockbackHeight, lvl); }
    Duration HeroStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HeroStunDuration, lvl); }
    Duration PullDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PullDuration, lvl); }
    Duration StatBuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StatBuffDuration, lvl); }
    float StatsPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatsPerStack, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PolarityDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PullRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HeroStunDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MagnataurReversePolarity) == sizeof(CNoTargetAbility) && __is_trivially_copyable(MagnataurReversePolarity), "MagnataurReversePolarity must stay a CNoTargetAbility-sized trivially copyable wrapper");
class MagnataurShockwave : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::MagnataurShockwave;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    int32_t ReturnDamagePct() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nReturnDamagePct); } // m_nReturnDamagePct
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    float ShockSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShockSpeed, lvl); }
    Distance ShockWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShockWidth, lvl); }
    Damage ShockDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ShockDamage, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration PullDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PullDuration, lvl); }
    Distance PullDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PullDistance, lvl); }
    float MaxLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLevel, lvl); }
    Duration BasicSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BasicSlowDuration, lvl); }
    float ReturnDamagePctValue(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReturnDamagePct, lvl); }
    [[deprecated("Use ReturnDamagePctValue()")]] float Special_ReturnDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReturnDamagePct, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Distance ReturnShockwaveBonusDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ReturnShockwaveBonusDistance, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShockDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MagnataurShockwave) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(MagnataurShockwave), "MagnataurShockwave must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class MagnataurSkewer : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MagnataurSkewer;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t TargetsHit() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTargetsHit); } // m_nTargetsHit
    int32_t ProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nProjectileID); } // m_nProjectileID
    int32_t VisibleTargetCount() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nVisibleTargetCount); } // m_nVisibleTargetCount
    float LastTerrainObstructionHitTime() const noexcept { return ReadField<float>(schema::FieldId::m_flLastTerrainObstructionHitTime); } // m_flLastTerrainObstructionHitTime
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    float SkewerSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkewerSpeed, lvl); }
    Distance SkewerRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SkewerRadius, lvl); }
    Damage SkewerDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SkewerDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPct, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float DamageDistancePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageDistancePct, lvl); }
    Distance TreeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TreeRadius, lvl); }
    Damage TreeHitDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TreeHitDamage, lvl); }
    Damage CliffHitDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CliffHitDamage, lvl); }
    Duration TerrainHitCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TerrainHitCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkewerDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SkewerRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MagnataurSkewer) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MagnataurSkewer), "MagnataurSkewer must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class MagnataurSolidCore : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MagnataurSolidCore;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float KnockbackReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KnockbackReduction, lvl); }
    float SlowResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistance, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistance, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MagnataurSolidCore) == sizeof(CAbilityBase) && __is_trivially_copyable(MagnataurSolidCore), "MagnataurSolidCore must stay a CAbilityBase-sized trivially copyable wrapper");
class MagnusMagneticHorn : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MagnusMagneticHorn;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration PullDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PullDuration, lvl); }
    Distance PullDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PullDistance, lvl); }
    Distance PullRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PullRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PullRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PullDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MagnusMagneticHorn) == sizeof(CAbilityBase) && __is_trivially_copyable(MagnusMagneticHorn), "MagnusMagneticHorn must stay a CAbilityBase-sized trivially copyable wrapper");
class MagnusStrengthOfJoelrak : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MagnusStrengthOfJoelrak;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float StrengthPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrengthPerStack, lvl); }
    float MaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStacks, lvl); }
    Duration StackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MagnusStrengthOfJoelrak) == sizeof(CAbilityBase) && __is_trivially_copyable(MagnusStrengthOfJoelrak), "MagnusStrengthOfJoelrak must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
