#pragma once

// SAM-172 (plan_v3 D-06, O-20): constexpr ability and item traits.
//
// Traits read the generated `db::AbilitySpec` / `db::ItemSpec` tables:
// damage and target types, immunity piercing, channel, scepter/shard
// presence, item save kinds (dispel/reflect). They are the compile-time
// basis for target checks and CastableBy-style filters. Per-level numbers
// come from dota::values (ability_values.hpp), not from here.
// Header-only, constexpr-only, no CRT/STL containers, no exceptions.

#include "dota/ability_base.hpp"
#include "dota/generated/game_database.gen.hpp"

#include <concepts>
#include <cstdint>
#include <type_traits>

namespace dota::traits {

// What: map behavior flags to the targeting kind (mirrors the K6 generator rule).
// Low-level: none (pure over Enum::AbilityBehavior bits).
// Cost: O(1) bit tests; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — O(1) bit tests; free at runtime after const-eval.
// Source: —
// Since: —
constexpr Target TargetOf(Enum::AbilityBehavior behavior) noexcept {
  const uint64_t bits = static_cast<uint64_t>(behavior);
  const uint64_t unit =
      static_cast<uint64_t>(Enum::AbilityBehavior::UnitTarget);
  const uint64_t point = static_cast<uint64_t>(Enum::AbilityBehavior::Point);
  if ((bits & unit) != 0 && (bits & point) != 0) {
    return Target::PointOrUnit;
  }
  if ((bits & unit) != 0) {
    return Target::Unit;
  }
  if ((bits & point) != 0) {
    return Target::Point;
  }
  if ((bits & static_cast<uint64_t>(Enum::AbilityBehavior::Toggle)) != 0) {
    return Target::Toggle;
  }
  if ((bits & static_cast<uint64_t>(Enum::AbilityBehavior::NoTarget)) != 0) {
    return Target::NoTarget;
  }
  if ((bits & static_cast<uint64_t>(Enum::AbilityBehavior::Channelled)) != 0) {
    return Target::Channel;
  }
  return Target::Passive;
}

// What: generated spec row for an ability, nullptr when unknown.
// Low-level: none (pure over generated constexpr table).
// Cost: one constexpr binary search; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — one constexpr binary search; free at runtime after const-eval.
// Source: db::AbilitySpec
// Since: —
constexpr const db::AbilitySpec* SpecOf(AbilityId id) noexcept {
  return db::FindAbility(id);
}

// What: targeting kind of an ability; unknown ids read as Passive.
// Low-level: none (pure over generated constexpr table).
// Cost: one constexpr binary search; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — one constexpr binary search; free at runtime after const-eval.
// Source: —
// Since: —
constexpr Target TargetOfAbility(AbilityId id) noexcept {
  const db::AbilitySpec* spec = SpecOf(id);
  if (spec == nullptr) {
    return Target::Passive;
  }
  return TargetOf(spec->behavior);
}

// What: targeting kind of an item; unknown ids read as Passive.
// Low-level: none (pure over generated constexpr table).
// Cost: one constexpr binary search; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — one constexpr binary search; free at runtime after const-eval.
// Source: —
// Since: —
constexpr Target TargetOfItem(ItemId id) noexcept {
  const db::ItemSpec* spec = db::FindItem(id);
  if (spec == nullptr) {
    return Target::Passive;
  }
  return TargetOf(spec->behavior);
}

// What: true when the behavior flags accept a unit target.
// Low-level: none (pure over Enum::AbilityBehavior bits).
// Cost: O(1); free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — O(1); free at runtime after const-eval.
// Source: —
// Since: —
constexpr bool AcceptsUnitTarget(Enum::AbilityBehavior behavior) noexcept {
  return (static_cast<uint64_t>(behavior) &
          static_cast<uint64_t>(Enum::AbilityBehavior::UnitTarget)) != 0;
}

// What: true when the behavior flags accept a point target.
// Low-level: none (pure over Enum::AbilityBehavior bits).
// Cost: O(1); free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — O(1); free at runtime after const-eval.
// Source: —
// Since: —
constexpr bool AcceptsPointTarget(Enum::AbilityBehavior behavior) noexcept {
  return (static_cast<uint64_t>(behavior) &
          static_cast<uint64_t>(Enum::AbilityBehavior::Point)) != 0;
}

// What: damage type of an ability; unknown ids read as zero (no damage).
// Low-level: none (pure over generated constexpr table).
// Cost: one constexpr binary search; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Game
// Phase: —
// Price: Free — one constexpr binary search; free at runtime after const-eval.
// Source: offline fields::DamageType
// Since: —
constexpr Enum::DamageType DamageTypeOf(AbilityId id) noexcept {
  const db::AbilitySpec* spec = SpecOf(id);
  if (spec == nullptr) {
    return static_cast<Enum::DamageType>(0);
  }
  return spec->damage_type;
}

// What: true when the ability pierces spell immunity; false when unknown.
// Low-level: none (pure over generated constexpr table).
// Cost: one constexpr binary search; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — one constexpr binary search; free at runtime after const-eval.
// Source: —
// Since: —
constexpr bool PiercesImmunityOf(AbilityId id) noexcept {
  const db::AbilitySpec* spec = SpecOf(id);
  return spec != nullptr && spec->pierces_immunity;
}

// What: true when the ability is channelled; false when unknown.
// Low-level: none (pure over generated constexpr table).
// Cost: one constexpr binary search; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — one constexpr binary search; free at runtime after const-eval.
// Source: —
// Since: —
constexpr bool IsChannelledAbility(AbilityId id) noexcept {
  const db::AbilitySpec* spec = SpecOf(id);
  return spec != nullptr && spec->is_channel;
}

// What: true when the ability has an Aghanim's Scepter upgrade; false when unknown.
// Low-level: none (pure over generated constexpr table).
// Cost: one constexpr binary search; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — one constexpr binary search; free at runtime after const-eval.
// Source: —
// Since: —
constexpr bool HasScepterUpgradeOf(AbilityId id) noexcept {
  const db::AbilitySpec* spec = SpecOf(id);
  return spec != nullptr && spec->has_scepter;
}

// What: true when the ability has an Aghanim's Shard upgrade; false when unknown.
// Low-level: none (pure over generated constexpr table).
// Cost: one constexpr binary search; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — one constexpr binary search; free at runtime after const-eval.
// Source: —
// Since: —
constexpr bool HasShardUpgradeOf(AbilityId id) noexcept {
  const db::AbilitySpec* spec = SpecOf(id);
  return spec != nullptr && spec->has_shard;
}

// What: true when the item carries the given save kind (dispel/reflect/immune).
// Low-level: none (pure over generated constexpr table).
// Cost: one constexpr binary search; free at runtime after const-eval.
// Thread: any (no shared state).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Free — one constexpr binary search; free at runtime after const-eval.
// Source: —
// Since: —
constexpr bool ItemSavesAs(ItemId id, Enum::SaveKind kind) noexcept {
  const db::ItemSpec* spec = db::FindItem(id);
  if (spec == nullptr) {
    return false;
  }
  return (static_cast<uint32_t>(spec->save_kinds) &
          static_cast<uint32_t>(kind)) != 0;
}

// Ability classes expose their compile-time id as A::kId; these concepts
// turn the trait predicates into CastableBy-style target filters.
template <typename A>
concept AbilityClass = requires {
  { A::kId } -> std::convertible_to<AbilityId>;
};

// What: concept for abilities that accept a unit target (CastableBy-unit filter).
// Low-level: none (pure over generated constexpr table).
// Cost: compile time only.
// Thread: any (no shared state).
template <typename A>
concept UnitTargetAbility =
    AbilityClass<A> && (TargetOfAbility(A::kId) == Target::Unit ||
                        TargetOfAbility(A::kId) == Target::PointOrUnit);

// What: concept for abilities that accept a point target (CastableBy-point filter).
// Low-level: none (pure over generated constexpr table).
// Cost: compile time only.
// Thread: any (no shared state).
template <typename A>
concept PointTargetAbility =
    AbilityClass<A> && (TargetOfAbility(A::kId) == Target::Point ||
                        TargetOfAbility(A::kId) == Target::PointOrUnit);

// What: concept for no-target abilities (CastableBy-none filter).
// Low-level: none (pure over generated constexpr table).
// Cost: compile time only.
// Thread: any (no shared state).
template <typename A>
concept NoTargetAbility =
    AbilityClass<A> && TargetOfAbility(A::kId) == Target::NoTarget;

}  // namespace dota::traits

// Trait proofs: behavior mapping, damage types, immunity, channel, upgrades.
// Pure behavior kinds (no game data): every TargetOf branch is pinned.
static_assert(dota::traits::TargetOf(dota::Enum::AbilityBehavior::Point) ==
              dota::Target::Point);
static_assert(dota::traits::TargetOf(dota::Enum::AbilityBehavior::UnitTarget) ==
              dota::Target::Unit);
static_assert(dota::traits::TargetOf(dota::Enum::AbilityBehavior::Toggle) ==
              dota::Target::Toggle);
static_assert(dota::traits::TargetOf(dota::Enum::AbilityBehavior::NoTarget) ==
              dota::Target::NoTarget);
static_assert(dota::traits::TargetOf(dota::Enum::AbilityBehavior::Channelled) ==
              dota::Target::Channel);
static_assert(dota::traits::TargetOf(dota::Enum::AbilityBehavior::None) ==
              dota::Target::Passive);
static_assert(dota::traits::TargetOfAbility(dota::AbilityId::LionImpale) ==
              dota::Target::PointOrUnit);
static_assert(dota::traits::TargetOfAbility(dota::AbilityId::LionFingerOfDeath) ==
              dota::Target::Unit);
static_assert(dota::traits::TargetOfAbility(dota::AbilityId::LionManaDrain) ==
              dota::Target::Unit);
static_assert(dota::traits::DamageTypeOf(dota::AbilityId::LionImpale) ==
              dota::Enum::DamageType::Magical);
static_assert(dota::traits::DamageTypeOf(dota::AbilityId::LionVoodoo) ==
              static_cast<dota::Enum::DamageType>(0));
static_assert(dota::traits::PiercesImmunityOf(dota::AbilityId::BatriderFlamingLasso));
static_assert(!dota::traits::PiercesImmunityOf(dota::AbilityId::LionFingerOfDeath));
static_assert(!dota::traits::PiercesImmunityOf(dota::AbilityId::LionImpale));
static_assert(dota::traits::IsChannelledAbility(dota::AbilityId::LionManaDrain));
static_assert(!dota::traits::IsChannelledAbility(dota::AbilityId::LionVoodoo));
static_assert(dota::traits::HasScepterUpgradeOf(dota::AbilityId::LionFingerOfDeath));
static_assert(!dota::traits::HasScepterUpgradeOf(dota::AbilityId::LionImpale));
static_assert(dota::traits::HasShardUpgradeOf(dota::AbilityId::LionManaDrain));
static_assert(dota::traits::AcceptsUnitTarget(
    dota::Enum::AbilityBehavior::UnitTarget | dota::Enum::AbilityBehavior::AoE));
static_assert(!dota::traits::AcceptsPointTarget(
    dota::Enum::AbilityBehavior::UnitTarget));
static_assert(dota::traits::ItemSavesAs(dota::ItemId::EulsScepter,
                                        dota::Enum::SaveKind::DispelBasic));
static_assert(!dota::traits::ItemSavesAs(dota::ItemId::EulsScepter,
                                         dota::Enum::SaveKind::DispelStrong));
