#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'ursa' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class UrsaBearDown : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::UrsaBearDown;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DebuffAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DebuffAmp, lvl); }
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
static_assert(sizeof(UrsaBearDown) == sizeof(CAbilityBase) && __is_trivially_copyable(UrsaBearDown), "UrsaBearDown must stay a CAbilityBase-sized trivially copyable wrapper");
class UrsaEarthshock : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::UrsaEarthshock;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance ShockRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShockRadius, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Distance HopDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HopDistance, lvl); }
    Duration HopDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HopDuration, lvl); }
    float HopHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HopHeight, lvl); }
    Duration ShardEnrageDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardEnrageDuration, lvl); }
    float FurySwipeStacksOnHit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FurySwipeStacksOnHit, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShockRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HopDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UrsaEarthshock) == sizeof(CNoTargetAbility) && __is_trivially_copyable(UrsaEarthshock), "UrsaEarthshock must stay a CNoTargetAbility-sized trivially copyable wrapper");
class UrsaEnrage : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::UrsaEnrage;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReduction, lvl); }
    float StatusResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResistance, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance AoeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AoeRadius, lvl); }
    Damage DamageIncrease(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageIncrease, lvl); }
    Duration DamageIncreaseDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageIncreaseDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageIncrease, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AoeRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UrsaEnrage) == sizeof(CNoTargetAbility) && __is_trivially_copyable(UrsaEnrage), "UrsaEnrage must stay a CNoTargetAbility-sized trivially copyable wrapper");
class UrsaFurySwipes : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::UrsaFurySwipes;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusResetTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusResetTime, lvl); }
    float BonusResetTimeRoshan(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusResetTimeRoshan, lvl); }
    float DamagePerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerStack, lvl); }
    float StunStackCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StunStackCount, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerStack, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UrsaFurySwipes) == sizeof(CAbilityBase) && __is_trivially_copyable(UrsaFurySwipes), "UrsaFurySwipes must stay a CAbilityBase-sized trivially copyable wrapper");
class UrsaMaul : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::UrsaMaul;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float HealthAsDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthAsDamagePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthAsDamagePct, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthAsDamagePct, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UrsaMaul) == sizeof(CAbilityBase) && __is_trivially_copyable(UrsaMaul), "UrsaMaul must stay a CAbilityBase-sized trivially copyable wrapper");
class UrsaOverpower : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::UrsaOverpower;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float MaxAttacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxAttacks, lvl); }
    float AttackSpeedBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedBonusPct, lvl); }
    float SlowResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResist, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResist, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(UrsaOverpower) == sizeof(CNoTargetAbility) && __is_trivially_copyable(UrsaOverpower), "UrsaOverpower must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
