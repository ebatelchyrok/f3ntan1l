#pragma once

#include "dota/detail/spaces_types.hpp"
#include "dota/detail/abi_autogen.hpp"

#include <optional>

// WAVE3-REMOVE (plan_v3 B2-1): static clock surface stays for this wave;
// level contexts (dota::ctx::*) replace it in wave 3 — do not extend it,
// do not remove it here. Use is deprecated: new code takes a context.
namespace dota::Clocks {

[[deprecated("Legacy static clock (SAM-198): use GameRules::GetGameTime() "
             "or ctx time instead; removal in V3-24, see docs/api_migration.md")]]
inline GameTime Game() noexcept {
    return GameTime(detail::g_Api && detail::g_Api->GameRules_GetGameTime
                        ? detail::g_Api->GameRules_GetGameTime()
                        : 0.0f);
}

[[deprecated("Legacy static clock (SAM-198): use pool clock verbs "
             "(Clock_GetEngineTime) instead; removal in V3-24, see "
             "docs/api_migration.md")]]
inline EngineTime Engine() noexcept {
    return EngineTime(detail::g_Api && detail::g_Api->Clock_GetEngineTime
                          ? detail::g_Api->Clock_GetEngineTime()
                          : 0.0f);
}

[[deprecated("Legacy static clock (SAM-198): use pool clock verbs "
             "(Clock_GetRealTime) instead; removal in V3-24, see "
             "docs/api_migration.md")]]
inline RealTime Real() noexcept {
    return RealTime(detail::g_Api && detail::g_Api->Clock_GetRealTime
                        ? detail::g_Api->Clock_GetRealTime()
                        : 0.0f);
}

} // namespace dota::Clocks

namespace dota::Project {

inline std::optional<ScreenPos> ToScreen(WorldPos wp) noexcept {
    if (!detail::g_Api || !detail::g_Api->Render_WorldToScreen) return std::nullopt;
    ScreenPoint sp = detail::g_Api->Render_WorldToScreen(Vec3{wp.x, wp.y, wp.z});
    if (!sp.visible) return std::nullopt;
    return ScreenPos{sp.pos.x, sp.pos.y};
}

inline WorldPos ToWorld(MinimapPos mp) noexcept {
    if (!detail::g_Api || !detail::g_Api->Gui_MinimapToWorld) return {};
    Vec3 w = detail::g_Api->Gui_MinimapToWorld(Vec2{mp.x, mp.y});
    return WorldPos{w.x, w.y, w.z};
}

inline MinimapPos ToMinimap(WorldPos wp) noexcept {
    if (!detail::g_Api || !detail::g_Api->Gui_WorldToMinimap) return {};
    Vec2 m = detail::g_Api->Gui_WorldToMinimap(Vec3{wp.x, wp.y, wp.z});
    return MinimapPos{m.x, m.y};
}

} // namespace dota::Project
