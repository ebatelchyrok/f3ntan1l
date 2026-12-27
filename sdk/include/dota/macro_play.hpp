#pragma once

// B5-9 plan-spelled verbs for catalog areas 24.10/24.18/24.20/24.21/24.23
// (plan v3 O-24): gank ETA, buyback reserve, team economy, draft spec,
// push defenders.
// Companion areas need no new code and stay where they are:
// 24.10 nav::Eta + map_aware::PathDanger + awareness::LastSeen +
// monitors::GetActiveTeleportsStream, 24.18 CPlayer::BuybackCost/Cooldown/
// Surplus/CanBuyback/Buyback + Reliable/Unreliable/TotalGold + NetWorth +
// RespawnSeconds/Remaining, 24.20 CPlayer economy readers +
// Players::AllStream/AlliesStream/EnemiesStream, 24.21 GameRules draft
// reads (HeroPickPhase/AllDraftPhase/IsPlayerDraft/PlayerDraftPhase),
// 24.23 Entities::Towers/Buildings + TeamActions::CanUseGlyph/UseGlyph +
// World::EnemyHeroesNearCount + nav::Eta + map_aware::PathDanger.
// Strictly read-only, no new ABI verbs, no string domain calls: every
// threshold arrives as a caller argument. Namespace closers use `};` (a
// legal empty-declaration): tools/api_docs.py only tracks depth on `;`/`{`
// lines, so a bare `}` would desync it (see battlefield.hpp).

#include "dota/data_host.hpp"
#include "dota/nav.hpp"
#include "dota/player_economy.hpp"
#include "dota/query.hpp"

#include <cstddef>

namespace dota::gank {

// What: время подхода героя к точке (геометрия, без магии).
// Low-level: nav::Eta по дистанции до точки на моей скорости; опасность —
// аргумент вызывающей стороны (0 — без скидки, маршрут в тумане — O-16).
// Cost: чтения позиции и скорости; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Note: мёртвый/неподвижный/без позиции — доверие 0 (иначе nav::Eta дал бы
// конечный ETA к origin с доверием 1.0).
// Unit: Duration (тип возврата)
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — чтения позиции и скорости; без аллокаций.
// Source: —
// Since: —
inline fn::Estimate<Duration> EtaTo(CNPC me, Vector dest,
                                    float danger = 0.0f) noexcept {
  if (!me || !me.IsAlive()) {
    return fn::Estimate<Duration>(Duration{0.0f}, 0.0f,
                                  dota::Hash("dota::gank::EtaTo"));
  }
  const fn::Option<Vector> here = me.Pos();
  const float speed = me.MoveSpeed();
  if (!here.HasValue() || speed <= 0.0f) {
    return fn::Estimate<Duration>(Duration{0.0f}, 0.0f,
                                  dota::Hash("dota::gank::EtaTo"));
  }
  return nav::Eta(Distance{here->Dist2D(dest)}, Speed{speed}, danger);
}

// What: время подхода героя к цели ганка (позиция цели, без предсказания).
// Low-level: EtaTo до позиции цели; пустая/мёртвая цель — доверие 0.
// Cost: чтения двух позиций и скорости; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Note: последнее место под туманом — awareness::LastSeen, сюда передавать
// уже выбранную точку (оценка успеха — на планировщике вызывающей стороны).
// Unit: Duration (тип возврата)
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — чтения двух позиций и скорости; без аллокаций.
// Source: —
// Since: —
inline fn::Estimate<Duration> EtaTo(CNPC me, CHero target,
                                    float danger = 0.0f) noexcept {
  if (!target || !target.IsAlive()) {
    return fn::Estimate<Duration>(Duration{0.0f}, 0.0f,
                                  dota::Hash("dota::gank::EtaTo"));
  }
  const fn::Option<Vector> there = target.Pos();
  if (!there.HasValue()) {
    return fn::Estimate<Duration>(Duration{0.0f}, 0.0f,
                                  dota::Hash("dota::gank::EtaTo"));
  }
  return EtaTo(me, *there, danger);
}

}; // namespace dota::gank

namespace dota::death {

// What: останется ли выкуп после покупки на сумму cost (план §24.18).
// Low-level: чистая арифметика над CPlayer::TotalGold/BuybackCost.
// Cost: нет; без аллокаций.
// Thread: any.
// Note: предупреждение «покупка лишит выкупа» — на вызывающей стороне:
// !KeepsBuyback(me, price) перед покупкой поздно в игре.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет; без аллокаций.
// Source: —
// Since: —
inline bool KeepsBuyback(CPlayer me, Gold cost) noexcept {
  if (!me.IsValid()) {
    return false;
  }
  return (me.TotalGold().amount - cost.amount) >= me.BuybackCost().amount;
}

}; // namespace dota::death

namespace dota::economy {

// What: суммарный нетворс команды (план §24.20, разница сетей).
// Low-level: Players::AllInto со стековым буфером, сумма NetWorth по команде.
// Cost: один верб economies + скан до 24 записей; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: Gold (тип возврата)
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — один верб economies + скан до 24 записей; без аллокаций.
// Source: —
// Since: —
inline Gold TeamNetWorth(Enum::TeamNum team) noexcept {
  if (team == Enum::TeamNum::None) {
    return Gold{0};
  }
  CPlayer buf[24]{};
  const size_t n =
      Players::AllInto(std::span<CPlayer>(buf, 24));
  int32_t total = 0;
  for (size_t i = 0; i < n; ++i) {
    if (buf[i].IsValid() && buf[i].Team() == team) {
      total += buf[i].NetWorth().amount;
    }
  }
  return Gold{total};
}

// What: лидерство по нетворсу (Radiant минус Dire, план §24.20).
// Low-level: два TeamNetWorth; прогноз графика — на вызывающей стороне.
// Cost: два скана economies; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Unit: Gold (тип возврата)
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — два скана economies; без аллокаций.
// Source: —
// Since: —
inline Gold Lead() noexcept {
  const Gold radiant = TeamNetWorth(Enum::TeamNum::Radiant);
  const Gold dire = TeamNetWorth(Enum::TeamNum::Dire);
  return Gold{radiant.amount - dire.amount};
}

}; // namespace dota::economy

namespace dota::draft {

// What: статическая строка героя для оценки состава (план §24.21).
// Low-level: host_data::FindHero, без новых вербов; null когда нет.
// Cost: один поиск по таблице; без аллокаций.
// Thread: any; строки хоста иммутабельны.
// Note: пики/баны и предложение трёх пиков — на вызывающей стороне
// (чтение фаз — GameRules::HeroPickPhase/AllDraftPhase/IsPlayerDraft,
// сетевая статистика — только по kCapNet, выбор — только пользователем).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — один поиск по таблице; без аллокаций.
// Source: db::HeroSpec
// Since: —
inline const db::HeroSpec *SpecOf(HeroId hero) noexcept {
  return host_data::FindHero(hero);
}

}; // namespace dota::draft

namespace dota::push {

// What: сколько живых видимых врагов рядом с точкой пуша (план §24.23).
// Low-level: World::EnemyHeroesNearCount от локального героя; без него — 0.
// Cost: скан героев + фильтры; без аллокаций.
// Thread: game thread, любая фаза чтения сущностей.
// Note: решение «уходи сейчас» — на вызывающей стороне: порог числа и
// оставшееся окно считает плагин (nav::Eta + PathDanger + GlyphCooldown).
// Unit: —
// Thread level: Game
// Phase: game thread, любая фаза чтения сущностей.
// Price: Cheap — скан героев + фильтры; без аллокаций.
// Source: —
// Since: —
inline size_t DefendersNear(Vector pos, Distance radius) noexcept {
  const CHero me = ::dota::Heroes::GetLocal();
  if (!me) {
    return 0;
  }
  return World::EnemyHeroesNearCount(pos, me, radius);
}

}; // namespace dota::push
