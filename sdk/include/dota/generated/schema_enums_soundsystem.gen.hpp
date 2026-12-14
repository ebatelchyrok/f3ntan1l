#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (soundsystem).

#include <cstdint>

namespace dota::schema_enum::soundsystem {

enum class CVSoundFormat_t : uint32_t {
    PCM16 = 0,
    PCM8 = 1,
    MP3 = 2,
    ADPCM = 3,
};
inline constexpr size_t kCVSoundFormat_tMemberCount = 4;
static_assert(sizeof(CVSoundFormat_t) == sizeof(uint32_t), "CVSoundFormat_t width");

enum class EMidiNote : uint32_t {
    C = 0,
    C_Sharp = 1,
    D = 2,
    D_Sharp = 3,
    E = 4,
    F = 5,
    F_Sharp = 6,
    G = 7,
    G_Sharp = 8,
    A = 9,
    A_Sharp = 10,
    B = 11,
    Count = 12,
};
inline constexpr size_t kEMidiNoteMemberCount = 13;
static_assert(sizeof(EMidiNote) == sizeof(uint32_t), "EMidiNote width");

enum class EMode_t : uint32_t {
    Peak = 0,
    RMS = 1,
};
inline constexpr size_t kEMode_tMemberCount = 2;
static_assert(sizeof(EMode_t) == sizeof(uint32_t), "EMode_t width");

enum class EVsndPlaybackMode : uint32_t {
    Trigger = 0,
    Gate = 1,
};
inline constexpr size_t kEVsndPlaybackModeMemberCount = 2;
static_assert(sizeof(EVsndPlaybackMode) == sizeof(uint32_t), "EVsndPlaybackMode width");

enum class EVsndTriggerMode : uint32_t {
    Trigger = 0,
    Gate = 1,
};
inline constexpr size_t kEVsndTriggerModeMemberCount = 2;
static_assert(sizeof(EVsndTriggerMode) == sizeof(uint32_t), "EVsndTriggerMode width");

enum class EWaveform : uint32_t {
    Sine = 0,
    Square = 1,
    Saw = 2,
    Triangle = 3,
    Noise = 4,
};
inline constexpr size_t kEWaveformMemberCount = 5;
static_assert(sizeof(EWaveform) == sizeof(uint32_t), "EWaveform width");

enum class PlayBackMode_t : uint32_t {
    Random = 0,
    RandomNoRepeats = 1,
    RandomAvoidLast = 2,
    Sequential = 3,
    RandomWeights = 4,
};
inline constexpr size_t kPlayBackMode_tMemberCount = 5;
static_assert(sizeof(PlayBackMode_t) == sizeof(uint32_t), "PlayBackMode_t width");

enum class SndBeatEventType_t : uint32_t {
    eSndBeatEventTypeInvalid = 0,
    eSndBeatEventTypeBeat = 1,
    eSndBeatEventTypeBar = 2,
    eSndBeatEventTypePhrase = 3,
    eSndBeatEventTypeLength = 4,
    eSndBeatEventTypeKeys = 5,
};
inline constexpr size_t kSndBeatEventType_tMemberCount = 6;
static_assert(sizeof(SndBeatEventType_t) == sizeof(uint32_t), "SndBeatEventType_t width");

enum class SndBeatKeyType_t : uint32_t {
    eSndBeatPatternTypeNone = 0,
    eSndBeatPatternTypeKeys = 1,
    eSndBeatPatternTypeKeyedFloats = 2,
    eSndBeatPatternTypeKeyedSndEvts = 3,
    eSndBeatPatternTypeKeyedMidi = 4,
};
inline constexpr size_t kSndBeatKeyType_tMemberCount = 5;
static_assert(sizeof(SndBeatKeyType_t) == sizeof(uint32_t), "SndBeatKeyType_t width");

enum class SndBeatMidiStatusType_t : uint32_t {
    SndSeqMidiStatusNoteOff = 8,
    SndSeqMidiStatusNoteOn = 9,
    SndSeqMidiStatusKeyPressure = 10,
    SndSeqMidiStatusCtrlChange = 11,
    SndSeqMidiStatusProgramChange = 12,
    SndSeqMidiStatusChannelPressure = 13,
    SndSeqMidiStatusPitchBend = 14,
};
inline constexpr size_t kSndBeatMidiStatusType_tMemberCount = 7;
static_assert(sizeof(SndBeatMidiStatusType_t) == sizeof(uint32_t), "SndBeatMidiStatusType_t width");

enum class SndBeatSyncStartType_t : uint32_t {
    eSndBeatSyncStartTypeInvalid = 0,
    eSndBeatSyncStartTypeImmediate = 1,
    eSndBeatSyncStartTypeQueue = 2,
};
inline constexpr size_t kSndBeatSyncStartType_tMemberCount = 3;
static_assert(sizeof(SndBeatSyncStartType_t) == sizeof(uint32_t), "SndBeatSyncStartType_t width");

enum class SndBeatSyncType_t : uint32_t {
    eSndBeatSyncTypeInvalid = 0,
    eSndBeatSyncTypeReset = 1,
    eSndBeatSyncTypeSeekImmediate = 2,
};
inline constexpr size_t kSndBeatSyncType_tMemberCount = 3;
static_assert(sizeof(SndBeatSyncType_t) == sizeof(uint32_t), "SndBeatSyncType_t width");

enum class SndBeatTrackPlaybackType_t : uint32_t {
    eSndBeatTrackPlaybackTypeStep = 0,
    eSndBeatTrackPlaybackTypeFwd = 1,
};
inline constexpr size_t kSndBeatTrackPlaybackType_tMemberCount = 2;
static_assert(sizeof(SndBeatTrackPlaybackType_t) == sizeof(uint32_t), "SndBeatTrackPlaybackType_t width");

enum class SndSeqInstrumentType_t : uint32_t {
    eSndSeqInstNull = 0,
    eSndSeqInstSndEvt = 1,
    eSndSeqInstMidiSampler = 2,
};
inline constexpr size_t kSndSeqInstrumentType_tMemberCount = 3;
static_assert(sizeof(SndSeqInstrumentType_t) == sizeof(uint32_t), "SndSeqInstrumentType_t width");

enum class SosActionLimitSortType_t : uint32_t {
    SOS_LIMIT_SORTTYPE_HIGHEST = 0,
    SOS_LIMIT_SORTTYPE_LOWEST = 1,
};
inline constexpr size_t kSosActionLimitSortType_tMemberCount = 2;
static_assert(sizeof(SosActionLimitSortType_t) == sizeof(uint32_t), "SosActionLimitSortType_t width");

enum class SosActionSetParamSortType_t : uint32_t {
    SOS_SETPARAM_SORTTYPE_HIGHEST = 0,
    SOS_SETPARAM_SORTTYPE_LOWEST = 1,
};
inline constexpr size_t kSosActionSetParamSortType_tMemberCount = 2;
static_assert(sizeof(SosActionSetParamSortType_t) == sizeof(uint32_t), "SosActionSetParamSortType_t width");

enum class SosActionStopType_t : uint32_t {
    SOS_STOPTYPE_NONE = 0,
    SOS_STOPTYPE_TIME = 1,
    SOS_STOPTYPE_OPVAR = 2,
};
inline constexpr size_t kSosActionStopType_tMemberCount = 3;
static_assert(sizeof(SosActionStopType_t) == sizeof(uint32_t), "SosActionStopType_t width");

enum class SosEditItemType_t : uint32_t {
    SOS_EDIT_ITEM_TYPE_SOUNDEVENTS = 0,
    SOS_EDIT_ITEM_TYPE_SOUNDEVENT = 1,
    SOS_EDIT_ITEM_TYPE_LIBRARYSTACKS = 2,
    SOS_EDIT_ITEM_TYPE_STACK = 3,
    SOS_EDIT_ITEM_TYPE_OPERATOR = 4,
    SOS_EDIT_ITEM_TYPE_FIELD = 5,
};
inline constexpr size_t kSosEditItemType_tMemberCount = 6;
static_assert(sizeof(SosEditItemType_t) == sizeof(uint32_t), "SosEditItemType_t width");

enum class SosGroupFieldBehavior_t : uint32_t {
    kIgnore = 0,
    kBranch = 1,
    kMatch = 2,
};
inline constexpr size_t kSosGroupFieldBehavior_tMemberCount = 3;
static_assert(sizeof(SosGroupFieldBehavior_t) == sizeof(uint32_t), "SosGroupFieldBehavior_t width");

enum class SosGroupType_t : uint32_t {
    SOS_GROUPTYPE_DYNAMIC = 0,
    SOS_GROUPTYPE_STATIC = 1,
};
inline constexpr size_t kSosGroupType_tMemberCount = 2;
static_assert(sizeof(SosGroupType_t) == sizeof(uint32_t), "SosGroupType_t width");

enum class VMixAutoControlType_t : uint32_t {
    VMIX_AUTO_SEND_LEVEL = 0,
    VMIX_AUTO_STACK_VAR = 1,
    VMIX_AUTO_PLAYTIME = 2,
    VMIX_AUTO_DISTANCE = 3,
    VMIX_AUTO_POSITION_X = 4,
    VMIX_AUTO_POSITION_Y = 5,
    VMIX_AUTO_POSITION_Z = 6,
    VMIX_AUTO_POSITION_VECTOR = 7,
    VMIX_AUTO_LISTENER_YAW_SIN = 8,
    VMIX_AUTO_LISTENER_YAW_COS = 9,
    VMIX_AUTO_LISTENER_PITCH_SIN = 10,
    VMIX_AUTO_LISTENER_PITCH_COS = 11,
    VMIX_AUTO_LISTENER_ROLL_SIN = 12,
    VMIX_AUTO_LISTENER_ROLL_COS = 13,
};
inline constexpr size_t kVMixAutoControlType_tMemberCount = 14;
static_assert(sizeof(VMixAutoControlType_t) == sizeof(uint32_t), "VMixAutoControlType_t width");

enum class VMixChannelOperation_t : uint32_t {
    VMIX_CHAN_STEREO = 0,
    VMIX_CHAN_LEFT = 1,
    VMIX_CHAN_RIGHT = 2,
    VMIX_CHAN_SWAP = 3,
    VMIX_CHAN_MONO = 4,
    VMIX_CHAN_MID_SIDE = 5,
};
inline constexpr size_t kVMixChannelOperation_tMemberCount = 6;
static_assert(sizeof(VMixChannelOperation_t) == sizeof(uint32_t), "VMixChannelOperation_t width");

enum class VMixCompressorType_t : uint32_t {
    MixBus = 0,
    Smooth = 1,
};
inline constexpr size_t kVMixCompressorType_tMemberCount = 2;
static_assert(sizeof(VMixCompressorType_t) == sizeof(uint32_t), "VMixCompressorType_t width");

enum class VMixFilterChannelSet_t : uint32_t {
    FILTER_ALL_CHANNELS = 0,
    FILTER_LEFT_ONLY = 1,
    FILTER_RIGHT_ONLY = 2,
    FILTER_MID_ONLY = 3,
    FILTER_SIDE_ONLY = 4,
    FILTER_CHANNEL_SET_MAX = 5,
};
inline constexpr size_t kVMixFilterChannelSet_tMemberCount = 6;
static_assert(sizeof(VMixFilterChannelSet_t) == sizeof(uint32_t), "VMixFilterChannelSet_t width");

enum class VMixFilterSlope_t : uint32_t {
    FILTER_SLOPE_1POLE_6dB = 0,
    FILTER_SLOPE_1POLE_12dB = 1,
    FILTER_SLOPE_1POLE_18dB = 2,
    FILTER_SLOPE_1POLE_24dB = 3,
    FILTER_SLOPE_12dB = 4,
    FILTER_SLOPE_24dB = 5,
    FILTER_SLOPE_36dB = 6,
    FILTER_SLOPE_48dB = 7,
    FILTER_SLOPE_MAX = 7,
};
inline constexpr size_t kVMixFilterSlope_tMemberCount = 9;
static_assert(sizeof(VMixFilterSlope_t) == sizeof(uint32_t), "VMixFilterSlope_t width");

enum class VMixFilterType_t : int32_t {
    FILTER_UNKNOWN = -1,
    FILTER_LOWPASS = 0,
    FILTER_HIGHPASS = 1,
    FILTER_BANDPASS = 2,
    FILTER_NOTCH = 3,
    FILTER_PEAKING_EQ = 4,
    FILTER_LOW_SHELF = 5,
    FILTER_HIGH_SHELF = 6,
    FILTER_ALLPASS = 7,
    FILTER_PASSTHROUGH = 8,
};
inline constexpr size_t kVMixFilterType_tMemberCount = 10;
static_assert(sizeof(VMixFilterType_t) == sizeof(int32_t), "VMixFilterType_t width");

enum class VMixGraphCommandID_t : int32_t {
    CMD_INVALID = -1,
    CMD_CONTROL_CONVERT_DB_TO_GAIN = 1,
    CMD_CONTROL_TRANSIENT_INPUT_STORE = 2,
    CMD_CONTROL_TRANSIENT_INPUT_RESET = 3,
    CMD_CONTROL_OUTPUT_STORE = 4,
    CMD_CONTROL_EVALUATE_CURVE = 5,
    CMD_CONTROL_COPY = 6,
    CMD_CONTROL_COND_COPY_IF_NEGATIVE = 7,
    CMD_CONTROL_REMAP_LINEAR = 8,
    CMD_CONTROL_REMAP_SINE = 9,
    CMD_CONTROL_REMAP_LOGLINEAR = 10,
    CMD_CONTROL_MAX = 11,
    CMD_CONTROL_RESET_TIMER = 12,
    CMD_CONTROL_INCREMENT_TIMER = 13,
    CMD_CONTROL_EVAL_ENVELOPE = 14,
    CMD_CONTROL_SINE_BLEND = 15,
    CMD_SUBMIX_PROCESS = 16,
    CMD_SUBMIX_GENERATE = 17,
    CMD_SUBMIX_GENERATE_SIDECHAIN = 18,
    CMD_SUBMIX_EXTRACTCONTAINER = 19,
    CMD_SUBMIX_DEBUG = 20,
    CMD_SUBMIX_MIX2x1 = 21,
    CMD_SUBMIX_OUTPUT = 22,
    CMD_SUBMIX_OUTPUTx2 = 23,
    CMD_SUBMIX_COPY = 24,
    CMD_SUBMIX_ACCUMULATE = 25,
    CMD_SUBMIX_METER = 26,
    CMD_SUBMIX_METER_SPECTRUM = 27,
    CMD_IMPULSERESPONSE_INPUT_STORE = 28,
    CMD_PROCESSOR_SET_IMPULSERESPONSE_VALUE = 29,
    CMD_REMAP_VSND_TO_IMPULSERESPONSE = 30,
    CMD_IMPULSERESPONSE_RESET = 31,
    CMD_BLEND_VSNDS_TO_IMPULSERESPONSE = 32,
    CMD_IMPULSERESPONSE_DELAY = 33,
};
inline constexpr size_t kVMixGraphCommandID_tMemberCount = 34;
static_assert(sizeof(VMixGraphCommandID_t) == sizeof(int32_t), "VMixGraphCommandID_t width");

enum class VMixLFOShape_t : uint32_t {
    LFO_SHAPE_SINE = 0,
    LFO_SHAPE_SQUARE = 1,
    LFO_SHAPE_TRI = 2,
    LFO_SHAPE_SAW = 3,
    LFO_SHAPE_NOISE = 4,
};
inline constexpr size_t kVMixLFOShape_tMemberCount = 5;
static_assert(sizeof(VMixLFOShape_t) == sizeof(uint32_t), "VMixLFOShape_t width");

enum class VMixMixDownRule_t : uint32_t {
    SUM = 0,
    LEFT = 1,
    RIGHT = 2,
    MID = 3,
    SIDE = 4,
};
inline constexpr size_t kVMixMixDownRule_tMemberCount = 5;
static_assert(sizeof(VMixMixDownRule_t) == sizeof(uint32_t), "VMixMixDownRule_t width");

enum class VMixOffsetCategory_t : uint32_t {
    NULL_POINTER = 0,
    HEAP_OFFSET = 1,
    INPUT_INDEX = 2,
    SUBMIX_INDEX = 3,
};
inline constexpr size_t kVMixOffsetCategory_tMemberCount = 4;
static_assert(sizeof(VMixOffsetCategory_t) == sizeof(uint32_t), "VMixOffsetCategory_t width");

enum class VMixOffsetType_t : uint32_t {
    VO_CHAR = 0,
    VO_ARRAY = 1,
    VO_BOOL = 2,
    VO_FLOAT = 3,
    VO_UINT32 = 4,
    VO_INT32 = 5,
    VO_VECTOR = 6,
    VO_QUATERNION = 7,
    VO_CUBIC_SPLINE = 8,
    VO_VSND_INPUT = 9,
    VO_FLOAT_UTLVECTOR = 10,
    VO_SHAREDPTR_IR = 11,
    VO_TYPE_COUNT = 12,
};
inline constexpr size_t kVMixOffsetType_tMemberCount = 13;
static_assert(sizeof(VMixOffsetType_t) == sizeof(uint32_t), "VMixOffsetType_t width");

enum class VMixPannerType_t : uint32_t {
    PANNER_TYPE_LINEAR = 0,
    PANNER_TYPE_EQUAL_POWER = 1,
};
inline constexpr size_t kVMixPannerType_tMemberCount = 2;
static_assert(sizeof(VMixPannerType_t) == sizeof(uint32_t), "VMixPannerType_t width");

enum class VMixSendOperator_t : int32_t {
    NO_VOICES = -1,
    ALL_VOICES = 0,
    ROOM_VOICES = 1,
    FACING_VOICES = 2,
    MIXGROUP_VOICES = 3,
    NAMED_SEND = 4,
    INVERSE_NAMED_SENDS = 5,
    INVERSE_TOTAL_SEND = 6,
    ALL_MAX_SEND = 7,
    TRACK = 8,
};
inline constexpr size_t kVMixSendOperator_tMemberCount = 10;
static_assert(sizeof(VMixSendOperator_t) == sizeof(int32_t), "VMixSendOperator_t width");

enum class VMixSubgraphSwitchInterpolationType_t : uint32_t {
    SUBGRAPH_INTERPOLATION_TEMPORAL_CROSSFADE = 0,
    SUBGRAPH_INTERPOLATION_TEMPORAL_FADE_OUT = 1,
    SUBGRAPH_INTERPOLATION_KEEP_LAST_SUBGRAPH_RUNNING = 2,
};
inline constexpr size_t kVMixSubgraphSwitchInterpolationType_tMemberCount = 3;
static_assert(sizeof(VMixSubgraphSwitchInterpolationType_t) == sizeof(uint32_t), "VMixSubgraphSwitchInterpolationType_t width");

enum class VMixUpMixRule_t : uint32_t {
    DIVIDE = 0,
    BROADCAST = 1,
};
inline constexpr size_t kVMixUpMixRule_tMemberCount = 2;
static_assert(sizeof(VMixUpMixRule_t) == sizeof(uint32_t), "VMixUpMixRule_t width");

enum class soundlevel_t : uint32_t {
    SNDLVL_NONE = 0,
    SNDLVL_20dB = 20,
    SNDLVL_25dB = 25,
    SNDLVL_30dB = 30,
    SNDLVL_35dB = 35,
    SNDLVL_40dB = 40,
    SNDLVL_45dB = 45,
    SNDLVL_50dB = 50,
    SNDLVL_55dB = 55,
    SNDLVL_IDLE = 60,
    SNDLVL_60dB = 60,
    SNDLVL_65dB = 65,
    SNDLVL_STATIC = 66,
    SNDLVL_70dB = 70,
    SNDLVL_NORM = 75,
    SNDLVL_75dB = 75,
    SNDLVL_80dB = 80,
    SNDLVL_TALKING = 80,
    SNDLVL_85dB = 85,
    SNDLVL_90dB = 90,
    SNDLVL_95dB = 95,
    SNDLVL_100dB = 100,
    SNDLVL_105dB = 105,
    SNDLVL_110dB = 110,
    SNDLVL_120dB = 120,
    SNDLVL_130dB = 130,
    SNDLVL_GUNFIRE = 140,
    SNDLVL_140dB = 140,
    SNDLVL_150dB = 150,
    SNDLVL_180dB = 180,
};
inline constexpr size_t ksoundlevel_tMemberCount = 30;
static_assert(sizeof(soundlevel_t) == sizeof(uint32_t), "soundlevel_t width");

} // namespace dota::schema_enum::soundsystem
