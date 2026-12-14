#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'spectre' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class SpectreDesolate : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SpectreDesolate;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Damage IllusionDamageOutgoing(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::IllusionDamageOutgoing, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(SpectreDesolate) == sizeof(CAbilityBase) && __is_trivially_copyable(SpectreDesolate), "SpectreDesolate must stay a CAbilityBase-sized trivially copyable wrapper");
class SpectreDispersion : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SpectreDispersion;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamageReflectionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReflectionPct, lvl); }
    Distance MinRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinRadius, lvl); }
    Distance MaxRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxRadius, lvl); }
    Duration ActivationCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActivationCooldown, lvl); }
    Mana ActivationManacost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ActivationManacost, lvl); }
    float ActivationBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ActivationBonusPct, lvl); }
    Duration ActivationDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActivationDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReflectionPct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActivationDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SpectreDispersion) == sizeof(CAbilityBase) && __is_trivially_copyable(SpectreDispersion), "SpectreDispersion must stay a CAbilityBase-sized trivially copyable wrapper");
class SpectreHaunt : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SpectreHaunt;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    bool ScepterFearConsumed() const noexcept { return ReadField<bool>(schema::FieldId::m_bScepterFearConsumed); } // m_bScepterFearConsumed
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration ScepterCooldownReductionTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterCooldownReductionTooltip, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage IllusionDamageOutgoing(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::IllusionDamageOutgoing, lvl); }
    float IllusionEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionEffectiveness, lvl); }
    float TooltipOutgoing(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipOutgoing, lvl); }
    float IllusionDamageIncoming(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionDamageIncoming, lvl); }
    float TooltipIllusionTotalDamageIncoming(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipIllusionTotalDamageIncoming, lvl); }
    Duration AttackDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AttackDelay, lvl); }
    float DestroyIfTargetIsDead(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DestroyIfTargetIsDead, lvl); }
    Duration FearDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FearDuration, lvl); }
    Distance FearAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FearAoe, lvl); }
    float FearMovespeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FearMovespeedSlow, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionDamageOutgoing, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FearMovespeedSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SpectreHaunt) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SpectreHaunt), "SpectreHaunt must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SpectreHauntSingle : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SpectreHauntSingle;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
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
static_assert(sizeof(SpectreHauntSingle) == sizeof(CAbilityBase) && __is_trivially_copyable(SpectreHauntSingle), "SpectreHauntSingle must stay a CAbilityBase-sized trivially copyable wrapper");
class SpectreReality : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SpectreReality;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t ProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nProjectileID); } // m_nProjectileID
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    WorldPos IllusionLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vIllusionLocation); } // m_vIllusionLocation
    Handle Illusion() const noexcept { return ReadField<Handle>(schema::FieldId::m_hIllusion); } // m_hIllusion
    float CastDaggerOnTarget(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastDaggerOnTarget, lvl); }
    float MayTargetShadowStep(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MayTargetShadowStep, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration TravelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TravelTime, lvl); }
    float MinSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinSpeed, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::MayTargetShadowStep, lvl); }
};
static_assert(sizeof(SpectreReality) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SpectreReality), "SpectreReality must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SpectreSpectral : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SpectreSpectral;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float LingerTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LingerTime, lvl); }
    float SpeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedBonus, lvl); }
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
static_assert(sizeof(SpectreSpectral) == sizeof(CAbilityBase) && __is_trivially_copyable(SpectreSpectral), "SpectreSpectral must stay a CAbilityBase-sized trivially copyable wrapper");
class SpectreSpectralDagger : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SpectreSpectralDagger;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    float CreateInterval() const noexcept { return ReadField<float>(schema::FieldId::m_fCreateInterval); } // m_fCreateInterval
    float LastCreate() const noexcept { return ReadField<float>(schema::FieldId::m_fLastCreate); } // m_fLastCreate
    WorldPos LastPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vecLastPosition); } // m_vecLastPosition
    bool IsTrackingProjectile() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsTrackingProjectile); } // m_bIsTrackingProjectile
    bool IsThinkHit() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsThinkHit); } // m_bIsThinkHit
    Handle TrackingTarget() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTrackingTarget); } // m_hTrackingTarget
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance DaggerRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DaggerRadius, lvl); }
    float BonusMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovespeed_2, lvl); }
    Duration DaggerPathDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DaggerPathDuration, lvl); }
    Duration HeroPathDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::HeroPathDuration, lvl); }
    float BuffPersistence(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BuffPersistence, lvl); }
    Distance PathRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PathRadius, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    float DaggerGracePeriod(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DaggerGracePeriod, lvl); }
    bool AppliesDesolate(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::AppliesDesolate, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DaggerRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DaggerPathDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SpectreSpectralDagger) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(SpectreSpectralDagger), "SpectreSpectralDagger must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
