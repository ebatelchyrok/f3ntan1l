#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'life_stealer' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class LifeStealerAssimilate : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::LifeStealerAssimilate;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle LastAssimilation() const noexcept { return ReadField<Handle>(schema::FieldId::m_hLastAssimilation); } // m_hLastAssimilation
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration OrderLockDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::OrderLockDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::OrderLockDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LifeStealerAssimilate) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(LifeStealerAssimilate), "LifeStealerAssimilate must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class LifeStealerAssimilateEject : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LifeStealerAssimilateEject;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float DamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageTooltip, lvl); }
    float RadiusTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RadiusTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageTooltip, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusTooltip, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LifeStealerAssimilateEject) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LifeStealerAssimilateEject), "LifeStealerAssimilateEject must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LifeStealerConsume : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LifeStealerConsume;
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
static_assert(sizeof(LifeStealerConsume) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LifeStealerConsume), "LifeStealerConsume must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LifeStealerControl : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LifeStealerControl;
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
static_assert(sizeof(LifeStealerControl) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LifeStealerControl), "LifeStealerControl must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LifeStealerCorpseEater : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LifeStealerCorpseEater;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusHpPerHero(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpPerHero, lvl); }
    float BonusHpPerCreep(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpPerCreep, lvl); }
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
static_assert(sizeof(LifeStealerCorpseEater) == sizeof(CAbilityBase) && __is_trivially_copyable(LifeStealerCorpseEater), "LifeStealerCorpseEater must stay a CAbilityBase-sized trivially copyable wrapper");
class LifeStealerEmpty1 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LifeStealerEmpty1;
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
static_assert(sizeof(LifeStealerEmpty1) == sizeof(CAbilityBase) && __is_trivially_copyable(LifeStealerEmpty1), "LifeStealerEmpty1 must stay a CAbilityBase-sized trivially copyable wrapper");
class LifeStealerEmpty2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LifeStealerEmpty2;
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
static_assert(sizeof(LifeStealerEmpty2) == sizeof(CAbilityBase) && __is_trivially_copyable(LifeStealerEmpty2), "LifeStealerEmpty2 must stay a CAbilityBase-sized trivially copyable wrapper");
class LifeStealerEmpty3 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LifeStealerEmpty3;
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
static_assert(sizeof(LifeStealerEmpty3) == sizeof(CAbilityBase) && __is_trivially_copyable(LifeStealerEmpty3), "LifeStealerEmpty3 must stay a CAbilityBase-sized trivially copyable wrapper");
class LifeStealerEmpty4 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LifeStealerEmpty4;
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
static_assert(sizeof(LifeStealerEmpty4) == sizeof(CAbilityBase) && __is_trivially_copyable(LifeStealerEmpty4), "LifeStealerEmpty4 must stay a CAbilityBase-sized trivially copyable wrapper");
class LifeStealerFeast : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LifeStealerFeast;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float HpLeechPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpLeechPercent, lvl); }
    float HpDamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpDamagePercent, lvl); }
    float CreepDenyPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepDenyPercent, lvl); }
    float BonusHpPerHero(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpPerHero, lvl); }
    float BonusHpPerCreep(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpPerCreep, lvl); }
    float BonusHpPerCreepNumRequired(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpPerCreepNumRequired, lvl); }
    Health BonusHpTotal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHpTotal, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpDamagePercent, lvl); }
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
static_assert(sizeof(LifeStealerFeast) == sizeof(CAbilityBase) && __is_trivially_copyable(LifeStealerFeast), "LifeStealerFeast must stay a CAbilityBase-sized trivially copyable wrapper");
class LifeStealerGhoulFrenzy : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LifeStealerGhoulFrenzy;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MovementSpeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedBonus, lvl); }
    float AttackSpeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagneticAttackSpeed, lvl); }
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
static_assert(sizeof(LifeStealerGhoulFrenzy) == sizeof(CAbilityBase) && __is_trivially_copyable(LifeStealerGhoulFrenzy), "LifeStealerGhoulFrenzy must stay a CAbilityBase-sized trivially copyable wrapper");
class LifeStealerInfest : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::LifeStealerInfest;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float SelfRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfRegen, lvl); }
    Duration InfestDurationEnemy(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InfestDurationEnemy, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float AttackRateEnemy(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackRateEnemy, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float CreepMaxHpDrainPctPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepMaxHpDrainPctPerSecond, lvl); }
    bool CanTargetAncients(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::CanTargetAncients, lvl); }
    float DotDamageAsPctOfDamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DotDamageAsPctOfDamageDealt, lvl); }
    Duration DotDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DotDuration, lvl); }
    Duration DotTickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DotTickInterval, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InfestDurationEnemy, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LifeStealerInfest) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(LifeStealerInfest), "LifeStealerInfest must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class LifeStealerOpenWounds : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::LifeStealerOpenWounds;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SlowSteps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowSteps, lvl); }
    float HealPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPercent, lvl); }
    float MaxHealthAsDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealthAsDamagePct, lvl); }
    Distance SpreadRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SpreadRadius, lvl); }
    float SlowStepPctOfMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowStepPctOfMax, lvl); }
    float SlowTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowTooltip, lvl); }
    Duration ResetCooldownOnKill(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ResetCooldownOnKill, lvl); }
    float AttackSpeedOnTarget(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedOnTarget, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealthAsDamagePct, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPercent, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SpreadRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowSteps, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LifeStealerOpenWounds) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(LifeStealerOpenWounds), "LifeStealerOpenWounds must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class LifeStealerRage : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LifeStealerRage;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MagicResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResist, lvl); }
    float StatusResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResist, lvl); }
    float DebuffImmunity(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DebuffImmunity, lvl); }
    float MovespeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonus, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LifeStealerRage) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LifeStealerRage), "LifeStealerRage must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LifeStealerUnfettered : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LifeStealerUnfettered;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MagicResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResist, lvl); }
    float StatusResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResist, lvl); }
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
static_assert(sizeof(LifeStealerUnfettered) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LifeStealerUnfettered), "LifeStealerUnfettered must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
