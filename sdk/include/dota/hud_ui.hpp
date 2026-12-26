#pragma once

#include "dota/scene_gfx_gui.hpp"
#include "dota/spaces.hpp"

#include <utility>

namespace dota::ui {

enum class HudAnchor : uint8_t {
    ScreenCenter,
    TopBarHeroSlot,
    LowerHudAbilities,
    LowerHudItems,
    Minimap,
    HeroOverhead,
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float DpiScale() noexcept {
    Vec2 scr = Render::ScreenSize();
    return (scr.y > 0.0f ? scr.y : 1080.0f) / 1080.0f;
}

struct LayoutBox {
    ScreenPos min{};
    ScreenPos max{};

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr float Width() const noexcept { return max.x - min.x; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr float Height() const noexcept { return max.y - min.y; }
    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr bool  IsValid() const noexcept { return Width() > 0.0f && Height() > 0.0f; }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    LayoutBox Pad(float px_scaled) const noexcept {
        float p = px_scaled * DpiScale();
        return {ScreenPos{min.x + p, min.y + p}, ScreenPos{max.x - p, max.y - p}};
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    std::pair<LayoutBox, LayoutBox> SplitHorizontal(float ratio_0_to_1) const noexcept {
        float split_x = min.x + Width() * ratio_0_to_1;
        return {
            LayoutBox{min, ScreenPos{split_x, max.y}},
            LayoutBox{ScreenPos{split_x, min.y}, max}};
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    std::pair<LayoutBox, LayoutBox> SplitVertical(float ratio_0_to_1) const noexcept {
        float split_y = min.y + Height() * ratio_0_to_1;
        return {
            LayoutBox{min, ScreenPos{max.x, split_y}},
            LayoutBox{ScreenPos{min.x, split_y}, max}};
    }

    // Unit: —
    // Thread level: —
    // Phase: —
    // Price: —
    // Source: —
    // Since: —
    constexpr Rect ToRect() const noexcept {
        return Rect(Vec2{min.x, min.y}, Vec2{max.x, max.y});
    }
};

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline LayoutBox ResolveAnchor(HudAnchor anchor, int32_t index_or_handle = 0) noexcept {
    auto from_rect = [](Rect r) -> LayoutBox {
        return LayoutBox{ScreenPos{r.min.x, r.min.y}, ScreenPos{r.max.x, r.max.y}};
    };

    switch (anchor) {
        case HudAnchor::TopBarHeroSlot:
            return from_rect(gui::TopBarHeroPortrait(index_or_handle));
        case HudAnchor::LowerHudAbilities:
            return from_rect(gui::LowerHudAbilitySlot(static_cast<uint32_t>(index_or_handle)));
        case HudAnchor::LowerHudItems:
            return from_rect(gui::LowerHudInventorySlot(static_cast<uint32_t>(index_or_handle)));
        case HudAnchor::Minimap:
            return from_rect(gui::MinimapBounds());
        case HudAnchor::HeroOverhead: {
            float sc = DpiScale();
            CNPC unit(Handle{static_cast<uint64_t>(index_or_handle)});
            if (!unit) unit = Heroes::GetLocal();
            Vec3 pos = unit.Pos().ValueOr(Vector{}) + Vec3{0.0f, 0.0f, static_cast<float>(unit.GetHealthBarOffset())};
            if (auto sp = Project::ToScreen(WorldPos{pos.x, pos.y, pos.z})) {
                float hw = 54.0f * sc;
                float hh = 18.0f * sc;
                return {ScreenPos{sp->x - hw, sp->y - hh * 2.0f}, ScreenPos{sp->x + hw, sp->y}};
            }
            return {};
        }
        case HudAnchor::ScreenCenter:
        default: {
            Vec2 scr = Render::ScreenSize();
            float sc = DpiScale();
            float hw = 160.0f * sc;
            float hh = 90.0f * sc;
            return {ScreenPos{scr.x * 0.5f - hw, scr.y * 0.5f - hh},
                    ScreenPos{scr.x * 0.5f + hw, scr.y * 0.5f + hh}};
        }
    }
}

} // namespace dota::ui
