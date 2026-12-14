#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'invoker' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class InvokerAlacrity : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerAlacrity;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Distance BonusAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAttackRange, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(InvokerAlacrity) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(InvokerAlacrity), "InvokerAlacrity must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class InvokerAlacrityAd : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerAlacrityAd;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Distance BonusAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAttackRange, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(InvokerAlacrityAd) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(InvokerAlacrityAd), "InvokerAlacrityAd must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class InvokerAttributeBonus : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::InvokerAttributeBonus;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float AttributeBonusPerLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttributeBonusPerLevel, lvl); }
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
static_assert(sizeof(InvokerAttributeBonus) == sizeof(CAbilityBase) && __is_trivially_copyable(InvokerAttributeBonus), "InvokerAttributeBonus must stay a CAbilityBase-sized trivially copyable wrapper");
class InvokerChaosMeteor : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerChaosMeteor;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance AreaOfEffect(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AreaOfEffect, lvl); }
    float TravelSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TravelSpeed, lvl); }
    Damage MainDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MainDamage, lvl); }
    Duration LandTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LandTime, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance TravelDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TravelDistance, lvl); }
    Duration DamageInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageInterval, lvl); }
    Distance VisionDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionDistance, lvl); }
    Duration EndVisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EndVisionDuration, lvl); }
    Duration BurnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnDuration, lvl); }
    float BurnDps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnDps, lvl); }
    float MeteorCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MeteorCount, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MainDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EndVisionDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(InvokerChaosMeteor) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(InvokerChaosMeteor), "InvokerChaosMeteor must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class InvokerChaosMeteorAd : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerChaosMeteorAd;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    float TravelSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TravelSpeed, lvl); }
    Distance TravelDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TravelDistance, lvl); }
    Damage MainDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MainDamage, lvl); }
    Duration BurnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnDuration, lvl); }
    float BurnDps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnDps, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MainDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(InvokerChaosMeteorAd) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(InvokerChaosMeteorAd), "InvokerChaosMeteorAd must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class InvokerColdSnap : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerColdSnap;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration FreezeDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FreezeDuration, lvl); }
    Duration FreezeCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FreezeCooldown, lvl); }
    Damage FreezeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FreezeDamage, lvl); }
    Health FreezeHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::FreezeHeal, lvl); }
    Damage DamageTrigger(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageTrigger, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FreezeDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FreezeHeal, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(InvokerColdSnap) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(InvokerColdSnap), "InvokerColdSnap must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class InvokerColdSnapAd : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerColdSnapAd;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration FreezeCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FreezeCooldown, lvl); }
    Damage FreezeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FreezeDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FreezeDamage, lvl); }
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
static_assert(sizeof(InvokerColdSnapAd) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(InvokerColdSnapAd), "InvokerColdSnapAd must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class InvokerDeafeningBlast : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerDeafeningBlast;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    bool GrantedGem() const noexcept { return ReadField<bool>(schema::FieldId::m_bGrantedGem); } // m_bGrantedGem
    Distance RadiusEnd(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusEnd, lvl); }
    float RadialCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RadialCount, lvl); }
    Distance RadiusStart(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusStart, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float TravelSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TravelSpeed, lvl); }
    Distance TravelDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TravelDistance, lvl); }
    Duration EndVisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EndVisionDuration, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Duration DisarmDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DisarmDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusEnd, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EndVisionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(InvokerDeafeningBlast) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(InvokerDeafeningBlast), "InvokerDeafeningBlast must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class InvokerDeafeningBlastAd : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerDeafeningBlastAd;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Duration DisarmDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DisarmDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(InvokerDeafeningBlastAd) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(InvokerDeafeningBlastAd), "InvokerDeafeningBlastAd must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class InvokerEmp : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerEmp;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance AreaOfEffect(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AreaOfEffect, lvl); }
    Duration Delay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Delay, lvl); }
    Mana ManaBurned(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaBurned, lvl); }
    float DamagePerManaPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerManaPct, lvl); }
    float DragSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DragSpeed, lvl); }
    float SelfManaRestorePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfManaRestorePct, lvl); }
    Damage DamageBarriers(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageBarriers, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBarriers, lvl); }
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
static_assert(sizeof(InvokerEmp) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(InvokerEmp), "InvokerEmp must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class InvokerEmpAd : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerEmpAd;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration Delay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Delay, lvl); }
    Mana ManaBurned(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaBurned, lvl); }
    float DamagePerManaPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerManaPct, lvl); }
    float DragSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DragSpeed, lvl); }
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
static_assert(sizeof(InvokerEmpAd) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(InvokerEmpAd), "InvokerEmpAd must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class InvokerEmpty1 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::InvokerEmpty1;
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
static_assert(sizeof(InvokerEmpty1) == sizeof(CAbilityBase) && __is_trivially_copyable(InvokerEmpty1), "InvokerEmpty1 must stay a CAbilityBase-sized trivially copyable wrapper");
class InvokerEmpty2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::InvokerEmpty2;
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
static_assert(sizeof(InvokerEmpty2) == sizeof(CAbilityBase) && __is_trivially_copyable(InvokerEmpty2), "InvokerEmpty2 must stay a CAbilityBase-sized trivially copyable wrapper");
class InvokerExort : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerExort;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float MaxLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLevel, lvl); }
    float BonusDamagePerInstance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePerInstance, lvl); }
    float UpgradeAtLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UpgradeAtLevel, lvl); }
    float IntelligenceBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntelligenceBonus, lvl); }
    float ScepterBonusLevels(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterBonusLevels, lvl); }
    float FacetBonusLevels(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FacetBonusLevels, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePerInstance, lvl); }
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
static_assert(sizeof(InvokerExort) == sizeof(CNoTargetAbility) && __is_trivially_copyable(InvokerExort), "InvokerExort must stay a CNoTargetAbility-sized trivially copyable wrapper");
class InvokerForgeSpirit : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerForgeSpirit;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Damage SpiritDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SpiritDamage, lvl); }
    float SpiritMana(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpiritMana, lvl); }
    float SpiritArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpiritArmor, lvl); }
    Distance SpiritAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SpiritAttackRange, lvl); }
    float SpiritHp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpiritHp, lvl); }
    Duration SpiritDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpiritDuration, lvl); }
    float ArmorPerAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorPerAttack, lvl); }
    float ExtraSpiritCountQuas(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExtraSpiritCountQuas, lvl); }
    float ExtraSpiritCountExort(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExtraSpiritCountExort, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpiritDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpiritDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(InvokerForgeSpirit) == sizeof(CNoTargetAbility) && __is_trivially_copyable(InvokerForgeSpirit), "InvokerForgeSpirit must stay a CNoTargetAbility-sized trivially copyable wrapper");
class InvokerForgeSpiritAd : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerForgeSpiritAd;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Damage SpiritDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SpiritDamage, lvl); }
    float SpiritMana(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpiritMana, lvl); }
    float SpiritArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpiritArmor, lvl); }
    Distance SpiritAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SpiritAttackRange, lvl); }
    float SpiritHp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpiritHp, lvl); }
    Duration SpiritDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpiritDuration, lvl); }
    float ArmorPerAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorPerAttack, lvl); }
    float ExtraSpiritCountQuas(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExtraSpiritCountQuas, lvl); }
    float ExtraSpiritCountExort(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExtraSpiritCountExort, lvl); }
    float SpiritCountAd(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpiritCountAd, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpiritDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpiritDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(InvokerForgeSpiritAd) == sizeof(CNoTargetAbility) && __is_trivially_copyable(InvokerForgeSpiritAd), "InvokerForgeSpiritAd must stay a CNoTargetAbility-sized trivially copyable wrapper");
class InvokerGhostWalk : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerGhostWalk;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance AreaOfEffect(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AreaOfEffect, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float EnemySlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnemySlow, lvl); }
    float SelfSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfSlow, lvl); }
    Duration AuraFadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AuraFadeTime, lvl); }
    float HealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
    float ApplyIceWallDebuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ApplyIceWallDebuff, lvl); }
    float IceWallDamageMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IceWallDamageMultiplier, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IceWallDamageMultiplier, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnemySlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(InvokerGhostWalk) == sizeof(CNoTargetAbility) && __is_trivially_copyable(InvokerGhostWalk), "InvokerGhostWalk must stay a CNoTargetAbility-sized trivially copyable wrapper");
class InvokerGhostWalkAd : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerGhostWalkAd;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float EnemySlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnemySlow, lvl); }
    float SelfSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfSlow, lvl); }
    float HealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
    float ApplyIceWallDebuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ApplyIceWallDebuff, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnemySlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(InvokerGhostWalkAd) == sizeof(CNoTargetAbility) && __is_trivially_copyable(InvokerGhostWalkAd), "InvokerGhostWalkAd must stay a CNoTargetAbility-sized trivially copyable wrapper");
class InvokerIceWall : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerIceWall;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    WorldPos EndPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndPosition); } // m_vEndPosition
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    Distance WallPlaceDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::WallPlaceDistance, lvl); }
    Distance WallTotalLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::WallTotalLength, lvl); }
    Distance WallWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::WallWidth, lvl); }
    Distance VectorCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VectorCastRange, lvl); }
    Duration GlacierFormationDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::GlacierFormationDelay, lvl); }
    float GlacierFormationSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GlacierFormationSpeed, lvl); }
    Duration RootDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RootDelay, lvl); }
    Duration RootDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RootDuration, lvl); }
    Damage RootDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::RootDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(InvokerIceWall) == sizeof(CNoTargetAbility) && __is_trivially_copyable(InvokerIceWall), "InvokerIceWall must stay a CNoTargetAbility-sized trivially copyable wrapper");
class InvokerIceWallAd : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerIceWallAd;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    Distance WallWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::WallWidth, lvl); }
    Distance VectorCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VectorCastRange, lvl); }
    Duration RootDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RootDelay, lvl); }
    Duration RootDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RootDuration, lvl); }
    Damage RootDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::RootDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(InvokerIceWallAd) == sizeof(CNoTargetAbility) && __is_trivially_copyable(InvokerIceWallAd), "InvokerIceWallAd must stay a CNoTargetAbility-sized trivially copyable wrapper");
class InvokerInvoke : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerInvoke;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    int32_t CurInstanceSlot() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nCurInstanceSlot); } // m_nCurInstanceSlot
    bool InvokedAbilitiesInitialized() const noexcept { return ReadField<bool>(schema::FieldId::m_bInvokedAbilitiesInitialized); } // m_bInvokedAbilitiesInitialized
    WorldPos CurrentColor() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vecCurrentColor); } // m_vecCurrentColor
    int32_t QuasInstances() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nQuasInstances); } // m_nQuasInstances
    int32_t ExortInstances() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nExortInstances); } // m_nExortInstances
    int32_t WexInstances() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nWexInstances); } // m_nWexInstances
    float MaxInvokedSpells(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxInvokedSpells, lvl); }
    Duration CooldownReductionPerOrb(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReductionPerOrb, lvl); }
    float FirstAbilityLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FirstAbilityLevel, lvl); }
    float SecondAbilityLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SecondAbilityLevel, lvl); }
    float ThirdAbilityLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ThirdAbilityLevel, lvl); }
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
static_assert(sizeof(InvokerInvoke) == sizeof(CNoTargetAbility) && __is_trivially_copyable(InvokerInvoke), "InvokerInvoke must stay a CNoTargetAbility-sized trivially copyable wrapper");
class InvokerMastermind : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::InvokerMastermind;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float XpOnDenyPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::XpOnDenyPercent, lvl); }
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
static_assert(sizeof(InvokerMastermind) == sizeof(CAbilityBase) && __is_trivially_copyable(InvokerMastermind), "InvokerMastermind must stay a CAbilityBase-sized trivially copyable wrapper");
class InvokerQuas : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerQuas;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float MaxLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLevel, lvl); }
    float HpRegenPerInstance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenPerInstance, lvl); }
    float UpgradeAtLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UpgradeAtLevel, lvl); }
    float StrengthBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrengthBonus, lvl); }
    float ScepterBonusLevels(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterBonusLevels, lvl); }
    float FacetBonusLevels(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FacetBonusLevels, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenPerInstance, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(InvokerQuas) == sizeof(CNoTargetAbility) && __is_trivially_copyable(InvokerQuas), "InvokerQuas must stay a CNoTargetAbility-sized trivially copyable wrapper");
class InvokerSpellExtends : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::InvokerSpellExtends;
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
static_assert(sizeof(InvokerSpellExtends) == sizeof(CAbilityBase) && __is_trivially_copyable(InvokerSpellExtends), "InvokerSpellExtends must stay a CAbilityBase-sized trivially copyable wrapper");
class InvokerSunStrike : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerSunStrike;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance AreaOfEffect(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AreaOfEffect, lvl); }
    Duration Delay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Delay, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance VisionDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionDistance, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    float CataclysmCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CataclysmCount, lvl); }
    Duration CataclysmCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CataclysmCooldown, lvl); }
    Distance CataclysmMinRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CataclysmMinRange, lvl); }
    Distance CataclysmMaxRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CataclysmMaxRange, lvl); }
    float CataclysmDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CataclysmDamagePct, lvl); }
    Damage CreateForgedSpiritOnHeroDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CreateForgedSpiritOnHeroDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(InvokerSunStrike) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(InvokerSunStrike), "InvokerSunStrike must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class InvokerSunStrikeAd : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerSunStrikeAd;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration Delay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Delay, lvl); }
    float CataclysmCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CataclysmCount, lvl); }
    Damage CreateForgedSpiritOnHeroDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CreateForgedSpiritOnHeroDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(InvokerSunStrikeAd) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(InvokerSunStrikeAd), "InvokerSunStrikeAd must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class InvokerTornado : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerTornado;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance AreaOfEffect(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AreaOfEffect, lvl); }
    Damage BaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseDamage, lvl); }
    float TravelSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TravelSpeed, lvl); }
    Damage WexDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::WexDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance TravelDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TravelDistance, lvl); }
    Distance VisionDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionDistance, lvl); }
    Duration EndVisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EndVisionDuration, lvl); }
    Duration LiftDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LiftDuration, lvl); }
    Damage QuasDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::QuasDamage, lvl); }
    Duration TwisterDistanceInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TwisterDistanceInterval, lvl); }
    Distance TwisterRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TwisterRadius, lvl); }
    Damage TwisterDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TwisterDamage, lvl); }
    Duration TwisterDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TwisterDuration, lvl); }
    float TwisterTickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TwisterTickRate, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TwisterRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EndVisionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(InvokerTornado) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(InvokerTornado), "InvokerTornado must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class InvokerTornadoAd : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerTornadoAd;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance TravelDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TravelDistance, lvl); }
    Duration LiftDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LiftDuration, lvl); }
    Damage QuasDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::QuasDamage, lvl); }
    Damage WexDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::WexDamage, lvl); }
    Duration TwisterDistanceInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TwisterDistanceInterval, lvl); }
    Damage TwisterDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TwisterDamage, lvl); }
    Duration TwisterDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TwisterDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::QuasDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LiftDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(InvokerTornadoAd) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(InvokerTornadoAd), "InvokerTornadoAd must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class InvokerWex : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::InvokerWex;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float MaxLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLevel, lvl); }
    float MoveSpeedPerInstance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeedPerInstance, lvl); }
    float AttackSpeedPerInstance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedPerInstance, lvl); }
    float UpgradeAtLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UpgradeAtLevel, lvl); }
    float AgilityBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AgilityBonus, lvl); }
    float ScepterBonusLevels(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterBonusLevels, lvl); }
    float FacetBonusLevels(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FacetBonusLevels, lvl); }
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
static_assert(sizeof(InvokerWex) == sizeof(CNoTargetAbility) && __is_trivially_copyable(InvokerWex), "InvokerWex must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
