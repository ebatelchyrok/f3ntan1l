#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'abaddon' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class AbaddonAphoticShield : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::AbaddonAphoticShield;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage DamageAbsorb(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageAbsorb, lvl); }
    float AbsorbToDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbsorbToDamage, lvl); }
    Distance AbsorbDamageAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbsorbDamageAoe, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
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
class AbaddonBorrowedTime : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::AbaddonBorrowedTime;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float HpThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpThreshold, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage ImmolateDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImmolateDamage, lvl); }
    Distance ImmolateAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImmolateAoe, lvl); }
    float ImmolateTick(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImmolateTick, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImmolateDamage, lvl); }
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
class AbaddonDeathCoil : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::AbaddonDeathCoil;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = true;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage SelfDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SelfDamage, lvl); }
    Health HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealAmount, lvl); }
    float MissileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MissileSpeed, lvl); }
    Damage TargetDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TargetDamage, lvl); }
    float DamagePercentageOnPerformAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePercentageOnPerformAttack, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float SelfDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfDamagePct, lvl); }
    float DamageHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageHeal, lvl); }
    Distance EffectRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EffectRadius, lvl); }
    float PerformAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PerformAttack, lvl); }
    float Potency(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Potency, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MovementSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfDamage, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EffectRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
class AbaddonFontOfAvernus : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbaddonFontOfAvernus;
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
class AbaddonFrostmourne : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbaddonFrostmourne;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration CurseDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CurseDuration, lvl); }
    float CurseSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurseSlow, lvl); }
    float CurseAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurseAttackSpeed, lvl); }
    float CurseSelfAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurseSelfAttackSpeed, lvl); }
    float CurseSelfAttackSpeedMultiplierTooltipOnly(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurseSelfAttackSpeedMultiplierTooltipOnly, lvl); }
    float CurseDps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurseDps, lvl); }
    float TowerDpsPenaltyPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TowerDpsPenaltyPct, lvl); }
    Duration CurseInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CurseInterval, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CurseDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurseSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
class AbaddonSoulSuck : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbaddonSoulSuck;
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
class AbaddonTheQuickening : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbaddonTheQuickening;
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
class AbaddonWitheringMist : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbaddonWitheringMist;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MinHealReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinHealReductionPct, lvl); }
    float MaxHealReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealReductionPct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinHealReductionPct, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};

} // namespace dota::abilities
