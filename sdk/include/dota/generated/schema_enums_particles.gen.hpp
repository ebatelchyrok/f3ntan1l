#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (particles).

#include <cstdint>

namespace dota::schema_enum::particles {

enum class BBoxVolumeType_t : uint32_t {
    BBOX_VOLUME = 0,
    BBOX_DIMENSIONS = 1,
    BBOX_MINS_MAXS = 2,
    BBOX_RADIUS = 3,
    BBOX_SURFACE_AREA = 4,
};
inline constexpr size_t kBBoxVolumeType_tMemberCount = 5;
static_assert(sizeof(BBoxVolumeType_t) == sizeof(uint32_t), "BBoxVolumeType_t width");

enum class BlurFilterType_t : uint32_t {
    BLURFILTER_GAUSSIAN = 0,
    BLURFILTER_BOX = 1,
};
inline constexpr size_t kBlurFilterType_tMemberCount = 2;
static_assert(sizeof(BlurFilterType_t) == sizeof(uint32_t), "BlurFilterType_t width");

enum class ClosestPointTestType_t : uint32_t {
    PARTICLE_CLOSEST_TYPE_BOX = 0,
    PARTICLE_CLOSEST_TYPE_CAPSULE = 1,
    PARTICLE_CLOSEST_TYPE_HYBRID = 2,
};
inline constexpr size_t kClosestPointTestType_tMemberCount = 3;
static_assert(sizeof(ClosestPointTestType_t) == sizeof(uint32_t), "ClosestPointTestType_t width");

enum class Detail2Combo_t : int32_t {
    DETAIL_2_COMBO_UNINITIALIZED = -1,
    DETAIL_2_COMBO_OFF = 0,
    DETAIL_2_COMBO_ADD = 1,
    DETAIL_2_COMBO_ADD_SELF_ILLUM = 2,
    DETAIL_2_COMBO_MOD2X = 3,
    DETAIL_2_COMBO_MUL = 4,
    DETAIL_2_COMBO_CROSSFADE = 5,
};
inline constexpr size_t kDetail2Combo_tMemberCount = 7;
static_assert(sizeof(Detail2Combo_t) == sizeof(int32_t), "Detail2Combo_t width");

enum class DetailCombo_t : uint32_t {
    DETAIL_COMBO_OFF = 0,
    DETAIL_COMBO_ADD = 1,
    DETAIL_COMBO_ADD_SELF_ILLUM = 2,
    DETAIL_COMBO_MOD2X = 3,
};
inline constexpr size_t kDetailCombo_tMemberCount = 4;
static_assert(sizeof(DetailCombo_t) == sizeof(uint32_t), "DetailCombo_t width");

enum class EventTypeSelection_t : uint32_t {
    PARTICLE_EVENT_TYPE_MASK_NONE = 0,
    PARTICLE_EVENT_TYPE_MASK_SPAWNED = 1,
    PARTICLE_EVENT_TYPE_MASK_KILLED = 2,
    PARTICLE_EVENT_TYPE_MASK_COLLISION = 4,
    PARTICLE_EVENT_TYPE_MASK_FIRST_COLLISION = 8,
    PARTICLE_EVENT_TYPE_MASK_COLLISION_STOPPED = 16,
    PARTICLE_EVENT_TYPE_MASK_KILLED_ON_COLLISION = 32,
    PARTICLE_EVENT_TYPE_MASK_KILLED_ON_CULL = 1024,
    PARTICLE_EVENT_TYPE_MASK_CULLED_ON_SPAWN = 2048,
    PARTICLE_EVENT_TYPE_MASK_USER_1 = 64,
    PARTICLE_EVENT_TYPE_MASK_USER_2 = 128,
    PARTICLE_EVENT_TYPE_MASK_USER_3 = 256,
    PARTICLE_EVENT_TYPE_MASK_USER_4 = 512,
};
inline constexpr size_t kEventTypeSelection_tMemberCount = 13;
static_assert(sizeof(EventTypeSelection_t) == sizeof(uint32_t), "EventTypeSelection_t width");

enum class HitboxLerpType_t : uint32_t {
    HITBOX_LERP_LIFETIME = 0,
    HITBOX_LERP_CONSTANT = 1,
};
inline constexpr size_t kHitboxLerpType_tMemberCount = 2;
static_assert(sizeof(HitboxLerpType_t) == sizeof(uint32_t), "HitboxLerpType_t width");

enum class InheritableBoolType_t : uint32_t {
    INHERITABLE_BOOL_INHERIT = 0,
    INHERITABLE_BOOL_FALSE = 1,
    INHERITABLE_BOOL_TRUE = 2,
};
inline constexpr size_t kInheritableBoolType_tMemberCount = 3;
static_assert(sizeof(InheritableBoolType_t) == sizeof(uint32_t), "InheritableBoolType_t width");

enum class MaterialProxyType_t : uint32_t {
    MATERIAL_PROXY_STATUS_EFFECT = 0,
    MATERIAL_PROXY_TINT = 1,
};
inline constexpr size_t kMaterialProxyType_tMemberCount = 2;
static_assert(sizeof(MaterialProxyType_t) == sizeof(uint32_t), "MaterialProxyType_t width");

enum class MissingParentInheritBehavior_t : int32_t {
    MISSING_PARENT_DO_NOTHING = -1,
    MISSING_PARENT_KILL = 0,
    MISSING_PARENT_FIND_NEW = 1,
    MISSING_PARENT_SAME_INDEX = 2,
};
inline constexpr size_t kMissingParentInheritBehavior_tMemberCount = 4;
static_assert(sizeof(MissingParentInheritBehavior_t) == sizeof(int32_t), "MissingParentInheritBehavior_t width");

enum class ModelHitboxType_t : uint32_t {
    MODEL_HITBOX_TYPE_STANDARD = 0,
    MODEL_HITBOX_TYPE_RAW_BONES = 1,
    MODEL_HITBOX_TYPE_RENDERBOUNDS = 2,
    MODEL_HITBOX_TYPE_SNAPSHOT = 3,
};
inline constexpr size_t kModelHitboxType_tMemberCount = 4;
static_assert(sizeof(ModelHitboxType_t) == sizeof(uint32_t), "ModelHitboxType_t width");

enum class PFuncVisualizationType_t : uint32_t {
    PFUNC_VISUALIZATION_SPHERE_WIREFRAME = 0,
    PFUNC_VISUALIZATION_SPHERE_SOLID = 1,
    PFUNC_VISUALIZATION_BOX = 2,
    PFUNC_VISUALIZATION_RING = 3,
    PFUNC_VISUALIZATION_PLANE = 4,
    PFUNC_VISUALIZATION_LINE = 5,
    PFUNC_VISUALIZATION_CYLINDER = 6,
};
inline constexpr size_t kPFuncVisualizationType_tMemberCount = 7;
static_assert(sizeof(PFuncVisualizationType_t) == sizeof(uint32_t), "PFuncVisualizationType_t width");

enum class ParticleAlphaReferenceType_t : uint32_t {
    PARTICLE_ALPHA_REFERENCE_ALPHA_ALPHA = 0,
    PARTICLE_ALPHA_REFERENCE_OPAQUE_ALPHA = 1,
    PARTICLE_ALPHA_REFERENCE_ALPHA_OPAQUE = 2,
    PARTICLE_ALPHA_REFERENCE_OPAQUE_OPAQUE = 3,
};
inline constexpr size_t kParticleAlphaReferenceType_tMemberCount = 4;
static_assert(sizeof(ParticleAlphaReferenceType_t) == sizeof(uint32_t), "ParticleAlphaReferenceType_t width");

enum class ParticleAttrBoxFlags_t : uint32_t {
    PARTICLE_ATTR_BOX_FLAGS_NONE = 0,
    PARTICLE_ATTR_BOX_FLAGS_WATER = 1,
    PARTICLE_ATTR_BOX_FLAGS_ON_FIRE = 2,
    PARTICLE_ATTR_BOX_FLAGS_ELECTRIFIED = 4,
    PARTICLE_ATTR_BOX_FLAGS_ASLEEP = 8,
    PARTICLE_ATTR_BOX_FLAGS_FROZEN = 16,
    PARTICLE_ATTR_BOX_FLAGS_TIMED_DECAY = 32,
    PARTICLE_ATTR_BOX_FLAGS_DISABLE_NONSTATIC_COLLISION = 64,
    PARTICLE_ATTR_BOX_FLAGS_WAKE_DECAY = 128,
    PARTICLE_ATTR_BOX_FLAGS_MOTION_DISABLED = 256,
    PARTICLE_ATTR_BOX_FLAGS_ZERO_GRAVITY = 512,
};
inline constexpr size_t kParticleAttrBoxFlags_tMemberCount = 11;
static_assert(sizeof(ParticleAttrBoxFlags_t) == sizeof(uint32_t), "ParticleAttrBoxFlags_t width");

enum class ParticleCollisionGroup_t : uint32_t {
    PARTICLE_COLLISION_GROUP_DEFAULT = 4,
    PARTICLE_COLLISION_GROUP_DEBRIS = 5,
    PARTICLE_COLLISION_GROUP_INTERACTIVE = 7,
    PARTICLE_COLLISION_GROUP_PLAYER = 8,
    PARTICLE_COLLISION_GROUP_VEHICLE = 10,
    PARTICLE_COLLISION_GROUP_NPC = 12,
    PARTICLE_COLLISION_GROUP_PROPS = 24,
};
inline constexpr size_t kParticleCollisionGroup_tMemberCount = 7;
static_assert(sizeof(ParticleCollisionGroup_t) == sizeof(uint32_t), "ParticleCollisionGroup_t width");

enum class ParticleCollisionMask_t : int32_t {
    PARTICLE_MASK_ALL = -1,
    PARTICLE_MASK_SOLID = 798721,
    PARTICLE_MASK_WATER = 98304,
    PARTICLE_MASK_SOLID_WATER = 897025,
    PARTICLE_MASK_SHOT = 1839107,
    PARTICLE_MASK_SHOT_BRUSHONLY = 1052673,
    PARTICLE_MASK_SHOT_HULL = 1847297,
    PARTICLE_MASK_OPAQUE = 128,
    PARTICLE_MASK_DEFAULTPLAYERSOLID = 798737,
    PARTICLE_MASK_NPCSOLID = 798753,
};
inline constexpr size_t kParticleCollisionMask_tMemberCount = 10;
static_assert(sizeof(ParticleCollisionMask_t) == sizeof(int32_t), "ParticleCollisionMask_t width");

enum class ParticleCollisionMode_t : int32_t {
    COLLISION_MODE_PER_PARTICLE_TRACE = 3,
    COLLISION_MODE_USE_NEAREST_TRACE = 2,
    COLLISION_MODE_PER_FRAME_PLANESET = 1,
    COLLISION_MODE_INITIAL_TRACE_DOWN = 0,
    COLLISION_MODE_DISABLED = -1,
};
inline constexpr size_t kParticleCollisionMode_tMemberCount = 5;
static_assert(sizeof(ParticleCollisionMode_t) == sizeof(int32_t), "ParticleCollisionMode_t width");

enum class ParticleControlPointAxis_t : uint32_t {
    PARTICLE_CP_AXIS_X = 0,
    PARTICLE_CP_AXIS_Y = 1,
    PARTICLE_CP_AXIS_Z = 2,
    PARTICLE_CP_AXIS_NEGATIVE_X = 3,
    PARTICLE_CP_AXIS_NEGATIVE_Y = 4,
    PARTICLE_CP_AXIS_NEGATIVE_Z = 5,
};
inline constexpr size_t kParticleControlPointAxis_tMemberCount = 6;
static_assert(sizeof(ParticleControlPointAxis_t) == sizeof(uint32_t), "ParticleControlPointAxis_t width");

enum class ParticleDepthFeatheringMode_t : uint32_t {
    PARTICLE_DEPTH_FEATHERING_OFF = 0,
    PARTICLE_DEPTH_FEATHERING_ON_OPTIONAL = 1,
    PARTICLE_DEPTH_FEATHERING_ON_REQUIRED = 2,
};
inline constexpr size_t kParticleDepthFeatheringMode_tMemberCount = 3;
static_assert(sizeof(ParticleDepthFeatheringMode_t) == sizeof(uint32_t), "ParticleDepthFeatheringMode_t width");

enum class ParticleDetailLevel_t : uint32_t {
    PARTICLEDETAIL_LOW = 0,
    PARTICLEDETAIL_MEDIUM = 1,
    PARTICLEDETAIL_HIGH = 2,
    PARTICLEDETAIL_ULTRA = 3,
};
inline constexpr size_t kParticleDetailLevel_tMemberCount = 4;
static_assert(sizeof(ParticleDetailLevel_t) == sizeof(uint32_t), "ParticleDetailLevel_t width");

enum class ParticleEndcapMode_t : int32_t {
    PARTICLE_ENDCAP_ALWAYS_ON = -1,
    PARTICLE_ENDCAP_ENDCAP_OFF = 0,
    PARTICLE_ENDCAP_ENDCAP_ON = 1,
};
inline constexpr size_t kParticleEndcapMode_tMemberCount = 3;
static_assert(sizeof(ParticleEndcapMode_t) == sizeof(int32_t), "ParticleEndcapMode_t width");

enum class ParticleEntityPos_t : uint32_t {
    PARTICLE_ABS_ORIGIN = 0,
    PARTICLE_WORLDSPACE_CENTER = 1,
    PARTICLE_EYES = 2,
    PARTICLE_FLASHLIGHT = 3,
};
inline constexpr size_t kParticleEntityPos_tMemberCount = 4;
static_assert(sizeof(ParticleEntityPos_t) == sizeof(uint32_t), "ParticleEntityPos_t width");

enum class ParticleFalloffFunction_t : uint32_t {
    PARTICLE_FALLOFF_CONSTANT = 0,
    PARTICLE_FALLOFF_LINEAR = 1,
    PARTICLE_FALLOFF_EXPONENTIAL = 2,
};
inline constexpr size_t kParticleFalloffFunction_tMemberCount = 3;
static_assert(sizeof(ParticleFalloffFunction_t) == sizeof(uint32_t), "ParticleFalloffFunction_t width");

enum class ParticleFanType_t : uint32_t {
    PARTICLE_FAN_TYPE_FAN = 0,
    PARTICLE_FAN_TYPE_ROTOR_WASH = 1,
    PARTICLE_FAN_TYPE_RADIAL = 2,
};
inline constexpr size_t kParticleFanType_tMemberCount = 3;
static_assert(sizeof(ParticleFanType_t) == sizeof(uint32_t), "ParticleFanType_t width");

enum class ParticleFogType_t : uint32_t {
    PARTICLE_FOG_GAME_DEFAULT = 0,
    PARTICLE_FOG_ENABLED = 1,
    PARTICLE_FOG_DISABLED = 2,
};
inline constexpr size_t kParticleFogType_tMemberCount = 3;
static_assert(sizeof(ParticleFogType_t) == sizeof(uint32_t), "ParticleFogType_t width");

enum class ParticleHitboxBiasType_t : uint32_t {
    PARTICLE_HITBOX_BIAS_ENTITY = 0,
    PARTICLE_HITBOX_BIAS_HITBOX = 1,
};
inline constexpr size_t kParticleHitboxBiasType_tMemberCount = 2;
static_assert(sizeof(ParticleHitboxBiasType_t) == sizeof(uint32_t), "ParticleHitboxBiasType_t width");

enum class ParticleHitboxDataSelection_t : uint32_t {
    PARTICLE_HITBOX_AVERAGE_SPEED = 0,
    PARTICLE_HITBOX_COUNT = 1,
};
inline constexpr size_t kParticleHitboxDataSelection_tMemberCount = 2;
static_assert(sizeof(ParticleHitboxDataSelection_t) == sizeof(uint32_t), "ParticleHitboxDataSelection_t width");

enum class ParticleImpulseType_t : uint32_t {
    IMPULSE_TYPE_NONE = 0,
    IMPULSE_TYPE_GENERIC = 1,
    IMPULSE_TYPE_ROPE = 2,
    IMPULSE_TYPE_EXPLOSION = 4,
    IMPULSE_TYPE_EXPLOSION_UNDERWATER = 8,
    IMPULSE_TYPE_PARTICLE_SYSTEM = 16,
};
inline constexpr size_t kParticleImpulseType_tMemberCount = 6;
static_assert(sizeof(ParticleImpulseType_t) == sizeof(uint32_t), "ParticleImpulseType_t width");

enum class ParticleLightBehaviorChoiceList_t : uint32_t {
    PARTICLE_LIGHT_BEHAVIOR_FOLLOW_DIRECTION = 0,
    PARTICLE_LIGHT_BEHAVIOR_ROPE = 1,
    PARTICLE_LIGHT_BEHAVIOR_TRAILS = 2,
};
inline constexpr size_t kParticleLightBehaviorChoiceList_tMemberCount = 3;
static_assert(sizeof(ParticleLightBehaviorChoiceList_t) == sizeof(uint32_t), "ParticleLightBehaviorChoiceList_t width");

enum class ParticleLightFogLightingMode_t : uint32_t {
    PARTICLE_LIGHT_FOG_LIGHTING_MODE_NONE = 0,
    PARTICLE_LIGHT_FOG_LIGHTING_MODE_DYNAMIC = 2,
    PARTICLE_LIGHT_FOG_LIGHTING_MODE_DYNAMIC_NOSHADOWS = 4,
};
inline constexpr size_t kParticleLightFogLightingMode_tMemberCount = 3;
static_assert(sizeof(ParticleLightFogLightingMode_t) == sizeof(uint32_t), "ParticleLightFogLightingMode_t width");

enum class ParticleLightTypeChoiceList_t : uint32_t {
    PARTICLE_LIGHT_TYPE_POINT = 0,
    PARTICLE_LIGHT_TYPE_SPOT = 1,
    PARTICLE_LIGHT_TYPE_FX = 2,
    PARTICLE_LIGHT_TYPE_CAPSULE = 3,
};
inline constexpr size_t kParticleLightTypeChoiceList_tMemberCount = 4;
static_assert(sizeof(ParticleLightTypeChoiceList_t) == sizeof(uint32_t), "ParticleLightTypeChoiceList_t width");

enum class ParticleLightUnitChoiceList_t : uint32_t {
    PARTICLE_LIGHT_UNIT_CANDELAS = 0,
    PARTICLE_LIGHT_UNIT_LUMENS = 1,
};
inline constexpr size_t kParticleLightUnitChoiceList_tMemberCount = 2;
static_assert(sizeof(ParticleLightUnitChoiceList_t) == sizeof(uint32_t), "ParticleLightUnitChoiceList_t width");

enum class ParticleLightingQuality_t : int32_t {
    PARTICLE_LIGHTING_PER_PARTICLE = 0,
    PARTICLE_LIGHTING_PER_VERTEX = 1,
    PARTICLE_LIGHTING_PER_PIXEL = -1,
    PARTICLE_LIGHTING_OVERRIDE_POSITION = 2,
    PARTICLE_LIGHTING_OVERRIDE_COLOR = 3,
    PARTICLE_LIGHTING_ADD_EXTRA_LIGHT = 4,
};
inline constexpr size_t kParticleLightingQuality_tMemberCount = 6;
static_assert(sizeof(ParticleLightingQuality_t) == sizeof(int32_t), "ParticleLightingQuality_t width");

enum class ParticleLightnintBranchBehavior_t : uint32_t {
    PARTICLE_LIGHTNING_BRANCH_CURRENT_DIR = 0,
    PARTICLE_LIGHTNING_BRANCH_ENDPOINT_DIR = 1,
};
inline constexpr size_t kParticleLightnintBranchBehavior_tMemberCount = 2;
static_assert(sizeof(ParticleLightnintBranchBehavior_t) == sizeof(uint32_t), "ParticleLightnintBranchBehavior_t width");

enum class ParticleLiquidContents_t : uint32_t {
    PARTICLE_LIQUID_NONE = 0,
    PARTICLE_LIQUID_OIL = 1,
    PARTICLE_LIQUID_WATER = 2,
};
inline constexpr size_t kParticleLiquidContents_tMemberCount = 3;
static_assert(sizeof(ParticleLiquidContents_t) == sizeof(uint32_t), "ParticleLiquidContents_t width");

enum class ParticleMassMode_t : uint32_t {
    PARTICLE_MASSMODE_RADIUS_CUBED = 0,
    PARTICLE_MASSMODE_RADIUS_SQUARED = 2,
};
inline constexpr size_t kParticleMassMode_tMemberCount = 2;
static_assert(sizeof(ParticleMassMode_t) == sizeof(uint32_t), "ParticleMassMode_t width");

enum class ParticleMultiSegmentCountSelection_t : uint32_t {
    PARTICLE_MULTISEGMENT_SEG_COUNT_7 = 7,
    PARTICLE_MULTISEGMENT_SEG_COUNT_14 = 14,
    PARTICLE_MULTISEGMENT_SEG_COUNT_16 = 16,
};
inline constexpr size_t kParticleMultiSegmentCountSelection_tMemberCount = 3;
static_assert(sizeof(ParticleMultiSegmentCountSelection_t) == sizeof(uint32_t), "ParticleMultiSegmentCountSelection_t width");

enum class ParticleMultiSegmentInputSelection_t : uint32_t {
    PARTICLE_MULTISEGMENT_SELECTION_FLOAT = 0,
    PARTICLE_MULTISEGMENT_SELECTION_STRING = 1,
};
inline constexpr size_t kParticleMultiSegmentInputSelection_tMemberCount = 2;
static_assert(sizeof(ParticleMultiSegmentInputSelection_t) == sizeof(uint32_t), "ParticleMultiSegmentInputSelection_t width");

enum class ParticleMultiSegmentSpecialCharacter_t : int32_t {
    PARTICLE_MULTISEGMENT_SPECIAL_NONE = -1,
    PARTICLE_MULTISEGMENT_SPECIAL_DECIMAL = 0,
    PARTICLE_MULTISEGMENT_SPECIAL_COLON = 1,
    PARTICLE_MULTISEGMENT_SPECIAL_DEGREES = 2,
};
inline constexpr size_t kParticleMultiSegmentSpecialCharacter_tMemberCount = 4;
static_assert(sizeof(ParticleMultiSegmentSpecialCharacter_t) == sizeof(int32_t), "ParticleMultiSegmentSpecialCharacter_t width");

enum class ParticleOmni2LighOrientationChoiceList_t : uint32_t {
    PARTICLE_OMNI2_LIGHT_ORIENTATION_ROTATIONS = 0,
    PARTICLE_OMNI2_LIGHT_ORIENTATION_NORMAL = 1,
    PARTICLE_OMNI2_LIGHT_ORIENTATION_NORMAL_ROLL = 2,
    PARTICLE_OMNI2_LIGHT_ORIENTATION_TARGET = 3,
    PARTICLE_OMNI2_LIGHT_ORIENTATION_TARGET_ROLL = 4,
};
inline constexpr size_t kParticleOmni2LighOrientationChoiceList_tMemberCount = 5;
static_assert(sizeof(ParticleOmni2LighOrientationChoiceList_t) == sizeof(uint32_t), "ParticleOmni2LighOrientationChoiceList_t width");

enum class ParticleOmni2LightTypeChoiceList_t : uint32_t {
    PARTICLE_OMNI2_LIGHT_TYPE_POINT = 0,
    PARTICLE_OMNI2_LIGHT_TYPE_SPHERE = 1,
    PARTICLE_OMNI2_LIGHT_TYPE_BARN = 2,
};
inline constexpr size_t kParticleOmni2LightTypeChoiceList_tMemberCount = 3;
static_assert(sizeof(ParticleOmni2LightTypeChoiceList_t) == sizeof(uint32_t), "ParticleOmni2LightTypeChoiceList_t width");

enum class ParticleOrientationChoiceList_t : uint32_t {
    PARTICLE_ORIENTATION_SCREEN_ALIGNED = 0,
    PARTICLE_ORIENTATION_SCREEN_Z_ALIGNED = 1,
    PARTICLE_ORIENTATION_WORLD_Z_ALIGNED = 2,
    PARTICLE_ORIENTATION_ALIGN_TO_PARTICLE_NORMAL = 3,
    PARTICLE_ORIENTATION_SCREENALIGN_TO_PARTICLE_NORMAL = 4,
    PARTICLE_ORIENTATION_FULL_3AXIS_ROTATION = 5,
};
inline constexpr size_t kParticleOrientationChoiceList_tMemberCount = 6;
static_assert(sizeof(ParticleOrientationChoiceList_t) == sizeof(uint32_t), "ParticleOrientationChoiceList_t width");

enum class ParticleOrientationSetMode_t : int32_t {
    PARTICLE_ORIENTATION_SET_NONE = -1,
    PARTICLE_ORIENTATION_SET_FROM_VELOCITY = 0,
    PARTICLE_ORIENTATION_SET_FROM_NORMAL = 1,
    PARTICLE_ORIENTATION_SET_FROM_ROTATIONS = 2,
};
inline constexpr size_t kParticleOrientationSetMode_tMemberCount = 4;
static_assert(sizeof(ParticleOrientationSetMode_t) == sizeof(int32_t), "ParticleOrientationSetMode_t width");

enum class ParticleOrientationType_t : uint32_t {
    PARTICLE_ORIENTATION_NONE = 0,
    PARTICLE_ORIENTATION_VELOCITY = 1,
    PARTICLE_ORIENTATION_NORMAL = 2,
    PARTICLE_ORIENTATION_ROTATION = 4,
};
inline constexpr size_t kParticleOrientationType_tMemberCount = 4;
static_assert(sizeof(ParticleOrientationType_t) == sizeof(uint32_t), "ParticleOrientationType_t width");

enum class ParticleOutputBlendMode_t : uint32_t {
    PARTICLE_OUTPUT_BLEND_MODE_ALPHA = 0,
    PARTICLE_OUTPUT_BLEND_MODE_ADD = 1,
    PARTICLE_OUTPUT_BLEND_MODE_BLEND_ADD = 2,
    PARTICLE_OUTPUT_BLEND_MODE_HALF_BLEND_ADD = 3,
    PARTICLE_OUTPUT_BLEND_MODE_NEG_HALF_BLEND_ADD = 4,
    PARTICLE_OUTPUT_BLEND_MODE_MOD2X = 5,
    PARTICLE_OUTPUT_BLEND_MODE_LIGHTEN = 6,
};
inline constexpr size_t kParticleOutputBlendMode_tMemberCount = 7;
static_assert(sizeof(ParticleOutputBlendMode_t) == sizeof(uint32_t), "ParticleOutputBlendMode_t width");

enum class ParticleParentSetMode_t : uint32_t {
    PARTICLE_SET_PARENT_NO = 0,
    PARTICLE_SET_PARENT_IMMEDIATE = 1,
    PARTICLE_SET_PARENT_ROOT = 2,
};
inline constexpr size_t kParticleParentSetMode_tMemberCount = 3;
static_assert(sizeof(ParticleParentSetMode_t) == sizeof(uint32_t), "ParticleParentSetMode_t width");

enum class ParticlePinDistance_t : int32_t {
    PARTICLE_PIN_DISTANCE_NONE = -1,
    PARTICLE_PIN_DISTANCE_NEIGHBOR = 0,
    PARTICLE_PIN_DISTANCE_FARTHEST = 1,
    PARTICLE_PIN_DISTANCE_FIRST = 2,
    PARTICLE_PIN_DISTANCE_LAST = 3,
    PARTICLE_PIN_DISTANCE_CENTER = 5,
    PARTICLE_PIN_DISTANCE_CP = 6,
    PARTICLE_PIN_DISTANCE_CP_PAIR_EITHER = 7,
    PARTICLE_PIN_DISTANCE_CP_PAIR_BOTH = 8,
    PARTICLE_PIN_SPEED = 9,
    PARTICLE_PIN_COLLECTION_AGE = 10,
    PARTICLE_PIN_FLOAT_VALUE = 11,
};
inline constexpr size_t kParticlePinDistance_tMemberCount = 12;
static_assert(sizeof(ParticlePinDistance_t) == sizeof(int32_t), "ParticlePinDistance_t width");

enum class ParticlePostProcessPriorityGroup_t : uint32_t {
    PARTICLE_POST_PROCESS_PRIORITY_LEVEL_VOLUME = 0,
    PARTICLE_POST_PROCESS_PRIORITY_LEVEL_OVERRIDE = 1,
    PARTICLE_POST_PROCESS_PRIORITY_GAMEPLAY_EFFECT = 2,
    PARTICLE_POST_PROCESS_PRIORITY_GAMEPLAY_STATE_LOW = 3,
    PARTICLE_POST_PROCESS_PRIORITY_GAMEPLAY_STATE_HIGH = 4,
    PARTICLE_POST_PROCESS_PRIORITY_GLOBAL_UI = 5,
};
inline constexpr size_t kParticlePostProcessPriorityGroup_tMemberCount = 6;
static_assert(sizeof(ParticlePostProcessPriorityGroup_t) == sizeof(uint32_t), "ParticlePostProcessPriorityGroup_t width");

enum class ParticleRotationLockType_t : uint32_t {
    PARTICLE_ROTATION_LOCK_NONE = 0,
    PARTICLE_ROTATION_LOCK_ROTATIONS = 1,
    PARTICLE_ROTATION_LOCK_NORMAL = 2,
};
inline constexpr size_t kParticleRotationLockType_tMemberCount = 3;
static_assert(sizeof(ParticleRotationLockType_t) == sizeof(uint32_t), "ParticleRotationLockType_t width");

enum class ParticleSelection_t : uint32_t {
    PARTICLE_SELECTION_FIRST = 0,
    PARTICLE_SELECTION_LAST = 1,
    PARTICLE_SELECTION_NUMBER = 2,
};
inline constexpr size_t kParticleSelection_tMemberCount = 3;
static_assert(sizeof(ParticleSelection_t) == sizeof(uint32_t), "ParticleSelection_t width");

enum class ParticleSequenceCropOverride_t : int32_t {
    PARTICLE_SEQUENCE_CROP_OVERRIDE_DEFAULT = -1,
    PARTICLE_SEQUENCE_CROP_OVERRIDE_FORCE_OFF = 0,
    PARTICLE_SEQUENCE_CROP_OVERRIDE_FORCE_ON = 1,
};
inline constexpr size_t kParticleSequenceCropOverride_tMemberCount = 3;
static_assert(sizeof(ParticleSequenceCropOverride_t) == sizeof(int32_t), "ParticleSequenceCropOverride_t width");

enum class ParticleSortingChoiceList_t : uint32_t {
    PARTICLE_SORTING_NEAREST = 0,
    PARTICLE_SORTING_CREATION_TIME = 1,
};
inline constexpr size_t kParticleSortingChoiceList_tMemberCount = 2;
static_assert(sizeof(ParticleSortingChoiceList_t) == sizeof(uint32_t), "ParticleSortingChoiceList_t width");

enum class ParticleTextureLayerBlendType_t : uint32_t {
    SPRITECARD_TEXTURE_BLEND_MULTIPLY = 0,
    SPRITECARD_TEXTURE_BLEND_MOD2X = 1,
    SPRITECARD_TEXTURE_BLEND_REPLACE = 2,
    SPRITECARD_TEXTURE_BLEND_ADD = 3,
    SPRITECARD_TEXTURE_BLEND_SUBTRACT = 4,
    SPRITECARD_TEXTURE_BLEND_AVERAGE = 5,
    SPRITECARD_TEXTURE_BLEND_LUMINANCE = 6,
};
inline constexpr size_t kParticleTextureLayerBlendType_tMemberCount = 7;
static_assert(sizeof(ParticleTextureLayerBlendType_t) == sizeof(uint32_t), "ParticleTextureLayerBlendType_t width");

enum class ParticleToolsState_t : int32_t {
    PARTICLE_TOOLS_STATE_ALWAYS_ON = -1,
    PARTICLE_TOOLS_STATE_TOOLS_ONLY = 0,
    PARTICLE_TOOLS_STATE_GAME_ONLY = 1,
};
inline constexpr size_t kParticleToolsState_tMemberCount = 3;
static_assert(sizeof(ParticleToolsState_t) == sizeof(int32_t), "ParticleToolsState_t width");

enum class ParticleTopology_t : uint32_t {
    PARTICLE_TOPOLOGY_POINTS = 0,
    PARTICLE_TOPOLOGY_LINES = 1,
    PARTICLE_TOPOLOGY_TRIS = 2,
    PARTICLE_TOPOLOGY_QUADS = 3,
    PARTICLE_TOPOLOGY_CUBES = 4,
};
inline constexpr size_t kParticleTopology_tMemberCount = 5;
static_assert(sizeof(ParticleTopology_t) == sizeof(uint32_t), "ParticleTopology_t width");

enum class ParticleTraceMissBehavior_t : uint32_t {
    PARTICLE_TRACE_MISS_BEHAVIOR_NONE = 0,
    PARTICLE_TRACE_MISS_BEHAVIOR_KILL = 1,
    PARTICLE_TRACE_MISS_BEHAVIOR_TRACE_END = 2,
};
inline constexpr size_t kParticleTraceMissBehavior_tMemberCount = 3;
static_assert(sizeof(ParticleTraceMissBehavior_t) == sizeof(uint32_t), "ParticleTraceMissBehavior_t width");

enum class ParticleTraceSet_t : uint32_t {
    PARTICLE_TRACE_SET_ALL = 0,
    PARTICLE_TRACE_SET_STATIC = 1,
    PARTICLE_TRACE_SET_STATIC_AND_KEYFRAMED = 2,
    PARTICLE_TRACE_SET_DYNAMIC = 3,
};
inline constexpr size_t kParticleTraceSet_tMemberCount = 4;
static_assert(sizeof(ParticleTraceSet_t) == sizeof(uint32_t), "ParticleTraceSet_t width");

enum class ParticleVRHandChoiceList_t : uint32_t {
    PARTICLE_VRHAND_LEFT = 0,
    PARTICLE_VRHAND_RIGHT = 1,
    PARTICLE_VRHAND_CP = 2,
    PARTICLE_VRHAND_CP_OBJECT = 3,
};
inline constexpr size_t kParticleVRHandChoiceList_tMemberCount = 4;
static_assert(sizeof(ParticleVRHandChoiceList_t) == sizeof(uint32_t), "ParticleVRHandChoiceList_t width");

enum class ParticleVolumetricSmokeCreationType_t : uint32_t {
    PARTICLE_VOLUMETRIC_SMOKE_TYPE_CONTINUOUS = 0,
    PARTICLE_VOLUMETRIC_SMOKE_TYPE_IMPULSE = 1,
};
inline constexpr size_t kParticleVolumetricSmokeCreationType_tMemberCount = 2;
static_assert(sizeof(ParticleVolumetricSmokeCreationType_t) == sizeof(uint32_t), "ParticleVolumetricSmokeCreationType_t width");

enum class ParticleVolumetricSmokeType_t : uint32_t {
    PARTICLE_VOLUMETRIC_SMOKE_TYPE_EMISSION = 0,
    PARTICLE_VOLUMETRIC_SMOKE_TYPE_SINK = 1,
    PARTICLE_VOLUMETRIC_SMOKE_TYPE_REPEL = 2,
    PARTICLE_VOLUMETRIC_SMOKE_TYPE_TRACE = 3,
};
inline constexpr size_t kParticleVolumetricSmokeType_tMemberCount = 4;
static_assert(sizeof(ParticleVolumetricSmokeType_t) == sizeof(uint32_t), "ParticleVolumetricSmokeType_t width");

enum class PetGroundType_t : uint32_t {
    PET_GROUND_NONE = 0,
    PET_GROUND_GRID = 1,
    PET_GROUND_PLANE = 2,
};
inline constexpr size_t kPetGroundType_tMemberCount = 3;
static_assert(sizeof(PetGroundType_t) == sizeof(uint32_t), "PetGroundType_t width");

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

enum class RenderModelSubModelFieldType_t : uint32_t {
    SUBMODEL_AS_BODYGROUP_SUBMODEL = 0,
    SUBMODEL_AS_MESHGROUP_INDEX = 1,
    SUBMODEL_AS_MESHGROUP_MASK = 2,
    SUBMODEL_IGNORED_USE_MODEL_DEFAULT_MESHGROUP_MASK = 3,
};
inline constexpr size_t kRenderModelSubModelFieldType_tMemberCount = 4;
static_assert(sizeof(RenderModelSubModelFieldType_t) == sizeof(uint32_t), "RenderModelSubModelFieldType_t width");

enum class ScalarExpressionType_t : int32_t {
    SCALAR_EXPRESSION_UNINITIALIZED = -1,
    SCALAR_EXPRESSION_ADD = 0,
    SCALAR_EXPRESSION_SUBTRACT = 1,
    SCALAR_EXPRESSION_MUL = 2,
    SCALAR_EXPRESSION_DIVIDE = 3,
    SCALAR_EXPRESSION_INPUT_1 = 4,
    SCALAR_EXPRESSION_MIN = 5,
    SCALAR_EXPRESSION_MAX = 6,
    SCALAR_EXPRESSION_MOD = 7,
    SCALAR_EXPRESSION_EQUAL = 8,
    SCALAR_EXPRESSION_GT = 9,
    SCALAR_EXPRESSION_LT = 10,
};
inline constexpr size_t kScalarExpressionType_tMemberCount = 12;
static_assert(sizeof(ScalarExpressionType_t) == sizeof(int32_t), "ScalarExpressionType_t width");

enum class SetStatisticExpressionType_t : int32_t {
    SET_EXPRESSION_UNINITIALIZED = -1,
    SET_EXPRESSION_SUM = 0,
    SET_EXPRESSION_MEAN = 1,
    SET_EXPRESSION_MEDIAN = 2,
    SET_EXPRESSION_MODE = 3,
    SET_EXPRESSION_STANDARD_DEVIATION = 4,
    SET_EXPRESSION_MIN = 5,
    SET_EXPRESSION_MAX = 6,
};
inline constexpr size_t kSetStatisticExpressionType_tMemberCount = 8;
static_assert(sizeof(SetStatisticExpressionType_t) == sizeof(int32_t), "SetStatisticExpressionType_t width");

enum class SnapshotIndexType_t : uint32_t {
    SNAPSHOT_INDEX_INCREMENT = 0,
    SNAPSHOT_INDEX_DIRECT = 1,
};
inline constexpr size_t kSnapshotIndexType_tMemberCount = 2;
static_assert(sizeof(SnapshotIndexType_t) == sizeof(uint32_t), "SnapshotIndexType_t width");

enum class SpriteCardPerParticleScale_t : uint32_t {
    SPRITECARD_TEXTURE_PP_SCALE_NONE = 0,
    SPRITECARD_TEXTURE_PP_SCALE_PARTICLE_AGE = 1,
    SPRITECARD_TEXTURE_PP_SCALE_ANIMATION_FRAME = 2,
    SPRITECARD_TEXTURE_PP_SCALE_SHADER_EXTRA_DATA1 = 3,
    SPRITECARD_TEXTURE_PP_SCALE_SHADER_EXTRA_DATA2 = 4,
    SPRITECARD_TEXTURE_PP_SCALE_PARTICLE_ALPHA = 5,
    SPRITECARD_TEXTURE_PP_SCALE_SHADER_RADIUS = 6,
    SPRITECARD_TEXTURE_PP_SCALE_ROLL = 7,
    SPRITECARD_TEXTURE_PP_SCALE_YAW = 8,
    SPRITECARD_TEXTURE_PP_SCALE_PITCH = 9,
    SPRITECARD_TEXTURE_PP_SCALE_RANDOM = 10,
    SPRITECARD_TEXTURE_PP_SCALE_NEG_RANDOM = 11,
    SPRITECARD_TEXTURE_PP_SCALE_RANDOM_TIME = 12,
    SPRITECARD_TEXTURE_PP_SCALE_NEG_RANDOM_TIME = 13,
};
inline constexpr size_t kSpriteCardPerParticleScale_tMemberCount = 14;
static_assert(sizeof(SpriteCardPerParticleScale_t) == sizeof(uint32_t), "SpriteCardPerParticleScale_t width");

enum class SpriteCardShaderType_t : uint32_t {
    SPRITECARD_SHADER_BASE = 0,
    SPRITECARD_SHADER_CUSTOM = 1,
};
inline constexpr size_t kSpriteCardShaderType_tMemberCount = 2;
static_assert(sizeof(SpriteCardShaderType_t) == sizeof(uint32_t), "SpriteCardShaderType_t width");

enum class SpriteCardTextureChannel_t : uint32_t {
    SPRITECARD_TEXTURE_CHANNEL_MIX_RGB = 0,
    SPRITECARD_TEXTURE_CHANNEL_MIX_RGBA = 1,
    SPRITECARD_TEXTURE_CHANNEL_MIX_A = 2,
    SPRITECARD_TEXTURE_CHANNEL_MIX_RGB_A = 3,
    SPRITECARD_TEXTURE_CHANNEL_MIX_RGB_ALPHAMASK = 4,
    SPRITECARD_TEXTURE_CHANNEL_MIX_RGB_RGBMASK = 5,
    SPRITECARD_TEXTURE_CHANNEL_MIX_RGBA_RGBALPHA = 6,
    SPRITECARD_TEXTURE_CHANNEL_MIX_A_RGBALPHA = 7,
    SPRITECARD_TEXTURE_CHANNEL_MIX_RGB_A_RGBALPHA = 8,
    SPRITECARD_TEXTURE_CHANNEL_MIX_R = 9,
    SPRITECARD_TEXTURE_CHANNEL_MIX_G = 10,
    SPRITECARD_TEXTURE_CHANNEL_MIX_B = 11,
    SPRITECARD_TEXTURE_CHANNEL_MIX_RALPHA = 12,
    SPRITECARD_TEXTURE_CHANNEL_MIX_GALPHA = 13,
    SPRITECARD_TEXTURE_CHANNEL_MIX_BALPHA = 14,
};
inline constexpr size_t kSpriteCardTextureChannel_tMemberCount = 15;
static_assert(sizeof(SpriteCardTextureChannel_t) == sizeof(uint32_t), "SpriteCardTextureChannel_t width");

enum class SpriteCardTextureType_t : uint32_t {
    SPRITECARD_TEXTURE_DIFFUSE = 0,
    SPRITECARD_TEXTURE_ZOOM = 1,
    SPRITECARD_TEXTURE_1D_COLOR_LOOKUP = 2,
    SPRITECARD_TEXTURE_UVDISTORTION = 3,
    SPRITECARD_TEXTURE_UVDISTORTION_ZOOM = 4,
    SPRITECARD_TEXTURE_NORMALMAP = 5,
    SPRITECARD_TEXTURE_ANIMMOTIONVEC = 6,
    SPRITECARD_TEXTURE_SPHERICAL_HARMONICS_A = 7,
    SPRITECARD_TEXTURE_SPHERICAL_HARMONICS_B = 8,
    SPRITECARD_TEXTURE_SPHERICAL_HARMONICS_C = 9,
    SPRITECARD_TEXTURE_DEPTH = 10,
    SPRITECARD_TEXTURE_ILLUMINATION_GRADIENT = 11,
};
inline constexpr size_t kSpriteCardTextureType_tMemberCount = 12;
static_assert(sizeof(SpriteCardTextureType_t) == sizeof(uint32_t), "SpriteCardTextureType_t width");

enum class StandardLightingAttenuationStyle_t : uint32_t {
    LIGHT_STYLE_OLD = 0,
    LIGHT_STYLE_NEW = 1,
};
inline constexpr size_t kStandardLightingAttenuationStyle_tMemberCount = 2;
static_assert(sizeof(StandardLightingAttenuationStyle_t) == sizeof(uint32_t), "StandardLightingAttenuationStyle_t width");

enum class TextureRepetitionMode_t : uint32_t {
    TEXTURE_REPETITION_PARTICLE = 0,
    TEXTURE_REPETITION_PATH = 1,
};
inline constexpr size_t kTextureRepetitionMode_tMemberCount = 2;
static_assert(sizeof(TextureRepetitionMode_t) == sizeof(uint32_t), "TextureRepetitionMode_t width");

enum class VectorExpressionType_t : int32_t {
    VECTOR_EXPRESSION_UNINITIALIZED = -1,
    VECTOR_EXPRESSION_ADD = 0,
    VECTOR_EXPRESSION_SUBTRACT = 1,
    VECTOR_EXPRESSION_MUL = 2,
    VECTOR_EXPRESSION_DIVIDE = 3,
    VECTOR_EXPRESSION_INPUT_1 = 4,
    VECTOR_EXPRESSION_MIN = 5,
    VECTOR_EXPRESSION_MAX = 6,
    VECTOR_EXPRESSION_CROSSPRODUCT = 7,
    VECTOR_EXPRESSION_LERP = 8,
};
inline constexpr size_t kVectorExpressionType_tMemberCount = 10;
static_assert(sizeof(VectorExpressionType_t) == sizeof(int32_t), "VectorExpressionType_t width");

enum class VectorFloatExpressionType_t : int32_t {
    VECTOR_FLOAT_EXPRESSION_UNINITIALIZED = -1,
    VECTOR_FLOAT_EXPRESSION_DOTPRODUCT = 0,
    VECTOR_FLOAT_EXPRESSION_DISTANCE = 1,
    VECTOR_FLOAT_EXPRESSION_DISTANCESQR = 2,
    VECTOR_FLOAT_EXPRESSION_INPUT1_LENGTH = 3,
    VECTOR_FLOAT_EXPRESSION_INPUT1_LENGTHSQR = 4,
    VECTOR_FLOAT_EXPRESSION_INPUT1_NOISE = 5,
};
inline constexpr size_t kVectorFloatExpressionType_tMemberCount = 7;
static_assert(sizeof(VectorFloatExpressionType_t) == sizeof(int32_t), "VectorFloatExpressionType_t width");

} // namespace dota::schema_enum::particles
