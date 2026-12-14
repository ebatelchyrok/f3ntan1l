#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'wisp' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class WispEssenceConduction : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::WispEssenceConduction;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float ConsumeSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ConsumeSpeed, lvl); }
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
static_assert(sizeof(WispEssenceConduction) == sizeof(CAbilityBase) && __is_trivially_copyable(WispEssenceConduction), "WispEssenceConduction must stay a CAbilityBase-sized trivially copyable wrapper");
class WispOvercharge : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::WispOvercharge;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float BonusSpellAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellAmp, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float BonusMres(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMres, lvl); }
    float HpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SpellLifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellLifesteal, lvl); }
    float Unslowable(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Unslowable, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Unslowable, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellLifesteal, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WispOvercharge) == sizeof(CNoTargetAbility) && __is_trivially_copyable(WispOvercharge), "WispOvercharge must stay a CNoTargetAbility-sized trivially copyable wrapper");
class WispRelocate : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::WispRelocate;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t FXIndexEndTeam() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexEndTeam); } // m_nFXIndexEndTeam
    int32_t FXIndexChannel() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndexChannel); } // m_nFXIndexChannel
    Duration CastDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CastDelay, lvl); }
    Duration ReturnTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ReturnTime, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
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
static_assert(sizeof(WispRelocate) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(WispRelocate), "WispRelocate must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class WispSightSeer : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::WispSightSeer;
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
static_assert(sizeof(WispSightSeer) == sizeof(CAbilityBase) && __is_trivially_copyable(WispSightSeer), "WispSightSeer must stay a CAbilityBase-sized trivially copyable wrapper");
class WispSpirits : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::WispSpirits;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    int32_t WispDirection() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nWispDirection); } // m_nWispDirection
    float StartSpiritRadius() const noexcept { return ReadField<float>(schema::FieldId::m_flStartSpiritRadius); } // m_flStartSpiritRadius
    Distance HitRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HitRadius, lvl); }
    Damage CreepDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CreepDamage, lvl); }
    Damage HeroDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::HeroDamage, lvl); }
    float RevolutionTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RevolutionTime, lvl); }
    Distance MinRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinRange, lvl); }
    Distance DefaultRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DefaultRadius, lvl); }
    Distance MaxRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxRange, lvl); }
    Distance HeroHitRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HeroHitRadius, lvl); }
    Distance ExplodeRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ExplodeRadius, lvl); }
    float SpiritMovementRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpiritMovementRate, lvl); }
    Duration SpiritDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpiritDuration, lvl); }
    float SpiritAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpiritAmount, lvl); }
    float ScepterSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterSlowPct, lvl); }
    Duration ScepterSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterSlowDuration, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float SpiritSpawnTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpiritSpawnTime, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HitRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpiritDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WispSpirits) == sizeof(CNoTargetAbility) && __is_trivially_copyable(WispSpirits), "WispSpirits must stay a CNoTargetAbility-sized trivially copyable wrapper");
class WispSpiritsIn : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::WispSpiritsIn;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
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
static_assert(sizeof(WispSpiritsIn) == sizeof(CToggleAbility) && __is_trivially_copyable(WispSpiritsIn), "WispSpiritsIn must stay a CToggleAbility-sized trivially copyable wrapper");
class WispSpiritsOut : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::WispSpiritsOut;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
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
static_assert(sizeof(WispSpiritsOut) == sizeof(CToggleAbility) && __is_trivially_copyable(WispSpiritsOut), "WispSpiritsOut must stay a CToggleAbility-sized trivially copyable wrapper");
class WispTether : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::WispTether;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    bool ProjectileActive() const noexcept { return ReadField<bool>(schema::FieldId::m_bProjectileActive); } // m_bProjectileActive
    int32_t ProjectileIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iProjectileIndex); } // m_iProjectileIndex
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float Value(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Value, lvl); }
    float Movespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Movespeed_2, lvl); }
    Distance LatchDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LatchDistance, lvl); }
    float LatchSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LatchSpeed, lvl); }
    float TetherHealAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TetherHealAmp, lvl); }
    float TetherManaAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TetherManaAmp, lvl); }
    float SelfBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfBonus, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float DamageToHeal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageToHeal, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    float TetherAttackDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TetherAttackDamagePct, lvl); }
    Damage TetheredUnitDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TetheredUnitDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TetherHealAmp, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WispTether) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(WispTether), "WispTether must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class WispTetherBreak : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::WispTetherBreak;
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
static_assert(sizeof(WispTetherBreak) == sizeof(CNoTargetAbility) && __is_trivially_copyable(WispTetherBreak), "WispTetherBreak must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
