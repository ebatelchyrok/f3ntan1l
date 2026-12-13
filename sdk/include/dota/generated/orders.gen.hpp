#pragma once

// Сгенерировано: just gen (IR bbada907626de4b7, Dota build 11300839). Не править.

#include <array>
#include <cstdint>

namespace dota::Enum {

enum class UnitOrder : uint32_t {
  None = 0,
  MoveToPosition = 1,
  MoveToTarget = 2,
  AttackMove = 3,
  AttackTarget = 4,
  CastPosition = 5,
  CastTarget = 6,
  CastTargetTree = 7,
  CastNoTarget = 8,
  CastToggle = 9,
  HoldPosition = 10,
  TrainAbility = 11,
  DropItem = 12,
  GiveItem = 13,
  PickupItem = 14,
  PickupRune = 15,
  PurchaseItem = 16,
  SellItem = 17,
  DisassembleItem = 18,
  MoveItem = 19,
  CastToggleAuto = 20,
  Stop = 21,
  Taunt = 22,
  Buyback = 23,
  Glyph = 24,
  EjectItemFromStash = 25,
  CastRune = 26,
  PingAbility = 27,
  MoveToDirection = 28,
  Patrol = 29,
  VectorTargetPosition = 30,
  Radar = 31,
  SetItemCombineLock = 32,
  Continue = 33,
  VectorTargetCanceled = 34,
  CastRiverPaint = 35,
  PregameAdjustItemAssignment = 36,
  DropItemAtFountain = 37,
  TakeItemFromNeutralItemStash = 38,
  MoveRelative = 39,
  CastToggleAlt = 40,
  ConsumeItem = 41,
  SetItemMarkForSell = 42,
  InteractWithTarget = 43,
};

// Bitmask of OrderEvent fields populated by an order.
inline constexpr uint8_t kOrderArgTarget = 1u;
inline constexpr uint8_t kOrderArgPos = 2u;
inline constexpr uint8_t kOrderArgDir = 4u;
inline constexpr uint8_t kOrderArgAbility = 8u;
inline constexpr uint8_t kOrderArgNum = 16u;

struct OrderDescriptor {
  UnitOrder id;
  const char *schema_name;
  uint8_t args;
  const char *doc;
};

inline constexpr OrderDescriptor kOrderDescriptors[44] = {
  {UnitOrder::None, "DOTA_UNIT_ORDER_NONE", 0x00u, "No-op placeholder."},
  {UnitOrder::MoveToPosition, "DOTA_UNIT_ORDER_MOVE_TO_POSITION", 0x02u, "Move to a ground position."},
  {UnitOrder::MoveToTarget, "DOTA_UNIT_ORDER_MOVE_TO_TARGET", 0x01u, "Move to (follow) a unit."},
  {UnitOrder::AttackMove, "DOTA_UNIT_ORDER_ATTACK_MOVE", 0x02u, "Attack-move to a ground position."},
  {UnitOrder::AttackTarget, "DOTA_UNIT_ORDER_ATTACK_TARGET", 0x01u, "Attack a unit or building."},
  {UnitOrder::CastPosition, "DOTA_UNIT_ORDER_CAST_POSITION", 0x0Au, "Cast a point-targeted ability."},
  {UnitOrder::CastTarget, "DOTA_UNIT_ORDER_CAST_TARGET", 0x09u, "Cast a unit-targeted ability."},
  {UnitOrder::CastTargetTree, "DOTA_UNIT_ORDER_CAST_TARGET_TREE", 0x09u, "Cast a tree-targeted ability (target = tree entity)."},
  {UnitOrder::CastNoTarget, "DOTA_UNIT_ORDER_CAST_NO_TARGET", 0x08u, "Cast a no-target ability."},
  {UnitOrder::CastToggle, "DOTA_UNIT_ORDER_CAST_TOGGLE", 0x08u, "Toggle a toggleable ability."},
  {UnitOrder::HoldPosition, "DOTA_UNIT_ORDER_HOLD_POSITION", 0x00u, "Hold position, cancel current order."},
  {UnitOrder::TrainAbility, "DOTA_UNIT_ORDER_TRAIN_ABILITY", 0x08u, "Level up an ability."},
  {UnitOrder::DropItem, "DOTA_UNIT_ORDER_DROP_ITEM", 0x0Au, "Drop an inventory item at a position (ability = item)."},
  {UnitOrder::GiveItem, "DOTA_UNIT_ORDER_GIVE_ITEM", 0x09u, "Give an inventory item to a target unit (ability = item)."},
  {UnitOrder::PickupItem, "DOTA_UNIT_ORDER_PICKUP_ITEM", 0x01u, "Pick up a ground item (target = item entity)."},
  {UnitOrder::PickupRune, "DOTA_UNIT_ORDER_PICKUP_RUNE", 0x01u, "Pick up a rune (target = rune entity)."},
  {UnitOrder::PurchaseItem, "DOTA_UNIT_ORDER_PURCHASE_ITEM", 0x10u, "Buy an item (num = shop item id)."},
  {UnitOrder::SellItem, "DOTA_UNIT_ORDER_SELL_ITEM", 0x08u, "Sell an inventory item (ability = item)."},
  {UnitOrder::DisassembleItem, "DOTA_UNIT_ORDER_DISASSEMBLE_ITEM", 0x08u, "Disassemble an item (ability = item)."},
  {UnitOrder::MoveItem, "DOTA_UNIT_ORDER_MOVE_ITEM", 0x18u, "Move an item between slots (ability = item, num = slot)."},
  {UnitOrder::CastToggleAuto, "DOTA_UNIT_ORDER_CAST_TOGGLE_AUTO", 0x08u, "Toggle auto-cast on an ability."},
  {UnitOrder::Stop, "DOTA_UNIT_ORDER_STOP", 0x00u, "Stop all orders."},
  {UnitOrder::Taunt, "DOTA_UNIT_ORDER_TAUNT", 0x00u, "Play the hero taunt."},
  {UnitOrder::Buyback, "DOTA_UNIT_ORDER_BUYBACK", 0x00u, "Buy back from death."},
  {UnitOrder::Glyph, "DOTA_UNIT_ORDER_GLYPH", 0x00u, "Activate team glyph."},
  {UnitOrder::EjectItemFromStash, "DOTA_UNIT_ORDER_EJECT_ITEM_FROM_STASH", 0x08u, "Move a stash item into the fountain sell area (ability = item)."},
  {UnitOrder::CastRune, "DOTA_UNIT_ORDER_CAST_RUNE", 0x08u, "Bottle/cast a stored rune (ability = rune item)."},
  {UnitOrder::PingAbility, "DOTA_UNIT_ORDER_PING_ABILITY", 0x08u, "Alt-ping an ability/item cooldown."},
  {UnitOrder::MoveToDirection, "DOTA_UNIT_ORDER_MOVE_TO_DIRECTION", 0x06u, "Move toward a position facing a direction."},
  {UnitOrder::Patrol, "DOTA_UNIT_ORDER_PATROL", 0x02u, "Patrol between current position and pos."},
  {UnitOrder::VectorTargetPosition, "DOTA_UNIT_ORDER_VECTOR_TARGET_POSITION", 0x06u, "Vector-targeted cast: origin pos plus direction."},
  {UnitOrder::Radar, "DOTA_UNIT_ORDER_RADAR", 0x00u, "Trigger team scan (radar)."},
  {UnitOrder::SetItemCombineLock, "DOTA_UNIT_ORDER_SET_ITEM_COMBINE_LOCK", 0x18u, "Lock/unlock item combining (ability = item, num = locked)."},
  {UnitOrder::Continue, "DOTA_UNIT_ORDER_CONTINUE", 0x00u, "Continue the current order after an interrupt."},
  {UnitOrder::VectorTargetCanceled, "DOTA_UNIT_ORDER_VECTOR_TARGET_CANCELED", 0x00u, "Cancel an in-progress vector-targeting state."},
  {UnitOrder::CastRiverPaint, "DOTA_UNIT_ORDER_CAST_RIVER_PAINT", 0x0Au, "Paint the river with a vial (ability = paint item)."},
  {UnitOrder::PregameAdjustItemAssignment, "DOTA_UNIT_ORDER_PREGAME_ADJUST_ITEM_ASSIGNMENT", 0x18u, "Pregame item reassignment between heroes (num = hero index). Mapping unverified against client.dll."},
  {UnitOrder::DropItemAtFountain, "DOTA_UNIT_ORDER_DROP_ITEM_AT_FOUNTAIN", 0x08u, "Drop an inventory item at the fountain (ability = item)."},
  {UnitOrder::TakeItemFromNeutralItemStash, "DOTA_UNIT_ORDER_TAKE_ITEM_FROM_NEUTRAL_ITEM_STASH", 0x10u, "Claim a neutral item from the stash (num = stash slot). Mapping unverified against client.dll."},
  {UnitOrder::MoveRelative, "DOTA_UNIT_ORDER_MOVE_RELATIVE", 0x18u, "Relative stash/slot move (ability = item, num = delta). Mapping unverified against client.dll."},
  {UnitOrder::CastToggleAlt, "DOTA_UNIT_ORDER_CAST_TOGGLE_ALT", 0x08u, "Alternate toggle (e.g. armlet-style) on an ability."},
  {UnitOrder::ConsumeItem, "DOTA_UNIT_ORDER_CONSUME_ITEM", 0x08u, "Consume a charge item (ability = item)."},
  {UnitOrder::SetItemMarkForSell, "DOTA_UNIT_ORDER_SET_ITEM_MARK_FOR_SELL", 0x18u, "Mark an item for quick-sell (ability = item, num = marked)."},
  {UnitOrder::InteractWithTarget, "DOTA_UNIT_ORDER_INTERACT_WITH_TARGET", 0x01u, "Contextual interact with a target (tormentor, gate, outpost)."},
};

constexpr const OrderDescriptor *FindOrderDescriptor(UnitOrder id) noexcept {
  for (const auto &d : kOrderDescriptors) {
    if (d.id == id) return &d;
  }
  return nullptr;
}

} // namespace dota::Enum
