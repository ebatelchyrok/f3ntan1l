#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'windrunner' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class WindrunnerEasyBreezy : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::WindrunnerEasyBreezy;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float MinMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinMovespeed_2, lvl); }
    float MaxMovespeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxMovespeed_2, lvl); }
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
static_assert(sizeof(WindrunnerEasyBreezy) == sizeof(CAbilityBase) && __is_trivially_copyable(WindrunnerEasyBreezy), "WindrunnerEasyBreezy must stay a CAbilityBase-sized trivially copyable wrapper");
class WindrunnerFocusfire : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::WindrunnerFocusfire;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    bool IsUnfocused(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::IsUnfocused, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration AbilityDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float AttacksPerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttacksPerSecond, lvl); }
    float FocusfireDamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FocusfireDamageReduction, lvl); }
    float FocusfireFireOnTheMove(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FocusfireFireOnTheMove, lvl); }
    float FocusfireAttackEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FocusfireAttackEffectiveness, lvl); }
    float ProcessProcs(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcessProcs, lvl); }
    Duration DurationIncreasePerKill(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationIncreasePerKill, lvl); }
    Duration CooldownReductionPerKill(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CooldownReductionPerKill, lvl); }
    Distance BonusRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusRange, lvl); }
    Duration UnfocusedCancelInitialCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::UnfocusedCancelInitialCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WindrunnerFocusfire) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(WindrunnerFocusfire), "WindrunnerFocusfire must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class WindrunnerFocusfireCancel : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::WindrunnerFocusfireCancel;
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
static_assert(sizeof(WindrunnerFocusfireCancel) == sizeof(CToggleAbility) && __is_trivially_copyable(WindrunnerFocusfireCancel), "WindrunnerFocusfireCancel must stay a CToggleAbility-sized trivially copyable wrapper");
class WindrunnerGaleForce : public CVectorTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::WindrunnerGaleForce;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CVectorTargetAbility::CVectorTargetAbility;
    WorldPos Endpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndpoint); } // m_vEndpoint
    WorldPos FlowPosition() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vFlowPosition); } // m_vFlowPosition
    Handle Thinker() const noexcept { return ReadField<Handle>(schema::FieldId::m_hThinker); } // m_hThinker
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float WindStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WindStrength, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WindrunnerGaleForce) == sizeof(CVectorTargetAbility) && __is_trivially_copyable(WindrunnerGaleForce), "WindrunnerGaleForce must stay a CVectorTargetAbility-sized trivially copyable wrapper");
class WindrunnerPowershot : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::WindrunnerPowershot;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    float StartTime() const noexcept { return ReadField<float>(schema::FieldId::m_fStartTime); } // m_fStartTime
    float Power() const noexcept { return ReadField<float>(schema::FieldId::m_fPower); } // m_fPower
    int32_t Projectile() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iProjectile); } // m_iProjectile
    bool AwardedKillEater() const noexcept { return ReadField<bool>(schema::FieldId::m_bAwardedKillEater); } // m_bAwardedKillEater
    int32_t HeroesHit() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nHeroesHit); } // m_nHeroesHit
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance ArrowWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ArrowWidth, lvl); }
    Damage PowershotDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::PowershotDamage, lvl); }
    float ArrowSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArrowSpeed, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    float DamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReduction, lvl); }
    Distance ArrowRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ArrowRange, lvl); }
    Distance TreeWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TreeWidth, lvl); }
    Distance VisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionRadius, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    float MinExecuteThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MinExecuteThreshold, lvl); }
    float MaxExecuteThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxExecuteThreshold, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PowershotDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WindrunnerPowershot) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(WindrunnerPowershot), "WindrunnerPowershot must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class WindrunnerShackleshot : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::WindrunnerShackleshot;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    WorldPos ArrowAvgPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vArrowAvgPos); } // m_vArrowAvgPos
    WorldPos ArrowStartPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vArrowStartPos); } // m_vArrowStartPos
    WorldPos ArrowStartPos2() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vArrowStartPos2); } // m_vArrowStartPos2
    WorldPos ArrowStartPos3() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vArrowStartPos3); } // m_vArrowStartPos3
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    float ShackleAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShackleAngle, lvl); }
    Distance ShackleDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShackleDistance, lvl); }
    float ArrowSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArrowSpeed, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration FailStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FailStunDuration, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float ShackleCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ShackleCount, lvl); }
    float BonusDamagePerHero(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePerHero, lvl); }
    float BonusDamagePerOtherPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePerOtherPct, lvl); }
    Duration DamageBuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageBuffDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamagePerHero, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FailStunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WindrunnerShackleshot) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(WindrunnerShackleshot), "WindrunnerShackleshot must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class WindrunnerWindrun : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::WindrunnerWindrun;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float MovespeedBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonusPct_2, lvl); }
    float EvasionPctTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EvasionPctTooltip, lvl); }
    float CannotBeDispelled(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CannotBeDispelled, lvl); }
    Duration AbilityDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(WindrunnerWindrun) == sizeof(CNoTargetAbility) && __is_trivially_copyable(WindrunnerWindrun), "WindrunnerWindrun must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
