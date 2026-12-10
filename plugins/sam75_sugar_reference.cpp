// SAM-75 layered etalon: одна и та же логика (выбор цели + отступление +
// каст) написана дважды — на новом сахаре (Tick, активный путь) и на core
// (TickCore, рядом для сравнения). Обе версии компилируются в Direct DLL и
// COFF .obj; COFF проходит аудит externals (только существующие вербы).
//
// Сахар — строго opt-in high-слой: каждая строка Tick разложима до core/low
// эквивалента в той же строке логики (см. комментарии и TickCore).

#include <dota/script.hpp>

using namespace dota;
using namespace dota::literals;
using namespace dota::pred;

namespace {

// Слот модуля для .Tag<...>: константа автора, приводимая к uint32_t.
enum class SugarModule : uint32_t { Orbwalk = 11 };

} // namespace

class Sam75SugarReference {
  fn::Hysteresis<Percent> retreat_{35_pct, 55_pct};
  fn::Edge danger_{};
  fn::Latch<CHero> lock_{2.0_s};
  fn::StableFor channel_safe_{150_ms};
  Task<void> phase_cast_{};

  // Async-терминал фабрики: тот же Submit, отложенный на игровой тик.
  Task<void> CastPhase(CHero me, CAbility ability) {
    auto rc = co_await orders::draft::CastNoTarget(me, ability)
                  .Priority<Enum::OrderPriority::InstantPhase>()
                  .Tag<SugarModule::Orbwalk>()
                  .SubmitAsync();
    (void)rc;
  }

  // САХАР (активный путь).
  void Tick() {
    CHero me = script::Me();
    if (!me || !me.IsAlive())
      return;

    // 1. Выбор цели выражением (core: Where-лямбда ниже в TickCore).
    const CHero target =
        Enemies(me, 1200_u)
            .Where(alive && visible && !magic_immune &&
                   hp_pct < 40_pct && dist(me) < 900_u)
            .MinBy(dist(me) / 1200_u + hp_pct);
    if (!target)
      return;

    // 2. Удержание цели 2 c, пока она жива и видима (core: ручной re-pick).
    const CHero held = lock_.Hold(target, alive && visible);

    // 3. Отступление с гистерезисом 35/55 по своему hp (core: ручной порог).
    const Percent me_hp = hp_pct(me);
    if (retreat_.Update(me_hp)) {
      const Vector safe = me.Team() == Enum::TeamNum::Radiant
                              ? map::kRadiantFountain
                              : map::kDireFountain;
      // core: OrderBuilder{MoveToPosition, issuer, pos, EscapeMove} + Submit.
      (void)orders::draft::Move(me, safe)
          .Priority(Enum::OrderPriority::EscapeMove)
          .Submit();
      return;
    }

    // 4. Фронт опасности: запуск async-каста Phase (core: ручной prev-флаг).
    const size_t near = World::EnemyHeroesNearCount(
        me.Pos().ValueOr(Vector{}), me, 600_u);
    if (danger_.Rising(near > 0)) {
      if (auto phase = me.Item<items::PhaseBoots>();
          phase && phase->CanTrigger() && !phase_cast_.IsRunning()) {
        phase_cast_ = CastPhase(me, phase->RawAbility());
      }
    }

    // 5. Атака удержанной цели, когда она стабильно видима 150 мс
    // (core: ручной таймер с since-флагом).
    if (channel_safe_.Update(visible(held))) {
      // core: OrderBuilder{AttackTarget, issuer, target, OrbwalkMove} + Submit.
      (void)orders::draft::Attack(me, held)
          .Priority(Enum::OrderPriority::OrbwalkMove)
          .Submit();
    }
  }

  // CORE (та же логика без сахара; не вызывается, но компилируется рядом).
  // Состояние здесь — локальные переменные для наглядности разложения; в
  // реальном тике это тоже члены класса, как retreat_/danger_/lock_ выше.
  void TickCore() {
    CHero me = script::Me();
    if (!me || !me.IsAlive())
      return;

    // 1. Тот же отбор ручной лямбдой (core-методы напрямую).
    auto cands = ::dota::Entities::Heroes().EnemiesOf(me).InRadiusOf(
        me, Distance{1200.0f});
    cands.Where([&](const CHero &u) noexcept {
      return u.IsAlive() && !u.IsDormant() && !u.IsMagicImmune() &&
             Percent::FromRatio(u.HealthPct()) < Percent{40.0f} &&
             u.DistanceTo(me) < Distance{900.0f};
    });
    const CHero target = cands.MinBy([&](const CHero &u) noexcept {
      return u.DistanceTo(me).units / 1200.0f +
             Percent::FromRatio(u.HealthPct()).value;
    });
    if (!target)
      return;

    // 3. Тот же ордер ручным OrderBuilder (те же байты, что фабрика).
    const float me_ratio = me.HealthPct();
    if (me_ratio * 100.0f < 35.0f) {
      orders::OrderBuilder b{};
      b.order = Enum::UnitOrder::MoveToPosition;
      b.issuer = me;
      const Vector safe_vec = me.Team() == Enum::TeamNum::Radiant
                                  ? map::kRadiantFountain
                                  : map::kDireFountain;
      b.pos = static_cast<WorldPos>(safe_vec);
      b.priority = Enum::OrderPriority::EscapeMove;
      (void)orders::Submit(b);
      return;
    }

    // 5. Та же атака ручным OrderBuilder.
    orders::OrderBuilder atk{};
    atk.order = Enum::UnitOrder::AttackTarget;
    atk.issuer = me;
    atk.target = target;
    atk.priority = Enum::OrderPriority::OrbwalkMove;
    (void)orders::Submit(atk);
  }

public:
  void OnUpdate() {
    if (!script::Playing())
      return;
    Tick();
    phase_cast_.Step();
  }
};

DOTA_SCRIPT(Sam75SugarReference)
