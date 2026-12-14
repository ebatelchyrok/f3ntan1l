#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'visage' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class VisageGraveChill : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::VisageGraveChill;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration ChillDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChillDuration, lvl); }
    float MovespeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonus, lvl); }
    float AttackspeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackspeedBonus, lvl); }
    Distance TargetRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TargetRadius, lvl); }
    float Penalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Penalty, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChillDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VisageGraveChill) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(VisageGraveChill), "VisageGraveChill must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class VisageGravekeepersCloak : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::VisageGravekeepersCloak;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Handle SourceAbility() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceAbility); } // m_hSourceAbility
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float MaxLayers(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLayers, lvl); }
    float DamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReduction, lvl); }
    float RecoveryTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RecoveryTime, lvl); }
    Damage MinimumDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MinimumDamage, lvl); }
    Damage MinimumDamageFamiliars(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MinimumDamageFamiliars, lvl); }
    float MaxDamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxDamageReduction, lvl); }
    float ShardHpRestorationPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardHpRestorationPct, lvl); }
    Duration ShardCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardCooldown, lvl); }
    Mana ShardManacost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ShardManacost, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinimumDamage, lvl); }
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
static_assert(sizeof(VisageGravekeepersCloak) == sizeof(CAbilityBase) && __is_trivially_copyable(VisageGravekeepersCloak), "VisageGravekeepersCloak must stay a CAbilityBase-sized trivially copyable wrapper");
class VisageLurker : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::VisageLurker;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStacks, lvl); }
    float StackGainTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackGainTime, lvl); }
    Duration CooldownSpeedPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownSpeedPerStack, lvl); }
    Duration LingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VisageLurker) == sizeof(CAbilityBase) && __is_trivially_copyable(VisageLurker), "VisageLurker must stay a CAbilityBase-sized trivially copyable wrapper");
class VisageSilentAsTheGrave : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::VisageSilentAsTheGrave;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration FlightDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FlightDuration, lvl); }
    float MovespeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonus, lvl); }
    Duration BonusDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BonusDuration, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float Invis(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Invis, lvl); }
    float FlyTimer(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FlyTimer, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FlightDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VisageSilentAsTheGrave) == sizeof(CNoTargetAbility) && __is_trivially_copyable(VisageSilentAsTheGrave), "VisageSilentAsTheGrave must stay a CNoTargetAbility-sized trivially copyable wrapper");
class VisageSoulAssumption : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::VisageSoulAssumption;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float Field_FDamage() const noexcept { return ReadField<float>(schema::FieldId::m_fDamage); } // m_fDamage
    int32_t ForcedStacks() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iForcedStacks); } // m_iForcedStacks
    int32_t Gold() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nGold); } // m_nGold
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float BoltSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BoltSpeed, lvl); }
    Damage SoulBaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SoulBaseDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Damage SoulChargeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SoulChargeDamage, lvl); }
    float SoulChargeGold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulChargeGold, lvl); }
    float GoldCreepPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldCreepPct, lvl); }
    float GoldGracePeriodHero(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldGracePeriodHero, lvl); }
    float GoldMaxTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldMaxTooltip, lvl); }
    float StackLimit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackLimit, lvl); }
    Duration StackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    Damage DamageLimit(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageLimit, lvl); }
    Damage DamageMin(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageMin, lvl); }
    Damage DamageMax(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageMax, lvl); }
    float TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TargetCount, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoulBaseDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
};
static_assert(sizeof(VisageSoulAssumption) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(VisageSoulAssumption), "VisageSoulAssumption must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class VisageStoneFormSelfCast : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::VisageStoneFormSelfCast;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance StunRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StunRadius, lvl); }
    Duration StunDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDelay, lvl); }
    Damage StunDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::StunDamage, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration StoneDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StoneDuration, lvl); }
    float HpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StunDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StunRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VisageStoneFormSelfCast) == sizeof(CNoTargetAbility) && __is_trivially_copyable(VisageStoneFormSelfCast), "VisageStoneFormSelfCast must stay a CNoTargetAbility-sized trivially copyable wrapper");
class VisageSummonFamiliars : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::VisageSummonFamiliars;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    bool GainedTalentDamage() const noexcept { return ReadField<bool>(schema::FieldId::m_bGainedTalentDamage); } // m_bGainedTalentDamage
    float FamiliarHp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FamiliarHp, lvl); }
    float FamiliarArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FamiliarArmor, lvl); }
    Distance FamiliarAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FamiliarAttackRange, lvl); }
    float FamiliarBaseMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FamiliarBaseMovespeed, lvl); }
    float FamiliarBounty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FamiliarBounty, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    Damage FamiliarAttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FamiliarAttackDamage, lvl); }
    Damage VisageBaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::VisageBaseDamage, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float FamiliarCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FamiliarCount, lvl); }
    float ArmorReductionPerHit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorReductionPerHit, lvl); }
    Duration ArmorReductionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ArmorReductionDuration, lvl); }
    float InFormation(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InFormation, lvl); }
    Distance BackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BackDistance, lvl); }
    Distance SideDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SideDistance, lvl); }
    Distance ReturnDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ReturnDistance, lvl); }
    Duration RecallDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RecallDuration, lvl); }
    Distance MaxDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxDistance, lvl); }
    Distance AttackRangeBuffer(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRangeBuffer, lvl); }
    Distance AdditionalTargetSearchRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AdditionalTargetSearchRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FamiliarAttackDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AdditionalTargetSearchRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ArmorReductionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::AdditionalTargetSearchRadius, lvl); }
};
static_assert(sizeof(VisageSummonFamiliars) == sizeof(CNoTargetAbility) && __is_trivially_copyable(VisageSummonFamiliars), "VisageSummonFamiliars must stay a CNoTargetAbility-sized trivially copyable wrapper");
class VisageSummonFamiliarsStoneForm : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::VisageSummonFamiliarsStoneForm;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance StunRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StunRadius, lvl); }
    Duration StunDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDelay, lvl); }
    Damage StunDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::StunDamage, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration StoneDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StoneDuration, lvl); }
    float HpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StunDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StunRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VisageSummonFamiliarsStoneForm) == sizeof(CNoTargetAbility) && __is_trivially_copyable(VisageSummonFamiliarsStoneForm), "VisageSummonFamiliarsStoneForm must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
