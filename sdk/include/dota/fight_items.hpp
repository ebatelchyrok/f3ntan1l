#pragma once

// B5-7 plan-spelled verbs for catalog areas 24.6/24.11/24.13/24.15
// (plan v3 O-24): inventory swaps, fight scoring, dodge queries, micro.
// Companion areas need no new code and stay where they are:
// 24.5 build::NextBuy/BuildCost, 24.12 combo::PlanCombo/CommitCombo (+
// ReadyCount below in spirit, lives in combo.hpp), 24.14 combat::Orbwalker +
// attack::CycleOf, 24.24 HealthPrediction::IncomingDamage/PredictHP +
// survive::WillSurvive, 24.25
// heroes/ packs, 24.26 CHero::TalentIsLearned/Facets, 24.27
// awareness::GetLastSeen + vision::TrueSightAt, 24.28 CModifier::IsAura.
// Strictly read-only except inv::Swap (one MoveItem order, kCapOrders).
// No new ABI verbs, no string domain calls, no mechanic constants: every
// threshold arrives as a caller argument. Namespace closers use `};` (a
// legal empty-declaration): tools/api_docs.py only tracks depth on `;`/`{`
// lines, so a bare `}` would desync it (see battlefield.hpp).

#include "dota/combat.hpp"
#include "dota/entities.hpp"
#include "dota/prediction.hpp"

namespace dota::inv {

// What: можно ли переложить предмет (валиден, лежит у me, слот отличается).
// Low-level: CItem::Slot + CNPC::GetItemInSlot, без новых вербов.
// Cost: до двух чтений инвентаря; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — до двух чтений инвентаря; без аллокаций.
// Source: —
// Since: —
inline bool CanSwap(CNPC me, CItem item, Enum::InventorySlot to) noexcept {
  if (!me || !item)
    return false;
  const int32_t from = item.Slot();
  if (from == static_cast<int32_t>(to))
    return false;
  const CItem held =
      me.GetItemInSlot(static_cast<Enum::InventorySlot>(from));
  return held && held.Id() == item.Id();
}

// What: переложить предмет из слота в слот (профиль раскладки, kCapOrders).
// Low-level: CanSwap-гарда, затем CNPC::SwapItems (MoveItem-ордер).
// Cost: гвард плюс один ордер; без аллокаций.
// Thread: game thread, фаза приказов; правило «не парковать нужный в бою
// предмет в рюкзак» — на вызывающей стороне (см. страницу области 24.6).
// Unit: —
// Thread level: Game
// Phase: game thread, фаза приказов; правило «не парковать нужный в бою предмет в рюкзак» — на вызывающей стороне (см. страницу области 24.6).
// Price: Cheap — гвард плюс один ордер; без аллокаций.
// Source: —
// Since: —
inline bool Swap(CNPC me, Enum::InventorySlot from,
                 Enum::InventorySlot to) noexcept {
  if (!me)
    return false;
  if (!CanSwap(me, me.GetItemInSlot(from), to))
    return false;
  me.SwapItems(from, to);
  return true;
}

}; // namespace dota::inv

namespace dota::fight {

// What: угроза врага для выбора цели (больше — опаснее, план §24.11).
// Low-level: combat::detail_combat::ScoreCandidate с HighestThreat,
// знак перевёрнут (там lower-is-better); иллюзии, неуязвимые, мёртвые,
// спящие и неубиваемые дают 0 — правило «не тратить ульт на иллюзию»
// и «не бить неуязвимую цель» прямо в метрике.
// Cost: чтения урона/уровня/позиций; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — чтения урона/уровня/позиций; без аллокаций.
// Source: —
// Since: —
inline float Threat(CHero me, CNPC enemy) noexcept {
  if (!me || !enemy)
    return 0.0f;
  if (!enemy.IsAlive() || enemy.IsDormant() || enemy.IsUnkillable() ||
      enemy.IsIllusion() || enemy.IsInvulnerable())
    return 0.0f;
  const CHero foe(enemy.Id(), enemy.ModuleScope());
  return -combat::detail_combat::ScoreCandidate(
      me, foe, combat::TargetPriority::HighestThreat, Vector{});
}

// What: оценка убиваемости цели (меньше — легче убить, план §24.11).
// Low-level: CNPC::EffectiveHP, без новых вербов; тип урона выбирает
// вызывающая сторона (магический бурст считает по Magical).
// Cost: одно чтение; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — одно чтение; без аллокаций.
// Source: —
// Since: —
inline float Value(CNPC target,
                   Enum::DamageType type = Enum::DamageType::Physical) noexcept {
  if (!target)
    return 0.0f;
  return target.EffectiveHP(type);
}

}; // namespace dota::fight

namespace dota::dodge {

// What: число угроз, попадающих в меня за окно (снаряды + атаки, §24.13).
// Low-level: Projectiles::IncomingToStream +
// AttackTracker::IncomingAttacksOnStream, фильтр по времени.
// Cost: два верба со стековыми буферами до 64 записей; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — два верба со стековыми буферами до 64 записей; без аллокаций.
// Source: —
// Since: —
inline size_t IncomingCount(CNPC me, Duration within) noexcept {
  if (!me || !(within.seconds > 0.0f))
    return 0;
  size_t n = 0;
  for (const TrackingProjectile &p : Projectiles::IncomingToStream(me)) {
    if (!p.IsEvaded() && p.RemainingTime() <= within)
      ++n;
  }
  const float now =
      (detail::g_Api && detail::g_Api->GameRules_GetGameTime)
          ? detail::g_Api->GameRules_GetGameTime()
          : 0.0f;
  for (const AttackRecord &a : AttackTracker::IncomingAttacksOnStream(me)) {
    const float rem = a.LandingTime() - now;
    if (rem >= 0.0f && rem <= within.seconds)
      ++n;
  }
  return n;
}

// What: стоит ли тратить средство уклонения (порог — доля max HP, §24.13).
// Low-level: чистая арифметика над аргументами, ни во что не lowers.
// Cost: нет; без аллокаций.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет; без аллокаций.
// Source: —
// Since: —
inline bool WorthDodging(Damage estimate, Health max_hp, float frac) noexcept {
  if (!(frac > 0.0f) || !(max_hp.value > 0))
    return false;
  return estimate.value >= frac * static_cast<float>(max_hp.value);
}

}; // namespace dota::dodge

namespace dota::micro {

// What: подконтролен ли юнит владельцу (иллюзии/призывы, план §24.15).
// Low-level: CEntity::Owner (Entity_GetOwner), сравнение handle.
// Cost: один верб; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — один верб; без аллокаций.
// Source: —
// Since: —
inline bool IsControlledBy(CNPC unit, CHero owner) noexcept {
  if (!unit || !owner)
    return false;
  return unit.Owner().Id() == owner.Id();
}

}; // namespace dota::micro

namespace dota::survive {

// What: проживу ли под этим уроном окно (план §24.24).
// Low-level: HealthPrediction::PredictHP, без новых вербов; подсказка
// «пей сейчас» — решение пользовательского плагина поверх этого запроса.
// Cost: трекеры снарядов/атак; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — трекеры снарядов/атак; без аллокаций.
// Source: —
// Since: —
inline bool WillSurvive(CNPC me, Duration window) noexcept {
  if (!me)
    return false;
  return HealthPrediction::PredictHP(me, window) > 0.0f;
}

}; // namespace dota::survive
