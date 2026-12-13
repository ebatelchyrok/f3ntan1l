// SAM-63 эталон (а): комбо Lion из главы 10 — как есть, без упрощений.
//
// Только публичный SDK: core (combo::Sequencer + typed Lion),
// high-сахар отсутствует, low-эквивалент — в комментарии ниже. Ноль
// строк-имён игры (AbilityId/типы из кодогена), ноль ручных перечислений
// сущностей (World::Heroes-цепочка). Параллелизм — настоящий: отбор
// кандидатов — .par() (ParQuery) в caller-буфер, выбор ближайшей — серийно
// по индексному порядку (детерминирован). Шаг комбо идёт напрямую на игровом
// потоке — осознанно, по закону affinity (CanEmitOrders<WorkerPoolScheduler>
// == false; Just|Then-театр прошлого варианта убран, scope не нужен:
// незавершённых работ между тиками нет).

#include <dota/combo.hpp>
#include <dota/heroes/lion.hpp>
#include <dota/par_query.hpp>
#include <dota/plugin.hpp>

using namespace dota;

class Sam63LionCombo {
  combo::Sequencer seq_{};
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
  void OnUnload() {}

  void OnUpdate() {
    CHero me = World::LocalHero();
    if (!me || !me.IsAlive())
      return;
    heroes::Lion lion = me.As<heroes::Lion>().ValueOr(heroes::Lion{});
    if (!lion)
      return;

    // Параллельный сбор кандидатов (.par) в caller-буфер; выбор ближайшей —
    // серийно по индексному порядку (детерминирован, бит-в-бит с ClosestTo).
    // Буфер честный: collect_into режет по размеру, поэтому при полном буфере
    // сверяем полный count и докатываем точным серийным проходом — молча не режем.
    auto enemies =
        World::Heroes().EnemiesOf(me).Alive().NotDormant().ExcludeIllusions();
    constexpr size_t kCap = 32;
    CHero buf[kCap]{};
    const auto pq = enemies.par();
    const size_t n = pq.collect_into(std::span<CHero>(buf, kCap));
    if (n == 0)
      return;
    if (n == kCap && pq.count() > n) {
      // Переполнение буфера: ближайший — полным серийным проходом.
      bool found = false;
      CHero nearest{};
      Distance nearest_d{};
      for (const CHero &h : enemies) {
        const Distance d = h.DistanceTo(me);
        if (!found || d.units < nearest_d.units) {
          found = true;
          nearest = h;
          nearest_d = d;
        }
      }
      if (!found)
        return;
      StepCombo(lion, nearest);
      return;
    }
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

    // Шаг комбо — напрямую: Sequencer уже шагает по тикам, ордера уходят
    // с игрового потока (affinity-закон, см. шапку).
    StepCombo(lion, target);
  }
};

// Low-level эквивалент выдачи шага (без combo.hpp):
//   OrderEvent ev{}; ev.order = OrderType::CastTarget; ev.issuer = me.Id();
//   ev.ability = spell.Id(); ev.target_unit = tgt.Id(); ev.queue = false;
//   low::EmitOrder(ev, (int32_t)Enum::OrderPriority::ComboCast, 250);

DOTA_SCRIPT(Sam63LionCombo)
