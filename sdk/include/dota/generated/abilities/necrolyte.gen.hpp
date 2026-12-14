#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'necrolyte' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class NecrolyteDeathPulse : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::NecrolyteDeathPulse;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = true;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    bool IsDeathSeekerCast() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsDeathSeekerCast); } // m_bIsDeathSeekerCast
    Health Heal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::Heal, lvl); }
    Distance AreaOfEffect(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AreaOfEffect, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Heal, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NecrolyteDeathPulse) == sizeof(CNoTargetAbility) && __is_trivially_copyable(NecrolyteDeathPulse), "NecrolyteDeathPulse must stay a CNoTargetAbility-sized trivially copyable wrapper");
class NecrolyteDeathSeeker : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::NecrolyteDeathSeeker;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float ProjectileMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProjectileMultiplier, lvl); }
    Duration EtherealDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EtherealDuration, lvl); }
    float MagicResistanceReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistanceReduction, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EtherealDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NecrolyteDeathSeeker) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(NecrolyteDeathSeeker), "NecrolyteDeathSeeker must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class NecrolyteGhostShroud : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::NecrolyteGhostShroud;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance SlowAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SlowAoe, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Health HealBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealBonus, lvl); }
    float EnemiesNegativeHealBonusAsPctOfSelf(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnemiesNegativeHealBonusAsPctOfSelf, lvl); }
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    float MovementTransfer(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementTransfer, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealBonus, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowAoe, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NecrolyteGhostShroud) == sizeof(CNoTargetAbility) && __is_trivially_copyable(NecrolyteGhostShroud), "NecrolyteGhostShroud must stay a CNoTargetAbility-sized trivially copyable wrapper");
class NecrolyteHeartstopperAura : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NecrolyteHeartstopperAura;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Damage AuraDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AuraDamage, lvl); }
    float HealReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealReductionPct, lvl); }
    float HealRegenToDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealRegenToDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealReductionPct, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NecrolyteHeartstopperAura) == sizeof(CAbilityBase) && __is_trivially_copyable(NecrolyteHeartstopperAura), "NecrolyteHeartstopperAura must stay a CAbilityBase-sized trivially copyable wrapper");
class NecrolyteReapersScythe : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::NecrolyteReapersScythe;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float DamagePerHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerHealth, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float HpPerKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpPerKill, lvl); }
    float ManaPerKill(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaPerKill, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerHealth, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NecrolyteReapersScythe) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(NecrolyteReapersScythe), "NecrolyteReapersScythe must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class NecrolyteSadist : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NecrolyteSadist;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float Regen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Regen, lvl); }
    Distance BonusAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAoe, lvl); }
    float BonusSpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellAmp, lvl); }
    float HeroMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HeroMultiplier, lvl); }
    Duration RegenDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RegenDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Regen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RegenDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NecrolyteSadist) == sizeof(CAbilityBase) && __is_trivially_copyable(NecrolyteSadist), "NecrolyteSadist must stay a CAbilityBase-sized trivially copyable wrapper");
class NecrolyteSadistStop : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::NecrolyteSadistStop;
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
static_assert(sizeof(NecrolyteSadistStop) == sizeof(CNoTargetAbility) && __is_trivially_copyable(NecrolyteSadistStop), "NecrolyteSadistStop must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
