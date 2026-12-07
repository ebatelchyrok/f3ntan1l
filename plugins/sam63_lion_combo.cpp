// SAM-63 эталон (а): комбо Lion из главы 10 — как есть, без упрощений.
//
// Только публичный SDK: core (combo::PlanCombo/CommitCombo + typed Lion),
// high-сахар отсутствует, low-эквивалент — в комментарии ниже. Ноль
// строк-имён игры (AbilityId/типы из кодогена), ноль ручных перечислений
// сущностей (World::Heroes-цепочка). Комбо шагает синхронно по тикам
// (Sequencer: один тик = один шаг плана) — это осознанно: асинхронность
// набора демонстрируют эталоны (в) сендер-конвейер и (г) .par()/сендер,
// см. построчные решения в docs/sdk_ideal_gap.md §11.

#include <dota/omni.hpp>

using namespace dota;

class Sam63LionCombo {
  combo::Sequencer seq_{};
  Handle cur_target_{};

public:
  void OnUpdate() {
    CHero me = World::LocalHero();
    if (!me || !me.IsAlive())
      return;
    heroes::Lion lion = me.As<heroes::Lion>().ValueOr(heroes::Lion{});
    if (!lion)
      return;

    auto enemies =
        World::Heroes().EnemiesOf(me).Alive().NotDormant().ExcludeIllusions();
    auto target = enemies.ClosestTo(me);
    if (!target.HasValue())
      return;

    // Пул в порядке приоритета автора: Voodoo -> Impale -> Finger.
    CAbility pool[3] = {
        lion.Voodoo().RawAbility(),
        lion.Impale().RawAbility(),
        lion.FingerOfDeath().RawAbility(),
    };
    // Sequencer планирует один раз и шагает по тикам: Start каждый тик
    // перепланировал бы комбо и вечно стрелял первым шагом до Finger.
    if (!seq_.Active() || cur_target_ != target->Id()) {
      seq_.Start(lion, *target,
                 std::span<const CAbility>(pool, 3));
      cur_target_ = target->Id();
    }
    seq_.Tick(lion);
  }
};

// Low-level эквивалент выдачи шага (без combo.hpp):
//   OrderEvent ev{}; ev.order = OrderType::CastTarget; ev.issuer = me.Id();
//   ev.ability = spell.Id(); ev.target_unit = tgt.Id(); ev.queue = false;
//   low::EmitOrder(ev, (int32_t)Enum::OrderPriority::ComboCast, 250);

DOTA_SCRIPT(Sam63LionCombo)
