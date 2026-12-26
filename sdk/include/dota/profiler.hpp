#pragma once

#include "dota/detail/abi_autogen.hpp"

#include <source_location>
#include <string_view>

namespace dota::CustomNetTables {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline std::string_view GetString(std::string_view table_name, std::string_view key_name) noexcept {
    return detail::g_Api && detail::g_Api->Schema_ReadNetTableString
               ? detail::g_Api->Schema_ReadNetTableString(table_name, key_name)
               : std::string_view{};
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline float GetFloat(std::string_view table_name, std::string_view key_name, float fallback = 0.0f) noexcept {
    return detail::g_Api && detail::g_Api->Schema_ReadNetTableFloat
               ? detail::g_Api->Schema_ReadNetTableFloat(table_name, key_name, fallback)
               : fallback;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline int64_t GetInt(std::string_view table_name, std::string_view key_name, int64_t fallback = 0) noexcept {
    return detail::g_Api && detail::g_Api->Schema_ReadNetTableInt
               ? detail::g_Api->Schema_ReadNetTableInt(table_name, key_name, fallback)
               : fallback;
}

} // namespace dota::CustomNetTables

namespace dota::profiler {

// RAII profiler zone. `dota::profiler::ScopedZone zone;` names the zone after the
// enclosing function (source_location), `ScopedZone zone{"tick/orbwalk"};` names it
// explicitly. Replaces the DOTA_ZONE_* macros (P1-D4, AGENTS.md section 5).
class ScopedZone {
    uint64_t token_ = 0;

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
public:
    explicit ScopedZone(std::string_view zone_name = {},
                        std::source_location loc = std::source_location::current()) noexcept {
        if (detail::g_Api && detail::g_Api->Profiler_BeginZone) {
            token_ = detail::g_Api->Profiler_BeginZone(
                zone_name.empty() ? std::string_view{loc.function_name()} : zone_name);
        }
    }
    ~ScopedZone() noexcept {
        if (token_ && detail::g_Api && detail::g_Api->Profiler_EndZone) {
            detail::g_Api->Profiler_EndZone(token_);
        }
    }
    ScopedZone(const ScopedZone&) = delete;
    ScopedZone& operator=(const ScopedZone&) = delete;
};

} // namespace dota::profiler

namespace dota::devtools {

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline bool IsInspectorOpen() noexcept {
    return detail::g_Api && detail::g_Api->DevTools_IsInspectorOpen
               ? detail::g_Api->DevTools_IsInspectorOpen()
               : false;
}

// Unit: —
// Thread level: —
// Phase: —
// Price: —
// Source: —
// Since: —
inline void SetInspectorOpen(bool open) noexcept {
    if (detail::g_Api && detail::g_Api->DevTools_SetInspectorOpen) {
        detail::g_Api->DevTools_SetInspectorOpen(open);
    }
}

} // namespace dota::devtools
