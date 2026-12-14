#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'snapfire' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class SnapfireBoomstick : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SnapfireBoomstick;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamageAmpMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageAmpMin, lvl); }
    float DamageAmpMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageAmpMax, lvl); }
    float DistanceThresholdMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DistanceThresholdMax, lvl); }
    float DistanceThresholdMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DistanceThresholdMin, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageAmpMin, lvl); }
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
static_assert(sizeof(SnapfireBoomstick) == sizeof(CAbilityBase) && __is_trivially_copyable(SnapfireBoomstick), "SnapfireBoomstick must stay a CAbilityBase-sized trivially copyable wrapper");
class SnapfireBuckshot : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SnapfireBuckshot;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MissChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MissChance, lvl); }
    float DamageAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageAmp, lvl); }
    float SplitShot(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SplitShot, lvl); }
    float SplitShotDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SplitShotDamagePct, lvl); }
    float GlancingShotDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GlancingShotDamagePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageAmp, lvl); }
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
static_assert(sizeof(SnapfireBuckshot) == sizeof(CAbilityBase) && __is_trivially_copyable(SnapfireBuckshot), "SnapfireBuckshot must stay a CAbilityBase-sized trivially copyable wrapper");
class SnapfireFiresnapCookie : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SnapfireFiresnapCookie;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Distance JumpHorizontalDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::JumpHorizontalDistance, lvl); }
    Distance ImpactRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Damage ImpactDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpactDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    Duration PreHopDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PreHopDuration, lvl); }
    Duration JumpDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::JumpDuration, lvl); }
    float JumpHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::JumpHeight, lvl); }
    float PreLandAnimTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PreLandAnimTime, lvl); }
    Duration LandingGestureDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LandingGestureDuration, lvl); }
    Duration ImpactStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ImpactStunDuration, lvl); }
    Duration SelfCastDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SelfCastDelay, lvl); }
    Health TargetHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::TargetHeal, lvl); }
    float ShardDamageMultiplierTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardDamageMultiplierTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TargetHeal, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PreHopDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SnapfireFiresnapCookie) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SnapfireFiresnapCookie), "SnapfireFiresnapCookie must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SnapfireGobbleUp : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SnapfireGobbleUp;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle GobbledUnit() const noexcept { return ReadField<Handle>(schema::FieldId::m_hGobbledUnit); } // m_hGobbledUnit
    float MaxTimeInBelly(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxTimeInBelly, lvl); }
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
static_assert(sizeof(SnapfireGobbleUp) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SnapfireGobbleUp), "SnapfireGobbleUp must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SnapfireLilShredder : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SnapfireLilShredder;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float BuffedAttacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BuffedAttacks, lvl); }
    float DamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePct, lvl); }
    float AttackSpeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagneticAttackSpeed, lvl); }
    Distance AttackRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRangeBonus, lvl); }
    Duration BuffDurationTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BuffDurationTooltip, lvl); }
    float BaseAttackTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseAttackTime, lvl); }
    float ArmorReductionPerAttack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorReductionPerAttack, lvl); }
    Duration ArmorDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ArmorDuration, lvl); }
    float ExtraTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExtraTargets, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BuffDurationTooltip, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::ExtraTargets, lvl); }
};
static_assert(sizeof(SnapfireLilShredder) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SnapfireLilShredder), "SnapfireLilShredder must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SnapfireMortimerKisses : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SnapfireMortimerKisses;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t DamagePerProjectile() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nDamagePerProjectile); } // m_nDamagePerProjectile
    Distance ImpactRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float ProjectileCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProjectileCount, lvl); }
    bool HasBonusProjectile(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::HasBonusProjectile, lvl); }
    Distance ProjectileWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileWidth, lvl); }
    float DamagePerImpact(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerImpact, lvl); }
    Duration DurationTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationTooltip, lvl); }
    float ProjectileVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProjectileVision, lvl); }
    float TurnRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRate, lvl); }
    Duration BurnInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnInterval, lvl); }
    Damage BurnDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BurnDamage, lvl); }
    float MoveSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlowPct, lvl); }
    Duration BurnGroundDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnGroundDuration, lvl); }
    float DistChangeSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DistChangeSpeed, lvl); }
    Distance MinRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinRange, lvl); }
    Duration MinLobTravelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinLobTravelTime, lvl); }
    Duration MaxLobTravelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxLobTravelTime, lvl); }
    Duration DelayAfterLastProjectile(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DelayAfterLastProjectile, lvl); }
    Duration BurnLingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnLingerDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerImpact, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationTooltip, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SnapfireMortimerKisses) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SnapfireMortimerKisses), "SnapfireMortimerKisses must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SnapfireScatterblast : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SnapfireScatterblast;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance BlastWidthEnd(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlastWidthEnd, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float BlastSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlastSpeed, lvl); }
    Distance BlastWidthInitial(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlastWidthInitial, lvl); }
    float BonusAppliesAtLongRange(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAppliesAtLongRange, lvl); }
    Distance PointBlankRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PointBlankRange, lvl); }
    float PointBlankDmgBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PointBlankDmgBonusPct, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float MovementSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowPct, lvl); }
    float AttackSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSlowPct, lvl); }
    Duration PointBlankDebuffDurationPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PointBlankDebuffDurationPct, lvl); }
    Distance ShardKnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardKnockbackDistance, lvl); }
    Duration ShardKnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardKnockbackDuration, lvl); }
    Duration ShardStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardStunDuration, lvl); }
    float ShardBonusPointBlankDmgPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardBonusPointBlankDmgPct, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SnapfireScatterblast) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SnapfireScatterblast), "SnapfireScatterblast must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SnapfireSpitCreep : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SnapfireSpitCreep;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t DamagePerProjectile() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nDamagePerProjectile); } // m_nDamagePerProjectile
    Handle GobbledUnit() const noexcept { return ReadField<Handle>(schema::FieldId::m_hGobbledUnit); } // m_hGobbledUnit
    int32_t ProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nProjectileID); } // m_nProjectileID
    Damage ImpactDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpactDamage, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Distance ImpactRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Distance ProjectileWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileWidth, lvl); }
    float ProjectileVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProjectileVision, lvl); }
    Duration BurnInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnInterval, lvl); }
    Damage BurnDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BurnDamage, lvl); }
    float MoveSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlowPct, lvl); }
    Duration BurnGroundDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnGroundDuration, lvl); }
    Duration MinLobTravelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinLobTravelTime, lvl); }
    Duration MaxLobTravelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxLobTravelTime, lvl); }
    Duration BurnLingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnLingerDuration, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float MinHeightAboveLowest(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinHeightAboveLowest, lvl); }
    float MinHeightAboveHighest(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinHeightAboveHighest, lvl); }
    float MinAcceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinAcceleration, lvl); }
    float MaxAcceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxAcceleration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnGroundDuration, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SnapfireSpitCreep) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SnapfireSpitCreep), "SnapfireSpitCreep must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
