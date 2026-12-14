#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'templar_assassin' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class TemplarAssassinMeld : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TemplarAssassinMeld;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Duration BashDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BashDuration, lvl); }
    Distance AttackRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRangeBonus, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BashDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TemplarAssassinMeld) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TemplarAssassinMeld), "TemplarAssassinMeld must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TemplarAssassinPsiBlades : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TemplarAssassinPsiBlades;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Handle AbilitySoulEntity() const noexcept { return ReadField<Handle>(schema::FieldId::m_hAbilitySoulEntity); } // m_hAbilitySoulEntity
    Distance BonusAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusAttackRange, lvl); }
    Distance AttackSpillRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackSpillRange, lvl); }
    Distance AttackSpillWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackSpillWidth, lvl); }
    float AttackSpillPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpillPct, lvl); }
    float MeldStrikeSpills(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MeldStrikeSpills, lvl); }
    Duration SpillSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpillSlowDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpillSlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TemplarAssassinPsiBlades) == sizeof(CAbilityBase) && __is_trivially_copyable(TemplarAssassinPsiBlades), "TemplarAssassinPsiBlades must stay a CAbilityBase-sized trivially copyable wrapper");
class TemplarAssassinPsionicTrap : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::TemplarAssassinPsionicTrap;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance TrapRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TrapRadius, lvl); }
    Duration TrapDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TrapDuration, lvl); }
    float MaxTraps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxTraps, lvl); }
    Duration TrapFadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TrapFadeTime, lvl); }
    float MovementSpeedMin(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedMin, lvl); }
    float MovementSpeedMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedMax, lvl); }
    Damage TrapBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TrapBonusDamage, lvl); }
    Damage InstantTrapDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::InstantTrapDamage, lvl); }
    Damage ExtraDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ExtraDamage, lvl); }
    float DamageTickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageTickRate, lvl); }
    Duration TrapMaxChargeDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TrapMaxChargeDuration, lvl); }
    Duration MinSilenceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinSilenceDuration, lvl); }
    Duration MaxSilenceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxSilenceDuration, lvl); }
    float BonusVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusVision, lvl); }
    float TrapHealth(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TrapHealth, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TrapBonusDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TrapHealth, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TrapRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TrapDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TemplarAssassinPsionicTrap) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(TemplarAssassinPsionicTrap), "TemplarAssassinPsionicTrap must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class TemplarAssassinRefraction : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TemplarAssassinRefraction;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float Instances(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Instances, lvl); }
    float ShieldPerInstance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShieldPerInstance, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float BonusDamagePerInstanceBurn(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePerInstanceBurn, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float CastWhileDisabled(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastWhileDisabled, lvl); }
    float Dispels(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Dispels, lvl); }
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
static_assert(sizeof(TemplarAssassinRefraction) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TemplarAssassinRefraction), "TemplarAssassinRefraction must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TemplarAssassinSelfTrap : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TemplarAssassinSelfTrap;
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
static_assert(sizeof(TemplarAssassinSelfTrap) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TemplarAssassinSelfTrap), "TemplarAssassinSelfTrap must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TemplarAssassinTrap : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TemplarAssassinTrap;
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
static_assert(sizeof(TemplarAssassinTrap) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TemplarAssassinTrap), "TemplarAssassinTrap must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TemplarAssassinTrapTeleport : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::TemplarAssassinTrapTeleport;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Handle Trap() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTrap); } // m_hTrap
    Damage ExtraDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ExtraDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExtraDamage, lvl); }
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
static_assert(sizeof(TemplarAssassinTrapTeleport) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(TemplarAssassinTrapTeleport), "TemplarAssassinTrapTeleport must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
