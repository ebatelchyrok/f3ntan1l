#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'greevil' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class GreevilBlackHole : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilBlackHole;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance CustomvalPullRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CustomvalPullRadius, lvl); }
    float PullSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PullSpeed, lvl); }
    Distance CustomvalFarRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CustomvalFarRadius, lvl); }
    Distance NearRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::NearRadius, lvl); }
    Damage CustomvalFarDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalFarDamage, lvl); }
    Damage CustomvalNearDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalNearDamage, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalFarDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CustomvalPullRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GreevilBlackHole) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(GreevilBlackHole), "GreevilBlackHole must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class GreevilBladeFury : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilBladeFury;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Damage BladeFuryDamageTick(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BladeFuryDamageTick, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance BladeFuryRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BladeFuryRadius, lvl); }
    Damage CustomvalDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BladeFuryRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GreevilBladeFury) == sizeof(CNoTargetAbility) && __is_trivially_copyable(GreevilBladeFury), "GreevilBladeFury must stay a CNoTargetAbility-sized trivially copyable wrapper");
class GreevilBloodlust : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilBloodlust;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Modelscale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Modelscale_2, lvl); }
    float CustomvalBonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalBonusMovementSpeed, lvl); }
    float CustomvalBonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalBonusAttackSpeed, lvl); }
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
static_assert(sizeof(GreevilBloodlust) == sizeof(CAutoCastAbility) && __is_trivially_copyable(GreevilBloodlust), "GreevilBloodlust must stay a CAutoCastAbility-sized trivially copyable wrapper");
class GreevilColdSnap : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilColdSnap;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage CustomvalInitialDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalInitialDamage, lvl); }
    Duration FreezeDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FreezeDuration, lvl); }
    Duration FreezeCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FreezeCooldown, lvl); }
    Damage CustomvalDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalDamage, lvl); }
    Damage DamageTrigger(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageTrigger, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalInitialDamage, lvl); }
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
static_assert(sizeof(GreevilColdSnap) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(GreevilColdSnap), "GreevilColdSnap must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class GreevilDecrepify : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilDecrepify;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float CustomvalSpellDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalSpellDamagePct, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    Duration CustomvalDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CustomvalDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalSpellDamagePct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CustomvalDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GreevilDecrepify) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(GreevilDecrepify), "GreevilDecrepify must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class GreevilDiabolicEdict : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilDiabolicEdict;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float NumExplosions(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NumExplosions, lvl); }
    Damage CustomvalDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalDamage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalDamage, lvl); }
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
static_assert(sizeof(GreevilDiabolicEdict) == sizeof(CNoTargetAbility) && __is_trivially_copyable(GreevilDiabolicEdict), "GreevilDiabolicEdict must stay a CNoTargetAbility-sized trivially copyable wrapper");
class GreevilEchoSlam : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilEchoSlam;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance EchoSlamDamageRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EchoSlamDamageRange, lvl); }
    Distance EchoSlamEchoSearchRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EchoSlamEchoSearchRange, lvl); }
    Distance EchoSlamEchoRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EchoSlamEchoRange, lvl); }
    Damage CustomvalEchoDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalEchoDamage, lvl); }
    Damage CustomvalDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EchoSlamDamageRange, lvl); }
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
static_assert(sizeof(GreevilEchoSlam) == sizeof(CNoTargetAbility) && __is_trivially_copyable(GreevilEchoSlam), "GreevilEchoSlam must stay a CNoTargetAbility-sized trivially copyable wrapper");
class GreevilFatalBonds : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilFatalBonds;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float Count(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Count, lvl); }
    float CustomvalDmgSharePercentage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalDmgSharePercentage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance SearchAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SearchAoe, lvl); }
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
static_assert(sizeof(GreevilFatalBonds) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(GreevilFatalBonds), "GreevilFatalBonds must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class GreevilFleshGolem : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilFleshGolem;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage CustomvalBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalBonusDamage, lvl); }
    float CustomvalArmorBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalArmorBonus, lvl); }
    float HealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalBonusDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GreevilFleshGolem) == sizeof(CNoTargetAbility) && __is_trivially_copyable(GreevilFleshGolem), "GreevilFleshGolem must stay a CNoTargetAbility-sized trivially copyable wrapper");
class GreevilHook : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilHook;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    float HookSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HookSpeed, lvl); }
    Distance HookWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HookWidth, lvl); }
    Distance HookDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HookDistance, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    Damage CustomvalDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GreevilHook) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(GreevilHook), "GreevilHook must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class GreevilIceWall : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilIceWall;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration CustomvalDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CustomvalDuration, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float CustomvalDamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalDamagePerSecond, lvl); }
    Distance WallPlaceDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::WallPlaceDistance, lvl); }
    float NumWallElements(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NumWallElements, lvl); }
    float WallElementSpacing(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WallElementSpacing, lvl); }
    Distance WallElementRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::WallElementRadius, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalDamagePerSecond, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::WallElementRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CustomvalDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GreevilIceWall) == sizeof(CNoTargetAbility) && __is_trivially_copyable(GreevilIceWall), "GreevilIceWall must stay a CNoTargetAbility-sized trivially copyable wrapper");
class GreevilLagunaBlade : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilLagunaBlade;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage CustomvalDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalDamage, lvl); }
    Duration DamageDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageDelay, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalDamage, lvl); }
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
static_assert(sizeof(GreevilLagunaBlade) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(GreevilLagunaBlade), "GreevilLagunaBlade must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class GreevilLeechSeed : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilLeechSeed;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DamageInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageInterval, lvl); }
    Damage CustomvalLeechDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalLeechDamage, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalLeechDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GreevilLeechSeed) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(GreevilLeechSeed), "GreevilLeechSeed must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class GreevilMagicMissile : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilMagicMissile;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float MagicMissileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicMissileSpeed, lvl); }
    float MagicMissileStun(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicMissileStun, lvl); }
    Damage CustomvalDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalDamage, lvl); }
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
static_assert(sizeof(GreevilMagicMissile) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(GreevilMagicMissile), "GreevilMagicMissile must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class GreevilMaledict : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilMaledict;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage CustomvalBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalBonusDamage, lvl); }
    float BonusDamageThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamageThreshold, lvl); }
    float Ticks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Ticks, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalBonusDamage, lvl); }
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
static_assert(sizeof(GreevilMaledict) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(GreevilMaledict), "GreevilMaledict must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class GreevilMinibossSight : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::GreevilMinibossSight;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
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
static_assert(sizeof(GreevilMinibossSight) == sizeof(CAbilityBase) && __is_trivially_copyable(GreevilMinibossSight), "GreevilMinibossSight must stay a CAbilityBase-sized trivially copyable wrapper");
class GreevilNaturesAttendants : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilNaturesAttendants;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration HealInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HealInterval, lvl); }
    Health CustomvalHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::CustomvalHeal, lvl); }
    float WispCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WispCount, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealInterval, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GreevilNaturesAttendants) == sizeof(CNoTargetAbility) && __is_trivially_copyable(GreevilNaturesAttendants), "GreevilNaturesAttendants must stay a CNoTargetAbility-sized trivially copyable wrapper");
class GreevilPhantomStrike : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilPhantomStrike;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float CustomvalBonusAttacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalBonusAttacks, lvl); }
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
static_assert(sizeof(GreevilPhantomStrike) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(GreevilPhantomStrike), "GreevilPhantomStrike must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class GreevilPoisonNova : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilPoisonNova;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance StartRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StartRadius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage CustomvalDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalDamage, lvl); }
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
static_assert(sizeof(GreevilPoisonNova) == sizeof(CNoTargetAbility) && __is_trivially_copyable(GreevilPoisonNova), "GreevilPoisonNova must stay a CNoTargetAbility-sized trivially copyable wrapper");
class GreevilPurification : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilPurification;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Health CustomvalHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::CustomvalHeal, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalHeal, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GreevilPurification) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(GreevilPurification), "GreevilPurification must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class GreevilRot : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilRot;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
    Distance RotRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RotRadius, lvl); }
    float RotTick(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RotTick, lvl); }
    float RotSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RotSlow, lvl); }
    Damage CustomvalDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RotRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RotSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GreevilRot) == sizeof(CToggleAbility) && __is_trivially_copyable(GreevilRot), "GreevilRot must stay a CToggleAbility-sized trivially copyable wrapper");
class GreevilShadowStrike : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilShadowStrike;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage CustomvalStrikeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalStrikeDamage, lvl); }
    Damage CustomvalDurationDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalDurationDamage, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalStrikeDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GreevilShadowStrike) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(GreevilShadowStrike), "GreevilShadowStrike must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class GreevilShadowWave : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilShadowWave;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance BounceRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BounceRadius, lvl); }
    Distance DamageRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DamageRadius, lvl); }
    float MaxTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxTargets, lvl); }
    Damage CustomvalDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BounceRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::MaxTargets, lvl); }
};
static_assert(sizeof(GreevilShadowWave) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(GreevilShadowWave), "GreevilShadowWave must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class GreevilTimeLock : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::GreevilTimeLock;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ChancePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChancePct, lvl); }
    Damage CustomvalBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CustomvalBonusDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CustomvalBonusDamage, lvl); }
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
static_assert(sizeof(GreevilTimeLock) == sizeof(CAbilityBase) && __is_trivially_copyable(GreevilTimeLock), "GreevilTimeLock must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
