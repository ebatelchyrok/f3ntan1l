#pragma once

#include "dota/monitors.hpp"
#include "dota/query.hpp"
#include "dota/reliability.hpp"

#include "fn/defer.hpp"
#include "fn/sync.hpp"

namespace dota {

template <typename EventPayload>
class InterceptContext {
    EventPayload& payload_;
    InterceptFlow flow_ = InterceptFlow::Pass;

public:
    explicit InterceptContext(EventPayload& p) noexcept : payload_(p) {}

    const EventPayload& Data() const noexcept { return payload_; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    EventPayload& Mutate() noexcept {
        flow_ = InterceptFlow::Mutated;
        return payload_;
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Block() noexcept { flow_ = InterceptFlow::Block; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    InterceptFlow State() const noexcept { return flow_; }
};

struct NetPacketEvent {
    uint32_t           message_id = 0;
    std::span<uint8_t> raw_bytes{};

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename ProtoStruct>
    ProtoStruct* As() noexcept {
        return raw_bytes.size() >= sizeof(ProtoStruct)
                   ? reinterpret_cast<ProtoStruct*>(raw_bytes.data())
                   : nullptr;
    }
};

namespace Spatial {

struct AoESolution {
    Vector                  cast_pos{};
    Vector                  end_pos{};
    int32_t                 hit_count = 0;
    std::span<const CNPC>   targets{};
};

namespace detail_spatial {

template <typename T>
struct is_const_span : std::false_type {};
template <typename T>
struct is_const_span<std::span<const T>> : std::true_type {};

template <typename RangeT>
concept EntityRange =
    !is_const_span<std::remove_cvref_t<RangeT>>::value &&
    requires(const RangeT& r) {
        { *r.begin() };
        { r.end() };
        requires std::derived_from<std::remove_cvref_t<decltype(*r.begin())>, CEntity>;
    };

template <typename RangeT>
inline size_t PackCandidateHandles(const RangeT& candidates, Handle (&out_buf)[64]) noexcept {
    size_t n = 0;
    for (const auto& u : candidates) {
        if (n >= 64) break;
        out_buf[n++] = u.Id();
    }
    return n;
}

template <typename RangeT>
inline AoESolution MakeAoESolution(
    const SpatialAoEResult& r,
    const RangeT& candidates,
    const Handle (&buf)[64],
    size_t n) noexcept {
    if constexpr (std::is_same_v<std::remove_cvref_t<RangeT>, std::span<const CNPC>>) {
        return {r.cast_pos, r.end_pos, r.hit_count, candidates.first(n)};
    } else {
        // legacy: shared static buffer, kept for source compatibility only.
        // Prefer BestCircleAoEInto/BestRectAoEInto with caller storage.
        DOTA_SCRATCH_TLS std::array<CNPC, 64> s_targets{};
        for (size_t i = 0; i < n; ++i) s_targets[i] = CNPC(buf[i]);
        return {r.cast_pos, r.end_pos, r.hit_count, {s_targets.data(), n}};
    }
}

} // namespace detail_spatial

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename UnitT>
requires std::derived_from<UnitT, CEntity>
inline AoESolution BestCircleAoE(
    Vector origin,
    float cast_range,
    float radius,
    std::span<const UnitT> candidates) noexcept {
    if (!detail::g_Api || !detail::g_Api->Spatial_BestCircleAoE) return {};
    Handle buf[64]{};
    size_t n = detail_spatial::PackCandidateHandles(candidates, buf);
    auto r = detail::g_Api->Spatial_BestCircleAoE(origin, cast_range, radius, {buf, n});
    return detail_spatial::MakeAoESolution(r, candidates, buf, n);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename UnitT>
requires std::derived_from<UnitT, CEntity>
inline AoESolution BestCircleAoE(
    Vector origin,
    Distance cast_range,
    Distance radius,
    std::span<const UnitT> candidates) noexcept {
    return BestCircleAoE<UnitT>(origin, cast_range.units, radius.units, candidates);
}

// COFF-safe core: targets are written into caller-provided storage; the
// returned AoESolution::targets view points into out_targets.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <detail_spatial::EntityRange RangeT>
inline AoESolution BestCircleAoEInto(
    Vector origin,
    float cast_range,
    float radius,
    const RangeT& candidates,
    std::span<CNPC> out_targets) noexcept {
    if (!detail::g_Api || !detail::g_Api->Spatial_BestCircleAoE || out_targets.empty()) return {};
    Handle buf[64]{};
    size_t n = detail_spatial::PackCandidateHandles(candidates, buf);
    auto r = detail::g_Api->Spatial_BestCircleAoE(origin, cast_range, radius, {buf, n});
    size_t m = n < out_targets.size() ? n : out_targets.size();
    for (size_t i = 0; i < m; ++i) out_targets[i] = CNPC(buf[i]);
    return {r.cast_pos, r.end_pos, r.hit_count, {out_targets.data(), m}};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <detail_spatial::EntityRange RangeT>
inline AoESolution BestCircleAoEInto(
    Vector origin,
    Distance cast_range,
    Distance radius,
    const RangeT& candidates,
    std::span<CNPC> out_targets) noexcept {
    return BestCircleAoEInto(origin, cast_range.units, radius.units, candidates, out_targets);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <detail_spatial::EntityRange RangeT>
[[deprecated("Use BestCircleAoEInto(origin, range, radius, candidates, "
             "out_targets): shared static buffer is racy under fn::par")]]
inline AoESolution BestCircleAoE(
    Vector origin,
    float cast_range,
    float radius,
    const RangeT& candidates) noexcept {
    if (!detail::g_Api || !detail::g_Api->Spatial_BestCircleAoE) return {};
    Handle buf[64]{};
    size_t n = detail_spatial::PackCandidateHandles(candidates, buf);
    auto r = detail::g_Api->Spatial_BestCircleAoE(origin, cast_range, radius, {buf, n});
    return detail_spatial::MakeAoESolution(r, candidates, buf, n);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <detail_spatial::EntityRange RangeT>
[[deprecated("Use BestCircleAoEInto(origin, range, radius, candidates, "
             "out_targets): shared static buffer is racy under fn::par")]]
inline AoESolution BestCircleAoE(
    Vector origin,
    Distance cast_range,
    Distance radius,
    const RangeT& candidates) noexcept {
    return BestCircleAoE(origin, cast_range.units, radius.units, candidates);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename UnitT>
requires std::derived_from<UnitT, CEntity>
inline AoESolution BestRectAoE(
    Vector origin,
    float cast_range,
    float length,
    float width,
    std::span<const UnitT> candidates) noexcept {
    if (!detail::g_Api || !detail::g_Api->Spatial_BestRectAoE) return {};
    Handle buf[64]{};
    size_t n = detail_spatial::PackCandidateHandles(candidates, buf);
    auto r = detail::g_Api->Spatial_BestRectAoE(origin, cast_range, length, width, {buf, n});
    return detail_spatial::MakeAoESolution(r, candidates, buf, n);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename UnitT>
requires std::derived_from<UnitT, CEntity>
inline AoESolution BestRectAoE(
    Vector origin,
    Distance cast_range,
    Distance length,
    Distance width,
    std::span<const UnitT> candidates) noexcept {
    return BestRectAoE<UnitT>(origin, cast_range.units, length.units, width.units, candidates);
}

// COFF-safe core: targets are written into caller-provided storage; the
// returned AoESolution::targets view points into out_targets.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <detail_spatial::EntityRange RangeT>
inline AoESolution BestRectAoEInto(
    Vector origin,
    float cast_range,
    float length,
    float width,
    const RangeT& candidates,
    std::span<CNPC> out_targets) noexcept {
    if (!detail::g_Api || !detail::g_Api->Spatial_BestRectAoE || out_targets.empty()) return {};
    Handle buf[64]{};
    size_t n = detail_spatial::PackCandidateHandles(candidates, buf);
    auto r = detail::g_Api->Spatial_BestRectAoE(origin, cast_range, length, width, {buf, n});
    size_t m = n < out_targets.size() ? n : out_targets.size();
    for (size_t i = 0; i < m; ++i) out_targets[i] = CNPC(buf[i]);
    return {r.cast_pos, r.end_pos, r.hit_count, {out_targets.data(), m}};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <detail_spatial::EntityRange RangeT>
inline AoESolution BestRectAoEInto(
    Vector origin,
    Distance cast_range,
    Distance length,
    Distance width,
    const RangeT& candidates,
    std::span<CNPC> out_targets) noexcept {
    return BestRectAoEInto(origin, cast_range.units, length.units, width.units, candidates, out_targets);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <detail_spatial::EntityRange RangeT>
[[deprecated("Use BestRectAoEInto(origin, range, len, width, candidates, "
             "out_targets): shared static buffer is racy under fn::par")]]
inline AoESolution BestRectAoE(
    Vector origin,
    float cast_range,
    float length,
    float width,
    const RangeT& candidates) noexcept {
    if (!detail::g_Api || !detail::g_Api->Spatial_BestRectAoE) return {};
    Handle buf[64]{};
    size_t n = detail_spatial::PackCandidateHandles(candidates, buf);
    auto r = detail::g_Api->Spatial_BestRectAoE(origin, cast_range, length, width, {buf, n});
    return detail_spatial::MakeAoESolution(r, candidates, buf, n);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <detail_spatial::EntityRange RangeT>
[[deprecated("Use BestRectAoEInto(origin, range, len, width, candidates, "
             "out_targets): shared static buffer is racy under fn::par")]]
inline AoESolution BestRectAoE(
    Vector origin,
    Distance cast_range,
    Distance length,
    Distance width,
    const RangeT& candidates) noexcept {
    return BestRectAoE(origin, cast_range.units, length.units, width.units, candidates);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename UnitT>
requires std::derived_from<UnitT, CEntity>
inline std::pair<Vector, Vector> BestVectorAoE(
    Vector origin,
    float cast_range,
    float length,
    float width,
    std::span<const UnitT> candidates) noexcept {
    if (!detail::g_Api || !detail::g_Api->Spatial_BestVectorAoE) return {};
    Handle buf[64]{};
    size_t n = detail_spatial::PackCandidateHandles(candidates, buf);
    auto r = detail::g_Api->Spatial_BestVectorAoE(origin, cast_range, length, width, {buf, n});
    return {r.cast_pos, r.end_pos};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename UnitT>
requires std::derived_from<UnitT, CEntity>
inline std::pair<Vector, Vector> BestVectorAoE(
    Vector origin,
    Distance cast_range,
    Distance length,
    Distance width,
    std::span<const UnitT> candidates) noexcept {
    return BestVectorAoE<UnitT>(origin, cast_range.units, length.units, width.units, candidates);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <detail_spatial::EntityRange RangeT>
inline std::pair<Vector, Vector> BestVectorAoE(
    Vector origin,
    float cast_range,
    float length,
    float width,
    const RangeT& candidates) noexcept {
    if (!detail::g_Api || !detail::g_Api->Spatial_BestVectorAoE) return {};
    Handle buf[64]{};
    size_t n = detail_spatial::PackCandidateHandles(candidates, buf);
    auto r = detail::g_Api->Spatial_BestVectorAoE(origin, cast_range, length, width, {buf, n});
    return {r.cast_pos, r.end_pos};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <detail_spatial::EntityRange RangeT>
inline std::pair<Vector, Vector> BestVectorAoE(
    Vector origin,
    Distance cast_range,
    Distance length,
    Distance width,
    const RangeT& candidates) noexcept {
    return BestVectorAoE(origin, cast_range.units, length.units, width.units, candidates);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vector FindSafestPointInDisc(Vector center, float radius) noexcept {
    if (detail::g_Api && detail::g_Api->Spatial_FindSafestPointInDisc) {
        return detail::g_Api->Spatial_FindSafestPointInDisc(center, radius);
    }
    return center;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vector FindSafestPointInDisc(Vector center, Distance radius) noexcept {
    return FindSafestPointInDisc(center, radius.units);
}

} // namespace Spatial

namespace Jobs {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename Fn>
inline void ParallelFor(uint32_t count, Fn&& worker_fn) noexcept {
    if (count == 0) return;
    if (detail::g_Api && detail::g_Api->Jobs_ParallelFor) {
        auto thunk = [](void* ctx, uint32_t idx) {
            (*static_cast<std::remove_reference_t<Fn>*>(ctx))(idx);
        };
        detail::g_Api->Jobs_ParallelFor(count, thunk, const_cast<void*>(static_cast<const void*>(&worker_fn)));
        return;
    }
    for (uint32_t i = 0; i < count; ++i) worker_fn(i);
}

} // namespace Jobs

namespace GridNav {

class NpcMap {
    uint64_t map_handle_ = 0;

public:
    explicit NpcMap(std::span<const CEntity> excluded = {}, bool include_temp_trees = true) noexcept {
        if (!detail::g_Api || !detail::g_Api->GridNav_CreateNpcMap) return;
        ::dota::Handle buf[64]{};
        size_t n = excluded.size() < 64 ? excluded.size() : 64;
        for (size_t i = 0; i < n; ++i) buf[i] = excluded[i].Id();
        map_handle_ = detail::g_Api->GridNav_CreateNpcMap({buf, n}, include_temp_trees);
    }

    ~NpcMap() noexcept {
        if (map_handle_ && detail::g_Api && detail::g_Api->GridNav_ReleaseNpcMap) {
            detail::g_Api->GridNav_ReleaseNpcMap(map_handle_);
            map_handle_ = 0;
        }
    }

    NpcMap(const NpcMap&) = delete;
    NpcMap& operator=(const NpcMap&) = delete;
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    uint64_t Handle() const noexcept { return map_handle_; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool IsTraversable(Vector pos) const noexcept {
        (void)map_handle_;
        return detail::g_Api ? detail::g_Api->GridNav_IsTraversable(pos) : false;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    std::span<const Vector> BuildPath(Vector start, Vector end, bool ignore_trees = false) const noexcept {
        if (!detail::g_Api || !detail::g_Api->GridNav_BuildPath) return {};
        return detail::g_Api->GridNav_BuildPath(start, end, ignore_trees, map_handle_);
    }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsTraversable(Vector pos) noexcept {
    return detail::g_Api ? detail::g_Api->GridNav_IsTraversable(pos) : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::span<const Vector> BuildPath(
    Vector start,
    Vector end,
    bool ignore_trees = false,
    const NpcMap* map = nullptr) noexcept {
    if (!detail::g_Api || !detail::g_Api->GridNav_BuildPath) return {};
    return detail::g_Api->GridNav_BuildPath(start, end, ignore_trees, map ? map->Handle() : 0ULL);
}

} // namespace GridNav

using GridNavNpcMap = GridNav::NpcMap;

class SimWorld {
    alignas(16) std::array<uint8_t, 8192> buf_{};
    bool valid_ = false;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
public:
    static SimWorld Capture(CEntity center, Distance radius) noexcept {
        return Capture(center, radius.units);
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static SimWorld Capture(CEntity center, float radius = 2200.0f) noexcept {
        SimWorld s;
        if (detail::g_Api && detail::g_Api->Sim_Capture) {
            s.valid_ = detail::g_Api->Sim_Capture(center.Id(), radius, s.buf_.data());
        }
        return s;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    SimWorld Fork() const noexcept { return *this; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void InjectAction(Handle act, Handle target, Vec3 pos) noexcept {
        if (valid_ && detail::g_Api && detail::g_Api->Sim_InjectAction) {
            detail::g_Api->Sim_InjectAction(buf_.data(), act, target, pos);
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Step(Duration d, uint8_t adversary_lvl = 1) noexcept { Step(d.seconds, adversary_lvl); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Step(float duration, uint8_t adversary_lvl = 1) noexcept {
        if (valid_ && detail::g_Api && detail::g_Api->Sim_Step) {
            detail::g_Api->Sim_Step(buf_.data(), duration, adversary_lvl);
        }
    }

    EvalMetrics Evaluate(CEntity target, const RiskProfile& prof = {}) const noexcept {
        if (valid_ && detail::g_Api && detail::g_Api->Sim_Evaluate) {
            return detail::g_Api->Sim_Evaluate(buf_.data(), target.Id(), prof);
        }
        return {};
    }
};

namespace Render {

using FontHandle = int32_t;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline FontHandle LoadFont(
    std::string_view name,
    Enum::FontCreate flags = Enum::FontCreate::AntiAlias,
    int32_t weight = 400) noexcept {
    // SAM-207: a partial table (headless fake, older host) may lack the verb;
    // siblings (Text/Circle/...) check theirs, so check it here as well.
    if (!detail::g_Api || !detail::g_Api->Render_LoadFont)
        return 0;
    return detail::g_Api->Render_LoadFont(name, static_cast<uint32_t>(flags), weight);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline FontHandle LoadSystemFont(
    Enum::FontFamily family = Enum::FontFamily::MuseoSansEx,
    Enum::FontCreate flags = Enum::FontCreate::AntiAlias,
    Enum::FontWeight weight = Enum::FontWeight::Regular) noexcept {
    const std::string_view name = (family == Enum::FontFamily::MuseoSansEx) ? "MuseoSansEx" : "Arial";
    return LoadFont(name, flags, static_cast<int32_t>(weight));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline ScreenPoint WorldToScreen(Vector world_pos) noexcept {
    return detail::g_Api ? detail::g_Api->Render_WorldToScreen(world_pos) : ScreenPoint{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec2 ScreenSize() noexcept {
    return detail::g_Api ? detail::g_Api->Render_ScreenSize() : Vec2{1920.0f, 1080.0f};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec2 TextSize(FontHandle font, float size, std::string_view text) noexcept {
    return detail::g_Api ? detail::g_Api->Render_TextSize(font, size, text) : Vec2{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Text(FontHandle font, float size, std::string_view text, Vec2 pos, Color col) noexcept {
    if (detail::g_Api && detail::g_Api->Render_Text) {
        detail::g_Api->Render_Text(font, size, text, pos, col);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void FilledRect(Vec2 start, Vec2 end, Color col, float rounding = 0.0f) noexcept {
    if (detail::g_Api && detail::g_Api->Render_FilledRect) {
        detail::g_Api->Render_FilledRect(start, end, col, rounding);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Circle(Vec2 center, float radius, Color col, float thickness = 1.0f) noexcept {
    if (detail::g_Api && detail::g_Api->Render_Circle2D) {
        detail::g_Api->Render_Circle2D(center, radius, col, thickness);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Circle3D(Vec3 center, float radius, Color col, float thickness = 1.5f) noexcept {
    if (detail::g_Api && detail::g_Api->Render_Circle3D) {
        detail::g_Api->Render_Circle3D(center, radius, col, thickness);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Circle3D(Vec3 center, Distance radius, Color col, float thickness = 1.5f) noexcept {
    Circle3D(center, radius.units, col, thickness);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Line3D(Vec3 p1, Vec3 p2, Color col, float thickness = 1.5f) noexcept {
    if (detail::g_Api && detail::g_Api->Render_Line3D) {
        detail::g_Api->Render_Line3D(p1, p2, col, thickness);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Line2D(Vec2 a, Vec2 b, Color col, float thickness = 1.5f) noexcept {
    if (detail::g_Api && detail::g_Api->Render_Line2D) {
        detail::g_Api->Render_Line2D(a, b, col, thickness);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void RectOutline(Vec2 min_pt, Vec2 max_pt, Color col, float thickness = 1.0f, float rounding = 0.0f) noexcept {
    if (detail::g_Api && detail::g_Api->Render_RectOutline) {
        detail::g_Api->Render_RectOutline(min_pt, max_pt, col, rounding, thickness);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void GradientRect(Vec2 min_pt, Vec2 max_pt, Color c_tl, Color c_tr, Color c_br, Color c_bl) noexcept {
    if (detail::g_Api && detail::g_Api->Render_GradientRect) {
        detail::g_Api->Render_GradientRect(min_pt, max_pt, c_tl, c_tr, c_br, c_bl);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Arc2D(
    Vec2 center,
    float radius,
    float start_deg,
    float sweep_deg,
    Color col,
    float thickness = 2.0f) noexcept {
    if (detail::g_Api && detail::g_Api->Render_Arc2D) {
        detail::g_Api->Render_Arc2D(center, radius, start_deg, sweep_deg, col, thickness);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Arc2D(
    Vec2 center,
    float radius,
    AngleDeg start_deg,
    AngleDeg sweep_deg,
    Color col,
    float thickness = 2.0f) noexcept {
    Arc2D(center, radius, start_deg.degrees, sweep_deg.degrees, col, thickness);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void ProgressRing(
    Vec2 center,
    float radius,
    float fraction_0_to_1,
    Color fg,
    Color bg = Color(0, 0, 0, 140),
    float thickness = 3.0f) noexcept {
    const float frac = fraction_0_to_1 < 0.0f ? 0.0f : (fraction_0_to_1 > 1.0f ? 1.0f : fraction_0_to_1);
    Arc2D(center, radius, -90.0f, 360.0f, bg, thickness);
    if (frac > 0.0f) {
        Arc2D(center, radius, -90.0f, frac * 360.0f, fg, thickness);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Polyline2D(
    std::span<const Vec2> pts,
    Color col,
    float thickness = 1.5f,
    bool closed = false) noexcept {
    if (!pts.empty() && detail::g_Api && detail::g_Api->Render_Polyline2D) {
        detail::g_Api->Render_Polyline2D(pts, col, thickness, closed);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Polyline3D(
    std::span<const WorldPos> pts,
    Color col,
    float thickness = 1.5f,
    bool closed = false) noexcept {
    if (pts.empty() || !detail::g_Api || !detail::g_Api->Render_Polyline3D) return;
    constexpr size_t kStackCap = 256;
    if (pts.size() <= kStackCap) {
        Vec3 buf[kStackCap]{};
        for (size_t i = 0; i < pts.size(); ++i) {
            buf[i] = Vec3{pts[i].x, pts[i].y, pts[i].z};
        }
        detail::g_Api->Render_Polyline3D({buf, pts.size()}, col, thickness, closed);
        return;
    }
    if (detail::g_Api->Arena_SaveWatermark && detail::g_Api->Arena_Alloc && detail::g_Api->Arena_RestoreWatermark) {
        const size_t mark = detail::g_Api->Arena_SaveWatermark();
        if (auto* arena_buf = static_cast<Vec3*>(detail::g_Api->Arena_Alloc(pts.size() * sizeof(Vec3), alignof(Vec3)))) {
            for (size_t i = 0; i < pts.size(); ++i) {
                arena_buf[i] = Vec3{pts[i].x, pts[i].y, pts[i].z};
            }
            detail::g_Api->Render_Polyline3D({arena_buf, pts.size()}, col, thickness, closed);
            detail::g_Api->Arena_RestoreWatermark(mark);
            return;
        }
        detail::g_Api->Arena_RestoreWatermark(mark);
    }
    Vec3 buf[kStackCap]{};
    for (size_t i = 0; i < kStackCap; ++i) {
        buf[i] = Vec3{pts[i].x, pts[i].y, pts[i].z};
    }
    detail::g_Api->Render_Polyline3D({buf, kStackCap}, col, thickness, closed);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void HeroIcon(HeroId id, Vec2 pos, Vec2 size, float alpha = 1.0f, float rounding = 4.0f) noexcept {
    if (detail::g_Api && detail::g_Api->Render_DrawIcon) {
        detail::g_Api->Render_DrawIcon(
            Enum::IconKind::Hero, static_cast<Hash32>(id), Rect{pos, pos + size}, rounding, alpha);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void AbilityIcon(AbilityId id, Vec2 pos, Vec2 size, float alpha = 1.0f, float rounding = 4.0f) noexcept {
    if (detail::g_Api && detail::g_Api->Render_DrawIcon) {
        detail::g_Api->Render_DrawIcon(
            Enum::IconKind::Ability, static_cast<Hash32>(id), Rect{pos, pos + size}, rounding, alpha);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Image(Enum::IconKind kind, Hash32 id, Vec2 pos, Vec2 size,
                  float alpha = 1.0f, float rounding = 4.0f) noexcept {
    if (detail::g_Api && detail::g_Api->Render_DrawIcon) {
        detail::g_Api->Render_DrawIcon(kind, id, Rect{pos, pos + size}, rounding, alpha);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Dim(Vec2 min_pt, Vec2 max_pt, Color col) noexcept {
    FilledRect(min_pt, max_pt, col);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Triangle(Vec2 a, Vec2 b, Vec2 c, Color col, float thickness = 1.5f) noexcept {
    Vec2 pts[3] = {a, b, c};
    Polyline2D({pts, 3}, col, thickness, true);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void ItemIcon(ItemId id, Vec2 pos, Vec2 size, float alpha = 1.0f, float rounding = 4.0f) noexcept {
    if (detail::g_Api && detail::g_Api->Render_DrawIcon) {
        detail::g_Api->Render_DrawIcon(
            Enum::IconKind::Item, static_cast<Hash32>(id), Rect{pos, pos + size}, rounding, alpha);
    }
}

} // namespace Render

namespace Draw {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Circle3D(Vec3 center, float radius, Color col, float thickness = 1.5f) noexcept {
    Render::Circle3D(center, radius, col, thickness);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Circle3D(Vec3 center, Distance radius, Color col, float thickness = 1.5f) noexcept {
    Render::Circle3D(center, radius.units, col, thickness);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Line3D(Vec3 p1, Vec3 p2, Color col, float thickness = 1.5f) noexcept {
    Render::Line3D(p1, p2, col, thickness);
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::optional<Vec2> WorldToScreen(Vec3 world_pos) noexcept {
    auto sp = Render::WorldToScreen(world_pos);
    if (!sp.visible) return std::nullopt;
    return sp.pos;
}
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Text(Vec2 pos, std::string_view text, Color col, float size = 14.0f) noexcept {
    Render::Text(0, size, text, pos, col);
}

} // namespace Draw

class CParticle {
    int32_t index_ = -1;

public:
    constexpr CParticle() noexcept = default;
    constexpr explicit CParticle(int32_t idx) noexcept : index_(idx) {}

    static CParticle Create(
        std::string_view vpcf,
        Enum::ParticleAttachment attach,
        CEntity owner = {}) noexcept {
        if (!detail::g_Api || !detail::g_Api->Particle_Create) return {};
        return CParticle(detail::g_Api->Particle_Create(vpcf, attach, owner.Id()));
    }

    // What: создать частицу по compile-time хешу пути (plan_v3 A-20: строк
    // в коде нет, имя — particles::k* из дампа, наблюдаемый факт игры).
    // Low-level: один верб Particle_CreateByHash, без копирования строк.
    // Cost: один верб, без аллокаций.
    // Thread: игровой поток.
    static CParticle CreateByHash(
        Hash32 path_hash,
        Enum::ParticleAttachment attach,
        CEntity owner = {}) noexcept {
        if (!detail::g_Api || !detail::g_Api->Particle_CreateByHash) return {};
        return CParticle(detail::g_Api->Particle_CreateByHash(path_hash, attach, owner.Id()));
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void SetControlPoint(int32_t cp, Vector val) noexcept {
        if (index_ > 0 && detail::g_Api && detail::g_Api->Particle_SetControlPoint) {
            detail::g_Api->Particle_SetControlPoint(index_, cp, val);
        }
    }

    void SetControlPointEnt(
        int32_t cp,
        CEntity ent,
        Enum::ParticleAttachment attach,
        Enum::AttachmentId attach_id = Enum::AttachmentId::Origin,
        Vector offset = {},
        bool lock_orient = false) noexcept {
        if (index_ > 0 && detail::g_Api && detail::g_Api->Particle_SetControlPointEnt) {
            detail::g_Api->Particle_SetControlPointEnt(
                index_, cp, ent.Id(), attach, static_cast<Hash32>(attach_id), offset, lock_orient);
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void SetShouldDraw(bool should_draw) noexcept {
        if (index_ > 0 && detail::g_Api && detail::g_Api->Particle_SetShouldDraw) {
            detail::g_Api->Particle_SetShouldDraw(index_, should_draw);
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr int32_t Index() const noexcept { return index_; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Destroy() noexcept {
        if (index_ > 0 && detail::g_Api && detail::g_Api->Particle_Destroy) {
            detail::g_Api->Particle_Destroy(index_);
        }
        index_ = -1;
    }

    constexpr explicit operator bool() const noexcept { return index_ > 0; }
};

namespace fx {

/** Strongly-typed wrapper for range-indicator ring particles, keeping particle asset paths out of plugins. */
class RangeRingParticle {
    CParticle raw_{};
    static constexpr int32_t kColorCP       = 1;
    static constexpr int32_t kRadiusAlphaCP = 2;
    static constexpr float   kFullAlpha     = 255.0f;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
public:
    void Create(CEntity owner, Distance radius, Color col) noexcept {
        raw_ = CParticle::CreateByHash(particles::kDragSelectedRing,
                                       Enum::ParticleAttachment::AbsOriginFollow, owner);
        SetRadius(radius);
        SetColor(col);
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void SetRadius(Distance radius) noexcept {
        raw_.SetControlPoint(kRadiusAlphaCP, Vector(radius.units, kFullAlpha, kFullAlpha));
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void SetColor(Color col) noexcept {
        raw_.SetControlPoint(kColorCP, Vector(col.r, col.g, col.b));
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Destroy() noexcept { raw_.Destroy(); }
    constexpr explicit operator bool() const noexcept { return static_cast<bool>(raw_); }
};

} // namespace fx

namespace SDK {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
inline bool Expose(const T* impl) noexcept {
    return detail::g_Api && detail::g_Api->Service_Register
               ? detail::g_Api->Service_Register(T::kServiceId, impl)
               : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
template <typename T>
inline const T* Use() noexcept {
    return detail::g_Api && detail::g_Api->Service_Query
               ? static_cast<const T*>(detail::g_Api->Service_Query(T::kServiceId))
               : nullptr;
}

} // namespace SDK

// SAM-178 (plan_v3 K-11): связь плагинов только по запросу. Сервис —
// типизированный интерфейс с версией: имя — Hash64Str (хэш при компиляции),
// версия — SemVer. Поставщик регистрирует через versioned-верб,
// потребитель открывает в OnLoad. Пропажа поставщика стирает запись
// (ядро публикует Topic::OnServiceLost); держатель Handle<T> пустеет —
// повторный Get вернёт Err вместо висячего указателя (образ COFF уже
// освобождён, кэшировать сырой const T* через OnLoad запрещено).
// Сигнал — Topic из EventBus; почтовый ящик — svc::Mailbox; общие данные —
// svc::Shared; точка расширения — svc::Extension. Транспорт всех четырёх —
// вербы сервисов, новых ABI-вербов нет.
namespace svc {

// What: причина, по которой Handle<T>::Get не вернул живой сервис.
// Low-level: чистое enum, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
enum class SvcFault : uint8_t { NoApi = 0, NoProvider = 1, VersionMismatch = 2 };

// What: самопустеющий захват versioned-сервиса; каждый Get переопрашивает
// ядро, поэтому выгрузка поставщика даёт Err, а не висячий указатель.
// Low-level: один верб Service_QueryVersioned на Get, без копирования.
// Cost: поиск в таблице сервисов под мьютексом, без аллокаций.
// Thread: уровень Init (OnLoad) и Game; не вызывать с Worker без снимка.
template <typename T>
class Handle {
// What: взять захват сервиса (пустой, пока Get не вернул Ok).
// Low-level: только zero-init, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
public:
    static Handle Open() noexcept { return Handle{}; }
// What: переопросить ядро и вернуть живой интерфейс или причину отказа.
// Low-level: один верб Service_QueryVersioned через общий detail-хелпер.
// Cost: поиск в таблице сервисов под мьютексом, без аллокаций.
// Thread: уровень Init (OnLoad) и Game; не вызывать с Worker без снимка.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — поиск в таблице сервисов под мьютексом, без аллокаций.
// Source: —
// Since: —
    fn::Result<const T*, SvcFault> Get() const noexcept {
        SemVer actual{};
        const void* raw = detail::ServiceQueryVersionedRaw(
            T::kServiceId, T::kMinVersion, &actual);
        if (!raw) {
            // NoProvider vs VersionMismatch — по наличию unversioned-записи,
            // а не по actual: хост заполняет out_actual только для найденной
            // записи, и живой провайдер 0.0.0 иначе выглядел бы отсутствующим.
            // Запись без versioned-пары (чистый Service_Register) для
            // versioned-запроса — тоже VersionMismatch.
            if (!detail::g_Api || !detail::g_Api->Service_QueryVersioned)
                return fn::Result<const T*, SvcFault>::Err(SvcFault::NoApi);
            const bool provider_present =
                detail::ServiceQueryRaw(T::kServiceId) != nullptr;
            return fn::Result<const T*, SvcFault>::Err(
                provider_present ? SvcFault::VersionMismatch
                                 : SvcFault::NoProvider);
        }
        return fn::Result<const T*, SvcFault>::Ok(
            static_cast<const T*>(raw));
    }
// What: проверить наличие живого провайдера без открытия.
// Low-level: сводится к Get().IsOk(), один верб Service_QueryVersioned.
// Cost: как один QueryVersioned; без аллокаций.
// Thread: уровень Init (OnLoad) и Game; не вызывать с Worker без снимка.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — как один QueryVersioned; без аллокаций.
// Source: —
// Since: —
    bool Has() const noexcept { return Get().IsOk(); }

private:
    constexpr Handle() noexcept = default;
};

// What: открыть обязательный сервис; null — провайдера нет или версия
// старше kMinVersion. Обязательность проверяет не Get, а загрузчик:
// жёсткая запись в DotaPluginDeps ставит провайдера раньше в порядок
// загрузки (и отказывает батч при цикле), так что в OnLoad Get уже видит
// соседа. Сам Get — только запрос, загрузку не фейлит.
// Сырой указатель НЕ кэшировать через OnLoad: для удержания есть Handle.
// Low-level: один верб Service_QueryVersioned, без копирования.
// Cost: поиск в таблице сервисов под мьютексом, без аллокаций.
// Thread: уровень Init (OnLoad) и Game; не вызывать с Worker без снимка.
template <typename T>
struct Need {
// What: открыть обязательный сервис; null — провайдера нет или версия старее.
// Low-level: один верб Service_QueryVersioned, без копирования.
// Cost: поиск в таблице сервисов под мьютексом, без аллокаций.
// Thread: уровень Init (OnLoad) и Game; не вызывать с Worker без снимка.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — поиск в таблице сервисов под мьютексом, без аллокаций.
// Source: —
// Since: —
    static const T* Get() noexcept {
        SemVer actual{};
        return static_cast<const T*>(detail::ServiceQueryVersionedRaw(
            T::kServiceId, T::kMinVersion, &actual));
    }
// What: взять самопустеющий захват обязательного сервиса.
// Low-level: только zero-init, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
    static Handle<T> Open() noexcept { return Handle<T>::Open(); }
};

// What: открыть необязательный сервис; null — норма (провайдера нет).
// От Need отличается только контрактом: Want не требует записи в
// DotaPluginDeps (отсутствие провайдера — штатный путь), поэтому Get здесь
// намеренно тот же запрос, что у Need — ветвление по обязательности живёт
// в манифесте/загрузчике, а не в точке вызова.
// Low-level: один верб Service_QueryVersioned, без копирования.
// Cost: поиск в таблице сервисов под мьютексом, без аллокаций.
// Thread: любой уровень, где доступен API-таблица.
template <typename T>
struct Want {
// What: открывает необязательный сервис; null — норма (провайдера нет).
// Сырой указатель НЕ кэшировать: для удержания есть Handle.
// Low-level: делегирует Need<T>::Get, один верб Service_QueryVersioned.
// Cost: поиск в таблице сервисов под мьютексом, без аллокаций.
// Thread: любой уровень, где доступна API-таблица.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Costly — поиск в таблице сервисов под мьютексом, без аллокаций.
// Source: —
// Since: —
    static const T* Get() noexcept {
        return Need<T>::Get();
    }
// What: взять самопустеющий захват необязательного сервиса.
// Low-level: только zero-init, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
    static Handle<T> Open() noexcept { return Handle<T>::Open(); }
// What: проверяет наличие провайдера сервиса без открытия.
// Low-level: сводится к Open().Has(), один верб Service_QueryVersioned.
// Cost: как один QueryVersioned; без аллокаций.
// Thread: любой уровень, где доступна API-таблица.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — как один QueryVersioned; без аллокаций.
// Source: —
// Since: —
    static bool Has() noexcept { return Open().Has(); }
};

// What: очередь сообщений K-11 (почтовый ящик) на стороне поставщика:
// фиксированный массив, без аллокаций; читатели — через сервис-эндпоинт.
// Потеря поставщика роняет Handle эндпоинта, очередь умирает с модулем.
// Low-level: чистый value-тип поверх массива, без вербов хоста.
// Cost: O(1) на операцию, без аллокаций и блокировок (порядок задаёт
// вызывающий: обычно только игровой поток, как прямой вызов сервиса).
// Thread: один поток; межпоточный порядок — ответственностью поставщика.
template <typename T, size_t N>
struct MailboxReceive; // GameTick-сендер приёма; определён в dota/bricks.hpp
template <typename T, size_t N>
class Mailbox {
    static_assert(N > 0, "svc::Mailbox capacity must be > 0");
// What: положить сообщение; false — очередь полна (сообщение отброшено).
// Low-level: копия в слот под счётчиком, без вербов хоста.
// Cost: O(1), одна копия T, без аллокаций.
// Thread: см. класс: порядок — ответственностью поставщика.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), одна копия T, без аллокаций.
// Source: —
// Since: —
public:
    bool TryPush(const T& msg) noexcept(std::is_nothrow_copy_assignable_v<T>) {
        if (count_ >= N)
            return false;
        buf_[(head_ + count_) % N] = msg;
        ++count_;
        return true;
    }
// What: забрать старейшее сообщение; false — очередь пуста.
// Low-level: копия из слота под счётчиком, без вербов хоста.
// Cost: O(1), одна копия T, без аллокаций.
// Thread: см. класс: порядок — ответственностью поставщика.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), одна копия T, без аллокаций.
// Source: —
// Since: —
    bool TryPop(T& out) noexcept(std::is_nothrow_copy_assignable_v<T>) {
        if (count_ == 0)
            return false;
        out = buf_[head_];
        head_ = (head_ + 1) % N;
        --count_;
        return true;
    }
// What: число непрочитанных сообщений.
// Low-level: чтение счётчика, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: см. класс: порядок — ответственностью поставщика.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
    size_t Size() const noexcept { return count_; }
// What: сбросить очередь без чтения.
// Low-level: только счётчики, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: см. класс: порядок — ответственностью поставщика.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
    void Clear() noexcept { head_ = 0; count_ = 0; }
// What: ожидание сообщения (`co_await mailbox.Receive()` из dota::Task:
// Option<T> — значение при доставке, пусто при капе тик-бюджета).
// Ящик обязан пережить ожидание (borrow). Сендер определён в
// dota/bricks.hpp (там же GameTick-диспетч).
// Low-level: объявление; тело строит сендер, без вербов.
// Cost: ноль до постановки; диспетч на тик пока пусто.
// Thread: owning thread ящика; постановка — игровой тик внутри Task.
// Unit: —
// Thread level: Game
// Phase: owning thread ящика; постановка — игровой тик внутри Task.
// Price: ноль до постановки; диспетч на тик пока пусто.
// Source: —
// Since: —
    MailboxReceive<T, N> Receive(uint32_t timeout_ticks = 150) noexcept;

private:
    T buf_[N]{};
    size_t head_ = 0;
    size_t count_ = 0;
};

// What: общие данные K-11 на стороне поставщика: писатель публикует версии,
// читатели забирают неизменяемый снимок; копия читателя переживает выгрузку
// писателя (память читателя, не ядра).
// Low-level: копия + поколение под fn::SpinLock (атомарный флаг, без вербов
// в быстром пути; COFF-safe), без вербов хоста.
// Cost: одна копия T на Publish/Snapshot, без аллокаций.
// Thread: один писатель (игровой поток); читателей много, с любых потоков
// (игрок и воркеры): рваных чтений нет, каждое наблюдение — целое поколение.
template <typename T>
class Shared {
// What: опубликовать новую версию снимка.
// Low-level: копия в ячейку + инкремент поколения под спинлоком.
// Cost: одна копия T, без аллокаций.
// Thread: единственный писатель (игровой поток).
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — одна копия T, без аллокаций.
// Source: —
// Since: —
public:
    void Publish(const T& v) noexcept(std::is_nothrow_copy_assignable_v<T>) {
        mu_.lock();
        fn::Defer unlock([this]() noexcept { mu_.unlock(); });
        snapshot_ = v;
        ++gen_;
    }
// What: забрать снимок, если поколение новее seen; seen обновляется.
// Low-level: сравнение поколений + копия под спинлоком.
// Cost: ноль копий без изменений, одна копия T на новую версию.
// Thread: любой поток; конкурентный Publish даёт целое (старое или новое)
// поколение, но никогда рваную середину записи.
// Unit: —
// Thread level: Any
// Phase: —
// Price: ноль копий без изменений, одна копия T на новую версию.
// Source: —
// Since: —
    bool Snapshot(T& out, uint64_t& seen) const
        noexcept(std::is_nothrow_copy_assignable_v<T>) {
        mu_.lock();
        fn::Defer unlock([this]() noexcept { mu_.unlock(); });
        if (seen == gen_)
            return false;
        out = snapshot_;
        seen = gen_;
        return true;
    }
// What: текущее поколение (для диагностики журнала).
// Low-level: чтение счётчика под спинлоком, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
    uint64_t Generation() const noexcept {
        mu_.lock();
        fn::Defer unlock([this]() noexcept { mu_.unlock(); });
        return gen_;
    }

private:
    mutable fn::SpinLock mu_{};
    T snapshot_{};
    uint64_t gen_ = 0;
};

// What: точка расширения K-11 («плагины для плагинов»): реестр реализаций
// чужого контракта; фиксированный массив, без аллокаций.
// Low-level: линейный поиск по массиву id->fn, без вербов хоста.
// Cost: O(N) на Find, без аллокаций.
// Thread: регистрация — на Init, чтение — на Game (порядок — поставщика).
template <typename Fn, size_t N>
class Extension {
    static_assert(N > 0, "svc::Extension capacity must be > 0");
// What: добавить реализацию под id; false — нет места или fn null.
// Low-level: запись в первый свободный слот, без вербов хоста.
// Cost: O(1), без аллокаций.
// Thread: уровень Init (регистрация до первого чтения).
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(1), без аллокаций.
// Source: —
// Since: —
public:
    bool Add(Hash64 id, Fn* fn) noexcept {
        if (fn == nullptr || count_ >= N)
            return false;
        entries_[count_] = Entry{id, fn};
        ++count_;
        return true;
    }
// What: найти реализацию под id; null — не зарегистрирована.
// Low-level: линейный поиск, без вербов хоста.
// Cost: O(N), без аллокаций.
// Thread: любой уровень после Init.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(N), без аллокаций.
// Source: —
// Since: —
    Fn* Find(Hash64 id) const noexcept {
        for (size_t i = 0; i < count_; ++i)
            if (entries_[i].id == id)
                return entries_[i].fn;
        return nullptr;
    }
// What: число зарегистрированных реализаций.
// Low-level: чтение счётчика, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой уровень после Init.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
    size_t Size() const noexcept { return count_; }

private:
    struct Entry {
        Hash64 id = 0;
        Fn* fn = nullptr;
    };
    Entry entries_[N]{};
    size_t count_ = 0;
};

// SAM-208 (plan_v3 A-18): типизированный контракт данных между плагинами.
// Один писатель публикует значение, читатели забирают согласованную версию.
// Транспорт — versioned-сервис на ячейку Shared<T> писателя (новых ABI-вербов
// нет); согласованность версий даёт поколение Shared: читатель на воркере
// видит закреплённый снимок, копия переживает выгрузку писателя.
// Контракт описывается типажом с kContractId (Hash64Str при компиляции:
// опечатка в имени — другой id, линкуется тот же провайдер — нет) и
// kMinVersion (несовместимая версия — null вместо данных, как у Need).
// Изменения схемы — по правилам fn::ser: новые поля в конец, старые не
// удаляются в пределах мажорной версии (см. план v3 A-18).
// Thread: публикация — игровой поток (единственный писатель); чтение
// снимка — любой поток (Shared сериализован спинлоком, см. класс).
template <typename T>
struct Contract {
    // What: открыть ячейку контракта (null — нет провайдера или версия старше).
    // Low-level: один верб Service_QueryVersioned, без копирования.
    // Cost: поиск в таблице сервисов под мьютексом, без аллокаций.
    // Thread: Init (OnLoad), Game и Worker (верб под мьютексом хоста;
    // указатель валиден, пока провайдер загружен — выгрузка только на Game).
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Costly — поиск в таблице сервисов под мьютексом, без аллокаций.
    // Source: —
    // Since: —
    static const Shared<T>* Open() noexcept {
        SemVer actual{};
        return static_cast<const Shared<T>*>(detail::ServiceQueryVersionedRaw(
            T::kContractId, T::kMinVersion, &actual));
    }
    // What: опубликовать ячейку контракта под версией (вызывает писатель в OnLoad).
    // Low-level: один верб Service_RegisterVersioned, без копирования значения.
    // Cost: как регистрация сервиса, без аллокаций значения.
    // Thread: уровень Init (OnLoad).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — как регистрация сервиса, без аллокаций значения.
    // Source: —
    // Since: —
    static bool Expose(Shared<T>* cell, SemVer version) noexcept {
        return detail::g_Api && detail::g_Api->Service_RegisterVersioned
                   ? detail::g_Api->Service_RegisterVersioned(T::kContractId, version, cell)
                   : false;
    }
};

// SAM-208 (plan_v3 A-18): писатель контракта (один на контракт).
// Держит ячейку Shared<T>: Write публикует новую версию поколения.
template <typename T>
struct Publish {
    // What: ячейка контракта (передать в Contract<T>::Expose в OnLoad).
    // Low-level: чистый value-тип, без вербов хоста.
    // Cost: sizeof(Shared<T>), без аллокаций.
    // Thread: см. Contract.
    Shared<T> cell{};
    // What: опубликовать новую версию значения (инкремент поколения).
    // Low-level: копия в ячейку, без вербов хоста.
    // Cost: одна копия T, без аллокаций.
    // Thread: игровой поток.
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: Cheap — одна копия T, без аллокаций.
    // Source: —
    // Since: —
    void Write(const T& v) noexcept(std::is_nothrow_copy_assignable_v<T>) {
        cell.Publish(v);
    }
    // What: текущее поколение (для диагностики журнала).
    // Low-level: чтение счётчика, без вербов хоста.
    // Cost: нет аллокаций, нет блокировок.
    // Thread: см. Contract.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: Cheap — нет аллокаций, нет блокировок.
    // Source: —
    // Since: —
    uint64_t Generation() const noexcept { return cell.Generation(); }
};

// SAM-208 (plan_v3 A-18): читатель контракта (читателей много).
// Держит seen-поколение: Read копирует только новую версию (COW-снимок).
template <typename T>
struct Subscribe {
    // What: забрать снимок, если поколение новее seen (seen обновляется).
    // Low-level: Contract<T>::Open + Shared::Snapshot, одна копия новой версии.
    // Cost: ноль копий без изменений, одна копия T на новую версию.
    // Thread: любой поток (конкурентный Publish безопасен, см. Shared).
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: ноль копий без изменений, одна копия T на новую версию.
    // Source: —
    // Since: —
    bool Read(T& out) noexcept(std::is_nothrow_copy_assignable_v<T>) {
        const Shared<T>* cell = Contract<T>::Open();
        if (!cell) return false;
        return cell->Snapshot(out, seen_);
    }
    // What: последнее виденное поколение (для диагностики журнала).
    // Low-level: чтение счётчика, без вербов хоста.
    // Cost: нет аллокаций, нет блокировок.
    // Thread: см. Read.
    // Unit: —
    // Thread level: Any
    // Phase: см. Read.
    // Price: Cheap — нет аллокаций, нет блокировок.
    // Source: —
    // Since: —
    uint64_t Seen() const noexcept { return seen_; }

private:
    uint64_t seen_ = 0;
};

// SAM-208 (plan_v3 M-14): метрики вызовов сервисов. Инкремент — внутри
// GuardedCall (ручной — только для кастомных обёрток вокруг тех же полей).
// calls — входов в GuardedCall; ok/fails — исходы попыток; retries —
// выполненные задержки backoff; breaks — отклонения разомкнутым breaker.
// Чистый value-тип, без вербов.
struct SvcMetrics {
    uint64_t calls = 0;
    uint64_t ok = 0;
    uint64_t retries = 0;
    uint64_t fails = 0;
    uint64_t breaks = 0;
};

// SAM-208 (plan_v3 M-14): circuit breaker вокруг вызовов сервисов.
// Закрыт — вызовы идут; после fail_threshold подряд идущих сбоев — разомкнут
// на cooldown секунд игрового времени (вызовы отклоняются без обращения
// к провайдеру); по истечении cooldown — полуоткрыт: ровно одна проба
// (повторный Allow, пока проба летит, отклоняется). Успех пробы закрывает,
// провал — снова размыкает на полный cooldown. Состояние видно через
// IsOpen()/IsProbing() для инспектора. Чистый value-тип, без вербов.
class CircuitBreaker {
public:
    // What: создать breaker (порог подряд идущих сбоев + cooldown в секундах).
    // Low-level: только инициализация полей, без вербов хоста.
    // Cost: нет аллокаций, нет блокировок.
    // Thread: любой (порядок — ответственностью вызывающего).
    constexpr explicit CircuitBreaker(uint32_t fail_threshold = 3, float cooldown_sec = 5.0f) noexcept
        : threshold_(fail_threshold), cooldown_(cooldown_sec) {}
    // What: можно ли вызывать (false — разомкнут, отклонить и учесть в breaks).
    // Low-level: сравнение игрового времени с моментом размыкания.
    // Cost: ноль.
    // Thread: см. класс.
    bool Allow(float now_game_time) noexcept {
        if (!open_) return true;
        if (now_game_time < opened_at_) {
            // Время пошло назад (рестарт матча, счётчик сброшен): залипать
            // открытым на весь следующий матч нельзя — сброс и пропуск.
            Reset();
            return true;
        }
        if (now_game_time - opened_at_ < cooldown_) return false;
        if (probing_) return false; // проба уже летит: одна, не все
        probing_ = true;
        return true;
    }
    // What: зафиксировать успех (закрытие; сброс счётчика подряд идущих сбоев).
    // Low-level: обнуление счётчика и флагов, без вербов хоста.
    // Cost: ноль.
    // Thread: см. класс.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: ноль.
    // Source: —
    // Since: —
    void ReportOk() noexcept {
        consecutive_ = 0;
        open_ = false;
        probing_ = false;
    }
    // What: зафиксировать сбой (размыкание по достижении порога; упавшая
    // проба размыкает сразу на полный cooldown).
    // Low-level: инкремент счётчика, без вербов хоста.
    // Cost: ноль.
    // Thread: см. класс.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: ноль.
    // Source: —
    // Since: —
    void ReportFail(float now_game_time) noexcept {
        if (probing_) {
            probing_ = false;
            opened_at_ = now_game_time;
            return;
        }
        if (++consecutive_ >= threshold_) {
            open_ = true;
            opened_at_ = now_game_time;
        }
    }
    // What: разомкнут ли сейчас (для инспектора и метрик).
    // Low-level: чтение флага, без вербов хоста.
    // Cost: ноль.
    // Thread: см. класс.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: ноль.
    // Source: —
    // Since: —
    bool IsOpen() const noexcept { return open_; }
    // What: летит ли единственная полуоткрытая проба (для инспектора).
    // Low-level: чтение флага, без вербов хоста.
    // Cost: ноль.
    // Thread: см. класс.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: ноль.
    // Source: —
    // Since: —
    bool IsProbing() const noexcept { return probing_; }
    // What: сбросить в закрытое (звать при старте матча / выгрузке).
    // Low-level: обнуление полей, без вербов хоста.
    // Cost: ноль.
    // Thread: см. класс.
    // Unit: —
    // Thread level: Any
    // Phase: —
    // Price: ноль.
    // Source: —
    // Since: —
    void Reset() noexcept {
        open_ = false;
        probing_ = false;
        consecutive_ = 0;
        opened_at_ = 0.0f;
    }
    // What: начало матча — то же, что Reset (игровое время сброшено в 0).
    // Low-level: см. Reset.
    // Cost: ноль.
    // Thread: игровой поток (старт матча).
    // Unit: —
    // Thread level: Game
    // Phase: —
    // Price: ноль.
    // Source: —
    // Since: —
    void BeginMatch() noexcept { Reset(); }

private:
    uint32_t threshold_ = 3;
    float cooldown_ = 5.0f;
    uint32_t consecutive_ = 0;
    bool open_ = false;
    bool probing_ = false;
    float opened_at_ = 0.0f;
};

// SAM-208 (plan_v3 M-14): политика повторов вызова сервиса.
// max_attempts — всего попыток (>= 1); задержка перед n-й повторной
// попыткой: base_sec * factor^(n-1); timeout_sec — бюджет на суммарные
// задержки (0 = без лимита). Чистый value-тип, без вербов.
struct RetryBackoff {
    uint8_t max_attempts = 3;
    float base_sec = 0.05f;
    float factor = 2.0f;
    float timeout_sec = 0.0f;
};

// SAM-208 (plan_v3 M-14): мидлварь M-14 в одной функции — breaker + метрики
// + retry с backoff + бюджет времени.
// What: выполнить синхронный вызов сервиса (attempt возвращает bool):
// отказ breaker без вызова, иначе попытки с backoff-задержками (sleep)
// в пределах бюджета timeout_sec. Вся учётность внутри: вызывающий метрики
// руками не трогает. Возврат: true — попытка успешна (ReportOk).
// Low-level: Allow/Report* breaker, счётчики, вызовы attempt/sleep; вербы —
// только внутри attempt (запрос сервиса), своих нет.
// Cost: ноль попыток при разомкнутом breaker; иначе <= max_attempts попыток
// и <= max_attempts - 1 задержек, без аллокаций.
// Thread: вызывающий поток (попытки синхронны; на игровом потоке sleep
// обязан быть неблокирующим — отложка, иначе срыв бюджета кадра).
// Unit: —
// Thread level: Game
// Phase: —
// Price: Cheap — ноль попыток при разомкнутом breaker; иначе <= max_attempts попыток и <= max_attempts - 1 задержек, без аллокаций.
// Source: —
// Since: —
template <typename AttemptFn, typename SleepFn>
bool GuardedCall(SvcMetrics& m, CircuitBreaker& br, float now_game_time,
                 AttemptFn&& attempt, const RetryBackoff& cfg,
                 SleepFn&& sleep) noexcept(noexcept(static_cast<bool>(attempt())) &&
                                           noexcept(sleep(0.0f))) {
    ++m.calls;
    if (!br.Allow(now_game_time)) {
        ++m.breaks;
        return false;
    }
    const uint8_t max_tries = cfg.max_attempts < 1u ? 1u : cfg.max_attempts;
    const float factor = cfg.factor > 0.0f ? cfg.factor : 1.0f;
    const float base = cfg.base_sec > 0.0f ? cfg.base_sec : 0.0f;
    float delay = base;
    float spent = 0.0f;
    for (uint8_t i = 0;; ++i) {
        if (static_cast<bool>(attempt())) {
            ++m.ok;
            br.ReportOk();
            return true;
        }
        ++m.fails;
        if (i + 1u >= max_tries) break;
        if (cfg.timeout_sec > 0.0f && spent + delay > cfg.timeout_sec) break;
        ++m.retries;
        spent += delay;
        sleep(delay);
        delay *= factor;
    }
    br.ReportFail(now_game_time);
    return false;
}

} // namespace svc

namespace Runtime {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetHumanizerMode(HumanizerMode mode) noexcept {
    if (detail::g_Api && detail::g_Api->Order_SetHumanizerMode) {
        detail::g_Api->Order_SetHumanizerMode(mode);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline uint64_t Subscribe(TopicId topic, EventCallback cb, void* ctx, int32_t priority = 500) noexcept {
    return detail::g_Api && detail::g_Api->Hook_Subscribe
               ? detail::g_Api->Hook_Subscribe(topic, cb, ctx, priority)
               : 0ULL;
}

} // namespace Runtime

// ==================== DOMAIN SERVICES FOR DATA-DRIVEN / TINKER SCRIPTS ====================

struct IOrderService {
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr Hash64 ID = Hash64Str("IOrderService_v1");

    void (*CastNoTarget)(Handle issuer, Handle action, int32_t priority) = nullptr;
    void (*CastTarget)(Handle issuer, Handle action, Handle target, int32_t priority) = nullptr;
    void (*CastPosition)(Handle issuer, Handle action, Vec3 pos, int32_t priority) = nullptr;
    void (*Attack)(Handle issuer, Handle target, int32_t priority) = nullptr;
    void (*MoveTo)(Handle issuer, Vec3 pos, int32_t priority) = nullptr;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void SubmitNoTarget(CEntity issuer, Handle action, Enum::OrderPriority priority) const noexcept {
        if (CastNoTarget) CastNoTarget(issuer.Id(), action, static_cast<int32_t>(priority));
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void SubmitTarget(CEntity issuer, Handle action, Handle target, Enum::OrderPriority priority) const noexcept {
        if (CastTarget) CastTarget(issuer.Id(), action, target, static_cast<int32_t>(priority));
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void SubmitPosition(CEntity issuer, Handle action, Vec3 pos, Enum::OrderPriority priority) const noexcept {
        if (CastPosition) CastPosition(issuer.Id(), action, pos, static_cast<int32_t>(priority));
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void SubmitAttack(CEntity issuer, Handle target, Enum::OrderPriority priority) const noexcept {
        if (Attack) Attack(issuer.Id(), target, static_cast<int32_t>(priority));
    }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void SubmitMoveTo(CEntity issuer, Vec3 pos, Enum::OrderPriority priority) const noexcept {
        if (MoveTo) MoveTo(issuer.Id(), pos, static_cast<int32_t>(priority));
    }
};

namespace TinkerTuning {
    inline constexpr float kMarchLen            = 1800.0f;
    inline constexpr float kMarchHalfWidth      = 900.0f;
    inline constexpr float kMarchCastRange      = 300.0f;
    inline constexpr float kArriveDist          = 120.0f;
    inline constexpr float kPairRadius          = 1800.0f;
    inline constexpr float kBoxAlong            = 50.0f;
    inline constexpr float kBoxPerp             = 300.0f;
    inline constexpr float kEngageCoverDist     = 450.0f;
    inline constexpr float kMultiWOffset        = 50.0f;

    inline constexpr float kKeenChannel         = 2.93f;
    inline constexpr float kRearmChannel[3]     = {2.69f, 1.93f, 1.20f};
    inline constexpr float kChannelPad          = 0.20f;
    inline constexpr float kKeenTravelMin       = 1600.0f;
    inline constexpr float kKeenGainMin         = 800.0f;
    inline constexpr float kBlinkRange          = 1200.0f;
    inline constexpr float kBlinkClamp          = 960.0f;
    inline constexpr float kBlinkTravelMin      = 400.0f;

    inline constexpr float kTowerAttackRange    = ::dota::map::kTowerAttackRange;
    inline constexpr float kTowerSafeMargin     = 100.0f;
    inline constexpr float kWalkDepthMax        = 1100.0f;
    inline constexpr float kT1DownLeash         = 3000.0f;

    inline constexpr float kAnticipRangedReach  = 810.0f;
    inline constexpr float kWaveEngageRange     = 950.0f;
    inline constexpr float kMarchReach          = 1150.0f;
    inline constexpr float kWCastReach          = 700.0f;
    inline constexpr float kWLeadS              = 4.75f;
    inline constexpr float kWLeadFogS           = 3.50f;
    inline constexpr float kWLeadCap            = 1900.0f;
    inline constexpr float kWPreStandR          = 600.0f;
    inline constexpr float kWPreLeadR           = 1100.0f;
    inline constexpr float kWXArmA              = 45.0f;
    inline constexpr float kWXArmB              = -45.0f;

    inline constexpr float kRiskHard            = 0.34f;
    inline constexpr float kShoveSafeRisk       = 0.35f;
    inline constexpr float kFarmSafeRisk        = 0.42f;
    inline constexpr float kRefillFrac          = 0.70f;
    inline constexpr float kPanicHp             = 0.40f;
    inline constexpr float kPanicArmS           = 0.25f;
    inline constexpr float kWavePeriod          = 30.0f;
    inline constexpr float kWavePhase           = 21.0f;
} // namespace TinkerTuning

enum class FSMState : uint8_t { Decide = 0, Move, Engage, Return };
enum class TargetKind : uint8_t { None = 0, Camp, Wave, Stack, Refill };
enum class LaneId : uint8_t { Mid = 0, Top = 1, Bot = 2, Jungle = 3 };

struct StandSpot {
    Vec3    stand{};
    Vec3    aim{};
    bool    paired       = false;
    Vec3    partner_center{};
    uint8_t partner_type = 0;
    bool    is_clip_pair = false;
};

struct FarmSpot {
    TargetKind kind         = TargetKind::None;
    LaneId     lane         = LaneId::Mid;
    uint32_t   camp_key     = 0;
    uint8_t    camp_type    = 0;
    Vec3       center{};
    Vec3       ref_point{};
    StandSpot  stand_spot{};
    float      gold         = 0.0f;
    float      ehp          = 0.0f;
    uint8_t    shove_casts  = 2;
    GameTime   wave_eta     = 0.0f;
    GameTime   meet_eta     = 0.0f;
    GameTime   aggro_at     = 0.0f;
    GameTime   flee_until   = 0.0f;
    bool       shove        = false;
    bool       stepped_out  = false;
    bool       walk_in      = false;
    bool       arrived      = false;
    bool       reanchored   = false;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr Enum::CampTier Tier() const noexcept { return static_cast<Enum::CampTier>(camp_type); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr Enum::CampTier PartnerTier() const noexcept { return static_cast<Enum::CampTier>(stand_spot.partner_type); }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool HasAncient() const noexcept {
        return Tier() == Enum::CampTier::Ancient ||
               (stand_spot.paired && PartnerTier() == Enum::CampTier::Ancient);
    }
};

struct ITinkerBrainService {
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static constexpr Hash64 ID = Hash64Str("ITinkerBrainService_v1");

    float (*EnemyRiskAt)(Vec3 pt, float commit_widen) = nullptr;
    float (*EnemyTowerRisk)(Vec3 pt) = nullptr;
    bool  (*TowerSafe)(Vec3 pt) = nullptr;
    bool  (*LaneUnsafe)(Vec3 pt, bool allow_bail, float commit_widen) = nullptr;
    bool  (*ChannelThreatNear)(Vec3 pt, Vec3* out_threat_pos) = nullptr;

    bool  (*FindBestKeenLanding)(Vec3 stand, bool include_creeps, Vec3* out_landing, float* out_residual) = nullptr;
    bool  (*FindTreeHideSpot)(Vec3 hero_pos, float blink_max, Vec3* out_spot) = nullptr;
    Vec3  (*SnapWalkable)(Vec3 desired, Vec3 toward) = nullptr;
    Vec3  (*FriendlyFountainPos)() = nullptr;
    Vec3  (*ProtectedWaitSpot)(Vec3 stand) = nullptr;

    bool  (*EvaluateScheduleAndRoute)(
        float effective_mana,
        float march_dmg,
        float rearm_channel_s,
        bool  allow_lane,
        bool  allow_side_lanes,
        bool  allow_jungle,
        bool  allow_stack,
        FarmSpot* out_best_spot,
        FSMState* out_next_state,
        GameTime* out_shove_leave_by) = nullptr;

    bool   (*UpdateLiveWaveSpot)(FarmSpot& io_spot, int32_t* out_live_creeps, bool* out_nocover) = nullptr;
    float  (*ReadLiveCampEhp)(const FarmSpot& spot, bool* out_occupied, bool* out_visible) = nullptr;
    Handle (*FindAncientLaserTarget)(const FarmSpot& spot, float laser_pure_dmg) = nullptr;
    Handle (*FindCampAggroTarget)(const FarmSpot& spot) = nullptr;
    bool   (*DispatchSaveOnModifier)(Handle target_npc, Handle modifier, Handle caster) = nullptr;
};

// Канонический дом Render-дополнений и Particle (SAM-63 §4.3): перенесено из
// umbrella_parity.hpp. Render-экстры поверх Render_* верб, Particle — тонкий
// фасад поверх CParticle; нового ABI нет.

namespace Render {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void RoundedProgressRect(Vec2 start, Vec2 end, Color col, float pct,
                                float rounding = 4.0f,
                                float thickness = 2.0f) noexcept {
  if (detail::g_Api && detail::g_Api->Render_RoundedProgressRect) {
    detail::g_Api->Render_RoundedProgressRect(start, end, col, pct, rounding,
                                              thickness);
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void ShadowRect(Vec2 start, Vec2 end, Color col, float thickness = 8.0f,
                       float rounding = 4.0f) noexcept {
  if (detail::g_Api && detail::g_Api->Render_ShadowRect) {
    detail::g_Api->Render_ShadowRect(start, end, col, thickness, rounding);
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void ShadowCircle(Vec2 center, float radius, Color col,
                         float thickness = 8.0f) noexcept {
  if (detail::g_Api && detail::g_Api->Render_ShadowCircle) {
    detail::g_Api->Render_ShadowCircle(center, radius, col, thickness);
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void PushClip(Vec2 start, Vec2 end, bool intersect = true) noexcept {
  if (detail::g_Api && detail::g_Api->Render_PushClip) {
    detail::g_Api->Render_PushClip(start, end, intersect);
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void PopClip() noexcept {
  if (detail::g_Api && detail::g_Api->Render_PopClip) {
    detail::g_Api->Render_PopClip();
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetGlobalAlpha(float alpha) noexcept {
  if (detail::g_Api && detail::g_Api->Render_SetGlobalAlpha) {
    detail::g_Api->Render_SetGlobalAlpha(alpha);
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void ResetGlobalAlpha() noexcept {
  if (detail::g_Api && detail::g_Api->Render_ResetGlobalAlpha) {
    detail::g_Api->Render_ResetGlobalAlpha();
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void CenteredNotification(std::string_view text,
                                 float duration_sec = 2.5f) noexcept {
  if (detail::g_Api && detail::g_Api->Render_CenteredNotification) {
    detail::g_Api->Render_CenteredNotification(text, duration_sec);
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void CenteredNotification(std::string_view text, Duration dur) noexcept {
  CenteredNotification(text, dur.seconds);
}

class ClipGuard {
  bool active_ = false;

public:
  explicit ClipGuard(Vec2 start, Vec2 end, bool intersect = true) noexcept
      : active_(true) {
    PushClip(start, end, intersect);
  }
  ClipGuard(const ClipGuard &) = delete;
  ClipGuard &operator=(const ClipGuard &) = delete;
  ClipGuard(ClipGuard &&other) noexcept : active_(other.active_) {
    other.active_ = false;
  }
  ~ClipGuard() noexcept {
    if (active_)
      PopClip();
  }
};

class AlphaGuard {
  bool active_ = false;

public:
  explicit AlphaGuard(float alpha) noexcept : active_(true) {
    SetGlobalAlpha(alpha);
  }
  AlphaGuard(const AlphaGuard &) = delete;
  AlphaGuard &operator=(const AlphaGuard &) = delete;
  AlphaGuard(AlphaGuard &&other) noexcept : active_(other.active_) {
    other.active_ = false;
  }
  ~AlphaGuard() noexcept {
    if (active_)
      ResetGlobalAlpha();
  }
};

} // namespace Render

using RenderClipGuard = Render::ClipGuard;
using RenderAlphaGuard = Render::AlphaGuard;

namespace Particle {

inline CParticle Create(std::string_view vpcf, Enum::ParticleAttachment attach,
                        CEntity owner = {}) noexcept {
  return CParticle::Create(vpcf, attach, owner);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetControlPoint(int32_t index, int32_t cp, Vector val) noexcept {
  if (index > 0 && detail::g_Api &&
      detail::g_Api->Particle_SetControlPoint) {
    detail::g_Api->Particle_SetControlPoint(index, cp, val);
  }
}

inline void
SetControlPointEnt(int32_t index, int32_t cp, CEntity ent,
                   Enum::ParticleAttachment attach,
                   Enum::AttachmentId attach_id = Enum::AttachmentId::Origin,
                   Vector offset = {}, bool lock_orient = false) noexcept {
  if (index > 0 && detail::g_Api &&
      detail::g_Api->Particle_SetControlPointEnt) {
    detail::g_Api->Particle_SetControlPointEnt(index, cp, ent.Id(), attach,
                                               static_cast<Hash32>(attach_id),
                                               offset, lock_orient);
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetShouldDraw(int32_t index, bool should_draw) noexcept {
  if (index > 0 && detail::g_Api &&
      detail::g_Api->Particle_SetShouldDraw) {
    detail::g_Api->Particle_SetShouldDraw(index, should_draw);
  }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void Destroy(int32_t index) noexcept {
  if (index > 0 && detail::g_Api && detail::g_Api->Particle_Destroy) {
    detail::g_Api->Particle_Destroy(index);
  }
}

} // namespace Particle

} // namespace dota
