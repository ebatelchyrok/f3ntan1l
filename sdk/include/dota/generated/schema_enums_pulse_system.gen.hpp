#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (pulse_system).

#include <cstdint>

namespace dota::schema_enum::pulse_system {

enum class EPulseGraphExecutionHistoryFlag : uint32_t {
    NO_FLAGS = 0,
    CURSOR_ADD_TAG = 1,
    CURSOR_REMOVE_TAG = 2,
    CURSOR_RETIRED = 4,
    CURSOR_CREATE_CHILD = 8,
    REQUIREMENT_PASS = 16,
    REQUIREMENT_FAIL = 32,
    CALL_TO_PULSE = 64,
    INTERNAL_CALL_TO_PULSE = 128,
    RETURN = 256,
    RECORD_NEXT_SEQ_POINT = 512,
    CURSOR_MAX_INSTRUCTIONS = 1024,
};
inline constexpr size_t kEPulseGraphExecutionHistoryFlagMemberCount = 12;
static_assert(sizeof(EPulseGraphExecutionHistoryFlag) == sizeof(uint32_t), "EPulseGraphExecutionHistoryFlag width");

enum class PulseApiFeature_t : uint32_t {
    AF_NONE = 0,
    AF_ENTITIES = 1,
    AF_PANORAMA = 2,
    AF_PARTICLES = 8,
    AF_FAKE_ENTITIES = 16,
    AF_SELECTORS_WITHOUT_REQUIREMENTS = 32,
};
inline constexpr size_t kPulseApiFeature_tMemberCount = 6;
static_assert(sizeof(PulseApiFeature_t) == sizeof(uint32_t), "PulseApiFeature_t width");

enum class PulseBestOutflowRules_t : uint32_t {
    SORT_BY_NUMBER_OF_VALID_CRITERIA = 0,
    SORT_BY_OUTFLOW_INDEX = 1,
};
inline constexpr size_t kPulseBestOutflowRules_tMemberCount = 2;
static_assert(sizeof(PulseBestOutflowRules_t) == sizeof(uint32_t), "PulseBestOutflowRules_t width");

enum class PulseCursorCancelPriority_t : uint32_t {
    None = 0,
    CancelOnSucceeded = 1,
    SoftCancel = 2,
    HardCancel = 3,
};
inline constexpr size_t kPulseCursorCancelPriority_tMemberCount = 4;
static_assert(sizeof(PulseCursorCancelPriority_t) == sizeof(uint32_t), "PulseCursorCancelPriority_t width");

enum class PulseCursorWakePriority_t : uint32_t {
    WakeElegantly = 0,
    WakeImmediate = 1,
};
inline constexpr size_t kPulseCursorWakePriority_tMemberCount = 2;
static_assert(sizeof(PulseCursorWakePriority_t) == sizeof(uint32_t), "PulseCursorWakePriority_t width");

enum class PulseDomainValueType_t : int32_t {
    INVALID = -1,
    ENTITY_NAME = 0,
    PANEL_ID = 1,
    COUNT = 2,
};
inline constexpr size_t kPulseDomainValueType_tMemberCount = 4;
static_assert(sizeof(PulseDomainValueType_t) == sizeof(int32_t), "PulseDomainValueType_t width");

enum class PulseDurationStringFormat_t : uint32_t {
    MM_SS_LEADING_ZERO = 0,
};
inline constexpr size_t kPulseDurationStringFormat_tMemberCount = 1;
static_assert(sizeof(PulseDurationStringFormat_t) == sizeof(uint32_t), "PulseDurationStringFormat_t width");

enum class PulseInstructionCode_t : uint32_t {
    INVALID = 0,
    IMMEDIATE_HALT = 1,
    RETURN_VOID = 2,
    RETURN_VALUE = 3,
    LOOP_BREAK = 4,
    NOP = 5,
    JUMP = 6,
    JUMP_COND = 7,
    CHUNK_LEAP = 8,
    CHUNK_LEAP_COND = 9,
    PULSE_CALL_SYNC = 10,
    PULSE_CALL_ASYNC_FIRE = 11,
    CREATE_CHILD_CURSOR_OUTFLOW = 12,
    CELL_INVOKE = 13,
    LIBRARY_INVOKE = 14,
    BROADCAST_INVOKE = 15,
    SET_VAR = 16,
    GET_VAR = 17,
    GET_VAR_DETACH = 18,
    DETACH_REGISTER = 19,
    SET_VAR_ARRAY_ELEMENT_1D = 20,
    SET_VAR_OBSERVABLE = 21,
    GET_CONST = 22,
    GET_ARRAY_ELEMENT = 23,
    GET_DOMAIN_VALUE = 24,
    COPY = 25,
    NOT = 26,
    NEGATE = 27,
    ADD = 28,
    SUB = 29,
    MUL = 30,
    DIV = 31,
    MOD = 32,
    LT = 33,
    LTE = 34,
    EQ = 35,
    NE = 36,
    AND = 37,
    OR = 38,
    SCALE = 39,
    SCALE_INV = 40,
    ELEMENT_ACCESS = 41,
    CONVERT_VALUE = 42,
    REINTERPRET_INSTANCE = 43,
    GET_BLACKBOARD_REFERENCE = 44,
    SET_BLACKBOARD_REFERENCE = 45,
    GET_TEMPVAR = 46,
    SET_TEMPVAR = 47,
    SET_TEMPVAR_OBSERVABLE = 48,
    BIND_LAMBDA = 49,
    LAST_SERIALIZED_CODE = 50,
    NEGATE_INT = 51,
    NEGATE_FLOAT = 52,
    NEGATE_VEC2 = 53,
    NEGATE_VEC3 = 54,
    NEGATE_VEC4 = 55,
    ADD_INT = 56,
    ADD_FLOAT = 57,
    ADD_STRING = 58,
    ADD_VEC2 = 59,
    ADD_VEC3 = 60,
    ADD_VEC3WS_VEC3 = 61,
    ADD_VEC3_VEC3WS = 62,
    ADD_VEC4 = 63,
    ADD_GAMETIME_FLOAT = 64,
    ADD_FLOAT_GAMETIME = 65,
    SUB_INT = 66,
    SUB_FLOAT = 67,
    SUB_VEC2 = 68,
    SUB_VEC3 = 69,
    SUB_VEC3WS_VEC3 = 70,
    SUB_VEC3WS_VEC3WS = 71,
    SUB_VEC4 = 72,
    SUB_GAMETIME_FLOAT = 73,
    SUB_GAMETIME = 74,
    MUL_INT = 75,
    MUL_FLOAT = 76,
    DIV_FLOAT = 77,
    MOD_INT = 78,
    MOD_FLOAT = 79,
    LT_INT = 80,
    LT_FLOAT = 81,
    LT_GAMETIME = 82,
    LTE_INT = 83,
    LTE_FLOAT = 84,
    LTE_GAMETIME = 85,
    EQ_BOOL = 86,
    NE_BOOL = 87,
    EQ_INT = 88,
    NE_INT = 89,
    EQ_FLOAT = 90,
    NE_FLOAT = 91,
    EQ_STRING = 92,
    NE_STRING = 93,
    EQ_VEC2 = 94,
    NE_VEC2 = 95,
    EQ_VEC3 = 96,
    NE_VEC3 = 97,
    EQ_QANGLE = 98,
    NE_QANGLE = 99,
    EQ_VEC3WS = 100,
    NE_VEC3WS = 101,
    EQ_VEC4 = 102,
    NE_VEC4 = 103,
    EQ_TRANSFORM = 104,
    NE_TRANSFORM = 105,
    EQ_TRANSFORMWS = 106,
    NE_TRANSFORMWS = 107,
    EQ_COLOR_RGB = 108,
    NE_COLOR_RGB = 109,
    EQ_GAMETIME = 110,
    NE_GAMETIME = 111,
    EQ_EHANDLE = 112,
    NE_EHANDLE = 113,
    EQ_RESOURCE = 114,
    NE_RESOURCE = 115,
    EQ_RESOURCE_NAME = 116,
    NE_RESOURCE_NAME = 117,
    EQ_SNDEVT_GUID = 118,
    NE_SNDEVT_GUID = 119,
    EQ_SNDEVT_NAME = 120,
    NE_SNDEVT_NAME = 121,
    EQ_ENTITY_NAME = 122,
    NE_ENTITY_NAME = 123,
    EQ_LEAF = 124,
    NE_LEAF = 125,
    EQ_MODEL_MATERIAL_GROUP = 126,
    NE_MODEL_MATERIAL_GROUP = 127,
    EQ_VARIANT = 128,
    NE_VARIANT = 129,
    EQ_ENUM = 130,
    NE_ENUM = 131,
    EQ_PANEL_HANDLE = 132,
    NE_PANEL_HANDLE = 133,
    EQ_ARRAY = 134,
    NE_ARRAY = 135,
    EQ_PARTICLE_EHANDLE = 136,
    NE_PARTICLE_EHANDLE = 137,
    EQ_ANIM_SEQUENCE = 138,
    NE_ANIM_SEQUENCE = 139,
    EQ_VDATA_CHOICE = 140,
    NE_VDATA_CHOICE = 141,
    SCALE_VEC3 = 142,
    SCALE_VEC2 = 143,
    SCALE_VEC4 = 144,
    SCALE_INV_VEC3 = 145,
    SCALE_INV_VEC2 = 146,
    SCALE_INV_VEC4 = 147,
    ELEMENT_ACCESS_VEC2 = 148,
    ELEMENT_ACCESS_VEC3 = 149,
    ELEMENT_ACCESS_VEC3WS = 150,
    ELEMENT_ACCESS_VEC4 = 151,
    ELEMENT_ACCESS_COLOR_RGB = 152,
    GET_CONST_INLINE_STORAGE = 153,
    BROADCAST_INVOKE_DOMAIN = 154,
    BROADCAST_INVOKE_ARRAY_SIMPLE = 155,
    BROADCAST_INVOKE_ARRAY_DOMAIN = 156,
};
inline constexpr size_t kPulseInstructionCode_tMemberCount = 157;
static_assert(sizeof(PulseInstructionCode_t) == sizeof(uint32_t), "PulseInstructionCode_t width");

enum class PulseMethodCallMode_t : uint32_t {
    SYNC_WAIT_FOR_COMPLETION = 0,
    ASYNC_FIRE_AND_FORGET = 1,
};
inline constexpr size_t kPulseMethodCallMode_tMemberCount = 2;
static_assert(sizeof(PulseMethodCallMode_t) == sizeof(uint32_t), "PulseMethodCallMode_t width");

enum class PulseValueType_t : int32_t {
    PVAL_VOID = -1,
    PVAL_BOOL = 0,
    PVAL_INT = 1,
    PVAL_FLOAT = 2,
    PVAL_STRING = 3,
    PVAL_VEC2 = 4,
    PVAL_VEC3 = 5,
    PVAL_QANGLE = 6,
    PVAL_VEC3_WORLDSPACE = 7,
    PVAL_VEC4 = 8,
    PVAL_TRANSFORM = 9,
    PVAL_TRANSFORM_WORLDSPACE = 10,
    PVAL_COLOR_RGB = 11,
    PVAL_GAMETIME = 12,
    PVAL_EHANDLE = 13,
    PVAL_RESOURCE = 14,
    PVAL_RESOURCE_NAME = 15,
    PVAL_SNDEVT_GUID = 16,
    PVAL_SNDEVT_NAME = 17,
    PVAL_ENTITY_NAME = 18,
    PVAL_LEAF = 19,
    PVAL_MODEL_MATERIAL_GROUP = 20,
    PVAL_CURSOR_FLOW = 21,
    PVAL_VARIANT = 22,
    PVAL_UNKNOWN = 23,
    PVAL_ENUM = 24,
    PVAL_PANORAMA_PANEL_HANDLE = 25,
    PVAL_ARRAY = 26,
    PVAL_PARTICLE_EHANDLE = 27,
    PVAL_ANIM_SEQUENCE = 28,
    PVAL_VDATA_CHOICE = 29,
    PVAL_LAMBDA = 30,
    PVAL_COUNT = 31,
};
inline constexpr size_t kPulseValueType_tMemberCount = 33;
static_assert(sizeof(PulseValueType_t) == sizeof(int32_t), "PulseValueType_t width");

enum class PulseVariableKeysSource_t : uint32_t {
    PRIVATE = 0,
    CPP = 1,
    VMAP = 2,
    VMDL = 3,
    XML = 4,
    VDATA = 5,
    VMAP_AND_VDATA = 6,
    COUNT = 7,
};
inline constexpr size_t kPulseVariableKeysSource_tMemberCount = 8;
static_assert(sizeof(PulseVariableKeysSource_t) == sizeof(uint32_t), "PulseVariableKeysSource_t width");

} // namespace dota::schema_enum::pulse_system
