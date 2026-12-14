#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (schemasystem).
// Name(E) for schema enums of module 'schemasystem': include on demand, unused functions cost nothing.

#include "dota/generated/schema_enums_schemasystem.gen.hpp"
#include <string_view>

namespace dota::schema_enum::schemasystem {

constexpr std::string_view Name(ThreeState_t v) noexcept {
    switch (v) {
    case ThreeState_t::TRS_FALSE: return "TRS_FALSE";
    case ThreeState_t::TRS_TRUE: return "TRS_TRUE";
    case ThreeState_t::TRS_NONE: return "TRS_NONE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(fieldtype_t v) noexcept {
    switch (v) {
    case fieldtype_t::FIELD_VOID: return "FIELD_VOID";
    case fieldtype_t::FIELD_FLOAT32: return "FIELD_FLOAT32";
    case fieldtype_t::FIELD_STRING: return "FIELD_STRING";
    case fieldtype_t::FIELD_VECTOR: return "FIELD_VECTOR";
    case fieldtype_t::FIELD_QUATERNION: return "FIELD_QUATERNION";
    case fieldtype_t::FIELD_INT32: return "FIELD_INT32";
    case fieldtype_t::FIELD_BOOLEAN: return "FIELD_BOOLEAN";
    case fieldtype_t::FIELD_INT16: return "FIELD_INT16";
    case fieldtype_t::FIELD_CHARACTER: return "FIELD_CHARACTER";
    case fieldtype_t::FIELD_COLOR32: return "FIELD_COLOR32";
    case fieldtype_t::FIELD_EMBEDDED: return "FIELD_EMBEDDED";
    case fieldtype_t::FIELD_CUSTOM: return "FIELD_CUSTOM";
    case fieldtype_t::FIELD_CLASSPTR: return "FIELD_CLASSPTR";
    case fieldtype_t::FIELD_EHANDLE: return "FIELD_EHANDLE";
    case fieldtype_t::FIELD_POSITION_VECTOR: return "FIELD_POSITION_VECTOR";
    case fieldtype_t::FIELD_TIME: return "FIELD_TIME";
    case fieldtype_t::FIELD_TICK: return "FIELD_TICK";
    case fieldtype_t::FIELD_SOUNDNAME: return "FIELD_SOUNDNAME";
    case fieldtype_t::FIELD_INPUT: return "FIELD_INPUT";
    case fieldtype_t::FIELD_FUNCTION: return "FIELD_FUNCTION";
    case fieldtype_t::FIELD_VMATRIX: return "FIELD_VMATRIX";
    case fieldtype_t::FIELD_xxxAvail1: return "FIELD_xxxAvail1";
    case fieldtype_t::FIELD_xxxAvail2: return "FIELD_xxxAvail2";
    case fieldtype_t::FIELD_INTERVAL: return "FIELD_INTERVAL";
    case fieldtype_t::FIELD_UNUSED: return "FIELD_UNUSED";
    case fieldtype_t::FIELD_VECTOR2D: return "FIELD_VECTOR2D";
    case fieldtype_t::FIELD_INT64: return "FIELD_INT64";
    case fieldtype_t::FIELD_VECTOR4D: return "FIELD_VECTOR4D";
    case fieldtype_t::FIELD_RESOURCE: return "FIELD_RESOURCE";
    case fieldtype_t::FIELD_TYPEUNKNOWN: return "FIELD_TYPEUNKNOWN";
    case fieldtype_t::FIELD_CSTRING: return "FIELD_CSTRING";
    case fieldtype_t::FIELD_HSCRIPT: return "FIELD_HSCRIPT";
    case fieldtype_t::FIELD_VARIANT: return "FIELD_VARIANT";
    case fieldtype_t::FIELD_UINT64: return "FIELD_UINT64";
    case fieldtype_t::FIELD_FLOAT64: return "FIELD_FLOAT64";
    case fieldtype_t::FIELD_POSITIVEINTEGER_OR_NULL: return "FIELD_POSITIVEINTEGER_OR_NULL";
    case fieldtype_t::FIELD_HSCRIPT_NEW_INSTANCE: return "FIELD_HSCRIPT_NEW_INSTANCE";
    case fieldtype_t::FIELD_UINT32: return "FIELD_UINT32";
    case fieldtype_t::FIELD_UTLSTRINGTOKEN: return "FIELD_UTLSTRINGTOKEN";
    case fieldtype_t::FIELD_QANGLE: return "FIELD_QANGLE";
    case fieldtype_t::FIELD_NETWORK_ORIGIN_CELL_QUANTIZED_VECTOR: return "FIELD_NETWORK_ORIGIN_CELL_QUANTIZED_VECTOR";
    case fieldtype_t::FIELD_HMATERIAL: return "FIELD_HMATERIAL";
    case fieldtype_t::FIELD_HMODEL: return "FIELD_HMODEL";
    case fieldtype_t::FIELD_NETWORK_QUANTIZED_VECTOR: return "FIELD_NETWORK_QUANTIZED_VECTOR";
    case fieldtype_t::FIELD_NETWORK_QUANTIZED_FLOAT: return "FIELD_NETWORK_QUANTIZED_FLOAT";
    case fieldtype_t::FIELD_DIRECTION_VECTOR_WORLDSPACE: return "FIELD_DIRECTION_VECTOR_WORLDSPACE";
    case fieldtype_t::FIELD_QANGLE_WORLDSPACE: return "FIELD_QANGLE_WORLDSPACE";
    case fieldtype_t::FIELD_QUATERNION_WORLDSPACE: return "FIELD_QUATERNION_WORLDSPACE";
    case fieldtype_t::FIELD_HSCRIPT_LIGHTBINDING: return "FIELD_HSCRIPT_LIGHTBINDING";
    case fieldtype_t::FIELD_V8_VALUE: return "FIELD_V8_VALUE";
    case fieldtype_t::FIELD_V8_OBJECT: return "FIELD_V8_OBJECT";
    case fieldtype_t::FIELD_V8_ARRAY: return "FIELD_V8_ARRAY";
    case fieldtype_t::FIELD_V8_CALLBACK_INFO: return "FIELD_V8_CALLBACK_INFO";
    case fieldtype_t::FIELD_UTLSTRING: return "FIELD_UTLSTRING";
    case fieldtype_t::FIELD_NETWORK_ORIGIN_CELL_QUANTIZED_POSITION_VECTOR: return "FIELD_NETWORK_ORIGIN_CELL_QUANTIZED_POSITION_VECTOR";
    case fieldtype_t::FIELD_HRENDERTEXTURE: return "FIELD_HRENDERTEXTURE";
    case fieldtype_t::FIELD_HPARTICLESYSTEMDEFINITION: return "FIELD_HPARTICLESYSTEMDEFINITION";
    case fieldtype_t::FIELD_UINT8: return "FIELD_UINT8";
    case fieldtype_t::FIELD_UINT16: return "FIELD_UINT16";
    case fieldtype_t::FIELD_CTRANSFORM: return "FIELD_CTRANSFORM";
    case fieldtype_t::FIELD_CTRANSFORM_WORLDSPACE: return "FIELD_CTRANSFORM_WORLDSPACE";
    case fieldtype_t::FIELD_HPOSTPROCESSING: return "FIELD_HPOSTPROCESSING";
    case fieldtype_t::FIELD_MATRIX3X4: return "FIELD_MATRIX3X4";
    case fieldtype_t::FIELD_SHIM: return "FIELD_SHIM";
    case fieldtype_t::FIELD_CMOTIONTRANSFORM: return "FIELD_CMOTIONTRANSFORM";
    case fieldtype_t::FIELD_CMOTIONTRANSFORM_WORLDSPACE: return "FIELD_CMOTIONTRANSFORM_WORLDSPACE";
    case fieldtype_t::FIELD_ATTACHMENT_HANDLE: return "FIELD_ATTACHMENT_HANDLE";
    case fieldtype_t::FIELD_AMMO_INDEX: return "FIELD_AMMO_INDEX";
    case fieldtype_t::FIELD_CONDITION_ID: return "FIELD_CONDITION_ID";
    case fieldtype_t::DEPRECATED_FIELD_AI_SCHEDULE_BITS: return "DEPRECATED_FIELD_AI_SCHEDULE_BITS";
    case fieldtype_t::FIELD_MODIFIER_HANDLE: return "FIELD_MODIFIER_HANDLE";
    case fieldtype_t::FIELD_ROTATION_VECTOR: return "FIELD_ROTATION_VECTOR";
    case fieldtype_t::FIELD_ROTATION_VECTOR_WORLDSPACE: return "FIELD_ROTATION_VECTOR_WORLDSPACE";
    case fieldtype_t::FIELD_HVDATA: return "FIELD_HVDATA";
    case fieldtype_t::FIELD_SCALE32: return "FIELD_SCALE32";
    case fieldtype_t::FIELD_STRING_AND_TOKEN: return "FIELD_STRING_AND_TOKEN";
    case fieldtype_t::FIELD_ENGINE_TIME: return "FIELD_ENGINE_TIME";
    case fieldtype_t::FIELD_ENGINE_TICK: return "FIELD_ENGINE_TICK";
    case fieldtype_t::FIELD_WORLD_GROUP_ID: return "FIELD_WORLD_GROUP_ID";
    case fieldtype_t::FIELD_GLOBALSYMBOL: return "FIELD_GLOBALSYMBOL";
    case fieldtype_t::FIELD_HNMGRAPHDEFINITION: return "FIELD_HNMGRAPHDEFINITION";
    case fieldtype_t::FIELD_NETWORK_QUANTIZED_VECTORWS: return "FIELD_NETWORK_QUANTIZED_VECTORWS";
    case fieldtype_t::FIELD_NETWORK_ORIGIN_CELL_QUANTIZED_VECTORWS: return "FIELD_NETWORK_ORIGIN_CELL_QUANTIZED_VECTORWS";
    case fieldtype_t::FIELD_TYPECOUNT: return "FIELD_TYPECOUNT";
    }
    return std::string_view{};
}

} // namespace dota::schema_enum::schemasystem
