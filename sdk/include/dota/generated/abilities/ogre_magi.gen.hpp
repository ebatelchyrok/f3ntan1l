#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'ogre_magi' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class OgreMagiBloodlust : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::OgreMagiBloodlust;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    float Modelscale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Modelscale_2, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float SelfBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfBonus, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance MulticastBloodlustAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MulticastBloodlustAoe, lvl); }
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
static_assert(sizeof(OgreMagiBloodlust) == sizeof(CAutoCastAbility) && __is_trivially_copyable(OgreMagiBloodlust), "OgreMagiBloodlust must stay a CAutoCastAbility-sized trivially copyable wrapper");
class OgreMagiDumbLuck : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::OgreMagiDumbLuck;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float ManaPerStr(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaPerStr, lvl); }
    float ManaRegenPerStr(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegenPerStr, lvl); }
    float LevelOneAbilityPoints(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LevelOneAbilityPoints, lvl); }
    float LevelTwoAbilityPoints(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LevelTwoAbilityPoints, lvl); }
    float RequiredLevelReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RequiredLevelReduction, lvl); }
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
static_assert(sizeof(OgreMagiDumbLuck) == sizeof(CAbilityBase) && __is_trivially_copyable(OgreMagiDumbLuck), "OgreMagiDumbLuck must stay a CAbilityBase-sized trivially copyable wrapper");
class OgreMagiFireblast : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::OgreMagiFireblast;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    int32_t MostRecentMulticastCount() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nMostRecentMulticastCount); } // m_nMostRecentMulticastCount
    Damage FireblastDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FireblastDamage, lvl); }
    float BonusCastSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusCastSpeed, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration MulticastDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MulticastDelay, lvl); }
    float FireblastProc(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FireblastProc, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FireblastDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OgreMagiFireblast) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(OgreMagiFireblast), "OgreMagiFireblast must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class OgreMagiFrostArmor : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::OgreMagiFrostArmor;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float ArmorBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorBonus, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MovespeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    float AttackspeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackspeedSlow_2, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OgreMagiFrostArmor) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(OgreMagiFrostArmor), "OgreMagiFrostArmor must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class OgreMagiIgnite : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::OgreMagiIgnite;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    int32_t MostRecentMulticastCount() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nMostRecentMulticastCount); } // m_nMostRecentMulticastCount
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Damage BurnDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BurnDamage, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SlowMovementSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMovementSpeedPct, lvl); }
    Duration MulticastDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MulticastDelay, lvl); }
    Distance IgniteMulticastAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::IgniteMulticastAoe, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMovementSpeedPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OgreMagiIgnite) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(OgreMagiIgnite), "OgreMagiIgnite must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class OgreMagiMulticast : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::OgreMagiMulticast;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Multicast2Times(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Multicast2Times, lvl); }
    float Multicast3Times(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Multicast3Times, lvl); }
    float Multicast4Times(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Multicast4Times, lvl); }
    float StrengthForOnePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrengthForOnePct, lvl); }
    float OneTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OneTooltip, lvl); }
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
static_assert(sizeof(OgreMagiMulticast) == sizeof(CAbilityBase) && __is_trivially_copyable(OgreMagiMulticast), "OgreMagiMulticast must stay a CAbilityBase-sized trivially copyable wrapper");
class OgreMagiSmash : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::OgreMagiSmash;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Attacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Attacks, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance MulticastFireshieldAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MulticastFireshieldAoe, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float DamageAbsorbPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageAbsorbPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(OgreMagiSmash) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(OgreMagiSmash), "OgreMagiSmash must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class OgreMagiUnrefinedFireblast : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::OgreMagiUnrefinedFireblast;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage BaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseDamage, lvl); }
    float ScepterMana(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterMana, lvl); }
    float StrMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrMultiplier, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration MulticastDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MulticastDelay, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OgreMagiUnrefinedFireblast) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(OgreMagiUnrefinedFireblast), "OgreMagiUnrefinedFireblast must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
