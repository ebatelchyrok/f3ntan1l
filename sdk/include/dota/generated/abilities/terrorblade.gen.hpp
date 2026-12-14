#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'terrorblade' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class TerrorbladeConjureImage : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TerrorbladeConjureImage;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration IllusionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Damage IllusionOutgoingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::IllusionOutgoingDamage, lvl); }
    float IllusionOutgoingTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionOutgoingTooltip, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float IllusionIncomingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionIncomingDamage, lvl); }
    float IllusionIncomingDamageTotalTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionIncomingDamageTotalTooltip, lvl); }
    float StrongIllusion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrongIllusion, lvl); }
    float ShowParticleEffect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShowParticleEffect, lvl); }
    float AppearAsIllusion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AppearAsIllusion, lvl); }
    float HpCostPerc(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpCostPerc, lvl); }
    float IllusionsSpawnWithFullHp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionsSpawnWithFullHp, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionOutgoingDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TerrorbladeConjureImage) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TerrorbladeConjureImage), "TerrorbladeConjureImage must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TerrorbladeDarkUnity : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TerrorbladeDarkUnity;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float InsideRadiusBonusDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InsideRadiusBonusDamagePct, lvl); }
    float OutsideRadiusBonusDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OutsideRadiusBonusDamagePct, lvl); }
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
static_assert(sizeof(TerrorbladeDarkUnity) == sizeof(CAbilityBase) && __is_trivially_copyable(TerrorbladeDarkUnity), "TerrorbladeDarkUnity must stay a CAbilityBase-sized trivially copyable wrapper");
class TerrorbladeDemonZeal : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TerrorbladeDemonZeal;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float BerserkBonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BerserkBonusAttackSpeed, lvl); }
    float BerserkBonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BerserkBonusMovementSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float HpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float HealthCostPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthCostPct, lvl); }
    float ReflectionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReflectionPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthCostPct, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TerrorbladeDemonZeal) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TerrorbladeDemonZeal), "TerrorbladeDemonZeal must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TerrorbladeMetamorphosis : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TerrorbladeMetamorphosis;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    bool BlockMetamorph() const noexcept { return ReadField<bool>(schema::FieldId::m_bBlockMetamorph); } // m_bBlockMetamorph
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float TransformationTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TransformationTime, lvl); }
    float BaseAttackTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseAttackTime, lvl); }
    Distance BonusRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusRange, lvl); }
    float TooltipAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipAttackRange, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float SpeedLoss(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedLoss, lvl); }
    float MetamorphAuraTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MetamorphAuraTooltip, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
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
static_assert(sizeof(TerrorbladeMetamorphosis) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TerrorbladeMetamorphosis), "TerrorbladeMetamorphosis must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TerrorbladeReflection : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::TerrorbladeReflection;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration IllusionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Damage IllusionOutgoingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::IllusionOutgoingDamage, lvl); }
    float IllusionEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionEffectiveness, lvl); }
    float IllusionOutgoingTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionOutgoingTooltip, lvl); }
    float MoveSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlow, lvl); }
    float AttackSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSlow, lvl); }
    bool IsGlobal(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::IsGlobal, lvl); }
    float RequiresVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RequiresVision, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionOutgoingDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TerrorbladeReflection) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(TerrorbladeReflection), "TerrorbladeReflection must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class TerrorbladeSunder : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::TerrorbladeSunder;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = true;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float HitPointMinimumPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HitPointMinimumPct, lvl); }
    float IgnoreMinimumPctForEnemies(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IgnoreMinimumPctForEnemies, lvl); }
    float IgnoreMinimumPctForEnemiesTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IgnoreMinimumPctForEnemiesTooltip, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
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
static_assert(sizeof(TerrorbladeSunder) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(TerrorbladeSunder), "TerrorbladeSunder must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class TerrorbladeTerrorWave : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TerrorbladeTerrorWave;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Handle SourceAbility() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceAbility); } // m_hSourceAbility
    Distance ScepterRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterRadius, lvl); }
    float ScepterSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterSpeed, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration FearDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FearDuration, lvl); }
    Duration ScepterSpawnDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterSpawnDelay, lvl); }
    Duration ScepterMetaDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterMetaDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FearDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TerrorbladeTerrorWave) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TerrorbladeTerrorWave), "TerrorbladeTerrorWave must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
