#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'phantom_lancer' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class PhantomLancerDoppelwalk : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::PhantomLancerDoppelwalk;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration Delay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Delay, lvl); }
    float Illusion1DamageOutPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Illusion1DamageOutPct, lvl); }
    float Illusion1DamageInPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Illusion1DamageInPct, lvl); }
    float Illusion2DamageOutPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Illusion2DamageOutPct, lvl); }
    float Illusion2DamageInPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Illusion2DamageInPct, lvl); }
    Distance TargetAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TargetAoe, lvl); }
    Distance SearchRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SearchRadius, lvl); }
    Duration IllusionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Duration IllusionExtendedDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionExtendedDuration, lvl); }
    float Illusion2Amount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Illusion2Amount, lvl); }
    float HpMissingPerExtraIllusionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HpMissingPerExtraIllusionPct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Illusion1DamageOutPct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SearchRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PhantomLancerDoppelwalk) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(PhantomLancerDoppelwalk), "PhantomLancerDoppelwalk must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class PhantomLancerJuxtapose : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PhantomLancerJuxtapose;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Handle InvisIllusion() const noexcept { return ReadField<Handle>(schema::FieldId::m_hInvisIllusion); } // m_hInvisIllusion
    float MaxIllusions(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxIllusions, lvl); }
    float ProcChancePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcChancePct, lvl); }
    float IllusionProcChancePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionProcChancePct, lvl); }
    Duration IllusionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Duration IllusionFromIllusionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionFromIllusionDuration, lvl); }
    float IllusionDamageOutPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionDamageOutPct, lvl); }
    float TooltipIllusionDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipIllusionDamage, lvl); }
    float IllusionDamageInPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionDamageInPct, lvl); }
    float TooltipTotalIllusionDamageInPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipTotalIllusionDamageInPct, lvl); }
    float ShardBonusIllusions(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardBonusIllusions, lvl); }
    Duration InvisDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InvisDuration, lvl); }
    float InvisMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InvisMovespeed, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float UncontrollableIllusions(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::UncontrollableIllusions, lvl); }
    Distance NewTargetRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::NewTargetRadius, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionDamageOutPct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::NewTargetRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PhantomLancerJuxtapose) == sizeof(CAbilityBase) && __is_trivially_copyable(PhantomLancerJuxtapose), "PhantomLancerJuxtapose must stay a CAbilityBase-sized trivially copyable wrapper");
class PhantomLancerPhantomEdge : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::PhantomLancerPhantomEdge;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance MinDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MinDistance, lvl); }
    Distance MaxDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxDistance, lvl); }
    float BonusSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusSpeed, lvl); }
    float BonusAgility(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAgility, lvl); }
    Duration AgilityDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AgilityDuration, lvl); }
    Distance IllusionSpawnRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::IllusionSpawnRadius, lvl); }
    Distance IllusionSpawnTravelDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::IllusionSpawnTravelDistance, lvl); }
    float Evasion(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Evasion, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::IllusionSpawnRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AgilityDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PhantomLancerPhantomEdge) == sizeof(CToggleAbility) && __is_trivially_copyable(PhantomLancerPhantomEdge), "PhantomLancerPhantomEdge must stay a CToggleAbility-sized trivially copyable wrapper");
class PhantomLancerSpiritLance : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::PhantomLancerSpiritLance;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle LastHitEntity() const noexcept { return ReadField<Handle>(schema::FieldId::m_hLastHitEntity); } // m_hLastHitEntity
    int32_t BounceCount() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nBounceCount); } // m_nBounceCount
    float LanceSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LanceSpeed, lvl); }
    Damage LanceDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::LanceDamage, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MovementSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeedPct, lvl); }
    Duration IllusionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::IllusionDuration, lvl); }
    float IllusionDamageOutPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionDamageOutPct, lvl); }
    float TooltipIllusionDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipIllusionDamage, lvl); }
    float IllusionDamageInPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionDamageInPct, lvl); }
    float TooltipIllusionTotalDamageInPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipIllusionTotalDamageInPct, lvl); }
    Distance FakeLanceDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FakeLanceDistance, lvl); }
    Distance ScepterBounceRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterBounceRadius, lvl); }
    Damage ScepterBonusIllusionDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ScepterBonusIllusionDamage, lvl); }
    float ScepterTotalHits(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterTotalHits, lvl); }
    float IllusionLanceDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionLanceDamagePct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LanceDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ScepterBounceRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PhantomLancerSpiritLance) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(PhantomLancerSpiritLance), "PhantomLancerSpiritLance must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
