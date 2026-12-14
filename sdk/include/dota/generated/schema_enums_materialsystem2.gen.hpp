#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (materialsystem2).

#include <cstdint>

namespace dota::schema_enum::materialsystem2 {

enum class BloomBlendMode_t : uint32_t {
    BLOOM_BLEND_ADD = 0,
    BLOOM_BLEND_SCREEN = 1,
    BLOOM_BLEND_BLUR = 2,
};
inline constexpr size_t kBloomBlendMode_tMemberCount = 3;
static_assert(sizeof(BloomBlendMode_t) == sizeof(uint32_t), "BloomBlendMode_t width");

enum class HorizJustification_e : uint32_t {
    HORIZ_JUSTIFICATION_LEFT = 0,
    HORIZ_JUSTIFICATION_CENTER = 1,
    HORIZ_JUSTIFICATION_RIGHT = 2,
    HORIZ_JUSTIFICATION_NONE = 3,
};
inline constexpr size_t kHorizJustification_eMemberCount = 4;
static_assert(sizeof(HorizJustification_e) == sizeof(uint32_t), "HorizJustification_e width");

enum class LayoutPositionType_e : uint32_t {
    LAYOUTPOSITIONTYPE_VIEWPORT_RELATIVE = 0,
    LAYOUTPOSITIONTYPE_FRACTIONAL = 1,
    LAYOUTPOSITIONTYPE_NONE = 2,
};
inline constexpr size_t kLayoutPositionType_eMemberCount = 3;
static_assert(sizeof(LayoutPositionType_e) == sizeof(uint32_t), "LayoutPositionType_e width");

enum class VertJustification_e : uint32_t {
    VERT_JUSTIFICATION_TOP = 0,
    VERT_JUSTIFICATION_CENTER = 1,
    VERT_JUSTIFICATION_BOTTOM = 2,
    VERT_JUSTIFICATION_NONE = 3,
};
inline constexpr size_t kVertJustification_eMemberCount = 4;
static_assert(sizeof(VertJustification_e) == sizeof(uint32_t), "VertJustification_e width");

enum class ViewFadeMode_t : uint32_t {
    VIEW_FADE_CONSTANT_COLOR = 0,
    VIEW_FADE_MODULATE = 1,
    VIEW_FADE_MOD2X = 2,
};
inline constexpr size_t kViewFadeMode_tMemberCount = 3;
static_assert(sizeof(ViewFadeMode_t) == sizeof(uint32_t), "ViewFadeMode_t width");

} // namespace dota::schema_enum::materialsystem2
