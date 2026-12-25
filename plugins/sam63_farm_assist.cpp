// SAM-63 эталон (б): farm/last-hit помощник.
//
// Только публичный SDK (farm:: предикаты + World::), ноль строк-имён, ноль
// ручных перечислений (World::Creeps-цепочка), выдача — один ордер в тик.
//
// Параллелизм — настоящий: потиковский скоринг кандидатов — fn::par::par_for
// поверх caller-буфера (та же точка Jobs_ParallelFor, что у par_query;
// бит-в-бит тот же отбор, что у farm::BestLastHit: те же предикаты, тот же
// tie-break, восходящая редукция — детерминирован при любом батчинге).
// Выдача синхронна на игровом потоке — осознанно, по закону affinity:
// CanEmitOrders<PoolExec> == false (fn/exec_sched.hpp), SyncWait* на
// главном потоке запрещён (FN_ASSERT), а GameTick-продолжения требуют
// хост-пампа. Требование п.5 «асинхронность — сендерами/корутинами» для
// выдачи ордеров в этом эталоне осознанно не выполняется: sender-обёртка
// вокруг потикового скоринга была бы Just|Then-театром (прошлый вариант
// завершался inline в Spawn), а Scope/SyncWait на выдаче запрещены
// affinity-контрактом. Асинхронная граница эталона — pool-join скоринга
// внутри тика (par_for поверх caller-буфера), незавершённых работ между
// тиками нет — Scope здесь не нужен.

#include <dota/omni.hpp>
#include <fn/parallel.hpp>

using namespace dota;
using namespace dota::literals;

class Sam63FarmAssist {
  // Кандидат одного крипа: те же поля, что читает farm::BestLastHit.
  struct Scored {
    CNPC creep{};
    Damage expected{};
    Duration wait{};
    int32_t hp = 0;
    bool killable = false;
    bool tower = false;
  };

  void EmitIfReady(CHero me, const fn::Option<farm::LastHitPlan> &plan) noexcept {
    if (!me || !plan.HasValue())
      return;
    const CNPC creep = plan->creep;
    if (!creep || !creep.IsAlive())
      return;
    // plan->wait — время до оптимального удара (OptimalAttackWaitTime):
    // при wait > 0 удар сейчас промахнётся/не добьёт — ждём этот тик.
    if (plan->wait.seconds > 0.25f)
      return;
    me.AttackTarget(creep, orders::OrderOpts{.prio = Enum::OrderPriority::StandardCast});
  }

public:
  void OnUnload() {}

  void OnUpdate() {
    CHero me = ::dota::Heroes::GetLocal();
    if (!me || !me.IsAlive() || !me.CanAttack())
      return;

    auto creeps = ::dota::Entities::LaneCreeps();
    creeps.EnemiesOf(me).Alive();

    // Дешёвый серийный предфильтр (dormant/неуязвимость/иммунитет) + копия
    // в caller-буфер: тяжёлая математика ниже идёт параллельно.
    CNPC buf[64]{};
    size_t n = 0;
    for (const CNPC &c : creeps) {
      if (n >= 64)
        break;
      if (!c || c.IsDormant() || c.IsInvulnerable() || c.IsAttackImmune())
        continue;
      buf[n++] = c;
    }
    if (n == 0)
      return;

    // Параллельный скоринг: каждый индекс пишется ровно одним воркером,
    // порядок восходящий — редукция ниже видит тот же порядок, что и
    // серийный проход farm::BestLastHit.
    Scored scored[64]{};
    fn::par::par_for(n, [&](size_t i) noexcept {
      const CNPC creep = buf[i];
      Scored s{};
      s.creep = creep;
      s.expected = me.EstimatedAttackDamageTo(creep, true);
      if (!(s.expected.value > 0.0f)) {
        scored[i] = s;
        return;
      }
      s.hp = creep.Hp().ValueOr(0);
      if (HealthPrediction::CanKillWithAttack(me, creep)) {
        Duration wait = HealthPrediction::OptimalAttackWaitTime(me, creep);
        if (wait.seconds < -0.5f)
          wait = Duration{0.0f};
        s.killable = true;
        s.wait = wait;
      } else if (HealthPrediction::CanLastHitAfterTowerHit(me, creep)) {
        s.tower = true;
      }
      scored[i] = s;
    });

    // Серийная редукция — 1:1 логика farm::BestLastHit (немедленное добивание
    // с наименьшим wait, иначе подставка под башню с наименьшим HP).
    bool have = false;
    farm::LastHitPlan best{};
    int32_t best_hp = 0;
    bool tower_have = false;
    farm::LastHitPlan tower_best{};
    int32_t tower_best_hp = 0;
    for (size_t i = 0; i < n; ++i) {
      const Scored &s = scored[i];
      if (s.killable) {
        if (!have || s.wait.seconds < best.wait.seconds ||
            (s.wait.seconds == best.wait.seconds && s.hp < best_hp)) {
          best = farm::LastHitPlan{s.creep, s.wait, s.expected, false};
          best_hp = s.hp;
          have = true;
        }
      } else if (s.tower) {
        if (!tower_have || s.hp < tower_best_hp) {
          tower_best = farm::LastHitPlan{s.creep, Duration{0.0f}, s.expected, true};
          tower_best_hp = s.hp;
          tower_have = true;
        }
      }
    }

    if (have) {
      EmitIfReady(me, fn::Option<farm::LastHitPlan>{best});
      return;
    }
    if (tower_have)
      EmitIfReady(me, fn::Option<farm::LastHitPlan>{tower_best});
  }
};

// Low-level эквивалент выдачи (без farm.hpp):
//   OrderEvent ev{}; ev.order = OrderType::AttackTarget; ev.issuer = me.Id();
//   ev.target_unit = creep.Id(); low::EmitOrder(ev, (int32_t)Enum::OrderPriority::StandardCast, 250);

DOTA_SCRIPT(Sam63FarmAssist)
