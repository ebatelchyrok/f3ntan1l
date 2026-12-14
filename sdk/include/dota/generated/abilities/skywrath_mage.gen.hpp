#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'skywrath_mage' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class SkywrathMageAncientSeal : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SkywrathMageAncientSeal;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float ResistDebuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ResistDebuff, lvl); }
    Duration SealDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SealDuration, lvl); }
    Distance ScepterRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterRadius, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SealDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SkywrathMageAncientSeal) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SkywrathMageAncientSeal), "SkywrathMageAncientSeal must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SkywrathMageArcaneBolt : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SkywrathMageArcaneBolt;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float Field_FlDamage() const noexcept { return ReadField<float>(schema::FieldId::m_flDamage); } // m_flDamage
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Damage BoltDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BoltDamage, lvl); }
    float BoltSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BoltSpeed, lvl); }
    float IntMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IntMultiplier, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float PierceSpellImmunity(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PierceSpellImmunity, lvl); }
    float BoltVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BoltVision, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    Distance ExtraBoltSearchRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ExtraBoltSearchRadius, lvl); }
    Duration SecondaryBoltInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SecondaryBoltInterval, lvl); }
    float TotalBoltCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotalBoltCount, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BoltDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ExtraBoltSearchRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SkywrathMageArcaneBolt) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SkywrathMageArcaneBolt), "SkywrathMageArcaneBolt must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SkywrathMageConcussiveShot : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SkywrathMageConcussiveShot;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance LaunchRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LaunchRadius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    float CreepDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepDamagePct, lvl); }
    float LaunchGlobal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LaunchGlobal, lvl); }
    Distance SlowRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SlowRadius, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float MovementSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedPct, lvl); }
    float ShotVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShotVision, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    Distance ScepterRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LaunchRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SkywrathMageConcussiveShot) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SkywrathMageConcussiveShot), "SkywrathMageConcussiveShot must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SkywrathMageMysticFlare : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SkywrathMageMysticFlare;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration DamageInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageInterval, lvl); }
    Distance ScepterRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterRadius, lvl); }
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
static_assert(sizeof(SkywrathMageMysticFlare) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SkywrathMageMysticFlare), "SkywrathMageMysticFlare must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SkywrathMageRuinAndRestoration : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SkywrathMageRuinAndRestoration;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float SpellLifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellLifesteal, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellLifesteal, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SkywrathMageRuinAndRestoration) == sizeof(CAbilityBase) && __is_trivially_copyable(SkywrathMageRuinAndRestoration), "SkywrathMageRuinAndRestoration must stay a CAbilityBase-sized trivially copyable wrapper");
class SkywrathMageShieldOfTheScion : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SkywrathMageShieldOfTheScion;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration StackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    float BonusIntelligence(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusIntelligence, lvl); }
    Damage DamageBarrier(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DamageBarrier, lvl); }
    Duration BarrierDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BarrierDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBarrier, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SkywrathMageShieldOfTheScion) == sizeof(CAbilityBase) && __is_trivially_copyable(SkywrathMageShieldOfTheScion), "SkywrathMageShieldOfTheScion must stay a CAbilityBase-sized trivially copyable wrapper");
class SkywrathMageStaffOfTheScion : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SkywrathMageStaffOfTheScion;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration CooldownReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReduction, lvl); }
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
static_assert(sizeof(SkywrathMageStaffOfTheScion) == sizeof(CAbilityBase) && __is_trivially_copyable(SkywrathMageStaffOfTheScion), "SkywrathMageStaffOfTheScion must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
