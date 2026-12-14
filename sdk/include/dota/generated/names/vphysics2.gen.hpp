#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (vphysics2).
// Name(E) for schema enums of module 'vphysics2': include on demand, unused functions cost nothing.

#include "dota/generated/schema_enums_vphysics2.gen.hpp"
#include <string_view>

namespace dota::schema_enum::vphysics2 {

constexpr std::string_view Name(DynamicContinuousContactBehavior_t v) noexcept {
    switch (v) {
    case DynamicContinuousContactBehavior_t::DYNAMIC_CONTINUOUS_ALLOW_IF_REQUESTED_BY_OTHER_BODY: return "DYNAMIC_CONTINUOUS_ALLOW_IF_REQUESTED_BY_OTHER_BODY";
    case DynamicContinuousContactBehavior_t::DYNAMIC_CONTINUOUS_ALWAYS: return "DYNAMIC_CONTINUOUS_ALWAYS";
    case DynamicContinuousContactBehavior_t::DYNAMIC_CONTINUOUS_NEVER: return "DYNAMIC_CONTINUOUS_NEVER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(JointAxis_t v) noexcept {
    switch (v) {
    case JointAxis_t::JOINT_AXIS_X: return "JOINT_AXIS_X";
    case JointAxis_t::JOINT_AXIS_Y: return "JOINT_AXIS_Y";
    case JointAxis_t::JOINT_AXIS_Z: return "JOINT_AXIS_Z";
    case JointAxis_t::JOINT_AXIS_COUNT: return "JOINT_AXIS_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(JointMotion_t v) noexcept {
    switch (v) {
    case JointMotion_t::JOINT_MOTION_FREE: return "JOINT_MOTION_FREE";
    case JointMotion_t::JOINT_MOTION_LOCKED: return "JOINT_MOTION_LOCKED";
    case JointMotion_t::JOINT_MOTION_COUNT: return "JOINT_MOTION_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PhysGenericShapeType_t v) noexcept {
    switch (v) {
    case PhysGenericShapeType_t::GENERIC_SHAPE_POINT: return "GENERIC_SHAPE_POINT";
    case PhysGenericShapeType_t::GENERIC_SHAPE_SPHERE: return "GENERIC_SHAPE_SPHERE";
    case PhysGenericShapeType_t::GENERIC_SHAPE_AABB: return "GENERIC_SHAPE_AABB";
    case PhysGenericShapeType_t::GENERIC_SHAPE_CAPSULE: return "GENERIC_SHAPE_CAPSULE";
    case PhysGenericShapeType_t::GENERIC_SHAPE_HULL: return "GENERIC_SHAPE_HULL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PhysInterfaceId_t v) noexcept {
    switch (v) {
    case PhysInterfaceId_t::PIID_UNKNOWN: return "PIID_UNKNOWN";
    case PhysInterfaceId_t::PIID_IPHYSICSBODY: return "PIID_IPHYSICSBODY";
    case PhysInterfaceId_t::PIID_IPHYSAGGREGATE: return "PIID_IPHYSAGGREGATE";
    case PhysInterfaceId_t::PIID_IPHYSICSJOINT: return "PIID_IPHYSICSJOINT";
    case PhysInterfaceId_t::PIID_IPHYSICSMOTIONCONTROLLER: return "PIID_IPHYSICSMOTIONCONTROLLER";
    case PhysInterfaceId_t::PIID_IPHYSICSPARTICLEROPE: return "PIID_IPHYSICSPARTICLEROPE";
    case PhysInterfaceId_t::PIID_IPHYSICSRAGDOLLCONTROL: return "PIID_IPHYSICSRAGDOLLCONTROL";
    case PhysInterfaceId_t::PIID_NUM_TYPES: return "PIID_NUM_TYPES";
    }
    return std::string_view{};
}

} // namespace dota::schema_enum::vphysics2
