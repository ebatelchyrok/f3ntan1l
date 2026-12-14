#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'bristleback' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class BristlebackBristleback : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::BristlebackBristleback;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration ActivationDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SparkActivationDelay, lvl); }
    float SideDamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SideDamageReduction, lvl); }
    float BackDamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BackDamageReduction, lvl); }
    float SideAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SideAngle, lvl); }
    float BackAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BackAngle, lvl); }
    float QuillReleaseThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::QuillReleaseThreshold, lvl); }
    Duration QuillReleaseInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::QuillReleaseInterval, lvl); }
    Distance GooRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::GooRadius, lvl); }
    Duration ActivationCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActivationCooldown, lvl); }
    Mana ActivationManacost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ActivationManacost, lvl); }
    float ActivationNumQuillSprays(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActivationNumQuillSprays, lvl); }
    Duration ActivationSprayInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActivationSprayInterval, lvl); }
    float ActivationAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActivationAngle, lvl); }
    Distance CastRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeBonus, lvl); }
    float ActivationMovementSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActivationMovementSpeedPct, lvl); }
    float ActivationTurnRatePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActivationTurnRatePct, lvl); }
    float ActivationDisableTurning(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActivationDisableTurning, lvl); }
    float ActivationIgnoreCastAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActivationIgnoreCastAngle, lvl); }
    float ActivationTurnRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActivationTurnRate, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::GooRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BristlebackBristleback) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(BristlebackBristleback), "BristlebackBristleback must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class BristlebackHairball : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::BristlebackHairball;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float QuillStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::QuillStacks, lvl); }
    float GooStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GooStacks, lvl); }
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
static_assert(sizeof(BristlebackHairball) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(BristlebackHairball), "BristlebackHairball must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class BristlebackQuillSpray : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::BristlebackQuillSpray;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Damage QuillBaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::QuillBaseDamage, lvl); }
    float QuillStackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::QuillStackDamage, lvl); }
    Duration QuillStackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::QuillStackDuration, lvl); }
    Damage MaxDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MaxDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::QuillBaseDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::QuillStackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BristlebackQuillSpray) == sizeof(CNoTargetAbility) && __is_trivially_copyable(BristlebackQuillSpray), "BristlebackQuillSpray must stay a CNoTargetAbility-sized trivially copyable wrapper");
class BristlebackViscousNasalGoo : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::BristlebackViscousNasalGoo;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float GooSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GooSpeed, lvl); }
    Duration GooDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::GooDuration, lvl); }
    float BaseArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseArmor, lvl); }
    float ArmorPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorPerStack, lvl); }
    float BaseMoveSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseMoveSlow, lvl); }
    float MoveSlowPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlowPerStack, lvl); }
    float StackLimit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackLimit, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::GooDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseMoveSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BristlebackViscousNasalGoo) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(BristlebackViscousNasalGoo), "BristlebackViscousNasalGoo must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class BristlebackWarpath : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BristlebackWarpath;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamagePerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerStack, lvl); }
    float AspdPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AspdPerStack, lvl); }
    float MoveSpeedPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeedPerStack, lvl); }
    Duration StackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    float MaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStacks, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerStack, lvl); }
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
static_assert(sizeof(BristlebackWarpath) == sizeof(CAbilityBase) && __is_trivially_copyable(BristlebackWarpath), "BristlebackWarpath must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
