#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'disruptor' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class DisruptorElectromagneticRepulsion : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DisruptorElectromagneticRepulsion;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamageThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
    Distance EffectRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EffectRadius, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Duration DamageResetInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageResetInterval, lvl); }
    float DistancePerInt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DistancePerInt, lvl); }
    float DamagePerInt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerInt, lvl); }
    Duration ShardTouchInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardTouchInterval, lvl); }
    float ShardTouchKnockbackPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardTouchKnockbackPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EffectRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DisruptorElectromagneticRepulsion) == sizeof(CAbilityBase) && __is_trivially_copyable(DisruptorElectromagneticRepulsion), "DisruptorElectromagneticRepulsion must stay a CAbilityBase-sized trivially copyable wrapper");
class DisruptorGlimpse : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::DisruptorGlimpse;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    int32_t NPCSpawnedID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nNPCSpawnedID); } // m_nNPCSpawnedID
    float BacktrackTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BacktrackTime, lvl); }
    Distance CastRangeValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    [[deprecated("Use CastRangeValue()")]] Distance Special_CastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    Duration SilenceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Damage MinDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MinDamage, lvl); }
    Damage MaxDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MaxDamage, lvl); }
    float DamageToDistancePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageToDistancePct, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DisruptorGlimpse) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(DisruptorGlimpse), "DisruptorGlimpse must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class DisruptorInnateKineticCircle : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::DisruptorInnateKineticCircle;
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
static_assert(sizeof(DisruptorInnateKineticCircle) == sizeof(CAbilityBase) && __is_trivially_copyable(DisruptorInnateKineticCircle), "DisruptorInnateKineticCircle must stay a CAbilityBase-sized trivially copyable wrapper");
class DisruptorKineticFence : public CVectorTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::DisruptorKineticFence;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CVectorTargetAbility::CVectorTargetAbility;
    Handle SourceAbility() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceAbility); } // m_hSourceAbility
    WorldPos Endpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndpoint); } // m_vEndpoint
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance WallWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::WallWidth, lvl); }
    float WallThickness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WallThickness, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float FormationTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FormationTime, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    Duration CooldownShare(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownShare, lvl); }
    float StrikeOnTouch(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeOnTouch, lvl); }
    float StrikeKnockbackPctTooltipOnly(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeKnockbackPctTooltipOnly, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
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
static_assert(sizeof(DisruptorKineticFence) == sizeof(CVectorTargetAbility) && __is_trivially_copyable(DisruptorKineticFence), "DisruptorKineticFence must stay a CVectorTargetAbility-sized trivially copyable wrapper");
class DisruptorKineticField : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::DisruptorKineticField;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Handle SourceAbility() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceAbility); } // m_hSourceAbility
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float FormationTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FormationTime, lvl); }
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float WallThickness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WallThickness, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    Duration CooldownShare(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownShare, lvl); }
    float StrikeOnTouch(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeOnTouch, lvl); }
    float StrikeKnockbackPctTooltipOnly(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeKnockbackPctTooltipOnly, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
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
static_assert(sizeof(DisruptorKineticField) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(DisruptorKineticField), "DisruptorKineticField must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class DisruptorStaticStorm : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::DisruptorStaticStorm;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Pulses(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Pulses, lvl); }
    Damage DamageMax(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageMax, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageMax, lvl); }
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
static_assert(sizeof(DisruptorStaticStorm) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(DisruptorStaticStorm), "DisruptorStaticStorm must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class DisruptorThunderStrike : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::DisruptorThunderStrike;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage StrikeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::StrikeDamage, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float Strikes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Strikes, lvl); }
    Duration StrikeInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StrikeInterval, lvl); }
    Damage StrikeDamageBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::StrikeDamageBonus, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float SlowAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowAmount, lvl); }
    Duration ShardGroundDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardGroundDelay, lvl); }
    float HitsUnitsInsideKinetic(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HitsUnitsInsideKinetic, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowAmount, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(DisruptorThunderStrike) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(DisruptorThunderStrike), "DisruptorThunderStrike must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
