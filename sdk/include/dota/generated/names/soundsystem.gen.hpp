#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (soundsystem).
// Name(E) for schema enums of module 'soundsystem': include on demand, unused functions cost nothing.

#include "dota/generated/schema_enums_soundsystem.gen.hpp"
#include <string_view>

namespace dota::schema_enum::soundsystem {

constexpr std::string_view Name(CVSoundFormat_t v) noexcept {
    switch (v) {
    case CVSoundFormat_t::PCM16: return "PCM16";
    case CVSoundFormat_t::PCM8: return "PCM8";
    case CVSoundFormat_t::MP3: return "MP3";
    case CVSoundFormat_t::ADPCM: return "ADPCM";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EMidiNote v) noexcept {
    switch (v) {
    case EMidiNote::C: return "C";
    case EMidiNote::C_Sharp: return "C_Sharp";
    case EMidiNote::D: return "D";
    case EMidiNote::D_Sharp: return "D_Sharp";
    case EMidiNote::E: return "E";
    case EMidiNote::F: return "F";
    case EMidiNote::F_Sharp: return "F_Sharp";
    case EMidiNote::G: return "G";
    case EMidiNote::G_Sharp: return "G_Sharp";
    case EMidiNote::A: return "A";
    case EMidiNote::A_Sharp: return "A_Sharp";
    case EMidiNote::B: return "B";
    case EMidiNote::Count: return "Count";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EMode_t v) noexcept {
    switch (v) {
    case EMode_t::Peak: return "Peak";
    case EMode_t::RMS: return "RMS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EVsndPlaybackMode v) noexcept {
    switch (v) {
    case EVsndPlaybackMode::Trigger: return "Trigger";
    case EVsndPlaybackMode::Gate: return "Gate";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EVsndTriggerMode v) noexcept {
    switch (v) {
    case EVsndTriggerMode::Trigger: return "Trigger";
    case EVsndTriggerMode::Gate: return "Gate";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EWaveform v) noexcept {
    switch (v) {
    case EWaveform::Sine: return "Sine";
    case EWaveform::Square: return "Square";
    case EWaveform::Saw: return "Saw";
    case EWaveform::Triangle: return "Triangle";
    case EWaveform::Noise: return "Noise";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PlayBackMode_t v) noexcept {
    switch (v) {
    case PlayBackMode_t::Random: return "Random";
    case PlayBackMode_t::RandomNoRepeats: return "RandomNoRepeats";
    case PlayBackMode_t::RandomAvoidLast: return "RandomAvoidLast";
    case PlayBackMode_t::Sequential: return "Sequential";
    case PlayBackMode_t::RandomWeights: return "RandomWeights";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SndBeatEventType_t v) noexcept {
    switch (v) {
    case SndBeatEventType_t::eSndBeatEventTypeInvalid: return "eSndBeatEventTypeInvalid";
    case SndBeatEventType_t::eSndBeatEventTypeBeat: return "eSndBeatEventTypeBeat";
    case SndBeatEventType_t::eSndBeatEventTypeBar: return "eSndBeatEventTypeBar";
    case SndBeatEventType_t::eSndBeatEventTypePhrase: return "eSndBeatEventTypePhrase";
    case SndBeatEventType_t::eSndBeatEventTypeLength: return "eSndBeatEventTypeLength";
    case SndBeatEventType_t::eSndBeatEventTypeKeys: return "eSndBeatEventTypeKeys";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SndBeatKeyType_t v) noexcept {
    switch (v) {
    case SndBeatKeyType_t::eSndBeatPatternTypeNone: return "eSndBeatPatternTypeNone";
    case SndBeatKeyType_t::eSndBeatPatternTypeKeys: return "eSndBeatPatternTypeKeys";
    case SndBeatKeyType_t::eSndBeatPatternTypeKeyedFloats: return "eSndBeatPatternTypeKeyedFloats";
    case SndBeatKeyType_t::eSndBeatPatternTypeKeyedSndEvts: return "eSndBeatPatternTypeKeyedSndEvts";
    case SndBeatKeyType_t::eSndBeatPatternTypeKeyedMidi: return "eSndBeatPatternTypeKeyedMidi";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SndBeatMidiStatusType_t v) noexcept {
    switch (v) {
    case SndBeatMidiStatusType_t::SndSeqMidiStatusNoteOff: return "SndSeqMidiStatusNoteOff";
    case SndBeatMidiStatusType_t::SndSeqMidiStatusNoteOn: return "SndSeqMidiStatusNoteOn";
    case SndBeatMidiStatusType_t::SndSeqMidiStatusKeyPressure: return "SndSeqMidiStatusKeyPressure";
    case SndBeatMidiStatusType_t::SndSeqMidiStatusCtrlChange: return "SndSeqMidiStatusCtrlChange";
    case SndBeatMidiStatusType_t::SndSeqMidiStatusProgramChange: return "SndSeqMidiStatusProgramChange";
    case SndBeatMidiStatusType_t::SndSeqMidiStatusChannelPressure: return "SndSeqMidiStatusChannelPressure";
    case SndBeatMidiStatusType_t::SndSeqMidiStatusPitchBend: return "SndSeqMidiStatusPitchBend";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SndBeatSyncStartType_t v) noexcept {
    switch (v) {
    case SndBeatSyncStartType_t::eSndBeatSyncStartTypeInvalid: return "eSndBeatSyncStartTypeInvalid";
    case SndBeatSyncStartType_t::eSndBeatSyncStartTypeImmediate: return "eSndBeatSyncStartTypeImmediate";
    case SndBeatSyncStartType_t::eSndBeatSyncStartTypeQueue: return "eSndBeatSyncStartTypeQueue";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SndBeatSyncType_t v) noexcept {
    switch (v) {
    case SndBeatSyncType_t::eSndBeatSyncTypeInvalid: return "eSndBeatSyncTypeInvalid";
    case SndBeatSyncType_t::eSndBeatSyncTypeReset: return "eSndBeatSyncTypeReset";
    case SndBeatSyncType_t::eSndBeatSyncTypeSeekImmediate: return "eSndBeatSyncTypeSeekImmediate";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SndBeatTrackPlaybackType_t v) noexcept {
    switch (v) {
    case SndBeatTrackPlaybackType_t::eSndBeatTrackPlaybackTypeStep: return "eSndBeatTrackPlaybackTypeStep";
    case SndBeatTrackPlaybackType_t::eSndBeatTrackPlaybackTypeFwd: return "eSndBeatTrackPlaybackTypeFwd";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SndSeqInstrumentType_t v) noexcept {
    switch (v) {
    case SndSeqInstrumentType_t::eSndSeqInstNull: return "eSndSeqInstNull";
    case SndSeqInstrumentType_t::eSndSeqInstSndEvt: return "eSndSeqInstSndEvt";
    case SndSeqInstrumentType_t::eSndSeqInstMidiSampler: return "eSndSeqInstMidiSampler";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SosActionLimitSortType_t v) noexcept {
    switch (v) {
    case SosActionLimitSortType_t::SOS_LIMIT_SORTTYPE_HIGHEST: return "SOS_LIMIT_SORTTYPE_HIGHEST";
    case SosActionLimitSortType_t::SOS_LIMIT_SORTTYPE_LOWEST: return "SOS_LIMIT_SORTTYPE_LOWEST";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SosActionSetParamSortType_t v) noexcept {
    switch (v) {
    case SosActionSetParamSortType_t::SOS_SETPARAM_SORTTYPE_HIGHEST: return "SOS_SETPARAM_SORTTYPE_HIGHEST";
    case SosActionSetParamSortType_t::SOS_SETPARAM_SORTTYPE_LOWEST: return "SOS_SETPARAM_SORTTYPE_LOWEST";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SosActionStopType_t v) noexcept {
    switch (v) {
    case SosActionStopType_t::SOS_STOPTYPE_NONE: return "SOS_STOPTYPE_NONE";
    case SosActionStopType_t::SOS_STOPTYPE_TIME: return "SOS_STOPTYPE_TIME";
    case SosActionStopType_t::SOS_STOPTYPE_OPVAR: return "SOS_STOPTYPE_OPVAR";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SosEditItemType_t v) noexcept {
    switch (v) {
    case SosEditItemType_t::SOS_EDIT_ITEM_TYPE_SOUNDEVENTS: return "SOS_EDIT_ITEM_TYPE_SOUNDEVENTS";
    case SosEditItemType_t::SOS_EDIT_ITEM_TYPE_SOUNDEVENT: return "SOS_EDIT_ITEM_TYPE_SOUNDEVENT";
    case SosEditItemType_t::SOS_EDIT_ITEM_TYPE_LIBRARYSTACKS: return "SOS_EDIT_ITEM_TYPE_LIBRARYSTACKS";
    case SosEditItemType_t::SOS_EDIT_ITEM_TYPE_STACK: return "SOS_EDIT_ITEM_TYPE_STACK";
    case SosEditItemType_t::SOS_EDIT_ITEM_TYPE_OPERATOR: return "SOS_EDIT_ITEM_TYPE_OPERATOR";
    case SosEditItemType_t::SOS_EDIT_ITEM_TYPE_FIELD: return "SOS_EDIT_ITEM_TYPE_FIELD";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SosGroupFieldBehavior_t v) noexcept {
    switch (v) {
    case SosGroupFieldBehavior_t::kIgnore: return "kIgnore";
    case SosGroupFieldBehavior_t::kBranch: return "kBranch";
    case SosGroupFieldBehavior_t::kMatch: return "kMatch";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SosGroupType_t v) noexcept {
    switch (v) {
    case SosGroupType_t::SOS_GROUPTYPE_DYNAMIC: return "SOS_GROUPTYPE_DYNAMIC";
    case SosGroupType_t::SOS_GROUPTYPE_STATIC: return "SOS_GROUPTYPE_STATIC";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VMixAutoControlType_t v) noexcept {
    switch (v) {
    case VMixAutoControlType_t::VMIX_AUTO_SEND_LEVEL: return "VMIX_AUTO_SEND_LEVEL";
    case VMixAutoControlType_t::VMIX_AUTO_STACK_VAR: return "VMIX_AUTO_STACK_VAR";
    case VMixAutoControlType_t::VMIX_AUTO_PLAYTIME: return "VMIX_AUTO_PLAYTIME";
    case VMixAutoControlType_t::VMIX_AUTO_DISTANCE: return "VMIX_AUTO_DISTANCE";
    case VMixAutoControlType_t::VMIX_AUTO_POSITION_X: return "VMIX_AUTO_POSITION_X";
    case VMixAutoControlType_t::VMIX_AUTO_POSITION_Y: return "VMIX_AUTO_POSITION_Y";
    case VMixAutoControlType_t::VMIX_AUTO_POSITION_Z: return "VMIX_AUTO_POSITION_Z";
    case VMixAutoControlType_t::VMIX_AUTO_POSITION_VECTOR: return "VMIX_AUTO_POSITION_VECTOR";
    case VMixAutoControlType_t::VMIX_AUTO_LISTENER_YAW_SIN: return "VMIX_AUTO_LISTENER_YAW_SIN";
    case VMixAutoControlType_t::VMIX_AUTO_LISTENER_YAW_COS: return "VMIX_AUTO_LISTENER_YAW_COS";
    case VMixAutoControlType_t::VMIX_AUTO_LISTENER_PITCH_SIN: return "VMIX_AUTO_LISTENER_PITCH_SIN";
    case VMixAutoControlType_t::VMIX_AUTO_LISTENER_PITCH_COS: return "VMIX_AUTO_LISTENER_PITCH_COS";
    case VMixAutoControlType_t::VMIX_AUTO_LISTENER_ROLL_SIN: return "VMIX_AUTO_LISTENER_ROLL_SIN";
    case VMixAutoControlType_t::VMIX_AUTO_LISTENER_ROLL_COS: return "VMIX_AUTO_LISTENER_ROLL_COS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VMixChannelOperation_t v) noexcept {
    switch (v) {
    case VMixChannelOperation_t::VMIX_CHAN_STEREO: return "VMIX_CHAN_STEREO";
    case VMixChannelOperation_t::VMIX_CHAN_LEFT: return "VMIX_CHAN_LEFT";
    case VMixChannelOperation_t::VMIX_CHAN_RIGHT: return "VMIX_CHAN_RIGHT";
    case VMixChannelOperation_t::VMIX_CHAN_SWAP: return "VMIX_CHAN_SWAP";
    case VMixChannelOperation_t::VMIX_CHAN_MONO: return "VMIX_CHAN_MONO";
    case VMixChannelOperation_t::VMIX_CHAN_MID_SIDE: return "VMIX_CHAN_MID_SIDE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VMixCompressorType_t v) noexcept {
    switch (v) {
    case VMixCompressorType_t::MixBus: return "MixBus";
    case VMixCompressorType_t::Smooth: return "Smooth";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VMixFilterChannelSet_t v) noexcept {
    switch (v) {
    case VMixFilterChannelSet_t::FILTER_ALL_CHANNELS: return "FILTER_ALL_CHANNELS";
    case VMixFilterChannelSet_t::FILTER_LEFT_ONLY: return "FILTER_LEFT_ONLY";
    case VMixFilterChannelSet_t::FILTER_RIGHT_ONLY: return "FILTER_RIGHT_ONLY";
    case VMixFilterChannelSet_t::FILTER_MID_ONLY: return "FILTER_MID_ONLY";
    case VMixFilterChannelSet_t::FILTER_SIDE_ONLY: return "FILTER_SIDE_ONLY";
    case VMixFilterChannelSet_t::FILTER_CHANNEL_SET_MAX: return "FILTER_CHANNEL_SET_MAX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VMixFilterSlope_t v) noexcept {
    switch (v) {
    case VMixFilterSlope_t::FILTER_SLOPE_1POLE_6dB: return "FILTER_SLOPE_1POLE_6dB";
    case VMixFilterSlope_t::FILTER_SLOPE_1POLE_12dB: return "FILTER_SLOPE_1POLE_12dB";
    case VMixFilterSlope_t::FILTER_SLOPE_1POLE_18dB: return "FILTER_SLOPE_1POLE_18dB";
    case VMixFilterSlope_t::FILTER_SLOPE_1POLE_24dB: return "FILTER_SLOPE_1POLE_24dB";
    case VMixFilterSlope_t::FILTER_SLOPE_12dB: return "FILTER_SLOPE_12dB";
    case VMixFilterSlope_t::FILTER_SLOPE_24dB: return "FILTER_SLOPE_24dB";
    case VMixFilterSlope_t::FILTER_SLOPE_36dB: return "FILTER_SLOPE_36dB";
    case VMixFilterSlope_t::FILTER_SLOPE_48dB: return "FILTER_SLOPE_48dB";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VMixFilterType_t v) noexcept {
    switch (v) {
    case VMixFilterType_t::FILTER_UNKNOWN: return "FILTER_UNKNOWN";
    case VMixFilterType_t::FILTER_LOWPASS: return "FILTER_LOWPASS";
    case VMixFilterType_t::FILTER_HIGHPASS: return "FILTER_HIGHPASS";
    case VMixFilterType_t::FILTER_BANDPASS: return "FILTER_BANDPASS";
    case VMixFilterType_t::FILTER_NOTCH: return "FILTER_NOTCH";
    case VMixFilterType_t::FILTER_PEAKING_EQ: return "FILTER_PEAKING_EQ";
    case VMixFilterType_t::FILTER_LOW_SHELF: return "FILTER_LOW_SHELF";
    case VMixFilterType_t::FILTER_HIGH_SHELF: return "FILTER_HIGH_SHELF";
    case VMixFilterType_t::FILTER_ALLPASS: return "FILTER_ALLPASS";
    case VMixFilterType_t::FILTER_PASSTHROUGH: return "FILTER_PASSTHROUGH";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VMixGraphCommandID_t v) noexcept {
    switch (v) {
    case VMixGraphCommandID_t::CMD_INVALID: return "CMD_INVALID";
    case VMixGraphCommandID_t::CMD_CONTROL_CONVERT_DB_TO_GAIN: return "CMD_CONTROL_CONVERT_DB_TO_GAIN";
    case VMixGraphCommandID_t::CMD_CONTROL_TRANSIENT_INPUT_STORE: return "CMD_CONTROL_TRANSIENT_INPUT_STORE";
    case VMixGraphCommandID_t::CMD_CONTROL_TRANSIENT_INPUT_RESET: return "CMD_CONTROL_TRANSIENT_INPUT_RESET";
    case VMixGraphCommandID_t::CMD_CONTROL_OUTPUT_STORE: return "CMD_CONTROL_OUTPUT_STORE";
    case VMixGraphCommandID_t::CMD_CONTROL_EVALUATE_CURVE: return "CMD_CONTROL_EVALUATE_CURVE";
    case VMixGraphCommandID_t::CMD_CONTROL_COPY: return "CMD_CONTROL_COPY";
    case VMixGraphCommandID_t::CMD_CONTROL_COND_COPY_IF_NEGATIVE: return "CMD_CONTROL_COND_COPY_IF_NEGATIVE";
    case VMixGraphCommandID_t::CMD_CONTROL_REMAP_LINEAR: return "CMD_CONTROL_REMAP_LINEAR";
    case VMixGraphCommandID_t::CMD_CONTROL_REMAP_SINE: return "CMD_CONTROL_REMAP_SINE";
    case VMixGraphCommandID_t::CMD_CONTROL_REMAP_LOGLINEAR: return "CMD_CONTROL_REMAP_LOGLINEAR";
    case VMixGraphCommandID_t::CMD_CONTROL_MAX: return "CMD_CONTROL_MAX";
    case VMixGraphCommandID_t::CMD_CONTROL_RESET_TIMER: return "CMD_CONTROL_RESET_TIMER";
    case VMixGraphCommandID_t::CMD_CONTROL_INCREMENT_TIMER: return "CMD_CONTROL_INCREMENT_TIMER";
    case VMixGraphCommandID_t::CMD_CONTROL_EVAL_ENVELOPE: return "CMD_CONTROL_EVAL_ENVELOPE";
    case VMixGraphCommandID_t::CMD_CONTROL_SINE_BLEND: return "CMD_CONTROL_SINE_BLEND";
    case VMixGraphCommandID_t::CMD_SUBMIX_PROCESS: return "CMD_SUBMIX_PROCESS";
    case VMixGraphCommandID_t::CMD_SUBMIX_GENERATE: return "CMD_SUBMIX_GENERATE";
    case VMixGraphCommandID_t::CMD_SUBMIX_GENERATE_SIDECHAIN: return "CMD_SUBMIX_GENERATE_SIDECHAIN";
    case VMixGraphCommandID_t::CMD_SUBMIX_EXTRACTCONTAINER: return "CMD_SUBMIX_EXTRACTCONTAINER";
    case VMixGraphCommandID_t::CMD_SUBMIX_DEBUG: return "CMD_SUBMIX_DEBUG";
    case VMixGraphCommandID_t::CMD_SUBMIX_MIX2x1: return "CMD_SUBMIX_MIX2x1";
    case VMixGraphCommandID_t::CMD_SUBMIX_OUTPUT: return "CMD_SUBMIX_OUTPUT";
    case VMixGraphCommandID_t::CMD_SUBMIX_OUTPUTx2: return "CMD_SUBMIX_OUTPUTx2";
    case VMixGraphCommandID_t::CMD_SUBMIX_COPY: return "CMD_SUBMIX_COPY";
    case VMixGraphCommandID_t::CMD_SUBMIX_ACCUMULATE: return "CMD_SUBMIX_ACCUMULATE";
    case VMixGraphCommandID_t::CMD_SUBMIX_METER: return "CMD_SUBMIX_METER";
    case VMixGraphCommandID_t::CMD_SUBMIX_METER_SPECTRUM: return "CMD_SUBMIX_METER_SPECTRUM";
    case VMixGraphCommandID_t::CMD_IMPULSERESPONSE_INPUT_STORE: return "CMD_IMPULSERESPONSE_INPUT_STORE";
    case VMixGraphCommandID_t::CMD_PROCESSOR_SET_IMPULSERESPONSE_VALUE: return "CMD_PROCESSOR_SET_IMPULSERESPONSE_VALUE";
    case VMixGraphCommandID_t::CMD_REMAP_VSND_TO_IMPULSERESPONSE: return "CMD_REMAP_VSND_TO_IMPULSERESPONSE";
    case VMixGraphCommandID_t::CMD_IMPULSERESPONSE_RESET: return "CMD_IMPULSERESPONSE_RESET";
    case VMixGraphCommandID_t::CMD_BLEND_VSNDS_TO_IMPULSERESPONSE: return "CMD_BLEND_VSNDS_TO_IMPULSERESPONSE";
    case VMixGraphCommandID_t::CMD_IMPULSERESPONSE_DELAY: return "CMD_IMPULSERESPONSE_DELAY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VMixLFOShape_t v) noexcept {
    switch (v) {
    case VMixLFOShape_t::LFO_SHAPE_SINE: return "LFO_SHAPE_SINE";
    case VMixLFOShape_t::LFO_SHAPE_SQUARE: return "LFO_SHAPE_SQUARE";
    case VMixLFOShape_t::LFO_SHAPE_TRI: return "LFO_SHAPE_TRI";
    case VMixLFOShape_t::LFO_SHAPE_SAW: return "LFO_SHAPE_SAW";
    case VMixLFOShape_t::LFO_SHAPE_NOISE: return "LFO_SHAPE_NOISE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VMixMixDownRule_t v) noexcept {
    switch (v) {
    case VMixMixDownRule_t::SUM: return "SUM";
    case VMixMixDownRule_t::LEFT: return "LEFT";
    case VMixMixDownRule_t::RIGHT: return "RIGHT";
    case VMixMixDownRule_t::MID: return "MID";
    case VMixMixDownRule_t::SIDE: return "SIDE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VMixOffsetCategory_t v) noexcept {
    switch (v) {
    case VMixOffsetCategory_t::NULL_POINTER: return "NULL_POINTER";
    case VMixOffsetCategory_t::HEAP_OFFSET: return "HEAP_OFFSET";
    case VMixOffsetCategory_t::INPUT_INDEX: return "INPUT_INDEX";
    case VMixOffsetCategory_t::SUBMIX_INDEX: return "SUBMIX_INDEX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VMixOffsetType_t v) noexcept {
    switch (v) {
    case VMixOffsetType_t::VO_CHAR: return "VO_CHAR";
    case VMixOffsetType_t::VO_ARRAY: return "VO_ARRAY";
    case VMixOffsetType_t::VO_BOOL: return "VO_BOOL";
    case VMixOffsetType_t::VO_FLOAT: return "VO_FLOAT";
    case VMixOffsetType_t::VO_UINT32: return "VO_UINT32";
    case VMixOffsetType_t::VO_INT32: return "VO_INT32";
    case VMixOffsetType_t::VO_VECTOR: return "VO_VECTOR";
    case VMixOffsetType_t::VO_QUATERNION: return "VO_QUATERNION";
    case VMixOffsetType_t::VO_CUBIC_SPLINE: return "VO_CUBIC_SPLINE";
    case VMixOffsetType_t::VO_VSND_INPUT: return "VO_VSND_INPUT";
    case VMixOffsetType_t::VO_FLOAT_UTLVECTOR: return "VO_FLOAT_UTLVECTOR";
    case VMixOffsetType_t::VO_SHAREDPTR_IR: return "VO_SHAREDPTR_IR";
    case VMixOffsetType_t::VO_TYPE_COUNT: return "VO_TYPE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VMixPannerType_t v) noexcept {
    switch (v) {
    case VMixPannerType_t::PANNER_TYPE_LINEAR: return "PANNER_TYPE_LINEAR";
    case VMixPannerType_t::PANNER_TYPE_EQUAL_POWER: return "PANNER_TYPE_EQUAL_POWER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VMixSendOperator_t v) noexcept {
    switch (v) {
    case VMixSendOperator_t::NO_VOICES: return "NO_VOICES";
    case VMixSendOperator_t::ALL_VOICES: return "ALL_VOICES";
    case VMixSendOperator_t::ROOM_VOICES: return "ROOM_VOICES";
    case VMixSendOperator_t::FACING_VOICES: return "FACING_VOICES";
    case VMixSendOperator_t::MIXGROUP_VOICES: return "MIXGROUP_VOICES";
    case VMixSendOperator_t::NAMED_SEND: return "NAMED_SEND";
    case VMixSendOperator_t::INVERSE_NAMED_SENDS: return "INVERSE_NAMED_SENDS";
    case VMixSendOperator_t::INVERSE_TOTAL_SEND: return "INVERSE_TOTAL_SEND";
    case VMixSendOperator_t::ALL_MAX_SEND: return "ALL_MAX_SEND";
    case VMixSendOperator_t::TRACK: return "TRACK";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VMixSubgraphSwitchInterpolationType_t v) noexcept {
    switch (v) {
    case VMixSubgraphSwitchInterpolationType_t::SUBGRAPH_INTERPOLATION_TEMPORAL_CROSSFADE: return "SUBGRAPH_INTERPOLATION_TEMPORAL_CROSSFADE";
    case VMixSubgraphSwitchInterpolationType_t::SUBGRAPH_INTERPOLATION_TEMPORAL_FADE_OUT: return "SUBGRAPH_INTERPOLATION_TEMPORAL_FADE_OUT";
    case VMixSubgraphSwitchInterpolationType_t::SUBGRAPH_INTERPOLATION_KEEP_LAST_SUBGRAPH_RUNNING: return "SUBGRAPH_INTERPOLATION_KEEP_LAST_SUBGRAPH_RUNNING";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VMixUpMixRule_t v) noexcept {
    switch (v) {
    case VMixUpMixRule_t::DIVIDE: return "DIVIDE";
    case VMixUpMixRule_t::BROADCAST: return "BROADCAST";
    }
    return std::string_view{};
}
constexpr std::string_view Name(soundlevel_t v) noexcept {
    switch (v) {
    case soundlevel_t::SNDLVL_NONE: return "SNDLVL_NONE";
    case soundlevel_t::SNDLVL_20dB: return "SNDLVL_20dB";
    case soundlevel_t::SNDLVL_25dB: return "SNDLVL_25dB";
    case soundlevel_t::SNDLVL_30dB: return "SNDLVL_30dB";
    case soundlevel_t::SNDLVL_35dB: return "SNDLVL_35dB";
    case soundlevel_t::SNDLVL_40dB: return "SNDLVL_40dB";
    case soundlevel_t::SNDLVL_45dB: return "SNDLVL_45dB";
    case soundlevel_t::SNDLVL_50dB: return "SNDLVL_50dB";
    case soundlevel_t::SNDLVL_55dB: return "SNDLVL_55dB";
    case soundlevel_t::SNDLVL_IDLE: return "SNDLVL_IDLE";
    case soundlevel_t::SNDLVL_65dB: return "SNDLVL_65dB";
    case soundlevel_t::SNDLVL_STATIC: return "SNDLVL_STATIC";
    case soundlevel_t::SNDLVL_70dB: return "SNDLVL_70dB";
    case soundlevel_t::SNDLVL_NORM: return "SNDLVL_NORM";
    case soundlevel_t::SNDLVL_80dB: return "SNDLVL_80dB";
    case soundlevel_t::SNDLVL_85dB: return "SNDLVL_85dB";
    case soundlevel_t::SNDLVL_90dB: return "SNDLVL_90dB";
    case soundlevel_t::SNDLVL_95dB: return "SNDLVL_95dB";
    case soundlevel_t::SNDLVL_100dB: return "SNDLVL_100dB";
    case soundlevel_t::SNDLVL_105dB: return "SNDLVL_105dB";
    case soundlevel_t::SNDLVL_110dB: return "SNDLVL_110dB";
    case soundlevel_t::SNDLVL_120dB: return "SNDLVL_120dB";
    case soundlevel_t::SNDLVL_130dB: return "SNDLVL_130dB";
    case soundlevel_t::SNDLVL_GUNFIRE: return "SNDLVL_GUNFIRE";
    case soundlevel_t::SNDLVL_150dB: return "SNDLVL_150dB";
    case soundlevel_t::SNDLVL_180dB: return "SNDLVL_180dB";
    }
    return std::string_view{};
}

} // namespace dota::schema_enum::soundsystem
