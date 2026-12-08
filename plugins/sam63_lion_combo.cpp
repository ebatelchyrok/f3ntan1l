// SAM-63 эталон (а): комбо Lion из главы 10 — как есть, без упрощений.
//
// Только публичный SDK: core (combo::Sequencer + typed Lion),
// high-сахар отсутствует, low-эквивалент — в комментарии ниже. Ноль
// строк-имён игры (AbilityId/типы из кодогена), ноль ручных перечислений
// сущностей (World::Heroes-цепочка). Асинхронность — сендер-конвейер тика
// (fn::exec::Just/Then) в fn::Scope: завершается inline в Spawn, поэтому
// детерминирован и не блокирует игровой поток; параллелизм — .par()
// (ParQuery) при отборе кандидатов в caller-буфер.

#include <dota/omni.hpp>

using namespace dota;

class Sam63LionCombo {
  combo::Sequencer seq_{};
  fn::Scope scope_{};
  Handle cur_target_{};

  void StepCombo(heroes::Lion lion, CNPC target) noexcept {
    if (!lion || !target || !target.IsAlive())
      return;
    // Пул в порядке приоритета автора: Voodoo -> Impale -> Finger.
    CAbility pool[3] = {
        lion.Voodoo().RawAbility(),
        lion.Impale().RawAbility(),
        lion.FingerOfDeath().RawAbility(),
    };
    // Sequencer планирует один раз и шагает по тикам: Start каждый тик
    // перепланировал бы комбо и вечно стрелял первым шагом до Finger.
    if (!seq_.Active() || cur_target_ != target.Id()) {
      seq_.Start(lion, target,
                 std::span<const CAbility>(pool, 3));
      cur_target_ = target.Id();
    }
    seq_.Tick(lion);
  }

public:
  void OnUnload() { scope_.Clear(); }

  void OnUpdate() {
    CHero me = World::LocalHero();
    if (!me || !me.IsAlive())
      return;
    heroes::Lion lion = me.As<heroes::Lion>().ValueOr(heroes::Lion{});
    if (!lion)
      return;

    // Параллельный сбор кандидатов (.par) в caller-буфер; выбор ближайшей —
    // серийно по индексному порядку (детерминирован, бит-в-бит с ClosestTo).
    auto enemies =
        World::Heroes().EnemiesOf(me).Alive().NotDormant().ExcludeIllusions();
    CHero buf[32]{};
    const size_t n =
        enemies.par().collect_into(std::span<CHero>(buf, 32));
    if (n == 0)
      return;
    size_t best = 0;
    Distance best_d = buf[0].DistanceTo(me);
    for (size_t i = 1; i < n; ++i) {
      const Distance d = buf[i].DistanceTo(me);
      if (d.units < best_d.units) {
        best = i;
        best_d = d;
      }
    }
    const CNPC target = buf[best];

    // Шаг комбо — сендером в scope (inline-sync: завершается в Spawn;
    // scope даёт границу жизни и отмену при выгрузке; fallback при
    // переполнении scope — тот же шаг напрямую).
    auto tick = fn::exec::Just() | fn::exec::Then([this, lion, target]() noexcept {
                  StepCombo(lion, target);
                });
    if (!scope_.Spawn(std::move(tick)))
      StepCombo(lion, target);
    scope_.Clear();
  }
};

// Low-level эквивалент выдачи шага (без combo.hpp):
//   OrderEvent ev{}; ev.order = OrderType::CastTarget; ev.issuer = me.Id();
//   ev.ability = spell.Id(); ev.target_unit = tgt.Id(); ev.queue = false;
//   low::EmitOrder(ev, (int32_t)Enum::OrderPriority::ComboCast, 250);

DOTA_SCRIPT(Sam63LionCombo)
