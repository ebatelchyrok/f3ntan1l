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
    // What: Compile-time lookup of this hero's static HeroSpec row (null for units outside the roster).
    // Low-level: db::FindHero binary search over constexpr kHeroes, evaluated at compile time.
    // Cost: zero at runtime; no allocation, no verbs.
    // Thread: any thread; constant data.
    static constexpr const db::HeroSpec* kSpec = db::FindHero(HeroIdV);
    using CHero::CHero;

    // What: Lists the eight talent ability ids of this hero from the static tables.
    // Low-level: db::TalentsFor span copied into a SmallVec; no verbs.
    // Cost: no allocation (inline SmallVec of 8); no locks.
    // Thread: any thread; static table data.
    fn::SmallVec<AbilityId, 8> Talents() const noexcept {
        fn::SmallVec<AbilityId, 8> out;
        for (AbilityId id : db::TalentsFor(kHeroId)) out.Push(id);
        return out;
    }
    // Learned level-10..25 talent at one tier (None when not learned).
    // What: Returns the talent learned at one level tier (10/15/20/25), empty when none or level is invalid.
    // Low-level: db::TalentsFor + TalentIsLearned (ability level reads).
    // Cost: no allocation; at most two level reads.
    // Thread: game thread, tick phase that may read entities.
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
    // What: Typed check: is the talent type T (talents::X) learned on this hero.
    // Low-level: TalentIsLearned(T::kId).
    // Cost: no allocation; one level read.
    // Thread: game thread, tick phase that may read entities.
    template <typename Talent>
    bool Talent() const noexcept {
        return TalentIsLearned(Talent::kId);
    }
    // What: Lists the facet ids of this hero from the static tables.
    // Low-level: db::FacetsFor span copied into a SmallVec; no verbs.
    // Cost: no allocation (inline SmallVec of 8); no locks.
    // Thread: any thread; static table data.
    fn::SmallVec<FacetId, 8> Facets() const noexcept {
        fn::SmallVec<FacetId, 8> out;
        for (const db::HeroFacetSpec& f : db::FacetsFor(kHeroId))
            out.Push(static_cast<FacetId>(f.name_hash));
        return out;
    }
    // What: Returns the facet currently selected on the hero, empty when none.
    // Low-level: GetFacetID schema read mapped through db::FacetsFor.
    // Cost: no allocation; one schema read.
    // Thread: game thread, tick phase that may read entities.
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
    // What: Returns the hero roles as a typed flag set (HeroRole bits).
    // Low-level: db::FindHeroRoles lookup over constexpr kHeroRoles; no verbs.
    // Cost: no allocation; binary search by hero id.
    // Thread: any thread; static table data.
    HeroRoles Roles() const noexcept {
        const db::HeroRoleSpec* r = db::FindHeroRoles(kHeroId);
        return r ? HeroRoles(r->roles) : HeroRoles{};
    }
    // What: Returns the npc_heroes Rolelevels value for one role (0 when unknown).
    // Low-level: db::FindHeroRoles lookup, bit index into role_levels.
    // Cost: no allocation; binary search.
    // Thread: any thread; static table data.
    uint8_t RoleLevel(HeroRole role) const noexcept {
        const db::HeroRoleSpec* r = db::FindHeroRoles(kHeroId);
        if (!r) return 0;
        uint8_t bit = 0;
        while (bit < 8 && (static_cast<uint8_t>(1u << bit) != static_cast<uint8_t>(role))) ++bit;
        return bit < 8 ? r->role_levels[bit] : 0;
    }
    // What: Returns the hero complexity (0..3) from the static tables, 0 when unknown.
    // Low-level: db::FindHeroRoles lookup.
    // Cost: no allocation; binary search.
    // Thread: any thread; static table data.
    int Complexity() const noexcept {
        if (const db::HeroRoleSpec* r = db::FindHeroRoles(kHeroId)) return r->complexity;
        return 0;
    }
    // Static base stats for MockWorld and offline math (live values stay
    // on the schema fields). Ultimate()/PrimaryAttribute() are inherited
    // from CHero unchanged: table-driven, defined once.
    // What: Static base move speed from the hero table (default 300 when no row).
    // Low-level: reads kSpec; no verbs.
    // Cost: no allocation; one table read.
    // Thread: any thread; static table data.
    Speed BaseMoveSpeed() const noexcept {
        return Speed{kSpec ? static_cast<float>(kSpec->move_speed) : 300.0f};
    }
    // What: Static base attack range from the hero table (default 150 when no row).
    // Low-level: reads kSpec; no verbs.
    // Cost: no allocation; one table read.
    // Thread: any thread; static table data.
    Distance BaseAttackRange() const noexcept {
        return Distance{kSpec ? static_cast<float>(kSpec->attack_range) : 150.0f};
    }
    // What: Static daytime vision radius from the hero table (default 1800 when no row).
    // Low-level: reads kSpec; no verbs.
    // Cost: no allocation; one table read.
    // Thread: any thread; static table data.
    Distance BaseVisionDay() const noexcept {
        return Distance{kSpec ? static_cast<float>(kSpec->vision_day) : 1800.0f};
    }
    // What: Static night vision radius from the hero table (default 800 when no row).
    // Low-level: reads kSpec; no verbs.
    // Cost: no allocation; one table read.
    // Thread: any thread; static table data.
    Distance BaseVisionNight() const noexcept {
        return Distance{kSpec ? static_cast<float>(kSpec->vision_night) : 800.0f};
    }
};

namespace detail {
struct HeroOfProbe : HeroOf<HeroOfProbe, HeroId::Lion> {};
static_assert(sizeof(HeroOfProbe) == sizeof(CHero));
static_assert(std::is_trivially_copyable_v<HeroOfProbe>);
} // namespace detail

} // namespace dota
