#pragma once

// HeroOf<Derived, HeroId> (SAM-144/К8): shared hero logic lives here once,
// keyed by the constexpr db::kHeroes/kHeroRoles tables. Generated heroes
// keep only their ability getters, schema fields and `using Base::Base`.

#include "dota/core_entities.hpp"
#include "fn/enum_flags.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>

namespace dota {

// Hero roles as one bitset (K8): replaces the per-header SmallVec<string_view>
// copies, which violated Zero-Magic-Strings (AGENTS.md §2). Bit order is
// alphabetical and frozen; npc_heroes Role entries map onto it in the
// generator (tools/codegen-rs HERO_ROLES) and in db::kHeroRoles.
enum class HeroRole : uint8_t {
    None = 0,
    Carry = 1u << 0,
    Disabler = 1u << 1,
    Durable = 1u << 2,
    Escape = 1u << 3,
    Initiator = 1u << 4,
    Nuker = 1u << 5,
    Pusher = 1u << 6,
    Support = 1u << 7,
};
using HeroRoles = fn::EnumFlags<HeroRole>;

constexpr HeroRoles operator|(HeroRole a, HeroRole b) noexcept {
    return HeroRoles{a} | HeroRoles{b};
}
constexpr HeroRoles operator&(HeroRole a, HeroRole b) noexcept {
    return HeroRoles{a} & HeroRoles{b};
}

// Attribute: the table spelling (db::HeroAttr, total including Universal).
// CHero::PrimaryAttribute already returns it; the alias lets call sites
// write Attribute::Intelligence without strings.
using Attribute = db::HeroAttr;

template <typename Derived, HeroId HeroIdV>
struct HeroOf : CHero {
    static constexpr HeroId kHeroId = HeroIdV;
    static constexpr const db::HeroSpec* kSpec = db::FindHero(HeroIdV);
    using CHero::CHero;

    fn::SmallVec<AbilityId, 8> Talents() const noexcept {
        fn::SmallVec<AbilityId, 8> out;
        for (AbilityId id : db::TalentsFor(kHeroId)) out.Push(id);
        return out;
    }
    // Learned level-10..25 talent at one tier (None when not learned).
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
    // Typed talent check (talents::X): is this talent learned?
    template <typename Talent>
    bool Talent() const noexcept {
        return TalentIsLearned(Talent::kId);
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
    HeroRoles Roles() const noexcept {
        const db::HeroRoleSpec* r = db::FindHeroRoles(kHeroId);
        return r ? HeroRoles(r->roles) : HeroRoles{};
    }
    uint8_t RoleLevel(HeroRole role) const noexcept {
        const db::HeroRoleSpec* r = db::FindHeroRoles(kHeroId);
        if (!r) return 0;
        uint8_t bit = 0;
        while (bit < 8 && (static_cast<uint8_t>(1u << bit) != static_cast<uint8_t>(role))) ++bit;
        return bit < 8 ? r->role_levels[bit] : 0;
    }
    int Complexity() const noexcept {
        if (const db::HeroRoleSpec* r = db::FindHeroRoles(kHeroId)) return r->complexity;
        return 0;
    }
    // Static base stats for MockWorld and offline math (live values stay
    // on the schema fields). Ultimate()/PrimaryAttribute() are inherited
    // from CHero unchanged: table-driven, defined once.
    Speed BaseMoveSpeed() const noexcept {
        return Speed{kSpec ? static_cast<float>(kSpec->move_speed) : 300.0f};
    }
    Distance BaseAttackRange() const noexcept {
        return Distance{kSpec ? static_cast<float>(kSpec->attack_range) : 150.0f};
    }
    Distance BaseVisionDay() const noexcept {
        return Distance{kSpec ? static_cast<float>(kSpec->vision_day) : 1800.0f};
    }
    Distance BaseVisionNight() const noexcept {
        return Distance{kSpec ? static_cast<float>(kSpec->vision_night) : 800.0f};
    }
};

namespace detail {
struct HeroOfProbe : HeroOf<HeroOfProbe, HeroId::Lion> {};
static_assert(sizeof(HeroOfProbe) == sizeof(Handle));
static_assert(std::is_trivially_copyable_v<HeroOfProbe>);
} // namespace detail

} // namespace dota
