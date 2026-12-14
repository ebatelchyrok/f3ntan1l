#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'shadow_demon' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class ShadowDemonDemonicCleanse : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShadowDemonDemonicCleanse;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    bool GrantedScepterCharges() const noexcept { return ReadField<bool>(schema::FieldId::m_bGrantedScepterCharges); } // m_bGrantedScepterCharges
    Damage PurgeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::PurgeDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PurgeDamage, lvl); }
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
static_assert(sizeof(ShadowDemonDemonicCleanse) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ShadowDemonDemonicCleanse), "ShadowDemonDemonicCleanse must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class ShadowDemonDemonicPurge : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShadowDemonDemonicPurge;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    bool GrantedScepterCharges() const noexcept { return ReadField<bool>(schema::FieldId::m_bGrantedScepterCharges); } // m_bGrantedScepterCharges
    float MaxCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxCharges, lvl); }
    Duration ChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChargeRestoreTime, lvl); }
    Damage PurgeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::PurgeDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float MaxSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSlow, lvl); }
    float MinSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinSlow, lvl); }
    float ApplyPoisonStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ApplyPoisonStacks, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PurgeDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ShadowDemonDemonicPurge) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ShadowDemonDemonicPurge), "ShadowDemonDemonicPurge must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class ShadowDemonDisruption : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShadowDemonDisruption;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle DisruptedUnit() const noexcept { return ReadField<Handle>(schema::FieldId::m_hDisruptedUnit); } // m_hDisruptedUnit
    Duration DisruptionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DisruptionDuration, lvl); }
    Duration IllusionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Damage IllusionOutgoingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::IllusionOutgoingDamage, lvl); }
    float IllusionOutgoingTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionOutgoingTooltip, lvl); }
    Damage IllusionFlatDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::IllusionFlatDamage, lvl); }
    float IllusionIncomingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionIncomingDamage, lvl); }
    float TooltipTotalIllusionIncomingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipTotalIllusionIncomingDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    float IllusionBountyBase(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionBountyBase, lvl); }
    float IllusionBountyGrowth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionBountyGrowth, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionOutgoingDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DisruptionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ShadowDemonDisruption) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ShadowDemonDisruption), "ShadowDemonDisruption must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class ShadowDemonDisseminate : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShadowDemonDisseminate;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Health HealthLost(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealthLost, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageReflectionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReflectionPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReflectionPct, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthLost, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ShadowDemonDisseminate) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ShadowDemonDisseminate), "ShadowDemonDisseminate must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class ShadowDemonMenace : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ShadowDemonMenace;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Stack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Stack, lvl); }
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
static_assert(sizeof(ShadowDemonMenace) == sizeof(CAbilityBase) && __is_trivially_copyable(ShadowDemonMenace), "ShadowDemonMenace must stay a CAbilityBase-sized trivially copyable wrapper");
class ShadowDemonShadowPoison : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShadowDemonShadowPoison;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    bool HitDisruptedUnit() const noexcept { return ReadField<bool>(schema::FieldId::m_bHitDisruptedUnit); } // m_bHitDisruptedUnit
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Damage HitDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::HitDamage, lvl); }
    float StackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackDamage, lvl); }
    float MaxMultiplyStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxMultiplyStacks, lvl); }
    float BonusStackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStackDamage, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HitDamage, lvl); }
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
static_assert(sizeof(ShadowDemonShadowPoison) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(ShadowDemonShadowPoison), "ShadowDemonShadowPoison must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class ShadowDemonShadowPoisonRelease : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShadowDemonShadowPoisonRelease;
    static constexpr bool kIsNuke = true;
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
static_assert(sizeof(ShadowDemonShadowPoisonRelease) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ShadowDemonShadowPoisonRelease), "ShadowDemonShadowPoisonRelease must stay a CNoTargetAbility-sized trivially copyable wrapper");
class ShadowDemonShadowServant : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ShadowDemonShadowServant;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Health HealthLost(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealthLost, lvl); }
    float HealthRegainPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegainPct, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Damage IllusionOutgoingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::IllusionOutgoingDamage, lvl); }
    float IllusionOutgoingDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionOutgoingDamageTooltip, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float IllusionIncomingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionIncomingDamage, lvl); }
    float IllusionIncomingDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionIncomingDamageTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionOutgoingDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthLost, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ShadowDemonShadowServant) == sizeof(CAbilityBase) && __is_trivially_copyable(ShadowDemonShadowServant), "ShadowDemonShadowServant must stay a CAbilityBase-sized trivially copyable wrapper");
class ShadowDemonSoulCatcher : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShadowDemonSoulCatcher;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Health HealthLost(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealthLost, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage IllusionOutgoingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::IllusionOutgoingDamage, lvl); }
    float IllusionOutgoingDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionOutgoingDamageTooltip, lvl); }
    float IllusionIncomingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionIncomingDamage, lvl); }
    float IllusionIncomingDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionIncomingDamageTooltip, lvl); }
    float BonusSpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellAmp, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionOutgoingDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthLost, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ShadowDemonSoulCatcher) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(ShadowDemonSoulCatcher), "ShadowDemonSoulCatcher must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
