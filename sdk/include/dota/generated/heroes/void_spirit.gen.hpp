#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — hero VoidSpirit (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/generated/abilities/void_spirit.gen.hpp"

namespace dota::heroes {

class VoidSpirit : public CHero {
public:
    static constexpr HeroId kHeroId = HeroId::VoidSpirit;
    using CHero::CHero;
    abilities::VoidSpiritAetherRemnant AetherRemnant() const noexcept { return GetAbility<abilities::VoidSpiritAetherRemnant>(); }
    abilities::VoidSpiritAstralStep AstralStep() const noexcept { return GetAbility<abilities::VoidSpiritAstralStep>(); }
    abilities::VoidSpiritDissimilate Dissimilate() const noexcept { return GetAbility<abilities::VoidSpiritDissimilate>(); }
    abilities::VoidSpiritIntrinsicEdge IntrinsicEdge() const noexcept { return GetAbility<abilities::VoidSpiritIntrinsicEdge>(); }
    abilities::VoidSpiritResonantPulse ResonantPulse() const noexcept { return GetAbility<abilities::VoidSpiritResonantPulse>(); }
    abilities::VoidSpiritSymmetry Symmetry() const noexcept { return GetAbility<abilities::VoidSpiritSymmetry>(); }
    // ---- Rich hero API (code-generated from the VPK hero block +
    // game DB; same shape on every hero, empty fallbacks when the
    // VPK block is absent). Hides CHero::Ultimate/Talents/TalentAt/
    // Facets with per-hero data-driven versions.
    static constexpr const db::HeroSpec* kSpec = db::FindHero(kHeroId);
    CAbility Ultimate() const noexcept { return CAbility(GetAbility<abilities::VoidSpiritAstralStep>().Id()); }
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
        out.Push(std::string_view{"Disabler"});
        return out;
    }
    int Complexity() const noexcept { return 2; }
};
static_assert(sizeof(VoidSpirit) == sizeof(CHero) && __is_trivially_copyable(VoidSpirit), "VoidSpirit must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
