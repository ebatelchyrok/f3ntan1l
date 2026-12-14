#pragma once

// HeroOf<Derived, HeroId> (SAM-144/К8): shared hero logic lives here once,
// keyed by the constexpr db::kHeroes/kHeroRoles tables. Generated heroes
// keep only their ability getters, schema fields and `using Base::Base`.

#include "dota/core_entities.hpp"
#include "fn/enum_flags.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <tuple>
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

// fn::Match over a hero handle (SAM-146/К12b): the same name and the same
// common-result rule as the SAM-92 Match over Option/Result/Variant, not a
// second mechanism. Every handler takes its hero type by value or const-ref
// (heroes::Lion, ...); exactly one handler takes CHero as the fallback.
// Dispatch compares the runtime name hash against each handler type's
// kHeroId, so there is no RTTI and no vtable.
namespace fn {

namespace detail_hero_match {

// Decayed first parameter of a unary callable's operator(). The primary is
// void so malformed handlers (generic `auto` params, nullary lambdas) stay
// well-formed here and hit [SAM146-E02] in Match instead of a hard error.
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

template <typename H>
concept UnaryHeroCallable =
    !std::is_void_v<HeroArgT<H>>;

// One branch's result, defaulting to int for malformed handlers so the
// Match return type stays valid and the [SAM146-E02] hint fires in the body.
template <typename H, bool Ok = UnaryHeroCallable<H>> struct BranchRet {
  using type = int;
};
template <typename H> struct BranchRet<H, true> {
  using type = std::invoke_result_t<H, HeroArgT<std::decay_t<H>> &>;
};
template <typename H> using BranchRetT = typename BranchRet<H>::type;

template <typename A>
concept HeroOrFallback =
    std::is_same_v<A, ::dota::CHero> || requires { A::kHeroId; };

template <typename... Hs> constexpr size_t FallbackCount() {
  return (0u + ... +
          (std::is_same_v<HeroArgT<std::decay_t<Hs>>, ::dota::CHero> ? 1u
                                                                    : 0u));
}

// HeroId per handler (HeroId{} for the CHero fallback and for malformed
// handlers, so only well-formed typed branches take part in the check).
template <typename A> constexpr ::dota::HeroId HeroIdOf() {
  if constexpr (std::is_same_v<A, ::dota::CHero> || std::is_void_v<A>)
    return ::dota::HeroId{};
  else
    return A::kHeroId;
}

template <typename... Hs> constexpr bool DistinctHeroIds() {
  constexpr ::dota::HeroId kIds[] = {
      HeroIdOf<HeroArgT<std::decay_t<Hs>>>()...};
  for (size_t i = 0; i < sizeof...(Hs); ++i)
    for (size_t j = i + 1; j < sizeof...(Hs); ++j)
      if (kIds[i] != ::dota::HeroId{} && kIds[i] == kIds[j])
        return false;
  return true;
}

template <typename... Hs> constexpr size_t FallbackIndex() {
  constexpr bool kIsFb[] = {
      std::is_same_v<HeroArgT<std::decay_t<Hs>>, ::dota::CHero>...};
  for (size_t i = 0; i < sizeof...(Hs); ++i)
    if (kIsFb[i])
      return i;
  return sizeof...(Hs);
}

// Ordered scan over the handler tuple: the first typed handler whose kHeroId
// matches runs; otherwise the fallback at Fb runs. Recursion over indices
// keeps the fallback at any position.
template <typename Ret, typename Tuple, size_t I, size_t N, size_t Fb>
inline Ret HeroMatchRun(::dota::HeroId id, ::dota::CHero hero, Tuple &t) {
  if constexpr (I < N) {
    using Arg = HeroArgT<std::decay_t<std::tuple_element_t<I, Tuple>>>;
    if constexpr (I != Fb) {
      if (id == Arg::kHeroId) {
        if constexpr (std::is_void_v<Ret>) {
          std::get<I>(t)(Arg(hero.Id()));
          return;
        } else {
          return static_cast<Ret>(std::get<I>(t)(Arg(hero.Id())));
        }
      }
    }
    if constexpr (I + 1 < N) {
      return HeroMatchRun<Ret, Tuple, I + 1, N, Fb>(id, hero, t);
    } else if constexpr (std::is_void_v<Ret>) {
      std::get<Fb>(t)(hero);
      return;
    } else {
      return static_cast<Ret>(std::get<Fb>(t)(hero));
    }
  } else if constexpr (!std::is_void_v<Ret>) {
    // Unreachable: Match requires exactly one fallback, hence N >= 1.
    return Ret{};
  }
}

} // namespace detail_hero_match

// What: Runs the handler for the hero's dynamic type (heroes::Lion, ...),
// or the single mandatory CHero fallback when no typed branch matches.
// Low-level: one runtime-name-hash read, compared against each handler's
// kHeroId; handlers run inline, no allocation, no verbs besides the hash.
// Cost: one verb per call; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
template <typename... Hs>
inline auto Match(const ::dota::CHero &hero, Hs &&...hs)
    -> std::common_type_t<detail_hero_match::BranchRetT<Hs>...> {
  using namespace detail_hero_match;
  static_assert((UnaryHeroCallable<Hs> && ...),
                "[SAM146-E02] fn::Match(hero, ...) handlers must be "
                "non-generic unary callables, e.g. [](heroes::Lion l) {...}");
  static_assert(((HeroOrFallback<HeroArgT<std::decay_t<Hs>>>) && ...),
                "[SAM146-E03] fn::Match(hero, ...) handler argument must be "
                "a hero type with kHeroId (heroes::X) or the CHero fallback");
  static_assert(FallbackCount<Hs...>() == 1,
                "[SAM146-E01] fn::Match(hero, ...) needs exactly one "
                "fallback handler taking CHero, e.g. [](CHero h) {...}");
  static_assert(DistinctHeroIds<Hs...>(),
                "[SAM146-E04] fn::Match(hero, ...) has two handlers for the "
                "same hero type; keep one branch per hero");
  using Ret = std::common_type_t<BranchRetT<Hs>...>;
  constexpr size_t kFb = FallbackIndex<Hs...>();
  const ::dota::HeroId id = static_cast<::dota::HeroId>(hero.NameHash());
  auto refs = std::forward_as_tuple(std::forward<Hs>(hs)...);
  return HeroMatchRun<Ret, decltype(refs), 0, sizeof...(Hs), kFb>(id, hero,
                                                                 refs);
}

} // namespace fn
