// Minimal fixture for the committed-header fallback path (not a real dump).
#pragma once
#ifndef SDK_GEN_DOTA2_SCHEMA_MANIFEST_HPP
#define SDK_GEN_DOTA2_SCHEMA_MANIFEST_HPP

#include <array>
#include <cstdint>

namespace schema_manifest {

inline constexpr char kDumpTimestamp[] = "2026-01-02T03:04:05";
inline constexpr uint32_t kSchemaDumpId = 0x12345678u;
inline constexpr uint32_t kTotalClasses = 3u;
inline constexpr uint32_t kTotalEnums = 1u;
inline constexpr uint32_t kTotalFields = 9u;

struct ModuleInfo {
  const char *name;
  uint32_t classes;
  uint32_t enums;
};

inline constexpr std::array<ModuleInfo, 3> kModules = {{
    {"client.dll", 2u, 1u},
    {"external.dll", 0u, 0u},
    {"server.dll", 1u, 0u},
}};

inline constexpr uint32_t kModuleCount = 3u;

} // namespace schema_manifest

#endif // SDK_GEN_DOTA2_SCHEMA_MANIFEST_HPP
