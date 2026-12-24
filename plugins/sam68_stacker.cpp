// SAM-68 port 2/3: Stacker (Umbrella `stacker.lua`).
//
// Choice vs courier river route: the stacker hits the same pain classes
// (П16 world clock, П22 unit timelines, П23 world constants) PLUS the exact
// timing edge (a ~2.5s window every minute) that polling machines (П7/П20)
// get wrong — it is the harder, more representative timing port. Courier
// river route is static waypoints + MoveTo; stacking is windows + aggro +
// retreat. Justification recorded in docs/porting-friction.md.
//
// What the original does (per registry docs/umbrella-script-pains.md):
//   П16 guessed wave/phase math (WAVE_PERIOD=30, WAVE_PHASE=17, +0.25s camp
//   fudge, NextWaveArrival/NextOnGrid duplicates), П23 Vector(...) literals
//   for camps, П7/P20 nextUpdate polling + manual throttle, П22 hand-rolled
//   courier/neutral state with next_order_time.
//
// Port rules honored: GameRules::IsInStackPullWindow (platform world clock,
// no WAVE_PERIOD literals), Camps:: boxes (host data, no Vector literals),
// one order per tick, Sleeper gate instead of nextUpdate, errors as types.

#include <dota/omni.hpp>

#include <fn/math.hpp>

using namespace dota;
using namespace dota::literals;

namespace {

struct StackerTuning {
    static constexpr Distance kCampScanRadius = 1600_u;
    static constexpr Distance kExitDistance   = 550_u;
    static constexpr Duration kOrderGap        = 500_ms;
    static constexpr Duration kPullRetryDelay  = 1.0_s;
};

} // namespace

class Sam68Stacker {
    fn::Sleeper gate_{};
    int32_t stacked_minute_ = -1;
    Handle pulled_ = {};
    float pulled_at_ = 0.0f;

    static int32_t CurrentMinute() noexcept {
        return static_cast<int32_t>(GameRules::GetDOTATime() / 60.0f);
    }

public:
    void OnUpdate() {
        CHero me = ::dota::Heroes::GetLocal();
        if (!me || !me.IsAlive() || !me.CanAttack()) return;
        if (!GameRules::IsInStackPullWindow()) return;

        auto camp = Camps::NearestUnclear(me.Pos().ValueOr(Vector{}));
        if (!camp) return;
        if (camp->DistTo(me) > StackerTuning::kCampScanRadius) return;

        const Vector center = camp->Center();
        fn::Option<CNPC> neutral{};
        for (CNPC c : ::dota::Entities::NeutralCreeps().Alive().CanBeAttacked()) {
            if (!camp->Contains(c.Pos().ValueOr(Vector{}))) continue;
            if (!neutral.HasValue() || c.Hp().ValueOr(0) < neutral->Hp().ValueOr(0)) {
                neutral = fn::Option<CNPC>(c);
            }
        }
        if (!neutral) return;

        const int32_t minute = CurrentMinute();
        const float now = GameRules::GetDOTATime();
        if (stacked_minute_ == minute) {
            // Same neutral still boxed long after the attack: the pull order
            // never engaged — retry the pull instead of retreating on a miss.
            if (neutral->Id() == pulled_ &&
                now - pulled_at_ > StackerTuning::kPullRetryDelay.seconds) {
                if (!gate_.TryAcquire(StackerTuning::kOrderGap)) return;
                pulled_at_ = now;
                me.AttackTarget(*neutral, orders::OrderOpts{.prio = Enum::OrderPriority::StandardCast});
                return;
            }
            // Pull issued this minute: leave the box so the camp spawns.
            if (!gate_.TryAcquire(StackerTuning::kOrderGap)) return;
            const Vector me_pos = me.Pos().ValueOr(Vector{});
            Vector dir{center.x - me_pos.x, center.y - me_pos.y, 0.0f};
            const float len = fn::Hypot(dir.x, dir.y);
            if (len < 1.0f) {
                dir = Vector{1.0f, 0.0f, 0.0f};
            } else {
                dir.x /= len;
                dir.y /= len;
            }
            const Vector exit{center.x + dir.x * StackerTuning::kExitDistance.units,
                              center.y + dir.y * StackerTuning::kExitDistance.units,
                              center.z};
            me.MoveTo(exit, orders::OrderOpts{.prio = Enum::OrderPriority::StandardCast});
            return;
        }

        if (!gate_.TryAcquire(StackerTuning::kOrderGap)) return;
        me.AttackTarget(*neutral, orders::OrderOpts{.prio = Enum::OrderPriority::StandardCast});
        // No delivery confirmation exists (void order): the minute mark means
        // "pull issued", so it is set only after the order went out.
        pulled_ = neutral->Id();
        pulled_at_ = now;
        stacked_minute_ = minute;
    }
};

DOTA_SCRIPT(Sam68Stacker)
