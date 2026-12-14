#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'brewmaster' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class BrewmasterCinderBrew : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterCinderBrew;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage BarrelImpactDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BarrelImpactDamage, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage TotalIgniteDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TotalIgniteDamage, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Duration ExtraDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ExtraDuration, lvl); }
    Distance ProjectileWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileWidth, lvl); }
    Distance BarrelWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BarrelWidth, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float MinMovement(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinMovement, lvl); }
    float MaxMovement(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxMovement, lvl); }
    Duration FearDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FearDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BarrelImpactDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BrewmasterCinderBrew) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(BrewmasterCinderBrew), "BrewmasterCinderBrew must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class BrewmasterDrunkenBrawler : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterDrunkenBrawler;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    int32_t BrawlActive() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iBrawlActive); } // m_iBrawlActive
    bool UpdateIcons() const noexcept { return ReadField<bool>(schema::FieldId::m_bUpdateIcons); } // m_bUpdateIcons
    int32_t DrunkenBrawlerFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nDrunkenBrawlerFX); } // m_nDrunkenBrawlerFX
    float MagicResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResist, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float DodgeChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DodgeChance, lvl); }
    float BonusMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMoveSpeed, lvl); }
    float CritChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritChance, lvl); }
    float CritMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritMultiplier, lvl); }
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    float StanceMultiplierTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StanceMultiplierTooltip, lvl); }
    Duration BrewedUpDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BrewedUpDuration, lvl); }
    Duration BrewedUpDurationExtend(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BrewedUpDurationExtend, lvl); }
    float BrewedUpBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BrewedUpBonus, lvl); }
    float HangoverTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HangoverTime, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BrewedUpDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BrewmasterDrunkenBrawler) == sizeof(CNoTargetAbility) && __is_trivially_copyable(BrewmasterDrunkenBrawler), "BrewmasterDrunkenBrawler must stay a CNoTargetAbility-sized trivially copyable wrapper");
class BrewmasterDrunkenHaze : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterDrunkenHaze;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float MissChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MissChance, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BrewmasterDrunkenHaze) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(BrewmasterDrunkenHaze), "BrewmasterDrunkenHaze must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class BrewmasterEarthHurlBoulder : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterEarthHurlBoulder;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(BrewmasterEarthHurlBoulder) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(BrewmasterEarthHurlBoulder), "BrewmasterEarthHurlBoulder must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class BrewmasterEarthPulverize : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterEarthPulverize;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage BonusBuildingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusBuildingDamage, lvl); }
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
static_assert(sizeof(BrewmasterEarthPulverize) == sizeof(CAbilityBase) && __is_trivially_copyable(BrewmasterEarthPulverize), "BrewmasterEarthPulverize must stay a CAbilityBase-sized trivially copyable wrapper");
class BrewmasterEarthSpellImmunity : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterEarthSpellImmunity;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MagicResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResist, lvl); }
    float StatusResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResist, lvl); }
    float SlowResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResist, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResist, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BrewmasterEarthSpellImmunity) == sizeof(CAbilityBase) && __is_trivially_copyable(BrewmasterEarthSpellImmunity), "BrewmasterEarthSpellImmunity must stay a CAbilityBase-sized trivially copyable wrapper");
class BrewmasterFirePermanentImmolation : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterFirePermanentImmolation;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(BrewmasterFirePermanentImmolation) == sizeof(CAbilityBase) && __is_trivially_copyable(BrewmasterFirePermanentImmolation), "BrewmasterFirePermanentImmolation must stay a CAbilityBase-sized trivially copyable wrapper");
class BrewmasterFirePhase : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterFirePhase;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float StatusResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResistance, lvl); }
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
static_assert(sizeof(BrewmasterFirePhase) == sizeof(CAbilityBase) && __is_trivially_copyable(BrewmasterFirePhase), "BrewmasterFirePhase must stay a CAbilityBase-sized trivially copyable wrapper");
class BrewmasterLiquidCourage : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterLiquidCourage;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration DrinkDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DrinkDuration, lvl); }
    float DamageThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
    Duration TriggerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TriggerDuration, lvl); }
    Duration DamageResetInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageResetInterval, lvl); }
    Duration TriggerCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TriggerCooldown, lvl); }
    float StatusResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResist, lvl); }
    float MinSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinSpeed, lvl); }
    float MaxSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSpeed, lvl); }
    float SpeedToggleTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedToggleTime, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration AbilityCastPoint(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCastPoint, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float MaxHpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHpRegen, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHpRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DrinkDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BrewmasterLiquidCourage) == sizeof(CAbilityBase) && __is_trivially_copyable(BrewmasterLiquidCourage), "BrewmasterLiquidCourage must stay a CAbilityBase-sized trivially copyable wrapper");
class BrewmasterPrimalCompanion : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterPrimalCompanion;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration CooldownOnDeath(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownOnDeath, lvl); }
    Damage CooldownOnTakeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CooldownOnTakeDamage, lvl); }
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
static_assert(sizeof(BrewmasterPrimalCompanion) == sizeof(CNoTargetAbility) && __is_trivially_copyable(BrewmasterPrimalCompanion), "BrewmasterPrimalCompanion must stay a CNoTargetAbility-sized trivially copyable wrapper");
class BrewmasterPrimalSplit : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterPrimalSplit;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Handle Primary() const noexcept { return ReadField<Handle>(schema::FieldId::m_hPrimary); } // m_hPrimary
    Handle Secondary() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSecondary); } // m_hSecondary
    Handle Tertiary() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTertiary); } // m_hTertiary
    Handle EarthScepterItem() const noexcept { return ReadField<Handle>(schema::FieldId::m_hEarthScepterItem); } // m_hEarthScepterItem
    Handle StormScepterItem() const noexcept { return ReadField<Handle>(schema::FieldId::m_hStormScepterItem); } // m_hStormScepterItem
    Handle FireScepterItem() const noexcept { return ReadField<Handle>(schema::FieldId::m_hFireScepterItem); } // m_hFireScepterItem
    float HurlBoulderCooldownTime() const noexcept { return ReadField<float>(schema::FieldId::m_fHurlBoulder_CooldownTime); } // m_fHurlBoulder_CooldownTime
    float HDispelMagicCooldownTime() const noexcept { return ReadField<float>(schema::FieldId::m_fHDispelMagic_CooldownTime); } // m_fHDispelMagic_CooldownTime
    float CycloneCooldownTime() const noexcept { return ReadField<float>(schema::FieldId::m_fCyclone_CooldownTime); } // m_fCyclone_CooldownTime
    float WindWalkCooldownTime() const noexcept { return ReadField<float>(schema::FieldId::m_fWindWalk_CooldownTime); } // m_fWindWalk_CooldownTime
    bool GainedScepterLevels() const noexcept { return ReadField<bool>(schema::FieldId::m_bGainedScepterLevels); } // m_bGainedScepterLevels
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration SplitDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SplitDuration, lvl); }
    float TooltipEarthBrewlingHp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipEarthBrewlingHp, lvl); }
    float TooltipEarthBrewlingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipEarthBrewlingDamage, lvl); }
    float TooltipStormBrewlingHp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipStormBrewlingHp, lvl); }
    float TooltipStormBrewlingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipStormBrewlingDamage, lvl); }
    float TooltipFireBrewlingHp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipFireBrewlingHp, lvl); }
    float TooltipFireBrewlingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipFireBrewlingDamage, lvl); }
    float CurrentHpAgi(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurrentHpAgi, lvl); }
    float CurrentDmgAgi(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurrentDmgAgi, lvl); }
    Health BonusBrewlingHp(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusBrewlingHp, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float PrimalSplitCancel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PrimalSplitCancel, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float GiveBrawlerPassive(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GiveBrawlerPassive, lvl); }
    float ScepterBonusLevels(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterBonusLevels, lvl); }
    float ScepterBrewlingItems(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterBrewlingItems, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipEarthBrewlingDamage, lvl); }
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
static_assert(sizeof(BrewmasterPrimalSplit) == sizeof(CNoTargetAbility) && __is_trivially_copyable(BrewmasterPrimalSplit), "BrewmasterPrimalSplit must stay a CNoTargetAbility-sized trivially copyable wrapper");
class BrewmasterPrimalSplitCancel : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterPrimalSplitCancel;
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
static_assert(sizeof(BrewmasterPrimalSplitCancel) == sizeof(CNoTargetAbility) && __is_trivially_copyable(BrewmasterPrimalSplitCancel), "BrewmasterPrimalSplitCancel must stay a CNoTargetAbility-sized trivially copyable wrapper");
class BrewmasterStormCyclone : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterStormCyclone;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration DurationHero(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationHero, lvl); }
    Duration DurationUnit(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationUnit, lvl); }
    Damage LandingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::LandingDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LandingDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationHero, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BrewmasterStormCyclone) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(BrewmasterStormCyclone), "BrewmasterStormCyclone must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class BrewmasterStormDispelMagic : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterStormDispelMagic;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(BrewmasterStormDispelMagic) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(BrewmasterStormDispelMagic), "BrewmasterStormDispelMagic must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class BrewmasterStormWindWalk : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterStormWindWalk;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusMovementSpeeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration FadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeTime, lvl); }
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
static_assert(sizeof(BrewmasterStormWindWalk) == sizeof(CNoTargetAbility) && __is_trivially_copyable(BrewmasterStormWindWalk), "BrewmasterStormWindWalk must stay a CNoTargetAbility-sized trivially copyable wrapper");
class BrewmasterThunderClap : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterThunderClap;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float AttackSpeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedSlow, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BrewmasterThunderClap) == sizeof(CNoTargetAbility) && __is_trivially_copyable(BrewmasterThunderClap), "BrewmasterThunderClap must stay a CNoTargetAbility-sized trivially copyable wrapper");
class BrewmasterVoidAstralPull : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterVoidAstralPull;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    WorldPos TargetPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTargetPos); } // m_vTargetPos
    WorldPos Endpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndpoint); } // m_vEndpoint
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(BrewmasterVoidAstralPull) == sizeof(CAbilityBase) && __is_trivially_copyable(BrewmasterVoidAstralPull), "BrewmasterVoidAstralPull must stay a CAbilityBase-sized trivially copyable wrapper");
class BrewmasterVoidAstralPulse : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::BrewmasterVoidAstralPulse;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BrewmasterVoidAstralPulse) == sizeof(CNoTargetAbility) && __is_trivially_copyable(BrewmasterVoidAstralPulse), "BrewmasterVoidAstralPulse must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
