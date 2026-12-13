#pragma once

#include "dota/types.hpp"
#include "dota/units.hpp"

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

inline int EvalMask4(
    const Vec3*     positions,
    const uint32_t* flags,
    size_t          idx,
    __m128          cx,
    __m128          cy,
    __m128          r2_vec,
    bool            use_flags,
    __m128i         req_vec,
    __m128i         forb_vec,
    __m128i         zero_vec,
    __m128&         out_d2) noexcept {
    const Vec3*  p   = positions + idx;
    const __m128 px  = _mm_set_ps(p[3].x, p[2].x, p[1].x, p[0].x);
    const __m128 py  = _mm_set_ps(p[3].y, p[2].y, p[1].y, p[0].y);
    const __m128 dx  = _mm_sub_ps(px, cx);
    const __m128 dy  = _mm_sub_ps(py, cy);
    out_d2           = _mm_add_ps(_mm_mul_ps(dx, dx), _mm_mul_ps(dy, dy));
    __m128 cmp       = _mm_cmple_ps(out_d2, r2_vec);

    if (use_flags) {
        const __m128i fl   = _mm_loadu_si128(reinterpret_cast<const __m128i*>(flags + idx));
        const __m128i r_ok = _mm_cmpeq_epi32(_mm_and_si128(fl, req_vec), req_vec);
        const __m128i f_ok = _mm_cmpeq_epi32(_mm_and_si128(fl, forb_vec), zero_vec);
        cmp                = _mm_and_ps(cmp, _mm_castsi128_ps(_mm_and_si128(r_ok, f_ok)));
    }

    return _mm_movemask_ps(cmp);
}

} // namespace detail_simd

inline size_t CountInRadius2D(
    const SoAEntityView& view,
    WorldPos             center,
    Distance             radius,
    uint32_t             required_flags = 0u,
    uint32_t             forbidden_flags = 0u) noexcept {
    if (view.count == 0 || !view.positions || !detail_simd::ValidateRadiusAndCenter(center, radius)) {
        return 0;
    }
    if (required_flags != 0u && !view.flags) {
        return 0;
    }

    const float   r2        = radius.units * radius.units;
    const bool    use_flags = (view.flags != nullptr) && (required_flags != 0u || forbidden_flags != 0u);
    const __m128  cx        = _mm_set1_ps(center.x);
    const __m128  cy        = _mm_set1_ps(center.y);
    const __m128  r2_vec    = _mm_set1_ps(r2);
    const __m128i req_vec   = _mm_set1_epi32(static_cast<int>(required_flags));
    const __m128i forb_vec  = _mm_set1_epi32(static_cast<int>(forbidden_flags));
    const __m128i zero_vec  = _mm_setzero_si128();

    size_t total = 0;
    size_t i     = 0;
    __m128 d2{};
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
    if (required_flags != 0u && !view.flags) {
        return 0;
    }

    const float   r2        = radius.units * radius.units;
    const bool    use_flags = (view.flags != nullptr) && (required_flags != 0u || forbidden_flags != 0u);
    const __m128  cx        = _mm_set1_ps(center.x);
    const __m128  cy        = _mm_set1_ps(center.y);
    const __m128  r2_vec    = _mm_set1_ps(r2);
    const __m128i req_vec   = _mm_set1_epi32(static_cast<int>(required_flags));
    const __m128i forb_vec  = _mm_set1_epi32(static_cast<int>(forbidden_flags));
    const __m128i zero_vec  = _mm_setzero_si128();

    size_t written = 0;
    size_t i       = 0;
    __m128 d2{};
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
    if (required_flags != 0u && !view.flags) {
        return {};
    }

    const float   r2        = radius.units * radius.units;
    const bool    use_flags = (view.flags != nullptr) && (required_flags != 0u || forbidden_flags != 0u);
    const __m128  cx        = _mm_set1_ps(center.x);
    const __m128  cy        = _mm_set1_ps(center.y);
    const __m128  r2_vec    = _mm_set1_ps(r2);
    const __m128i req_vec   = _mm_set1_epi32(static_cast<int>(required_flags));
    const __m128i forb_vec  = _mm_set1_epi32(static_cast<int>(forbidden_flags));
    const __m128i zero_vec  = _mm_setzero_si128();

    bool   found      = false;
    float  best_dist2 = 0.0f;
    Handle best_h{};

    size_t i = 0;
    __m128 d2{};
    alignas(16) float d2_lanes[4]{};
    for (; i + 4u <= view.count; i += 4u) {
        const int mask = detail_simd::EvalMask4(
            view.positions, view.flags, i, cx, cy, r2_vec, use_flags, req_vec, forb_vec, zero_vec, d2);
        if (mask != 0) {
            _mm_store_ps(d2_lanes, d2);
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
