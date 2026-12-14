#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'enchantress' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class EnchantressBunnyHop : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::EnchantressBunnyHop;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance HopDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HopDistance, lvl); }
    Duration HopDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HopDuration, lvl); }
    float HopHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HopHeight, lvl); }
    float AttackTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackTargets, lvl); }
    Distance BonusAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAttackRange, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HopDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::AttackTargets, lvl); }
};
static_assert(sizeof(EnchantressBunnyHop) == sizeof(CNoTargetAbility) && __is_trivially_copyable(EnchantressBunnyHop), "EnchantressBunnyHop must stay a CNoTargetAbility-sized trivially copyable wrapper");
class EnchantressEnchant : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::EnchantressEnchant;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float SlowMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMovementSpeed, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Distance AttackRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRangeBonus, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DominateDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DominateDuration, lvl); }
    float EnchantHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnchantHealth, lvl); }
    Damage EnchantDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::EnchantDamage, lvl); }
    float XpGainPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::XpGainPct, lvl); }
    float LevelReq(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LevelReq, lvl); }
    float MaxCreeps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxCreeps, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusAttackspeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackspeed_2, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnchantHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMovementSpeed, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EnchantressEnchant) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(EnchantressEnchant), "EnchantressEnchant must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class EnchantressForestFreebie : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::EnchantressForestFreebie;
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
static_assert(sizeof(EnchantressForestFreebie) == sizeof(CAbilityBase) && __is_trivially_copyable(EnchantressForestFreebie), "EnchantressForestFreebie must stay a CAbilityBase-sized trivially copyable wrapper");
class EnchantressImpetus : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::EnchantressImpetus;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    float DistanceDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DistanceDamagePct, lvl); }
    Distance DistanceCap(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DistanceCap, lvl); }
    float CreepMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepMultiplier, lvl); }
    float IllusionDamageMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionDamageMultiplier, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DistanceDamagePct, lvl); }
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
static_assert(sizeof(EnchantressImpetus) == sizeof(CAutoCastAbility) && __is_trivially_copyable(EnchantressImpetus), "EnchantressImpetus must stay a CAutoCastAbility-sized trivially copyable wrapper");
class EnchantressLittleFriends : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::EnchantressLittleFriends;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMoveSpeed, lvl); }
    Duration RootBaseDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RootBaseDuration, lvl); }
    float RootPerTarget(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RootPerTarget, lvl); }
    float MaxRoot(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxRoot, lvl); }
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
static_assert(sizeof(EnchantressLittleFriends) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(EnchantressLittleFriends), "EnchantressLittleFriends must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class EnchantressNaturesAttendants : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::EnchantressNaturesAttendants;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = true;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Health Heal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Heal, lvl); }
    float WispCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WispCount, lvl); }
    Duration HealDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HealDuration, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration HealInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HealInterval, lvl); }
    float Movespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Movespeed_2, lvl); }
    float OverprotectiveDamageThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OverprotectiveDamageThreshold, lvl); }
    Duration OverprotectiveDamageResetInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::OverprotectiveDamageResetInterval, lvl); }
    Duration OverprotectiveWispDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::OverprotectiveWispDuration, lvl); }
    float OverprotectiveWispCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OverprotectiveWispCount, lvl); }
    float OverprotectiveMaxWisps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OverprotectiveMaxWisps, lvl); }
    Health TotalMaxHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::TotalMaxHeal, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OverprotectiveDamageThreshold, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Heal, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HealDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EnchantressNaturesAttendants) == sizeof(CNoTargetAbility) && __is_trivially_copyable(EnchantressNaturesAttendants), "EnchantressNaturesAttendants must stay a CNoTargetAbility-sized trivially copyable wrapper");
class EnchantressUntouchable : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::EnchantressUntouchable;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float SlowAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowAttackSpeed, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowAttackSpeed, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EnchantressUntouchable) == sizeof(CAbilityBase) && __is_trivially_copyable(EnchantressUntouchable), "EnchantressUntouchable must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
