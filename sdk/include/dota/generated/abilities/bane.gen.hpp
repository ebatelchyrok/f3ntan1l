#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'bane' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class BaneBrainSap : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::BaneBrainSap;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage BrainSapDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BrainSapDamage, lvl); }
    Distance ShardRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardRadius, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float ShardSecondaryTargetHealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardSecondaryTargetHealPct, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BrainSapDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardSecondaryTargetHealPct, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BaneBrainSap) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(BaneBrainSap), "BaneBrainSap must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class BaneEnfeeble : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::BaneEnfeeble;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float DamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReduction, lvl); }
    float HealReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealReduction, lvl); }
    float CastReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastReduction, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage EnfeebleTickDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::EnfeebleTickDamage, lvl); }
    float EnfeebleHealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnfeebleHealPct, lvl); }
    float DamageTickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageTickRate, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealReduction, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BaneEnfeeble) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(BaneEnfeeble), "BaneEnfeeble must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class BaneFiendsGrip : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::BaneFiendsGrip;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle GripTarget() const noexcept { return ReadField<Handle>(schema::FieldId::m_hGripTarget); } // m_hGripTarget
    Damage FiendGripDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FiendGripDamage, lvl); }
    Duration FiendGripTickInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FiendGripTickInterval, lvl); }
    Mana FiendGripManaDrain(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::FiendGripManaDrain, lvl); }
    Duration AbilityChannelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChannelTime, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float IllusionCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionCount, lvl); }
    float ScepterIncomingIllusionDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterIncomingIllusionDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FiendGripDamage, lvl); }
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
static_assert(sizeof(BaneFiendsGrip) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(BaneFiendsGrip), "BaneFiendsGrip must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class BaneIchorOfNyctasha : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BaneIchorOfNyctasha;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float DamageTickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageTickRate, lvl); }
    float DamagePerTerror(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerTerror, lvl); }
    float MaxTerrors(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxTerrors, lvl); }
    float StatusResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResistance, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerTerror, lvl); }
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
static_assert(sizeof(BaneIchorOfNyctasha) == sizeof(CAbilityBase) && __is_trivially_copyable(BaneIchorOfNyctasha), "BaneIchorOfNyctasha must stay a CAbilityBase-sized trivially copyable wrapper");
class BaneNightmare : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::BaneNightmare;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    WorldPos Endpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndpoint); } // m_vEndpoint
    WorldPos WalkDir() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vWalkDir); } // m_vWalkDir
    bool IsAltCastState() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsAltCastState); } // m_bIsAltCastState
    int32_t NightmareSwapCount() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nNightmareSwapCount); } // m_nNightmareSwapCount
    float NightmareInvulnTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::NightmareInvulnTime, lvl); }
    float AnimationRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AnimationRate, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    Distance VectorRenderRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VectorRenderRadius, lvl); }
    float WalkSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WalkSpeed, lvl); }
    float TurnRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TurnRate, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VectorRenderRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BaneNightmare) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(BaneNightmare), "BaneNightmare must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class BaneNightmareEnd : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::BaneNightmareEnd;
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
static_assert(sizeof(BaneNightmareEnd) == sizeof(CToggleAbility) && __is_trivially_copyable(BaneNightmareEnd), "BaneNightmareEnd must stay a CToggleAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
