#pragma once

// SAM-141: handwritten buff vocabulary (codegen_v4.md §3.2).
//
// BuffKind / Dispel / State / StateSet and the Buff + AbilityWithApplies
// concepts. No strings, no macros, no RTTI, no exceptions; Direct and COFF
// (inline/constexpr only). Generated buffs (dota/generated/buffs.gen.hpp)
// carry kKind/kStates/kDispel/kSource only when the codegen facts exist —
// otherwise the member is absent ("no fact, no method", codegen_v4.md §1).

#include "dota/generated/domain_ids.gen.hpp"
#include "fn/enum_flags.hpp"
#include "fn/span.hpp"

#include <concepts>
#include <cstdint>

namespace dota {

// Buff or debuff: which side of the fight the modifier belongs to.
enum class BuffKind : uint8_t { Buff = 0, Debuff = 1 };

// How the modifier can be dispelled (SpellDispellableType of its source).
enum class Dispel : uint8_t { None = 0, Basic = 1, Strong = 2 };

// Unit states a buff can carry (task K4, all 13). Sleep/Fear/Taunt/Break have
// no Enum::ModifierState counterpart, so CNPC::States() never sets them —
// they still appear in generated kStates.
enum class State : uint8_t {
  Stunned = 0,
  Hexed = 1,
  Rooted = 2,
  Silenced = 3,
  Muted = 4,
  Disarmed = 5,
  Sleep = 6,
  Fear = 7,
  Taunt = 8,
  Break = 9,
  Invulnerable = 10,
  MagicImmune = 11,
  Invisible = 12,
};

// Bitset over State. kStates compare by value, so member order in the
// generated header does not matter.
struct StateSet {
  uint16_t mask = 0;

  constexpr StateSet() noexcept = default;
  constexpr explicit StateSet(uint16_t m) noexcept : mask(m) {}

  constexpr bool Has(State s) const noexcept {
    return (mask & static_cast<uint16_t>(1u << static_cast<uint8_t>(s))) != 0u;
  }
  constexpr StateSet &operator|=(State s) noexcept {
    mask |= static_cast<uint16_t>(1u << static_cast<uint8_t>(s));
    return *this;
  }
  constexpr StateSet &operator|=(StateSet o) noexcept {
    mask |= o.mask;
    return *this;
  }

  constexpr bool operator==(const StateSet &) const = default;
};

constexpr StateSet operator|(State a, State b) noexcept {
  StateSet s{};
  s |= a;
  s |= b;
  return s;
}
constexpr StateSet operator|(StateSet s, State b) noexcept {
  s |= b;
  return s;
}
constexpr StateSet operator|(State a, StateSet s) noexcept {
  s |= a;
  return s;
}
constexpr StateSet operator|(StateSet a, StateSet b) noexcept {
  a |= b;
  return a;
}

// Disabling states an ability can apply (K6, from K4 modifier facts: the
// ten CC states of `DISABLE_STATES`, ten bits, so the storage is 16-bit).
// Lives here (not ability_base.hpp) so CNPC::Disables() in entities.hpp can
// name it without an include cycle.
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

// A generated buff: a CModifier-derived value type with
// `static constexpr BuffId kId` (any form converting to BuffId).
template <typename T>
concept Buff = requires { { T::kId } -> std::convertible_to<BuffId>; };

// A generated ability/item with `static constexpr BuffId kApplies[]`
// (task K6): the buffs it applies. CNPC::Has<A> checks whether any of them
// is present on the unit. Excludes Buff (a type is never both).
template <typename T>
concept AbilityWithApplies = (!Buff<T>) && requires {
  { T::kApplies } -> std::convertible_to<fn::Span<const BuffId>>;
};

} // namespace dota
