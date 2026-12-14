#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (materialsystem2).
// Name(E) for schema enums of module 'materialsystem2': include on demand, unused functions cost nothing.

#include "dota/generated/schema_enums_materialsystem2.gen.hpp"
#include <string_view>

namespace dota::schema_enum::materialsystem2 {

constexpr std::string_view Name(BloomBlendMode_t v) noexcept {
    switch (v) {
    case BloomBlendMode_t::BLOOM_BLEND_ADD: return "BLOOM_BLEND_ADD";
    case BloomBlendMode_t::BLOOM_BLEND_SCREEN: return "BLOOM_BLEND_SCREEN";
    case BloomBlendMode_t::BLOOM_BLEND_BLUR: return "BLOOM_BLEND_BLUR";
    }
    return std::string_view{};
}
constexpr std::string_view Name(HorizJustification_e v) noexcept {
    switch (v) {
    case HorizJustification_e::HORIZ_JUSTIFICATION_LEFT: return "HORIZ_JUSTIFICATION_LEFT";
    case HorizJustification_e::HORIZ_JUSTIFICATION_CENTER: return "HORIZ_JUSTIFICATION_CENTER";
    case HorizJustification_e::HORIZ_JUSTIFICATION_RIGHT: return "HORIZ_JUSTIFICATION_RIGHT";
    case HorizJustification_e::HORIZ_JUSTIFICATION_NONE: return "HORIZ_JUSTIFICATION_NONE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(LayoutPositionType_e v) noexcept {
    switch (v) {
    case LayoutPositionType_e::LAYOUTPOSITIONTYPE_VIEWPORT_RELATIVE: return "LAYOUTPOSITIONTYPE_VIEWPORT_RELATIVE";
    case LayoutPositionType_e::LAYOUTPOSITIONTYPE_FRACTIONAL: return "LAYOUTPOSITIONTYPE_FRACTIONAL";
    case LayoutPositionType_e::LAYOUTPOSITIONTYPE_NONE: return "LAYOUTPOSITIONTYPE_NONE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VertJustification_e v) noexcept {
    switch (v) {
    case VertJustification_e::VERT_JUSTIFICATION_TOP: return "VERT_JUSTIFICATION_TOP";
    case VertJustification_e::VERT_JUSTIFICATION_CENTER: return "VERT_JUSTIFICATION_CENTER";
    case VertJustification_e::VERT_JUSTIFICATION_BOTTOM: return "VERT_JUSTIFICATION_BOTTOM";
    case VertJustification_e::VERT_JUSTIFICATION_NONE: return "VERT_JUSTIFICATION_NONE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ViewFadeMode_t v) noexcept {
    switch (v) {
    case ViewFadeMode_t::VIEW_FADE_CONSTANT_COLOR: return "VIEW_FADE_CONSTANT_COLOR";
    case ViewFadeMode_t::VIEW_FADE_MODULATE: return "VIEW_FADE_MODULATE";
    case ViewFadeMode_t::VIEW_FADE_MOD2X: return "VIEW_FADE_MOD2X";
    }
    return std::string_view{};
}

} // namespace dota::schema_enum::materialsystem2
