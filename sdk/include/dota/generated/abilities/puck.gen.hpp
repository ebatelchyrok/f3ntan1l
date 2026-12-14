#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'puck' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class PuckDreamCoil : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::PuckDreamCoil;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Handle Thinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker); } // m_hThinker
    float Value(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Value, lvl); }
    Distance CoilBreakRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CoilBreakRadius, lvl); }
    Damage CoilInitialDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CoilInitialDamage, lvl); }
    Duration CoilDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CoilDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration CoilStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CoilStunDuration, lvl); }
    Damage CoilBreakDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CoilBreakDamage, lvl); }
    Distance CoilRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CoilRadius, lvl); }
    float CoilRapidFireRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CoilRapidFireRate, lvl); }
    float CoilRapidFireZOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CoilRapidFireZOffset, lvl); }
    float AttackRatePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackRatePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CoilInitialDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CoilBreakRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CoilDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PuckDreamCoil) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(PuckDreamCoil), "PuckDreamCoil must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class PuckEtherealJaunt : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PuckEtherealJaunt;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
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
static_assert(sizeof(PuckEtherealJaunt) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PuckEtherealJaunt), "PuckEtherealJaunt must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PuckIllusoryOrb : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::PuckIllusoryOrb;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t Projectile() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iProjectile); } // m_iProjectile
    float TimeRemaining() const noexcept { return ReadField<float>(schema::FieldId::m_fTimeRemaining); } // m_fTimeRemaining
    float ElapsedTime() const noexcept { return ReadField<float>(schema::FieldId::m_fElapsedTime); } // m_fElapsedTime
    WorldPos VectorTargetEndpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vVectorTargetEndpoint); } // m_vVectorTargetEndpoint
    WorldPos CurveAcceleration() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vCurveAcceleration); } // m_vCurveAcceleration
    WorldPos StartPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPosition); } // m_vStartPosition
    bool IsAltCastState() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsAltCastState); } // m_bIsAltCastState
    int32_t CurvePathPreviewFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nCurvePathPreviewFXIndex); } // m_nCurvePathPreviewFXIndex
    int32_t CurvePathFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nCurvePathFXIndex); } // m_nCurvePathFXIndex
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance MaxDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxDistance, lvl); }
    float OrbSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OrbSpeed, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float OrbVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::OrbVision, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float WarningSoundTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarningSoundTime, lvl); }
    float CurveOrb(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurveOrb, lvl); }
    Duration CurveOrbDurationMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CurveOrbDurationMultiplier, lvl); }
    float CurveOrbMaxAcceleration(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurveOrbMaxAcceleration, lvl); }
    float CurveOrbPullbackBonusLaunchSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurveOrbPullbackBonusLaunchSpeed, lvl); }
    float CurveStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CurveStrength, lvl); }
    Distance VectorReticleDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VectorReticleDistance, lvl); }
    Distance VectorReticleRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VectorReticleRadius, lvl); }
    float IncreasePerSec(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IncreasePerSec, lvl); }
    float DamageOverTimePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageOverTimePct, lvl); }
    Duration DamageInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageInterval, lvl); }
    Duration MaxOrbDurationTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaxOrbDurationTooltip, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PuckIllusoryOrb) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(PuckIllusoryOrb), "PuckIllusoryOrb must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class PuckPhaseShift : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PuckPhaseShift;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance ShardAttackRangeBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardAttackRangeBonus, lvl); }
    Damage ShardBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ShardBonusDamage, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardBonusDamage, lvl); }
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
static_assert(sizeof(PuckPhaseShift) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PuckPhaseShift), "PuckPhaseShift must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PuckPuckish : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PuckPuckish;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float ManaAndHealthRestorePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaAndHealthRestorePct, lvl); }
    float DodgedSpellMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DodgedSpellMultiplier, lvl); }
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
static_assert(sizeof(PuckPuckish) == sizeof(CAbilityBase) && __is_trivially_copyable(PuckPuckish), "PuckPuckish must stay a CAbilityBase-sized trivially copyable wrapper");
class PuckWaningRift : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::PuckWaningRift;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration SilenceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDuration, lvl); }
    Distance MaxDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxDistance, lvl); }
    float PushPullEnabled(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PushPullEnabled, lvl); }
    Distance KnockDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockDistance, lvl); }
    Duration KnockDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockDuration, lvl); }
    Distance PullDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PullDistance, lvl); }
    Duration PullDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PullDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PuckWaningRift) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(PuckWaningRift), "PuckWaningRift must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
