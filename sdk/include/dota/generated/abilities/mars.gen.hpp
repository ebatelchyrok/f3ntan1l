#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'mars' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class MarsArenaOfBlood : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MarsArenaOfBlood;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Distance Width(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Width, lvl); }
    Damage SpearDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SpearDamage, lvl); }
    float FormationTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FormationTime, lvl); }
    Distance SpearDistanceFromWall(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SpearDistanceFromWall, lvl); }
    Duration SpearAttackInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpearAttackInterval, lvl); }
    float WarriorCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WarriorCount, lvl); }
    float FirstWarriorAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FirstWarriorAngle, lvl); }
    Distance WarriorFadeMinDist(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::WarriorFadeMinDist, lvl); }
    Distance WarriorFadeMaxDist(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::WarriorFadeMaxDist, lvl); }
    float CastAroundSelfAndLeash(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CastAroundSelfAndLeash, lvl); }
    float ObscureVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ObscureVision, lvl); }
    Duration ArenaKillBuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ArenaKillBuffDuration, lvl); }
    float ArenaKillBuffDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArenaKillBuffDamagePct, lvl); }
    float ArenaKillBuffHealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArenaKillBuffHealPct, lvl); }
    float AlliedReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AlliedReductionPct, lvl); }
    float HealthRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegen, lvl); }
    float PiercesDebuffImmunity(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PiercesDebuffImmunity, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpearDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArenaKillBuffHealPct, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MarsArenaOfBlood) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MarsArenaOfBlood), "MarsArenaOfBlood must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class MarsBulwark : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MarsBulwark;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    float NextAttack() const noexcept { return ReadField<float>(schema::FieldId::m_flNextAttack); } // m_flNextAttack
    float LastActive() const noexcept { return ReadField<float>(schema::FieldId::m_flLastActive); } // m_flLastActive
    float PhysicalDamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PhysicalDamageReduction, lvl); }
    float ForwardAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ForwardAngle, lvl); }
    float PhysicalDamageReductionSide(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PhysicalDamageReductionSide, lvl); }
    float SideAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SideAngle, lvl); }
    float RedirectChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RedirectChance, lvl); }
    Distance RedirectRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RedirectRange, lvl); }
    float RedirectSpeedPenatly(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RedirectSpeedPenatly, lvl); }
    Distance RedirectCloseRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RedirectCloseRange, lvl); }
    Distance AttackRedirectionGraceDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AttackRedirectionGraceDistance, lvl); }
    float SoldierCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoldierCount, lvl); }
    float SoldierOffset(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SoldierOffset, lvl); }
    float ScepterMovementSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterMovementSlowPct, lvl); }
    Duration ScepterMovementSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterMovementSlowDuration, lvl); }
    Damage ScepterBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::ScepterBonusDamage, lvl); }
    Duration StationaryAttackDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StationaryAttackDelay, lvl); }
    Distance KnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistance, lvl); }
    Distance SoldierAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SoldierAttackRange, lvl); }
    float ForcedMovementImmunity(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ForcedMovementImmunity, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterBonusDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterMovementSlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterMovementSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MarsBulwark) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MarsBulwark), "MarsBulwark must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class MarsDauntless : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::MarsDauntless;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float HealthRegenPerEnemy(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegenPerEnemy, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealthRegenPerEnemy, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MarsDauntless) == sizeof(CAbilityBase) && __is_trivially_copyable(MarsDauntless), "MarsDauntless must stay a CAbilityBase-sized trivially copyable wrapper");
class MarsGodsRebuke : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MarsGodsRebuke;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    bool HadBulwarkEnabled() const noexcept { return ReadField<bool>(schema::FieldId::m_bHadBulwarkEnabled); } // m_bHadBulwarkEnabled
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float CritMult(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CritMult, lvl); }
    Damage BonusDamageVsHeroes(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamageVsHeroes, lvl); }
    float Angle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Angle, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Distance KnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistance, lvl); }
    float KnockbackSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KnockbackSlow, lvl); }
    Duration KnockbackSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackSlowDuration, lvl); }
    Duration ActivityDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActivityDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamageVsHeroes, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KnockbackSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(MarsGodsRebuke) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MarsGodsRebuke), "MarsGodsRebuke must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class MarsSpear : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::MarsSpear;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t TargetsImpaled() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTargetsImpaled); } // m_nTargetsImpaled
    int32_t MaxImpaleTargets() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nMaxImpaleTargets); } // m_nMaxImpaleTargets
    bool HadBulwarkEnabled() const noexcept { return ReadField<bool>(schema::FieldId::m_bHadBulwarkEnabled); } // m_bHadBulwarkEnabled
    WorldPos LastTrailThinkerLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vLastTrailThinkerLocation); } // m_vLastTrailThinkerLocation
    Distance SpearRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SpearRange, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float SpearSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpearSpeed, lvl); }
    Distance SpearWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SpearWidth, lvl); }
    float SpearVision(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpearVision, lvl); }
    float MaxImpaleTargetsValue(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxImpaleTargets, lvl); }
    [[deprecated("Use MaxImpaleTargetsValue()")]] float Special_MaxImpaleTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxImpaleTargets, lvl); }
    Duration ActivityDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActivityDuration, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration KnockbackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KnockbackDuration, lvl); }
    Distance KnockbackDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KnockbackDistance, lvl); }
    Duration ShardTrailDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardTrailDuration, lvl); }
    Distance ShardTrailRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardTrailRadius, lvl); }
    float ShardDps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardDps, lvl); }
    float ShardMoveSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardMoveSlowPct, lvl); }
    Duration ShardDebuffLingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardDebuffLingerDuration, lvl); }
    Duration ShardInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardInterval, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardTrailRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ActivityDuration, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShardMoveSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::MaxImpaleTargets, lvl); }
};
static_assert(sizeof(MarsSpear) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(MarsSpear), "MarsSpear must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
