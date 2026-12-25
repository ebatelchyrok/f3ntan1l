#pragma once

// HeroOf<Derived, HeroId> (SAM-144/К8): shared hero logic lives here once,
// keyed by the constexpr db::kHeroes/kHeroRoles tables. Generated heroes
// keep only their ability getters, schema fields and `using Base::Base`.

#include "dota/core_entities.hpp"
#include "fn/enum_flags.hpp"
#include "fn/variant.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>
#include <utility>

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
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Costly — zero at runtime; no allocation, no verbs.
    // Source: db::FindHero db::HeroSpec
    // Since: —
    static constexpr const db::HeroSpec* kSpec = db::FindHero(HeroIdV);
    using CHero::CHero;

    // What: Lists the eight talent ability ids of this hero from the static tables.
    // Low-level: db::TalentsFor span copied into a SmallVec; no verbs.
    // Cost: no allocation (inline SmallVec of 8); no locks.
    // Thread: any thread; static table data.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocation (inline SmallVec of 8); no locks.
    // Source: db::TalentsFor
    // Since: —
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
    // Unit: —
    // Thread level: Game
    // Phase: game thread, tick phase that may read entities.
    // Price: Cheap — no allocation; at most two level reads.
    // Source: db::TalentsFor
    // Since: —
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
    // Base buff/applies queries stay visible next to the talent overload
    // below (a derived Has would otherwise hide CNPC::Has<Buff>).
    using CNPC::Has;
    // Typed talent check (talents::X): is this talent learned?
    // What: Typed check: is the talent type T (talents::X) learned on this hero.
    // The hero binding is checked at compile time: a foreign hero's talent
    // type fails here with [SAM181-E01] instead of silently reading false.
    // Buffs and kApplies-carriers are excluded from this overload so the
    // CNPC::Has<Buff>/Has<Applies> spellings keep resolving to the base.
    // Low-level: db::HasTalent (constexpr membership) + TalentIsLearned(T::kId).
    // Cost: no allocation; one level read.
    // Thread: game thread, tick phase that may read entities.
    template <typename Talent>
    requires(std::is_convertible_v<decltype(Talent::kId), AbilityId> &&
             !AbilityWithApplies<Talent>)
    bool Has() const noexcept {
        static_assert(db::HasTalent(kHeroId, Talent::kId),
            "[SAM181-E01] foreign talent: this hero cannot learn this talent type, use the talent's own hero");
        return TalentIsLearned(Talent::kId);
    }
    // What: Same typed check under the historical name.
    // Low-level: Has<Talent> after the same [SAM181-E01] guards, so a
    // kApplies-carrier or a kId-less type fails here instead of silently
    // resolving to the CNPC::Has<Buff>/Has<Applies> presence check.
    // Cost: no allocation; one level read.
    // Thread: game thread, tick phase that may read entities.
    // Unit: —
    // Thread level: Game
    // Phase: game thread, tick phase that may read entities.
    // Price: Cheap — no allocation; one level read.
    // Source: —
    // Since: —
    template <typename TalentT>
    bool Talent() const noexcept {
        static_assert(requires { TalentT::kId; },
            "[SAM181-E01] talent type must carry kId convertible to AbilityId");
        static_assert(!AbilityWithApplies<TalentT>,
            "[SAM181-E01] kApplies-carrier is not a learned talent: use Has<>() for applied-buff presence");
        return Has<TalentT>();
    }
    // Talent tier (unlock level 10/15/20/25) of one talent id, 0 when the
    // hero has no such talent. Position in db::TalentsFor is the tier:
    // entries 2i/2i+1 are the level 10+5i pair (npc_heroes Ability10..17).
    // What: Unlock level of a talent id for this hero (10/15/20/25, else 0).
    // Low-level: constexpr scan of at most 8 table entries; no verbs.
    // Cost: no allocation; constant data.
    // Thread: any thread; static table data.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocation; constant data.
    // Source: db::TalentsFor
    // Since: —
    static constexpr int TalentTierOf(AbilityId talent) noexcept {
        std::span<const AbilityId> list = db::TalentsFor(kHeroId);
        for (size_t i = 0; i < list.size(); ++i) {
            if (list[i] == talent) return 10 + 5 * static_cast<int>(i / 2);
        }
        return 0;
    }
    // What: Unlock level of the talent type T for this hero (10/15/20/25).
    // Foreign talent types fail with [SAM181-E01], same as Has<T>.
    // Low-level: TalentTierOf(T::kId).
    // Cost: no allocation; constant data.
    // Thread: any thread; static table data.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocation; constant data.
    // Source: —
    // Since: —
    template <typename Talent>
    static constexpr int TalentTier() noexcept {
        static_assert(requires { Talent::kId; },
            "[SAM181-E01] talent type must carry kId convertible to AbilityId");
        static_assert(std::is_convertible_v<decltype(Talent::kId), AbilityId>,
            "[SAM181-E01] talent type must carry kId convertible to AbilityId");
        static_assert(db::HasTalent(kHeroId, Talent::kId),
            "[SAM181-E01] foreign talent: this hero cannot learn this talent type, use the talent's own hero");
        return TalentTierOf(Talent::kId);
    }
    // What: Lists the facet ids of this hero from the static tables.
    // Low-level: db::FacetsFor span copied into a SmallVec; no verbs.
    // Cost: no allocation (inline SmallVec of 8); no locks.
    // Thread: any thread; static table data.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocation (inline SmallVec of 8); no locks.
    // Source: db::FacetsFor
    // Since: —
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
    // Unit: —
    // Thread level: Game
    // Phase: game thread, tick phase that may read entities.
    // Price: Costly — no allocation; one schema read.
    // Source: db::FacetsFor
    // Since: —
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
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Costly — no allocation; binary search by hero id.
    // Source: db::FindHeroRoles
    // Since: —
    HeroRoles Roles() const noexcept {
        const db::HeroRoleSpec* r = db::FindHeroRoles(kHeroId);
        return r ? HeroRoles(r->roles) : HeroRoles{};
    }
    // What: Returns the npc_heroes Rolelevels value for one role (0 when unknown).
    // Low-level: db::FindHeroRoles lookup, bit index into role_levels.
    // Cost: no allocation; binary search.
    // Thread: any thread; static table data.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Costly — no allocation; binary search.
    // Source: db::FindHeroRoles
    // Since: —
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
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Costly — no allocation; binary search.
    // Source: db::FindHeroRoles
    // Since: —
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
    // Unit: Speed (тип возврата)
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocation; one table read.
    // Source: —
    // Since: —
    Speed BaseMoveSpeed() const noexcept {
        return Speed{kSpec ? static_cast<float>(kSpec->move_speed) : 300.0f};
    }
    // What: Static base attack range from the hero table (default 150 when no row).
    // Low-level: reads kSpec; no verbs.
    // Cost: no allocation; one table read.
    // Thread: any thread; static table data.
    // Unit: Distance (тип возврата)
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocation; one table read.
    // Source: —
    // Since: —
    Distance BaseAttackRange() const noexcept {
        return Distance{kSpec ? static_cast<float>(kSpec->attack_range) : 150.0f};
    }
    // What: Static daytime vision radius from the hero table (default 1800 when no row).
    // Low-level: reads kSpec; no verbs.
    // Cost: no allocation; one table read.
    // Thread: any thread; static table data.
    // Unit: Distance (тип возврата)
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocation; one table read.
    // Source: —
    // Since: —
    Distance BaseVisionDay() const noexcept {
        return Distance{kSpec ? static_cast<float>(kSpec->vision_day) : 1800.0f};
    }
    // What: Static night vision radius from the hero table (default 800 when no row).
    // Low-level: reads kSpec; no verbs.
    // Cost: no allocation; one table read.
    // Thread: any thread; static table data.
    // Unit: Distance (тип возврата)
    // Thread level: Any
    // Phase: —
    // Price: Cheap — no allocation; one table read.
    // Source: —
    // Since: —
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

// fn::Match over a hero handle (SAM-146/К12b): the same SAM-92 Match used for
// Option/Result/Variant, selected by HeroId. This overload adds no second
// dispatch mechanism: it only maps the runtime name hash to the matching
// handler argument type, holds that hero view in a SAM-92 Variant of the
// handler argument types, and tail-calls the SAM-92 free fn::Match.
// Every handler takes its hero type by value or reference (heroes::Lion,
// ...); exactly one handler takes CHero as the fallback. No RTTI, no vtable.
namespace fn {

namespace detail_hero_match {

// Decayed first parameter of a unary callable's operator(). The primary is
// void so malformed handlers (generic `auto` params, nullary lambdas, plain
// and pointer functions) stay well-formed here and hit [SAM146-E02] in Match
// instead of a hard error.
template <typename H> struct HeroArg { using type = void; };
template <typename R, typename C, typename A>
struct HeroArg<R (C::*)(A) const> { using type = std::decay_t<A>; };
template <typename R, typename C, typename A>
struct HeroArg<R (C::*)(A) const noexcept> { using type = std::decay_t<A>; };
template <typename R, typename C, typename A>
struct HeroArg<R (C::*)(A)> { using type = std::decay_t<A>; };
template <typename R, typename C, typename A>
struct HeroArg<R (C::*)(A) noexcept> { using type = std::decay_t<A>; };

// Unwraps a closure/functor into its unary operator()'s parameter type.
// Generic (`auto`-param), nullary and overloaded call operators stay void
// so malformed handlers hit the [SAM146-E02] hint in Match, not a hard
// error here. Note the member-pointer traits above match R (C::*)(A),
// not the closure itself, so the &operator() step is what makes lambdas
// resolve to their hero type at all.
template <typename H>
concept HasPlainCallOp = requires { &std::decay_t<H>::operator(); };

template <typename H, bool HasOp = HasPlainCallOp<H>> struct HeroArgOf {
  using type = void;
};
template <typename H> struct HeroArgOf<H, true> {
  using type = typename HeroArg<decltype(&std::decay_t<H>::operator())>::type;
};

template <typename H>
using HeroArgT = typename HeroArgOf<H>::type;

template <typename A>
concept HeroOrFallback =
    std::is_same_v<A, ::dota::CHero> || requires { A::kHeroId; };

template <typename... Hs> constexpr size_t FallbackCount() {
  return (0u + ... +
          (std::is_same_v<HeroArgT<std::decay_t<Hs>>, ::dota::CHero> ? 1u
                                                                    : 0u));
}

// HeroId per handler (HeroId{} for the CHero fallback and for anything
// without kHeroId, so only well-formed typed branches take part in the
// duplicate check and a non-hero argument reaches [SAM146-E03] in Match
// instead of a hard error here).
template <typename A> constexpr ::dota::HeroId HeroIdOf() {
  if constexpr (std::is_same_v<A, ::dota::CHero> || std::is_void_v<A>)
    return ::dota::HeroId{};
  else if constexpr (requires { A::kHeroId; })
    return A::kHeroId;
  else
    return ::dota::HeroId{};
}

template <typename... Hs> constexpr bool DistinctHeroIds() {
  if constexpr (sizeof...(Hs) == 0)
    return true;
  else {
    constexpr ::dota::HeroId kIds[] = {
        HeroIdOf<HeroArgT<std::decay_t<Hs>>>()...};
    for (size_t i = 0; i < sizeof...(Hs); ++i)
      for (size_t j = i + 1; j < sizeof...(Hs); ++j)
        if (kIds[i] != ::dota::HeroId{} && kIds[i] == kIds[j])
          return false;
    return true;
  }
}

// Per-handler [SAM146-E02] check: a usable unary shape (non-generic) whose
// hero argument the Variant call below can bind. Non-hero arguments pass
// here and are reported by [SAM146-E03]; `&&` parameters and anything
// without a plain operator() fail here instead of deep inside Variant.
template <typename H> constexpr bool HeroHandlerOk() {
  using Arg = HeroArgT<std::decay_t<H>>;
  if constexpr (std::is_void_v<Arg>)
    return false;
  else if constexpr (!HeroOrFallback<Arg>)
    return true;
  else
    return std::is_invocable_v<std::decay_t<H>&, Arg&>;
}

template <typename... Hs>
concept HeroMatchValid =
    (sizeof...(Hs) > 0) && (HeroHandlerOk<Hs>() && ...) &&
    ((HeroOrFallback<HeroArgT<std::decay_t<Hs>>>) && ...) &&
    (FallbackCount<Hs...>() == 1) && DistinctHeroIds<Hs...>();

// Preselects the typed branch: the prebuilt CHero-fallback view is reassigned
// to the handler type whose kHeroId matches. A fold, not a dispatch loop:
// the actual handler invocation is the SAM-92 Variant::Match tail call below.
template <typename V, typename Arg>
inline void HeroTrySelect(V& v, ::dota::HeroId id, ::dota::CHero hero) {
  if constexpr (!std::is_same_v<Arg, ::dota::CHero>) {
    if (id == HeroIdOf<Arg>()) v = V::template Make<Arg>(Arg(hero.Id()));
  }
}

} // namespace detail_hero_match

// What: Runs the handler for the hero's dynamic type (heroes::Lion, ...),
// or the single mandatory CHero fallback when no typed branch matches.
// Low-level: the runtime name hash selects one handler argument type; the
// hero view is held in a SAM-92 Variant and run by the SAM-92 fn::Match.
// Cost: one verb per call; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read entities.
// Price: Cheap — one verb per call; no allocation, no locks.
// Source: —
// Since: —
template <typename... Hs>
inline auto Match(const ::dota::CHero &hero, Hs &&...hs) {
  static_assert((detail_hero_match::HeroHandlerOk<Hs>() && ...),
                "[SAM146-E02] fn::Match(hero, ...) handlers must be "
                "non-generic unary callables taking their hero by value or "
                "reference, e.g. [](heroes::Lion l) {...}");
  static_assert(
      ((detail_hero_match::HeroOrFallback<
           detail_hero_match::HeroArgT<std::decay_t<Hs>>>) && ...),
      "[SAM146-E03] fn::Match(hero, ...) handler argument must be "
      "a hero type with kHeroId (heroes::X) or the CHero fallback");
  static_assert(detail_hero_match::FallbackCount<Hs...>() == 1,
                "[SAM146-E01] fn::Match(hero, ...) needs exactly one "
                "fallback handler taking CHero, e.g. [](CHero h) {...}");
  static_assert(detail_hero_match::DistinctHeroIds<Hs...>(),
                "[SAM146-E04] fn::Match(hero, ...) has two handlers for the "
                "same hero type; keep one branch per hero");
  if constexpr (sizeof...(Hs) == 0) {
    return 0;  // Unreachable: [SAM146-E01] above needs one fallback.
  } else if constexpr (!detail_hero_match::HeroMatchValid<Hs...>) {
    return 0;  // Unreachable: one of the hints above fires first.
  } else {
    using HeroView =
        fn::Variant<detail_hero_match::HeroArgT<std::decay_t<Hs>>...>;
    HeroView view = HeroView::template Make<::dota::CHero>(hero);
    const ::dota::HeroId id = static_cast<::dota::HeroId>(hero.NameHash());
    (detail_hero_match::HeroTrySelect<
         HeroView, detail_hero_match::HeroArgT<std::decay_t<Hs>>>(
         view, id, hero),
     ...);
    return ::fn::Match(view, std::forward<Hs>(hs)...);
  }
}

} // namespace fn
