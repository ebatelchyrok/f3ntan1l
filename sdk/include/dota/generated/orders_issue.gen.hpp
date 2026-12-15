#pragma once

// Сгенерировано: just gen (IR a93965bede3a3790, Dota build 11300839). Не править.

#include "dota/entities.hpp"
#include "dota/generated/orders.gen.hpp"
#include "dota/orders.hpp"
#include "dota/types.hpp"

namespace dota::orders {

// Forward declaration: defined in dota/orders.hpp (canonical home since
// SAM-63, sec. 4.3; umbrella_parity.hpp is only a compat shim). Declared
// here so the generated helpers below do not depend on include order.
inline bool SubmitTagged(const TaggedOrderAbi &ord) noexcept;

// None (DOTA_UNIT_ORDER_NONE): No-op placeholder.
inline bool None(CEntity issuer, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::None;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// None with the IR default priority (StandardCast).
inline bool None(CEntity issuer) noexcept {
  return None(issuer, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// None (DOTA_UNIT_ORDER_NONE): No-op placeholder. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool None(CEntity issuer, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return None(issuer, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// MoveToPosition (DOTA_UNIT_ORDER_MOVE_TO_POSITION): Move to a ground position.
inline bool MoveToPosition(CEntity issuer, Vector pos, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::MoveToPosition;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.target_pos = pos;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::OrbwalkMove));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// MoveToPosition with the IR default priority (OrbwalkMove).
inline bool MoveToPosition(CEntity issuer, Vector pos) noexcept {
  return MoveToPosition(issuer, pos, OrderOpts{.prio = Enum::OrderPriority::OrbwalkMove});
}

// MoveToPosition (DOTA_UNIT_ORDER_MOVE_TO_POSITION): Move to a ground position. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool MoveToPosition(CEntity issuer, Vector pos, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::OrbwalkMove, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return MoveToPosition(issuer, pos, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// Retired handwritten spelling of MoveToPosition (identical defaults).
[[deprecated("используйте orders::MoveToPosition с OrderOpts")]]
inline bool MoveTo(CEntity issuer, Vector pos, Hash32 tag_hash = 0, float dedup_window_sec = 0.05f) noexcept {
  return MoveToPosition(issuer, pos, OrderOpts{.prio = Enum::OrderPriority::OrbwalkMove, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// MoveToTarget (DOTA_UNIT_ORDER_MOVE_TO_TARGET): Move to (follow) a unit.
inline bool MoveToTarget(CEntity issuer, CEntity target, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!target.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::MoveToTarget;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.target_unit = target.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// MoveToTarget with the IR default priority (StandardCast).
inline bool MoveToTarget(CEntity issuer, CEntity target) noexcept {
  return MoveToTarget(issuer, target, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// MoveToTarget (DOTA_UNIT_ORDER_MOVE_TO_TARGET): Move to (follow) a unit. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool MoveToTarget(CEntity issuer, CEntity target, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return MoveToTarget(issuer, target, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// AttackMove (DOTA_UNIT_ORDER_ATTACK_MOVE): Attack-move to a ground position.
inline bool AttackMove(CEntity issuer, Vector pos, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::AttackMove;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.target_pos = pos;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// AttackMove with the IR default priority (StandardCast).
inline bool AttackMove(CEntity issuer, Vector pos) noexcept {
  return AttackMove(issuer, pos, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// AttackMove (DOTA_UNIT_ORDER_ATTACK_MOVE): Attack-move to a ground position. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool AttackMove(CEntity issuer, Vector pos, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return AttackMove(issuer, pos, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// AttackTarget (DOTA_UNIT_ORDER_ATTACK_TARGET): Attack a unit or building.
inline bool AttackTarget(CEntity issuer, CEntity target, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!target.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::AttackTarget;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.target_unit = target.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// AttackTarget with the IR default priority (StandardCast).
inline bool AttackTarget(CEntity issuer, CEntity target) noexcept {
  return AttackTarget(issuer, target, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// AttackTarget (DOTA_UNIT_ORDER_ATTACK_TARGET): Attack a unit or building. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool AttackTarget(CEntity issuer, CEntity target, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return AttackTarget(issuer, target, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// CastPosition (DOTA_UNIT_ORDER_CAST_POSITION): Cast a point-targeted ability.
inline bool CastPosition(CEntity issuer, CAbility ability, Vector pos, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::CastPosition;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.order.target_pos = pos;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// CastPosition with the IR default priority (StandardCast).
inline bool CastPosition(CEntity issuer, CAbility ability, Vector pos) noexcept {
  return CastPosition(issuer, ability, pos, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// CastPosition (DOTA_UNIT_ORDER_CAST_POSITION): Cast a point-targeted ability. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool CastPosition(CEntity issuer, CAbility ability, Vector pos, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return CastPosition(issuer, ability, pos, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// CastTarget (DOTA_UNIT_ORDER_CAST_TARGET): Cast a unit-targeted ability.
inline bool CastTarget(CEntity issuer, CAbility ability, CEntity target, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  if (!target.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::CastTarget;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.order.target_unit = target.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// CastTarget with the IR default priority (StandardCast).
inline bool CastTarget(CEntity issuer, CAbility ability, CEntity target) noexcept {
  return CastTarget(issuer, ability, target, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// CastTarget (DOTA_UNIT_ORDER_CAST_TARGET): Cast a unit-targeted ability. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool CastTarget(CEntity issuer, CAbility ability, CEntity target, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return CastTarget(issuer, ability, target, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// CastTargetTree (DOTA_UNIT_ORDER_CAST_TARGET_TREE): Cast a tree-targeted ability (target = tree entity).
inline bool CastTargetTree(CEntity issuer, CAbility ability, CEntity target, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  if (!target.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::CastTargetTree;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.order.target_unit = target.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// CastTargetTree with the IR default priority (StandardCast).
inline bool CastTargetTree(CEntity issuer, CAbility ability, CEntity target) noexcept {
  return CastTargetTree(issuer, ability, target, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// CastTargetTree (DOTA_UNIT_ORDER_CAST_TARGET_TREE): Cast a tree-targeted ability (target = tree entity). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool CastTargetTree(CEntity issuer, CAbility ability, CEntity target, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return CastTargetTree(issuer, ability, target, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// CastNoTarget (DOTA_UNIT_ORDER_CAST_NO_TARGET): Cast a no-target ability.
inline bool CastNoTarget(CEntity issuer, CAbility ability, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::CastNoTarget;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// CastNoTarget with the IR default priority (StandardCast).
inline bool CastNoTarget(CEntity issuer, CAbility ability) noexcept {
  return CastNoTarget(issuer, ability, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// CastNoTarget (DOTA_UNIT_ORDER_CAST_NO_TARGET): Cast a no-target ability. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool CastNoTarget(CEntity issuer, CAbility ability, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return CastNoTarget(issuer, ability, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// CastToggle (DOTA_UNIT_ORDER_CAST_TOGGLE): Toggle a toggleable ability.
inline bool CastToggle(CEntity issuer, CAbility ability, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::CastToggle;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// CastToggle with the IR default priority (StandardCast).
inline bool CastToggle(CEntity issuer, CAbility ability) noexcept {
  return CastToggle(issuer, ability, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// CastToggle (DOTA_UNIT_ORDER_CAST_TOGGLE): Toggle a toggleable ability. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool CastToggle(CEntity issuer, CAbility ability, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return CastToggle(issuer, ability, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// HoldPosition (DOTA_UNIT_ORDER_HOLD_POSITION): Hold position, cancel current order.
inline bool HoldPosition(CEntity issuer, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::HoldPosition;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// HoldPosition with the IR default priority (StandardCast).
inline bool HoldPosition(CEntity issuer) noexcept {
  return HoldPosition(issuer, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// HoldPosition (DOTA_UNIT_ORDER_HOLD_POSITION): Hold position, cancel current order. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool HoldPosition(CEntity issuer, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return HoldPosition(issuer, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// TrainAbility (DOTA_UNIT_ORDER_TRAIN_ABILITY): Level up an ability.
inline bool TrainAbility(CEntity issuer, CAbility ability, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::TrainAbility;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// TrainAbility with the IR default priority (StandardCast).
inline bool TrainAbility(CEntity issuer, CAbility ability) noexcept {
  return TrainAbility(issuer, ability, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// TrainAbility (DOTA_UNIT_ORDER_TRAIN_ABILITY): Level up an ability. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool TrainAbility(CEntity issuer, CAbility ability, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return TrainAbility(issuer, ability, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// DropItem (DOTA_UNIT_ORDER_DROP_ITEM): Drop an inventory item at a position (ability = item).
inline bool DropItem(CEntity issuer, CAbility ability, Vector pos, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::DropItem;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.order.target_pos = pos;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// DropItem with the IR default priority (StandardCast).
inline bool DropItem(CEntity issuer, CAbility ability, Vector pos) noexcept {
  return DropItem(issuer, ability, pos, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// DropItem (DOTA_UNIT_ORDER_DROP_ITEM): Drop an inventory item at a position (ability = item). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool DropItem(CEntity issuer, CAbility ability, Vector pos, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return DropItem(issuer, ability, pos, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// GiveItem (DOTA_UNIT_ORDER_GIVE_ITEM): Give an inventory item to a target unit (ability = item).
inline bool GiveItem(CEntity issuer, CAbility ability, CEntity target, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  if (!target.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::GiveItem;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.order.target_unit = target.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// GiveItem with the IR default priority (StandardCast).
inline bool GiveItem(CEntity issuer, CAbility ability, CEntity target) noexcept {
  return GiveItem(issuer, ability, target, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// GiveItem (DOTA_UNIT_ORDER_GIVE_ITEM): Give an inventory item to a target unit (ability = item). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool GiveItem(CEntity issuer, CAbility ability, CEntity target, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return GiveItem(issuer, ability, target, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// PickupItem (DOTA_UNIT_ORDER_PICKUP_ITEM): Pick up a ground item (target = item entity).
inline bool PickupItem(CEntity issuer, CEntity target, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!target.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::PickupItem;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.target_unit = target.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// PickupItem with the IR default priority (StandardCast).
inline bool PickupItem(CEntity issuer, CEntity target) noexcept {
  return PickupItem(issuer, target, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// PickupItem (DOTA_UNIT_ORDER_PICKUP_ITEM): Pick up a ground item (target = item entity). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool PickupItem(CEntity issuer, CEntity target, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return PickupItem(issuer, target, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// PickupRune (DOTA_UNIT_ORDER_PICKUP_RUNE): Pick up a rune (target = rune entity).
inline bool PickupRune(CEntity issuer, CEntity target, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!target.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::PickupRune;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.target_unit = target.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// PickupRune with the IR default priority (StandardCast).
inline bool PickupRune(CEntity issuer, CEntity target) noexcept {
  return PickupRune(issuer, target, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// PickupRune (DOTA_UNIT_ORDER_PICKUP_RUNE): Pick up a rune (target = rune entity). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool PickupRune(CEntity issuer, CEntity target, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return PickupRune(issuer, target, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// PurchaseItem (DOTA_UNIT_ORDER_PURCHASE_ITEM): Buy an item (num = shop item id).
inline bool PurchaseItem(CEntity issuer, int32_t num, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::PurchaseItem;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.int_param = num;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// PurchaseItem with the IR default priority (StandardCast).
inline bool PurchaseItem(CEntity issuer, int32_t num) noexcept {
  return PurchaseItem(issuer, num, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// PurchaseItem (DOTA_UNIT_ORDER_PURCHASE_ITEM): Buy an item (num = shop item id). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool PurchaseItem(CEntity issuer, int32_t num, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return PurchaseItem(issuer, num, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// SellItem (DOTA_UNIT_ORDER_SELL_ITEM): Sell an inventory item (ability = item).
inline bool SellItem(CEntity issuer, CAbility ability, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::SellItem;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// SellItem with the IR default priority (StandardCast).
inline bool SellItem(CEntity issuer, CAbility ability) noexcept {
  return SellItem(issuer, ability, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// SellItem (DOTA_UNIT_ORDER_SELL_ITEM): Sell an inventory item (ability = item). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool SellItem(CEntity issuer, CAbility ability, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return SellItem(issuer, ability, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// DisassembleItem (DOTA_UNIT_ORDER_DISASSEMBLE_ITEM): Disassemble an item (ability = item).
inline bool DisassembleItem(CEntity issuer, CAbility ability, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::DisassembleItem;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// DisassembleItem with the IR default priority (StandardCast).
inline bool DisassembleItem(CEntity issuer, CAbility ability) noexcept {
  return DisassembleItem(issuer, ability, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// DisassembleItem (DOTA_UNIT_ORDER_DISASSEMBLE_ITEM): Disassemble an item (ability = item). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool DisassembleItem(CEntity issuer, CAbility ability, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return DisassembleItem(issuer, ability, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// MoveItem (DOTA_UNIT_ORDER_MOVE_ITEM): Move an item between slots (ability = item, num = slot).
inline bool MoveItem(CEntity issuer, CAbility ability, int32_t num, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::MoveItem;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.order.int_param = num;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// MoveItem with the IR default priority (StandardCast).
inline bool MoveItem(CEntity issuer, CAbility ability, int32_t num) noexcept {
  return MoveItem(issuer, ability, num, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// MoveItem (DOTA_UNIT_ORDER_MOVE_ITEM): Move an item between slots (ability = item, num = slot). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool MoveItem(CEntity issuer, CAbility ability, int32_t num, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return MoveItem(issuer, ability, num, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// CastToggleAuto (DOTA_UNIT_ORDER_CAST_TOGGLE_AUTO): Toggle auto-cast on an ability.
inline bool CastToggleAuto(CEntity issuer, CAbility ability, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::CastToggleAuto;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// CastToggleAuto with the IR default priority (StandardCast).
inline bool CastToggleAuto(CEntity issuer, CAbility ability) noexcept {
  return CastToggleAuto(issuer, ability, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// CastToggleAuto (DOTA_UNIT_ORDER_CAST_TOGGLE_AUTO): Toggle auto-cast on an ability. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool CastToggleAuto(CEntity issuer, CAbility ability, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return CastToggleAuto(issuer, ability, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// Stop (DOTA_UNIT_ORDER_STOP): Stop all orders.
inline bool Stop(CEntity issuer, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::Stop;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// Stop with the IR default priority (StandardCast).
inline bool Stop(CEntity issuer) noexcept {
  return Stop(issuer, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// Stop (DOTA_UNIT_ORDER_STOP): Stop all orders. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool Stop(CEntity issuer, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return Stop(issuer, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// Taunt (DOTA_UNIT_ORDER_TAUNT): Play the hero taunt.
inline bool Taunt(CEntity issuer, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::Taunt;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// Taunt with the IR default priority (StandardCast).
inline bool Taunt(CEntity issuer) noexcept {
  return Taunt(issuer, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// Taunt (DOTA_UNIT_ORDER_TAUNT): Play the hero taunt. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool Taunt(CEntity issuer, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return Taunt(issuer, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// Buyback (DOTA_UNIT_ORDER_BUYBACK): Buy back from death.
inline bool Buyback(CEntity issuer, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::Buyback;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// Buyback with the IR default priority (StandardCast).
inline bool Buyback(CEntity issuer) noexcept {
  return Buyback(issuer, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// Buyback (DOTA_UNIT_ORDER_BUYBACK): Buy back from death. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool Buyback(CEntity issuer, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return Buyback(issuer, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// Glyph (DOTA_UNIT_ORDER_GLYPH): Activate team glyph.
inline bool Glyph(CEntity issuer, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::Glyph;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// Glyph with the IR default priority (StandardCast).
inline bool Glyph(CEntity issuer) noexcept {
  return Glyph(issuer, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// Glyph (DOTA_UNIT_ORDER_GLYPH): Activate team glyph. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool Glyph(CEntity issuer, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return Glyph(issuer, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// EjectItemFromStash (DOTA_UNIT_ORDER_EJECT_ITEM_FROM_STASH): Move a stash item into the fountain sell area (ability = item).
inline bool EjectItemFromStash(CEntity issuer, CAbility ability, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::EjectItemFromStash;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// EjectItemFromStash with the IR default priority (StandardCast).
inline bool EjectItemFromStash(CEntity issuer, CAbility ability) noexcept {
  return EjectItemFromStash(issuer, ability, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// EjectItemFromStash (DOTA_UNIT_ORDER_EJECT_ITEM_FROM_STASH): Move a stash item into the fountain sell area (ability = item). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool EjectItemFromStash(CEntity issuer, CAbility ability, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return EjectItemFromStash(issuer, ability, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// CastRune (DOTA_UNIT_ORDER_CAST_RUNE): Bottle/cast a stored rune (ability = rune item).
inline bool CastRune(CEntity issuer, CAbility ability, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::CastRune;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// CastRune with the IR default priority (StandardCast).
inline bool CastRune(CEntity issuer, CAbility ability) noexcept {
  return CastRune(issuer, ability, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// CastRune (DOTA_UNIT_ORDER_CAST_RUNE): Bottle/cast a stored rune (ability = rune item). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool CastRune(CEntity issuer, CAbility ability, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return CastRune(issuer, ability, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// PingAbility (DOTA_UNIT_ORDER_PING_ABILITY): Alt-ping an ability/item cooldown.
inline bool PingAbility(CEntity issuer, CAbility ability, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::PingAbility;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// PingAbility with the IR default priority (StandardCast).
inline bool PingAbility(CEntity issuer, CAbility ability) noexcept {
  return PingAbility(issuer, ability, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// PingAbility (DOTA_UNIT_ORDER_PING_ABILITY): Alt-ping an ability/item cooldown. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool PingAbility(CEntity issuer, CAbility ability, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return PingAbility(issuer, ability, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// MoveToDirection (DOTA_UNIT_ORDER_MOVE_TO_DIRECTION): Move toward a position facing a direction.
inline bool MoveToDirection(CEntity issuer, Vector pos, Vector dir, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::MoveToDirection;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.target_pos = pos;
  req.order.vector_direction = dir;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// MoveToDirection with the IR default priority (StandardCast).
inline bool MoveToDirection(CEntity issuer, Vector pos, Vector dir) noexcept {
  return MoveToDirection(issuer, pos, dir, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// MoveToDirection (DOTA_UNIT_ORDER_MOVE_TO_DIRECTION): Move toward a position facing a direction. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool MoveToDirection(CEntity issuer, Vector pos, Vector dir, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return MoveToDirection(issuer, pos, dir, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// Patrol (DOTA_UNIT_ORDER_PATROL): Patrol between current position and pos.
inline bool Patrol(CEntity issuer, Vector pos, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::Patrol;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.target_pos = pos;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// Patrol with the IR default priority (StandardCast).
inline bool Patrol(CEntity issuer, Vector pos) noexcept {
  return Patrol(issuer, pos, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// Patrol (DOTA_UNIT_ORDER_PATROL): Patrol between current position and pos. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool Patrol(CEntity issuer, Vector pos, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return Patrol(issuer, pos, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// VectorTargetPosition (DOTA_UNIT_ORDER_VECTOR_TARGET_POSITION): Vector-targeted cast: origin pos plus direction.
inline bool VectorTargetPosition(CEntity issuer, Vector pos, Vector dir, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::VectorTargetPosition;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.target_pos = pos;
  req.order.vector_direction = dir;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// VectorTargetPosition with the IR default priority (StandardCast).
inline bool VectorTargetPosition(CEntity issuer, Vector pos, Vector dir) noexcept {
  return VectorTargetPosition(issuer, pos, dir, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// VectorTargetPosition (DOTA_UNIT_ORDER_VECTOR_TARGET_POSITION): Vector-targeted cast: origin pos plus direction. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool VectorTargetPosition(CEntity issuer, Vector pos, Vector dir, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return VectorTargetPosition(issuer, pos, dir, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// Radar (DOTA_UNIT_ORDER_RADAR): Trigger team scan (radar).
inline bool Radar(CEntity issuer, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::Radar;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// Radar with the IR default priority (StandardCast).
inline bool Radar(CEntity issuer) noexcept {
  return Radar(issuer, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// Radar (DOTA_UNIT_ORDER_RADAR): Trigger team scan (radar). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool Radar(CEntity issuer, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return Radar(issuer, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// SetItemCombineLock (DOTA_UNIT_ORDER_SET_ITEM_COMBINE_LOCK): Lock/unlock item combining (ability = item, num = locked).
inline bool SetItemCombineLock(CEntity issuer, CAbility ability, int32_t num, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::SetItemCombineLock;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.order.int_param = num;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// SetItemCombineLock with the IR default priority (StandardCast).
inline bool SetItemCombineLock(CEntity issuer, CAbility ability, int32_t num) noexcept {
  return SetItemCombineLock(issuer, ability, num, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// SetItemCombineLock (DOTA_UNIT_ORDER_SET_ITEM_COMBINE_LOCK): Lock/unlock item combining (ability = item, num = locked). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool SetItemCombineLock(CEntity issuer, CAbility ability, int32_t num, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return SetItemCombineLock(issuer, ability, num, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// Continue (DOTA_UNIT_ORDER_CONTINUE): Continue the current order after an interrupt.
inline bool Continue(CEntity issuer, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::Continue;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// Continue with the IR default priority (StandardCast).
inline bool Continue(CEntity issuer) noexcept {
  return Continue(issuer, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// Continue (DOTA_UNIT_ORDER_CONTINUE): Continue the current order after an interrupt. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool Continue(CEntity issuer, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return Continue(issuer, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// VectorTargetCanceled (DOTA_UNIT_ORDER_VECTOR_TARGET_CANCELED): Cancel an in-progress vector-targeting state.
inline bool VectorTargetCanceled(CEntity issuer, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::VectorTargetCanceled;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// VectorTargetCanceled with the IR default priority (StandardCast).
inline bool VectorTargetCanceled(CEntity issuer) noexcept {
  return VectorTargetCanceled(issuer, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// VectorTargetCanceled (DOTA_UNIT_ORDER_VECTOR_TARGET_CANCELED): Cancel an in-progress vector-targeting state. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool VectorTargetCanceled(CEntity issuer, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return VectorTargetCanceled(issuer, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// CastRiverPaint (DOTA_UNIT_ORDER_CAST_RIVER_PAINT): Paint the river with a vial (ability = paint item).
inline bool CastRiverPaint(CEntity issuer, CAbility ability, Vector pos, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::CastRiverPaint;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.order.target_pos = pos;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// CastRiverPaint with the IR default priority (StandardCast).
inline bool CastRiverPaint(CEntity issuer, CAbility ability, Vector pos) noexcept {
  return CastRiverPaint(issuer, ability, pos, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// CastRiverPaint (DOTA_UNIT_ORDER_CAST_RIVER_PAINT): Paint the river with a vial (ability = paint item). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool CastRiverPaint(CEntity issuer, CAbility ability, Vector pos, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return CastRiverPaint(issuer, ability, pos, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// PregameAdjustItemAssignment (DOTA_UNIT_ORDER_PREGAME_ADJUST_ITEM_ASSIGNMENT): Pregame item reassignment between heroes (num = hero index). Mapping unverified against client.dll.
inline bool PregameAdjustItemAssignment(CEntity issuer, CAbility ability, int32_t num, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::PregameAdjustItemAssignment;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.order.int_param = num;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// PregameAdjustItemAssignment with the IR default priority (StandardCast).
inline bool PregameAdjustItemAssignment(CEntity issuer, CAbility ability, int32_t num) noexcept {
  return PregameAdjustItemAssignment(issuer, ability, num, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// PregameAdjustItemAssignment (DOTA_UNIT_ORDER_PREGAME_ADJUST_ITEM_ASSIGNMENT): Pregame item reassignment between heroes (num = hero index). Mapping unverified against client.dll. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool PregameAdjustItemAssignment(CEntity issuer, CAbility ability, int32_t num, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return PregameAdjustItemAssignment(issuer, ability, num, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// DropItemAtFountain (DOTA_UNIT_ORDER_DROP_ITEM_AT_FOUNTAIN): Drop an inventory item at the fountain (ability = item).
inline bool DropItemAtFountain(CEntity issuer, CAbility ability, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::DropItemAtFountain;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// DropItemAtFountain with the IR default priority (StandardCast).
inline bool DropItemAtFountain(CEntity issuer, CAbility ability) noexcept {
  return DropItemAtFountain(issuer, ability, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// DropItemAtFountain (DOTA_UNIT_ORDER_DROP_ITEM_AT_FOUNTAIN): Drop an inventory item at the fountain (ability = item). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool DropItemAtFountain(CEntity issuer, CAbility ability, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return DropItemAtFountain(issuer, ability, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// TakeItemFromNeutralItemStash (DOTA_UNIT_ORDER_TAKE_ITEM_FROM_NEUTRAL_ITEM_STASH): Claim a neutral item from the stash (num = stash slot). Mapping unverified against client.dll.
inline bool TakeItemFromNeutralItemStash(CEntity issuer, int32_t num, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::TakeItemFromNeutralItemStash;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.int_param = num;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// TakeItemFromNeutralItemStash with the IR default priority (StandardCast).
inline bool TakeItemFromNeutralItemStash(CEntity issuer, int32_t num) noexcept {
  return TakeItemFromNeutralItemStash(issuer, num, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// TakeItemFromNeutralItemStash (DOTA_UNIT_ORDER_TAKE_ITEM_FROM_NEUTRAL_ITEM_STASH): Claim a neutral item from the stash (num = stash slot). Mapping unverified against client.dll. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool TakeItemFromNeutralItemStash(CEntity issuer, int32_t num, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return TakeItemFromNeutralItemStash(issuer, num, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// MoveRelative (DOTA_UNIT_ORDER_MOVE_RELATIVE): Relative stash/slot move (ability = item, num = delta). Mapping unverified against client.dll.
inline bool MoveRelative(CEntity issuer, CAbility ability, int32_t num, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::MoveRelative;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.order.int_param = num;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// MoveRelative with the IR default priority (StandardCast).
inline bool MoveRelative(CEntity issuer, CAbility ability, int32_t num) noexcept {
  return MoveRelative(issuer, ability, num, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// MoveRelative (DOTA_UNIT_ORDER_MOVE_RELATIVE): Relative stash/slot move (ability = item, num = delta). Mapping unverified against client.dll. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool MoveRelative(CEntity issuer, CAbility ability, int32_t num, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return MoveRelative(issuer, ability, num, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// CastToggleAlt (DOTA_UNIT_ORDER_CAST_TOGGLE_ALT): Alternate toggle (e.g. armlet-style) on an ability.
inline bool CastToggleAlt(CEntity issuer, CAbility ability, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::CastToggleAlt;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// CastToggleAlt with the IR default priority (StandardCast).
inline bool CastToggleAlt(CEntity issuer, CAbility ability) noexcept {
  return CastToggleAlt(issuer, ability, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// CastToggleAlt (DOTA_UNIT_ORDER_CAST_TOGGLE_ALT): Alternate toggle (e.g. armlet-style) on an ability. (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool CastToggleAlt(CEntity issuer, CAbility ability, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return CastToggleAlt(issuer, ability, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// ConsumeItem (DOTA_UNIT_ORDER_CONSUME_ITEM): Consume a charge item (ability = item).
inline bool ConsumeItem(CEntity issuer, CAbility ability, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::ConsumeItem;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// ConsumeItem with the IR default priority (StandardCast).
inline bool ConsumeItem(CEntity issuer, CAbility ability) noexcept {
  return ConsumeItem(issuer, ability, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// ConsumeItem (DOTA_UNIT_ORDER_CONSUME_ITEM): Consume a charge item (ability = item). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool ConsumeItem(CEntity issuer, CAbility ability, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return ConsumeItem(issuer, ability, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// SetItemMarkForSell (DOTA_UNIT_ORDER_SET_ITEM_MARK_FOR_SELL): Mark an item for quick-sell (ability = item, num = marked).
inline bool SetItemMarkForSell(CEntity issuer, CAbility ability, int32_t num, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!ability.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::SetItemMarkForSell;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.ability = ability.Id();
  req.order.int_param = num;
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// SetItemMarkForSell with the IR default priority (StandardCast).
inline bool SetItemMarkForSell(CEntity issuer, CAbility ability, int32_t num) noexcept {
  return SetItemMarkForSell(issuer, ability, num, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// SetItemMarkForSell (DOTA_UNIT_ORDER_SET_ITEM_MARK_FOR_SELL): Mark an item for quick-sell (ability = item, num = marked). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool SetItemMarkForSell(CEntity issuer, CAbility ability, int32_t num, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return SetItemMarkForSell(issuer, ability, num, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

// InteractWithTarget (DOTA_UNIT_ORDER_INTERACT_WITH_TARGET): Contextual interact with a target (tormentor, gate, outpost).
inline bool InteractWithTarget(CEntity issuer, CEntity target, OrderOpts opts) noexcept {
  if (!issuer.IsValid()) return false;
  if (!target.IsValid()) return false;
  TaggedOrderAbi req{};
  req.order.order = Enum::UnitOrder::InteractWithTarget;
  req.order.issuer = issuer.Id();
  req.order.is_from_script = true;
  req.order.target_unit = target.Id();
  req.tag_hash = opts.tag_hash;
  req.priority = static_cast<int32_t>(opts.prio.value_or(Enum::OrderPriority::StandardCast));
  req.dedup_window_sec = opts.dedup.ToSeconds().value();
  req.order.queue = opts.queue;
  return SubmitTagged(req);
}

// InteractWithTarget with the IR default priority (StandardCast).
inline bool InteractWithTarget(CEntity issuer, CEntity target) noexcept {
  return InteractWithTarget(issuer, target, OrderOpts{.prio = Enum::OrderPriority::StandardCast});
}

// InteractWithTarget (DOTA_UNIT_ORDER_INTERACT_WITH_TARGET): Contextual interact with a target (tormentor, gate, outpost). (retired positional tail).
[[deprecated("используйте OrderOpts")]]
inline bool InteractWithTarget(CEntity issuer, CEntity target, Hash32 tag_hash, Enum::OrderPriority prio = Enum::OrderPriority::StandardCast, float dedup_window_sec = 0.05f, bool queue = false) noexcept {
  return InteractWithTarget(issuer, target, OrderOpts{.queue = queue, .prio = prio, .tag_hash = tag_hash, .dedup = Duration{dedup_window_sec}});
}

} // namespace dota::orders

// Unit methods (SAM-134): thin CNPC wrappers over the helpers above
// (SubmitTagged transport), declared on CNPC in dota/entities.hpp.
// Ability orders (CastOn/CastAt) stay free functions only (K6).
namespace dota {

inline void CNPC::MoveTo(Vector pos, orders::OrderOpts opts) const noexcept {
  orders::MoveToPosition(*this, pos, opts);
}

inline void CNPC::MoveToTarget(const CNPC &target, orders::OrderOpts opts) const noexcept {
  orders::MoveToTarget(*this, target, opts);
}

inline void CNPC::AttackMoveTo(Vector pos, orders::OrderOpts opts) const noexcept {
  orders::AttackMove(*this, pos, opts);
}

inline void CNPC::AttackTarget(const CNPC &target, orders::OrderOpts opts) const noexcept {
  orders::AttackTarget(*this, target, opts);
}

inline void CNPC::Hold() const noexcept {
  orders::HoldPosition(*this);
}

inline void CNPC::Hold(orders::OrderOpts opts) const noexcept {
  orders::HoldPosition(*this, opts);
}

inline void CNPC::PickUpItem(CEntity item, orders::OrderOpts opts) const noexcept {
  orders::PickupItem(*this, item, opts);
}

inline void CNPC::PickUpRune(CEntity rune, orders::OrderOpts opts) const noexcept {
  orders::PickupRune(*this, rune, opts);
}

inline void CNPC::PurchaseItem(int32_t item_id, orders::OrderOpts opts) const noexcept {
  orders::PurchaseItem(*this, item_id, opts);
}

inline void CNPC::Stop(orders::OrderOpts opts) const noexcept {
  orders::Stop(*this, opts);
}

inline void CNPC::Taunt(orders::OrderOpts opts) const noexcept {
  orders::Taunt(*this, opts);
}

inline void CNPC::Buyback() const noexcept {
  orders::Buyback(*this);
}

inline void CNPC::Buyback(orders::OrderOpts opts) const noexcept {
  orders::Buyback(*this, opts);
}

inline void CNPC::Glyph() const noexcept {
  orders::Glyph(*this);
}

inline void CNPC::Glyph(orders::OrderOpts opts) const noexcept {
  orders::Glyph(*this, opts);
}

inline void CNPC::MoveToDirection(Vector pos, Vector dir, orders::OrderOpts opts) const noexcept {
  orders::MoveToDirection(*this, pos, dir, opts);
}

inline void CNPC::Patrol(Vector pos, orders::OrderOpts opts) const noexcept {
  orders::Patrol(*this, pos, opts);
}

inline void CNPC::VectorTargetPosition(Vector pos, Vector dir, orders::OrderOpts opts) const noexcept {
  orders::VectorTargetPosition(*this, pos, dir, opts);
}

inline void CNPC::Radar() const noexcept {
  orders::Radar(*this);
}

inline void CNPC::Radar(orders::OrderOpts opts) const noexcept {
  orders::Radar(*this, opts);
}

inline void CNPC::Continue(orders::OrderOpts opts) const noexcept {
  orders::Continue(*this, opts);
}

inline void CNPC::CancelVectorTarget(orders::OrderOpts opts) const noexcept {
  orders::VectorTargetCanceled(*this, opts);
}

inline void CNPC::TakeItemFromNeutralItemStash(int32_t slot, orders::OrderOpts opts) const noexcept {
  orders::TakeItemFromNeutralItemStash(*this, slot, opts);
}

inline void CNPC::InteractWithTarget(const CNPC &target, orders::OrderOpts opts) const noexcept {
  orders::InteractWithTarget(*this, target, opts);
}

} // namespace dota
