#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'lion' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class LionFingerOfDeath : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::LionFingerOfDeath;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance SplashRadiusScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRadiusScepter, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration CooldownScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownScepter, lvl); }
    float DamagePerKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerKill, lvl); }
    float GracePeriod(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GracePeriod, lvl); }
    Duration DamageDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageDelay, lvl); }
    Duration PunchDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PunchDuration, lvl); }
    float PunchBonusMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PunchBonusMovespeed, lvl); }
    Distance PunchAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PunchAttackRange, lvl); }
    Damage PunchBonusDamageBase(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::PunchBonusDamageBase, lvl); }
    Damage CleaveDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CleaveDamage, lvl); }
    Distance CleaveStartingWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CleaveStartingWidth, lvl); }
    Distance CleaveEndingWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CleaveEndingWidth, lvl); }
    Distance CleaveDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CleaveDistance, lvl); }
    Distance SplashRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplashRadiusScepter, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PunchDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LionFingerOfDeath) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(LionFingerOfDeath), "LionFingerOfDeath must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class LionImpale : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::LionImpale;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = true;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    Distance LengthBuffer(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LengthBuffer, lvl); }
    float ConeShaped(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ConeShaped, lvl); }
    Distance Width(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Width, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float PiercesImmunity(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PiercesImmunity, lvl); }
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
static_assert(sizeof(LionImpale) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(LionImpale), "LionImpale must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class LionManaDrain : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::LionManaDrain;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ManaPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaPerSecond, lvl); }
    Distance BreakDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BreakDistance, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    float Movespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Movespeed_2, lvl); }
    float MovespeedBonusWhenEmptyPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonusWhenEmptyPct, lvl); }
    float ShardBonusTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardBonusTargets, lvl); }
    float DamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    float MagicResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResist, lvl); }
    float AllyPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllyPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::ShardBonusTargets, lvl); }
};
static_assert(sizeof(LionManaDrain) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(LionManaDrain), "LionManaDrain must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class LionToHellAndBack : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LionToHellAndBack;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage DamageWindow(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageWindow, lvl); }
    float SpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmp, lvl); }
    float DebuffAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DebuffAmp, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageWindow, lvl); }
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
static_assert(sizeof(LionToHellAndBack) == sizeof(CAbilityBase) && __is_trivially_copyable(LionToHellAndBack), "LionToHellAndBack must stay a CAbilityBase-sized trivially copyable wrapper");
class LionVoodoo : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::LionVoodoo;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = true;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Movespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Movespeed_2, lvl); }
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
static_assert(sizeof(LionVoodoo) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(LionVoodoo), "LionVoodoo must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
