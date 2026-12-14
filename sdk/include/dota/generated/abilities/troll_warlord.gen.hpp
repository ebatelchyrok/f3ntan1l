#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'troll_warlord' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class TrollWarlordBattleTrance : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TrollWarlordBattleTrance;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Duration TranceDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TranceDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float Lifesteal(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Lifesteal, lvl); }
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    float AttackSpeedSharePercent(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeedSharePercent, lvl); }
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    float StatusResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResistance, lvl); }
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    float StackLimitTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackLimitTooltip, lvl); }
    float IgnoreAttackSpeedLimit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::IgnoreAttackSpeedLimit, lvl); }
    float StrongDispel(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrongDispel, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::TranceDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Lifesteal, lvl); }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TrollWarlordBattleTrance) == sizeof(CAbilityBase) && __is_trivially_copyable(TrollWarlordBattleTrance), "TrollWarlordBattleTrance must stay a CAbilityBase-sized trivially copyable wrapper");
class TrollWarlordBerserkersRage : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TrollWarlordBerserkersRage;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusMoveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusMoveSpeed, lvl); }
    float BonusArmor(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusArmor, lvl); }
    Distance BonusRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusRange, lvl); }
    float BaseAttackTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseAttackTime, lvl); }
    float EnsnareChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EnsnareChance, lvl); }
    Duration EnsnareDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EnsnareDuration, lvl); }
    float MaimChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaimChance, lvl); }
    Duration MaimDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MaimDuration, lvl); }
    float MaimSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaimSlow, lvl); }
    float MaimAttackSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaimAttackSlow, lvl); }
    Damage MaimDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MaimDamage, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaimDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::EnsnareDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaimSlow, lvl); }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TrollWarlordBerserkersRage) == sizeof(CAbilityBase) && __is_trivially_copyable(TrollWarlordBerserkersRage), "TrollWarlordBerserkersRage must stay a CAbilityBase-sized trivially copyable wrapper");
class TrollWarlordFervor : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TrollWarlordFervor;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    float MaxStacks(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxStacks, lvl); }
    float StackLimitDuringBattleTrance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StackLimitDuringBattleTrance, lvl); }
    float ExtraAttackChancePerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ExtraAttackChancePerStack, lvl); }
    float BaseChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseChance, lvl); }
    float ArmorPerStack(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorPerStack, lvl); }
    Distance RangeBuffer(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RangeBuffer, lvl); }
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
static_assert(sizeof(TrollWarlordFervor) == sizeof(CAbilityBase) && __is_trivially_copyable(TrollWarlordFervor), "TrollWarlordFervor must stay a CAbilityBase-sized trivially copyable wrapper");
class TrollWarlordInnateMasterful : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TrollWarlordInnateMasterful;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    float BonusRangePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusRangePct, lvl); }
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
static_assert(sizeof(TrollWarlordInnateMasterful) == sizeof(CAbilityBase) && __is_trivially_copyable(TrollWarlordInnateMasterful), "TrollWarlordInnateMasterful must stay a CAbilityBase-sized trivially copyable wrapper");
class TrollWarlordInnateUnflinching : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::TrollWarlordInnateUnflinching;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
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
static_assert(sizeof(TrollWarlordInnateUnflinching) == sizeof(CAbilityBase) && __is_trivially_copyable(TrollWarlordInnateUnflinching), "TrollWarlordInnateUnflinching must stay a CAbilityBase-sized trivially copyable wrapper");
class TrollWarlordRampage : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TrollWarlordRampage;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    float AttackSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackSpeed, lvl); }
    float StatusResistance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StatusResistance, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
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
static_assert(sizeof(TrollWarlordRampage) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TrollWarlordRampage), "TrollWarlordRampage must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TrollWarlordScepter : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::TrollWarlordScepter;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    Distance Range(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Range, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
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
static_assert(sizeof(TrollWarlordScepter) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(TrollWarlordScepter), "TrollWarlordScepter must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class TrollWarlordSwitchStance : public CToggleAbility {
public:
    static constexpr AbilityId kId = AbilityId::TrollWarlordSwitchStance;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CToggleAbility::CToggleAbility;
    Distance BonusRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BonusRange, lvl); }
    float BaseAttackTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BaseAttackTime, lvl); }
    Duration ArmorPerInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ArmorPerInterval, lvl); }
    Duration AttackSpeedInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AttackSpeedInterval, lvl); }
    float ArmorBonusTooltip(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorBonusTooltip, lvl); }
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
static_assert(sizeof(TrollWarlordSwitchStance) == sizeof(CToggleAbility) && __is_trivially_copyable(TrollWarlordSwitchStance), "TrollWarlordSwitchStance must stay a CToggleAbility-sized trivially copyable wrapper");
class TrollWarlordWhirlingAxesMelee : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::TrollWarlordWhirlingAxesMelee;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    int32_t AxeIdx() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nAxeIdx); } // m_nAxeIdx
    float PiercesMagicImmunity(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PiercesMagicImmunity, lvl); }
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance MaxRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::MaxRange, lvl); }
    float AxeMovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AxeMovementSpeed, lvl); }
    Distance HitRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HitRadius, lvl); }
    Duration BlindDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlindDuration, lvl); }
    float BlindPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlindPct, lvl); }
    Duration WhirlDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WhirlDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManacost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManacost_2, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::HitRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlindDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TrollWarlordWhirlingAxesMelee) == sizeof(CNoTargetAbility) && __is_trivially_copyable(TrollWarlordWhirlingAxesMelee), "TrollWarlordWhirlingAxesMelee must stay a CNoTargetAbility-sized trivially copyable wrapper");
class TrollWarlordWhirlingAxesRanged : public CTargetedPointOrUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::TrollWarlordWhirlingAxesRanged;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;
    WorldPos StartPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vStartPos); } // m_vStartPos
    int32_t ArrowProjectile() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iArrowProjectile); } // m_iArrowProjectile
    float PiercesMagicImmunity(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::PiercesMagicImmunity, lvl); }
    Distance AxeRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AxeRange, lvl); }
    float AxeSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AxeSpeed, lvl); }
    Distance AxeWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AxeWidth, lvl); }
    Damage AxeDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AxeDamage, lvl); }
    Duration AxeSlowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AxeSlowDuration, lvl); }
    float MovementSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MovementSpeed, lvl); }
    float AxeSpread(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AxeSpread, lvl); }
    float AxeCount(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AxeCount, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Mana AbilityManacost(int32_t lvl = -1) const noexcept { return ReadSpecial<Mana>(SpecialKey::AbilityManacost_2, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AxeDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AxeSlowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(TrollWarlordWhirlingAxesRanged) == sizeof(CTargetedPointOrUnitAbility) && __is_trivially_copyable(TrollWarlordWhirlingAxesRanged), "TrollWarlordWhirlingAxesRanged must stay a CTargetedPointOrUnitAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
