#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'skeleton_king' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class SkeletonKingBoneGuard : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SkeletonKingBoneGuard;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration SkeletonDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SkeletonDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float MaxSkeletonCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSkeletonCharges, lvl); }
    float MinSkeletonSpawn(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinSkeletonSpawn, lvl); }
    Duration SpawnInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpawnInterval, lvl); }
    Duration ReincarnateTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ReincarnateTime, lvl); }
    float GoldBounty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldBounty, lvl); }
    float XpBounty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::XpBounty, lvl); }
    float SkeletonDamageTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonDamageTooltip, lvl); }
    Damage TalentSkeletonDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::TalentSkeletonDamage, lvl); }
    float SkeletonBuildingDamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonBuildingDamageReduction, lvl); }
    Damage SkeletonBonusHeroDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SkeletonBonusHeroDamage, lvl); }
    float SkeletonChargesPerHeroMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonChargesPerHeroMultiplier, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SkeletonDamageTooltip, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SkeletonDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SkeletonKingBoneGuard) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SkeletonKingBoneGuard), "SkeletonKingBoneGuard must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SkeletonKingHellfireBlast : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SkeletonKingHellfireBlast;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float BlastSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlastSpeed, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration BlastStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlastStunDuration, lvl); }
    Duration BlastDotDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlastDotDuration, lvl); }
    float BlastSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlastSlow, lvl); }
    Damage BlastDotDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BlastDotDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlastStunDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlastSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SkeletonKingHellfireBlast) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SkeletonKingHellfireBlast), "SkeletonKingHellfireBlast must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SkeletonKingMortalStrike : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SkeletonKingMortalStrike;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float CritMult(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritMult, lvl); }
    float WraithCdMult(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WraithCdMult, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float CurseDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurseDamagePct, lvl); }
    Duration CurseDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CurseDelay, lvl); }
    Duration CurseCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CurseCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurseDamagePct, lvl); }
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
static_assert(sizeof(SkeletonKingMortalStrike) == sizeof(CAbilityBase) && __is_trivially_copyable(SkeletonKingMortalStrike), "SkeletonKingMortalStrike must stay a CAbilityBase-sized trivially copyable wrapper");
class SkeletonKingReincarnation : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::SkeletonKingReincarnation;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    bool ShouldUseResources() const noexcept { return ReadField<bool>(schema::FieldId::m_bShouldUseResources); } // m_bShouldUseResources
    Distance SlowRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SlowRadius, lvl); }
    Duration ReincarnateTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ReincarnateTime, lvl); }
    float Movespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Movespeed_2, lvl); }
    float Attackslow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Attackslow_2, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float ClearCurse(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ClearCurse, lvl); }
    float ShardSkeletonCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardSkeletonCount, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float TriggerWraithfireBlast(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TriggerWraithfireBlast, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SlowRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Attackslow_2, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SkeletonKingReincarnation) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(SkeletonKingReincarnation), "SkeletonKingReincarnation must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class SkeletonKingSpectralBlade : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SkeletonKingSpectralBlade;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float CursedDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CursedDamagePct, lvl); }
    Damage CursedDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CursedDamage, lvl); }
    Duration CurseCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CurseCooldown, lvl); }
    Duration CurseCooldownCreep(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CurseCooldownCreep, lvl); }
    Duration CurseDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CurseDelay, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CursedDamagePct, lvl); }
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
static_assert(sizeof(SkeletonKingSpectralBlade) == sizeof(CAbilityBase) && __is_trivially_copyable(SkeletonKingSpectralBlade), "SkeletonKingSpectralBlade must stay a CAbilityBase-sized trivially copyable wrapper");
class SkeletonKingVampiricAura : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SkeletonKingVampiricAura;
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
static_assert(sizeof(SkeletonKingVampiricAura) == sizeof(CAbilityBase) && __is_trivially_copyable(SkeletonKingVampiricAura), "SkeletonKingVampiricAura must stay a CAbilityBase-sized trivially copyable wrapper");
class SkeletonKingVampiricSpirit : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SkeletonKingVampiricSpirit;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float VampiricAura(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::VampiricAura, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float ScepterAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterAttackSpeed, lvl); }
    float ScepterMoveSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterMoveSpeedPct, lvl); }
    Distance ScepterAuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterAuraRadius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterAuraRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SkeletonKingVampiricSpirit) == sizeof(CAbilityBase) && __is_trivially_copyable(SkeletonKingVampiricSpirit), "SkeletonKingVampiricSpirit must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
