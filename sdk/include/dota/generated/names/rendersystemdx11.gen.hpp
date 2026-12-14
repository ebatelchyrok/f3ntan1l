#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (rendersystemdx11).
// Name(E) for schema enums of module 'rendersystemdx11': include on demand, unused functions cost nothing.

#include "dota/generated/schema_enums_rendersystemdx11.gen.hpp"
#include <string_view>

namespace dota::schema_enum::rendersystemdx11 {

constexpr std::string_view Name(InputLayoutVariation_t v) noexcept {
    switch (v) {
    case InputLayoutVariation_t::INPUT_LAYOUT_VARIATION_DEFAULT: return "INPUT_LAYOUT_VARIATION_DEFAULT";
    case InputLayoutVariation_t::INPUT_LAYOUT_VARIATION_STREAM1_INSTANCEID: return "INPUT_LAYOUT_VARIATION_STREAM1_INSTANCEID";
    case InputLayoutVariation_t::INPUT_LAYOUT_VARIATION_STREAM1_INSTANCEID_MORPH_VERT_ID: return "INPUT_LAYOUT_VARIATION_STREAM1_INSTANCEID_MORPH_VERT_ID";
    case InputLayoutVariation_t::INPUT_LAYOUT_VARIATION_MAX: return "INPUT_LAYOUT_VARIATION_MAX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(RenderBufferFlags_t v) noexcept {
    switch (v) {
    case RenderBufferFlags_t::RENDER_BUFFER_USAGE_NONE: return "RENDER_BUFFER_USAGE_NONE";
    case RenderBufferFlags_t::RENDER_BUFFER_USAGE_VERTEX_BUFFER: return "RENDER_BUFFER_USAGE_VERTEX_BUFFER";
    case RenderBufferFlags_t::RENDER_BUFFER_USAGE_INDEX_BUFFER: return "RENDER_BUFFER_USAGE_INDEX_BUFFER";
    case RenderBufferFlags_t::RENDER_BUFFER_USAGE_SHADER_RESOURCE: return "RENDER_BUFFER_USAGE_SHADER_RESOURCE";
    case RenderBufferFlags_t::RENDER_BUFFER_USAGE_UNORDERED_ACCESS: return "RENDER_BUFFER_USAGE_UNORDERED_ACCESS";
    case RenderBufferFlags_t::RENDER_BUFFER_BYTEADDRESS_BUFFER: return "RENDER_BUFFER_BYTEADDRESS_BUFFER";
    case RenderBufferFlags_t::RENDER_BUFFER_STRUCTURED_BUFFER: return "RENDER_BUFFER_STRUCTURED_BUFFER";
    case RenderBufferFlags_t::RENDER_BUFFER_UAV_DRAW_INDIRECT_ARGS: return "RENDER_BUFFER_UAV_DRAW_INDIRECT_ARGS";
    case RenderBufferFlags_t::RENDER_BUFFER_ACCELERATION_STRUCTURE: return "RENDER_BUFFER_ACCELERATION_STRUCTURE";
    case RenderBufferFlags_t::RENDER_BUFFER_SHADER_BINDING_TABLE: return "RENDER_BUFFER_SHADER_BINDING_TABLE";
    case RenderBufferFlags_t::RENDER_BUFFER_POOL_ALLOCATED: return "RENDER_BUFFER_POOL_ALLOCATED";
    case RenderBufferFlags_t::RENDER_BUFFER_USAGE_CONDITIONAL_RENDERING: return "RENDER_BUFFER_USAGE_CONDITIONAL_RENDERING";
    case RenderBufferFlags_t::RENDER_BUFFER_IMMOVABLE_ALLOCATION: return "RENDER_BUFFER_IMMOVABLE_ALLOCATION";
    case RenderBufferFlags_t::RENDER_BUFFER_DYNAMIC_ZERO_COPY: return "RENDER_BUFFER_DYNAMIC_ZERO_COPY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(RenderMultisampleType_t v) noexcept {
    switch (v) {
    case RenderMultisampleType_t::RENDER_MULTISAMPLE_INVALID: return "RENDER_MULTISAMPLE_INVALID";
    case RenderMultisampleType_t::RENDER_MULTISAMPLE_NONE: return "RENDER_MULTISAMPLE_NONE";
    case RenderMultisampleType_t::RENDER_MULTISAMPLE_2X: return "RENDER_MULTISAMPLE_2X";
    case RenderMultisampleType_t::RENDER_MULTISAMPLE_4X: return "RENDER_MULTISAMPLE_4X";
    case RenderMultisampleType_t::RENDER_MULTISAMPLE_6X: return "RENDER_MULTISAMPLE_6X";
    case RenderMultisampleType_t::RENDER_MULTISAMPLE_8X: return "RENDER_MULTISAMPLE_8X";
    case RenderMultisampleType_t::RENDER_MULTISAMPLE_16X: return "RENDER_MULTISAMPLE_16X";
    case RenderMultisampleType_t::RENDER_MULTISAMPLE_TYPE_COUNT: return "RENDER_MULTISAMPLE_TYPE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(RenderPrimitiveType_t v) noexcept {
    switch (v) {
    case RenderPrimitiveType_t::RENDER_PRIM_POINTS: return "RENDER_PRIM_POINTS";
    case RenderPrimitiveType_t::RENDER_PRIM_LINES: return "RENDER_PRIM_LINES";
    case RenderPrimitiveType_t::RENDER_PRIM_LINES_WITH_ADJACENCY: return "RENDER_PRIM_LINES_WITH_ADJACENCY";
    case RenderPrimitiveType_t::RENDER_PRIM_LINE_STRIP: return "RENDER_PRIM_LINE_STRIP";
    case RenderPrimitiveType_t::RENDER_PRIM_LINE_STRIP_WITH_ADJACENCY: return "RENDER_PRIM_LINE_STRIP_WITH_ADJACENCY";
    case RenderPrimitiveType_t::RENDER_PRIM_TRIANGLES: return "RENDER_PRIM_TRIANGLES";
    case RenderPrimitiveType_t::RENDER_PRIM_TRIANGLES_WITH_ADJACENCY: return "RENDER_PRIM_TRIANGLES_WITH_ADJACENCY";
    case RenderPrimitiveType_t::RENDER_PRIM_TRIANGLE_STRIP: return "RENDER_PRIM_TRIANGLE_STRIP";
    case RenderPrimitiveType_t::RENDER_PRIM_TRIANGLE_STRIP_WITH_ADJACENCY: return "RENDER_PRIM_TRIANGLE_STRIP_WITH_ADJACENCY";
    case RenderPrimitiveType_t::RENDER_PRIM_INSTANCED_QUADS: return "RENDER_PRIM_INSTANCED_QUADS";
    case RenderPrimitiveType_t::RENDER_PRIM_HETEROGENOUS: return "RENDER_PRIM_HETEROGENOUS";
    case RenderPrimitiveType_t::RENDER_PRIM_COMPUTE_SHADER: return "RENDER_PRIM_COMPUTE_SHADER";
    case RenderPrimitiveType_t::RENDER_PRIM_MESH_SHADER: return "RENDER_PRIM_MESH_SHADER";
    case RenderPrimitiveType_t::RENDER_PRIM_TYPE_COUNT: return "RENDER_PRIM_TYPE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(RenderSlotType_t v) noexcept {
    switch (v) {
    case RenderSlotType_t::RENDER_SLOT_INVALID: return "RENDER_SLOT_INVALID";
    case RenderSlotType_t::RENDER_SLOT_PER_VERTEX: return "RENDER_SLOT_PER_VERTEX";
    case RenderSlotType_t::RENDER_SLOT_PER_INSTANCE: return "RENDER_SLOT_PER_INSTANCE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(RsComparison_t v) noexcept {
    switch (v) {
    case RsComparison_t::RS_CMP_NEVER: return "RS_CMP_NEVER";
    case RsComparison_t::RS_CMP_LESS: return "RS_CMP_LESS";
    case RsComparison_t::RS_CMP_EQUAL: return "RS_CMP_EQUAL";
    case RsComparison_t::RS_CMP_LESS_EQUAL: return "RS_CMP_LESS_EQUAL";
    case RsComparison_t::RS_CMP_GREATER: return "RS_CMP_GREATER";
    case RsComparison_t::RS_CMP_NOT_EQUAL: return "RS_CMP_NOT_EQUAL";
    case RsComparison_t::RS_CMP_GREATER_EQUAL: return "RS_CMP_GREATER_EQUAL";
    case RsComparison_t::RS_CMP_ALWAYS: return "RS_CMP_ALWAYS";
    case RsComparison_t::RS_CMP_CLOSER_FARTHER_FLAG: return "RS_CMP_CLOSER_FARTHER_FLAG";
    case RsComparison_t::RS_CMP_CLOSER: return "RS_CMP_CLOSER";
    case RsComparison_t::RS_CMP_CLOSER_EQUAL: return "RS_CMP_CLOSER_EQUAL";
    case RsComparison_t::RS_CMP_FARTHER: return "RS_CMP_FARTHER";
    case RsComparison_t::RS_CMP_FARTHER_EQUAL: return "RS_CMP_FARTHER_EQUAL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(RsCullMode_t v) noexcept {
    switch (v) {
    case RsCullMode_t::RS_CULL_NONE: return "RS_CULL_NONE";
    case RsCullMode_t::RS_CULL_BACK: return "RS_CULL_BACK";
    case RsCullMode_t::RS_CULL_FRONT: return "RS_CULL_FRONT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(RsFillMode_t v) noexcept {
    switch (v) {
    case RsFillMode_t::RS_FILL_SOLID: return "RS_FILL_SOLID";
    case RsFillMode_t::RS_FILL_WIREFRAME: return "RS_FILL_WIREFRAME";
    }
    return std::string_view{};
}
constexpr std::string_view Name(UpscalerType_t v) noexcept {
    switch (v) {
    case UpscalerType_t::UPSCALER_NONE: return "UPSCALER_NONE";
    case UpscalerType_t::UPSCALER_AMD_FSR2: return "UPSCALER_AMD_FSR2";
    case UpscalerType_t::UPSCALER_AMD_FSR3: return "UPSCALER_AMD_FSR3";
    case UpscalerType_t::UPSCALER_NVIDIA_DLSS: return "UPSCALER_NVIDIA_DLSS";
    case UpscalerType_t::UPSCALER_INTEL_XESS: return "UPSCALER_INTEL_XESS";
    case UpscalerType_t::UPSCALER_COUNT: return "UPSCALER_COUNT";
    }
    return std::string_view{};
}

} // namespace dota::schema_enum::rendersystemdx11
