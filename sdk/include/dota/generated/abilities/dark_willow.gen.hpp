#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'dark_willow' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class DarkWillowBedlam : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::DarkWillowBedlam;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance AttackRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRadius, lvl); }
    Damage AttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AttackDamage, lvl); }
    Duration AttackInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AttackInterval, lvl); }
    float AttackTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackTargets, lvl); }
    Distance RoamingRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RoamingRadius, lvl); }
    float RoamingSecondsPerRotation(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RoamingSecondsPerRotation, lvl); }
    Duration RoamingDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RoamingDuration, lvl); }
    float TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TargetCount, lvl); }
    float TravelSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TravelSpeed, lvl); }
    float UnitTargetable(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UnitTargetable, lvl); }
    float DamageReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReductionPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RoamingDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
};
static_assert(sizeof(DarkWillowBedlam) == sizeof(CNoTargetAbility) && __is_trivially_copyable(DarkWillowBedlam), "DarkWillowBedlam must stay a CNoTargetAbility-sized trivially copyable wrapper");
class DarkWillowBrambleMaze : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::DarkWillowBrambleMaze;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration InitialCreationDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InitialCreationDelay, lvl); }
    Duration LatchCreationDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LatchCreationDelay, lvl); }
    Distance PlacementRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PlacementRange, lvl); }
    Duration PlacementDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PlacementDuration, lvl); }
    float PlacementCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PlacementCount, lvl); }
    Duration ExtraBramblesPlacementDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ExtraBramblesPlacementDuration, lvl); }
    Duration LatchDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LatchDuration, lvl); }
    Distance LatchRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LatchRange, lvl); }
    float DamagePerTick(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerTick, lvl); }
    float SpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmp, lvl); }
    Duration LatchCreationInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LatchCreationInterval, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PlacementDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DarkWillowBrambleMaze) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(DarkWillowBrambleMaze), "DarkWillowBrambleMaze must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class DarkWillowCursedCrown : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::DarkWillowCursedCrown;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle SourceAbility() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceAbility); } // m_hSourceAbility
    Distance StunRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StunRadius, lvl); }
    Duration Delay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Delay, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration ShardDelayReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardDelayReduction, lvl); }
    float ShardBrambleAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardBrambleAmount, lvl); }
    Distance ShardSpawnRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardSpawnRadius, lvl); }
    float AccumulatedDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AccumulatedDamagePct, lvl); }
    float AccumulatedDamagePctAlly(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AccumulatedDamagePctAlly, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AccumulatedDamagePct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StunRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DarkWillowCursedCrown) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(DarkWillowCursedCrown), "DarkWillowCursedCrown must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class DarkWillowPixieDust : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DarkWillowPixieDust;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float HpRegenAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenAmp, lvl); }
    float ManaRegenAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegenAmp, lvl); }
    float HpRegenAmpOutOfWorld(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenAmpOutOfWorld, lvl); }
    float ManaRegenAmpOutOfWorld(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegenAmpOutOfWorld, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegenAmp, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DarkWillowPixieDust) == sizeof(CAbilityBase) && __is_trivially_copyable(DarkWillowPixieDust), "DarkWillowPixieDust must stay a CAbilityBase-sized trivially copyable wrapper");
class DarkWillowShadowRealm : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::DarkWillowShadowRealm;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration FadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeTime, lvl); }
    Distance AttackRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRangeBonus, lvl); }
    Duration MaxDamageDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxDamageDuration, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float AuraLinger(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraLinger, lvl); }
    float AuraDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AuraDamagePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DarkWillowShadowRealm) == sizeof(CNoTargetAbility) && __is_trivially_copyable(DarkWillowShadowRealm), "DarkWillowShadowRealm must stay a CNoTargetAbility-sized trivially copyable wrapper");
class DarkWillowTerrorize : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::DarkWillowTerrorize;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance DestinationRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DestinationRadius, lvl); }
    float DestinationTravelSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DestinationTravelSpeed, lvl); }
    Damage ImpactDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpactDamage, lvl); }
    Duration DestinationStatusDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DestinationStatusDuration, lvl); }
    float ReturnTravelSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReturnTravelSpeed, lvl); }
    float StartingHeight(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StartingHeight, lvl); }
    float TelegraphToEnemies(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TelegraphToEnemies, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpactDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DestinationRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DestinationStatusDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DarkWillowTerrorize) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(DarkWillowTerrorize), "DarkWillowTerrorize must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
