#pragma once

#include "dota/services.hpp"

#include <cmath>

namespace dota::scene {

enum class WeatherMode : int32_t {
    Default    = 0,
    Snow       = 1,
    Rain       = 2,
    Moonbeam   = 3,
    Pestilence = 4,
    Harvest    = 5,
    Sirocco    = 6,
    Spring     = 7,
    Ash        = 8,
    Aurora     = 9,
};

enum class RiverPaintMode : int32_t {
    Default  = 0,
    Chrome   = 1,
    Dry      = 2,
    Slime    = 3,
    Oil      = 4,
    Electric = 5,
    Potion   = 6,
    Blood    = 7,
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetWorldLighting(Color ambient, Color shadow, float specular_power = 1.0f) noexcept {
    if (detail::g_Api && detail::g_Api->Scene_SetWorldLighting) {
        detail::g_Api->Scene_SetWorldLighting(ambient, shadow, specular_power);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetWeatherMode(int32_t weather_id) noexcept {
    if (detail::g_Api && detail::g_Api->Scene_SetWeatherMode) {
        detail::g_Api->Scene_SetWeatherMode(weather_id);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetWeatherMode(WeatherMode mode) noexcept {
    SetWeatherMode(static_cast<int32_t>(mode));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetRiverPaint(int32_t river_type) noexcept {
    if (detail::g_Api && detail::g_Api->Scene_SetRiverPaint) {
        detail::g_Api->Scene_SetRiverPaint(river_type);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetRiverPaint(RiverPaintMode mode) noexcept {
    SetRiverPaint(static_cast<int32_t>(mode));
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void ReplaceTreeModels(std::string_view vmdl_path, float scale = 1.0f) noexcept {
    if (detail::g_Api && detail::g_Api->Scene_ReplaceTreeModels) {
        detail::g_Api->Scene_ReplaceTreeModels(vmdl_path, scale);
    }
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetFogClip(bool disable_white_fog, bool render_particles_in_fow, float far_z = 5000.0f) noexcept {
    if (detail::g_Api && detail::g_Api->Scene_SetFogClip) {
        detail::g_Api->Scene_SetFogClip(disable_white_fog, render_particles_in_fow, far_z);
    }
}

} // namespace dota::scene

namespace dota::gfx {

class Shader {
    uint64_t id_ = 0;

public:
    constexpr Shader() noexcept = default;
    constexpr explicit Shader(uint64_t id) noexcept : id_(id) {}
    constexpr explicit operator bool() const noexcept { return id_ != 0; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr uint64_t Handle() const noexcept { return id_; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Shader CompilePixel(std::string_view hlsl_code) noexcept {
        if (!detail::g_Api || !detail::g_Api->Gfx_CompileShader) return {};
        return Shader(detail::g_Api->Gfx_CompileShader(0, hlsl_code));
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Shader CompileVertex(std::string_view hlsl_code) noexcept {
        if (!detail::g_Api || !detail::g_Api->Gfx_CompileShader) return {};
        return Shader(detail::g_Api->Gfx_CompileShader(1, hlsl_code));
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void SetUniform(std::string_view name, const void* data, size_t bytes) const noexcept {
        if (id_ && detail::g_Api && detail::g_Api->Gfx_SetShaderUniform) {
            detail::g_Api->Gfx_SetShaderUniform(id_, name, data, bytes);
        }
    }

    template <typename T>
    requires (std::is_trivially_copyable_v<T> && !std::is_pointer_v<T>)
    void SetUniform(std::string_view name, const T& val) const noexcept {
        SetUniform(name, &val, sizeof(T));
    }
};

class BakedSurface {
    uint64_t id_ = 0;

public:
    constexpr BakedSurface() noexcept = default;
    constexpr explicit BakedSurface(uint64_t id) noexcept : id_(id) {}

    static BakedSurface Create(std::string_view id, Vec2 size) noexcept {
        if (!detail::g_Api || !detail::g_Api->Gfx_CreateBakedSurface) return {};
        return BakedSurface(detail::g_Api->Gfx_CreateBakedSurface(id, size));
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Invalidate() noexcept {
        if (id_ && detail::g_Api && detail::g_Api->Gfx_InvalidateBakedSurface) {
            detail::g_Api->Gfx_InvalidateBakedSurface(id_);
        }
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    template <typename BakeFn>
    void Render(Vec2 pos, BakeFn&& bake_commands, float opacity = 1.0f) noexcept {
        if (!detail::g_Api || !detail::g_Api->Gfx_RenderBakedSurface) return;
        auto thunk = [](void* ctx) -> bool {
            return (*static_cast<std::remove_reference_t<BakeFn>*>(ctx))();
        };
        detail::g_Api->Gfx_RenderBakedSurface(
            id_, pos, thunk, const_cast<void*>(static_cast<const void*>(&bake_commands)), opacity);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void ApplyGaussianBlur(float radius) noexcept {
        if (id_ && detail::g_Api && detail::g_Api->Gfx_BlurBakedSurface) {
            detail::g_Api->Gfx_BlurBakedSurface(id_, radius);
        }
    }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void BlurScreenRect(Vec2 min_pt, Vec2 max_pt, float strength = 4.0f) noexcept {
    if (detail::g_Api && detail::g_Api->Gfx_BlurScreenRect) {
        detail::g_Api->Gfx_BlurScreenRect(min_pt, max_pt, strength);
    }
}

// Keep fixed-capacity stack layout < 1.5 KB so COFF modules never require large stack probes
class WorldPolygon {
public:
    static constexpr size_t kMaxVerts = 24;
    static constexpr size_t kMaxRings = 4;

    struct Ring {
        std::array<Vector, kMaxVerts> pts{};
        size_t                        count = 0;
        bool                          is_hole = false;
    };

private:
    std::array<Ring, kMaxRings> rings_{};
    size_t                      ring_count_ = 0;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static bool PointInRing2D(const Ring& r, Vector pt) noexcept {
        if (r.count < 3) return false;
        bool inside = false;
        for (size_t i = 0, j = r.count - 1; i < r.count; j = i++) {
            float xi = r.pts[i].x, yi = r.pts[i].y;
            float xj = r.pts[j].x, yj = r.pts[j].y;
            bool intersect = ((yi > pt.y) != (yj > pt.y)) &&
                             (pt.x < (xj - xi) * (pt.y - yi) / ((yj - yi) != 0.0f ? (yj - yi) : 1e-6f) + xi);
            if (intersect) inside = !inside;
        }
        return inside;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static bool RingsOverlap2D(const Ring& a, const Ring& b) noexcept {
        for (size_t i = 0; i < a.count; ++i) {
            if (PointInRing2D(b, a.pts[i])) return true;
        }
        for (size_t i = 0; i < b.count; ++i) {
            if (PointInRing2D(a, b.pts[i])) return true;
        }
        return false;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static Ring ConvexHullMerge2D(const Ring& a, const Ring& b) noexcept {
        std::array<Vector, kMaxVerts * 2> pool{};
        size_t pn = 0;
        for (size_t i = 0; i < a.count && pn < pool.size(); ++i) pool[pn++] = a.pts[i];
        for (size_t i = 0; i < b.count && pn < pool.size(); ++i) pool[pn++] = b.pts[i];
        if (pn < 3) return a;

        // Andrew's monotone chain or Jarvis march capped at kMaxVerts
        size_t leftmost = 0;
        for (size_t i = 1; i < pn; ++i) {
            if (pool[i].x < pool[leftmost].x ||
                (pool[i].x == pool[leftmost].x && pool[i].y < pool[leftmost].y)) {
                leftmost = i;
            }
        }

        Ring hull{};
        size_t p = leftmost;
        do {
            hull.pts[hull.count++] = pool[p];
            size_t q = (p + 1) % pn;
            for (size_t i = 0; i < pn; ++i) {
                float cross = (pool[i].x - pool[p].x) * (pool[q].y - pool[p].y) -
                              (pool[i].y - pool[p].y) * (pool[q].x - pool[p].x);
                if (cross > 1e-4f) {
                    q = i;
                } else if (std::fabs(cross) <= 1e-4f) {
                    if (pool[p].DistanceSqr2D(pool[i]) > pool[p].DistanceSqr2D(pool[q])) q = i;
                }
            }
            p = q;
        } while (p != leftmost && hull.count < kMaxVerts);

        return hull;
    }

public:
    constexpr WorldPolygon() noexcept = default;

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static WorldPolygon FromCircle(Vector center, float radius, int segments = 16) noexcept {
        WorldPolygon poly;
        int n = segments < 3 ? 3 : (segments > static_cast<int>(kMaxVerts) ? static_cast<int>(kMaxVerts) : segments);
        Ring r{};
        r.count = static_cast<size_t>(n);
        constexpr float kTwoPi = 6.283185307179586f;
        for (int i = 0; i < n; ++i) {
            float a = kTwoPi * static_cast<float>(i) / static_cast<float>(n);
            r.pts[static_cast<size_t>(i)] = {
                center.x + std::cos(a) * radius,
                center.y + std::sin(a) * radius,
                center.z};
        }
        poly.rings_[0] = r;
        poly.ring_count_ = 1;
        return poly;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static WorldPolygon FromCircle(Vector center, Distance radius, int segments = 16) noexcept {
        return FromCircle(center, radius.units, segments);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static WorldPolygon FromRect(Vector start, Vector end, float width) noexcept {
        WorldPolygon poly;
        float dx = end.x - start.x, dy = end.y - start.y;
        float len = std::hypot(dx, dy);
        float half_w = width * 0.5f;
        float nx = 0.0f, ny = 1.0f;
        if (len > 1e-4f) {
            nx = -dy / len;
            ny = dx / len;
        }
        Ring r{};
        r.count = 4;
        r.pts[0] = {start.x + nx * half_w, start.y + ny * half_w, start.z};
        r.pts[1] = {end.x + nx * half_w, end.y + ny * half_w, end.z};
        r.pts[2] = {end.x - nx * half_w, end.y - ny * half_w, end.z};
        r.pts[3] = {start.x - nx * half_w, start.y - ny * half_w, start.z};
        poly.rings_[0] = r;
        poly.ring_count_ = 1;
        return poly;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    static WorldPolygon FromRect(Vector start, Vector end, Distance width) noexcept {
        return FromRect(start, end, width.units);
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    WorldPolygon UnionWith(const WorldPolygon& other) const noexcept {
        WorldPolygon out = *this;
        for (size_t oi = 0; oi < other.ring_count_; ++oi) {
            const Ring& r_new = other.rings_[oi];
            if (r_new.is_hole || r_new.count < 3) continue;
            bool merged = false;
            for (size_t i = 0; i < out.ring_count_; ++i) {
                if (!out.rings_[i].is_hole && RingsOverlap2D(out.rings_[i], r_new)) {
                    out.rings_[i] = ConvexHullMerge2D(out.rings_[i], r_new);
                    merged = true;
                    break;
                }
            }
            if (!merged) {
                if (out.ring_count_ < kMaxRings) {
                    out.rings_[out.ring_count_++] = r_new;
                } else {
                    out.rings_[0] = ConvexHullMerge2D(out.rings_[0], r_new);
                }
            }
        }
        return out;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    WorldPolygon Subtract(const WorldPolygon& safe_zone) const noexcept {
        WorldPolygon out = *this;
        for (size_t si = 0; si < safe_zone.ring_count_; ++si) {
            const Ring& r_sub = safe_zone.rings_[si];
            if (r_sub.is_hole || r_sub.count < 3) continue;
            if (out.ring_count_ < kMaxRings) {
                Ring hole = r_sub;
                hole.is_hole = true;
                out.rings_[out.ring_count_++] = hole;
            }
        }
        return out;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    bool Contains2D(Vector pt) const noexcept {
        bool in_solid = false;
        for (size_t i = 0; i < ring_count_; ++i) {
            if (!rings_[i].is_hole && PointInRing2D(rings_[i], pt)) {
                in_solid = true;
                break;
            }
        }
        if (!in_solid) return false;
        for (size_t i = 0; i < ring_count_; ++i) {
            if (rings_[i].is_hole && PointInRing2D(rings_[i], pt)) return false;
        }
        return true;
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    std::span<const Vector> PrimaryPoints() const noexcept {
        return ring_count_ > 0 ? std::span<const Vector>(rings_[0].pts.data(), rings_[0].count)
                               : std::span<const Vector>{};
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Clear() noexcept { ring_count_ = 0; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    void Draw3D(Color border, Color fill, float thickness = 2.0f) const noexcept {
        if (!detail::g_Api || !detail::g_Api->Gfx_DrawPolygon3D) return;
        for (size_t i = 0; i < ring_count_; ++i) {
            if (!rings_[i].is_hole && rings_[i].count >= 3) {
                detail::g_Api->Gfx_DrawPolygon3D(
                    {rings_[i].pts.data(), rings_[i].count}, border, fill, thickness);
            }
        }
    }
};

} // namespace dota::gfx

namespace dota::gui {

using ::dota::Rect;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Rect TopBarHeroPortrait(int32_t player_id) noexcept {
    return detail::g_Api && detail::g_Api->Gui_TopBarHeroPortrait
               ? detail::g_Api->Gui_TopBarHeroPortrait(player_id)
               : Rect{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Rect TopBarUltimateIndicator(int32_t player_id) noexcept {
    return detail::g_Api && detail::g_Api->Gui_TopBarUltimateIndicator
               ? detail::g_Api->Gui_TopBarUltimateIndicator(player_id)
               : Rect{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Rect LowerHudAbilitySlot(uint32_t slot_idx) noexcept {
    return detail::g_Api && detail::g_Api->Gui_LowerHudAbilitySlot
               ? detail::g_Api->Gui_LowerHudAbilitySlot(slot_idx)
               : Rect{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Rect LowerHudInventorySlot(uint32_t slot_idx) noexcept {
    return detail::g_Api && detail::g_Api->Gui_LowerHudInventorySlot
               ? detail::g_Api->Gui_LowerHudInventorySlot(slot_idx)
               : Rect{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Rect MinimapBounds() noexcept {
    return detail::g_Api && detail::g_Api->Gui_MinimapBounds
               ? detail::g_Api->Gui_MinimapBounds()
               : Rect{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vector MinimapToWorld(Vec2 screen_pt) noexcept {
    return detail::g_Api && detail::g_Api->Gui_MinimapToWorld
               ? detail::g_Api->Gui_MinimapToWorld(screen_pt)
               : Vector{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline Vec2 WorldToMinimap(Vector world_pt) noexcept {
    return detail::g_Api && detail::g_Api->Gui_WorldToMinimap
               ? detail::g_Api->Gui_WorldToMinimap(world_pt)
               : Vec2{};
}

} // namespace dota::gui
