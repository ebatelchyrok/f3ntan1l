#pragma once

// AbilityOf<Derived, Target::X> (SAM-143/К6): targeting lives in the type.
// The generated ability classes derive from AbilityOf instead of the raw
// C* bases; the Cast surface is exactly what the target kind allows, so a
// CastOn on a no-target spell fails at the call site, not in the game.
// The C* bases in core_entities.hpp stay the single implementation home
// (no logic duplicated here); AutoCast and VectorTarget keep their direct
// bases: Target has no spelling for them.

#include "dota/core_entities.hpp"
#include "dota/orders.hpp"
#include "fn/enum_flags.hpp"
#include "fn/span.hpp"

#include <concepts>
#include <cstdint>
#include <type_traits>

namespace dota {

// Targeting kind, derived from AbilityBehavior by the generator (K6).
enum class Target : uint8_t {
    NoTarget = 0,
    Unit,
    Point,
    PointOrUnit,
    Toggle,
    Passive,
    Channel, // channelled with no other targeting (IsChannelling() on the base)
};

// Ability roles as one bitset (K6): replaces the five kIs* bools, which
// stay as deprecated snapshots for one release.
enum class AbilityTrait : uint8_t {
    None = 0,
    Nuke = 1 << 0,
    Disable = 1 << 1,
    Shield = 1 << 2,
    HealthRestore = 1 << 3,
    ManaRestore = 1 << 4,
};
using AbilityTraits = fn::EnumFlags<AbilityTrait>;

// The task form is `AbilityTrait::Nuke | AbilityTrait::Disable`: scoped
// enums have no builtin `|`, so these two free operators complete the
// spelling (fn::EnumFlags already covers flags-to-flags).
constexpr AbilityTraits operator|(AbilityTrait a, AbilityTrait b) noexcept {
    return AbilityTraits{a} | AbilityTraits{b};
}
constexpr AbilityTraits operator&(AbilityTrait a, AbilityTrait b) noexcept {
    return AbilityTraits{a} & AbilityTraits{b};
}

// Disabling states an ability can apply (K6, from K4 modifier facts: the
// ten CC states of `DISABLE_STATES`, ten bits, so the storage is 16-bit).
enum class Disable : uint16_t {
    None = 0,
    Stun = 1 << 0,
    Hex = 1 << 1,
    Root = 1 << 2,
    Silence = 1 << 3,
    Mute = 1 << 4,
    Disarm = 1 << 5,
    Sleep = 1 << 6,
    Fear = 1 << 7,
    Taunt = 1 << 8,
    Break = 1 << 9,
};
using DisableSet = fn::EnumFlags<Disable>;

constexpr DisableSet operator|(Disable a, Disable b) noexcept {
    return DisableSet{a} | DisableSet{b};
}
constexpr DisableSet operator&(Disable a, Disable b) noexcept {
    return DisableSet{a} & DisableSet{b};
}

// Base selector: each spelling reuses one C* implementation base.
template <typename Derived, Target T>
struct AbilityOf;

template <typename Derived>
struct AbilityOf<Derived, Target::NoTarget> : CNoTargetAbility {
    using CNoTargetAbility::CNoTargetAbility;

    void Cast(orders::OrderOpts opts = {}) const noexcept {
        SubmitOrder(OrderType::CastNoTarget, {}, {},
                    opts.queue, static_cast<int32_t>(opts.prio.value_or(
                                        Enum::OrderPriority::StandardCast)));
    }
};

template <typename Derived>
struct AbilityOf<Derived, Target::Unit> : CTargetedUnitAbility {
    using CTargetedUnitAbility::CTargetedUnitAbility;

    // Narrowed surface (K6): only CastOn targets a unit. Declaring CastOn
    // hides the base CastOn spellings, but the name Cast is untouched, so
    // the CAbilityBase Cast overloads would leak; they are closed here.
    void Cast(bool = false) const noexcept = delete;
    void Cast(Enum::OrderPriority, bool = false) const noexcept = delete;
    void Cast(WorldPos, bool = false) const noexcept = delete;
    void Cast(WorldPos, Enum::OrderPriority, bool = false) const noexcept = delete;
    void Cast(const CNPC &, bool = false) const noexcept = delete;
    void Cast(const CNPC &, Enum::OrderPriority, bool = false) const noexcept = delete;

    void CastOn(const CNPC &target, orders::OrderOpts opts = {}) const noexcept {
        SubmitOrder(OrderType::CastTarget, target.Id(),
                    Vec3{target.Pos().ValueOr(Vector{})},
                    opts.queue, static_cast<int32_t>(opts.prio.value_or(
                                        Enum::OrderPriority::StandardCast)));
    }
};

template <typename Derived>
struct AbilityOf<Derived, Target::Point> : CTargetedPointAbility {
    using CTargetedPointAbility::CTargetedPointAbility;

    // Narrowed surface (K6): only CastAt targets a point; the CAbilityBase
    // Cast overloads sharing no name with CastAt would leak, closed here.
    void Cast(bool = false) const noexcept = delete;
    void Cast(Enum::OrderPriority, bool = false) const noexcept = delete;
    void Cast(WorldPos, bool = false) const noexcept = delete;
    void Cast(WorldPos, Enum::OrderPriority, bool = false) const noexcept = delete;
    void Cast(const CNPC &, bool = false) const noexcept = delete;
    void Cast(const CNPC &, Enum::OrderPriority, bool = false) const noexcept = delete;

    void CastAt(WorldPos pos, orders::OrderOpts opts = {}) const noexcept {
        SubmitOrder(OrderType::CastPosition, {}, Vec3{pos.x, pos.y, pos.z},
                    opts.queue, static_cast<int32_t>(opts.prio.value_or(
                                        Enum::OrderPriority::StandardCast)));
    }
};

template <typename Derived>
struct AbilityOf<Derived, Target::PointOrUnit> : CTargetedPointOrUnitAbility {
    using CTargetedPointOrUnitAbility::CTargetedPointOrUnitAbility;

    void Cast(orders::OrderOpts opts = {}) const noexcept {
        SubmitOrder(OrderType::CastNoTarget, {}, {},
                    opts.queue, static_cast<int32_t>(opts.prio.value_or(
                                        Enum::OrderPriority::StandardCast)));
    }
    void CastOn(const CNPC &target, orders::OrderOpts opts = {}) const noexcept {
        SubmitOrder(OrderType::CastTarget, target.Id(),
                    Vec3{target.Pos().ValueOr(Vector{})},
                    opts.queue, static_cast<int32_t>(opts.prio.value_or(
                                        Enum::OrderPriority::StandardCast)));
    }
    void CastAt(WorldPos pos, orders::OrderOpts opts = {}) const noexcept {
        SubmitOrder(OrderType::CastPosition, {}, Vec3{pos.x, pos.y, pos.z},
                    opts.queue, static_cast<int32_t>(opts.prio.value_or(
                                        Enum::OrderPriority::StandardCast)));
    }
};

template <typename Derived>
struct AbilityOf<Derived, Target::Toggle> : CToggleAbility {
    using CToggleAbility::CToggleAbility;

    // Narrowed surface (K6): only Toggle; the CAbilityBase Cast
    // overloads sharing no name with Toggle would leak, closed here.
    void Cast(bool = false) const noexcept = delete;
    void Cast(Enum::OrderPriority, bool = false) const noexcept = delete;
    void Cast(WorldPos, bool = false) const noexcept = delete;
    void Cast(WorldPos, Enum::OrderPriority, bool = false) const noexcept = delete;
    void Cast(const CNPC &, bool = false) const noexcept = delete;
    void Cast(const CNPC &, Enum::OrderPriority, bool = false) const noexcept = delete;

    void Toggle(orders::OrderOpts opts = {}) const noexcept {
        SubmitOrder(OrderType::CastToggle, {}, {},
                    opts.queue, static_cast<int32_t>(opts.prio.value_or(
                                        Enum::OrderPriority::StandardCast)));
    }
};

template <typename Derived>
struct AbilityOf<Derived, Target::Passive> : CAbilityBase {
    using CAbilityBase::CAbilityBase;

    // Narrowed surface (K6): a passive never casts; every CAbilityBase
    // Cast spelling is closed so a cast call fails at the call site.
    void Cast(bool = false) const noexcept = delete;
    void Cast(Enum::OrderPriority, bool = false) const noexcept = delete;
    void Cast(WorldPos, bool = false) const noexcept = delete;
    void Cast(WorldPos, Enum::OrderPriority, bool = false) const noexcept = delete;
    void Cast(const CNPC &, bool = false) const noexcept = delete;
    void Cast(const CNPC &, Enum::OrderPriority, bool = false) const noexcept = delete;
};

template <typename Derived>
struct AbilityOf<Derived, Target::Channel> : CNoTargetAbility {
    using CNoTargetAbility::CNoTargetAbility;

    void Cast(orders::OrderOpts opts = {}) const noexcept {
        SubmitOrder(OrderType::CastNoTarget, {}, {},
                    opts.queue, static_cast<int32_t>(opts.prio.value_or(
                                        Enum::OrderPriority::StandardCast)));
    }
};

// Handle-only wrappers must stay 8 bytes (AGENTS.md §4): one probe per
// Target value, since the bases differ.
namespace detail {
struct AbilityOfProbeNoTarget : AbilityOf<AbilityOfProbeNoTarget, Target::NoTarget> {};
struct AbilityOfProbeUnit : AbilityOf<AbilityOfProbeUnit, Target::Unit> {};
struct AbilityOfProbePoint : AbilityOf<AbilityOfProbePoint, Target::Point> {};
struct AbilityOfProbePointOrUnit : AbilityOf<AbilityOfProbePointOrUnit, Target::PointOrUnit> {};
struct AbilityOfProbeToggle : AbilityOf<AbilityOfProbeToggle, Target::Toggle> {};
struct AbilityOfProbePassive : AbilityOf<AbilityOfProbePassive, Target::Passive> {};
struct AbilityOfProbeChannel : AbilityOf<AbilityOfProbeChannel, Target::Channel> {};
} // namespace detail
static_assert(sizeof(detail::AbilityOfProbeNoTarget) == sizeof(Handle));
static_assert(sizeof(detail::AbilityOfProbeUnit) == sizeof(Handle));
static_assert(sizeof(detail::AbilityOfProbePoint) == sizeof(Handle));
static_assert(sizeof(detail::AbilityOfProbePointOrUnit) == sizeof(Handle));
static_assert(sizeof(detail::AbilityOfProbeToggle) == sizeof(Handle));
static_assert(sizeof(detail::AbilityOfProbePassive) == sizeof(Handle));
static_assert(sizeof(detail::AbilityOfProbeChannel) == sizeof(Handle));
static_assert(std::is_trivially_copyable_v<detail::AbilityOfProbeUnit>);
static_assert(!std::is_polymorphic_v<detail::AbilityOfProbeUnit>);

namespace abilities {

// Semantic concepts (K6): generic code constrains on what a spell does,
// not on its name. Each concept holds from the generated kTraits/kDisables
// data or from the presence of the semantic Special method, so a missing
// meaning is a readable concept failure instead of a silent zero (SAM-114
// has no dedicated mechanism yet: the Require* helpers below phrase the
// failure as a plain sentence).
template <typename A>
concept HasAbilityData = requires {
    A::kTraits;
    A::kDisables;
    A::kApplies;
};

template <typename A>
concept IsNuke =
    (HasAbilityData<A> && A::kTraits.Has(AbilityTrait::Nuke)) ||
    requires(const A &a) {
        { a.Damage() } -> std::convertible_to<Damage>;
    };

template <typename A>
concept Stuns =
    (HasAbilityData<A> && A::kDisables.Has(Disable::Stun)) ||
    requires(const A &a) {
        { a.StunDuration() } -> std::convertible_to<Duration>;
    };

template <typename A>
concept Heals =
    (HasAbilityData<A> && A::kTraits.Has(AbilityTrait::HealthRestore)) ||
    requires(const A &a) {
        { a.HealAmount() } -> std::convertible_to<Health>;
    };

template <typename A>
concept HasAoE =
    requires(const A &a) { a.AoERadius(); } ||
    requires(const A &a) { a.Radius(); } ||
    requires(const A &a) { a.Width(); };

template <typename A>
concept Disables =
    (HasAbilityData<A> &&
     (A::kTraits.Has(AbilityTrait::Disable) || A::kDisables.Has(Disable::Stun) ||
      A::kDisables.Has(Disable::Hex) || A::kDisables.Has(Disable::Root) ||
      A::kDisables.Has(Disable::Silence) || A::kDisables.Has(Disable::Mute) ||
      A::kDisables.Has(Disable::Disarm) || A::kDisables.Has(Disable::Sleep) ||
      A::kDisables.Has(Disable::Fear) || A::kDisables.Has(Disable::Taunt) ||
      A::kDisables.Has(Disable::Break))) ||
    Stuns<A> || requires(const A &a) {
        { a.HexDuration() } -> std::convertible_to<Duration>;
    };

// Readable failure phrasing (SAM-114 stand-in): instantiate in generic code
// to fail with a sentence instead of a constraint dump.
// What: fails compilation with a sentence when A has no stun.
// Low-level: static_assert over the Stuns<A> concept.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
template <typename A>
constexpr void RequireStuns() noexcept {
    static_assert(Stuns<A>, "ability does not stun: no StunDuration() and no Stun in kDisables");
}

// What: fails compilation with a sentence when A has no heal.
// Low-level: static_assert over the Heals<A> concept.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
template <typename A>
constexpr void RequireHeals() noexcept {
    static_assert(Heals<A>, "ability does not heal: no HealAmount() and no HealthRestore in kTraits");
}

// What: fails compilation with a sentence when A has no area shape.
// Low-level: static_assert over the HasAoE<A> concept.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
template <typename A>
constexpr void RequireAoE() noexcept {
    static_assert(HasAoE<A>, "ability has no area: no AoERadius()/Radius()/Width()");
}

// What: fails compilation with a sentence when A has no disable.
// Low-level: static_assert over the Disables<A> concept.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
template <typename A>
constexpr void RequireDisables() noexcept {
    static_assert(Disables<A>, "ability does not disable: kDisables is empty and no stun/hex method");
}

// What: fails compilation with a sentence when A is not a nuke.
// Low-level: static_assert over the IsNuke<A> concept.
// Cost: compile time only, no runtime code.
// Thread: any; constant-evaluated.
template <typename A>
constexpr void RequireNuke() noexcept {
    static_assert(IsNuke<A>, "ability is not a nuke: no Nuke in kTraits and no Damage()");
}

} // namespace abilities

} // namespace dota
