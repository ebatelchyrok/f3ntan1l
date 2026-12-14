#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'nyx_assassin' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class NyxAssassinBurrow : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::NyxAssassinBurrow;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    int32_t SpellStartFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nSpellStartFXIndex); } // m_nSpellStartFXIndex
    int32_t PhaseStartFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nPhaseStartFXIndex); } // m_nPhaseStartFXIndex
    float ScarabMetabolismMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScarabMetabolismMultiplier, lvl); }
    float DamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReduction, lvl); }
    Distance CastRangeValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    [[deprecated("Use CastRangeValue()")]] Distance Special_CastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    Duration CooldownReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReduction, lvl); }
    Distance CarapaceRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CarapaceRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CarapaceRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NyxAssassinBurrow) == sizeof(CNoTargetAbility) && __is_trivially_copyable(NyxAssassinBurrow), "NyxAssassinBurrow must stay a CNoTargetAbility-sized trivially copyable wrapper");
class NyxAssassinImpale : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::NyxAssassinImpale;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Width(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Width, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Damage ImpaleDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ImpaleDamage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance Length(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Length, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ImpaleDamage, lvl); }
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
static_assert(sizeof(NyxAssassinImpale) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(NyxAssassinImpale), "NyxAssassinImpale must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class NyxAssassinInnateManaBurn : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NyxAssassinInnateManaBurn;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float ManaPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaPct, lvl); }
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
static_assert(sizeof(NyxAssassinInnateManaBurn) == sizeof(CAbilityBase) && __is_trivially_copyable(NyxAssassinInnateManaBurn), "NyxAssassinInnateManaBurn must stay a CAbilityBase-sized trivially copyable wrapper");
class NyxAssassinJolt : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::NyxAssassinJolt;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    int32_t NPCSpawnedID() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nNPCSpawnedID); } // m_nNPCSpawnedID
    float MaxManaAsDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxManaAsDamagePct, lvl); }
    float DamageEchoPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageEchoPct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float ManaBurnPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaBurnPct, lvl); }
    Distance Aoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Aoe, lvl); }
    Duration DamageEchoDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageEchoDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageEchoPct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageEchoDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NyxAssassinJolt) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(NyxAssassinJolt), "NyxAssassinJolt must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class NyxAssassinManaBurn : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::NyxAssassinManaBurn;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float MaxManaAsDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxManaAsDamagePct, lvl); }
    float ManaBurnPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaBurnPct, lvl); }
    Distance Aoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Aoe, lvl); }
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
static_assert(sizeof(NyxAssassinManaBurn) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(NyxAssassinManaBurn), "NyxAssassinManaBurn must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class NyxAssassinNyxthSense : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::NyxAssassinNyxthSense;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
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
static_assert(sizeof(NyxAssassinNyxthSense) == sizeof(CAbilityBase) && __is_trivially_copyable(NyxAssassinNyxthSense), "NyxAssassinNyxthSense must stay a CAbilityBase-sized trivially copyable wrapper");
class NyxAssassinSpikedCarapace : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::NyxAssassinSpikedCarapace;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration ReflectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ReflectDuration, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float DamageReflectPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReflectPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReflectPct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ReflectDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NyxAssassinSpikedCarapace) == sizeof(CNoTargetAbility) && __is_trivially_copyable(NyxAssassinSpikedCarapace), "NyxAssassinSpikedCarapace must stay a CNoTargetAbility-sized trivially copyable wrapper");
class NyxAssassinUnburrow : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::NyxAssassinUnburrow;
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
static_assert(sizeof(NyxAssassinUnburrow) == sizeof(CNoTargetAbility) && __is_trivially_copyable(NyxAssassinUnburrow), "NyxAssassinUnburrow must stay a CNoTargetAbility-sized trivially copyable wrapper");
class NyxAssassinVendetta : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::NyxAssassinVendetta;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration FadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeTime, lvl); }
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float HealthRegenRateScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegenRateScepter, lvl); }
    float ManaRegenRateScepter(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegenRateScepter, lvl); }
    Duration BreakDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BreakDuration, lvl); }
    Duration FreePathingDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FreePathingDuration, lvl); }
    float FreePathingMovementSpeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FreePathingMovementSpeedBonus, lvl); }
    float AttackAnimationBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackAnimationBonus, lvl); }
    Distance AttackRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRangeBonus, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegenRateScepter, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(NyxAssassinVendetta) == sizeof(CNoTargetAbility) && __is_trivially_copyable(NyxAssassinVendetta), "NyxAssassinVendetta must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
