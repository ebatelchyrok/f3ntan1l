#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'big_thunder_lizard' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class BigThunderLizardFrenzy : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::BigThunderLizardFrenzy;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float AttackspeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackspeedBonus, lvl); }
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
static_assert(sizeof(BigThunderLizardFrenzy) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(BigThunderLizardFrenzy), "BigThunderLizardFrenzy must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class BigThunderLizardSlam : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::BigThunderLizardSlam;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Distance BaseRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BaseRadius, lvl); }
    float RadiusIncrementPerPulse(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RadiusIncrementPerPulse, lvl); }
    float PulseCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PulseCount, lvl); }
    Duration PulseInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PulseInterval, lvl); }
    float MovespeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    float AttackSlowTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSlowTooltip, lvl); }
    Duration NonHeroDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::NonHeroDuration, lvl); }
    Duration HeroDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HeroDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::NonHeroDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BigThunderLizardSlam) == sizeof(CNoTargetAbility) && __is_trivially_copyable(BigThunderLizardSlam), "BigThunderLizardSlam must stay a CNoTargetAbility-sized trivially copyable wrapper");
class BigThunderLizardWardrumsAura : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BigThunderLizardWardrumsAura;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float SpeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedBonus, lvl); }
    float Accuracy(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Accuracy, lvl); }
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
static_assert(sizeof(BigThunderLizardWardrumsAura) == sizeof(CAbilityBase) && __is_trivially_copyable(BigThunderLizardWardrumsAura), "BigThunderLizardWardrumsAura must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
