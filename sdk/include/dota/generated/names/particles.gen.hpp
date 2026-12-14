#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (particles).
// Name(E) for schema enums of module 'particles': include on demand, unused functions cost nothing.

#include "dota/generated/schema_enums_particles.gen.hpp"
#include <string_view>

namespace dota::schema_enum::particles {

constexpr std::string_view Name(BBoxVolumeType_t v) noexcept {
    switch (v) {
    case BBoxVolumeType_t::BBOX_VOLUME: return "BBOX_VOLUME";
    case BBoxVolumeType_t::BBOX_DIMENSIONS: return "BBOX_DIMENSIONS";
    case BBoxVolumeType_t::BBOX_MINS_MAXS: return "BBOX_MINS_MAXS";
    case BBoxVolumeType_t::BBOX_RADIUS: return "BBOX_RADIUS";
    case BBoxVolumeType_t::BBOX_SURFACE_AREA: return "BBOX_SURFACE_AREA";
    }
    return std::string_view{};
}
constexpr std::string_view Name(BlurFilterType_t v) noexcept {
    switch (v) {
    case BlurFilterType_t::BLURFILTER_GAUSSIAN: return "BLURFILTER_GAUSSIAN";
    case BlurFilterType_t::BLURFILTER_BOX: return "BLURFILTER_BOX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ClosestPointTestType_t v) noexcept {
    switch (v) {
    case ClosestPointTestType_t::PARTICLE_CLOSEST_TYPE_BOX: return "PARTICLE_CLOSEST_TYPE_BOX";
    case ClosestPointTestType_t::PARTICLE_CLOSEST_TYPE_CAPSULE: return "PARTICLE_CLOSEST_TYPE_CAPSULE";
    case ClosestPointTestType_t::PARTICLE_CLOSEST_TYPE_HYBRID: return "PARTICLE_CLOSEST_TYPE_HYBRID";
    }
    return std::string_view{};
}
constexpr std::string_view Name(Detail2Combo_t v) noexcept {
    switch (v) {
    case Detail2Combo_t::DETAIL_2_COMBO_UNINITIALIZED: return "DETAIL_2_COMBO_UNINITIALIZED";
    case Detail2Combo_t::DETAIL_2_COMBO_OFF: return "DETAIL_2_COMBO_OFF";
    case Detail2Combo_t::DETAIL_2_COMBO_ADD: return "DETAIL_2_COMBO_ADD";
    case Detail2Combo_t::DETAIL_2_COMBO_ADD_SELF_ILLUM: return "DETAIL_2_COMBO_ADD_SELF_ILLUM";
    case Detail2Combo_t::DETAIL_2_COMBO_MOD2X: return "DETAIL_2_COMBO_MOD2X";
    case Detail2Combo_t::DETAIL_2_COMBO_MUL: return "DETAIL_2_COMBO_MUL";
    case Detail2Combo_t::DETAIL_2_COMBO_CROSSFADE: return "DETAIL_2_COMBO_CROSSFADE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DetailCombo_t v) noexcept {
    switch (v) {
    case DetailCombo_t::DETAIL_COMBO_OFF: return "DETAIL_COMBO_OFF";
    case DetailCombo_t::DETAIL_COMBO_ADD: return "DETAIL_COMBO_ADD";
    case DetailCombo_t::DETAIL_COMBO_ADD_SELF_ILLUM: return "DETAIL_COMBO_ADD_SELF_ILLUM";
    case DetailCombo_t::DETAIL_COMBO_MOD2X: return "DETAIL_COMBO_MOD2X";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EventTypeSelection_t v) noexcept {
    switch (v) {
    case EventTypeSelection_t::PARTICLE_EVENT_TYPE_MASK_NONE: return "PARTICLE_EVENT_TYPE_MASK_NONE";
    case EventTypeSelection_t::PARTICLE_EVENT_TYPE_MASK_SPAWNED: return "PARTICLE_EVENT_TYPE_MASK_SPAWNED";
    case EventTypeSelection_t::PARTICLE_EVENT_TYPE_MASK_KILLED: return "PARTICLE_EVENT_TYPE_MASK_KILLED";
    case EventTypeSelection_t::PARTICLE_EVENT_TYPE_MASK_COLLISION: return "PARTICLE_EVENT_TYPE_MASK_COLLISION";
    case EventTypeSelection_t::PARTICLE_EVENT_TYPE_MASK_FIRST_COLLISION: return "PARTICLE_EVENT_TYPE_MASK_FIRST_COLLISION";
    case EventTypeSelection_t::PARTICLE_EVENT_TYPE_MASK_COLLISION_STOPPED: return "PARTICLE_EVENT_TYPE_MASK_COLLISION_STOPPED";
    case EventTypeSelection_t::PARTICLE_EVENT_TYPE_MASK_KILLED_ON_COLLISION: return "PARTICLE_EVENT_TYPE_MASK_KILLED_ON_COLLISION";
    case EventTypeSelection_t::PARTICLE_EVENT_TYPE_MASK_KILLED_ON_CULL: return "PARTICLE_EVENT_TYPE_MASK_KILLED_ON_CULL";
    case EventTypeSelection_t::PARTICLE_EVENT_TYPE_MASK_CULLED_ON_SPAWN: return "PARTICLE_EVENT_TYPE_MASK_CULLED_ON_SPAWN";
    case EventTypeSelection_t::PARTICLE_EVENT_TYPE_MASK_USER_1: return "PARTICLE_EVENT_TYPE_MASK_USER_1";
    case EventTypeSelection_t::PARTICLE_EVENT_TYPE_MASK_USER_2: return "PARTICLE_EVENT_TYPE_MASK_USER_2";
    case EventTypeSelection_t::PARTICLE_EVENT_TYPE_MASK_USER_3: return "PARTICLE_EVENT_TYPE_MASK_USER_3";
    case EventTypeSelection_t::PARTICLE_EVENT_TYPE_MASK_USER_4: return "PARTICLE_EVENT_TYPE_MASK_USER_4";
    }
    return std::string_view{};
}
constexpr std::string_view Name(HitboxLerpType_t v) noexcept {
    switch (v) {
    case HitboxLerpType_t::HITBOX_LERP_LIFETIME: return "HITBOX_LERP_LIFETIME";
    case HitboxLerpType_t::HITBOX_LERP_CONSTANT: return "HITBOX_LERP_CONSTANT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(InheritableBoolType_t v) noexcept {
    switch (v) {
    case InheritableBoolType_t::INHERITABLE_BOOL_INHERIT: return "INHERITABLE_BOOL_INHERIT";
    case InheritableBoolType_t::INHERITABLE_BOOL_FALSE: return "INHERITABLE_BOOL_FALSE";
    case InheritableBoolType_t::INHERITABLE_BOOL_TRUE: return "INHERITABLE_BOOL_TRUE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(MaterialProxyType_t v) noexcept {
    switch (v) {
    case MaterialProxyType_t::MATERIAL_PROXY_STATUS_EFFECT: return "MATERIAL_PROXY_STATUS_EFFECT";
    case MaterialProxyType_t::MATERIAL_PROXY_TINT: return "MATERIAL_PROXY_TINT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(MissingParentInheritBehavior_t v) noexcept {
    switch (v) {
    case MissingParentInheritBehavior_t::MISSING_PARENT_DO_NOTHING: return "MISSING_PARENT_DO_NOTHING";
    case MissingParentInheritBehavior_t::MISSING_PARENT_KILL: return "MISSING_PARENT_KILL";
    case MissingParentInheritBehavior_t::MISSING_PARENT_FIND_NEW: return "MISSING_PARENT_FIND_NEW";
    case MissingParentInheritBehavior_t::MISSING_PARENT_SAME_INDEX: return "MISSING_PARENT_SAME_INDEX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ModelHitboxType_t v) noexcept {
    switch (v) {
    case ModelHitboxType_t::MODEL_HITBOX_TYPE_STANDARD: return "MODEL_HITBOX_TYPE_STANDARD";
    case ModelHitboxType_t::MODEL_HITBOX_TYPE_RAW_BONES: return "MODEL_HITBOX_TYPE_RAW_BONES";
    case ModelHitboxType_t::MODEL_HITBOX_TYPE_RENDERBOUNDS: return "MODEL_HITBOX_TYPE_RENDERBOUNDS";
    case ModelHitboxType_t::MODEL_HITBOX_TYPE_SNAPSHOT: return "MODEL_HITBOX_TYPE_SNAPSHOT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PFuncVisualizationType_t v) noexcept {
    switch (v) {
    case PFuncVisualizationType_t::PFUNC_VISUALIZATION_SPHERE_WIREFRAME: return "PFUNC_VISUALIZATION_SPHERE_WIREFRAME";
    case PFuncVisualizationType_t::PFUNC_VISUALIZATION_SPHERE_SOLID: return "PFUNC_VISUALIZATION_SPHERE_SOLID";
    case PFuncVisualizationType_t::PFUNC_VISUALIZATION_BOX: return "PFUNC_VISUALIZATION_BOX";
    case PFuncVisualizationType_t::PFUNC_VISUALIZATION_RING: return "PFUNC_VISUALIZATION_RING";
    case PFuncVisualizationType_t::PFUNC_VISUALIZATION_PLANE: return "PFUNC_VISUALIZATION_PLANE";
    case PFuncVisualizationType_t::PFUNC_VISUALIZATION_LINE: return "PFUNC_VISUALIZATION_LINE";
    case PFuncVisualizationType_t::PFUNC_VISUALIZATION_CYLINDER: return "PFUNC_VISUALIZATION_CYLINDER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleAlphaReferenceType_t v) noexcept {
    switch (v) {
    case ParticleAlphaReferenceType_t::PARTICLE_ALPHA_REFERENCE_ALPHA_ALPHA: return "PARTICLE_ALPHA_REFERENCE_ALPHA_ALPHA";
    case ParticleAlphaReferenceType_t::PARTICLE_ALPHA_REFERENCE_OPAQUE_ALPHA: return "PARTICLE_ALPHA_REFERENCE_OPAQUE_ALPHA";
    case ParticleAlphaReferenceType_t::PARTICLE_ALPHA_REFERENCE_ALPHA_OPAQUE: return "PARTICLE_ALPHA_REFERENCE_ALPHA_OPAQUE";
    case ParticleAlphaReferenceType_t::PARTICLE_ALPHA_REFERENCE_OPAQUE_OPAQUE: return "PARTICLE_ALPHA_REFERENCE_OPAQUE_OPAQUE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleAttrBoxFlags_t v) noexcept {
    switch (v) {
    case ParticleAttrBoxFlags_t::PARTICLE_ATTR_BOX_FLAGS_NONE: return "PARTICLE_ATTR_BOX_FLAGS_NONE";
    case ParticleAttrBoxFlags_t::PARTICLE_ATTR_BOX_FLAGS_WATER: return "PARTICLE_ATTR_BOX_FLAGS_WATER";
    case ParticleAttrBoxFlags_t::PARTICLE_ATTR_BOX_FLAGS_ON_FIRE: return "PARTICLE_ATTR_BOX_FLAGS_ON_FIRE";
    case ParticleAttrBoxFlags_t::PARTICLE_ATTR_BOX_FLAGS_ELECTRIFIED: return "PARTICLE_ATTR_BOX_FLAGS_ELECTRIFIED";
    case ParticleAttrBoxFlags_t::PARTICLE_ATTR_BOX_FLAGS_ASLEEP: return "PARTICLE_ATTR_BOX_FLAGS_ASLEEP";
    case ParticleAttrBoxFlags_t::PARTICLE_ATTR_BOX_FLAGS_FROZEN: return "PARTICLE_ATTR_BOX_FLAGS_FROZEN";
    case ParticleAttrBoxFlags_t::PARTICLE_ATTR_BOX_FLAGS_TIMED_DECAY: return "PARTICLE_ATTR_BOX_FLAGS_TIMED_DECAY";
    case ParticleAttrBoxFlags_t::PARTICLE_ATTR_BOX_FLAGS_DISABLE_NONSTATIC_COLLISION: return "PARTICLE_ATTR_BOX_FLAGS_DISABLE_NONSTATIC_COLLISION";
    case ParticleAttrBoxFlags_t::PARTICLE_ATTR_BOX_FLAGS_WAKE_DECAY: return "PARTICLE_ATTR_BOX_FLAGS_WAKE_DECAY";
    case ParticleAttrBoxFlags_t::PARTICLE_ATTR_BOX_FLAGS_MOTION_DISABLED: return "PARTICLE_ATTR_BOX_FLAGS_MOTION_DISABLED";
    case ParticleAttrBoxFlags_t::PARTICLE_ATTR_BOX_FLAGS_ZERO_GRAVITY: return "PARTICLE_ATTR_BOX_FLAGS_ZERO_GRAVITY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleCollisionGroup_t v) noexcept {
    switch (v) {
    case ParticleCollisionGroup_t::PARTICLE_COLLISION_GROUP_DEFAULT: return "PARTICLE_COLLISION_GROUP_DEFAULT";
    case ParticleCollisionGroup_t::PARTICLE_COLLISION_GROUP_DEBRIS: return "PARTICLE_COLLISION_GROUP_DEBRIS";
    case ParticleCollisionGroup_t::PARTICLE_COLLISION_GROUP_INTERACTIVE: return "PARTICLE_COLLISION_GROUP_INTERACTIVE";
    case ParticleCollisionGroup_t::PARTICLE_COLLISION_GROUP_PLAYER: return "PARTICLE_COLLISION_GROUP_PLAYER";
    case ParticleCollisionGroup_t::PARTICLE_COLLISION_GROUP_VEHICLE: return "PARTICLE_COLLISION_GROUP_VEHICLE";
    case ParticleCollisionGroup_t::PARTICLE_COLLISION_GROUP_NPC: return "PARTICLE_COLLISION_GROUP_NPC";
    case ParticleCollisionGroup_t::PARTICLE_COLLISION_GROUP_PROPS: return "PARTICLE_COLLISION_GROUP_PROPS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleCollisionMask_t v) noexcept {
    switch (v) {
    case ParticleCollisionMask_t::PARTICLE_MASK_ALL: return "PARTICLE_MASK_ALL";
    case ParticleCollisionMask_t::PARTICLE_MASK_SOLID: return "PARTICLE_MASK_SOLID";
    case ParticleCollisionMask_t::PARTICLE_MASK_WATER: return "PARTICLE_MASK_WATER";
    case ParticleCollisionMask_t::PARTICLE_MASK_SOLID_WATER: return "PARTICLE_MASK_SOLID_WATER";
    case ParticleCollisionMask_t::PARTICLE_MASK_SHOT: return "PARTICLE_MASK_SHOT";
    case ParticleCollisionMask_t::PARTICLE_MASK_SHOT_BRUSHONLY: return "PARTICLE_MASK_SHOT_BRUSHONLY";
    case ParticleCollisionMask_t::PARTICLE_MASK_SHOT_HULL: return "PARTICLE_MASK_SHOT_HULL";
    case ParticleCollisionMask_t::PARTICLE_MASK_OPAQUE: return "PARTICLE_MASK_OPAQUE";
    case ParticleCollisionMask_t::PARTICLE_MASK_DEFAULTPLAYERSOLID: return "PARTICLE_MASK_DEFAULTPLAYERSOLID";
    case ParticleCollisionMask_t::PARTICLE_MASK_NPCSOLID: return "PARTICLE_MASK_NPCSOLID";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleCollisionMode_t v) noexcept {
    switch (v) {
    case ParticleCollisionMode_t::COLLISION_MODE_PER_PARTICLE_TRACE: return "COLLISION_MODE_PER_PARTICLE_TRACE";
    case ParticleCollisionMode_t::COLLISION_MODE_USE_NEAREST_TRACE: return "COLLISION_MODE_USE_NEAREST_TRACE";
    case ParticleCollisionMode_t::COLLISION_MODE_PER_FRAME_PLANESET: return "COLLISION_MODE_PER_FRAME_PLANESET";
    case ParticleCollisionMode_t::COLLISION_MODE_INITIAL_TRACE_DOWN: return "COLLISION_MODE_INITIAL_TRACE_DOWN";
    case ParticleCollisionMode_t::COLLISION_MODE_DISABLED: return "COLLISION_MODE_DISABLED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleControlPointAxis_t v) noexcept {
    switch (v) {
    case ParticleControlPointAxis_t::PARTICLE_CP_AXIS_X: return "PARTICLE_CP_AXIS_X";
    case ParticleControlPointAxis_t::PARTICLE_CP_AXIS_Y: return "PARTICLE_CP_AXIS_Y";
    case ParticleControlPointAxis_t::PARTICLE_CP_AXIS_Z: return "PARTICLE_CP_AXIS_Z";
    case ParticleControlPointAxis_t::PARTICLE_CP_AXIS_NEGATIVE_X: return "PARTICLE_CP_AXIS_NEGATIVE_X";
    case ParticleControlPointAxis_t::PARTICLE_CP_AXIS_NEGATIVE_Y: return "PARTICLE_CP_AXIS_NEGATIVE_Y";
    case ParticleControlPointAxis_t::PARTICLE_CP_AXIS_NEGATIVE_Z: return "PARTICLE_CP_AXIS_NEGATIVE_Z";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleDepthFeatheringMode_t v) noexcept {
    switch (v) {
    case ParticleDepthFeatheringMode_t::PARTICLE_DEPTH_FEATHERING_OFF: return "PARTICLE_DEPTH_FEATHERING_OFF";
    case ParticleDepthFeatheringMode_t::PARTICLE_DEPTH_FEATHERING_ON_OPTIONAL: return "PARTICLE_DEPTH_FEATHERING_ON_OPTIONAL";
    case ParticleDepthFeatheringMode_t::PARTICLE_DEPTH_FEATHERING_ON_REQUIRED: return "PARTICLE_DEPTH_FEATHERING_ON_REQUIRED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleDetailLevel_t v) noexcept {
    switch (v) {
    case ParticleDetailLevel_t::PARTICLEDETAIL_LOW: return "PARTICLEDETAIL_LOW";
    case ParticleDetailLevel_t::PARTICLEDETAIL_MEDIUM: return "PARTICLEDETAIL_MEDIUM";
    case ParticleDetailLevel_t::PARTICLEDETAIL_HIGH: return "PARTICLEDETAIL_HIGH";
    case ParticleDetailLevel_t::PARTICLEDETAIL_ULTRA: return "PARTICLEDETAIL_ULTRA";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleEndcapMode_t v) noexcept {
    switch (v) {
    case ParticleEndcapMode_t::PARTICLE_ENDCAP_ALWAYS_ON: return "PARTICLE_ENDCAP_ALWAYS_ON";
    case ParticleEndcapMode_t::PARTICLE_ENDCAP_ENDCAP_OFF: return "PARTICLE_ENDCAP_ENDCAP_OFF";
    case ParticleEndcapMode_t::PARTICLE_ENDCAP_ENDCAP_ON: return "PARTICLE_ENDCAP_ENDCAP_ON";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleEntityPos_t v) noexcept {
    switch (v) {
    case ParticleEntityPos_t::PARTICLE_ABS_ORIGIN: return "PARTICLE_ABS_ORIGIN";
    case ParticleEntityPos_t::PARTICLE_WORLDSPACE_CENTER: return "PARTICLE_WORLDSPACE_CENTER";
    case ParticleEntityPos_t::PARTICLE_EYES: return "PARTICLE_EYES";
    case ParticleEntityPos_t::PARTICLE_FLASHLIGHT: return "PARTICLE_FLASHLIGHT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleFalloffFunction_t v) noexcept {
    switch (v) {
    case ParticleFalloffFunction_t::PARTICLE_FALLOFF_CONSTANT: return "PARTICLE_FALLOFF_CONSTANT";
    case ParticleFalloffFunction_t::PARTICLE_FALLOFF_LINEAR: return "PARTICLE_FALLOFF_LINEAR";
    case ParticleFalloffFunction_t::PARTICLE_FALLOFF_EXPONENTIAL: return "PARTICLE_FALLOFF_EXPONENTIAL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleFanType_t v) noexcept {
    switch (v) {
    case ParticleFanType_t::PARTICLE_FAN_TYPE_FAN: return "PARTICLE_FAN_TYPE_FAN";
    case ParticleFanType_t::PARTICLE_FAN_TYPE_ROTOR_WASH: return "PARTICLE_FAN_TYPE_ROTOR_WASH";
    case ParticleFanType_t::PARTICLE_FAN_TYPE_RADIAL: return "PARTICLE_FAN_TYPE_RADIAL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleFogType_t v) noexcept {
    switch (v) {
    case ParticleFogType_t::PARTICLE_FOG_GAME_DEFAULT: return "PARTICLE_FOG_GAME_DEFAULT";
    case ParticleFogType_t::PARTICLE_FOG_ENABLED: return "PARTICLE_FOG_ENABLED";
    case ParticleFogType_t::PARTICLE_FOG_DISABLED: return "PARTICLE_FOG_DISABLED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleHitboxBiasType_t v) noexcept {
    switch (v) {
    case ParticleHitboxBiasType_t::PARTICLE_HITBOX_BIAS_ENTITY: return "PARTICLE_HITBOX_BIAS_ENTITY";
    case ParticleHitboxBiasType_t::PARTICLE_HITBOX_BIAS_HITBOX: return "PARTICLE_HITBOX_BIAS_HITBOX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleHitboxDataSelection_t v) noexcept {
    switch (v) {
    case ParticleHitboxDataSelection_t::PARTICLE_HITBOX_AVERAGE_SPEED: return "PARTICLE_HITBOX_AVERAGE_SPEED";
    case ParticleHitboxDataSelection_t::PARTICLE_HITBOX_COUNT: return "PARTICLE_HITBOX_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleImpulseType_t v) noexcept {
    switch (v) {
    case ParticleImpulseType_t::IMPULSE_TYPE_NONE: return "IMPULSE_TYPE_NONE";
    case ParticleImpulseType_t::IMPULSE_TYPE_GENERIC: return "IMPULSE_TYPE_GENERIC";
    case ParticleImpulseType_t::IMPULSE_TYPE_ROPE: return "IMPULSE_TYPE_ROPE";
    case ParticleImpulseType_t::IMPULSE_TYPE_EXPLOSION: return "IMPULSE_TYPE_EXPLOSION";
    case ParticleImpulseType_t::IMPULSE_TYPE_EXPLOSION_UNDERWATER: return "IMPULSE_TYPE_EXPLOSION_UNDERWATER";
    case ParticleImpulseType_t::IMPULSE_TYPE_PARTICLE_SYSTEM: return "IMPULSE_TYPE_PARTICLE_SYSTEM";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleLightBehaviorChoiceList_t v) noexcept {
    switch (v) {
    case ParticleLightBehaviorChoiceList_t::PARTICLE_LIGHT_BEHAVIOR_FOLLOW_DIRECTION: return "PARTICLE_LIGHT_BEHAVIOR_FOLLOW_DIRECTION";
    case ParticleLightBehaviorChoiceList_t::PARTICLE_LIGHT_BEHAVIOR_ROPE: return "PARTICLE_LIGHT_BEHAVIOR_ROPE";
    case ParticleLightBehaviorChoiceList_t::PARTICLE_LIGHT_BEHAVIOR_TRAILS: return "PARTICLE_LIGHT_BEHAVIOR_TRAILS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleLightFogLightingMode_t v) noexcept {
    switch (v) {
    case ParticleLightFogLightingMode_t::PARTICLE_LIGHT_FOG_LIGHTING_MODE_NONE: return "PARTICLE_LIGHT_FOG_LIGHTING_MODE_NONE";
    case ParticleLightFogLightingMode_t::PARTICLE_LIGHT_FOG_LIGHTING_MODE_DYNAMIC: return "PARTICLE_LIGHT_FOG_LIGHTING_MODE_DYNAMIC";
    case ParticleLightFogLightingMode_t::PARTICLE_LIGHT_FOG_LIGHTING_MODE_DYNAMIC_NOSHADOWS: return "PARTICLE_LIGHT_FOG_LIGHTING_MODE_DYNAMIC_NOSHADOWS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleLightTypeChoiceList_t v) noexcept {
    switch (v) {
    case ParticleLightTypeChoiceList_t::PARTICLE_LIGHT_TYPE_POINT: return "PARTICLE_LIGHT_TYPE_POINT";
    case ParticleLightTypeChoiceList_t::PARTICLE_LIGHT_TYPE_SPOT: return "PARTICLE_LIGHT_TYPE_SPOT";
    case ParticleLightTypeChoiceList_t::PARTICLE_LIGHT_TYPE_FX: return "PARTICLE_LIGHT_TYPE_FX";
    case ParticleLightTypeChoiceList_t::PARTICLE_LIGHT_TYPE_CAPSULE: return "PARTICLE_LIGHT_TYPE_CAPSULE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleLightUnitChoiceList_t v) noexcept {
    switch (v) {
    case ParticleLightUnitChoiceList_t::PARTICLE_LIGHT_UNIT_CANDELAS: return "PARTICLE_LIGHT_UNIT_CANDELAS";
    case ParticleLightUnitChoiceList_t::PARTICLE_LIGHT_UNIT_LUMENS: return "PARTICLE_LIGHT_UNIT_LUMENS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleLightingQuality_t v) noexcept {
    switch (v) {
    case ParticleLightingQuality_t::PARTICLE_LIGHTING_PER_PARTICLE: return "PARTICLE_LIGHTING_PER_PARTICLE";
    case ParticleLightingQuality_t::PARTICLE_LIGHTING_PER_VERTEX: return "PARTICLE_LIGHTING_PER_VERTEX";
    case ParticleLightingQuality_t::PARTICLE_LIGHTING_PER_PIXEL: return "PARTICLE_LIGHTING_PER_PIXEL";
    case ParticleLightingQuality_t::PARTICLE_LIGHTING_OVERRIDE_POSITION: return "PARTICLE_LIGHTING_OVERRIDE_POSITION";
    case ParticleLightingQuality_t::PARTICLE_LIGHTING_OVERRIDE_COLOR: return "PARTICLE_LIGHTING_OVERRIDE_COLOR";
    case ParticleLightingQuality_t::PARTICLE_LIGHTING_ADD_EXTRA_LIGHT: return "PARTICLE_LIGHTING_ADD_EXTRA_LIGHT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleLightnintBranchBehavior_t v) noexcept {
    switch (v) {
    case ParticleLightnintBranchBehavior_t::PARTICLE_LIGHTNING_BRANCH_CURRENT_DIR: return "PARTICLE_LIGHTNING_BRANCH_CURRENT_DIR";
    case ParticleLightnintBranchBehavior_t::PARTICLE_LIGHTNING_BRANCH_ENDPOINT_DIR: return "PARTICLE_LIGHTNING_BRANCH_ENDPOINT_DIR";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleLiquidContents_t v) noexcept {
    switch (v) {
    case ParticleLiquidContents_t::PARTICLE_LIQUID_NONE: return "PARTICLE_LIQUID_NONE";
    case ParticleLiquidContents_t::PARTICLE_LIQUID_OIL: return "PARTICLE_LIQUID_OIL";
    case ParticleLiquidContents_t::PARTICLE_LIQUID_WATER: return "PARTICLE_LIQUID_WATER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleMassMode_t v) noexcept {
    switch (v) {
    case ParticleMassMode_t::PARTICLE_MASSMODE_RADIUS_CUBED: return "PARTICLE_MASSMODE_RADIUS_CUBED";
    case ParticleMassMode_t::PARTICLE_MASSMODE_RADIUS_SQUARED: return "PARTICLE_MASSMODE_RADIUS_SQUARED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleMultiSegmentCountSelection_t v) noexcept {
    switch (v) {
    case ParticleMultiSegmentCountSelection_t::PARTICLE_MULTISEGMENT_SEG_COUNT_7: return "PARTICLE_MULTISEGMENT_SEG_COUNT_7";
    case ParticleMultiSegmentCountSelection_t::PARTICLE_MULTISEGMENT_SEG_COUNT_14: return "PARTICLE_MULTISEGMENT_SEG_COUNT_14";
    case ParticleMultiSegmentCountSelection_t::PARTICLE_MULTISEGMENT_SEG_COUNT_16: return "PARTICLE_MULTISEGMENT_SEG_COUNT_16";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleMultiSegmentInputSelection_t v) noexcept {
    switch (v) {
    case ParticleMultiSegmentInputSelection_t::PARTICLE_MULTISEGMENT_SELECTION_FLOAT: return "PARTICLE_MULTISEGMENT_SELECTION_FLOAT";
    case ParticleMultiSegmentInputSelection_t::PARTICLE_MULTISEGMENT_SELECTION_STRING: return "PARTICLE_MULTISEGMENT_SELECTION_STRING";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleMultiSegmentSpecialCharacter_t v) noexcept {
    switch (v) {
    case ParticleMultiSegmentSpecialCharacter_t::PARTICLE_MULTISEGMENT_SPECIAL_NONE: return "PARTICLE_MULTISEGMENT_SPECIAL_NONE";
    case ParticleMultiSegmentSpecialCharacter_t::PARTICLE_MULTISEGMENT_SPECIAL_DECIMAL: return "PARTICLE_MULTISEGMENT_SPECIAL_DECIMAL";
    case ParticleMultiSegmentSpecialCharacter_t::PARTICLE_MULTISEGMENT_SPECIAL_COLON: return "PARTICLE_MULTISEGMENT_SPECIAL_COLON";
    case ParticleMultiSegmentSpecialCharacter_t::PARTICLE_MULTISEGMENT_SPECIAL_DEGREES: return "PARTICLE_MULTISEGMENT_SPECIAL_DEGREES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleOmni2LighOrientationChoiceList_t v) noexcept {
    switch (v) {
    case ParticleOmni2LighOrientationChoiceList_t::PARTICLE_OMNI2_LIGHT_ORIENTATION_ROTATIONS: return "PARTICLE_OMNI2_LIGHT_ORIENTATION_ROTATIONS";
    case ParticleOmni2LighOrientationChoiceList_t::PARTICLE_OMNI2_LIGHT_ORIENTATION_NORMAL: return "PARTICLE_OMNI2_LIGHT_ORIENTATION_NORMAL";
    case ParticleOmni2LighOrientationChoiceList_t::PARTICLE_OMNI2_LIGHT_ORIENTATION_NORMAL_ROLL: return "PARTICLE_OMNI2_LIGHT_ORIENTATION_NORMAL_ROLL";
    case ParticleOmni2LighOrientationChoiceList_t::PARTICLE_OMNI2_LIGHT_ORIENTATION_TARGET: return "PARTICLE_OMNI2_LIGHT_ORIENTATION_TARGET";
    case ParticleOmni2LighOrientationChoiceList_t::PARTICLE_OMNI2_LIGHT_ORIENTATION_TARGET_ROLL: return "PARTICLE_OMNI2_LIGHT_ORIENTATION_TARGET_ROLL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleOmni2LightTypeChoiceList_t v) noexcept {
    switch (v) {
    case ParticleOmni2LightTypeChoiceList_t::PARTICLE_OMNI2_LIGHT_TYPE_POINT: return "PARTICLE_OMNI2_LIGHT_TYPE_POINT";
    case ParticleOmni2LightTypeChoiceList_t::PARTICLE_OMNI2_LIGHT_TYPE_SPHERE: return "PARTICLE_OMNI2_LIGHT_TYPE_SPHERE";
    case ParticleOmni2LightTypeChoiceList_t::PARTICLE_OMNI2_LIGHT_TYPE_BARN: return "PARTICLE_OMNI2_LIGHT_TYPE_BARN";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleOrientationChoiceList_t v) noexcept {
    switch (v) {
    case ParticleOrientationChoiceList_t::PARTICLE_ORIENTATION_SCREEN_ALIGNED: return "PARTICLE_ORIENTATION_SCREEN_ALIGNED";
    case ParticleOrientationChoiceList_t::PARTICLE_ORIENTATION_SCREEN_Z_ALIGNED: return "PARTICLE_ORIENTATION_SCREEN_Z_ALIGNED";
    case ParticleOrientationChoiceList_t::PARTICLE_ORIENTATION_WORLD_Z_ALIGNED: return "PARTICLE_ORIENTATION_WORLD_Z_ALIGNED";
    case ParticleOrientationChoiceList_t::PARTICLE_ORIENTATION_ALIGN_TO_PARTICLE_NORMAL: return "PARTICLE_ORIENTATION_ALIGN_TO_PARTICLE_NORMAL";
    case ParticleOrientationChoiceList_t::PARTICLE_ORIENTATION_SCREENALIGN_TO_PARTICLE_NORMAL: return "PARTICLE_ORIENTATION_SCREENALIGN_TO_PARTICLE_NORMAL";
    case ParticleOrientationChoiceList_t::PARTICLE_ORIENTATION_FULL_3AXIS_ROTATION: return "PARTICLE_ORIENTATION_FULL_3AXIS_ROTATION";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleOrientationSetMode_t v) noexcept {
    switch (v) {
    case ParticleOrientationSetMode_t::PARTICLE_ORIENTATION_SET_NONE: return "PARTICLE_ORIENTATION_SET_NONE";
    case ParticleOrientationSetMode_t::PARTICLE_ORIENTATION_SET_FROM_VELOCITY: return "PARTICLE_ORIENTATION_SET_FROM_VELOCITY";
    case ParticleOrientationSetMode_t::PARTICLE_ORIENTATION_SET_FROM_NORMAL: return "PARTICLE_ORIENTATION_SET_FROM_NORMAL";
    case ParticleOrientationSetMode_t::PARTICLE_ORIENTATION_SET_FROM_ROTATIONS: return "PARTICLE_ORIENTATION_SET_FROM_ROTATIONS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleOrientationType_t v) noexcept {
    switch (v) {
    case ParticleOrientationType_t::PARTICLE_ORIENTATION_NONE: return "PARTICLE_ORIENTATION_NONE";
    case ParticleOrientationType_t::PARTICLE_ORIENTATION_VELOCITY: return "PARTICLE_ORIENTATION_VELOCITY";
    case ParticleOrientationType_t::PARTICLE_ORIENTATION_NORMAL: return "PARTICLE_ORIENTATION_NORMAL";
    case ParticleOrientationType_t::PARTICLE_ORIENTATION_ROTATION: return "PARTICLE_ORIENTATION_ROTATION";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleOutputBlendMode_t v) noexcept {
    switch (v) {
    case ParticleOutputBlendMode_t::PARTICLE_OUTPUT_BLEND_MODE_ALPHA: return "PARTICLE_OUTPUT_BLEND_MODE_ALPHA";
    case ParticleOutputBlendMode_t::PARTICLE_OUTPUT_BLEND_MODE_ADD: return "PARTICLE_OUTPUT_BLEND_MODE_ADD";
    case ParticleOutputBlendMode_t::PARTICLE_OUTPUT_BLEND_MODE_BLEND_ADD: return "PARTICLE_OUTPUT_BLEND_MODE_BLEND_ADD";
    case ParticleOutputBlendMode_t::PARTICLE_OUTPUT_BLEND_MODE_HALF_BLEND_ADD: return "PARTICLE_OUTPUT_BLEND_MODE_HALF_BLEND_ADD";
    case ParticleOutputBlendMode_t::PARTICLE_OUTPUT_BLEND_MODE_NEG_HALF_BLEND_ADD: return "PARTICLE_OUTPUT_BLEND_MODE_NEG_HALF_BLEND_ADD";
    case ParticleOutputBlendMode_t::PARTICLE_OUTPUT_BLEND_MODE_MOD2X: return "PARTICLE_OUTPUT_BLEND_MODE_MOD2X";
    case ParticleOutputBlendMode_t::PARTICLE_OUTPUT_BLEND_MODE_LIGHTEN: return "PARTICLE_OUTPUT_BLEND_MODE_LIGHTEN";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleParentSetMode_t v) noexcept {
    switch (v) {
    case ParticleParentSetMode_t::PARTICLE_SET_PARENT_NO: return "PARTICLE_SET_PARENT_NO";
    case ParticleParentSetMode_t::PARTICLE_SET_PARENT_IMMEDIATE: return "PARTICLE_SET_PARENT_IMMEDIATE";
    case ParticleParentSetMode_t::PARTICLE_SET_PARENT_ROOT: return "PARTICLE_SET_PARENT_ROOT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticlePinDistance_t v) noexcept {
    switch (v) {
    case ParticlePinDistance_t::PARTICLE_PIN_DISTANCE_NONE: return "PARTICLE_PIN_DISTANCE_NONE";
    case ParticlePinDistance_t::PARTICLE_PIN_DISTANCE_NEIGHBOR: return "PARTICLE_PIN_DISTANCE_NEIGHBOR";
    case ParticlePinDistance_t::PARTICLE_PIN_DISTANCE_FARTHEST: return "PARTICLE_PIN_DISTANCE_FARTHEST";
    case ParticlePinDistance_t::PARTICLE_PIN_DISTANCE_FIRST: return "PARTICLE_PIN_DISTANCE_FIRST";
    case ParticlePinDistance_t::PARTICLE_PIN_DISTANCE_LAST: return "PARTICLE_PIN_DISTANCE_LAST";
    case ParticlePinDistance_t::PARTICLE_PIN_DISTANCE_CENTER: return "PARTICLE_PIN_DISTANCE_CENTER";
    case ParticlePinDistance_t::PARTICLE_PIN_DISTANCE_CP: return "PARTICLE_PIN_DISTANCE_CP";
    case ParticlePinDistance_t::PARTICLE_PIN_DISTANCE_CP_PAIR_EITHER: return "PARTICLE_PIN_DISTANCE_CP_PAIR_EITHER";
    case ParticlePinDistance_t::PARTICLE_PIN_DISTANCE_CP_PAIR_BOTH: return "PARTICLE_PIN_DISTANCE_CP_PAIR_BOTH";
    case ParticlePinDistance_t::PARTICLE_PIN_SPEED: return "PARTICLE_PIN_SPEED";
    case ParticlePinDistance_t::PARTICLE_PIN_COLLECTION_AGE: return "PARTICLE_PIN_COLLECTION_AGE";
    case ParticlePinDistance_t::PARTICLE_PIN_FLOAT_VALUE: return "PARTICLE_PIN_FLOAT_VALUE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticlePostProcessPriorityGroup_t v) noexcept {
    switch (v) {
    case ParticlePostProcessPriorityGroup_t::PARTICLE_POST_PROCESS_PRIORITY_LEVEL_VOLUME: return "PARTICLE_POST_PROCESS_PRIORITY_LEVEL_VOLUME";
    case ParticlePostProcessPriorityGroup_t::PARTICLE_POST_PROCESS_PRIORITY_LEVEL_OVERRIDE: return "PARTICLE_POST_PROCESS_PRIORITY_LEVEL_OVERRIDE";
    case ParticlePostProcessPriorityGroup_t::PARTICLE_POST_PROCESS_PRIORITY_GAMEPLAY_EFFECT: return "PARTICLE_POST_PROCESS_PRIORITY_GAMEPLAY_EFFECT";
    case ParticlePostProcessPriorityGroup_t::PARTICLE_POST_PROCESS_PRIORITY_GAMEPLAY_STATE_LOW: return "PARTICLE_POST_PROCESS_PRIORITY_GAMEPLAY_STATE_LOW";
    case ParticlePostProcessPriorityGroup_t::PARTICLE_POST_PROCESS_PRIORITY_GAMEPLAY_STATE_HIGH: return "PARTICLE_POST_PROCESS_PRIORITY_GAMEPLAY_STATE_HIGH";
    case ParticlePostProcessPriorityGroup_t::PARTICLE_POST_PROCESS_PRIORITY_GLOBAL_UI: return "PARTICLE_POST_PROCESS_PRIORITY_GLOBAL_UI";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleRotationLockType_t v) noexcept {
    switch (v) {
    case ParticleRotationLockType_t::PARTICLE_ROTATION_LOCK_NONE: return "PARTICLE_ROTATION_LOCK_NONE";
    case ParticleRotationLockType_t::PARTICLE_ROTATION_LOCK_ROTATIONS: return "PARTICLE_ROTATION_LOCK_ROTATIONS";
    case ParticleRotationLockType_t::PARTICLE_ROTATION_LOCK_NORMAL: return "PARTICLE_ROTATION_LOCK_NORMAL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleSelection_t v) noexcept {
    switch (v) {
    case ParticleSelection_t::PARTICLE_SELECTION_FIRST: return "PARTICLE_SELECTION_FIRST";
    case ParticleSelection_t::PARTICLE_SELECTION_LAST: return "PARTICLE_SELECTION_LAST";
    case ParticleSelection_t::PARTICLE_SELECTION_NUMBER: return "PARTICLE_SELECTION_NUMBER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleSequenceCropOverride_t v) noexcept {
    switch (v) {
    case ParticleSequenceCropOverride_t::PARTICLE_SEQUENCE_CROP_OVERRIDE_DEFAULT: return "PARTICLE_SEQUENCE_CROP_OVERRIDE_DEFAULT";
    case ParticleSequenceCropOverride_t::PARTICLE_SEQUENCE_CROP_OVERRIDE_FORCE_OFF: return "PARTICLE_SEQUENCE_CROP_OVERRIDE_FORCE_OFF";
    case ParticleSequenceCropOverride_t::PARTICLE_SEQUENCE_CROP_OVERRIDE_FORCE_ON: return "PARTICLE_SEQUENCE_CROP_OVERRIDE_FORCE_ON";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleSortingChoiceList_t v) noexcept {
    switch (v) {
    case ParticleSortingChoiceList_t::PARTICLE_SORTING_NEAREST: return "PARTICLE_SORTING_NEAREST";
    case ParticleSortingChoiceList_t::PARTICLE_SORTING_CREATION_TIME: return "PARTICLE_SORTING_CREATION_TIME";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleTextureLayerBlendType_t v) noexcept {
    switch (v) {
    case ParticleTextureLayerBlendType_t::SPRITECARD_TEXTURE_BLEND_MULTIPLY: return "SPRITECARD_TEXTURE_BLEND_MULTIPLY";
    case ParticleTextureLayerBlendType_t::SPRITECARD_TEXTURE_BLEND_MOD2X: return "SPRITECARD_TEXTURE_BLEND_MOD2X";
    case ParticleTextureLayerBlendType_t::SPRITECARD_TEXTURE_BLEND_REPLACE: return "SPRITECARD_TEXTURE_BLEND_REPLACE";
    case ParticleTextureLayerBlendType_t::SPRITECARD_TEXTURE_BLEND_ADD: return "SPRITECARD_TEXTURE_BLEND_ADD";
    case ParticleTextureLayerBlendType_t::SPRITECARD_TEXTURE_BLEND_SUBTRACT: return "SPRITECARD_TEXTURE_BLEND_SUBTRACT";
    case ParticleTextureLayerBlendType_t::SPRITECARD_TEXTURE_BLEND_AVERAGE: return "SPRITECARD_TEXTURE_BLEND_AVERAGE";
    case ParticleTextureLayerBlendType_t::SPRITECARD_TEXTURE_BLEND_LUMINANCE: return "SPRITECARD_TEXTURE_BLEND_LUMINANCE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleToolsState_t v) noexcept {
    switch (v) {
    case ParticleToolsState_t::PARTICLE_TOOLS_STATE_ALWAYS_ON: return "PARTICLE_TOOLS_STATE_ALWAYS_ON";
    case ParticleToolsState_t::PARTICLE_TOOLS_STATE_TOOLS_ONLY: return "PARTICLE_TOOLS_STATE_TOOLS_ONLY";
    case ParticleToolsState_t::PARTICLE_TOOLS_STATE_GAME_ONLY: return "PARTICLE_TOOLS_STATE_GAME_ONLY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleTopology_t v) noexcept {
    switch (v) {
    case ParticleTopology_t::PARTICLE_TOPOLOGY_POINTS: return "PARTICLE_TOPOLOGY_POINTS";
    case ParticleTopology_t::PARTICLE_TOPOLOGY_LINES: return "PARTICLE_TOPOLOGY_LINES";
    case ParticleTopology_t::PARTICLE_TOPOLOGY_TRIS: return "PARTICLE_TOPOLOGY_TRIS";
    case ParticleTopology_t::PARTICLE_TOPOLOGY_QUADS: return "PARTICLE_TOPOLOGY_QUADS";
    case ParticleTopology_t::PARTICLE_TOPOLOGY_CUBES: return "PARTICLE_TOPOLOGY_CUBES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleTraceMissBehavior_t v) noexcept {
    switch (v) {
    case ParticleTraceMissBehavior_t::PARTICLE_TRACE_MISS_BEHAVIOR_NONE: return "PARTICLE_TRACE_MISS_BEHAVIOR_NONE";
    case ParticleTraceMissBehavior_t::PARTICLE_TRACE_MISS_BEHAVIOR_KILL: return "PARTICLE_TRACE_MISS_BEHAVIOR_KILL";
    case ParticleTraceMissBehavior_t::PARTICLE_TRACE_MISS_BEHAVIOR_TRACE_END: return "PARTICLE_TRACE_MISS_BEHAVIOR_TRACE_END";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleTraceSet_t v) noexcept {
    switch (v) {
    case ParticleTraceSet_t::PARTICLE_TRACE_SET_ALL: return "PARTICLE_TRACE_SET_ALL";
    case ParticleTraceSet_t::PARTICLE_TRACE_SET_STATIC: return "PARTICLE_TRACE_SET_STATIC";
    case ParticleTraceSet_t::PARTICLE_TRACE_SET_STATIC_AND_KEYFRAMED: return "PARTICLE_TRACE_SET_STATIC_AND_KEYFRAMED";
    case ParticleTraceSet_t::PARTICLE_TRACE_SET_DYNAMIC: return "PARTICLE_TRACE_SET_DYNAMIC";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleVRHandChoiceList_t v) noexcept {
    switch (v) {
    case ParticleVRHandChoiceList_t::PARTICLE_VRHAND_LEFT: return "PARTICLE_VRHAND_LEFT";
    case ParticleVRHandChoiceList_t::PARTICLE_VRHAND_RIGHT: return "PARTICLE_VRHAND_RIGHT";
    case ParticleVRHandChoiceList_t::PARTICLE_VRHAND_CP: return "PARTICLE_VRHAND_CP";
    case ParticleVRHandChoiceList_t::PARTICLE_VRHAND_CP_OBJECT: return "PARTICLE_VRHAND_CP_OBJECT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleVolumetricSmokeCreationType_t v) noexcept {
    switch (v) {
    case ParticleVolumetricSmokeCreationType_t::PARTICLE_VOLUMETRIC_SMOKE_TYPE_CONTINUOUS: return "PARTICLE_VOLUMETRIC_SMOKE_TYPE_CONTINUOUS";
    case ParticleVolumetricSmokeCreationType_t::PARTICLE_VOLUMETRIC_SMOKE_TYPE_IMPULSE: return "PARTICLE_VOLUMETRIC_SMOKE_TYPE_IMPULSE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleVolumetricSmokeType_t v) noexcept {
    switch (v) {
    case ParticleVolumetricSmokeType_t::PARTICLE_VOLUMETRIC_SMOKE_TYPE_EMISSION: return "PARTICLE_VOLUMETRIC_SMOKE_TYPE_EMISSION";
    case ParticleVolumetricSmokeType_t::PARTICLE_VOLUMETRIC_SMOKE_TYPE_SINK: return "PARTICLE_VOLUMETRIC_SMOKE_TYPE_SINK";
    case ParticleVolumetricSmokeType_t::PARTICLE_VOLUMETRIC_SMOKE_TYPE_REPEL: return "PARTICLE_VOLUMETRIC_SMOKE_TYPE_REPEL";
    case ParticleVolumetricSmokeType_t::PARTICLE_VOLUMETRIC_SMOKE_TYPE_TRACE: return "PARTICLE_VOLUMETRIC_SMOKE_TYPE_TRACE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PetGroundType_t v) noexcept {
    switch (v) {
    case PetGroundType_t::PET_GROUND_NONE: return "PET_GROUND_NONE";
    case PetGroundType_t::PET_GROUND_GRID: return "PET_GROUND_GRID";
    case PetGroundType_t::PET_GROUND_PLANE: return "PET_GROUND_PLANE";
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
constexpr std::string_view Name(RenderModelSubModelFieldType_t v) noexcept {
    switch (v) {
    case RenderModelSubModelFieldType_t::SUBMODEL_AS_BODYGROUP_SUBMODEL: return "SUBMODEL_AS_BODYGROUP_SUBMODEL";
    case RenderModelSubModelFieldType_t::SUBMODEL_AS_MESHGROUP_INDEX: return "SUBMODEL_AS_MESHGROUP_INDEX";
    case RenderModelSubModelFieldType_t::SUBMODEL_AS_MESHGROUP_MASK: return "SUBMODEL_AS_MESHGROUP_MASK";
    case RenderModelSubModelFieldType_t::SUBMODEL_IGNORED_USE_MODEL_DEFAULT_MESHGROUP_MASK: return "SUBMODEL_IGNORED_USE_MODEL_DEFAULT_MESHGROUP_MASK";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ScalarExpressionType_t v) noexcept {
    switch (v) {
    case ScalarExpressionType_t::SCALAR_EXPRESSION_UNINITIALIZED: return "SCALAR_EXPRESSION_UNINITIALIZED";
    case ScalarExpressionType_t::SCALAR_EXPRESSION_ADD: return "SCALAR_EXPRESSION_ADD";
    case ScalarExpressionType_t::SCALAR_EXPRESSION_SUBTRACT: return "SCALAR_EXPRESSION_SUBTRACT";
    case ScalarExpressionType_t::SCALAR_EXPRESSION_MUL: return "SCALAR_EXPRESSION_MUL";
    case ScalarExpressionType_t::SCALAR_EXPRESSION_DIVIDE: return "SCALAR_EXPRESSION_DIVIDE";
    case ScalarExpressionType_t::SCALAR_EXPRESSION_INPUT_1: return "SCALAR_EXPRESSION_INPUT_1";
    case ScalarExpressionType_t::SCALAR_EXPRESSION_MIN: return "SCALAR_EXPRESSION_MIN";
    case ScalarExpressionType_t::SCALAR_EXPRESSION_MAX: return "SCALAR_EXPRESSION_MAX";
    case ScalarExpressionType_t::SCALAR_EXPRESSION_MOD: return "SCALAR_EXPRESSION_MOD";
    case ScalarExpressionType_t::SCALAR_EXPRESSION_EQUAL: return "SCALAR_EXPRESSION_EQUAL";
    case ScalarExpressionType_t::SCALAR_EXPRESSION_GT: return "SCALAR_EXPRESSION_GT";
    case ScalarExpressionType_t::SCALAR_EXPRESSION_LT: return "SCALAR_EXPRESSION_LT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SetStatisticExpressionType_t v) noexcept {
    switch (v) {
    case SetStatisticExpressionType_t::SET_EXPRESSION_UNINITIALIZED: return "SET_EXPRESSION_UNINITIALIZED";
    case SetStatisticExpressionType_t::SET_EXPRESSION_SUM: return "SET_EXPRESSION_SUM";
    case SetStatisticExpressionType_t::SET_EXPRESSION_MEAN: return "SET_EXPRESSION_MEAN";
    case SetStatisticExpressionType_t::SET_EXPRESSION_MEDIAN: return "SET_EXPRESSION_MEDIAN";
    case SetStatisticExpressionType_t::SET_EXPRESSION_MODE: return "SET_EXPRESSION_MODE";
    case SetStatisticExpressionType_t::SET_EXPRESSION_STANDARD_DEVIATION: return "SET_EXPRESSION_STANDARD_DEVIATION";
    case SetStatisticExpressionType_t::SET_EXPRESSION_MIN: return "SET_EXPRESSION_MIN";
    case SetStatisticExpressionType_t::SET_EXPRESSION_MAX: return "SET_EXPRESSION_MAX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SnapshotIndexType_t v) noexcept {
    switch (v) {
    case SnapshotIndexType_t::SNAPSHOT_INDEX_INCREMENT: return "SNAPSHOT_INDEX_INCREMENT";
    case SnapshotIndexType_t::SNAPSHOT_INDEX_DIRECT: return "SNAPSHOT_INDEX_DIRECT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SpriteCardPerParticleScale_t v) noexcept {
    switch (v) {
    case SpriteCardPerParticleScale_t::SPRITECARD_TEXTURE_PP_SCALE_NONE: return "SPRITECARD_TEXTURE_PP_SCALE_NONE";
    case SpriteCardPerParticleScale_t::SPRITECARD_TEXTURE_PP_SCALE_PARTICLE_AGE: return "SPRITECARD_TEXTURE_PP_SCALE_PARTICLE_AGE";
    case SpriteCardPerParticleScale_t::SPRITECARD_TEXTURE_PP_SCALE_ANIMATION_FRAME: return "SPRITECARD_TEXTURE_PP_SCALE_ANIMATION_FRAME";
    case SpriteCardPerParticleScale_t::SPRITECARD_TEXTURE_PP_SCALE_SHADER_EXTRA_DATA1: return "SPRITECARD_TEXTURE_PP_SCALE_SHADER_EXTRA_DATA1";
    case SpriteCardPerParticleScale_t::SPRITECARD_TEXTURE_PP_SCALE_SHADER_EXTRA_DATA2: return "SPRITECARD_TEXTURE_PP_SCALE_SHADER_EXTRA_DATA2";
    case SpriteCardPerParticleScale_t::SPRITECARD_TEXTURE_PP_SCALE_PARTICLE_ALPHA: return "SPRITECARD_TEXTURE_PP_SCALE_PARTICLE_ALPHA";
    case SpriteCardPerParticleScale_t::SPRITECARD_TEXTURE_PP_SCALE_SHADER_RADIUS: return "SPRITECARD_TEXTURE_PP_SCALE_SHADER_RADIUS";
    case SpriteCardPerParticleScale_t::SPRITECARD_TEXTURE_PP_SCALE_ROLL: return "SPRITECARD_TEXTURE_PP_SCALE_ROLL";
    case SpriteCardPerParticleScale_t::SPRITECARD_TEXTURE_PP_SCALE_YAW: return "SPRITECARD_TEXTURE_PP_SCALE_YAW";
    case SpriteCardPerParticleScale_t::SPRITECARD_TEXTURE_PP_SCALE_PITCH: return "SPRITECARD_TEXTURE_PP_SCALE_PITCH";
    case SpriteCardPerParticleScale_t::SPRITECARD_TEXTURE_PP_SCALE_RANDOM: return "SPRITECARD_TEXTURE_PP_SCALE_RANDOM";
    case SpriteCardPerParticleScale_t::SPRITECARD_TEXTURE_PP_SCALE_NEG_RANDOM: return "SPRITECARD_TEXTURE_PP_SCALE_NEG_RANDOM";
    case SpriteCardPerParticleScale_t::SPRITECARD_TEXTURE_PP_SCALE_RANDOM_TIME: return "SPRITECARD_TEXTURE_PP_SCALE_RANDOM_TIME";
    case SpriteCardPerParticleScale_t::SPRITECARD_TEXTURE_PP_SCALE_NEG_RANDOM_TIME: return "SPRITECARD_TEXTURE_PP_SCALE_NEG_RANDOM_TIME";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SpriteCardShaderType_t v) noexcept {
    switch (v) {
    case SpriteCardShaderType_t::SPRITECARD_SHADER_BASE: return "SPRITECARD_SHADER_BASE";
    case SpriteCardShaderType_t::SPRITECARD_SHADER_CUSTOM: return "SPRITECARD_SHADER_CUSTOM";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SpriteCardTextureChannel_t v) noexcept {
    switch (v) {
    case SpriteCardTextureChannel_t::SPRITECARD_TEXTURE_CHANNEL_MIX_RGB: return "SPRITECARD_TEXTURE_CHANNEL_MIX_RGB";
    case SpriteCardTextureChannel_t::SPRITECARD_TEXTURE_CHANNEL_MIX_RGBA: return "SPRITECARD_TEXTURE_CHANNEL_MIX_RGBA";
    case SpriteCardTextureChannel_t::SPRITECARD_TEXTURE_CHANNEL_MIX_A: return "SPRITECARD_TEXTURE_CHANNEL_MIX_A";
    case SpriteCardTextureChannel_t::SPRITECARD_TEXTURE_CHANNEL_MIX_RGB_A: return "SPRITECARD_TEXTURE_CHANNEL_MIX_RGB_A";
    case SpriteCardTextureChannel_t::SPRITECARD_TEXTURE_CHANNEL_MIX_RGB_ALPHAMASK: return "SPRITECARD_TEXTURE_CHANNEL_MIX_RGB_ALPHAMASK";
    case SpriteCardTextureChannel_t::SPRITECARD_TEXTURE_CHANNEL_MIX_RGB_RGBMASK: return "SPRITECARD_TEXTURE_CHANNEL_MIX_RGB_RGBMASK";
    case SpriteCardTextureChannel_t::SPRITECARD_TEXTURE_CHANNEL_MIX_RGBA_RGBALPHA: return "SPRITECARD_TEXTURE_CHANNEL_MIX_RGBA_RGBALPHA";
    case SpriteCardTextureChannel_t::SPRITECARD_TEXTURE_CHANNEL_MIX_A_RGBALPHA: return "SPRITECARD_TEXTURE_CHANNEL_MIX_A_RGBALPHA";
    case SpriteCardTextureChannel_t::SPRITECARD_TEXTURE_CHANNEL_MIX_RGB_A_RGBALPHA: return "SPRITECARD_TEXTURE_CHANNEL_MIX_RGB_A_RGBALPHA";
    case SpriteCardTextureChannel_t::SPRITECARD_TEXTURE_CHANNEL_MIX_R: return "SPRITECARD_TEXTURE_CHANNEL_MIX_R";
    case SpriteCardTextureChannel_t::SPRITECARD_TEXTURE_CHANNEL_MIX_G: return "SPRITECARD_TEXTURE_CHANNEL_MIX_G";
    case SpriteCardTextureChannel_t::SPRITECARD_TEXTURE_CHANNEL_MIX_B: return "SPRITECARD_TEXTURE_CHANNEL_MIX_B";
    case SpriteCardTextureChannel_t::SPRITECARD_TEXTURE_CHANNEL_MIX_RALPHA: return "SPRITECARD_TEXTURE_CHANNEL_MIX_RALPHA";
    case SpriteCardTextureChannel_t::SPRITECARD_TEXTURE_CHANNEL_MIX_GALPHA: return "SPRITECARD_TEXTURE_CHANNEL_MIX_GALPHA";
    case SpriteCardTextureChannel_t::SPRITECARD_TEXTURE_CHANNEL_MIX_BALPHA: return "SPRITECARD_TEXTURE_CHANNEL_MIX_BALPHA";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SpriteCardTextureType_t v) noexcept {
    switch (v) {
    case SpriteCardTextureType_t::SPRITECARD_TEXTURE_DIFFUSE: return "SPRITECARD_TEXTURE_DIFFUSE";
    case SpriteCardTextureType_t::SPRITECARD_TEXTURE_ZOOM: return "SPRITECARD_TEXTURE_ZOOM";
    case SpriteCardTextureType_t::SPRITECARD_TEXTURE_1D_COLOR_LOOKUP: return "SPRITECARD_TEXTURE_1D_COLOR_LOOKUP";
    case SpriteCardTextureType_t::SPRITECARD_TEXTURE_UVDISTORTION: return "SPRITECARD_TEXTURE_UVDISTORTION";
    case SpriteCardTextureType_t::SPRITECARD_TEXTURE_UVDISTORTION_ZOOM: return "SPRITECARD_TEXTURE_UVDISTORTION_ZOOM";
    case SpriteCardTextureType_t::SPRITECARD_TEXTURE_NORMALMAP: return "SPRITECARD_TEXTURE_NORMALMAP";
    case SpriteCardTextureType_t::SPRITECARD_TEXTURE_ANIMMOTIONVEC: return "SPRITECARD_TEXTURE_ANIMMOTIONVEC";
    case SpriteCardTextureType_t::SPRITECARD_TEXTURE_SPHERICAL_HARMONICS_A: return "SPRITECARD_TEXTURE_SPHERICAL_HARMONICS_A";
    case SpriteCardTextureType_t::SPRITECARD_TEXTURE_SPHERICAL_HARMONICS_B: return "SPRITECARD_TEXTURE_SPHERICAL_HARMONICS_B";
    case SpriteCardTextureType_t::SPRITECARD_TEXTURE_SPHERICAL_HARMONICS_C: return "SPRITECARD_TEXTURE_SPHERICAL_HARMONICS_C";
    case SpriteCardTextureType_t::SPRITECARD_TEXTURE_DEPTH: return "SPRITECARD_TEXTURE_DEPTH";
    case SpriteCardTextureType_t::SPRITECARD_TEXTURE_ILLUMINATION_GRADIENT: return "SPRITECARD_TEXTURE_ILLUMINATION_GRADIENT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(StandardLightingAttenuationStyle_t v) noexcept {
    switch (v) {
    case StandardLightingAttenuationStyle_t::LIGHT_STYLE_OLD: return "LIGHT_STYLE_OLD";
    case StandardLightingAttenuationStyle_t::LIGHT_STYLE_NEW: return "LIGHT_STYLE_NEW";
    }
    return std::string_view{};
}
constexpr std::string_view Name(TextureRepetitionMode_t v) noexcept {
    switch (v) {
    case TextureRepetitionMode_t::TEXTURE_REPETITION_PARTICLE: return "TEXTURE_REPETITION_PARTICLE";
    case TextureRepetitionMode_t::TEXTURE_REPETITION_PATH: return "TEXTURE_REPETITION_PATH";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VectorExpressionType_t v) noexcept {
    switch (v) {
    case VectorExpressionType_t::VECTOR_EXPRESSION_UNINITIALIZED: return "VECTOR_EXPRESSION_UNINITIALIZED";
    case VectorExpressionType_t::VECTOR_EXPRESSION_ADD: return "VECTOR_EXPRESSION_ADD";
    case VectorExpressionType_t::VECTOR_EXPRESSION_SUBTRACT: return "VECTOR_EXPRESSION_SUBTRACT";
    case VectorExpressionType_t::VECTOR_EXPRESSION_MUL: return "VECTOR_EXPRESSION_MUL";
    case VectorExpressionType_t::VECTOR_EXPRESSION_DIVIDE: return "VECTOR_EXPRESSION_DIVIDE";
    case VectorExpressionType_t::VECTOR_EXPRESSION_INPUT_1: return "VECTOR_EXPRESSION_INPUT_1";
    case VectorExpressionType_t::VECTOR_EXPRESSION_MIN: return "VECTOR_EXPRESSION_MIN";
    case VectorExpressionType_t::VECTOR_EXPRESSION_MAX: return "VECTOR_EXPRESSION_MAX";
    case VectorExpressionType_t::VECTOR_EXPRESSION_CROSSPRODUCT: return "VECTOR_EXPRESSION_CROSSPRODUCT";
    case VectorExpressionType_t::VECTOR_EXPRESSION_LERP: return "VECTOR_EXPRESSION_LERP";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VectorFloatExpressionType_t v) noexcept {
    switch (v) {
    case VectorFloatExpressionType_t::VECTOR_FLOAT_EXPRESSION_UNINITIALIZED: return "VECTOR_FLOAT_EXPRESSION_UNINITIALIZED";
    case VectorFloatExpressionType_t::VECTOR_FLOAT_EXPRESSION_DOTPRODUCT: return "VECTOR_FLOAT_EXPRESSION_DOTPRODUCT";
    case VectorFloatExpressionType_t::VECTOR_FLOAT_EXPRESSION_DISTANCE: return "VECTOR_FLOAT_EXPRESSION_DISTANCE";
    case VectorFloatExpressionType_t::VECTOR_FLOAT_EXPRESSION_DISTANCESQR: return "VECTOR_FLOAT_EXPRESSION_DISTANCESQR";
    case VectorFloatExpressionType_t::VECTOR_FLOAT_EXPRESSION_INPUT1_LENGTH: return "VECTOR_FLOAT_EXPRESSION_INPUT1_LENGTH";
    case VectorFloatExpressionType_t::VECTOR_FLOAT_EXPRESSION_INPUT1_LENGTHSQR: return "VECTOR_FLOAT_EXPRESSION_INPUT1_LENGTHSQR";
    case VectorFloatExpressionType_t::VECTOR_FLOAT_EXPRESSION_INPUT1_NOISE: return "VECTOR_FLOAT_EXPRESSION_INPUT1_NOISE";
    }
    return std::string_view{};
}

} // namespace dota::schema_enum::particles
