#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'seasonal' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class Frostivus2018DecorateTree : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::Frostivus2018DecorateTree;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float NumExplosions(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NumExplosions, lvl); }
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
static_assert(sizeof(Frostivus2018DecorateTree) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(Frostivus2018DecorateTree), "Frostivus2018DecorateTree must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class Frostivus2018FestiveFirework : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::Frostivus2018FestiveFirework;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    Duration BlindDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlindDuration, lvl); }
    float MissRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MissRate, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Frostivus2018FestiveFirework) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(Frostivus2018FestiveFirework), "Frostivus2018FestiveFirework must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class Frostivus2018SummonSnowman : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::Frostivus2018SummonSnowman;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    Distance TauntRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TauntRadius, lvl); }
    Duration TauntDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TauntDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TauntRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Frostivus2018SummonSnowman) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(Frostivus2018SummonSnowman), "Frostivus2018SummonSnowman must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class Frostivus2018ThrowSnowball : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::Frostivus2018ThrowSnowball;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float SnowballSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SnowballSpeed, lvl); }
    Distance SnowballAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SnowballAoe, lvl); }
    Duration SnowballStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SnowballStunDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SnowballStunDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(Frostivus2018ThrowSnowball) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(Frostivus2018ThrowSnowball), "Frostivus2018ThrowSnowball must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class HeroCandyBucket : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::HeroCandyBucket;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration CandyDeliveryInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CandyDeliveryInterval, lvl); }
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
static_assert(sizeof(HeroCandyBucket) == sizeof(CAbilityBase) && __is_trivially_copyable(HeroCandyBucket), "HeroCandyBucket must stay a CAbilityBase-sized trivially copyable wrapper");
class HighFive : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::HighFive;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration ThinkInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ThinkInterval, lvl); }
    Distance AcknowledgeRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AcknowledgeRange, lvl); }
    Duration RequestDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RequestDuration, lvl); }
    float HighFiveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HighFiveSpeed, lvl); }
    Duration AcknowledgedCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AcknowledgedCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RequestDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HighFive) == sizeof(CNoTargetAbility) && __is_trivially_copyable(HighFive), "HighFive must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SeasonalDecorateTree : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalDecorateTree;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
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
static_assert(sizeof(SeasonalDecorateTree) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SeasonalDecorateTree), "SeasonalDecorateTree must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SeasonalDiretide2020HighFive : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalDiretide2020HighFive;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration ThinkInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ThinkInterval, lvl); }
    Distance AcknowledgeRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AcknowledgeRange, lvl); }
    Duration RequestDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RequestDuration, lvl); }
    float HighFiveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HighFiveSpeed, lvl); }
    Duration AcknowledgedCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AcknowledgedCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RequestDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SeasonalDiretide2020HighFive) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SeasonalDiretide2020HighFive), "SeasonalDiretide2020HighFive must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SeasonalFestiveFirework : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalFestiveFirework;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration LingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SeasonalFestiveFirework) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SeasonalFestiveFirework), "SeasonalFestiveFirework must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SeasonalFirecrackers : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalFirecrackers;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration LingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SeasonalFirecrackers) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SeasonalFirecrackers), "SeasonalFirecrackers must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SeasonalPartyHat : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalPartyHat;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    int32_t AllyCount() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nAllyCount); } // m_nAllyCount
    WorldPos TargetPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTargetPos); } // m_vTargetPos
    Distance ControlledUnitSearchRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ControlledUnitSearchRadius, lvl); }
    Distance AoeScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AoeScepter, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ControlledUnitSearchRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SeasonalPartyHat) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SeasonalPartyHat), "SeasonalPartyHat must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SeasonalSummonCnyBalloon : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalSummonCnyBalloon;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance MinDistanceBeforeBounce(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinDistanceBeforeBounce, lvl); }
    float Drag(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Drag, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MaxHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHeight, lvl); }
    float MaxVerticalMoveTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxVerticalMoveTime, lvl); }
    float BounceTurnAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BounceTurnAngle, lvl); }
    float BounceTurnAngleTree(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BounceTurnAngleTree, lvl); }
    Duration BounceDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BounceDelay, lvl); }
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
static_assert(sizeof(SeasonalSummonCnyBalloon) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(SeasonalSummonCnyBalloon), "SeasonalSummonCnyBalloon must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class SeasonalSummonCnyTree : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalSummonCnyTree;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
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
static_assert(sizeof(SeasonalSummonCnyTree) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SeasonalSummonCnyTree), "SeasonalSummonCnyTree must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SeasonalSummonDragon : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalSummonDragon;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float GracePeriod(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GracePeriod, lvl); }
    Distance SearchDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SearchDistance, lvl); }
    Duration ThinkInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ThinkInterval, lvl); }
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
static_assert(sizeof(SeasonalSummonDragon) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SeasonalSummonDragon), "SeasonalSummonDragon must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SeasonalSummonPenguin : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalSummonPenguin;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration InitialLifetime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InitialLifetime, lvl); }
    float InitialSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InitialSpeed, lvl); }
    float SpeedStep(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedStep, lvl); }
    float MaxSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSpeed, lvl); }
    Duration ImpairedDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ImpairedDuration, lvl); }
    Duration BumpDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BumpDelay, lvl); }
    Distance BumpCollisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BumpCollisionRadius, lvl); }
    float SpawnOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpawnOffset, lvl); }
    Distance RunDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RunDistance, lvl); }
    Distance JumpDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::JumpDistance, lvl); }
    float SpeedAfterCrash(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedAfterCrash, lvl); }
    float SpeedGainPerHeroBump(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedGainPerHeroBump, lvl); }
    Duration SpeedStepInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpeedStepInterval, lvl); }
    Duration MaxGainableLifetime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxGainableLifetime, lvl); }
    Duration LifetimeGainPerHeroBump(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LifetimeGainPerHeroBump, lvl); }
    float MinSpeechRepeatTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinSpeechRepeatTime, lvl); }
    Duration BumpDelayAbsolute(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BumpDelayAbsolute, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BumpCollisionRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ImpairedDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SeasonalSummonPenguin) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SeasonalSummonPenguin), "SeasonalSummonPenguin must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SeasonalSummonSnowman : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalSummonSnowman;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float GracePeriod(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GracePeriod, lvl); }
    Distance SearchDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SearchDistance, lvl); }
    Duration ThinkInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ThinkInterval, lvl); }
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
static_assert(sizeof(SeasonalSummonSnowman) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SeasonalSummonSnowman), "SeasonalSummonSnowman must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SeasonalSummonTi11Balloon : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalSummonTi11Balloon;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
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
static_assert(sizeof(SeasonalSummonTi11Balloon) == sizeof(CAbilityBase) && __is_trivially_copyable(SeasonalSummonTi11Balloon), "SeasonalSummonTi11Balloon must stay a CAbilityBase-sized trivially copyable wrapper");
class SeasonalSummonTi9Balloon : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalSummonTi9Balloon;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance MinDistanceBeforeBounce(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinDistanceBeforeBounce, lvl); }
    float Drag(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Drag, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MaxHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHeight, lvl); }
    float MaxVerticalMoveTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxVerticalMoveTime, lvl); }
    float BounceTurnAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BounceTurnAngle, lvl); }
    float BounceTurnAngleTree(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BounceTurnAngleTree, lvl); }
    Duration BounceDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BounceDelay, lvl); }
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
static_assert(sizeof(SeasonalSummonTi9Balloon) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(SeasonalSummonTi9Balloon), "SeasonalSummonTi9Balloon must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class SeasonalThrowSnowball : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalThrowSnowball;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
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
static_assert(sizeof(SeasonalThrowSnowball) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SeasonalThrowSnowball), "SeasonalThrowSnowball must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SeasonalTi10DiscoBall : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalTi10DiscoBall;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    float Size(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Size, lvl); }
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
static_assert(sizeof(SeasonalTi10DiscoBall) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SeasonalTi10DiscoBall), "SeasonalTi10DiscoBall must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SeasonalTi10DiscoBallChannel : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalTi10DiscoBallChannel;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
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
static_assert(sizeof(SeasonalTi10DiscoBallChannel) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SeasonalTi10DiscoBallChannel), "SeasonalTi10DiscoBallChannel must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SeasonalTi10GuildBanner : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalTi10GuildBanner;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    float Size(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Size, lvl); }
    float MaxSimultaneous(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSimultaneous, lvl); }
    Duration Lifetime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Lifetime, lvl); }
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
static_assert(sizeof(SeasonalTi10GuildBanner) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SeasonalTi10GuildBanner), "SeasonalTi10GuildBanner must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SeasonalTi10HighFive : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalTi10HighFive;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration ThinkInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ThinkInterval, lvl); }
    Distance AcknowledgeRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AcknowledgeRange, lvl); }
    Duration RequestDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RequestDuration, lvl); }
    float HighFiveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HighFiveSpeed, lvl); }
    Duration AcknowledgedCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AcknowledgedCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RequestDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SeasonalTi10HighFive) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SeasonalTi10HighFive), "SeasonalTi10HighFive must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SeasonalTi10HotPotato : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalTi10HotPotato;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration MinDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinDuration, lvl); }
    Duration MaxDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxDuration, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SeasonalTi10HotPotato) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SeasonalTi10HotPotato), "SeasonalTi10HotPotato must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SeasonalTi10HotPotatoThrowExistingPotato : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalTi10HotPotatoThrowExistingPotato;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SeasonalTi10HotPotatoThrowExistingPotato) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SeasonalTi10HotPotatoThrowExistingPotato), "SeasonalTi10HotPotatoThrowExistingPotato must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SeasonalTi10Portal : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalTi10Portal;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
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
static_assert(sizeof(SeasonalTi10Portal) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SeasonalTi10Portal), "SeasonalTi10Portal must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SeasonalTi10SoccerBall : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalTi10SoccerBall;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    float ForwardMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ForwardMoveSpeed, lvl); }
    float MagnusCoefficient(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagnusCoefficient, lvl); }
    float MagnusFalloff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagnusFalloff, lvl); }
    Distance HitRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HitRadius, lvl); }
    float DragCoefficient(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DragCoefficient, lvl); }
    Duration MinDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinDelay, lvl); }
    Duration MaxDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxDelay, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HitRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SeasonalTi10SoccerBall) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SeasonalTi10SoccerBall), "SeasonalTi10SoccerBall must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SeasonalTi11BubbleGun : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalTi11BubbleGun;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
    Duration ThinkInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ThinkInterval, lvl); }
    float MaxCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxCharges, lvl); }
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
static_assert(sizeof(SeasonalTi11BubbleGun) == sizeof(CToggleAbility) && __is_trivially_copyable(SeasonalTi11BubbleGun), "SeasonalTi11BubbleGun must stay a CToggleAbility-sized trivially copyable wrapper");
class SeasonalTi11CongaLine : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalTi11CongaLine;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
    Duration DanceInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DanceInterval, lvl); }
    Duration GestureDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::GestureDuration, lvl); }
    Distance CatchUpDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CatchUpDistance, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float SlowAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowAmount, lvl); }
    Duration MaxDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::GestureDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowAmount, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SeasonalTi11CongaLine) == sizeof(CToggleAbility) && __is_trivially_copyable(SeasonalTi11CongaLine), "SeasonalTi11CongaLine must stay a CToggleAbility-sized trivially copyable wrapper");
class SeasonalTi11Duel : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalTi11Duel;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float ModelScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScale, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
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
static_assert(sizeof(SeasonalTi11Duel) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SeasonalTi11Duel), "SeasonalTi11Duel must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SeasonalTi9Banner : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalTi9Banner;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    float Size(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Size, lvl); }
    float MaxSimultaneous(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSimultaneous, lvl); }
    Duration Lifetime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Lifetime, lvl); }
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
static_assert(sizeof(SeasonalTi9Banner) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SeasonalTi9Banner), "SeasonalTi9Banner must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SeasonalTi9Instruments : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalTi9Instruments;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    float Size(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Size, lvl); }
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
static_assert(sizeof(SeasonalTi9Instruments) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SeasonalTi9Instruments), "SeasonalTi9Instruments must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SeasonalTi9Monkey : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalTi9Monkey;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance AttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRange, lvl); }
    float AttackTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackTime, lvl); }
    float AttackProjectileTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackProjectileTime, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float TurnTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnTime, lvl); }
    float TurnAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnAngle, lvl); }
    float ShootAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShootAngle, lvl); }
    float DebuffTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DebuffTime, lvl); }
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
static_assert(sizeof(SeasonalTi9Monkey) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SeasonalTi9Monkey), "SeasonalTi9Monkey must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SeasonalTi9Shovel : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SeasonalTi9Shovel;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos ChannelPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vChannelPos); } // m_vChannelPos
    bool IsUnderwater() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsUnderwater); } // m_bIsUnderwater
    int32_t PhaseStartFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPhaseStartFXIndex); } // m_nPhaseStartFXIndex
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
static_assert(sizeof(SeasonalTi9Shovel) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SeasonalTi9Shovel), "SeasonalTi9Shovel must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class ShootFirework : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::ShootFirework;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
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
static_assert(sizeof(ShootFirework) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(ShootFirework), "ShootFirework must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class ThrowCoal : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ThrowCoal;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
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
static_assert(sizeof(ThrowCoal) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ThrowCoal), "ThrowCoal must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class ThrowSnowball : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ThrowSnowball;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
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
static_assert(sizeof(ThrowSnowball) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ThrowSnowball), "ThrowSnowball must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
