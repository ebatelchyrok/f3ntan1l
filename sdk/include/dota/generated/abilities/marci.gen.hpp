#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'marci' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class MarciBodyguard : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::MarciBodyguard;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration BodyguardDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BodyguardDuration, lvl); }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealPct, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float CreepLifestealReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepLifestealReductionPct, lvl); }
    Distance BodyguardAttackRangeBuffer(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BodyguardAttackRangeBuffer, lvl); }
    float MaxPartnerPenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxPartnerPenalty, lvl); }
    Duration CounterCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CounterCooldown, lvl); }
    float SharedHealingPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SharedHealingPercent, lvl); }
    float SharedBarrier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SharedBarrier, lvl); }
    float StrongDispel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrongDispel, lvl); }
    float SharedBarrierReplenishAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SharedBarrierReplenishAmount, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SharedHealingPercent, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BodyguardDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MarciBodyguard) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(MarciBodyguard), "MarciBodyguard must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class MarciCompanionRun : public CVectorTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MarciCompanionRun;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CVectorTargetAbility::CVectorTargetAbility;
    int32_t TrackingProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTrackingProjectileID); } // m_nTrackingProjectileID
    int32_t MaxJumpDistance() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nMaxJumpDistance); } // m_nMaxJumpDistance
    WorldPos Endpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndpoint); } // m_vEndpoint
    bool IsAltCastState() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsAltCastState); } // m_bIsAltCastState
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    int32_t ToBounceFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nToBounceFXIndex); } // m_nToBounceFXIndex
    int32_t ToTargetFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nToTargetFXIndex); } // m_nToTargetFXIndex
    WorldPos DashPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vDashPosition); } // m_vDashPosition
    WorldPos FacePosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vFacePosition); } // m_vFacePosition
    WorldPos TravelDir() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTravelDir); } // m_vTravelDir
    float TravelDistance() const noexcept { return ReadField<float>(schema::FieldId::m_fTravelDistance); } // m_fTravelDistance
    Damage ImpactDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpactDamage, lvl); }
    float MoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeed, lvl); }
    Distance LandingRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LandingRadius, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance MinJumpDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinJumpDistance, lvl); }
    Distance MaxJumpDistanceValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxJumpDistance, lvl); }
    [[deprecated("Use MaxJumpDistanceValue()")]] Distance Special_MaxJumpDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxJumpDistance, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration MinLobTravelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinLobTravelTime, lvl); }
    Duration MaxLobTravelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxLobTravelTime, lvl); }
    float MinHeightAboveLowest(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinHeightAboveLowest, lvl); }
    float MinHeightAboveHighest(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinHeightAboveHighest, lvl); }
    float MinAcceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinAcceleration, lvl); }
    float MaxAcceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxAcceleration, lvl); }
    Distance VectorPreviewRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VectorPreviewRadius, lvl); }
    Duration AllyBuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AllyBuffDuration, lvl); }
    float AllyMovespeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllyMovespeedPct, lvl); }
    float ImpactPositionOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactPositionOffset, lvl); }
    Distance TargetAbortDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TargetAbortDistance, lvl); }
    Health ScepterHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::ScepterHeal, lvl); }
    float ScepterArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterArmor, lvl); }
    float AllyArcOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllyArcOffset, lvl); }
    float AllyImpactDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllyImpactDamagePct, lvl); }
    float MaxLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLevel, lvl); }
    Duration PostjumpUnleashDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PostjumpUnleashDuration, lvl); }
    float PostjumpFlurryCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PostjumpFlurryCharges, lvl); }
    bool CanJumpOffAllies(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::CanJumpOffAllies, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterHeal, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LandingRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MarciCompanionRun) == sizeof(CVectorTargetAbility) && __is_trivially_copyable(MarciCompanionRun), "MarciCompanionRun must stay a CVectorTargetAbility-sized trivially copyable wrapper");
class MarciGrapple : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::MarciGrapple;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage ImpactDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpactDamage, lvl); }
    Distance LandingRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LandingRadius, lvl); }
    Duration AirDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AirDuration, lvl); }
    float AirHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AirHeight, lvl); }
    float PullOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PullOffset, lvl); }
    Distance ThrowDistanceBehind(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ThrowDistanceBehind, lvl); }
    float PullAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PullAngle, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float MovementSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LandingRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AirDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MarciGrapple) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(MarciGrapple), "MarciGrapple must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class MarciGuardian : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::MarciGuardian;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealPct, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Distance BonusAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAttackRange, lvl); }
    Distance MaxPartnerDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxPartnerDistance, lvl); }
    float MaxPartnerPenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxPartnerPenalty, lvl); }
    float CreepLifestealReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepLifestealReductionPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MarciGuardian) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(MarciGuardian), "MarciGuardian must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class MarciSpecialDelivery : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MarciSpecialDelivery;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float BonusLevels(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusLevels, lvl); }
    float CourierMaxLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CourierMaxLevel, lvl); }
    Health BonusHp(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHp, lvl); }
    float BonusHpTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHpTooltip, lvl); }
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
static_assert(sizeof(MarciSpecialDelivery) == sizeof(CNoTargetAbility) && __is_trivially_copyable(MarciSpecialDelivery), "MarciSpecialDelivery must stay a CNoTargetAbility-sized trivially copyable wrapper");
class MarciUnleash : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MarciUnleash;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance PulseRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PulseRadius, lvl); }
    float ChargesPerFlurry(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ChargesPerFlurry, lvl); }
    float FlurryBonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FlurryBonusAttackSpeed, lvl); }
    float TimeBetweenFlurries(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TimeBetweenFlurries, lvl); }
    Duration PulseDebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PulseDebuffDuration, lvl); }
    Damage PulseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::PulseDamage, lvl); }
    float PulseMoveSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PulseMoveSlowPct, lvl); }
    float PulseAttackSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PulseAttackSlowPct, lvl); }
    float MaxTimeWindowPerHit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxTimeWindowPerHit, lvl); }
    float BonusMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovespeed_2, lvl); }
    float RecoveryFixedAttackRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RecoveryFixedAttackRate, lvl); }
    Distance ShardPushLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardPushLength, lvl); }
    Duration ScepterCooldownReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterCooldownReduction, lvl); }
    float Dispel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Dispel, lvl); }
    Duration PulseSilenceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PulseSilenceDuration, lvl); }
    Duration ExtendDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ExtendDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PulseDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PulseRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PulseMoveSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MarciUnleash) == sizeof(CNoTargetAbility) && __is_trivially_copyable(MarciUnleash), "MarciUnleash must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
