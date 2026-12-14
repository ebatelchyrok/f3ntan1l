#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'ancient_golem' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class AncientGolemRockslide : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::AncientGolemRockslide;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Distance RadiusStart(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusStart, lvl); }
    Distance RadiusEnd(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusEnd, lvl); }
    Distance DistanceValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Distance, lvl); }
    [[deprecated("Use DistanceValue()")]] Distance Special_Distance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Distance, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RadiusStart, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(AncientGolemRockslide) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(AncientGolemRockslide), "AncientGolemRockslide must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
