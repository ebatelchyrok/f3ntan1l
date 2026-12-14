#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — hero Rubick (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/generated/abilities/rubick.gen.hpp"

namespace dota::heroes {

class Rubick : public CHero {
public:
    static constexpr HeroId kHeroId = HeroId::Rubick;
    using CHero::CHero;
    WorldPos TolenAbilityColorHSV1() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_stolenAbilityColorHSV1); } // m_stolenAbilityColorHSV1
    WorldPos TolenAbilityColorHSV2() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_stolenAbilityColorHSV2); } // m_stolenAbilityColorHSV2
    WorldPos TolenAbilityFXColorHSV() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_stolenAbilityFXColorHSV); } // m_stolenAbilityFXColorHSV
    bool HasInitializedAbilityColors() const noexcept { return ReadField<bool>(schema::FieldId::m_bHasInitializedAbilityColors); } // m_bHasInitializedAbilityColors
    WorldPos TartAbilityColorHSV1() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_startAbilityColorHSV1); } // m_startAbilityColorHSV1
    WorldPos TartAbilityColorHSV2() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_startAbilityColorHSV2); } // m_startAbilityColorHSV2
    WorldPos TartAbilityFXColorHSV() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_startAbilityFXColorHSV); } // m_startAbilityFXColorHSV
    WorldPos UrrAbilityColorHSV1() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_currAbilityColorHSV1); } // m_currAbilityColorHSV1
    WorldPos UrrAbilityColorHSV2() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_currAbilityColorHSV2); } // m_currAbilityColorHSV2
    WorldPos UrrAbilityFXColorHSV() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_currAbilityFXColorHSV); } // m_currAbilityFXColorHSV
    float StartTime() const noexcept { return ReadField<float>(schema::FieldId::m_flStartTime); } // m_flStartTime
    abilities::RubickArcaneSupremacy ArcaneSupremacy() const noexcept { return GetAbility<abilities::RubickArcaneSupremacy>(); }
    abilities::RubickEmpty1 Empty1() const noexcept { return GetAbility<abilities::RubickEmpty1>(); }
    abilities::RubickEmpty2 Empty2() const noexcept { return GetAbility<abilities::RubickEmpty2>(); }
    abilities::RubickFadeBolt FadeBolt() const noexcept { return GetAbility<abilities::RubickFadeBolt>(); }
    abilities::RubickHidden1 Hidden1() const noexcept { return GetAbility<abilities::RubickHidden1>(); }
    abilities::RubickHidden2 Hidden2() const noexcept { return GetAbility<abilities::RubickHidden2>(); }
    abilities::RubickHidden3 Hidden3() const noexcept { return GetAbility<abilities::RubickHidden3>(); }
    abilities::RubickMightAndMagus MightAndMagus() const noexcept { return GetAbility<abilities::RubickMightAndMagus>(); }
    abilities::RubickNullField NullField() const noexcept { return GetAbility<abilities::RubickNullField>(); }
    abilities::RubickSpellSteal SpellSteal() const noexcept { return GetAbility<abilities::RubickSpellSteal>(); }
    abilities::RubickTelekinesis Telekinesis() const noexcept { return GetAbility<abilities::RubickTelekinesis>(); }
    abilities::RubickTelekinesisLand TelekinesisLand() const noexcept { return GetAbility<abilities::RubickTelekinesisLand>(); }
    abilities::RubickTelekinesisLandSelf TelekinesisLandSelf() const noexcept { return GetAbility<abilities::RubickTelekinesisLandSelf>(); }
    // ---- Rich hero API (code-generated from the VPK hero block +
    // game DB; same shape on every hero, empty fallbacks when the
    // VPK block is absent). Hides CHero::Ultimate/Talents/TalentAt/
    // Facets with per-hero data-driven versions.
    static constexpr const db::HeroSpec* kSpec = db::FindHero(kHeroId);
    CAbility Ultimate() const noexcept { return CAbility(GetAbility<abilities::RubickSpellSteal>().Id()); }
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
    fn::Option<std::string_view> Role() const noexcept { return std::string_view{"Support"}; }
    fn::SmallVec<std::string_view, 8> Roles() const noexcept {
        fn::SmallVec<std::string_view, 8> out;
        out.Push(std::string_view{"Support"});
        out.Push(std::string_view{"Disabler"});
        out.Push(std::string_view{"Nuker"});
        return out;
    }
    int Complexity() const noexcept { return 3; }
};
static_assert(sizeof(Rubick) == sizeof(CHero) && __is_trivially_copyable(Rubick), "Rubick must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
