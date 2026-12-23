// First script in five minutes.
//
// Copy this file into plugins/, rename the class, then `just build`.
// The host calls only the methods you declare; missing methods are skipped.
// No std containers, no exceptions, no RTTI: only fn:: + dota:: value types.
//
// Five-minute path:
//   Me/Time/World queries -> CastIfReady -> combo -> config -> hot reload.

#include <dota/script.hpp>

#include <span>

using namespace dota;
using namespace dota::literals;

// Trivially copyable state survives .obj/.dll hot reload via HotState.
// Never store pointers, references, or hooks here.
struct StarterState {
  uint32_t ticks = 0;
  bool combo_enabled = true;
};

class StarterScript {
  // One throttle period: keep it a member, not a temporary.
  script::Every report_{2.0_s};
  HotState<StarterState> state_{"starter_script.state"};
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
    CNPC target{};
    float best = radius.units;
    for (CHero enemy : ::dota::Entities::Heroes().EnemiesOf(me).Alive().NotDormant()) {
      const float d = me.DistanceTo(enemy).units;
      if (d < best) {
        best = d;
        target = enemy;
      }
    }

    // 3. Single cast with readiness check: hex wins over raw damage here.
    // CastIfReady returns false instead of issuing a doomed order.
    if (target) {
      if (auto hex = me.Item<items::Sheepstick>()) {
        if (script::CastIfReady(*hex, target))
          return;
      }
    }

    // 4. Combo: greedy 8-step typed plan, Linken pop handled inside Commit.
    if (target && state_->combo_enabled) {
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
              combo::PlanCombo(me, target, std::span<const CAbility>(pool, n))) {
        if (plan->kills || plan->total_dealt.value > 0.0f)
          combo::CommitCombo(me, *plan);
      }
    }

    // 5. Periodic status: typed log line, no allocations.
    if (report_.Due()) {
      fn::StrBuf<96> msg;
      msg << "tick=" << state_->ticks << " enemies_near="
          << static_cast<uint32_t>(script::EnemyHeroesNear(me, 1200_u));
      Log::Info(msg.View());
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

DOTA_SCRIPT(StarterScript)
