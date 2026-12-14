#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'void_spirit' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class VoidSpiritAetherRemnant : public CVectorTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::VoidSpiritAetherRemnant;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CVectorTargetAbility::CVectorTargetAbility;
    WorldPos DashPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vDashPosition); } // m_vDashPosition
    WorldPos FacePosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vFacePosition); } // m_vFacePosition
    WorldPos Endpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndpoint); } // m_vEndpoint
    Distance RemnantWatchDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RemnantWatchDistance, lvl); }
    Damage ImpactDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpactDamage, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration ActivationDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SparkActivationDelay, lvl); }
    Distance StartRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StartRadius, lvl); }
    Distance EndRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EndRadius, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Distance RemnantWatchRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RemnantWatchRadius, lvl); }
    Distance WatchPathVisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::WatchPathVisionRadius, lvl); }
    Duration PullDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PullDuration, lvl); }
    float PullDestination(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PullDestination, lvl); }
    Duration ThinkInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ThinkInterval, lvl); }
    float PiercesCreeps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PiercesCreeps, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageTickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageTickRate, lvl); }
    float CreepDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepDamagePct, lvl); }
    Duration ArtificeDurationOverride(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ArtificeDurationOverride, lvl); }
    float ArtificePctEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArtificePctEffectiveness, lvl); }
    Distance TruesightRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TruesightRange_2, lvl); }
    float RotationSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RotationSpeed, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamage, lvl); }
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
static_assert(sizeof(VoidSpiritAetherRemnant) == sizeof(CVectorTargetAbility) && __is_trivially_copyable(VoidSpiritAetherRemnant), "VoidSpiritAetherRemnant must stay a CVectorTargetAbility-sized trivially copyable wrapper");
class VoidSpiritAstralStep : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::VoidSpiritAstralStep;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos StartPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPos); } // m_vStartPos
    WorldPos Destination() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vDestination); } // m_vDestination
    WorldPos Direction() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vDirection); } // m_vDirection
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Distance MaxTravelDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxTravelDistance, lvl); }
    float Value(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Value, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    Distance MinTravelDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinTravelDistance, lvl); }
    Duration PopDamageDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PopDamageDelay, lvl); }
    Damage PopDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::PopDamage, lvl); }
    float MovementSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowPct, lvl); }
    float AbilityChancePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityChancePct, lvl); }
    float AttackChancePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackChancePct, lvl); }
    float CritDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritDamage, lvl); }
    float BonusPotency(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusPotency, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PopDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VoidSpiritAstralStep) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(VoidSpiritAstralStep), "VoidSpiritAstralStep must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class VoidSpiritDissimilate : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::VoidSpiritDissimilate;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance FirstRingDistanceOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FirstRingDistanceOffset, lvl); }
    Duration PhaseDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PhaseDuration, lvl); }
    Distance DestinationFxRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DestinationFxRadius, lvl); }
    float PortalsPerRing(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PortalsPerRing, lvl); }
    float AnglePerRingPortal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AnglePerRingPortal, lvl); }
    Distance DamageRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DamageRadius, lvl); }
    bool HasOuterRing(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::HasOuterRing, lvl); }
    float AetherRemnantCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AetherRemnantCount, lvl); }
    Duration ArtificeDurationOverrideTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ArtificeDurationOverrideTooltip, lvl); }
    float ArtificePctEffectivenessTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArtificePctEffectivenessTooltip, lvl); }
    float ArtificeExtraOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArtificeExtraOffset, lvl); }
    Duration RootDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RootDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DestinationFxRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PhaseDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VoidSpiritDissimilate) == sizeof(CNoTargetAbility) && __is_trivially_copyable(VoidSpiritDissimilate), "VoidSpiritDissimilate must stay a CNoTargetAbility-sized trivially copyable wrapper");
class VoidSpiritIntrinsicEdge : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::VoidSpiritIntrinsicEdge;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float SecondaryStatBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SecondaryStatBonusPct, lvl); }
    float DamageStatBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageStatBonusPct, lvl); }
    Damage AttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AttackDamage, lvl); }
    float HpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    float Armor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Armor, lvl); }
    float MpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MpRegen, lvl); }
    float MagicResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResist, lvl); }
    float Attackspeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Attackspeed_2, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageStatBonusPct, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VoidSpiritIntrinsicEdge) == sizeof(CAbilityBase) && __is_trivially_copyable(VoidSpiritIntrinsicEdge), "VoidSpiritIntrinsicEdge must stay a CAbilityBase-sized trivially copyable wrapper");
class VoidSpiritResonantPulse : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::VoidSpiritResonantPulse;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    bool GrantedScepterCharges() const noexcept { return ReadField<bool>(schema::FieldId::m_bGrantedScepterCharges); } // m_bGrantedScepterCharges
    float MaxCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxCharges, lvl); }
    Duration ChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ChargeRestoreTime, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float BaseAbsorbAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseAbsorbAmount, lvl); }
    float AbsorbPerHeroHit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbsorbPerHeroHit, lvl); }
    bool IsAllBarrier(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::IsAllBarrier, lvl); }
    float ReturnProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReturnProjectileSpeed, lvl); }
    Duration SilenceDurationScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDurationScepter, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VoidSpiritResonantPulse) == sizeof(CNoTargetAbility) && __is_trivially_copyable(VoidSpiritResonantPulse), "VoidSpiritResonantPulse must stay a CNoTargetAbility-sized trivially copyable wrapper");
class VoidSpiritSymmetry : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::VoidSpiritSymmetry;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration RefreshDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RefreshDuration, lvl); }
    float AbsorbPerDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbsorbPerDamagePct, lvl); }
    float ReturnProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReturnProjectileSpeed, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VoidSpiritSymmetry) == sizeof(CAbilityBase) && __is_trivially_copyable(VoidSpiritSymmetry), "VoidSpiritSymmetry must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
