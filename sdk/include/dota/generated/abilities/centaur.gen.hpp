#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'centaur' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class CentaurDoubleEdge : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::CentaurDoubleEdge;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage EdgeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::EdgeDamage, lvl); }
    float StrengthDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrengthDamage, lvl); }
    float ShardStrPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardStrPct, lvl); }
    Duration ShardStrDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardStrDuration, lvl); }
    float ShardMaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardMaxStacks, lvl); }
    float ShardMovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardMovementSlow, lvl); }
    Duration ShardMovementSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardMovementSlowDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EdgeDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardStrDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardMovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(CentaurDoubleEdge) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(CentaurDoubleEdge), "CentaurDoubleEdge must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class CentaurHoofStomp : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::CentaurHoofStomp;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage StompDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::StompDamage, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float WindupTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WindupTime, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StompDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(CentaurHoofStomp) == sizeof(CNoTargetAbility) && __is_trivially_copyable(CentaurHoofStomp), "CentaurHoofStomp must stay a CNoTargetAbility-sized trivially copyable wrapper");
class CentaurHorsepower : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::CentaurHorsepower;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float StrengthToMovementPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrengthToMovementPct, lvl); }
    float CurrentSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurrentSpeed, lvl); }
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
static_assert(sizeof(CentaurHorsepower) == sizeof(CAbilityBase) && __is_trivially_copyable(CentaurHorsepower), "CentaurHorsepower must stay a CAbilityBase-sized trivially copyable wrapper");
class CentaurMount : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::CentaurMount;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance MeleeAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MeleeAttackRange, lvl); }
    Duration AirDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AirDuration, lvl); }
    float AirHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AirHeight, lvl); }
    Distance BreakDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BreakDistance, lvl); }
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
static_assert(sizeof(CentaurMount) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(CentaurMount), "CentaurMount must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class CentaurOverrun : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::CentaurOverrun;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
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
static_assert(sizeof(CentaurOverrun) == sizeof(CNoTargetAbility) && __is_trivially_copyable(CentaurOverrun), "CentaurOverrun must stay a CNoTargetAbility-sized trivially copyable wrapper");
class CentaurRawhide : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::CentaurRawhide;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float HealthPerUpgrade(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthPerUpgrade, lvl); }
    float UpgradeRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UpgradeRate, lvl); }
    Health BonusHpTotal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHpTotal, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthPerUpgrade, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(CentaurRawhide) == sizeof(CAbilityBase) && __is_trivially_copyable(CentaurRawhide), "CentaurRawhide must stay a CAbilityBase-sized trivially copyable wrapper");
class CentaurReturn : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::CentaurReturn;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage ReturnDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ReturnDamage, lvl); }
    float ReturnDamageStr(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReturnDamageStr, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float AuraEnabled(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraEnabled, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReturnDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(CentaurReturn) == sizeof(CAbilityBase) && __is_trivially_copyable(CentaurReturn), "CentaurReturn must stay a CAbilityBase-sized trivially copyable wrapper");
class CentaurStampede : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::CentaurStampede;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    int32_t HeroesHit() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nHeroesHit); } // m_nHeroesHit
    bool HitInvisibleHero() const noexcept { return ReadField<bool>(schema::FieldId::m_bHitInvisibleHero); } // m_bHitInvisibleHero
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration ScepterBonusDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterBonusDuration, lvl); }
    Damage BaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseDamage, lvl); }
    float StrengthDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrengthDamage, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float SlowMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMovementSpeed, lvl); }
    float DamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReduction, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    bool HasFlyingMovement(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::HasFlyingMovement, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMovementSpeed, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(CentaurStampede) == sizeof(CNoTargetAbility) && __is_trivially_copyable(CentaurStampede), "CentaurStampede must stay a CNoTargetAbility-sized trivially copyable wrapper");
class CentaurWorkHorse : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::CentaurWorkHorse;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Handle Cart() const noexcept { return ReadField<Handle>(schema::FieldId::m_hCart); } // m_hCart
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance MeleeAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MeleeAttackRange, lvl); }
    Duration AirDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AirDuration, lvl); }
    float AirHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AirHeight, lvl); }
    Distance BreakDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BreakDistance, lvl); }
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
static_assert(sizeof(CentaurWorkHorse) == sizeof(CNoTargetAbility) && __is_trivially_copyable(CentaurWorkHorse), "CentaurWorkHorse must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
