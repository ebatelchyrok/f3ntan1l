#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'oracle' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class OracleClairvoyantCure : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::OracleClairvoyantCure;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float HealAmplification(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAmplification, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAmplification, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OracleClairvoyantCure) == sizeof(CAbilityBase) && __is_trivially_copyable(OracleClairvoyantCure), "OracleClairvoyantCure must stay a CAbilityBase-sized trivially copyable wrapper");
class OracleClairvoyantCurse : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::OracleClairvoyantCurse;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float SpellAmplification(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmplification, lvl); }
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
static_assert(sizeof(OracleClairvoyantCurse) == sizeof(CAbilityBase) && __is_trivially_copyable(OracleClairvoyantCurse), "OracleClairvoyantCurse must stay a CAbilityBase-sized trivially copyable wrapper");
class OracleFalsePromise : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::OracleFalsePromise;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float HealAmpPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAmpPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAmpPct, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OracleFalsePromise) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(OracleFalsePromise), "OracleFalsePromise must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class OracleFatesEdict : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::OracleFatesEdict;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    bool TargetIsAlly() const noexcept { return ReadField<bool>(schema::FieldId::m_bTargetIsAlly); } // m_bTargetIsAlly
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MagicDamageResistancePctTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicDamageResistancePctTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicDamageResistancePctTooltip, lvl); }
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
static_assert(sizeof(OracleFatesEdict) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(OracleFatesEdict), "OracleFatesEdict must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class OracleFortunesEnd : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::OracleFortunesEnd;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float StartTime() const noexcept { return ReadField<float>(schema::FieldId::m_flStartTime); } // m_flStartTime
    float Field_FlDuration() const noexcept { return ReadField<float>(schema::FieldId::m_flDuration); } // m_flDuration
    float Field_FlDamage() const noexcept { return ReadField<float>(schema::FieldId::m_flDamage); } // m_flDamage
    bool Absorbed() const noexcept { return ReadField<bool>(schema::FieldId::m_bAbsorbed); } // m_bAbsorbed
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float BoltSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BoltSpeed, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration ChannelTimeValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChannelTime, lvl); }
    [[deprecated("Use ChannelTimeValue()")]] Duration Special_ChannelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChannelTime, lvl); }
    Duration MinimumPurgeDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinimumPurgeDuration, lvl); }
    Duration MaximumPurgeDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaximumPurgeDuration, lvl); }
    float DamagePerBuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerBuff, lvl); }
    float HealPerDebuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPerDebuff, lvl); }
    float PurgeConstantly(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PurgeConstantly, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPerDebuff, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinimumPurgeDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OracleFortunesEnd) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(OracleFortunesEnd), "OracleFortunesEnd must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class OraclePrognosticate : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::OraclePrognosticate;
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
static_assert(sizeof(OraclePrognosticate) == sizeof(CAbilityBase) && __is_trivially_copyable(OraclePrognosticate), "OraclePrognosticate must stay a CAbilityBase-sized trivially copyable wrapper");
class OraclePurifyingFlames : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::OraclePurifyingFlames;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = true;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    bool TargetIsAlly() const noexcept { return ReadField<bool>(schema::FieldId::m_bTargetIsAlly); } // m_bTargetIsAlly
    Handle RecentTarget() const noexcept { return ReadField<Handle>(schema::FieldId::m_hRecentTarget); } // m_hRecentTarget
    float HealPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPerSecond, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float TotalHealTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotalHealTooltip, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    Damage DamageModifier(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageModifier, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPerSecond, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OraclePurifyingFlames) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(OraclePurifyingFlames), "OraclePurifyingFlames must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class OracleRainOfDestiny : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::OracleRainOfDestiny;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    float HealAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAmp, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAmp, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(OracleRainOfDestiny) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(OracleRainOfDestiny), "OracleRainOfDestiny must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
