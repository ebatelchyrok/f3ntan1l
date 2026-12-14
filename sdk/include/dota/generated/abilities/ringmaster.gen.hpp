#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'ringmaster' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class RingmasterCrystalBall : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::RingmasterCrystalBall;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration TruesightLingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TruesightLingerDuration, lvl); }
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
static_assert(sizeof(RingmasterCrystalBall) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(RingmasterCrystalBall), "RingmasterCrystalBall must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class RingmasterDarkCarnivalSouvenirs : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::RingmasterDarkCarnivalSouvenirs;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance SouvenirCollectionRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SouvenirCollectionRange, lvl); }
    float UseSouvenirSet1(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UseSouvenirSet1, lvl); }
    float UseSouvenirSet2(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UseSouvenirSet2, lvl); }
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
static_assert(sizeof(RingmasterDarkCarnivalSouvenirs) == sizeof(CAbilityBase) && __is_trivially_copyable(RingmasterDarkCarnivalSouvenirs), "RingmasterDarkCarnivalSouvenirs must stay a CAbilityBase-sized trivially copyable wrapper");
class RingmasterEmptySouvenir : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::RingmasterEmptySouvenir;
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
static_assert(sizeof(RingmasterEmptySouvenir) == sizeof(CAbilityBase) && __is_trivially_copyable(RingmasterEmptySouvenir), "RingmasterEmptySouvenir must stay a CAbilityBase-sized trivially copyable wrapper");
class RingmasterFunhouseMirror : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::RingmasterFunhouseMirror;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float ImagesCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesCount, lvl); }
    float IllusionEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionEffectiveness, lvl); }
    Duration IllusionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    float ImagesDoDamagePercentMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesDoDamagePercentMelee, lvl); }
    float TooltipDamageOutgoingMelee(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipDamageOutgoingMelee, lvl); }
    float ImagesTakeDamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesTakeDamagePercent, lvl); }
    float TooltipDamageIncomingTotalPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipDamageIncomingTotalPct, lvl); }
    float ImagesDoDamagePercentRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesDoDamagePercentRanged, lvl); }
    float TooltipDamageOutgoingRanged(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipDamageOutgoingRanged, lvl); }
    Duration InvulnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InvulnDuration, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    float NumScaleSets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NumScaleSets, lvl); }
    float ModelScaleAnimateTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScaleAnimateTime, lvl); }
    float IllusionModelScale1(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionModelScale1, lvl); }
    float IllusionModelScale2(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionModelScale2, lvl); }
    float IllusionModelScale3(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionModelScale3, lvl); }
    float HealthBarOffset1(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthBarOffset1, lvl); }
    float HealthBarOffset2(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthBarOffset2, lvl); }
    float HealthBarOffset3(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthBarOffset3, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImagesDoDamagePercentMelee, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthBarOffset1, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RingmasterFunhouseMirror) == sizeof(CNoTargetAbility) && __is_trivially_copyable(RingmasterFunhouseMirror), "RingmasterFunhouseMirror must stay a CNoTargetAbility-sized trivially copyable wrapper");
class RingmasterImpalement : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::RingmasterImpalement;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos StartPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPos); } // m_vStartPos
    float DaggerSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DaggerSpeed, lvl); }
    Distance DaggerWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DaggerWidth, lvl); }
    Damage DamageImpact(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageImpact, lvl); }
    float BleedHealthPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BleedHealthPct, lvl); }
    float BleedCreepDps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BleedCreepDps, lvl); }
    Duration BleedDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BleedDuration, lvl); }
    float SlowPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPercent, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float DaggerVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DaggerVision, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    float DaggerPassThrough(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DaggerPassThrough, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageImpact, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BleedHealthPct, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BleedDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowPercent, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RingmasterImpalement) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(RingmasterImpalement), "RingmasterImpalement must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class RingmasterSpotlight : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::RingmasterSpotlight;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float IllusionPercentDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionPercentDamage, lvl); }
    Duration PulseInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PulseInterval, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MissChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MissChance, lvl); }
    float InitialSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InitialSpeed, lvl); }
    float SweepSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SweepSpeed, lvl); }
    Distance SweepRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SweepRadius, lvl); }
    Duration LingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    float SpotlightCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpotlightCount, lvl); }
    float StartOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StartOffset, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionPercentDamage, lvl); }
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
static_assert(sizeof(RingmasterSpotlight) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(RingmasterSpotlight), "RingmasterSpotlight must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class RingmasterStrongmanTonic : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::RingmasterStrongmanTonic;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = true;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float StrengthBonusBase(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrengthBonusBase, lvl); }
    float StrengthBonusPerLevel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrengthBonusPerLevel, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ModelScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScale, lvl); }
    float ModelScaleAnimateTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScaleAnimateTime, lvl); }
    Duration EffectStrengthMaxDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EffectStrengthMaxDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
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
static_assert(sizeof(RingmasterStrongmanTonic) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(RingmasterStrongmanTonic), "RingmasterStrongmanTonic must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class RingmasterSummonUnicycle : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::RingmasterSummonUnicycle;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration MountCastPoint(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MountCastPoint, lvl); }
    Duration MountDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MountDuration, lvl); }
    float TreeImpactSpeedDivisor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TreeImpactSpeedDivisor, lvl); }
    float MaxSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSpeed, lvl); }
    float Acceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Acceleration, lvl); }
    float TurnRateMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRateMin, lvl); }
    float TurnRateMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRateMax, lvl); }
    Distance ImpactRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Distance KnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistance, lvl); }
    Damage DamageGracePeriod(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageGracePeriod, lvl); }
    float DamageThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageGracePeriod, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ImpactRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MountDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RingmasterSummonUnicycle) == sizeof(CNoTargetAbility) && __is_trivially_copyable(RingmasterSummonUnicycle), "RingmasterSummonUnicycle must stay a CNoTargetAbility-sized trivially copyable wrapper");
class RingmasterTameTheBeasts : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::RingmasterTameTheBeasts;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos CrackLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vCrackLocation); } // m_vCrackLocation
    Handle Thinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker); } // m_hThinker
    bool Whiped() const noexcept { return ReadField<bool>(schema::FieldId::m_bWhiped); } // m_bWhiped
    float StartTime() const noexcept { return ReadField<float>(schema::FieldId::m_flStartTime); } // m_flStartTime
    WorldPos StartLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartLocation); } // m_vStartLocation
    int32_t AvailableAOEFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nAvailableAOEFXIndex); } // m_nAvailableAOEFXIndex
    int32_t FinalAOEFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFinalAOEFXIndex); } // m_nFinalAOEFXIndex
    int32_t WhipAOEFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nWhipAOEFXIndex); } // m_nWhipAOEFXIndex
    float MaxMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxMultiplier, lvl); }
    Distance StartWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StartWidth, lvl); }
    Distance EndWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EndWidth, lvl); }
    Damage DamageMin(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageMin, lvl); }
    Damage DamageMax(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageMax, lvl); }
    Duration CrackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CrackDuration, lvl); }
    float WhipChannelReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WhipChannelReduction, lvl); }
    Duration WhipCooldownReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WhipCooldownReduction, lvl); }
    float MagicResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResist, lvl); }
    bool HasDebuffImmunity(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::HasDebuffImmunity, lvl); }
    Duration FearDurationMin(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FearDurationMin, lvl); }
    Duration FearDurationMax(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FearDurationMax, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageMin, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CrackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RingmasterTameTheBeasts) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(RingmasterTameTheBeasts), "RingmasterTameTheBeasts must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class RingmasterTameTheBeastsCrack : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::RingmasterTameTheBeastsCrack;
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
static_assert(sizeof(RingmasterTameTheBeastsCrack) == sizeof(CNoTargetAbility) && __is_trivially_copyable(RingmasterTameTheBeastsCrack), "RingmasterTameTheBeastsCrack must stay a CNoTargetAbility-sized trivially copyable wrapper");
class RingmasterTheBox : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::RingmasterTheBox;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    bool GrantedScepterCharges() const noexcept { return ReadField<bool>(schema::FieldId::m_bGrantedScepterCharges); } // m_bGrantedScepterCharges
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Distance LeashRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LeashRadius, lvl); }
    Duration InvisDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InvisDuration, lvl); }
    float MoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeed, lvl); }
    float MagicResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResist, lvl); }
    float SlowResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResist, lvl); }
    float TransformTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TransformTime, lvl); }
    float ModelScaleTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ModelScaleTime, lvl); }
    Health HealAlly(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealAlly, lvl); }
    Distance LeapDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LeapDistance, lvl); }
    float LeapSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeapSpeed, lvl); }
    float LeapAcceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeapAcceleration, lvl); }
    Duration UnicycleDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::UnicycleDuration, lvl); }
    float GrantDebuffImmunity(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GrantDebuffImmunity, lvl); }
    float StrongDispel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrongDispel, lvl); }
    float GrantFlying(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GrantFlying, lvl); }
    float MaxCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxCharges, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    float LaunchDaggersCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LaunchDaggersCount, lvl); }
    Distance LaunchDaggersRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LaunchDaggersRange, lvl); }
    Distance ExplosionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ExplosionRadius, lvl); }
    Damage ExplosionDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ExplosionDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExplosionDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealAlly, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LeashRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InvisDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResist, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RingmasterTheBox) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(RingmasterTheBox), "RingmasterTheBox must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class RingmasterWeightedPie : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::RingmasterWeightedPie;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance PushLength(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PushLength, lvl); }
    Duration PushDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PushDuration, lvl); }
    Duration BlindDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlindDuration, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    float MaxSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSlowPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RingmasterWeightedPie) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(RingmasterWeightedPie), "RingmasterWeightedPie must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class RingmasterWheel : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::RingmasterWheel;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos StartPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPos); } // m_vStartPos
    Distance MinRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinRange, lvl); }
    float VisionCone(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VisionCone, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration TrapDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TrapDuration, lvl); }
    Distance MesmerizeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MesmerizeRadius, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float WheelStun(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WheelStun, lvl); }
    Duration FaceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FaceDuration, lvl); }
    Duration AuraTickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AuraTickInterval, lvl); }
    Damage AuraDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AuraDamage, lvl); }
    float AuraSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraSlow, lvl); }
    Damage ExplosionDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ExplosionDamage, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    Distance KnockbackRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackRadius, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Distance KnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistance, lvl); }
    float KnockbackHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KnockbackHeight, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MesmerizeRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TrapDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RingmasterWheel) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(RingmasterWheel), "RingmasterWheel must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class RingmasterWhoopeeCushion : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::RingmasterWhoopeeCushion;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance LeapDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LeapDistance, lvl); }
    float LeapSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeapSpeed, lvl); }
    float LeapAcceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeapAcceleration, lvl); }
    Duration FartCloudDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FartCloudDuration, lvl); }
    float FartCloudSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FartCloudSlow, lvl); }
    Duration FartCloudAuraLingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FartCloudAuraLingerDuration, lvl); }
    Distance FartCloudRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FartCloudRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FartCloudRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FartCloudDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FartCloudSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(RingmasterWhoopeeCushion) == sizeof(CNoTargetAbility) && __is_trivially_copyable(RingmasterWhoopeeCushion), "RingmasterWhoopeeCushion must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
