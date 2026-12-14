#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'mirana' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class MiranaArrow : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MiranaArrow;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos StartPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPos); } // m_vStartPos
    int32_t ActiveArrow() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nActiveArrow); } // m_nActiveArrow
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Handle SourceAbility() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceAbility); } // m_hSourceAbility
    Distance ArrowWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ArrowWidth, lvl); }
    float ArrowSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArrowSpeed, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance ArrowRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ArrowRange, lvl); }
    float ArrowMaxStunrange(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArrowMaxStunrange, lvl); }
    float ArrowMinStun(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArrowMinStun, lvl); }
    float ArrowMaxStun(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArrowMaxStun, lvl); }
    Damage ArrowBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ArrowBonusDamage, lvl); }
    float ArrowVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArrowVision, lvl); }
    Distance ScepterRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterRadius, lvl); }
    float ScepterStarstormTargetPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterStarstormTargetPct, lvl); }
    float ExtraArrows(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExtraArrows, lvl); }
    float ExtraArrowsAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExtraArrowsAngle, lvl); }
    float PierceUnits(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PierceUnits, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArrowBonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MiranaArrow) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MiranaArrow), "MiranaArrow must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class MiranaInvis : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MiranaInvis;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration FadeDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeDelay, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    float Evasion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Evasion, lvl); }
    float BonusOutgoingDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusOutgoingDamagePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusOutgoingDamagePct, lvl); }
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
static_assert(sizeof(MiranaInvis) == sizeof(CNoTargetAbility) && __is_trivially_copyable(MiranaInvis), "MiranaInvis must stay a CNoTargetAbility-sized trivially copyable wrapper");
class MiranaLeap : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MiranaLeap;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float LeapSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeapSpeed, lvl); }
    Distance LeapDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LeapDistance, lvl); }
    float LeapAcceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeapAcceleration, lvl); }
    float LeapSpeedbonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeapSpeedbonus, lvl); }
    float LeapSpeedbonusAs(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LeapSpeedbonusAs, lvl); }
    Duration LeapBonusDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LeapBonusDuration, lvl); }
    float AdditionalCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AdditionalCharges, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LeapBonusDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MiranaLeap) == sizeof(CNoTargetAbility) && __is_trivially_copyable(MiranaLeap), "MiranaLeap must stay a CNoTargetAbility-sized trivially copyable wrapper");
class MiranaSelemenesFaithful : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MiranaSelemenesFaithful;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusLotus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusLotus, lvl); }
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
static_assert(sizeof(MiranaSelemenesFaithful) == sizeof(CAbilityBase) && __is_trivially_copyable(MiranaSelemenesFaithful), "MiranaSelemenesFaithful must stay a CAbilityBase-sized trivially copyable wrapper");
class MiranaSolarFlare : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MiranaSolarFlare;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float Smoothness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Smoothness, lvl); }
    float IncreaseRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncreaseRate, lvl); }
    float MaxAttackSpeedIncrease(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxAttackSpeedIncrease, lvl); }
    Damage MaxDamageIncrease(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MaxDamageIncrease, lvl); }
    float DayVisionMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DayVisionMultiplier, lvl); }
    float AllyPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllyPct, lvl); }
    float MaxDamageTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxDamageTime, lvl); }
    float Evasion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Evasion, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxDamageIncrease, lvl); }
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
static_assert(sizeof(MiranaSolarFlare) == sizeof(CNoTargetAbility) && __is_trivially_copyable(MiranaSolarFlare), "MiranaSolarFlare must stay a CNoTargetAbility-sized trivially copyable wrapper");
class MiranaStarfall : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MiranaStarfall;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance StarfallRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StarfallRadius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float SecondaryStarfallDamagePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SecondaryStarfallDamagePercent, lvl); }
    Distance StarfallSecondaryRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StarfallSecondaryRadius, lvl); }
    float SecondaryTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SecondaryTargets, lvl); }
    float StarstruckBlindPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StarstruckBlindPct, lvl); }
    Duration StarstruckDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StarstruckDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StarfallRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StarstruckDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::SecondaryTargets, lvl); }
};
static_assert(sizeof(MiranaStarfall) == sizeof(CNoTargetAbility) && __is_trivially_copyable(MiranaStarfall), "MiranaStarfall must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
