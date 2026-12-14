#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'pugna' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class PugnaDecrepify : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::PugnaDecrepify;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float BonusHealAmpPctAllies(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealAmpPctAllies, lvl); }
    float BonusMovementSpeedAllies(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeedAllies, lvl); }
    float BonusSpellDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellDamagePct, lvl); }
    float BonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMovementSpeed, lvl); }
    Duration AbilityDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpellDamagePct, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusHealAmpPctAllies, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PugnaDecrepify) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(PugnaDecrepify), "PugnaDecrepify must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class PugnaLifeDrain : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::PugnaLifeDrain;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    bool IgnoreActiveDrains() const noexcept { return ReadField<bool>(schema::FieldId::m_bIgnoreActiveDrains); } // m_bIgnoreActiveDrains
    float ChannelEndTime() const noexcept { return ReadField<float>(schema::FieldId::m_flChannelEndTime); } // m_flChannelEndTime
    float LifeDrain(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifeDrain, lvl); }
    float HealthDrainDeathBoost(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthDrainDeathBoost, lvl); }
    float HealthToManaRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthToManaRate, lvl); }
    float TickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TickRate, lvl); }
    float DrainBuffer(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DrainBuffer, lvl); }
    float ShardDamagePctFromWard(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardDamagePctFromWard, lvl); }
    float SpellAmpDrainRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmpDrainRate, lvl); }
    float SpellAmpDrainMax(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmpDrainMax, lvl); }
    float SpellAmpDrainRateWard(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmpDrainRateWard, lvl); }
    Duration SpellAmpDrainDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpellAmpDrainDuration, lvl); }
    float MaxSpellAmpDrainPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSpellAmpDrainPct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardDamagePctFromWard, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthDrainDeathBoost, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpellAmpDrainDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PugnaLifeDrain) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(PugnaLifeDrain), "PugnaLifeDrain must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class PugnaNetherBlast : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::PugnaNetherBlast;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration Delay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Delay, lvl); }
    Damage BlastDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BlastDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Damage StructureDamageMod(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::StructureDamageMod, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlastDamage, lvl); }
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
static_assert(sizeof(PugnaNetherBlast) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(PugnaNetherBlast), "PugnaNetherBlast must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class PugnaNetherWard : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::PugnaNetherWard;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Handle Ward() const noexcept { return ReadField<Handle>(schema::FieldId::m_hWard); } // m_hWard
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage BaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseDamage, lvl); }
    float ManaMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaMultiplier, lvl); }
    float ManaRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRegen, lvl); }
    float HealthRestorePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRestorePct, lvl); }
    float ManaRestorePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaRestorePct, lvl); }
    float AttacksToDestroy(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttacksToDestroy, lvl); }
    float SpellDamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellDamageReduction, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float NetherWardGoldBounty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NetherWardGoldBounty, lvl); }
    Distance SelfRestorationRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SelfRestorationRange, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRestorePct, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PugnaNetherWard) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(PugnaNetherWard), "PugnaNetherWard must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class PugnaOblivionSavant : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PugnaOblivionSavant;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    bool Initializing() const noexcept { return ReadField<bool>(schema::FieldId::m_bInitializing); } // m_bInitializing
    float TowerScale(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TowerScale, lvl); }
    float SpellAmpTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmpTooltip, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    Duration RecastMinCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RecastMinCooldown, lvl); }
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
static_assert(sizeof(PugnaOblivionSavant) == sizeof(CAbilityBase) && __is_trivially_copyable(PugnaOblivionSavant), "PugnaOblivionSavant must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
