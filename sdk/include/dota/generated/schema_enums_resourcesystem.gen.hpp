#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (resourcesystem).

#include <cstdint>

namespace dota::schema_enum::resourcesystem {

enum class FuseVariableAccess_t : uint32_t {
    WRITABLE = 0,
    READ_ONLY = 1,
};
inline constexpr size_t kFuseVariableAccess_tMemberCount = 2;
static_assert(sizeof(FuseVariableAccess_t) == sizeof(uint32_t), "FuseVariableAccess_t width");

enum class FuseVariableType_t : uint32_t {
    INVALID = 0,
    BOOL = 1,
    INT8 = 2,
    INT16 = 3,
    INT32 = 4,
    UINT8 = 5,
    UINT16 = 6,
    UINT32 = 7,
    FLOAT32 = 8,
};
inline constexpr size_t kFuseVariableType_tMemberCount = 9;
static_assert(sizeof(FuseVariableType_t) == sizeof(uint32_t), "FuseVariableType_t width");

enum class NoiseStreamModifier_t : uint32_t {
    NOISE_STREAM_MODIFIER_NONE = 0,
    NOISE_STREAM_MODIFIER_LINES = 1,
    NOISE_STREAM_MODIFIER_CLUMPS = 2,
    NOISE_STREAM_MODIFIER_RINGS = 3,
};
inline constexpr size_t kNoiseStreamModifier_tMemberCount = 4;
static_assert(sizeof(NoiseStreamModifier_t) == sizeof(uint32_t), "NoiseStreamModifier_t width");

enum class NoiseStreamTurbulence_t : uint32_t {
    NOISE_STREAM_TURB_NONE = 0,
    NOISE_STREAM_TURB_HIGHLIGHT = 1,
    NOISE_STREAM_TURB_FEEDBACK = 2,
    NOISE_STREAM_TURB_LOOPY = 3,
    NOISE_STREAM_TURB_CONTRAST = 4,
    NOISE_STREAM_TURB_ALTERNATE = 5,
};
inline constexpr size_t kNoiseStreamTurbulence_tMemberCount = 6;
static_assert(sizeof(NoiseStreamTurbulence_t) == sizeof(uint32_t), "NoiseStreamTurbulence_t width");

enum class NoiseStreamType_t : uint32_t {
    NOISE_STREAM_TYPE_PERLIN = 0,
    NOISE_STREAM_TYPE_SIMPLEX = 1,
    NOISE_STREAM_TYPE_WORLEY = 2,
    NOISE_STREAM_TYPE_CURL = 3,
    NOISE_STREAM_TYPE_NONE = 4,
};
inline constexpr size_t kNoiseStreamType_tMemberCount = 5;
static_assert(sizeof(NoiseStreamType_t) == sizeof(uint32_t), "NoiseStreamType_t width");

} // namespace dota::schema_enum::resourcesystem
