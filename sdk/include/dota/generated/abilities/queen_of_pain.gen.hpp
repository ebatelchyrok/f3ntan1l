#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'queen_of_pain' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class QueenofpainBlink : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::QueenofpainBlink;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance MinBlinkRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinBlinkRange, lvl); }
    Damage ShardDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ShardDamage, lvl); }
    Duration ShardDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardDuration, lvl); }
    Distance ShardAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardAoe, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(QueenofpainBlink) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(QueenofpainBlink), "QueenofpainBlink must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class QueenofpainBondage : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::QueenofpainBondage;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float SpellReflectPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellReflectPct, lvl); }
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
static_assert(sizeof(QueenofpainBondage) == sizeof(CAbilityBase) && __is_trivially_copyable(QueenofpainBondage), "QueenofpainBondage must stay a CAbilityBase-sized trivially copyable wrapper");
class QueenofpainMasochist : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::QueenofpainMasochist;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float SpellAmplification(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmplification, lvl); }
    float DamageReflectedToSelf(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReflectedToSelf, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReflectedToSelf, lvl); }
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
static_assert(sizeof(QueenofpainMasochist) == sizeof(CAbilityBase) && __is_trivially_copyable(QueenofpainMasochist), "QueenofpainMasochist must stay a CAbilityBase-sized trivially copyable wrapper");
class QueenofpainScreamOfPain : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::QueenofpainScreamOfPain;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance AreaOfEffect(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AreaOfEffect, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageReflectedToSelf(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReflectedToSelf, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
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
static_assert(sizeof(QueenofpainScreamOfPain) == sizeof(CNoTargetAbility) && __is_trivially_copyable(QueenofpainScreamOfPain), "QueenofpainScreamOfPain must stay a CNoTargetAbility-sized trivially copyable wrapper");
class QueenofpainShadowStrike : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::QueenofpainShadowStrike;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance AoeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AoeRadius, lvl); }
    Damage StrikeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::StrikeDamage, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    Damage DurationDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DurationDamage, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    Duration DamageInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageInterval, lvl); }
    float DurationHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DurationHeal, lvl); }
    float GenerateScream(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GenerateScream, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AoeRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(QueenofpainShadowStrike) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(QueenofpainShadowStrike), "QueenofpainShadowStrike must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class QueenofpainSonicWave : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::QueenofpainSonicWave;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    float StartTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStartTime); } // m_fStartTime
    float TotalTime() const noexcept { return ReadField<float>(schema::FieldId::m_fTotalTime); } // m_fTotalTime
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance FinalAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FinalAoe, lvl); }
    Distance StartingAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StartingAoe, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance DistanceValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Distance, lvl); }
    [[deprecated("Use DistanceValue()")]] Distance Special_Distance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Distance, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    Distance KnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistance, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(QueenofpainSonicWave) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(QueenofpainSonicWave), "QueenofpainSonicWave must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class QueenofpainSuccubus : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::QueenofpainSuccubus;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float SpellLifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellLifesteal, lvl); }
    Distance CloseRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CloseRadius, lvl); }
    Distance MaxRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxRadius, lvl); }
    float SpellLifestealClose(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellLifestealClose, lvl); }
    float LifestealReflected(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealReflected, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CloseRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellLifesteal, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(QueenofpainSuccubus) == sizeof(CAbilityBase) && __is_trivially_copyable(QueenofpainSuccubus), "QueenofpainSuccubus must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
