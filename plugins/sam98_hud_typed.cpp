// SAM-98 порт 1/3 (простой, UI): HudAugmenter через типизированный API.
//
// Было (plugins/hud_augmenter.cpp): `std::snprintf` из <cstdio> для текста КД,
// утечка `cd.seconds` в условие и печать, `static_cast<size_t>(slot)` через
// целое для пиксельного смещения.
// Стало: сравнение через сильный тип `Duration`, печать целого через
// `fn::FormatFloat` без CRT, смещение сразу во float. Поведение то же:
// иконки Q/W/E/D, красный фон пока КД > 0, целые секунды поверх.
//
// Ноль строк-имён игры, ноль смещений, ноль std-контейнеров (их не было и до).

#include <dota/omni.hpp>

#include <span>

using namespace dota;
using namespace dota::literals;

namespace {

struct CooldownBarLayout {
    static constexpr Vec2  kPanelSize    = {64.0f, 22.0f};
    static constexpr float kCellPitchX   = 16.0f;
    static constexpr float kCellOffsetY  = 2.0f;
    static constexpr Vec2  kCellSize     = {14.0f, 18.0f};
    static constexpr float kCellRounding = 2.0f;
    static constexpr float kBlurRadius    = 4.0f;
    static constexpr float kFontSize      = 11.0f;
    static constexpr Vec2  kTextOffset   = {2.0f, 2.0f};
};

} // namespace

class Sam98HudTyped {
    gfx::BakedSurface  cooldown_panel_ = gfx::BakedSurface::Create("top_cd_bar", CooldownBarLayout::kPanelSize);
    Render::FontHandle font_           = Render::LoadSystemFont(
        Enum::FontFamily::MuseoSansEx, Enum::FontCreate::AntiAlias, Enum::FontWeight::Medium);

    void DrawEnemyCooldownIcons(CHero enemy, Vec2 origin) const noexcept {
        for (Enum::AbilitySlot slot : Enum::kBasicAbilitySlots) {
            CAbility ab = enemy.GetAbilityInSlot(slot);
            if (!ab || ab.Level() <= 0) continue;

            const Duration cd{ab.Cooldown()};
            const Vec2 cell_min = origin + Vec2(static_cast<float>(slot) * CooldownBarLayout::kCellPitchX,
                                                CooldownBarLayout::kCellOffsetY);
            const Vec2 cell_max = cell_min + CooldownBarLayout::kCellSize;
            Render::FilledRect(cell_min, cell_max, cd > 0.0_s ? Color::CooldownRed() : Color::ReadyGreen(),
                               CooldownBarLayout::kCellRounding);

            if (cd > 0.0_s) {
                // SAM-98 gap: у Duration нет FnFormat, поэтому секунды —
                // только здесь, на границе отрисовки, округлением через fn::.
                char buf[16]{};
                const size_t n = fn::FormatFloat(cd.seconds, 0, std::span<char>(buf, sizeof(buf)));
                Render::Text(font_, CooldownBarLayout::kFontSize, std::string_view(buf, n < sizeof(buf) ? n : sizeof(buf)),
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

DOTA_SCRIPT(Sam98HudTyped)
