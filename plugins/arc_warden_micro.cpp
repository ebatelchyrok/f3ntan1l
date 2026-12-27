#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

namespace {

struct ArcMicroConfig {
    static constexpr Distance kSearchRadius = 1400_u;
    static constexpr Distance kSimRadius    = 2200_u;
    static constexpr Duration kStepPad      = 100_ms;
    static constexpr float    kDefaultMinEv = 25.0f;
};

} // namespace

class ArcMicroPlugin {
    UI::KeyBind    combo_key_{"Arc Warden/Combo Key", Enum::KeyCode::Space, UI::KeyMode::Hold};
    UI::Var<float> min_ev_{"Arc Warden/Min EV %", ArcMicroConfig::kDefaultMinEv, 0.0f, 100.0f};

public:
    void OnUpdate(heroes::ArcWarden me) {
        if (!me.IsAlive() || !combo_key_) return;

        auto target_opt = ::dota::Entities::Heroes()
            .EnemiesOf(me)
            .Alive()
            .NotDormant()
            .ExcludeIllusions()
            .Where([&](const CHero &h) {
                return !h.IsInvulnerable() &&
                       me.Dist2D(h) <= ArcMicroConfig::kSearchRadius;
            })
            .LowestEffectiveHP(Enum::DamageType::Magical);

        if (!target_opt) return;
        CHero target = *target_opt;

        SimWorld shared_sim = SimWorld::Capture(me, ArcMicroConfig::kSimRadius);
        RunSmartCast(me, target, shared_sim, Enum::OrderPriority::ComboCast);

        if (auto clone = me.ActiveClone()) {
            RunSmartCast(*clone, target, shared_sim, Enum::OrderPriority::StandardCast);
        }
    }

private:
    void RunSmartCast(CNPC actor, CHero target, SimWorld& sim, Enum::OrderPriority prio) {
        for (const ActionInfo& info : actor.AllActions()) {
            if (!info.is_ready) continue;
            CAbility act(info.id);

            SimWorld branch = sim.Fork();
            Duration lead{info.cast_point + info.delay};
            Vec3 aim = target.PredictPos(lead);
            branch.InjectAction(act.Id(), target.Id(), aim);
            branch.Step(lead + ArcMicroConfig::kStepPad);

            if (branch.Evaluate(target).expected_value >= min_ev_) {
                sim = branch;
                act.CastSmart(target, prio);
                break;
            }
        }
    }
};

DOTA_HERO_SCRIPT(ArcMicroPlugin, heroes::ArcWarden)