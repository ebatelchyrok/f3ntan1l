#pragma once

#include "dota/detail/abi_autogen.hpp"
#include "dota/snapshot.hpp"
#include "dota/types.hpp"
#include "dota/units.hpp"
#include "fn/simd.hpp"

#include <cstddef>
#include <cstdint>
#include <emmintrin.h>

namespace dota::simd {

namespace detail_simd {

inline constexpr uint8_t kPopCount4[16] = {
    0u, 1u, 1u, 2u, 1u, 2u, 2u, 3u,
    1u, 2u, 2u, 3u, 2u, 3u, 3u, 4u,
};

constexpr bool FlagsMatch(uint32_t fl, uint32_t req, uint32_t forb) noexcept {
    return ((fl & req) == req) && ((fl & forb) == 0u);
}

constexpr bool ValidateRadiusAndCenter(WorldPos center, Distance radius) noexcept {
    return (center.x == center.x) && (center.y == center.y) && (radius.units >= 0.0f);
}

constexpr bool ValidateSpec(const FilterSpec &spec) noexcept {
    if (!spec.has_radius)
        return true;
    return (spec.center_x == spec.center_x) && (spec.center_y == spec.center_y) &&
           (spec.radius == spec.radius) && (spec.radius >= 0.0f);
}

constexpr bool TeamMatchesRow(const uint8_t *teams, size_t i,
                              const FilterSpec &spec) noexcept {
    if (spec.team_mode == FilterSpec::kTeamAny)
        return true;
    if (teams == nullptr)
        return false;
    const uint8_t t = teams[i];
    if (spec.team_mode == FilterSpec::kTeamNotEqual &&
        spec.exclude_none_team &&
        t == static_cast<uint8_t>(Enum::TeamNum::None))
        return false;
    return spec.team_mode == FilterSpec::kTeamEqual ? (t == spec.team)
                                                   : (t != spec.team);
}

constexpr bool FlagsMatchRow(const uint32_t *flags, size_t i,
                             const FilterSpec &spec) noexcept {
    if (spec.required_flags == 0u && spec.forbidden_flags == 0u)
        return true;
    if (flags == nullptr)
        return false; // колонки нет: фильтр запрошен, проверить нечем
    return FlagsMatch(flags[i], spec.required_flags, spec.forbidden_flags);
}

constexpr bool RadiusMatchesRow(float x, float y,
                                const FilterSpec &spec) noexcept {
    if (!spec.has_radius)
        return true;
    const float dx = x - spec.center_x;
    const float dy = y - spec.center_y;
    return (dx * dx + dy * dy) <= (spec.radius * spec.radius);
}

inline bool SpecNeedsColumns(const SoAEntityView &view,
                             const FilterSpec &spec) noexcept {
    if (view.count == 0 || !view.positions || !ValidateSpec(spec))
        return false;
    if ((spec.required_flags | spec.forbidden_flags) != 0u && !view.flags)
        return false;
    if (spec.team_mode != FilterSpec::kTeamAny && !view.teams)
        return false;
    return true;
}

inline int EvalMask4(
    const Vec3*     positions,
    const uint32_t* flags,
    size_t          idx,
    fn::f32x4       cx,
    fn::f32x4       cy,
    fn::f32x4       r2_vec,
    bool            use_flags,
    __m128i         req_vec,
    __m128i         forb_vec,
    __m128i         zero_vec,
    fn::f32x4&      out_d2) noexcept {
    const Vec3*  p   = positions + idx;
    const fn::f32x4 px = fn::f32x4::pack(p[0].x, p[1].x, p[2].x, p[3].x);
    const fn::f32x4 py = fn::f32x4::pack(p[0].y, p[1].y, p[2].y, p[3].y);
    const fn::f32x4 dx = px - cx;
    const fn::f32x4 dy = py - cy;
    out_d2             = dx * dx + dy * dy;
    fn::f32x4 cmp      = out_d2.cmple(r2_vec);

    if (use_flags) {
        const __m128i fl   = _mm_loadu_si128(reinterpret_cast<const __m128i*>(flags + idx));
        const __m128i r_ok = _mm_cmpeq_epi32(_mm_and_si128(fl, req_vec), req_vec);
        const __m128i f_ok = _mm_cmpeq_epi32(_mm_and_si128(fl, forb_vec), zero_vec);
        cmp                = cmp & fn::f32x4::from_bits(_mm_and_si128(r_ok, f_ok));
    }

    return cmp.movemask();
}

} // namespace detail_simd

// SAM-124: fused фильтр цепочки над SoA-колонками — скалярный эталон.
// Бит-в-бит совпадает с FilterRows: тот же предикат, тот же порядок.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t FilterRowsScalar(
    const SoAEntityView& view,
    const FilterSpec&    spec,
    uint32_t*            out_rows,
    size_t               cap) noexcept {
    if (out_rows == nullptr || cap == 0 || !detail_simd::SpecNeedsColumns(view, spec))
        return 0;
    size_t written = 0;
    for (size_t i = 0; i < view.count; ++i) {
        if (spec.has_radius) {
            const Vec3& p  = view.positions[i];
            const float dx = p.x - spec.center_x;
            const float dy = p.y - spec.center_y;
            if ((dx * dx + dy * dy) > (spec.radius * spec.radius))
                continue;
        }
        if (!detail_simd::TeamMatchesRow(view.teams, i, spec))
            continue;
        if (!detail_simd::FlagsMatchRow(view.flags, i, spec))
            continue;
        out_rows[written++] = static_cast<uint32_t>(i);
        if (written >= cap)
            break;
    }
    return written;
}

// SAM-124: fused фильтр цепочки над SoA-колонками — SSE2 через fn::f32x4.
// Дистанция векторизована (mul+add, без FMA — бит-в-бит со скаляром),
// команда/флаги — скалярно по битам маски. Порядок индексов возрастающий.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t FilterRows(
    const SoAEntityView& view,
    const FilterSpec&    spec,
    uint32_t*            out_rows,
    size_t               cap) noexcept {
    if (out_rows == nullptr || cap == 0 || !detail_simd::SpecNeedsColumns(view, spec))
        return 0;
    if (!spec.has_radius) {
        // Без радиуса векторизовать нечего: тот же скалярный проход.
        return FilterRowsScalar(view, spec, out_rows, cap);
    }
    const float   r2        = spec.radius * spec.radius;
    const bool    use_flags = (view.flags != nullptr) &&
                              (spec.required_flags != 0u || spec.forbidden_flags != 0u);
    const fn::f32x4 cx      = fn::f32x4::splat(spec.center_x);
    const fn::f32x4 cy      = fn::f32x4::splat(spec.center_y);
    const fn::f32x4 r2_vec  = fn::f32x4::splat(r2);
    const __m128i req_vec   = _mm_set1_epi32(static_cast<int>(spec.required_flags));
    const __m128i forb_vec  = _mm_set1_epi32(static_cast<int>(spec.forbidden_flags));
    const __m128i zero_vec  = _mm_setzero_si128();

    size_t written = 0;
    size_t i       = 0;
    fn::f32x4 d2{};
    for (; i + 4u <= view.count; i += 4u) {
        const int mask = detail_simd::EvalMask4(
            view.positions, view.flags, i, cx, cy, r2_vec, use_flags, req_vec, forb_vec, zero_vec, d2);
        if (mask == 0)
            continue;
        for (size_t k = 0; k < 4u; ++k) {
            if ((mask & (1 << k)) == 0)
                continue;
            if (!detail_simd::TeamMatchesRow(view.teams, i + k, spec))
                continue;
            if (!detail_simd::FlagsMatchRow(view.flags, i + k, spec))
                continue;
            out_rows[written++] = static_cast<uint32_t>(i + k);
            if (written >= cap)
                return written;
        }
    }

    for (; i < view.count; ++i) {
        const Vec3& p  = view.positions[i];
        const float dx = p.x - spec.center_x;
        const float dy = p.y - spec.center_y;
        if ((dx * dx + dy * dy) > r2)
            continue;
        if (!detail_simd::TeamMatchesRow(view.teams, i, spec))
            continue;
        if (!detail_simd::FlagsMatchRow(view.flags, i, spec))
            continue;
        out_rows[written++] = static_cast<uint32_t>(i);
        if (written >= cap)
            break;
    }
    return written;
}

// SAM-124: единая точка fused фильтра — верб хоста (AVX2/SSE2 по cpuid),
// иначе сетка (если построена и есть радиус), иначе SSE2. Результат —
// индексы строк по возрастанию, бит-в-бит одинаково на всех путях.
// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t SnapshotFilterRows(
    const SoAEntityView& view,
    const FilterSpec&    spec,
    uint32_t*            out_rows,
    size_t               cap,
    const SpatialGrid*   grid = nullptr) noexcept {
    if (out_rows == nullptr || cap == 0)
        return 0;
    const detail::CoreApiTable* api = detail::g_Api;
    if (api != nullptr && api->version >= detail::kCurrentApiVersion &&
        api->Snapshot_FilterUnits != nullptr)
        return api->Snapshot_FilterUnits(&view, &spec, out_rows, cap);
    if (grid != nullptr && grid->IsBuilt() && spec.has_radius &&
        detail_simd::SpecNeedsColumns(view, spec)) {
        size_t written = 0;
        grid->ForEachRowInRadius(
            Vec3{spec.center_x, spec.center_y, 0.0f}, spec.radius,
            [&](uint32_t row) noexcept {
                if (row >= view.count)
                    return true;
                if (written >= cap)
                    return false;
                if (!detail_simd::TeamMatchesRow(view.teams, row, spec))
                    return true;
                if (!detail_simd::FlagsMatchRow(view.flags, row, spec))
                    return true;
                out_rows[written++] = row;
                return true;
            });
        return written;
    }
    return FilterRows(view, spec, out_rows, cap);
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t CountInRadius2D(
    const SoAEntityView& view,
    WorldPos             center,
    Distance             radius,
    uint32_t             required_flags = 0u,
    uint32_t             forbidden_flags = 0u) noexcept {
    if (view.count == 0 || !view.positions || !detail_simd::ValidateRadiusAndCenter(center, radius)) {
        return 0;
    }
    if ((required_flags | forbidden_flags) != 0u && !view.flags) {
        return 0;
    }

    const float   r2        = radius.units * radius.units;
    const bool    use_flags = (view.flags != nullptr) && (required_flags != 0u || forbidden_flags != 0u);
    const fn::f32x4 cx      = fn::f32x4::splat(center.x);
    const fn::f32x4 cy      = fn::f32x4::splat(center.y);
    const fn::f32x4 r2_vec  = fn::f32x4::splat(r2);
    const __m128i req_vec   = _mm_set1_epi32(static_cast<int>(required_flags));
    const __m128i forb_vec  = _mm_set1_epi32(static_cast<int>(forbidden_flags));
    const __m128i zero_vec  = _mm_setzero_si128();

    size_t total = 0;
    size_t i     = 0;
    fn::f32x4 d2{};
    for (; i + 4u <= view.count; i += 4u) {
        const int mask = detail_simd::EvalMask4(
            view.positions, view.flags, i, cx, cy, r2_vec, use_flags, req_vec, forb_vec, zero_vec, d2);
        if (mask != 0) {
            total += detail_simd::kPopCount4[mask & 0xF];
        }
    }

    for (; i < view.count; ++i) {
        if (use_flags && !detail_simd::FlagsMatch(view.flags[i], required_flags, forbidden_flags)) {
            continue;
        }
        const Vec3& p  = view.positions[i];
        const float dx = p.x - center.x;
        const float dy = p.y - center.y;
        if ((dx * dx + dy * dy) <= r2) {
            ++total;
        }
    }

    return total;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline size_t CollectInRadius2D(
    const SoAEntityView& view,
    WorldPos             center,
    Distance             radius,
    Handle*              out_handles,
    size_t               max_out,
    uint32_t             required_flags = 0u,
    uint32_t             forbidden_flags = 0u) noexcept {
    if (view.count == 0 || !view.positions || !view.handles || !out_handles || max_out == 0 ||
        !detail_simd::ValidateRadiusAndCenter(center, radius)) {
        return 0;
    }
    if ((required_flags | forbidden_flags) != 0u && !view.flags) {
        return 0;
    }

    const float   r2        = radius.units * radius.units;
    const bool    use_flags = (view.flags != nullptr) && (required_flags != 0u || forbidden_flags != 0u);
    const fn::f32x4 cx      = fn::f32x4::splat(center.x);
    const fn::f32x4 cy      = fn::f32x4::splat(center.y);
    const fn::f32x4 r2_vec  = fn::f32x4::splat(r2);
    const __m128i req_vec   = _mm_set1_epi32(static_cast<int>(required_flags));
    const __m128i forb_vec  = _mm_set1_epi32(static_cast<int>(forbidden_flags));
    const __m128i zero_vec  = _mm_setzero_si128();

    size_t written = 0;
    size_t i       = 0;
    fn::f32x4 d2{};
    for (; i + 4u <= view.count; i += 4u) {
        const int mask = detail_simd::EvalMask4(
            view.positions, view.flags, i, cx, cy, r2_vec, use_flags, req_vec, forb_vec, zero_vec, d2);
        if (mask != 0) {
            for (size_t k = 0; k < 4u; ++k) {
                if ((mask & (1 << k)) != 0) {
                    const Handle h = view.handles[i + k];
                    if (h.IsValid()) {
                        out_handles[written++] = h;
                        if (written >= max_out) return written;
                    }
                }
            }
        }
    }

    for (; i < view.count; ++i) {
        if (use_flags && !detail_simd::FlagsMatch(view.flags[i], required_flags, forbidden_flags)) {
            continue;
        }
        const Handle h = view.handles[i];
        if (!h.IsValid()) continue;
        const Vec3& p  = view.positions[i];
        const float dx = p.x - center.x;
        const float dy = p.y - center.y;
        if ((dx * dx + dy * dy) <= r2) {
            out_handles[written++] = h;
            if (written >= max_out) return written;
        }
    }

    return written;
}

inline Handle ClosestInRadius2D(
    const SoAEntityView& view,
    WorldPos             center,
    Distance             radius,
    Handle               ignore = {},
    uint32_t             required_flags = 0u,
    uint32_t             forbidden_flags = 0u) noexcept {
    if (view.count == 0 || !view.positions || !view.handles ||
        !detail_simd::ValidateRadiusAndCenter(center, radius)) {
        return {};
    }
    if ((required_flags | forbidden_flags) != 0u && !view.flags) {
        return {};
    }

    const float   r2        = radius.units * radius.units;
    const bool    use_flags = (view.flags != nullptr) && (required_flags != 0u || forbidden_flags != 0u);
    const fn::f32x4 cx      = fn::f32x4::splat(center.x);
    const fn::f32x4 cy      = fn::f32x4::splat(center.y);
    const fn::f32x4 r2_vec  = fn::f32x4::splat(r2);
    const __m128i req_vec   = _mm_set1_epi32(static_cast<int>(required_flags));
    const __m128i forb_vec  = _mm_set1_epi32(static_cast<int>(forbidden_flags));
    const __m128i zero_vec  = _mm_setzero_si128();

    bool   found      = false;
    float  best_dist2 = 0.0f;
    Handle best_h{};

    size_t i = 0;
    fn::f32x4 d2{};
    alignas(16) float d2_lanes[4]{};
    for (; i + 4u <= view.count; i += 4u) {
        const int mask = detail_simd::EvalMask4(
            view.positions, view.flags, i, cx, cy, r2_vec, use_flags, req_vec, forb_vec, zero_vec, d2);
        if (mask != 0) {
            d2.store(d2_lanes);
            for (size_t k = 0; k < 4u; ++k) {
                if ((mask & (1 << k)) != 0) {
                    const Handle h = view.handles[i + k];
                    if (!h.IsValid() || h == ignore) continue;
                    const float dist2 = d2_lanes[k];
                    if (!found || dist2 < best_dist2) {
                        found      = true;
                        best_dist2 = dist2;
                        best_h     = h;
                    }
                }
            }
        }
    }

    for (; i < view.count; ++i) {
        if (use_flags && !detail_simd::FlagsMatch(view.flags[i], required_flags, forbidden_flags)) {
            continue;
        }
        const Handle h = view.handles[i];
        if (!h.IsValid() || h == ignore) continue;
        const Vec3& p     = view.positions[i];
        const float dx    = p.x - center.x;
        const float dy    = p.y - center.y;
        const float dist2 = dx * dx + dy * dy;
        if (dist2 <= r2 && (!found || dist2 < best_dist2)) {
            found      = true;
            best_dist2 = dist2;
            best_h     = h;
        }
    }

    return best_h;
}

} // namespace dota::simd

namespace dota::math::batch {

// §7.6: пакетные SoA-операции для тяжёлых просчётов; SIMD-интринсики
// остаются здесь, плагин работает через эти примитивы.
// What: вызвать emit(row) для каждой строки в радиусе (SSE2 по колонкам).
// Low-level: fn::f32x4 masked squared-distance loop + scalar tail.
// Cost: O(count); no allocation, no locks.
// Thread: any; read-only over caller columns.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(count); no allocation, no locks.
// Source: —
// Since: —
template <typename EmitFn>
size_t ForEachInRadius(const SoAEntityView& cols, Vec3 center, float radius,
                       EmitFn&& emit) noexcept {
    if (cols.count == 0 || !cols.positions || !(radius >= 0.0f) ||
        !(center.x == center.x) || !(center.y == center.y))
        return 0;
    const fn::f32x4 cx = fn::f32x4::splat(center.x);
    const fn::f32x4 cy = fn::f32x4::splat(center.y);
    const fn::f32x4 r2 = fn::f32x4::splat(radius * radius);
    size_t emitted = 0;
    size_t i = 0;
    for (; i + 4u <= cols.count; i += 4u) {
        const Vec3* p = cols.positions + i;
        const fn::f32x4 px = fn::f32x4::pack(p[0].x, p[1].x, p[2].x, p[3].x);
        const fn::f32x4 py = fn::f32x4::pack(p[0].y, p[1].y, p[2].y, p[3].y);
        const fn::f32x4 dx = px - cx;
        const fn::f32x4 dy = py - cy;
        const int mask = (dx * dx + dy * dy).cmple(r2).movemask();
        if (mask != 0) {
            for (size_t k = 0; k < 4u; ++k) {
                if ((mask & (1 << k)) != 0) {
                    ++emitted;
                    if (!emit(i + k))
                        return emitted;
                }
            }
        }
    }
    for (; i < cols.count; ++i) {
        const float dx = cols.positions[i].x - center.x;
        const float dy = cols.positions[i].y - center.y;
        if (dx * dx + dy * dy <= radius * radius) {
            ++emitted;
            if (!emit(i))
                return emitted;
        }
    }
    return emitted;
}

// What: percent = health / max_health * 100 per row into out (clamped 0 if
// max_health <= 0); SSE2 vectorized, scalar tail.
// Low-level: fn::f32x4 division + mask for non-positive denominator.
// Cost: O(n); no allocation, no locks.
// Thread: any; read-only columns + caller buffer.
// Unit: —
// Thread level: Any
// Phase: —
// Price: Cheap — O(n); no allocation, no locks.
// Source: —
// Since: —
inline size_t HealthPercent(const SoAEntityView& cols,
                            std::span<float> out) noexcept {
    if (cols.count == 0 || !cols.healths || !cols.max_healths || out.empty())
        return 0;
    const size_t n = cols.count < out.size() ? cols.count : out.size();
    const fn::f32x4 hundred = fn::f32x4::splat(100.0f);
    const fn::f32x4 zero = fn::f32x4::splat(0.0f);
    size_t i = 0;
    for (; i + 4u <= n; i += 4u) {
        const fn::f32x4 hp = fn::f32x4::load(cols.healths + i);
        const fn::f32x4 mx = fn::f32x4::load(cols.max_healths + i);
        const fn::f32x4 bad = mx.cmple(zero);
        const fn::f32x4 ratio = bad.andnot((hp / mx) * hundred);
        ratio.store(out.data() + i);
    }
    for (; i < n; ++i) {
        const float mx = cols.max_healths[i];
        out[i] = mx > 0.0f ? (cols.healths[i] / mx) * 100.0f : 0.0f;
    }
    return n;
}

} // namespace dota::math::batch
