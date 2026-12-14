#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'largo' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class LargoAmphibianRhapsody : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::LargoAmphibianRhapsody;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
    bool FirstSongPlayed() const noexcept { return ReadField<bool>(schema::FieldId::m_bFirstSongPlayed); } // m_bFirstSongPlayed
    float SongStartTime() const noexcept { return ReadField<float>(schema::FieldId::m_flSongStartTime); } // m_flSongStartTime
    int32_t BurstEffect() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nBurstEffect); } // m_nBurstEffect
    int32_t FailEffect() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFailEffect); } // m_nFailEffect
    int32_t InvalidOrders() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nInvalidOrders); } // m_nInvalidOrders
    int32_t SelectedUnitChanged() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nSelectedUnitChanged); } // m_nSelectedUnitChanged
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration RhythmInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RhythmInterval, lvl); }
    float RhythmGracePeriod(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RhythmGracePeriod, lvl); }
    float MaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStacks, lvl); }
    float ArmorPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorPerStack, lvl); }
    float SongCostReductionPerStackTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SongCostReductionPerStackTooltip, lvl); }
    Duration StackDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    float DoubleSong(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DoubleSong, lvl); }
    float ArmorAllyPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorAllyPct, lvl); }
    float StackDecrementOnExit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackDecrementOnExit, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StackDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LargoAmphibianRhapsody) == sizeof(CToggleAbility) && __is_trivially_copyable(LargoAmphibianRhapsody), "LargoAmphibianRhapsody must stay a CToggleAbility-sized trivially copyable wrapper");
class LargoCatchyLick : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::LargoCatchyLick;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance PullDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PullDistance, lvl); }
    Distance PullDistanceAlly(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::PullDistanceAlly, lvl); }
    Duration PullDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PullDuration, lvl); }
    float StrongDispel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrongDispel, lvl); }
    float DispelHpRegen(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DispelHpRegen, lvl); }
    Duration BuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShieldDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DispelHpRegen, lvl); }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::PullDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LargoCatchyLick) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(LargoCatchyLick), "LargoCatchyLick must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class LargoCroakOfGenius : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::LargoCroakOfGenius;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Damage DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float DamagePortionPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePortionPct, lvl); }
    Duration DamageDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageDuration, lvl); }
    float DamageHpPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageHpPct, lvl); }
    float ManaCostReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ManaCostReduction_2, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float DamageThreshold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageThreshold, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration DurationReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DurationReduction, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float AbilityCharges(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AbilityCharges, lvl); }
    Distance MaxDistance(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxDistance, lvl); }
    Distance DamageAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::DamageAoe, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LargoCroakOfGenius) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(LargoCroakOfGenius), "LargoCroakOfGenius must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class LargoEncore : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::LargoEncore;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BuffAmplification(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BuffAmplification, lvl); }
    float RepeatBuff(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RepeatBuff, lvl); }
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
static_assert(sizeof(LargoEncore) == sizeof(CAbilityBase) && __is_trivially_copyable(LargoEncore), "LargoEncore must stay a CAbilityBase-sized trivially copyable wrapper");
class LargoFrogstomp : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::LargoFrogstomp;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamagePerStomp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerStomp, lvl); }
    float TotalTicks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::TotalTicks, lvl); }
    float Slow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration StunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    Duration StompInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StompInterval, lvl); }
    Duration Delay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Delay, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerStomp, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::StunDuration, lvl); }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Slow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LargoFrogstomp) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(LargoFrogstomp), "LargoFrogstomp must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class LargoSongDoubleTime : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LargoSongDoubleTime;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float DoubleSong(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DoubleSong, lvl); }
    float SongCostReductionPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SongCostReductionPerStack, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    float MovespeedBonusBurst(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovespeedBonusBurst, lvl); }
    float SlowResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistance, lvl); }
    Duration MovementBurstDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MovementBurstDuration, lvl); }
    Duration SlowResistanceBurstDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SlowResistanceBurstDuration, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MovementBurstDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SlowResistance, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LargoSongDoubleTime) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LargoSongDoubleTime), "LargoSongDoubleTime must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LargoSongFightSong : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LargoSongFightSong;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float DoubleSong(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DoubleSong, lvl); }
    float SongCostReductionPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SongCostReductionPerStack, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage BurstDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BurstDamage, lvl); }
    float DamagePerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerStack, lvl); }
    Damage MagicDamageBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MagicDamageBonus, lvl); }
    float SpellAmpBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpellAmpBonus, lvl); }
    Duration BattleBurstDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BattleBurstDuration, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurstDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BattleBurstDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LargoSongFightSong) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LargoSongFightSong), "LargoSongFightSong must stay a CNoTargetAbility-sized trivially copyable wrapper");
class LargoSongGoodVibrations : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::LargoSongGoodVibrations;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float DoubleSong(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DoubleSong, lvl); }
    float SongCostReductionPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SongCostReductionPerStack, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Health HealBurst(int32_t lvl = -1) const noexcept { return ReadSpecial<Health>(SpecialKey::HealBurst, lvl); }
    Mana AbilityManaCost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManaCost, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HealBurst, lvl); }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(LargoSongGoodVibrations) == sizeof(CNoTargetAbility) && __is_trivially_copyable(LargoSongGoodVibrations), "LargoSongGoodVibrations must stay a CNoTargetAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
