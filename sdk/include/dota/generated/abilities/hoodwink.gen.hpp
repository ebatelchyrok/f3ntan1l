#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'hoodwink' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class HoodwinkAcornShot : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::HoodwinkAcornShot;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    uint32_t AcornTree() const noexcept { return ReadField<uint32_t>(schema::FieldId::m_nAcornTree); } // m_nAcornTree
    bool IsAltCastState() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsAltCastState); } // m_bIsAltCastState
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Damage AcornShotDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AcornShotDamage, lvl); }
    float BaseDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamagePct, lvl); }
    Distance BonusRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusRange, lvl); }
    float BounceCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BounceCount, lvl); }
    Distance BounceRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BounceRange, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Duration BounceDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BounceDelay, lvl); }
    bool CanBounceOffOfTrees(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::CanBounceOffOfTrees, lvl); }
    float BouncesAfterTreeBounce(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BouncesAfterTreeBounce, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AcornShotDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HoodwinkAcornShot) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(HoodwinkAcornShot), "HoodwinkAcornShot must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class HoodwinkBushwhack : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::HoodwinkBushwhack;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t ProjectileHandle() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nProjectileHandle); } // m_nProjectileHandle
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance TrapRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TrapRadius, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Damage TotalDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TotalDamage, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float AnimationRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AnimationRate, lvl); }
    float VisualHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VisualHeight, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotalDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TrapRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HoodwinkBushwhack) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(HoodwinkBushwhack), "HoodwinkBushwhack must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class HoodwinkDecoy : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::HoodwinkDecoy;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance DecoyDetonateRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DecoyDetonateRadius, lvl); }
    Duration DecoyStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DecoyStunDuration, lvl); }
    float ImagesDoDamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesDoDamagePercent, lvl); }
    float ImagesTakeDamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesTakeDamagePercent, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    float SharpshooterDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SharpshooterDamagePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesDoDamagePercent, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DecoyDetonateRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HoodwinkDecoy) == sizeof(CNoTargetAbility) && __is_trivially_copyable(HoodwinkDecoy), "HoodwinkDecoy must stay a CNoTargetAbility-sized trivially copyable wrapper");
class HoodwinkHuntersBoomerang : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::HoodwinkHuntersBoomerang;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration MarkDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MarkDuration, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPct, lvl); }
    float SpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmp, lvl); }
    float StatusResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResistance, lvl); }
    float Spread(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Spread, lvl); }
    Duration MinThrowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinThrowDuration, lvl); }
    Duration MaxThrowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxThrowDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MarkDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HoodwinkHuntersBoomerang) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(HoodwinkHuntersBoomerang), "HoodwinkHuntersBoomerang must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class HoodwinkMistwoodsWayfarer : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::HoodwinkMistwoodsWayfarer;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float RedirectChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RedirectChance, lvl); }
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
static_assert(sizeof(HoodwinkMistwoodsWayfarer) == sizeof(CAbilityBase) && __is_trivially_copyable(HoodwinkMistwoodsWayfarer), "HoodwinkMistwoodsWayfarer must stay a CAbilityBase-sized trivially copyable wrapper");
class HoodwinkScurry : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::HoodwinkScurry;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float RedirectChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RedirectChance, lvl); }
    float MovementSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedPct, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    float EvasionMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EvasionMultiplier, lvl); }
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
static_assert(sizeof(HoodwinkScurry) == sizeof(CNoTargetAbility) && __is_trivially_copyable(HoodwinkScurry), "HoodwinkScurry must stay a CNoTargetAbility-sized trivially copyable wrapper");
class HoodwinkSharpshooter : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::HoodwinkSharpshooter;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos StartPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPos); } // m_vStartPos
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance ArrowWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ArrowWidth, lvl); }
    float ArrowSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArrowSpeed, lvl); }
    float BasePower(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BasePower, lvl); }
    Damage MaxDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MaxDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance ArrowRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ArrowRange, lvl); }
    float ArrowVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArrowVision, lvl); }
    float MaxChargeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxChargeTime, lvl); }
    Distance RecoilDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RecoilDistance, lvl); }
    float RecoilHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RecoilHeight, lvl); }
    Duration RecoilDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RecoilDuration, lvl); }
    Duration MaxSlowDebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxSlowDebuffDuration, lvl); }
    float MisfireTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MisfireTime, lvl); }
    float SlowMovePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMovePct, lvl); }
    float TurnRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRate, lvl); }
    float TurnRateTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRateTooltip, lvl); }
    float VisionAlongIndicator(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VisionAlongIndicator, lvl); }
    Distance VisionRadiusBuffer(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadiusBuffer, lvl); }
    Duration QuickDrawTooltipPctCooldownReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::QuickDrawTooltipPctCooldownReduction, lvl); }
    float QuickDrawTooltipEfficacyPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::QuickDrawTooltipEfficacyPct, lvl); }
    float PierceDebuffImmunity(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PierceDebuffImmunity, lvl); }
    float PierceUnits(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PierceUnits, lvl); }
    float PierceHeroDamageReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PierceHeroDamageReductionPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RecoilDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMovePct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(HoodwinkSharpshooter) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(HoodwinkSharpshooter), "HoodwinkSharpshooter must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class HoodwinkSharpshooterRelease : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::HoodwinkSharpshooterRelease;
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
static_assert(sizeof(HoodwinkSharpshooterRelease) == sizeof(CNoTargetAbility) && __is_trivially_copyable(HoodwinkSharpshooterRelease), "HoodwinkSharpshooterRelease must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
