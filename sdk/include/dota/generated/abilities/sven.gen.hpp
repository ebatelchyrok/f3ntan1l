#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'sven' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class SvenGodsStrength : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SvenGodsStrength;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float GodsStrengthDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GodsStrengthDamage, lvl); }
    float BonusSlowResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSlowResistance, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GodsStrengthDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSlowResistance, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SvenGodsStrength) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SvenGodsStrength), "SvenGodsStrength must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SvenGreatCleave : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SvenGreatCleave;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance CleaveDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CleaveDistance, lvl); }
    Distance CleaveStartingWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CleaveStartingWidth, lvl); }
    Distance CleaveEndingWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CleaveEndingWidth, lvl); }
    Damage GreatCleaveDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::GreatCleaveDamage, lvl); }
    float StrengthBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrengthBonus, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GreatCleaveDamage, lvl); }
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
static_assert(sizeof(SvenGreatCleave) == sizeof(CAbilityBase) && __is_trivially_copyable(SvenGreatCleave), "SvenGreatCleave must stay a CAbilityBase-sized trivially copyable wrapper");
class SvenStormBolt : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SvenStormBolt;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    bool IsAltCastState() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsAltCastState); } // m_bIsAltCastState
    Distance CastRangeBonusScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRangeBonusScepter, lvl); }
    Distance BoltAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BoltAoe, lvl); }
    float BoltSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BoltSpeed, lvl); }
    Damage ScepterBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ScepterBonusDamage, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    Duration BoltStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BoltStunDuration, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    float BonusDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterBonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BoltStunDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SvenStormBolt) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SvenStormBolt), "SvenStormBolt must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SvenVanquisher : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SvenVanquisher;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePct, lvl); }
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
static_assert(sizeof(SvenVanquisher) == sizeof(CAbilityBase) && __is_trivially_copyable(SvenVanquisher), "SvenVanquisher must stay a CAbilityBase-sized trivially copyable wrapper");
class SvenWarcry : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SvenWarcry;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float Movespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Movespeed_2, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ShardPassiveArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardPassiveArmor, lvl); }
    float ShardPassiveMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardPassiveMovespeed, lvl); }
    float Undispellable(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Undispellable, lvl); }
    Distance ShardRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardRadius, lvl); }
    float BaseBarrierAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseBarrierAmount, lvl); }
    float BarrierPerStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BarrierPerStrength, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SvenWarcry) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SvenWarcry), "SvenWarcry must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SvenWrathOfGod : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SvenWrathOfGod;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusDamagePerStr(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePerStr, lvl); }
    float CurrentBonusDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurrentBonusDamageTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePerStr, lvl); }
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
static_assert(sizeof(SvenWrathOfGod) == sizeof(CAbilityBase) && __is_trivially_copyable(SvenWrathOfGod), "SvenWrathOfGod must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
