#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (resourcesystem).
// Name(E) for schema enums of module 'resourcesystem': include on demand, unused functions cost nothing.

#include "dota/generated/schema_enums_resourcesystem.gen.hpp"
#include <string_view>

namespace dota::schema_enum::resourcesystem {

constexpr std::string_view Name(FuseVariableAccess_t v) noexcept {
    switch (v) {
    case FuseVariableAccess_t::WRITABLE: return "WRITABLE";
    case FuseVariableAccess_t::READ_ONLY: return "READ_ONLY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(FuseVariableType_t v) noexcept {
    switch (v) {
    case FuseVariableType_t::INVALID: return "INVALID";
    case FuseVariableType_t::BOOL: return "BOOL";
    case FuseVariableType_t::INT8: return "INT8";
    case FuseVariableType_t::INT16: return "INT16";
    case FuseVariableType_t::INT32: return "INT32";
    case FuseVariableType_t::UINT8: return "UINT8";
    case FuseVariableType_t::UINT16: return "UINT16";
    case FuseVariableType_t::UINT32: return "UINT32";
    case FuseVariableType_t::FLOAT32: return "FLOAT32";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NoiseStreamModifier_t v) noexcept {
    switch (v) {
    case NoiseStreamModifier_t::NOISE_STREAM_MODIFIER_NONE: return "NOISE_STREAM_MODIFIER_NONE";
    case NoiseStreamModifier_t::NOISE_STREAM_MODIFIER_LINES: return "NOISE_STREAM_MODIFIER_LINES";
    case NoiseStreamModifier_t::NOISE_STREAM_MODIFIER_CLUMPS: return "NOISE_STREAM_MODIFIER_CLUMPS";
    case NoiseStreamModifier_t::NOISE_STREAM_MODIFIER_RINGS: return "NOISE_STREAM_MODIFIER_RINGS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NoiseStreamTurbulence_t v) noexcept {
    switch (v) {
    case NoiseStreamTurbulence_t::NOISE_STREAM_TURB_NONE: return "NOISE_STREAM_TURB_NONE";
    case NoiseStreamTurbulence_t::NOISE_STREAM_TURB_HIGHLIGHT: return "NOISE_STREAM_TURB_HIGHLIGHT";
    case NoiseStreamTurbulence_t::NOISE_STREAM_TURB_FEEDBACK: return "NOISE_STREAM_TURB_FEEDBACK";
    case NoiseStreamTurbulence_t::NOISE_STREAM_TURB_LOOPY: return "NOISE_STREAM_TURB_LOOPY";
    case NoiseStreamTurbulence_t::NOISE_STREAM_TURB_CONTRAST: return "NOISE_STREAM_TURB_CONTRAST";
    case NoiseStreamTurbulence_t::NOISE_STREAM_TURB_ALTERNATE: return "NOISE_STREAM_TURB_ALTERNATE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NoiseStreamType_t v) noexcept {
    switch (v) {
    case NoiseStreamType_t::NOISE_STREAM_TYPE_PERLIN: return "NOISE_STREAM_TYPE_PERLIN";
    case NoiseStreamType_t::NOISE_STREAM_TYPE_SIMPLEX: return "NOISE_STREAM_TYPE_SIMPLEX";
    case NoiseStreamType_t::NOISE_STREAM_TYPE_WORLEY: return "NOISE_STREAM_TYPE_WORLEY";
    case NoiseStreamType_t::NOISE_STREAM_TYPE_CURL: return "NOISE_STREAM_TYPE_CURL";
    case NoiseStreamType_t::NOISE_STREAM_TYPE_NONE: return "NOISE_STREAM_TYPE_NONE";
    }
    return std::string_view{};
}

} // namespace dota::schema_enum::resourcesystem
