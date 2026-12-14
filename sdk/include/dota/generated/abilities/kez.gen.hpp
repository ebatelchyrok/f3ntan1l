#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'kez' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class KezEchoSlash : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::KezEchoSlash;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    WorldPos InitialDirection() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vInitialDirection); } // m_vInitialDirection
    WorldPos StartPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPos); } // m_vStartPos
    int32_t StrikesLeft() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nStrikesLeft); } // m_nStrikesLeft
    float NextStrikeTime() const noexcept { return ReadField<float>(schema::FieldId::m_NextStrikeTime); } // m_NextStrikeTime
    bool BackwardStrikes() const noexcept { return ReadField<bool>(schema::FieldId::m_bBackwardStrikes); } // m_bBackwardStrikes
    bool BackwardStrikePending() const noexcept { return ReadField<bool>(schema::FieldId::m_bBackwardStrikePending); } // m_bBackwardStrikePending
    bool StrikingBackward() const noexcept { return ReadField<bool>(schema::FieldId::m_bStrikingBackward); } // m_bStrikingBackward
    bool StrikePairHitAnyTarget() const noexcept { return ReadField<bool>(schema::FieldId::m_bStrikePairHitAnyTarget); } // m_bStrikePairHitAnyTarget
    float NextBackwardStrikeTime() const noexcept { return ReadField<float>(schema::FieldId::m_NextBackwardStrikeTime); } // m_NextBackwardStrikeTime
    bool Flutter() const noexcept { return ReadField<bool>(schema::FieldId::m_bFlutter); } // m_bFlutter
    int32_t FXCast() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXCast); } // m_nFXCast
    Distance TravelDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::TravelDistance, lvl); }
    Distance KatanaRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KatanaRadius, lvl); }
    Distance KatanaDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KatanaDistance, lvl); }
    Damage EchoHeroDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::EchoHeroDamage, lvl); }
    Damage KatanaEchoDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::KatanaEchoDamage, lvl); }
    Damage EchoBaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::EchoBaseDamage, lvl); }
    float KatanaStrikes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KatanaStrikes, lvl); }
    Duration StrikeInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StrikeInterval, lvl); }
    float TagSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TagSlow, lvl); }
    Duration TagSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TagSlowDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EchoHeroDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KatanaRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TagSlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TagSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KezEchoSlash) == sizeof(CNoTargetAbility) && __is_trivially_copyable(KezEchoSlash), "KezEchoSlash must stay a CNoTargetAbility-sized trivially copyable wrapper");
class KezFalconRush : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::KezFalconRush;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Distance RushRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RushRange, lvl); }
    float RushSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RushSpeed, lvl); }
    Damage BaseEchoDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseEchoDamage, lvl); }
    float SlowResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResist, lvl); }
    Distance BreakRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BreakRange, lvl); }
    float BonusAttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusAttackSpeed, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseEchoDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResist, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KezFalconRush) == sizeof(CNoTargetAbility) && __is_trivially_copyable(KezFalconRush), "KezFalconRush must stay a CNoTargetAbility-sized trivially copyable wrapper");
class KezGrapplingClaw : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::KezGrapplingClaw;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle Target() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTarget); } // m_hTarget
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance LandDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::LandDistance, lvl); }
    Distance ProjectileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ProjectileSpeed, lvl); }
    float GrappleSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GrappleSpeed, lvl); }
    Distance MaxDistanceBreak(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxDistanceBreak, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float KatanaMsSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KatanaMsSlowPct, lvl); }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KatanaMsSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KezGrapplingClaw) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(KezGrapplingClaw), "KezGrapplingClaw must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class KezKazuraiKatana : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::KezKazuraiKatana;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration KatanaBleedDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KatanaBleedDuration, lvl); }
    float KatanaBleedAttackDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KatanaBleedAttackDamagePct, lvl); }
    Duration ImpaleDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ImpaleDuration, lvl); }
    float BleedAsRupturePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BleedAsRupturePct, lvl); }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealPct, lvl); }
    float CreepLifestealReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepLifestealReductionPct, lvl); }
    float MaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStacks, lvl); }
    float BackstabAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BackstabAngle, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KatanaBleedAttackDamagePct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::KatanaBleedDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KezKazuraiKatana) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(KezKazuraiKatana), "KezKazuraiKatana must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class KezRaptorDance : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::KezRaptorDance;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    int32_t StrikesLeft() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nStrikesLeft); } // m_nStrikesLeft
    bool ChannelFinished() const noexcept { return ReadField<bool>(schema::FieldId::m_bChannelFinished); } // m_bChannelFinished
    bool HitAnyTarget() const noexcept { return ReadField<bool>(schema::FieldId::m_bHitAnyTarget); } // m_bHitAnyTarget
    float NextStrikeTime() const noexcept { return ReadField<float>(schema::FieldId::m_NextStrikeTime); } // m_NextStrikeTime
    int32_t ChannelParticle() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nChannelParticle); } // m_nChannelParticle
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage BaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BaseDamage, lvl); }
    float MaxHealthDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealthDamagePct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration StrikeInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StrikeInterval, lvl); }
    float Strikes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Strikes, lvl); }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealPct, lvl); }
    float IllusionLifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IllusionLifestealPct, lvl); }
    float LifestealFromCreeps(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::LifestealFromCreeps, lvl); }
    float InvulnPeriod(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InvulnPeriod, lvl); }
    float MagicResist(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicResist, lvl); }
    float HardDispel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HardDispel, lvl); }
    float BasicDispel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BasicDispel, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseDamage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxHealthDamagePct, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KezRaptorDance) == sizeof(CNoTargetAbility) && __is_trivially_copyable(KezRaptorDance), "KezRaptorDance must stay a CNoTargetAbility-sized trivially copyable wrapper");
class KezRavensVeil : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::KezRavensVeil;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float BlastSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlastSpeed, lvl); }
    Distance BlastRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlastRadius, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration BlindDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlindDuration, lvl); }
    float BonusMs(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMs, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BasicDispel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BasicDispel, lvl); }
    Duration FadeDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeDelay, lvl); }
    float ApplyParryBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ApplyParryBonus, lvl); }
    float MarkOnlyHeroes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MarkOnlyHeroes, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BlastRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KezRavensVeil) == sizeof(CNoTargetAbility) && __is_trivially_copyable(KezRavensVeil), "KezRavensVeil must stay a CNoTargetAbility-sized trivially copyable wrapper");
class KezShadowhawkPassive : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::KezShadowhawkPassive;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration InvisBonusDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InvisBonusDuration, lvl); }
    float InvisBonusCrit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InvisBonusCrit, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::InvisBonusDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KezShadowhawkPassive) == sizeof(CAbilityBase) && __is_trivially_copyable(KezShadowhawkPassive), "KezShadowhawkPassive must stay a CAbilityBase-sized trivially copyable wrapper");
class KezShodoSai : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::KezShodoSai;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    float SaiProcVulnChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SaiProcVulnChance, lvl); }
    float BaseCritPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseCritPct, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration VulnDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VulnDuration, lvl); }
    float ForwardAngle(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ForwardAngle, lvl); }
    float SpeedPenalty(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpeedPenalty, lvl); }
    Duration ParryDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ParryDuration, lvl); }
    float ParryBonusCrit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ParryBonusCrit, lvl); }
    Duration ParryBonusStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ParryBonusStunDuration, lvl); }
    Duration ParryStunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ParryStunDuration, lvl); }
    float ParryOnlyHeroes(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ParryOnlyHeroes, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KezShodoSai) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(KezShodoSai), "KezShodoSai must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class KezShodoSaiParryCancel : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::KezShodoSaiParryCancel;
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
static_assert(sizeof(KezShodoSaiParryCancel) == sizeof(CNoTargetAbility) && __is_trivially_copyable(KezShodoSaiParryCancel), "KezShodoSaiParryCancel must stay a CNoTargetAbility-sized trivially copyable wrapper");
class KezSwitchWeapons : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::KezSwitchWeapons;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    bool Sai() const noexcept { return ReadField<bool>(schema::FieldId::m_bSai); } // m_bSai
    float KatanaBaseMs(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KatanaBaseMs, lvl); }
    Distance KatanaAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::KatanaAttackRange, lvl); }
    float KatanaBaseAttackTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KatanaBaseAttackTime, lvl); }
    float KatanaAgilityBonusBaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KatanaAgilityBonusBaseDamage, lvl); }
    Damage KatanaSwapBonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::KatanaSwapBonusDamage, lvl); }
    float SaiBaseMs(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SaiBaseMs, lvl); }
    Distance SaiAttackRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SaiAttackRange, lvl); }
    float SaiBaseAttackTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SaiBaseAttackTime, lvl); }
    float SaiSwapBonusMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SaiSwapBonusMovementSpeed, lvl); }
    Duration SaiSwapDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SaiSwapDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration ScepterCooldownTimer(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterCooldownTimer, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KatanaAgilityBonusBaseDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SaiSwapDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(KezSwitchWeapons) == sizeof(CNoTargetAbility) && __is_trivially_copyable(KezSwitchWeapons), "KezSwitchWeapons must stay a CNoTargetAbility-sized trivially copyable wrapper");
class KezTalonToss : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::KezTalonToss;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Duration SilenceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SilenceDuration, lvl); }
    float AttackFactor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackFactor, lvl); }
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
static_assert(sizeof(KezTalonToss) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(KezTalonToss), "KezTalonToss must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
