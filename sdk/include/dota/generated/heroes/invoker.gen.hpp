#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — hero Invoker (per-hero split; umbrella: all_heroes.gen.hpp)

#include "dota/core_entities.hpp"
#include "dota/generated/abilities/invoker.gen.hpp"

namespace dota::heroes {

class Invoker : public CHero {
public:
    static constexpr HeroId kHeroId = HeroId::Invoker;
    using CHero::CHero;
    abilities::InvokerAlacrity Alacrity() const noexcept { return GetAbility<abilities::InvokerAlacrity>(); }
    abilities::InvokerAlacrityAd AlacrityAd() const noexcept { return GetAbility<abilities::InvokerAlacrityAd>(); }
    abilities::InvokerAttributeBonus AttributeBonus() const noexcept { return GetAbility<abilities::InvokerAttributeBonus>(); }
    abilities::InvokerChaosMeteor ChaosMeteor() const noexcept { return GetAbility<abilities::InvokerChaosMeteor>(); }
    abilities::InvokerChaosMeteorAd ChaosMeteorAd() const noexcept { return GetAbility<abilities::InvokerChaosMeteorAd>(); }
    abilities::InvokerColdSnap ColdSnap() const noexcept { return GetAbility<abilities::InvokerColdSnap>(); }
    abilities::InvokerColdSnapAd ColdSnapAd() const noexcept { return GetAbility<abilities::InvokerColdSnapAd>(); }
    abilities::InvokerDeafeningBlast DeafeningBlast() const noexcept { return GetAbility<abilities::InvokerDeafeningBlast>(); }
    abilities::InvokerDeafeningBlastAd DeafeningBlastAd() const noexcept { return GetAbility<abilities::InvokerDeafeningBlastAd>(); }
    abilities::InvokerEmp Emp() const noexcept { return GetAbility<abilities::InvokerEmp>(); }
    abilities::InvokerEmpAd EmpAd() const noexcept { return GetAbility<abilities::InvokerEmpAd>(); }
    abilities::InvokerEmpty1 Empty1() const noexcept { return GetAbility<abilities::InvokerEmpty1>(); }
    abilities::InvokerEmpty2 Empty2() const noexcept { return GetAbility<abilities::InvokerEmpty2>(); }
    abilities::InvokerExort Exort() const noexcept { return GetAbility<abilities::InvokerExort>(); }
    abilities::InvokerForgeSpirit ForgeSpirit() const noexcept { return GetAbility<abilities::InvokerForgeSpirit>(); }
    abilities::InvokerForgeSpiritAd ForgeSpiritAd() const noexcept { return GetAbility<abilities::InvokerForgeSpiritAd>(); }
    abilities::InvokerGhostWalk GhostWalk() const noexcept { return GetAbility<abilities::InvokerGhostWalk>(); }
    abilities::InvokerGhostWalkAd GhostWalkAd() const noexcept { return GetAbility<abilities::InvokerGhostWalkAd>(); }
    abilities::InvokerIceWall IceWall() const noexcept { return GetAbility<abilities::InvokerIceWall>(); }
    abilities::InvokerIceWallAd IceWallAd() const noexcept { return GetAbility<abilities::InvokerIceWallAd>(); }
    abilities::InvokerInvoke Invoke() const noexcept { return GetAbility<abilities::InvokerInvoke>(); }
    abilities::InvokerMastermind Mastermind() const noexcept { return GetAbility<abilities::InvokerMastermind>(); }
    abilities::InvokerQuas Quas() const noexcept { return GetAbility<abilities::InvokerQuas>(); }
    abilities::InvokerSpellExtends SpellExtends() const noexcept { return GetAbility<abilities::InvokerSpellExtends>(); }
    abilities::InvokerSunStrike SunStrike() const noexcept { return GetAbility<abilities::InvokerSunStrike>(); }
    abilities::InvokerSunStrikeAd SunStrikeAd() const noexcept { return GetAbility<abilities::InvokerSunStrikeAd>(); }
    abilities::InvokerTornado Tornado() const noexcept { return GetAbility<abilities::InvokerTornado>(); }
    abilities::InvokerTornadoAd TornadoAd() const noexcept { return GetAbility<abilities::InvokerTornadoAd>(); }
    abilities::InvokerWex Wex() const noexcept { return GetAbility<abilities::InvokerWex>(); }
    // ---- Rich hero API (code-generated from the VPK hero block +
    // game DB; same shape on every hero, empty fallbacks when the
    // VPK block is absent). Hides CHero::Ultimate/Talents/TalentAt/
    // Facets with per-hero data-driven versions.
    static constexpr const db::HeroSpec* kSpec = db::FindHero(kHeroId);
    CAbility Ultimate() const noexcept { return CAbility(GetAbility<abilities::InvokerInvoke>().Id()); }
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
        out.Push(std::string_view{"Nuker"});
        out.Push(std::string_view{"Disabler"});
        out.Push(std::string_view{"Escape"});
        out.Push(std::string_view{"Pusher"});
        return out;
    }
    int Complexity() const noexcept { return 3; }
};
static_assert(sizeof(Invoker) == sizeof(CHero) && __is_trivially_copyable(Invoker), "Invoker must stay a CHero-sized trivially copyable wrapper");

} // namespace dota::heroes
