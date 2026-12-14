#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'lina' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class LinaDragonSlave : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::LinaDragonSlave;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    float Field_FlDamage() const noexcept { return ReadField<float>(schema::FieldId::m_flDamage); } // m_flDamage
    Distance DragonSlaveWidthEnd(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DragonSlaveWidthEnd, lvl); }
    Damage DragonSlaveDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DragonSlaveDamage, lvl); }
    Distance DragonSlaveDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DragonSlaveDistance, lvl); }
    float DragonSlaveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DragonSlaveSpeed, lvl); }
    Distance DragonSlaveWidthInitial(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DragonSlaveWidthInitial, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DragonSlaveDamage, lvl); }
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
static_assert(sizeof(LinaDragonSlave) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(LinaDragonSlave), "LinaDragonSlave must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class LinaFierySoul : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LinaFierySoul;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float FierySoulAttackSpeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FierySoulAttackSpeedBonus, lvl); }
    float FierySoulMoveSpeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FierySoulMoveSpeedBonus, lvl); }
    float FierySoulMaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FierySoulMaxStacks, lvl); }
    Duration FierySoulStackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FierySoulStackDuration, lvl); }
    Damage BonusSpellDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusSpellDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FierySoulStackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LinaFierySoul) == sizeof(CAbilityBase) && __is_trivially_copyable(LinaFierySoul), "LinaFierySoul must stay a CAbilityBase-sized trivially copyable wrapper");
class LinaFlameCloak : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LinaFlameCloak;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration FlameCloakDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FlameCloakDuration, lvl); }
    float MagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistance, lvl); }
    float SpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmp, lvl); }
    float Visualzdelta(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Visualzdelta, lvl); }
    float Zchangespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Zchangespeed, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FlameCloakDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LinaFlameCloak) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LinaFlameCloak), "LinaFlameCloak must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LinaLagunaBlade : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::LinaLagunaBlade;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float Field_FlDamage() const noexcept { return ReadField<float>(schema::FieldId::m_flDamage); } // m_flDamage
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DamageDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageDelay, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float PierceImmunity(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PierceImmunity, lvl); }
    Duration SuperchargeDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SuperchargeDuration, lvl); }
    float SuperchargeStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SuperchargeStacks, lvl); }
    float BarrierPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BarrierPct, lvl); }
    Duration BarrierDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BarrierDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SuperchargeDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LinaLagunaBlade) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(LinaLagunaBlade), "LinaLagunaBlade must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class LinaLightStrikeArray : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::LinaLightStrikeArray;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance LightStrikeArrayAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LightStrikeArrayAoe, lvl); }
    Damage LightStrikeArrayDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::LightStrikeArrayDamage, lvl); }
    Duration LightStrikeArrayDelayTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LightStrikeArrayDelayTime, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration LightStrikeArrayStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LightStrikeArrayStunDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LightStrikeArrayDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LightStrikeArrayStunDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LinaLightStrikeArray) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(LinaLightStrikeArray), "LinaLightStrikeArray must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class LinaSlowBurn : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LinaSlowBurn;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float ImpactDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamagePct, lvl); }
    float BurnDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnDamagePct, lvl); }
    Duration BurnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnDuration, lvl); }
    float AdditionalTickTotalDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AdditionalTickTotalDamageTooltip, lvl); }
    float TargetCritMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TargetCritMultiplier, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamagePct, lvl); }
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
static_assert(sizeof(LinaSlowBurn) == sizeof(CAbilityBase) && __is_trivially_copyable(LinaSlowBurn), "LinaSlowBurn must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
