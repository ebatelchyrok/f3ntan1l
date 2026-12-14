#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'monkey_king' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class MonkeyKingBoundlessStrike : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MonkeyKingBoundlessStrike;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    bool IsAltCastState() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsAltCastState); } // m_bIsAltCastState
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance StrikeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StrikeRadius, lvl); }
    Damage StrikeFlatDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::StrikeFlatDamage, lvl); }
    float StrikeCritMult(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeCritMult, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Distance StrikeCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StrikeCastRange, lvl); }
    Duration SoldierSpawnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SoldierSpawnDuration, lvl); }
    float AccelerationZ(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AccelerationZ, lvl); }
    float MinHeightAboveLowest(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinHeightAboveLowest, lvl); }
    float MinHeightAboveHighest(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinHeightAboveHighest, lvl); }
    float MaxHorizontalAcceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHorizontalAcceleration, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SpringChannelPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpringChannelPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeFlatDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StrikeRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MonkeyKingBoundlessStrike) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MonkeyKingBoundlessStrike), "MonkeyKingBoundlessStrike must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class MonkeyKingJinguMastery : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MonkeyKingJinguMastery;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float RequiredHits(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RequiredHits, lvl); }
    Duration CounterDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CounterDuration, lvl); }
    float Charges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Charges, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float Lifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Lifesteal, lvl); }
    Duration MaxDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxDuration, lvl); }
    float BuffIsUndispellable(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BuffIsUndispellable, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CounterDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Lifesteal, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MonkeyKingJinguMastery) == sizeof(CAbilityBase) && __is_trivially_copyable(MonkeyKingJinguMastery), "MonkeyKingJinguMastery must stay a CAbilityBase-sized trivially copyable wrapper");
class MonkeyKingMischief : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MonkeyKingMischief;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float Movespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Movespeed_2, lvl); }
    Distance RevealRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RevealRadius, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration InvulDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InvulDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RevealRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InvulDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MonkeyKingMischief) == sizeof(CNoTargetAbility) && __is_trivially_copyable(MonkeyKingMischief), "MonkeyKingMischief must stay a CNoTargetAbility-sized trivially copyable wrapper");
class MonkeyKingPrimalSpring : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MonkeyKingPrimalSpring;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance ImpactRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Damage ImpactDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpactDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float ImpactMovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactMovementSlow, lvl); }
    Duration ImpactSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ImpactSlowDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ImpactSlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactMovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MonkeyKingPrimalSpring) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MonkeyKingPrimalSpring), "MonkeyKingPrimalSpring must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class MonkeyKingPrimalSpringEarly : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MonkeyKingPrimalSpringEarly;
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
static_assert(sizeof(MonkeyKingPrimalSpringEarly) == sizeof(CNoTargetAbility) && __is_trivially_copyable(MonkeyKingPrimalSpringEarly), "MonkeyKingPrimalSpringEarly must stay a CNoTargetAbility-sized trivially copyable wrapper");
class MonkeyKingTreeDance : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::MonkeyKingTreeDance;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float SpringLeapSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpringLeapSpeed, lvl); }
    Distance GroundJumpDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::GroundJumpDistance, lvl); }
    float LeapSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeapSpeed, lvl); }
    Distance GiveUpDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::GiveUpDistance, lvl); }
    Distance PerchedJumpDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PerchedJumpDistance, lvl); }
    Duration JumpDamageCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::JumpDamageCooldown, lvl); }
    float PerchedDayVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PerchedDayVision, lvl); }
    float PerchedNightVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PerchedNightVision, lvl); }
    float PerchedSpotHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PerchedSpotHeight, lvl); }
    Duration UnperchedStunnedDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::UnperchedStunnedDuration, lvl); }
    float TopLevelHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TopLevelHeight, lvl); }
    float ImpactDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamageTooltip, lvl); }
    float ImpactMovementSlowTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactMovementSlowTooltip, lvl); }
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    float MaxLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLevel, lvl); }
    float MaxLevelTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLevelTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamageTooltip, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::UnperchedStunnedDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactMovementSlowTooltip, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MonkeyKingTreeDance) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(MonkeyKingTreeDance), "MonkeyKingTreeDance must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class MonkeyKingUntransform : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MonkeyKingUntransform;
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
static_assert(sizeof(MonkeyKingUntransform) == sizeof(CNoTargetAbility) && __is_trivially_copyable(MonkeyKingUntransform), "MonkeyKingUntransform must stay a CNoTargetAbility-sized trivially copyable wrapper");
class MonkeyKingWukongsCommand : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MonkeyKingWukongsCommand;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance SecondRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SecondRadius, lvl); }
    Distance CastRangeValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    [[deprecated("Use CastRangeValue()")]] Distance Special_CastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance FirstRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FirstRadius, lvl); }
    Distance ThirdRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ThirdRadius, lvl); }
    float NumFirstSoldiers(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NumFirstSoldiers, lvl); }
    float NumSecondSoldiers(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NumSecondSoldiers, lvl); }
    float NumThirdSoldiers(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NumThirdSoldiers, lvl); }
    float MoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeed, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    float AttackSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedPct, lvl); }
    float DamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    float LeadershipTimeBuffer(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeadershipTimeBuffer, lvl); }
    Distance CastRangeScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeScepter, lvl); }
    float OuterAttackBuffer(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OuterAttackBuffer, lvl); }
    Duration CooldownScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownScepter, lvl); }
    Duration ScepterSpawnInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterSpawnInterval, lvl); }
    Duration ScepterSpawnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterSpawnDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SecondRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MonkeyKingWukongsCommand) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MonkeyKingWukongsCommand), "MonkeyKingWukongsCommand must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
