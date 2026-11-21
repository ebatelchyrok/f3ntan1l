// Minimal fixture for the committed globals fallback path.
#pragma once
#ifndef SDK_GEN_DOTA2_GLOBALS_HPP
#define SDK_GEN_DOTA2_GLOBALS_HPP

#include <cstdint>

namespace globals {

namespace detail {

inline uintptr_t resolve_rip_cached(uintptr_t &cache) noexcept { return cache; }

} // namespace detail

namespace client {

inline uintptr_t resolve_dwViewRender() noexcept;
inline uintptr_t resolve_dwViewRender() noexcept { return 0; }

} // namespace client

namespace server {

inline uintptr_t resolve_dwGameRules() noexcept { return 0; }

} // namespace server

} // namespace globals

#endif // SDK_GEN_DOTA2_GLOBALS_HPP
