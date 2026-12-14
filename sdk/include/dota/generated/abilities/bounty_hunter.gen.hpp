#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'bounty_hunter' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class BountyHunterBigGameHunter : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BountyHunterBigGameHunter;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    int32_t FirstPlayer() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iFirstPlayer); } // m_iFirstPlayer
    int32_t SecondPlayer() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iSecondPlayer); } // m_iSecondPlayer
    int32_t ThirdPlayer() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iThirdPlayer); } // m_iThirdPlayer
    float KillAssistGoldBonusPercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KillAssistGoldBonusPercent, lvl); }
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
static_assert(sizeof(BountyHunterBigGameHunter) == sizeof(CAbilityBase) && __is_trivially_copyable(BountyHunterBigGameHunter), "BountyHunterBigGameHunter must stay a CAbilityBase-sized trivially copyable wrapper");
class BountyHunterCutpurse : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::BountyHunterCutpurse;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float GoldSteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldSteal, lvl); }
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
static_assert(sizeof(BountyHunterCutpurse) == sizeof(CAbilityBase) && __is_trivially_copyable(BountyHunterCutpurse), "BountyHunterCutpurse must stay a CAbilityBase-sized trivially copyable wrapper");
class BountyHunterJinada : public CAutoCastAbility {
public:
    static constexpr AbilityId kId = AbilityId::BountyHunterJinada;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAutoCastAbility::CAutoCastAbility;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    float GoldSteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldSteal, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(BountyHunterJinada) == sizeof(CAutoCastAbility) && __is_trivially_copyable(BountyHunterJinada), "BountyHunterJinada must stay a CAutoCastAbility-sized trivially copyable wrapper");
class BountyHunterLookout : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::BountyHunterLookout;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float MaxLookouts(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxLookouts, lvl); }
    Duration LookoutFadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LookoutFadeTime, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BountyHunterLookout) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(BountyHunterLookout), "BountyHunterLookout must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class BountyHunterShurikenToss : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::BountyHunterShurikenToss;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle SourceAbility() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceAbility); } // m_hSourceAbility
    Handle SourceCaster() const noexcept { return ReadField<Handle>(schema::FieldId::m_hSourceCaster); } // m_hSourceCaster
    float Speed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Speed, lvl); }
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
    Distance BounceAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BounceAoe, lvl); }
    Duration SlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowDuration, lvl); }
    Duration ScepterCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ScepterCooldown, lvl); }
    Damage PassthroughDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::PassthroughDamage, lvl); }
    Distance PassthroughWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PassthroughWidth, lvl); }
    Distance CastRangeValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    [[deprecated("Use CastRangeValue()")]] Distance Special_CastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CastRange, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(BountyHunterShurikenToss) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(BountyHunterShurikenToss), "BountyHunterShurikenToss must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class BountyHunterTrack : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::BountyHunterTrack;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Handle Trap() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTrap); } // m_hTrap
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float TargetDamageAmp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TargetDamageAmp, lvl); }
    float BonusGoldRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusGoldRadius, lvl); }
    float BonusGoldSelf(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusGoldSelf, lvl); }
    float BonusGold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusGold, lvl); }
    float GoldSteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::GoldSteal, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TargetDamageAmp, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusGoldRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BountyHunterTrack) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(BountyHunterTrack), "BountyHunterTrack must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class BountyHunterWindWalk : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::BountyHunterWindWalk;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration FadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeTime, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration AbilityChargeRestoreTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityChargeRestoreTime, lvl); }
    Duration AllyFadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AllyFadeTime, lvl); }
    float DamageReductionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReductionPct, lvl); }
    float BonusMoveSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMoveSpeedPct, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(BountyHunterWindWalk) == sizeof(CNoTargetAbility) && __is_trivially_copyable(BountyHunterWindWalk), "BountyHunterWindWalk must stay a CNoTargetAbility-sized trivially copyable wrapper");
class BountyHunterWindWalkAlly : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::BountyHunterWindWalkAlly;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Duration FadeTime(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeTime, lvl); }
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
static_assert(sizeof(BountyHunterWindWalkAlly) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(BountyHunterWindWalkAlly), "BountyHunterWindWalkAlly must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
