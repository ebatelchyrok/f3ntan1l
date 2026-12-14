#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'creep' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class CreepIrresolute : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::CreepIrresolute;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage HeroDamagePenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::HeroDamagePenalty, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HeroDamagePenalty, lvl); }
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
static_assert(sizeof(CreepIrresolute) == sizeof(CAbilityBase) && __is_trivially_copyable(CreepIrresolute), "CreepIrresolute must stay a CAbilityBase-sized trivially copyable wrapper");
class CreepSiege : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::CreepSiege;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage BonusBuildingDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusBuildingDamage, lvl); }
    float IncomingHeroDamagePenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncomingHeroDamagePenalty, lvl); }
    float IncomingBasicDamagePenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncomingBasicDamagePenalty, lvl); }
    float IncomingControlledUnitPenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncomingControlledUnitPenalty, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusBuildingDamage, lvl); }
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
static_assert(sizeof(CreepSiege) == sizeof(CAbilityBase) && __is_trivially_copyable(CreepSiege), "CreepSiege must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
