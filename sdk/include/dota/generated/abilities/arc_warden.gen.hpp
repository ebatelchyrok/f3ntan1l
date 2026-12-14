#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'arc_warden' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class ArcWardenRunicInfusion : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::ArcWardenRunicInfusion;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float RegenerationEffect(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RegenerationEffect, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration WaterBountyRuneDurationPct(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WaterBountyRuneDurationPct, lvl); }
    float BonusStacksPerRunePickup(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusStacksPerRunePickup, lvl); }
    float AllAttributeBonusPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AllAttributeBonusPerStack, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RegenerationEffect, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ArcWardenRunicInfusion) == sizeof(CAbilityBase) && __is_trivially_copyable(ArcWardenRunicInfusion), "ArcWardenRunicInfusion must stay a CAbilityBase-sized trivially copyable wrapper");
class ArcWardenScepter : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ArcWardenScepter;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration TooltipScepterCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TooltipScepterCooldown, lvl); }
    float TooltipScepterManacost(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TooltipScepterManacost, lvl); }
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
static_assert(sizeof(ArcWardenScepter) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ArcWardenScepter), "ArcWardenScepter must stay a CNoTargetAbility-sized trivially copyable wrapper");
class ArcWardenTempestRecall : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::ArcWardenTempestRecall;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float RestorePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RestorePct, lvl); }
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
static_assert(sizeof(ArcWardenTempestRecall) == sizeof(CNoTargetAbility) && __is_trivially_copyable(ArcWardenTempestRecall), "ArcWardenTempestRecall must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
