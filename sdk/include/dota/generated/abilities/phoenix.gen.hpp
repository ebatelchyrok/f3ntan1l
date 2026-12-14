#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'phoenix' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class PhoenixBlindingSun : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PhoenixBlindingSun;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BlindPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlindPerSecond, lvl); }
    Duration BlindDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlindDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlindDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PhoenixBlindingSun) == sizeof(CAbilityBase) && __is_trivially_copyable(PhoenixBlindingSun), "PhoenixBlindingSun must stay a CAbilityBase-sized trivially copyable wrapper");
class PhoenixDyingLight : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PhoenixDyingLight;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float DamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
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
static_assert(sizeof(PhoenixDyingLight) == sizeof(CAbilityBase) && __is_trivially_copyable(PhoenixDyingLight), "PhoenixDyingLight must stay a CAbilityBase-sized trivially copyable wrapper");
class PhoenixFireSpirits : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PhoenixFireSpirits;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float HpCostPerc(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpCostPerc, lvl); }
    Duration SpiritDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpiritDuration, lvl); }
    float SpiritSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpiritSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float AttackspeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackspeedSlow_2, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float SpiritCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpiritCount, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackspeedSlow_2, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PhoenixFireSpirits) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PhoenixFireSpirits), "PhoenixFireSpirits must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PhoenixIcarusDive : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::PhoenixIcarusDive;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration DiveDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DiveDuration, lvl); }
    Distance DashLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DashLength, lvl); }
    float HpCostPerc(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpCostPerc, lvl); }
    Distance DashWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DashWidth, lvl); }
    Distance HitRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HitRadius, lvl); }
    Duration BurnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnDuration, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    Duration BurnTickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnTickInterval, lvl); }
    float SlowMovementSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMovementSpeedPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HitRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DiveDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMovementSpeedPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PhoenixIcarusDive) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(PhoenixIcarusDive), "PhoenixIcarusDive must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class PhoenixIcarusDiveStop : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PhoenixIcarusDiveStop;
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
static_assert(sizeof(PhoenixIcarusDiveStop) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PhoenixIcarusDiveStop), "PhoenixIcarusDiveStop must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PhoenixLaunchFireSpirit : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::PhoenixLaunchFireSpirit;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float SpiritSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpiritSpeed, lvl); }
    float HpCostPerc(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpCostPerc, lvl); }
    Duration SpiritDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpiritDuration, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float AttackspeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackspeedSlow_2, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float SpiritCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpiritCount, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackspeedSlow_2, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PhoenixLaunchFireSpirit) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(PhoenixLaunchFireSpirit), "PhoenixLaunchFireSpirit must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class PhoenixSunRay : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::PhoenixSunRay;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float HpCostPercPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpCostPercPerSecond, lvl); }
    Damage BaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseDamage, lvl); }
    float HpPercDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpPercDamage, lvl); }
    Health BaseHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BaseHeal, lvl); }
    float HpPercHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpPercHeal, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    float ForwardMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ForwardMoveSpeed, lvl); }
    float TurnRateInitial(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRateInitial, lvl); }
    float TurnRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRate, lvl); }
    float ShardMoveSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardMoveSlowPct, lvl); }
    float FocalPointMaxMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FocalPointMaxMultiplier, lvl); }
    float FocalPointStartLengthPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FocalPointStartLengthPct, lvl); }
    float FocalPointFullLengthTooltipOnly(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FocalPointFullLengthTooltipOnly, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseHeal, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardMoveSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PhoenixSunRay) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(PhoenixSunRay), "PhoenixSunRay must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class PhoenixSunRayStop : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PhoenixSunRayStop;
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
static_assert(sizeof(PhoenixSunRayStop) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PhoenixSunRayStop), "PhoenixSunRayStop must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PhoenixSunRayToggleMove : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PhoenixSunRayToggleMove;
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
static_assert(sizeof(PhoenixSunRayToggleMove) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PhoenixSunRayToggleMove), "PhoenixSunRayToggleMove must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PhoenixSupernova : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PhoenixSupernova;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float DamagePerSec(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerSec, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float MaxHeroAttacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHeroAttacks, lvl); }
    float MaxHeroAttacksScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHeroAttacksScepter, lvl); }
    float CastRangeTooltipScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastRangeTooltipScepter, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerSec, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PhoenixSupernova) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PhoenixSupernova), "PhoenixSupernova must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
