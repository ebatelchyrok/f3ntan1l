#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'anti_mage' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class AntimageBlink : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::AntimageBlink;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t BuildupFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nBuildupFXIndex); } // m_nBuildupFXIndex
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Distance MinBlinkRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinBlinkRange, lvl); }
    Duration EmpoweredManaBreakDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EmpoweredManaBreakDuration, lvl); }
    float EmpoweredMaxBurnPctTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EmpoweredMaxBurnPctTooltip, lvl); }
    Duration EmpoweredManaBreakDebuffDurationTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EmpoweredManaBreakDebuffDurationTooltip, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EmpoweredManaBreakDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AntimageBlink) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(AntimageBlink), "AntimageBlink must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class AntimageCounterspell : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::AntimageCounterspell;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float MagicResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResistance, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration DurationIllusion(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationIllusion, lvl); }
    Damage OutgoingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::OutgoingDamage, lvl); }
    float IncomingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncomingDamage, lvl); }
    bool DoesReflect(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::DoesReflect, lvl); }
    float ReflectedSpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReflectedSpellAmp, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float HealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPct, lvl); }
    Duration ReflectedDebuffDurationPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ReflectedDebuffDurationPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OutgoingDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealPct, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AntimageCounterspell) == sizeof(CNoTargetAbility) && __is_trivially_copyable(AntimageCounterspell), "AntimageCounterspell must stay a CNoTargetAbility-sized trivially copyable wrapper");
class AntimageCounterspellAlly : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::AntimageCounterspellAlly;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration DurationIllusion(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationIllusion, lvl); }
    Damage OutgoingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::OutgoingDamage, lvl); }
    float IncomingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncomingDamage, lvl); }
    bool DoesReflect(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::DoesReflect, lvl); }
    float ReflectedSpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReflectedSpellAmp, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OutgoingDamage, lvl); }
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
static_assert(sizeof(AntimageCounterspellAlly) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(AntimageCounterspellAlly), "AntimageCounterspellAlly must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class AntimageManaBreak : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AntimageManaBreak;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float PercentDamagePerBurn(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PercentDamagePerBurn, lvl); }
    float ManaPerHit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaPerHit, lvl); }
    float ManaPerHitPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaPerHitPct, lvl); }
    float IllusionPercentage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionPercentage, lvl); }
    float EmpoweredMaxBurnPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EmpoweredMaxBurnPct, lvl); }
    Duration EmpoweredManaBreakDebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EmpoweredManaBreakDebuffDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PercentDamagePerBurn, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EmpoweredManaBreakDebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AntimageManaBreak) == sizeof(CAbilityBase) && __is_trivially_copyable(AntimageManaBreak), "AntimageManaBreak must stay a CAbilityBase-sized trivially copyable wrapper");
class AntimageManaOverload : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::AntimageManaOverload;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage OutgoingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::OutgoingDamage, lvl); }
    float IncomingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncomingDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OutgoingDamage, lvl); }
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
static_assert(sizeof(AntimageManaOverload) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(AntimageManaOverload), "AntimageManaOverload must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class AntimageManaVoid : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::AntimageManaVoid;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance ManaVoidAoeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ManaVoidAoeRadius, lvl); }
    float ManaVoidDamagePerMana(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaVoidDamagePerMana, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float ManaVoidMinistun(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaVoidMinistun, lvl); }
    float ThirstEnabled(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ThirstEnabled, lvl); }
    Distance ThirstRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ThirstRange, lvl); }
    float ThresholdPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ThresholdPct, lvl); }
    float MinBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinBonusPct, lvl); }
    float MaxBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxBonusPct, lvl); }
    Damage BonusAttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusAttackDamage, lvl); }
    Duration LingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ManaVoidAoeRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AntimageManaVoid) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(AntimageManaVoid), "AntimageManaVoid must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class AntimagePersectur : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AntimagePersectur;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MoveSlowMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlowMin, lvl); }
    float MoveSlowMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlowMax, lvl); }
    float ManaThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaThreshold, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float ZeroTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ZeroTooltip, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSlowMin, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AntimagePersectur) == sizeof(CAbilityBase) && __is_trivially_copyable(AntimagePersectur), "AntimagePersectur must stay a CAbilityBase-sized trivially copyable wrapper");
class AntimageSpellShield : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::AntimageSpellShield;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float SpellShieldResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellShieldResistance, lvl); }
    Duration ScepterCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterCooldown, lvl); }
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
static_assert(sizeof(AntimageSpellShield) == sizeof(CAbilityBase) && __is_trivially_copyable(AntimageSpellShield), "AntimageSpellShield must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
