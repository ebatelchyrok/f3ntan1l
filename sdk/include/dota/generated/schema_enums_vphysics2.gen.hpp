#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (vphysics2).

#include <cstdint>

namespace dota::schema_enum::vphysics2 {

enum class DynamicContinuousContactBehavior_t : uint32_t {
    DYNAMIC_CONTINUOUS_ALLOW_IF_REQUESTED_BY_OTHER_BODY = 0,
    DYNAMIC_CONTINUOUS_ALWAYS = 1,
    DYNAMIC_CONTINUOUS_NEVER = 2,
};
inline constexpr size_t kDynamicContinuousContactBehavior_tMemberCount = 3;
static_assert(sizeof(DynamicContinuousContactBehavior_t) == sizeof(uint32_t), "DynamicContinuousContactBehavior_t width");

enum class JointAxis_t : uint32_t {
    JOINT_AXIS_X = 0,
    JOINT_AXIS_Y = 1,
    JOINT_AXIS_Z = 2,
    JOINT_AXIS_COUNT = 3,
};
inline constexpr size_t kJointAxis_tMemberCount = 4;
static_assert(sizeof(JointAxis_t) == sizeof(uint32_t), "JointAxis_t width");

enum class JointMotion_t : uint32_t {
    JOINT_MOTION_FREE = 0,
    JOINT_MOTION_LOCKED = 1,
    JOINT_MOTION_COUNT = 2,
};
inline constexpr size_t kJointMotion_tMemberCount = 3;
static_assert(sizeof(JointMotion_t) == sizeof(uint32_t), "JointMotion_t width");

enum class PhysGenericShapeType_t : uint32_t {
    GENERIC_SHAPE_POINT = 0,
    GENERIC_SHAPE_SPHERE = 1,
    GENERIC_SHAPE_AABB = 2,
    GENERIC_SHAPE_CAPSULE = 3,
    GENERIC_SHAPE_HULL = 4,
};
inline constexpr size_t kPhysGenericShapeType_tMemberCount = 5;
static_assert(sizeof(PhysGenericShapeType_t) == sizeof(uint32_t), "PhysGenericShapeType_t width");

enum class PhysInterfaceId_t : uint32_t {
    PIID_UNKNOWN = 0,
    PIID_IPHYSICSBODY = 1,
    PIID_IPHYSAGGREGATE = 2,
    PIID_IPHYSICSJOINT = 3,
    PIID_IPHYSICSMOTIONCONTROLLER = 4,
    PIID_IPHYSICSPARTICLEROPE = 5,
    PIID_IPHYSICSRAGDOLLCONTROL = 6,
    PIID_NUM_TYPES = 7,
};
inline constexpr size_t kPhysInterfaceId_tMemberCount = 8;
static_assert(sizeof(PhysInterfaceId_t) == sizeof(uint32_t), "PhysInterfaceId_t width");

} // namespace dota::schema_enum::vphysics2
