#pragma once

// B5-8 plan-spelled verbs for catalog areas 24.1-24.4/24.7-24.9/24.16-24.17/
// 24.19/24.22 (plan v3 O-24): lane meet/equilibrium, kill window, stack pull
// time, courier delivery ETA, next rune.
// Companion areas need no new code and stay where they are:
// 24.2 farm::BestLastHit + HealthPrediction + damage::Predict,
// 24.3 farm::SafeFarmSpot + Camps + World::IsPositionSafeForFarming +
// nav::Eta, 24.4 GameRules::MinutePhase/IsInStackPullWindow +
// mapobj::NextWindowIn/WindowOpen, 24.8 CWard + vision::* +
// map_aware::WardSpot, 24.9 awareness::*, 24.16 monitors::GetRoshanStatus +
// timers::Timers + Entities::Towers/Buildings, 24.17 GameRules::Next*In +
// map_aware::NextObjective + CNPC::PickUpRune, 24.19 timers::Timers::Next +
// GameRules + fn::timers, 24.22 monitors::GetActiveTeleports* +
// World::HasIncomingEnemyTeleportNear + nav::Eta.
// Strictly read-only, no new ABI verbs, no string domain calls: every
// threshold arrives as a caller argument. Namespace closers use `};` (a
// legal empty-declaration): tools/api_docs.py only tracks depth on `;`/`{`
// lines, so a bare `}` would desync it (see battlefield.hpp).

#include "dota/clash.hpp"
#include "dota/map_aware.hpp"
#include "dota/nav.hpp"
#include "dota/player_economy.hpp"
#include "dota/prediction.hpp"
#include "dota/world_objects.hpp"

namespace dota::lane {

// What: точка встречи волн на линии (центр будущего столкновения).
// Low-level: PredictClash(lane).clash_pos, без новых вербов.
// Cost: как PredictClash (скан крипов + кластеризация); без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Note: при отсутствии волн/API прогноз невалиден (is_valid == false) и
// Meet возвращает Vector{} (origin) — неотличимо от валидной точки;
// валидность смотреть в lane::Equilibrium(lane).is_valid.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — как PredictClash (скан крипов + кластеризация); без аллокаций.
// Source: —
// Since: —
inline Vector Meet(Enum::LaneId lane) noexcept {
  return PredictClash(lane).clash_pos;
}

// What: фронт линии и прогноз смещения (валидность — поле is_valid).
// Low-level: PredictClash(lane) под именем из плана, без новых вербов.
// Cost: как PredictClash (скан крипов + кластеризация); без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — как PredictClash (скан крипов + кластеризация); без аллокаций.
// Source: —
// Since: —
inline LaneClashPredictionAbi Equilibrium(Enum::LaneId lane) noexcept {
  return PredictClash(lane);
}

}; // namespace dota::lane

namespace dota::attack {

// Доверие успеха KillWindow: урон ожидаемый (крит/блок/броня — роллы),
// а не гарантированный, поэтому строго меньше 1.0.
static constexpr float kKillWindowConfidence = 0.9f;

// What: когда моя следующая атака убьёт крипа (0 — бью сейчас).
// Low-level: HealthPrediction::OptimalAttackWaitTime — значение и наличие
// окна; пусто/неубиваемый — доверие 0.
// Cost: чтения урона/здоровья/регена плюс трекеры входящего; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Note: окно считается одним вызовом OptimalAttackWaitTime: отдельный гейт
// CanKillWithAttack избыточен (тот же PredictHP при моей посадке) и прятал
// бы отложенное окно, когда добивание открывается после входящего урона
// союзников/башни, — такой случай возвращает wait > 0 с тем же доверием.
// Отрицательный sentinel («окна нет») — доверие 0, а не кламп в 0
// (см. kNoWindowSentinelSec в prediction.hpp).
// Unit: Duration (тип возврата)
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — чтения урона/здоровья/регена плюс трекеры входящего; без аллокаций.
// Source: —
// Since: —
inline fn::Estimate<Duration> KillWindow(CNPC me, CNPC creep) noexcept {
  const Duration wait = HealthPrediction::OptimalAttackWaitTime(me, creep);
  if (wait.seconds < 0.0f) {
    return fn::Estimate<Duration>(Duration{-1.0f}, 0.0f,
                                  dota::Hash("dota::attack::KillWindow"));
  }
  return fn::Estimate<Duration>(wait, kKillWindowConfidence,
                                dota::Hash("dota::attack::KillWindow"));
}

}; // namespace dota::attack

namespace dota::stack {

// What: время подхода героя к центру лагеря (геометрия, без магии).
// Low-level: nav::Eta по дистанции до Center() лагеря на моей скорости;
// опасность — аргумент вызывающей стороны (0 — без скидки).
// Cost: чтения двух позиций и скорости; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Note: меряет до Center(), а не до точки пулла/спота отвода — точку пулла
// считает плагин. Мёртвый/неподвижный/без позиции/пустой лагерь — доверие 0
// (иначе nav::Eta дал бы конечный ETA к origin с доверием 1.0).
// Unit: Duration (тип возврата)
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — чтения двух позиций и скорости; без аллокаций.
// Source: —
// Since: —
inline fn::Estimate<Duration> PullTime(CNPC me, CCampBox camp,
                                       float danger = 0.0f) noexcept {
  if (!me || !camp || !me.IsAlive()) {
    return fn::Estimate<Duration>(Duration{0.0f}, 0.0f,
                                  dota::Hash("dota::stack::PullTime"));
  }
  const fn::Option<Vector> here = me.Pos();
  const float speed = me.MoveSpeed();
  if (!here.HasValue() || speed <= 0.0f) {
    return fn::Estimate<Duration>(Duration{0.0f}, 0.0f,
                                  dota::Hash("dota::stack::PullTime"));
  }
  return nav::Eta(Distance{here->Dist2D(camp.Center())}, Speed{speed}, danger);
}

}; // namespace dota::stack

namespace dota::courier {

// What: время доставки курьера в точку (оценка, не обещание).
// Low-level: nav::Eta по дистанции на скорости курьера; опасность —
// аргумент вызывающей стороны (маршрут в обход — на ней же, см. O-16).
// Cost: чтения двух позиций и скорости; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Note: мёртвый курьер — доверие 0, сырое значение — RespawnRemaining
// (умная отмена доставки строится поверх этой пары, см. 24.7);
// неподвижный/без позиции — доверие 0.
// Unit: Duration (тип возврата)
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — чтения двух позиций и скорости; без аллокаций.
// Source: —
// Since: —
inline fn::Estimate<Duration> DeliveryEta(CCourier c, Vector dest,
                                          float danger = 0.0f) noexcept {
  if (!c) {
    return fn::Estimate<Duration>(Duration{0.0f}, 0.0f,
                                  dota::Hash("dota::courier::DeliveryEta"));
  }
  if (!c.IsAlive() || c.State() == Enum::CourierState::Dead) {
    return fn::Estimate<Duration>(c.RespawnRemaining(), 0.0f,
                                  dota::Hash("dota::courier::DeliveryEta"));
  }
  const fn::Option<Vector> here = c.Pos();
  const float speed = c.MoveSpeed();
  if (!here.HasValue() || speed <= 0.0f) {
    return fn::Estimate<Duration>(Duration{0.0f}, 0.0f,
                                  dota::Hash("dota::courier::DeliveryEta"));
  }
  return nav::Eta(Distance{here->Dist2D(dest)}, Speed{speed}, danger);
}

}; // namespace dota::courier

namespace dota::runes {

// What: ближайшая руна (in == 0 — видна) или ближайший таймер спавна.
// Low-level: map_aware::NextObjective под именем из плана, без новых вербов.
// Cost: как NextObjective (скан рун, иначе три верба таймеров); без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — как NextObjective (скан рун, иначе три верба таймеров); без аллокаций.
// Source: —
// Since: —
inline fn::Option<map_aware::ObjectiveTimer> Next(CHero me) noexcept {
  return map_aware::NextObjective(me);
}

}; // namespace dota::runes
