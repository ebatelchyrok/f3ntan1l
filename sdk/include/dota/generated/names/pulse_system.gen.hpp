#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (pulse_system).
// Name(E) for schema enums of module 'pulse_system': include on demand, unused functions cost nothing.

#include "dota/generated/schema_enums_pulse_system.gen.hpp"
#include <string_view>

namespace dota::schema_enum::pulse_system {

constexpr std::string_view Name(EPulseGraphExecutionHistoryFlag v) noexcept {
    switch (v) {
    case EPulseGraphExecutionHistoryFlag::NO_FLAGS: return "NO_FLAGS";
    case EPulseGraphExecutionHistoryFlag::CURSOR_ADD_TAG: return "CURSOR_ADD_TAG";
    case EPulseGraphExecutionHistoryFlag::CURSOR_REMOVE_TAG: return "CURSOR_REMOVE_TAG";
    case EPulseGraphExecutionHistoryFlag::CURSOR_RETIRED: return "CURSOR_RETIRED";
    case EPulseGraphExecutionHistoryFlag::CURSOR_CREATE_CHILD: return "CURSOR_CREATE_CHILD";
    case EPulseGraphExecutionHistoryFlag::REQUIREMENT_PASS: return "REQUIREMENT_PASS";
    case EPulseGraphExecutionHistoryFlag::REQUIREMENT_FAIL: return "REQUIREMENT_FAIL";
    case EPulseGraphExecutionHistoryFlag::CALL_TO_PULSE: return "CALL_TO_PULSE";
    case EPulseGraphExecutionHistoryFlag::INTERNAL_CALL_TO_PULSE: return "INTERNAL_CALL_TO_PULSE";
    case EPulseGraphExecutionHistoryFlag::RETURN: return "RETURN";
    case EPulseGraphExecutionHistoryFlag::RECORD_NEXT_SEQ_POINT: return "RECORD_NEXT_SEQ_POINT";
    case EPulseGraphExecutionHistoryFlag::CURSOR_MAX_INSTRUCTIONS: return "CURSOR_MAX_INSTRUCTIONS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PulseApiFeature_t v) noexcept {
    switch (v) {
    case PulseApiFeature_t::AF_NONE: return "AF_NONE";
    case PulseApiFeature_t::AF_ENTITIES: return "AF_ENTITIES";
    case PulseApiFeature_t::AF_PANORAMA: return "AF_PANORAMA";
    case PulseApiFeature_t::AF_PARTICLES: return "AF_PARTICLES";
    case PulseApiFeature_t::AF_FAKE_ENTITIES: return "AF_FAKE_ENTITIES";
    case PulseApiFeature_t::AF_SELECTORS_WITHOUT_REQUIREMENTS: return "AF_SELECTORS_WITHOUT_REQUIREMENTS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PulseBestOutflowRules_t v) noexcept {
    switch (v) {
    case PulseBestOutflowRules_t::SORT_BY_NUMBER_OF_VALID_CRITERIA: return "SORT_BY_NUMBER_OF_VALID_CRITERIA";
    case PulseBestOutflowRules_t::SORT_BY_OUTFLOW_INDEX: return "SORT_BY_OUTFLOW_INDEX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PulseCursorCancelPriority_t v) noexcept {
    switch (v) {
    case PulseCursorCancelPriority_t::None: return "None";
    case PulseCursorCancelPriority_t::CancelOnSucceeded: return "CancelOnSucceeded";
    case PulseCursorCancelPriority_t::SoftCancel: return "SoftCancel";
    case PulseCursorCancelPriority_t::HardCancel: return "HardCancel";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PulseCursorWakePriority_t v) noexcept {
    switch (v) {
    case PulseCursorWakePriority_t::WakeElegantly: return "WakeElegantly";
    case PulseCursorWakePriority_t::WakeImmediate: return "WakeImmediate";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PulseDomainValueType_t v) noexcept {
    switch (v) {
    case PulseDomainValueType_t::INVALID: return "INVALID";
    case PulseDomainValueType_t::ENTITY_NAME: return "ENTITY_NAME";
    case PulseDomainValueType_t::PANEL_ID: return "PANEL_ID";
    case PulseDomainValueType_t::COUNT: return "COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PulseDurationStringFormat_t v) noexcept {
    switch (v) {
    case PulseDurationStringFormat_t::MM_SS_LEADING_ZERO: return "MM_SS_LEADING_ZERO";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PulseInstructionCode_t v) noexcept {
    switch (v) {
    case PulseInstructionCode_t::INVALID: return "INVALID";
    case PulseInstructionCode_t::IMMEDIATE_HALT: return "IMMEDIATE_HALT";
    case PulseInstructionCode_t::RETURN_VOID: return "RETURN_VOID";
    case PulseInstructionCode_t::RETURN_VALUE: return "RETURN_VALUE";
    case PulseInstructionCode_t::LOOP_BREAK: return "LOOP_BREAK";
    case PulseInstructionCode_t::NOP: return "NOP";
    case PulseInstructionCode_t::JUMP: return "JUMP";
    case PulseInstructionCode_t::JUMP_COND: return "JUMP_COND";
    case PulseInstructionCode_t::CHUNK_LEAP: return "CHUNK_LEAP";
    case PulseInstructionCode_t::CHUNK_LEAP_COND: return "CHUNK_LEAP_COND";
    case PulseInstructionCode_t::PULSE_CALL_SYNC: return "PULSE_CALL_SYNC";
    case PulseInstructionCode_t::PULSE_CALL_ASYNC_FIRE: return "PULSE_CALL_ASYNC_FIRE";
    case PulseInstructionCode_t::CREATE_CHILD_CURSOR_OUTFLOW: return "CREATE_CHILD_CURSOR_OUTFLOW";
    case PulseInstructionCode_t::CELL_INVOKE: return "CELL_INVOKE";
    case PulseInstructionCode_t::LIBRARY_INVOKE: return "LIBRARY_INVOKE";
    case PulseInstructionCode_t::BROADCAST_INVOKE: return "BROADCAST_INVOKE";
    case PulseInstructionCode_t::SET_VAR: return "SET_VAR";
    case PulseInstructionCode_t::GET_VAR: return "GET_VAR";
    case PulseInstructionCode_t::GET_VAR_DETACH: return "GET_VAR_DETACH";
    case PulseInstructionCode_t::DETACH_REGISTER: return "DETACH_REGISTER";
    case PulseInstructionCode_t::SET_VAR_ARRAY_ELEMENT_1D: return "SET_VAR_ARRAY_ELEMENT_1D";
    case PulseInstructionCode_t::SET_VAR_OBSERVABLE: return "SET_VAR_OBSERVABLE";
    case PulseInstructionCode_t::GET_CONST: return "GET_CONST";
    case PulseInstructionCode_t::GET_ARRAY_ELEMENT: return "GET_ARRAY_ELEMENT";
    case PulseInstructionCode_t::GET_DOMAIN_VALUE: return "GET_DOMAIN_VALUE";
    case PulseInstructionCode_t::COPY: return "COPY";
    case PulseInstructionCode_t::NOT: return "NOT";
    case PulseInstructionCode_t::NEGATE: return "NEGATE";
    case PulseInstructionCode_t::ADD: return "ADD";
    case PulseInstructionCode_t::SUB: return "SUB";
    case PulseInstructionCode_t::MUL: return "MUL";
    case PulseInstructionCode_t::DIV: return "DIV";
    case PulseInstructionCode_t::MOD: return "MOD";
    case PulseInstructionCode_t::LT: return "LT";
    case PulseInstructionCode_t::LTE: return "LTE";
    case PulseInstructionCode_t::EQ: return "EQ";
    case PulseInstructionCode_t::NE: return "NE";
    case PulseInstructionCode_t::AND: return "AND";
    case PulseInstructionCode_t::OR: return "OR";
    case PulseInstructionCode_t::SCALE: return "SCALE";
    case PulseInstructionCode_t::SCALE_INV: return "SCALE_INV";
    case PulseInstructionCode_t::ELEMENT_ACCESS: return "ELEMENT_ACCESS";
    case PulseInstructionCode_t::CONVERT_VALUE: return "CONVERT_VALUE";
    case PulseInstructionCode_t::REINTERPRET_INSTANCE: return "REINTERPRET_INSTANCE";
    case PulseInstructionCode_t::GET_BLACKBOARD_REFERENCE: return "GET_BLACKBOARD_REFERENCE";
    case PulseInstructionCode_t::SET_BLACKBOARD_REFERENCE: return "SET_BLACKBOARD_REFERENCE";
    case PulseInstructionCode_t::GET_TEMPVAR: return "GET_TEMPVAR";
    case PulseInstructionCode_t::SET_TEMPVAR: return "SET_TEMPVAR";
    case PulseInstructionCode_t::SET_TEMPVAR_OBSERVABLE: return "SET_TEMPVAR_OBSERVABLE";
    case PulseInstructionCode_t::BIND_LAMBDA: return "BIND_LAMBDA";
    case PulseInstructionCode_t::LAST_SERIALIZED_CODE: return "LAST_SERIALIZED_CODE";
    case PulseInstructionCode_t::NEGATE_INT: return "NEGATE_INT";
    case PulseInstructionCode_t::NEGATE_FLOAT: return "NEGATE_FLOAT";
    case PulseInstructionCode_t::NEGATE_VEC2: return "NEGATE_VEC2";
    case PulseInstructionCode_t::NEGATE_VEC3: return "NEGATE_VEC3";
    case PulseInstructionCode_t::NEGATE_VEC4: return "NEGATE_VEC4";
    case PulseInstructionCode_t::ADD_INT: return "ADD_INT";
    case PulseInstructionCode_t::ADD_FLOAT: return "ADD_FLOAT";
    case PulseInstructionCode_t::ADD_STRING: return "ADD_STRING";
    case PulseInstructionCode_t::ADD_VEC2: return "ADD_VEC2";
    case PulseInstructionCode_t::ADD_VEC3: return "ADD_VEC3";
    case PulseInstructionCode_t::ADD_VEC3WS_VEC3: return "ADD_VEC3WS_VEC3";
    case PulseInstructionCode_t::ADD_VEC3_VEC3WS: return "ADD_VEC3_VEC3WS";
    case PulseInstructionCode_t::ADD_VEC4: return "ADD_VEC4";
    case PulseInstructionCode_t::ADD_GAMETIME_FLOAT: return "ADD_GAMETIME_FLOAT";
    case PulseInstructionCode_t::ADD_FLOAT_GAMETIME: return "ADD_FLOAT_GAMETIME";
    case PulseInstructionCode_t::SUB_INT: return "SUB_INT";
    case PulseInstructionCode_t::SUB_FLOAT: return "SUB_FLOAT";
    case PulseInstructionCode_t::SUB_VEC2: return "SUB_VEC2";
    case PulseInstructionCode_t::SUB_VEC3: return "SUB_VEC3";
    case PulseInstructionCode_t::SUB_VEC3WS_VEC3: return "SUB_VEC3WS_VEC3";
    case PulseInstructionCode_t::SUB_VEC3WS_VEC3WS: return "SUB_VEC3WS_VEC3WS";
    case PulseInstructionCode_t::SUB_VEC4: return "SUB_VEC4";
    case PulseInstructionCode_t::SUB_GAMETIME_FLOAT: return "SUB_GAMETIME_FLOAT";
    case PulseInstructionCode_t::SUB_GAMETIME: return "SUB_GAMETIME";
    case PulseInstructionCode_t::MUL_INT: return "MUL_INT";
    case PulseInstructionCode_t::MUL_FLOAT: return "MUL_FLOAT";
    case PulseInstructionCode_t::DIV_FLOAT: return "DIV_FLOAT";
    case PulseInstructionCode_t::MOD_INT: return "MOD_INT";
    case PulseInstructionCode_t::MOD_FLOAT: return "MOD_FLOAT";
    case PulseInstructionCode_t::LT_INT: return "LT_INT";
    case PulseInstructionCode_t::LT_FLOAT: return "LT_FLOAT";
    case PulseInstructionCode_t::LT_GAMETIME: return "LT_GAMETIME";
    case PulseInstructionCode_t::LTE_INT: return "LTE_INT";
    case PulseInstructionCode_t::LTE_FLOAT: return "LTE_FLOAT";
    case PulseInstructionCode_t::LTE_GAMETIME: return "LTE_GAMETIME";
    case PulseInstructionCode_t::EQ_BOOL: return "EQ_BOOL";
    case PulseInstructionCode_t::NE_BOOL: return "NE_BOOL";
    case PulseInstructionCode_t::EQ_INT: return "EQ_INT";
    case PulseInstructionCode_t::NE_INT: return "NE_INT";
    case PulseInstructionCode_t::EQ_FLOAT: return "EQ_FLOAT";
    case PulseInstructionCode_t::NE_FLOAT: return "NE_FLOAT";
    case PulseInstructionCode_t::EQ_STRING: return "EQ_STRING";
    case PulseInstructionCode_t::NE_STRING: return "NE_STRING";
    case PulseInstructionCode_t::EQ_VEC2: return "EQ_VEC2";
    case PulseInstructionCode_t::NE_VEC2: return "NE_VEC2";
    case PulseInstructionCode_t::EQ_VEC3: return "EQ_VEC3";
    case PulseInstructionCode_t::NE_VEC3: return "NE_VEC3";
    case PulseInstructionCode_t::EQ_QANGLE: return "EQ_QANGLE";
    case PulseInstructionCode_t::NE_QANGLE: return "NE_QANGLE";
    case PulseInstructionCode_t::EQ_VEC3WS: return "EQ_VEC3WS";
    case PulseInstructionCode_t::NE_VEC3WS: return "NE_VEC3WS";
    case PulseInstructionCode_t::EQ_VEC4: return "EQ_VEC4";
    case PulseInstructionCode_t::NE_VEC4: return "NE_VEC4";
    case PulseInstructionCode_t::EQ_TRANSFORM: return "EQ_TRANSFORM";
    case PulseInstructionCode_t::NE_TRANSFORM: return "NE_TRANSFORM";
    case PulseInstructionCode_t::EQ_TRANSFORMWS: return "EQ_TRANSFORMWS";
    case PulseInstructionCode_t::NE_TRANSFORMWS: return "NE_TRANSFORMWS";
    case PulseInstructionCode_t::EQ_COLOR_RGB: return "EQ_COLOR_RGB";
    case PulseInstructionCode_t::NE_COLOR_RGB: return "NE_COLOR_RGB";
    case PulseInstructionCode_t::EQ_GAMETIME: return "EQ_GAMETIME";
    case PulseInstructionCode_t::NE_GAMETIME: return "NE_GAMETIME";
    case PulseInstructionCode_t::EQ_EHANDLE: return "EQ_EHANDLE";
    case PulseInstructionCode_t::NE_EHANDLE: return "NE_EHANDLE";
    case PulseInstructionCode_t::EQ_RESOURCE: return "EQ_RESOURCE";
    case PulseInstructionCode_t::NE_RESOURCE: return "NE_RESOURCE";
    case PulseInstructionCode_t::EQ_RESOURCE_NAME: return "EQ_RESOURCE_NAME";
    case PulseInstructionCode_t::NE_RESOURCE_NAME: return "NE_RESOURCE_NAME";
    case PulseInstructionCode_t::EQ_SNDEVT_GUID: return "EQ_SNDEVT_GUID";
    case PulseInstructionCode_t::NE_SNDEVT_GUID: return "NE_SNDEVT_GUID";
    case PulseInstructionCode_t::EQ_SNDEVT_NAME: return "EQ_SNDEVT_NAME";
    case PulseInstructionCode_t::NE_SNDEVT_NAME: return "NE_SNDEVT_NAME";
    case PulseInstructionCode_t::EQ_ENTITY_NAME: return "EQ_ENTITY_NAME";
    case PulseInstructionCode_t::NE_ENTITY_NAME: return "NE_ENTITY_NAME";
    case PulseInstructionCode_t::EQ_LEAF: return "EQ_LEAF";
    case PulseInstructionCode_t::NE_LEAF: return "NE_LEAF";
    case PulseInstructionCode_t::EQ_MODEL_MATERIAL_GROUP: return "EQ_MODEL_MATERIAL_GROUP";
    case PulseInstructionCode_t::NE_MODEL_MATERIAL_GROUP: return "NE_MODEL_MATERIAL_GROUP";
    case PulseInstructionCode_t::EQ_VARIANT: return "EQ_VARIANT";
    case PulseInstructionCode_t::NE_VARIANT: return "NE_VARIANT";
    case PulseInstructionCode_t::EQ_ENUM: return "EQ_ENUM";
    case PulseInstructionCode_t::NE_ENUM: return "NE_ENUM";
    case PulseInstructionCode_t::EQ_PANEL_HANDLE: return "EQ_PANEL_HANDLE";
    case PulseInstructionCode_t::NE_PANEL_HANDLE: return "NE_PANEL_HANDLE";
    case PulseInstructionCode_t::EQ_ARRAY: return "EQ_ARRAY";
    case PulseInstructionCode_t::NE_ARRAY: return "NE_ARRAY";
    case PulseInstructionCode_t::EQ_PARTICLE_EHANDLE: return "EQ_PARTICLE_EHANDLE";
    case PulseInstructionCode_t::NE_PARTICLE_EHANDLE: return "NE_PARTICLE_EHANDLE";
    case PulseInstructionCode_t::EQ_ANIM_SEQUENCE: return "EQ_ANIM_SEQUENCE";
    case PulseInstructionCode_t::NE_ANIM_SEQUENCE: return "NE_ANIM_SEQUENCE";
    case PulseInstructionCode_t::EQ_VDATA_CHOICE: return "EQ_VDATA_CHOICE";
    case PulseInstructionCode_t::NE_VDATA_CHOICE: return "NE_VDATA_CHOICE";
    case PulseInstructionCode_t::SCALE_VEC3: return "SCALE_VEC3";
    case PulseInstructionCode_t::SCALE_VEC2: return "SCALE_VEC2";
    case PulseInstructionCode_t::SCALE_VEC4: return "SCALE_VEC4";
    case PulseInstructionCode_t::SCALE_INV_VEC3: return "SCALE_INV_VEC3";
    case PulseInstructionCode_t::SCALE_INV_VEC2: return "SCALE_INV_VEC2";
    case PulseInstructionCode_t::SCALE_INV_VEC4: return "SCALE_INV_VEC4";
    case PulseInstructionCode_t::ELEMENT_ACCESS_VEC2: return "ELEMENT_ACCESS_VEC2";
    case PulseInstructionCode_t::ELEMENT_ACCESS_VEC3: return "ELEMENT_ACCESS_VEC3";
    case PulseInstructionCode_t::ELEMENT_ACCESS_VEC3WS: return "ELEMENT_ACCESS_VEC3WS";
    case PulseInstructionCode_t::ELEMENT_ACCESS_VEC4: return "ELEMENT_ACCESS_VEC4";
    case PulseInstructionCode_t::ELEMENT_ACCESS_COLOR_RGB: return "ELEMENT_ACCESS_COLOR_RGB";
    case PulseInstructionCode_t::GET_CONST_INLINE_STORAGE: return "GET_CONST_INLINE_STORAGE";
    case PulseInstructionCode_t::BROADCAST_INVOKE_DOMAIN: return "BROADCAST_INVOKE_DOMAIN";
    case PulseInstructionCode_t::BROADCAST_INVOKE_ARRAY_SIMPLE: return "BROADCAST_INVOKE_ARRAY_SIMPLE";
    case PulseInstructionCode_t::BROADCAST_INVOKE_ARRAY_DOMAIN: return "BROADCAST_INVOKE_ARRAY_DOMAIN";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PulseMethodCallMode_t v) noexcept {
    switch (v) {
    case PulseMethodCallMode_t::SYNC_WAIT_FOR_COMPLETION: return "SYNC_WAIT_FOR_COMPLETION";
    case PulseMethodCallMode_t::ASYNC_FIRE_AND_FORGET: return "ASYNC_FIRE_AND_FORGET";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PulseValueType_t v) noexcept {
    switch (v) {
    case PulseValueType_t::PVAL_VOID: return "PVAL_VOID";
    case PulseValueType_t::PVAL_BOOL: return "PVAL_BOOL";
    case PulseValueType_t::PVAL_INT: return "PVAL_INT";
    case PulseValueType_t::PVAL_FLOAT: return "PVAL_FLOAT";
    case PulseValueType_t::PVAL_STRING: return "PVAL_STRING";
    case PulseValueType_t::PVAL_VEC2: return "PVAL_VEC2";
    case PulseValueType_t::PVAL_VEC3: return "PVAL_VEC3";
    case PulseValueType_t::PVAL_QANGLE: return "PVAL_QANGLE";
    case PulseValueType_t::PVAL_VEC3_WORLDSPACE: return "PVAL_VEC3_WORLDSPACE";
    case PulseValueType_t::PVAL_VEC4: return "PVAL_VEC4";
    case PulseValueType_t::PVAL_TRANSFORM: return "PVAL_TRANSFORM";
    case PulseValueType_t::PVAL_TRANSFORM_WORLDSPACE: return "PVAL_TRANSFORM_WORLDSPACE";
    case PulseValueType_t::PVAL_COLOR_RGB: return "PVAL_COLOR_RGB";
    case PulseValueType_t::PVAL_GAMETIME: return "PVAL_GAMETIME";
    case PulseValueType_t::PVAL_EHANDLE: return "PVAL_EHANDLE";
    case PulseValueType_t::PVAL_RESOURCE: return "PVAL_RESOURCE";
    case PulseValueType_t::PVAL_RESOURCE_NAME: return "PVAL_RESOURCE_NAME";
    case PulseValueType_t::PVAL_SNDEVT_GUID: return "PVAL_SNDEVT_GUID";
    case PulseValueType_t::PVAL_SNDEVT_NAME: return "PVAL_SNDEVT_NAME";
    case PulseValueType_t::PVAL_ENTITY_NAME: return "PVAL_ENTITY_NAME";
    case PulseValueType_t::PVAL_LEAF: return "PVAL_LEAF";
    case PulseValueType_t::PVAL_MODEL_MATERIAL_GROUP: return "PVAL_MODEL_MATERIAL_GROUP";
    case PulseValueType_t::PVAL_CURSOR_FLOW: return "PVAL_CURSOR_FLOW";
    case PulseValueType_t::PVAL_VARIANT: return "PVAL_VARIANT";
    case PulseValueType_t::PVAL_UNKNOWN: return "PVAL_UNKNOWN";
    case PulseValueType_t::PVAL_ENUM: return "PVAL_ENUM";
    case PulseValueType_t::PVAL_PANORAMA_PANEL_HANDLE: return "PVAL_PANORAMA_PANEL_HANDLE";
    case PulseValueType_t::PVAL_ARRAY: return "PVAL_ARRAY";
    case PulseValueType_t::PVAL_PARTICLE_EHANDLE: return "PVAL_PARTICLE_EHANDLE";
    case PulseValueType_t::PVAL_ANIM_SEQUENCE: return "PVAL_ANIM_SEQUENCE";
    case PulseValueType_t::PVAL_VDATA_CHOICE: return "PVAL_VDATA_CHOICE";
    case PulseValueType_t::PVAL_LAMBDA: return "PVAL_LAMBDA";
    case PulseValueType_t::PVAL_COUNT: return "PVAL_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PulseVariableKeysSource_t v) noexcept {
    switch (v) {
    case PulseVariableKeysSource_t::PRIVATE: return "PRIVATE";
    case PulseVariableKeysSource_t::CPP: return "CPP";
    case PulseVariableKeysSource_t::VMAP: return "VMAP";
    case PulseVariableKeysSource_t::VMDL: return "VMDL";
    case PulseVariableKeysSource_t::XML: return "XML";
    case PulseVariableKeysSource_t::VDATA: return "VDATA";
    case PulseVariableKeysSource_t::VMAP_AND_VDATA: return "VMAP_AND_VDATA";
    case PulseVariableKeysSource_t::COUNT: return "COUNT";
    }
    return std::string_view{};
}

} // namespace dota::schema_enum::pulse_system
