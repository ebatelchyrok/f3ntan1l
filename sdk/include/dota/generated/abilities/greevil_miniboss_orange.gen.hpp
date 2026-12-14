#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'greevil_miniboss_orange' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class GreevilMinibossOrangeDragonSlave : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilMinibossOrangeDragonSlave;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    float DragonSlaveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DragonSlaveSpeed, lvl); }
    Distance DragonSlaveWidthInitial(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DragonSlaveWidthInitial, lvl); }
    Distance DragonSlaveWidthEnd(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DragonSlaveWidthEnd, lvl); }
    Distance DragonSlaveDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DragonSlaveDistance, lvl); }
    float CastAnimation(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastAnimation, lvl); }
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
static_assert(sizeof(GreevilMinibossOrangeDragonSlave) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(GreevilMinibossOrangeDragonSlave), "GreevilMinibossOrangeDragonSlave must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class GreevilMinibossOrangeLightStrikeArray : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::GreevilMinibossOrangeLightStrikeArray;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance LightStrikeArrayAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LightStrikeArrayAoe, lvl); }
    Duration LightStrikeArrayDelayTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LightStrikeArrayDelayTime, lvl); }
    Duration LightStrikeArrayStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LightStrikeArrayStunDuration, lvl); }
    float CastAnimation(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastAnimation, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LightStrikeArrayStunDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(GreevilMinibossOrangeLightStrikeArray) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(GreevilMinibossOrangeLightStrikeArray), "GreevilMinibossOrangeLightStrikeArray must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
