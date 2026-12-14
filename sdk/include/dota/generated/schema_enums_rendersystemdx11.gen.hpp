#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (rendersystemdx11).

#include <cstdint>

namespace dota::schema_enum::rendersystemdx11 {

enum class InputLayoutVariation_t : uint32_t {
    INPUT_LAYOUT_VARIATION_DEFAULT = 0,
    INPUT_LAYOUT_VARIATION_STREAM1_INSTANCEID = 1,
    INPUT_LAYOUT_VARIATION_STREAM1_INSTANCEID_MORPH_VERT_ID = 2,
    INPUT_LAYOUT_VARIATION_MAX = 3,
};
inline constexpr size_t kInputLayoutVariation_tMemberCount = 4;
static_assert(sizeof(InputLayoutVariation_t) == sizeof(uint32_t), "InputLayoutVariation_t width");

enum class RenderBufferFlags_t : uint32_t {
    RENDER_BUFFER_USAGE_NONE = 0,
    RENDER_BUFFER_USAGE_VERTEX_BUFFER = 1,
    RENDER_BUFFER_USAGE_INDEX_BUFFER = 2,
    RENDER_BUFFER_USAGE_SHADER_RESOURCE = 4,
    RENDER_BUFFER_USAGE_UNORDERED_ACCESS = 8,
    RENDER_BUFFER_BYTEADDRESS_BUFFER = 16,
    RENDER_BUFFER_STRUCTURED_BUFFER = 32,
    RENDER_BUFFER_UAV_DRAW_INDIRECT_ARGS = 256,
    RENDER_BUFFER_ACCELERATION_STRUCTURE = 512,
    RENDER_BUFFER_SHADER_BINDING_TABLE = 1024,
    RENDER_BUFFER_POOL_ALLOCATED = 2048,
    RENDER_BUFFER_USAGE_CONDITIONAL_RENDERING = 4096,
    RENDER_BUFFER_IMMOVABLE_ALLOCATION = 8192,
    RENDER_BUFFER_DYNAMIC_ZERO_COPY = 16384,
};
inline constexpr size_t kRenderBufferFlags_tMemberCount = 14;
static_assert(sizeof(RenderBufferFlags_t) == sizeof(uint32_t), "RenderBufferFlags_t width");

enum class RenderMultisampleType_t : int32_t {
    RENDER_MULTISAMPLE_INVALID = -1,
    RENDER_MULTISAMPLE_NONE = 0,
    RENDER_MULTISAMPLE_2X = 1,
    RENDER_MULTISAMPLE_4X = 2,
    RENDER_MULTISAMPLE_6X = 3,
    RENDER_MULTISAMPLE_8X = 4,
    RENDER_MULTISAMPLE_16X = 5,
    RENDER_MULTISAMPLE_TYPE_COUNT = 6,
};
inline constexpr size_t kRenderMultisampleType_tMemberCount = 8;
static_assert(sizeof(RenderMultisampleType_t) == sizeof(int32_t), "RenderMultisampleType_t width");

enum class RenderPrimitiveType_t : uint32_t {
    RENDER_PRIM_POINTS = 0,
    RENDER_PRIM_LINES = 1,
    RENDER_PRIM_LINES_WITH_ADJACENCY = 2,
    RENDER_PRIM_LINE_STRIP = 3,
    RENDER_PRIM_LINE_STRIP_WITH_ADJACENCY = 4,
    RENDER_PRIM_TRIANGLES = 5,
    RENDER_PRIM_TRIANGLES_WITH_ADJACENCY = 6,
    RENDER_PRIM_TRIANGLE_STRIP = 7,
    RENDER_PRIM_TRIANGLE_STRIP_WITH_ADJACENCY = 8,
    RENDER_PRIM_INSTANCED_QUADS = 9,
    RENDER_PRIM_HETEROGENOUS = 10,
    RENDER_PRIM_COMPUTE_SHADER = 11,
    RENDER_PRIM_MESH_SHADER = 12,
    RENDER_PRIM_TYPE_COUNT = 13,
};
inline constexpr size_t kRenderPrimitiveType_tMemberCount = 14;
static_assert(sizeof(RenderPrimitiveType_t) == sizeof(uint32_t), "RenderPrimitiveType_t width");

enum class RenderSlotType_t : int32_t {
    RENDER_SLOT_INVALID = -1,
    RENDER_SLOT_PER_VERTEX = 0,
    RENDER_SLOT_PER_INSTANCE = 1,
};
inline constexpr size_t kRenderSlotType_tMemberCount = 3;
static_assert(sizeof(RenderSlotType_t) == sizeof(int32_t), "RenderSlotType_t width");

enum class RsComparison_t : uint32_t {
    RS_CMP_NEVER = 0,
    RS_CMP_LESS = 1,
    RS_CMP_EQUAL = 2,
    RS_CMP_LESS_EQUAL = 3,
    RS_CMP_GREATER = 4,
    RS_CMP_NOT_EQUAL = 5,
    RS_CMP_GREATER_EQUAL = 6,
    RS_CMP_ALWAYS = 7,
    RS_CMP_FUNC_MASK = 7,
    RS_CMP_CLOSER_FARTHER_FLAG = 8,
    RS_CMP_CLOSER = 9,
    RS_CMP_CLOSER_EQUAL = 11,
    RS_CMP_FARTHER = 12,
    RS_CMP_FARTHER_EQUAL = 14,
};
inline constexpr size_t kRsComparison_tMemberCount = 14;
static_assert(sizeof(RsComparison_t) == sizeof(uint32_t), "RsComparison_t width");

enum class RsCullMode_t : uint32_t {
    RS_CULL_NONE = 0,
    RS_CULL_BACK = 1,
    RS_CULL_FRONT = 2,
};
inline constexpr size_t kRsCullMode_tMemberCount = 3;
static_assert(sizeof(RsCullMode_t) == sizeof(uint32_t), "RsCullMode_t width");

enum class RsFillMode_t : uint32_t {
    RS_FILL_SOLID = 0,
    RS_FILL_WIREFRAME = 1,
};
inline constexpr size_t kRsFillMode_tMemberCount = 2;
static_assert(sizeof(RsFillMode_t) == sizeof(uint32_t), "RsFillMode_t width");

enum class UpscalerType_t : uint32_t {
    UPSCALER_NONE = 0,
    UPSCALER_AMD_FSR2 = 1,
    UPSCALER_AMD_FSR3 = 2,
    UPSCALER_NVIDIA_DLSS = 3,
    UPSCALER_INTEL_XESS = 4,
    UPSCALER_COUNT = 5,
};
inline constexpr size_t kUpscalerType_tMemberCount = 6;
static_assert(sizeof(UpscalerType_t) == sizeof(uint32_t), "UpscalerType_t width");

} // namespace dota::schema_enum::rendersystemdx11
