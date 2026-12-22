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
inline Vector Meet(Enum::LaneId lane) noexcept {
  return PredictClash(lane).clash_pos;
}

// What: фронт линии и прогноз смещения (валидность — поле is_valid).
// Low-level: PredictClash(lane) под именем из плана, без новых вербов.
// Cost: как PredictClash (скан крипов + кластеризация); без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
inline LaneClashPredictionAbi Equilibrium(Enum::LaneId lane) noexcept {
  return PredictClash(lane);
}

}; // namespace dota::lane

namespace dota::attack {

// What: когда моя следующая атака убьёт крипа (0 — бью сейчас).
// Low-level: HealthPrediction::CanKillWithAttack (доверие) +
// OptimalAttackWaitTime (значение); пусто/неубиваемый — доверие 0.
// Cost: чтения урона/здоровья/регена плюс трекеры входящего; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
inline fn::Estimate<Duration> KillWindow(CNPC me, CNPC creep) noexcept {
  if (!HealthPrediction::CanKillWithAttack(me, creep)) {
    return fn::Estimate<Duration>(Duration{-1.0f}, 0.0f,
                                  dota::Hash("dota::attack::KillWindow"));
  }
  const Duration wait = HealthPrediction::OptimalAttackWaitTime(me, creep);
  const float w = wait.seconds >= 0.0f ? wait.seconds : 0.0f;
  return fn::Estimate<Duration>(Duration{w}, 1.0f,
                                dota::Hash("dota::attack::KillWindow"));
}

}; // namespace dota::attack

namespace dota::stack {

// What: время подхода героя к точке пулла лагеря (геометрия, без магии).
// Low-level: nav::Eta по дистанции до центра лагеря на моей скорости;
// опасность — аргумент вызывающей стороны (0 — без скидки).
// Cost: чтения двух позиций и скорости; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
inline fn::Estimate<Duration> PullTime(CNPC me, CCampBox camp,
                                       float danger = 0.0f) noexcept {
  if (!me) {
    return fn::Estimate<Duration>(Duration{0.0f}, 0.0f,
                                  dota::Hash("dota::stack::PullTime"));
  }
  const Vector here = me.Pos().ValueOr(Vector{});
  return nav::Eta(Distance{here.Dist2D(camp.Center())},
                  Speed{me.MoveSpeed()}, danger);
}

}; // namespace dota::stack

namespace dota::courier {

// What: время доставки курьера в точку (оценка, не обещание).
// Low-level: nav::Eta по дистанции на скорости курьера; опасность —
// аргумент вызывающей стороны (маршрут в обход — на ней же, см. O-16).
// Cost: чтения двух позиций и скорости; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
inline fn::Estimate<Duration> DeliveryEta(CCourier c, Vector dest,
                                          float danger = 0.0f) noexcept {
  if (!c) {
    return fn::Estimate<Duration>(Duration{0.0f}, 0.0f,
                                  dota::Hash("dota::courier::DeliveryEta"));
  }
  const Vector here = c.Pos().ValueOr(Vector{});
  return nav::Eta(Distance{here.Dist2D(dest)}, Speed{c.MoveSpeed()}, danger);
}

}; // namespace dota::courier

namespace dota::runes {

// What: ближайшая руна (in == 0 — видна) или ближайший таймер спавна.
// Low-level: map_aware::NextObjective под именем из плана, без новых вербов.
// Cost: как NextObjective (скан рун, иначе три верба таймеров); без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
inline fn::Option<map_aware::ObjectiveTimer> Next(CHero me) noexcept {
  return map_aware::NextObjective(me);
}

}; // namespace dota::runes
