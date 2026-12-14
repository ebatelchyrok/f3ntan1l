#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'jakiro' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class JakiroDoubleTrouble : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::JakiroDoubleTrouble;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration SecondAttackDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SecondAttackDelay, lvl); }
    float AttackDamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackDamageReduction, lvl); }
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
static_assert(sizeof(JakiroDoubleTrouble) == sizeof(CAbilityBase) && __is_trivially_copyable(JakiroDoubleTrouble), "JakiroDoubleTrouble must stay a CAbilityBase-sized trivially copyable wrapper");
class JakiroDualBreath : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::JakiroDualBreath;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    bool GrantedGem() const noexcept { return ReadField<bool>(schema::FieldId::m_bGrantedGem); } // m_bGrantedGem
    Distance EndRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EndRadius, lvl); }
    Distance StartRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::StartRadius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration FireDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FireDelay, lvl); }
    Damage BurnDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BurnDamage, lvl); }
    float SlowMovementSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMovementSpeedPct, lvl); }
    float SlowAttackSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowAttackSpeedPct, lvl); }
    float SpeedFire(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedFire, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurnDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EndRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowMovementSpeedPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(JakiroDualBreath) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(JakiroDualBreath), "JakiroDualBreath must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class JakiroIcePath : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::JakiroIcePath;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Handle Thinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker); } // m_hThinker
    Distance PathRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PathRadius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration PathDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PathDuration, lvl); }
    Duration PathDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PathDelay, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Damage DetonateDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DetonateDamage, lvl); }
    Duration DetonateStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DetonateStunDuration, lvl); }
    float DetonateProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DetonateProjectileSpeed, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PathRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PathDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(JakiroIcePath) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(JakiroIcePath), "JakiroIcePath must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class JakiroLiquidFire : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::JakiroLiquidFire;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float SlowAttackSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowAttackSpeedPct, lvl); }
    float PctHealthDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PctHealthDamage, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    float BuildingDmgPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BuildingDmgPct, lvl); }
    Duration SharesCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SharesCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PctHealthDamage, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowAttackSpeedPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(JakiroLiquidFire) == sizeof(CAutoCastAbility) && __is_trivially_copyable(JakiroLiquidFire), "JakiroLiquidFire must stay a CAutoCastAbility-sized trivially copyable wrapper");
class JakiroLiquidIce : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::JakiroLiquidIce;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Damage BonusInstanceDamageFromOtherAbilities(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusInstanceDamageFromOtherAbilities, lvl); }
    float PctHealthDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PctHealthDamage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    Duration SharesCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SharesCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PctHealthDamage, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(JakiroLiquidIce) == sizeof(CAutoCastAbility) && __is_trivially_copyable(JakiroLiquidIce), "JakiroLiquidIce must stay a CAutoCastAbility-sized trivially copyable wrapper");
class JakiroMacropyre : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::JakiroMacropyre;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    float PiercesMagicImmunity(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PiercesMagicImmunity, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance PathWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PathWidth, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration BurnInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurnInterval, lvl); }
    Duration LingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    float PureDamageType(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PureDamageType, lvl); }
    Distance IceEdgePathRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::IceEdgePathRadius, lvl); }
    float IceEdgePathOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IceEdgePathOffset, lvl); }
    Duration IceEdgeLingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IceEdgeLingerDuration, lvl); }
    float IceEdgeMovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IceEdgeMovementSlow, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::IceEdgePathRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IceEdgeMovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(JakiroMacropyre) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(JakiroMacropyre), "JakiroMacropyre must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
