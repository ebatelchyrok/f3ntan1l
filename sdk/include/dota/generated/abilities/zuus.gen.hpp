#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'zuus' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class ZuusArcLightning : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ZuusArcLightning;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage ArcDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ArcDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float JumpCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::JumpCount, lvl); }
    bool HasUnlimitedJumps(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::HasUnlimitedJumps, lvl); }
    Duration JumpDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::JumpDelay, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcDamage, lvl); }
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
static_assert(sizeof(ZuusArcLightning) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ZuusArcLightning), "ZuusArcLightning must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class ZuusCloud : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::ZuusCloud;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance CloudRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CloudRadius, lvl); }
    Duration CloudDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CloudDuration, lvl); }
    Duration CloudBoltInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CloudBoltInterval, lvl); }
    float CloudBountyTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CloudBountyTooltip, lvl); }
    float TooltipFragilePips(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipFragilePips, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CloudRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CloudDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ZuusCloud) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(ZuusCloud), "ZuusCloud must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class ZuusHeavenlyJump : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ZuusHeavenlyJump;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance HopDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HopDistance, lvl); }
    Duration HopDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HopDuration, lvl); }
    float HopHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HopHeight, lvl); }
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MoveSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlow, lvl); }
    float AspdSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AspdSlow, lvl); }
    float Targets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Targets, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::Targets, lvl); }
};
static_assert(sizeof(ZuusHeavenlyJump) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ZuusHeavenlyJump), "ZuusHeavenlyJump must stay a CNoTargetAbility-sized trivially copyable wrapper");
class ZuusLightningBolt : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ZuusLightningBolt;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    bool ZeusHasArcana() const noexcept { return ReadField<bool>(schema::FieldId::m_bZeusHasArcana); } // m_bZeusHasArcana
    Distance SpreadAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SpreadAoe, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance TrueSightRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TrueSightRadius_2, lvl); }
    Distance SightRadiusDay(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SightRadiusDay, lvl); }
    Distance SightRadiusNight(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SightRadiusNight, lvl); }
    Duration SightDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SightDuration, lvl); }
    Duration MinistunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinistunDuration, lvl); }
    float CreepDamageBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepDamageBonusPct, lvl); }
    Distance AoeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AoeRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AoeRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SightDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ZuusLightningBolt) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(ZuusLightningBolt), "ZuusLightningBolt must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class ZuusLightningHands : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::ZuusLightningHands;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
    float AttackSpeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagneticAttackSpeed, lvl); }
    float ArcLightningDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcLightningDamagePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcLightningDamagePct, lvl); }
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
static_assert(sizeof(ZuusLightningHands) == sizeof(CToggleAbility) && __is_trivially_copyable(ZuusLightningHands), "ZuusLightningHands must stay a CToggleAbility-sized trivially copyable wrapper");
class ZuusStaticField : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ZuusStaticField;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamageHealthPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageHealthPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageHealthPct, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageHealthPct, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ZuusStaticField) == sizeof(CAbilityBase) && __is_trivially_copyable(ZuusStaticField), "ZuusStaticField must stay a CAbilityBase-sized trivially copyable wrapper");
class ZuusThundergodsWrath : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ZuusThundergodsWrath;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    bool ZeusHasArcana() const noexcept { return ReadField<bool>(schema::FieldId::m_bZeusHasArcana); } // m_bZeusHasArcana
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance SightRadiusDay(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SightRadiusDay, lvl); }
    Distance SightRadiusNight(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SightRadiusNight, lvl); }
    Duration SightDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SightDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SightDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ZuusThundergodsWrath) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ZuusThundergodsWrath), "ZuusThundergodsWrath must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
