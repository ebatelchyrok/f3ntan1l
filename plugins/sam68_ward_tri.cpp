// SAM-68 port 3/3: WardTriangulator (Umbrella `WardTriangulator.lua`).
//
// What the original does (per registry docs/umbrella-script-pains.md):
//   П13 whole fog_of_war_predictor engine (1 486 lines) + hand-rolled
//   last_seen tables to guess where enemies are, П23 Vector(...) literals
//   for ward spots, П28 own Dist2D dialect, probabilities as ad-hoc floats.
//
// Port rules honored: ward spots are codegen data (World::WardSpots, 100
// VPK entries — no literals), enemy positions come only from the platform
// last-seen tracker (awareness::LastSeen — no manual tables), distances via
// the platform Vector::Dist2D (no dialect), weights are named policy
// constants, the plant order goes through the tagged platform path
// (orders::CastPosition with a stable tag — the host records it; there is
// no plugin-side queue query, see ДЫРА Д4 in docs/porting-friction.md).

#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

namespace {

struct WardTriTuning {
    // Matches CWard::kDefaultObserverVision (platform, not a guess).
    static constexpr Distance kWardVision    = 1600_u;
    static constexpr Hash32   kOrderTag      = 0x5A6801u;
    static constexpr Duration kMemory        = 20.0_s;
    static constexpr Distance kReplantRadius = 400_u;
    static constexpr Duration kOrderGap      = 800_ms;
    static constexpr float    kFowWeight     = 0.6f;
    static constexpr float    kMinScore      = 0.05f;
};

} // namespace

class Sam68WardTri {
    fn::Sleeper gate_{};

    // Probabilistic coverage score of one codegen ward spot over the
    // platform's last-seen enemy picture. Recency-decayed, down-weighted
    // when the sighting is already a fog estimate.
    static float SpotScore(const map_data::MapWardSpot &spot) noexcept {
        float score = 0.0f;
        // Без валидного локального героя вражда неопределима: оцениваем
        // всех героев, как делал удалённый World::EnemyHeroes().
        auto heroes = ::dota::Entities::Heroes();
        if (const CHero local = ::dota::Heroes::GetLocal(); local.IsValid())
            heroes.EnemiesOf(local);
        for (CHero e : heroes.Alive()) {
            auto seen = awareness::LastSeen(e);
            if (!seen || !seen->is_valid) continue;
            const float age = seen->TimeSinceSeen().seconds;
            if (age > WardTriTuning::kMemory.seconds) continue;
            const Vector at{seen->pos.x, seen->pos.y, seen->pos.z};
            if (spot.pos.Dist2D(at) > WardTriTuning::kWardVision.units) continue;
            float w = 1.0f - age / WardTriTuning::kMemory.seconds;
            if (seen->is_in_fow) w *= WardTriTuning::kFowWeight;
            score += w;
        }
        return score;
    }

    static bool CoveredByOwnWard(Vector spot, Enum::TeamNum own_team) noexcept {
        for (const CWard &w : ::dota::q::Wards()) {
            if (!w) continue;
            if (w.Team() != own_team) continue; // enemy ward never blocks our plant
            if (w.Pos().Dist2D(spot) <= WardTriTuning::kReplantRadius.units) {
                return true;
            }
        }
        return false;
    }

public:
    void OnUpdate() {
        CHero me = ::dota::Heroes::GetLocal();
        if (!me || !me.IsAlive() || me.IsDisabled()) return;

        const map_data::MapWardSpot *best = nullptr;
        float best_score = WardTriTuning::kMinScore;
        for (const auto &spot : World::WardSpots()) {
            if (CoveredByOwnWard(spot.pos, me.Team())) continue;
            const float s = SpotScore(spot);
            if (s > best_score) {
                best_score = s;
                best = &spot;
            }
        }
        if (!best) return;
        if (!gate_.TryAcquire(WardTriTuning::kOrderGap)) return;

        CItem obs = dx::Item(me, ItemId::WardObserver, true);
        if (!obs) obs = dx::Item(me, ItemId::WardSentry, true);
        if (!obs || !obs.IsCastable()) return;

        orders::CastPosition(me, obs, best->pos, WardTriTuning::kOrderTag,
                             Enum::OrderPriority::StandardCast);
    }
};

DOTA_SCRIPT(Sam68WardTri)
