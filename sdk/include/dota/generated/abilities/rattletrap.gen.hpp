#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'rattletrap' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class RattletrapArmorPower : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::RattletrapArmorPower;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamagePerArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerArmor, lvl); }
    float DamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageTooltip, lvl); }
    bool CanConsumeChainmail(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::CanConsumeChainmail, lvl); }
    float ArmorPerChainmail(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorPerChainmail, lvl); }
    float ModelScalePerChainmail(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScalePerChainmail, lvl); }
    float ModelScaleMaximum(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScaleMaximum, lvl); }
    float HealthBarOffsetPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthBarOffsetPerStack, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerArmor, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthBarOffsetPerStack, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RattletrapArmorPower) == sizeof(CAbilityBase) && __is_trivially_copyable(RattletrapArmorPower), "RattletrapArmorPower must stay a CAbilityBase-sized trivially copyable wrapper");
class RattletrapBatteryAssault : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::RattletrapBatteryAssault;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance OverclockingRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::OverclockingRadius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration Interval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Interval, lvl); }
    float CreepDamageMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepDamageMultiplier, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(RattletrapBatteryAssault) == sizeof(CNoTargetAbility) && __is_trivially_copyable(RattletrapBatteryAssault), "RattletrapBatteryAssault must stay a CNoTargetAbility-sized trivially copyable wrapper");
class RattletrapHookshot : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::RattletrapHookshot;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos ProjectileVelocity() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileVelocity); } // m_vProjectileVelocity
    bool Retract() const noexcept { return ReadField<bool>(schema::FieldId::m_bRetract); } // m_bRetract
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Handle SourceCaster() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceCaster); } // m_hSourceCaster
    Distance LatchRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LatchRadius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance StunRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StunRadius, lvl); }
    Distance RadiusAlly(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusAlly, lvl); }
    Duration CooldownRefundAlly(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownRefundAlly, lvl); }
    Duration AllyShieldDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AllyShieldDuration, lvl); }
    float AlliedArmorBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AlliedArmorBonus, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LatchRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RattletrapHookshot) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(RattletrapHookshot), "RattletrapHookshot must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class RattletrapJetpack : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::RattletrapJetpack;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float BonusSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpeed, lvl); }
    float TurnRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRate, lvl); }
    float Height(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Height, lvl); }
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
static_assert(sizeof(RattletrapJetpack) == sizeof(CNoTargetAbility) && __is_trivially_copyable(RattletrapJetpack), "RattletrapJetpack must stay a CNoTargetAbility-sized trivially copyable wrapper");
class RattletrapOverclocking : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::RattletrapOverclocking;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float BonusArmorPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmorPct, lvl); }
    Distance BatteryAssaultRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BatteryAssaultRadius, lvl); }
    Distance CogsRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CogsRadius, lvl); }
    float HookshotDamageBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HookshotDamageBonusPct, lvl); }
    float HookshotRadiusBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HookshotRadiusBonusPct, lvl); }
    Duration HookshotDurationBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HookshotDurationBonusPct, lvl); }
    Duration RocketFlareInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RocketFlareInterval, lvl); }
    float RocketFlareOffsetPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RocketFlareOffsetPct, lvl); }
    float RocketFlareRockets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RocketFlareRockets, lvl); }
    Duration RocketFlareDurationPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RocketFlareDurationPct, lvl); }
    float RocketFlareDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RocketFlareDamagePct, lvl); }
    float JetpackBonusSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::JetpackBonusSpeed, lvl); }
    float JetpackTurnRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::JetpackTurnRate, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HookshotDamageBonusPct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BatteryAssaultRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RattletrapOverclocking) == sizeof(CNoTargetAbility) && __is_trivially_copyable(RattletrapOverclocking), "RattletrapOverclocking must stay a CNoTargetAbility-sized trivially copyable wrapper");
class RattletrapPowerCogs : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::RattletrapPowerCogs;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance CogsRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CogsRadius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Mana ManaBurn(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaBurn, lvl); }
    float ManaBurnAsDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaBurnAsDamagePct, lvl); }
    float MagicBarrier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicBarrier, lvl); }
    float AttacksToDestroy(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttacksToDestroy, lvl); }
    Distance PushLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PushLength, lvl); }
    Duration PushDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PushDuration, lvl); }
    Distance TriggerDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TriggerDistance, lvl); }
    float InsideCogsDistanceReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InsideCogsDistanceReduction, lvl); }
    float ExtraPullBuffer(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExtraPullBuffer, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance ProjectileDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileDistance, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float DebuffImmuneInsideCogs(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DebuffImmuneInsideCogs, lvl); }
    Duration PushDurationOverclock(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PushDurationOverclock, lvl); }
    Distance CogsRadiusOverclock(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CogsRadiusOverclock, lvl); }
    Distance TriggerDistanceOverclock(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TriggerDistanceOverclock, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CogsRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RattletrapPowerCogs) == sizeof(CNoTargetAbility) && __is_trivially_copyable(RattletrapPowerCogs), "RattletrapPowerCogs must stay a CNoTargetAbility-sized trivially copyable wrapper");
class RattletrapRocketFlare : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::RattletrapRocketFlare;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPct, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Distance ProjectileVisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileVisionRadius, lvl); }
    Duration ProjectileVisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ProjectileVisionDuration, lvl); }
    float ProjectileVisionTickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProjectileVisionTickRate, lvl); }
    float TrueSight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TrueSight, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RattletrapRocketFlare) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(RattletrapRocketFlare), "RattletrapRocketFlare must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
