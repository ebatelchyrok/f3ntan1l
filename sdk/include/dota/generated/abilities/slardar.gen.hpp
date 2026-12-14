#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'slardar' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class SlardarAmplifyDamage : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SlardarAmplifyDamage;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float ArmorReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorReduction, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Undispellable(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Undispellable, lvl); }
    Distance PuddleRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PuddleRadius, lvl); }
    Duration PuddleDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PuddleDuration, lvl); }
    bool HasSelfBuff(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::HasSelfBuff, lvl); }
    float ArmorPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PuddleRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SlardarAmplifyDamage) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SlardarAmplifyDamage), "SlardarAmplifyDamage must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SlardarBash : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SlardarBash;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float AttackCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackCount, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(SlardarBash) == sizeof(CAbilityBase) && __is_trivially_copyable(SlardarBash), "SlardarBash must stay a CAbilityBase-sized trivially copyable wrapper");
class SlardarScepter : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SlardarScepter;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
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
static_assert(sizeof(SlardarScepter) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SlardarScepter), "SlardarScepter must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SlardarSeabornSentinel : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SlardarSeabornSentinel;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float RiverSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RiverSpeed, lvl); }
    float PuddleRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PuddleRegen, lvl); }
    float PuddleArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PuddleArmor, lvl); }
    float PuddleStatusResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PuddleStatusResistance, lvl); }
    float RiverDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RiverDamagePct, lvl); }
    float ScepterPuddleRadiusTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterPuddleRadiusTooltip, lvl); }
    Duration ScepterPuddleDurationIncreaseTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterPuddleDurationIncreaseTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RiverDamagePct, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PuddleRegen, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterPuddleRadiusTooltip, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterPuddleDurationIncreaseTooltip, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SlardarSeabornSentinel) == sizeof(CAbilityBase) && __is_trivially_copyable(SlardarSeabornSentinel), "SlardarSeabornSentinel must stay a CAbilityBase-sized trivially copyable wrapper");
class SlardarSlithereenCrush : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SlardarSlithereenCrush;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Handle SourceAbility() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceAbility); } // m_hSourceAbility
    Distance CrushRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CrushRadius, lvl); }
    Damage CrushDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CrushDamage, lvl); }
    float CrushExtraSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CrushExtraSlow, lvl); }
    float CrushAttackSlowTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CrushAttackSlowTooltip, lvl); }
    Duration CrushExtraSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CrushExtraSlowDuration, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration PuddleDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PuddleDuration, lvl); }
    Distance PuddleRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PuddleRadius, lvl); }
    Duration ShardAmpDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardAmpDuration, lvl); }
    Distance ShardBonusRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardBonusRadius, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CrushDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CrushRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CrushExtraSlowDuration, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CrushExtraSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SlardarSlithereenCrush) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SlardarSlithereenCrush), "SlardarSlithereenCrush must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SlardarSprint : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SlardarSprint;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float BonusSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpeed, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration SpeedBurstMaxDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpeedBurstMaxDuration, lvl); }
    float SlowResistanceTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistanceTooltip, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistanceTooltip, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SlardarSprint) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SlardarSprint), "SlardarSprint must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
