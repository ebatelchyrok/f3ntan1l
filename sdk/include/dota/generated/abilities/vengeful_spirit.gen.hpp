#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'vengeful_spirit' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class VengefulspiritCommandAura : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::VengefulspiritCommandAura;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Handle ScepterIllusion() const noexcept { return ReadField<Handle>(schema::FieldId::m_hScepterIllusion); } // m_hScepterIllusion
    Damage BonusBaseDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusBaseDamage, lvl); }
    float SelfMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SelfMultiplier, lvl); }
    Distance AuraRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    float ScepterIllusionDamageOutPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterIllusionDamageOutPct, lvl); }
    float ScepterIllusionEffectiveness(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterIllusionEffectiveness, lvl); }
    float ScepterIllusionDamageInPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterIllusionDamageInPct, lvl); }
    float ScepterIllusionMsBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ScepterIllusionMsBonusPct, lvl); }
    float RevivalTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RevivalTime, lvl); }
    float RestitutionTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RestitutionTime, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BonusBaseDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AuraRadius, lvl); }
    Duration EffectDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VengefulspiritCommandAura) == sizeof(CAbilityBase) && __is_trivially_copyable(VengefulspiritCommandAura), "VengefulspiritCommandAura must stay a CAbilityBase-sized trivially copyable wrapper");
class VengefulspiritMagicMissile : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::VengefulspiritMagicMissile;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    float MagicMissileSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicMissileSpeed, lvl); }
    Damage MagicMissileDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::MagicMissileDamage, lvl); }
    float DamagePerLasthit(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamagePerLasthit, lvl); }
    float MagicMissileStun(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicMissileStun, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    float BounceRangePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BounceRangePct, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagicMissileDamage, lvl); }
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
static_assert(sizeof(VengefulspiritMagicMissile) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(VengefulspiritMagicMissile), "VengefulspiritMagicMissile must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class VengefulspiritNetherSwap : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::VengefulspiritNetherSwap;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedUnitAbility::CTargetedUnitAbility;
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    float DamageReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageReduction, lvl); }
    Duration DamageReductionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageReductionDuration, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Damage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DamageReductionDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(VengefulspiritNetherSwap) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(VengefulspiritNetherSwap), "VengefulspiritNetherSwap must stay a CTargetedUnitAbility-sized trivially copyable wrapper");
class VengefulspiritRetribution : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::VengefulspiritRetribution;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Damage BonusDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::BonusDamage, lvl); }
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
static_assert(sizeof(VengefulspiritRetribution) == sizeof(CAbilityBase) && __is_trivially_copyable(VengefulspiritRetribution), "VengefulspiritRetribution must stay a CAbilityBase-sized trivially copyable wrapper");
class VengefulspiritSoulStrike : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::VengefulspiritSoulStrike;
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
static_assert(sizeof(VengefulspiritSoulStrike) == sizeof(CAbilityBase) && __is_trivially_copyable(VengefulspiritSoulStrike), "VengefulspiritSoulStrike must stay a CAbilityBase-sized trivially copyable wrapper");
class VengefulspiritWaveOfTerror : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::VengefulspiritWaveOfTerror;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    int32_t Projectile() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iProjectile); } // m_iProjectile
    int32_t NumHeroesHit() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nNumHeroesHit); } // m_nNumHeroesHit
    Damage DamageValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    [[deprecated("Use DamageValue()")]] Damage Special_Damage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::Damage, lvl); }
    Distance WaveWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::WaveWidth, lvl); }
    float WaveSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WaveSpeed, lvl); }
    float ArmorReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArmorReduction, lvl); }
    float AttackReduction(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackReduction, lvl); }
    Distance VisionAoe(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::VisionAoe, lvl); }
    Duration VisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::VisionDuration, lvl); }
    float StealPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StealPct, lvl); }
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
static_assert(sizeof(VengefulspiritWaveOfTerror) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(VengefulspiritWaveOfTerror), "VengefulspiritWaveOfTerror must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
