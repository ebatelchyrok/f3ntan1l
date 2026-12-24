#include <dota/omni.hpp>

using namespace dota;
using namespace dota::literals;

namespace {

struct VbeLabelStyle {
    static constexpr Distance kRadiusMin       = 0_u;
    static constexpr Distance kRadiusMax       = 1000_u;
    static constexpr Distance kRadiusDefault   = 0_u;
    static constexpr float    kFontSize        = 30.0f;
    static constexpr float    kVerticalOffset  = 80.0f;
    static constexpr Vec2     kShadowOffset    = {1.0f, 1.0f};
    static constexpr std::string_view kLabel   = "Visible";
};

} // namespace

class ExampleScript {
    CMenuTab   tab_   = Menu::Create("General", "Main", "Example").Icon(ui::Icon::Cog);
    CMenuGroup group_ = tab_.Create("Main").CreateGroup("Group");

    CMenuSwitch      global_switch_  = group_.Switch("Global Switch", false, ui::Icon::Check);
    CMenuSwitch      auto_phase_     = group_.Switch("Auto Phase Boots", true, ui::Icon::PhaseBoots);
    CMenuSliderFloat custom_radius_  = group_.SliderDistance(
                                           "Custom Radius",
                                           VbeLabelStyle::kRadiusMin,
                                           VbeLabelStyle::kRadiusMax,
                                           VbeLabelStyle::kRadiusDefault)
                                           .Icon(ui::Icon::RadiusRing);
    CMenuColorPicker radius_color_   = group_.ColorPicker("Radius Color", Color::White(), ui::Icon::Palette);
    CMenuSwitch      vbe_render_     = group_.Switch("VBE Render", false, ui::Icon::Eye);
    CMenuSwitch      particle_notif_ = group_.Switch("Particle Notification", false, ui::Icon::Bell);

    Render::FontHandle font_ = Render::LoadSystemFont(Enum::FontFamily::MuseoSansEx, Enum::FontCreate::AntiAlias);

    CHero                 my_hero_{};
    fx::RangeRingParticle range_ring_{};
    bool                  need_update_particle_ = false;
    bool                  need_update_color_    = false;

public:
    ExampleScript() {
        global_switch_.SetCallback([this] {
            bool off = !global_switch_;
            auto_phase_.Disabled(off);
            custom_radius_.Disabled(off);
            radius_color_.Disabled(off);
            vbe_render_.Disabled(off);
            particle_notif_.Disabled(off);
        }, true);

        custom_radius_.SetCallback([this] {
            need_update_particle_ = true;
            if (global_switch_) {
                radius_color_.Disabled(!Distance{custom_radius_.Get()}.IsPositive());
            }
        }, true);

        radius_color_.SetCallback([this] { need_update_color_ = true; });
    }

    ~ExampleScript() {
        range_ring_.Destroy();
    }

    void OnUpdate() {
        if (!global_switch_) {
            range_ring_.Destroy();
            return;
        }

        if (!my_hero_) {
            my_hero_ = ::dota::Heroes::GetLocal();
            return;
        }

        UpdateCustomRadius();
        RunAutoPhase();
    }

    void OnDraw() {
        if (!global_switch_ || !my_hero_ || !vbe_render_) return;
        if (!my_hero_.IsVisibleToEnemies()) return;

        Vector origin = my_hero_.Pos().ValueOr(Vector{});
        Vector pos = origin.WithZ(origin.z + static_cast<float>(my_hero_.GetHealthBarOffset()));
        if (auto render_pos = Draw::WorldToScreen(pos)) {
            Vec2 text_size = Render::TextSize(font_, VbeLabelStyle::kFontSize, VbeLabelStyle::kLabel);
            Vec2 draw_pos  = {render_pos->x - text_size.x * 0.5f, render_pos->y - VbeLabelStyle::kVerticalOffset};

            Render::Text(font_, VbeLabelStyle::kFontSize, VbeLabelStyle::kLabel, draw_pos + VbeLabelStyle::kShadowOffset, Color::Black());
            Render::Text(font_, VbeLabelStyle::kFontSize, VbeLabelStyle::kLabel, draw_pos, Color::White());
        }
    }

    void OnParticleCreate(const ParticleCreateEvent& data) {
        if (!global_switch_ || !particle_notif_) return;
        if (data.entityForModifiers) {
            [[maybe_unused]] auto unit_name = data.entityForModifiers.Name();
        }
    }

private:
    bool RunAutoPhase() {
        if (!auto_phase_ || !my_hero_.IsRunning()) return false;
        if (auto phase = my_hero_.Item<items::PhaseBoots>(); phase && phase->CanTrigger()) {
            phase->Trigger();
            return true;
        }
        return false;
    }

    void UpdateCustomRadius() {
        Distance rad{custom_radius_.Get()};
        if (!rad.IsPositive() || !my_hero_.IsAlive()) {
            range_ring_.Destroy();
            need_update_particle_ = false;
            return;
        }

        if (!range_ring_) {
            range_ring_.Create(my_hero_, rad, radius_color_.Get());
            need_update_particle_ = false;
            need_update_color_    = false;
        } else {
            if (need_update_particle_) {
                range_ring_.SetRadius(rad);
                need_update_particle_ = false;
            }
            if (need_update_color_) {
                range_ring_.SetColor(radius_color_.Get());
                need_update_color_ = false;
            }
        }
    }
};

DOTA_SCRIPT(ExampleScript)