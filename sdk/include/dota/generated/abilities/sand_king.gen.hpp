#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ability group 'sand_king' (per-hero split; umbrella: abilities.gen.hpp)

#include "dota/core_entities.hpp"

namespace dota::abilities {

class SandkingBurrowstrike : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SandkingBurrowstrike;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    bool IsVectorTargeted() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsVectorTargeted); } // m_bIsVectorTargeted
    WorldPos Endpoint() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vEndpoint); } // m_vEndpoint
    WorldPos LastThinkerLocation() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vLastThinkerLocation); } // m_vLastThinkerLocation
    Distance BurrowWidth(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::BurrowWidth, lvl); }
    float BurrowSpeed(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurrowSpeed, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    Duration BurrowDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurrowDuration, lvl); }
    float BurrowAnimTime(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BurrowAnimTime, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Distance SpineRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SpineRadius, lvl); }
    Duration SpineDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::SpineDuration, lvl); }
    float SpineDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpineDamagePct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SpineDamagePct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SpineRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BurrowDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SandkingBurrowstrike) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SandkingBurrowstrike), "SandkingBurrowstrike must stay a CTargetedPointAbility-sized trivially copyable wrapper");
class SandkingCausticFinale : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SandkingCausticFinale;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CAbilityBase::CAbilityBase;
    Distance CausticFinaleRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CausticFinaleRadius, lvl); }
    Damage CausticFinaleDamageFlat(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::CausticFinaleDamageFlat, lvl); }
    float CausticFinaleDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CausticFinaleDamagePct, lvl); }
    Duration CausticFinaleDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CausticFinaleDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CausticFinaleDamageFlat, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::CausticFinaleRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::CausticFinaleDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t = -1) const noexcept { return 0.0f; }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SandkingCausticFinale) == sizeof(CAbilityBase) && __is_trivially_copyable(SandkingCausticFinale), "SandkingCausticFinale must stay a CAbilityBase-sized trivially copyable wrapper");
class SandkingEpicenter : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SandkingEpicenter;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    int32_t ExplosionQuadrant() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iExplosionQuadrant); } // m_iExplosionQuadrant
    int32_t ExplosionDistance() const noexcept { return ReadField<int32_t>(schema::FieldId::m_iExplosionDistance); } // m_iExplosionDistance
    int32_t FXEpicenterIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXEpicenterIndex); } // m_nFXEpicenterIndex
    int32_t FXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXIndex); } // m_nFXIndex
    Distance EpicenterRadiusBase(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EpicenterRadiusBase, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float EpicenterPulses(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EpicenterPulses, lvl); }
    Damage EpicenterDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::EpicenterDamage, lvl); }
    Distance EpicenterRadiusIncrement(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EpicenterRadiusIncrement, lvl); }
    float EpicenterSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EpicenterSlow, lvl); }
    float EpicenterSlowAs(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EpicenterSlowAs, lvl); }
    float ProcPassively(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ProcPassively, lvl); }
    Distance ShardRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::ShardRadius, lvl); }
    Duration ShardInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ShardInterval, lvl); }
    Duration LingerDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EpicenterDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::EpicenterRadiusBase, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::LingerDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EpicenterSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SandkingEpicenter) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SandkingEpicenter), "SandkingEpicenter must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SandkingInnateCausticImpediment : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SandkingInnateCausticImpediment;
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
static_assert(sizeof(SandkingInnateCausticImpediment) == sizeof(CAbilityBase) && __is_trivially_copyable(SandkingInnateCausticImpediment), "SandkingInnateCausticImpediment must stay a CAbilityBase-sized trivially copyable wrapper");
class SandkingInnateCausticVolatility : public CAbilityBase {
public:
    static constexpr AbilityId kId = AbilityId::SandkingInnateCausticVolatility;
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
static_assert(sizeof(SandkingInnateCausticVolatility) == sizeof(CAbilityBase) && __is_trivially_copyable(SandkingInnateCausticVolatility), "SandkingInnateCausticVolatility must stay a CAbilityBase-sized trivially copyable wrapper");
class SandkingSandStorm : public CNoTargetAbility {
public:
    static constexpr AbilityId kId = AbilityId::SandkingSandStorm;
    static constexpr bool kIsNuke = false;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CNoTargetAbility::CNoTargetAbility;
    Distance SandStormRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SandStormRadius, lvl); }
    float DamageTickRate(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::DamageTickRate, lvl); }
    Duration AbilityDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    Damage SandStormDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SandStormDamage, lvl); }
    Duration FadeDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::FadeDelay, lvl); }
    float BlindPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BlindPct, lvl); }
    Duration BlindDebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BlindDebuffDuration, lvl); }
    float SandStormSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SandStormSlow, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SandStormDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SandStormRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SandStormSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SandkingSandStorm) == sizeof(CNoTargetAbility) && __is_trivially_copyable(SandkingSandStorm), "SandkingSandStorm must stay a CNoTargetAbility-sized trivially copyable wrapper");
class SandkingScorpionStrike : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::SandkingScorpionStrike;
    static constexpr bool kIsNuke = true;
    static constexpr bool kIsDisable = false;
    static constexpr bool kIsShield = false;
    static constexpr bool kIsHealthRestore = false;
    static constexpr bool kIsManaRestore = false;
    using CTargetedPointAbility::CTargetedPointAbility;
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Damage AttackDamage(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::AttackDamage, lvl); }
    Distance InnerRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::InnerRadius, lvl); }
    float InnerRadiusBonusDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InnerRadiusBonusDamagePct, lvl); }
    Distance InnerRadiusProcsCaustic(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::InnerRadiusProcsCaustic, lvl); }
    Duration DebuffDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    float StrikeSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeSlow, lvl); }
    float CausticDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CausticDamagePct, lvl); }
    float Potency(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::Potency, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::AttackDamage, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::DebuffDuration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::StrikeSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(SandkingScorpionStrike) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(SandkingScorpionStrike), "SandkingScorpionStrike must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities
