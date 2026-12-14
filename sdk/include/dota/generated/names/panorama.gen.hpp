#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (panorama).
// Name(E) for schema enums of module 'panorama': include on demand, unused functions cost nothing.

#include "dota/generated/schema_enums_panorama.gen.hpp"
#include <string_view>

namespace dota::schema_enum::panorama {

constexpr std::string_view Name(ELayoutNodeType v) noexcept {
    switch (v) {
    case ELayoutNodeType::ROOT: return "ROOT";
    case ELayoutNodeType::STYLES: return "STYLES";
    case ELayoutNodeType::SCRIPT_BODY: return "SCRIPT_BODY";
    case ELayoutNodeType::SCRIPTS: return "SCRIPTS";
    case ELayoutNodeType::SNIPPETS: return "SNIPPETS";
    case ELayoutNodeType::INCLUDE: return "INCLUDE";
    case ELayoutNodeType::SNIPPET: return "SNIPPET";
    case ELayoutNodeType::PANEL: return "PANEL";
    case ELayoutNodeType::PANEL_ATTRIBUTE: return "PANEL_ATTRIBUTE";
    case ELayoutNodeType::PANEL_ATTRIBUTE_VALUE: return "PANEL_ATTRIBUTE_VALUE";
    case ELayoutNodeType::REFERENCE_CONTENT: return "REFERENCE_CONTENT";
    case ELayoutNodeType::REFERENCE_COMPILED: return "REFERENCE_COMPILED";
    case ELayoutNodeType::REFERENCE_PASSTHROUGH: return "REFERENCE_PASSTHROUGH";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EStyleNodeType v) noexcept {
    switch (v) {
    case EStyleNodeType::ROOT: return "ROOT";
    case EStyleNodeType::EXPRESSION: return "EXPRESSION";
    case EStyleNodeType::PROPERTY: return "PROPERTY";
    case EStyleNodeType::DEFINE: return "DEFINE";
    case EStyleNodeType::IMPORT: return "IMPORT";
    case EStyleNodeType::KEYFRAMES: return "KEYFRAMES";
    case EStyleNodeType::KEYFRAME_SELECTOR: return "KEYFRAME_SELECTOR";
    case EStyleNodeType::STYLE_SELECTOR: return "STYLE_SELECTOR";
    case EStyleNodeType::WHITESPACE: return "WHITESPACE";
    case EStyleNodeType::EXPRESSION_TEXT: return "EXPRESSION_TEXT";
    case EStyleNodeType::EXPRESSION_URL: return "EXPRESSION_URL";
    case EStyleNodeType::EXPRESSION_CONCAT: return "EXPRESSION_CONCAT";
    case EStyleNodeType::REFERENCE_CONTENT: return "REFERENCE_CONTENT";
    case EStyleNodeType::REFERENCE_COMPILED: return "REFERENCE_COMPILED";
    case EStyleNodeType::REFERENCE_PASSTHROUGH: return "REFERENCE_PASSTHROUGH";
    case EStyleNodeType::REFERENCE_PANEL: return "REFERENCE_PANEL";
    case EStyleNodeType::COMPILER_CONDITIONAL: return "COMPILER_CONDITIONAL";
    }
    return std::string_view{};
}

} // namespace dota::schema_enum::panorama
