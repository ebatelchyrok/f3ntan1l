#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'clinkz' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class ClinkzBoneAndArrow : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ClinkzBoneAndArrow;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration SkeletonDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SkeletonDuration, lvl); }
    float SkeletonHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonHealth, lvl); }
    float SkeletonHealthTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonHealthTooltip, lvl); }
    float SkeletonBuildingDamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonBuildingDamageReduction, lvl); }
    float AttackRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackRate, lvl); }
    float DamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePercent, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePercent, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SkeletonDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ClinkzBoneAndArrow) == sizeof(CAbilityBase) && __is_trivially_copyable(ClinkzBoneAndArrow), "ClinkzBoneAndArrow must stay a CAbilityBase-sized trivially copyable wrapper");
class ClinkzBurningArmy : public CVectorTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ClinkzBurningArmy;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CVectorTargetAbility::CVectorTargetAbility;
    WorldPos Endpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndpoint); } // m_vEndpoint
    WorldPos SlashDir() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vSlashDir); } // m_vSlashDir
    int32_t DashProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nDashProjectileID); } // m_nDashProjectileID
    WorldPos DashProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vDashProjectileLocation); } // m_vDashProjectileLocation
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    float Count(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Count, lvl); }
    Duration SpawnInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpawnInterval, lvl); }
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
static_assert(sizeof(ClinkzBurningArmy) == sizeof(CVectorTargetAbility) && __is_trivially_copyable(ClinkzBurningArmy), "ClinkzBurningArmy must stay a CVectorTargetAbility-sized trivially copyable wrapper");
class ClinkzBurningBarrage : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::ClinkzBurningBarrage;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos StartPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPos); } // m_vStartPos
    int32_t ArrowProjectile() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iArrowProjectile); } // m_iArrowProjectile
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    float DamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    Distance ProjectileWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileWidth, lvl); }
    float WaveCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WaveCount, lvl); }
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    float ArchersUseBarrage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArchersUseBarrage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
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
static_assert(sizeof(ClinkzBurningBarrage) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(ClinkzBurningBarrage), "ClinkzBurningBarrage must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class ClinkzDeathPact : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ClinkzDeathPact;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    int32_t DevourFirstSlot() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nDevourFirstSlot); } // m_nDevourFirstSlot
    bool GoToTargetPosition() const noexcept { return ReadField<bool>(schema::FieldId::m_bGoToTargetPosition); } // m_bGoToTargetPosition
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    Health HealthGain(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealthGain, lvl); }
    float SkeletonsSpawned(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonsSpawned, lvl); }
    float SpawnSkeletonOnOrigin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpawnSkeletonOnOrigin, lvl); }
    float CreepLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepLevel, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthGain, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ClinkzDeathPact) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ClinkzDeathPact), "ClinkzDeathPact must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class ClinkzEmpty1 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ClinkzEmpty1;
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
static_assert(sizeof(ClinkzEmpty1) == sizeof(CAbilityBase) && __is_trivially_copyable(ClinkzEmpty1), "ClinkzEmpty1 must stay a CAbilityBase-sized trivially copyable wrapper");
class ClinkzInfernalShred : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ClinkzInfernalShred;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float HeroStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HeroStacks, lvl); }
    float SkeletonStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonStacks, lvl); }
    float MaxArmorPiercingPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxArmorPiercingPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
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
static_assert(sizeof(ClinkzInfernalShred) == sizeof(CAbilityBase) && __is_trivially_copyable(ClinkzInfernalShred), "ClinkzInfernalShred must stay a CAbilityBase-sized trivially copyable wrapper");
class ClinkzScepter : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ClinkzScepter;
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
static_assert(sizeof(ClinkzScepter) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ClinkzScepter), "ClinkzScepter must stay a CNoTargetAbility-sized trivially copyable wrapper");
class ClinkzSearingArrows : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::ClinkzSearingArrows;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    Damage DamageBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageBonus, lvl); }
    bool HasMultishot(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::HasMultishot, lvl); }
    float SkeletonDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonDamagePct, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBonus, lvl); }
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
static_assert(sizeof(ClinkzSearingArrows) == sizeof(CAutoCastAbility) && __is_trivially_copyable(ClinkzSearingArrows), "ClinkzSearingArrows must stay a CAutoCastAbility-sized trivially copyable wrapper");
class ClinkzStrafe : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ClinkzStrafe;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float AttackSpeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagneticAttackSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance AttackRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRangeBonus, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance StrafeSkeletonRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StrafeSkeletonRadius, lvl); }
    float ArcherAttackSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcherAttackSpeedPct, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float BlindPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlindPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StrafeSkeletonRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ClinkzStrafe) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ClinkzStrafe), "ClinkzStrafe must stay a CNoTargetAbility-sized trivially copyable wrapper");
class ClinkzTarBomb : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::ClinkzTarBomb;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage ImpactDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpactDamage, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Damage DamageBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageBonus, lvl); }
    Duration GroundDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::GroundDuration, lvl); }
    float SlowMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMovementSpeed, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    bool HasMultishot(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::HasMultishot, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::GroundDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMovementSpeed, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ClinkzTarBomb) == sizeof(CAutoCastAbility) && __is_trivially_copyable(ClinkzTarBomb), "ClinkzTarBomb must stay a CAutoCastAbility-sized trivially copyable wrapper");
class ClinkzWindWalk : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ClinkzWindWalk;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration FadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeTime, lvl); }
    float MoveSpeedBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeedBonusPct, lvl); }
    float SkeletonCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonCount, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float SkeletonOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonOffset, lvl); }
    float SkeletonOffsetMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonOffsetMin, lvl); }
    Duration SkeletonDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SkeletonDuration, lvl); }
    float SkeletonHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonHealth, lvl); }
    float SkeletonHealthTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonHealthTooltip, lvl); }
    float SkeletonBuildingDamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonBuildingDamageReduction, lvl); }
    float AttackRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackRate, lvl); }
    float DamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePercent, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePercent, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ClinkzWindWalk) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ClinkzWindWalk), "ClinkzWindWalk must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
