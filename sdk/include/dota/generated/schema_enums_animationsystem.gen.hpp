#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (animationsystem).

#include <cstdint>

namespace dota::schema_enum::animationsystem {

enum class AimMatrixBlendMode : uint32_t {
    AimMatrixBlendMode_None = 0,
    AimMatrixBlendMode_Additive = 1,
    AimMatrixBlendMode_ModelSpaceAdditive = 2,
    AimMatrixBlendMode_BoneMask = 3,
};
inline constexpr size_t kAimMatrixBlendModeMemberCount = 4;
static_assert(sizeof(AimMatrixBlendMode) == sizeof(uint32_t), "AimMatrixBlendMode width");

enum class AnimNodeNetworkMode : uint32_t {
    ServerAuthoritative = 0,
    ClientSimulate = 1,
};
inline constexpr size_t kAnimNodeNetworkModeMemberCount = 2;
static_assert(sizeof(AnimNodeNetworkMode) == sizeof(uint32_t), "AnimNodeNetworkMode width");

enum class AnimParamButton_t : uint32_t {
    ANIMPARAM_BUTTON_NONE = 0,
    ANIMPARAM_BUTTON_DPAD_UP = 1,
    ANIMPARAM_BUTTON_DPAD_RIGHT = 2,
    ANIMPARAM_BUTTON_DPAD_DOWN = 3,
    ANIMPARAM_BUTTON_DPAD_LEFT = 4,
    ANIMPARAM_BUTTON_A = 5,
    ANIMPARAM_BUTTON_B = 6,
    ANIMPARAM_BUTTON_X = 7,
    ANIMPARAM_BUTTON_Y = 8,
    ANIMPARAM_BUTTON_LEFT_SHOULDER = 9,
    ANIMPARAM_BUTTON_RIGHT_SHOULDER = 10,
    ANIMPARAM_BUTTON_LTRIGGER = 11,
    ANIMPARAM_BUTTON_RTRIGGER = 12,
};
inline constexpr size_t kAnimParamButton_tMemberCount = 13;
static_assert(sizeof(AnimParamButton_t) == sizeof(uint32_t), "AnimParamButton_t width");

enum class AnimParamNetworkSetting : uint32_t {
    Auto = 0,
    AlwaysNetwork = 1,
    NeverNetwork = 2,
};
inline constexpr size_t kAnimParamNetworkSettingMemberCount = 3;
static_assert(sizeof(AnimParamNetworkSetting) == sizeof(uint32_t), "AnimParamNetworkSetting width");

enum class AnimParamType_t : uint32_t {
    ANIMPARAM_UNKNOWN = 0,
    ANIMPARAM_BOOL = 1,
    ANIMPARAM_ENUM = 2,
    ANIMPARAM_INT = 3,
    ANIMPARAM_FLOAT = 4,
    ANIMPARAM_VECTOR = 5,
    ANIMPARAM_QUATERNION = 6,
    ANIMPARAM_GLOBALSYMBOL = 7,
    ANIMPARAM_COUNT = 8,
};
inline constexpr size_t kAnimParamType_tMemberCount = 9;
static_assert(sizeof(AnimParamType_t) == sizeof(uint32_t), "AnimParamType_t width");

enum class AnimParamVectorType_t : uint32_t {
    ANIMPARAM_VECTOR_TYPE_NONE = 0,
    ANIMPARAM_VECTOR_TYPE_POSITION_WS = 1,
    ANIMPARAM_VECTOR_TYPE_POSITION_LS = 2,
    ANIMPARAM_VECTOR_TYPE_DIRECTION_WS = 3,
    ANIMPARAM_VECTOR_TYPE_DIRECTION_LS = 4,
};
inline constexpr size_t kAnimParamVectorType_tMemberCount = 5;
static_assert(sizeof(AnimParamVectorType_t) == sizeof(uint32_t), "AnimParamVectorType_t width");

enum class AnimScriptType : int32_t {
    ANIMSCRIPT_TYPE_INVALID = -1,
    ANIMSCRIPT_FUSE_GENERAL = 0,
    ANIMSCRIPT_FUSE_STATEMACHINE = 1,
};
inline constexpr size_t kAnimScriptTypeMemberCount = 3;
static_assert(sizeof(AnimScriptType) == sizeof(int32_t), "AnimScriptType width");

enum class AnimValueSource : uint32_t {
    MoveHeading = 0,
    MoveSpeed = 1,
    ForwardSpeed = 2,
    StrafeSpeed = 3,
    FacingHeading = 4,
    LookHeading = 5,
    LookHeadingNormalized = 6,
    LookPitch = 7,
    LookDistance = 8,
    Parameter = 9,
    WayPointHeading = 10,
    WayPointDistance = 11,
    BoundaryRadius = 12,
    TargetMoveHeading = 13,
    TargetMoveSpeed = 14,
    AccelerationHeading = 15,
    AccelerationSpeed = 16,
    SlopeHeading = 17,
    SlopeAngle = 18,
    SlopePitch = 19,
    SlopeYaw = 20,
    GoalDistance = 21,
    AccelerationLeftRight = 22,
    AccelerationFrontBack = 23,
    RootMotionSpeed = 24,
    RootMotionTurnSpeed = 25,
    MoveHeadingRelativeToLookHeading = 26,
    MaxMoveSpeed = 27,
    FingerCurl_Thumb = 28,
    FingerCurl_Index = 29,
    FingerCurl_Middle = 30,
    FingerCurl_Ring = 31,
    FingerCurl_Pinky = 32,
    FingerSplay_Thumb_Index = 33,
    FingerSplay_Index_Middle = 34,
    FingerSplay_Middle_Ring = 35,
    FingerSplay_Ring_Pinky = 36,
};
inline constexpr size_t kAnimValueSourceMemberCount = 37;
static_assert(sizeof(AnimValueSource) == sizeof(uint32_t), "AnimValueSource width");

enum class AnimVectorSource : uint32_t {
    MoveDirection = 0,
    FacingPosition = 1,
    LookDirection = 2,
    VectorParameter = 3,
    WayPointDirection = 4,
    Acceleration = 5,
    SlopeNormal = 6,
    SlopeNormal_WorldSpace = 7,
    LookTarget = 8,
    LookTarget_WorldSpace = 9,
    WayPointPosition = 10,
    GoalPosition = 11,
    RootMotionVelocity = 12,
    ManualTarget_WorldSpace = 13,
};
inline constexpr size_t kAnimVectorSourceMemberCount = 14;
static_assert(sizeof(AnimVectorSource) == sizeof(uint32_t), "AnimVectorSource width");

enum class AnimationProcessingType_t : uint32_t {
    ANIMATION_PROCESSING_SERVER_SIMULATION = 0,
    ANIMATION_PROCESSING_CLIENT_SIMULATION = 1,
    ANIMATION_PROCESSING_CLIENT_PREDICTION = 2,
    ANIMATION_PROCESSING_CLIENT_INTERPOLATION = 3,
    ANIMATION_PROCESSING_CLIENT_RENDER = 4,
    ANIMATION_PROCESSING_MAX = 5,
};
inline constexpr size_t kAnimationProcessingType_tMemberCount = 6;
static_assert(sizeof(AnimationProcessingType_t) == sizeof(uint32_t), "AnimationProcessingType_t width");

enum class AnimationSnapshotType_t : uint32_t {
    ANIMATION_SNAPSHOT_SERVER_SIMULATION = 0,
    ANIMATION_SNAPSHOT_CLIENT_SIMULATION = 1,
    ANIMATION_SNAPSHOT_CLIENT_PREDICTION = 2,
    ANIMATION_SNAPSHOT_CLIENT_INTERPOLATION = 3,
    ANIMATION_SNAPSHOT_CLIENT_RENDER = 4,
    ANIMATION_SNAPSHOT_FINAL_COMPOSITE = 5,
    ANIMATION_SNAPSHOT_MAX = 6,
};
inline constexpr size_t kAnimationSnapshotType_tMemberCount = 7;
static_assert(sizeof(AnimationSnapshotType_t) == sizeof(uint32_t), "AnimationSnapshotType_t width");

enum class AnimationType_t : uint32_t {
    ANIMATION_TYPE_FIXED_RATE = 0,
    ANIMATION_TYPE_FIT_LIFETIME = 1,
    ANIMATION_TYPE_MANUAL_FRAMES = 2,
};
inline constexpr size_t kAnimationType_tMemberCount = 3;
static_assert(sizeof(AnimationType_t) == sizeof(uint32_t), "AnimationType_t width");

enum class BinaryNodeChildOption : uint32_t {
    Child1 = 0,
    Child2 = 1,
};
inline constexpr size_t kBinaryNodeChildOptionMemberCount = 2;
static_assert(sizeof(BinaryNodeChildOption) == sizeof(uint32_t), "BinaryNodeChildOption width");

enum class BinaryNodeTiming : uint32_t {
    UseChild1 = 0,
    UseChild2 = 1,
    SyncChildren = 2,
};
inline constexpr size_t kBinaryNodeTimingMemberCount = 3;
static_assert(sizeof(BinaryNodeTiming) == sizeof(uint32_t), "BinaryNodeTiming width");

enum class Blend2DMode : uint32_t {
    Blend2DMode_General = 0,
    Blend2DMode_Directional = 1,
};
inline constexpr size_t kBlend2DModeMemberCount = 2;
static_assert(sizeof(Blend2DMode) == sizeof(uint32_t), "Blend2DMode width");

enum class BlendKeyType : uint32_t {
    BlendKey_UserValue = 0,
    BlendKey_Velocity = 1,
    BlendKey_Distance = 2,
    BlendKey_RemainingDistance = 3,
};
inline constexpr size_t kBlendKeyTypeMemberCount = 4;
static_assert(sizeof(BlendKeyType) == sizeof(uint32_t), "BlendKeyType width");

enum class BoneMaskBlendSpace : uint32_t {
    BlendSpace_Parent = 0,
    BlendSpace_Model = 1,
    BlendSpace_Model_RotationOnly = 2,
    BlendSpace_Model_TranslationOnly = 3,
};
inline constexpr size_t kBoneMaskBlendSpaceMemberCount = 4;
static_assert(sizeof(BoneMaskBlendSpace) == sizeof(uint32_t), "BoneMaskBlendSpace width");

enum class BoneTransformSpace_t : int32_t {
    BoneTransformSpace_Invalid = -1,
    BoneTransformSpace_Parent = 0,
    BoneTransformSpace_Model = 1,
    BoneTransformSpace_World = 2,
};
inline constexpr size_t kBoneTransformSpace_tMemberCount = 4;
static_assert(sizeof(BoneTransformSpace_t) == sizeof(int32_t), "BoneTransformSpace_t width");

enum class CAnimationGraphVisualizerPrimitiveType : uint32_t {
    ANIMATIONGRAPHVISUALIZERPRIMITIVETYPE_Text = 0,
    ANIMATIONGRAPHVISUALIZERPRIMITIVETYPE_Sphere = 1,
    ANIMATIONGRAPHVISUALIZERPRIMITIVETYPE_Line = 2,
    ANIMATIONGRAPHVISUALIZERPRIMITIVETYPE_Pie = 3,
    ANIMATIONGRAPHVISUALIZERPRIMITIVETYPE_Axis = 4,
};
inline constexpr size_t kCAnimationGraphVisualizerPrimitiveTypeMemberCount = 5;
static_assert(sizeof(CAnimationGraphVisualizerPrimitiveType) == sizeof(uint32_t), "CAnimationGraphVisualizerPrimitiveType width");

enum class CNmClothEvent_Type_t : uint32_t {
    Stiffen = 0,
    Effect = 1,
};
inline constexpr size_t kCNmClothEvent_Type_tMemberCount = 2;
static_assert(sizeof(CNmClothEvent_Type_t) == sizeof(uint32_t), "CNmClothEvent_Type_t width");

enum class CNmCurrentSyncEventNode_InfoType_t : uint32_t {
    IndexAndPercentage = 0,
    IndexOnly = 1,
    PercentageOnly = 2,
};
inline constexpr size_t kCNmCurrentSyncEventNode_InfoType_tMemberCount = 3;
static_assert(sizeof(CNmCurrentSyncEventNode_InfoType_t) == sizeof(uint32_t), "CNmCurrentSyncEventNode_InfoType_t width");

enum class CNmEventRelevance_t : uint32_t {
    ClientOnly = 0,
    ServerOnly = 1,
    ClientAndServer = 2,
};
inline constexpr size_t kCNmEventRelevance_tMemberCount = 3;
static_assert(sizeof(CNmEventRelevance_t) == sizeof(uint32_t), "CNmEventRelevance_t width");

enum class CNmEventTargetEntity_t : uint32_t {
    Self = 0,
    Weapon = 1,
    HeldItem = 2,
    Custom = 3,
};
inline constexpr size_t kCNmEventTargetEntity_tMemberCount = 4;
static_assert(sizeof(CNmEventTargetEntity_t) == sizeof(uint32_t), "CNmEventTargetEntity_t width");

enum class CNmFloatAngleMathNode_Operation_t : uint32_t {
    ClampTo180 = 0,
    ClampTo360 = 1,
    FlipHemisphere = 2,
    FlipHemisphereNegate = 3,
};
inline constexpr size_t kCNmFloatAngleMathNode_Operation_tMemberCount = 4;
static_assert(sizeof(CNmFloatAngleMathNode_Operation_t) == sizeof(uint32_t), "CNmFloatAngleMathNode_Operation_t width");

enum class CNmFloatComparisonNode_Comparison_t : uint32_t {
    GreaterThanEqual = 0,
    LessThanEqual = 1,
    NearEqual = 2,
    GreaterThan = 3,
    LessThan = 4,
};
inline constexpr size_t kCNmFloatComparisonNode_Comparison_tMemberCount = 5;
static_assert(sizeof(CNmFloatComparisonNode_Comparison_t) == sizeof(uint32_t), "CNmFloatComparisonNode_Comparison_t width");

enum class CNmFloatMathNode_Operator_t : uint32_t {
    Add = 0,
    Sub = 1,
    Mul = 2,
    Div = 3,
    Mod = 4,
    Abs = 5,
    Negate = 6,
    Floor = 7,
    Ceiling = 8,
    IntegerPart = 9,
    FractionalPart = 10,
    InverseFractionalPart = 11,
};
inline constexpr size_t kCNmFloatMathNode_Operator_tMemberCount = 12;
static_assert(sizeof(CNmFloatMathNode_Operator_t) == sizeof(uint32_t), "CNmFloatMathNode_Operator_t width");

enum class CNmIDComparisonNode_Comparison_t : uint32_t {
    Matches = 0,
    DoesntMatch = 1,
};
inline constexpr size_t kCNmIDComparisonNode_Comparison_tMemberCount = 2;
static_assert(sizeof(CNmIDComparisonNode_Comparison_t) == sizeof(uint32_t), "CNmIDComparisonNode_Comparison_t width");

enum class CNmOrientationWarpNode_AlignmentMode_t : uint32_t {
    MovementDirection = 0,
    AnimationEndFacing = 1,
};
inline constexpr size_t kCNmOrientationWarpNode_AlignmentMode_tMemberCount = 2;
static_assert(sizeof(CNmOrientationWarpNode_AlignmentMode_t) == sizeof(uint32_t), "CNmOrientationWarpNode_AlignmentMode_t width");

enum class CNmParticleEvent_Type_t : uint32_t {
    Create = 0,
    Create_CFG = 1,
};
inline constexpr size_t kCNmParticleEvent_Type_tMemberCount = 2;
static_assert(sizeof(CNmParticleEvent_Type_t) == sizeof(uint32_t), "CNmParticleEvent_Type_t width");

enum class CNmRootMotionData_SamplingMode_t : uint32_t {
    Delta = 0,
    WorldSpace = 1,
};
inline constexpr size_t kCNmRootMotionData_SamplingMode_tMemberCount = 2;
static_assert(sizeof(CNmRootMotionData_SamplingMode_t) == sizeof(uint32_t), "CNmRootMotionData_SamplingMode_t width");

enum class CNmRootMotionOverrideNode_OverrideFlags_t : uint32_t {
    AllowMoveX = 0,
    AllowMoveY = 1,
    AllowMoveZ = 2,
    AllowFacingPitch = 3,
    ListenForEvents = 4,
};
inline constexpr size_t kCNmRootMotionOverrideNode_OverrideFlags_tMemberCount = 5;
static_assert(sizeof(CNmRootMotionOverrideNode_OverrideFlags_t) == sizeof(uint32_t), "CNmRootMotionOverrideNode_OverrideFlags_t width");

enum class CNmSoundEventBase_Position_t : uint32_t {
    None = 0,
    World = 1,
    EntityPos = 2,
    EntityEyePos = 3,
    EntityAttachment = 4,
};
inline constexpr size_t kCNmSoundEventBase_Position_tMemberCount = 5;
static_assert(sizeof(CNmSoundEventBase_Position_t) == sizeof(uint32_t), "CNmSoundEventBase_Position_t width");

enum class CNmStateNode_TimedEvent_t_Comparison_t : uint32_t {
    LessThanEqual = 0,
    GreaterThanEqual = 1,
};
inline constexpr size_t kCNmStateNode_TimedEvent_t_Comparison_tMemberCount = 2;
static_assert(sizeof(CNmStateNode_TimedEvent_t_Comparison_t) == sizeof(uint32_t), "CNmStateNode_TimedEvent_t_Comparison_t width");

enum class CNmSyncEventIndexConditionNode_TriggerMode_t : uint32_t {
    ExactlyAtEventIndex = 0,
    GreaterThanEqualToEventIndex = 1,
};
inline constexpr size_t kCNmSyncEventIndexConditionNode_TriggerMode_tMemberCount = 2;
static_assert(sizeof(CNmSyncEventIndexConditionNode_TriggerMode_t) == sizeof(uint32_t), "CNmSyncEventIndexConditionNode_TriggerMode_t width");

enum class CNmTargetInfoNode_Info_t : uint32_t {
    AngleHorizontal = 0,
    AngleVertical = 1,
    Distance = 2,
    DistanceHorizontalOnly = 3,
    DistanceVerticalOnly = 4,
    DeltaOrientationX = 5,
    DeltaOrientationY = 6,
    DeltaOrientationZ = 7,
};
inline constexpr size_t kCNmTargetInfoNode_Info_tMemberCount = 8;
static_assert(sizeof(CNmTargetInfoNode_Info_t) == sizeof(uint32_t), "CNmTargetInfoNode_Info_t width");

enum class CNmTargetWarpNode_TargetUpdateRule_t : uint32_t {
    None = 0,
    Recalculate = 1,
    Offset = 2,
    RecalculateOrOffset = 3,
};
inline constexpr size_t kCNmTargetWarpNode_TargetUpdateRule_tMemberCount = 4;
static_assert(sizeof(CNmTargetWarpNode_TargetUpdateRule_t) == sizeof(uint32_t), "CNmTargetWarpNode_TargetUpdateRule_t width");

enum class CNmTimeConditionNode_ComparisonType_t : uint32_t {
    PercentageThroughState = 0,
    PercentageThroughSyncEvent = 1,
    ElapsedTime = 2,
};
inline constexpr size_t kCNmTimeConditionNode_ComparisonType_tMemberCount = 3;
static_assert(sizeof(CNmTimeConditionNode_ComparisonType_t) == sizeof(uint32_t), "CNmTimeConditionNode_ComparisonType_t width");

enum class CNmTimeConditionNode_Operator_t : uint32_t {
    LessThan = 0,
    LessThanEqual = 1,
    GreaterThan = 2,
    GreaterThanEqual = 3,
};
inline constexpr size_t kCNmTimeConditionNode_Operator_tMemberCount = 4;
static_assert(sizeof(CNmTimeConditionNode_Operator_t) == sizeof(uint32_t), "CNmTimeConditionNode_Operator_t width");

enum class CNmTransitionNode_TransitionOptions_t : uint32_t {
    None = 0,
    ClampDuration = 1,
    Synchronized = 2,
    MatchSourceTime = 3,
    MatchSyncEventIndex = 4,
    MatchSyncEventID = 5,
    MatchSyncEventPercentage = 6,
    PreferClosestSyncEventID = 7,
    MatchTimeInSeconds = 8,
    OffsetTimeInSeconds = 9,
};
inline constexpr size_t kCNmTransitionNode_TransitionOptions_tMemberCount = 10;
static_assert(sizeof(CNmTransitionNode_TransitionOptions_t) == sizeof(uint32_t), "CNmTransitionNode_TransitionOptions_t width");

enum class CNmVectorInfoNode_Info_t : uint32_t {
    X = 0,
    Y = 1,
    Z = 2,
    Length = 3,
    AngleHorizontal = 4,
    AngleVertical = 5,
};
inline constexpr size_t kCNmVectorInfoNode_Info_tMemberCount = 6;
static_assert(sizeof(CNmVectorInfoNode_Info_t) == sizeof(uint32_t), "CNmVectorInfoNode_Info_t width");

enum class ChoiceBlendMethod : uint32_t {
    SingleBlendTime = 0,
    PerChoiceBlendTimes = 1,
};
inline constexpr size_t kChoiceBlendMethodMemberCount = 2;
static_assert(sizeof(ChoiceBlendMethod) == sizeof(uint32_t), "ChoiceBlendMethod width");

enum class ChoiceChangeMethod : uint32_t {
    OnReset = 0,
    OnCycleEnd = 1,
    OnResetOrCycleEnd = 2,
};
inline constexpr size_t kChoiceChangeMethodMemberCount = 3;
static_assert(sizeof(ChoiceChangeMethod) == sizeof(uint32_t), "ChoiceChangeMethod width");

enum class ChoiceMethod : uint32_t {
    WeightedRandom = 0,
    WeightedRandomNoRepeat = 1,
    Iterate = 2,
    IterateRandom = 3,
};
inline constexpr size_t kChoiceMethodMemberCount = 4;
static_assert(sizeof(ChoiceMethod) == sizeof(uint32_t), "ChoiceMethod width");

enum class DampingSpeedFunction : uint32_t {
    NoDamping = 0,
    Constant = 1,
    Spring = 2,
    AsymmetricSpring = 3,
};
inline constexpr size_t kDampingSpeedFunctionMemberCount = 4;
static_assert(sizeof(DampingSpeedFunction) == sizeof(uint32_t), "DampingSpeedFunction width");

enum class EDemoBoneSelectionMode : uint32_t {
    CaptureAllBones = 0,
    CaptureSelectedBones = 1,
};
inline constexpr size_t kEDemoBoneSelectionModeMemberCount = 2;
static_assert(sizeof(EDemoBoneSelectionMode) == sizeof(uint32_t), "EDemoBoneSelectionMode width");

enum class EIKEndEffectorRotationFixUpMode : uint32_t {
    None = 0,
    MatchTargetOrientation = 1,
    LookAtTargetForward = 2,
    MaintainParentOrientation = 3,
    Count = 4,
};
inline constexpr size_t kEIKEndEffectorRotationFixUpModeMemberCount = 5;
static_assert(sizeof(EIKEndEffectorRotationFixUpMode) == sizeof(uint32_t), "EIKEndEffectorRotationFixUpMode width");

enum class FacingMode : uint32_t {
    FacingMode_Invalid = 0,
    FacingMode_Manual = 1,
    FacingMode_Path = 2,
    FacingMode_LookTarget = 3,
    FacingMode_ManualPosition = 4,
};
inline constexpr size_t kFacingModeMemberCount = 5;
static_assert(sizeof(FacingMode) == sizeof(uint32_t), "FacingMode width");

enum class FieldNetworkOption : uint32_t {
    Auto = 0,
    ForceEnable = 1,
    ForceDisable = 2,
};
inline constexpr size_t kFieldNetworkOptionMemberCount = 3;
static_assert(sizeof(FieldNetworkOption) == sizeof(uint32_t), "FieldNetworkOption width");

enum class FlexOpCode_t : uint32_t {
    FLEX_OP_CONST = 1,
    FLEX_OP_FETCH1 = 2,
    FLEX_OP_FETCH2 = 3,
    FLEX_OP_ADD = 4,
    FLEX_OP_SUB = 5,
    FLEX_OP_MUL = 6,
    FLEX_OP_DIV = 7,
    FLEX_OP_NEG = 8,
    FLEX_OP_EXP = 9,
    FLEX_OP_OPEN = 10,
    FLEX_OP_CLOSE = 11,
    FLEX_OP_COMMA = 12,
    FLEX_OP_MAX = 13,
    FLEX_OP_MIN = 14,
    FLEX_OP_2WAY_0 = 15,
    FLEX_OP_2WAY_1 = 16,
    FLEX_OP_NWAY = 17,
    FLEX_OP_COMBO = 18,
    FLEX_OP_DOMINATE = 19,
    FLEX_OP_DME_LOWER_EYELID = 20,
    FLEX_OP_DME_UPPER_EYELID = 21,
    FLEX_OP_SQRT = 22,
    FLEX_OP_REMAPVALCLAMPED = 23,
    FLEX_OP_SIN = 24,
    FLEX_OP_COS = 25,
    FLEX_OP_ABS = 26,
};
inline constexpr size_t kFlexOpCode_tMemberCount = 26;
static_assert(sizeof(FlexOpCode_t) == sizeof(uint32_t), "FlexOpCode_t width");

enum class FootFallTagFoot_t : uint32_t {
    FOOT1 = 0,
    FOOT2 = 1,
    FOOT3 = 2,
    FOOT4 = 3,
    FOOT5 = 4,
    FOOT6 = 5,
    FOOT7 = 6,
    FOOT8 = 7,
};
inline constexpr size_t kFootFallTagFoot_tMemberCount = 8;
static_assert(sizeof(FootFallTagFoot_t) == sizeof(uint32_t), "FootFallTagFoot_t width");

enum class FootLockSubVisualization : uint32_t {
    FOOTLOCKSUBVISUALIZATION_ReachabilityAnalysis = 0,
    FOOTLOCKSUBVISUALIZATION_IKSolve = 1,
};
inline constexpr size_t kFootLockSubVisualizationMemberCount = 2;
static_assert(sizeof(FootLockSubVisualization) == sizeof(uint32_t), "FootLockSubVisualization width");

enum class FootPinningTimingSource : uint32_t {
    FootMotion = 0,
    Tag = 1,
    Parameter = 2,
};
inline constexpr size_t kFootPinningTimingSourceMemberCount = 3;
static_assert(sizeof(FootPinningTimingSource) == sizeof(uint32_t), "FootPinningTimingSource width");

enum class FootstepJumpPhase_t : uint32_t {
    Unknown = 0,
    NotJumping = 1,
    Jumping = 2,
    Landing = 4,
};
inline constexpr size_t kFootstepJumpPhase_tMemberCount = 4;
static_assert(sizeof(FootstepJumpPhase_t) == sizeof(uint32_t), "FootstepJumpPhase_t width");

enum class FootstepLandedFootSoundType_t : uint32_t {
    FOOTSOUND_Left = 0,
    FOOTSOUND_Right = 1,
    FOOTSOUND_UseOverrideSound = 2,
};
inline constexpr size_t kFootstepLandedFootSoundType_tMemberCount = 3;
static_assert(sizeof(FootstepLandedFootSoundType_t) == sizeof(uint32_t), "FootstepLandedFootSoundType_t width");

enum class GPUParticleCollisionMode_t : uint32_t {
    PARTICLE_GPU_COLLISION_MODE_RT = 0,
    PARTICLE_GPU_COLLISION_MODE_DEPTH = 1,
    PARTICLE_GPU_COLLISION_MODE_HYBRID = 2,
};
inline constexpr size_t kGPUParticleCollisionMode_tMemberCount = 3;
static_assert(sizeof(GPUParticleCollisionMode_t) == sizeof(uint32_t), "GPUParticleCollisionMode_t width");

enum class HandshakeTagState_t : uint32_t {
    eInactive = 0,
    eActive = 1,
    eMomentarilyInactive = 2,
};
inline constexpr size_t kHandshakeTagState_tMemberCount = 3;
static_assert(sizeof(HandshakeTagState_t) == sizeof(uint32_t), "HandshakeTagState_t width");

enum class HandshakeTagType_t : int32_t {
    eInvalid = -1,
    eTask = 0,
    eMovement = 1,
    eCount = 2,
};
inline constexpr size_t kHandshakeTagType_tMemberCount = 4;
static_assert(sizeof(HandshakeTagType_t) == sizeof(int32_t), "HandshakeTagType_t width");

enum class IKChannelMode : uint32_t {
    TwoBone = 0,
    TwoBone_Translate = 1,
    OneBone = 2,
    OneBone_Translate = 3,
};
inline constexpr size_t kIKChannelModeMemberCount = 4;
static_assert(sizeof(IKChannelMode) == sizeof(uint32_t), "IKChannelMode width");

enum class IKSolverType : uint32_t {
    IKSOLVER_Perlin = 0,
    IKSOLVER_TwoBone = 1,
    IKSOLVER_Fabrik = 2,
    IKSOLVER_DogLeg3Bone = 3,
    IKSOLVER_CCD = 4,
    IKSOLVER_COUNT = 5,
};
inline constexpr size_t kIKSolverTypeMemberCount = 6;
static_assert(sizeof(IKSolverType) == sizeof(uint32_t), "IKSolverType width");

enum class IKTargetCoordinateSystem : uint32_t {
    IKTARGETCOORDINATESYSTEM_WorldSpace = 0,
    IKTARGETCOORDINATESYSTEM_ModelSpace = 1,
    IKTARGETCOORDINATESYSTEM_COUNT = 2,
};
inline constexpr size_t kIKTargetCoordinateSystemMemberCount = 3;
static_assert(sizeof(IKTargetCoordinateSystem) == sizeof(uint32_t), "IKTargetCoordinateSystem width");

enum class IKTargetSource : uint32_t {
    IKTARGETSOURCE_Bone = 0,
    IKTARGETSOURCE_AnimgraphParameter = 1,
    IKTARGETSOURCE_COUNT = 2,
};
inline constexpr size_t kIKTargetSourceMemberCount = 3;
static_assert(sizeof(IKTargetSource) == sizeof(uint32_t), "IKTargetSource width");

enum class IkEndEffectorType : uint32_t {
    IkEndEffector_Attachment = 0,
    IkEndEffector_Bone = 1,
};
inline constexpr size_t kIkEndEffectorTypeMemberCount = 2;
static_assert(sizeof(IkEndEffectorType) == sizeof(uint32_t), "IkEndEffectorType width");

enum class IkTargetType : uint32_t {
    IkTarget_Attachment = 0,
    IkTarget_Bone = 1,
    IkTarget_Parameter_ModelSpace = 2,
    IkTarget_Parameter_WorldSpace = 3,
};
inline constexpr size_t kIkTargetTypeMemberCount = 4;
static_assert(sizeof(IkTargetType) == sizeof(uint32_t), "IkTargetType width");

enum class JiggleBoneSimSpace : uint32_t {
    SimSpace_Local = 0,
    SimSpace_Model = 1,
    SimSpace_World = 2,
};
inline constexpr size_t kJiggleBoneSimSpaceMemberCount = 3;
static_assert(sizeof(JiggleBoneSimSpace) == sizeof(uint32_t), "JiggleBoneSimSpace width");

enum class JumpCorrectionMethod : uint32_t {
    ScaleMotion = 0,
    AddCorrectionDelta = 1,
};
inline constexpr size_t kJumpCorrectionMethodMemberCount = 2;
static_assert(sizeof(JumpCorrectionMethod) == sizeof(uint32_t), "JumpCorrectionMethod width");

enum class LinearRootMotionBlendMode_t : uint32_t {
    LERP = 0,
    NLERP = 1,
    SLERP = 2,
};
inline constexpr size_t kLinearRootMotionBlendMode_tMemberCount = 3;
static_assert(sizeof(LinearRootMotionBlendMode_t) == sizeof(uint32_t), "LinearRootMotionBlendMode_t width");

enum class MatterialAttributeTagType_t : uint32_t {
    MATERIAL_ATTRIBUTE_TAG_VALUE = 0,
    MATERIAL_ATTRIBUTE_TAG_COLOR = 1,
};
inline constexpr size_t kMatterialAttributeTagType_tMemberCount = 2;
static_assert(sizeof(MatterialAttributeTagType_t) == sizeof(uint32_t), "MatterialAttributeTagType_t width");

enum class MeshDrawPrimitiveFlags_t : uint32_t {
    MESH_DRAW_FLAGS_NONE = 0,
    MESH_DRAW_FLAGS_USE_SHADOW_FAST_PATH = 1,
    MESH_DRAW_FLAGS_USE_COMPRESSED_NORMAL_TANGENT = 2,
    MESH_DRAW_INPUT_LAYOUT_IS_NOT_MATCHED_TO_MATERIAL = 8,
    MESH_DRAW_FLAGS_USE_COMPRESSED_PER_VERTEX_LIGHTING = 16,
    MESH_DRAW_FLAGS_USE_UNCOMPRESSED_PER_VERTEX_LIGHTING = 32,
    MESH_DRAW_FLAGS_CAN_BATCH_WITH_DYNAMIC_SHADER_CONSTANTS = 64,
    MESH_DRAW_FLAGS_DRAW_LAST = 128,
};
inline constexpr size_t kMeshDrawPrimitiveFlags_tMemberCount = 8;
static_assert(sizeof(MeshDrawPrimitiveFlags_t) == sizeof(uint32_t), "MeshDrawPrimitiveFlags_t width");

enum class ModelBoneFlexComponent_t : int32_t {
    MODEL_BONE_FLEX_INVALID = -1,
    MODEL_BONE_FLEX_TX = 0,
    MODEL_BONE_FLEX_TY = 1,
    MODEL_BONE_FLEX_TZ = 2,
};
inline constexpr size_t kModelBoneFlexComponent_tMemberCount = 4;
static_assert(sizeof(ModelBoneFlexComponent_t) == sizeof(int32_t), "ModelBoneFlexComponent_t width");

enum class ModelConfigAttachmentType_t : int32_t {
    MODEL_CONFIG_ATTACHMENT_INVALID = -1,
    MODEL_CONFIG_ATTACHMENT_BONE_OR_ATTACHMENT = 0,
    MODEL_CONFIG_ATTACHMENT_ROOT_RELATIVE = 1,
    MODEL_CONFIG_ATTACHMENT_BONEMERGE = 2,
    MODEL_CONFIG_ATTACHMENT_COUNT = 3,
};
inline constexpr size_t kModelConfigAttachmentType_tMemberCount = 5;
static_assert(sizeof(ModelConfigAttachmentType_t) == sizeof(int32_t), "ModelConfigAttachmentType_t width");

enum class ModelMeshBufferUsage_t : uint32_t {
    MESH_BUFFER_USAGE_NONE = 0,
    MESH_BUFFER_USAGE_VB = 1,
    MESH_BUFFER_USAGE_IB = 2,
    MESH_BUFFER_USAGE_ADJACENCY = 4,
    MESH_BUFFER_USAGE_MESHLET_TRIS = 8,
    MESH_BUFFER_USAGE_RT_PROXY = 16,
    MESH_BUFFER_USAGE_VERTEX_ALBEDO = 32,
    MESH_BUFFER_USAGE_VERTEX_EMISSIVE = 64,
    MESH_BUFFER_USAGE_MESHLETS = 128,
    MESH_BUFFER_USAGE_ALIAS_TABLE = 256,
};
inline constexpr size_t kModelMeshBufferUsage_tMemberCount = 10;
static_assert(sizeof(ModelMeshBufferUsage_t) == sizeof(uint32_t), "ModelMeshBufferUsage_t width");

enum class ModelSkeletonData_t_BoneFlags_t : uint32_t {
    FLAG_NO_BONE_FLAGS = 0,
    FLAG_BONEFLEXDRIVER = 4,
    FLAG_CLOTH = 8,
    FLAG_PHYSICS = 16,
    FLAG_ATTACHMENT = 32,
    FLAG_ANIMATION = 64,
    FLAG_MESH = 128,
    FLAG_HITBOX = 256,
    FLAG_BONE_USED_BY_VERTEX_LOD0 = 1024,
    FLAG_BONE_USED_BY_VERTEX_LOD1 = 2048,
    FLAG_BONE_USED_BY_VERTEX_LOD2 = 4096,
    FLAG_BONE_USED_BY_VERTEX_LOD3 = 8192,
    FLAG_BONE_USED_BY_VERTEX_LOD4 = 16384,
    FLAG_BONE_USED_BY_VERTEX_LOD5 = 32768,
    FLAG_BONE_USED_BY_VERTEX_LOD6 = 65536,
    FLAG_BONE_USED_BY_VERTEX_LOD7 = 131072,
    FLAG_BONE_MERGE_READ = 262144,
    FLAG_BONE_MERGE_WRITE = 524288,
    FLAG_ALL_BONE_FLAGS = 1048575,
    BLEND_PREALIGNED = 1048576,
    FLAG_RIGIDLENGTH = 2097152,
    FLAG_PROCEDURAL = 4194304,
};
inline constexpr size_t kModelSkeletonData_t_BoneFlags_tMemberCount = 22;
static_assert(sizeof(ModelSkeletonData_t_BoneFlags_t) == sizeof(uint32_t), "ModelSkeletonData_t_BoneFlags_t width");

enum class MoodType_t : uint32_t {
    eMoodType_Head = 0,
    eMoodType_Body = 1,
};
inline constexpr size_t kMoodType_tMemberCount = 2;
static_assert(sizeof(MoodType_t) == sizeof(uint32_t), "MoodType_t width");

enum class MorphBundleType_t : uint32_t {
    MORPH_BUNDLE_TYPE_NONE = 0,
    MORPH_BUNDLE_TYPE_POSITION_SPEED = 1,
    MORPH_BUNDLE_TYPE_NORMAL_WRINKLE = 2,
    MORPH_BUNDLE_TYPE_COUNT = 3,
};
inline constexpr size_t kMorphBundleType_tMemberCount = 4;
static_assert(sizeof(MorphBundleType_t) == sizeof(uint32_t), "MorphBundleType_t width");

enum class MorphFlexControllerRemapType_t : uint32_t {
    MORPH_FLEXCONTROLLER_REMAP_PASSTHRU = 0,
    MORPH_FLEXCONTROLLER_REMAP_2WAY = 1,
    MORPH_FLEXCONTROLLER_REMAP_NWAY = 2,
    MORPH_FLEXCONTROLLER_REMAP_EYELID = 3,
};
inline constexpr size_t kMorphFlexControllerRemapType_tMemberCount = 4;
static_assert(sizeof(MorphFlexControllerRemapType_t) == sizeof(uint32_t), "MorphFlexControllerRemapType_t width");

enum class MovementCapability_t : uint32_t {
    eStrafe = 0,
    eIdleTurn = 1,
    eStart = 2,
    eStop = 3,
    eInstantStop = 4,
    eShuffle = 5,
    ePlantedTurn = 6,
    eUseStartAsPlantedTurn = 7,
    eLean = 8,
    eTurnToStart = 9,
    eAim = 10,
    eForwardStopOnly = 11,
    eCount = 12,
};
inline constexpr size_t kMovementCapability_tMemberCount = 13;
static_assert(sizeof(MovementCapability_t) == sizeof(uint32_t), "MovementCapability_t width");

enum class NPCPhysicsHullType_t : uint32_t {
    eInvalid = 0,
    eGroundCapsule = 1,
    eCenteredCapsule = 2,
    eGenericCapsule = 3,
    eGroundBox = 4,
    eGroundCylinder = 5,
    eCenteredCylinder = 6,
};
inline constexpr size_t kNPCPhysicsHullType_tMemberCount = 7;
static_assert(sizeof(NPCPhysicsHullType_t) == sizeof(uint32_t), "NPCPhysicsHullType_t width");

enum class NmCachedValueMode_t : uint32_t {
    OnEntry = 0,
    OnExit = 1,
};
inline constexpr size_t kNmCachedValueMode_tMemberCount = 2;
static_assert(sizeof(NmCachedValueMode_t) == sizeof(uint32_t), "NmCachedValueMode_t width");

enum class NmEasingFunction_t : uint32_t {
    Linear = 0,
    Quad = 1,
    Cubic = 2,
    Quart = 3,
    Quint = 4,
    Sine = 5,
    Expo = 6,
    Circ = 7,
    Back = 8,
};
inline constexpr size_t kNmEasingFunction_tMemberCount = 9;
static_assert(sizeof(NmEasingFunction_t) == sizeof(uint32_t), "NmEasingFunction_t width");

enum class NmEasingOperation_t : uint32_t {
    Linear = 0,
    InQuad = 1,
    OutQuad = 2,
    InOutQuad = 3,
    InCubic = 4,
    OutCubic = 5,
    InOutCubic = 6,
    InQuart = 7,
    OutQuart = 8,
    InOutQuart = 9,
    InQuint = 10,
    OutQuint = 11,
    InOutQuint = 12,
    InSine = 13,
    OutSine = 14,
    InOutSine = 15,
    InExpo = 16,
    OutExpo = 17,
    InOutExpo = 18,
    InCirc = 19,
    OutCirc = 20,
    InOutCirc = 21,
    None = 22,
};
inline constexpr size_t kNmEasingOperation_tMemberCount = 23;
static_assert(sizeof(NmEasingOperation_t) == sizeof(uint32_t), "NmEasingOperation_t width");

enum class NmEventConditionRules_t : uint32_t {
    LimitSearchToSourceState = 0,
    IgnoreInactiveEvents = 1,
    PreferHighestWeight = 2,
    PreferHighestProgress = 3,
    OperatorOr = 4,
    OperatorAnd = 5,
    SearchOnlyGraphEvents = 6,
    SearchOnlyAnimEvents = 7,
    SearchBothGraphAndAnimEvents = 8,
};
inline constexpr size_t kNmEventConditionRules_tMemberCount = 9;
static_assert(sizeof(NmEventConditionRules_t) == sizeof(uint32_t), "NmEventConditionRules_t width");

enum class NmFollowBoneMode_t : uint32_t {
    RotationAndTranslation = 0,
    RotationOnly = 1,
    TranslationOnly = 2,
};
inline constexpr size_t kNmFollowBoneMode_tMemberCount = 3;
static_assert(sizeof(NmFollowBoneMode_t) == sizeof(uint32_t), "NmFollowBoneMode_t width");

enum class NmFootPhaseCondition_t : uint32_t {
    LeftFootDown = 0,
    LeftFootPassing = 1,
    LeftPhase = 4,
    RightFootDown = 2,
    RightFootPassing = 3,
    RightPhase = 5,
    None = 6,
};
inline constexpr size_t kNmFootPhaseCondition_tMemberCount = 7;
static_assert(sizeof(NmFootPhaseCondition_t) == sizeof(uint32_t), "NmFootPhaseCondition_t width");

enum class NmFootPhase_t : uint32_t {
    LeftFootDown = 0,
    RightFootPassing = 1,
    RightFootDown = 2,
    LeftFootPassing = 3,
    None = 4,
};
inline constexpr size_t kNmFootPhase_tMemberCount = 5;
static_assert(sizeof(NmFootPhase_t) == sizeof(uint32_t), "NmFootPhase_t width");

enum class NmFrameSnapEventMode_t : uint32_t {
    Floor = 0,
    Round = 1,
};
inline constexpr size_t kNmFrameSnapEventMode_tMemberCount = 2;
static_assert(sizeof(NmFrameSnapEventMode_t) == sizeof(uint32_t), "NmFrameSnapEventMode_t width");

enum class NmGraphDebugMode_t : uint32_t {
    Off = 0,
    On = 1,
};
inline constexpr size_t kNmGraphDebugMode_tMemberCount = 2;
static_assert(sizeof(NmGraphDebugMode_t) == sizeof(uint32_t), "NmGraphDebugMode_t width");

enum class NmGraphEventTypeCondition_t : uint32_t {
    Entry = 0,
    FullyInState = 1,
    Exit = 2,
    Timed = 3,
    Generic = 4,
    Any = 5,
};
inline constexpr size_t kNmGraphEventTypeCondition_tMemberCount = 6;
static_assert(sizeof(NmGraphEventTypeCondition_t) == sizeof(uint32_t), "NmGraphEventTypeCondition_t width");

enum class NmGraphValueType_t : uint32_t {
    Unknown = 0,
    Bool = 1,
    ID = 2,
    Float = 3,
    Vector = 4,
    Target = 5,
    BoneMask = 6,
    Pose = 7,
    Special = 8,
};
inline constexpr size_t kNmGraphValueType_tMemberCount = 9;
static_assert(sizeof(NmGraphValueType_t) == sizeof(uint32_t), "NmGraphValueType_t width");

enum class NmIKBlendMode_t : uint32_t {
    Effector = 0,
    Pose = 1,
};
inline constexpr size_t kNmIKBlendMode_tMemberCount = 2;
static_assert(sizeof(NmIKBlendMode_t) == sizeof(uint32_t), "NmIKBlendMode_t width");

enum class NmPoseBlendMode_t : uint32_t {
    Overlay = 0,
    Additive = 1,
    ModelSpace = 2,
};
inline constexpr size_t kNmPoseBlendMode_tMemberCount = 3;
static_assert(sizeof(NmPoseBlendMode_t) == sizeof(uint32_t), "NmPoseBlendMode_t width");

enum class NmRootMotionBlendMode_t : uint32_t {
    Blend = 0,
    Additive = 1,
    IgnoreSource = 2,
    IgnoreTarget = 3,
};
inline constexpr size_t kNmRootMotionBlendMode_tMemberCount = 4;
static_assert(sizeof(NmRootMotionBlendMode_t) == sizeof(uint32_t), "NmRootMotionBlendMode_t width");

enum class NmTargetWarpAlgorithm_t : uint32_t {
    Lerp = 0,
    Hermite = 1,
    HermiteFeaturePreserving = 2,
    Bezier = 3,
};
inline constexpr size_t kNmTargetWarpAlgorithm_tMemberCount = 4;
static_assert(sizeof(NmTargetWarpAlgorithm_t) == sizeof(uint32_t), "NmTargetWarpAlgorithm_t width");

enum class NmTargetWarpRule_t : uint32_t {
    WarpXY = 0,
    WarpZ = 1,
    WarpXYZ = 2,
    RotationOnly = 3,
    FixedSection = 4,
};
inline constexpr size_t kNmTargetWarpRule_tMemberCount = 5;
static_assert(sizeof(NmTargetWarpRule_t) == sizeof(uint32_t), "NmTargetWarpRule_t width");

enum class NmTransitionRuleCondition_t : uint32_t {
    AnyAllowed = 0,
    FullyAllowed = 1,
    ConditionallyAllowed = 2,
    Blocked = 3,
};
inline constexpr size_t kNmTransitionRuleCondition_tMemberCount = 4;
static_assert(sizeof(NmTransitionRuleCondition_t) == sizeof(uint32_t), "NmTransitionRuleCondition_t width");

enum class NmTransitionRule_t : uint32_t {
    AllowTransition = 0,
    ConditionallyAllowTransition = 1,
    BlockTransition = 2,
};
inline constexpr size_t kNmTransitionRule_tMemberCount = 3;
static_assert(sizeof(NmTransitionRule_t) == sizeof(uint32_t), "NmTransitionRule_t width");

enum class OrientationWarpMode_t : uint32_t {
    eInvalid = 0,
    eAngle = 1,
    eWorldPosition = 2,
};
inline constexpr size_t kOrientationWarpMode_tMemberCount = 3;
static_assert(sizeof(OrientationWarpMode_t) == sizeof(uint32_t), "OrientationWarpMode_t width");

enum class OrientationWarpRootMotionSource_t : uint32_t {
    eAnimationOrProcedural = 0,
    eAnimationOnly = 1,
    eProceduralOnly = 2,
};
inline constexpr size_t kOrientationWarpRootMotionSource_tMemberCount = 3;
static_assert(sizeof(OrientationWarpRootMotionSource_t) == sizeof(uint32_t), "OrientationWarpRootMotionSource_t width");

enum class OrientationWarpTargetOffsetMode_t : uint32_t {
    eLiteralValue = 0,
    eParameter = 1,
    eAnimationMovementHeading = 2,
    eAnimationMovementHeadingAtEnd = 3,
};
inline constexpr size_t kOrientationWarpTargetOffsetMode_tMemberCount = 4;
static_assert(sizeof(OrientationWarpTargetOffsetMode_t) == sizeof(uint32_t), "OrientationWarpTargetOffsetMode_t width");

enum class PFNoiseModifier_t : uint32_t {
    PF_NOISE_MODIFIER_NONE = 0,
    PF_NOISE_MODIFIER_LINES = 1,
    PF_NOISE_MODIFIER_CLUMPS = 2,
    PF_NOISE_MODIFIER_RINGS = 3,
};
inline constexpr size_t kPFNoiseModifier_tMemberCount = 4;
static_assert(sizeof(PFNoiseModifier_t) == sizeof(uint32_t), "PFNoiseModifier_t width");

enum class PFNoiseTurbulence_t : uint32_t {
    PF_NOISE_TURB_NONE = 0,
    PF_NOISE_TURB_HIGHLIGHT = 1,
    PF_NOISE_TURB_FEEDBACK = 2,
    PF_NOISE_TURB_LOOPY = 3,
    PF_NOISE_TURB_CONTRAST = 4,
    PF_NOISE_TURB_ALTERNATE = 5,
};
inline constexpr size_t kPFNoiseTurbulence_tMemberCount = 6;
static_assert(sizeof(PFNoiseTurbulence_t) == sizeof(uint32_t), "PFNoiseTurbulence_t width");

enum class PFNoiseType_t : uint32_t {
    PF_NOISE_TYPE_PERLIN = 0,
    PF_NOISE_TYPE_SIMPLEX = 1,
    PF_NOISE_TYPE_WORLEY = 2,
    PF_NOISE_TYPE_CURL = 3,
};
inline constexpr size_t kPFNoiseType_tMemberCount = 4;
static_assert(sizeof(PFNoiseType_t) == sizeof(uint32_t), "PFNoiseType_t width");

enum class ParticleAttachment_t : int32_t {
    PATTACH_INVALID = -1,
    PATTACH_ABSORIGIN = 0,
    PATTACH_ABSORIGIN_FOLLOW = 1,
    PATTACH_CUSTOMORIGIN = 2,
    PATTACH_CUSTOMORIGIN_FOLLOW = 3,
    PATTACH_POINT = 4,
    PATTACH_POINT_FOLLOW = 5,
    PATTACH_EYES_FOLLOW = 6,
    PATTACH_OVERHEAD_FOLLOW = 7,
    PATTACH_WORLDORIGIN = 8,
    PATTACH_ROOTBONE_FOLLOW = 9,
    PATTACH_RENDERORIGIN_FOLLOW = 10,
    PATTACH_MAIN_VIEW = 11,
    PATTACH_WATERWAKE = 12,
    PATTACH_CENTER_FOLLOW = 13,
    PATTACH_CUSTOM_GAME_STATE_1 = 14,
    PATTACH_HEALTHBAR = 15,
    MAX_PATTACH_TYPES = 16,
};
inline constexpr size_t kParticleAttachment_tMemberCount = 18;
static_assert(sizeof(ParticleAttachment_t) == sizeof(int32_t), "ParticleAttachment_t width");

enum class ParticleColorBlendMode_t : uint32_t {
    PARTICLEBLEND_DEFAULT = 0,
    PARTICLEBLEND_OVERLAY = 1,
    PARTICLEBLEND_DARKEN = 2,
    PARTICLEBLEND_LIGHTEN = 3,
    PARTICLEBLEND_MULTIPLY = 4,
};
inline constexpr size_t kParticleColorBlendMode_tMemberCount = 5;
static_assert(sizeof(ParticleColorBlendMode_t) == sizeof(uint32_t), "ParticleColorBlendMode_t width");

enum class ParticleColorBlendType_t : uint32_t {
    PARTICLE_COLOR_BLEND_MULTIPLY = 0,
    PARTICLE_COLOR_BLEND_MULTIPLY2X = 1,
    PARTICLE_COLOR_BLEND_DIVIDE = 2,
    PARTICLE_COLOR_BLEND_ADD = 3,
    PARTICLE_COLOR_BLEND_SUBTRACT = 4,
    PARTICLE_COLOR_BLEND_MOD2X = 5,
    PARTICLE_COLOR_BLEND_SCREEN = 6,
    PARTICLE_COLOR_BLEND_MAX = 7,
    PARTICLE_COLOR_BLEND_MIN = 8,
    PARTICLE_COLOR_BLEND_REPLACE = 9,
    PARTICLE_COLOR_BLEND_AVERAGE = 10,
    PARTICLE_COLOR_BLEND_NEGATE = 11,
    PARTICLE_COLOR_BLEND_LUMINANCE = 12,
};
inline constexpr size_t kParticleColorBlendType_tMemberCount = 13;
static_assert(sizeof(ParticleColorBlendType_t) == sizeof(uint32_t), "ParticleColorBlendType_t width");

enum class ParticleDirectionNoiseType_t : uint32_t {
    PARTICLE_DIR_NOISE_PERLIN = 0,
    PARTICLE_DIR_NOISE_CURL = 1,
    PARTICLE_DIR_NOISE_WORLEY_BASIC = 2,
};
inline constexpr size_t kParticleDirectionNoiseType_tMemberCount = 3;
static_assert(sizeof(ParticleDirectionNoiseType_t) == sizeof(uint32_t), "ParticleDirectionNoiseType_t width");

enum class ParticleFloatBiasType_t : int32_t {
    PF_BIAS_TYPE_INVALID = -1,
    PF_BIAS_TYPE_STANDARD = 0,
    PF_BIAS_TYPE_GAIN = 1,
    PF_BIAS_TYPE_EXPONENTIAL = 2,
    PF_BIAS_TYPE_COUNT = 3,
};
inline constexpr size_t kParticleFloatBiasType_tMemberCount = 5;
static_assert(sizeof(ParticleFloatBiasType_t) == sizeof(int32_t), "ParticleFloatBiasType_t width");

enum class ParticleFloatInputMode_t : int32_t {
    PF_INPUT_MODE_INVALID = -1,
    PF_INPUT_MODE_CLAMPED = 0,
    PF_INPUT_MODE_LOOPED = 1,
    PF_INPUT_MODE_COUNT = 2,
};
inline constexpr size_t kParticleFloatInputMode_tMemberCount = 4;
static_assert(sizeof(ParticleFloatInputMode_t) == sizeof(int32_t), "ParticleFloatInputMode_t width");

enum class ParticleFloatMapType_t : int32_t {
    PF_MAP_TYPE_INVALID = -1,
    PF_MAP_TYPE_DIRECT = 0,
    PF_MAP_TYPE_MULT = 1,
    PF_MAP_TYPE_REMAP = 2,
    PF_MAP_TYPE_REMAP_BIASED = 3,
    PF_MAP_TYPE_CURVE = 4,
    PF_MAP_TYPE_NOTCHED = 5,
    PF_MAP_TYPE_ROUND = 6,
    PF_MAP_TYPE_MIN = 7,
    PF_MAP_TYPE_MAX = 8,
    PF_MAP_TYPE_MOD = 9,
    PF_MAP_TYPE_COUNT = 10,
};
inline constexpr size_t kParticleFloatMapType_tMemberCount = 12;
static_assert(sizeof(ParticleFloatMapType_t) == sizeof(int32_t), "ParticleFloatMapType_t width");

enum class ParticleFloatRandomMode_t : int32_t {
    PF_RANDOM_MODE_INVALID = -1,
    PF_RANDOM_MODE_CONSTANT = 0,
    PF_RANDOM_MODE_VARYING = 1,
    PF_RANDOM_MODE_COUNT = 2,
};
inline constexpr size_t kParticleFloatRandomMode_tMemberCount = 4;
static_assert(sizeof(ParticleFloatRandomMode_t) == sizeof(int32_t), "ParticleFloatRandomMode_t width");

enum class ParticleFloatRoundType_t : int32_t {
    PF_ROUND_TYPE_INVALID = -1,
    PF_ROUND_TYPE_NEAREST = 0,
    PF_ROUND_TYPE_FLOOR = 1,
    PF_ROUND_TYPE_CEIL = 2,
    PF_ROUND_TYPE_COUNT = 3,
};
inline constexpr size_t kParticleFloatRoundType_tMemberCount = 5;
static_assert(sizeof(ParticleFloatRoundType_t) == sizeof(int32_t), "ParticleFloatRoundType_t width");

enum class ParticleFloatType_t : int32_t {
    PF_TYPE_INVALID = -1,
    PF_TYPE_LITERAL = 0,
    PF_TYPE_NAMED_VALUE = 1,
    PF_TYPE_RANDOM_UNIFORM = 2,
    PF_TYPE_RANDOM_BIASED = 3,
    PF_TYPE_COLLECTION_AGE = 4,
    PF_TYPE_ENDCAP_AGE = 5,
    PF_TYPE_CONTROL_POINT_COMPONENT = 6,
    PF_TYPE_CONTROL_POINT_CHANGE_AGE = 7,
    PF_TYPE_CONTROL_POINT_SPEED = 8,
    PF_TYPE_CONTROL_POINT_DISTANCE = 9,
    PF_TYPE_CONTROL_POINT_PLANE_DISTANCE = 10,
    PF_TYPE_PARTICLE_DETAIL_LEVEL = 11,
    PF_TYPE_CONCURRENT_DEF_COUNT = 12,
    PF_TYPE_CLOSEST_CAMERA_DISTANCE = 13,
    PF_TYPE_SNAPSHOT_COUNT = 14,
    PF_TYPE_SNAPSHOT_CHANGED = 15,
    PF_TYPE_CONTROL_POINT_IS_SET = 16,
    PF_TYPE_RENDERER_CAMERA_DISTANCE = 17,
    PF_TYPE_RENDERER_CAMERA_DOT_PRODUCT = 18,
    PF_TYPE_PARTICLE_NOISE = 19,
    PF_TYPE_PARTICLE_AGE = 20,
    PF_TYPE_PARTICLE_AGE_NORMALIZED = 21,
    PF_TYPE_PARTICLE_FLOAT = 22,
    PF_TYPE_PARTICLE_INITIAL_FLOAT = 23,
    PF_TYPE_PARTICLE_VECTOR_COMPONENT = 24,
    PF_TYPE_PARTICLE_INITIAL_VECTOR_COMPONENT = 25,
    PF_TYPE_PARTICLE_SPEED = 26,
    PF_TYPE_PARTICLE_NUMBER = 27,
    PF_TYPE_PARTICLE_NUMBER_NORMALIZED = 28,
    PF_TYPE_PARTICLE_ROPE_SEGMENT = 29,
    PF_TYPE_PARTICLE_ROPE_SEGMENT_NORMALIZED = 30,
    PF_TYPE_PARTICLE_SCREENSPACE_CAMERA_DISTANCE = 31,
    PF_TYPE_PARTICLE_SCREENSPACE_CAMERA_DOT_PRODUCT = 32,
    PF_TYPE_COUNT = 33,
};
inline constexpr size_t kParticleFloatType_tMemberCount = 35;
static_assert(sizeof(ParticleFloatType_t) == sizeof(int32_t), "ParticleFloatType_t width");

enum class ParticleModelType_t : uint32_t {
    PM_TYPE_INVALID = 0,
    PM_TYPE_NAMED_VALUE_MODEL = 1,
    PM_TYPE_NAMED_VALUE_EHANDLE = 2,
    PM_TYPE_CONTROL_POINT = 3,
    PM_TYPE_COUNT = 4,
};
inline constexpr size_t kParticleModelType_tMemberCount = 5;
static_assert(sizeof(ParticleModelType_t) == sizeof(uint32_t), "ParticleModelType_t width");

enum class ParticleSetMethod_t : uint32_t {
    PARTICLE_SET_REPLACE_VALUE = 0,
    PARTICLE_SET_SCALE_INITIAL_VALUE = 1,
    PARTICLE_SET_ADD_TO_INITIAL_VALUE = 2,
    PARTICLE_SET_RAMP_CURRENT_VALUE = 3,
    PARTICLE_SET_SCALE_CURRENT_VALUE = 4,
    PARTICLE_SET_ADD_TO_CURRENT_VALUE = 5,
};
inline constexpr size_t kParticleSetMethod_tMemberCount = 6;
static_assert(sizeof(ParticleSetMethod_t) == sizeof(uint32_t), "ParticleSetMethod_t width");

enum class ParticleTransformType_t : uint32_t {
    PT_TYPE_INVALID = 0,
    PT_TYPE_NAMED_VALUE = 1,
    PT_TYPE_CONTROL_POINT = 2,
    PT_TYPE_CONTROL_POINT_RANGE = 3,
    PT_TYPE_COUNT = 4,
};
inline constexpr size_t kParticleTransformType_tMemberCount = 5;
static_assert(sizeof(ParticleTransformType_t) == sizeof(uint32_t), "ParticleTransformType_t width");

enum class ParticleVecType_t : int32_t {
    PVEC_TYPE_INVALID = -1,
    PVEC_TYPE_LITERAL = 0,
    PVEC_TYPE_LITERAL_COLOR = 1,
    PVEC_TYPE_NAMED_VALUE = 2,
    PVEC_TYPE_PARTICLE_VECTOR = 3,
    PVEC_TYPE_PARTICLE_INITIAL_VECTOR = 4,
    PVEC_TYPE_PARTICLE_VELOCITY = 5,
    PVEC_TYPE_PARTICLE_GRAVITY = 6,
    PVEC_TYPE_CP_VALUE = 7,
    PVEC_TYPE_CP_RELATIVE_POSITION = 8,
    PVEC_TYPE_CP_RELATIVE_DIR = 9,
    PVEC_TYPE_CP_RELATIVE_RANDOM_DIR = 10,
    PVEC_TYPE_FLOAT_COMPONENTS = 11,
    PVEC_TYPE_FLOAT_INTERP_CLAMPED = 12,
    PVEC_TYPE_FLOAT_INTERP_OPEN = 13,
    PVEC_TYPE_FLOAT_INTERP_GRADIENT = 14,
    PVEC_TYPE_RANDOM_UNIFORM = 15,
    PVEC_TYPE_RANDOM_UNIFORM_OFFSET = 16,
    PVEC_TYPE_CP_DELTA = 17,
    PVEC_TYPE_CLOSEST_CAMERA_POSITION = 18,
    PVEC_TYPE_COUNT = 19,
};
inline constexpr size_t kParticleVecType_tMemberCount = 21;
static_assert(sizeof(ParticleVecType_t) == sizeof(int32_t), "ParticleVecType_t width");

enum class PermModelInfo_t_FlagEnum : uint32_t {
    FLAG_TRANSLUCENT = 1,
    FLAG_TRANSLUCENT_TWO_PASS = 2,
    FLAG_MODEL_IS_RUNTIME_COMBINED = 4,
    FLAG_SOURCE1_IMPORT = 8,
    FLAG_MODEL_PART_CHILD = 16,
    FLAG_NAV_GEN_NONE = 32,
    FLAG_NAV_GEN_HULL = 64,
    FLAG_NO_FORCED_FADE = 2048,
    FLAG_HAS_SKINNED_MESHES = 1024,
    FLAG_DO_NOT_CAST_SHADOWS = 131072,
    FLAG_FORCE_PHONEME_CROSSFADE = 4096,
    FLAG_NO_ANIM_EVENTS = 1048576,
    FLAG_ANIMATION_DRIVEN_FLEXES = 2097152,
    FLAG_IMPLICIT_BIND_POSE_SEQUENCE = 4194304,
    FLAG_MODEL_DOC = 8388608,
};
inline constexpr size_t kPermModelInfo_t_FlagEnumMemberCount = 15;
static_assert(sizeof(PermModelInfo_t_FlagEnum) == sizeof(uint32_t), "PermModelInfo_t_FlagEnum width");

enum class PoseType_t : uint32_t {
    POSETYPE_STATIC = 0,
    POSETYPE_DYNAMIC = 1,
    POSETYPE_INVALID = 255,
};
inline constexpr size_t kPoseType_tMemberCount = 3;
static_assert(sizeof(PoseType_t) == sizeof(uint32_t), "PoseType_t width");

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

enum class RagdollPoseControl : uint32_t {
    Absolute = 0,
};
inline constexpr size_t kRagdollPoseControlMemberCount = 1;
static_assert(sizeof(RagdollPoseControl) == sizeof(uint32_t), "RagdollPoseControl width");

enum class RenderMeshSlotType_t : int32_t {
    RENDERMESH_SLOT_INVALID = -1,
    RENDERMESH_SLOT_PER_VERTEX = 0,
    RENDERMESH_SLOT_PER_INSTANCE = 1,
};
inline constexpr size_t kRenderMeshSlotType_tMemberCount = 3;
static_assert(sizeof(RenderMeshSlotType_t) == sizeof(int32_t), "RenderMeshSlotType_t width");

enum class ResetCycleOption : uint32_t {
    Beginning = 0,
    SameCycleAsSource = 1,
    InverseSourceCycle = 2,
    FixedValue = 3,
    SameTimeAsSource = 4,
};
inline constexpr size_t kResetCycleOptionMemberCount = 5;
static_assert(sizeof(ResetCycleOption) == sizeof(uint32_t), "ResetCycleOption width");

enum class ScriptedHeldWeaponBehavior_t : int32_t {
    eInvalid = -1,
    eHolster = 0,
    eDeploy = 1,
    eDrop = 2,
};
inline constexpr size_t kScriptedHeldWeaponBehavior_tMemberCount = 4;
static_assert(sizeof(ScriptedHeldWeaponBehavior_t) == sizeof(int32_t), "ScriptedHeldWeaponBehavior_t width");

enum class ScriptedMoveTo_t : uint32_t {
    eWait = 0,
    eMoveWithGait = 3,
    eTeleport = 4,
    eWaitFacing = 5,
    eObsoleteBackCompat1 = 1,
    eObsoleteBackCompat2 = 2,
};
inline constexpr size_t kScriptedMoveTo_tMemberCount = 6;
static_assert(sizeof(ScriptedMoveTo_t) == sizeof(uint32_t), "ScriptedMoveTo_t width");

enum class SelectorTagBehavior_t : uint32_t {
    SelectorTagBehavior_OnWhileCurrent = 0,
    SelectorTagBehavior_OffWhenFinished = 1,
    SelectorTagBehavior_OffBeforeFinished = 2,
};
inline constexpr size_t kSelectorTagBehavior_tMemberCount = 3;
static_assert(sizeof(SelectorTagBehavior_t) == sizeof(uint32_t), "SelectorTagBehavior_t width");

enum class SeqCmd_t : uint32_t {
    SeqCmd_Nop = 0,
    SeqCmd_LinearDelta = 1,
    SeqCmd_FetchFrameRange = 2,
    SeqCmd_Slerp = 3,
    SeqCmd_Add = 4,
    SeqCmd_Subtract = 5,
    SeqCmd_Scale = 6,
    SeqCmd_Copy = 7,
    SeqCmd_Blend = 8,
    SeqCmd_Worldspace = 9,
    SeqCmd_Sequence = 10,
    SeqCmd_FetchCycle = 11,
    SeqCmd_FetchFrame = 12,
    SeqCmd_IKLockInPlace = 13,
    SeqCmd_IKRestoreAll = 14,
    SeqCmd_ReverseSequence = 15,
    SeqCmd_Transform = 16,
};
inline constexpr size_t kSeqCmd_tMemberCount = 17;
static_assert(sizeof(SeqCmd_t) == sizeof(uint32_t), "SeqCmd_t width");

enum class SeqPoseSetting_t : uint32_t {
    SEQ_POSE_SETTING_CONSTANT = 0,
    SEQ_POSE_SETTING_ROTATION = 1,
    SEQ_POSE_SETTING_POSITION = 2,
    SEQ_POSE_SETTING_VELOCITY = 3,
};
inline constexpr size_t kSeqPoseSetting_tMemberCount = 4;
static_assert(sizeof(SeqPoseSetting_t) == sizeof(uint32_t), "SeqPoseSetting_t width");

enum class SharedMovementGait_t : int32_t {
    eInvalid = -1,
    eSlow = 0,
    eMedium = 1,
    eFast = 2,
    eVeryFast = 3,
    eCount = 4,
};
inline constexpr size_t kSharedMovementGait_tMemberCount = 6;
static_assert(sizeof(SharedMovementGait_t) == sizeof(int32_t), "SharedMovementGait_t width");

enum class SolveIKChainAnimNodeDebugSetting : uint32_t {
    SOLVEIKCHAINANIMNODEDEBUGSETTING_None = 0,
    SOLVEIKCHAINANIMNODEDEBUGSETTING_X_Axis_Circle = 1,
    SOLVEIKCHAINANIMNODEDEBUGSETTING_Y_Axis_Circle = 2,
    SOLVEIKCHAINANIMNODEDEBUGSETTING_Z_Axis_Circle = 3,
    SOLVEIKCHAINANIMNODEDEBUGSETTING_Forward = 4,
    SOLVEIKCHAINANIMNODEDEBUGSETTING_Up = 5,
    SOLVEIKCHAINANIMNODEDEBUGSETTING_Left = 6,
};
inline constexpr size_t kSolveIKChainAnimNodeDebugSettingMemberCount = 7;
static_assert(sizeof(SolveIKChainAnimNodeDebugSetting) == sizeof(uint32_t), "SolveIKChainAnimNodeDebugSetting width");

enum class StanceOverrideMode : uint32_t {
    Sequence = 0,
    Node = 1,
};
inline constexpr size_t kStanceOverrideModeMemberCount = 2;
static_assert(sizeof(StanceOverrideMode) == sizeof(uint32_t), "StanceOverrideMode width");

enum class StateActionBehavior : uint32_t {
    STATETAGBEHAVIOR_ACTIVE_WHILE_CURRENT = 0,
    STATETAGBEHAVIOR_FIRE_ON_ENTER = 1,
    STATETAGBEHAVIOR_FIRE_ON_EXIT = 2,
    STATETAGBEHAVIOR_FIRE_ON_ENTER_AND_EXIT = 3,
    STATETAGBEHAVIOR_ACTIVE_WHILE_FULLY_BLENDED = 4,
};
inline constexpr size_t kStateActionBehaviorMemberCount = 5;
static_assert(sizeof(StateActionBehavior) == sizeof(uint32_t), "StateActionBehavior width");

enum class StepPhase : uint32_t {
    StepPhase_OnGround = 0,
    StepPhase_InAir = 1,
};
inline constexpr size_t kStepPhaseMemberCount = 2;
static_assert(sizeof(StepPhase) == sizeof(uint32_t), "StepPhase width");

enum class TagActionStatus : uint32_t {
    Inactive = 0,
    Active = 1,
    Fired = 2,
};
inline constexpr size_t kTagActionStatusMemberCount = 3;
static_assert(sizeof(TagActionStatus) == sizeof(uint32_t), "TagActionStatus width");

enum class TargetSelectorAngleMode_t : uint32_t {
    eFacingHeading = 0,
    eMoveHeading = 1,
};
inline constexpr size_t kTargetSelectorAngleMode_tMemberCount = 2;
static_assert(sizeof(TargetSelectorAngleMode_t) == sizeof(uint32_t), "TargetSelectorAngleMode_t width");

enum class TargetWarpAngleMode_t : uint32_t {
    eFacingHeading = 0,
    eMoveHeading = 1,
};
inline constexpr size_t kTargetWarpAngleMode_tMemberCount = 2;
static_assert(sizeof(TargetWarpAngleMode_t) == sizeof(uint32_t), "TargetWarpAngleMode_t width");

enum class TargetWarpCorrectionMethod : uint32_t {
    ScaleMotion = 0,
    AddCorrectionDelta = 1,
};
inline constexpr size_t kTargetWarpCorrectionMethodMemberCount = 2;
static_assert(sizeof(TargetWarpCorrectionMethod) == sizeof(uint32_t), "TargetWarpCorrectionMethod width");

enum class TargetWarpTimingMethod : uint32_t {
    ReachDestinationOnRootMotionEnd = 0,
    ReachDestinationOnWarpTagEnd = 1,
};
inline constexpr size_t kTargetWarpTimingMethodMemberCount = 2;
static_assert(sizeof(TargetWarpTimingMethod) == sizeof(uint32_t), "TargetWarpTimingMethod width");

enum class VPhysXAggregateData_t_VPhysXFlagEnum_t : uint32_t {
    FLAG_IS_POLYSOUP_GEOMETRY = 1,
    FLAG_LEVEL_COLLISION = 16,
    FLAG_IGNORE_SCALE_OBSOLETE_DO_NOT_USE = 32,
};
inline constexpr size_t kVPhysXAggregateData_t_VPhysXFlagEnum_tMemberCount = 3;
static_assert(sizeof(VPhysXAggregateData_t_VPhysXFlagEnum_t) == sizeof(uint32_t), "VPhysXAggregateData_t_VPhysXFlagEnum_t width");

enum class VPhysXBodyPart_t_VPhysXFlagEnum_t : uint32_t {
    FLAG_STATIC = 1,
    FLAG_KINEMATIC = 2,
    FLAG_JOINT = 4,
    FLAG_MASS = 8,
    FLAG_ALWAYS_DYNAMIC_ON_CLIENT = 16,
    FLAG_DISABLE_CCD = 32,
};
inline constexpr size_t kVPhysXBodyPart_t_VPhysXFlagEnum_tMemberCount = 6;
static_assert(sizeof(VPhysXBodyPart_t_VPhysXFlagEnum_t) == sizeof(uint32_t), "VPhysXBodyPart_t_VPhysXFlagEnum_t width");

enum class VPhysXConstraintParams_t_EnumFlags0_t : uint32_t {
    FLAG0_SHIFT_INTERPENETRATE = 0,
    FLAG0_SHIFT_CONSTRAIN = 1,
    FLAG0_SHIFT_BREAKABLE_FORCE = 2,
    FLAG0_SHIFT_BREAKABLE_TORQUE = 3,
};
inline constexpr size_t kVPhysXConstraintParams_t_EnumFlags0_tMemberCount = 4;
static_assert(sizeof(VPhysXConstraintParams_t_EnumFlags0_t) == sizeof(uint32_t), "VPhysXConstraintParams_t_EnumFlags0_t width");

enum class VPhysXJoint_t_Flags_t : uint32_t {
    JOINT_FLAGS_NONE = 0,
    JOINT_FLAGS_BODY1_FIXED = 1,
    JOINT_FLAGS_USE_BLOCK_SOLVER = 2,
};
inline constexpr size_t kVPhysXJoint_t_Flags_tMemberCount = 3;
static_assert(sizeof(VPhysXJoint_t_Flags_t) == sizeof(uint32_t), "VPhysXJoint_t_Flags_t width");

enum class VelocityMetricMode : uint32_t {
    DirectionOnly = 0,
    MagnitudeOnly = 1,
    DirectionAndMagnitude = 2,
};
inline constexpr size_t kVelocityMetricModeMemberCount = 3;
static_assert(sizeof(VelocityMetricMode) == sizeof(uint32_t), "VelocityMetricMode width");

enum class VertexAlbedoFormat_t : uint32_t {
    VERTEX_ALBEDO_NONE = 0,
    VERTEX_ALBEDO_8888 = 1,
    VERTEX_ALBEDO_565 = 2,
};
inline constexpr size_t kVertexAlbedoFormat_tMemberCount = 3;
static_assert(sizeof(VertexAlbedoFormat_t) == sizeof(uint32_t), "VertexAlbedoFormat_t width");

} // namespace dota::schema_enum::animationsystem
