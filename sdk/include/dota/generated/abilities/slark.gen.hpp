#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'slark' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class SlarkBarracuda : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SlarkBarracuda;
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
static_assert(sizeof(SlarkBarracuda) == sizeof(CAbilityBase) && __is_trivially_copyable(SlarkBarracuda), "SlarkBarracuda must stay a CAbilityBase-sized trivially copyable wrapper");
class SlarkDarkPact : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SlarkDarkPact;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration Delay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Delay, lvl); }
    Damage TotalDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TotalDamage, lvl); }
    Duration PulseDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PulseDuration, lvl); }
    float TotalPulses(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotalPulses, lvl); }
    Duration PulseInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PulseInterval, lvl); }
    float SelfDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfDamagePct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotalDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PulseDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SlarkDarkPact) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SlarkDarkPact), "SlarkDarkPact must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SlarkDepthShroud : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SlarkDepthShroud;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Handle SourceAbility() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceAbility); } // m_hSourceAbility
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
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
static_assert(sizeof(SlarkDepthShroud) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SlarkDepthShroud), "SlarkDepthShroud must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SlarkEssenceShift : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SlarkEssenceShift;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float AgiGain(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AgiGain, lvl); }
    float StatLoss(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatLoss, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float StealRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StealRadius, lvl); }
    float MaxStacksPerHero(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStacksPerHero, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StealRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SlarkEssenceShift) == sizeof(CAbilityBase) && __is_trivially_copyable(SlarkEssenceShift), "SlarkEssenceShift must stay a CAbilityBase-sized trivially copyable wrapper");
class SlarkFishBait : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SlarkFishBait;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SlarkFishBait) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SlarkFishBait), "SlarkFishBait must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SlarkPounce : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SlarkPounce;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float MaxCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxCharges, lvl); }
    Duration ChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChargeRestoreTime, lvl); }
    float PounceSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PounceSpeed, lvl); }
    Distance PounceRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PounceRadius, lvl); }
    Damage PounceDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::PounceDamage, lvl); }
    Distance PounceDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PounceDistance, lvl); }
    float PounceAcceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PounceAcceleration, lvl); }
    Duration LeashDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LeashDuration, lvl); }
    Distance LeashRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LeashRadius, lvl); }
    Distance PounceDistanceScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PounceDistanceScepter, lvl); }
    float EssenceStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EssenceStacks, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PounceDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PounceRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LeashDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SlarkPounce) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SlarkPounce), "SlarkPounce must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SlarkSaltwaterShiv : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::SlarkSaltwaterShiv;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float AgiBonusDamageFactor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AgiBonusDamageFactor, lvl); }
    float BaseHealthRestSteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseHealthRestSteal, lvl); }
    float HealthRestSteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRestSteal, lvl); }
    float RegenSteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RegenSteal, lvl); }
    float MsSteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MsSteal, lvl); }
    Distance MeleeRangeBuffer(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MeleeRangeBuffer, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AgiBonusDamageFactor, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseHealthRestSteal, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SlarkSaltwaterShiv) == sizeof(CAutoCastAbility) && __is_trivially_copyable(SlarkSaltwaterShiv), "SlarkSaltwaterShiv must stay a CAutoCastAbility-sized trivially copyable wrapper");
class SlarkShadowDance : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SlarkShadowDance;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    float BonusRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusRegen, lvl); }
    Duration ActivationDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SparkActivationDelay, lvl); }
    float NeutralDisable(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NeutralDisable, lvl); }
    Duration FadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeTime, lvl); }
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SlarkShadowDance) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SlarkShadowDance), "SlarkShadowDance must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
