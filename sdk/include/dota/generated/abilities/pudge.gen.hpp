#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'pudge' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class PudgeDismember : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::PudgeDismember;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle Victim() const noexcept { return ReadField<Handle>(schema::FieldId::m_hVictim); } // m_hVictim
    Damage DismemberDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::DismemberDamage, lvl); }
    float StrengthDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrengthDamage, lvl); }
    float Ticks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Ticks, lvl); }
    float PullUnitsPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PullUnitsPerSecond, lvl); }
    Distance PullDistanceLimit(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PullDistanceLimit, lvl); }
    float AnimationRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AnimationRate, lvl); }
    Duration AbilityChannelTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChannelTime, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float ShardRegenPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardRegenPct, lvl); }
    Duration OrderLockDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::OrderLockDuration, lvl); }
    Distance ShardCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardCastRange, lvl); }
    float GluttonyStrengthBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GluttonyStrengthBonus, lvl); }
    Duration GluttonStrengthStackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::GluttonStrengthStackDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DismemberDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardRegenPct, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::OrderLockDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PudgeDismember) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(PudgeDismember), "PudgeDismember must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class PudgeEject : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PudgeEject;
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
static_assert(sizeof(PudgeEject) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PudgeEject), "PudgeEject must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PudgeFleshHeap : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::PudgeFleshHeap;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float DamageBlock(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBlock, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageBlock, lvl); }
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
static_assert(sizeof(PudgeFleshHeap) == sizeof(CNoTargetAbility) && __is_trivially_copyable(PudgeFleshHeap), "PudgeFleshHeap must stay a CNoTargetAbility-sized trivially copyable wrapper");
class PudgeInnateGraftFlesh : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::PudgeInnateGraftFlesh;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float FleshHeapStrengthBuffAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FleshHeapStrengthBuffAmount, lvl); }
    Distance FleshHeapRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::FleshHeapRange, lvl); }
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
static_assert(sizeof(PudgeInnateGraftFlesh) == sizeof(CAbilityBase) && __is_trivially_copyable(PudgeInnateGraftFlesh), "PudgeInnateGraftFlesh must stay a CAbilityBase-sized trivially copyable wrapper");
class PudgeMeatHook : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::PudgeMeatHook;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    WorldPos Endpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndpoint); } // m_vEndpoint
    int32_t ConsecutiveHits() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nConsecutiveHits); } // m_nConsecutiveHits
    bool IsVectorTargeted() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsVectorTargeted); } // m_bIsVectorTargeted
    WorldPos TurnLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTurnLocation); } // m_vTurnLocation
    WorldPos DirectionAfterTurn() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vDirectionAfterTurn); } // m_vDirectionAfterTurn
    bool HasTurned() const noexcept { return ReadField<bool>(schema::FieldId::m_bHasTurned); } // m_bHasTurned
    float DistanceAfterTurn() const noexcept { return ReadField<float>(schema::FieldId::m_flDistanceAfterTurn); } // m_flDistanceAfterTurn
    WorldPos FinalPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vFinalPosition); } // m_vFinalPosition
    float TimeRemaining() const noexcept { return ReadField<float>(schema::FieldId::m_fTimeRemaining); } // m_fTimeRemaining
    float FacingTarget() const noexcept { return ReadField<float>(schema::FieldId::m_flFacingTarget); } // m_flFacingTarget
    WorldPos ProjectileLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vProjectileLocation); } // m_vProjectileLocation
    bool Retracting() const noexcept { return ReadField<bool>(schema::FieldId::m_bRetracting); } // m_bRetracting
    bool DiedInHook() const noexcept { return ReadField<bool>(schema::FieldId::m_bDiedInHook); } // m_bDiedInHook
    Handle Victim() const noexcept { return ReadField<Handle>(schema::FieldId::m_hVictim); } // m_hVictim
    WorldPos TargetPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vTargetPosition); } // m_vTargetPosition
    WorldPos CasterPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vCasterPosition); } // m_vCasterPosition
    bool ChainDetached() const noexcept { return ReadField<bool>(schema::FieldId::m_bChainDetached); } // m_bChainDetached
    bool ForceSetToPudgePosition() const noexcept { return ReadField<bool>(schema::FieldId::m_bForceSetToPudgePosition); } // m_bForceSetToPudgePosition
    int32_t HookProjectile() const noexcept { return ReadField<int32_t>(schema::FieldId::m_hHookProjectile); } // m_hHookProjectile
    int32_t Field_NManaCost() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nManaCost); } // m_nManaCost
    Handle SourceCaster() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceCaster); } // m_hSourceCaster
    int32_t NextConsecutiveHitCount() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nNextConsecutiveHitCount); } // m_nNextConsecutiveHitCount
    int32_t ChainParticle() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iChainParticle); } // m_iChainParticle
    int32_t SecondaryChainParticle() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iSecondaryChainParticle); } // m_iSecondaryChainParticle
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance HookWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HookWidth, lvl); }
    float HookSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HookSpeed, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    Duration RevealDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RevealDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance VectorTargetDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VectorTargetDistance, lvl); }
    float DistanceToDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DistanceToDamage, lvl); }
    Damage MinDistanceDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MinDistanceDamage, lvl); }
    Duration CooldownReductionPctAlliedHook(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReductionPctAlliedHook, lvl); }
    Duration SelfStunDurationPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SelfStunDurationPercent, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PudgeMeatHook) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(PudgeMeatHook), "PudgeMeatHook must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class PudgeRot : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::PudgeRot;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
    float LastRotTime() const noexcept { return ReadField<float>(schema::FieldId::m_flLastRotTime); } // m_flLastRotTime
    Distance RotRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RotRadius, lvl); }
    float RotTick(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RotTick, lvl); }
    float RotSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RotSlow, lvl); }
    Damage RotDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::RotDamage, lvl); }
    float ScepterRotRegenReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterRotRegenReductionPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RotDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterRotRegenReductionPct, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RotRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RotSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(PudgeRot) == sizeof(CToggleAbility) && __is_trivially_copyable(PudgeRot), "PudgeRot must stay a CToggleAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
