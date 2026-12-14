#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'elder_titan' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class ElderTitanAncestralSpirit : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::ElderTitanAncestralSpirit;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t CreepsHit() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nCreepsHit); } // m_nCreepsHit
    int32_t HeroesHit() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nHeroesHit); } // m_nHeroesHit
    bool IsReturning() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsReturning); } // m_bIsReturning
    Handle AncestralSpirit() const noexcept { return ReadField<Handle>(schema::FieldId::m_hAncestralSpirit); } // m_hAncestralSpirit
    uintptr_t MoveSpiritSwapAbility() const noexcept { return ReadField<uintptr_t>(schema::FieldId::m_strMoveSpiritSwapAbility); } // m_strMoveSpiritSwapAbility
    int32_t ReturnFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nReturnFXIndex); } // m_nReturnFXIndex
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Damage PassDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::PassDamage, lvl); }
    Duration SpiritDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpiritDuration, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float Controllable(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Controllable, lvl); }
    float MovePctCreeps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovePctCreeps, lvl); }
    float MovePctHeroes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovePctHeroes, lvl); }
    Damage DamageCreeps(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageCreeps, lvl); }
    Damage DamageHeroes(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageHeroes, lvl); }
    float ArmorCreeps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorCreeps, lvl); }
    float ArmorHeroes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorHeroes, lvl); }
    float MovePctCap(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovePctCap, lvl); }
    float ScepterMagicImmunePerHero(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterMagicImmunePerHero, lvl); }
    float ImmunityResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImmunityResist, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PassDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpiritDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ElderTitanAncestralSpirit) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(ElderTitanAncestralSpirit), "ElderTitanAncestralSpirit must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class ElderTitanEarthSplitter : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::ElderTitanEarthSplitter;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos TargetPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTargetPos); } // m_vTargetPos
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance CrackWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CrackWidth, lvl); }
    float DamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float CrackTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CrackTime, lvl); }
    Distance CrackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CrackDistance, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPct, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Distance VisionWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionWidth, lvl); }
    Duration VisionInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionInterval, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    float VisionStep(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VisionStep, lvl); }
    float TotalSteps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotalSteps, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ElderTitanEarthSplitter) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(ElderTitanEarthSplitter), "ElderTitanEarthSplitter must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class ElderTitanEchoStomp : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ElderTitanEchoStomp;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    bool StompedInvisibleHero() const noexcept { return ReadField<bool>(schema::FieldId::m_bStompedInvisibleHero); } // m_bStompedInvisibleHero
    int32_t FXIndexTitan() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexTitan); } // m_nFXIndexTitan
    int32_t FXIndexSpirit() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexSpirit); } // m_nFXIndexSpirit
    int32_t FXIndexTitanB() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexTitanB); } // m_nFXIndexTitanB
    int32_t FXIndexSpiritB() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexSpiritB); } // m_nFXIndexSpiritB
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage StompDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::StompDamage, lvl); }
    float CastTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastTime, lvl); }
    Duration SleepDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SleepDuration, lvl); }
    Duration InitialStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InitialStunDuration, lvl); }
    float AnimationRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AnimationRate, lvl); }
    Damage WakeDamageLimit(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::WakeDamageLimit, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    bool CanSwapPlaces(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::CanSwapPlaces, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StompDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SleepDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ElderTitanEchoStomp) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ElderTitanEchoStomp), "ElderTitanEchoStomp must stay a CNoTargetAbility-sized trivially copyable wrapper");
class ElderTitanEchoStompSpirit : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ElderTitanEchoStompSpirit;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float CastTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastTime, lvl); }
    Duration SleepDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SleepDuration, lvl); }
    Damage StompDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::StompDamage, lvl); }
    Damage WakeDamageLimit(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::WakeDamageLimit, lvl); }
    float AnimationRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AnimationRate, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    bool CanSwapPlaces(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::CanSwapPlaces, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StompDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SleepDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ElderTitanEchoStompSpirit) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ElderTitanEchoStompSpirit), "ElderTitanEchoStompSpirit must stay a CNoTargetAbility-sized trivially copyable wrapper");
class ElderTitanMomentum : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ElderTitanMomentum;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float ArmorFromMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorFromMovespeed, lvl); }
    float AttackSpeedFromMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedFromMovespeed, lvl); }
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
static_assert(sizeof(ElderTitanMomentum) == sizeof(CAbilityBase) && __is_trivially_copyable(ElderTitanMomentum), "ElderTitanMomentum must stay a CAbilityBase-sized trivially copyable wrapper");
class ElderTitanMoveSpirit : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::ElderTitanMoveSpirit;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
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
static_assert(sizeof(ElderTitanMoveSpirit) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(ElderTitanMoveSpirit), "ElderTitanMoveSpirit must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class ElderTitanNaturalOrder : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ElderTitanNaturalOrder;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float ArmorReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorReductionPct, lvl); }
    float MagicResistancePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistancePct, lvl); }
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
static_assert(sizeof(ElderTitanNaturalOrder) == sizeof(CAbilityBase) && __is_trivially_copyable(ElderTitanNaturalOrder), "ElderTitanNaturalOrder must stay a CAbilityBase-sized trivially copyable wrapper");
class ElderTitanNaturalOrderSpirit : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ElderTitanNaturalOrderSpirit;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float ArmorReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorReductionPct, lvl); }
    float MagicResistancePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistancePct, lvl); }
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
static_assert(sizeof(ElderTitanNaturalOrderSpirit) == sizeof(CAbilityBase) && __is_trivially_copyable(ElderTitanNaturalOrderSpirit), "ElderTitanNaturalOrderSpirit must stay a CAbilityBase-sized trivially copyable wrapper");
class ElderTitanReturnSpirit : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ElderTitanReturnSpirit;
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
static_assert(sizeof(ElderTitanReturnSpirit) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ElderTitanReturnSpirit), "ElderTitanReturnSpirit must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
