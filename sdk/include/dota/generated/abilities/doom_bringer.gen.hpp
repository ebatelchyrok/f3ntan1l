#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'doom_bringer' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class DoomBringerDevilsBargain : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DoomBringerDevilsBargain;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DisableBuyback(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DisableBuyback, lvl); }
    float KillAssistGoldBonusPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KillAssistGoldBonusPercent, lvl); }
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
static_assert(sizeof(DoomBringerDevilsBargain) == sizeof(CAbilityBase) && __is_trivially_copyable(DoomBringerDevilsBargain), "DoomBringerDevilsBargain must stay a CAbilityBase-sized trivially copyable wrapper");
class DoomBringerDevour : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::DoomBringerDevour;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    bool IsAltCastState() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsAltCastState); } // m_bIsAltCastState
    float BonusGold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusGold, lvl); }
    float CreepLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepLevel, lvl); }
    float AbilityBonusLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityBonusLevel, lvl); }
    float HeroAbilityStealTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HeroAbilityStealTime, lvl); }
    float MagicResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResist, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    bool CanTargetAncient(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::CanTargetAncient, lvl); }
    float BonusAoePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAoePct, lvl); }
    float BonusSpellAmpPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellAmpPct, lvl); }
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
static_assert(sizeof(DoomBringerDevour) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(DoomBringerDevour), "DoomBringerDevour must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class DoomBringerDoom : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::DoomBringerDoom;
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
    float DeniablePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DeniablePct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    bool DoesBreak(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::DoesBreak, lvl); }
    bool DoesMute(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::DoesMute, lvl); }
    Distance ScepterAuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterAuraRadius, lvl); }
    bool AppliesDispelToSelf(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::AppliesDispelToSelf, lvl); }
    Duration UpgradeInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::UpgradeInterval, lvl); }
    float UpgradeAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UpgradeAmount, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterAuraRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DoomBringerDoom) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(DoomBringerDoom), "DoomBringerDoom must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class DoomBringerEmpty1 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DoomBringerEmpty1;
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
static_assert(sizeof(DoomBringerEmpty1) == sizeof(CAbilityBase) && __is_trivially_copyable(DoomBringerEmpty1), "DoomBringerEmpty1 must stay a CAbilityBase-sized trivially copyable wrapper");
class DoomBringerEmpty2 : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DoomBringerEmpty2;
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
static_assert(sizeof(DoomBringerEmpty2) == sizeof(CAbilityBase) && __is_trivially_copyable(DoomBringerEmpty2), "DoomBringerEmpty2 must stay a CAbilityBase-sized trivially copyable wrapper");
class DoomBringerInfernalBlade : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::DoomBringerInfernalBlade;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    Damage BurnDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BurnDamage, lvl); }
    float BurnDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnDamagePct, lvl); }
    Duration BurnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnDuration, lvl); }
    Duration MinistunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinistunDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnDamage, lvl); }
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
static_assert(sizeof(DoomBringerInfernalBlade) == sizeof(CAutoCastAbility) && __is_trivially_copyable(DoomBringerInfernalBlade), "DoomBringerInfernalBlade must stay a CAutoCastAbility-sized trivially copyable wrapper");
class DoomBringerLvlPain : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DoomBringerLvlPain;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusDamagePctBase(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePctBase, lvl); }
    Duration DamageDebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageDebuffDuration, lvl); }
    Distance SpreadRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SpreadRadius, lvl); }
    float LevelMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LevelMultiplier, lvl); }
    float BonusAtLevelPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAtLevelPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePctBase, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SpreadRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageDebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DoomBringerLvlPain) == sizeof(CAbilityBase) && __is_trivially_copyable(DoomBringerLvlPain), "DoomBringerLvlPain must stay a CAbilityBase-sized trivially copyable wrapper");
class DoomBringerScorchedEarth : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::DoomBringerScorchedEarth;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float DamagePerSecondTalentTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerSecondTalentTooltip, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusMovementSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedPct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    bool IsPermanent(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::IsPermanent, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DoomBringerScorchedEarth) == sizeof(CNoTargetAbility) && __is_trivially_copyable(DoomBringerScorchedEarth), "DoomBringerScorchedEarth must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
