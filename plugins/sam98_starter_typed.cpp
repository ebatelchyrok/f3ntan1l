// SAM-98 порт 2/3 (средний, геймплей-шаблон): StarterScript через типизированный API.
//
// Было (plugins/starter_script.cpp):
//   ручной min-loop по `me.DistanceTo(enemy).units` вместо UnitStream-терминала;
//   утечки `.units` наружу из Distance; `StrBuf<<`-цепочка для статуса;
//   `plan->total_dealt.value > 0.0f` вместо типизированного сравнения Damage.
// Стало: `.InRadiusOf(me, radius).ClosestTo(me)`, `Damage::IsPositive()`,
// `fn::Fmt` с проверкой числа плейсхолдеров в compile time. Поведение то же:
// hex-приоритет, greedy PlanCombo до 4 слотов, статус раз в 2 с.
//
// Ноль строк-имён игры, ноль смещений, ноль std-контейнеров (их не было и до).

#include <dota/script.hpp>

#include <span>

using namespace dota;
using namespace dota::literals;

// Trivially copyable state survives .obj/.dll hot reload via HotState.
// Never store pointers, references, or hooks here.
struct Sam98StarterState {
  uint32_t ticks = 0;
  bool combo_enabled = true;
};

class Sam98StarterTyped {
  // One throttle period: keep it a member, not a temporary.
  script::Every report_{2.0_s};
  HotState<Sam98StarterState> state_{"sam98_starter_typed.state"};
  // Retained-menu widget: the host persists the value, Config::Save persists it.
  UI::Var<bool> enabled_{"starter/enabled", true};
  UI::Var<float> radius_{"starter/radius", 900.0f, 100.0f, 1200.0f};

public:
  bool OnLoad() {
    Log::Info("starter script loaded");
    return true;
  }

  void OnUnload() {
    // AutoWire already unsubscribes hooks, clears menu callbacks, cancels
    // owner jobs, and drops net interceptors on unload. Free only your own
    // non-RAII resources here (none in this template).
    Config::Save("starter");
  }

  void OnUpdate() {
    // 1. Gate: in a real match, with a living local hero, when enabled.
    if (!script::Playing())
      return;
    if (!enabled_.Get())
      return;
    CHero me = script::Me();
    if (!me || !me.IsAlive())
      return;

    state_->ticks++;

    // 2. World query: nearest living non-dormant enemy hero in radius.
    const Distance radius{radius_.Get()};
    auto target = ::dota::Entities::Heroes().EnemiesOf(me).Alive().NotDormant().InRadiusOf(me, radius).ClosestTo(me);
    if (!target.HasValue())
      return;
    const CHero foe = *target;

    // 3. Single cast with readiness check: hex wins over raw damage here.
    // CastIfReady returns false instead of issuing a doomed order.
    if (auto hex = me.Item<items::Sheepstick>()) {
      if (script::CastIfReady(*hex, foe))
        return;
    }

    // 4. Combo: greedy 8-step typed plan, Linken pop handled inside Commit.
    if (state_->combo_enabled) {
      CAbility pool[4]{};
      size_t n = 0;
      if (auto ult = me.Ultimate())
        pool[n++] = ult;
      // Typed predicate on live snapshot: caller-owned buffer, no shared state.
      if (auto nuke = me.FindAbility(
              [](const CAbility &a) { return a.IsReady(); })) {
        if (n < 4)
          pool[n++] = *nuke;
      }
      if (const auto plan =
              combo::PlanCombo(me, foe, std::span<const CAbility>(pool, n))) {
        if (plan->kills || plan->total_dealt.IsPositive())
          combo::CommitCombo(me, *plan);
      }
    }

    // 5. Periodic status: checked typed log line, no allocations.
    if (report_.Due()) {
      auto status = fn::Fmt<96>("tick={} enemies_near={}", state_->ticks,
                                script::EnemyHeroesNear(me, 1200_u));
      Log::Info(status.View());
    }
  }

  void OnDraw() {
    CHero me = script::Me();
    if (!me || !me.IsAlive())
      return;
    if (!enabled_.Get())
      return;
    // Radius preview so the configured value is visible in game.
    Render::Circle3D(me.Pos().ValueOr(Vector{}), Distance{radius_.Get()},
                     Color{80, 180, 255, 160});
  }
};

DOTA_SCRIPT(Sam98StarterTyped)
