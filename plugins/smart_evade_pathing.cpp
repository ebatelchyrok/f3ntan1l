#include <dota/omni.hpp>

#include <algorithm>

using namespace dota;
using namespace dota::literals;

namespace {

struct EvadeVisualStyle {
    static constexpr Distance kFallbackPadding  = 32_u;
    static constexpr float    kRectDiameterMul  = 2.0f;
    static constexpr float    kOutlineThickness = 2.5f;
};

} // namespace

class SmartEvadePathing {
    gfx::WorldPolygon combined_danger_{};

public:
    void OnLinearProjectileCreate(const LinearProjectileEvent& proj) {
        ::dota::profiler::ScopedZone profile_zone;
        CHero me = ::dota::Heroes::GetLocal();
        if (proj.source && me && proj.source.IsSameTeam(me)) return;

        Distance hull_pad = me ? me.HullRadius().ValueOr(
                                          EvadeVisualStyle::kFallbackPadding)
                                  : EvadeVisualStyle::kFallbackPadding;
        Vector end_pos = proj.origin.Extend2D(proj.origin + proj.velocity, proj.max_dist);
        float fly_time = proj.max_dist / (std::max)(1.0f, proj.max_speed);

        nav::AddSegmentBlocker(proj.origin, end_pos, proj.fow_radius + hull_pad.units, fly_time);
        combined_danger_ = combined_danger_.UnionWith(
            gfx::WorldPolygon::FromRect(proj.origin, end_pos, proj.fow_radius * EvadeVisualStyle::kRectDiameterMul));
    }

    InterceptFlow OnPrepareUnitOrders(InterceptContext<net::StructuredOrder>& ctx) {
        const auto& ord = ctx.Data();
        if (ord.order == Enum::UnitOrder::MoveToPosition && combined_danger_.Contains2D(ord.position)) {
            auto path = nav::FindSafePath(::dota::Heroes::GetLocal(), ord.position);
            if (!path.empty()) {
                ctx.Mutate().position = path.front();
            }
        }
        return ctx.State();
    }

    void OnDraw() {
        combined_danger_.Draw3D(Color::DangerOutline(), Color::DangerFill(), EvadeVisualStyle::kOutlineThickness);
    }
};

DOTA_SCRIPT(SmartEvadePathing)