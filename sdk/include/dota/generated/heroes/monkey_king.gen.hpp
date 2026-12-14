#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — hero MonkeyKing (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/generated/abilities/monkey_king.gen.hpp"

namespace dota::heroes {

class MonkeyKing : public CHero {
public:
    static constexpr HeroId kHeroId = HeroId::MonkeyKing;
    using CHero::CHero;
    uint32_t TreeDisguise() const noexcept { return ReadField<uint32_t>(schema::FieldId::m_nTreeDisguise); } // m_nTreeDisguise
    uint32_t PerchedTree() const noexcept { return ReadField<uint32_t>(schema::FieldId::m_nPerchedTree); } // m_nPerchedTree
    Handle TreeDisguiseEnt() const noexcept { return ReadField<Handle>(schema::FieldId::m_hTreeDisguiseEnt); } // m_hTreeDisguiseEnt
    WorldPos LastPos() const noexcept { return ReadField<WorldPos>(schema::FieldId::m_vLastPos); } // m_vLastPos
    bool IsOnCloud() const noexcept { return ReadField<bool>(schema::FieldId::m_bIsOnCloud); } // m_bIsOnCloud
    float TotalDistOnCloud() const noexcept { return ReadField<float>(schema::FieldId::m_fTotalDistOnCloud); } // m_fTotalDistOnCloud
    float TotalDistoffCloud() const noexcept { return ReadField<float>(schema::FieldId::m_fTotalDistoffCloud); } // m_fTotalDistoffCloud
    float BackOnCloudThresh() const noexcept { return ReadField<float>(schema::FieldId::m_fBackOnCloudThresh); } // m_fBackOnCloudThresh
    abilities::MonkeyKingBoundlessStrike BoundlessStrike() const noexcept { return GetAbility<abilities::MonkeyKingBoundlessStrike>(); }
    abilities::MonkeyKingJinguMastery JinguMastery() const noexcept { return GetAbility<abilities::MonkeyKingJinguMastery>(); }
    abilities::MonkeyKingMischief Mischief() const noexcept { return GetAbility<abilities::MonkeyKingMischief>(); }
    abilities::MonkeyKingPrimalSpring PrimalSpring() const noexcept { return GetAbility<abilities::MonkeyKingPrimalSpring>(); }
    abilities::MonkeyKingPrimalSpringEarly PrimalSpringEarly() const noexcept { return GetAbility<abilities::MonkeyKingPrimalSpringEarly>(); }
    abilities::MonkeyKingTreeDance TreeDance() const noexcept { return GetAbility<abilities::MonkeyKingTreeDance>(); }
    abilities::MonkeyKingUntransform Untransform() const noexcept { return GetAbility<abilities::MonkeyKingUntransform>(); }
    abilities::MonkeyKingWukongsCommand WukongsCommand() const noexcept { return GetAbility<abilities::MonkeyKingWukongsCommand>(); }
    // ---- Rich hero API (code-generated from the VPK hero block +
    // game DB; same shape on every hero, empty fallbacks when the
    // VPK block is absent). Hides CHero::Ultimate/Talents/TalentAt/
    // Facets with per-hero data-driven versions.
    static constexpr const db::HeroSpec* kSpec = db::FindHero(kHeroId);
    CAbility Ultimate() const noexcept { return CAbility(GetAbility<abilities::MonkeyKingWukongsCommand>().Id()); }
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
        out.Push(std::string_view{"Disabler"});
        out.Push(std::string_view{"Initiator"});
        return out;
    }
    int Complexity() const noexcept { return 2; }
};
static_assert(sizeof(MonkeyKing) == sizeof(CHero) && __is_trivially_copyable(MonkeyKing), "MonkeyKing must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
