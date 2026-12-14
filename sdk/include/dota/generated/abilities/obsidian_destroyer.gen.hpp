#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'obsidian_destroyer' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class ObsidianDestroyerArcaneOrb : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::ObsidianDestroyerArcaneOrb;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    float ManaPoolDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaPoolDamagePct, lvl); }
    float ManaCostPercentage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaCostPercentage, lvl); }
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
static_assert(sizeof(ObsidianDestroyerArcaneOrb) == sizeof(CAutoCastAbility) && __is_trivially_copyable(ObsidianDestroyerArcaneOrb), "ObsidianDestroyerArcaneOrb must stay a CAutoCastAbility-sized trivially copyable wrapper");
class ObsidianDestroyerAstralImprisonment : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ObsidianDestroyerAstralImprisonment;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float CurrentDurationOverride() const noexcept { return ReadField<float>(schema::FieldId::m_flCurrentDurationOverride); } // m_flCurrentDurationOverride
    float CurrentPotency() const noexcept { return ReadField<float>(schema::FieldId::m_flCurrentPotency); } // m_flCurrentPotency
    float MaxChargesScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxChargesScepter, lvl); }
    Duration ChargeRestoreTimeScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChargeRestoreTimeScepter, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration PrisonDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PrisonDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    bool HasManaSteal(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::HasManaSteal, lvl); }
    float ManaCapacitySteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaCapacitySteal, lvl); }
    Duration ManaCapacityDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ManaCapacityDuration, lvl); }
    float AlliedMovementSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AlliedMovementSpeedPct, lvl); }
    Distance DamageRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DamageRadius, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float PercentageDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PercentageDamage, lvl); }
    float PercentageHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PercentageHeal, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PercentageHeal, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DamageRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PrisonDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ObsidianDestroyerAstralImprisonment) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ObsidianDestroyerAstralImprisonment), "ObsidianDestroyerAstralImprisonment must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class ObsidianDestroyerEquilibrium : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ObsidianDestroyerEquilibrium;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float ProcChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcChance, lvl); }
    Mana ManaRestore(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaRestore, lvl); }
    Mana ManaRestoreAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaRestoreAttack, lvl); }
    float ManaAsMs(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaAsMs, lvl); }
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
static_assert(sizeof(ObsidianDestroyerEquilibrium) == sizeof(CAbilityBase) && __is_trivially_copyable(ObsidianDestroyerEquilibrium), "ObsidianDestroyerEquilibrium must stay a CAbilityBase-sized trivially copyable wrapper");
class ObsidianDestroyerEssenceAura : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ObsidianDestroyerEssenceAura;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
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
static_assert(sizeof(ObsidianDestroyerEssenceAura) == sizeof(CAbilityBase) && __is_trivially_copyable(ObsidianDestroyerEssenceAura), "ObsidianDestroyerEssenceAura must stay a CAbilityBase-sized trivially copyable wrapper");
class ObsidianDestroyerOminousDiscernment : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ObsidianDestroyerOminousDiscernment;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusMaxManaPerInt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMaxManaPerInt, lvl); }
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
static_assert(sizeof(ObsidianDestroyerOminousDiscernment) == sizeof(CAbilityBase) && __is_trivially_copyable(ObsidianDestroyerOminousDiscernment), "ObsidianDestroyerOminousDiscernment must stay a CAbilityBase-sized trivially copyable wrapper");
class ObsidianDestroyerSanityEclipse : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::ObsidianDestroyerSanityEclipse;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage BaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseDamage, lvl); }
    float DamageMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageMultiplier, lvl); }
    Distance CastRangeValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    [[deprecated("Use CastRangeValue()")]] Distance Special_CastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    Damage IllusionBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::IllusionBonusDamage, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float PercentageDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PercentageDamage, lvl); }
    float PercentageHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PercentageHeal, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PercentageHeal, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ObsidianDestroyerSanityEclipse) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(ObsidianDestroyerSanityEclipse), "ObsidianDestroyerSanityEclipse must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
