#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'medusa' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class MedusaColdBlooded : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MedusaColdBlooded;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float StoneFormScepterBaseTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StoneFormScepterBaseTooltip, lvl); }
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
static_assert(sizeof(MedusaColdBlooded) == sizeof(CAbilityBase) && __is_trivially_copyable(MedusaColdBlooded), "MedusaColdBlooded must stay a CAbilityBase-sized trivially copyable wrapper");
class MedusaGorgonGrasp : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MedusaGorgonGrasp;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t CastIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nCastIndex); } // m_nCastIndex
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration Delay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Delay, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance RadiusGrow(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusGrow, lvl); }
    Duration VolleyInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VolleyInterval, lvl); }
    float VolleySpreadPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VolleySpreadPct, lvl); }
    float VolleyCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VolleyCount, lvl); }
    Damage DamagePers(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamagePers, lvl); }
    Duration DamageInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageInterval, lvl); }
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
static_assert(sizeof(MedusaGorgonGrasp) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MedusaGorgonGrasp), "MedusaGorgonGrasp must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class MedusaManaShield : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MedusaManaShield;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamagePerMana(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerMana, lvl); }
    float IllusionPercentage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionPercentage, lvl); }
    float AbsorptionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbsorptionPct, lvl); }
    float AspdIncreaseSmoothness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AspdIncreaseSmoothness, lvl); }
    float AspdIncreaseRatePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AspdIncreaseRatePct, lvl); }
    float AspdIncreaseMaxTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AspdIncreaseMaxTooltip, lvl); }
    Duration AspdIncreaseBuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AspdIncreaseBuffDuration, lvl); }
    float AspdIncreaseManaCostPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AspdIncreaseManaCostPct, lvl); }
    float AspdIncreaseMaxAspdTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AspdIncreaseMaxAspdTime, lvl); }
    Duration AttackBuffCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AttackBuffCooldown, lvl); }
    Duration MinDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AspdIncreaseBuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MedusaManaShield) == sizeof(CAbilityBase) && __is_trivially_copyable(MedusaManaShield), "MedusaManaShield must stay a CAbilityBase-sized trivially copyable wrapper");
class MedusaMysticSnake : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::MedusaMysticSnake;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float InitialSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InitialSpeed, lvl); }
    Damage SnakeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SnakeDamage, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration AbilityCastPoint(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCastPoint, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float SnakeJumps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SnakeJumps, lvl); }
    Duration JumpDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::JumpDelay, lvl); }
    float SnakeDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SnakeDamagePct, lvl); }
    float SnakeManaSteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SnakeManaSteal, lvl); }
    float SnakeScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SnakeScale, lvl); }
    float ReturnSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ReturnSpeed, lvl); }
    float StoneFormScepterBase(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StoneFormScepterBase, lvl); }
    float StoneFormScepterIncrement(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StoneFormScepterIncrement, lvl); }
    float MovementSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float MaxAttacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxAttacks, lvl); }
    float ManaPerDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaPerDamage, lvl); }
    Duration AttackBuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AttackBuffDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SnakeDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MedusaMysticSnake) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(MedusaMysticSnake), "MedusaMysticSnake must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class MedusaSplitShot : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::MedusaSplitShot;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
    Damage DamageModifier(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageModifier, lvl); }
    float DamageModifierTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageModifierTooltip, lvl); }
    float ArrowCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArrowCount, lvl); }
    float ProcessProcs(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcessProcs, lvl); }
    Distance SplitShotBonusRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SplitShotBonusRange, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageModifier, lvl); }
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
static_assert(sizeof(MedusaSplitShot) == sizeof(CToggleAbility) && __is_trivially_copyable(MedusaSplitShot), "MedusaSplitShot must stay a CToggleAbility-sized trivially copyable wrapper");
class MedusaStoneGaze : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::MedusaStoneGaze;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Duration StoneDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StoneDuration, lvl); }
    Duration FaceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FaceDuration, lvl); }
    float VisionCone(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VisionCone, lvl); }
    Damage BonusPhysicalDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusPhysicalDamage, lvl); }
    float SpeedBoost(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedBoost, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusPhysicalDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MedusaStoneGaze) == sizeof(CNoTargetAbility) && __is_trivially_copyable(MedusaStoneGaze), "MedusaStoneGaze must stay a CNoTargetAbility-sized trivially copyable wrapper");
class MedusaVenomedVolley : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MedusaVenomedVolley;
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
static_assert(sizeof(MedusaVenomedVolley) == sizeof(CAbilityBase) && __is_trivially_copyable(MedusaVenomedVolley), "MedusaVenomedVolley must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
