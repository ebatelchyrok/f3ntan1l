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

// Hierarchical status tag (plan_v3 A-07): a StateSet view with named groups.
// `Status::Disabled` covers every crowd-control state at once, so
// `unit.Has(Tag::Disabled)` (see CNPC::Has(Tag)) is one call for the whole
// class. Tag is a distinct type so it never collides with Has(State),
// Has<Buff> or Has<AbilityWithApplies>.
struct Tag {
  StateSet mask{};

  constexpr Tag() noexcept = default;
  constexpr explicit Tag(State s) noexcept : mask() { mask |= s; }
  constexpr explicit Tag(StateSet m) noexcept : mask(m) {}

  constexpr bool operator==(const Tag &) const noexcept = default;

  // Issue spelling t.Has(Tag::Disabled) for the canonical Status::Disabled.
  static const Tag Disabled;
};

constexpr Tag operator|(Tag a, Tag b) noexcept {
  return Tag{a.mask | b.mask};
}
constexpr Tag operator|(Tag a, State b) noexcept {
  StateSet m = a.mask;
  m |= b;
  return Tag{m};
}
constexpr Tag operator|(State a, Tag b) noexcept { return b | a; }

// Named tag hierarchy (plan_v3 A-07: Status.Disabled.Stun). Single-state tags
// mirror State one-to-one; Disabled is the crowd-control class (stun, hex,
// root, silence, mute, disarm, sleep, fear, taunt). Break/invisibility/
// invulnerability/magic-immunity are states, not crowd control.
// Coverage note: Sleep/Fear/Taunt/Break have no ModifierState counterpart,
// so the live state verbs never report them today; they resolve only through
// the kCodedTags table once codegen carries their kStates facts (today the
// table covers the hex class: Disarmed/Hexed/Silenced). Has(Tag) answers
// from what the engine exposes, not from the Disabled spelling alone.
namespace Status {
inline constexpr Tag Stunned{State::Stunned};
inline constexpr Tag Hexed{State::Hexed};
inline constexpr Tag Rooted{State::Rooted};
inline constexpr Tag Silenced{State::Silenced};
inline constexpr Tag Muted{State::Muted};
inline constexpr Tag Disarmed{State::Disarmed};
inline constexpr Tag Sleep{State::Sleep};
inline constexpr Tag Fear{State::Fear};
inline constexpr Tag Taunt{State::Taunt};
inline constexpr Tag Break{State::Break};
inline constexpr Tag Invulnerable{State::Invulnerable};
inline constexpr Tag MagicImmune{State::MagicImmune};
inline constexpr Tag Invisible{State::Invisible};
inline constexpr Tag Disabled = Stunned | Hexed | Rooted | Silenced | Muted |
                                Disarmed | Sleep | Fear | Taunt;
} // namespace Status

inline const Tag Tag::Disabled = Status::Disabled;

namespace tags_detail {
// Modifier facts the codegen carries today (buffs.gen.hpp kStates): exactly
// the buffs below. CNPC::Has(Tag) consults this table in addition to the live
// state verbs, so states applied by modifiers with no ModifierState
// counterpart (Sleep/Fear/Taunt/Break class) still resolve when the codegen
// learns them.
// shortcut: hand-synced with codegen; when kStates facts grow, extend this
// table (tags.hpp static_asserts every entry against modifiers::*::kStates).
struct CodedTag {
  BuffId id;
  StateSet states;
};
inline constexpr CodedTag kCodedTags[] = {
    {BuffId::Modifier_SheepstickDebuff, State::Disarmed | State::Hexed | State::Silenced},
    {BuffId::Modifier_LionVoodoo, StateSet{} | State::Hexed},
};
// Union of every state the kCodedTags rows resolve (hand-synced with the
// rows above; tags.hpp static_asserts each row against modifiers::*::kStates).
// shortcut: when codegen facts grow, extend the rows and this union together.
inline constexpr StateSet kCodedStates =
    State::Disarmed | State::Hexed | State::Silenced;
} // namespace tags_detail

namespace state_sources_detail {
// Reference source buff for every unit State (plan_v3 B5-1: unit.Why):
// which modifier explains the state, plus its dispel level only when known
// (known_dispel; empty means "unproven", so call sites fail closed instead
// of asserting an uncertain game fact).
// shortcut: hand-picked canonical buffs; when codegen carries kStates for
// more buffs, prefer the generated BuffOf facts and pin every known dispel
// here against Derived::kDispel the way tags.hpp pins kCodedTags.
struct StateSourceRow {
  BuffId id;
  StateSet states;
  bool known_dispel = false;
  Dispel dispel = Dispel::None;
};
inline constexpr StateSourceRow kStateSources[] = {
    {BuffId::Modifier_Stunned, StateSet{} | State::Stunned},
    {BuffId::Modifier_SheepstickDebuff,
     State::Disarmed | State::Hexed | State::Silenced, true, Dispel::Strong},
    {BuffId::Modifier_LionVoodoo, StateSet{} | State::Hexed, true,
     Dispel::Strong},
    {BuffId::Modifier_Rooted, StateSet{} | State::Rooted},
    {BuffId::Modifier_OrchidMalevolenceDebuff, StateSet{} | State::Silenced},
    {BuffId::Modifier_NightStalkerCripplingFear, StateSet{} | State::Muted},
    {BuffId::Modifier_HeavensHalberdDebuff, StateSet{} | State::Disarmed},
    {BuffId::Modifier_BaneNightmare, StateSet{} | State::Sleep},
    {BuffId::Modifier_NevermoreRequiemFear, StateSet{} | State::Fear},
    {BuffId::Modifier_AxeBerserkersCall, StateSet{} | State::Taunt},
    {BuffId::Modifier_SilverEdgeDebuff, StateSet{} | State::Break},
    {BuffId::Modifier_EulCyclone, StateSet{} | State::Invulnerable},
    {BuffId::Modifier_MagicImmune, StateSet{} | State::MagicImmune},
    {BuffId::Modifier_ItemGlimmerCapeFade, StateSet{} | State::Invisible},
};

// What: reference source row for a buff id, or null when no row names it.
// Low-level: linear scan of kStateSources; pure header code.
// Cost: no allocation, no verbs, no locks; O(rows) comparisons.
// Thread: any thread, any tick phase.
// Unit: —
// Thread level: Any
// Phase: any thread, any tick phase.
// Price: Costly — no allocation, no verbs, no locks; O(rows) comparisons.
// Source: —
// Since: —
inline constexpr const StateSourceRow *FindStateSource(BuffId id) noexcept {
  for (const auto &row : kStateSources) {
    if (row.id == id)
      return &row;
  }
  return nullptr;
}

// What: states the reference row attributes to a buff (empty when unknown).
// Low-level: FindStateSource; pure header code.
// Cost: no allocation, no verbs, no locks.
// Thread: any thread, any tick phase.
// Unit: —
// Thread level: Any
// Phase: any thread, any tick phase.
// Price: Costly — no allocation, no verbs, no locks.
// Source: —
// Since: —
inline constexpr StateSet SourceStates(BuffId id) noexcept {
  const StateSourceRow *row = FindStateSource(id);
  return row ? row->states : StateSet{};
}
} // namespace state_sources_detail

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
