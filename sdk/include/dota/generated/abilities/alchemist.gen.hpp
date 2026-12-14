#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'alchemist' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class AlchemistAcidSpray : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::AlchemistAcidSpray;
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
    float ArmorReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorReduction, lvl); }
    float ArmorAllies(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorAllies, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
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
static_assert(sizeof(AlchemistAcidSpray) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(AlchemistAcidSpray), "AlchemistAcidSpray must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class AlchemistBerserkPotion : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::AlchemistBerserkPotion;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    float HpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    float MoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeed, lvl); }
    Duration ChemicalRageCooldownReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChemicalRageCooldownReductionPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AlchemistBerserkPotion) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(AlchemistBerserkPotion), "AlchemistBerserkPotion must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class AlchemistChemicalRage : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::AlchemistChemicalRage;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float TransformationTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TransformationTime, lvl); }
    float BaseAttackTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseAttackTime, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float BonusHealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealthRegen, lvl); }
    float BonusManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusManaRegen, lvl); }
    float BonusMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovespeed_2, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AlchemistChemicalRage) == sizeof(CNoTargetAbility) && __is_trivially_copyable(AlchemistChemicalRage), "AlchemistChemicalRage must stay a CNoTargetAbility-sized trivially copyable wrapper");
class AlchemistCorrosiveWeaponry : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AlchemistCorrosiveWeaponry;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStacks, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float SlowPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPerStack, lvl); }
    float AttackDmgPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackDmgPerStack, lvl); }
    float StacksPerAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StacksPerAttack, lvl); }
    float OneTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OneTooltip, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPerStack, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AlchemistCorrosiveWeaponry) == sizeof(CAbilityBase) && __is_trivially_copyable(AlchemistCorrosiveWeaponry), "AlchemistCorrosiveWeaponry must stay a CAbilityBase-sized trivially copyable wrapper");
class AlchemistGoblinsGreed : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AlchemistGoblinsGreed;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float BonusGold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusGold, lvl); }
    float BonusGoldTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusGoldTooltip, lvl); }
    float BonusBonusGold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusBonusGold, lvl); }
    float BonusGoldPerScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusGoldPerScepter, lvl); }
    float BountyMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BountyMultiplier, lvl); }
    float BonusGoldCap(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusGoldCap, lvl); }
    float BonusGoldCapTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusGoldCapTooltip, lvl); }
    Damage ScepterBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ScepterBonusDamage, lvl); }
    float ScepterBonusDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterBonusDamageTooltip, lvl); }
    float ScepterSpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterSpellAmp, lvl); }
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
static_assert(sizeof(AlchemistGoblinsGreed) == sizeof(CAbilityBase) && __is_trivially_copyable(AlchemistGoblinsGreed), "AlchemistGoblinsGreed must stay a CAbilityBase-sized trivially copyable wrapper");
class AlchemistUnstableConcoction : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::AlchemistUnstableConcoction;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float BrewTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BrewTime, lvl); }
    float BrewExplosion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BrewExplosion, lvl); }
    float MinStun(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinStun, lvl); }
    float MaxStun(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStun, lvl); }
    Damage MinDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MinDamage, lvl); }
    Damage MaxDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MaxDamage, lvl); }
    float MoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeed, lvl); }
    Duration ChemicalRageCooldownReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChemicalRageCooldownReductionPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinDamage, lvl); }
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
static_assert(sizeof(AlchemistUnstableConcoction) == sizeof(CNoTargetAbility) && __is_trivially_copyable(AlchemistUnstableConcoction), "AlchemistUnstableConcoction must stay a CNoTargetAbility-sized trivially copyable wrapper");
class AlchemistUnstableConcoctionThrow : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::AlchemistUnstableConcoctionThrow;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float CookTime() const noexcept { return ReadField<float>(schema::FieldId::m_fCookTime); } // m_fCookTime
    WorldPos ProjectileLoc() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLoc); } // m_vProjectileLoc
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Distance MidairExplosionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MidairExplosionRadius, lvl); }
    float BrewTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BrewTime, lvl); }
    float MinStun(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinStun, lvl); }
    float MaxStun(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStun, lvl); }
    Damage MinDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MinDamage, lvl); }
    Damage MaxDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MaxDamage, lvl); }
    float BrewExplosion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BrewExplosion, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MidairExplosionRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AlchemistUnstableConcoctionThrow) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(AlchemistUnstableConcoctionThrow), "AlchemistUnstableConcoctionThrow must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
