#pragma once

#include "dota/async.hpp"
#include "dota/awareness.hpp"
#include "dota/data_host.hpp"
#include "dota/entities.hpp"
#include "dota/monitors.hpp"
#include "dota/query.hpp"
#include "dota/services.hpp"
#include "dota/world_objects.hpp"
#include "fn/option.hpp"
#include "fn/vec.hpp"

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <span>

namespace dota {

// ==================== 1. Smoothed Velocity & Skillshot Geometry ====================

namespace prediction {

class SmoothedVelocity {
    static constexpr size_t kMaxTrackedUnits = 64;
    static constexpr size_t kHistoryCapacity = 6;
    static constexpr float  kMaxGapSec       = 0.25f;
    static constexpr float  kFootSpeedCap    = 700.0f;
    static constexpr float  kMinMotionSpeed  = 60.0f;

    struct Sample {
        float t = 0.0f;
        Vec3  pos{};
    };

    struct TrackSlot {
        uint64_t                                 unit_raw = 0;
        std::array<Sample, kHistoryCapacity>     samples{};
        uint8_t                                  head  = 0;
        uint8_t                                  count = 0;

        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        void Clear() noexcept {
            head = 0;
            count = 0;
        }

        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        void Push(float t, Vec3 pos) noexcept {
            if (count < kHistoryCapacity) {
                uint8_t idx = static_cast<uint8_t>((head + count) % kHistoryCapacity);
                samples[idx] = Sample{t, pos};
                ++count;
            } else {
                samples[head] = Sample{t, pos};
                head = static_cast<uint8_t>((head + 1) % kHistoryCapacity);
            }
        }

        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        const Sample& Oldest() const noexcept { return samples[head]; }
        // Unit: —
        // Thread level: —
        // Phase: —
        // Price: —
        // Source: —
        // Since: —
        const Sample& Newest() const noexcept {
            uint8_t idx = static_cast<uint8_t>((head + count - 1) % kHistoryCapacity);
            return samples[idx];
        }
    };

    std::array<TrackSlot, kMaxTrackedUnits> slots_{};

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    TrackSlot* FindSlot(uint64_t unit_raw) noexcept {
        for (auto& s : slots_) {
            if (s.unit_raw == unit_raw) return &s;
        }
        return nullptr;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    const TrackSlot* FindSlot(uint64_t unit_raw) const noexcept {
        for (const auto& s : slots_) {
            if (s.unit_raw == unit_raw) return &s;
        }
        return nullptr;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    TrackSlot* FindOrAllocSlot(uint64_t unit_raw) noexcept {
        TrackSlot* free_slot = nullptr;
        for (auto& s : slots_) {
            if (s.unit_raw == unit_raw) return &s;
            if (!free_slot && s.unit_raw == 0ULL) free_slot = &s;
        }
        if (free_slot) {
            free_slot->unit_raw = unit_raw;
            free_slot->Clear();
            return free_slot;
        }
        return nullptr;
    }

public:
    constexpr SmoothedVelocity() noexcept = default;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Reset() noexcept {
        for (auto& s : slots_) {
            s.unit_raw = 0ULL;
            s.Clear();
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void SampleUnit(const CNPC& unit, float now_time) noexcept {
        if (!unit || !unit.IsAlive() || unit.IsDormant()) return;
        TrackSlot* slot = FindOrAllocSlot(unit.HandleRaw());
        if (!slot) return;

        Vec3 cur_pos = unit.Pos().ValueOr(Vector{});
        if (slot->count > 0) {
            const Sample& prev = slot->Newest();
            float gap = now_time - prev.t;
            if (gap < 0.0f || gap > kMaxGapSec) {
                slot->Clear();
            } else {
                float max_step = kFootSpeedCap * (gap + 0.05f);
                if (cur_pos.Dist2D(prev.pos) > max_step) {
                    slot->Clear();
                }
            }
        }
        slot->Push(now_time, cur_pos);
    }

    void SampleHeroesInRadius(const CNPC& origin, Distance radius = Distance{1600.0f}) noexcept {
        if (!origin) return;
        float now_time = GameRules::GetGameTime();
        CHero buf[64]{};
        const size_t n = origin.GetHeroesInRadiusInto(
            std::span<CHero>(buf, 64), radius, Enum::TeamType::Enemy, true, true);
        for (size_t i = 0; i < n; ++i) {
            SampleUnit(buf[i], now_time);
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    Vector PredictPos(const CNPC& target, Duration lead) const noexcept {
        if (!target) return {};
        Vector tpos = target.Pos().ValueOr(Vector{});
        if (lead.seconds <= 0.0f) return tpos;
        if (target.IsStunned() || target.IsRooted() || target.IsHexed()) {
            return tpos;
        }

        const float max_lead_dist = kFootSpeedCap * lead.seconds;
        const TrackSlot* slot = FindSlot(target.HandleRaw());
        if (slot && slot->count >= 2) {
            const Sample& newest = slot->Newest();
            const Sample& oldest = slot->Oldest();
            float dt = newest.t - oldest.t;
            float age = GameRules::GetGameTime() - newest.t;
            if (dt >= 0.05f && age <= kMaxGapSec) {
                float vx = (newest.pos.x - oldest.pos.x) / dt;
                float vy = (newest.pos.y - oldest.pos.y) / dt;
                float s2 = vx * vx + vy * vy;
                if (s2 <= kMinMotionSpeed * kMinMotionSpeed) {
                    return tpos;
                }
                float dx = vx * lead.seconds;
                float dy = vy * lead.seconds;
                float disp = std::sqrt(dx * dx + dy * dy);
                if (disp > max_lead_dist && disp > 1e-4f) {
                    float scale = max_lead_dist / disp;
                    dx *= scale;
                    dy *= scale;
                }
                return Vector{tpos.x + dx, tpos.y + dy, tpos.z};
            }
        }

        if (target.IsRunning()) {
            Vector pred = target.PredictPos(lead.seconds, true);
            float dx = pred.x - tpos.x;
            float dy = pred.y - tpos.y;
            float disp = std::sqrt(dx * dx + dy * dy);
            if (disp > max_lead_dist && disp > 1e-4f) {
                float scale = max_lead_dist / disp;
                pred.x = tpos.x + dx * scale;
                pred.y = tpos.y + dy * scale;
            }
            return pred;
        }
        return tpos;
    }
};

} // namespace prediction

namespace aim {

using prediction::SmoothedVelocity;

// What: долгоживущий трекер скоростей (TLS-синглтон истории, не per-call scratch).
// Low-level: TLS-экземпляр SmoothedVelocity; воркеры fn::par берут свой локальный.
// Cost: без аллокаций; возврат ссылки.
// Thread: game thread (выборка позиций сущностей — только игровой поток).
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — без аллокаций; возврат ссылки.
// Source: —
// Since: —
inline SmoothedVelocity& GlobalVelocityTracker() noexcept {
    // intentional singleton: long-lived velocity history, not per-call
    // scratch. fn::par workers must use a thread-local SmoothedVelocity.
    DOTA_SCRATCH_TLS SmoothedVelocity s_tracker{};
    return s_tracker;
}

inline void SampleVelocities(const CNPC& origin, Distance radius = Distance{1600.0f}) noexcept {
    GlobalVelocityTracker().SampleHeroesInRadius(origin, radius);
}

// What: прогноз позиции цели с лидом по сглаженной скорости трекера.
// Low-level: чтение GlobalVelocityTracker; без вербов.
// Cost: без аллокаций; чтение истории скоростей.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — без аллокаций; чтение истории скоростей.
// Source: —
// Since: —
inline Vector PredictPos(const CNPC& target, Duration lead) noexcept {
    return GlobalVelocityTracker().PredictPos(target, lead);
}

struct AoEPlacement {
    Vector   center{};
    uint32_t hit_count = 0;
    float    total_hp  = 0.0f;
    bool     valid     = false;

    constexpr explicit operator bool() const noexcept { return valid; }
};

struct LinePlacement {
    Vector   aim_pos{};
    uint32_t primary_hits = 0;
    uint32_t bonus_hits   = 0;
    float    total_hp     = 0.0f;
    bool     valid        = false;

    constexpr explicit operator bool() const noexcept { return valid; }
};

struct ReachLanding {
    Vector   landing_pos{};
    Distance residual{0.0f};
};

inline AoEPlacement BestCircleCenter(
    std::span<const CNPC> units,
    Distance radius,
    Duration lead = Duration{0.0f},
    CNPC must_cover = {}) noexcept {
    AoEPlacement best{};
    if (units.empty() || radius.units <= 0.0f) return best;

    static constexpr size_t kMaxUnits = 64;
    static constexpr size_t kMaxCands = 128;
    std::array<Vector, kMaxUnits> preds{};
    std::array<float, kMaxUnits>  hps{};
    size_t n = 0;
    for (const CNPC& u : units) {
        if (!u || !u.IsAlive() || n >= kMaxUnits) continue;
        preds[n] = PredictPos(u, lead);
        hps[n]   = static_cast<float>(u.Hp().ValueOr(0));
        ++n;
    }
    if (n == 0) return best;

    bool has_anchor = static_cast<bool>(must_cover);
    Vector anchor{};
    if (has_anchor) {
        if (!must_cover.IsAlive()) return best;
        anchor = PredictPos(must_cover, lead);
    }

    std::array<Vector, kMaxCands> cands{};
    size_t cand_n = 0;
    auto push_cand = [&](Vector c) noexcept {
        if (cand_n < kMaxCands) cands[cand_n++] = c;
    };

    float r = radius.units;
    float r2 = r * r;
    if (has_anchor) {
        push_cand(anchor);
        for (size_t i = 0; i < n; ++i) {
            float d = anchor.Dist2D(preds[i]);
            if (d > 1.0f && d <= 2.0f * r) {
                push_cand(Vector{
                    (anchor.x + preds[i].x) * 0.5f,
                    (anchor.y + preds[i].y) * 0.5f,
                    anchor.z});
                float off = d - r;
                if (off < 0.0f) off = 0.0f;
                float f = off / d;
                push_cand(Vector{
                    anchor.x + (preds[i].x - anchor.x) * f,
                    anchor.y + (preds[i].y - anchor.y) * f,
                    anchor.z});
            }
        }
    } else {
        for (size_t i = 0; i < n; ++i) push_cand(preds[i]);
        for (size_t i = 0; i < n; ++i) {
            for (size_t j = i + 1; j < n; ++j) {
                if (preds[i].Dist2D(preds[j]) <= 2.0f * r) {
                    push_cand(Vector{
                        (preds[i].x + preds[j].x) * 0.5f,
                        (preds[i].y + preds[j].y) * 0.5f,
                        preds[i].z});
                }
            }
        }
    }

    for (size_t c = 0; c < cand_n; ++c) {
        const Vector& center = cands[c];
        if (has_anchor && center.Dist2D(anchor) > r + 1.0f) continue;

        uint32_t hits = 0;
        float hp_sum = 0.0f;
        for (size_t i = 0; i < n; ++i) {
            if (center.DistanceSqr2D(preds[i]) <= r2 + 1.0f) {
                ++hits;
                hp_sum += hps[i];
            }
        }
        if (!best.valid || hits > best.hit_count || (hits == best.hit_count && hp_sum > best.total_hp)) {
            best.center    = center;
            best.hit_count = hits;
            best.total_hp  = hp_sum;
            best.valid     = hits > 0;
        }
    }
    return best;
}

inline LinePlacement BestLineAim(
    Vector origin,
    std::span<const CNPC> primary_units,
    Distance length,
    Distance half_width,
    Duration lead = Duration{0.0f},
    CNPC must_cover = {},
    std::span<const CNPC> bonus_units = {},
    int32_t bonus_weight = 3,
    uint32_t min_primary_hits = 1) noexcept {
    LinePlacement best{};
    if (primary_units.empty() || length.units <= 0.0f || half_width.units <= 0.0f) return best;

    static constexpr size_t kMaxUnits = 64;
    static constexpr size_t kMaxCands = 128;
    std::array<Vector, kMaxUnits> p_preds{};
    std::array<float, kMaxUnits>  p_hps{};
    size_t pn = 0;
    for (const CNPC& u : primary_units) {
        if (!u || !u.IsAlive() || pn >= kMaxUnits) continue;
        p_preds[pn] = PredictPos(u, lead);
        p_hps[pn]   = static_cast<float>(u.Hp().ValueOr(0));
        ++pn;
    }
    if (pn == 0) return best;

    std::array<Vector, kMaxUnits> b_preds{};
    size_t bn = 0;
    for (const CNPC& u : bonus_units) {
        if (!u || !u.IsAlive() || bn >= kMaxUnits) continue;
        b_preds[bn++] = PredictPos(u, lead);
    }

    bool has_cover = static_cast<bool>(must_cover);
    Vector cover_pos{};
    if (has_cover) {
        if (!must_cover.IsAlive()) return best;
        cover_pos = PredictPos(must_cover, lead);
    }

    std::array<Vector, kMaxCands> cands{};
    size_t cand_n = 0;
    auto push_cand = [&](Vector c) noexcept {
        if (cand_n < kMaxCands) cands[cand_n++] = c;
    };
    for (size_t i = 0; i < pn; ++i) push_cand(p_preds[i]);
    for (size_t i = 0; i < bn; ++i) push_cand(b_preds[i]);
    if (pn >= 2) {
        float sx = 0.0f, sy = 0.0f;
        for (size_t i = 0; i < pn; ++i) {
            sx += p_preds[i].x;
            sy += p_preds[i].y;
        }
        push_cand(Vector{sx / static_cast<float>(pn), sy / static_cast<float>(pn), p_preds[0].z});
        for (size_t i = 0; i < pn && cand_n < kMaxCands; ++i) {
            for (size_t j = i + 1; j < pn && cand_n < kMaxCands; ++j) {
                push_cand(Vector{
                    (p_preds[i].x + p_preds[j].x) * 0.5f,
                    (p_preds[i].y + p_preds[j].y) * 0.5f,
                    p_preds[i].z});
            }
        }
    }
    if (has_cover) push_cand(cover_pos);

    const float hw2 = half_width.units * half_width.units;
    const float len = length.units;
    auto on_line = [&](float ux, float uy, Vector p, float& out_proj) noexcept -> bool {
        float rx = p.x - origin.x;
        float ry = p.y - origin.y;
        float proj = rx * ux + ry * uy;
        if (proj < 0.0f || proj > len) return false;
        out_proj = proj;
        return ((rx * rx + ry * ry) - proj * proj) <= hw2;
    };

    bool best_qual = false;
    int32_t best_score = -1;
    float best_mean_proj = 1e9f;

    for (size_t c = 0; c < cand_n; ++c) {
        float dx = cands[c].x - origin.x;
        float dy = cands[c].y - origin.y;
        float d = std::sqrt(dx * dx + dy * dy);
        if (d <= 1.0f) continue;
        float ux = dx / d;
        float uy = dy / d;

        float dummy_proj = 0.0f;
        if (has_cover && !on_line(ux, uy, cover_pos, dummy_proj)) continue;

        uint32_t hits = 0;
        float hp_sum = 0.0f;
        float sum_proj = 0.0f;
        for (size_t i = 0; i < pn; ++i) {
            float proj = 0.0f;
            if (on_line(ux, uy, p_preds[i], proj)) {
                ++hits;
                hp_sum += p_hps[i];
                sum_proj += proj;
            }
        }
        if (hits == 0) continue;

        uint32_t bonus_hits = 0;
        for (size_t i = 0; i < bn; ++i) {
            if (on_line(ux, uy, b_preds[i], dummy_proj)) ++bonus_hits;
        }

        int32_t score = static_cast<int32_t>(hits) + static_cast<int32_t>(bonus_hits) * bonus_weight;
        bool qual = hits >= min_primary_hits;
        float mean_proj = sum_proj / static_cast<float>(hits);

        bool better = false;
        if (!best.valid) {
            better = true;
        } else if (qual != best_qual) {
            better = qual;
        } else if (score != best_score) {
            better = score > best_score;
        } else if (hp_sum != best.total_hp) {
            better = hp_sum > best.total_hp;
        } else if (mean_proj < best_mean_proj) {
            better = true;
        }

        if (better) {
            best_qual           = qual;
            best_score          = score;
            best_mean_proj      = mean_proj;
            best.aim_pos        = Vector{origin.x + ux * len, origin.y + uy * len, origin.z};
            best.primary_hits   = hits;
            best.bonus_hits     = bonus_hits;
            best.total_hp       = hp_sum;
            best.valid          = true;
        }
    }
    return best;
}

// What: точка диска радиуса reach, ближайшая к цели (цель внутри — остаток 0).
// Low-level: чистая 2D-геометрия; без вербов.
// Cost: без аллокаций; один корень.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; один корень.
// Source: —
// Since: —
inline ReachLanding DiscReachPoint(Vector disc_center, Distance reach_radius, Vector target) noexcept {
    float dx = target.x - disc_center.x;
    float dy = target.y - disc_center.y;
    float d = std::sqrt(dx * dx + dy * dy);
    if (d <= reach_radius.units || d < 1e-6f) {
        return ReachLanding{target, Distance{0.0f}};
    }
    float k = reach_radius.units / d;
    return ReachLanding{
        Vector{disc_center.x + dx * k, disc_center.y + dy * k, target.z},
        Distance{d - reach_radius.units}};
}

} // namespace aim

// ==================== 2. Camp Pairing Extensions ====================

namespace Camps {

enum class PairClearKind : uint8_t {
    None  = 0,
    Clip  = 1,
    Clean = 2,
};

struct PairClearEval {
    PairClearKind kind        = PairClearKind::None;
    float         full_margin = -1e9f;
    float         clip_margin = -1e9f;
};

constexpr PairClearEval PairClearClass(
    Distance inter_camp_dist,
    Distance spell_len = Distance{1800.0f},
    Distance camp_disc = Distance{200.0f}) noexcept {
    if (inter_camp_dist.units <= 0.0f) return {};
    float half = spell_len.units * 0.5f;
    float full_m = half - (inter_camp_dist.units * 0.5f + camp_disc.units);
    float clip_m = half - (inter_camp_dist.units * 0.5f - camp_disc.units);
    PairClearKind kind = PairClearKind::None;
    if (full_m >= 0.0f) kind = PairClearKind::Clean;
    else if (clip_m >= 0.0f) kind = PairClearKind::Clip;
    return PairClearEval{kind, full_m, clip_m};
}

struct CampPairGroup {
    CCampBox first{};
    CCampBox second{};
    float    distance = 0.0f;
    bool     is_pair  = false;
};

// COFF-safe core: writes into caller-provided storage, returns group count.
inline size_t PairAdjacentInto(
    std::span<const CCampBox> camps,
    std::span<CampPairGroup> out,
    Distance max_pair_dist = Distance{1300.0f},
    Distance min_sep = Distance{200.0f}) noexcept {
    if (camps.empty() || out.empty()) return 0;

    const size_t n = camps.size() < 32 ? camps.size() : 32;
    std::array<int32_t, 32> nearest_idx{};
    std::array<float, 32>   nearest_dist{};
    std::array<bool, 32>    consumed{};
    nearest_idx.fill(-1);

    for (size_t i = 0; i < n; ++i) {
        float best_d = max_pair_dist.units + 1.0f;
        int32_t best_j = -1;
        for (size_t j = 0; j < n; ++j) {
            if (i == j) continue;
            float d = camps[i].DistTo(camps[j].Center());
            if (d > min_sep.units && d <= max_pair_dist.units && d < best_d) {
                best_d = d;
                best_j = static_cast<int32_t>(j);
            }
        }
        nearest_idx[i]  = best_j;
        nearest_dist[i] = best_j >= 0 ? best_d : 0.0f;
    }

    size_t out_n = 0;
    for (size_t i = 0; i < n && out_n < out.size(); ++i) {
        if (consumed[i]) continue;
        int32_t partner = nearest_idx[i];
        if (partner >= 0 &&
            static_cast<size_t>(partner) > i &&
            !consumed[static_cast<size_t>(partner)] &&
            nearest_idx[static_cast<size_t>(partner)] == static_cast<int32_t>(i)) {
            consumed[i] = true;
            consumed[static_cast<size_t>(partner)] = true;
            out[out_n++] = CampPairGroup{
                camps[i], camps[static_cast<size_t>(partner)], nearest_dist[i], true};
        } else {
            consumed[i] = true;
            out[out_n++] = CampPairGroup{camps[i], CCampBox{}, 0.0f, false};
        }
    }
    return out_n;
}

// Value variant: fully caller-owned, no aliasing across calls.
inline fn::Vec<CampPairGroup, 32> PairAdjacentStream(
    std::span<const CCampBox> camps,
    Distance max_pair_dist = Distance{1300.0f},
    Distance min_sep = Distance{200.0f}) noexcept {
  fn::Vec<CampPairGroup, 32> s;
  CampPairGroup buf[32]{};
  const size_t n = PairAdjacentInto(
      camps, std::span<CampPairGroup>(buf, 32), max_pair_dist, min_sep);
  for (size_t i = 0; i < n; ++i) s.Push(buf[i]);
  return s;
}

[[deprecated("Use Camps::PairAdjacentInto(camps, out, ...) or "
             "Camps::PairAdjacentStream(camps, ...): shared static buffer is "
             "racy under fn::par")]]
inline std::span<const CampPairGroup> PairAdjacent(
    std::span<const CCampBox> camps,
    Distance max_pair_dist = Distance{1300.0f},
    Distance min_sep = Distance{200.0f}) noexcept {
    // legacy: shared static buffer, kept for source compatibility only.
    DOTA_SCRATCH_TLS std::array<CampPairGroup, 32> s_groups{};
    const size_t n = PairAdjacentInto(
        camps, std::span<CampPairGroup>(s_groups.data(), 32),
        max_pair_dist, min_sep);
    return {s_groups.data(), n};
}

} // namespace Camps

// ==================== 3. Defensive Engine, Threat Matching & Save Actuators ====================

namespace defense {

// SAM-136: tables live in the host image; these read through the Data_*
// verbs, so they are runtime (not constexpr) lookups.
// What: маска сейв-видов предмета из хостовой таблицы.
// Low-level: верб host_data::ItemSaveKinds; таблица живёт в образе хоста.
// Cost: чтение таблицы, без аллокаций.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Costly — чтение таблицы, без аллокаций.
// Source: —
// Since: —
inline Enum::SaveKind ItemSaveKinds(ItemId id) noexcept {
    return dota::host_data::ItemSaveKinds(id);
}

// What: дальность отброса/вытеснения сейв-предмета из хостовой таблицы.
// Low-level: верб host_data::ItemPushDistance; таблица живёт в образе хоста.
// Cost: чтение таблицы, без аллокаций.
// Thread: game thread.
// Unit: Distance (тип возврата)
// Thread level: Game
// Phase: —
// Price: Costly — чтение таблицы, без аллокаций.
// Source: —
// Since: —
inline Distance ItemPushDistance(ItemId id) noexcept {
    return dota::host_data::ItemPushDistance(id);
}

// What: дистанция разрыва тетер-баффа из хостовой таблицы.
// Low-level: верб host_data::TetherBreakRange; таблица живёт в образе хоста.
// Cost: чтение таблицы, без аллокаций.
// Thread: game thread.
// Unit: Distance (тип возврата)
// Thread level: Game
// Phase: —
// Price: Costly — чтение таблицы, без аллокаций.
// Source: —
// Since: —
inline Distance TetherBreakRange(BuffId tether_buff) noexcept {
    return dota::host_data::TetherBreakRange(tether_buff);
}

// NOTE: runtime, not constexpr: the ranges above come from host verbs, so no
// constant expression can evaluate this (SAM-136 data-in-host).
// What: разорвёт ли пуш сейва тетер (текущая дистанция + пуш за гранью разрыва).
// Low-level: два хостовых верба (TetherBreakRange, ItemPushDistance); чистая арифметика.
// Cost: два чтения таблицы, без аллокаций.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Costly — два чтения таблицы, без аллокаций.
// Source: —
// Since: —
inline bool WillTetherBreak(ItemId save_item, BuffId tether_buff, Distance current_dist) noexcept {
    Distance break_r = TetherBreakRange(tether_buff);
    Distance push = ItemPushDistance(save_item);
    if (break_r.units <= 0.0f || push.units <= 0.0f) return false;
    return (current_dist.units + push.units) > break_r.units;
}

// What: маска контров угрозы (дефолтный широкий набор без строки в таблице).
// Low-level: поиск FindThreat в хостовой таблице + дефолт; без вербов движка.
// Cost: чтение таблицы, без аллокаций.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Costly — чтение таблицы, без аллокаций.
// Source: —
// Since: —
inline Enum::SaveKind ThreatCounterMask(BuffId threat_buff) noexcept {
    if (const auto* spec = dota::host_data::FindThreat(threat_buff)) {
        if (spec->counter_mask != Enum::SaveKind::None) {
            return spec->counter_mask;
        }
    }
    using S = Enum::SaveKind;
    return S::Invuln | S::DispelBasic | S::DispelStrong | S::MagicImmune |
           S::MagicBarrier | S::ReflectTarget | S::Invis | S::PhysicalImmune |
           S::DisplacementPerp | S::DisplacementFar | S::DisplacementBlink;
}

// NOTE: runtime, not constexpr: both masks come from host verbs (SAM-136).
// What: контрит ли сейв угрозу (пересечение масок видов непусто).
// Low-level: два хостовых верба масок + побитовое И.
// Cost: два чтения таблицы, без аллокаций.
// Thread: game thread.
// Unit: —
// Thread level: Game
// Phase: —
// Price: Costly — два чтения таблицы, без аллокаций.
// Source: —
// Since: —
inline bool SaveCounters(ItemId save_item, BuffId threat_buff) noexcept {
    return (ItemSaveKinds(save_item) & ThreatCounterMask(threat_buff)) != Enum::SaveKind::None;
}

enum class CycloneDecision : uint8_t {
    Fire    = 0,
    Instant = 1,
    Defer   = 2,
    Skip    = 3,
};

// What: вердикт запуска циклона по остатку каст-поинта и маркеру угрозы.
// Low-level: чистое сравнение опциона и флага; без вербов.
// Cost: без аллокаций; сравнения.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; сравнения.
// Source: —
// Since: —
constexpr CycloneDecision EvaluateCycloneLaunch(
    fn::Option<float> cast_point_rem,
    bool has_threat_marker) noexcept {
    if (!cast_point_rem.HasValue()) return CycloneDecision::Fire;
    if (*cast_point_rem > -0.05f) {
        return has_threat_marker ? CycloneDecision::Defer : CycloneDecision::Instant;
    }
    return has_threat_marker ? CycloneDecision::Fire : CycloneDecision::Skip;
}

struct SaveFireWindow {
    float min_rem_sec = 0.0f;
    float max_rem_sec = 0.10f;

    // What: попадает ли остаток секунд в окно выстрела сейва.
    // Low-level: сравнение двух границ; без вербов.
    // Cost: без аллокаций; сравнения.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — без аллокаций; сравнения.
    // Source: —
    // Since: —
    constexpr bool Contains(float rem_sec) const noexcept {
        return rem_sec >= min_rem_sec && rem_sec <= max_rem_sec;
    }
};

// What: окно выстрела сейва из времени подготовки и догона снаряда.
// Low-level: чистая арифметика окна; без вербов.
// Cost: без аллокаций; арифметика.
// Thread: any.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — без аллокаций; арифметика.
// Source: —
// Since: —
constexpr SaveFireWindow ComputeSaveFireWindow(
    float prep_time_sec,
    float catch_radius = 0.0f,
    float projectile_speed = 0.0f,
    bool always_open = false) noexcept {
    if (always_open) return SaveFireWindow{0.0f, 1e9f};
    if (catch_radius > 0.0f && projectile_speed > 0.0f) {
        return SaveFireWindow{prep_time_sec, prep_time_sec + catch_radius / projectile_speed};
    }
    constexpr float kUpperToleranceSec = 0.10f;
    return SaveFireWindow{prep_time_sec, prep_time_sec + kUpperToleranceSec};
}

class PerThreatLockTable {
    static constexpr size_t kMaxLocks          = 32;
    static constexpr float  kCoalesceFloorSec  = 0.30f;
    static constexpr float  kGiveUpWindowSec   = 0.60f;
    static constexpr float  kMinTtlSec         = 0.40f;
    static constexpr float  kMaxTtlSec         = 6.00f;

    struct LockSlot {
        bool     active      = false;
        Handle   target{};
        BuffId   threat{};
        Handle   caster{};
        float    acquired_at = 0.0f;
        float    expire_at   = 0.0f;
    };

    std::array<LockSlot, kMaxLocks> slots_{};

    // What: кламп TTL лока в рабочий диапазон [0.40, 6.00] c.
    // Low-level: два сравнения; без вербов.
    // Cost: без аллокаций; сравнения.
    // Thread: any.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — без аллокаций; сравнения.
    // Source: —
    // Since: —
    static constexpr float ClampTtl(float ttl_sec) noexcept {
        if (ttl_sec < kMinTtlSec) return kMinTtlSec;
        if (ttl_sec > kMaxTtlSec) return kMaxTtlSec;
        return ttl_sec;
    }

public:
    constexpr PerThreatLockTable() noexcept = default;

    // What: сброс таблицы локов (все слоты неактивны).
    // Low-level: проход по фиксированному массиву слотов; без вербов.
    // Cost: без аллокаций; до 32 записей.
    // Thread: game thread.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — без аллокаций; до 32 записей.
    // Source: —
    // Since: —
    void Clear() noexcept {
        for (auto& s : slots_) s.active = false;
    }

    bool TryAcquire(
        const CEntity& target,
        BuffId threat,
        const CEntity& caster,
        const CItem& save_item,
        float now_time,
        Duration ttl = Duration{2.0f}) noexcept {
        LockSlot* free_slot = nullptr;
        for (auto& s : slots_) {
            if (!s.active) {
                if (!free_slot) free_slot = &s;
                continue;
            }
            if (now_time >= s.expire_at) {
                s.active = false;
                if (!free_slot) free_slot = &s;
                continue;
            }
            if (s.target == target.Id() && s.threat == threat && s.caster == caster.Id()) {
                float elapsed = now_time - s.acquired_at;
                if (elapsed < kCoalesceFloorSec) {
                    return false;
                }
                bool cd_spent = save_item && save_item.Cooldown() > 0.0f;
                if (cd_spent || elapsed >= kGiveUpWindowSec) {
                    s.acquired_at = now_time;
                    s.expire_at   = now_time + ClampTtl(ttl.seconds);
                    return true;
                }
                return false;
            }
        }
        if (!free_slot) return false;
        free_slot->active      = true;
        free_slot->target      = target.Id();
        free_slot->threat      = threat;
        free_slot->caster      = caster.Id();
        free_slot->acquired_at = now_time;
        free_slot->expire_at   = now_time + ClampTtl(ttl.seconds);
        return true;
    }

    void Release(const CEntity& target, BuffId threat, const CEntity& caster = {}) noexcept {
        for (auto& s : slots_) {
            if (!s.active) continue;
            if (s.target == target.Id() && s.threat == threat &&
                (!caster || s.caster == caster.Id())) {
                s.active = false;
            }
        }
    }
};

} // namespace defense

namespace saves {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline fn::Option<Vector> PickSafeEscapeDest(
    const CNPC& me,
    Vector threat_origin,
    Distance push_dist) noexcept {
    if (!me || push_dist.units <= 0.0f) return {};
    Vector me_pos = me.Pos().ValueOr(Vector{});
    Enum::TeamNum my_team = me.Team();
    auto all_heroes = Heroes::All();

    constexpr size_t kSteps = 16;
    constexpr float kTwoPi = 6.28318530717958647692f;

    fn::Option<Vector> best{};
    float best_score = -1e9f;

    for (size_t i = 0; i < kSteps; ++i) {
        float angle = (static_cast<float>(i) / static_cast<float>(kSteps)) * kTwoPi;
        Vector cand{
            me_pos.x + std::cos(angle) * push_dist.units,
            me_pos.y + std::sin(angle) * push_dist.units,
            me_pos.z};
        if (!GridNav::IsTraversable(cand)) continue;

        float score = cand.Dist2D(threat_origin);
        float min_enemy_d = 4000.0f;
        for (const CHero& e : all_heroes) {
            if (!e || !e.IsAlive() || e.IsDormant() || e.Team() == my_team) continue;
            float d = cand.Dist2D(e.Pos().ValueOr(Vector{}));
            if (d < min_enemy_d) min_enemy_d = d;
        }
        score += 0.5f * min_enemy_d;
        if (min_enemy_d < 450.0f) score -= (450.0f - min_enemy_d) * 2.0f;

        if (!best.HasValue() || score > best_score) {
            best_score = score;
            best = cand;
        }
    }
    return best;
}

inline bool ExecuteItemSave(
    const CHero& me,
    ItemId item_id,
    const CNPC& threat_caster = {},
    BuffId threat_buff = {}) noexcept {
    (void)threat_buff;
    if (!me || !me.IsAlive() || !me.CanUseItems()) return false;
    CItem it = me.GetItemById(static_cast<Hash32>(item_id), true);
    if (!it || !it.InActiveSlot() || !it.IsCastable() ||
        it.ManaCost() > me.Mana().ValueOr(0.0f)) {
        return false;
    }

    constexpr auto kPrio = Enum::OrderPriority::EscapeMove;
    switch (item_id) {
        case ItemId::BlackKingBar:
            if (me.HasModifierById(static_cast<Hash32>(BuffId::Modifier_BlackKingBarImmune))) return false;
            it.CastNoTarget(kPrio);
            return true;

        case ItemId::GlimmerCape:
            if (me.HasModifierById(static_cast<Hash32>(BuffId::Modifier_ItemGlimmerCapeFade))) return false;
            it.CastTarget(me, kPrio);
            return true;

        case ItemId::Cyclone:
            if (me.HasModifierById(static_cast<Hash32>(BuffId::Modifier_EulCyclone))) return false;
            it.CastTarget(me, kPrio);
            return true;

        case ItemId::WindWaker:
            if (me.HasModifierById(static_cast<Hash32>(BuffId::Modifier_WindWaker))) return false;
            it.CastTarget(me, kPrio);
            return true;

        case ItemId::LotusOrb:
            if (me.HasModifierById(static_cast<Hash32>(BuffId::Modifier_ItemLotusOrbActive))) return false;
            if (!threat_caster && me.HealthPct() > 0.85f) return false;
            it.CastTarget(me, kPrio);
            return true;

        case ItemId::Manta:
        case ItemId::Satanic:
        case ItemId::Ghost:
        case ItemId::Pipe:
        case ItemId::CrimsonGuard:
        case ItemId::InvisSword:
        case ItemId::SilverEdge:
            it.CastNoTarget(kPrio);
            return true;

        case ItemId::BladeMail:
            if (me.HasModifierById(static_cast<Hash32>(BuffId::Modifier_ItemBladeMailReflect))) return false;
            it.CastNoTarget(kPrio);
            return true;

        case ItemId::Disperser:
        case ItemId::SolarCrest:
        case ItemId::EtherealBlade:
        case ItemId::ForceStaff:
            it.CastTarget(me, kPrio);
            return true;

        case ItemId::HurricanePike:
            if (threat_caster && threat_caster.IsAlive() &&
                threat_caster.Team() != me.Team() &&
                !threat_caster.IsMagicImmune() &&
                me.DistanceTo(threat_caster).units <= 400.0f) {
                it.CastTarget(threat_caster, kPrio);
            } else {
                it.CastTarget(me, kPrio);
            }
            return true;

        case ItemId::Blink:
        case ItemId::SwiftBlink:
        case ItemId::ArcaneBlink:
        case ItemId::OverwhelmingBlink:
        case ItemId::SuperBlink:
        case ItemId::SuperSwiftBlink:
        case ItemId::SuperArcaneBlink:
        case ItemId::SuperOverwhelmingBlink: {
            if (trackers::RecentDamage(me, Duration{3.0f}) > 0.0f) return false;
            Vector threat_pos =
                threat_caster
                    ? threat_caster.Pos().ValueOr(Vector{})
                    : (me.Pos().ValueOr(Vector{}) + me.Forward2D() * 400.0f);
            auto dest = PickSafeEscapeDest(me, threat_pos, defense::ItemPushDistance(item_id));
            if (!dest.HasValue()) return false;
            it.CastPosition(*dest, kPrio);
            return true;
        }

        default:
            return false;
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Task<bool> TurnThenSelfPush(CHero me, CItem push_item, Vector threat_origin) noexcept {
    if (!me || !me.IsAlive() || !push_item || !push_item.IsCastable()) {
        co_return false;
    }
    auto safe = PickSafeEscapeDest(me, threat_origin, Distance{600.0f});
    Vector me_pos = me.Pos().ValueOr(Vector{});
    Vector dest = safe.HasValue() ? *safe : (me_pos + threat_origin.DirTo2D(me_pos) * 600.0f);
    AngleDeg desired_yaw{me_pos.AngleTo2D(dest)};
    if (std::fabs(me.Yaw().DeltaTo(desired_yaw).degrees) > 20.0f) {
        me.MoveToDirection(WorldPos{dest.x, dest.y, dest.z});
        co_await WaitUntil(
            [me, desired_yaw]() noexcept -> bool {
                return !me || !me.IsAlive() ||
                       std::fabs(me.Yaw().DeltaTo(desired_yaw).degrees) <= 20.0f;
            },
            Duration{0.22f});
    }
    if (!me || !me.IsAlive() || !me.CanUseItems() || !push_item || !push_item.IsCastable()) {
        co_return false;
    }
    push_item.CastTarget(me, Enum::OrderPriority::EscapeMove);
    co_return true;
}

} // namespace saves

// ==================== 4. Vulnerability Windows, Watchdog & ChannelGate ====================

namespace timing {

enum class InvulnStatus : uint8_t {
    Safe        = 0,
    Now         = 1,
    StateActive = 2,
    ItemReady   = 3,
};

struct InvulnPrediction {
    InvulnStatus status          = InvulnStatus::Safe;
    ItemId       triggering_item{};
    float        readiness       = 0.0f;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool WillEvade() const noexcept { return status != InvulnStatus::Safe; }
};

namespace detail_timing {

struct EscapeItemSpec {
    ItemId id;
    float  cast_point;
    bool   passive;
    float  hp_trigger_frac;
};

inline constexpr std::array<EscapeItemSpec, 7> kEscapeItems = {{
    {ItemId::BlackKingBar, 0.0f, false, 1.0f},
    {ItemId::Manta,        0.1f, false, 1.0f},
    {ItemId::Cyclone,      0.0f, false, 1.0f},
    {ItemId::WindWaker,    0.0f, false, 1.0f},
    {ItemId::AeonDisk,     0.0f, true,  0.70f},
    {ItemId::LotusOrb,     0.0f, false, 1.0f},
    {ItemId::Satanic,      0.0f, false, 1.0f},
}};

} // namespace detail_timing

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float EscapeReadiness(const CNPC& target, Duration window) noexcept {
    if (!target || !target.IsAlive()) return 0.0f;
    if (target.IsInvulnerable() || target.IsMagicImmune()) return 1.0f;

    float mana = target.Mana().ValueOr(0.0f);
    float hp_frac = target.HealthPct();
    float best = 0.0f;

    for (const auto& spec : detail_timing::kEscapeItems) {
        CItem it = target.GetItemById(static_cast<Hash32>(spec.id), true);
        if (!it || !it.InActiveSlot()) continue;
        if (spec.passive) {
            if (hp_frac > spec.hp_trigger_frac) continue;
        } else if (it.ManaCost() > mana) {
            continue;
        }
        float cd = awareness::EstimatedCooldown(it).seconds;
        if (cd <= 0.0f) return 1.0f;
        float eff_win = window.seconds - spec.cast_point;
        if (cd <= eff_win) {
            if (0.6f > best) best = 0.6f;
        } else if (cd <= eff_win * 2.0f) {
            if (0.3f > best) best = 0.3f;
        }
    }
    return best;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline InvulnPrediction WillBeInvulnIn(const CNPC& target, Duration window) noexcept {
    if (!target || !target.IsAlive()) return {};
    if (target.IsInvulnerable() || target.IsMagicImmune()) {
        return InvulnPrediction{InvulnStatus::Now, ItemId{}, 1.0f};
    }
    if (target.StateDuration(Enum::ModifierState::Invulnerable).seconds > 0.0f ||
        target.StateDuration(Enum::ModifierState::MagicImmune).seconds > 0.0f) {
        return InvulnPrediction{InvulnStatus::StateActive, ItemId{}, 1.0f};
    }

    float mana = target.Mana().ValueOr(0.0f);
    float hp_frac = target.HealthPct();
    float ready_score = EscapeReadiness(target, window);

    for (const auto& spec : detail_timing::kEscapeItems) {
        CItem it = target.GetItemById(static_cast<Hash32>(spec.id), true);
        if (!it || !it.InActiveSlot()) continue;
        if (spec.passive) {
            if (hp_frac > spec.hp_trigger_frac) continue;
        } else if (it.ManaCost() > mana) {
            continue;
        }
        float cd = awareness::EstimatedCooldown(it).seconds;
        float eff_win = window.seconds - spec.cast_point;
        if (cd <= eff_win) {
            return InvulnPrediction{InvulnStatus::ItemReady, spec.id, ready_score};
        }
    }
    return InvulnPrediction{InvulnStatus::Safe, ItemId{}, ready_score};
}

enum class WatchdogVerdict : uint8_t {
    Hold    = 0,
    Release = 1,
};

enum class WatchdogReason : uint8_t {
    None    = 0,
    Fog     = 1,
    Slow    = 2,
    Flicker = 3,
};

struct WatchdogResult {
    WatchdogVerdict verdict     = WatchdogVerdict::Hold;
    WatchdogReason  reason      = WatchdogReason::None;
    float           overdue_sec = 0.0f;
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
constexpr WatchdogResult EvaluateArrivalWatchdog(
    float now_time,
    float initial_promise_time,
    bool is_estimated,
    bool is_reachable,
    float live_eta_sec,
    float grace_sec = 0.5f,
    float hold_threshold_sec = 1.5f,
    float max_hold_sec = 4.0f) noexcept {
    float over = now_time - initial_promise_time;
    if (over <= grace_sec) {
        return WatchdogResult{WatchdogVerdict::Hold, WatchdogReason::None, over};
    }
    bool real_read = !is_estimated && is_reachable;
    if (real_read && live_eta_sec <= hold_threshold_sec) {
        if (over > max_hold_sec) {
            return WatchdogResult{WatchdogVerdict::Release, WatchdogReason::Flicker, over};
        }
        return WatchdogResult{WatchdogVerdict::Hold, WatchdogReason::None, over};
    }
    if (real_read) {
        return WatchdogResult{WatchdogVerdict::Release, WatchdogReason::Slow, over};
    }
    return WatchdogResult{WatchdogVerdict::Release, WatchdogReason::Fog, over};
}

} // namespace timing

namespace ChannelGate {

struct ChannelThreatInfo {
    CHero    enemy{};
    CAbility ability{};
    Distance effective_range{0.0f};
    bool     is_ready = false;
};

inline fn::Option<ChannelThreatInfo> FindChannelBreaker(
    const CHero& me,
    Distance extra_buffer = Distance{150.0f}) noexcept {
    if (!me || !me.IsAlive()) return {};

    Enum::TeamNum my_team = me.Team();
    Vector me_pos = me.Pos().ValueOr(Vector{});

    const auto all_enemies = Heroes::All();
    for (const CHero& enemy : all_enemies) {
        if (!enemy || !enemy.IsAlive() || enemy.Team() == my_team ||
            enemy.IsIllusion() || enemy.IsClone()) {
            continue;
        }

        Vector epos = enemy.Pos().ValueOr(Vector{});
        if (enemy.IsDormant()) {
            auto ls = awareness::LastSeen(enemy);
            if (!ls.HasValue() || ls->fow_duration > 8.0f) continue;
            epos = Vec3{ls->pos.x, ls->pos.y, ls->pos.z};
        }

        int32_t enemy_lvl = enemy.GetCurrentLevel();
        const auto enemy_abs = enemy.AbilitiesStream();
        for (const CAbility& ab : enemy_abs) {
            if (!ab || ab.Level() <= 0) continue;

            const ActionInfo* snap = ab.Snapshot();
            if (snap && snap->slot == 5 && enemy_lvl > 0 && enemy_lvl < 6) continue;

            TraitDescriptor desc{};
            bool classified = (detail::g_Api && detail::g_Api->Traits_ClassifyAbility)
                                  ? detail::g_Api->Traits_ClassifyAbility(ab.Id(), &desc)
                                  : false;
            bool is_breaker = classified &&
                              (desc.is_disable || desc.breaks_channel || desc.is_instant_hex_or_silence);
            const auto* ab_spec = host_data::FindAbility(static_cast<AbilityId>(ab.NameHash()));
            if (!is_breaker && ab_spec && (ab_spec->is_stun_or_disable || ab_spec->stun_duration > 0.0f)) {
                is_breaker = true;
            }
            if (!is_breaker && ab.Special(SpecialKey::StunDuration) > 0.0f) {
                is_breaker = true;
            }
            if (!is_breaker) continue;

            if (awareness::EstimatedCooldown(ab).seconds > 0.1f) continue;

            float cr = ab.CastRange();
            if (cr <= 0.0f && ab_spec && ab_spec->cast_range > 0.0f) {
                cr = ab_spec->cast_range;
            }
            float eff_r = (cr > 250.0f ? cr : 250.0f) + extra_buffer.units;
            if (me_pos.Dist2D(epos) <= eff_r) {
                return ChannelThreatInfo{enemy, ab, Distance{eff_r}, true};
            }
        }
    }
    return {};
}

inline bool IsSafeToChannel(
    const CHero& me,
    Distance extra_buffer = Distance{150.0f}) noexcept {
    return !FindChannelBreaker(me, extra_buffer).HasValue();
}

} // namespace ChannelGate

} // namespace dota
