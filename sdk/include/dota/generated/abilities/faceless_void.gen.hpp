#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'faceless_void' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class FacelessVoidBacktrack : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::FacelessVoidBacktrack;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DodgeChancePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DodgeChancePct, lvl); }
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
static_assert(sizeof(FacelessVoidBacktrack) == sizeof(CAbilityBase) && __is_trivially_copyable(FacelessVoidBacktrack), "FacelessVoidBacktrack must stay a CAbilityBase-sized trivially copyable wrapper");
class FacelessVoidChronosphere : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::FacelessVoidChronosphere;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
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
static_assert(sizeof(FacelessVoidChronosphere) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(FacelessVoidChronosphere), "FacelessVoidChronosphere must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class FacelessVoidDistortionField : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::FacelessVoidDistortionField;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance SlowDistanceMax(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SlowDistanceMax, lvl); }
    float AttackProjectileSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackProjectileSlow, lvl); }
    Distance FriendlyHeroDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FriendlyHeroDistance, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowDistanceMax, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(FacelessVoidDistortionField) == sizeof(CAbilityBase) && __is_trivially_copyable(FacelessVoidDistortionField), "FacelessVoidDistortionField must stay a CAbilityBase-sized trivially copyable wrapper");
class FacelessVoidTimeDilation : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::FacelessVoidTimeDilation;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    int32_t AffectedEnemyAbilitiesOnCast() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nAffectedEnemyAbilitiesOnCast); } // m_nAffectedEnemyAbilitiesOnCast
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float AttackSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSlow, lvl); }
    Duration CooldownPercentage(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownPercentage, lvl); }
    Damage BaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseDamage, lvl); }
    float DamagePerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerStack, lvl); }
    float SelfMovespeedTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfMovespeedTooltip, lvl); }
    float SelfAttackspeedTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfAttackspeedTooltip, lvl); }
    float SelfBuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfBuff, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamage, lvl); }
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
static_assert(sizeof(FacelessVoidTimeDilation) == sizeof(CNoTargetAbility) && __is_trivially_copyable(FacelessVoidTimeDilation), "FacelessVoidTimeDilation must stay a CNoTargetAbility-sized trivially copyable wrapper");
class FacelessVoidTimeLock : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::FacelessVoidTimeLock;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration Delay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Delay, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration DurationCreep(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationCreep, lvl); }
    float ChancePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChancePct, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(FacelessVoidTimeLock) == sizeof(CAbilityBase) && __is_trivially_copyable(FacelessVoidTimeLock), "FacelessVoidTimeLock must stay a CAbilityBase-sized trivially copyable wrapper");
class FacelessVoidTimeWalk : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::FacelessVoidTimeWalk;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Handle SourceAbilityForStolen() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceAbilityForStolen); } // m_hSourceAbilityForStolen
    int32_t ProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nProjectileID); } // m_nProjectileID
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    WorldPos StartLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartLocation); } // m_vStartLocation
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration BacktrackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BacktrackDuration, lvl); }
    Duration BacktrackTimeWalkDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BacktrackTimeWalkDuration, lvl); }
    float DodgeChancePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DodgeChancePct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BacktrackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(FacelessVoidTimeWalk) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(FacelessVoidTimeWalk), "FacelessVoidTimeWalk must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class FacelessVoidTimeWalkReverse : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::FacelessVoidTimeWalkReverse;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    int32_t ProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nProjectileID); } // m_nProjectileID
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    WorldPos StartLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartLocation); } // m_vStartLocation
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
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
static_assert(sizeof(FacelessVoidTimeWalkReverse) == sizeof(CNoTargetAbility) && __is_trivially_copyable(FacelessVoidTimeWalkReverse), "FacelessVoidTimeWalkReverse must stay a CNoTargetAbility-sized trivially copyable wrapper");
class FacelessVoidTimeZone : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::FacelessVoidTimeZone;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMoveSpeed, lvl); }
    float BonusCastSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusCastSpeed, lvl); }
    float BonusTurnSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusTurnSpeed, lvl); }
    float BonusProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusProjectileSpeed, lvl); }
    float Yaw(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Yaw, lvl); }
    Duration CooldownAcceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownAcceleration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(FacelessVoidTimeZone) == sizeof(CAbilityBase) && __is_trivially_copyable(FacelessVoidTimeZone), "FacelessVoidTimeZone must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
