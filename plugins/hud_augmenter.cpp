#include <dota/omni.hpp>

#include <cstdio>

using namespace dota;
using namespace dota::literals;

namespace {

struct CooldownBarLayout {
    static constexpr Vec2  kPanelSize       = {64.0f, 22.0f};
    static constexpr float kCellPitchX      = 16.0f;
    static constexpr float kCellOffsetY     = 2.0f;
    static constexpr Vec2  kCellSize        = {14.0f, 18.0f};
    static constexpr float kCellRounding    = 2.0f;
    static constexpr float kBlurRadius      = 4.0f;
    static constexpr float kFontSize        = 11.0f;
    static constexpr Vec2  kTextOffset      = {2.0f, 2.0f};
};

} // namespace

class HudAugmenter {
    gfx::BakedSurface  cooldown_panel_ = gfx::BakedSurface::Create("top_cd_bar", CooldownBarLayout::kPanelSize);
    Render::FontHandle font_           = Render::LoadSystemFont(
        Enum::FontFamily::MuseoSansEx, Enum::FontCreate::AntiAlias, Enum::FontWeight::Medium);

    void DrawEnemyCooldownIcons(CHero enemy, Vec2 origin) const noexcept {
        for (Enum::AbilitySlot slot : Enum::kBasicAbilitySlots) {
            CAbility ab = enemy.GetAbilityInSlot(slot);
            if (!ab || ab.Level() <= 0) continue;

            Duration cd{ab.Cooldown()};
            auto idx = static_cast<size_t>(slot);
            Vec2 cell_min = origin + Vec2(static_cast<float>(idx) * CooldownBarLayout::kCellPitchX,
                                          CooldownBarLayout::kCellOffsetY);
            Vec2 cell_max = cell_min + CooldownBarLayout::kCellSize;
            Color fill = cd > 0.0_s ? Color::CooldownRed() : Color::ReadyGreen();
            Render::FilledRect(cell_min, cell_max, fill, CooldownBarLayout::kCellRounding);

            if (cd > 0.0_s) {
                char buf[16]{};
                std::snprintf(buf, sizeof(buf), "%.0f", cd.seconds);
                Render::Text(font_, CooldownBarLayout::kFontSize, buf,
                             cell_min + CooldownBarLayout::kTextOffset, Color::White());
            }
        }
    }

public:
    void OnDraw() {
        ::dota::profiler::ScopedZone profile_zone;
        for (CHero enemy : ::dota::Entities::Heroes().Enemies().ExcludeIllusions()) {
            Rect slot = gui::TopBarHeroPortrait(enemy.PlayerID());
            gfx::BlurScreenRect(slot.BottomLeft(),
                                slot.BottomRight() + Vec2(0.0f, CooldownBarLayout::kPanelSize.y),
                                CooldownBarLayout::kBlurRadius);
            cooldown_panel_.Render(slot.BottomLeft(), [&] {
                DrawEnemyCooldownIcons(enemy, slot.BottomLeft());
                return false;
            });
        }
    }
};

DOTA_SCRIPT(HudAugmenter)