#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'lone_druid' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class LoneDruidEntanglingClaws : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidEntanglingClaws;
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
static_assert(sizeof(LoneDruidEntanglingClaws) == sizeof(CAbilityBase) && __is_trivially_copyable(LoneDruidEntanglingClaws), "LoneDruidEntanglingClaws must stay a CAbilityBase-sized trivially copyable wrapper");
class LoneDruidRabid : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidRabid;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMoveSpeed, lvl); }
    Duration RabidDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RabidDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RabidDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LoneDruidRabid) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LoneDruidRabid), "LoneDruidRabid must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LoneDruidSavageRoar : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidSavageRoar;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float BonusSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float OnlyAffectsPlayerUnits(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OnlyAffectsPlayerUnits, lvl); }
    Distance ShardRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardRadius, lvl); }
    float ShardMovementSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardMovementSpeedPct, lvl); }
    float ShardAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardAttackSpeed, lvl); }
    Duration ShardDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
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
static_assert(sizeof(LoneDruidSavageRoar) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LoneDruidSavageRoar), "LoneDruidSavageRoar must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LoneDruidSavageRoarBear : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidSavageRoarBear;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float BonusSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float OnlyAffectsPlayerUnits(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OnlyAffectsPlayerUnits, lvl); }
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
static_assert(sizeof(LoneDruidSavageRoarBear) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LoneDruidSavageRoarBear), "LoneDruidSavageRoarBear must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LoneDruidSpiritBear : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidSpiritBear;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    bool LevelChanged() const noexcept { return ReadField<bool>(schema::FieldId::m_bLevelChanged); } // m_bLevelChanged
    Handle Bear() const noexcept { return ReadField<Handle>(schema::FieldId::m_hBear); } // m_hBear
    Handle PreBear() const noexcept { return ReadField<Handle>(schema::FieldId::m_hPreBear); } // m_hPreBear
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float BearAttackLeashRangeTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BearAttackLeashRangeTooltip, lvl); }
    float BearHp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BearHp, lvl); }
    float BearRegenTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BearRegenTooltip, lvl); }
    float BearBat(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BearBat, lvl); }
    float BearArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BearArmor, lvl); }
    Damage BacklashDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BacklashDamage, lvl); }
    float BearMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BearMovespeed, lvl); }
    float BearMagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BearMagicResistance, lvl); }
    Health BonusBearHp(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusBearHp, lvl); }
    float BonusBearArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusBearArmor, lvl); }
    float DamageGainPerDruidLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageGainPerDruidLevel, lvl); }
    float HpGainPerDruidLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpGainPerDruidLevel, lvl); }
    Duration ScepterGainedCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterGainedCooldown, lvl); }
    Distance BearAttackLeashRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BearAttackLeashRange, lvl); }
    float StrengthGainTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrengthGainTooltip, lvl); }
    float AgilityGainTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AgilityGainTooltip, lvl); }
    float IntelligenceGainTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntelligenceGainTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BacklashDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BearRegenTooltip, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LoneDruidSpiritBear) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LoneDruidSpiritBear), "LoneDruidSpiritBear must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LoneDruidSpiritBearDefender : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidSpiritBearDefender;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamageShare(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageShare, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageShare, lvl); }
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
static_assert(sizeof(LoneDruidSpiritBearDefender) == sizeof(CAbilityBase) && __is_trivially_copyable(LoneDruidSpiritBearDefender), "LoneDruidSpiritBearDefender must stay a CAbilityBase-sized trivially copyable wrapper");
class LoneDruidSpiritBearDemolish : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidSpiritBearDemolish;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage BonusBuildingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusBuildingDamage, lvl); }
    Damage BonusDamageAgainstEntangled(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamageAgainstEntangled, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusBuildingDamage, lvl); }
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
static_assert(sizeof(LoneDruidSpiritBearDemolish) == sizeof(CAbilityBase) && __is_trivially_copyable(LoneDruidSpiritBearDemolish), "LoneDruidSpiritBearDemolish must stay a CAbilityBase-sized trivially copyable wrapper");
class LoneDruidSpiritBearEntangle : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidSpiritBearEntangle;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration EntangleDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EntangleDuration, lvl); }
    float SpiritBearCountersAppliedTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpiritBearCountersAppliedTooltip, lvl); }
    Duration CounterDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CounterDuration, lvl); }
    float HitsRequired(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HitsRequired, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EntangleDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LoneDruidSpiritBearEntangle) == sizeof(CAbilityBase) && __is_trivially_copyable(LoneDruidSpiritBearEntangle), "LoneDruidSpiritBearEntangle must stay a CAbilityBase-sized trivially copyable wrapper");
class LoneDruidSpiritBearFetch : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidSpiritBearFetch;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance DragDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DragDistance, lvl); }
    Distance BreakDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BreakDistance, lvl); }
    float SelfSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfSlow, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LoneDruidSpiritBearFetch) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(LoneDruidSpiritBearFetch), "LoneDruidSpiritBearFetch must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class LoneDruidSpiritBearReturn : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidSpiritBearReturn;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    int32_t FXCaster() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXCaster); } // m_nFXCaster
    int32_t FXOrigin() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXOrigin); } // m_nFXOrigin
    Duration AbilityChannelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChannelTime, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float ChannelTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChannelTooltip, lvl); }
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
static_assert(sizeof(LoneDruidSpiritBearReturn) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LoneDruidSpiritBearReturn), "LoneDruidSpiritBearReturn must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LoneDruidSpiritBearSpiritLink : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidSpiritBearSpiritLink;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusMovementSpeedDruid(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedDruid, lvl); }
    float BonusMovementSpeedBear(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedBear, lvl); }
    float LifestealPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealPercent, lvl); }
    float CreepLifestealPenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepLifestealPenalty, lvl); }
    float LifestealBothWays(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealBothWays, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ActiveBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActiveBonus, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealPercent, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LoneDruidSpiritBearSpiritLink) == sizeof(CAbilityBase) && __is_trivially_copyable(LoneDruidSpiritBearSpiritLink), "LoneDruidSpiritBearSpiritLink must stay a CAbilityBase-sized trivially copyable wrapper");
class LoneDruidSpiritLink : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidSpiritLink;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusMovementSpeedDruid(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedDruid, lvl); }
    float BonusMovementSpeedBear(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedBear, lvl); }
    float LifestealPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealPercent, lvl); }
    float CreepLifestealPenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepLifestealPenalty, lvl); }
    float LifestealBothWays(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealBothWays, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ActiveBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActiveBonus, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealPercent, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LoneDruidSpiritLink) == sizeof(CAbilityBase) && __is_trivially_copyable(LoneDruidSpiritLink), "LoneDruidSpiritLink must stay a CAbilityBase-sized trivially copyable wrapper");
class LoneDruidTrueForm : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidTrueForm;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Health BonusHp(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHp, lvl); }
    Damage BonusAttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusAttackDamage, lvl); }
    float AttackSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedPct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float TransformationTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TransformationTime, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float TransformBear(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TransformBear, lvl); }
    float BonusSlowResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSlowResistance, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSlowResistance, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LoneDruidTrueForm) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LoneDruidTrueForm), "LoneDruidTrueForm must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LoneDruidTrueFormBattleCry : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidTrueFormBattleCry;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Duration CryDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CryDuration, lvl); }
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CryDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LoneDruidTrueFormBattleCry) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LoneDruidTrueFormBattleCry), "LoneDruidTrueFormBattleCry must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LoneDruidTrueFormDruid : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LoneDruidTrueFormDruid;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float TransformationTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TransformationTime, lvl); }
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
static_assert(sizeof(LoneDruidTrueFormDruid) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LoneDruidTrueFormDruid), "LoneDruidTrueFormDruid must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
