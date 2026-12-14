#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'kunkka' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class KunkkaAdmiralsRum : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::KunkkaAdmiralsRum;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamageThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
    float GhostshipAbsorb(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GhostshipAbsorb, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float MovespeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonus, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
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
static_assert(sizeof(KunkkaAdmiralsRum) == sizeof(CAbilityBase) && __is_trivially_copyable(KunkkaAdmiralsRum), "KunkkaAdmiralsRum must stay a CAbilityBase-sized trivially copyable wrapper");
class KunkkaGhostship : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::KunkkaGhostship;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos FinalDestination() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vFinalDestination); } // m_vFinalDestination
    WorldPos StartingPoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartingPoint); } // m_vStartingPoint
    int32_t ProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_hProjectileID); } // m_hProjectileID
    Distance GhostshipWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::GhostshipWidth, lvl); }
    float GhostshipSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GhostshipSpeed, lvl); }
    Duration TooltipDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TooltipDelay, lvl); }
    Distance GhostshipDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::GhostshipDistance, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float RumFactor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RumFactor, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration FleetInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FleetInterval, lvl); }
    float FleetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FleetCount, lvl); }
    float FireCannons(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FireCannons, lvl); }
    float CannonBallDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CannonBallDamagePct, lvl); }
    Distance CannonBallDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CannonBallDistance, lvl); }
    float CannonBallSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CannonBallSpeed, lvl); }
    float CannonCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CannonCount, lvl); }
    Distance CannonBallRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CannonBallRadius, lvl); }
    float NumCannonVolleys(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NumCannonVolleys, lvl); }
    Duration CannonFireInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CannonFireInterval, lvl); }
    float ForwardCannonCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ForwardCannonCount, lvl); }
    float BaseCannonRotation(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseCannonRotation, lvl); }
    float RotationPerCannon(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RotationPerCannon, lvl); }
    float InitialCannonOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InitialCannonOffset, lvl); }
    Distance DistanceBetweenCannons(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DistanceBetweenCannons, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CannonBallDamagePct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CannonBallRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KunkkaGhostship) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(KunkkaGhostship), "KunkkaGhostship must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class KunkkaGhostShipFireCannons : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::KunkkaGhostShipFireCannons;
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
static_assert(sizeof(KunkkaGhostShipFireCannons) == sizeof(CAbilityBase) && __is_trivially_copyable(KunkkaGhostShipFireCannons), "KunkkaGhostShipFireCannons must stay a CAbilityBase-sized trivially copyable wrapper");
class KunkkaInnateKunkkasFlask : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::KunkkaInnateKunkkasFlask;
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
static_assert(sizeof(KunkkaInnateKunkkasFlask) == sizeof(CAbilityBase) && __is_trivially_copyable(KunkkaInnateKunkkasFlask), "KunkkaInnateKunkkasFlask must stay a CAbilityBase-sized trivially copyable wrapper");
class KunkkaInnateKunkkasSpyglass : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::KunkkaInnateKunkkasSpyglass;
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
static_assert(sizeof(KunkkaInnateKunkkasSpyglass) == sizeof(CAbilityBase) && __is_trivially_copyable(KunkkaInnateKunkkasSpyglass), "KunkkaInnateKunkkasSpyglass must stay a CAbilityBase-sized trivially copyable wrapper");
class KunkkaReturn : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::KunkkaReturn;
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
static_assert(sizeof(KunkkaReturn) == sizeof(CNoTargetAbility) && __is_trivially_copyable(KunkkaReturn), "KunkkaReturn must stay a CNoTargetAbility-sized trivially copyable wrapper");
class KunkkaTidalWave : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::KunkkaTidalWave;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos WaveDirection() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vWaveDirection); } // m_vWaveDirection
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float WaveDistanceTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WaveDistanceTooltip, lvl); }
    Distance KnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistance, lvl); }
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
static_assert(sizeof(KunkkaTidalWave) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(KunkkaTidalWave), "KunkkaTidalWave must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class KunkkaTidebringer : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::KunkkaTidebringer;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    Damage DamageBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageBonus, lvl); }
    Distance CleaveDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CleaveDistance, lvl); }
    Distance CleaveStartingWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CleaveStartingWidth, lvl); }
    Distance CleaveEndingWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CleaveEndingWidth, lvl); }
    Damage CleaveDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CleaveDamage, lvl); }
    float MovespeedSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    Duration MovespeedSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MovespeedSlowDuration, lvl); }
    Duration CooldownReductionPerHeroHit(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReductionPerHeroHit, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    float PiercesArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PiercesArmor, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBonus, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MovespeedSlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KunkkaTidebringer) == sizeof(CAutoCastAbility) && __is_trivially_copyable(KunkkaTidebringer), "KunkkaTidebringer must stay a CAutoCastAbility-sized trivially copyable wrapper");
class KunkkaTorrent : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::KunkkaTorrent;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration Delay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Delay, lvl); }
    Damage TorrentDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TorrentDamage, lvl); }
    float MovespeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonus, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float PercentInstant(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PercentInstant, lvl); }
    Duration DamageTickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageTickInterval, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TorrentDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KunkkaTorrent) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(KunkkaTorrent), "KunkkaTorrent must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class KunkkaTorrentStorm : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::KunkkaTorrentStorm;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration TorrentDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TorrentDuration, lvl); }
    Distance TorrentMaxDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TorrentMaxDistance, lvl); }
    Duration TorrentInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TorrentInterval, lvl); }
    Distance TorrentMinDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TorrentMinDistance, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TorrentDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KunkkaTorrentStorm) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(KunkkaTorrentStorm), "KunkkaTorrentStorm must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class KunkkaXMarksTheSpot : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::KunkkaXMarksTheSpot;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle Thinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker); } // m_hThinker
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration AlliedDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AlliedDuration, lvl); }
    Distance FowRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FowRange, lvl); }
    Duration FowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FowDuration, lvl); }
    float AllyMs(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllyMs, lvl); }
    float AllyArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllyArmor, lvl); }
    Distance RumAlliesRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RumAlliesRadius, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float MovespeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonus, lvl); }
    float GhostshipAbsorb(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GhostshipAbsorb, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RumAlliesRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KunkkaXMarksTheSpot) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(KunkkaXMarksTheSpot), "KunkkaXMarksTheSpot must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
