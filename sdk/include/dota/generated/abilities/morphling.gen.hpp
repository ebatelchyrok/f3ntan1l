#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'morphling' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class MorphlingAccumulation : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MorphlingAccumulation;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float PercentToIncrement(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PercentToIncrement, lvl); }
    float BonusPrimaryStatPerLevelOfAttributes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusPrimaryStatPerLevelOfAttributes, lvl); }
    float BonusIntPerLevelOfAttributes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntPerLevelOfAttributes, lvl); }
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
static_assert(sizeof(MorphlingAccumulation) == sizeof(CAbilityBase) && __is_trivially_copyable(MorphlingAccumulation), "MorphlingAccumulation must stay a CAbilityBase-sized trivially copyable wrapper");
class MorphlingAdaptiveStrikeAgi : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::MorphlingAdaptiveStrikeAgi;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Damage DamageBase(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageBase, lvl); }
    Damage DamageMin(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageMin, lvl); }
    Damage DamageMax(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageMax, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float StunMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StunMin, lvl); }
    float StunMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StunMax, lvl); }
    float KnockbackMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KnockbackMin, lvl); }
    float KnockbackMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KnockbackMax, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    float ExtraTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExtraTargets, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBase, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::ExtraTargets, lvl); }
};
static_assert(sizeof(MorphlingAdaptiveStrikeAgi) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(MorphlingAdaptiveStrikeAgi), "MorphlingAdaptiveStrikeAgi must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class MorphlingAdaptiveStrikeStr : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MorphlingAdaptiveStrikeStr;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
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
static_assert(sizeof(MorphlingAdaptiveStrikeStr) == sizeof(CAbilityBase) && __is_trivially_copyable(MorphlingAdaptiveStrikeStr), "MorphlingAdaptiveStrikeStr must stay a CAbilityBase-sized trivially copyable wrapper");
class MorphlingEbb : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MorphlingEbb;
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
static_assert(sizeof(MorphlingEbb) == sizeof(CAbilityBase) && __is_trivially_copyable(MorphlingEbb), "MorphlingEbb must stay a CAbilityBase-sized trivially copyable wrapper");
class MorphlingFlow : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MorphlingFlow;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float AgiPerOneSpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AgiPerOneSpellAmp, lvl); }
    float OnePercentTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OnePercentTooltip, lvl); }
    float SpellAmpTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmpTooltip, lvl); }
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
static_assert(sizeof(MorphlingFlow) == sizeof(CAbilityBase) && __is_trivially_copyable(MorphlingFlow), "MorphlingFlow must stay a CAbilityBase-sized trivially copyable wrapper");
class MorphlingHybrid : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::MorphlingHybrid;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float IllusionDamageOutPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionDamageOutPct, lvl); }
    float TooltipIllusionDamageOutPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipIllusionDamageOutPct, lvl); }
    float IllusionIncomingDmgPctTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionIncomingDmgPctTooltip, lvl); }
    float IllusionDamageInPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionDamageInPct, lvl); }
    float IllusionDamageOutPctScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionDamageOutPctScepter, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionDamageOutPct, lvl); }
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
static_assert(sizeof(MorphlingHybrid) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(MorphlingHybrid), "MorphlingHybrid must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class MorphlingMorph : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MorphlingMorph;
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
static_assert(sizeof(MorphlingMorph) == sizeof(CAbilityBase) && __is_trivially_copyable(MorphlingMorph), "MorphlingMorph must stay a CAbilityBase-sized trivially copyable wrapper");
class MorphlingMorphAgi : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::MorphlingMorphAgi;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
    float PointsPerTick(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PointsPerTick, lvl); }
    float MorphRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MorphRate, lvl); }
    Mana ManaCostValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaCost, lvl); }
    [[deprecated("Use ManaCostValue()")]] Mana Special_ManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaCost, lvl); }
    float CastableWhileStunned(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastableWhileStunned, lvl); }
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
static_assert(sizeof(MorphlingMorphAgi) == sizeof(CToggleAbility) && __is_trivially_copyable(MorphlingMorphAgi), "MorphlingMorphAgi must stay a CToggleAbility-sized trivially copyable wrapper");
class MorphlingMorphReplicate : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MorphlingMorphReplicate;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float OldHealthPct() const noexcept { return ReadField<float>(schema::FieldId::m_flOldHealthPct); } // m_flOldHealthPct
    float OldManaPct() const noexcept { return ReadField<float>(schema::FieldId::m_flOldManaPct); } // m_flOldManaPct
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
static_assert(sizeof(MorphlingMorphReplicate) == sizeof(CNoTargetAbility) && __is_trivially_copyable(MorphlingMorphReplicate), "MorphlingMorphReplicate must stay a CNoTargetAbility-sized trivially copyable wrapper");
class MorphlingMorphStr : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::MorphlingMorphStr;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = true;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
    float MorphRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MorphRate, lvl); }
    float PointsPerTick(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PointsPerTick, lvl); }
    Mana ManaCostValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaCost, lvl); }
    [[deprecated("Use ManaCostValue()")]] Mana Special_ManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::ManaCost, lvl); }
    float CastableWhileStunned(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastableWhileStunned, lvl); }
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
static_assert(sizeof(MorphlingMorphStr) == sizeof(CToggleAbility) && __is_trivially_copyable(MorphlingMorphStr), "MorphlingMorphStr must stay a CToggleAbility-sized trivially copyable wrapper");
class MorphlingReplicate : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::MorphlingReplicate;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ScepterEchoCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterEchoCount, lvl); }
    Duration ScepterEchoCastDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterEchoCastDelay, lvl); }
    float ScepterEchoDamageOutgoingPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterEchoDamageOutgoingPct, lvl); }
    float ScepterEchoDamageFalloffPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterEchoDamageFalloffPct, lvl); }
    float ScepterEchoDamageSecondTooltipOnly(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterEchoDamageSecondTooltipOnly, lvl); }
    float ScepterEchoMinModelScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterEchoMinModelScale, lvl); }
    Distance ScepterEchoAppearDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterEchoAppearDistance, lvl); }
    Duration ScepterEchoVisibleDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterEchoVisibleDuration, lvl); }
    Distance ScepterEchoRetargetRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterEchoRetargetRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterEchoDamageOutgoingPct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterEchoRetargetRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MorphlingReplicate) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(MorphlingReplicate), "MorphlingReplicate must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class MorphlingWaveform : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MorphlingWaveform;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t ProjectileID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nProjectileID); } // m_nProjectileID
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    Handle HitHero() const noexcept { return ReadField<Handle>(schema::FieldId::m_hHitHero); } // m_hHitHero
    bool GrantedGem() const noexcept { return ReadField<bool>(schema::FieldId::m_bGrantedGem); } // m_bGrantedGem
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance Width(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Width, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float ProcessProcs(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcessProcs, lvl); }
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
static_assert(sizeof(MorphlingWaveform) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MorphlingWaveform), "MorphlingWaveform must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
