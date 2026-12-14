#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (animationsystem).
// Name(E) for schema enums of module 'animationsystem': include on demand, unused functions cost nothing.

#include "dota/generated/schema_enums_animationsystem.gen.hpp"
#include <string_view>

namespace dota::schema_enum::animationsystem {

constexpr std::string_view Name(AimMatrixBlendMode v) noexcept {
    switch (v) {
    case AimMatrixBlendMode::AimMatrixBlendMode_None: return "AimMatrixBlendMode_None";
    case AimMatrixBlendMode::AimMatrixBlendMode_Additive: return "AimMatrixBlendMode_Additive";
    case AimMatrixBlendMode::AimMatrixBlendMode_ModelSpaceAdditive: return "AimMatrixBlendMode_ModelSpaceAdditive";
    case AimMatrixBlendMode::AimMatrixBlendMode_BoneMask: return "AimMatrixBlendMode_BoneMask";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AnimNodeNetworkMode v) noexcept {
    switch (v) {
    case AnimNodeNetworkMode::ServerAuthoritative: return "ServerAuthoritative";
    case AnimNodeNetworkMode::ClientSimulate: return "ClientSimulate";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AnimParamButton_t v) noexcept {
    switch (v) {
    case AnimParamButton_t::ANIMPARAM_BUTTON_NONE: return "ANIMPARAM_BUTTON_NONE";
    case AnimParamButton_t::ANIMPARAM_BUTTON_DPAD_UP: return "ANIMPARAM_BUTTON_DPAD_UP";
    case AnimParamButton_t::ANIMPARAM_BUTTON_DPAD_RIGHT: return "ANIMPARAM_BUTTON_DPAD_RIGHT";
    case AnimParamButton_t::ANIMPARAM_BUTTON_DPAD_DOWN: return "ANIMPARAM_BUTTON_DPAD_DOWN";
    case AnimParamButton_t::ANIMPARAM_BUTTON_DPAD_LEFT: return "ANIMPARAM_BUTTON_DPAD_LEFT";
    case AnimParamButton_t::ANIMPARAM_BUTTON_A: return "ANIMPARAM_BUTTON_A";
    case AnimParamButton_t::ANIMPARAM_BUTTON_B: return "ANIMPARAM_BUTTON_B";
    case AnimParamButton_t::ANIMPARAM_BUTTON_X: return "ANIMPARAM_BUTTON_X";
    case AnimParamButton_t::ANIMPARAM_BUTTON_Y: return "ANIMPARAM_BUTTON_Y";
    case AnimParamButton_t::ANIMPARAM_BUTTON_LEFT_SHOULDER: return "ANIMPARAM_BUTTON_LEFT_SHOULDER";
    case AnimParamButton_t::ANIMPARAM_BUTTON_RIGHT_SHOULDER: return "ANIMPARAM_BUTTON_RIGHT_SHOULDER";
    case AnimParamButton_t::ANIMPARAM_BUTTON_LTRIGGER: return "ANIMPARAM_BUTTON_LTRIGGER";
    case AnimParamButton_t::ANIMPARAM_BUTTON_RTRIGGER: return "ANIMPARAM_BUTTON_RTRIGGER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AnimParamNetworkSetting v) noexcept {
    switch (v) {
    case AnimParamNetworkSetting::Auto: return "Auto";
    case AnimParamNetworkSetting::AlwaysNetwork: return "AlwaysNetwork";
    case AnimParamNetworkSetting::NeverNetwork: return "NeverNetwork";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AnimParamType_t v) noexcept {
    switch (v) {
    case AnimParamType_t::ANIMPARAM_UNKNOWN: return "ANIMPARAM_UNKNOWN";
    case AnimParamType_t::ANIMPARAM_BOOL: return "ANIMPARAM_BOOL";
    case AnimParamType_t::ANIMPARAM_ENUM: return "ANIMPARAM_ENUM";
    case AnimParamType_t::ANIMPARAM_INT: return "ANIMPARAM_INT";
    case AnimParamType_t::ANIMPARAM_FLOAT: return "ANIMPARAM_FLOAT";
    case AnimParamType_t::ANIMPARAM_VECTOR: return "ANIMPARAM_VECTOR";
    case AnimParamType_t::ANIMPARAM_QUATERNION: return "ANIMPARAM_QUATERNION";
    case AnimParamType_t::ANIMPARAM_GLOBALSYMBOL: return "ANIMPARAM_GLOBALSYMBOL";
    case AnimParamType_t::ANIMPARAM_COUNT: return "ANIMPARAM_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AnimParamVectorType_t v) noexcept {
    switch (v) {
    case AnimParamVectorType_t::ANIMPARAM_VECTOR_TYPE_NONE: return "ANIMPARAM_VECTOR_TYPE_NONE";
    case AnimParamVectorType_t::ANIMPARAM_VECTOR_TYPE_POSITION_WS: return "ANIMPARAM_VECTOR_TYPE_POSITION_WS";
    case AnimParamVectorType_t::ANIMPARAM_VECTOR_TYPE_POSITION_LS: return "ANIMPARAM_VECTOR_TYPE_POSITION_LS";
    case AnimParamVectorType_t::ANIMPARAM_VECTOR_TYPE_DIRECTION_WS: return "ANIMPARAM_VECTOR_TYPE_DIRECTION_WS";
    case AnimParamVectorType_t::ANIMPARAM_VECTOR_TYPE_DIRECTION_LS: return "ANIMPARAM_VECTOR_TYPE_DIRECTION_LS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AnimScriptType v) noexcept {
    switch (v) {
    case AnimScriptType::ANIMSCRIPT_TYPE_INVALID: return "ANIMSCRIPT_TYPE_INVALID";
    case AnimScriptType::ANIMSCRIPT_FUSE_GENERAL: return "ANIMSCRIPT_FUSE_GENERAL";
    case AnimScriptType::ANIMSCRIPT_FUSE_STATEMACHINE: return "ANIMSCRIPT_FUSE_STATEMACHINE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AnimValueSource v) noexcept {
    switch (v) {
    case AnimValueSource::MoveHeading: return "MoveHeading";
    case AnimValueSource::MoveSpeed: return "MoveSpeed";
    case AnimValueSource::ForwardSpeed: return "ForwardSpeed";
    case AnimValueSource::StrafeSpeed: return "StrafeSpeed";
    case AnimValueSource::FacingHeading: return "FacingHeading";
    case AnimValueSource::LookHeading: return "LookHeading";
    case AnimValueSource::LookHeadingNormalized: return "LookHeadingNormalized";
    case AnimValueSource::LookPitch: return "LookPitch";
    case AnimValueSource::LookDistance: return "LookDistance";
    case AnimValueSource::Parameter: return "Parameter";
    case AnimValueSource::WayPointHeading: return "WayPointHeading";
    case AnimValueSource::WayPointDistance: return "WayPointDistance";
    case AnimValueSource::BoundaryRadius: return "BoundaryRadius";
    case AnimValueSource::TargetMoveHeading: return "TargetMoveHeading";
    case AnimValueSource::TargetMoveSpeed: return "TargetMoveSpeed";
    case AnimValueSource::AccelerationHeading: return "AccelerationHeading";
    case AnimValueSource::AccelerationSpeed: return "AccelerationSpeed";
    case AnimValueSource::SlopeHeading: return "SlopeHeading";
    case AnimValueSource::SlopeAngle: return "SlopeAngle";
    case AnimValueSource::SlopePitch: return "SlopePitch";
    case AnimValueSource::SlopeYaw: return "SlopeYaw";
    case AnimValueSource::GoalDistance: return "GoalDistance";
    case AnimValueSource::AccelerationLeftRight: return "AccelerationLeftRight";
    case AnimValueSource::AccelerationFrontBack: return "AccelerationFrontBack";
    case AnimValueSource::RootMotionSpeed: return "RootMotionSpeed";
    case AnimValueSource::RootMotionTurnSpeed: return "RootMotionTurnSpeed";
    case AnimValueSource::MoveHeadingRelativeToLookHeading: return "MoveHeadingRelativeToLookHeading";
    case AnimValueSource::MaxMoveSpeed: return "MaxMoveSpeed";
    case AnimValueSource::FingerCurl_Thumb: return "FingerCurl_Thumb";
    case AnimValueSource::FingerCurl_Index: return "FingerCurl_Index";
    case AnimValueSource::FingerCurl_Middle: return "FingerCurl_Middle";
    case AnimValueSource::FingerCurl_Ring: return "FingerCurl_Ring";
    case AnimValueSource::FingerCurl_Pinky: return "FingerCurl_Pinky";
    case AnimValueSource::FingerSplay_Thumb_Index: return "FingerSplay_Thumb_Index";
    case AnimValueSource::FingerSplay_Index_Middle: return "FingerSplay_Index_Middle";
    case AnimValueSource::FingerSplay_Middle_Ring: return "FingerSplay_Middle_Ring";
    case AnimValueSource::FingerSplay_Ring_Pinky: return "FingerSplay_Ring_Pinky";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AnimVectorSource v) noexcept {
    switch (v) {
    case AnimVectorSource::MoveDirection: return "MoveDirection";
    case AnimVectorSource::FacingPosition: return "FacingPosition";
    case AnimVectorSource::LookDirection: return "LookDirection";
    case AnimVectorSource::VectorParameter: return "VectorParameter";
    case AnimVectorSource::WayPointDirection: return "WayPointDirection";
    case AnimVectorSource::Acceleration: return "Acceleration";
    case AnimVectorSource::SlopeNormal: return "SlopeNormal";
    case AnimVectorSource::SlopeNormal_WorldSpace: return "SlopeNormal_WorldSpace";
    case AnimVectorSource::LookTarget: return "LookTarget";
    case AnimVectorSource::LookTarget_WorldSpace: return "LookTarget_WorldSpace";
    case AnimVectorSource::WayPointPosition: return "WayPointPosition";
    case AnimVectorSource::GoalPosition: return "GoalPosition";
    case AnimVectorSource::RootMotionVelocity: return "RootMotionVelocity";
    case AnimVectorSource::ManualTarget_WorldSpace: return "ManualTarget_WorldSpace";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AnimationProcessingType_t v) noexcept {
    switch (v) {
    case AnimationProcessingType_t::ANIMATION_PROCESSING_SERVER_SIMULATION: return "ANIMATION_PROCESSING_SERVER_SIMULATION";
    case AnimationProcessingType_t::ANIMATION_PROCESSING_CLIENT_SIMULATION: return "ANIMATION_PROCESSING_CLIENT_SIMULATION";
    case AnimationProcessingType_t::ANIMATION_PROCESSING_CLIENT_PREDICTION: return "ANIMATION_PROCESSING_CLIENT_PREDICTION";
    case AnimationProcessingType_t::ANIMATION_PROCESSING_CLIENT_INTERPOLATION: return "ANIMATION_PROCESSING_CLIENT_INTERPOLATION";
    case AnimationProcessingType_t::ANIMATION_PROCESSING_CLIENT_RENDER: return "ANIMATION_PROCESSING_CLIENT_RENDER";
    case AnimationProcessingType_t::ANIMATION_PROCESSING_MAX: return "ANIMATION_PROCESSING_MAX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AnimationSnapshotType_t v) noexcept {
    switch (v) {
    case AnimationSnapshotType_t::ANIMATION_SNAPSHOT_SERVER_SIMULATION: return "ANIMATION_SNAPSHOT_SERVER_SIMULATION";
    case AnimationSnapshotType_t::ANIMATION_SNAPSHOT_CLIENT_SIMULATION: return "ANIMATION_SNAPSHOT_CLIENT_SIMULATION";
    case AnimationSnapshotType_t::ANIMATION_SNAPSHOT_CLIENT_PREDICTION: return "ANIMATION_SNAPSHOT_CLIENT_PREDICTION";
    case AnimationSnapshotType_t::ANIMATION_SNAPSHOT_CLIENT_INTERPOLATION: return "ANIMATION_SNAPSHOT_CLIENT_INTERPOLATION";
    case AnimationSnapshotType_t::ANIMATION_SNAPSHOT_CLIENT_RENDER: return "ANIMATION_SNAPSHOT_CLIENT_RENDER";
    case AnimationSnapshotType_t::ANIMATION_SNAPSHOT_FINAL_COMPOSITE: return "ANIMATION_SNAPSHOT_FINAL_COMPOSITE";
    case AnimationSnapshotType_t::ANIMATION_SNAPSHOT_MAX: return "ANIMATION_SNAPSHOT_MAX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AnimationType_t v) noexcept {
    switch (v) {
    case AnimationType_t::ANIMATION_TYPE_FIXED_RATE: return "ANIMATION_TYPE_FIXED_RATE";
    case AnimationType_t::ANIMATION_TYPE_FIT_LIFETIME: return "ANIMATION_TYPE_FIT_LIFETIME";
    case AnimationType_t::ANIMATION_TYPE_MANUAL_FRAMES: return "ANIMATION_TYPE_MANUAL_FRAMES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(BinaryNodeChildOption v) noexcept {
    switch (v) {
    case BinaryNodeChildOption::Child1: return "Child1";
    case BinaryNodeChildOption::Child2: return "Child2";
    }
    return std::string_view{};
}
constexpr std::string_view Name(BinaryNodeTiming v) noexcept {
    switch (v) {
    case BinaryNodeTiming::UseChild1: return "UseChild1";
    case BinaryNodeTiming::UseChild2: return "UseChild2";
    case BinaryNodeTiming::SyncChildren: return "SyncChildren";
    }
    return std::string_view{};
}
constexpr std::string_view Name(Blend2DMode v) noexcept {
    switch (v) {
    case Blend2DMode::Blend2DMode_General: return "Blend2DMode_General";
    case Blend2DMode::Blend2DMode_Directional: return "Blend2DMode_Directional";
    }
    return std::string_view{};
}
constexpr std::string_view Name(BlendKeyType v) noexcept {
    switch (v) {
    case BlendKeyType::BlendKey_UserValue: return "BlendKey_UserValue";
    case BlendKeyType::BlendKey_Velocity: return "BlendKey_Velocity";
    case BlendKeyType::BlendKey_Distance: return "BlendKey_Distance";
    case BlendKeyType::BlendKey_RemainingDistance: return "BlendKey_RemainingDistance";
    }
    return std::string_view{};
}
constexpr std::string_view Name(BoneMaskBlendSpace v) noexcept {
    switch (v) {
    case BoneMaskBlendSpace::BlendSpace_Parent: return "BlendSpace_Parent";
    case BoneMaskBlendSpace::BlendSpace_Model: return "BlendSpace_Model";
    case BoneMaskBlendSpace::BlendSpace_Model_RotationOnly: return "BlendSpace_Model_RotationOnly";
    case BoneMaskBlendSpace::BlendSpace_Model_TranslationOnly: return "BlendSpace_Model_TranslationOnly";
    }
    return std::string_view{};
}
constexpr std::string_view Name(BoneTransformSpace_t v) noexcept {
    switch (v) {
    case BoneTransformSpace_t::BoneTransformSpace_Invalid: return "BoneTransformSpace_Invalid";
    case BoneTransformSpace_t::BoneTransformSpace_Parent: return "BoneTransformSpace_Parent";
    case BoneTransformSpace_t::BoneTransformSpace_Model: return "BoneTransformSpace_Model";
    case BoneTransformSpace_t::BoneTransformSpace_World: return "BoneTransformSpace_World";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CAnimationGraphVisualizerPrimitiveType v) noexcept {
    switch (v) {
    case CAnimationGraphVisualizerPrimitiveType::ANIMATIONGRAPHVISUALIZERPRIMITIVETYPE_Text: return "ANIMATIONGRAPHVISUALIZERPRIMITIVETYPE_Text";
    case CAnimationGraphVisualizerPrimitiveType::ANIMATIONGRAPHVISUALIZERPRIMITIVETYPE_Sphere: return "ANIMATIONGRAPHVISUALIZERPRIMITIVETYPE_Sphere";
    case CAnimationGraphVisualizerPrimitiveType::ANIMATIONGRAPHVISUALIZERPRIMITIVETYPE_Line: return "ANIMATIONGRAPHVISUALIZERPRIMITIVETYPE_Line";
    case CAnimationGraphVisualizerPrimitiveType::ANIMATIONGRAPHVISUALIZERPRIMITIVETYPE_Pie: return "ANIMATIONGRAPHVISUALIZERPRIMITIVETYPE_Pie";
    case CAnimationGraphVisualizerPrimitiveType::ANIMATIONGRAPHVISUALIZERPRIMITIVETYPE_Axis: return "ANIMATIONGRAPHVISUALIZERPRIMITIVETYPE_Axis";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmClothEvent_Type_t v) noexcept {
    switch (v) {
    case CNmClothEvent_Type_t::Stiffen: return "Stiffen";
    case CNmClothEvent_Type_t::Effect: return "Effect";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmCurrentSyncEventNode_InfoType_t v) noexcept {
    switch (v) {
    case CNmCurrentSyncEventNode_InfoType_t::IndexAndPercentage: return "IndexAndPercentage";
    case CNmCurrentSyncEventNode_InfoType_t::IndexOnly: return "IndexOnly";
    case CNmCurrentSyncEventNode_InfoType_t::PercentageOnly: return "PercentageOnly";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmEventRelevance_t v) noexcept {
    switch (v) {
    case CNmEventRelevance_t::ClientOnly: return "ClientOnly";
    case CNmEventRelevance_t::ServerOnly: return "ServerOnly";
    case CNmEventRelevance_t::ClientAndServer: return "ClientAndServer";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmEventTargetEntity_t v) noexcept {
    switch (v) {
    case CNmEventTargetEntity_t::Self: return "Self";
    case CNmEventTargetEntity_t::Weapon: return "Weapon";
    case CNmEventTargetEntity_t::HeldItem: return "HeldItem";
    case CNmEventTargetEntity_t::Custom: return "Custom";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmFloatAngleMathNode_Operation_t v) noexcept {
    switch (v) {
    case CNmFloatAngleMathNode_Operation_t::ClampTo180: return "ClampTo180";
    case CNmFloatAngleMathNode_Operation_t::ClampTo360: return "ClampTo360";
    case CNmFloatAngleMathNode_Operation_t::FlipHemisphere: return "FlipHemisphere";
    case CNmFloatAngleMathNode_Operation_t::FlipHemisphereNegate: return "FlipHemisphereNegate";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmFloatComparisonNode_Comparison_t v) noexcept {
    switch (v) {
    case CNmFloatComparisonNode_Comparison_t::GreaterThanEqual: return "GreaterThanEqual";
    case CNmFloatComparisonNode_Comparison_t::LessThanEqual: return "LessThanEqual";
    case CNmFloatComparisonNode_Comparison_t::NearEqual: return "NearEqual";
    case CNmFloatComparisonNode_Comparison_t::GreaterThan: return "GreaterThan";
    case CNmFloatComparisonNode_Comparison_t::LessThan: return "LessThan";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmFloatMathNode_Operator_t v) noexcept {
    switch (v) {
    case CNmFloatMathNode_Operator_t::Add: return "Add";
    case CNmFloatMathNode_Operator_t::Sub: return "Sub";
    case CNmFloatMathNode_Operator_t::Mul: return "Mul";
    case CNmFloatMathNode_Operator_t::Div: return "Div";
    case CNmFloatMathNode_Operator_t::Mod: return "Mod";
    case CNmFloatMathNode_Operator_t::Abs: return "Abs";
    case CNmFloatMathNode_Operator_t::Negate: return "Negate";
    case CNmFloatMathNode_Operator_t::Floor: return "Floor";
    case CNmFloatMathNode_Operator_t::Ceiling: return "Ceiling";
    case CNmFloatMathNode_Operator_t::IntegerPart: return "IntegerPart";
    case CNmFloatMathNode_Operator_t::FractionalPart: return "FractionalPart";
    case CNmFloatMathNode_Operator_t::InverseFractionalPart: return "InverseFractionalPart";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmIDComparisonNode_Comparison_t v) noexcept {
    switch (v) {
    case CNmIDComparisonNode_Comparison_t::Matches: return "Matches";
    case CNmIDComparisonNode_Comparison_t::DoesntMatch: return "DoesntMatch";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmOrientationWarpNode_AlignmentMode_t v) noexcept {
    switch (v) {
    case CNmOrientationWarpNode_AlignmentMode_t::MovementDirection: return "MovementDirection";
    case CNmOrientationWarpNode_AlignmentMode_t::AnimationEndFacing: return "AnimationEndFacing";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmParticleEvent_Type_t v) noexcept {
    switch (v) {
    case CNmParticleEvent_Type_t::Create: return "Create";
    case CNmParticleEvent_Type_t::Create_CFG: return "Create_CFG";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmRootMotionData_SamplingMode_t v) noexcept {
    switch (v) {
    case CNmRootMotionData_SamplingMode_t::Delta: return "Delta";
    case CNmRootMotionData_SamplingMode_t::WorldSpace: return "WorldSpace";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmRootMotionOverrideNode_OverrideFlags_t v) noexcept {
    switch (v) {
    case CNmRootMotionOverrideNode_OverrideFlags_t::AllowMoveX: return "AllowMoveX";
    case CNmRootMotionOverrideNode_OverrideFlags_t::AllowMoveY: return "AllowMoveY";
    case CNmRootMotionOverrideNode_OverrideFlags_t::AllowMoveZ: return "AllowMoveZ";
    case CNmRootMotionOverrideNode_OverrideFlags_t::AllowFacingPitch: return "AllowFacingPitch";
    case CNmRootMotionOverrideNode_OverrideFlags_t::ListenForEvents: return "ListenForEvents";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmSoundEventBase_Position_t v) noexcept {
    switch (v) {
    case CNmSoundEventBase_Position_t::None: return "None";
    case CNmSoundEventBase_Position_t::World: return "World";
    case CNmSoundEventBase_Position_t::EntityPos: return "EntityPos";
    case CNmSoundEventBase_Position_t::EntityEyePos: return "EntityEyePos";
    case CNmSoundEventBase_Position_t::EntityAttachment: return "EntityAttachment";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmStateNode_TimedEvent_t_Comparison_t v) noexcept {
    switch (v) {
    case CNmStateNode_TimedEvent_t_Comparison_t::LessThanEqual: return "LessThanEqual";
    case CNmStateNode_TimedEvent_t_Comparison_t::GreaterThanEqual: return "GreaterThanEqual";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmSyncEventIndexConditionNode_TriggerMode_t v) noexcept {
    switch (v) {
    case CNmSyncEventIndexConditionNode_TriggerMode_t::ExactlyAtEventIndex: return "ExactlyAtEventIndex";
    case CNmSyncEventIndexConditionNode_TriggerMode_t::GreaterThanEqualToEventIndex: return "GreaterThanEqualToEventIndex";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmTargetInfoNode_Info_t v) noexcept {
    switch (v) {
    case CNmTargetInfoNode_Info_t::AngleHorizontal: return "AngleHorizontal";
    case CNmTargetInfoNode_Info_t::AngleVertical: return "AngleVertical";
    case CNmTargetInfoNode_Info_t::Distance: return "Distance";
    case CNmTargetInfoNode_Info_t::DistanceHorizontalOnly: return "DistanceHorizontalOnly";
    case CNmTargetInfoNode_Info_t::DistanceVerticalOnly: return "DistanceVerticalOnly";
    case CNmTargetInfoNode_Info_t::DeltaOrientationX: return "DeltaOrientationX";
    case CNmTargetInfoNode_Info_t::DeltaOrientationY: return "DeltaOrientationY";
    case CNmTargetInfoNode_Info_t::DeltaOrientationZ: return "DeltaOrientationZ";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmTargetWarpNode_TargetUpdateRule_t v) noexcept {
    switch (v) {
    case CNmTargetWarpNode_TargetUpdateRule_t::None: return "None";
    case CNmTargetWarpNode_TargetUpdateRule_t::Recalculate: return "Recalculate";
    case CNmTargetWarpNode_TargetUpdateRule_t::Offset: return "Offset";
    case CNmTargetWarpNode_TargetUpdateRule_t::RecalculateOrOffset: return "RecalculateOrOffset";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmTimeConditionNode_ComparisonType_t v) noexcept {
    switch (v) {
    case CNmTimeConditionNode_ComparisonType_t::PercentageThroughState: return "PercentageThroughState";
    case CNmTimeConditionNode_ComparisonType_t::PercentageThroughSyncEvent: return "PercentageThroughSyncEvent";
    case CNmTimeConditionNode_ComparisonType_t::ElapsedTime: return "ElapsedTime";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmTimeConditionNode_Operator_t v) noexcept {
    switch (v) {
    case CNmTimeConditionNode_Operator_t::LessThan: return "LessThan";
    case CNmTimeConditionNode_Operator_t::LessThanEqual: return "LessThanEqual";
    case CNmTimeConditionNode_Operator_t::GreaterThan: return "GreaterThan";
    case CNmTimeConditionNode_Operator_t::GreaterThanEqual: return "GreaterThanEqual";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmTransitionNode_TransitionOptions_t v) noexcept {
    switch (v) {
    case CNmTransitionNode_TransitionOptions_t::None: return "None";
    case CNmTransitionNode_TransitionOptions_t::ClampDuration: return "ClampDuration";
    case CNmTransitionNode_TransitionOptions_t::Synchronized: return "Synchronized";
    case CNmTransitionNode_TransitionOptions_t::MatchSourceTime: return "MatchSourceTime";
    case CNmTransitionNode_TransitionOptions_t::MatchSyncEventIndex: return "MatchSyncEventIndex";
    case CNmTransitionNode_TransitionOptions_t::MatchSyncEventID: return "MatchSyncEventID";
    case CNmTransitionNode_TransitionOptions_t::MatchSyncEventPercentage: return "MatchSyncEventPercentage";
    case CNmTransitionNode_TransitionOptions_t::PreferClosestSyncEventID: return "PreferClosestSyncEventID";
    case CNmTransitionNode_TransitionOptions_t::MatchTimeInSeconds: return "MatchTimeInSeconds";
    case CNmTransitionNode_TransitionOptions_t::OffsetTimeInSeconds: return "OffsetTimeInSeconds";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CNmVectorInfoNode_Info_t v) noexcept {
    switch (v) {
    case CNmVectorInfoNode_Info_t::X: return "X";
    case CNmVectorInfoNode_Info_t::Y: return "Y";
    case CNmVectorInfoNode_Info_t::Z: return "Z";
    case CNmVectorInfoNode_Info_t::Length: return "Length";
    case CNmVectorInfoNode_Info_t::AngleHorizontal: return "AngleHorizontal";
    case CNmVectorInfoNode_Info_t::AngleVertical: return "AngleVertical";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ChoiceBlendMethod v) noexcept {
    switch (v) {
    case ChoiceBlendMethod::SingleBlendTime: return "SingleBlendTime";
    case ChoiceBlendMethod::PerChoiceBlendTimes: return "PerChoiceBlendTimes";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ChoiceChangeMethod v) noexcept {
    switch (v) {
    case ChoiceChangeMethod::OnReset: return "OnReset";
    case ChoiceChangeMethod::OnCycleEnd: return "OnCycleEnd";
    case ChoiceChangeMethod::OnResetOrCycleEnd: return "OnResetOrCycleEnd";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ChoiceMethod v) noexcept {
    switch (v) {
    case ChoiceMethod::WeightedRandom: return "WeightedRandom";
    case ChoiceMethod::WeightedRandomNoRepeat: return "WeightedRandomNoRepeat";
    case ChoiceMethod::Iterate: return "Iterate";
    case ChoiceMethod::IterateRandom: return "IterateRandom";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DampingSpeedFunction v) noexcept {
    switch (v) {
    case DampingSpeedFunction::NoDamping: return "NoDamping";
    case DampingSpeedFunction::Constant: return "Constant";
    case DampingSpeedFunction::Spring: return "Spring";
    case DampingSpeedFunction::AsymmetricSpring: return "AsymmetricSpring";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDemoBoneSelectionMode v) noexcept {
    switch (v) {
    case EDemoBoneSelectionMode::CaptureAllBones: return "CaptureAllBones";
    case EDemoBoneSelectionMode::CaptureSelectedBones: return "CaptureSelectedBones";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EIKEndEffectorRotationFixUpMode v) noexcept {
    switch (v) {
    case EIKEndEffectorRotationFixUpMode::None: return "None";
    case EIKEndEffectorRotationFixUpMode::MatchTargetOrientation: return "MatchTargetOrientation";
    case EIKEndEffectorRotationFixUpMode::LookAtTargetForward: return "LookAtTargetForward";
    case EIKEndEffectorRotationFixUpMode::MaintainParentOrientation: return "MaintainParentOrientation";
    case EIKEndEffectorRotationFixUpMode::Count: return "Count";
    }
    return std::string_view{};
}
constexpr std::string_view Name(FacingMode v) noexcept {
    switch (v) {
    case FacingMode::FacingMode_Invalid: return "FacingMode_Invalid";
    case FacingMode::FacingMode_Manual: return "FacingMode_Manual";
    case FacingMode::FacingMode_Path: return "FacingMode_Path";
    case FacingMode::FacingMode_LookTarget: return "FacingMode_LookTarget";
    case FacingMode::FacingMode_ManualPosition: return "FacingMode_ManualPosition";
    }
    return std::string_view{};
}
constexpr std::string_view Name(FieldNetworkOption v) noexcept {
    switch (v) {
    case FieldNetworkOption::Auto: return "Auto";
    case FieldNetworkOption::ForceEnable: return "ForceEnable";
    case FieldNetworkOption::ForceDisable: return "ForceDisable";
    }
    return std::string_view{};
}
constexpr std::string_view Name(FlexOpCode_t v) noexcept {
    switch (v) {
    case FlexOpCode_t::FLEX_OP_CONST: return "FLEX_OP_CONST";
    case FlexOpCode_t::FLEX_OP_FETCH1: return "FLEX_OP_FETCH1";
    case FlexOpCode_t::FLEX_OP_FETCH2: return "FLEX_OP_FETCH2";
    case FlexOpCode_t::FLEX_OP_ADD: return "FLEX_OP_ADD";
    case FlexOpCode_t::FLEX_OP_SUB: return "FLEX_OP_SUB";
    case FlexOpCode_t::FLEX_OP_MUL: return "FLEX_OP_MUL";
    case FlexOpCode_t::FLEX_OP_DIV: return "FLEX_OP_DIV";
    case FlexOpCode_t::FLEX_OP_NEG: return "FLEX_OP_NEG";
    case FlexOpCode_t::FLEX_OP_EXP: return "FLEX_OP_EXP";
    case FlexOpCode_t::FLEX_OP_OPEN: return "FLEX_OP_OPEN";
    case FlexOpCode_t::FLEX_OP_CLOSE: return "FLEX_OP_CLOSE";
    case FlexOpCode_t::FLEX_OP_COMMA: return "FLEX_OP_COMMA";
    case FlexOpCode_t::FLEX_OP_MAX: return "FLEX_OP_MAX";
    case FlexOpCode_t::FLEX_OP_MIN: return "FLEX_OP_MIN";
    case FlexOpCode_t::FLEX_OP_2WAY_0: return "FLEX_OP_2WAY_0";
    case FlexOpCode_t::FLEX_OP_2WAY_1: return "FLEX_OP_2WAY_1";
    case FlexOpCode_t::FLEX_OP_NWAY: return "FLEX_OP_NWAY";
    case FlexOpCode_t::FLEX_OP_COMBO: return "FLEX_OP_COMBO";
    case FlexOpCode_t::FLEX_OP_DOMINATE: return "FLEX_OP_DOMINATE";
    case FlexOpCode_t::FLEX_OP_DME_LOWER_EYELID: return "FLEX_OP_DME_LOWER_EYELID";
    case FlexOpCode_t::FLEX_OP_DME_UPPER_EYELID: return "FLEX_OP_DME_UPPER_EYELID";
    case FlexOpCode_t::FLEX_OP_SQRT: return "FLEX_OP_SQRT";
    case FlexOpCode_t::FLEX_OP_REMAPVALCLAMPED: return "FLEX_OP_REMAPVALCLAMPED";
    case FlexOpCode_t::FLEX_OP_SIN: return "FLEX_OP_SIN";
    case FlexOpCode_t::FLEX_OP_COS: return "FLEX_OP_COS";
    case FlexOpCode_t::FLEX_OP_ABS: return "FLEX_OP_ABS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(FootFallTagFoot_t v) noexcept {
    switch (v) {
    case FootFallTagFoot_t::FOOT1: return "FOOT1";
    case FootFallTagFoot_t::FOOT2: return "FOOT2";
    case FootFallTagFoot_t::FOOT3: return "FOOT3";
    case FootFallTagFoot_t::FOOT4: return "FOOT4";
    case FootFallTagFoot_t::FOOT5: return "FOOT5";
    case FootFallTagFoot_t::FOOT6: return "FOOT6";
    case FootFallTagFoot_t::FOOT7: return "FOOT7";
    case FootFallTagFoot_t::FOOT8: return "FOOT8";
    }
    return std::string_view{};
}
constexpr std::string_view Name(FootLockSubVisualization v) noexcept {
    switch (v) {
    case FootLockSubVisualization::FOOTLOCKSUBVISUALIZATION_ReachabilityAnalysis: return "FOOTLOCKSUBVISUALIZATION_ReachabilityAnalysis";
    case FootLockSubVisualization::FOOTLOCKSUBVISUALIZATION_IKSolve: return "FOOTLOCKSUBVISUALIZATION_IKSolve";
    }
    return std::string_view{};
}
constexpr std::string_view Name(FootPinningTimingSource v) noexcept {
    switch (v) {
    case FootPinningTimingSource::FootMotion: return "FootMotion";
    case FootPinningTimingSource::Tag: return "Tag";
    case FootPinningTimingSource::Parameter: return "Parameter";
    }
    return std::string_view{};
}
constexpr std::string_view Name(FootstepJumpPhase_t v) noexcept {
    switch (v) {
    case FootstepJumpPhase_t::Unknown: return "Unknown";
    case FootstepJumpPhase_t::NotJumping: return "NotJumping";
    case FootstepJumpPhase_t::Jumping: return "Jumping";
    case FootstepJumpPhase_t::Landing: return "Landing";
    }
    return std::string_view{};
}
constexpr std::string_view Name(FootstepLandedFootSoundType_t v) noexcept {
    switch (v) {
    case FootstepLandedFootSoundType_t::FOOTSOUND_Left: return "FOOTSOUND_Left";
    case FootstepLandedFootSoundType_t::FOOTSOUND_Right: return "FOOTSOUND_Right";
    case FootstepLandedFootSoundType_t::FOOTSOUND_UseOverrideSound: return "FOOTSOUND_UseOverrideSound";
    }
    return std::string_view{};
}
constexpr std::string_view Name(GPUParticleCollisionMode_t v) noexcept {
    switch (v) {
    case GPUParticleCollisionMode_t::PARTICLE_GPU_COLLISION_MODE_RT: return "PARTICLE_GPU_COLLISION_MODE_RT";
    case GPUParticleCollisionMode_t::PARTICLE_GPU_COLLISION_MODE_DEPTH: return "PARTICLE_GPU_COLLISION_MODE_DEPTH";
    case GPUParticleCollisionMode_t::PARTICLE_GPU_COLLISION_MODE_HYBRID: return "PARTICLE_GPU_COLLISION_MODE_HYBRID";
    }
    return std::string_view{};
}
constexpr std::string_view Name(HandshakeTagState_t v) noexcept {
    switch (v) {
    case HandshakeTagState_t::eInactive: return "eInactive";
    case HandshakeTagState_t::eActive: return "eActive";
    case HandshakeTagState_t::eMomentarilyInactive: return "eMomentarilyInactive";
    }
    return std::string_view{};
}
constexpr std::string_view Name(HandshakeTagType_t v) noexcept {
    switch (v) {
    case HandshakeTagType_t::eInvalid: return "eInvalid";
    case HandshakeTagType_t::eTask: return "eTask";
    case HandshakeTagType_t::eMovement: return "eMovement";
    case HandshakeTagType_t::eCount: return "eCount";
    }
    return std::string_view{};
}
constexpr std::string_view Name(IKChannelMode v) noexcept {
    switch (v) {
    case IKChannelMode::TwoBone: return "TwoBone";
    case IKChannelMode::TwoBone_Translate: return "TwoBone_Translate";
    case IKChannelMode::OneBone: return "OneBone";
    case IKChannelMode::OneBone_Translate: return "OneBone_Translate";
    }
    return std::string_view{};
}
constexpr std::string_view Name(IKSolverType v) noexcept {
    switch (v) {
    case IKSolverType::IKSOLVER_Perlin: return "IKSOLVER_Perlin";
    case IKSolverType::IKSOLVER_TwoBone: return "IKSOLVER_TwoBone";
    case IKSolverType::IKSOLVER_Fabrik: return "IKSOLVER_Fabrik";
    case IKSolverType::IKSOLVER_DogLeg3Bone: return "IKSOLVER_DogLeg3Bone";
    case IKSolverType::IKSOLVER_CCD: return "IKSOLVER_CCD";
    case IKSolverType::IKSOLVER_COUNT: return "IKSOLVER_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(IKTargetCoordinateSystem v) noexcept {
    switch (v) {
    case IKTargetCoordinateSystem::IKTARGETCOORDINATESYSTEM_WorldSpace: return "IKTARGETCOORDINATESYSTEM_WorldSpace";
    case IKTargetCoordinateSystem::IKTARGETCOORDINATESYSTEM_ModelSpace: return "IKTARGETCOORDINATESYSTEM_ModelSpace";
    case IKTargetCoordinateSystem::IKTARGETCOORDINATESYSTEM_COUNT: return "IKTARGETCOORDINATESYSTEM_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(IKTargetSource v) noexcept {
    switch (v) {
    case IKTargetSource::IKTARGETSOURCE_Bone: return "IKTARGETSOURCE_Bone";
    case IKTargetSource::IKTARGETSOURCE_AnimgraphParameter: return "IKTARGETSOURCE_AnimgraphParameter";
    case IKTargetSource::IKTARGETSOURCE_COUNT: return "IKTARGETSOURCE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(IkEndEffectorType v) noexcept {
    switch (v) {
    case IkEndEffectorType::IkEndEffector_Attachment: return "IkEndEffector_Attachment";
    case IkEndEffectorType::IkEndEffector_Bone: return "IkEndEffector_Bone";
    }
    return std::string_view{};
}
constexpr std::string_view Name(IkTargetType v) noexcept {
    switch (v) {
    case IkTargetType::IkTarget_Attachment: return "IkTarget_Attachment";
    case IkTargetType::IkTarget_Bone: return "IkTarget_Bone";
    case IkTargetType::IkTarget_Parameter_ModelSpace: return "IkTarget_Parameter_ModelSpace";
    case IkTargetType::IkTarget_Parameter_WorldSpace: return "IkTarget_Parameter_WorldSpace";
    }
    return std::string_view{};
}
constexpr std::string_view Name(JiggleBoneSimSpace v) noexcept {
    switch (v) {
    case JiggleBoneSimSpace::SimSpace_Local: return "SimSpace_Local";
    case JiggleBoneSimSpace::SimSpace_Model: return "SimSpace_Model";
    case JiggleBoneSimSpace::SimSpace_World: return "SimSpace_World";
    }
    return std::string_view{};
}
constexpr std::string_view Name(JumpCorrectionMethod v) noexcept {
    switch (v) {
    case JumpCorrectionMethod::ScaleMotion: return "ScaleMotion";
    case JumpCorrectionMethod::AddCorrectionDelta: return "AddCorrectionDelta";
    }
    return std::string_view{};
}
constexpr std::string_view Name(LinearRootMotionBlendMode_t v) noexcept {
    switch (v) {
    case LinearRootMotionBlendMode_t::LERP: return "LERP";
    case LinearRootMotionBlendMode_t::NLERP: return "NLERP";
    case LinearRootMotionBlendMode_t::SLERP: return "SLERP";
    }
    return std::string_view{};
}
constexpr std::string_view Name(MatterialAttributeTagType_t v) noexcept {
    switch (v) {
    case MatterialAttributeTagType_t::MATERIAL_ATTRIBUTE_TAG_VALUE: return "MATERIAL_ATTRIBUTE_TAG_VALUE";
    case MatterialAttributeTagType_t::MATERIAL_ATTRIBUTE_TAG_COLOR: return "MATERIAL_ATTRIBUTE_TAG_COLOR";
    }
    return std::string_view{};
}
constexpr std::string_view Name(MeshDrawPrimitiveFlags_t v) noexcept {
    switch (v) {
    case MeshDrawPrimitiveFlags_t::MESH_DRAW_FLAGS_NONE: return "MESH_DRAW_FLAGS_NONE";
    case MeshDrawPrimitiveFlags_t::MESH_DRAW_FLAGS_USE_SHADOW_FAST_PATH: return "MESH_DRAW_FLAGS_USE_SHADOW_FAST_PATH";
    case MeshDrawPrimitiveFlags_t::MESH_DRAW_FLAGS_USE_COMPRESSED_NORMAL_TANGENT: return "MESH_DRAW_FLAGS_USE_COMPRESSED_NORMAL_TANGENT";
    case MeshDrawPrimitiveFlags_t::MESH_DRAW_INPUT_LAYOUT_IS_NOT_MATCHED_TO_MATERIAL: return "MESH_DRAW_INPUT_LAYOUT_IS_NOT_MATCHED_TO_MATERIAL";
    case MeshDrawPrimitiveFlags_t::MESH_DRAW_FLAGS_USE_COMPRESSED_PER_VERTEX_LIGHTING: return "MESH_DRAW_FLAGS_USE_COMPRESSED_PER_VERTEX_LIGHTING";
    case MeshDrawPrimitiveFlags_t::MESH_DRAW_FLAGS_USE_UNCOMPRESSED_PER_VERTEX_LIGHTING: return "MESH_DRAW_FLAGS_USE_UNCOMPRESSED_PER_VERTEX_LIGHTING";
    case MeshDrawPrimitiveFlags_t::MESH_DRAW_FLAGS_CAN_BATCH_WITH_DYNAMIC_SHADER_CONSTANTS: return "MESH_DRAW_FLAGS_CAN_BATCH_WITH_DYNAMIC_SHADER_CONSTANTS";
    case MeshDrawPrimitiveFlags_t::MESH_DRAW_FLAGS_DRAW_LAST: return "MESH_DRAW_FLAGS_DRAW_LAST";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ModelBoneFlexComponent_t v) noexcept {
    switch (v) {
    case ModelBoneFlexComponent_t::MODEL_BONE_FLEX_INVALID: return "MODEL_BONE_FLEX_INVALID";
    case ModelBoneFlexComponent_t::MODEL_BONE_FLEX_TX: return "MODEL_BONE_FLEX_TX";
    case ModelBoneFlexComponent_t::MODEL_BONE_FLEX_TY: return "MODEL_BONE_FLEX_TY";
    case ModelBoneFlexComponent_t::MODEL_BONE_FLEX_TZ: return "MODEL_BONE_FLEX_TZ";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ModelConfigAttachmentType_t v) noexcept {
    switch (v) {
    case ModelConfigAttachmentType_t::MODEL_CONFIG_ATTACHMENT_INVALID: return "MODEL_CONFIG_ATTACHMENT_INVALID";
    case ModelConfigAttachmentType_t::MODEL_CONFIG_ATTACHMENT_BONE_OR_ATTACHMENT: return "MODEL_CONFIG_ATTACHMENT_BONE_OR_ATTACHMENT";
    case ModelConfigAttachmentType_t::MODEL_CONFIG_ATTACHMENT_ROOT_RELATIVE: return "MODEL_CONFIG_ATTACHMENT_ROOT_RELATIVE";
    case ModelConfigAttachmentType_t::MODEL_CONFIG_ATTACHMENT_BONEMERGE: return "MODEL_CONFIG_ATTACHMENT_BONEMERGE";
    case ModelConfigAttachmentType_t::MODEL_CONFIG_ATTACHMENT_COUNT: return "MODEL_CONFIG_ATTACHMENT_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ModelMeshBufferUsage_t v) noexcept {
    switch (v) {
    case ModelMeshBufferUsage_t::MESH_BUFFER_USAGE_NONE: return "MESH_BUFFER_USAGE_NONE";
    case ModelMeshBufferUsage_t::MESH_BUFFER_USAGE_VB: return "MESH_BUFFER_USAGE_VB";
    case ModelMeshBufferUsage_t::MESH_BUFFER_USAGE_IB: return "MESH_BUFFER_USAGE_IB";
    case ModelMeshBufferUsage_t::MESH_BUFFER_USAGE_ADJACENCY: return "MESH_BUFFER_USAGE_ADJACENCY";
    case ModelMeshBufferUsage_t::MESH_BUFFER_USAGE_MESHLET_TRIS: return "MESH_BUFFER_USAGE_MESHLET_TRIS";
    case ModelMeshBufferUsage_t::MESH_BUFFER_USAGE_RT_PROXY: return "MESH_BUFFER_USAGE_RT_PROXY";
    case ModelMeshBufferUsage_t::MESH_BUFFER_USAGE_VERTEX_ALBEDO: return "MESH_BUFFER_USAGE_VERTEX_ALBEDO";
    case ModelMeshBufferUsage_t::MESH_BUFFER_USAGE_VERTEX_EMISSIVE: return "MESH_BUFFER_USAGE_VERTEX_EMISSIVE";
    case ModelMeshBufferUsage_t::MESH_BUFFER_USAGE_MESHLETS: return "MESH_BUFFER_USAGE_MESHLETS";
    case ModelMeshBufferUsage_t::MESH_BUFFER_USAGE_ALIAS_TABLE: return "MESH_BUFFER_USAGE_ALIAS_TABLE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ModelSkeletonData_t_BoneFlags_t v) noexcept {
    switch (v) {
    case ModelSkeletonData_t_BoneFlags_t::FLAG_NO_BONE_FLAGS: return "FLAG_NO_BONE_FLAGS";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_BONEFLEXDRIVER: return "FLAG_BONEFLEXDRIVER";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_CLOTH: return "FLAG_CLOTH";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_PHYSICS: return "FLAG_PHYSICS";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_ATTACHMENT: return "FLAG_ATTACHMENT";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_ANIMATION: return "FLAG_ANIMATION";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_MESH: return "FLAG_MESH";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_HITBOX: return "FLAG_HITBOX";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_BONE_USED_BY_VERTEX_LOD0: return "FLAG_BONE_USED_BY_VERTEX_LOD0";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_BONE_USED_BY_VERTEX_LOD1: return "FLAG_BONE_USED_BY_VERTEX_LOD1";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_BONE_USED_BY_VERTEX_LOD2: return "FLAG_BONE_USED_BY_VERTEX_LOD2";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_BONE_USED_BY_VERTEX_LOD3: return "FLAG_BONE_USED_BY_VERTEX_LOD3";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_BONE_USED_BY_VERTEX_LOD4: return "FLAG_BONE_USED_BY_VERTEX_LOD4";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_BONE_USED_BY_VERTEX_LOD5: return "FLAG_BONE_USED_BY_VERTEX_LOD5";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_BONE_USED_BY_VERTEX_LOD6: return "FLAG_BONE_USED_BY_VERTEX_LOD6";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_BONE_USED_BY_VERTEX_LOD7: return "FLAG_BONE_USED_BY_VERTEX_LOD7";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_BONE_MERGE_READ: return "FLAG_BONE_MERGE_READ";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_BONE_MERGE_WRITE: return "FLAG_BONE_MERGE_WRITE";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_ALL_BONE_FLAGS: return "FLAG_ALL_BONE_FLAGS";
    case ModelSkeletonData_t_BoneFlags_t::BLEND_PREALIGNED: return "BLEND_PREALIGNED";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_RIGIDLENGTH: return "FLAG_RIGIDLENGTH";
    case ModelSkeletonData_t_BoneFlags_t::FLAG_PROCEDURAL: return "FLAG_PROCEDURAL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(MoodType_t v) noexcept {
    switch (v) {
    case MoodType_t::eMoodType_Head: return "eMoodType_Head";
    case MoodType_t::eMoodType_Body: return "eMoodType_Body";
    }
    return std::string_view{};
}
constexpr std::string_view Name(MorphBundleType_t v) noexcept {
    switch (v) {
    case MorphBundleType_t::MORPH_BUNDLE_TYPE_NONE: return "MORPH_BUNDLE_TYPE_NONE";
    case MorphBundleType_t::MORPH_BUNDLE_TYPE_POSITION_SPEED: return "MORPH_BUNDLE_TYPE_POSITION_SPEED";
    case MorphBundleType_t::MORPH_BUNDLE_TYPE_NORMAL_WRINKLE: return "MORPH_BUNDLE_TYPE_NORMAL_WRINKLE";
    case MorphBundleType_t::MORPH_BUNDLE_TYPE_COUNT: return "MORPH_BUNDLE_TYPE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(MorphFlexControllerRemapType_t v) noexcept {
    switch (v) {
    case MorphFlexControllerRemapType_t::MORPH_FLEXCONTROLLER_REMAP_PASSTHRU: return "MORPH_FLEXCONTROLLER_REMAP_PASSTHRU";
    case MorphFlexControllerRemapType_t::MORPH_FLEXCONTROLLER_REMAP_2WAY: return "MORPH_FLEXCONTROLLER_REMAP_2WAY";
    case MorphFlexControllerRemapType_t::MORPH_FLEXCONTROLLER_REMAP_NWAY: return "MORPH_FLEXCONTROLLER_REMAP_NWAY";
    case MorphFlexControllerRemapType_t::MORPH_FLEXCONTROLLER_REMAP_EYELID: return "MORPH_FLEXCONTROLLER_REMAP_EYELID";
    }
    return std::string_view{};
}
constexpr std::string_view Name(MovementCapability_t v) noexcept {
    switch (v) {
    case MovementCapability_t::eStrafe: return "eStrafe";
    case MovementCapability_t::eIdleTurn: return "eIdleTurn";
    case MovementCapability_t::eStart: return "eStart";
    case MovementCapability_t::eStop: return "eStop";
    case MovementCapability_t::eInstantStop: return "eInstantStop";
    case MovementCapability_t::eShuffle: return "eShuffle";
    case MovementCapability_t::ePlantedTurn: return "ePlantedTurn";
    case MovementCapability_t::eUseStartAsPlantedTurn: return "eUseStartAsPlantedTurn";
    case MovementCapability_t::eLean: return "eLean";
    case MovementCapability_t::eTurnToStart: return "eTurnToStart";
    case MovementCapability_t::eAim: return "eAim";
    case MovementCapability_t::eForwardStopOnly: return "eForwardStopOnly";
    case MovementCapability_t::eCount: return "eCount";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NPCPhysicsHullType_t v) noexcept {
    switch (v) {
    case NPCPhysicsHullType_t::eInvalid: return "eInvalid";
    case NPCPhysicsHullType_t::eGroundCapsule: return "eGroundCapsule";
    case NPCPhysicsHullType_t::eCenteredCapsule: return "eCenteredCapsule";
    case NPCPhysicsHullType_t::eGenericCapsule: return "eGenericCapsule";
    case NPCPhysicsHullType_t::eGroundBox: return "eGroundBox";
    case NPCPhysicsHullType_t::eGroundCylinder: return "eGroundCylinder";
    case NPCPhysicsHullType_t::eCenteredCylinder: return "eCenteredCylinder";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmCachedValueMode_t v) noexcept {
    switch (v) {
    case NmCachedValueMode_t::OnEntry: return "OnEntry";
    case NmCachedValueMode_t::OnExit: return "OnExit";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmEasingFunction_t v) noexcept {
    switch (v) {
    case NmEasingFunction_t::Linear: return "Linear";
    case NmEasingFunction_t::Quad: return "Quad";
    case NmEasingFunction_t::Cubic: return "Cubic";
    case NmEasingFunction_t::Quart: return "Quart";
    case NmEasingFunction_t::Quint: return "Quint";
    case NmEasingFunction_t::Sine: return "Sine";
    case NmEasingFunction_t::Expo: return "Expo";
    case NmEasingFunction_t::Circ: return "Circ";
    case NmEasingFunction_t::Back: return "Back";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmEasingOperation_t v) noexcept {
    switch (v) {
    case NmEasingOperation_t::Linear: return "Linear";
    case NmEasingOperation_t::InQuad: return "InQuad";
    case NmEasingOperation_t::OutQuad: return "OutQuad";
    case NmEasingOperation_t::InOutQuad: return "InOutQuad";
    case NmEasingOperation_t::InCubic: return "InCubic";
    case NmEasingOperation_t::OutCubic: return "OutCubic";
    case NmEasingOperation_t::InOutCubic: return "InOutCubic";
    case NmEasingOperation_t::InQuart: return "InQuart";
    case NmEasingOperation_t::OutQuart: return "OutQuart";
    case NmEasingOperation_t::InOutQuart: return "InOutQuart";
    case NmEasingOperation_t::InQuint: return "InQuint";
    case NmEasingOperation_t::OutQuint: return "OutQuint";
    case NmEasingOperation_t::InOutQuint: return "InOutQuint";
    case NmEasingOperation_t::InSine: return "InSine";
    case NmEasingOperation_t::OutSine: return "OutSine";
    case NmEasingOperation_t::InOutSine: return "InOutSine";
    case NmEasingOperation_t::InExpo: return "InExpo";
    case NmEasingOperation_t::OutExpo: return "OutExpo";
    case NmEasingOperation_t::InOutExpo: return "InOutExpo";
    case NmEasingOperation_t::InCirc: return "InCirc";
    case NmEasingOperation_t::OutCirc: return "OutCirc";
    case NmEasingOperation_t::InOutCirc: return "InOutCirc";
    case NmEasingOperation_t::None: return "None";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmEventConditionRules_t v) noexcept {
    switch (v) {
    case NmEventConditionRules_t::LimitSearchToSourceState: return "LimitSearchToSourceState";
    case NmEventConditionRules_t::IgnoreInactiveEvents: return "IgnoreInactiveEvents";
    case NmEventConditionRules_t::PreferHighestWeight: return "PreferHighestWeight";
    case NmEventConditionRules_t::PreferHighestProgress: return "PreferHighestProgress";
    case NmEventConditionRules_t::OperatorOr: return "OperatorOr";
    case NmEventConditionRules_t::OperatorAnd: return "OperatorAnd";
    case NmEventConditionRules_t::SearchOnlyGraphEvents: return "SearchOnlyGraphEvents";
    case NmEventConditionRules_t::SearchOnlyAnimEvents: return "SearchOnlyAnimEvents";
    case NmEventConditionRules_t::SearchBothGraphAndAnimEvents: return "SearchBothGraphAndAnimEvents";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmFollowBoneMode_t v) noexcept {
    switch (v) {
    case NmFollowBoneMode_t::RotationAndTranslation: return "RotationAndTranslation";
    case NmFollowBoneMode_t::RotationOnly: return "RotationOnly";
    case NmFollowBoneMode_t::TranslationOnly: return "TranslationOnly";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmFootPhaseCondition_t v) noexcept {
    switch (v) {
    case NmFootPhaseCondition_t::LeftFootDown: return "LeftFootDown";
    case NmFootPhaseCondition_t::LeftFootPassing: return "LeftFootPassing";
    case NmFootPhaseCondition_t::LeftPhase: return "LeftPhase";
    case NmFootPhaseCondition_t::RightFootDown: return "RightFootDown";
    case NmFootPhaseCondition_t::RightFootPassing: return "RightFootPassing";
    case NmFootPhaseCondition_t::RightPhase: return "RightPhase";
    case NmFootPhaseCondition_t::None: return "None";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmFootPhase_t v) noexcept {
    switch (v) {
    case NmFootPhase_t::LeftFootDown: return "LeftFootDown";
    case NmFootPhase_t::RightFootPassing: return "RightFootPassing";
    case NmFootPhase_t::RightFootDown: return "RightFootDown";
    case NmFootPhase_t::LeftFootPassing: return "LeftFootPassing";
    case NmFootPhase_t::None: return "None";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmFrameSnapEventMode_t v) noexcept {
    switch (v) {
    case NmFrameSnapEventMode_t::Floor: return "Floor";
    case NmFrameSnapEventMode_t::Round: return "Round";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmGraphDebugMode_t v) noexcept {
    switch (v) {
    case NmGraphDebugMode_t::Off: return "Off";
    case NmGraphDebugMode_t::On: return "On";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmGraphEventTypeCondition_t v) noexcept {
    switch (v) {
    case NmGraphEventTypeCondition_t::Entry: return "Entry";
    case NmGraphEventTypeCondition_t::FullyInState: return "FullyInState";
    case NmGraphEventTypeCondition_t::Exit: return "Exit";
    case NmGraphEventTypeCondition_t::Timed: return "Timed";
    case NmGraphEventTypeCondition_t::Generic: return "Generic";
    case NmGraphEventTypeCondition_t::Any: return "Any";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmGraphValueType_t v) noexcept {
    switch (v) {
    case NmGraphValueType_t::Unknown: return "Unknown";
    case NmGraphValueType_t::Bool: return "Bool";
    case NmGraphValueType_t::ID: return "ID";
    case NmGraphValueType_t::Float: return "Float";
    case NmGraphValueType_t::Vector: return "Vector";
    case NmGraphValueType_t::Target: return "Target";
    case NmGraphValueType_t::BoneMask: return "BoneMask";
    case NmGraphValueType_t::Pose: return "Pose";
    case NmGraphValueType_t::Special: return "Special";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmIKBlendMode_t v) noexcept {
    switch (v) {
    case NmIKBlendMode_t::Effector: return "Effector";
    case NmIKBlendMode_t::Pose: return "Pose";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmPoseBlendMode_t v) noexcept {
    switch (v) {
    case NmPoseBlendMode_t::Overlay: return "Overlay";
    case NmPoseBlendMode_t::Additive: return "Additive";
    case NmPoseBlendMode_t::ModelSpace: return "ModelSpace";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmRootMotionBlendMode_t v) noexcept {
    switch (v) {
    case NmRootMotionBlendMode_t::Blend: return "Blend";
    case NmRootMotionBlendMode_t::Additive: return "Additive";
    case NmRootMotionBlendMode_t::IgnoreSource: return "IgnoreSource";
    case NmRootMotionBlendMode_t::IgnoreTarget: return "IgnoreTarget";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmTargetWarpAlgorithm_t v) noexcept {
    switch (v) {
    case NmTargetWarpAlgorithm_t::Lerp: return "Lerp";
    case NmTargetWarpAlgorithm_t::Hermite: return "Hermite";
    case NmTargetWarpAlgorithm_t::HermiteFeaturePreserving: return "HermiteFeaturePreserving";
    case NmTargetWarpAlgorithm_t::Bezier: return "Bezier";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmTargetWarpRule_t v) noexcept {
    switch (v) {
    case NmTargetWarpRule_t::WarpXY: return "WarpXY";
    case NmTargetWarpRule_t::WarpZ: return "WarpZ";
    case NmTargetWarpRule_t::WarpXYZ: return "WarpXYZ";
    case NmTargetWarpRule_t::RotationOnly: return "RotationOnly";
    case NmTargetWarpRule_t::FixedSection: return "FixedSection";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmTransitionRuleCondition_t v) noexcept {
    switch (v) {
    case NmTransitionRuleCondition_t::AnyAllowed: return "AnyAllowed";
    case NmTransitionRuleCondition_t::FullyAllowed: return "FullyAllowed";
    case NmTransitionRuleCondition_t::ConditionallyAllowed: return "ConditionallyAllowed";
    case NmTransitionRuleCondition_t::Blocked: return "Blocked";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NmTransitionRule_t v) noexcept {
    switch (v) {
    case NmTransitionRule_t::AllowTransition: return "AllowTransition";
    case NmTransitionRule_t::ConditionallyAllowTransition: return "ConditionallyAllowTransition";
    case NmTransitionRule_t::BlockTransition: return "BlockTransition";
    }
    return std::string_view{};
}
constexpr std::string_view Name(OrientationWarpMode_t v) noexcept {
    switch (v) {
    case OrientationWarpMode_t::eInvalid: return "eInvalid";
    case OrientationWarpMode_t::eAngle: return "eAngle";
    case OrientationWarpMode_t::eWorldPosition: return "eWorldPosition";
    }
    return std::string_view{};
}
constexpr std::string_view Name(OrientationWarpRootMotionSource_t v) noexcept {
    switch (v) {
    case OrientationWarpRootMotionSource_t::eAnimationOrProcedural: return "eAnimationOrProcedural";
    case OrientationWarpRootMotionSource_t::eAnimationOnly: return "eAnimationOnly";
    case OrientationWarpRootMotionSource_t::eProceduralOnly: return "eProceduralOnly";
    }
    return std::string_view{};
}
constexpr std::string_view Name(OrientationWarpTargetOffsetMode_t v) noexcept {
    switch (v) {
    case OrientationWarpTargetOffsetMode_t::eLiteralValue: return "eLiteralValue";
    case OrientationWarpTargetOffsetMode_t::eParameter: return "eParameter";
    case OrientationWarpTargetOffsetMode_t::eAnimationMovementHeading: return "eAnimationMovementHeading";
    case OrientationWarpTargetOffsetMode_t::eAnimationMovementHeadingAtEnd: return "eAnimationMovementHeadingAtEnd";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PFNoiseModifier_t v) noexcept {
    switch (v) {
    case PFNoiseModifier_t::PF_NOISE_MODIFIER_NONE: return "PF_NOISE_MODIFIER_NONE";
    case PFNoiseModifier_t::PF_NOISE_MODIFIER_LINES: return "PF_NOISE_MODIFIER_LINES";
    case PFNoiseModifier_t::PF_NOISE_MODIFIER_CLUMPS: return "PF_NOISE_MODIFIER_CLUMPS";
    case PFNoiseModifier_t::PF_NOISE_MODIFIER_RINGS: return "PF_NOISE_MODIFIER_RINGS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PFNoiseTurbulence_t v) noexcept {
    switch (v) {
    case PFNoiseTurbulence_t::PF_NOISE_TURB_NONE: return "PF_NOISE_TURB_NONE";
    case PFNoiseTurbulence_t::PF_NOISE_TURB_HIGHLIGHT: return "PF_NOISE_TURB_HIGHLIGHT";
    case PFNoiseTurbulence_t::PF_NOISE_TURB_FEEDBACK: return "PF_NOISE_TURB_FEEDBACK";
    case PFNoiseTurbulence_t::PF_NOISE_TURB_LOOPY: return "PF_NOISE_TURB_LOOPY";
    case PFNoiseTurbulence_t::PF_NOISE_TURB_CONTRAST: return "PF_NOISE_TURB_CONTRAST";
    case PFNoiseTurbulence_t::PF_NOISE_TURB_ALTERNATE: return "PF_NOISE_TURB_ALTERNATE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PFNoiseType_t v) noexcept {
    switch (v) {
    case PFNoiseType_t::PF_NOISE_TYPE_PERLIN: return "PF_NOISE_TYPE_PERLIN";
    case PFNoiseType_t::PF_NOISE_TYPE_SIMPLEX: return "PF_NOISE_TYPE_SIMPLEX";
    case PFNoiseType_t::PF_NOISE_TYPE_WORLEY: return "PF_NOISE_TYPE_WORLEY";
    case PFNoiseType_t::PF_NOISE_TYPE_CURL: return "PF_NOISE_TYPE_CURL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleAttachment_t v) noexcept {
    switch (v) {
    case ParticleAttachment_t::PATTACH_INVALID: return "PATTACH_INVALID";
    case ParticleAttachment_t::PATTACH_ABSORIGIN: return "PATTACH_ABSORIGIN";
    case ParticleAttachment_t::PATTACH_ABSORIGIN_FOLLOW: return "PATTACH_ABSORIGIN_FOLLOW";
    case ParticleAttachment_t::PATTACH_CUSTOMORIGIN: return "PATTACH_CUSTOMORIGIN";
    case ParticleAttachment_t::PATTACH_CUSTOMORIGIN_FOLLOW: return "PATTACH_CUSTOMORIGIN_FOLLOW";
    case ParticleAttachment_t::PATTACH_POINT: return "PATTACH_POINT";
    case ParticleAttachment_t::PATTACH_POINT_FOLLOW: return "PATTACH_POINT_FOLLOW";
    case ParticleAttachment_t::PATTACH_EYES_FOLLOW: return "PATTACH_EYES_FOLLOW";
    case ParticleAttachment_t::PATTACH_OVERHEAD_FOLLOW: return "PATTACH_OVERHEAD_FOLLOW";
    case ParticleAttachment_t::PATTACH_WORLDORIGIN: return "PATTACH_WORLDORIGIN";
    case ParticleAttachment_t::PATTACH_ROOTBONE_FOLLOW: return "PATTACH_ROOTBONE_FOLLOW";
    case ParticleAttachment_t::PATTACH_RENDERORIGIN_FOLLOW: return "PATTACH_RENDERORIGIN_FOLLOW";
    case ParticleAttachment_t::PATTACH_MAIN_VIEW: return "PATTACH_MAIN_VIEW";
    case ParticleAttachment_t::PATTACH_WATERWAKE: return "PATTACH_WATERWAKE";
    case ParticleAttachment_t::PATTACH_CENTER_FOLLOW: return "PATTACH_CENTER_FOLLOW";
    case ParticleAttachment_t::PATTACH_CUSTOM_GAME_STATE_1: return "PATTACH_CUSTOM_GAME_STATE_1";
    case ParticleAttachment_t::PATTACH_HEALTHBAR: return "PATTACH_HEALTHBAR";
    case ParticleAttachment_t::MAX_PATTACH_TYPES: return "MAX_PATTACH_TYPES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleColorBlendMode_t v) noexcept {
    switch (v) {
    case ParticleColorBlendMode_t::PARTICLEBLEND_DEFAULT: return "PARTICLEBLEND_DEFAULT";
    case ParticleColorBlendMode_t::PARTICLEBLEND_OVERLAY: return "PARTICLEBLEND_OVERLAY";
    case ParticleColorBlendMode_t::PARTICLEBLEND_DARKEN: return "PARTICLEBLEND_DARKEN";
    case ParticleColorBlendMode_t::PARTICLEBLEND_LIGHTEN: return "PARTICLEBLEND_LIGHTEN";
    case ParticleColorBlendMode_t::PARTICLEBLEND_MULTIPLY: return "PARTICLEBLEND_MULTIPLY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleColorBlendType_t v) noexcept {
    switch (v) {
    case ParticleColorBlendType_t::PARTICLE_COLOR_BLEND_MULTIPLY: return "PARTICLE_COLOR_BLEND_MULTIPLY";
    case ParticleColorBlendType_t::PARTICLE_COLOR_BLEND_MULTIPLY2X: return "PARTICLE_COLOR_BLEND_MULTIPLY2X";
    case ParticleColorBlendType_t::PARTICLE_COLOR_BLEND_DIVIDE: return "PARTICLE_COLOR_BLEND_DIVIDE";
    case ParticleColorBlendType_t::PARTICLE_COLOR_BLEND_ADD: return "PARTICLE_COLOR_BLEND_ADD";
    case ParticleColorBlendType_t::PARTICLE_COLOR_BLEND_SUBTRACT: return "PARTICLE_COLOR_BLEND_SUBTRACT";
    case ParticleColorBlendType_t::PARTICLE_COLOR_BLEND_MOD2X: return "PARTICLE_COLOR_BLEND_MOD2X";
    case ParticleColorBlendType_t::PARTICLE_COLOR_BLEND_SCREEN: return "PARTICLE_COLOR_BLEND_SCREEN";
    case ParticleColorBlendType_t::PARTICLE_COLOR_BLEND_MAX: return "PARTICLE_COLOR_BLEND_MAX";
    case ParticleColorBlendType_t::PARTICLE_COLOR_BLEND_MIN: return "PARTICLE_COLOR_BLEND_MIN";
    case ParticleColorBlendType_t::PARTICLE_COLOR_BLEND_REPLACE: return "PARTICLE_COLOR_BLEND_REPLACE";
    case ParticleColorBlendType_t::PARTICLE_COLOR_BLEND_AVERAGE: return "PARTICLE_COLOR_BLEND_AVERAGE";
    case ParticleColorBlendType_t::PARTICLE_COLOR_BLEND_NEGATE: return "PARTICLE_COLOR_BLEND_NEGATE";
    case ParticleColorBlendType_t::PARTICLE_COLOR_BLEND_LUMINANCE: return "PARTICLE_COLOR_BLEND_LUMINANCE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleDirectionNoiseType_t v) noexcept {
    switch (v) {
    case ParticleDirectionNoiseType_t::PARTICLE_DIR_NOISE_PERLIN: return "PARTICLE_DIR_NOISE_PERLIN";
    case ParticleDirectionNoiseType_t::PARTICLE_DIR_NOISE_CURL: return "PARTICLE_DIR_NOISE_CURL";
    case ParticleDirectionNoiseType_t::PARTICLE_DIR_NOISE_WORLEY_BASIC: return "PARTICLE_DIR_NOISE_WORLEY_BASIC";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleFloatBiasType_t v) noexcept {
    switch (v) {
    case ParticleFloatBiasType_t::PF_BIAS_TYPE_INVALID: return "PF_BIAS_TYPE_INVALID";
    case ParticleFloatBiasType_t::PF_BIAS_TYPE_STANDARD: return "PF_BIAS_TYPE_STANDARD";
    case ParticleFloatBiasType_t::PF_BIAS_TYPE_GAIN: return "PF_BIAS_TYPE_GAIN";
    case ParticleFloatBiasType_t::PF_BIAS_TYPE_EXPONENTIAL: return "PF_BIAS_TYPE_EXPONENTIAL";
    case ParticleFloatBiasType_t::PF_BIAS_TYPE_COUNT: return "PF_BIAS_TYPE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleFloatInputMode_t v) noexcept {
    switch (v) {
    case ParticleFloatInputMode_t::PF_INPUT_MODE_INVALID: return "PF_INPUT_MODE_INVALID";
    case ParticleFloatInputMode_t::PF_INPUT_MODE_CLAMPED: return "PF_INPUT_MODE_CLAMPED";
    case ParticleFloatInputMode_t::PF_INPUT_MODE_LOOPED: return "PF_INPUT_MODE_LOOPED";
    case ParticleFloatInputMode_t::PF_INPUT_MODE_COUNT: return "PF_INPUT_MODE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleFloatMapType_t v) noexcept {
    switch (v) {
    case ParticleFloatMapType_t::PF_MAP_TYPE_INVALID: return "PF_MAP_TYPE_INVALID";
    case ParticleFloatMapType_t::PF_MAP_TYPE_DIRECT: return "PF_MAP_TYPE_DIRECT";
    case ParticleFloatMapType_t::PF_MAP_TYPE_MULT: return "PF_MAP_TYPE_MULT";
    case ParticleFloatMapType_t::PF_MAP_TYPE_REMAP: return "PF_MAP_TYPE_REMAP";
    case ParticleFloatMapType_t::PF_MAP_TYPE_REMAP_BIASED: return "PF_MAP_TYPE_REMAP_BIASED";
    case ParticleFloatMapType_t::PF_MAP_TYPE_CURVE: return "PF_MAP_TYPE_CURVE";
    case ParticleFloatMapType_t::PF_MAP_TYPE_NOTCHED: return "PF_MAP_TYPE_NOTCHED";
    case ParticleFloatMapType_t::PF_MAP_TYPE_ROUND: return "PF_MAP_TYPE_ROUND";
    case ParticleFloatMapType_t::PF_MAP_TYPE_MIN: return "PF_MAP_TYPE_MIN";
    case ParticleFloatMapType_t::PF_MAP_TYPE_MAX: return "PF_MAP_TYPE_MAX";
    case ParticleFloatMapType_t::PF_MAP_TYPE_MOD: return "PF_MAP_TYPE_MOD";
    case ParticleFloatMapType_t::PF_MAP_TYPE_COUNT: return "PF_MAP_TYPE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleFloatRandomMode_t v) noexcept {
    switch (v) {
    case ParticleFloatRandomMode_t::PF_RANDOM_MODE_INVALID: return "PF_RANDOM_MODE_INVALID";
    case ParticleFloatRandomMode_t::PF_RANDOM_MODE_CONSTANT: return "PF_RANDOM_MODE_CONSTANT";
    case ParticleFloatRandomMode_t::PF_RANDOM_MODE_VARYING: return "PF_RANDOM_MODE_VARYING";
    case ParticleFloatRandomMode_t::PF_RANDOM_MODE_COUNT: return "PF_RANDOM_MODE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleFloatRoundType_t v) noexcept {
    switch (v) {
    case ParticleFloatRoundType_t::PF_ROUND_TYPE_INVALID: return "PF_ROUND_TYPE_INVALID";
    case ParticleFloatRoundType_t::PF_ROUND_TYPE_NEAREST: return "PF_ROUND_TYPE_NEAREST";
    case ParticleFloatRoundType_t::PF_ROUND_TYPE_FLOOR: return "PF_ROUND_TYPE_FLOOR";
    case ParticleFloatRoundType_t::PF_ROUND_TYPE_CEIL: return "PF_ROUND_TYPE_CEIL";
    case ParticleFloatRoundType_t::PF_ROUND_TYPE_COUNT: return "PF_ROUND_TYPE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleFloatType_t v) noexcept {
    switch (v) {
    case ParticleFloatType_t::PF_TYPE_INVALID: return "PF_TYPE_INVALID";
    case ParticleFloatType_t::PF_TYPE_LITERAL: return "PF_TYPE_LITERAL";
    case ParticleFloatType_t::PF_TYPE_NAMED_VALUE: return "PF_TYPE_NAMED_VALUE";
    case ParticleFloatType_t::PF_TYPE_RANDOM_UNIFORM: return "PF_TYPE_RANDOM_UNIFORM";
    case ParticleFloatType_t::PF_TYPE_RANDOM_BIASED: return "PF_TYPE_RANDOM_BIASED";
    case ParticleFloatType_t::PF_TYPE_COLLECTION_AGE: return "PF_TYPE_COLLECTION_AGE";
    case ParticleFloatType_t::PF_TYPE_ENDCAP_AGE: return "PF_TYPE_ENDCAP_AGE";
    case ParticleFloatType_t::PF_TYPE_CONTROL_POINT_COMPONENT: return "PF_TYPE_CONTROL_POINT_COMPONENT";
    case ParticleFloatType_t::PF_TYPE_CONTROL_POINT_CHANGE_AGE: return "PF_TYPE_CONTROL_POINT_CHANGE_AGE";
    case ParticleFloatType_t::PF_TYPE_CONTROL_POINT_SPEED: return "PF_TYPE_CONTROL_POINT_SPEED";
    case ParticleFloatType_t::PF_TYPE_CONTROL_POINT_DISTANCE: return "PF_TYPE_CONTROL_POINT_DISTANCE";
    case ParticleFloatType_t::PF_TYPE_CONTROL_POINT_PLANE_DISTANCE: return "PF_TYPE_CONTROL_POINT_PLANE_DISTANCE";
    case ParticleFloatType_t::PF_TYPE_PARTICLE_DETAIL_LEVEL: return "PF_TYPE_PARTICLE_DETAIL_LEVEL";
    case ParticleFloatType_t::PF_TYPE_CONCURRENT_DEF_COUNT: return "PF_TYPE_CONCURRENT_DEF_COUNT";
    case ParticleFloatType_t::PF_TYPE_CLOSEST_CAMERA_DISTANCE: return "PF_TYPE_CLOSEST_CAMERA_DISTANCE";
    case ParticleFloatType_t::PF_TYPE_SNAPSHOT_COUNT: return "PF_TYPE_SNAPSHOT_COUNT";
    case ParticleFloatType_t::PF_TYPE_SNAPSHOT_CHANGED: return "PF_TYPE_SNAPSHOT_CHANGED";
    case ParticleFloatType_t::PF_TYPE_CONTROL_POINT_IS_SET: return "PF_TYPE_CONTROL_POINT_IS_SET";
    case ParticleFloatType_t::PF_TYPE_RENDERER_CAMERA_DISTANCE: return "PF_TYPE_RENDERER_CAMERA_DISTANCE";
    case ParticleFloatType_t::PF_TYPE_RENDERER_CAMERA_DOT_PRODUCT: return "PF_TYPE_RENDERER_CAMERA_DOT_PRODUCT";
    case ParticleFloatType_t::PF_TYPE_PARTICLE_NOISE: return "PF_TYPE_PARTICLE_NOISE";
    case ParticleFloatType_t::PF_TYPE_PARTICLE_AGE: return "PF_TYPE_PARTICLE_AGE";
    case ParticleFloatType_t::PF_TYPE_PARTICLE_AGE_NORMALIZED: return "PF_TYPE_PARTICLE_AGE_NORMALIZED";
    case ParticleFloatType_t::PF_TYPE_PARTICLE_FLOAT: return "PF_TYPE_PARTICLE_FLOAT";
    case ParticleFloatType_t::PF_TYPE_PARTICLE_INITIAL_FLOAT: return "PF_TYPE_PARTICLE_INITIAL_FLOAT";
    case ParticleFloatType_t::PF_TYPE_PARTICLE_VECTOR_COMPONENT: return "PF_TYPE_PARTICLE_VECTOR_COMPONENT";
    case ParticleFloatType_t::PF_TYPE_PARTICLE_INITIAL_VECTOR_COMPONENT: return "PF_TYPE_PARTICLE_INITIAL_VECTOR_COMPONENT";
    case ParticleFloatType_t::PF_TYPE_PARTICLE_SPEED: return "PF_TYPE_PARTICLE_SPEED";
    case ParticleFloatType_t::PF_TYPE_PARTICLE_NUMBER: return "PF_TYPE_PARTICLE_NUMBER";
    case ParticleFloatType_t::PF_TYPE_PARTICLE_NUMBER_NORMALIZED: return "PF_TYPE_PARTICLE_NUMBER_NORMALIZED";
    case ParticleFloatType_t::PF_TYPE_PARTICLE_ROPE_SEGMENT: return "PF_TYPE_PARTICLE_ROPE_SEGMENT";
    case ParticleFloatType_t::PF_TYPE_PARTICLE_ROPE_SEGMENT_NORMALIZED: return "PF_TYPE_PARTICLE_ROPE_SEGMENT_NORMALIZED";
    case ParticleFloatType_t::PF_TYPE_PARTICLE_SCREENSPACE_CAMERA_DISTANCE: return "PF_TYPE_PARTICLE_SCREENSPACE_CAMERA_DISTANCE";
    case ParticleFloatType_t::PF_TYPE_PARTICLE_SCREENSPACE_CAMERA_DOT_PRODUCT: return "PF_TYPE_PARTICLE_SCREENSPACE_CAMERA_DOT_PRODUCT";
    case ParticleFloatType_t::PF_TYPE_COUNT: return "PF_TYPE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleModelType_t v) noexcept {
    switch (v) {
    case ParticleModelType_t::PM_TYPE_INVALID: return "PM_TYPE_INVALID";
    case ParticleModelType_t::PM_TYPE_NAMED_VALUE_MODEL: return "PM_TYPE_NAMED_VALUE_MODEL";
    case ParticleModelType_t::PM_TYPE_NAMED_VALUE_EHANDLE: return "PM_TYPE_NAMED_VALUE_EHANDLE";
    case ParticleModelType_t::PM_TYPE_CONTROL_POINT: return "PM_TYPE_CONTROL_POINT";
    case ParticleModelType_t::PM_TYPE_COUNT: return "PM_TYPE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleSetMethod_t v) noexcept {
    switch (v) {
    case ParticleSetMethod_t::PARTICLE_SET_REPLACE_VALUE: return "PARTICLE_SET_REPLACE_VALUE";
    case ParticleSetMethod_t::PARTICLE_SET_SCALE_INITIAL_VALUE: return "PARTICLE_SET_SCALE_INITIAL_VALUE";
    case ParticleSetMethod_t::PARTICLE_SET_ADD_TO_INITIAL_VALUE: return "PARTICLE_SET_ADD_TO_INITIAL_VALUE";
    case ParticleSetMethod_t::PARTICLE_SET_RAMP_CURRENT_VALUE: return "PARTICLE_SET_RAMP_CURRENT_VALUE";
    case ParticleSetMethod_t::PARTICLE_SET_SCALE_CURRENT_VALUE: return "PARTICLE_SET_SCALE_CURRENT_VALUE";
    case ParticleSetMethod_t::PARTICLE_SET_ADD_TO_CURRENT_VALUE: return "PARTICLE_SET_ADD_TO_CURRENT_VALUE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleTransformType_t v) noexcept {
    switch (v) {
    case ParticleTransformType_t::PT_TYPE_INVALID: return "PT_TYPE_INVALID";
    case ParticleTransformType_t::PT_TYPE_NAMED_VALUE: return "PT_TYPE_NAMED_VALUE";
    case ParticleTransformType_t::PT_TYPE_CONTROL_POINT: return "PT_TYPE_CONTROL_POINT";
    case ParticleTransformType_t::PT_TYPE_CONTROL_POINT_RANGE: return "PT_TYPE_CONTROL_POINT_RANGE";
    case ParticleTransformType_t::PT_TYPE_COUNT: return "PT_TYPE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ParticleVecType_t v) noexcept {
    switch (v) {
    case ParticleVecType_t::PVEC_TYPE_INVALID: return "PVEC_TYPE_INVALID";
    case ParticleVecType_t::PVEC_TYPE_LITERAL: return "PVEC_TYPE_LITERAL";
    case ParticleVecType_t::PVEC_TYPE_LITERAL_COLOR: return "PVEC_TYPE_LITERAL_COLOR";
    case ParticleVecType_t::PVEC_TYPE_NAMED_VALUE: return "PVEC_TYPE_NAMED_VALUE";
    case ParticleVecType_t::PVEC_TYPE_PARTICLE_VECTOR: return "PVEC_TYPE_PARTICLE_VECTOR";
    case ParticleVecType_t::PVEC_TYPE_PARTICLE_INITIAL_VECTOR: return "PVEC_TYPE_PARTICLE_INITIAL_VECTOR";
    case ParticleVecType_t::PVEC_TYPE_PARTICLE_VELOCITY: return "PVEC_TYPE_PARTICLE_VELOCITY";
    case ParticleVecType_t::PVEC_TYPE_PARTICLE_GRAVITY: return "PVEC_TYPE_PARTICLE_GRAVITY";
    case ParticleVecType_t::PVEC_TYPE_CP_VALUE: return "PVEC_TYPE_CP_VALUE";
    case ParticleVecType_t::PVEC_TYPE_CP_RELATIVE_POSITION: return "PVEC_TYPE_CP_RELATIVE_POSITION";
    case ParticleVecType_t::PVEC_TYPE_CP_RELATIVE_DIR: return "PVEC_TYPE_CP_RELATIVE_DIR";
    case ParticleVecType_t::PVEC_TYPE_CP_RELATIVE_RANDOM_DIR: return "PVEC_TYPE_CP_RELATIVE_RANDOM_DIR";
    case ParticleVecType_t::PVEC_TYPE_FLOAT_COMPONENTS: return "PVEC_TYPE_FLOAT_COMPONENTS";
    case ParticleVecType_t::PVEC_TYPE_FLOAT_INTERP_CLAMPED: return "PVEC_TYPE_FLOAT_INTERP_CLAMPED";
    case ParticleVecType_t::PVEC_TYPE_FLOAT_INTERP_OPEN: return "PVEC_TYPE_FLOAT_INTERP_OPEN";
    case ParticleVecType_t::PVEC_TYPE_FLOAT_INTERP_GRADIENT: return "PVEC_TYPE_FLOAT_INTERP_GRADIENT";
    case ParticleVecType_t::PVEC_TYPE_RANDOM_UNIFORM: return "PVEC_TYPE_RANDOM_UNIFORM";
    case ParticleVecType_t::PVEC_TYPE_RANDOM_UNIFORM_OFFSET: return "PVEC_TYPE_RANDOM_UNIFORM_OFFSET";
    case ParticleVecType_t::PVEC_TYPE_CP_DELTA: return "PVEC_TYPE_CP_DELTA";
    case ParticleVecType_t::PVEC_TYPE_CLOSEST_CAMERA_POSITION: return "PVEC_TYPE_CLOSEST_CAMERA_POSITION";
    case ParticleVecType_t::PVEC_TYPE_COUNT: return "PVEC_TYPE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PermModelInfo_t_FlagEnum v) noexcept {
    switch (v) {
    case PermModelInfo_t_FlagEnum::FLAG_TRANSLUCENT: return "FLAG_TRANSLUCENT";
    case PermModelInfo_t_FlagEnum::FLAG_TRANSLUCENT_TWO_PASS: return "FLAG_TRANSLUCENT_TWO_PASS";
    case PermModelInfo_t_FlagEnum::FLAG_MODEL_IS_RUNTIME_COMBINED: return "FLAG_MODEL_IS_RUNTIME_COMBINED";
    case PermModelInfo_t_FlagEnum::FLAG_SOURCE1_IMPORT: return "FLAG_SOURCE1_IMPORT";
    case PermModelInfo_t_FlagEnum::FLAG_MODEL_PART_CHILD: return "FLAG_MODEL_PART_CHILD";
    case PermModelInfo_t_FlagEnum::FLAG_NAV_GEN_NONE: return "FLAG_NAV_GEN_NONE";
    case PermModelInfo_t_FlagEnum::FLAG_NAV_GEN_HULL: return "FLAG_NAV_GEN_HULL";
    case PermModelInfo_t_FlagEnum::FLAG_NO_FORCED_FADE: return "FLAG_NO_FORCED_FADE";
    case PermModelInfo_t_FlagEnum::FLAG_HAS_SKINNED_MESHES: return "FLAG_HAS_SKINNED_MESHES";
    case PermModelInfo_t_FlagEnum::FLAG_DO_NOT_CAST_SHADOWS: return "FLAG_DO_NOT_CAST_SHADOWS";
    case PermModelInfo_t_FlagEnum::FLAG_FORCE_PHONEME_CROSSFADE: return "FLAG_FORCE_PHONEME_CROSSFADE";
    case PermModelInfo_t_FlagEnum::FLAG_NO_ANIM_EVENTS: return "FLAG_NO_ANIM_EVENTS";
    case PermModelInfo_t_FlagEnum::FLAG_ANIMATION_DRIVEN_FLEXES: return "FLAG_ANIMATION_DRIVEN_FLEXES";
    case PermModelInfo_t_FlagEnum::FLAG_IMPLICIT_BIND_POSE_SEQUENCE: return "FLAG_IMPLICIT_BIND_POSE_SEQUENCE";
    case PermModelInfo_t_FlagEnum::FLAG_MODEL_DOC: return "FLAG_MODEL_DOC";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PoseType_t v) noexcept {
    switch (v) {
    case PoseType_t::POSETYPE_STATIC: return "POSETYPE_STATIC";
    case PoseType_t::POSETYPE_DYNAMIC: return "POSETYPE_DYNAMIC";
    case PoseType_t::POSETYPE_INVALID: return "POSETYPE_INVALID";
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
constexpr std::string_view Name(RagdollPoseControl v) noexcept {
    switch (v) {
    case RagdollPoseControl::Absolute: return "Absolute";
    }
    return std::string_view{};
}
constexpr std::string_view Name(RenderMeshSlotType_t v) noexcept {
    switch (v) {
    case RenderMeshSlotType_t::RENDERMESH_SLOT_INVALID: return "RENDERMESH_SLOT_INVALID";
    case RenderMeshSlotType_t::RENDERMESH_SLOT_PER_VERTEX: return "RENDERMESH_SLOT_PER_VERTEX";
    case RenderMeshSlotType_t::RENDERMESH_SLOT_PER_INSTANCE: return "RENDERMESH_SLOT_PER_INSTANCE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ResetCycleOption v) noexcept {
    switch (v) {
    case ResetCycleOption::Beginning: return "Beginning";
    case ResetCycleOption::SameCycleAsSource: return "SameCycleAsSource";
    case ResetCycleOption::InverseSourceCycle: return "InverseSourceCycle";
    case ResetCycleOption::FixedValue: return "FixedValue";
    case ResetCycleOption::SameTimeAsSource: return "SameTimeAsSource";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ScriptedHeldWeaponBehavior_t v) noexcept {
    switch (v) {
    case ScriptedHeldWeaponBehavior_t::eInvalid: return "eInvalid";
    case ScriptedHeldWeaponBehavior_t::eHolster: return "eHolster";
    case ScriptedHeldWeaponBehavior_t::eDeploy: return "eDeploy";
    case ScriptedHeldWeaponBehavior_t::eDrop: return "eDrop";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ScriptedMoveTo_t v) noexcept {
    switch (v) {
    case ScriptedMoveTo_t::eWait: return "eWait";
    case ScriptedMoveTo_t::eMoveWithGait: return "eMoveWithGait";
    case ScriptedMoveTo_t::eTeleport: return "eTeleport";
    case ScriptedMoveTo_t::eWaitFacing: return "eWaitFacing";
    case ScriptedMoveTo_t::eObsoleteBackCompat1: return "eObsoleteBackCompat1";
    case ScriptedMoveTo_t::eObsoleteBackCompat2: return "eObsoleteBackCompat2";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SelectorTagBehavior_t v) noexcept {
    switch (v) {
    case SelectorTagBehavior_t::SelectorTagBehavior_OnWhileCurrent: return "SelectorTagBehavior_OnWhileCurrent";
    case SelectorTagBehavior_t::SelectorTagBehavior_OffWhenFinished: return "SelectorTagBehavior_OffWhenFinished";
    case SelectorTagBehavior_t::SelectorTagBehavior_OffBeforeFinished: return "SelectorTagBehavior_OffBeforeFinished";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SeqCmd_t v) noexcept {
    switch (v) {
    case SeqCmd_t::SeqCmd_Nop: return "SeqCmd_Nop";
    case SeqCmd_t::SeqCmd_LinearDelta: return "SeqCmd_LinearDelta";
    case SeqCmd_t::SeqCmd_FetchFrameRange: return "SeqCmd_FetchFrameRange";
    case SeqCmd_t::SeqCmd_Slerp: return "SeqCmd_Slerp";
    case SeqCmd_t::SeqCmd_Add: return "SeqCmd_Add";
    case SeqCmd_t::SeqCmd_Subtract: return "SeqCmd_Subtract";
    case SeqCmd_t::SeqCmd_Scale: return "SeqCmd_Scale";
    case SeqCmd_t::SeqCmd_Copy: return "SeqCmd_Copy";
    case SeqCmd_t::SeqCmd_Blend: return "SeqCmd_Blend";
    case SeqCmd_t::SeqCmd_Worldspace: return "SeqCmd_Worldspace";
    case SeqCmd_t::SeqCmd_Sequence: return "SeqCmd_Sequence";
    case SeqCmd_t::SeqCmd_FetchCycle: return "SeqCmd_FetchCycle";
    case SeqCmd_t::SeqCmd_FetchFrame: return "SeqCmd_FetchFrame";
    case SeqCmd_t::SeqCmd_IKLockInPlace: return "SeqCmd_IKLockInPlace";
    case SeqCmd_t::SeqCmd_IKRestoreAll: return "SeqCmd_IKRestoreAll";
    case SeqCmd_t::SeqCmd_ReverseSequence: return "SeqCmd_ReverseSequence";
    case SeqCmd_t::SeqCmd_Transform: return "SeqCmd_Transform";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SeqPoseSetting_t v) noexcept {
    switch (v) {
    case SeqPoseSetting_t::SEQ_POSE_SETTING_CONSTANT: return "SEQ_POSE_SETTING_CONSTANT";
    case SeqPoseSetting_t::SEQ_POSE_SETTING_ROTATION: return "SEQ_POSE_SETTING_ROTATION";
    case SeqPoseSetting_t::SEQ_POSE_SETTING_POSITION: return "SEQ_POSE_SETTING_POSITION";
    case SeqPoseSetting_t::SEQ_POSE_SETTING_VELOCITY: return "SEQ_POSE_SETTING_VELOCITY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SharedMovementGait_t v) noexcept {
    switch (v) {
    case SharedMovementGait_t::eInvalid: return "eInvalid";
    case SharedMovementGait_t::eSlow: return "eSlow";
    case SharedMovementGait_t::eMedium: return "eMedium";
    case SharedMovementGait_t::eFast: return "eFast";
    case SharedMovementGait_t::eVeryFast: return "eVeryFast";
    case SharedMovementGait_t::eCount: return "eCount";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SolveIKChainAnimNodeDebugSetting v) noexcept {
    switch (v) {
    case SolveIKChainAnimNodeDebugSetting::SOLVEIKCHAINANIMNODEDEBUGSETTING_None: return "SOLVEIKCHAINANIMNODEDEBUGSETTING_None";
    case SolveIKChainAnimNodeDebugSetting::SOLVEIKCHAINANIMNODEDEBUGSETTING_X_Axis_Circle: return "SOLVEIKCHAINANIMNODEDEBUGSETTING_X_Axis_Circle";
    case SolveIKChainAnimNodeDebugSetting::SOLVEIKCHAINANIMNODEDEBUGSETTING_Y_Axis_Circle: return "SOLVEIKCHAINANIMNODEDEBUGSETTING_Y_Axis_Circle";
    case SolveIKChainAnimNodeDebugSetting::SOLVEIKCHAINANIMNODEDEBUGSETTING_Z_Axis_Circle: return "SOLVEIKCHAINANIMNODEDEBUGSETTING_Z_Axis_Circle";
    case SolveIKChainAnimNodeDebugSetting::SOLVEIKCHAINANIMNODEDEBUGSETTING_Forward: return "SOLVEIKCHAINANIMNODEDEBUGSETTING_Forward";
    case SolveIKChainAnimNodeDebugSetting::SOLVEIKCHAINANIMNODEDEBUGSETTING_Up: return "SOLVEIKCHAINANIMNODEDEBUGSETTING_Up";
    case SolveIKChainAnimNodeDebugSetting::SOLVEIKCHAINANIMNODEDEBUGSETTING_Left: return "SOLVEIKCHAINANIMNODEDEBUGSETTING_Left";
    }
    return std::string_view{};
}
constexpr std::string_view Name(StanceOverrideMode v) noexcept {
    switch (v) {
    case StanceOverrideMode::Sequence: return "Sequence";
    case StanceOverrideMode::Node: return "Node";
    }
    return std::string_view{};
}
constexpr std::string_view Name(StateActionBehavior v) noexcept {
    switch (v) {
    case StateActionBehavior::STATETAGBEHAVIOR_ACTIVE_WHILE_CURRENT: return "STATETAGBEHAVIOR_ACTIVE_WHILE_CURRENT";
    case StateActionBehavior::STATETAGBEHAVIOR_FIRE_ON_ENTER: return "STATETAGBEHAVIOR_FIRE_ON_ENTER";
    case StateActionBehavior::STATETAGBEHAVIOR_FIRE_ON_EXIT: return "STATETAGBEHAVIOR_FIRE_ON_EXIT";
    case StateActionBehavior::STATETAGBEHAVIOR_FIRE_ON_ENTER_AND_EXIT: return "STATETAGBEHAVIOR_FIRE_ON_ENTER_AND_EXIT";
    case StateActionBehavior::STATETAGBEHAVIOR_ACTIVE_WHILE_FULLY_BLENDED: return "STATETAGBEHAVIOR_ACTIVE_WHILE_FULLY_BLENDED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(StepPhase v) noexcept {
    switch (v) {
    case StepPhase::StepPhase_OnGround: return "StepPhase_OnGround";
    case StepPhase::StepPhase_InAir: return "StepPhase_InAir";
    }
    return std::string_view{};
}
constexpr std::string_view Name(TagActionStatus v) noexcept {
    switch (v) {
    case TagActionStatus::Inactive: return "Inactive";
    case TagActionStatus::Active: return "Active";
    case TagActionStatus::Fired: return "Fired";
    }
    return std::string_view{};
}
constexpr std::string_view Name(TargetSelectorAngleMode_t v) noexcept {
    switch (v) {
    case TargetSelectorAngleMode_t::eFacingHeading: return "eFacingHeading";
    case TargetSelectorAngleMode_t::eMoveHeading: return "eMoveHeading";
    }
    return std::string_view{};
}
constexpr std::string_view Name(TargetWarpAngleMode_t v) noexcept {
    switch (v) {
    case TargetWarpAngleMode_t::eFacingHeading: return "eFacingHeading";
    case TargetWarpAngleMode_t::eMoveHeading: return "eMoveHeading";
    }
    return std::string_view{};
}
constexpr std::string_view Name(TargetWarpCorrectionMethod v) noexcept {
    switch (v) {
    case TargetWarpCorrectionMethod::ScaleMotion: return "ScaleMotion";
    case TargetWarpCorrectionMethod::AddCorrectionDelta: return "AddCorrectionDelta";
    }
    return std::string_view{};
}
constexpr std::string_view Name(TargetWarpTimingMethod v) noexcept {
    switch (v) {
    case TargetWarpTimingMethod::ReachDestinationOnRootMotionEnd: return "ReachDestinationOnRootMotionEnd";
    case TargetWarpTimingMethod::ReachDestinationOnWarpTagEnd: return "ReachDestinationOnWarpTagEnd";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VPhysXAggregateData_t_VPhysXFlagEnum_t v) noexcept {
    switch (v) {
    case VPhysXAggregateData_t_VPhysXFlagEnum_t::FLAG_IS_POLYSOUP_GEOMETRY: return "FLAG_IS_POLYSOUP_GEOMETRY";
    case VPhysXAggregateData_t_VPhysXFlagEnum_t::FLAG_LEVEL_COLLISION: return "FLAG_LEVEL_COLLISION";
    case VPhysXAggregateData_t_VPhysXFlagEnum_t::FLAG_IGNORE_SCALE_OBSOLETE_DO_NOT_USE: return "FLAG_IGNORE_SCALE_OBSOLETE_DO_NOT_USE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VPhysXBodyPart_t_VPhysXFlagEnum_t v) noexcept {
    switch (v) {
    case VPhysXBodyPart_t_VPhysXFlagEnum_t::FLAG_STATIC: return "FLAG_STATIC";
    case VPhysXBodyPart_t_VPhysXFlagEnum_t::FLAG_KINEMATIC: return "FLAG_KINEMATIC";
    case VPhysXBodyPart_t_VPhysXFlagEnum_t::FLAG_JOINT: return "FLAG_JOINT";
    case VPhysXBodyPart_t_VPhysXFlagEnum_t::FLAG_MASS: return "FLAG_MASS";
    case VPhysXBodyPart_t_VPhysXFlagEnum_t::FLAG_ALWAYS_DYNAMIC_ON_CLIENT: return "FLAG_ALWAYS_DYNAMIC_ON_CLIENT";
    case VPhysXBodyPart_t_VPhysXFlagEnum_t::FLAG_DISABLE_CCD: return "FLAG_DISABLE_CCD";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VPhysXConstraintParams_t_EnumFlags0_t v) noexcept {
    switch (v) {
    case VPhysXConstraintParams_t_EnumFlags0_t::FLAG0_SHIFT_INTERPENETRATE: return "FLAG0_SHIFT_INTERPENETRATE";
    case VPhysXConstraintParams_t_EnumFlags0_t::FLAG0_SHIFT_CONSTRAIN: return "FLAG0_SHIFT_CONSTRAIN";
    case VPhysXConstraintParams_t_EnumFlags0_t::FLAG0_SHIFT_BREAKABLE_FORCE: return "FLAG0_SHIFT_BREAKABLE_FORCE";
    case VPhysXConstraintParams_t_EnumFlags0_t::FLAG0_SHIFT_BREAKABLE_TORQUE: return "FLAG0_SHIFT_BREAKABLE_TORQUE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VPhysXJoint_t_Flags_t v) noexcept {
    switch (v) {
    case VPhysXJoint_t_Flags_t::JOINT_FLAGS_NONE: return "JOINT_FLAGS_NONE";
    case VPhysXJoint_t_Flags_t::JOINT_FLAGS_BODY1_FIXED: return "JOINT_FLAGS_BODY1_FIXED";
    case VPhysXJoint_t_Flags_t::JOINT_FLAGS_USE_BLOCK_SOLVER: return "JOINT_FLAGS_USE_BLOCK_SOLVER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VelocityMetricMode v) noexcept {
    switch (v) {
    case VelocityMetricMode::DirectionOnly: return "DirectionOnly";
    case VelocityMetricMode::MagnitudeOnly: return "MagnitudeOnly";
    case VelocityMetricMode::DirectionAndMagnitude: return "DirectionAndMagnitude";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VertexAlbedoFormat_t v) noexcept {
    switch (v) {
    case VertexAlbedoFormat_t::VERTEX_ALBEDO_NONE: return "VERTEX_ALBEDO_NONE";
    case VertexAlbedoFormat_t::VERTEX_ALBEDO_8888: return "VERTEX_ALBEDO_8888";
    case VertexAlbedoFormat_t::VERTEX_ALBEDO_565: return "VERTEX_ALBEDO_565";
    }
    return std::string_view{};
}

} // namespace dota::schema_enum::animationsystem
