#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'harpy_scout' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class HarpyScoutTakeOff : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::HarpyScoutTakeOff;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
    float MoveSpeedPenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeedPenalty, lvl); }
    float CostPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CostPerSecond, lvl); }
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
static_assert(sizeof(HarpyScoutTakeOff) == sizeof(CToggleAbility) && __is_trivially_copyable(HarpyScoutTakeOff), "HarpyScoutTakeOff must stay a CToggleAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
