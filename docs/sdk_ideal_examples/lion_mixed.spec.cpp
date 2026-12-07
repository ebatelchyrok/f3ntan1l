// SAM-56 [1/8]. Эталон Lion-комбо, вариант (в): СМЕСЬ (ближе всего к гл. 10).
// Статус: НЕ СОБИРАЕТСЯ (падающий спек). Low-level там, где нужен контроль
// (резолв, emission), core — доменная логика, high (query/exec/sim) —
// поверх; каждая high-строка разложима в low-level (см. комментарии).
// COMPILE-GATE: копия файла компилируется как плагин с -DSAM56_SPEC_GATE
// после G-T-03, G-P-01, G-E-01, G-SIM-01.
//
// Защита от случайного подхвата сборкой — содержимым, а не только
// расположением в docs/ (см. docs/sdk_ideal_gap.md §8): без SAM56_SPEC_GATE
// файл не транслируется.
#ifndef SAM56_SPEC_GATE
#error "SAM-56 ideal spec: not a translation unit (see docs/sdk_ideal_gap.md)"
#endif

#include <dota/script.hpp>
// #include <dota/query.hpp>   // сегодня: UnitStream без .par() (G-P-01)
// #include <dota/sim.hpp>     // нет (G-SIM-01)
// #include <fn/exec.hpp>      // нет let_value/upon_error/timeout (G-E-01)

using namespace dota;

class LionComboMixed {
  CHero me_;
  CAbility finger_;
  bool scan_armed_ = true;

public:
  void OnLoad() {
    me_ = script::Me();
    finger_ = me_.Ability<abilities::LionFingerOfDeath>().value_or(CAbility{});
    // Желаемое (G-T-03, G-P-01): типизированная подписка с backpressure.
    // ctx.events().on<PlayerRespawned>()
    //    .on(Phase<TickPhase::Think>()).buffer(8, Overflow::DropOldest)
    //    .subscribe([this](const PlayerRespawned&) { scan_armed_ = true; });
  }

  void OnThink() { // фаза Think (G-P-01/М1): сегодня вызывается из OnUpdate
    if (!scan_armed_ || !finger_ || !finger_.IsReady()) return;

    // Желаемое (G-P-01): auto snap = World::Snapshot();
    //   auto candidates = snap.Heroes().par().enemies_of(me).alive()
    //     .in_radius_of(me, finger_.CastRange() + 150_u).filter(...).collect();
    // Low-level эквивалент коллекции — Heroes_InRadius + ручной фильтр.
    const Distance range = finger_.CastRange() + Distance{150.0f};
    for (CHero foe :
         World::Heroes().EnemiesOf(me_).Alive().exclude_illusions().in_radius_of(me_, range)) {
      if (foe.IsMagicImmune() || foe.IsLinkensProtected()) continue;
      // Желаемое (G-SIM-01): what-if на fork'е снапшота, Sim-2.
      //   auto w = sim::World::from_snapshot(snap, Circle{foe.Position(), 600_u},
      //                                      SimLevel::Combat);
      //   if (!w || !w->cast(finger_, foe)) continue;
      //   w->advance(finger_.CastPoint() + 0.25_s);
      //   if (w->alive(foe)) continue;
      // Core-приближение сегодня: сравнение урона и HP (прозрачно, без магии).
      if (finger_.DamageValue(finger_.Level()).value <
          foe.EffectiveHP(Enum::DamageType::Magical).value)
        continue;
      // Желаемое (G-T-04, G-SIM-01): перепроверка свежести платформой.
      auto r = finger_.CastTarget(foe, ExpectedState{foe});
      if (r) {
        Humanizer::Confirm(r->tag); // свой ордер узнаём в OrderEvent по OrderTag
        return;
      }
    }
  }

  void OnUpdate() { OnThink(); } // костыль до фаз тика (G-P-01)
};
