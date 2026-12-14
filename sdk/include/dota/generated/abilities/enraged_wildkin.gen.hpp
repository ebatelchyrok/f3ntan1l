#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'enraged_wildkin' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class EnragedWildkinHurricane : public CVectorTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::EnragedWildkinHurricane;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CVectorTargetAbility::CVectorTargetAbility;
    WorldPos Endpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndpoint); } // m_vEndpoint
    WorldPos DashPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vDashPosition); } // m_vDashPosition
    WorldPos FacePosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vFacePosition); } // m_vFacePosition
    WorldPos TravelDir() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTravelDir); } // m_vTravelDir
    float TravelDistance() const noexcept { return ReadField<float>(schema::FieldId::m_fTravelDistance); } // m_fTravelDistance
    Distance DistanceValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Distance, lvl); }
    [[deprecated("Use DistanceValue()")]] Distance Special_Distance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Distance, lvl); }
    float NeutralChanceToCast(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NeutralChanceToCast, lvl); }
    Duration NeutralCastAttemptCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::NeutralCastAttemptCooldown, lvl); }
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
static_assert(sizeof(EnragedWildkinHurricane) == sizeof(CVectorTargetAbility) && __is_trivially_copyable(EnragedWildkinHurricane), "EnragedWildkinHurricane must stay a CVectorTargetAbility-sized trivially copyable wrapper");
class EnragedWildkinTornado : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::EnragedWildkinTornado;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    Handle Tornado() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTornado); } // m_hTornado
    Handle NeutralTarget() const noexcept { return ReadField<Handle>(schema::FieldId::m_hNeutralTarget); } // m_hNeutralTarget
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration LingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    float TornadoBaseMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TornadoBaseMovespeed, lvl); }
    float NeutralChanceToCast(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NeutralChanceToCast, lvl); }
    Duration NeutralCastAttemptCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::NeutralCastAttemptCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EnragedWildkinTornado) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(EnragedWildkinTornado), "EnragedWildkinTornado must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");
class EnragedWildkinToughnessAura : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::EnragedWildkinToughnessAura;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(EnragedWildkinToughnessAura) == sizeof(CAbilityBase) && __is_trivially_copyable(EnragedWildkinToughnessAura), "EnragedWildkinToughnessAura must stay a CAbilityBase-sized trivially copyable wrapper");

} // namespace dota::abilities
