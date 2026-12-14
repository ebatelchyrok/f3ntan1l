#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group '_shared' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class AbilityCapture : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::AbilityCapture;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float BaseCaptureTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseCaptureTime, lvl); }
    float BaseCaptureTick(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseCaptureTick, lvl); }
    float AllyExponent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllyExponent, lvl); }
    float AllowMixedCapture(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllowMixedCapture, lvl); }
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
static_assert(sizeof(AbilityCapture) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(AbilityCapture), "AbilityCapture must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class AbilityLampUse : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::AbilityLampUse;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration ActiveDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActiveDuration, lvl); }
    Duration InactiveDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InactiveDuration, lvl); }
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
static_assert(sizeof(AbilityLampUse) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(AbilityLampUse), "AbilityLampUse must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class AbilityLaunchpad : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbilityLaunchpad;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float VisionCone(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VisionCone, lvl); }
    float MovespeedBonusSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonusSlow, lvl); }
    float MovespeedBonusModerate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonusModerate, lvl); }
    float MovespeedBonusFast(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonusFast, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonusSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AbilityLaunchpad) == sizeof(CAbilityBase) && __is_trivially_copyable(AbilityLaunchpad), "AbilityLaunchpad must stay a CAbilityBase-sized trivially copyable wrapper");
class AbilityLotusPool : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbilityLotusPool;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration ThinkInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ThinkInterval, lvl); }
    float FirstLotusPickupTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FirstLotusPickupTime, lvl); }
    float PickupTimeReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PickupTimeReductionPct, lvl); }
    float MinLotusPickupTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinLotusPickupTime, lvl); }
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
static_assert(sizeof(AbilityLotusPool) == sizeof(CAbilityBase) && __is_trivially_copyable(AbilityLotusPool), "AbilityLotusPool must stay a CAbilityBase-sized trivially copyable wrapper");
class AbilityPluckLotus : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::AbilityPluckLotus;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float LotusRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LotusRate, lvl); }
    float ChannelTimeReductionThresholdMins(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChannelTimeReductionThresholdMins, lvl); }
    float ChannelTimeAfterThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChannelTimeAfterThreshold, lvl); }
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
static_assert(sizeof(AbilityPluckLotus) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(AbilityPluckLotus), "AbilityPluckLotus must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class AbilityScoutBonuses : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbilityScoutBonuses;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MaxHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealth, lvl); }
    float MaxArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxArmor, lvl); }
    float IncreaseHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncreaseHealth, lvl); }
    float IncreaseArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncreaseArmor, lvl); }
    Distance RevealRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RevealRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RevealRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AbilityScoutBonuses) == sizeof(CAbilityBase) && __is_trivially_copyable(AbilityScoutBonuses), "AbilityScoutBonuses must stay a CAbilityBase-sized trivially copyable wrapper");
class AbilityStoneOfRecall : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbilityStoneOfRecall;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float CountdownTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CountdownTime, lvl); }
    Duration ThinkInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ThinkInterval, lvl); }
    float AvailabilityTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AvailabilityTime, lvl); }
    Duration PauseTransitionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PauseTransitionDuration, lvl); }
    Health HealthValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Health, lvl); }
    [[deprecated("Use HealthValue()")]] Health Special_Health(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Health, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Health, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PauseTransitionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AbilityStoneOfRecall) == sizeof(CAbilityBase) && __is_trivially_copyable(AbilityStoneOfRecall), "AbilityStoneOfRecall must stay a CAbilityBase-sized trivially copyable wrapper");
class AbilityXpFountain : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbilityXpFountain;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration ThinkInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ThinkInterval, lvl); }
    float CountdownTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CountdownTime, lvl); }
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
static_assert(sizeof(AbilityXpFountain) == sizeof(CAbilityBase) && __is_trivially_copyable(AbilityXpFountain), "AbilityXpFountain must stay a CAbilityBase-sized trivially copyable wrapper");
class AbyssalUnderlingWarriorLastWill_2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbyssalUnderlingWarriorLastWill_2;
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
static_assert(sizeof(AbyssalUnderlingWarriorLastWill_2) == sizeof(CAbilityBase) && __is_trivially_copyable(AbyssalUnderlingWarriorLastWill_2), "AbyssalUnderlingWarriorLastWill_2 must stay a CAbilityBase-sized trivially copyable wrapper");
class AbyssalUnderlingWarriorManaBurn_2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbyssalUnderlingWarriorManaBurn_2;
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
static_assert(sizeof(AbyssalUnderlingWarriorManaBurn_2) == sizeof(CAbilityBase) && __is_trivially_copyable(AbyssalUnderlingWarriorManaBurn_2), "AbyssalUnderlingWarriorManaBurn_2 must stay a CAbilityBase-sized trivially copyable wrapper");
class AbyssalUnderlordPortalWarp_2 : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::AbyssalUnderlordPortalWarp_2;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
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
static_assert(sizeof(AbyssalUnderlordPortalWarp_2) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(AbyssalUnderlordPortalWarp_2), "AbyssalUnderlordPortalWarp_2 must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class AbyssalUnderlingArcherAoe : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbyssalUnderlingArcherAoE;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float MsBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MsBonus, lvl); }
    float AsBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AsBonus, lvl); }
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
static_assert(sizeof(AbyssalUnderlingArcherAoe) == sizeof(CAbilityBase) && __is_trivially_copyable(AbyssalUnderlingArcherAoe), "AbyssalUnderlingArcherAoe must stay a CAbilityBase-sized trivially copyable wrapper");
class AbyssalUnderlingWarriorLastwill : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbyssalUnderlingWarriorLastWill;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Explosion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Explosion, lvl); }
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
static_assert(sizeof(AbyssalUnderlingWarriorLastwill) == sizeof(CAbilityBase) && __is_trivially_copyable(AbyssalUnderlingWarriorLastwill), "AbyssalUnderlingWarriorLastwill must stay a CAbilityBase-sized trivially copyable wrapper");
class AbyssalUnderlingWarriorManaburn : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbyssalUnderlingWarriorManaBurn;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BurnAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnAmount, lvl); }
    Damage BurnDamageConversion(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BurnDamageConversion, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnDamageConversion, lvl); }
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
static_assert(sizeof(AbyssalUnderlingWarriorManaburn) == sizeof(CAbilityBase) && __is_trivially_copyable(AbyssalUnderlingWarriorManaburn), "AbyssalUnderlingWarriorManaburn must stay a CAbilityBase-sized trivially copyable wrapper");
class AbyssalUnderlingWarriorSight : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AbyssalUnderlingWarriorSight;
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
static_assert(sizeof(AbyssalUnderlingWarriorSight) == sizeof(CAbilityBase) && __is_trivially_copyable(AbyssalUnderlingWarriorSight), "AbyssalUnderlingWarriorSight must stay a CAbilityBase-sized trivially copyable wrapper");
class AbyssalunderlordPortalWarp : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::AbyssalUnderlordPortalWarp;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    float Field_FlChannelTime() const noexcept { return ReadField<float>(schema::FieldId::m_flChannelTime); } // m_flChannelTime
    Handle SpawnUnderlingThinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSpawnUnderlingThinker); } // m_hSpawnUnderlingThinker
    Handle Warrior() const noexcept { return ReadField<Handle>(schema::FieldId::m_hWarrior); } // m_hWarrior
    Handle Archer() const noexcept { return ReadField<Handle>(schema::FieldId::m_hArcher); } // m_hArcher
    float AnimationRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AnimationRate, lvl); }
    Distance StopDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StopDistance, lvl); }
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
static_assert(sizeof(AbyssalunderlordPortalWarp) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(AbyssalunderlordPortalWarp), "AbyssalunderlordPortalWarp must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class AdSpecialBonusGoldLvl10L : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AdSpecialBonusGoldLvl10L;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Value(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Value, lvl); }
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
static_assert(sizeof(AdSpecialBonusGoldLvl10L) == sizeof(CAbilityBase) && __is_trivially_copyable(AdSpecialBonusGoldLvl10L), "AdSpecialBonusGoldLvl10L must stay a CAbilityBase-sized trivially copyable wrapper");
class AdSpecialBonusGoldLvl10R : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AdSpecialBonusGoldLvl10R;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Value(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Value, lvl); }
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
static_assert(sizeof(AdSpecialBonusGoldLvl10R) == sizeof(CAbilityBase) && __is_trivially_copyable(AdSpecialBonusGoldLvl10R), "AdSpecialBonusGoldLvl10R must stay a CAbilityBase-sized trivially copyable wrapper");
class AdSpecialBonusGoldLvl15L : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AdSpecialBonusGoldLvl15L;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Value(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Value, lvl); }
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
static_assert(sizeof(AdSpecialBonusGoldLvl15L) == sizeof(CAbilityBase) && __is_trivially_copyable(AdSpecialBonusGoldLvl15L), "AdSpecialBonusGoldLvl15L must stay a CAbilityBase-sized trivially copyable wrapper");
class AdSpecialBonusGoldLvl15R : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AdSpecialBonusGoldLvl15R;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Value(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Value, lvl); }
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
static_assert(sizeof(AdSpecialBonusGoldLvl15R) == sizeof(CAbilityBase) && __is_trivially_copyable(AdSpecialBonusGoldLvl15R), "AdSpecialBonusGoldLvl15R must stay a CAbilityBase-sized trivially copyable wrapper");
class AdSpecialBonusGoldLvl20L : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AdSpecialBonusGoldLvl20L;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Value(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Value, lvl); }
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
static_assert(sizeof(AdSpecialBonusGoldLvl20L) == sizeof(CAbilityBase) && __is_trivially_copyable(AdSpecialBonusGoldLvl20L), "AdSpecialBonusGoldLvl20L must stay a CAbilityBase-sized trivially copyable wrapper");
class AdSpecialBonusGoldLvl20R : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AdSpecialBonusGoldLvl20R;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Value(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Value, lvl); }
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
static_assert(sizeof(AdSpecialBonusGoldLvl20R) == sizeof(CAbilityBase) && __is_trivially_copyable(AdSpecialBonusGoldLvl20R), "AdSpecialBonusGoldLvl20R must stay a CAbilityBase-sized trivially copyable wrapper");
class AdSpecialBonusGoldLvl25L : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AdSpecialBonusGoldLvl25L;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Value(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Value, lvl); }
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
static_assert(sizeof(AdSpecialBonusGoldLvl25L) == sizeof(CAbilityBase) && __is_trivially_copyable(AdSpecialBonusGoldLvl25L), "AdSpecialBonusGoldLvl25L must stay a CAbilityBase-sized trivially copyable wrapper");
class AdSpecialBonusGoldLvl25R : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AdSpecialBonusGoldLvl25R;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Value(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Value, lvl); }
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
static_assert(sizeof(AdSpecialBonusGoldLvl25R) == sizeof(CAbilityBase) && __is_trivially_copyable(AdSpecialBonusGoldLvl25R), "AdSpecialBonusGoldLvl25R must stay a CAbilityBase-sized trivially copyable wrapper");
class AghanimsfortressSkeletonkingVampiricaura : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghanimsFortressSkeletonKingVampiricAura;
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
static_assert(sizeof(AghanimsfortressSkeletonkingVampiricaura) == sizeof(CAbilityBase) && __is_trivially_copyable(AghanimsfortressSkeletonkingVampiricaura), "AghanimsfortressSkeletonkingVampiricaura must stay a CAbilityBase-sized trivially copyable wrapper");
class AghanimUrnupheaval : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghanimUrnUpheaval;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    WorldPos Position() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vPosition); } // m_vPosition
    float CurrentSlow() const noexcept { return ReadField<float>(schema::FieldId::m_flCurrentSlow); } // m_flCurrentSlow
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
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
static_assert(sizeof(AghanimUrnupheaval) == sizeof(CAbilityBase) && __is_trivially_copyable(AghanimUrnupheaval), "AghanimUrnupheaval must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortArcanistPotion : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortArcanistPotion;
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
static_assert(sizeof(AghsfortArcanistPotion) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortArcanistPotion), "AghsfortArcanistPotion must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortAscensionFirefly : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortAscensionFirefly;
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
static_assert(sizeof(AghsfortAscensionFirefly) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortAscensionFirefly), "AghsfortAscensionFirefly must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortAscensionInvis : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortAscensionInvis;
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
static_assert(sizeof(AghsfortAscensionInvis) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortAscensionInvis), "AghsfortAscensionInvis must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortAscensionMagneticfield : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortAscensionMagneticField;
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
static_assert(sizeof(AghsfortAscensionMagneticfield) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortAscensionMagneticfield), "AghsfortAscensionMagneticfield must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortAscensionPlasmafield : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortAscensionPlasmaField;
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
static_assert(sizeof(AghsfortAscensionPlasmafield) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortAscensionPlasmafield), "AghsfortAscensionPlasmafield must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortAscensionSilence : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortAscensionSilence;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t PreviewFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPreviewFX); } // m_nPreviewFX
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
static_assert(sizeof(AghsfortAscensionSilence) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortAscensionSilence), "AghsfortAscensionSilence must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortAssaultcaptainSearingchains : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortAssaultCaptainSearingChains;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t WarningFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nWarningFX); } // m_nWarningFX
    int32_t RadiusFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nRadiusFX); } // m_nRadiusFX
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
static_assert(sizeof(AghsfortAssaultcaptainSearingchains) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortAssaultcaptainSearingchains), "AghsfortAssaultcaptainSearingchains must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortAssaultcaptainSunray : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortAssaultCaptainSunRay;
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
static_assert(sizeof(AghsfortAssaultcaptainSunray) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortAssaultcaptainSunray), "AghsfortAssaultcaptainSunray must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortAziyogUnderlordDarkPortal : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsfortAziyogUnderlordDarkPortal;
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
static_assert(sizeof(AghsfortAziyogUnderlordDarkPortal) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortAziyogUnderlordDarkPortal), "AghsfortAziyogUnderlordDarkPortal must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortAziyogUnderlordFirestorm : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsfortAziyogUnderlordFirestorm;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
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
static_assert(sizeof(AghsfortAziyogUnderlordFirestorm) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortAziyogUnderlordFirestorm), "AghsfortAziyogUnderlordFirestorm must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortAziyogUnderlordPortalWarp : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsfortAziyogUnderlordPortalWarp;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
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
static_assert(sizeof(AghsfortAziyogUnderlordPortalWarp) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortAziyogUnderlordPortalWarp), "AghsfortAziyogUnderlordPortalWarp must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortBonusPudgeMeathook : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsfortBonusPudgeMeatHook;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t ConsecutiveHits() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nConsecutiveHits); } // m_nConsecutiveHits
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    bool Retracting() const noexcept { return ReadField<bool>(schema::FieldId::m_bRetracting); } // m_bRetracting
    bool DiedInHook() const noexcept { return ReadField<bool>(schema::FieldId::m_bDiedInHook); } // m_bDiedInHook
    Handle Victim() const noexcept { return ReadField<Handle>(schema::FieldId::m_hVictim); } // m_hVictim
    WorldPos TargetPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTargetPosition); } // m_vTargetPosition
    WorldPos CasterPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vCasterPosition); } // m_vCasterPosition
    bool ChainDetached() const noexcept { return ReadField<bool>(schema::FieldId::m_bChainDetached); } // m_bChainDetached
    int32_t HookParticle() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iHookParticle); } // m_iHookParticle
    int32_t Field_NManaCost() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nManaCost); } // m_nManaCost
    Handle SourceCaster() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceCaster); } // m_hSourceCaster
    int32_t NextConsecutiveHitCount() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nNextConsecutiveHitCount); } // m_nNextConsecutiveHitCount
    int32_t ChainParticle() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iChainParticle); } // m_iChainParticle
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
static_assert(sizeof(AghsfortBonusPudgeMeathook) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortBonusPudgeMeathook), "AghsfortBonusPudgeMeathook must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortCapture : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortCapture;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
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
static_assert(sizeof(AghsfortCapture) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortCapture), "AghsfortCapture must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortCreatureImpale : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortCreatureImpale;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t PreviewFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPreviewFX); } // m_nPreviewFX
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
static_assert(sizeof(AghsfortCreatureImpale) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortCreatureImpale), "AghsfortCreatureImpale must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortCreaturePhoenixFirespirits : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortCreaturePhoenixFireSpirits;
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
static_assert(sizeof(AghsfortCreaturePhoenixFirespirits) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortCreaturePhoenixFirespirits), "AghsfortCreaturePhoenixFirespirits must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortCreaturePhoenixLaunchfirespirit : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortCreaturePhoenixLaunchFireSpirit;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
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
static_assert(sizeof(AghsfortCreaturePhoenixLaunchfirespirit) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortCreaturePhoenixLaunchfirespirit), "AghsfortCreaturePhoenixLaunchfirespirit must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortCreaturePhoenixSupernova : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortCreaturePhoenixSupernova;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t PreviewFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPreviewFX); } // m_nPreviewFX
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
static_assert(sizeof(AghsfortCreaturePhoenixSupernova) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortCreaturePhoenixSupernova), "AghsfortCreaturePhoenixSupernova must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortCreatureSpikedcarapace : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortCreatureSpikedCarapace;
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
static_assert(sizeof(AghsfortCreatureSpikedcarapace) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortCreatureSpikedcarapace), "AghsfortCreatureSpikedcarapace must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortCreatureVenomancerPoisonnova : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortCreatureVenomancerPoisonNova;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t FXPreview() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXPreview); } // m_nFXPreview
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
static_assert(sizeof(AghsfortCreatureVenomancerPoisonnova) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortCreatureVenomancerPoisonnova), "AghsfortCreatureVenomancerPoisonnova must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortDragonknightBreathefire : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortDragonKnightBreatheFire;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    WorldPos StartPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPos); } // m_vStartPos
    float StartTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStartTime); } // m_fStartTime
    float TotalTime() const noexcept { return ReadField<float>(schema::FieldId::m_fTotalTime); } // m_fTotalTime
    int32_t PreviewFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPreviewFX); } // m_nPreviewFX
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
static_assert(sizeof(AghsfortDragonknightBreathefire) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortDragonknightBreathefire), "AghsfortDragonknightBreathefire must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortDragonPotion : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortDragonPotion;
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
static_assert(sizeof(AghsfortDragonPotion) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortDragonPotion), "AghsfortDragonPotion must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortEchoslampotion : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortEchoSlamPotion;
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
static_assert(sizeof(AghsfortEchoslampotion) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortEchoslampotion), "AghsfortEchoslampotion must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortElementalWispTether : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsfortElementalWispTether;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    bool ProjectileActive() const noexcept { return ReadField<bool>(schema::FieldId::m_bProjectileActive); } // m_bProjectileActive
    int32_t ProjectileIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iProjectileIndex); } // m_iProjectileIndex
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
static_assert(sizeof(AghsfortElementalWispTether) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortElementalWispTether), "AghsfortElementalWispTether must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortExplosivebarrel : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortExplosiveBarrel;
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
static_assert(sizeof(AghsfortExplosivebarrel) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortExplosivebarrel), "AghsfortExplosivebarrel must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortGyrocopterMultiHomingMissile : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortGyrocopterMultiHomingMissile;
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
static_assert(sizeof(AghsfortGyrocopterMultiHomingMissile) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortGyrocopterMultiHomingMissile), "AghsfortGyrocopterMultiHomingMissile must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortLifestealerEnragedPulse : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortLifestealerEnragedPulse;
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
static_assert(sizeof(AghsfortLifestealerEnragedPulse) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortLifestealerEnragedPulse), "AghsfortLifestealerEnragedPulse must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortMinorStatsUpgrade : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsfortMinorStatsUpgrade;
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
static_assert(sizeof(AghsfortMinorStatsUpgrade) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortMinorStatsUpgrade), "AghsfortMinorStatsUpgrade must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortMorphlingWaveform : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortMorphlingWaveform;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t ProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nProjectileID); } // m_nProjectileID
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    Handle HitHero() const noexcept { return ReadField<Handle>(schema::FieldId::m_hHitHero); } // m_hHitHero
    bool GrantedGem() const noexcept { return ReadField<bool>(schema::FieldId::m_bGrantedGem); } // m_bGrantedGem
    int32_t PreviewFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPreviewFX); } // m_nPreviewFX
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
static_assert(sizeof(AghsfortMorphlingWaveform) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortMorphlingWaveform), "AghsfortMorphlingWaveform must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortPugnaGrandmasterNetherward : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsfortPugnaGrandmasterNetherWard;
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
static_assert(sizeof(AghsfortPugnaGrandmasterNetherward) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortPugnaGrandmasterNetherward), "AghsfortPugnaGrandmasterNetherward must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortRavagePotion : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortRavagePotion;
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
static_assert(sizeof(AghsfortRavagePotion) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortRavagePotion), "AghsfortRavagePotion must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortRestorativeflower : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortRestorativeFlower;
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
static_assert(sizeof(AghsfortRestorativeflower) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortRestorativeflower), "AghsfortRestorativeflower must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortRewardArmoraura : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsfortRewardArmorAura;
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
static_assert(sizeof(AghsfortRewardArmoraura) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortRewardArmoraura), "AghsfortRewardArmoraura must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortRewardCritaura : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsfortRewardCritAura;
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
static_assert(sizeof(AghsfortRewardCritaura) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortRewardCritaura), "AghsfortRewardCritaura must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortRewardHpaura : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsfortRewardHPAura;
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
static_assert(sizeof(AghsfortRewardHpaura) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortRewardHpaura), "AghsfortRewardHpaura must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortRewardMagicresistaura : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsfortRewardMagicResistAura;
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
static_assert(sizeof(AghsfortRewardMagicresistaura) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortRewardMagicresistaura), "AghsfortRewardMagicresistaura must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortRockgolemSmash : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortRockGolemSmash;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    WorldPos TargetLoc() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTargetLoc); } // m_vTargetLoc
    int32_t PreviewFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPreviewFX); } // m_nPreviewFX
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
static_assert(sizeof(AghsfortRockgolemSmash) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortRockgolemSmash), "AghsfortRockgolemSmash must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortShadowDemonShadowPoison : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortShadowDemonShadowPoison;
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
static_assert(sizeof(AghsfortShadowDemonShadowPoison) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortShadowDemonShadowPoison), "AghsfortShadowDemonShadowPoison must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortShadowDemonShadowPoisonRelease : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortShadowDemonShadowPoisonRelease;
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
static_assert(sizeof(AghsfortShadowDemonShadowPoisonRelease) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortShadowDemonShadowPoisonRelease), "AghsfortShadowDemonShadowPoisonRelease must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortShadowshamanShackles : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortShadowShamanShackles;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Handle ShackleTarget() const noexcept { return ReadField<Handle>(schema::FieldId::m_hShackleTarget); } // m_hShackleTarget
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
static_assert(sizeof(AghsfortShadowshamanShackles) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortShadowshamanShackles), "AghsfortShadowshamanShackles must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortShadowwaveeffectpotion : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortShadowWaveEffectPotion;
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
static_assert(sizeof(AghsfortShadowwaveeffectpotion) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortShadowwaveeffectpotion), "AghsfortShadowwaveeffectpotion must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortSpectreActivedispersion : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortSpectreActiveDispersion;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t PreviewFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPreviewFX); } // m_nPreviewFX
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
static_assert(sizeof(AghsfortSpectreActivedispersion) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortSpectreActivedispersion), "AghsfortSpectreActivedispersion must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortStonehallgeneralOverwhelmingodds : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortStonehallGeneralOverwhelmingOdds;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    WorldPos Target() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTarget); } // m_vTarget
    WorldPos Dir() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vDir); } // m_vDir
    int32_t Steps() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nSteps); } // m_nSteps
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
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
static_assert(sizeof(AghsfortStonehallgeneralOverwhelmingodds) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortStonehallgeneralOverwhelmingodds), "AghsfortStonehallgeneralOverwhelmingodds must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortTempbuffCorpseexplosion : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsfortTempBuffCorpseExplosion;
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
static_assert(sizeof(AghsfortTempbuffCorpseexplosion) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortTempbuffCorpseexplosion), "AghsfortTempbuffCorpseexplosion must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortTowerBlastwave : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortTowerBlastWave;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t PreviewFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPreviewFX); } // m_nPreviewFX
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
static_assert(sizeof(AghsfortTowerBlastwave) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortTowerBlastwave), "AghsfortTowerBlastwave must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortTraproomHookshot : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortTrapRoomHookshot;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    WorldPos ProjectileVelocity() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileVelocity); } // m_vProjectileVelocity
    bool Retract() const noexcept { return ReadField<bool>(schema::FieldId::m_bRetract); } // m_bRetract
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Handle SourceCaster() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceCaster); } // m_hSourceCaster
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
static_assert(sizeof(AghsfortTraproomHookshot) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortTraproomHookshot), "AghsfortTraproomHookshot must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortTraproomMeathook : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortTrapRoomMeatHook;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    bool Retracting() const noexcept { return ReadField<bool>(schema::FieldId::m_bRetracting); } // m_bRetracting
    bool DiedInHook() const noexcept { return ReadField<bool>(schema::FieldId::m_bDiedInHook); } // m_bDiedInHook
    Handle Victim() const noexcept { return ReadField<Handle>(schema::FieldId::m_hVictim); } // m_hVictim
    WorldPos TargetPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTargetPosition); } // m_vTargetPosition
    WorldPos CasterPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vCasterPosition); } // m_vCasterPosition
    bool ChainDetached() const noexcept { return ReadField<bool>(schema::FieldId::m_bChainDetached); } // m_bChainDetached
    int32_t HookParticle() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iHookParticle); } // m_iHookParticle
    int32_t Field_NManaCost() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nManaCost); } // m_nManaCost
    Handle SourceCaster() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceCaster); } // m_hSourceCaster
    int32_t NextConsecutiveHitCount() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nNextConsecutiveHitCount); } // m_nNextConsecutiveHitCount
    int32_t ChainParticle() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iChainParticle); } // m_iChainParticle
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
static_assert(sizeof(AghsfortTraproomMeathook) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortTraproomMeathook), "AghsfortTraproomMeathook must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortTreantminibossNaturesguise : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortTreantMinibossNaturesGuise;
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
static_assert(sizeof(AghsfortTreantminibossNaturesguise) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortTreantminibossNaturesguise), "AghsfortTreantminibossNaturesguise must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortWalrusPudgeHarpoon : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsfortWalrusPudgeHarpoon;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    bool Retracting() const noexcept { return ReadField<bool>(schema::FieldId::m_bRetracting); } // m_bRetracting
    bool DiedInHook() const noexcept { return ReadField<bool>(schema::FieldId::m_bDiedInHook); } // m_bDiedInHook
    Handle Victim() const noexcept { return ReadField<Handle>(schema::FieldId::m_hVictim); } // m_hVictim
    WorldPos TargetPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTargetPosition); } // m_vTargetPosition
    WorldPos CasterPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vCasterPosition); } // m_vCasterPosition
    bool ChainDetached() const noexcept { return ReadField<bool>(schema::FieldId::m_bChainDetached); } // m_bChainDetached
    int32_t HookParticle() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iHookParticle); } // m_iHookParticle
    int32_t Field_NManaCost() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nManaCost); } // m_nManaCost
    Handle SourceCaster() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceCaster); } // m_hSourceCaster
    int32_t ChainParticle() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iChainParticle); } // m_iChainParticle
    int32_t PreviewFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPreviewFX); } // m_nPreviewFX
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
static_assert(sizeof(AghsfortWalrusPudgeHarpoon) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortWalrusPudgeHarpoon), "AghsfortWalrusPudgeHarpoon must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortWaveBlast : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortWaveBlast;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t PreviewFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPreviewFX); } // m_nPreviewFX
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
static_assert(sizeof(AghsfortWaveBlast) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortWaveBlast), "AghsfortWaveBlast must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortWaveblasterLeap : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsFortWaveblasterLeap;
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
static_assert(sizeof(AghsfortWaveblasterLeap) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortWaveblasterLeap), "AghsfortWaveblasterLeap must stay a CAbilityBase-sized trivially copyable wrapper");
class AghsfortWildwingTornadoBlast : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AghsfortWildwingTornadoBlast;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t PreviewFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPreviewFX); } // m_nPreviewFX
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
static_assert(sizeof(AghsfortWildwingTornadoBlast) == sizeof(CAbilityBase) && __is_trivially_copyable(AghsfortWildwingTornadoBlast), "AghsfortWildwingTornadoBlast must stay a CAbilityBase-sized trivially copyable wrapper");
class AncientApparitionBoneChill_2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AncientApparitionBoneChill_2;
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
static_assert(sizeof(AncientApparitionBoneChill_2) == sizeof(CAbilityBase) && __is_trivially_copyable(AncientApparitionBoneChill_2), "AncientApparitionBoneChill_2 must stay a CAbilityBase-sized trivially copyable wrapper");
class AncientapparitionBonechill : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AncientApparitionBoneChill;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float StrReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrReduction, lvl); }
    float TooltipScepterBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipScepterBonus, lvl); }
    Duration StrReductionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StrReductionDuration, lvl); }
    float MovementSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StrReductionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AncientapparitionBonechill) == sizeof(CAbilityBase) && __is_trivially_copyable(AncientapparitionBonechill), "AncientapparitionBonechill must stay a CAbilityBase-sized trivially copyable wrapper");
class AncientapparitionChillingtouch2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AncientApparitionChillingTouch2;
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
static_assert(sizeof(AncientapparitionChillingtouch2) == sizeof(CAbilityBase) && __is_trivially_copyable(AncientapparitionChillingtouch2), "AncientapparitionChillingtouch2 must stay a CAbilityBase-sized trivially copyable wrapper");
class AncientapparitionInnateAbsoluteZero : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AncientApparitionInnateAbsoluteZero;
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
static_assert(sizeof(AncientapparitionInnateAbsoluteZero) == sizeof(CAbilityBase) && __is_trivially_copyable(AncientapparitionInnateAbsoluteZero), "AncientapparitionInnateAbsoluteZero must stay a CAbilityBase-sized trivially copyable wrapper");
class AnimationAttack : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AnimationAttack;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float PlaybackRate() const noexcept { return ReadField<float>(schema::FieldId::m_flPlaybackRate); } // m_flPlaybackRate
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
static_assert(sizeof(AnimationAttack) == sizeof(CAbilityBase) && __is_trivially_copyable(AnimationAttack), "AnimationAttack must stay a CAbilityBase-sized trivially copyable wrapper");
class AnimationLeftclawswipe : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AnimationLeftClawSwipe;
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
static_assert(sizeof(AnimationLeftclawswipe) == sizeof(CAbilityBase) && __is_trivially_copyable(AnimationLeftclawswipe), "AnimationLeftclawswipe must stay a CAbilityBase-sized trivially copyable wrapper");
class AnimationRightclawswipe : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AnimationRightClawSwipe;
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
static_assert(sizeof(AnimationRightclawswipe) == sizeof(CAbilityBase) && __is_trivially_copyable(AnimationRightclawswipe), "AnimationRightclawswipe must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
