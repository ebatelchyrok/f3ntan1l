#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'dark_seer' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class DarkSeerAggrandize : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DarkSeerAggrandize;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float IntToAtkspd(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntToAtkspd, lvl); }
    float AttackSpeedTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedTooltip, lvl); }
    float HealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPct, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DarkSeerAggrandize) == sizeof(CAbilityBase) && __is_trivially_copyable(DarkSeerAggrandize), "DarkSeerAggrandize must stay a CAbilityBase-sized trivially copyable wrapper");
class DarkSeerHeartOfBattle : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DarkSeerHeartOfBattle;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float MovementSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedPct, lvl); }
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
static_assert(sizeof(DarkSeerHeartOfBattle) == sizeof(CAbilityBase) && __is_trivially_copyable(DarkSeerHeartOfBattle), "DarkSeerHeartOfBattle must stay a CAbilityBase-sized trivially copyable wrapper");
class DarkSeerIonShell : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::DarkSeerIonShell;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration TickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TickInterval, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Health BonusHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::BonusHealth, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DarkSeerIonShell) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(DarkSeerIonShell), "DarkSeerIonShell must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class DarkSeerMentalFortitude : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DarkSeerMentalFortitude;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float StrAgiAverageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrAgiAverageTooltip, lvl); }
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
static_assert(sizeof(DarkSeerMentalFortitude) == sizeof(CAbilityBase) && __is_trivially_copyable(DarkSeerMentalFortitude), "DarkSeerMentalFortitude must stay a CAbilityBase-sized trivially copyable wrapper");
class DarkSeerNormalPunch : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DarkSeerNormalPunch;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MaxStun(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStun, lvl); }
    Duration RecentDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RecentDuration, lvl); }
    Distance MaxDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxDistance, lvl); }
    Distance KnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistance, lvl); }
    Duration IllusionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Damage MaxDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MaxDamage, lvl); }
    float ReplicaEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReplicaEffectiveness, lvl); }
    Duration NormalPunchIllusionDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::NormalPunchIllusionDelay, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RecentDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DarkSeerNormalPunch) == sizeof(CAbilityBase) && __is_trivially_copyable(DarkSeerNormalPunch), "DarkSeerNormalPunch must stay a CAbilityBase-sized trivially copyable wrapper");
class DarkSeerQuickWit : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DarkSeerQuickWit;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float IntToAtkspd(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntToAtkspd, lvl); }
    float AttackSpeedTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedTooltip, lvl); }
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
static_assert(sizeof(DarkSeerQuickWit) == sizeof(CAbilityBase) && __is_trivially_copyable(DarkSeerQuickWit), "DarkSeerQuickWit must stay a CAbilityBase-sized trivially copyable wrapper");
class DarkSeerSurge : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::DarkSeerSurge;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    bool IsAltCastState() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsAltCastState); } // m_bIsAltCastState
    float Value(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Value, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SpeedBoost(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedBoost, lvl); }
    Distance TrailRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TrailRadius, lvl); }
    Duration TrailDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TrailDuration, lvl); }
    float TrailMoveSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TrailMoveSlow, lvl); }
    Damage TrailDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TrailDamage, lvl); }
    Duration TrailDamageInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TrailDamageInterval, lvl); }
    Distance AoeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AoeRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TrailDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TrailRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TrailMoveSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DarkSeerSurge) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(DarkSeerSurge), "DarkSeerSurge must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class DarkSeerVacuum : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::DarkSeerVacuum;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos PullLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vPullLocation); } // m_vPullLocation
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance RadiusTree(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusTree, lvl); }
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
static_assert(sizeof(DarkSeerVacuum) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(DarkSeerVacuum), "DarkSeerVacuum must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class DarkSeerWallOfReplica : public CVectorTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::DarkSeerWallOfReplica;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CVectorTargetAbility::CVectorTargetAbility;
    WorldPos Endpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndpoint); } // m_vEndpoint
    Distance Width(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Width, lvl); }
    float ScepterLengthMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterLengthMultiplier, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage ReplicaDamageOutgoing(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ReplicaDamageOutgoing, lvl); }
    float ReplicaEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReplicaEffectiveness, lvl); }
    float TooltipOutgoing(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipOutgoing, lvl); }
    float ReplicaDamageIncoming(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReplicaDamageIncoming, lvl); }
    float TooltipReplicaTotalDamageIncoming(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipReplicaTotalDamageIncoming, lvl); }
    float ReplicaScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReplicaScale, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Damage WallDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::WallDamage, lvl); }
    Duration CooldownReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReduction, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReplicaDamageOutgoing, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DarkSeerWallOfReplica) == sizeof(CVectorTargetAbility) && __is_trivially_copyable(DarkSeerWallOfReplica), "DarkSeerWallOfReplica must stay a CVectorTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
