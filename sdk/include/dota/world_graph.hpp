#pragma once

// SAM-215 [plan v3 B5-1]: the world as a typed graph.
//
// Nodes are the domain objects every plugin already handles (units,
// abilities, items, modifiers); edges are the typed relations between
// them (owns, applied-by, parent-of). No new ABI: every traversal lowers
// to the existing NPC_*/Modifier_*/Ability_* verbs, so graph walks work
// identically in Direct DLL and CRT-free COFF .obj builds. Traversals
// start from dota::q queries (g.Heroes()/Units()/...) and stay read-only:
// the graph never issues orders or mutates state.
//
// Zero-Hardcode, Dual-Backend, COFF-pure (AGENTS.md sections 2-3):
// handles, typed enum ids and fn::Option only; no exceptions/RTTI/STL
// allocators, no statics, everything noexcept. No macros (AGENTS.md
// section 5). Nodes are trivially copyable aggregates (AGENTS.md
// section 4).

#include "dota/buff_types.hpp"
#include "dota/entities.hpp"
#include "dota/enum_strings.hpp"
#include "dota/generated/buffs.gen.hpp"
#include "dota/generated/game_database.gen.hpp"
#include "dota/generated/game_database_heroes.gen.hpp"
#include "dota/tags.hpp"

#include <cstddef>
#include <cstdint>
#include <span>
#include <type_traits>

namespace dota::graph {

// Graph node classes (plan_v3 O-02). Unit covers heroes, creeps,
// neutrals, summons, illusions, buildings, couriers and wards.
enum class NodeKind : uint8_t {
  Unknown = 0,
  Unit = 1,
  Ability = 2,
  Item = 3,
  Modifier = 4,
  Player = 5,
  Team = 6,
  MapObject = 7,
  Projectile = 8,
  Match = 9,
};

// Typed graph edges (plan_v3 O-02): unit owns abilities/items/modifiers,
// a modifier is applied by a caster from an ability onto a parent unit,
// an ability/item is owned by a unit and sits in an inventory slot.
enum class EdgeKind : uint8_t {
  Unknown = 0,
  HasAbility = 1,
  HasItem = 2,
  HasModifier = 3,
  CastBy = 4,
  CreatedBy = 5,
  ParentOf = 6,
  OwnedBy = 7,
  SlottedIn = 8,
};

// One graph node: an 8-byte entity handle plus what it is (kind) and
// which dump entity it is (type hash: runtime name hash for live
// entities, typed enum hash for catalog rows). Aggregate, trivially
// copyable, no vtable (AGENTS.md section 4).
struct Node {
  Handle id{};
  NodeKind kind = NodeKind::Unknown;
  Hash32 type = 0u;
};
static_assert(std::is_trivially_copyable_v<Node>);

// One typed edge: `from -kind-> to`.
struct Edge {
  Node from{};
  EdgeKind kind = EdgeKind::Unknown;
  Node to{};
};
static_assert(std::is_trivially_copyable_v<Edge>);

// What: unit node for a live unit handle.
// Low-level: CNPC::NameHash verb for the type hash; pure wrap otherwise.
// Cost: one verb; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read entities.
// Price: Cheap — one verb; no allocation, no locks.
// Source: —
// Since: —
inline Node MakeUnitNode(CNPC unit) noexcept {
  return Node{unit.Id(), NodeKind::Unit, unit.NameHash()};
}

// What: ability node for a live ability handle.
// Low-level: CAbility::NameHash verb for the type hash; pure wrap.
// Cost: one verb; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read entities.
// Price: Cheap — one verb; no allocation, no locks.
// Source: —
// Since: —
inline Node MakeAbilityNode(const CAbility &ability) noexcept {
  return Node{ability.Id(), NodeKind::Ability, ability.NameHash()};
}

// What: item node for a live item handle.
// Low-level: CItem::NameHash verb for the type hash; pure wrap.
// Cost: one verb; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read entities.
// Price: Cheap — one verb; no allocation, no locks.
// Source: —
// Since: —
inline Node MakeItemNode(const CItem &item) noexcept {
  return Node{item.Id(), NodeKind::Item, item.NameHash()};
}

// What: modifier node for a live modifier handle.
// Low-level: CModifier::NameHash verb for the type hash; pure wrap.
// Cost: one verb; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read entities.
// Price: Cheap — one verb; no allocation, no locks.
// Source: —
// Since: —
inline Node MakeModifierNode(CModifier mod) noexcept {
  return Node{mod.Id(), NodeKind::Modifier, mod.NameHash()};
}

// What: ability nodes owned by a unit (HasAbility edges), in verb order.
// Low-level: one NPC_GetAbilities verb via CNPC::AbilitiesInto.
// Cost: one verb plus one NameHash per ability; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read entities.
// Price: Cheap — one verb plus one NameHash per ability; no allocation, no locks.
// Source: —
// Since: —
inline size_t AbilitiesOf(CNPC unit, std::span<Node> out) noexcept {
  CAbility buf[64]{};
  const size_t n = unit.AbilitiesInto(std::span<CAbility>(buf, 64));
  size_t written = 0;
  for (size_t i = 0; i < n && written < out.size(); ++i)
    out[written++] = MakeAbilityNode(buf[i]);
  return written;
}

// What: item nodes owned by a unit (HasItem edges), in verb order.
// Low-level: one NPC_GetItems verb via CNPC::ItemsInto.
// Cost: one verb plus one NameHash per item; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read entities.
// Price: Cheap — one verb plus one NameHash per item; no allocation, no locks.
// Source: —
// Since: —
inline size_t ItemsOf(CNPC unit, std::span<Node> out) noexcept {
  CItem buf[64]{};
  const size_t n = unit.ItemsInto(std::span<CItem>(buf, 64));
  size_t written = 0;
  for (size_t i = 0; i < n && written < out.size(); ++i)
    out[written++] = MakeItemNode(buf[i]);
  return written;
}

// What: modifier nodes on a unit (HasModifier edges), in verb order.
// Low-level: one NPC_GetModifiers verb via CNPC::ModifiersInto.
// Cost: one verb plus one NameHash per modifier; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read entities.
// Price: Cheap — one verb plus one NameHash per modifier; no allocation, no locks.
// Source: —
// Since: —
inline size_t ModifiersOf(CNPC unit, std::span<Node> out) noexcept {
  CModifier buf[64]{};
  const size_t n = unit.ModifiersInto(std::span<CModifier>(buf, 64));
  size_t written = 0;
  for (size_t i = 0; i < n && written < out.size(); ++i)
    out[written++] = MakeModifierNode(buf[i]);
  return written;
}

// What: caster unit node of a modifier (CastBy edge); invalid when the
// caster is not visible.
// Low-level: one Modifier_GetCaster verb.
// Cost: one verb plus the type-hash verb; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read entities.
// Price: Cheap — one verb plus the type-hash verb; no allocation, no locks.
// Source: —
// Since: —
inline Node CasterOf(CModifier mod) noexcept {
  const CNPC caster = mod.Caster();
  if (!caster)
    return Node{};
  return MakeUnitNode(caster);
}

// What: source ability node of a modifier (CreatedBy edge); invalid when
// the modifier was applied without an ability.
// Low-level: one Modifier_GetAbility verb.
// Cost: one verb plus the type-hash verb; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read entities.
// Price: Cheap — one verb plus the type-hash verb; no allocation, no locks.
// Source: —
// Since: —
inline Node AbilityOf(CModifier mod) noexcept {
  const CAbility ability = mod.Ability();
  if (!ability)
    return Node{};
  return MakeAbilityNode(ability);
}

// What: parent unit node carrying the modifier (ParentOf edge).
// Low-level: one Modifier_GetParent verb.
// Cost: one verb plus the type-hash verb; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read entities.
// Price: Cheap — one verb plus the type-hash verb; no allocation, no locks.
// Source: —
// Since: —
inline Node ParentOf(CModifier mod) noexcept {
  const CNPC parent = mod.Parent();
  if (!parent)
    return Node{};
  return MakeUnitNode(parent);
}

// What: owner unit node of an ability or item (OwnedBy edge); invalid
// when the owner is not visible. Items are abilities to the engine, so
// CItem binds to the const CAbility& without slicing.
// Low-level: one Ability_GetOwnerNPC verb.
// Cost: one verb plus the type-hash verb; no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read entities.
// Price: Cheap — one verb plus the type-hash verb; no allocation, no locks.
// Source: —
// Since: —
inline Node OwnerOf(const CAbility &ability) noexcept {
  const CNPC owner = ability.GetOwnerNPC();
  if (!owner)
    return Node{};
  return MakeUnitNode(owner);
}

// What: inventory slot index of an item (SlottedIn edge target).
// Low-level: CItem::Slot schema read; no new verbs.
// Cost: no allocation, no locks.
// Thread: game thread, any tick phase that may read entities.
// Unit: —
// Thread level: Game
// Phase: game thread, any tick phase that may read entities.
// Price: Cheap — no allocation, no locks.
// Source: —
// Since: —
inline int32_t SlotOf(const CItem &item) noexcept { return item.Slot(); }

// What: whether a dump entity is reachable in the graph (plan_v3 B5-1
// catalog groundwork for the B5-11 completeness check): items, abilities
// and heroes resolve through the generated game-database tables,
// modifiers and unit classes through the generated name tables.
// Low-level: db::FindItem/FindAbility/FindHero plus a linear
// EnumInfo<BuffId>/EnumInfo<UnitClassId> scan; pure header code.
// Cost: no allocation, no verbs, no locks.
// Thread: any thread, any tick phase.
// Unit: —
// Thread level: Any
// Phase: any thread, any tick phase.
// Price: Costly — no allocation, no verbs, no locks.
// Source: db::FindItem
// Since: —
inline bool CatalogHas(NodeKind kind, Hash32 type) noexcept {
  switch (kind) {
  case NodeKind::Item:
    return db::FindItem(static_cast<ItemId>(type)) != nullptr;
  case NodeKind::Ability:
    return db::FindAbility(static_cast<AbilityId>(type)) != nullptr;
  case NodeKind::Unit:
    if (db::FindHero(static_cast<HeroId>(type)) != nullptr)
      return true;
    return EnumNameOf(static_cast<UnitClassId>(type)).HasValue();
  case NodeKind::Modifier: {
    using U = std::underlying_type_t<BuffId>;
    for (size_t i = 0; i < fn::EnumInfo<BuffId>::kCount; ++i) {
      if (fn::EnumInfo<BuffId>::kRaw[i] == static_cast<U>(type))
        return true;
    }
    return false;
  }
  default:
    return false;
  }
}

// Codegen-fact pins for the Why() reference rows: the states and dispel
// levels the table asserts must equal the generated buff facts, so
// codegen drift breaks the build instead of silently changing Why().
static_assert(state_sources_detail::SourceStates(
                  BuffId::Modifier_SheepstickDebuff) ==
              modifiers::SheepstickHex::kStates);
static_assert(modifiers::SheepstickHex::kDispel == Dispel::Strong);
static_assert(state_sources_detail::SourceStates(
                  BuffId::Modifier_LionVoodoo) == modifiers::LionVoodoo::kStates);
static_assert(modifiers::LionVoodoo::kDispel == Dispel::Strong);

} // namespace dota::graph
