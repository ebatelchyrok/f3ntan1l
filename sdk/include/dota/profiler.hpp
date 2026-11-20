#pragma once

#include "dota/detail/abi_autogen.hpp"

namespace dota::CustomNetTables {

inline std::string_view GetString(std::string_view table_name, std::string_view key_name) noexcept {
    return detail::g_Api && detail::g_Api->Schema_ReadNetTableString
               ? detail::g_Api->Schema_ReadNetTableString(table_name, key_name)
               : std::string_view{};
}

inline float GetFloat(std::string_view table_name, std::string_view key_name, float fallback = 0.0f) noexcept {
    return detail::g_Api && detail::g_Api->Schema_ReadNetTableFloat
               ? detail::g_Api->Schema_ReadNetTableFloat(table_name, key_name, fallback)
               : fallback;
}

inline int64_t GetInt(std::string_view table_name, std::string_view key_name, int64_t fallback = 0) noexcept {
    return detail::g_Api && detail::g_Api->Schema_ReadNetTableInt
               ? detail::g_Api->Schema_ReadNetTableInt(table_name, key_name, fallback)
               : fallback;
}

} // namespace dota::CustomNetTables

namespace dota::profiler {

class ScopedZone {
    uint64_t token_ = 0;

public:
    explicit ScopedZone(std::string_view zone_name) noexcept {
        if (detail::g_Api && detail::g_Api->Profiler_BeginZone) {
            token_ = detail::g_Api->Profiler_BeginZone(zone_name);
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

inline bool IsInspectorOpen() noexcept {
    return detail::g_Api && detail::g_Api->DevTools_IsInspectorOpen
               ? detail::g_Api->DevTools_IsInspectorOpen()
               : false;
}

inline void SetInspectorOpen(bool open) noexcept {
    if (detail::g_Api && detail::g_Api->DevTools_SetInspectorOpen) {
        detail::g_Api->DevTools_SetInspectorOpen(open);
    }
}

} // namespace dota::devtools

#define DOTA_CONCAT_INNER(a, b) a##b
#define DOTA_CONCAT(a, b) DOTA_CONCAT_INNER(a, b)

#define DOTA_ZONE_NAMED(name) \
    ::dota::profiler::ScopedZone DOTA_CONCAT(_dota_prof_zone_, __LINE__)(name)

#define DOTA_ZONE_SCOPED() \
    DOTA_ZONE_NAMED(__FUNCSIG__)
