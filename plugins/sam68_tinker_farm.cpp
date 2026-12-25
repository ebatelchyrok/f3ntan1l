// SAM-68 port 1/3: Tinker farm/combo (Umbrella `tinker_1x6_farm.lua` + autobrain `lib/farm.lua` + Rearm).
//
// What the original does (per registry docs/umbrella-script-pains.md):
//   П7 polling state machines (os.clock/GetGameTime + OnUpdate + magic delays),
//   П8 pending-cast registries (cooldown/SecondsSinceLastUse polling => fired?),
//   П9 mirror of own order queue with 2.5s TTL (Humanizer gives no identifiers),
//   П13 hand-rolled last-seen stores, П33 offline MarchSim on KV constants,
//   П1/П2/П3 handwritten ability tables + string entity names.
//
// Port rules honored: only public low/core/high SDK, GameIR/codegen data only
// (typed specials, AbilityId/ItemId/BuffId), no string entity names, no
// hand-rolled game tables, Sequencer instead of polling state machines,
// platform awareness::LastSeen instead of last-seen tables, errors as types
// (fn::Option/CastReport, no pcall-style guards).

#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

namespace {

// ---- Named tuning (policy, not game data): threshold choices live here,
// ---- game numbers (damage, radius, mana cost, channel) come from GameIR. ----
struct TinkerFarmTuning {
    static constexpr Distance kMarchScanRadius   = 1400_u;
    static constexpr Distance kThreatRadius      = 900_u;
    static constexpr Duration kThreatMemory      = 5.0_s;
    static constexpr float    kMarchMinCreeps    = 3.0f;
    static constexpr float    kSimKillProb       = 0.55f;
    static constexpr Duration kSimHorizon       = 2.5_s;
    static constexpr Mana     kEscapeReserve     = 150_mp;
    static constexpr Duration kConfirmWindow     = 800_ms;
};

// Own order-queue introspection: write-side ledger (tag/stage/status),
// NOT a polling mirror with TTL. The platform has no Orders_GetRecent /
// decision-trace (ДЫРА Д4, see docs/porting-friction.md), so the author
// records what THIS script submitted; confirmation is a state read-back
// (spell left Ready), never a Humanizer poll.
enum class OrderStage : uint8_t { Queued = 0, Submitted, Confirmed, Superseded };
enum class OrderStatus : uint8_t { Pending = 0, InFlight, Done, Dropped };

struct OrderLedgerEntry {
    uint32_t tag = 0;
    OrderStage stage = OrderStage::Queued;
    OrderStatus status = OrderStatus::Pending;
    float game_time = 0.0f;
};

struct OrderLedger {
    static constexpr uint32_t kTagMarch = 1;
    static constexpr uint32_t kTagRearm = 2;
    static constexpr uint32_t kTagLaser = 3;
    static constexpr uint32_t kTagHit   = 4;

    OrderLedgerEntry entries[16]{};
    uint8_t count = 0;

    void Record(uint32_t tag, OrderStage stage, OrderStatus status, float now) noexcept {
        for (uint8_t i = 0; i < count; ++i) {
            if (entries[i].tag == tag && entries[i].status == OrderStatus::InFlight) {
                entries[i].stage = OrderStage::Superseded;
                entries[i].status = OrderStatus::Dropped;
            }
        }
        if (count < 16) {
            entries[count++] = OrderLedgerEntry{tag, stage, status, now};
        } else {
            for (uint8_t i = 1; i < 16; ++i) entries[i - 1] = entries[i];
            entries[15] = OrderLedgerEntry{tag, stage, status, now};
        }
    }

    void Confirm(uint32_t tag) noexcept {
        for (uint8_t i = 0; i < count; ++i) {
            if (entries[i].tag == tag && entries[i].status == OrderStatus::InFlight) {
                entries[i].stage = OrderStage::Confirmed;
                entries[i].status = OrderStatus::Done;
                return;
            }
        }
    }

    // Drop InFlight entries stuck past the confirm window (order lost by the
    // game, never confirmed by read-back). Keeps `game_time` a live field.
    void ExpireStale(float now, float window_seconds) noexcept {
        for (uint8_t i = 0; i < count; ++i) {
            if (entries[i].status == OrderStatus::InFlight &&
                now - entries[i].game_time > window_seconds) {
                entries[i].stage = OrderStage::Superseded;
                entries[i].status = OrderStatus::Dropped;
            }
        }
    }

    // Reader for the author: latest entry for `tag` (tag/stage/status/time),
    // or nullptr when the tag was never recorded.
    const OrderLedgerEntry *Find(uint32_t tag) const noexcept {
        for (uint8_t i = count; i > 0; --i) {
            if (entries[i - 1].tag == tag) return &entries[i - 1];
        }
        return nullptr;
    }
};

} // namespace

class Sam68TinkerFarm {
    combo::Sequencer seq_{};
    OrderLedger ledger_{};
    float last_sim_kill_prob_ = 0.0f;  // advisory MarchSim reading (П33)
    fn::Sleeper gate_{};

    static float Now() noexcept { return GameRules::GetGameTime(); }

    // Platform last-seen (П13): is an enemy hero recently seen near `pos`?
    // Zero manual tables — awareness::LastSeen is the only source.
    static bool ThreatNear(Vector pos, const heroes::Tinker &me) noexcept {
        for (CHero e : ::dota::Entities::Heroes().EnemiesOf(me).Alive()) {
            auto seen = awareness::LastSeen(e);
            if (!seen || !seen->is_valid) continue;
            if (seen->TimeSinceSeen() > TinkerFarmTuning::kThreatMemory) continue;
            const Vector at{seen->pos.x, seen->pos.y, seen->pos.z};
            if (at.Dist2D(pos) <= TinkerFarmTuning::kThreatRadius.units) return true;
        }
        return false;
    }

    // MarchSim attrition check (П33) through the platform sim layer:
    // capture around the wave, inject March, step, evaluate. Advisory only —
    // the cast decision stays on GameIR specials; EvalMetrics is recorded so
    // the author sees what the sim claimed (see friction journal, Д1).
    static float SimWaveKillProb(abilities::TinkerMarch march,
                                 const UnitStream<CNPC, 64> &wave) noexcept {
        if (wave.Empty()) return 0.0f;
        const CNPC anchor = *wave.begin();
        SimWorld sim = SimWorld::Capture(anchor, TinkerFarmTuning::kMarchScanRadius.units);
        const Vector ap = anchor.Pos().ValueOr(Vector{});
        sim.InjectAction(march.Id(), anchor.Id(), Vec3{ap.x, ap.y, ap.z});
        sim.Step(TinkerFarmTuning::kSimHorizon);
        const EvalMetrics m = sim.Evaluate(anchor);
        return m.kill_prob;
    }

    bool TryMarchWave(heroes::Tinker me, abilities::TinkerMarch march) noexcept {
        if (!march || !march.Ready()) return false;
        if (me.IsDisabled() || me.IsChanneling()) return false;
        const float cost = march.ManaCost().value;
        if (me.Mana().ValueOr(0.0f) < cost + TinkerFarmTuning::kEscapeReserve.value) return false;

        auto wave = ::dota::Entities::LaneCreeps().EnemiesOf(me).Alive().NotDormant().InRadius(
            me.Pos().ValueOr(Vector{}), TinkerFarmTuning::kMarchScanRadius);
        if (wave.Empty()) return false;

        const Vector me_pos = me.Pos().ValueOr(Vector{});
        Vector centroid{};
        float n = 0.0f;
        for (const CNPC &c : wave) {
            const Vector p = c.Pos().ValueOr(Vector{});
            centroid.x += p.x; centroid.y += p.y; centroid.z += p.z; n += 1.0f;
        }
        centroid.x /= n; centroid.y /= n; centroid.z /= n;
        if (ThreatNear(centroid, me)) return false;

        // Aim with the platform AoE solver, not hand-rolled geometry (П28).
        CNPC targets[16]{};
        const float range = march.CastRange().units;
        const float radius = march.Radius().units;
        if (range <= 0.0f || radius <= 0.0f) return false;
        if (me_pos.Dist2D(centroid) > range + radius) return false;
        const auto sol = Spatial::BestCircleAoEInto(
            me_pos, range, radius, wave, std::span<CNPC>(targets, 16));
        if (sol.hit_count < TinkerFarmTuning::kMarchMinCreeps) return false;

        // Sim-layer attrition probe is advisory (see SimWaveKillProb): the
        // cast stays on GameIR specials.
        // shortcut: no veto while the host sim is a fixed heuristic (one
        // action always reads 0.25); restore `kill_prob < kSimKillProb`
        // as a veto once Sim_Evaluate models the target's HP.
        last_sim_kill_prob_ = SimWaveKillProb(march, wave);

        ledger_.Record(OrderLedger::kTagMarch, OrderStage::Submitted,
                       OrderStatus::InFlight, Now());
        march.CastAt(WorldPos{sol.cast_pos.x, sol.cast_pos.y, sol.cast_pos.z},
                     Enum::OrderPriority::ComboCast);
        return true;
    }

    bool TryRearm(heroes::Tinker me, abilities::TinkerRearm rearm,
                  abilities::TinkerMarch march) noexcept {
        if (!rearm || !rearm.CanTrigger()) return false;
        if (me.IsDisabled() || me.IsChanneling()) return false;
        if (march && march.Ready()) return false; // nothing to reset
        const float cost = rearm.ManaCost().value;
        if (me.Mana().ValueOr(0.0f) < cost + TinkerFarmTuning::kEscapeReserve.value) return false;

        ledger_.Record(OrderLedger::kTagRearm, OrderStage::Submitted,
                       OrderStatus::InFlight, Now());
        rearm.Trigger(Enum::OrderPriority::ComboCast);
        return true;
    }

    // Confirm previously submitted orders by state read-back (П8):
    // a spell that left Ready fired; one still Ready past the window dropped.
    // No cooldown polling loops, no TTL mirror.
    void ConfirmLedger(heroes::Tinker me, float now) noexcept {
        auto march = me.March();
        auto rearm = me.Rearm();
        if (march && !march.Ready()) ledger_.Confirm(OrderLedger::kTagMarch);
        if (rearm) {
            if (!rearm.Ready()) ledger_.Confirm(OrderLedger::kTagRearm);
            else if (march && march.Ready()) ledger_.Confirm(OrderLedger::kTagRearm);
        }
        auto laser = me.Laser();
        if (laser && !laser.Ready()) ledger_.Confirm(OrderLedger::kTagLaser);
        ledger_.ExpireStale(now, TinkerFarmTuning::kConfirmWindow.seconds);
    }

    bool TryNukeCombo(heroes::Tinker me) noexcept {
        if (seq_.Active()) {
            return seq_.Tick(me) != combo::SeqState::Idle;
        }
        auto laser = me.Laser();
        if (!laser || me.IsDisabled()) return false;
        const CAbility raw = laser.RawAbility();
        fn::Option<CHero> victim{};
        for (CHero e : ::dota::Entities::Heroes().EnemiesOf(me).Alive().NotDormant().ExcludeIllusions()) {
            if (me.Pos().ValueOr(Vector{}).Dist2D(e.Pos().ValueOr(Vector{})) > laser.CastRange().units) continue;
            if (!raw.JudgeOn(me, e)) continue;
            if (!raw.WillKill(me, e)) continue;
            victim = fn::Option<CHero>(e);
            break;
        }
        if (!victim.HasValue()) return false;
        CAbility pool[1] = {raw};
        seq_.Start(me, *victim, std::span<const CAbility>(pool, 1));
        ledger_.Record(OrderLedger::kTagLaser, OrderStage::Queued,
                       OrderStatus::InFlight, Now());
        return seq_.Tick(me) != combo::SeqState::Idle;
    }

public:
    void OnUpdate(heroes::Tinker me) {
        if (!me || !me.IsAlive()) return;
        ConfirmLedger(me, Now());
        if (!gate_.TryAcquire(100_ms)) return;

        if (TryNukeCombo(me)) return;
        auto march = me.March();
        if (TryMarchWave(me, march)) return;
        if (TryRearm(me, me.Rearm(), march)) return;
        if (auto plan = farm::BestLastHit(me); plan.HasValue()) {
            // Cookbook §1: strike only when the wait has elapsed (wait <= 0);
            // early attacks whiff the wave and lose the CS.
            if (plan->wait.seconds > 0.0f) return;
            ledger_.Record(OrderLedger::kTagHit, OrderStage::Submitted,
                           OrderStatus::InFlight, Now());
            me.AttackTarget(plan->creep, orders::OrderOpts{.prio = Enum::OrderPriority::ComboCast});
        }
    }
};

DOTA_HERO_SCRIPT(Sam68TinkerFarm, heroes::Tinker)
