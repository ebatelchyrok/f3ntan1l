#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates

#include "dota/core_entities.hpp"
#include "dota/generated/abilities/arc_warden.gen.hpp"

namespace dota::abilities {

class ArcWardenFlux : public CTargetedUnitAbility {
public:
    static constexpr AbilityId kId = AbilityId::ArcWarden_Flux;
    using CTargetedUnitAbility::CTargetedUnitAbility;

    Duration FluxDuration()    const noexcept { return ReadSpecial<Duration>(SpecialKey::FluxDuration); }
    Damage   DamagePerSecond() const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond); }
    Distance SearchRadius()    const noexcept { return ReadSpecial<Distance>(SpecialKey::FluxSearchRadius); }
    Distance SearchRadiusValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SearchRadius, lvl); }
    [[deprecated("Use SearchRadiusValue()")]] Distance Special_SearchRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SearchRadius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration ThinkInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ThinkInterval, lvl); }
    [[deprecated("Use DamagePerSecond()")]] Damage Special_DamagePerSecond(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::FluxDamagePerSecond, lvl); }
    float MoveSpeedSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeedSlowPct, lvl); }
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    bool AppliesSilence(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::AppliesSilence, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::FluxDamagePerSecond, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::SearchRadius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeedSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ArcWardenFlux) == sizeof(CTargetedUnitAbility) && __is_trivially_copyable(ArcWardenFlux), "ArcWardenFlux must stay a CTargetedUnitAbility-sized trivially copyable wrapper");

class ArcWardenMagneticField : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::ArcWarden_MagneticField;
    using CTargetedPointAbility::CTargetedPointAbility;

    Distance Radius()          const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius); }
    Duration FieldDuration()   const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration); }
    float    AttackSpeedBonus()const noexcept { return ReadSpecial<float>(SpecialKey::MagneticAttackSpeed); }
    [[deprecated("Use Radius()")]] Distance Special_Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    [[deprecated("Use FieldDuration()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float KnockbackEnemies(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::KnockbackEnemies, lvl); }
    [[deprecated("Use AttackSpeedBonus()")]] float Special_AttackSpeedBonus(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MagneticAttackSpeed, lvl); }
    float EvasionChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::EvasionChance, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    bool AffectsBuildings(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::AffectsBuildings, lvl); }
    float RunePullStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RunePullStrength, lvl); }
    float RunePullMaxSpeedAsMultiplierOfPullStrength(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RunePullMaxSpeedAsMultiplierOfPullStrength, lvl); }
    float RunePullFalloffMultiplier(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::RunePullFalloffMultiplier, lvl); }
    Distance RunePullRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RunePullRadius, lvl); }
    Distance RuneActivateRadiusBuffer(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::RuneActivateRadiusBuffer, lvl); }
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
static_assert(sizeof(ArcWardenMagneticField) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(ArcWardenMagneticField), "ArcWardenMagneticField must stay a CTargetedPointAbility-sized trivially copyable wrapper");

class ArcWardenSparkWraith : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::ArcWarden_SparkWraith;
    using CTargetedPointAbility::CTargetedPointAbility;

    Damage   SparkDamage()     const noexcept { return ReadSpecial<Damage>(SpecialKey::SparkDamage); }
    Distance SearchRadius()    const noexcept { return ReadSpecial<Distance>(SpecialKey::SparkRadius); }
    Duration ActivationDelay() const noexcept { return ReadSpecial<Duration>(SpecialKey::SparkActivationDelay); }
    float CreepDamageBonusPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepDamageBonusPct, lvl); }
    Distance Radius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Damage SparkDamageBase(int32_t lvl = -1) const noexcept { return ReadSpecial<Damage>(SpecialKey::SparkDamageBase, lvl); }
    Duration BaseActivationDelay(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::BaseActivationDelay, lvl); }
    float MoveSpeedSlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeedSlowPct, lvl); }
    float WraithSpeedBase(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::WraithSpeedBase, lvl); }
    Duration MinistunDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::MinistunDuration, lvl); }
    Duration ThinkInterval(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::ThinkInterval, lvl); }
    Distance WraithVisionRadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::WraithVisionRadius, lvl); }
    Duration WraithVisionDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::WraithVisionDuration, lvl); }
    float MaximumTargets(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaximumTargets, lvl); }
    float SecondWraithDamagePct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SecondWraithDamagePct, lvl); }
    float SecondWraithSpeedPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::SecondWraithSpeedPct, lvl); }
    float DamageDealt(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::CreepDamageBonusPct, lvl); }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::Radius, lvl); }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MoveSpeedSlowPct, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t lvl = -1) const noexcept { return ReadSpecial<int32_t>(SpecialKey::MaximumTargets, lvl); }
};
static_assert(sizeof(ArcWardenSparkWraith) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(ArcWardenSparkWraith), "ArcWardenSparkWraith must stay a CTargetedPointAbility-sized trivially copyable wrapper");

class ArcWardenTempestDouble : public CTargetedPointAbility {
public:
    static constexpr AbilityId kId = AbilityId::ArcWarden_TempestDouble;
    using CTargetedPointAbility::CTargetedPointAbility;

    Duration CloneDuration()   const noexcept { return ReadSpecial<Duration>(SpecialKey::TempestDuration); }
    Handle Doubles() const noexcept { return ReadField<Handle>(schema::FieldId::m_hDoubles); } // m_hDoubles
    Distance AbilityCastRange(int32_t lvl = -1) const noexcept { return ReadSpecial<Distance>(SpecialKey::AbilityCastRange, lvl); }
    Duration AbilityCooldown(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::AbilityCooldown, lvl); }
    float BountyGold(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BountyGold, lvl); }
    float BountyXp(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::BountyXp, lvl); }
    Duration DurationValue(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    [[deprecated("Use DurationValue()")]] Duration Special_Duration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    float MaxBlindChance(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxBlindChance, lvl); }
    float MaxSlow(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSlow, lvl); }
    bool HasDebuff(int32_t lvl = -1) const noexcept { return ReadSpecial<bool>(SpecialKey::HasDebuff, lvl); }
    Duration RuneDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::RuneDuration, lvl); }
    float InvisRune(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::InvisRune, lvl); }
    float ArcaneRune(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::ArcaneRune, lvl); }
    float HasteRune(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::HasteRune, lvl); }
    float DamageDealt(int32_t = -1) const noexcept { return 0.0f; }
    float HealAmount(int32_t = -1) const noexcept { return 0.0f; }
    Distance AoERadius(int32_t = -1) const noexcept { return Distance{0.0f}; }
    Duration EffectDuration(int32_t lvl = -1) const noexcept { return ReadSpecial<Duration>(SpecialKey::Duration, lvl); }
    Duration StunDuration(int32_t = -1) const noexcept { return Duration{0.0f}; }
    float SlowPct(int32_t lvl = -1) const noexcept { return ReadSpecial<float>(SpecialKey::MaxSlow, lvl); }
    float BonusMoveSpeed(int32_t = -1) const noexcept { return 0.0f; }
    float BonusArmor(int32_t = -1) const noexcept { return 0.0f; }
    float LifestealPct(int32_t = -1) const noexcept { return 0.0f; }
    int32_t TargetCount(int32_t = -1) const noexcept { return 0; }
};
static_assert(sizeof(ArcWardenTempestDouble) == sizeof(CTargetedPointAbility) && __is_trivially_copyable(ArcWardenTempestDouble), "ArcWardenTempestDouble must stay a CTargetedPointAbility-sized trivially copyable wrapper");

} // namespace dota::abilities

namespace dota::heroes {

class ArcWarden : public CHero {
public:
    static constexpr HeroId kHeroId = HeroId::ArcWarden;
    using CHero::CHero;

    abilities::ArcWardenFlux          Flux()          const noexcept { return GetAbility<abilities::ArcWardenFlux>(); }
    abilities::ArcWardenMagneticField MagneticField() const noexcept { return GetAbility<abilities::ArcWardenMagneticField>(); }
    abilities::ArcWardenSparkWraith   SparkWraith()   const noexcept { return GetAbility<abilities::ArcWardenSparkWraith>(); }
    abilities::ArcWardenTempestDouble TempestDouble() const noexcept { return GetAbility<abilities::ArcWardenTempestDouble>(); }

    nx::Option<ArcWarden> ActiveClone() const noexcept {
        if (!detail::g_Api || !detail::g_Api->Heroes_GetTempestDouble) return {};
        Handle td = detail::g_Api->Heroes_GetTempestDouble();
        if (!td.IsValid()) return {};
        return ArcWarden(td);
    }
    int32_t TalkFXIndex() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTalkFXIndex); } // m_nTalkFXIndex
    int32_t FXDeath() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nFXDeath); } // m_nFXDeath
    int32_t TempestFX() const noexcept { return ReadField<int32_t>(schema::FieldId::m_nTempestFX); } // m_nTempestFX
    abilities::ArcWardenRunicInfusion RunicInfusion() const noexcept { return GetAbility<abilities::ArcWardenRunicInfusion>(); }
    abilities::ArcWardenScepter Scepter() const noexcept { return GetAbility<abilities::ArcWardenScepter>(); }
    abilities::ArcWardenTempestRecall TempestRecall() const noexcept { return GetAbility<abilities::ArcWardenTempestRecall>(); }
    // ---- Rich hero API (code-generated from the VPK hero block +
    // game DB; same shape on every hero, empty fallbacks when the
    // VPK block is absent). Hides CHero::Ultimate/Talents/TalentAt/
    // Facets with per-hero data-driven versions.
    static constexpr const db::HeroSpec* kSpec = db::FindHero(kHeroId);
    CAbility Ultimate() const noexcept { return CAbility(GetAbility<abilities::ArcWardenTempestDouble>().Id()); }
    fn::SmallVec<AbilityId, 8> Talents() const noexcept {
        fn::SmallVec<AbilityId, 8> out;
        for (AbilityId id : db::TalentsFor(kHeroId)) out.Push(id);
        return out;
    }
    fn::Option<AbilityId> TalentAt(int level) const noexcept {
        if (level < 10 || level > 25 || ((level - 10) % 5) != 0) return {};
        const size_t tier = static_cast<size_t>(level - 10) / 5;
        std::span<const AbilityId> list = db::TalentsFor(kHeroId);
        if (list.size() < tier * 2 + 2) return {};
        const AbilityId a = list[tier * 2];
        const AbilityId b = list[tier * 2 + 1];
        if (TalentIsLearned(a)) return a;
        if (TalentIsLearned(b)) return b;
        return {};
    }
    fn::SmallVec<FacetId, 8> Facets() const noexcept {
        fn::SmallVec<FacetId, 8> out;
        for (const db::HeroFacetSpec& f : db::FacetsFor(kHeroId))
            out.Push(static_cast<FacetId>(f.name_hash));
        return out;
    }
    fn::Option<FacetId> Facet() const noexcept {
        const int32_t id = GetFacetID();
        if (id == 0) return {};
        const uint32_t as_hash = static_cast<uint32_t>(id);
        if (db::FindFacet(kHeroId, as_hash))
            return static_cast<FacetId>(as_hash);
        // Live games report a 1-based facet slot; map it positionally.
        std::span<const db::HeroFacetSpec> list = db::FacetsFor(kHeroId);
        if (id > 0 && static_cast<size_t>(id) <= list.size())
            return static_cast<FacetId>(list[static_cast<size_t>(id) - 1].name_hash);
        return {};
    }
    fn::Option<std::string_view> Role() const noexcept { return std::string_view{"Carry"}; }
    fn::SmallVec<std::string_view, 8> Roles() const noexcept {
        fn::SmallVec<std::string_view, 8> out;
        out.Push(std::string_view{"Carry"});
        out.Push(std::string_view{"Escape"});
        out.Push(std::string_view{"Nuker"});
        return out;
    }
    int Complexity() const noexcept { return 3; }
};
static_assert(sizeof(ArcWarden) == sizeof(CHero) && __is_trivially_copyable(ArcWarden), "ArcWarden must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
