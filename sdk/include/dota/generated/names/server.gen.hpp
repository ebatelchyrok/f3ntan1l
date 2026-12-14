#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (server).
// Name(E) for schema enums of module 'server': include on demand, unused functions cost nothing.

#include "dota/generated/schema_enums_server.gen.hpp"
#include <string_view>

namespace dota::schema_enum::server {

constexpr std::string_view Name(ABILITY_TYPES v) noexcept {
    switch (v) {
    case ABILITY_TYPES::ABILITY_TYPE_BASIC: return "ABILITY_TYPE_BASIC";
    case ABILITY_TYPES::ABILITY_TYPE_ULTIMATE: return "ABILITY_TYPE_ULTIMATE";
    case ABILITY_TYPES::ABILITY_TYPE_ATTRIBUTES: return "ABILITY_TYPE_ATTRIBUTES";
    case ABILITY_TYPES::ABILITY_TYPE_HIDDEN: return "ABILITY_TYPE_HIDDEN";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AbilityBarType_t v) noexcept {
    switch (v) {
    case AbilityBarType_t::ABILITY_BAR_TYPE_MAIN: return "ABILITY_BAR_TYPE_MAIN";
    case AbilityBarType_t::ABILITY_BAR_TYPE_SECONDARY: return "ABILITY_BAR_TYPE_SECONDARY";
    case AbilityBarType_t::ABILITY_BAR_TYPE_TERTIARY: return "ABILITY_BAR_TYPE_TERTIARY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AbilityLearnResult_t v) noexcept {
    switch (v) {
    case AbilityLearnResult_t::ABILITY_CAN_BE_UPGRADED: return "ABILITY_CAN_BE_UPGRADED";
    case AbilityLearnResult_t::ABILITY_CANNOT_BE_UPGRADED_NOT_UPGRADABLE: return "ABILITY_CANNOT_BE_UPGRADED_NOT_UPGRADABLE";
    case AbilityLearnResult_t::ABILITY_CANNOT_BE_UPGRADED_AT_MAX: return "ABILITY_CANNOT_BE_UPGRADED_AT_MAX";
    case AbilityLearnResult_t::ABILITY_CANNOT_BE_UPGRADED_REQUIRES_LEVEL: return "ABILITY_CANNOT_BE_UPGRADED_REQUIRES_LEVEL";
    case AbilityLearnResult_t::ABILITY_NOT_LEARNABLE: return "ABILITY_NOT_LEARNABLE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AmmoFlags_t v) noexcept {
    switch (v) {
    case AmmoFlags_t::AMMO_FORCE_DROP_IF_CARRIED: return "AMMO_FORCE_DROP_IF_CARRIED";
    case AmmoFlags_t::AMMO_RESERVE_STAYS_WITH_WEAPON: return "AMMO_RESERVE_STAYS_WITH_WEAPON";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AmmoPosition_t v) noexcept {
    switch (v) {
    case AmmoPosition_t::AMMO_POSITION_INVALID: return "AMMO_POSITION_INVALID";
    case AmmoPosition_t::AMMO_POSITION_PRIMARY: return "AMMO_POSITION_PRIMARY";
    case AmmoPosition_t::AMMO_POSITION_SECONDARY: return "AMMO_POSITION_SECONDARY";
    case AmmoPosition_t::AMMO_POSITION_COUNT: return "AMMO_POSITION_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AmphibianRhapsodySong_t v) noexcept {
    switch (v) {
    case AmphibianRhapsodySong_t::SONG_INVALID: return "SONG_INVALID";
    case AmphibianRhapsodySong_t::SONG_ATTACK: return "SONG_ATTACK";
    case AmphibianRhapsodySong_t::SONG_HEAL: return "SONG_HEAL";
    case AmphibianRhapsodySong_t::SONG_UNUSED: return "SONG_UNUSED";
    case AmphibianRhapsodySong_t::SONG_SPEED: return "SONG_SPEED";
    case AmphibianRhapsodySong_t::SONG_SCEPTER_ATTACK_SPEED: return "SONG_SCEPTER_ATTACK_SPEED";
    case AmphibianRhapsodySong_t::SONG_SCEPTER_ATTACK_HEAL: return "SONG_SCEPTER_ATTACK_HEAL";
    case AmphibianRhapsodySong_t::SONG_SCEPTER_SPEED_HEAL: return "SONG_SCEPTER_SPEED_HEAL";
    case AmphibianRhapsodySong_t::SONG_COUNT: return "SONG_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AnimGraphDebugDrawType_t v) noexcept {
    switch (v) {
    case AnimGraphDebugDrawType_t::None: return "None";
    case AnimGraphDebugDrawType_t::WsPosition: return "WsPosition";
    case AnimGraphDebugDrawType_t::MsPosition: return "MsPosition";
    case AnimGraphDebugDrawType_t::WsDirection: return "WsDirection";
    case AnimGraphDebugDrawType_t::MsDirection: return "MsDirection";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AnimLoopMode_t v) noexcept {
    switch (v) {
    case AnimLoopMode_t::ANIM_LOOP_MODE_INVALID: return "ANIM_LOOP_MODE_INVALID";
    case AnimLoopMode_t::ANIM_LOOP_MODE_NOT_LOOPING: return "ANIM_LOOP_MODE_NOT_LOOPING";
    case AnimLoopMode_t::ANIM_LOOP_MODE_LOOPING: return "ANIM_LOOP_MODE_LOOPING";
    case AnimLoopMode_t::ANIM_LOOP_MODE_USE_SEQUENCE_SETTINGS: return "ANIM_LOOP_MODE_USE_SEQUENCE_SETTINGS";
    case AnimLoopMode_t::ANIM_LOOP_MODE_COUNT: return "ANIM_LOOP_MODE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AnimationAlgorithm_t v) noexcept {
    switch (v) {
    case AnimationAlgorithm_t::eInvalid: return "eInvalid";
    case AnimationAlgorithm_t::eNone: return "eNone";
    case AnimationAlgorithm_t::eSequence: return "eSequence";
    case AnimationAlgorithm_t::eAnimGraph2: return "eAnimGraph2";
    case AnimationAlgorithm_t::eAnimGraph2Secondary: return "eAnimGraph2Secondary";
    case AnimationAlgorithm_t::eCount: return "eCount";
    }
    return std::string_view{};
}
constexpr std::string_view Name(AttributeDerivedStats v) noexcept {
    switch (v) {
    case AttributeDerivedStats::DOTA_ATTRIBUTE_STRENGTH_DAMAGE: return "DOTA_ATTRIBUTE_STRENGTH_DAMAGE";
    case AttributeDerivedStats::DOTA_ATTRIBUTE_STRENGTH_HP: return "DOTA_ATTRIBUTE_STRENGTH_HP";
    case AttributeDerivedStats::DOTA_ATTRIBUTE_STRENGTH_HP_REGEN: return "DOTA_ATTRIBUTE_STRENGTH_HP_REGEN";
    case AttributeDerivedStats::DOTA_ATTRIBUTE_AGILITY_DAMAGE: return "DOTA_ATTRIBUTE_AGILITY_DAMAGE";
    case AttributeDerivedStats::DOTA_ATTRIBUTE_AGILITY_ARMOR: return "DOTA_ATTRIBUTE_AGILITY_ARMOR";
    case AttributeDerivedStats::DOTA_ATTRIBUTE_AGILITY_ATTACK_SPEED: return "DOTA_ATTRIBUTE_AGILITY_ATTACK_SPEED";
    case AttributeDerivedStats::DOTA_ATTRIBUTE_INTELLIGENCE_DAMAGE: return "DOTA_ATTRIBUTE_INTELLIGENCE_DAMAGE";
    case AttributeDerivedStats::DOTA_ATTRIBUTE_INTELLIGENCE_MANA: return "DOTA_ATTRIBUTE_INTELLIGENCE_MANA";
    case AttributeDerivedStats::DOTA_ATTRIBUTE_INTELLIGENCE_MANA_REGEN: return "DOTA_ATTRIBUTE_INTELLIGENCE_MANA_REGEN";
    case AttributeDerivedStats::DOTA_ATTRIBUTE_INTELLIGENCE_MAGIC_RESIST: return "DOTA_ATTRIBUTE_INTELLIGENCE_MAGIC_RESIST";
    case AttributeDerivedStats::DOTA_ATTRIBUTE_ALL_DAMAGE: return "DOTA_ATTRIBUTE_ALL_DAMAGE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(Attributes v) noexcept {
    switch (v) {
    case Attributes::DOTA_ATTRIBUTE_STRENGTH: return "DOTA_ATTRIBUTE_STRENGTH";
    case Attributes::DOTA_ATTRIBUTE_AGILITY: return "DOTA_ATTRIBUTE_AGILITY";
    case Attributes::DOTA_ATTRIBUTE_INTELLECT: return "DOTA_ATTRIBUTE_INTELLECT";
    case Attributes::DOTA_ATTRIBUTE_ALL: return "DOTA_ATTRIBUTE_ALL";
    case Attributes::DOTA_ATTRIBUTE_MAX: return "DOTA_ATTRIBUTE_MAX";
    case Attributes::DOTA_ATTRIBUTE_INVALID: return "DOTA_ATTRIBUTE_INVALID";
    }
    return std::string_view{};
}
constexpr std::string_view Name(BaseActivity_t v) noexcept {
    switch (v) {
    case BaseActivity_t::ACT_RESET: return "ACT_RESET";
    case BaseActivity_t::ACT_IDLE: return "ACT_IDLE";
    case BaseActivity_t::ACT_TRANSITION: return "ACT_TRANSITION";
    case BaseActivity_t::ACT_COVER: return "ACT_COVER";
    case BaseActivity_t::ACT_COVER_MED: return "ACT_COVER_MED";
    case BaseActivity_t::ACT_COVER_LOW: return "ACT_COVER_LOW";
    case BaseActivity_t::ACT_WALK: return "ACT_WALK";
    case BaseActivity_t::ACT_WALK_AIM: return "ACT_WALK_AIM";
    case BaseActivity_t::ACT_WALK_CROUCH: return "ACT_WALK_CROUCH";
    case BaseActivity_t::ACT_WALK_CROUCH_AIM: return "ACT_WALK_CROUCH_AIM";
    case BaseActivity_t::ACT_RUN: return "ACT_RUN";
    case BaseActivity_t::ACT_RUN_AIM: return "ACT_RUN_AIM";
    case BaseActivity_t::ACT_RUN_CROUCH: return "ACT_RUN_CROUCH";
    case BaseActivity_t::ACT_RUN_CROUCH_AIM: return "ACT_RUN_CROUCH_AIM";
    case BaseActivity_t::ACT_RUN_PROTECTED: return "ACT_RUN_PROTECTED";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_MOVE: return "ACT_SCRIPT_CUSTOM_MOVE";
    case BaseActivity_t::ACT_RANGE_ATTACK1: return "ACT_RANGE_ATTACK1";
    case BaseActivity_t::ACT_RANGE_ATTACK2: return "ACT_RANGE_ATTACK2";
    case BaseActivity_t::ACT_RANGE_ATTACK1_LOW: return "ACT_RANGE_ATTACK1_LOW";
    case BaseActivity_t::ACT_RANGE_ATTACK2_LOW: return "ACT_RANGE_ATTACK2_LOW";
    case BaseActivity_t::ACT_DIESIMPLE: return "ACT_DIESIMPLE";
    case BaseActivity_t::ACT_DIEBACKWARD: return "ACT_DIEBACKWARD";
    case BaseActivity_t::ACT_DIEFORWARD: return "ACT_DIEFORWARD";
    case BaseActivity_t::ACT_DIEVIOLENT: return "ACT_DIEVIOLENT";
    case BaseActivity_t::ACT_DIERAGDOLL: return "ACT_DIERAGDOLL";
    case BaseActivity_t::ACT_FLY: return "ACT_FLY";
    case BaseActivity_t::ACT_HOVER: return "ACT_HOVER";
    case BaseActivity_t::ACT_GLIDE: return "ACT_GLIDE";
    case BaseActivity_t::ACT_SWIM: return "ACT_SWIM";
    case BaseActivity_t::ACT_JUMP: return "ACT_JUMP";
    case BaseActivity_t::ACT_HOP: return "ACT_HOP";
    case BaseActivity_t::ACT_LEAP: return "ACT_LEAP";
    case BaseActivity_t::ACT_LAND: return "ACT_LAND";
    case BaseActivity_t::ACT_CLIMB_UP: return "ACT_CLIMB_UP";
    case BaseActivity_t::ACT_CLIMB_DOWN: return "ACT_CLIMB_DOWN";
    case BaseActivity_t::ACT_CLIMB_DISMOUNT: return "ACT_CLIMB_DISMOUNT";
    case BaseActivity_t::ACT_SHIPLADDER_UP: return "ACT_SHIPLADDER_UP";
    case BaseActivity_t::ACT_SHIPLADDER_DOWN: return "ACT_SHIPLADDER_DOWN";
    case BaseActivity_t::ACT_STRAFE_LEFT: return "ACT_STRAFE_LEFT";
    case BaseActivity_t::ACT_STRAFE_RIGHT: return "ACT_STRAFE_RIGHT";
    case BaseActivity_t::ACT_ROLL_LEFT: return "ACT_ROLL_LEFT";
    case BaseActivity_t::ACT_ROLL_RIGHT: return "ACT_ROLL_RIGHT";
    case BaseActivity_t::ACT_TURN_LEFT: return "ACT_TURN_LEFT";
    case BaseActivity_t::ACT_TURN_RIGHT: return "ACT_TURN_RIGHT";
    case BaseActivity_t::ACT_CROUCH: return "ACT_CROUCH";
    case BaseActivity_t::ACT_CROUCHIDLE: return "ACT_CROUCHIDLE";
    case BaseActivity_t::ACT_STAND: return "ACT_STAND";
    case BaseActivity_t::ACT_USE: return "ACT_USE";
    case BaseActivity_t::ACT_ALIEN_BURROW_IDLE: return "ACT_ALIEN_BURROW_IDLE";
    case BaseActivity_t::ACT_ALIEN_BURROW_OUT: return "ACT_ALIEN_BURROW_OUT";
    case BaseActivity_t::ACT_SIGNAL1: return "ACT_SIGNAL1";
    case BaseActivity_t::ACT_SIGNAL2: return "ACT_SIGNAL2";
    case BaseActivity_t::ACT_SIGNAL3: return "ACT_SIGNAL3";
    case BaseActivity_t::ACT_SIGNAL_ADVANCE: return "ACT_SIGNAL_ADVANCE";
    case BaseActivity_t::ACT_SIGNAL_FORWARD: return "ACT_SIGNAL_FORWARD";
    case BaseActivity_t::ACT_SIGNAL_GROUP: return "ACT_SIGNAL_GROUP";
    case BaseActivity_t::ACT_SIGNAL_HALT: return "ACT_SIGNAL_HALT";
    case BaseActivity_t::ACT_SIGNAL_LEFT: return "ACT_SIGNAL_LEFT";
    case BaseActivity_t::ACT_SIGNAL_RIGHT: return "ACT_SIGNAL_RIGHT";
    case BaseActivity_t::ACT_SIGNAL_TAKECOVER: return "ACT_SIGNAL_TAKECOVER";
    case BaseActivity_t::ACT_LOOKBACK_RIGHT: return "ACT_LOOKBACK_RIGHT";
    case BaseActivity_t::ACT_LOOKBACK_LEFT: return "ACT_LOOKBACK_LEFT";
    case BaseActivity_t::ACT_COWER: return "ACT_COWER";
    case BaseActivity_t::ACT_SMALL_FLINCH: return "ACT_SMALL_FLINCH";
    case BaseActivity_t::ACT_BIG_FLINCH: return "ACT_BIG_FLINCH";
    case BaseActivity_t::ACT_MELEE_ATTACK1: return "ACT_MELEE_ATTACK1";
    case BaseActivity_t::ACT_MELEE_ATTACK2: return "ACT_MELEE_ATTACK2";
    case BaseActivity_t::ACT_RELOAD: return "ACT_RELOAD";
    case BaseActivity_t::ACT_RELOAD_START: return "ACT_RELOAD_START";
    case BaseActivity_t::ACT_RELOAD_FINISH: return "ACT_RELOAD_FINISH";
    case BaseActivity_t::ACT_RELOAD_LOW: return "ACT_RELOAD_LOW";
    case BaseActivity_t::ACT_ARM: return "ACT_ARM";
    case BaseActivity_t::ACT_DISARM: return "ACT_DISARM";
    case BaseActivity_t::ACT_DROP_WEAPON: return "ACT_DROP_WEAPON";
    case BaseActivity_t::ACT_DROP_WEAPON_SHOTGUN: return "ACT_DROP_WEAPON_SHOTGUN";
    case BaseActivity_t::ACT_PICKUP_GROUND: return "ACT_PICKUP_GROUND";
    case BaseActivity_t::ACT_PICKUP_RACK: return "ACT_PICKUP_RACK";
    case BaseActivity_t::ACT_IDLE_ANGRY: return "ACT_IDLE_ANGRY";
    case BaseActivity_t::ACT_IDLE_RELAXED: return "ACT_IDLE_RELAXED";
    case BaseActivity_t::ACT_IDLE_STIMULATED: return "ACT_IDLE_STIMULATED";
    case BaseActivity_t::ACT_IDLE_AGITATED: return "ACT_IDLE_AGITATED";
    case BaseActivity_t::ACT_IDLE_STEALTH: return "ACT_IDLE_STEALTH";
    case BaseActivity_t::ACT_IDLE_HURT: return "ACT_IDLE_HURT";
    case BaseActivity_t::ACT_WALK_RELAXED: return "ACT_WALK_RELAXED";
    case BaseActivity_t::ACT_WALK_STIMULATED: return "ACT_WALK_STIMULATED";
    case BaseActivity_t::ACT_WALK_AGITATED: return "ACT_WALK_AGITATED";
    case BaseActivity_t::ACT_WALK_STEALTH: return "ACT_WALK_STEALTH";
    case BaseActivity_t::ACT_RUN_RELAXED: return "ACT_RUN_RELAXED";
    case BaseActivity_t::ACT_RUN_STIMULATED: return "ACT_RUN_STIMULATED";
    case BaseActivity_t::ACT_RUN_AGITATED: return "ACT_RUN_AGITATED";
    case BaseActivity_t::ACT_RUN_STEALTH: return "ACT_RUN_STEALTH";
    case BaseActivity_t::ACT_IDLE_AIM_RELAXED: return "ACT_IDLE_AIM_RELAXED";
    case BaseActivity_t::ACT_IDLE_AIM_STIMULATED: return "ACT_IDLE_AIM_STIMULATED";
    case BaseActivity_t::ACT_IDLE_AIM_AGITATED: return "ACT_IDLE_AIM_AGITATED";
    case BaseActivity_t::ACT_IDLE_AIM_STEALTH: return "ACT_IDLE_AIM_STEALTH";
    case BaseActivity_t::ACT_WALK_AIM_RELAXED: return "ACT_WALK_AIM_RELAXED";
    case BaseActivity_t::ACT_WALK_AIM_STIMULATED: return "ACT_WALK_AIM_STIMULATED";
    case BaseActivity_t::ACT_WALK_AIM_AGITATED: return "ACT_WALK_AIM_AGITATED";
    case BaseActivity_t::ACT_WALK_AIM_STEALTH: return "ACT_WALK_AIM_STEALTH";
    case BaseActivity_t::ACT_RUN_AIM_RELAXED: return "ACT_RUN_AIM_RELAXED";
    case BaseActivity_t::ACT_RUN_AIM_STIMULATED: return "ACT_RUN_AIM_STIMULATED";
    case BaseActivity_t::ACT_RUN_AIM_AGITATED: return "ACT_RUN_AIM_AGITATED";
    case BaseActivity_t::ACT_RUN_AIM_STEALTH: return "ACT_RUN_AIM_STEALTH";
    case BaseActivity_t::ACT_CROUCHIDLE_STIMULATED: return "ACT_CROUCHIDLE_STIMULATED";
    case BaseActivity_t::ACT_CROUCHIDLE_AIM_STIMULATED: return "ACT_CROUCHIDLE_AIM_STIMULATED";
    case BaseActivity_t::ACT_CROUCHIDLE_AGITATED: return "ACT_CROUCHIDLE_AGITATED";
    case BaseActivity_t::ACT_WALK_HURT: return "ACT_WALK_HURT";
    case BaseActivity_t::ACT_RUN_HURT: return "ACT_RUN_HURT";
    case BaseActivity_t::ACT_SPECIAL_ATTACK1: return "ACT_SPECIAL_ATTACK1";
    case BaseActivity_t::ACT_SPECIAL_ATTACK2: return "ACT_SPECIAL_ATTACK2";
    case BaseActivity_t::ACT_COMBAT_IDLE: return "ACT_COMBAT_IDLE";
    case BaseActivity_t::ACT_WALK_SCARED: return "ACT_WALK_SCARED";
    case BaseActivity_t::ACT_RUN_SCARED: return "ACT_RUN_SCARED";
    case BaseActivity_t::ACT_VICTORY_DANCE: return "ACT_VICTORY_DANCE";
    case BaseActivity_t::ACT_DIE_HEADSHOT: return "ACT_DIE_HEADSHOT";
    case BaseActivity_t::ACT_DIE_CHESTSHOT: return "ACT_DIE_CHESTSHOT";
    case BaseActivity_t::ACT_DIE_GUTSHOT: return "ACT_DIE_GUTSHOT";
    case BaseActivity_t::ACT_DIE_BACKSHOT: return "ACT_DIE_BACKSHOT";
    case BaseActivity_t::ACT_FLINCH_HEAD: return "ACT_FLINCH_HEAD";
    case BaseActivity_t::ACT_FLINCH_CHEST: return "ACT_FLINCH_CHEST";
    case BaseActivity_t::ACT_FLINCH_STOMACH: return "ACT_FLINCH_STOMACH";
    case BaseActivity_t::ACT_FLINCH_LEFTARM: return "ACT_FLINCH_LEFTARM";
    case BaseActivity_t::ACT_FLINCH_RIGHTARM: return "ACT_FLINCH_RIGHTARM";
    case BaseActivity_t::ACT_FLINCH_LEFTLEG: return "ACT_FLINCH_LEFTLEG";
    case BaseActivity_t::ACT_FLINCH_RIGHTLEG: return "ACT_FLINCH_RIGHTLEG";
    case BaseActivity_t::ACT_FLINCH_PHYSICS: return "ACT_FLINCH_PHYSICS";
    case BaseActivity_t::ACT_FLINCH_HEAD_BACK: return "ACT_FLINCH_HEAD_BACK";
    case BaseActivity_t::ACT_FLINCH_CHEST_BACK: return "ACT_FLINCH_CHEST_BACK";
    case BaseActivity_t::ACT_FLINCH_STOMACH_BACK: return "ACT_FLINCH_STOMACH_BACK";
    case BaseActivity_t::ACT_FLINCH_CROUCH_FRONT: return "ACT_FLINCH_CROUCH_FRONT";
    case BaseActivity_t::ACT_FLINCH_CROUCH_BACK: return "ACT_FLINCH_CROUCH_BACK";
    case BaseActivity_t::ACT_FLINCH_CROUCH_LEFT: return "ACT_FLINCH_CROUCH_LEFT";
    case BaseActivity_t::ACT_FLINCH_CROUCH_RIGHT: return "ACT_FLINCH_CROUCH_RIGHT";
    case BaseActivity_t::ACT_IDLE_ON_FIRE: return "ACT_IDLE_ON_FIRE";
    case BaseActivity_t::ACT_WALK_ON_FIRE: return "ACT_WALK_ON_FIRE";
    case BaseActivity_t::ACT_RUN_ON_FIRE: return "ACT_RUN_ON_FIRE";
    case BaseActivity_t::ACT_180_LEFT: return "ACT_180_LEFT";
    case BaseActivity_t::ACT_180_RIGHT: return "ACT_180_RIGHT";
    case BaseActivity_t::ACT_90_LEFT: return "ACT_90_LEFT";
    case BaseActivity_t::ACT_90_RIGHT: return "ACT_90_RIGHT";
    case BaseActivity_t::ACT_STEP_LEFT: return "ACT_STEP_LEFT";
    case BaseActivity_t::ACT_STEP_RIGHT: return "ACT_STEP_RIGHT";
    case BaseActivity_t::ACT_STEP_BACK: return "ACT_STEP_BACK";
    case BaseActivity_t::ACT_STEP_FORE: return "ACT_STEP_FORE";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK1: return "ACT_GESTURE_RANGE_ATTACK1";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK2: return "ACT_GESTURE_RANGE_ATTACK2";
    case BaseActivity_t::ACT_GESTURE_MELEE_ATTACK1: return "ACT_GESTURE_MELEE_ATTACK1";
    case BaseActivity_t::ACT_GESTURE_MELEE_ATTACK2: return "ACT_GESTURE_MELEE_ATTACK2";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK1_LOW: return "ACT_GESTURE_RANGE_ATTACK1_LOW";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK2_LOW: return "ACT_GESTURE_RANGE_ATTACK2_LOW";
    case BaseActivity_t::ACT_MELEE_ATTACK_SWING_GESTURE: return "ACT_MELEE_ATTACK_SWING_GESTURE";
    case BaseActivity_t::ACT_GESTURE_SMALL_FLINCH: return "ACT_GESTURE_SMALL_FLINCH";
    case BaseActivity_t::ACT_GESTURE_BIG_FLINCH: return "ACT_GESTURE_BIG_FLINCH";
    case BaseActivity_t::ACT_GESTURE_FLINCH_BLAST: return "ACT_GESTURE_FLINCH_BLAST";
    case BaseActivity_t::ACT_GESTURE_FLINCH_BLAST_SHOTGUN: return "ACT_GESTURE_FLINCH_BLAST_SHOTGUN";
    case BaseActivity_t::ACT_GESTURE_FLINCH_BLAST_DAMAGED: return "ACT_GESTURE_FLINCH_BLAST_DAMAGED";
    case BaseActivity_t::ACT_GESTURE_FLINCH_BLAST_DAMAGED_SHOTGUN: return "ACT_GESTURE_FLINCH_BLAST_DAMAGED_SHOTGUN";
    case BaseActivity_t::ACT_GESTURE_FLINCH_HEAD: return "ACT_GESTURE_FLINCH_HEAD";
    case BaseActivity_t::ACT_GESTURE_FLINCH_CHEST: return "ACT_GESTURE_FLINCH_CHEST";
    case BaseActivity_t::ACT_GESTURE_FLINCH_STOMACH: return "ACT_GESTURE_FLINCH_STOMACH";
    case BaseActivity_t::ACT_GESTURE_FLINCH_LEFTARM: return "ACT_GESTURE_FLINCH_LEFTARM";
    case BaseActivity_t::ACT_GESTURE_FLINCH_RIGHTARM: return "ACT_GESTURE_FLINCH_RIGHTARM";
    case BaseActivity_t::ACT_GESTURE_FLINCH_LEFTLEG: return "ACT_GESTURE_FLINCH_LEFTLEG";
    case BaseActivity_t::ACT_GESTURE_FLINCH_RIGHTLEG: return "ACT_GESTURE_FLINCH_RIGHTLEG";
    case BaseActivity_t::ACT_GESTURE_TURN_LEFT: return "ACT_GESTURE_TURN_LEFT";
    case BaseActivity_t::ACT_GESTURE_TURN_RIGHT: return "ACT_GESTURE_TURN_RIGHT";
    case BaseActivity_t::ACT_GESTURE_TURN_LEFT45: return "ACT_GESTURE_TURN_LEFT45";
    case BaseActivity_t::ACT_GESTURE_TURN_RIGHT45: return "ACT_GESTURE_TURN_RIGHT45";
    case BaseActivity_t::ACT_GESTURE_TURN_LEFT90: return "ACT_GESTURE_TURN_LEFT90";
    case BaseActivity_t::ACT_GESTURE_TURN_RIGHT90: return "ACT_GESTURE_TURN_RIGHT90";
    case BaseActivity_t::ACT_GESTURE_TURN_LEFT45_FLAT: return "ACT_GESTURE_TURN_LEFT45_FLAT";
    case BaseActivity_t::ACT_GESTURE_TURN_RIGHT45_FLAT: return "ACT_GESTURE_TURN_RIGHT45_FLAT";
    case BaseActivity_t::ACT_GESTURE_TURN_LEFT90_FLAT: return "ACT_GESTURE_TURN_LEFT90_FLAT";
    case BaseActivity_t::ACT_GESTURE_TURN_RIGHT90_FLAT: return "ACT_GESTURE_TURN_RIGHT90_FLAT";
    case BaseActivity_t::ACT_BARNACLE_HIT: return "ACT_BARNACLE_HIT";
    case BaseActivity_t::ACT_BARNACLE_PULL: return "ACT_BARNACLE_PULL";
    case BaseActivity_t::ACT_BARNACLE_CHOMP: return "ACT_BARNACLE_CHOMP";
    case BaseActivity_t::ACT_BARNACLE_CHEW: return "ACT_BARNACLE_CHEW";
    case BaseActivity_t::ACT_DO_NOT_DISTURB: return "ACT_DO_NOT_DISTURB";
    case BaseActivity_t::ACT_SPECIFIC_SEQUENCE: return "ACT_SPECIFIC_SEQUENCE";
    case BaseActivity_t::ACT_VM_DEPLOY: return "ACT_VM_DEPLOY";
    case BaseActivity_t::ACT_VM_RELOAD_EMPTY: return "ACT_VM_RELOAD_EMPTY";
    case BaseActivity_t::ACT_VM_DRAW: return "ACT_VM_DRAW";
    case BaseActivity_t::ACT_VM_HOLSTER: return "ACT_VM_HOLSTER";
    case BaseActivity_t::ACT_VM_IDLE: return "ACT_VM_IDLE";
    case BaseActivity_t::ACT_VM_FIDGET: return "ACT_VM_FIDGET";
    case BaseActivity_t::ACT_VM_PULLBACK: return "ACT_VM_PULLBACK";
    case BaseActivity_t::ACT_VM_PULLBACK_HIGH: return "ACT_VM_PULLBACK_HIGH";
    case BaseActivity_t::ACT_VM_PULLBACK_LOW: return "ACT_VM_PULLBACK_LOW";
    case BaseActivity_t::ACT_VM_THROW: return "ACT_VM_THROW";
    case BaseActivity_t::ACT_VM_DROP: return "ACT_VM_DROP";
    case BaseActivity_t::ACT_VM_PULLPIN: return "ACT_VM_PULLPIN";
    case BaseActivity_t::ACT_VM_PRIMARYATTACK: return "ACT_VM_PRIMARYATTACK";
    case BaseActivity_t::ACT_VM_SECONDARYATTACK: return "ACT_VM_SECONDARYATTACK";
    case BaseActivity_t::ACT_VM_RELOAD: return "ACT_VM_RELOAD";
    case BaseActivity_t::ACT_VM_DRYFIRE: return "ACT_VM_DRYFIRE";
    case BaseActivity_t::ACT_VM_HITLEFT: return "ACT_VM_HITLEFT";
    case BaseActivity_t::ACT_VM_HITLEFT2: return "ACT_VM_HITLEFT2";
    case BaseActivity_t::ACT_VM_HITRIGHT: return "ACT_VM_HITRIGHT";
    case BaseActivity_t::ACT_VM_HITRIGHT2: return "ACT_VM_HITRIGHT2";
    case BaseActivity_t::ACT_VM_HITCENTER: return "ACT_VM_HITCENTER";
    case BaseActivity_t::ACT_VM_HITCENTER2: return "ACT_VM_HITCENTER2";
    case BaseActivity_t::ACT_VM_MISSLEFT: return "ACT_VM_MISSLEFT";
    case BaseActivity_t::ACT_VM_MISSLEFT2: return "ACT_VM_MISSLEFT2";
    case BaseActivity_t::ACT_VM_MISSRIGHT: return "ACT_VM_MISSRIGHT";
    case BaseActivity_t::ACT_VM_MISSRIGHT2: return "ACT_VM_MISSRIGHT2";
    case BaseActivity_t::ACT_VM_MISSCENTER: return "ACT_VM_MISSCENTER";
    case BaseActivity_t::ACT_VM_MISSCENTER2: return "ACT_VM_MISSCENTER2";
    case BaseActivity_t::ACT_VM_HAULBACK: return "ACT_VM_HAULBACK";
    case BaseActivity_t::ACT_VM_SWINGHARD: return "ACT_VM_SWINGHARD";
    case BaseActivity_t::ACT_VM_SWINGMISS: return "ACT_VM_SWINGMISS";
    case BaseActivity_t::ACT_VM_SWINGHIT: return "ACT_VM_SWINGHIT";
    case BaseActivity_t::ACT_VM_IDLE_TO_LOWERED: return "ACT_VM_IDLE_TO_LOWERED";
    case BaseActivity_t::ACT_VM_IDLE_LOWERED: return "ACT_VM_IDLE_LOWERED";
    case BaseActivity_t::ACT_VM_LOWERED_TO_IDLE: return "ACT_VM_LOWERED_TO_IDLE";
    case BaseActivity_t::ACT_VM_RECOIL1: return "ACT_VM_RECOIL1";
    case BaseActivity_t::ACT_VM_RECOIL2: return "ACT_VM_RECOIL2";
    case BaseActivity_t::ACT_VM_RECOIL3: return "ACT_VM_RECOIL3";
    case BaseActivity_t::ACT_VM_PICKUP: return "ACT_VM_PICKUP";
    case BaseActivity_t::ACT_VM_RELEASE: return "ACT_VM_RELEASE";
    case BaseActivity_t::ACT_VM_MAUL_LOOP: return "ACT_VM_MAUL_LOOP";
    case BaseActivity_t::ACT_VM_ATTACH_SILENCER: return "ACT_VM_ATTACH_SILENCER";
    case BaseActivity_t::ACT_VM_DETACH_SILENCER: return "ACT_VM_DETACH_SILENCER";
    case BaseActivity_t::ACT_SLAM_STICKWALL_IDLE: return "ACT_SLAM_STICKWALL_IDLE";
    case BaseActivity_t::ACT_SLAM_STICKWALL_ND_IDLE: return "ACT_SLAM_STICKWALL_ND_IDLE";
    case BaseActivity_t::ACT_SLAM_STICKWALL_ATTACH: return "ACT_SLAM_STICKWALL_ATTACH";
    case BaseActivity_t::ACT_SLAM_STICKWALL_ATTACH2: return "ACT_SLAM_STICKWALL_ATTACH2";
    case BaseActivity_t::ACT_SLAM_STICKWALL_ND_ATTACH: return "ACT_SLAM_STICKWALL_ND_ATTACH";
    case BaseActivity_t::ACT_SLAM_STICKWALL_ND_ATTACH2: return "ACT_SLAM_STICKWALL_ND_ATTACH2";
    case BaseActivity_t::ACT_SLAM_STICKWALL_DETONATE: return "ACT_SLAM_STICKWALL_DETONATE";
    case BaseActivity_t::ACT_SLAM_STICKWALL_DETONATOR_HOLSTER: return "ACT_SLAM_STICKWALL_DETONATOR_HOLSTER";
    case BaseActivity_t::ACT_SLAM_STICKWALL_DRAW: return "ACT_SLAM_STICKWALL_DRAW";
    case BaseActivity_t::ACT_SLAM_STICKWALL_ND_DRAW: return "ACT_SLAM_STICKWALL_ND_DRAW";
    case BaseActivity_t::ACT_SLAM_STICKWALL_TO_THROW: return "ACT_SLAM_STICKWALL_TO_THROW";
    case BaseActivity_t::ACT_SLAM_STICKWALL_TO_THROW_ND: return "ACT_SLAM_STICKWALL_TO_THROW_ND";
    case BaseActivity_t::ACT_SLAM_STICKWALL_TO_TRIPMINE_ND: return "ACT_SLAM_STICKWALL_TO_TRIPMINE_ND";
    case BaseActivity_t::ACT_SLAM_THROW_IDLE: return "ACT_SLAM_THROW_IDLE";
    case BaseActivity_t::ACT_SLAM_THROW_ND_IDLE: return "ACT_SLAM_THROW_ND_IDLE";
    case BaseActivity_t::ACT_SLAM_THROW_THROW: return "ACT_SLAM_THROW_THROW";
    case BaseActivity_t::ACT_SLAM_THROW_THROW2: return "ACT_SLAM_THROW_THROW2";
    case BaseActivity_t::ACT_SLAM_THROW_THROW_ND: return "ACT_SLAM_THROW_THROW_ND";
    case BaseActivity_t::ACT_SLAM_THROW_THROW_ND2: return "ACT_SLAM_THROW_THROW_ND2";
    case BaseActivity_t::ACT_SLAM_THROW_DRAW: return "ACT_SLAM_THROW_DRAW";
    case BaseActivity_t::ACT_SLAM_THROW_ND_DRAW: return "ACT_SLAM_THROW_ND_DRAW";
    case BaseActivity_t::ACT_SLAM_THROW_TO_STICKWALL: return "ACT_SLAM_THROW_TO_STICKWALL";
    case BaseActivity_t::ACT_SLAM_THROW_TO_STICKWALL_ND: return "ACT_SLAM_THROW_TO_STICKWALL_ND";
    case BaseActivity_t::ACT_SLAM_THROW_DETONATE: return "ACT_SLAM_THROW_DETONATE";
    case BaseActivity_t::ACT_SLAM_THROW_DETONATOR_HOLSTER: return "ACT_SLAM_THROW_DETONATOR_HOLSTER";
    case BaseActivity_t::ACT_SLAM_THROW_TO_TRIPMINE_ND: return "ACT_SLAM_THROW_TO_TRIPMINE_ND";
    case BaseActivity_t::ACT_SLAM_TRIPMINE_IDLE: return "ACT_SLAM_TRIPMINE_IDLE";
    case BaseActivity_t::ACT_SLAM_TRIPMINE_DRAW: return "ACT_SLAM_TRIPMINE_DRAW";
    case BaseActivity_t::ACT_SLAM_TRIPMINE_ATTACH: return "ACT_SLAM_TRIPMINE_ATTACH";
    case BaseActivity_t::ACT_SLAM_TRIPMINE_ATTACH2: return "ACT_SLAM_TRIPMINE_ATTACH2";
    case BaseActivity_t::ACT_SLAM_TRIPMINE_TO_STICKWALL_ND: return "ACT_SLAM_TRIPMINE_TO_STICKWALL_ND";
    case BaseActivity_t::ACT_SLAM_TRIPMINE_TO_THROW_ND: return "ACT_SLAM_TRIPMINE_TO_THROW_ND";
    case BaseActivity_t::ACT_SLAM_DETONATOR_IDLE: return "ACT_SLAM_DETONATOR_IDLE";
    case BaseActivity_t::ACT_SLAM_DETONATOR_DRAW: return "ACT_SLAM_DETONATOR_DRAW";
    case BaseActivity_t::ACT_SLAM_DETONATOR_DETONATE: return "ACT_SLAM_DETONATOR_DETONATE";
    case BaseActivity_t::ACT_SLAM_DETONATOR_HOLSTER: return "ACT_SLAM_DETONATOR_HOLSTER";
    case BaseActivity_t::ACT_SLAM_DETONATOR_STICKWALL_DRAW: return "ACT_SLAM_DETONATOR_STICKWALL_DRAW";
    case BaseActivity_t::ACT_SLAM_DETONATOR_THROW_DRAW: return "ACT_SLAM_DETONATOR_THROW_DRAW";
    case BaseActivity_t::ACT_SHOTGUN_RELOAD_START: return "ACT_SHOTGUN_RELOAD_START";
    case BaseActivity_t::ACT_SHOTGUN_RELOAD_FINISH: return "ACT_SHOTGUN_RELOAD_FINISH";
    case BaseActivity_t::ACT_SHOTGUN_PUMP: return "ACT_SHOTGUN_PUMP";
    case BaseActivity_t::ACT_SMG2_IDLE2: return "ACT_SMG2_IDLE2";
    case BaseActivity_t::ACT_SMG2_FIRE2: return "ACT_SMG2_FIRE2";
    case BaseActivity_t::ACT_SMG2_DRAW2: return "ACT_SMG2_DRAW2";
    case BaseActivity_t::ACT_SMG2_RELOAD2: return "ACT_SMG2_RELOAD2";
    case BaseActivity_t::ACT_SMG2_DRYFIRE2: return "ACT_SMG2_DRYFIRE2";
    case BaseActivity_t::ACT_SMG2_TOAUTO: return "ACT_SMG2_TOAUTO";
    case BaseActivity_t::ACT_SMG2_TOBURST: return "ACT_SMG2_TOBURST";
    case BaseActivity_t::ACT_PHYSCANNON_UPGRADE: return "ACT_PHYSCANNON_UPGRADE";
    case BaseActivity_t::ACT_RANGE_ATTACK_AR1: return "ACT_RANGE_ATTACK_AR1";
    case BaseActivity_t::ACT_RANGE_ATTACK_AR2: return "ACT_RANGE_ATTACK_AR2";
    case BaseActivity_t::ACT_RANGE_ATTACK_AR2_LOW: return "ACT_RANGE_ATTACK_AR2_LOW";
    case BaseActivity_t::ACT_RANGE_ATTACK_AR2_GRENADE: return "ACT_RANGE_ATTACK_AR2_GRENADE";
    case BaseActivity_t::ACT_RANGE_ATTACK_HMG1: return "ACT_RANGE_ATTACK_HMG1";
    case BaseActivity_t::ACT_RANGE_ATTACK_ML: return "ACT_RANGE_ATTACK_ML";
    case BaseActivity_t::ACT_RANGE_ATTACK_SMG1: return "ACT_RANGE_ATTACK_SMG1";
    case BaseActivity_t::ACT_RANGE_ATTACK_SMG1_LOW: return "ACT_RANGE_ATTACK_SMG1_LOW";
    case BaseActivity_t::ACT_RANGE_ATTACK_SMG2: return "ACT_RANGE_ATTACK_SMG2";
    case BaseActivity_t::ACT_RANGE_ATTACK_SHOTGUN: return "ACT_RANGE_ATTACK_SHOTGUN";
    case BaseActivity_t::ACT_RANGE_ATTACK_SHOTGUN_LOW: return "ACT_RANGE_ATTACK_SHOTGUN_LOW";
    case BaseActivity_t::ACT_RANGE_ATTACK_PISTOL: return "ACT_RANGE_ATTACK_PISTOL";
    case BaseActivity_t::ACT_RANGE_ATTACK_PISTOL_LOW: return "ACT_RANGE_ATTACK_PISTOL_LOW";
    case BaseActivity_t::ACT_RANGE_ATTACK_SLAM: return "ACT_RANGE_ATTACK_SLAM";
    case BaseActivity_t::ACT_RANGE_ATTACK_TRIPWIRE: return "ACT_RANGE_ATTACK_TRIPWIRE";
    case BaseActivity_t::ACT_RANGE_ATTACK_THROW: return "ACT_RANGE_ATTACK_THROW";
    case BaseActivity_t::ACT_RANGE_ATTACK_SNIPER_RIFLE: return "ACT_RANGE_ATTACK_SNIPER_RIFLE";
    case BaseActivity_t::ACT_RANGE_ATTACK_RPG: return "ACT_RANGE_ATTACK_RPG";
    case BaseActivity_t::ACT_MELEE_ATTACK_SWING: return "ACT_MELEE_ATTACK_SWING";
    case BaseActivity_t::ACT_RANGE_AIM_LOW: return "ACT_RANGE_AIM_LOW";
    case BaseActivity_t::ACT_RANGE_AIM_SMG1_LOW: return "ACT_RANGE_AIM_SMG1_LOW";
    case BaseActivity_t::ACT_RANGE_AIM_PISTOL_LOW: return "ACT_RANGE_AIM_PISTOL_LOW";
    case BaseActivity_t::ACT_RANGE_AIM_AR2_LOW: return "ACT_RANGE_AIM_AR2_LOW";
    case BaseActivity_t::ACT_COVER_PISTOL_LOW: return "ACT_COVER_PISTOL_LOW";
    case BaseActivity_t::ACT_COVER_SMG1_LOW: return "ACT_COVER_SMG1_LOW";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK_AR1: return "ACT_GESTURE_RANGE_ATTACK_AR1";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK_AR2: return "ACT_GESTURE_RANGE_ATTACK_AR2";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK_AR2_GRENADE: return "ACT_GESTURE_RANGE_ATTACK_AR2_GRENADE";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK_HMG1: return "ACT_GESTURE_RANGE_ATTACK_HMG1";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK_ML: return "ACT_GESTURE_RANGE_ATTACK_ML";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK_SMG1: return "ACT_GESTURE_RANGE_ATTACK_SMG1";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK_SMG1_LOW: return "ACT_GESTURE_RANGE_ATTACK_SMG1_LOW";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK_SMG2: return "ACT_GESTURE_RANGE_ATTACK_SMG2";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK_SHOTGUN: return "ACT_GESTURE_RANGE_ATTACK_SHOTGUN";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK_PISTOL: return "ACT_GESTURE_RANGE_ATTACK_PISTOL";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK_PISTOL_LOW: return "ACT_GESTURE_RANGE_ATTACK_PISTOL_LOW";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK_SLAM: return "ACT_GESTURE_RANGE_ATTACK_SLAM";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK_TRIPWIRE: return "ACT_GESTURE_RANGE_ATTACK_TRIPWIRE";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK_THROW: return "ACT_GESTURE_RANGE_ATTACK_THROW";
    case BaseActivity_t::ACT_GESTURE_RANGE_ATTACK_SNIPER_RIFLE: return "ACT_GESTURE_RANGE_ATTACK_SNIPER_RIFLE";
    case BaseActivity_t::ACT_GESTURE_MELEE_ATTACK_SWING: return "ACT_GESTURE_MELEE_ATTACK_SWING";
    case BaseActivity_t::ACT_IDLE_RIFLE: return "ACT_IDLE_RIFLE";
    case BaseActivity_t::ACT_IDLE_SMG1: return "ACT_IDLE_SMG1";
    case BaseActivity_t::ACT_IDLE_ANGRY_SMG1: return "ACT_IDLE_ANGRY_SMG1";
    case BaseActivity_t::ACT_IDLE_PISTOL: return "ACT_IDLE_PISTOL";
    case BaseActivity_t::ACT_IDLE_ANGRY_PISTOL: return "ACT_IDLE_ANGRY_PISTOL";
    case BaseActivity_t::ACT_IDLE_ANGRY_SHOTGUN: return "ACT_IDLE_ANGRY_SHOTGUN";
    case BaseActivity_t::ACT_IDLE_STEALTH_PISTOL: return "ACT_IDLE_STEALTH_PISTOL";
    case BaseActivity_t::ACT_IDLE_PACKAGE: return "ACT_IDLE_PACKAGE";
    case BaseActivity_t::ACT_WALK_PACKAGE: return "ACT_WALK_PACKAGE";
    case BaseActivity_t::ACT_IDLE_SUITCASE: return "ACT_IDLE_SUITCASE";
    case BaseActivity_t::ACT_WALK_SUITCASE: return "ACT_WALK_SUITCASE";
    case BaseActivity_t::ACT_IDLE_SMG1_RELAXED: return "ACT_IDLE_SMG1_RELAXED";
    case BaseActivity_t::ACT_IDLE_SMG1_STIMULATED: return "ACT_IDLE_SMG1_STIMULATED";
    case BaseActivity_t::ACT_WALK_RIFLE_RELAXED: return "ACT_WALK_RIFLE_RELAXED";
    case BaseActivity_t::ACT_RUN_RIFLE_RELAXED: return "ACT_RUN_RIFLE_RELAXED";
    case BaseActivity_t::ACT_WALK_RIFLE_STIMULATED: return "ACT_WALK_RIFLE_STIMULATED";
    case BaseActivity_t::ACT_RUN_RIFLE_STIMULATED: return "ACT_RUN_RIFLE_STIMULATED";
    case BaseActivity_t::ACT_IDLE_AIM_RIFLE_STIMULATED: return "ACT_IDLE_AIM_RIFLE_STIMULATED";
    case BaseActivity_t::ACT_WALK_AIM_RIFLE_STIMULATED: return "ACT_WALK_AIM_RIFLE_STIMULATED";
    case BaseActivity_t::ACT_RUN_AIM_RIFLE_STIMULATED: return "ACT_RUN_AIM_RIFLE_STIMULATED";
    case BaseActivity_t::ACT_IDLE_SHOTGUN_RELAXED: return "ACT_IDLE_SHOTGUN_RELAXED";
    case BaseActivity_t::ACT_IDLE_SHOTGUN_STIMULATED: return "ACT_IDLE_SHOTGUN_STIMULATED";
    case BaseActivity_t::ACT_IDLE_SHOTGUN_AGITATED: return "ACT_IDLE_SHOTGUN_AGITATED";
    case BaseActivity_t::ACT_WALK_ANGRY: return "ACT_WALK_ANGRY";
    case BaseActivity_t::ACT_POLICE_HARASS1: return "ACT_POLICE_HARASS1";
    case BaseActivity_t::ACT_POLICE_HARASS2: return "ACT_POLICE_HARASS2";
    case BaseActivity_t::ACT_IDLE_MANNEDGUN: return "ACT_IDLE_MANNEDGUN";
    case BaseActivity_t::ACT_IDLE_MELEE: return "ACT_IDLE_MELEE";
    case BaseActivity_t::ACT_IDLE_ANGRY_MELEE: return "ACT_IDLE_ANGRY_MELEE";
    case BaseActivity_t::ACT_IDLE_RPG_RELAXED: return "ACT_IDLE_RPG_RELAXED";
    case BaseActivity_t::ACT_IDLE_RPG: return "ACT_IDLE_RPG";
    case BaseActivity_t::ACT_IDLE_ANGRY_RPG: return "ACT_IDLE_ANGRY_RPG";
    case BaseActivity_t::ACT_COVER_LOW_RPG: return "ACT_COVER_LOW_RPG";
    case BaseActivity_t::ACT_WALK_RPG: return "ACT_WALK_RPG";
    case BaseActivity_t::ACT_RUN_RPG: return "ACT_RUN_RPG";
    case BaseActivity_t::ACT_WALK_CROUCH_RPG: return "ACT_WALK_CROUCH_RPG";
    case BaseActivity_t::ACT_RUN_CROUCH_RPG: return "ACT_RUN_CROUCH_RPG";
    case BaseActivity_t::ACT_WALK_RPG_RELAXED: return "ACT_WALK_RPG_RELAXED";
    case BaseActivity_t::ACT_RUN_RPG_RELAXED: return "ACT_RUN_RPG_RELAXED";
    case BaseActivity_t::ACT_WALK_RIFLE: return "ACT_WALK_RIFLE";
    case BaseActivity_t::ACT_WALK_AIM_RIFLE: return "ACT_WALK_AIM_RIFLE";
    case BaseActivity_t::ACT_WALK_CROUCH_RIFLE: return "ACT_WALK_CROUCH_RIFLE";
    case BaseActivity_t::ACT_WALK_CROUCH_AIM_RIFLE: return "ACT_WALK_CROUCH_AIM_RIFLE";
    case BaseActivity_t::ACT_RUN_RIFLE: return "ACT_RUN_RIFLE";
    case BaseActivity_t::ACT_RUN_AIM_RIFLE: return "ACT_RUN_AIM_RIFLE";
    case BaseActivity_t::ACT_RUN_CROUCH_RIFLE: return "ACT_RUN_CROUCH_RIFLE";
    case BaseActivity_t::ACT_RUN_CROUCH_AIM_RIFLE: return "ACT_RUN_CROUCH_AIM_RIFLE";
    case BaseActivity_t::ACT_RUN_STEALTH_PISTOL: return "ACT_RUN_STEALTH_PISTOL";
    case BaseActivity_t::ACT_WALK_AIM_SHOTGUN: return "ACT_WALK_AIM_SHOTGUN";
    case BaseActivity_t::ACT_RUN_AIM_SHOTGUN: return "ACT_RUN_AIM_SHOTGUN";
    case BaseActivity_t::ACT_WALK_PISTOL: return "ACT_WALK_PISTOL";
    case BaseActivity_t::ACT_RUN_PISTOL: return "ACT_RUN_PISTOL";
    case BaseActivity_t::ACT_WALK_AIM_PISTOL: return "ACT_WALK_AIM_PISTOL";
    case BaseActivity_t::ACT_RUN_AIM_PISTOL: return "ACT_RUN_AIM_PISTOL";
    case BaseActivity_t::ACT_WALK_STEALTH_PISTOL: return "ACT_WALK_STEALTH_PISTOL";
    case BaseActivity_t::ACT_WALK_AIM_STEALTH_PISTOL: return "ACT_WALK_AIM_STEALTH_PISTOL";
    case BaseActivity_t::ACT_RUN_AIM_STEALTH_PISTOL: return "ACT_RUN_AIM_STEALTH_PISTOL";
    case BaseActivity_t::ACT_RELOAD_PISTOL: return "ACT_RELOAD_PISTOL";
    case BaseActivity_t::ACT_RELOAD_PISTOL_LOW: return "ACT_RELOAD_PISTOL_LOW";
    case BaseActivity_t::ACT_RELOAD_SMG1: return "ACT_RELOAD_SMG1";
    case BaseActivity_t::ACT_RELOAD_SMG1_LOW: return "ACT_RELOAD_SMG1_LOW";
    case BaseActivity_t::ACT_RELOAD_SHOTGUN: return "ACT_RELOAD_SHOTGUN";
    case BaseActivity_t::ACT_RELOAD_SHOTGUN_LOW: return "ACT_RELOAD_SHOTGUN_LOW";
    case BaseActivity_t::ACT_GESTURE_RELOAD: return "ACT_GESTURE_RELOAD";
    case BaseActivity_t::ACT_GESTURE_RELOAD_PISTOL: return "ACT_GESTURE_RELOAD_PISTOL";
    case BaseActivity_t::ACT_GESTURE_RELOAD_SMG1: return "ACT_GESTURE_RELOAD_SMG1";
    case BaseActivity_t::ACT_GESTURE_RELOAD_SHOTGUN: return "ACT_GESTURE_RELOAD_SHOTGUN";
    case BaseActivity_t::ACT_BUSY_LEAN_LEFT: return "ACT_BUSY_LEAN_LEFT";
    case BaseActivity_t::ACT_BUSY_LEAN_LEFT_ENTRY: return "ACT_BUSY_LEAN_LEFT_ENTRY";
    case BaseActivity_t::ACT_BUSY_LEAN_LEFT_EXIT: return "ACT_BUSY_LEAN_LEFT_EXIT";
    case BaseActivity_t::ACT_BUSY_LEAN_BACK: return "ACT_BUSY_LEAN_BACK";
    case BaseActivity_t::ACT_BUSY_LEAN_BACK_ENTRY: return "ACT_BUSY_LEAN_BACK_ENTRY";
    case BaseActivity_t::ACT_BUSY_LEAN_BACK_EXIT: return "ACT_BUSY_LEAN_BACK_EXIT";
    case BaseActivity_t::ACT_BUSY_SIT_GROUND: return "ACT_BUSY_SIT_GROUND";
    case BaseActivity_t::ACT_BUSY_SIT_GROUND_ENTRY: return "ACT_BUSY_SIT_GROUND_ENTRY";
    case BaseActivity_t::ACT_BUSY_SIT_GROUND_EXIT: return "ACT_BUSY_SIT_GROUND_EXIT";
    case BaseActivity_t::ACT_BUSY_SIT_CHAIR: return "ACT_BUSY_SIT_CHAIR";
    case BaseActivity_t::ACT_BUSY_SIT_CHAIR_ENTRY: return "ACT_BUSY_SIT_CHAIR_ENTRY";
    case BaseActivity_t::ACT_BUSY_SIT_CHAIR_EXIT: return "ACT_BUSY_SIT_CHAIR_EXIT";
    case BaseActivity_t::ACT_BUSY_STAND: return "ACT_BUSY_STAND";
    case BaseActivity_t::ACT_BUSY_QUEUE: return "ACT_BUSY_QUEUE";
    case BaseActivity_t::ACT_DUCK_DODGE: return "ACT_DUCK_DODGE";
    case BaseActivity_t::ACT_DIE_BARNACLE_SWALLOW: return "ACT_DIE_BARNACLE_SWALLOW";
    case BaseActivity_t::ACT_GESTURE_BARNACLE_STRANGLE: return "ACT_GESTURE_BARNACLE_STRANGLE";
    case BaseActivity_t::ACT_DIE_FRONTSIDE: return "ACT_DIE_FRONTSIDE";
    case BaseActivity_t::ACT_DIE_RIGHTSIDE: return "ACT_DIE_RIGHTSIDE";
    case BaseActivity_t::ACT_DIE_BACKSIDE: return "ACT_DIE_BACKSIDE";
    case BaseActivity_t::ACT_DIE_LEFTSIDE: return "ACT_DIE_LEFTSIDE";
    case BaseActivity_t::ACT_DIE_CROUCH_FRONTSIDE: return "ACT_DIE_CROUCH_FRONTSIDE";
    case BaseActivity_t::ACT_DIE_CROUCH_RIGHTSIDE: return "ACT_DIE_CROUCH_RIGHTSIDE";
    case BaseActivity_t::ACT_DIE_CROUCH_BACKSIDE: return "ACT_DIE_CROUCH_BACKSIDE";
    case BaseActivity_t::ACT_DIE_CROUCH_LEFTSIDE: return "ACT_DIE_CROUCH_LEFTSIDE";
    case BaseActivity_t::ACT_DIE_INCAP: return "ACT_DIE_INCAP";
    case BaseActivity_t::ACT_DIE_STANDING: return "ACT_DIE_STANDING";
    case BaseActivity_t::ACT_OPEN_DOOR: return "ACT_OPEN_DOOR";
    case BaseActivity_t::ACT_DI_ALYX_ZOMBIE_MELEE: return "ACT_DI_ALYX_ZOMBIE_MELEE";
    case BaseActivity_t::ACT_DI_ALYX_ZOMBIE_TORSO_MELEE: return "ACT_DI_ALYX_ZOMBIE_TORSO_MELEE";
    case BaseActivity_t::ACT_DI_ALYX_HEADCRAB_MELEE: return "ACT_DI_ALYX_HEADCRAB_MELEE";
    case BaseActivity_t::ACT_DI_ALYX_ANTLION: return "ACT_DI_ALYX_ANTLION";
    case BaseActivity_t::ACT_DI_ALYX_ZOMBIE_SHOTGUN64: return "ACT_DI_ALYX_ZOMBIE_SHOTGUN64";
    case BaseActivity_t::ACT_DI_ALYX_ZOMBIE_SHOTGUN26: return "ACT_DI_ALYX_ZOMBIE_SHOTGUN26";
    case BaseActivity_t::ACT_READINESS_RELAXED_TO_STIMULATED: return "ACT_READINESS_RELAXED_TO_STIMULATED";
    case BaseActivity_t::ACT_READINESS_RELAXED_TO_STIMULATED_WALK: return "ACT_READINESS_RELAXED_TO_STIMULATED_WALK";
    case BaseActivity_t::ACT_READINESS_AGITATED_TO_STIMULATED: return "ACT_READINESS_AGITATED_TO_STIMULATED";
    case BaseActivity_t::ACT_READINESS_STIMULATED_TO_RELAXED: return "ACT_READINESS_STIMULATED_TO_RELAXED";
    case BaseActivity_t::ACT_READINESS_PISTOL_RELAXED_TO_STIMULATED: return "ACT_READINESS_PISTOL_RELAXED_TO_STIMULATED";
    case BaseActivity_t::ACT_READINESS_PISTOL_RELAXED_TO_STIMULATED_WALK: return "ACT_READINESS_PISTOL_RELAXED_TO_STIMULATED_WALK";
    case BaseActivity_t::ACT_READINESS_PISTOL_AGITATED_TO_STIMULATED: return "ACT_READINESS_PISTOL_AGITATED_TO_STIMULATED";
    case BaseActivity_t::ACT_READINESS_PISTOL_STIMULATED_TO_RELAXED: return "ACT_READINESS_PISTOL_STIMULATED_TO_RELAXED";
    case BaseActivity_t::ACT_IDLE_CARRY: return "ACT_IDLE_CARRY";
    case BaseActivity_t::ACT_WALK_CARRY: return "ACT_WALK_CARRY";
    case BaseActivity_t::ACT_STARTDYING: return "ACT_STARTDYING";
    case BaseActivity_t::ACT_DYINGLOOP: return "ACT_DYINGLOOP";
    case BaseActivity_t::ACT_DYINGTODEAD: return "ACT_DYINGTODEAD";
    case BaseActivity_t::ACT_RIDE_MANNED_GUN: return "ACT_RIDE_MANNED_GUN";
    case BaseActivity_t::ACT_VM_SPRINT_ENTER: return "ACT_VM_SPRINT_ENTER";
    case BaseActivity_t::ACT_VM_SPRINT_IDLE: return "ACT_VM_SPRINT_IDLE";
    case BaseActivity_t::ACT_VM_SPRINT_LEAVE: return "ACT_VM_SPRINT_LEAVE";
    case BaseActivity_t::ACT_FIRE_START: return "ACT_FIRE_START";
    case BaseActivity_t::ACT_FIRE_LOOP: return "ACT_FIRE_LOOP";
    case BaseActivity_t::ACT_FIRE_END: return "ACT_FIRE_END";
    case BaseActivity_t::ACT_CROUCHING_GRENADEIDLE: return "ACT_CROUCHING_GRENADEIDLE";
    case BaseActivity_t::ACT_CROUCHING_GRENADEREADY: return "ACT_CROUCHING_GRENADEREADY";
    case BaseActivity_t::ACT_CROUCHING_PRIMARYATTACK: return "ACT_CROUCHING_PRIMARYATTACK";
    case BaseActivity_t::ACT_OVERLAY_GRENADEIDLE: return "ACT_OVERLAY_GRENADEIDLE";
    case BaseActivity_t::ACT_OVERLAY_GRENADEREADY: return "ACT_OVERLAY_GRENADEREADY";
    case BaseActivity_t::ACT_OVERLAY_PRIMARYATTACK: return "ACT_OVERLAY_PRIMARYATTACK";
    case BaseActivity_t::ACT_OVERLAY_SHIELD_UP: return "ACT_OVERLAY_SHIELD_UP";
    case BaseActivity_t::ACT_OVERLAY_SHIELD_DOWN: return "ACT_OVERLAY_SHIELD_DOWN";
    case BaseActivity_t::ACT_OVERLAY_SHIELD_UP_IDLE: return "ACT_OVERLAY_SHIELD_UP_IDLE";
    case BaseActivity_t::ACT_OVERLAY_SHIELD_ATTACK: return "ACT_OVERLAY_SHIELD_ATTACK";
    case BaseActivity_t::ACT_OVERLAY_SHIELD_KNOCKBACK: return "ACT_OVERLAY_SHIELD_KNOCKBACK";
    case BaseActivity_t::ACT_SHIELD_UP: return "ACT_SHIELD_UP";
    case BaseActivity_t::ACT_SHIELD_DOWN: return "ACT_SHIELD_DOWN";
    case BaseActivity_t::ACT_SHIELD_UP_IDLE: return "ACT_SHIELD_UP_IDLE";
    case BaseActivity_t::ACT_SHIELD_ATTACK: return "ACT_SHIELD_ATTACK";
    case BaseActivity_t::ACT_SHIELD_KNOCKBACK: return "ACT_SHIELD_KNOCKBACK";
    case BaseActivity_t::ACT_CROUCHING_SHIELD_UP: return "ACT_CROUCHING_SHIELD_UP";
    case BaseActivity_t::ACT_CROUCHING_SHIELD_DOWN: return "ACT_CROUCHING_SHIELD_DOWN";
    case BaseActivity_t::ACT_CROUCHING_SHIELD_UP_IDLE: return "ACT_CROUCHING_SHIELD_UP_IDLE";
    case BaseActivity_t::ACT_CROUCHING_SHIELD_ATTACK: return "ACT_CROUCHING_SHIELD_ATTACK";
    case BaseActivity_t::ACT_CROUCHING_SHIELD_KNOCKBACK: return "ACT_CROUCHING_SHIELD_KNOCKBACK";
    case BaseActivity_t::ACT_TURNRIGHT45: return "ACT_TURNRIGHT45";
    case BaseActivity_t::ACT_TURNLEFT45: return "ACT_TURNLEFT45";
    case BaseActivity_t::ACT_TURN: return "ACT_TURN";
    case BaseActivity_t::ACT_OBJ_ASSEMBLING: return "ACT_OBJ_ASSEMBLING";
    case BaseActivity_t::ACT_OBJ_DISMANTLING: return "ACT_OBJ_DISMANTLING";
    case BaseActivity_t::ACT_OBJ_STARTUP: return "ACT_OBJ_STARTUP";
    case BaseActivity_t::ACT_OBJ_RUNNING: return "ACT_OBJ_RUNNING";
    case BaseActivity_t::ACT_OBJ_IDLE: return "ACT_OBJ_IDLE";
    case BaseActivity_t::ACT_OBJ_PLACING: return "ACT_OBJ_PLACING";
    case BaseActivity_t::ACT_OBJ_DETERIORATING: return "ACT_OBJ_DETERIORATING";
    case BaseActivity_t::ACT_OBJ_UPGRADING: return "ACT_OBJ_UPGRADING";
    case BaseActivity_t::ACT_DEPLOY: return "ACT_DEPLOY";
    case BaseActivity_t::ACT_DEPLOY_IDLE: return "ACT_DEPLOY_IDLE";
    case BaseActivity_t::ACT_UNDEPLOY: return "ACT_UNDEPLOY";
    case BaseActivity_t::ACT_CROSSBOW_DRAW_UNLOADED: return "ACT_CROSSBOW_DRAW_UNLOADED";
    case BaseActivity_t::ACT_GAUSS_SPINUP: return "ACT_GAUSS_SPINUP";
    case BaseActivity_t::ACT_GAUSS_SPINCYCLE: return "ACT_GAUSS_SPINCYCLE";
    case BaseActivity_t::ACT_VM_PRIMARYATTACK_SILENCED: return "ACT_VM_PRIMARYATTACK_SILENCED";
    case BaseActivity_t::ACT_VM_RELOAD_SILENCED: return "ACT_VM_RELOAD_SILENCED";
    case BaseActivity_t::ACT_VM_DRYFIRE_SILENCED: return "ACT_VM_DRYFIRE_SILENCED";
    case BaseActivity_t::ACT_VM_IDLE_SILENCED: return "ACT_VM_IDLE_SILENCED";
    case BaseActivity_t::ACT_VM_DRAW_SILENCED: return "ACT_VM_DRAW_SILENCED";
    case BaseActivity_t::ACT_VM_IDLE_EMPTY_LEFT: return "ACT_VM_IDLE_EMPTY_LEFT";
    case BaseActivity_t::ACT_VM_DRYFIRE_LEFT: return "ACT_VM_DRYFIRE_LEFT";
    case BaseActivity_t::ACT_VM_IS_DRAW: return "ACT_VM_IS_DRAW";
    case BaseActivity_t::ACT_VM_IS_HOLSTER: return "ACT_VM_IS_HOLSTER";
    case BaseActivity_t::ACT_VM_IS_IDLE: return "ACT_VM_IS_IDLE";
    case BaseActivity_t::ACT_VM_IS_PRIMARYATTACK: return "ACT_VM_IS_PRIMARYATTACK";
    case BaseActivity_t::ACT_PLAYER_IDLE_FIRE: return "ACT_PLAYER_IDLE_FIRE";
    case BaseActivity_t::ACT_PLAYER_CROUCH_FIRE: return "ACT_PLAYER_CROUCH_FIRE";
    case BaseActivity_t::ACT_PLAYER_CROUCH_WALK_FIRE: return "ACT_PLAYER_CROUCH_WALK_FIRE";
    case BaseActivity_t::ACT_PLAYER_WALK_FIRE: return "ACT_PLAYER_WALK_FIRE";
    case BaseActivity_t::ACT_PLAYER_RUN_FIRE: return "ACT_PLAYER_RUN_FIRE";
    case BaseActivity_t::ACT_IDLETORUN: return "ACT_IDLETORUN";
    case BaseActivity_t::ACT_RUNTOIDLE: return "ACT_RUNTOIDLE";
    case BaseActivity_t::ACT_VM_DRAW_DEPLOYED: return "ACT_VM_DRAW_DEPLOYED";
    case BaseActivity_t::ACT_HL2MP_IDLE_MELEE: return "ACT_HL2MP_IDLE_MELEE";
    case BaseActivity_t::ACT_HL2MP_RUN_MELEE: return "ACT_HL2MP_RUN_MELEE";
    case BaseActivity_t::ACT_HL2MP_IDLE_CROUCH_MELEE: return "ACT_HL2MP_IDLE_CROUCH_MELEE";
    case BaseActivity_t::ACT_HL2MP_WALK_CROUCH_MELEE: return "ACT_HL2MP_WALK_CROUCH_MELEE";
    case BaseActivity_t::ACT_HL2MP_GESTURE_RANGE_ATTACK_MELEE: return "ACT_HL2MP_GESTURE_RANGE_ATTACK_MELEE";
    case BaseActivity_t::ACT_HL2MP_GESTURE_RELOAD_MELEE: return "ACT_HL2MP_GESTURE_RELOAD_MELEE";
    case BaseActivity_t::ACT_HL2MP_JUMP_MELEE: return "ACT_HL2MP_JUMP_MELEE";
    case BaseActivity_t::ACT_MP_STAND_IDLE: return "ACT_MP_STAND_IDLE";
    case BaseActivity_t::ACT_MP_CROUCH_IDLE: return "ACT_MP_CROUCH_IDLE";
    case BaseActivity_t::ACT_MP_CROUCH_DEPLOYED_IDLE: return "ACT_MP_CROUCH_DEPLOYED_IDLE";
    case BaseActivity_t::ACT_MP_CROUCH_DEPLOYED: return "ACT_MP_CROUCH_DEPLOYED";
    case BaseActivity_t::ACT_MP_DEPLOYED_IDLE: return "ACT_MP_DEPLOYED_IDLE";
    case BaseActivity_t::ACT_MP_RUN: return "ACT_MP_RUN";
    case BaseActivity_t::ACT_MP_WALK: return "ACT_MP_WALK";
    case BaseActivity_t::ACT_MP_AIRWALK: return "ACT_MP_AIRWALK";
    case BaseActivity_t::ACT_MP_CROUCHWALK: return "ACT_MP_CROUCHWALK";
    case BaseActivity_t::ACT_MP_SPRINT: return "ACT_MP_SPRINT";
    case BaseActivity_t::ACT_MP_JUMP: return "ACT_MP_JUMP";
    case BaseActivity_t::ACT_MP_JUMP_START: return "ACT_MP_JUMP_START";
    case BaseActivity_t::ACT_MP_JUMP_FLOAT: return "ACT_MP_JUMP_FLOAT";
    case BaseActivity_t::ACT_MP_JUMP_LAND: return "ACT_MP_JUMP_LAND";
    case BaseActivity_t::ACT_MP_DOUBLEJUMP: return "ACT_MP_DOUBLEJUMP";
    case BaseActivity_t::ACT_MP_SWIM: return "ACT_MP_SWIM";
    case BaseActivity_t::ACT_MP_DEPLOYED: return "ACT_MP_DEPLOYED";
    case BaseActivity_t::ACT_MP_SWIM_DEPLOYED: return "ACT_MP_SWIM_DEPLOYED";
    case BaseActivity_t::ACT_MP_VCD: return "ACT_MP_VCD";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_PRIMARYFIRE: return "ACT_MP_ATTACK_STAND_PRIMARYFIRE";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_PRIMARYFIRE_DEPLOYED: return "ACT_MP_ATTACK_STAND_PRIMARYFIRE_DEPLOYED";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_SECONDARYFIRE: return "ACT_MP_ATTACK_STAND_SECONDARYFIRE";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_GRENADE: return "ACT_MP_ATTACK_STAND_GRENADE";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_PRIMARYFIRE: return "ACT_MP_ATTACK_CROUCH_PRIMARYFIRE";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_PRIMARYFIRE_DEPLOYED: return "ACT_MP_ATTACK_CROUCH_PRIMARYFIRE_DEPLOYED";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_SECONDARYFIRE: return "ACT_MP_ATTACK_CROUCH_SECONDARYFIRE";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_GRENADE: return "ACT_MP_ATTACK_CROUCH_GRENADE";
    case BaseActivity_t::ACT_MP_ATTACK_SWIM_PRIMARYFIRE: return "ACT_MP_ATTACK_SWIM_PRIMARYFIRE";
    case BaseActivity_t::ACT_MP_ATTACK_SWIM_SECONDARYFIRE: return "ACT_MP_ATTACK_SWIM_SECONDARYFIRE";
    case BaseActivity_t::ACT_MP_ATTACK_SWIM_GRENADE: return "ACT_MP_ATTACK_SWIM_GRENADE";
    case BaseActivity_t::ACT_MP_ATTACK_AIRWALK_PRIMARYFIRE: return "ACT_MP_ATTACK_AIRWALK_PRIMARYFIRE";
    case BaseActivity_t::ACT_MP_ATTACK_AIRWALK_SECONDARYFIRE: return "ACT_MP_ATTACK_AIRWALK_SECONDARYFIRE";
    case BaseActivity_t::ACT_MP_ATTACK_AIRWALK_GRENADE: return "ACT_MP_ATTACK_AIRWALK_GRENADE";
    case BaseActivity_t::ACT_MP_RELOAD_STAND: return "ACT_MP_RELOAD_STAND";
    case BaseActivity_t::ACT_MP_RELOAD_STAND_LOOP: return "ACT_MP_RELOAD_STAND_LOOP";
    case BaseActivity_t::ACT_MP_RELOAD_STAND_END: return "ACT_MP_RELOAD_STAND_END";
    case BaseActivity_t::ACT_MP_RELOAD_CROUCH: return "ACT_MP_RELOAD_CROUCH";
    case BaseActivity_t::ACT_MP_RELOAD_CROUCH_LOOP: return "ACT_MP_RELOAD_CROUCH_LOOP";
    case BaseActivity_t::ACT_MP_RELOAD_CROUCH_END: return "ACT_MP_RELOAD_CROUCH_END";
    case BaseActivity_t::ACT_MP_RELOAD_SWIM: return "ACT_MP_RELOAD_SWIM";
    case BaseActivity_t::ACT_MP_RELOAD_SWIM_LOOP: return "ACT_MP_RELOAD_SWIM_LOOP";
    case BaseActivity_t::ACT_MP_RELOAD_SWIM_END: return "ACT_MP_RELOAD_SWIM_END";
    case BaseActivity_t::ACT_MP_RELOAD_AIRWALK: return "ACT_MP_RELOAD_AIRWALK";
    case BaseActivity_t::ACT_MP_RELOAD_AIRWALK_LOOP: return "ACT_MP_RELOAD_AIRWALK_LOOP";
    case BaseActivity_t::ACT_MP_RELOAD_AIRWALK_END: return "ACT_MP_RELOAD_AIRWALK_END";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_PREFIRE: return "ACT_MP_ATTACK_STAND_PREFIRE";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_POSTFIRE: return "ACT_MP_ATTACK_STAND_POSTFIRE";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_STARTFIRE: return "ACT_MP_ATTACK_STAND_STARTFIRE";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_PREFIRE: return "ACT_MP_ATTACK_CROUCH_PREFIRE";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_POSTFIRE: return "ACT_MP_ATTACK_CROUCH_POSTFIRE";
    case BaseActivity_t::ACT_MP_ATTACK_SWIM_PREFIRE: return "ACT_MP_ATTACK_SWIM_PREFIRE";
    case BaseActivity_t::ACT_MP_ATTACK_SWIM_POSTFIRE: return "ACT_MP_ATTACK_SWIM_POSTFIRE";
    case BaseActivity_t::ACT_MP_STAND_PRIMARY: return "ACT_MP_STAND_PRIMARY";
    case BaseActivity_t::ACT_MP_CROUCH_PRIMARY: return "ACT_MP_CROUCH_PRIMARY";
    case BaseActivity_t::ACT_MP_RUN_PRIMARY: return "ACT_MP_RUN_PRIMARY";
    case BaseActivity_t::ACT_MP_WALK_PRIMARY: return "ACT_MP_WALK_PRIMARY";
    case BaseActivity_t::ACT_MP_AIRWALK_PRIMARY: return "ACT_MP_AIRWALK_PRIMARY";
    case BaseActivity_t::ACT_MP_CROUCHWALK_PRIMARY: return "ACT_MP_CROUCHWALK_PRIMARY";
    case BaseActivity_t::ACT_MP_JUMP_PRIMARY: return "ACT_MP_JUMP_PRIMARY";
    case BaseActivity_t::ACT_MP_JUMP_START_PRIMARY: return "ACT_MP_JUMP_START_PRIMARY";
    case BaseActivity_t::ACT_MP_JUMP_FLOAT_PRIMARY: return "ACT_MP_JUMP_FLOAT_PRIMARY";
    case BaseActivity_t::ACT_MP_JUMP_LAND_PRIMARY: return "ACT_MP_JUMP_LAND_PRIMARY";
    case BaseActivity_t::ACT_MP_SWIM_PRIMARY: return "ACT_MP_SWIM_PRIMARY";
    case BaseActivity_t::ACT_MP_DEPLOYED_PRIMARY: return "ACT_MP_DEPLOYED_PRIMARY";
    case BaseActivity_t::ACT_MP_SWIM_DEPLOYED_PRIMARY: return "ACT_MP_SWIM_DEPLOYED_PRIMARY";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_PRIMARY: return "ACT_MP_ATTACK_STAND_PRIMARY";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_PRIMARY_DEPLOYED: return "ACT_MP_ATTACK_STAND_PRIMARY_DEPLOYED";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_PRIMARY: return "ACT_MP_ATTACK_CROUCH_PRIMARY";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_PRIMARY_DEPLOYED: return "ACT_MP_ATTACK_CROUCH_PRIMARY_DEPLOYED";
    case BaseActivity_t::ACT_MP_ATTACK_SWIM_PRIMARY: return "ACT_MP_ATTACK_SWIM_PRIMARY";
    case BaseActivity_t::ACT_MP_ATTACK_AIRWALK_PRIMARY: return "ACT_MP_ATTACK_AIRWALK_PRIMARY";
    case BaseActivity_t::ACT_MP_RELOAD_STAND_PRIMARY: return "ACT_MP_RELOAD_STAND_PRIMARY";
    case BaseActivity_t::ACT_MP_RELOAD_STAND_PRIMARY_LOOP: return "ACT_MP_RELOAD_STAND_PRIMARY_LOOP";
    case BaseActivity_t::ACT_MP_RELOAD_STAND_PRIMARY_END: return "ACT_MP_RELOAD_STAND_PRIMARY_END";
    case BaseActivity_t::ACT_MP_RELOAD_CROUCH_PRIMARY: return "ACT_MP_RELOAD_CROUCH_PRIMARY";
    case BaseActivity_t::ACT_MP_RELOAD_CROUCH_PRIMARY_LOOP: return "ACT_MP_RELOAD_CROUCH_PRIMARY_LOOP";
    case BaseActivity_t::ACT_MP_RELOAD_CROUCH_PRIMARY_END: return "ACT_MP_RELOAD_CROUCH_PRIMARY_END";
    case BaseActivity_t::ACT_MP_RELOAD_SWIM_PRIMARY: return "ACT_MP_RELOAD_SWIM_PRIMARY";
    case BaseActivity_t::ACT_MP_RELOAD_SWIM_PRIMARY_LOOP: return "ACT_MP_RELOAD_SWIM_PRIMARY_LOOP";
    case BaseActivity_t::ACT_MP_RELOAD_SWIM_PRIMARY_END: return "ACT_MP_RELOAD_SWIM_PRIMARY_END";
    case BaseActivity_t::ACT_MP_RELOAD_AIRWALK_PRIMARY: return "ACT_MP_RELOAD_AIRWALK_PRIMARY";
    case BaseActivity_t::ACT_MP_RELOAD_AIRWALK_PRIMARY_LOOP: return "ACT_MP_RELOAD_AIRWALK_PRIMARY_LOOP";
    case BaseActivity_t::ACT_MP_RELOAD_AIRWALK_PRIMARY_END: return "ACT_MP_RELOAD_AIRWALK_PRIMARY_END";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_GRENADE_PRIMARY: return "ACT_MP_ATTACK_STAND_GRENADE_PRIMARY";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_GRENADE_PRIMARY: return "ACT_MP_ATTACK_CROUCH_GRENADE_PRIMARY";
    case BaseActivity_t::ACT_MP_ATTACK_SWIM_GRENADE_PRIMARY: return "ACT_MP_ATTACK_SWIM_GRENADE_PRIMARY";
    case BaseActivity_t::ACT_MP_ATTACK_AIRWALK_GRENADE_PRIMARY: return "ACT_MP_ATTACK_AIRWALK_GRENADE_PRIMARY";
    case BaseActivity_t::ACT_MP_STAND_SECONDARY: return "ACT_MP_STAND_SECONDARY";
    case BaseActivity_t::ACT_MP_CROUCH_SECONDARY: return "ACT_MP_CROUCH_SECONDARY";
    case BaseActivity_t::ACT_MP_RUN_SECONDARY: return "ACT_MP_RUN_SECONDARY";
    case BaseActivity_t::ACT_MP_WALK_SECONDARY: return "ACT_MP_WALK_SECONDARY";
    case BaseActivity_t::ACT_MP_AIRWALK_SECONDARY: return "ACT_MP_AIRWALK_SECONDARY";
    case BaseActivity_t::ACT_MP_CROUCHWALK_SECONDARY: return "ACT_MP_CROUCHWALK_SECONDARY";
    case BaseActivity_t::ACT_MP_JUMP_SECONDARY: return "ACT_MP_JUMP_SECONDARY";
    case BaseActivity_t::ACT_MP_JUMP_START_SECONDARY: return "ACT_MP_JUMP_START_SECONDARY";
    case BaseActivity_t::ACT_MP_JUMP_FLOAT_SECONDARY: return "ACT_MP_JUMP_FLOAT_SECONDARY";
    case BaseActivity_t::ACT_MP_JUMP_LAND_SECONDARY: return "ACT_MP_JUMP_LAND_SECONDARY";
    case BaseActivity_t::ACT_MP_SWIM_SECONDARY: return "ACT_MP_SWIM_SECONDARY";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_SECONDARY: return "ACT_MP_ATTACK_STAND_SECONDARY";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_SECONDARY: return "ACT_MP_ATTACK_CROUCH_SECONDARY";
    case BaseActivity_t::ACT_MP_ATTACK_SWIM_SECONDARY: return "ACT_MP_ATTACK_SWIM_SECONDARY";
    case BaseActivity_t::ACT_MP_ATTACK_AIRWALK_SECONDARY: return "ACT_MP_ATTACK_AIRWALK_SECONDARY";
    case BaseActivity_t::ACT_MP_RELOAD_STAND_SECONDARY: return "ACT_MP_RELOAD_STAND_SECONDARY";
    case BaseActivity_t::ACT_MP_RELOAD_STAND_SECONDARY_LOOP: return "ACT_MP_RELOAD_STAND_SECONDARY_LOOP";
    case BaseActivity_t::ACT_MP_RELOAD_STAND_SECONDARY_END: return "ACT_MP_RELOAD_STAND_SECONDARY_END";
    case BaseActivity_t::ACT_MP_RELOAD_CROUCH_SECONDARY: return "ACT_MP_RELOAD_CROUCH_SECONDARY";
    case BaseActivity_t::ACT_MP_RELOAD_CROUCH_SECONDARY_LOOP: return "ACT_MP_RELOAD_CROUCH_SECONDARY_LOOP";
    case BaseActivity_t::ACT_MP_RELOAD_CROUCH_SECONDARY_END: return "ACT_MP_RELOAD_CROUCH_SECONDARY_END";
    case BaseActivity_t::ACT_MP_RELOAD_SWIM_SECONDARY: return "ACT_MP_RELOAD_SWIM_SECONDARY";
    case BaseActivity_t::ACT_MP_RELOAD_SWIM_SECONDARY_LOOP: return "ACT_MP_RELOAD_SWIM_SECONDARY_LOOP";
    case BaseActivity_t::ACT_MP_RELOAD_SWIM_SECONDARY_END: return "ACT_MP_RELOAD_SWIM_SECONDARY_END";
    case BaseActivity_t::ACT_MP_RELOAD_AIRWALK_SECONDARY: return "ACT_MP_RELOAD_AIRWALK_SECONDARY";
    case BaseActivity_t::ACT_MP_RELOAD_AIRWALK_SECONDARY_LOOP: return "ACT_MP_RELOAD_AIRWALK_SECONDARY_LOOP";
    case BaseActivity_t::ACT_MP_RELOAD_AIRWALK_SECONDARY_END: return "ACT_MP_RELOAD_AIRWALK_SECONDARY_END";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_GRENADE_SECONDARY: return "ACT_MP_ATTACK_STAND_GRENADE_SECONDARY";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_GRENADE_SECONDARY: return "ACT_MP_ATTACK_CROUCH_GRENADE_SECONDARY";
    case BaseActivity_t::ACT_MP_ATTACK_SWIM_GRENADE_SECONDARY: return "ACT_MP_ATTACK_SWIM_GRENADE_SECONDARY";
    case BaseActivity_t::ACT_MP_ATTACK_AIRWALK_GRENADE_SECONDARY: return "ACT_MP_ATTACK_AIRWALK_GRENADE_SECONDARY";
    case BaseActivity_t::ACT_MP_STAND_MELEE: return "ACT_MP_STAND_MELEE";
    case BaseActivity_t::ACT_MP_CROUCH_MELEE: return "ACT_MP_CROUCH_MELEE";
    case BaseActivity_t::ACT_MP_RUN_MELEE: return "ACT_MP_RUN_MELEE";
    case BaseActivity_t::ACT_MP_WALK_MELEE: return "ACT_MP_WALK_MELEE";
    case BaseActivity_t::ACT_MP_AIRWALK_MELEE: return "ACT_MP_AIRWALK_MELEE";
    case BaseActivity_t::ACT_MP_CROUCHWALK_MELEE: return "ACT_MP_CROUCHWALK_MELEE";
    case BaseActivity_t::ACT_MP_JUMP_MELEE: return "ACT_MP_JUMP_MELEE";
    case BaseActivity_t::ACT_MP_JUMP_START_MELEE: return "ACT_MP_JUMP_START_MELEE";
    case BaseActivity_t::ACT_MP_JUMP_FLOAT_MELEE: return "ACT_MP_JUMP_FLOAT_MELEE";
    case BaseActivity_t::ACT_MP_JUMP_LAND_MELEE: return "ACT_MP_JUMP_LAND_MELEE";
    case BaseActivity_t::ACT_MP_SWIM_MELEE: return "ACT_MP_SWIM_MELEE";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_MELEE: return "ACT_MP_ATTACK_STAND_MELEE";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_MELEE_SECONDARY: return "ACT_MP_ATTACK_STAND_MELEE_SECONDARY";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_MELEE: return "ACT_MP_ATTACK_CROUCH_MELEE";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_MELEE_SECONDARY: return "ACT_MP_ATTACK_CROUCH_MELEE_SECONDARY";
    case BaseActivity_t::ACT_MP_ATTACK_SWIM_MELEE: return "ACT_MP_ATTACK_SWIM_MELEE";
    case BaseActivity_t::ACT_MP_ATTACK_AIRWALK_MELEE: return "ACT_MP_ATTACK_AIRWALK_MELEE";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_GRENADE_MELEE: return "ACT_MP_ATTACK_STAND_GRENADE_MELEE";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_GRENADE_MELEE: return "ACT_MP_ATTACK_CROUCH_GRENADE_MELEE";
    case BaseActivity_t::ACT_MP_ATTACK_SWIM_GRENADE_MELEE: return "ACT_MP_ATTACK_SWIM_GRENADE_MELEE";
    case BaseActivity_t::ACT_MP_ATTACK_AIRWALK_GRENADE_MELEE: return "ACT_MP_ATTACK_AIRWALK_GRENADE_MELEE";
    case BaseActivity_t::ACT_MP_STAND_ITEM1: return "ACT_MP_STAND_ITEM1";
    case BaseActivity_t::ACT_MP_CROUCH_ITEM1: return "ACT_MP_CROUCH_ITEM1";
    case BaseActivity_t::ACT_MP_RUN_ITEM1: return "ACT_MP_RUN_ITEM1";
    case BaseActivity_t::ACT_MP_WALK_ITEM1: return "ACT_MP_WALK_ITEM1";
    case BaseActivity_t::ACT_MP_AIRWALK_ITEM1: return "ACT_MP_AIRWALK_ITEM1";
    case BaseActivity_t::ACT_MP_CROUCHWALK_ITEM1: return "ACT_MP_CROUCHWALK_ITEM1";
    case BaseActivity_t::ACT_MP_JUMP_ITEM1: return "ACT_MP_JUMP_ITEM1";
    case BaseActivity_t::ACT_MP_JUMP_START_ITEM1: return "ACT_MP_JUMP_START_ITEM1";
    case BaseActivity_t::ACT_MP_JUMP_FLOAT_ITEM1: return "ACT_MP_JUMP_FLOAT_ITEM1";
    case BaseActivity_t::ACT_MP_JUMP_LAND_ITEM1: return "ACT_MP_JUMP_LAND_ITEM1";
    case BaseActivity_t::ACT_MP_SWIM_ITEM1: return "ACT_MP_SWIM_ITEM1";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_ITEM1: return "ACT_MP_ATTACK_STAND_ITEM1";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_ITEM1_SECONDARY: return "ACT_MP_ATTACK_STAND_ITEM1_SECONDARY";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_ITEM1: return "ACT_MP_ATTACK_CROUCH_ITEM1";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_ITEM1_SECONDARY: return "ACT_MP_ATTACK_CROUCH_ITEM1_SECONDARY";
    case BaseActivity_t::ACT_MP_ATTACK_SWIM_ITEM1: return "ACT_MP_ATTACK_SWIM_ITEM1";
    case BaseActivity_t::ACT_MP_ATTACK_AIRWALK_ITEM1: return "ACT_MP_ATTACK_AIRWALK_ITEM1";
    case BaseActivity_t::ACT_MP_STAND_ITEM2: return "ACT_MP_STAND_ITEM2";
    case BaseActivity_t::ACT_MP_CROUCH_ITEM2: return "ACT_MP_CROUCH_ITEM2";
    case BaseActivity_t::ACT_MP_RUN_ITEM2: return "ACT_MP_RUN_ITEM2";
    case BaseActivity_t::ACT_MP_WALK_ITEM2: return "ACT_MP_WALK_ITEM2";
    case BaseActivity_t::ACT_MP_AIRWALK_ITEM2: return "ACT_MP_AIRWALK_ITEM2";
    case BaseActivity_t::ACT_MP_CROUCHWALK_ITEM2: return "ACT_MP_CROUCHWALK_ITEM2";
    case BaseActivity_t::ACT_MP_JUMP_ITEM2: return "ACT_MP_JUMP_ITEM2";
    case BaseActivity_t::ACT_MP_JUMP_START_ITEM2: return "ACT_MP_JUMP_START_ITEM2";
    case BaseActivity_t::ACT_MP_JUMP_FLOAT_ITEM2: return "ACT_MP_JUMP_FLOAT_ITEM2";
    case BaseActivity_t::ACT_MP_JUMP_LAND_ITEM2: return "ACT_MP_JUMP_LAND_ITEM2";
    case BaseActivity_t::ACT_MP_SWIM_ITEM2: return "ACT_MP_SWIM_ITEM2";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_ITEM2: return "ACT_MP_ATTACK_STAND_ITEM2";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_ITEM2_SECONDARY: return "ACT_MP_ATTACK_STAND_ITEM2_SECONDARY";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_ITEM2: return "ACT_MP_ATTACK_CROUCH_ITEM2";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_ITEM2_SECONDARY: return "ACT_MP_ATTACK_CROUCH_ITEM2_SECONDARY";
    case BaseActivity_t::ACT_MP_ATTACK_SWIM_ITEM2: return "ACT_MP_ATTACK_SWIM_ITEM2";
    case BaseActivity_t::ACT_MP_ATTACK_AIRWALK_ITEM2: return "ACT_MP_ATTACK_AIRWALK_ITEM2";
    case BaseActivity_t::ACT_MP_GESTURE_FLINCH: return "ACT_MP_GESTURE_FLINCH";
    case BaseActivity_t::ACT_MP_GESTURE_FLINCH_PRIMARY: return "ACT_MP_GESTURE_FLINCH_PRIMARY";
    case BaseActivity_t::ACT_MP_GESTURE_FLINCH_SECONDARY: return "ACT_MP_GESTURE_FLINCH_SECONDARY";
    case BaseActivity_t::ACT_MP_GESTURE_FLINCH_MELEE: return "ACT_MP_GESTURE_FLINCH_MELEE";
    case BaseActivity_t::ACT_MP_GESTURE_FLINCH_ITEM1: return "ACT_MP_GESTURE_FLINCH_ITEM1";
    case BaseActivity_t::ACT_MP_GESTURE_FLINCH_ITEM2: return "ACT_MP_GESTURE_FLINCH_ITEM2";
    case BaseActivity_t::ACT_MP_GESTURE_FLINCH_HEAD: return "ACT_MP_GESTURE_FLINCH_HEAD";
    case BaseActivity_t::ACT_MP_GESTURE_FLINCH_CHEST: return "ACT_MP_GESTURE_FLINCH_CHEST";
    case BaseActivity_t::ACT_MP_GESTURE_FLINCH_STOMACH: return "ACT_MP_GESTURE_FLINCH_STOMACH";
    case BaseActivity_t::ACT_MP_GESTURE_FLINCH_LEFTARM: return "ACT_MP_GESTURE_FLINCH_LEFTARM";
    case BaseActivity_t::ACT_MP_GESTURE_FLINCH_RIGHTARM: return "ACT_MP_GESTURE_FLINCH_RIGHTARM";
    case BaseActivity_t::ACT_MP_GESTURE_FLINCH_LEFTLEG: return "ACT_MP_GESTURE_FLINCH_LEFTLEG";
    case BaseActivity_t::ACT_MP_GESTURE_FLINCH_RIGHTLEG: return "ACT_MP_GESTURE_FLINCH_RIGHTLEG";
    case BaseActivity_t::ACT_MP_GRENADE1_DRAW: return "ACT_MP_GRENADE1_DRAW";
    case BaseActivity_t::ACT_MP_GRENADE1_IDLE: return "ACT_MP_GRENADE1_IDLE";
    case BaseActivity_t::ACT_MP_GRENADE1_ATTACK: return "ACT_MP_GRENADE1_ATTACK";
    case BaseActivity_t::ACT_MP_GRENADE2_DRAW: return "ACT_MP_GRENADE2_DRAW";
    case BaseActivity_t::ACT_MP_GRENADE2_IDLE: return "ACT_MP_GRENADE2_IDLE";
    case BaseActivity_t::ACT_MP_GRENADE2_ATTACK: return "ACT_MP_GRENADE2_ATTACK";
    case BaseActivity_t::ACT_MP_PRIMARY_GRENADE1_DRAW: return "ACT_MP_PRIMARY_GRENADE1_DRAW";
    case BaseActivity_t::ACT_MP_PRIMARY_GRENADE1_IDLE: return "ACT_MP_PRIMARY_GRENADE1_IDLE";
    case BaseActivity_t::ACT_MP_PRIMARY_GRENADE1_ATTACK: return "ACT_MP_PRIMARY_GRENADE1_ATTACK";
    case BaseActivity_t::ACT_MP_PRIMARY_GRENADE2_DRAW: return "ACT_MP_PRIMARY_GRENADE2_DRAW";
    case BaseActivity_t::ACT_MP_PRIMARY_GRENADE2_IDLE: return "ACT_MP_PRIMARY_GRENADE2_IDLE";
    case BaseActivity_t::ACT_MP_PRIMARY_GRENADE2_ATTACK: return "ACT_MP_PRIMARY_GRENADE2_ATTACK";
    case BaseActivity_t::ACT_MP_SECONDARY_GRENADE1_DRAW: return "ACT_MP_SECONDARY_GRENADE1_DRAW";
    case BaseActivity_t::ACT_MP_SECONDARY_GRENADE1_IDLE: return "ACT_MP_SECONDARY_GRENADE1_IDLE";
    case BaseActivity_t::ACT_MP_SECONDARY_GRENADE1_ATTACK: return "ACT_MP_SECONDARY_GRENADE1_ATTACK";
    case BaseActivity_t::ACT_MP_SECONDARY_GRENADE2_DRAW: return "ACT_MP_SECONDARY_GRENADE2_DRAW";
    case BaseActivity_t::ACT_MP_SECONDARY_GRENADE2_IDLE: return "ACT_MP_SECONDARY_GRENADE2_IDLE";
    case BaseActivity_t::ACT_MP_SECONDARY_GRENADE2_ATTACK: return "ACT_MP_SECONDARY_GRENADE2_ATTACK";
    case BaseActivity_t::ACT_MP_MELEE_GRENADE1_DRAW: return "ACT_MP_MELEE_GRENADE1_DRAW";
    case BaseActivity_t::ACT_MP_MELEE_GRENADE1_IDLE: return "ACT_MP_MELEE_GRENADE1_IDLE";
    case BaseActivity_t::ACT_MP_MELEE_GRENADE1_ATTACK: return "ACT_MP_MELEE_GRENADE1_ATTACK";
    case BaseActivity_t::ACT_MP_MELEE_GRENADE2_DRAW: return "ACT_MP_MELEE_GRENADE2_DRAW";
    case BaseActivity_t::ACT_MP_MELEE_GRENADE2_IDLE: return "ACT_MP_MELEE_GRENADE2_IDLE";
    case BaseActivity_t::ACT_MP_MELEE_GRENADE2_ATTACK: return "ACT_MP_MELEE_GRENADE2_ATTACK";
    case BaseActivity_t::ACT_MP_ITEM1_GRENADE1_DRAW: return "ACT_MP_ITEM1_GRENADE1_DRAW";
    case BaseActivity_t::ACT_MP_ITEM1_GRENADE1_IDLE: return "ACT_MP_ITEM1_GRENADE1_IDLE";
    case BaseActivity_t::ACT_MP_ITEM1_GRENADE1_ATTACK: return "ACT_MP_ITEM1_GRENADE1_ATTACK";
    case BaseActivity_t::ACT_MP_ITEM1_GRENADE2_DRAW: return "ACT_MP_ITEM1_GRENADE2_DRAW";
    case BaseActivity_t::ACT_MP_ITEM1_GRENADE2_IDLE: return "ACT_MP_ITEM1_GRENADE2_IDLE";
    case BaseActivity_t::ACT_MP_ITEM1_GRENADE2_ATTACK: return "ACT_MP_ITEM1_GRENADE2_ATTACK";
    case BaseActivity_t::ACT_MP_ITEM2_GRENADE1_DRAW: return "ACT_MP_ITEM2_GRENADE1_DRAW";
    case BaseActivity_t::ACT_MP_ITEM2_GRENADE1_IDLE: return "ACT_MP_ITEM2_GRENADE1_IDLE";
    case BaseActivity_t::ACT_MP_ITEM2_GRENADE1_ATTACK: return "ACT_MP_ITEM2_GRENADE1_ATTACK";
    case BaseActivity_t::ACT_MP_ITEM2_GRENADE2_DRAW: return "ACT_MP_ITEM2_GRENADE2_DRAW";
    case BaseActivity_t::ACT_MP_ITEM2_GRENADE2_IDLE: return "ACT_MP_ITEM2_GRENADE2_IDLE";
    case BaseActivity_t::ACT_MP_ITEM2_GRENADE2_ATTACK: return "ACT_MP_ITEM2_GRENADE2_ATTACK";
    case BaseActivity_t::ACT_MP_STAND_BUILDING: return "ACT_MP_STAND_BUILDING";
    case BaseActivity_t::ACT_MP_CROUCH_BUILDING: return "ACT_MP_CROUCH_BUILDING";
    case BaseActivity_t::ACT_MP_RUN_BUILDING: return "ACT_MP_RUN_BUILDING";
    case BaseActivity_t::ACT_MP_WALK_BUILDING: return "ACT_MP_WALK_BUILDING";
    case BaseActivity_t::ACT_MP_AIRWALK_BUILDING: return "ACT_MP_AIRWALK_BUILDING";
    case BaseActivity_t::ACT_MP_CROUCHWALK_BUILDING: return "ACT_MP_CROUCHWALK_BUILDING";
    case BaseActivity_t::ACT_MP_JUMP_BUILDING: return "ACT_MP_JUMP_BUILDING";
    case BaseActivity_t::ACT_MP_JUMP_START_BUILDING: return "ACT_MP_JUMP_START_BUILDING";
    case BaseActivity_t::ACT_MP_JUMP_FLOAT_BUILDING: return "ACT_MP_JUMP_FLOAT_BUILDING";
    case BaseActivity_t::ACT_MP_JUMP_LAND_BUILDING: return "ACT_MP_JUMP_LAND_BUILDING";
    case BaseActivity_t::ACT_MP_SWIM_BUILDING: return "ACT_MP_SWIM_BUILDING";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_BUILDING: return "ACT_MP_ATTACK_STAND_BUILDING";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_BUILDING: return "ACT_MP_ATTACK_CROUCH_BUILDING";
    case BaseActivity_t::ACT_MP_ATTACK_SWIM_BUILDING: return "ACT_MP_ATTACK_SWIM_BUILDING";
    case BaseActivity_t::ACT_MP_ATTACK_AIRWALK_BUILDING: return "ACT_MP_ATTACK_AIRWALK_BUILDING";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_GRENADE_BUILDING: return "ACT_MP_ATTACK_STAND_GRENADE_BUILDING";
    case BaseActivity_t::ACT_MP_ATTACK_CROUCH_GRENADE_BUILDING: return "ACT_MP_ATTACK_CROUCH_GRENADE_BUILDING";
    case BaseActivity_t::ACT_MP_ATTACK_SWIM_GRENADE_BUILDING: return "ACT_MP_ATTACK_SWIM_GRENADE_BUILDING";
    case BaseActivity_t::ACT_MP_ATTACK_AIRWALK_GRENADE_BUILDING: return "ACT_MP_ATTACK_AIRWALK_GRENADE_BUILDING";
    case BaseActivity_t::ACT_MP_STAND_PDA: return "ACT_MP_STAND_PDA";
    case BaseActivity_t::ACT_MP_CROUCH_PDA: return "ACT_MP_CROUCH_PDA";
    case BaseActivity_t::ACT_MP_RUN_PDA: return "ACT_MP_RUN_PDA";
    case BaseActivity_t::ACT_MP_WALK_PDA: return "ACT_MP_WALK_PDA";
    case BaseActivity_t::ACT_MP_AIRWALK_PDA: return "ACT_MP_AIRWALK_PDA";
    case BaseActivity_t::ACT_MP_CROUCHWALK_PDA: return "ACT_MP_CROUCHWALK_PDA";
    case BaseActivity_t::ACT_MP_JUMP_PDA: return "ACT_MP_JUMP_PDA";
    case BaseActivity_t::ACT_MP_JUMP_START_PDA: return "ACT_MP_JUMP_START_PDA";
    case BaseActivity_t::ACT_MP_JUMP_FLOAT_PDA: return "ACT_MP_JUMP_FLOAT_PDA";
    case BaseActivity_t::ACT_MP_JUMP_LAND_PDA: return "ACT_MP_JUMP_LAND_PDA";
    case BaseActivity_t::ACT_MP_SWIM_PDA: return "ACT_MP_SWIM_PDA";
    case BaseActivity_t::ACT_MP_ATTACK_STAND_PDA: return "ACT_MP_ATTACK_STAND_PDA";
    case BaseActivity_t::ACT_MP_ATTACK_SWIM_PDA: return "ACT_MP_ATTACK_SWIM_PDA";
    case BaseActivity_t::ACT_MP_GESTURE_VC_HANDMOUTH: return "ACT_MP_GESTURE_VC_HANDMOUTH";
    case BaseActivity_t::ACT_MP_GESTURE_VC_FINGERPOINT: return "ACT_MP_GESTURE_VC_FINGERPOINT";
    case BaseActivity_t::ACT_MP_GESTURE_VC_FISTPUMP: return "ACT_MP_GESTURE_VC_FISTPUMP";
    case BaseActivity_t::ACT_MP_GESTURE_VC_THUMBSUP: return "ACT_MP_GESTURE_VC_THUMBSUP";
    case BaseActivity_t::ACT_MP_GESTURE_VC_NODYES: return "ACT_MP_GESTURE_VC_NODYES";
    case BaseActivity_t::ACT_MP_GESTURE_VC_NODNO: return "ACT_MP_GESTURE_VC_NODNO";
    case BaseActivity_t::ACT_MP_GESTURE_VC_HANDMOUTH_PRIMARY: return "ACT_MP_GESTURE_VC_HANDMOUTH_PRIMARY";
    case BaseActivity_t::ACT_MP_GESTURE_VC_FINGERPOINT_PRIMARY: return "ACT_MP_GESTURE_VC_FINGERPOINT_PRIMARY";
    case BaseActivity_t::ACT_MP_GESTURE_VC_FISTPUMP_PRIMARY: return "ACT_MP_GESTURE_VC_FISTPUMP_PRIMARY";
    case BaseActivity_t::ACT_MP_GESTURE_VC_THUMBSUP_PRIMARY: return "ACT_MP_GESTURE_VC_THUMBSUP_PRIMARY";
    case BaseActivity_t::ACT_MP_GESTURE_VC_NODYES_PRIMARY: return "ACT_MP_GESTURE_VC_NODYES_PRIMARY";
    case BaseActivity_t::ACT_MP_GESTURE_VC_NODNO_PRIMARY: return "ACT_MP_GESTURE_VC_NODNO_PRIMARY";
    case BaseActivity_t::ACT_MP_GESTURE_VC_HANDMOUTH_SECONDARY: return "ACT_MP_GESTURE_VC_HANDMOUTH_SECONDARY";
    case BaseActivity_t::ACT_MP_GESTURE_VC_FINGERPOINT_SECONDARY: return "ACT_MP_GESTURE_VC_FINGERPOINT_SECONDARY";
    case BaseActivity_t::ACT_MP_GESTURE_VC_FISTPUMP_SECONDARY: return "ACT_MP_GESTURE_VC_FISTPUMP_SECONDARY";
    case BaseActivity_t::ACT_MP_GESTURE_VC_THUMBSUP_SECONDARY: return "ACT_MP_GESTURE_VC_THUMBSUP_SECONDARY";
    case BaseActivity_t::ACT_MP_GESTURE_VC_NODYES_SECONDARY: return "ACT_MP_GESTURE_VC_NODYES_SECONDARY";
    case BaseActivity_t::ACT_MP_GESTURE_VC_NODNO_SECONDARY: return "ACT_MP_GESTURE_VC_NODNO_SECONDARY";
    case BaseActivity_t::ACT_MP_GESTURE_VC_HANDMOUTH_MELEE: return "ACT_MP_GESTURE_VC_HANDMOUTH_MELEE";
    case BaseActivity_t::ACT_MP_GESTURE_VC_FINGERPOINT_MELEE: return "ACT_MP_GESTURE_VC_FINGERPOINT_MELEE";
    case BaseActivity_t::ACT_MP_GESTURE_VC_FISTPUMP_MELEE: return "ACT_MP_GESTURE_VC_FISTPUMP_MELEE";
    case BaseActivity_t::ACT_MP_GESTURE_VC_THUMBSUP_MELEE: return "ACT_MP_GESTURE_VC_THUMBSUP_MELEE";
    case BaseActivity_t::ACT_MP_GESTURE_VC_NODYES_MELEE: return "ACT_MP_GESTURE_VC_NODYES_MELEE";
    case BaseActivity_t::ACT_MP_GESTURE_VC_NODNO_MELEE: return "ACT_MP_GESTURE_VC_NODNO_MELEE";
    case BaseActivity_t::ACT_MP_GESTURE_VC_HANDMOUTH_ITEM1: return "ACT_MP_GESTURE_VC_HANDMOUTH_ITEM1";
    case BaseActivity_t::ACT_MP_GESTURE_VC_FINGERPOINT_ITEM1: return "ACT_MP_GESTURE_VC_FINGERPOINT_ITEM1";
    case BaseActivity_t::ACT_MP_GESTURE_VC_FISTPUMP_ITEM1: return "ACT_MP_GESTURE_VC_FISTPUMP_ITEM1";
    case BaseActivity_t::ACT_MP_GESTURE_VC_THUMBSUP_ITEM1: return "ACT_MP_GESTURE_VC_THUMBSUP_ITEM1";
    case BaseActivity_t::ACT_MP_GESTURE_VC_NODYES_ITEM1: return "ACT_MP_GESTURE_VC_NODYES_ITEM1";
    case BaseActivity_t::ACT_MP_GESTURE_VC_NODNO_ITEM1: return "ACT_MP_GESTURE_VC_NODNO_ITEM1";
    case BaseActivity_t::ACT_MP_GESTURE_VC_HANDMOUTH_ITEM2: return "ACT_MP_GESTURE_VC_HANDMOUTH_ITEM2";
    case BaseActivity_t::ACT_MP_GESTURE_VC_FINGERPOINT_ITEM2: return "ACT_MP_GESTURE_VC_FINGERPOINT_ITEM2";
    case BaseActivity_t::ACT_MP_GESTURE_VC_FISTPUMP_ITEM2: return "ACT_MP_GESTURE_VC_FISTPUMP_ITEM2";
    case BaseActivity_t::ACT_MP_GESTURE_VC_THUMBSUP_ITEM2: return "ACT_MP_GESTURE_VC_THUMBSUP_ITEM2";
    case BaseActivity_t::ACT_MP_GESTURE_VC_NODYES_ITEM2: return "ACT_MP_GESTURE_VC_NODYES_ITEM2";
    case BaseActivity_t::ACT_MP_GESTURE_VC_NODNO_ITEM2: return "ACT_MP_GESTURE_VC_NODNO_ITEM2";
    case BaseActivity_t::ACT_MP_GESTURE_VC_HANDMOUTH_BUILDING: return "ACT_MP_GESTURE_VC_HANDMOUTH_BUILDING";
    case BaseActivity_t::ACT_MP_GESTURE_VC_FINGERPOINT_BUILDING: return "ACT_MP_GESTURE_VC_FINGERPOINT_BUILDING";
    case BaseActivity_t::ACT_MP_GESTURE_VC_FISTPUMP_BUILDING: return "ACT_MP_GESTURE_VC_FISTPUMP_BUILDING";
    case BaseActivity_t::ACT_MP_GESTURE_VC_THUMBSUP_BUILDING: return "ACT_MP_GESTURE_VC_THUMBSUP_BUILDING";
    case BaseActivity_t::ACT_MP_GESTURE_VC_NODYES_BUILDING: return "ACT_MP_GESTURE_VC_NODYES_BUILDING";
    case BaseActivity_t::ACT_MP_GESTURE_VC_NODNO_BUILDING: return "ACT_MP_GESTURE_VC_NODNO_BUILDING";
    case BaseActivity_t::ACT_MP_GESTURE_VC_HANDMOUTH_PDA: return "ACT_MP_GESTURE_VC_HANDMOUTH_PDA";
    case BaseActivity_t::ACT_MP_GESTURE_VC_FINGERPOINT_PDA: return "ACT_MP_GESTURE_VC_FINGERPOINT_PDA";
    case BaseActivity_t::ACT_MP_GESTURE_VC_FISTPUMP_PDA: return "ACT_MP_GESTURE_VC_FISTPUMP_PDA";
    case BaseActivity_t::ACT_MP_GESTURE_VC_THUMBSUP_PDA: return "ACT_MP_GESTURE_VC_THUMBSUP_PDA";
    case BaseActivity_t::ACT_MP_GESTURE_VC_NODYES_PDA: return "ACT_MP_GESTURE_VC_NODYES_PDA";
    case BaseActivity_t::ACT_MP_GESTURE_VC_NODNO_PDA: return "ACT_MP_GESTURE_VC_NODNO_PDA";
    case BaseActivity_t::ACT_VM_UNUSABLE: return "ACT_VM_UNUSABLE";
    case BaseActivity_t::ACT_VM_UNUSABLE_TO_USABLE: return "ACT_VM_UNUSABLE_TO_USABLE";
    case BaseActivity_t::ACT_VM_USABLE_TO_UNUSABLE: return "ACT_VM_USABLE_TO_UNUSABLE";
    case BaseActivity_t::ACT_PRIMARY_VM_DRAW: return "ACT_PRIMARY_VM_DRAW";
    case BaseActivity_t::ACT_PRIMARY_VM_HOLSTER: return "ACT_PRIMARY_VM_HOLSTER";
    case BaseActivity_t::ACT_PRIMARY_VM_IDLE: return "ACT_PRIMARY_VM_IDLE";
    case BaseActivity_t::ACT_PRIMARY_VM_PULLBACK: return "ACT_PRIMARY_VM_PULLBACK";
    case BaseActivity_t::ACT_PRIMARY_VM_PRIMARYATTACK: return "ACT_PRIMARY_VM_PRIMARYATTACK";
    case BaseActivity_t::ACT_PRIMARY_VM_SECONDARYATTACK: return "ACT_PRIMARY_VM_SECONDARYATTACK";
    case BaseActivity_t::ACT_PRIMARY_VM_RELOAD: return "ACT_PRIMARY_VM_RELOAD";
    case BaseActivity_t::ACT_PRIMARY_VM_DRYFIRE: return "ACT_PRIMARY_VM_DRYFIRE";
    case BaseActivity_t::ACT_PRIMARY_VM_IDLE_TO_LOWERED: return "ACT_PRIMARY_VM_IDLE_TO_LOWERED";
    case BaseActivity_t::ACT_PRIMARY_VM_IDLE_LOWERED: return "ACT_PRIMARY_VM_IDLE_LOWERED";
    case BaseActivity_t::ACT_PRIMARY_VM_LOWERED_TO_IDLE: return "ACT_PRIMARY_VM_LOWERED_TO_IDLE";
    case BaseActivity_t::ACT_SECONDARY_VM_DRAW: return "ACT_SECONDARY_VM_DRAW";
    case BaseActivity_t::ACT_SECONDARY_VM_HOLSTER: return "ACT_SECONDARY_VM_HOLSTER";
    case BaseActivity_t::ACT_SECONDARY_VM_IDLE: return "ACT_SECONDARY_VM_IDLE";
    case BaseActivity_t::ACT_SECONDARY_VM_PULLBACK: return "ACT_SECONDARY_VM_PULLBACK";
    case BaseActivity_t::ACT_SECONDARY_VM_PRIMARYATTACK: return "ACT_SECONDARY_VM_PRIMARYATTACK";
    case BaseActivity_t::ACT_SECONDARY_VM_SECONDARYATTACK: return "ACT_SECONDARY_VM_SECONDARYATTACK";
    case BaseActivity_t::ACT_SECONDARY_VM_RELOAD: return "ACT_SECONDARY_VM_RELOAD";
    case BaseActivity_t::ACT_SECONDARY_VM_DRYFIRE: return "ACT_SECONDARY_VM_DRYFIRE";
    case BaseActivity_t::ACT_SECONDARY_VM_IDLE_TO_LOWERED: return "ACT_SECONDARY_VM_IDLE_TO_LOWERED";
    case BaseActivity_t::ACT_SECONDARY_VM_IDLE_LOWERED: return "ACT_SECONDARY_VM_IDLE_LOWERED";
    case BaseActivity_t::ACT_SECONDARY_VM_LOWERED_TO_IDLE: return "ACT_SECONDARY_VM_LOWERED_TO_IDLE";
    case BaseActivity_t::ACT_MELEE_VM_DRAW: return "ACT_MELEE_VM_DRAW";
    case BaseActivity_t::ACT_MELEE_VM_HOLSTER: return "ACT_MELEE_VM_HOLSTER";
    case BaseActivity_t::ACT_MELEE_VM_IDLE: return "ACT_MELEE_VM_IDLE";
    case BaseActivity_t::ACT_MELEE_VM_PULLBACK: return "ACT_MELEE_VM_PULLBACK";
    case BaseActivity_t::ACT_MELEE_VM_PRIMARYATTACK: return "ACT_MELEE_VM_PRIMARYATTACK";
    case BaseActivity_t::ACT_MELEE_VM_SECONDARYATTACK: return "ACT_MELEE_VM_SECONDARYATTACK";
    case BaseActivity_t::ACT_MELEE_VM_RELOAD: return "ACT_MELEE_VM_RELOAD";
    case BaseActivity_t::ACT_MELEE_VM_DRYFIRE: return "ACT_MELEE_VM_DRYFIRE";
    case BaseActivity_t::ACT_MELEE_VM_IDLE_TO_LOWERED: return "ACT_MELEE_VM_IDLE_TO_LOWERED";
    case BaseActivity_t::ACT_MELEE_VM_IDLE_LOWERED: return "ACT_MELEE_VM_IDLE_LOWERED";
    case BaseActivity_t::ACT_MELEE_VM_LOWERED_TO_IDLE: return "ACT_MELEE_VM_LOWERED_TO_IDLE";
    case BaseActivity_t::ACT_PDA_VM_DRAW: return "ACT_PDA_VM_DRAW";
    case BaseActivity_t::ACT_PDA_VM_HOLSTER: return "ACT_PDA_VM_HOLSTER";
    case BaseActivity_t::ACT_PDA_VM_IDLE: return "ACT_PDA_VM_IDLE";
    case BaseActivity_t::ACT_PDA_VM_PULLBACK: return "ACT_PDA_VM_PULLBACK";
    case BaseActivity_t::ACT_PDA_VM_PRIMARYATTACK: return "ACT_PDA_VM_PRIMARYATTACK";
    case BaseActivity_t::ACT_PDA_VM_SECONDARYATTACK: return "ACT_PDA_VM_SECONDARYATTACK";
    case BaseActivity_t::ACT_PDA_VM_RELOAD: return "ACT_PDA_VM_RELOAD";
    case BaseActivity_t::ACT_PDA_VM_DRYFIRE: return "ACT_PDA_VM_DRYFIRE";
    case BaseActivity_t::ACT_PDA_VM_IDLE_TO_LOWERED: return "ACT_PDA_VM_IDLE_TO_LOWERED";
    case BaseActivity_t::ACT_PDA_VM_IDLE_LOWERED: return "ACT_PDA_VM_IDLE_LOWERED";
    case BaseActivity_t::ACT_PDA_VM_LOWERED_TO_IDLE: return "ACT_PDA_VM_LOWERED_TO_IDLE";
    case BaseActivity_t::ACT_ITEM1_VM_DRAW: return "ACT_ITEM1_VM_DRAW";
    case BaseActivity_t::ACT_ITEM1_VM_HOLSTER: return "ACT_ITEM1_VM_HOLSTER";
    case BaseActivity_t::ACT_ITEM1_VM_IDLE: return "ACT_ITEM1_VM_IDLE";
    case BaseActivity_t::ACT_ITEM1_VM_PULLBACK: return "ACT_ITEM1_VM_PULLBACK";
    case BaseActivity_t::ACT_ITEM1_VM_PRIMARYATTACK: return "ACT_ITEM1_VM_PRIMARYATTACK";
    case BaseActivity_t::ACT_ITEM1_VM_SECONDARYATTACK: return "ACT_ITEM1_VM_SECONDARYATTACK";
    case BaseActivity_t::ACT_ITEM1_VM_RELOAD: return "ACT_ITEM1_VM_RELOAD";
    case BaseActivity_t::ACT_ITEM1_VM_DRYFIRE: return "ACT_ITEM1_VM_DRYFIRE";
    case BaseActivity_t::ACT_ITEM1_VM_IDLE_TO_LOWERED: return "ACT_ITEM1_VM_IDLE_TO_LOWERED";
    case BaseActivity_t::ACT_ITEM1_VM_IDLE_LOWERED: return "ACT_ITEM1_VM_IDLE_LOWERED";
    case BaseActivity_t::ACT_ITEM1_VM_LOWERED_TO_IDLE: return "ACT_ITEM1_VM_LOWERED_TO_IDLE";
    case BaseActivity_t::ACT_ITEM2_VM_DRAW: return "ACT_ITEM2_VM_DRAW";
    case BaseActivity_t::ACT_ITEM2_VM_HOLSTER: return "ACT_ITEM2_VM_HOLSTER";
    case BaseActivity_t::ACT_ITEM2_VM_IDLE: return "ACT_ITEM2_VM_IDLE";
    case BaseActivity_t::ACT_ITEM2_VM_PULLBACK: return "ACT_ITEM2_VM_PULLBACK";
    case BaseActivity_t::ACT_ITEM2_VM_PRIMARYATTACK: return "ACT_ITEM2_VM_PRIMARYATTACK";
    case BaseActivity_t::ACT_ITEM2_VM_SECONDARYATTACK: return "ACT_ITEM2_VM_SECONDARYATTACK";
    case BaseActivity_t::ACT_ITEM2_VM_RELOAD: return "ACT_ITEM2_VM_RELOAD";
    case BaseActivity_t::ACT_ITEM2_VM_DRYFIRE: return "ACT_ITEM2_VM_DRYFIRE";
    case BaseActivity_t::ACT_ITEM2_VM_IDLE_TO_LOWERED: return "ACT_ITEM2_VM_IDLE_TO_LOWERED";
    case BaseActivity_t::ACT_ITEM2_VM_IDLE_LOWERED: return "ACT_ITEM2_VM_IDLE_LOWERED";
    case BaseActivity_t::ACT_ITEM2_VM_LOWERED_TO_IDLE: return "ACT_ITEM2_VM_LOWERED_TO_IDLE";
    case BaseActivity_t::ACT_RELOAD_SUCCEED: return "ACT_RELOAD_SUCCEED";
    case BaseActivity_t::ACT_RELOAD_FAIL: return "ACT_RELOAD_FAIL";
    case BaseActivity_t::ACT_WALK_AIM_AUTOGUN: return "ACT_WALK_AIM_AUTOGUN";
    case BaseActivity_t::ACT_RUN_AIM_AUTOGUN: return "ACT_RUN_AIM_AUTOGUN";
    case BaseActivity_t::ACT_IDLE_AUTOGUN: return "ACT_IDLE_AUTOGUN";
    case BaseActivity_t::ACT_IDLE_AIM_AUTOGUN: return "ACT_IDLE_AIM_AUTOGUN";
    case BaseActivity_t::ACT_RELOAD_AUTOGUN: return "ACT_RELOAD_AUTOGUN";
    case BaseActivity_t::ACT_CROUCH_IDLE_AUTOGUN: return "ACT_CROUCH_IDLE_AUTOGUN";
    case BaseActivity_t::ACT_RANGE_ATTACK_AUTOGUN: return "ACT_RANGE_ATTACK_AUTOGUN";
    case BaseActivity_t::ACT_JUMP_AUTOGUN: return "ACT_JUMP_AUTOGUN";
    case BaseActivity_t::ACT_IDLE_AIM_PISTOL: return "ACT_IDLE_AIM_PISTOL";
    case BaseActivity_t::ACT_WALK_AIM_DUAL: return "ACT_WALK_AIM_DUAL";
    case BaseActivity_t::ACT_RUN_AIM_DUAL: return "ACT_RUN_AIM_DUAL";
    case BaseActivity_t::ACT_IDLE_DUAL: return "ACT_IDLE_DUAL";
    case BaseActivity_t::ACT_IDLE_AIM_DUAL: return "ACT_IDLE_AIM_DUAL";
    case BaseActivity_t::ACT_RELOAD_DUAL: return "ACT_RELOAD_DUAL";
    case BaseActivity_t::ACT_CROUCH_IDLE_DUAL: return "ACT_CROUCH_IDLE_DUAL";
    case BaseActivity_t::ACT_RANGE_ATTACK_DUAL: return "ACT_RANGE_ATTACK_DUAL";
    case BaseActivity_t::ACT_JUMP_DUAL: return "ACT_JUMP_DUAL";
    case BaseActivity_t::ACT_IDLE_AIM_SHOTGUN: return "ACT_IDLE_AIM_SHOTGUN";
    case BaseActivity_t::ACT_CROUCH_IDLE_SHOTGUN: return "ACT_CROUCH_IDLE_SHOTGUN";
    case BaseActivity_t::ACT_IDLE_AIM_RIFLE: return "ACT_IDLE_AIM_RIFLE";
    case BaseActivity_t::ACT_CROUCH_IDLE_RIFLE: return "ACT_CROUCH_IDLE_RIFLE";
    case BaseActivity_t::ACT_RANGE_ATTACK_RIFLE: return "ACT_RANGE_ATTACK_RIFLE";
    case BaseActivity_t::ACT_SLEEP: return "ACT_SLEEP";
    case BaseActivity_t::ACT_WAKE: return "ACT_WAKE";
    case BaseActivity_t::ACT_FLICK_LEFT: return "ACT_FLICK_LEFT";
    case BaseActivity_t::ACT_FLICK_LEFT_MIDDLE: return "ACT_FLICK_LEFT_MIDDLE";
    case BaseActivity_t::ACT_FLICK_RIGHT_MIDDLE: return "ACT_FLICK_RIGHT_MIDDLE";
    case BaseActivity_t::ACT_FLICK_RIGHT: return "ACT_FLICK_RIGHT";
    case BaseActivity_t::ACT_SPINAROUND: return "ACT_SPINAROUND";
    case BaseActivity_t::ACT_PREP_TO_FIRE: return "ACT_PREP_TO_FIRE";
    case BaseActivity_t::ACT_FIRE: return "ACT_FIRE";
    case BaseActivity_t::ACT_FIRE_RECOVER: return "ACT_FIRE_RECOVER";
    case BaseActivity_t::ACT_SPRAY: return "ACT_SPRAY";
    case BaseActivity_t::ACT_PREP_EXPLODE: return "ACT_PREP_EXPLODE";
    case BaseActivity_t::ACT_EXPLODE: return "ACT_EXPLODE";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_0: return "ACT_SCRIPT_CUSTOM_0";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_1: return "ACT_SCRIPT_CUSTOM_1";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_2: return "ACT_SCRIPT_CUSTOM_2";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_3: return "ACT_SCRIPT_CUSTOM_3";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_4: return "ACT_SCRIPT_CUSTOM_4";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_5: return "ACT_SCRIPT_CUSTOM_5";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_6: return "ACT_SCRIPT_CUSTOM_6";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_7: return "ACT_SCRIPT_CUSTOM_7";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_8: return "ACT_SCRIPT_CUSTOM_8";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_9: return "ACT_SCRIPT_CUSTOM_9";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_10: return "ACT_SCRIPT_CUSTOM_10";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_11: return "ACT_SCRIPT_CUSTOM_11";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_12: return "ACT_SCRIPT_CUSTOM_12";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_13: return "ACT_SCRIPT_CUSTOM_13";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_14: return "ACT_SCRIPT_CUSTOM_14";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_15: return "ACT_SCRIPT_CUSTOM_15";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_16: return "ACT_SCRIPT_CUSTOM_16";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_17: return "ACT_SCRIPT_CUSTOM_17";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_18: return "ACT_SCRIPT_CUSTOM_18";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_19: return "ACT_SCRIPT_CUSTOM_19";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_20: return "ACT_SCRIPT_CUSTOM_20";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_21: return "ACT_SCRIPT_CUSTOM_21";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_22: return "ACT_SCRIPT_CUSTOM_22";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_23: return "ACT_SCRIPT_CUSTOM_23";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_24: return "ACT_SCRIPT_CUSTOM_24";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_25: return "ACT_SCRIPT_CUSTOM_25";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_26: return "ACT_SCRIPT_CUSTOM_26";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_27: return "ACT_SCRIPT_CUSTOM_27";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_28: return "ACT_SCRIPT_CUSTOM_28";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_29: return "ACT_SCRIPT_CUSTOM_29";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_30: return "ACT_SCRIPT_CUSTOM_30";
    case BaseActivity_t::ACT_SCRIPT_CUSTOM_31: return "ACT_SCRIPT_CUSTOM_31";
    case BaseActivity_t::ACT_VR_PISTOL_LAST_SHOT: return "ACT_VR_PISTOL_LAST_SHOT";
    case BaseActivity_t::ACT_VR_PISTOL_SLIDE_RELEASE: return "ACT_VR_PISTOL_SLIDE_RELEASE";
    case BaseActivity_t::ACT_VR_PISTOL_CLIP_OUT_CHAMBERED: return "ACT_VR_PISTOL_CLIP_OUT_CHAMBERED";
    case BaseActivity_t::ACT_VR_PISTOL_CLIP_OUT_SLIDE_BACK: return "ACT_VR_PISTOL_CLIP_OUT_SLIDE_BACK";
    case BaseActivity_t::ACT_VR_PISTOL_CLIP_IN_CHAMBERED: return "ACT_VR_PISTOL_CLIP_IN_CHAMBERED";
    case BaseActivity_t::ACT_VR_PISTOL_CLIP_IN_SLIDE_BACK: return "ACT_VR_PISTOL_CLIP_IN_SLIDE_BACK";
    case BaseActivity_t::ACT_VR_PISTOL_IDLE_SLIDE_BACK: return "ACT_VR_PISTOL_IDLE_SLIDE_BACK";
    case BaseActivity_t::ACT_VR_PISTOL_IDLE_SLIDE_BACK_CLIP_READY: return "ACT_VR_PISTOL_IDLE_SLIDE_BACK_CLIP_READY";
    case BaseActivity_t::ACT_RAGDOLL_RECOVERY_FRONT: return "ACT_RAGDOLL_RECOVERY_FRONT";
    case BaseActivity_t::ACT_RAGDOLL_RECOVERY_BACK: return "ACT_RAGDOLL_RECOVERY_BACK";
    case BaseActivity_t::ACT_RAGDOLL_RECOVERY_LEFT: return "ACT_RAGDOLL_RECOVERY_LEFT";
    case BaseActivity_t::ACT_RAGDOLL_RECOVERY_RIGHT: return "ACT_RAGDOLL_RECOVERY_RIGHT";
    case BaseActivity_t::ACT_GRABBITYGLOVES_GRAB: return "ACT_GRABBITYGLOVES_GRAB";
    case BaseActivity_t::ACT_GRABBITYGLOVES_RELEASE: return "ACT_GRABBITYGLOVES_RELEASE";
    case BaseActivity_t::ACT_GRABBITYGLOVES_GRAB_IDLE: return "ACT_GRABBITYGLOVES_GRAB_IDLE";
    case BaseActivity_t::ACT_GRABBITYGLOVES_ACTIVE: return "ACT_GRABBITYGLOVES_ACTIVE";
    case BaseActivity_t::ACT_GRABBITYGLOVES_ACTIVE_IDLE: return "ACT_GRABBITYGLOVES_ACTIVE_IDLE";
    case BaseActivity_t::ACT_GRABBITYGLOVES_DEACTIVATE: return "ACT_GRABBITYGLOVES_DEACTIVATE";
    case BaseActivity_t::ACT_GRABBITYGLOVES_PULL: return "ACT_GRABBITYGLOVES_PULL";
    case BaseActivity_t::ACT_HEADCRAB_SMOKE_BOMB: return "ACT_HEADCRAB_SMOKE_BOMB";
    case BaseActivity_t::ACT_HEADCRAB_SPIT: return "ACT_HEADCRAB_SPIT";
    case BaseActivity_t::ACT_ZOMBIE_TRIP: return "ACT_ZOMBIE_TRIP";
    case BaseActivity_t::ACT_ZOMBIE_LUNGE: return "ACT_ZOMBIE_LUNGE";
    case BaseActivity_t::ACT_NEUTRAL_REF_POSE: return "ACT_NEUTRAL_REF_POSE";
    case BaseActivity_t::ACT_ANTLION_SCUTTLE_FORWARD: return "ACT_ANTLION_SCUTTLE_FORWARD";
    case BaseActivity_t::ACT_ANTLION_SCUTTLE_BACK: return "ACT_ANTLION_SCUTTLE_BACK";
    case BaseActivity_t::ACT_ANTLION_SCUTTLE_LEFT: return "ACT_ANTLION_SCUTTLE_LEFT";
    case BaseActivity_t::ACT_ANTLION_SCUTTLE_RIGHT: return "ACT_ANTLION_SCUTTLE_RIGHT";
    case BaseActivity_t::ACT_VR_PISTOL_EMPTY_CLIP_IN_SLIDE_BACK: return "ACT_VR_PISTOL_EMPTY_CLIP_IN_SLIDE_BACK";
    case BaseActivity_t::ACT_VR_SHOTGUN_IDLE: return "ACT_VR_SHOTGUN_IDLE";
    case BaseActivity_t::ACT_VR_SHOTGUN_OPEN_CHAMBER: return "ACT_VR_SHOTGUN_OPEN_CHAMBER";
    case BaseActivity_t::ACT_VR_SHOTGUN_RELOAD_1: return "ACT_VR_SHOTGUN_RELOAD_1";
    case BaseActivity_t::ACT_VR_SHOTGUN_RELOAD_2: return "ACT_VR_SHOTGUN_RELOAD_2";
    case BaseActivity_t::ACT_VR_SHOTGUN_RELOAD_3: return "ACT_VR_SHOTGUN_RELOAD_3";
    case BaseActivity_t::ACT_VR_SHOTGUN_CLOSE_CHAMBER: return "ACT_VR_SHOTGUN_CLOSE_CHAMBER";
    case BaseActivity_t::ACT_VR_SHOTGUN_TRIGGER_SQUEEZE: return "ACT_VR_SHOTGUN_TRIGGER_SQUEEZE";
    case BaseActivity_t::ACT_VR_SHOTGUN_SHOOT: return "ACT_VR_SHOTGUN_SHOOT";
    case BaseActivity_t::ACT_VR_SHOTGUN_SLIDE_BACK: return "ACT_VR_SHOTGUN_SLIDE_BACK";
    case BaseActivity_t::ACT_VR_SHOTGUN_SLIDE_FORWARD: return "ACT_VR_SHOTGUN_SLIDE_FORWARD";
    case BaseActivity_t::ACT_VR_PISTOL_LONG_CLIP_IN_CHAMBERED: return "ACT_VR_PISTOL_LONG_CLIP_IN_CHAMBERED";
    case BaseActivity_t::ACT_VR_PISTOL_LONG_CLIP_IN_SLIDE_BACK: return "ACT_VR_PISTOL_LONG_CLIP_IN_SLIDE_BACK";
    case BaseActivity_t::ACT_VR_PISTOL_BURST_TOGGLE: return "ACT_VR_PISTOL_BURST_TOGGLE";
    case BaseActivity_t::ACT_VR_PISTOL_LOW_KICK: return "ACT_VR_PISTOL_LOW_KICK";
    case BaseActivity_t::ACT_VR_PISTOL_BURST_ATTACK: return "ACT_VR_PISTOL_BURST_ATTACK";
    case BaseActivity_t::ACT_VR_SHOTGUN_GRENADE_TWIST: return "ACT_VR_SHOTGUN_GRENADE_TWIST";
    case BaseActivity_t::ACT_DIE_STAND: return "ACT_DIE_STAND";
    case BaseActivity_t::ACT_DIE_STAND_HEADSHOT: return "ACT_DIE_STAND_HEADSHOT";
    case BaseActivity_t::ACT_DIE_CROUCH: return "ACT_DIE_CROUCH";
    case BaseActivity_t::ACT_DIE_CROUCH_HEADSHOT: return "ACT_DIE_CROUCH_HEADSHOT";
    case BaseActivity_t::ACT_CSGO_NULL: return "ACT_CSGO_NULL";
    case BaseActivity_t::ACT_CSGO_DEFUSE: return "ACT_CSGO_DEFUSE";
    case BaseActivity_t::ACT_CSGO_DEFUSE_WITH_KIT: return "ACT_CSGO_DEFUSE_WITH_KIT";
    case BaseActivity_t::ACT_CSGO_FLASHBANG_REACTION: return "ACT_CSGO_FLASHBANG_REACTION";
    case BaseActivity_t::ACT_CSGO_FIRE_PRIMARY: return "ACT_CSGO_FIRE_PRIMARY";
    case BaseActivity_t::ACT_CSGO_FIRE_PRIMARY_OPT_1: return "ACT_CSGO_FIRE_PRIMARY_OPT_1";
    case BaseActivity_t::ACT_CSGO_FIRE_PRIMARY_OPT_2: return "ACT_CSGO_FIRE_PRIMARY_OPT_2";
    case BaseActivity_t::ACT_CSGO_FIRE_SECONDARY: return "ACT_CSGO_FIRE_SECONDARY";
    case BaseActivity_t::ACT_CSGO_FIRE_SECONDARY_OPT_1: return "ACT_CSGO_FIRE_SECONDARY_OPT_1";
    case BaseActivity_t::ACT_CSGO_FIRE_SECONDARY_OPT_2: return "ACT_CSGO_FIRE_SECONDARY_OPT_2";
    case BaseActivity_t::ACT_CSGO_RELOAD: return "ACT_CSGO_RELOAD";
    case BaseActivity_t::ACT_CSGO_RELOAD_START: return "ACT_CSGO_RELOAD_START";
    case BaseActivity_t::ACT_CSGO_RELOAD_LOOP: return "ACT_CSGO_RELOAD_LOOP";
    case BaseActivity_t::ACT_CSGO_RELOAD_END: return "ACT_CSGO_RELOAD_END";
    case BaseActivity_t::ACT_CSGO_OPERATE: return "ACT_CSGO_OPERATE";
    case BaseActivity_t::ACT_CSGO_DEPLOY: return "ACT_CSGO_DEPLOY";
    case BaseActivity_t::ACT_CSGO_CATCH: return "ACT_CSGO_CATCH";
    case BaseActivity_t::ACT_CSGO_SILENCER_DETACH: return "ACT_CSGO_SILENCER_DETACH";
    case BaseActivity_t::ACT_CSGO_SILENCER_ATTACH: return "ACT_CSGO_SILENCER_ATTACH";
    case BaseActivity_t::ACT_CSGO_TWITCH: return "ACT_CSGO_TWITCH";
    case BaseActivity_t::ACT_CSGO_TWITCH_BUYZONE: return "ACT_CSGO_TWITCH_BUYZONE";
    case BaseActivity_t::ACT_CSGO_PLANT_BOMB: return "ACT_CSGO_PLANT_BOMB";
    case BaseActivity_t::ACT_CSGO_IDLE_TURN_BALANCEADJUST: return "ACT_CSGO_IDLE_TURN_BALANCEADJUST";
    case BaseActivity_t::ACT_CSGO_IDLE_ADJUST_STOPPEDMOVING: return "ACT_CSGO_IDLE_ADJUST_STOPPEDMOVING";
    case BaseActivity_t::ACT_CSGO_ALIVE_LOOP: return "ACT_CSGO_ALIVE_LOOP";
    case BaseActivity_t::ACT_CSGO_FLINCH: return "ACT_CSGO_FLINCH";
    case BaseActivity_t::ACT_CSGO_FLINCH_HEAD: return "ACT_CSGO_FLINCH_HEAD";
    case BaseActivity_t::ACT_CSGO_FLINCH_MOLOTOV: return "ACT_CSGO_FLINCH_MOLOTOV";
    case BaseActivity_t::ACT_CSGO_JUMP: return "ACT_CSGO_JUMP";
    case BaseActivity_t::ACT_CSGO_FALL: return "ACT_CSGO_FALL";
    case BaseActivity_t::ACT_CSGO_CLIMB_LADDER: return "ACT_CSGO_CLIMB_LADDER";
    case BaseActivity_t::ACT_CSGO_LAND_LIGHT: return "ACT_CSGO_LAND_LIGHT";
    case BaseActivity_t::ACT_CSGO_LAND_HEAVY: return "ACT_CSGO_LAND_HEAVY";
    case BaseActivity_t::ACT_CSGO_EXIT_LADDER_TOP: return "ACT_CSGO_EXIT_LADDER_TOP";
    case BaseActivity_t::ACT_CSGO_EXIT_LADDER_BOTTOM: return "ACT_CSGO_EXIT_LADDER_BOTTOM";
    case BaseActivity_t::ACT_CSGO_PARACHUTE: return "ACT_CSGO_PARACHUTE";
    case BaseActivity_t::ACT_CSGO_TAUNT: return "ACT_CSGO_TAUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(BeamType_t v) noexcept {
    switch (v) {
    case BeamType_t::BEAM_INVALID: return "BEAM_INVALID";
    case BeamType_t::BEAM_POINTS: return "BEAM_POINTS";
    case BeamType_t::BEAM_ENTPOINT: return "BEAM_ENTPOINT";
    case BeamType_t::BEAM_ENTS: return "BEAM_ENTS";
    case BeamType_t::xxBEAM_HOSExxunused: return "xxBEAM_HOSExxunused";
    case BeamType_t::BEAM_SPLINE: return "BEAM_SPLINE";
    case BeamType_t::BEAM_LASER: return "BEAM_LASER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(BeginDeathLifeStateTransition_t v) noexcept {
    switch (v) {
    case BeginDeathLifeStateTransition_t::TRANSITION_TO_LIFESTATE_DYING: return "TRANSITION_TO_LIFESTATE_DYING";
    case BeginDeathLifeStateTransition_t::TRANSITION_TO_LIFESTATE_DEAD: return "TRANSITION_TO_LIFESTATE_DEAD";
    }
    return std::string_view{};
}
constexpr std::string_view Name(Bidirectional_Messages v) noexcept {
    switch (v) {
    case Bidirectional_Messages::bi_RebroadcastGameEvent: return "bi_RebroadcastGameEvent";
    case Bidirectional_Messages::bi_RebroadcastSource: return "bi_RebroadcastSource";
    case Bidirectional_Messages::bi_GameEvent_DEPRECATED: return "bi_GameEvent_DEPRECATED";
    case Bidirectional_Messages::bi_PredictionEvent: return "bi_PredictionEvent";
    }
    return std::string_view{};
}
constexpr std::string_view Name(BloodType v) noexcept {
    switch (v) {
    case BloodType::Unspecified: return "Unspecified";
    case BloodType::None: return "None";
    case BloodType::ColorRed: return "ColorRed";
    case BloodType::ColorYellow: return "ColorYellow";
    case BloodType::ColorGreen: return "ColorGreen";
    }
    return std::string_view{};
}
constexpr std::string_view Name(BodySectionMutex_t v) noexcept {
    switch (v) {
    case BodySectionMutex_t::eNone: return "eNone";
    case BodySectionMutex_t::eLowerBody: return "eLowerBody";
    case BodySectionMutex_t::eUpperBody: return "eUpperBody";
    case BodySectionMutex_t::eFullBody: return "eFullBody";
    }
    return std::string_view{};
}
constexpr std::string_view Name(BreakableContentsType_t v) noexcept {
    switch (v) {
    case BreakableContentsType_t::BC_DEFAULT: return "BC_DEFAULT";
    case BreakableContentsType_t::BC_EMPTY: return "BC_EMPTY";
    case BreakableContentsType_t::BC_PROP_GROUP_OVERRIDE: return "BC_PROP_GROUP_OVERRIDE";
    case BreakableContentsType_t::BC_PARTICLE_SYSTEM_OVERRIDE: return "BC_PARTICLE_SYSTEM_OVERRIDE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(BrushSolidities_e v) noexcept {
    switch (v) {
    case BrushSolidities_e::BRUSHSOLID_TOGGLE: return "BRUSHSOLID_TOGGLE";
    case BrushSolidities_e::BRUSHSOLID_NEVER: return "BRUSHSOLID_NEVER";
    case BrushSolidities_e::BRUSHSOLID_ALWAYS: return "BRUSHSOLID_ALWAYS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CDebugOverlayCombinedTypes_t v) noexcept {
    switch (v) {
    case CDebugOverlayCombinedTypes_t::ALL: return "ALL";
    case CDebugOverlayCombinedTypes_t::ANY: return "ANY";
    case CDebugOverlayCombinedTypes_t::COUNT: return "COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CDebugOverlayFilterTextType_t v) noexcept {
    switch (v) {
    case CDebugOverlayFilterTextType_t::FILTER_TEXT_NONE: return "FILTER_TEXT_NONE";
    case CDebugOverlayFilterTextType_t::MATCH: return "MATCH";
    case CDebugOverlayFilterTextType_t::HIERARCHY: return "HIERARCHY";
    case CDebugOverlayFilterTextType_t::COUNT: return "COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CDebugOverlayFilterType_t v) noexcept {
    switch (v) {
    case CDebugOverlayFilterType_t::NONE: return "NONE";
    case CDebugOverlayFilterType_t::TEXT: return "TEXT";
    case CDebugOverlayFilterType_t::ENTITY: return "ENTITY";
    case CDebugOverlayFilterType_t::COUNT: return "COUNT";
    case CDebugOverlayFilterType_t::TACTICAL_SEARCH: return "TACTICAL_SEARCH";
    case CDebugOverlayFilterType_t::AI_SCHEDULE: return "AI_SCHEDULE";
    case CDebugOverlayFilterType_t::AI_TASK: return "AI_TASK";
    case CDebugOverlayFilterType_t::AI_EVENT: return "AI_EVENT";
    case CDebugOverlayFilterType_t::AI_PATHFINDING: return "AI_PATHFINDING";
    case CDebugOverlayFilterType_t::END_SIM_HISTORY_TYPES: return "END_SIM_HISTORY_TYPES";
    case CDebugOverlayFilterType_t::COMBINED: return "COMBINED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CFuncMover_FindFollowMoverStrategy_t v) noexcept {
    switch (v) {
    case CFuncMover_FindFollowMoverStrategy_t::FIND_FOLLOW_MOVER_FORWARD_CLOSEST: return "FIND_FOLLOW_MOVER_FORWARD_CLOSEST";
    case CFuncMover_FindFollowMoverStrategy_t::FIND_FOLLOW_MOVER_REVERSE_CLOSEST: return "FIND_FOLLOW_MOVER_REVERSE_CLOSEST";
    case CFuncMover_FindFollowMoverStrategy_t::FIND_FOLLOW_MOVER_BIDIRECTIONAL_CLOSEST: return "FIND_FOLLOW_MOVER_BIDIRECTIONAL_CLOSEST";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CFuncMover_FollowConstraint_t v) noexcept {
    switch (v) {
    case CFuncMover_FollowConstraint_t::FOLLOW_CONSTRAINT_DISTANCE: return "FOLLOW_CONSTRAINT_DISTANCE";
    case CFuncMover_FollowConstraint_t::FOLLOW_CONSTRAINT_SPRING: return "FOLLOW_CONSTRAINT_SPRING";
    case CFuncMover_FollowConstraint_t::FOLLOW_CONSTRAINT_RATIO: return "FOLLOW_CONSTRAINT_RATIO";
    case CFuncMover_FollowConstraint_t::FOLLOW_CONSTRAINT_COUPLER: return "FOLLOW_CONSTRAINT_COUPLER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CFuncMover_FollowEntityDirection_t v) noexcept {
    switch (v) {
    case CFuncMover_FollowEntityDirection_t::FOLLOW_ENTITY_BIDIRECTIONAL: return "FOLLOW_ENTITY_BIDIRECTIONAL";
    case CFuncMover_FollowEntityDirection_t::FOLLOW_ENTITY_FORWARD: return "FOLLOW_ENTITY_FORWARD";
    case CFuncMover_FollowEntityDirection_t::FOLLOW_ENTITY_REVERSE: return "FOLLOW_ENTITY_REVERSE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CFuncMover_Move_t v) noexcept {
    switch (v) {
    case CFuncMover_Move_t::MOVE_LOOP: return "MOVE_LOOP";
    case CFuncMover_Move_t::MOVE_OSCILLATE: return "MOVE_OSCILLATE";
    case CFuncMover_Move_t::MOVE_STOP_AT_END: return "MOVE_STOP_AT_END";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CFuncMover_OrientationUpdate_t v) noexcept {
    switch (v) {
    case CFuncMover_OrientationUpdate_t::ORIENTATION_FORWARD_PATH: return "ORIENTATION_FORWARD_PATH";
    case CFuncMover_OrientationUpdate_t::ORIENTATION_FORWARD_PATH_AND_FIXED_PITCH: return "ORIENTATION_FORWARD_PATH_AND_FIXED_PITCH";
    case CFuncMover_OrientationUpdate_t::ORIENTATION_FORWARD_PATH_AND_UP_CONTROL_POINT: return "ORIENTATION_FORWARD_PATH_AND_UP_CONTROL_POINT";
    case CFuncMover_OrientationUpdate_t::ORIENTATION_MATCH_CONTROL_POINT: return "ORIENTATION_MATCH_CONTROL_POINT";
    case CFuncMover_OrientationUpdate_t::ORIENTATION_FIXED: return "ORIENTATION_FIXED";
    case CFuncMover_OrientationUpdate_t::ORIENTATION_FACE_PLAYER: return "ORIENTATION_FACE_PLAYER";
    case CFuncMover_OrientationUpdate_t::ORIENTATION_FORWARD_MOVEMENT_DIRECTION: return "ORIENTATION_FORWARD_MOVEMENT_DIRECTION";
    case CFuncMover_OrientationUpdate_t::ORIENTATION_FORWARD_MOVEMENT_DIRECTION_AND_UP_CONTROL_POINT: return "ORIENTATION_FORWARD_MOVEMENT_DIRECTION_AND_UP_CONTROL_POINT";
    case CFuncMover_OrientationUpdate_t::ORIENTATION_FACE_ENTITY: return "ORIENTATION_FACE_ENTITY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CFuncMover_PathRebuildStrategy_t v) noexcept {
    switch (v) {
    case CFuncMover_PathRebuildStrategy_t::PATH_REBUILD_DONT_MOVE: return "PATH_REBUILD_DONT_MOVE";
    case CFuncMover_PathRebuildStrategy_t::PATH_REBUILD_MAINTAIN_T: return "PATH_REBUILD_MAINTAIN_T";
    case CFuncMover_PathRebuildStrategy_t::PATH_REBUILD_USE_CURRENT_NODE_T: return "PATH_REBUILD_USE_CURRENT_NODE_T";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CFuncMover_TransitionToPathNodeAction_t v) noexcept {
    switch (v) {
    case CFuncMover_TransitionToPathNodeAction_t::TRANSITION_TO_PATH_NODE_ACTION_NONE: return "TRANSITION_TO_PATH_NODE_ACTION_NONE";
    case CFuncMover_TransitionToPathNodeAction_t::TRANSITION_TO_PATH_NODE_ACTION_START_FORWARD: return "TRANSITION_TO_PATH_NODE_ACTION_START_FORWARD";
    case CFuncMover_TransitionToPathNodeAction_t::TRANSITION_TO_PATH_NODE_ACTION_START_REVERSE: return "TRANSITION_TO_PATH_NODE_ACTION_START_REVERSE";
    case CFuncMover_TransitionToPathNodeAction_t::TRANSITION_TO_PATH_NODE_TRANSITIONING: return "TRANSITION_TO_PATH_NODE_TRANSITIONING";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CFuncRotator_Rotate_t v) noexcept {
    switch (v) {
    case CFuncRotator_Rotate_t::ROTATE_LOOP: return "ROTATE_LOOP";
    case CFuncRotator_Rotate_t::ROTATE_OSCILLATE: return "ROTATE_OSCILLATE";
    case CFuncRotator_Rotate_t::ROTATE_STOP_AT_END: return "ROTATE_STOP_AT_END";
    case CFuncRotator_Rotate_t::ROTATE_LOOK_AT_TARGET: return "ROTATE_LOOK_AT_TARGET";
    case CFuncRotator_Rotate_t::ROTATE_LOOK_AT_TARGET_ONLY_YAW: return "ROTATE_LOOK_AT_TARGET_ONLY_YAW";
    case CFuncRotator_Rotate_t::ROTATE_LOOK_AT_TARGET_ONLY_PITCH: return "ROTATE_LOOK_AT_TARGET_ONLY_PITCH";
    case CFuncRotator_Rotate_t::ROTATE_RETURN_TO_INITIAL_ORIENTATION: return "ROTATE_RETURN_TO_INITIAL_ORIENTATION";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CFuncRotator_RotationAxis_t v) noexcept {
    switch (v) {
    case CFuncRotator_RotationAxis_t::ROTATION_AXIS_UNDEFINED: return "ROTATION_AXIS_UNDEFINED";
    case CFuncRotator_RotationAxis_t::ROTATION_AXIS_YAW: return "ROTATION_AXIS_YAW";
    case CFuncRotator_RotationAxis_t::ROTATION_AXIS_PITCH: return "ROTATION_AXIS_PITCH";
    case CFuncRotator_RotationAxis_t::ROTATION_AXIS_ROLL: return "ROTATION_AXIS_ROLL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CHeadLookParams_HeadLookPriority_t v) noexcept {
    switch (v) {
    case CHeadLookParams_HeadLookPriority_t::BORING: return "BORING";
    case CHeadLookParams_HeadLookPriority_t::INTERESTING: return "INTERESTING";
    case CHeadLookParams_HeadLookPriority_t::IMPORTANT: return "IMPORTANT";
    case CHeadLookParams_HeadLookPriority_t::CRITICAL: return "CRITICAL";
    case CHeadLookParams_HeadLookPriority_t::MANDATORY: return "MANDATORY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CInfoChoreoLocatorShapeType_t v) noexcept {
    switch (v) {
    case CInfoChoreoLocatorShapeType_t::POINT: return "POINT";
    case CInfoChoreoLocatorShapeType_t::LINE: return "LINE";
    case CInfoChoreoLocatorShapeType_t::RADIUS: return "RADIUS";
    case CInfoChoreoLocatorShapeType_t::COUNT: return "COUNT";
    case CInfoChoreoLocatorShapeType_t::NONE: return "NONE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CLC_Messages v) noexcept {
    switch (v) {
    case CLC_Messages::clc_ClientInfo: return "clc_ClientInfo";
    case CLC_Messages::clc_Move: return "clc_Move";
    case CLC_Messages::clc_VoiceData: return "clc_VoiceData";
    case CLC_Messages::clc_BaselineAck: return "clc_BaselineAck";
    case CLC_Messages::clc_RespondCvarValue: return "clc_RespondCvarValue";
    case CLC_Messages::clc_LoadingProgress: return "clc_LoadingProgress";
    case CLC_Messages::clc_SplitPlayerConnect: return "clc_SplitPlayerConnect";
    case CLC_Messages::clc_SplitPlayerDisconnect: return "clc_SplitPlayerDisconnect";
    case CLC_Messages::clc_ServerStatus: return "clc_ServerStatus";
    case CLC_Messages::clc_RequestPause: return "clc_RequestPause";
    case CLC_Messages::clc_CmdKeyValues: return "clc_CmdKeyValues";
    case CLC_Messages::clc_RconServerDetails: return "clc_RconServerDetails";
    case CLC_Messages::clc_HltvReplay: return "clc_HltvReplay";
    case CLC_Messages::clc_Diagnostic: return "clc_Diagnostic";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CLICK_BEHAVIORS v) noexcept {
    switch (v) {
    case CLICK_BEHAVIORS::DOTA_CLICK_BEHAVIOR_NONE: return "DOTA_CLICK_BEHAVIOR_NONE";
    case CLICK_BEHAVIORS::DOTA_CLICK_BEHAVIOR_MOVE: return "DOTA_CLICK_BEHAVIOR_MOVE";
    case CLICK_BEHAVIORS::DOTA_CLICK_BEHAVIOR_ATTACK: return "DOTA_CLICK_BEHAVIOR_ATTACK";
    case CLICK_BEHAVIORS::DOTA_CLICK_BEHAVIOR_CAST: return "DOTA_CLICK_BEHAVIOR_CAST";
    case CLICK_BEHAVIORS::DOTA_CLICK_BEHAVIOR_DROP_ITEM: return "DOTA_CLICK_BEHAVIOR_DROP_ITEM";
    case CLICK_BEHAVIORS::DOTA_CLICK_BEHAVIOR_DROP_SHOP_ITEM: return "DOTA_CLICK_BEHAVIOR_DROP_SHOP_ITEM";
    case CLICK_BEHAVIORS::DOTA_CLICK_BEHAVIOR_DRAG: return "DOTA_CLICK_BEHAVIOR_DRAG";
    case CLICK_BEHAVIORS::DOTA_CLICK_BEHAVIOR_LEARN_ABILITY: return "DOTA_CLICK_BEHAVIOR_LEARN_ABILITY";
    case CLICK_BEHAVIORS::DOTA_CLICK_BEHAVIOR_PATROL: return "DOTA_CLICK_BEHAVIOR_PATROL";
    case CLICK_BEHAVIORS::DOTA_CLICK_BEHAVIOR_VECTOR_CAST: return "DOTA_CLICK_BEHAVIOR_VECTOR_CAST";
    case CLICK_BEHAVIORS::DOTA_CLICK_BEHAVIOR_UNUSED: return "DOTA_CLICK_BEHAVIOR_UNUSED";
    case CLICK_BEHAVIORS::DOTA_CLICK_BEHAVIOR_RADAR: return "DOTA_CLICK_BEHAVIOR_RADAR";
    case CLICK_BEHAVIORS::DOTA_CLICK_BEHAVIOR_LAST: return "DOTA_CLICK_BEHAVIOR_LAST";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CLogicBranchList_LogicBranchListenerLastState_t v) noexcept {
    switch (v) {
    case CLogicBranchList_LogicBranchListenerLastState_t::LOGIC_BRANCH_LISTENER_NOT_INIT: return "LOGIC_BRANCH_LISTENER_NOT_INIT";
    case CLogicBranchList_LogicBranchListenerLastState_t::LOGIC_BRANCH_LISTENER_ALL_TRUE: return "LOGIC_BRANCH_LISTENER_ALL_TRUE";
    case CLogicBranchList_LogicBranchListenerLastState_t::LOGIC_BRANCH_LISTENER_ALL_FALSE: return "LOGIC_BRANCH_LISTENER_ALL_FALSE";
    case CLogicBranchList_LogicBranchListenerLastState_t::LOGIC_BRANCH_LISTENER_MIXED: return "LOGIC_BRANCH_LISTENER_MIXED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CPathMoverEntitySpawner_TemplateChoiceStrategy_t v) noexcept {
    switch (v) {
    case CPathMoverEntitySpawner_TemplateChoiceStrategy_t::TEMPLATE_CHOICE_COUNT_SEQUENTIAL: return "TEMPLATE_CHOICE_COUNT_SEQUENTIAL";
    case CPathMoverEntitySpawner_TemplateChoiceStrategy_t::TEMPLATE_CHOICE_WEIGHTED_RANDOM: return "TEMPLATE_CHOICE_WEIGHTED_RANDOM";
    case CPathMoverEntitySpawner_TemplateChoiceStrategy_t::TEMPLATE_CHOICE_COUNT_RANDOM: return "TEMPLATE_CHOICE_COUNT_RANDOM";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CPhysicsProp_CrateType_t v) noexcept {
    switch (v) {
    case CPhysicsProp_CrateType_t::CRATE_SPECIFIC_ITEM: return "CRATE_SPECIFIC_ITEM";
    case CPhysicsProp_CrateType_t::CRATE_TYPE_COUNT: return "CRATE_TYPE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CRR_Response_ResponseEnum_t v) noexcept {
    switch (v) {
    case CRR_Response_ResponseEnum_t::MAX_RESPONSE_NAME: return "MAX_RESPONSE_NAME";
    case CRR_Response_ResponseEnum_t::MAX_RULE_NAME: return "MAX_RULE_NAME";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CanPlaySequence_t v) noexcept {
    switch (v) {
    case CanPlaySequence_t::CANNOT_PLAY: return "CANNOT_PLAY";
    case CanPlaySequence_t::CAN_PLAY_NOW: return "CAN_PLAY_NOW";
    case CanPlaySequence_t::CAN_PLAY_ENQUEUED: return "CAN_PLAY_ENQUEUED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CavernCrawlChallengeType_t v) noexcept {
    switch (v) {
    case CavernCrawlChallengeType_t::CAVERN_CRAWL_CHALLENGE_TYPE_INVALID: return "CAVERN_CRAWL_CHALLENGE_TYPE_INVALID";
    case CavernCrawlChallengeType_t::CAVERN_CRAWL_CHALLENGE_FIRST_CUSTOM_TYPE: return "CAVERN_CRAWL_CHALLENGE_FIRST_CUSTOM_TYPE";
    case CavernCrawlChallengeType_t::CAVERN_CRAWL_CHALLENGE_FIRST_VALID_SPECIAL_TYPE: return "CAVERN_CRAWL_CHALLENGE_FIRST_VALID_SPECIAL_TYPE";
    case CavernCrawlChallengeType_t::CAVERN_CRAWL_CHALLENGE_TYPE_CAVE_IN: return "CAVERN_CRAWL_CHALLENGE_TYPE_CAVE_IN";
    case CavernCrawlChallengeType_t::CAVERN_CRAWL_CHALLENGE_LAST_VALID_TYPE_PLUS_ONE: return "CAVERN_CRAWL_CHALLENGE_LAST_VALID_TYPE_PLUS_ONE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CavernCrawlItemType_t v) noexcept {
    switch (v) {
    case CavernCrawlItemType_t::CAVERN_CRAWL_ITEM_TYPE_INVALID: return "CAVERN_CRAWL_ITEM_TYPE_INVALID";
    case CavernCrawlItemType_t::CAVERN_CRAWL_ITEM_TYPE_KEY: return "CAVERN_CRAWL_ITEM_TYPE_KEY";
    case CavernCrawlItemType_t::CAVERN_CRAWL_ITEM_TYPE_FLARE: return "CAVERN_CRAWL_ITEM_TYPE_FLARE";
    case CavernCrawlItemType_t::CAVERN_CRAWL_ITEM_TYPE_SWAP: return "CAVERN_CRAWL_ITEM_TYPE_SWAP";
    case CavernCrawlItemType_t::CAVERN_CRAWL_ITEM_TYPE_CULLING_BLADE: return "CAVERN_CRAWL_ITEM_TYPE_CULLING_BLADE";
    case CavernCrawlItemType_t::CAVERN_CRAWL_ITEM_TYPE_SHOVEL: return "CAVERN_CRAWL_ITEM_TYPE_SHOVEL";
    case CavernCrawlItemType_t::CAVERN_CRAWL_ITEM_TYPE_COUNT: return "CAVERN_CRAWL_ITEM_TYPE_COUNT";
    case CavernCrawlItemType_t::CAVERN_CRAWL_ITEM_TYPE_FIRST_FAKE: return "CAVERN_CRAWL_ITEM_TYPE_FIRST_FAKE";
    case CavernCrawlItemType_t::CAVERN_CRAWL_ITEM_TYPE_AFTER_FAKES: return "CAVERN_CRAWL_ITEM_TYPE_AFTER_FAKES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ChatIgnoreType_t v) noexcept {
    switch (v) {
    case ChatIgnoreType_t::CHAT_IGNORE_NONE: return "CHAT_IGNORE_NONE";
    case ChatIgnoreType_t::CHAT_IGNORE_ALL: return "CHAT_IGNORE_ALL";
    case ChatIgnoreType_t::CHAT_IGNORE_TEAM: return "CHAT_IGNORE_TEAM";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ChoreoAnimationLayerType_t v) noexcept {
    switch (v) {
    case ChoreoAnimationLayerType_t::eBase: return "eBase";
    case ChoreoAnimationLayerType_t::eOverlay: return "eOverlay";
    case ChoreoAnimationLayerType_t::eAdditive: return "eAdditive";
    case ChoreoAnimationLayerType_t::eModelSpace: return "eModelSpace";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ChoreoChannelType_t v) noexcept {
    switch (v) {
    case ChoreoChannelType_t::eUnknown: return "eUnknown";
    case ChoreoChannelType_t::eAnimation: return "eAnimation";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ChoreoExternalAnimgraphControlState_t v) noexcept {
    switch (v) {
    case ChoreoExternalAnimgraphControlState_t::eNone: return "eNone";
    case ChoreoExternalAnimgraphControlState_t::eExit: return "eExit";
    case ChoreoExternalAnimgraphControlState_t::eFallbackExit: return "eFallbackExit";
    case ChoreoExternalAnimgraphControlState_t::eState01: return "eState01";
    case ChoreoExternalAnimgraphControlState_t::eState02: return "eState02";
    case ChoreoExternalAnimgraphControlState_t::eState03: return "eState03";
    case ChoreoExternalAnimgraphControlState_t::eState04: return "eState04";
    case ChoreoExternalAnimgraphControlState_t::eState05: return "eState05";
    case ChoreoExternalAnimgraphControlState_t::eLooping: return "eLooping";
    case ChoreoExternalAnimgraphControlState_t::eCount: return "eCount";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ChoreoLocatorArrivalOptionFlags_t v) noexcept {
    switch (v) {
    case ChoreoLocatorArrivalOptionFlags_t::eLocatorArrivalOption_None: return "eLocatorArrivalOption_None";
    case ChoreoLocatorArrivalOptionFlags_t::eLocatorArrivalOption_DontStopAtGoal: return "eLocatorArrivalOption_DontStopAtGoal";
    case ChoreoLocatorArrivalOptionFlags_t::eLocatorArrivalOption_IgnoreArrivalFacing: return "eLocatorArrivalOption_IgnoreArrivalFacing";
    case ChoreoLocatorArrivalOptionFlags_t::eLocatorArrivalOption_SmoothArrivalPath: return "eLocatorArrivalOption_SmoothArrivalPath";
    case ChoreoLocatorArrivalOptionFlags_t::eLocatorArrivalOption_DontStopAtGoalIfAligned: return "eLocatorArrivalOption_DontStopAtGoalIfAligned";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ChoreoLookAtConditions_t v) noexcept {
    switch (v) {
    case ChoreoLookAtConditions_t::WHILE_MOVING: return "WHILE_MOVING";
    case ChoreoLookAtConditions_t::WHILE_ANIMATING: return "WHILE_ANIMATING";
    case ChoreoLookAtConditions_t::DURING_OUTRO: return "DURING_OUTRO";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ChoreoLookAtMode_t v) noexcept {
    switch (v) {
    case ChoreoLookAtMode_t::eInvalid: return "eInvalid";
    case ChoreoLookAtMode_t::eChest: return "eChest";
    case ChoreoLookAtMode_t::eHead: return "eHead";
    case ChoreoLookAtMode_t::eEyesOnly: return "eEyesOnly";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ChoreoLookAtSpeed_t v) noexcept {
    switch (v) {
    case ChoreoLookAtSpeed_t::eInvalid: return "eInvalid";
    case ChoreoLookAtSpeed_t::eSlow: return "eSlow";
    case ChoreoLookAtSpeed_t::eMedium: return "eMedium";
    case ChoreoLookAtSpeed_t::eFast: return "eFast";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ChoreoScriptedMoveTo_t v) noexcept {
    switch (v) {
    case ChoreoScriptedMoveTo_t::eWait: return "eWait";
    case ChoreoScriptedMoveTo_t::eMoveWithGait: return "eMoveWithGait";
    case ChoreoScriptedMoveTo_t::eTeleport: return "eTeleport";
    case ChoreoScriptedMoveTo_t::eWaitFacing: return "eWaitFacing";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ChoreoStrafeMode_t v) noexcept {
    switch (v) {
    case ChoreoStrafeMode_t::DEFAULT: return "DEFAULT";
    case ChoreoStrafeMode_t::ENABLE: return "ENABLE";
    case ChoreoStrafeMode_t::DISABLE: return "DISABLE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(Class_T v) noexcept {
    switch (v) {
    case Class_T::CLASS_NONE: return "CLASS_NONE";
    case Class_T::CLASS_PLAYER: return "CLASS_PLAYER";
    case Class_T::CLASS_PLAYER_ALLY: return "CLASS_PLAYER_ALLY";
    case Class_T::CLASS_CROWNFALL_SURVIVOR_UNIT: return "CLASS_CROWNFALL_SURVIVOR_UNIT";
    case Class_T::NUM_CLASSIFY_CLASSES: return "NUM_CLASSIFY_CLASSES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CourierState_t v) noexcept {
    switch (v) {
    case CourierState_t::COURIER_STATE_INIT: return "COURIER_STATE_INIT";
    case CourierState_t::COURIER_STATE_IDLE: return "COURIER_STATE_IDLE";
    case CourierState_t::COURIER_STATE_AT_BASE: return "COURIER_STATE_AT_BASE";
    case CourierState_t::COURIER_STATE_MOVING: return "COURIER_STATE_MOVING";
    case CourierState_t::COURIER_STATE_DELIVERING_ITEMS: return "COURIER_STATE_DELIVERING_ITEMS";
    case CourierState_t::COURIER_STATE_RETURNING_TO_BASE: return "COURIER_STATE_RETURNING_TO_BASE";
    case CourierState_t::COURIER_STATE_DEAD: return "COURIER_STATE_DEAD";
    case CourierState_t::COURIER_STATE_GOING_TO_SECRET_SHOP: return "COURIER_STATE_GOING_TO_SECRET_SHOP";
    case CourierState_t::COURIER_STATE_AT_SECRET_SHOP: return "COURIER_STATE_AT_SECRET_SHOP";
    case CourierState_t::COURIER_NUM_STATES: return "COURIER_NUM_STATES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CraftworksQuestType_t v) noexcept {
    switch (v) {
    case CraftworksQuestType_t::k_eCraftworksQuest_Invalid: return "k_eCraftworksQuest_Invalid";
    case CraftworksQuestType_t::k_eCraftworksQuest_StatTracker: return "k_eCraftworksQuest_StatTracker";
    case CraftworksQuestType_t::k_eCraftworksQuest_GiveCommend: return "k_eCraftworksQuest_GiveCommend";
    case CraftworksQuestType_t::k_eCraftworksQuest_ReceiveCommend: return "k_eCraftworksQuest_ReceiveCommend";
    }
    return std::string_view{};
}
constexpr std::string_view Name(CreatureAbilityType v) noexcept {
    switch (v) {
    case CreatureAbilityType::CREATURE_ABILITY_OFFENSIVE: return "CREATURE_ABILITY_OFFENSIVE";
    case CreatureAbilityType::CREATURE_ABILITY_DEFENSIVE: return "CREATURE_ABILITY_DEFENSIVE";
    case CreatureAbilityType::CREATURE_ABILITY_ESCAPE: return "CREATURE_ABILITY_ESCAPE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DAMAGE_TYPES v) noexcept {
    switch (v) {
    case DAMAGE_TYPES::DAMAGE_TYPE_NONE: return "DAMAGE_TYPE_NONE";
    case DAMAGE_TYPES::DAMAGE_TYPE_PHYSICAL: return "DAMAGE_TYPE_PHYSICAL";
    case DAMAGE_TYPES::DAMAGE_TYPE_MAGICAL: return "DAMAGE_TYPE_MAGICAL";
    case DAMAGE_TYPES::DAMAGE_TYPE_PURE: return "DAMAGE_TYPE_PURE";
    case DAMAGE_TYPES::DAMAGE_TYPE_HP_REMOVAL: return "DAMAGE_TYPE_HP_REMOVAL";
    case DAMAGE_TYPES::DAMAGE_TYPE_ABILITY_DEFINED: return "DAMAGE_TYPE_ABILITY_DEFINED";
    case DAMAGE_TYPES::DAMAGE_TYPE_ALL: return "DAMAGE_TYPE_ALL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DIALOG_TYPE v) noexcept {
    switch (v) {
    case DIALOG_TYPE::DIALOG_MSG: return "DIALOG_MSG";
    case DIALOG_TYPE::DIALOG_MENU: return "DIALOG_MENU";
    case DIALOG_TYPE::DIALOG_TEXT: return "DIALOG_TEXT";
    case DIALOG_TYPE::DIALOG_ENTRY: return "DIALOG_ENTRY";
    case DIALOG_TYPE::DIALOG_ASKCONNECT: return "DIALOG_ASKCONNECT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAAbilitySpeakTrigger_t v) noexcept {
    switch (v) {
    case DOTAAbilitySpeakTrigger_t::DOTA_ABILITY_SPEAK_START_ACTION_PHASE: return "DOTA_ABILITY_SPEAK_START_ACTION_PHASE";
    case DOTAAbilitySpeakTrigger_t::DOTA_ABILITY_SPEAK_CAST: return "DOTA_ABILITY_SPEAK_CAST";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTABehaviorLevel_t v) noexcept {
    switch (v) {
    case DOTABehaviorLevel_t::DOTA_BEHAVIOR_LEVEL_NONE: return "DOTA_BEHAVIOR_LEVEL_NONE";
    case DOTABehaviorLevel_t::DOTA_BEHAVIOR_LEVEL_RANKED_ALLOWED: return "DOTA_BEHAVIOR_LEVEL_RANKED_ALLOWED";
    case DOTABehaviorLevel_t::DOTA_BEHAVIOR_LEVEL_PAUSING: return "DOTA_BEHAVIOR_LEVEL_PAUSING";
    case DOTABehaviorLevel_t::DOTA_BEHAVIOR_LEVEL_DROPS: return "DOTA_BEHAVIOR_LEVEL_DROPS";
    case DOTABehaviorLevel_t::DOTA_BEHAVIOR_LEVEL_COACHING: return "DOTA_BEHAVIOR_LEVEL_COACHING";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTABotDifficulty v) noexcept {
    switch (v) {
    case DOTABotDifficulty::BOT_DIFFICULTY_PASSIVE: return "BOT_DIFFICULTY_PASSIVE";
    case DOTABotDifficulty::BOT_DIFFICULTY_EASY: return "BOT_DIFFICULTY_EASY";
    case DOTABotDifficulty::BOT_DIFFICULTY_MEDIUM: return "BOT_DIFFICULTY_MEDIUM";
    case DOTABotDifficulty::BOT_DIFFICULTY_HARD: return "BOT_DIFFICULTY_HARD";
    case DOTABotDifficulty::BOT_DIFFICULTY_UNFAIR: return "BOT_DIFFICULTY_UNFAIR";
    case DOTABotDifficulty::BOT_DIFFICULTY_INVALID: return "BOT_DIFFICULTY_INVALID";
    case DOTABotDifficulty::BOT_DIFFICULTY_EXTRA1: return "BOT_DIFFICULTY_EXTRA1";
    case DOTABotDifficulty::BOT_DIFFICULTY_EXTRA2: return "BOT_DIFFICULTY_EXTRA2";
    case DOTABotDifficulty::BOT_DIFFICULTY_EXTRA3: return "BOT_DIFFICULTY_EXTRA3";
    case DOTABotDifficulty::BOT_DIFFICULTY_NPX: return "BOT_DIFFICULTY_NPX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAChatChannelType_t v) noexcept {
    switch (v) {
    case DOTAChatChannelType_t::DOTAChannelType_Regional: return "DOTAChannelType_Regional";
    case DOTAChatChannelType_t::DOTAChannelType_Custom: return "DOTAChannelType_Custom";
    case DOTAChatChannelType_t::DOTAChannelType_Party: return "DOTAChannelType_Party";
    case DOTAChatChannelType_t::DOTAChannelType_Lobby: return "DOTAChannelType_Lobby";
    case DOTAChatChannelType_t::DOTAChannelType_Team: return "DOTAChannelType_Team";
    case DOTAChatChannelType_t::DOTAChannelType_Guild: return "DOTAChannelType_Guild";
    case DOTAChatChannelType_t::DOTAChannelType_Fantasy: return "DOTAChannelType_Fantasy";
    case DOTAChatChannelType_t::DOTAChannelType_Whisper: return "DOTAChannelType_Whisper";
    case DOTAChatChannelType_t::DOTAChannelType_Console: return "DOTAChannelType_Console";
    case DOTAChatChannelType_t::DOTAChannelType_Tab: return "DOTAChannelType_Tab";
    case DOTAChatChannelType_t::DOTAChannelType_Invalid: return "DOTAChannelType_Invalid";
    case DOTAChatChannelType_t::DOTAChannelType_GameAll: return "DOTAChannelType_GameAll";
    case DOTAChatChannelType_t::DOTAChannelType_GameAllies: return "DOTAChannelType_GameAllies";
    case DOTAChatChannelType_t::DOTAChannelType_GameSpectator: return "DOTAChannelType_GameSpectator";
    case DOTAChatChannelType_t::DOTAChannelType_GameCoaching: return "DOTAChannelType_GameCoaching";
    case DOTAChatChannelType_t::DOTAChannelType_Cafe: return "DOTAChannelType_Cafe";
    case DOTAChatChannelType_t::DOTAChannelType_CustomGame: return "DOTAChannelType_CustomGame";
    case DOTAChatChannelType_t::DOTAChannelType_Private: return "DOTAChannelType_Private";
    case DOTAChatChannelType_t::DOTAChannelType_PostGame: return "DOTAChannelType_PostGame";
    case DOTAChatChannelType_t::DOTAChannelType_BattleCup: return "DOTAChannelType_BattleCup";
    case DOTAChatChannelType_t::DOTAChannelType_HLTVSpectator: return "DOTAChannelType_HLTVSpectator";
    case DOTAChatChannelType_t::DOTAChannelType_GameEvents: return "DOTAChannelType_GameEvents";
    case DOTAChatChannelType_t::DOTAChannelType_Trivia: return "DOTAChannelType_Trivia";
    case DOTAChatChannelType_t::DOTAChannelType_NewPlayer: return "DOTAChannelType_NewPlayer";
    case DOTAChatChannelType_t::DOTAChannelType_PrivateCoaching: return "DOTAChannelType_PrivateCoaching";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTACommLevel_t v) noexcept {
    switch (v) {
    case DOTACommLevel_t::DOTA_COMM_LEVEL_NONE: return "DOTA_COMM_LEVEL_NONE";
    case DOTACommLevel_t::DOTA_COMM_LEVEL_COOLDOWN: return "DOTA_COMM_LEVEL_COOLDOWN";
    case DOTACommLevel_t::DOTA_COMM_LEVEL_PINGS: return "DOTA_COMM_LEVEL_PINGS";
    case DOTACommLevel_t::DOTA_COMM_LEVEL_MAPDRAWING: return "DOTA_COMM_LEVEL_MAPDRAWING";
    case DOTACommLevel_t::DOTA_COMM_LEVEL_CHAT: return "DOTA_COMM_LEVEL_CHAT";
    case DOTACommLevel_t::DOTA_COMM_LEVEL_TIPPING: return "DOTA_COMM_LEVEL_TIPPING";
    case DOTACommLevel_t::DOTA_COMM_LEVEL_VOICE: return "DOTA_COMM_LEVEL_VOICE";
    case DOTACommLevel_t::DOTA_COMM_LEVEL_ALLIED_ABILITY: return "DOTA_COMM_LEVEL_ALLIED_ABILITY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTACommType_t v) noexcept {
    switch (v) {
    case DOTACommType_t::DOTA_COMM_TYPE_NONE: return "DOTA_COMM_TYPE_NONE";
    case DOTACommType_t::DOTA_COMM_TYPE_PING: return "DOTA_COMM_TYPE_PING";
    case DOTACommType_t::DOTA_COMM_TYPE_CHATWHEEL: return "DOTA_COMM_TYPE_CHATWHEEL";
    case DOTACommType_t::DOTA_COMM_TYPE_TIP: return "DOTA_COMM_TYPE_TIP";
    case DOTACommType_t::DOTA_COMM_TYPE_TEXT: return "DOTA_COMM_TYPE_TEXT";
    case DOTACommType_t::DOTA_COMM_TYPE_SHOWCASE: return "DOTA_COMM_TYPE_SHOWCASE";
    case DOTACommType_t::DOTA_COMM_TYPE_VOICE: return "DOTA_COMM_TYPE_VOICE";
    case DOTACommType_t::DOTA_COMM_TYPE_ALLY_ABILITY: return "DOTA_COMM_TYPE_ALLY_ABILITY";
    case DOTACommType_t::DOTA_COMM_TYPE_PAUSE: return "DOTA_COMM_TYPE_PAUSE";
    case DOTACommType_t::DOTA_COMM_TYPE_COACHING: return "DOTA_COMM_TYPE_COACHING";
    case DOTACommType_t::DOTA_COMM_TYPE_NOCOOLDOWN: return "DOTA_COMM_TYPE_NOCOOLDOWN";
    case DOTACommType_t::DOTA_COMM_TYPE_RANKEDMATCHMAKE: return "DOTA_COMM_TYPE_RANKEDMATCHMAKE";
    case DOTACommType_t::DOTA_COMM_TYPE_DROPS: return "DOTA_COMM_TYPE_DROPS";
    case DOTACommType_t::DOTA_COMM_TYPE_NEWPLAYER_EXPERT: return "DOTA_COMM_TYPE_NEWPLAYER_EXPERT";
    case DOTACommType_t::DOTA_COMM_TYPE_COACHED: return "DOTA_COMM_TYPE_COACHED";
    case DOTACommType_t::DOTA_COMM_TYPE_MAPDRAWING: return "DOTA_COMM_TYPE_MAPDRAWING";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAConnectionState_t v) noexcept {
    switch (v) {
    case DOTAConnectionState_t::DOTA_CONNECTION_STATE_UNKNOWN: return "DOTA_CONNECTION_STATE_UNKNOWN";
    case DOTAConnectionState_t::DOTA_CONNECTION_STATE_NOT_YET_CONNECTED: return "DOTA_CONNECTION_STATE_NOT_YET_CONNECTED";
    case DOTAConnectionState_t::DOTA_CONNECTION_STATE_CONNECTED: return "DOTA_CONNECTION_STATE_CONNECTED";
    case DOTAConnectionState_t::DOTA_CONNECTION_STATE_DISCONNECTED: return "DOTA_CONNECTION_STATE_DISCONNECTED";
    case DOTAConnectionState_t::DOTA_CONNECTION_STATE_ABANDONED: return "DOTA_CONNECTION_STATE_ABANDONED";
    case DOTAConnectionState_t::DOTA_CONNECTION_STATE_LOADING: return "DOTA_CONNECTION_STATE_LOADING";
    case DOTAConnectionState_t::DOTA_CONNECTION_STATE_FAILED: return "DOTA_CONNECTION_STATE_FAILED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTACustomCameraEventFlags_t v) noexcept {
    switch (v) {
    case DOTACustomCameraEventFlags_t::k_ECustomCameraEventFlags_Zoom: return "k_ECustomCameraEventFlags_Zoom";
    case DOTACustomCameraEventFlags_t::k_ECustomCameraEventFlags_Position: return "k_ECustomCameraEventFlags_Position";
    case DOTACustomCameraEventFlags_t::k_ECustomCameraEventFlags_PositionPlayerHero: return "k_ECustomCameraEventFlags_PositionPlayerHero";
    case DOTACustomCameraEventFlags_t::k_ECustomCameraEventFlags_Pitch: return "k_ECustomCameraEventFlags_Pitch";
    case DOTACustomCameraEventFlags_t::k_ECustomCameraEventFlags_Yaw: return "k_ECustomCameraEventFlags_Yaw";
    case DOTACustomCameraEventFlags_t::k_ECustomCameraEventFlags_Lock: return "k_ECustomCameraEventFlags_Lock";
    case DOTACustomCameraEventFlags_t::k_ECustomCameraEventFlags_Unlock: return "k_ECustomCameraEventFlags_Unlock";
    case DOTACustomCameraEventFlags_t::k_ECustomCameraEventFlags_ResetDefault: return "k_ECustomCameraEventFlags_ResetDefault";
    case DOTACustomCameraEventFlags_t::k_ECustomCameraEventFlags_SpecificPlayer: return "k_ECustomCameraEventFlags_SpecificPlayer";
    case DOTACustomCameraEventFlags_t::k_ECustomCameraEventFlags_FadeOut: return "k_ECustomCameraEventFlags_FadeOut";
    case DOTACustomCameraEventFlags_t::k_ECustomCameraEventFlags_FadeIn: return "k_ECustomCameraEventFlags_FadeIn";
    case DOTACustomCameraEventFlags_t::k_ECustomCameraEventFlags_LetterboxOn: return "k_ECustomCameraEventFlags_LetterboxOn";
    case DOTACustomCameraEventFlags_t::k_ECustomCameraEventFlags_LetterboxOff: return "k_ECustomCameraEventFlags_LetterboxOff";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTACustomHeroPickRulesPhase_t v) noexcept {
    switch (v) {
    case DOTACustomHeroPickRulesPhase_t::PHASE_Ban: return "PHASE_Ban";
    case DOTACustomHeroPickRulesPhase_t::PHASE_Pick: return "PHASE_Pick";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTADamageFlag_t v) noexcept {
    switch (v) {
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_NONE: return "DOTA_DAMAGE_FLAG_NONE";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_IGNORES_MAGIC_ARMOR: return "DOTA_DAMAGE_FLAG_IGNORES_MAGIC_ARMOR";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_IGNORES_PHYSICAL_ARMOR: return "DOTA_DAMAGE_FLAG_IGNORES_PHYSICAL_ARMOR";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_BYPASSES_INVULNERABILITY: return "DOTA_DAMAGE_FLAG_BYPASSES_INVULNERABILITY";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_BYPASSES_PHYSICAL_BLOCK: return "DOTA_DAMAGE_FLAG_BYPASSES_PHYSICAL_BLOCK";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_REFLECTION: return "DOTA_DAMAGE_FLAG_REFLECTION";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_HPLOSS: return "DOTA_DAMAGE_FLAG_HPLOSS";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_NO_DIRECTOR_EVENT: return "DOTA_DAMAGE_FLAG_NO_DIRECTOR_EVENT";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_NON_LETHAL: return "DOTA_DAMAGE_FLAG_NON_LETHAL";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_NO_DAMAGE_MULTIPLIERS: return "DOTA_DAMAGE_FLAG_NO_DAMAGE_MULTIPLIERS";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_NO_SPELL_AMPLIFICATION: return "DOTA_DAMAGE_FLAG_NO_SPELL_AMPLIFICATION";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_DONT_DISPLAY_DAMAGE_IF_SOURCE_HIDDEN: return "DOTA_DAMAGE_FLAG_DONT_DISPLAY_DAMAGE_IF_SOURCE_HIDDEN";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_NO_SPELL_LIFESTEAL: return "DOTA_DAMAGE_FLAG_NO_SPELL_LIFESTEAL";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_PROPERTY_FIRE: return "DOTA_DAMAGE_FLAG_PROPERTY_FIRE";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_IGNORES_BASE_PHYSICAL_ARMOR: return "DOTA_DAMAGE_FLAG_IGNORES_BASE_PHYSICAL_ARMOR";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_SECONDARY_PROJECTILE_ATTACK: return "DOTA_DAMAGE_FLAG_SECONDARY_PROJECTILE_ATTACK";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_FORCE_SPELL_AMPLIFICATION: return "DOTA_DAMAGE_FLAG_FORCE_SPELL_AMPLIFICATION";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_MAGIC_AUTO_ATTACK: return "DOTA_DAMAGE_FLAG_MAGIC_AUTO_ATTACK";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_ATTACK_MODIFIER: return "DOTA_DAMAGE_FLAG_ATTACK_MODIFIER";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_BYPASSES_ALL_BLOCK: return "DOTA_DAMAGE_FLAG_BYPASSES_ALL_BLOCK";
    case DOTADamageFlag_t::DOTA_DAMAGE_FLAG_NO_REFLECTION: return "DOTA_DAMAGE_FLAG_NO_REFLECTION";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAHUDVisibility_t v) noexcept {
    switch (v) {
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_INVALID: return "DOTA_HUD_VISIBILITY_INVALID";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_TOP_TIMEOFDAY: return "DOTA_HUD_VISIBILITY_TOP_TIMEOFDAY";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_TOP_HEROES: return "DOTA_HUD_VISIBILITY_TOP_HEROES";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_TOP_SCOREBOARD: return "DOTA_HUD_VISIBILITY_TOP_SCOREBOARD";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_ACTION_PANEL: return "DOTA_HUD_VISIBILITY_ACTION_PANEL";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_ACTION_MINIMAP: return "DOTA_HUD_VISIBILITY_ACTION_MINIMAP";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_INVENTORY_PANEL: return "DOTA_HUD_VISIBILITY_INVENTORY_PANEL";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_INVENTORY_SHOP: return "DOTA_HUD_VISIBILITY_INVENTORY_SHOP";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_INVENTORY_ITEMS: return "DOTA_HUD_VISIBILITY_INVENTORY_ITEMS";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_INVENTORY_QUICKBUY: return "DOTA_HUD_VISIBILITY_INVENTORY_QUICKBUY";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_INVENTORY_COURIER: return "DOTA_HUD_VISIBILITY_INVENTORY_COURIER";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_INVENTORY_PROTECT: return "DOTA_HUD_VISIBILITY_INVENTORY_PROTECT";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_INVENTORY_GOLD: return "DOTA_HUD_VISIBILITY_INVENTORY_GOLD";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_SHOP_SUGGESTEDITEMS: return "DOTA_HUD_VISIBILITY_SHOP_SUGGESTEDITEMS";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_SHOP_COMMONITEMS: return "DOTA_HUD_VISIBILITY_SHOP_COMMONITEMS";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_HERO_SELECTION_TEAMS: return "DOTA_HUD_VISIBILITY_HERO_SELECTION_TEAMS";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_HERO_SELECTION_GAME_NAME: return "DOTA_HUD_VISIBILITY_HERO_SELECTION_GAME_NAME";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_HERO_SELECTION_CLOCK: return "DOTA_HUD_VISIBILITY_HERO_SELECTION_CLOCK";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_HERO_SELECTION_HEADER: return "DOTA_HUD_VISIBILITY_HERO_SELECTION_HEADER";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_TOP_MENU_BUTTONS: return "DOTA_HUD_VISIBILITY_TOP_MENU_BUTTONS";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_TOP_BAR_BACKGROUND: return "DOTA_HUD_VISIBILITY_TOP_BAR_BACKGROUND";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_TOP_BAR_RADIANT_TEAM: return "DOTA_HUD_VISIBILITY_TOP_BAR_RADIANT_TEAM";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_TOP_BAR_DIRE_TEAM: return "DOTA_HUD_VISIBILITY_TOP_BAR_DIRE_TEAM";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_TOP_BAR_SCORE: return "DOTA_HUD_VISIBILITY_TOP_BAR_SCORE";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_ENDGAME: return "DOTA_HUD_VISIBILITY_ENDGAME";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_ENDGAME_CHAT: return "DOTA_HUD_VISIBILITY_ENDGAME_CHAT";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_QUICK_STATS: return "DOTA_HUD_VISIBILITY_QUICK_STATS";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_PREGAME_STRATEGYUI: return "DOTA_HUD_VISIBILITY_PREGAME_STRATEGYUI";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_KILLCAM: return "DOTA_HUD_VISIBILITY_KILLCAM";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_FIGHT_RECAP: return "DOTA_HUD_VISIBILITY_FIGHT_RECAP";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_TOP_BAR: return "DOTA_HUD_VISIBILITY_TOP_BAR";
    case DOTAHUDVisibility_t::DOTA_HUD_CUSTOMUI_BEHIND_HUD_ELEMENTS: return "DOTA_HUD_CUSTOMUI_BEHIND_HUD_ELEMENTS";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_AGHANIMS_STATUS: return "DOTA_HUD_VISIBILITY_AGHANIMS_STATUS";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_PREGAME_HERO_SELECTION: return "DOTA_HUD_VISIBILITY_PREGAME_HERO_SELECTION";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_INVENTORY_NEUTRAL_CRAFT: return "DOTA_HUD_VISIBILITY_INVENTORY_NEUTRAL_CRAFT";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_INVENTORY_NEUTRAL_SLOT: return "DOTA_HUD_VISIBILITY_INVENTORY_NEUTRAL_SLOT";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_INVENTORY_TPSCROLL: return "DOTA_HUD_VISIBILITY_INVENTORY_TPSCROLL";
    case DOTAHUDVisibility_t::DOTA_HUD_VISIBILITY_COUNT: return "DOTA_HUD_VISIBILITY_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAInventoryFlags_t v) noexcept {
    switch (v) {
    case DOTAInventoryFlags_t::DOTA_INVENTORY_ALLOW_NONE: return "DOTA_INVENTORY_ALLOW_NONE";
    case DOTAInventoryFlags_t::DOTA_INVENTORY_ALLOW_MAIN: return "DOTA_INVENTORY_ALLOW_MAIN";
    case DOTAInventoryFlags_t::DOTA_INVENTORY_ALLOW_STASH: return "DOTA_INVENTORY_ALLOW_STASH";
    case DOTAInventoryFlags_t::DOTA_INVENTORY_ALLOW_DROP_ON_GROUND: return "DOTA_INVENTORY_ALLOW_DROP_ON_GROUND";
    case DOTAInventoryFlags_t::DOTA_INVENTORY_ALLOW_DROP_AT_FOUNTAIN: return "DOTA_INVENTORY_ALLOW_DROP_AT_FOUNTAIN";
    case DOTAInventoryFlags_t::DOTA_INVENTORY_LIMIT_DROP_ON_GROUND: return "DOTA_INVENTORY_LIMIT_DROP_ON_GROUND";
    case DOTAInventoryFlags_t::DOTA_INVENTORY_ALL_ACCESS: return "DOTA_INVENTORY_ALL_ACCESS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAJoinLobbyResult v) noexcept {
    switch (v) {
    case DOTAJoinLobbyResult::DOTA_JOIN_RESULT_SUCCESS: return "DOTA_JOIN_RESULT_SUCCESS";
    case DOTAJoinLobbyResult::DOTA_JOIN_RESULT_ALREADY_IN_GAME: return "DOTA_JOIN_RESULT_ALREADY_IN_GAME";
    case DOTAJoinLobbyResult::DOTA_JOIN_RESULT_INVALID_LOBBY: return "DOTA_JOIN_RESULT_INVALID_LOBBY";
    case DOTAJoinLobbyResult::DOTA_JOIN_RESULT_INCORRECT_PASSWORD: return "DOTA_JOIN_RESULT_INCORRECT_PASSWORD";
    case DOTAJoinLobbyResult::DOTA_JOIN_RESULT_ACCESS_DENIED: return "DOTA_JOIN_RESULT_ACCESS_DENIED";
    case DOTAJoinLobbyResult::DOTA_JOIN_RESULT_GENERIC_ERROR: return "DOTA_JOIN_RESULT_GENERIC_ERROR";
    case DOTAJoinLobbyResult::DOTA_JOIN_RESULT_INCORRECT_VERSION: return "DOTA_JOIN_RESULT_INCORRECT_VERSION";
    case DOTAJoinLobbyResult::DOTA_JOIN_RESULT_IN_TEAM_PARTY: return "DOTA_JOIN_RESULT_IN_TEAM_PARTY";
    case DOTAJoinLobbyResult::DOTA_JOIN_RESULT_NO_LOBBY_FOUND: return "DOTA_JOIN_RESULT_NO_LOBBY_FOUND";
    case DOTAJoinLobbyResult::DOTA_JOIN_RESULT_LOBBY_FULL: return "DOTA_JOIN_RESULT_LOBBY_FULL";
    case DOTAJoinLobbyResult::DOTA_JOIN_RESULT_CUSTOM_GAME_INCORRECT_VERSION: return "DOTA_JOIN_RESULT_CUSTOM_GAME_INCORRECT_VERSION";
    case DOTAJoinLobbyResult::DOTA_JOIN_RESULT_TIMEOUT: return "DOTA_JOIN_RESULT_TIMEOUT";
    case DOTAJoinLobbyResult::DOTA_JOIN_RESULT_CUSTOM_GAME_COOLDOWN: return "DOTA_JOIN_RESULT_CUSTOM_GAME_COOLDOWN";
    case DOTAJoinLobbyResult::DOTA_JOIN_RESULT_BUSY: return "DOTA_JOIN_RESULT_BUSY";
    case DOTAJoinLobbyResult::DOTA_JOIN_RESULT_NO_PLAYTIME: return "DOTA_JOIN_RESULT_NO_PLAYTIME";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTALeaverStatus_t v) noexcept {
    switch (v) {
    case DOTALeaverStatus_t::DOTA_LEAVER_NONE: return "DOTA_LEAVER_NONE";
    case DOTALeaverStatus_t::DOTA_LEAVER_DISCONNECTED: return "DOTA_LEAVER_DISCONNECTED";
    case DOTALeaverStatus_t::DOTA_LEAVER_DISCONNECTED_TOO_LONG: return "DOTA_LEAVER_DISCONNECTED_TOO_LONG";
    case DOTALeaverStatus_t::DOTA_LEAVER_ABANDONED: return "DOTA_LEAVER_ABANDONED";
    case DOTALeaverStatus_t::DOTA_LEAVER_AFK: return "DOTA_LEAVER_AFK";
    case DOTALeaverStatus_t::DOTA_LEAVER_NEVER_CONNECTED: return "DOTA_LEAVER_NEVER_CONNECTED";
    case DOTALeaverStatus_t::DOTA_LEAVER_NEVER_CONNECTED_TOO_LONG: return "DOTA_LEAVER_NEVER_CONNECTED_TOO_LONG";
    case DOTALeaverStatus_t::DOTA_LEAVER_FAILED_TO_READY_UP: return "DOTA_LEAVER_FAILED_TO_READY_UP";
    case DOTALeaverStatus_t::DOTA_LEAVER_DECLINED: return "DOTA_LEAVER_DECLINED";
    case DOTALeaverStatus_t::DOTA_LEAVER_DECLINED_REQUEUE: return "DOTA_LEAVER_DECLINED_REQUEUE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTALimits_t v) noexcept {
    switch (v) {
    case DOTALimits_t::DOTA_MAX_PLAYERS: return "DOTA_MAX_PLAYERS";
    case DOTALimits_t::DOTA_MAX_TEAM: return "DOTA_MAX_TEAM";
    case DOTALimits_t::DOTA_MAX_PLAYER_TEAMS: return "DOTA_MAX_PLAYER_TEAMS";
    case DOTALimits_t::DOTA_MAX_SPECTATOR_TEAM_SIZE: return "DOTA_MAX_SPECTATOR_TEAM_SIZE";
    case DOTALimits_t::DOTA_MAX_SPECTATOR_LOBBY_SIZE: return "DOTA_MAX_SPECTATOR_LOBBY_SIZE";
    case DOTALimits_t::DOTA_DEFAULT_MAX_TEAM: return "DOTA_DEFAULT_MAX_TEAM";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTALobbyReadyState v) noexcept {
    switch (v) {
    case DOTALobbyReadyState::DOTALobbyReadyState_UNDECLARED: return "DOTALobbyReadyState_UNDECLARED";
    case DOTALobbyReadyState::DOTALobbyReadyState_ACCEPTED: return "DOTALobbyReadyState_ACCEPTED";
    case DOTALobbyReadyState::DOTALobbyReadyState_DECLINED: return "DOTALobbyReadyState_DECLINED";
    case DOTALobbyReadyState::DOTALobbyReadyState_DECLINED_REQUEUE: return "DOTALobbyReadyState_DECLINED_REQUEUE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTALobbyVisibility v) noexcept {
    switch (v) {
    case DOTALobbyVisibility::DOTALobbyVisibility_Public: return "DOTALobbyVisibility_Public";
    case DOTALobbyVisibility::DOTALobbyVisibility_Friends: return "DOTALobbyVisibility_Friends";
    case DOTALobbyVisibility::DOTALobbyVisibility_Unlisted: return "DOTALobbyVisibility_Unlisted";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTALowPriorityBanType v) noexcept {
    switch (v) {
    case DOTALowPriorityBanType::DOTA_LOW_PRIORITY_BAN_ABANDON: return "DOTA_LOW_PRIORITY_BAN_ABANDON";
    case DOTALowPriorityBanType::DOTA_LOW_PRIORITY_BAN_REPORTS: return "DOTA_LOW_PRIORITY_BAN_REPORTS";
    case DOTALowPriorityBanType::DOTA_LOW_PRIORITY_BAN_SECONDARY_ABANDON: return "DOTA_LOW_PRIORITY_BAN_SECONDARY_ABANDON";
    case DOTALowPriorityBanType::DOTA_LOW_PRIORITY_BAN_PRE_GAME_ROLE: return "DOTA_LOW_PRIORITY_BAN_PRE_GAME_ROLE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAMatchVote v) noexcept {
    switch (v) {
    case DOTAMatchVote::DOTAMatchVote_INVALID: return "DOTAMatchVote_INVALID";
    case DOTAMatchVote::DOTAMatchVote_POSITIVE: return "DOTAMatchVote_POSITIVE";
    case DOTAMatchVote::DOTAMatchVote_NEGATIVE: return "DOTAMatchVote_NEGATIVE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAMinimapEvent_t v) noexcept {
    switch (v) {
    case DOTAMinimapEvent_t::DOTA_MINIMAP_EVENT_ANCIENT_UNDER_ATTACK: return "DOTA_MINIMAP_EVENT_ANCIENT_UNDER_ATTACK";
    case DOTAMinimapEvent_t::DOTA_MINIMAP_EVENT_BASE_UNDER_ATTACK: return "DOTA_MINIMAP_EVENT_BASE_UNDER_ATTACK";
    case DOTAMinimapEvent_t::DOTA_MINIMAP_EVENT_BASE_GLYPHED: return "DOTA_MINIMAP_EVENT_BASE_GLYPHED";
    case DOTAMinimapEvent_t::DOTA_MINIMAP_EVENT_TEAMMATE_UNDER_ATTACK: return "DOTA_MINIMAP_EVENT_TEAMMATE_UNDER_ATTACK";
    case DOTAMinimapEvent_t::DOTA_MINIMAP_EVENT_TEAMMATE_TELEPORTING: return "DOTA_MINIMAP_EVENT_TEAMMATE_TELEPORTING";
    case DOTAMinimapEvent_t::DOTA_MINIMAP_EVENT_TEAMMATE_DIED: return "DOTA_MINIMAP_EVENT_TEAMMATE_DIED";
    case DOTAMinimapEvent_t::DOTA_MINIMAP_EVENT_TUTORIAL_TASK_ACTIVE: return "DOTA_MINIMAP_EVENT_TUTORIAL_TASK_ACTIVE";
    case DOTAMinimapEvent_t::DOTA_MINIMAP_EVENT_TUTORIAL_TASK_FINISHED: return "DOTA_MINIMAP_EVENT_TUTORIAL_TASK_FINISHED";
    case DOTAMinimapEvent_t::DOTA_MINIMAP_EVENT_HINT_LOCATION: return "DOTA_MINIMAP_EVENT_HINT_LOCATION";
    case DOTAMinimapEvent_t::DOTA_MINIMAP_EVENT_ENEMY_TELEPORTING: return "DOTA_MINIMAP_EVENT_ENEMY_TELEPORTING";
    case DOTAMinimapEvent_t::DOTA_MINIMAP_EVENT_CANCEL_TELEPORTING: return "DOTA_MINIMAP_EVENT_CANCEL_TELEPORTING";
    case DOTAMinimapEvent_t::DOTA_MINIMAP_EVENT_RADAR: return "DOTA_MINIMAP_EVENT_RADAR";
    case DOTAMinimapEvent_t::DOTA_MINIMAP_EVENT_RADAR_TARGET: return "DOTA_MINIMAP_EVENT_RADAR_TARGET";
    case DOTAMinimapEvent_t::DOTA_MINIMAP_EVENT_MOVE_TO_TARGET: return "DOTA_MINIMAP_EVENT_MOVE_TO_TARGET";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAModifierAttribute_t v) noexcept {
    switch (v) {
    case DOTAModifierAttribute_t::MODIFIER_ATTRIBUTE_NONE: return "MODIFIER_ATTRIBUTE_NONE";
    case DOTAModifierAttribute_t::MODIFIER_ATTRIBUTE_PERMANENT: return "MODIFIER_ATTRIBUTE_PERMANENT";
    case DOTAModifierAttribute_t::MODIFIER_ATTRIBUTE_MULTIPLE: return "MODIFIER_ATTRIBUTE_MULTIPLE";
    case DOTAModifierAttribute_t::MODIFIER_ATTRIBUTE_IGNORE_INVULNERABLE: return "MODIFIER_ATTRIBUTE_IGNORE_INVULNERABLE";
    case DOTAModifierAttribute_t::MODIFIER_ATTRIBUTE_AURA_PRIORITY: return "MODIFIER_ATTRIBUTE_AURA_PRIORITY";
    case DOTAModifierAttribute_t::MODIFIER_ATTRIBUTE_IGNORE_DODGE: return "MODIFIER_ATTRIBUTE_IGNORE_DODGE";
    case DOTAModifierAttribute_t::MODIFIER_ATTRIBUTE_DUPLICATED: return "MODIFIER_ATTRIBUTE_DUPLICATED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAMusicStatus_t v) noexcept {
    switch (v) {
    case DOTAMusicStatus_t::DOTA_MUSIC_STATUS_NONE: return "DOTA_MUSIC_STATUS_NONE";
    case DOTAMusicStatus_t::DOTA_MUSIC_STATUS_EXPLORATION: return "DOTA_MUSIC_STATUS_EXPLORATION";
    case DOTAMusicStatus_t::DOTA_MUSIC_STATUS_BATTLE: return "DOTA_MUSIC_STATUS_BATTLE";
    case DOTAMusicStatus_t::DOTA_MUSIC_STATUS_PRE_GAME_EXPLORATION: return "DOTA_MUSIC_STATUS_PRE_GAME_EXPLORATION";
    case DOTAMusicStatus_t::DOTA_MUSIC_STATUS_DEAD: return "DOTA_MUSIC_STATUS_DEAD";
    case DOTAMusicStatus_t::DOTA_MUSIC_STATUS_LAST: return "DOTA_MUSIC_STATUS_LAST";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAPortraitEnvironmentType_t v) noexcept {
    switch (v) {
    case DOTAPortraitEnvironmentType_t::DOTA_PORTRAIT_ENVIRONMENT_INVALID: return "DOTA_PORTRAIT_ENVIRONMENT_INVALID";
    case DOTAPortraitEnvironmentType_t::DOTA_PORTRAIT_ENVIRONMENT_DEFAULT: return "DOTA_PORTRAIT_ENVIRONMENT_DEFAULT";
    case DOTAPortraitEnvironmentType_t::DOTA_PORTRAIT_ENVIRONMENT_FULL_BODY: return "DOTA_PORTRAIT_ENVIRONMENT_FULL_BODY";
    case DOTAPortraitEnvironmentType_t::DOTA_PORTRAIT_ENVIRONMENT_CARD: return "DOTA_PORTRAIT_ENVIRONMENT_CARD";
    case DOTAPortraitEnvironmentType_t::DOTA_PORTRAIT_ENVIRONMENT_WEBPAGE: return "DOTA_PORTRAIT_ENVIRONMENT_WEBPAGE";
    case DOTAPortraitEnvironmentType_t::DOTA_PORTRAIT_ENVIRONMENT_FULL_BODY_RIGHT_SIDE: return "DOTA_PORTRAIT_ENVIRONMENT_FULL_BODY_RIGHT_SIDE";
    case DOTAPortraitEnvironmentType_t::DOTA_PORTRAIT_ENVIRONMENT_FULL_BODY_LOADOUT: return "DOTA_PORTRAIT_ENVIRONMENT_FULL_BODY_LOADOUT";
    case DOTAPortraitEnvironmentType_t::DOTA_PORTRAIT_ENVIRONMENT_ICON: return "DOTA_PORTRAIT_ENVIRONMENT_ICON";
    case DOTAPortraitEnvironmentType_t::DOTA_PORTRAIT_ENVIRONMENT_SHOWCASE: return "DOTA_PORTRAIT_ENVIRONMENT_SHOWCASE";
    case DOTAPortraitEnvironmentType_t::DOTA_PORTRAIT_ENVIRONMENT_FIGHTING: return "DOTA_PORTRAIT_ENVIRONMENT_FIGHTING";
    case DOTAPortraitEnvironmentType_t::DOTA_PORTRAIT_ENVIRONMENT_TYPE_COUNT: return "DOTA_PORTRAIT_ENVIRONMENT_TYPE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAPostGameColumn_t v) noexcept {
    switch (v) {
    case DOTAPostGameColumn_t::DOTA_POST_GAME_COLUMN_LEVEL: return "DOTA_POST_GAME_COLUMN_LEVEL";
    case DOTAPostGameColumn_t::DOTA_POST_GAME_COLUMN_ITEMS: return "DOTA_POST_GAME_COLUMN_ITEMS";
    case DOTAPostGameColumn_t::DOTA_POST_GAME_COLUMN_KILLS: return "DOTA_POST_GAME_COLUMN_KILLS";
    case DOTAPostGameColumn_t::DOTA_POST_GAME_COLUMN_DEATHS: return "DOTA_POST_GAME_COLUMN_DEATHS";
    case DOTAPostGameColumn_t::DOTA_POST_GAME_COLUMN_ASSISTS: return "DOTA_POST_GAME_COLUMN_ASSISTS";
    case DOTAPostGameColumn_t::DOTA_POST_GAME_COLUMN_NET_WORTH: return "DOTA_POST_GAME_COLUMN_NET_WORTH";
    case DOTAPostGameColumn_t::DOTA_POST_GAME_COLUMN_LAST_HITS: return "DOTA_POST_GAME_COLUMN_LAST_HITS";
    case DOTAPostGameColumn_t::DOTA_POST_GAME_COLUMN_DENIES: return "DOTA_POST_GAME_COLUMN_DENIES";
    case DOTAPostGameColumn_t::DOTA_POST_GAME_COLUMN_DAMAGE: return "DOTA_POST_GAME_COLUMN_DAMAGE";
    case DOTAPostGameColumn_t::DOTA_POST_GAME_COLUMN_HEALING: return "DOTA_POST_GAME_COLUMN_HEALING";
    case DOTAPostGameColumn_t::DOTA_POST_GAME_COLUMN_MAX: return "DOTA_POST_GAME_COLUMN_MAX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAPostGameLayout_t v) noexcept {
    switch (v) {
    case DOTAPostGameLayout_t::DOTA_POST_GAME_LAYOUT_DOUBLE_COLUMN: return "DOTA_POST_GAME_LAYOUT_DOUBLE_COLUMN";
    case DOTAPostGameLayout_t::DOTA_POST_GAME_LAYOUT_SINGLE_COLUMN: return "DOTA_POST_GAME_LAYOUT_SINGLE_COLUMN";
    case DOTAPostGameLayout_t::DOTA_POST_GAME_LAYOUT_MAX: return "DOTA_POST_GAME_LAYOUT_MAX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAProjectileAttachment_t v) noexcept {
    switch (v) {
    case DOTAProjectileAttachment_t::DOTA_PROJECTILE_ATTACHMENT_NONE: return "DOTA_PROJECTILE_ATTACHMENT_NONE";
    case DOTAProjectileAttachment_t::DOTA_PROJECTILE_ATTACHMENT_ATTACK_1: return "DOTA_PROJECTILE_ATTACHMENT_ATTACK_1";
    case DOTAProjectileAttachment_t::DOTA_PROJECTILE_ATTACHMENT_ATTACK_2: return "DOTA_PROJECTILE_ATTACHMENT_ATTACK_2";
    case DOTAProjectileAttachment_t::DOTA_PROJECTILE_ATTACHMENT_HITLOCATION: return "DOTA_PROJECTILE_ATTACHMENT_HITLOCATION";
    case DOTAProjectileAttachment_t::DOTA_PROJECTILE_ATTACHMENT_ATTACK_3: return "DOTA_PROJECTILE_ATTACHMENT_ATTACK_3";
    case DOTAProjectileAttachment_t::DOTA_PROJECTILE_ATTACHMENT_ATTACK_4: return "DOTA_PROJECTILE_ATTACHMENT_ATTACK_4";
    case DOTAProjectileAttachment_t::DOTA_PROJECTILE_ATTACHMENT_LAST: return "DOTA_PROJECTILE_ATTACHMENT_LAST";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAScriptInventorySlot_t v) noexcept {
    switch (v) {
    case DOTAScriptInventorySlot_t::DOTA_ITEM_SLOT_1: return "DOTA_ITEM_SLOT_1";
    case DOTAScriptInventorySlot_t::DOTA_ITEM_SLOT_2: return "DOTA_ITEM_SLOT_2";
    case DOTAScriptInventorySlot_t::DOTA_ITEM_SLOT_3: return "DOTA_ITEM_SLOT_3";
    case DOTAScriptInventorySlot_t::DOTA_ITEM_SLOT_4: return "DOTA_ITEM_SLOT_4";
    case DOTAScriptInventorySlot_t::DOTA_ITEM_SLOT_5: return "DOTA_ITEM_SLOT_5";
    case DOTAScriptInventorySlot_t::DOTA_ITEM_SLOT_6: return "DOTA_ITEM_SLOT_6";
    case DOTAScriptInventorySlot_t::DOTA_ITEM_SLOT_7: return "DOTA_ITEM_SLOT_7";
    case DOTAScriptInventorySlot_t::DOTA_ITEM_SLOT_8: return "DOTA_ITEM_SLOT_8";
    case DOTAScriptInventorySlot_t::DOTA_ITEM_SLOT_9: return "DOTA_ITEM_SLOT_9";
    case DOTAScriptInventorySlot_t::DOTA_STASH_SLOT_1: return "DOTA_STASH_SLOT_1";
    case DOTAScriptInventorySlot_t::DOTA_STASH_SLOT_2: return "DOTA_STASH_SLOT_2";
    case DOTAScriptInventorySlot_t::DOTA_STASH_SLOT_3: return "DOTA_STASH_SLOT_3";
    case DOTAScriptInventorySlot_t::DOTA_STASH_SLOT_4: return "DOTA_STASH_SLOT_4";
    case DOTAScriptInventorySlot_t::DOTA_STASH_SLOT_5: return "DOTA_STASH_SLOT_5";
    case DOTAScriptInventorySlot_t::DOTA_STASH_SLOT_6: return "DOTA_STASH_SLOT_6";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTASelectionPriorityChoice v) noexcept {
    switch (v) {
    case DOTASelectionPriorityChoice::k_DOTASelectionPriorityChoice_Invalid: return "k_DOTASelectionPriorityChoice_Invalid";
    case DOTASelectionPriorityChoice::k_DOTASelectionPriorityChoice_FirstPick: return "k_DOTASelectionPriorityChoice_FirstPick";
    case DOTASelectionPriorityChoice::k_DOTASelectionPriorityChoice_SecondPick: return "k_DOTASelectionPriorityChoice_SecondPick";
    case DOTASelectionPriorityChoice::k_DOTASelectionPriorityChoice_Radiant: return "k_DOTASelectionPriorityChoice_Radiant";
    case DOTASelectionPriorityChoice::k_DOTASelectionPriorityChoice_Dire: return "k_DOTASelectionPriorityChoice_Dire";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTASelectionPriorityRules v) noexcept {
    switch (v) {
    case DOTASelectionPriorityRules::k_DOTASelectionPriorityRules_Manual: return "k_DOTASelectionPriorityRules_Manual";
    case DOTASelectionPriorityRules::k_DOTASelectionPriorityRules_Automatic: return "k_DOTASelectionPriorityRules_Automatic";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTASlotType_t v) noexcept {
    switch (v) {
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_INVALID: return "DOTA_LOADOUT_TYPE_INVALID";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_WEAPON: return "DOTA_LOADOUT_TYPE_WEAPON";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_OFFHAND_WEAPON: return "DOTA_LOADOUT_TYPE_OFFHAND_WEAPON";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_WEAPON2: return "DOTA_LOADOUT_TYPE_WEAPON2";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_OFFHAND_WEAPON2: return "DOTA_LOADOUT_TYPE_OFFHAND_WEAPON2";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_HEAD: return "DOTA_LOADOUT_TYPE_HEAD";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_SHOULDER: return "DOTA_LOADOUT_TYPE_SHOULDER";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ARMS: return "DOTA_LOADOUT_TYPE_ARMS";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ARMOR: return "DOTA_LOADOUT_TYPE_ARMOR";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_BELT: return "DOTA_LOADOUT_TYPE_BELT";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_NECK: return "DOTA_LOADOUT_TYPE_NECK";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_BACK: return "DOTA_LOADOUT_TYPE_BACK";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_GLOVES: return "DOTA_LOADOUT_TYPE_GLOVES";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_LEGS: return "DOTA_LOADOUT_TYPE_LEGS";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_TAIL: return "DOTA_LOADOUT_TYPE_TAIL";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_MISC: return "DOTA_LOADOUT_TYPE_MISC";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_COSTUME: return "DOTA_LOADOUT_TYPE_COSTUME";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_HERO_BASE: return "DOTA_LOADOUT_TYPE_HERO_BASE";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_BODY_HEAD: return "DOTA_LOADOUT_TYPE_BODY_HEAD";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_MOUNT: return "DOTA_LOADOUT_TYPE_MOUNT";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_SUMMON: return "DOTA_LOADOUT_TYPE_SUMMON";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_SHAPESHIFT: return "DOTA_LOADOUT_TYPE_SHAPESHIFT";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_TAUNT: return "DOTA_LOADOUT_TYPE_TAUNT";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_HERO_EFFIGY: return "DOTA_LOADOUT_TYPE_HERO_EFFIGY";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_AMBIENT_EFFECTS: return "DOTA_LOADOUT_TYPE_AMBIENT_EFFECTS";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_ATTACK: return "DOTA_LOADOUT_TYPE_ABILITY_ATTACK";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY1: return "DOTA_LOADOUT_TYPE_ABILITY1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY2: return "DOTA_LOADOUT_TYPE_ABILITY2";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY3: return "DOTA_LOADOUT_TYPE_ABILITY3";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY4: return "DOTA_LOADOUT_TYPE_ABILITY4";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_ULTIMATE: return "DOTA_LOADOUT_TYPE_ABILITY_ULTIMATE";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_1: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_2: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_2";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_3: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_3";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_4: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_4";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_5: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_5";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_6: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_6";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_7: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_7";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_8: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_8";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_9: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_9";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_VOICE: return "DOTA_LOADOUT_TYPE_VOICE";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_WEAPON_PERSONA_1: return "DOTA_LOADOUT_TYPE_WEAPON_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_OFFHAND_WEAPON_PERSONA_1: return "DOTA_LOADOUT_TYPE_OFFHAND_WEAPON_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_WEAPON2_PERSONA_1: return "DOTA_LOADOUT_TYPE_WEAPON2_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_OFFHAND_WEAPON2_PERSONA_1: return "DOTA_LOADOUT_TYPE_OFFHAND_WEAPON2_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_HEAD_PERSONA_1: return "DOTA_LOADOUT_TYPE_HEAD_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_SHOULDER_PERSONA_1: return "DOTA_LOADOUT_TYPE_SHOULDER_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ARMS_PERSONA_1: return "DOTA_LOADOUT_TYPE_ARMS_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ARMOR_PERSONA_1: return "DOTA_LOADOUT_TYPE_ARMOR_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_BELT_PERSONA_1: return "DOTA_LOADOUT_TYPE_BELT_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_NECK_PERSONA_1: return "DOTA_LOADOUT_TYPE_NECK_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_BACK_PERSONA_1: return "DOTA_LOADOUT_TYPE_BACK_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_LEGS_PERSONA_1: return "DOTA_LOADOUT_TYPE_LEGS_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_GLOVES_PERSONA_1: return "DOTA_LOADOUT_TYPE_GLOVES_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_TAIL_PERSONA_1: return "DOTA_LOADOUT_TYPE_TAIL_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_MISC_PERSONA_1: return "DOTA_LOADOUT_TYPE_MISC_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_BODY_HEAD_PERSONA_1: return "DOTA_LOADOUT_TYPE_BODY_HEAD_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_MOUNT_PERSONA_1: return "DOTA_LOADOUT_TYPE_MOUNT_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_SUMMON_PERSONA_1: return "DOTA_LOADOUT_TYPE_SUMMON_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_SHAPESHIFT_PERSONA_1: return "DOTA_LOADOUT_TYPE_SHAPESHIFT_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_TAUNT_PERSONA_1: return "DOTA_LOADOUT_TYPE_TAUNT_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_HERO_EFFIGY_PERSONA_1: return "DOTA_LOADOUT_TYPE_HERO_EFFIGY_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_AMBIENT_EFFECTS_PERSONA_1: return "DOTA_LOADOUT_TYPE_AMBIENT_EFFECTS_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_ATTACK_PERSONA_1: return "DOTA_LOADOUT_TYPE_ABILITY_ATTACK_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY1_PERSONA_1: return "DOTA_LOADOUT_TYPE_ABILITY1_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY2_PERSONA_1: return "DOTA_LOADOUT_TYPE_ABILITY2_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY3_PERSONA_1: return "DOTA_LOADOUT_TYPE_ABILITY3_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY4_PERSONA_1: return "DOTA_LOADOUT_TYPE_ABILITY4_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_ULTIMATE_PERSONA_1: return "DOTA_LOADOUT_TYPE_ABILITY_ULTIMATE_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_1_PERSONA_1: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_1_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_2_PERSONA_1: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_2_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_3_PERSONA_1: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_3_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_4_PERSONA_1: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_4_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_5_PERSONA_1: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_5_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_6_PERSONA_1: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_6_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_7_PERSONA_1: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_7_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_8_PERSONA_1: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_8_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_9_PERSONA_1: return "DOTA_LOADOUT_TYPE_ABILITY_EFFECTS_9_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_VOICE_PERSONA_1: return "DOTA_LOADOUT_TYPE_VOICE_PERSONA_1";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_PERSONA_SELECTOR: return "DOTA_LOADOUT_TYPE_PERSONA_SELECTOR";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_COURIER: return "DOTA_LOADOUT_TYPE_COURIER";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ANNOUNCER: return "DOTA_LOADOUT_TYPE_ANNOUNCER";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_MEGA_KILLS: return "DOTA_LOADOUT_TYPE_MEGA_KILLS";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_MUSIC: return "DOTA_LOADOUT_TYPE_MUSIC";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_WARD: return "DOTA_LOADOUT_TYPE_WARD";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_HUD_SKIN: return "DOTA_LOADOUT_TYPE_HUD_SKIN";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_LOADING_SCREEN: return "DOTA_LOADOUT_TYPE_LOADING_SCREEN";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_WEATHER: return "DOTA_LOADOUT_TYPE_WEATHER";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_HEROIC_STATUE: return "DOTA_LOADOUT_TYPE_HEROIC_STATUE";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_MULTIKILL_BANNER: return "DOTA_LOADOUT_TYPE_MULTIKILL_BANNER";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_CURSOR_PACK: return "DOTA_LOADOUT_TYPE_CURSOR_PACK";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_TELEPORT_EFFECT: return "DOTA_LOADOUT_TYPE_TELEPORT_EFFECT";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_BLINK_EFFECT: return "DOTA_LOADOUT_TYPE_BLINK_EFFECT";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_EMBLEM: return "DOTA_LOADOUT_TYPE_EMBLEM";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_TERRAIN: return "DOTA_LOADOUT_TYPE_TERRAIN";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_RADIANT_CREEPS: return "DOTA_LOADOUT_TYPE_RADIANT_CREEPS";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_DIRE_CREEPS: return "DOTA_LOADOUT_TYPE_DIRE_CREEPS";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_RADIANT_TOWER: return "DOTA_LOADOUT_TYPE_RADIANT_TOWER";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_DIRE_TOWER: return "DOTA_LOADOUT_TYPE_DIRE_TOWER";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_VERSUS_SCREEN: return "DOTA_LOADOUT_TYPE_VERSUS_SCREEN";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_STREAK_EFFECT: return "DOTA_LOADOUT_TYPE_STREAK_EFFECT";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_KILL_EFFECT: return "DOTA_LOADOUT_TYPE_KILL_EFFECT";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_DEATH_EFFECT: return "DOTA_LOADOUT_TYPE_DEATH_EFFECT";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_HEAD_EFFECT: return "DOTA_LOADOUT_TYPE_HEAD_EFFECT";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_MAP_EFFECT: return "DOTA_LOADOUT_TYPE_MAP_EFFECT";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_COURIER_EFFECT: return "DOTA_LOADOUT_TYPE_COURIER_EFFECT";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_RADIANT_SIEGE_CREEPS: return "DOTA_LOADOUT_TYPE_RADIANT_SIEGE_CREEPS";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_DIRE_SIEGE_CREEPS: return "DOTA_LOADOUT_TYPE_DIRE_SIEGE_CREEPS";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ROSHAN: return "DOTA_LOADOUT_TYPE_ROSHAN";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_TORMENTOR: return "DOTA_LOADOUT_TYPE_TORMENTOR";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_ANCIENT: return "DOTA_LOADOUT_TYPE_ANCIENT";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_PET_EFFIGY: return "DOTA_LOADOUT_TYPE_PET_EFFIGY";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_NONE: return "DOTA_LOADOUT_TYPE_NONE";
    case DOTASlotType_t::DOTA_LOADOUT_TYPE_COUNT: return "DOTA_LOADOUT_TYPE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTASpeechType_t v) noexcept {
    switch (v) {
    case DOTASpeechType_t::DOTA_SPEECH_USER_INVALID: return "DOTA_SPEECH_USER_INVALID";
    case DOTASpeechType_t::DOTA_SPEECH_USER_SINGLE: return "DOTA_SPEECH_USER_SINGLE";
    case DOTASpeechType_t::DOTA_SPEECH_USER_TEAM: return "DOTA_SPEECH_USER_TEAM";
    case DOTASpeechType_t::DOTA_SPEECH_USER_TEAM_NEARBY: return "DOTA_SPEECH_USER_TEAM_NEARBY";
    case DOTASpeechType_t::DOTA_SPEECH_USER_NEARBY: return "DOTA_SPEECH_USER_NEARBY";
    case DOTASpeechType_t::DOTA_SPEECH_USER_ALL: return "DOTA_SPEECH_USER_ALL";
    case DOTASpeechType_t::DOTA_SPEECH_GOOD_TEAM: return "DOTA_SPEECH_GOOD_TEAM";
    case DOTASpeechType_t::DOTA_SPEECH_BAD_TEAM: return "DOTA_SPEECH_BAD_TEAM";
    case DOTASpeechType_t::DOTA_SPEECH_SPECTATOR: return "DOTA_SPEECH_SPECTATOR";
    case DOTASpeechType_t::DOTA_SPEECH_USER_TEAM_NOSPECTATOR: return "DOTA_SPEECH_USER_TEAM_NOSPECTATOR";
    case DOTASpeechType_t::DOTA_SPEECH_RECIPIENT_TYPE_MAX: return "DOTA_SPEECH_RECIPIENT_TYPE_MAX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTATeam_t v) noexcept {
    switch (v) {
    case DOTATeam_t::DOTA_TEAM_FIRST: return "DOTA_TEAM_FIRST";
    case DOTATeam_t::DOTA_TEAM_BADGUYS: return "DOTA_TEAM_BADGUYS";
    case DOTATeam_t::DOTA_TEAM_NEUTRALS: return "DOTA_TEAM_NEUTRALS";
    case DOTATeam_t::DOTA_TEAM_NOTEAM: return "DOTA_TEAM_NOTEAM";
    case DOTATeam_t::DOTA_TEAM_CUSTOM_1: return "DOTA_TEAM_CUSTOM_1";
    case DOTATeam_t::DOTA_TEAM_CUSTOM_2: return "DOTA_TEAM_CUSTOM_2";
    case DOTATeam_t::DOTA_TEAM_CUSTOM_3: return "DOTA_TEAM_CUSTOM_3";
    case DOTATeam_t::DOTA_TEAM_CUSTOM_4: return "DOTA_TEAM_CUSTOM_4";
    case DOTATeam_t::DOTA_TEAM_CUSTOM_5: return "DOTA_TEAM_CUSTOM_5";
    case DOTATeam_t::DOTA_TEAM_CUSTOM_6: return "DOTA_TEAM_CUSTOM_6";
    case DOTATeam_t::DOTA_TEAM_CUSTOM_7: return "DOTA_TEAM_CUSTOM_7";
    case DOTATeam_t::DOTA_TEAM_CUSTOM_8: return "DOTA_TEAM_CUSTOM_8";
    case DOTATeam_t::DOTA_TEAM_DRAFT_POOL: return "DOTA_TEAM_DRAFT_POOL";
    case DOTATeam_t::DOTA_TEAM_COUNT: return "DOTA_TEAM_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAUnitAttackCapability_t v) noexcept {
    switch (v) {
    case DOTAUnitAttackCapability_t::DOTA_UNIT_CAP_NO_ATTACK: return "DOTA_UNIT_CAP_NO_ATTACK";
    case DOTAUnitAttackCapability_t::DOTA_UNIT_CAP_MELEE_ATTACK: return "DOTA_UNIT_CAP_MELEE_ATTACK";
    case DOTAUnitAttackCapability_t::DOTA_UNIT_CAP_RANGED_ATTACK: return "DOTA_UNIT_CAP_RANGED_ATTACK";
    case DOTAUnitAttackCapability_t::DOTA_UNIT_CAP_RANGED_ATTACK_DIRECTIONAL: return "DOTA_UNIT_CAP_RANGED_ATTACK_DIRECTIONAL";
    case DOTAUnitAttackCapability_t::DOTA_UNIT_ATTACK_CAPABILITY_BIT_COUNT: return "DOTA_UNIT_ATTACK_CAPABILITY_BIT_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAUnitMoveCapability_t v) noexcept {
    switch (v) {
    case DOTAUnitMoveCapability_t::DOTA_UNIT_CAP_MOVE_NONE: return "DOTA_UNIT_CAP_MOVE_NONE";
    case DOTAUnitMoveCapability_t::DOTA_UNIT_CAP_MOVE_GROUND: return "DOTA_UNIT_CAP_MOVE_GROUND";
    case DOTAUnitMoveCapability_t::DOTA_UNIT_CAP_MOVE_FLY: return "DOTA_UNIT_CAP_MOVE_FLY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_ABILITY_BEHAVIOR v) noexcept {
    switch (v) {
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_NONE: return "DOTA_ABILITY_BEHAVIOR_NONE";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_HIDDEN: return "DOTA_ABILITY_BEHAVIOR_HIDDEN";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_PASSIVE: return "DOTA_ABILITY_BEHAVIOR_PASSIVE";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_NO_TARGET: return "DOTA_ABILITY_BEHAVIOR_NO_TARGET";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_UNIT_TARGET: return "DOTA_ABILITY_BEHAVIOR_UNIT_TARGET";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_POINT: return "DOTA_ABILITY_BEHAVIOR_POINT";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_AOE: return "DOTA_ABILITY_BEHAVIOR_AOE";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_NOT_LEARNABLE: return "DOTA_ABILITY_BEHAVIOR_NOT_LEARNABLE";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_CHANNELLED: return "DOTA_ABILITY_BEHAVIOR_CHANNELLED";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_ITEM: return "DOTA_ABILITY_BEHAVIOR_ITEM";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_TOGGLE: return "DOTA_ABILITY_BEHAVIOR_TOGGLE";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_DIRECTIONAL: return "DOTA_ABILITY_BEHAVIOR_DIRECTIONAL";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_IMMEDIATE: return "DOTA_ABILITY_BEHAVIOR_IMMEDIATE";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_AUTOCAST: return "DOTA_ABILITY_BEHAVIOR_AUTOCAST";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_OPTIONAL_UNIT_TARGET: return "DOTA_ABILITY_BEHAVIOR_OPTIONAL_UNIT_TARGET";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_OPTIONAL_POINT: return "DOTA_ABILITY_BEHAVIOR_OPTIONAL_POINT";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_OPTIONAL_NO_TARGET: return "DOTA_ABILITY_BEHAVIOR_OPTIONAL_NO_TARGET";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_AURA: return "DOTA_ABILITY_BEHAVIOR_AURA";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_ATTACK: return "DOTA_ABILITY_BEHAVIOR_ATTACK";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_DONT_RESUME_MOVEMENT: return "DOTA_ABILITY_BEHAVIOR_DONT_RESUME_MOVEMENT";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_ROOT_DISABLES: return "DOTA_ABILITY_BEHAVIOR_ROOT_DISABLES";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_UNRESTRICTED: return "DOTA_ABILITY_BEHAVIOR_UNRESTRICTED";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_IGNORE_PSEUDO_QUEUE: return "DOTA_ABILITY_BEHAVIOR_IGNORE_PSEUDO_QUEUE";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_IGNORE_CHANNEL: return "DOTA_ABILITY_BEHAVIOR_IGNORE_CHANNEL";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_DONT_CANCEL_MOVEMENT: return "DOTA_ABILITY_BEHAVIOR_DONT_CANCEL_MOVEMENT";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_DONT_ALERT_TARGET: return "DOTA_ABILITY_BEHAVIOR_DONT_ALERT_TARGET";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_DONT_RESUME_ATTACK: return "DOTA_ABILITY_BEHAVIOR_DONT_RESUME_ATTACK";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_NORMAL_WHEN_STOLEN: return "DOTA_ABILITY_BEHAVIOR_NORMAL_WHEN_STOLEN";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_IGNORE_BACKSWING: return "DOTA_ABILITY_BEHAVIOR_IGNORE_BACKSWING";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_RUNE_TARGET: return "DOTA_ABILITY_BEHAVIOR_RUNE_TARGET";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_DONT_CANCEL_CHANNEL: return "DOTA_ABILITY_BEHAVIOR_DONT_CANCEL_CHANNEL";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_VECTOR_TARGETING: return "DOTA_ABILITY_BEHAVIOR_VECTOR_TARGETING";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_LAST_RESORT_POINT: return "DOTA_ABILITY_BEHAVIOR_LAST_RESORT_POINT";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_CAN_SELF_CAST: return "DOTA_ABILITY_BEHAVIOR_CAN_SELF_CAST";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_SHOW_IN_GUIDES: return "DOTA_ABILITY_BEHAVIOR_SHOW_IN_GUIDES";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_UNLOCKED_BY_EFFECT_INDEX: return "DOTA_ABILITY_BEHAVIOR_UNLOCKED_BY_EFFECT_INDEX";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_SUPPRESS_ASSOCIATED_CONSUMABLE: return "DOTA_ABILITY_BEHAVIOR_SUPPRESS_ASSOCIATED_CONSUMABLE";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_FREE_DRAW_TARGETING: return "DOTA_ABILITY_BEHAVIOR_FREE_DRAW_TARGETING";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_IGNORE_SILENCE: return "DOTA_ABILITY_BEHAVIOR_IGNORE_SILENCE";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_OVERSHOOT: return "DOTA_ABILITY_BEHAVIOR_OVERSHOOT";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_IGNORE_MUTED: return "DOTA_ABILITY_BEHAVIOR_IGNORE_MUTED";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_ALT_CASTABLE: return "DOTA_ABILITY_BEHAVIOR_ALT_CASTABLE";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_SKIP_FOR_KEYBINDS: return "DOTA_ABILITY_BEHAVIOR_SKIP_FOR_KEYBINDS";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_INNATE_UI: return "DOTA_ABILITY_BEHAVIOR_INNATE_UI";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_UNSWAPPABLE: return "DOTA_ABILITY_BEHAVIOR_UNSWAPPABLE";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_DONT_PROC_OTHER_ABILITIES: return "DOTA_ABILITY_BEHAVIOR_DONT_PROC_OTHER_ABILITIES";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_IGNORE_INVISIBLE: return "DOTA_ABILITY_BEHAVIOR_IGNORE_INVISIBLE";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_AFFECTED_BY_MUTE: return "DOTA_ABILITY_BEHAVIOR_AFFECTED_BY_MUTE";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_IS_FAKE_ITEM: return "DOTA_ABILITY_BEHAVIOR_IS_FAKE_ITEM";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_FORCE_NO_INNATE_UI: return "DOTA_ABILITY_BEHAVIOR_FORCE_NO_INNATE_UI";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_FORCE_KEYBIND: return "DOTA_ABILITY_BEHAVIOR_FORCE_KEYBIND";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_ITEM_IMBUE: return "DOTA_ABILITY_BEHAVIOR_ITEM_IMBUE";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_HAS_DETAILS_UI: return "DOTA_ABILITY_BEHAVIOR_HAS_DETAILS_UI";
    case DOTA_ABILITY_BEHAVIOR::DOTA_ABILITY_BEHAVIOR_DIRECT_KEYBIND: return "DOTA_ABILITY_BEHAVIOR_DIRECT_KEYBIND";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_ABILITY_PING_TYPE v) noexcept {
    switch (v) {
    case DOTA_ABILITY_PING_TYPE::ABILITY_PING_READY: return "ABILITY_PING_READY";
    case DOTA_ABILITY_PING_TYPE::ABILITY_PING_MANA: return "ABILITY_PING_MANA";
    case DOTA_ABILITY_PING_TYPE::ABILITY_PING_COOLDOWN: return "ABILITY_PING_COOLDOWN";
    case DOTA_ABILITY_PING_TYPE::ABILITY_PING_ENEMY: return "ABILITY_PING_ENEMY";
    case DOTA_ABILITY_PING_TYPE::ABILITY_PING_UNLEARNED: return "ABILITY_PING_UNLEARNED";
    case DOTA_ABILITY_PING_TYPE::ABILITY_PING_INBACKPACK: return "ABILITY_PING_INBACKPACK";
    case DOTA_ABILITY_PING_TYPE::ABILITY_PING_INSTASH: return "ABILITY_PING_INSTASH";
    case DOTA_ABILITY_PING_TYPE::ABILITY_PING_ONCOURIER: return "ABILITY_PING_ONCOURIER";
    case DOTA_ABILITY_PING_TYPE::ABILITY_PING_ALLY: return "ABILITY_PING_ALLY";
    case DOTA_ABILITY_PING_TYPE::ABILITY_PING_LEARN_READY: return "ABILITY_PING_LEARN_READY";
    case DOTA_ABILITY_PING_TYPE::ABILITY_PING_WILL_LEARN: return "ABILITY_PING_WILL_LEARN";
    case DOTA_ABILITY_PING_TYPE::ABILITY_PING_FUTURE_LEARN: return "ABILITY_PING_FUTURE_LEARN";
    case DOTA_ABILITY_PING_TYPE::ABILITY_PING_NEUTRAL_OFFER: return "ABILITY_PING_NEUTRAL_OFFER";
    case DOTA_ABILITY_PING_TYPE::ABILITY_PING_NEUTRAL_REQUEST: return "ABILITY_PING_NEUTRAL_REQUEST";
    case DOTA_ABILITY_PING_TYPE::ABILITY_PING_NEUTRAL_EQUIP: return "ABILITY_PING_NEUTRAL_EQUIP";
    case DOTA_ABILITY_PING_TYPE::ABILITY_PING_INCOURIERBACKPACK: return "ABILITY_PING_INCOURIERBACKPACK";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_ABILITY_TARGET_TYPE v) noexcept {
    switch (v) {
    case DOTA_ABILITY_TARGET_TYPE::DOTA_ABILITY_TARGET_NONE: return "DOTA_ABILITY_TARGET_NONE";
    case DOTA_ABILITY_TARGET_TYPE::DOTA_ABILITY_TARGET_SELF: return "DOTA_ABILITY_TARGET_SELF";
    case DOTA_ABILITY_TARGET_TYPE::DOTA_ABILITY_TARGET_ALLY_HERO: return "DOTA_ABILITY_TARGET_ALLY_HERO";
    case DOTA_ABILITY_TARGET_TYPE::DOTA_ABILITY_TARGET_ALLY_CREEP: return "DOTA_ABILITY_TARGET_ALLY_CREEP";
    case DOTA_ABILITY_TARGET_TYPE::DOTA_ABILITY_TARGET_ENEMY_HERO: return "DOTA_ABILITY_TARGET_ENEMY_HERO";
    case DOTA_ABILITY_TARGET_TYPE::DOTA_ABILITY_TARGET_ENEMY_CREEP: return "DOTA_ABILITY_TARGET_ENEMY_CREEP";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_BOT_MODE v) noexcept {
    switch (v) {
    case DOTA_BOT_MODE::DOTA_BOT_MODE_NONE: return "DOTA_BOT_MODE_NONE";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_LANING: return "DOTA_BOT_MODE_LANING";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_ATTACK: return "DOTA_BOT_MODE_ATTACK";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_ROAM: return "DOTA_BOT_MODE_ROAM";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_RETREAT: return "DOTA_BOT_MODE_RETREAT";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_SECRET_SHOP: return "DOTA_BOT_MODE_SECRET_SHOP";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_SIDE_SHOP: return "DOTA_BOT_MODE_SIDE_SHOP";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_RUNE: return "DOTA_BOT_MODE_RUNE";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_PUSH_TOWER_TOP: return "DOTA_BOT_MODE_PUSH_TOWER_TOP";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_PUSH_TOWER_MID: return "DOTA_BOT_MODE_PUSH_TOWER_MID";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_PUSH_TOWER_BOT: return "DOTA_BOT_MODE_PUSH_TOWER_BOT";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_DEFEND_TOWER_TOP: return "DOTA_BOT_MODE_DEFEND_TOWER_TOP";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_DEFEND_TOWER_MID: return "DOTA_BOT_MODE_DEFEND_TOWER_MID";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_DEFEND_TOWER_BOT: return "DOTA_BOT_MODE_DEFEND_TOWER_BOT";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_ASSEMBLE: return "DOTA_BOT_MODE_ASSEMBLE";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_ASSEMBLE_WITH_HUMANS: return "DOTA_BOT_MODE_ASSEMBLE_WITH_HUMANS";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_TEAM_ROAM: return "DOTA_BOT_MODE_TEAM_ROAM";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_FARM: return "DOTA_BOT_MODE_FARM";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_DEFEND_ALLY: return "DOTA_BOT_MODE_DEFEND_ALLY";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_EVASIVE_MANEUVERS: return "DOTA_BOT_MODE_EVASIVE_MANEUVERS";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_ROSHAN: return "DOTA_BOT_MODE_ROSHAN";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_ITEM: return "DOTA_BOT_MODE_ITEM";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_WARD: return "DOTA_BOT_MODE_WARD";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_COMPANION: return "DOTA_BOT_MODE_COMPANION";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_TUTORIAL_BOSS: return "DOTA_BOT_MODE_TUTORIAL_BOSS";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_MINION: return "DOTA_BOT_MODE_MINION";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_OUTPOST: return "DOTA_BOT_MODE_OUTPOST";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_BOT_CHALLENGE_ENDGAME: return "DOTA_BOT_MODE_BOT_CHALLENGE_ENDGAME";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_WATCHER: return "DOTA_BOT_MODE_WATCHER";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_WISDOM_SHRINE: return "DOTA_BOT_MODE_WISDOM_SHRINE";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_LOTUS_POOL: return "DOTA_BOT_MODE_LOTUS_POOL";
    case DOTA_BOT_MODE::DOTA_BOT_MODE_DEWARD: return "DOTA_BOT_MODE_DEWARD";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_CHAT_INFORMATIONAL v) noexcept {
    switch (v) {
    case DOTA_CHAT_INFORMATIONAL::INFO_COOP_BATTLE_POINTS_RULES: return "INFO_COOP_BATTLE_POINTS_RULES";
    case DOTA_CHAT_INFORMATIONAL::INFO_FROSTIVUS_ABANDON_REMINDER: return "INFO_FROSTIVUS_ABANDON_REMINDER";
    case DOTA_CHAT_INFORMATIONAL::INFO_RANKED_REMINDER: return "INFO_RANKED_REMINDER";
    case DOTA_CHAT_INFORMATIONAL::INFO_COOP_LOW_PRIORITY_PASSIVE_REMINDER: return "INFO_COOP_LOW_PRIORITY_PASSIVE_REMINDER";
    case DOTA_CHAT_INFORMATIONAL::INFO_CUSTOM_GAME_PENALTY_REMINDER: return "INFO_CUSTOM_GAME_PENALTY_REMINDER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_CHAT_MESSAGE v) noexcept {
    switch (v) {
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_INVALID: return "CHAT_MESSAGE_INVALID";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_HERO_KILL: return "CHAT_MESSAGE_HERO_KILL";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_HERO_DENY: return "CHAT_MESSAGE_HERO_DENY";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_BARRACKS_KILL: return "CHAT_MESSAGE_BARRACKS_KILL";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_TOWER_KILL: return "CHAT_MESSAGE_TOWER_KILL";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_TOWER_DENY: return "CHAT_MESSAGE_TOWER_DENY";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_FIRSTBLOOD: return "CHAT_MESSAGE_FIRSTBLOOD";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_STREAK_KILL: return "CHAT_MESSAGE_STREAK_KILL";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_BUYBACK: return "CHAT_MESSAGE_BUYBACK";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_AEGIS: return "CHAT_MESSAGE_AEGIS";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_ROSHAN_KILL: return "CHAT_MESSAGE_ROSHAN_KILL";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_COURIER_LOST: return "CHAT_MESSAGE_COURIER_LOST";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_COURIER_RESPAWNED: return "CHAT_MESSAGE_COURIER_RESPAWNED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_GLYPH_USED: return "CHAT_MESSAGE_GLYPH_USED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_ITEM_PURCHASE: return "CHAT_MESSAGE_ITEM_PURCHASE";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_CONNECT: return "CHAT_MESSAGE_CONNECT";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_DISCONNECT: return "CHAT_MESSAGE_DISCONNECT";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_DISCONNECT_WAIT_FOR_RECONNECT: return "CHAT_MESSAGE_DISCONNECT_WAIT_FOR_RECONNECT";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_DISCONNECT_TIME_REMAINING: return "CHAT_MESSAGE_DISCONNECT_TIME_REMAINING";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_DISCONNECT_TIME_REMAINING_PLURAL: return "CHAT_MESSAGE_DISCONNECT_TIME_REMAINING_PLURAL";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_RECONNECT: return "CHAT_MESSAGE_RECONNECT";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_PLAYER_LEFT: return "CHAT_MESSAGE_PLAYER_LEFT";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_SAFE_TO_LEAVE: return "CHAT_MESSAGE_SAFE_TO_LEAVE";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_RUNE_PICKUP: return "CHAT_MESSAGE_RUNE_PICKUP";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_RUNE_BOTTLE: return "CHAT_MESSAGE_RUNE_BOTTLE";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_RUNE_DENY: return "CHAT_MESSAGE_RUNE_DENY";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_INTHEBAG: return "CHAT_MESSAGE_INTHEBAG";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_SECRETSHOP: return "CHAT_MESSAGE_SECRETSHOP";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_ITEM_AUTOPURCHASED: return "CHAT_MESSAGE_ITEM_AUTOPURCHASED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_ITEMS_COMBINED: return "CHAT_MESSAGE_ITEMS_COMBINED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_SUPER_CREEPS: return "CHAT_MESSAGE_SUPER_CREEPS";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_CANT_USE_ACTION_ITEM: return "CHAT_MESSAGE_CANT_USE_ACTION_ITEM";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_CANTPAUSE: return "CHAT_MESSAGE_CANTPAUSE";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_NOPAUSESLEFT: return "CHAT_MESSAGE_NOPAUSESLEFT";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_CANTPAUSEYET: return "CHAT_MESSAGE_CANTPAUSEYET";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_PAUSED: return "CHAT_MESSAGE_PAUSED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_UNPAUSE_COUNTDOWN: return "CHAT_MESSAGE_UNPAUSE_COUNTDOWN";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_UNPAUSED: return "CHAT_MESSAGE_UNPAUSED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_AUTO_UNPAUSED: return "CHAT_MESSAGE_AUTO_UNPAUSED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_YOUPAUSED: return "CHAT_MESSAGE_YOUPAUSED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_CANTUNPAUSETEAM: return "CHAT_MESSAGE_CANTUNPAUSETEAM";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_VOICE_TEXT_BANNED: return "CHAT_MESSAGE_VOICE_TEXT_BANNED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_SPECTATORS_WATCHING_THIS_GAME: return "CHAT_MESSAGE_SPECTATORS_WATCHING_THIS_GAME";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_REPORT_REMINDER: return "CHAT_MESSAGE_REPORT_REMINDER";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_ECON_ITEM: return "CHAT_MESSAGE_ECON_ITEM";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_TAUNT: return "CHAT_MESSAGE_TAUNT";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_RANDOM: return "CHAT_MESSAGE_RANDOM";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_RD_TURN: return "CHAT_MESSAGE_RD_TURN";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_DROP_RATE_BONUS: return "CHAT_MESSAGE_DROP_RATE_BONUS";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_NO_BATTLE_POINTS: return "CHAT_MESSAGE_NO_BATTLE_POINTS";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_DENIED_AEGIS: return "CHAT_MESSAGE_DENIED_AEGIS";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_INFORMATIONAL: return "CHAT_MESSAGE_INFORMATIONAL";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_AEGIS_STOLEN: return "CHAT_MESSAGE_AEGIS_STOLEN";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_ROSHAN_CANDY: return "CHAT_MESSAGE_ROSHAN_CANDY";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_ITEM_GIFTED: return "CHAT_MESSAGE_ITEM_GIFTED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_HERO_KILL_WITH_GREEVIL: return "CHAT_MESSAGE_HERO_KILL_WITH_GREEVIL";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_HOLDOUT_TOWER_DESTROYED: return "CHAT_MESSAGE_HOLDOUT_TOWER_DESTROYED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_HOLDOUT_WALL_DESTROYED: return "CHAT_MESSAGE_HOLDOUT_WALL_DESTROYED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_HOLDOUT_WALL_FINISHED: return "CHAT_MESSAGE_HOLDOUT_WALL_FINISHED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_PLAYER_LEFT_LIMITED_HERO: return "CHAT_MESSAGE_PLAYER_LEFT_LIMITED_HERO";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_ABANDON_LIMITED_HERO_EXPLANATION: return "CHAT_MESSAGE_ABANDON_LIMITED_HERO_EXPLANATION";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_DISCONNECT_LIMITED_HERO: return "CHAT_MESSAGE_DISCONNECT_LIMITED_HERO";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_LOW_PRIORITY_COMPLETED_EXPLANATION: return "CHAT_MESSAGE_LOW_PRIORITY_COMPLETED_EXPLANATION";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_RECRUITMENT_DROP_RATE_BONUS: return "CHAT_MESSAGE_RECRUITMENT_DROP_RATE_BONUS";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_FROSTIVUS_SHINING_BOOSTER_ACTIVE: return "CHAT_MESSAGE_FROSTIVUS_SHINING_BOOSTER_ACTIVE";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_PLAYER_LEFT_AFK: return "CHAT_MESSAGE_PLAYER_LEFT_AFK";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_PLAYER_LEFT_DISCONNECTED_TOO_LONG: return "CHAT_MESSAGE_PLAYER_LEFT_DISCONNECTED_TOO_LONG";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_PLAYER_ABANDONED: return "CHAT_MESSAGE_PLAYER_ABANDONED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_PLAYER_ABANDONED_AFK: return "CHAT_MESSAGE_PLAYER_ABANDONED_AFK";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_PLAYER_ABANDONED_DISCONNECTED_TOO_LONG: return "CHAT_MESSAGE_PLAYER_ABANDONED_DISCONNECTED_TOO_LONG";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_WILL_NOT_BE_SCORED: return "CHAT_MESSAGE_WILL_NOT_BE_SCORED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_WILL_NOT_BE_SCORED_RANKED: return "CHAT_MESSAGE_WILL_NOT_BE_SCORED_RANKED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_WILL_NOT_BE_SCORED_NETWORK: return "CHAT_MESSAGE_WILL_NOT_BE_SCORED_NETWORK";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_WILL_NOT_BE_SCORED_NETWORK_RANKED: return "CHAT_MESSAGE_WILL_NOT_BE_SCORED_NETWORK_RANKED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_CAN_QUIT_WITHOUT_ABANDON: return "CHAT_MESSAGE_CAN_QUIT_WITHOUT_ABANDON";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_RANKED_GAME_STILL_SCORED_LEAVERS_GET_LOSS: return "CHAT_MESSAGE_RANKED_GAME_STILL_SCORED_LEAVERS_GET_LOSS";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_ABANDON_RANKED_BEFORE_FIRST_BLOOD_PARTY: return "CHAT_MESSAGE_ABANDON_RANKED_BEFORE_FIRST_BLOOD_PARTY";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_COMPENDIUM_LEVEL: return "CHAT_MESSAGE_COMPENDIUM_LEVEL";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_VICTORY_PREDICTION_STREAK: return "CHAT_MESSAGE_VICTORY_PREDICTION_STREAK";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_ASSASSIN_ANNOUNCE: return "CHAT_MESSAGE_ASSASSIN_ANNOUNCE";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_ASSASSIN_SUCCESS: return "CHAT_MESSAGE_ASSASSIN_SUCCESS";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_ASSASSIN_DENIED: return "CHAT_MESSAGE_ASSASSIN_DENIED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_VICTORY_PREDICTION_SINGLE_USER_CONFIRM: return "CHAT_MESSAGE_VICTORY_PREDICTION_SINGLE_USER_CONFIRM";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_EFFIGY_KILL: return "CHAT_MESSAGE_EFFIGY_KILL";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_VOICE_TEXT_BANNED_OVERFLOW: return "CHAT_MESSAGE_VOICE_TEXT_BANNED_OVERFLOW";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_YEAR_BEAST_KILLED: return "CHAT_MESSAGE_YEAR_BEAST_KILLED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_PAUSE_COUNTDOWN: return "CHAT_MESSAGE_PAUSE_COUNTDOWN";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_COINS_WAGERED: return "CHAT_MESSAGE_COINS_WAGERED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_HERO_NOMINATED_BAN: return "CHAT_MESSAGE_HERO_NOMINATED_BAN";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_HERO_BANNED: return "CHAT_MESSAGE_HERO_BANNED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_HERO_BAN_COUNT: return "CHAT_MESSAGE_HERO_BAN_COUNT";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_RIVER_PAINTED: return "CHAT_MESSAGE_RIVER_PAINTED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_SCAN_USED: return "CHAT_MESSAGE_SCAN_USED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_SHRINE_KILLED: return "CHAT_MESSAGE_SHRINE_KILLED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_WAGER_TOKEN_SPENT: return "CHAT_MESSAGE_WAGER_TOKEN_SPENT";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_RANK_WAGER: return "CHAT_MESSAGE_RANK_WAGER";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_NEW_PLAYER_REMINDER: return "CHAT_MESSAGE_NEW_PLAYER_REMINDER";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_OBSERVER_WARD_KILLED: return "CHAT_MESSAGE_OBSERVER_WARD_KILLED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_SENTRY_WARD_KILLED: return "CHAT_MESSAGE_SENTRY_WARD_KILLED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_ITEM_PLACED_IN_NEUTRAL_STASH: return "CHAT_MESSAGE_ITEM_PLACED_IN_NEUTRAL_STASH";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_HERO_CHOICE_INVALID: return "CHAT_MESSAGE_HERO_CHOICE_INVALID";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_BOUNTY: return "CHAT_MESSAGE_BOUNTY";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_ABILITY_DRAFT_START: return "CHAT_MESSAGE_ABILITY_DRAFT_START";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_HERO_FOUND_CANDY: return "CHAT_MESSAGE_HERO_FOUND_CANDY";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_ABILITY_DRAFT_RANDOMED: return "CHAT_MESSAGE_ABILITY_DRAFT_RANDOMED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_PRIVATE_COACH_CONNECTED: return "CHAT_MESSAGE_PRIVATE_COACH_CONNECTED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_CANT_PAUSE_TOO_EARLY: return "CHAT_MESSAGE_CANT_PAUSE_TOO_EARLY";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_HERO_KILL_WITH_PENGUIN: return "CHAT_MESSAGE_HERO_KILL_WITH_PENGUIN";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_MINIBOSS_KILL: return "CHAT_MESSAGE_MINIBOSS_KILL";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_PLAYER_IN_GAME_BAN_TEXT: return "CHAT_MESSAGE_PLAYER_IN_GAME_BAN_TEXT";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_BANNER_PLANTED: return "CHAT_MESSAGE_BANNER_PLANTED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_ALCHEMIST_GRANTED_SCEPTER: return "CHAT_MESSAGE_ALCHEMIST_GRANTED_SCEPTER";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_PROTECTOR_SPAWNED: return "CHAT_MESSAGE_PROTECTOR_SPAWNED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_CRAFTING_XP: return "CHAT_MESSAGE_CRAFTING_XP";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_ROSHAN_ROAR: return "CHAT_MESSAGE_ROSHAN_ROAR";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_STONE_OF_RECALL_USED: return "CHAT_MESSAGE_STONE_OF_RECALL_USED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_DEITY_BLESSING: return "CHAT_MESSAGE_DEITY_BLESSING";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_SMOKE_ACTIVATED: return "CHAT_MESSAGE_SMOKE_ACTIVATED";
    case DOTA_CHAT_MESSAGE::CHAT_MESSAGE_HORN_OF_BATTLE_USED: return "CHAT_MESSAGE_HORN_OF_BATTLE_USED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_CM_PICK v) noexcept {
    switch (v) {
    case DOTA_CM_PICK::DOTA_CM_RANDOM: return "DOTA_CM_RANDOM";
    case DOTA_CM_PICK::DOTA_CM_GOOD_GUYS: return "DOTA_CM_GOOD_GUYS";
    case DOTA_CM_PICK::DOTA_CM_BAD_GUYS: return "DOTA_CM_BAD_GUYS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_COMBATLOG_TYPES v) noexcept {
    switch (v) {
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_INVALID: return "DOTA_COMBATLOG_INVALID";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_DAMAGE: return "DOTA_COMBATLOG_DAMAGE";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_HEAL: return "DOTA_COMBATLOG_HEAL";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_MODIFIER_ADD: return "DOTA_COMBATLOG_MODIFIER_ADD";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_MODIFIER_REMOVE: return "DOTA_COMBATLOG_MODIFIER_REMOVE";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_DEATH: return "DOTA_COMBATLOG_DEATH";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_ABILITY: return "DOTA_COMBATLOG_ABILITY";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_ITEM: return "DOTA_COMBATLOG_ITEM";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_LOCATION: return "DOTA_COMBATLOG_LOCATION";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_GOLD: return "DOTA_COMBATLOG_GOLD";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_GAME_STATE: return "DOTA_COMBATLOG_GAME_STATE";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_XP: return "DOTA_COMBATLOG_XP";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_PURCHASE: return "DOTA_COMBATLOG_PURCHASE";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_BUYBACK: return "DOTA_COMBATLOG_BUYBACK";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_ABILITY_TRIGGER: return "DOTA_COMBATLOG_ABILITY_TRIGGER";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_PLAYERSTATS: return "DOTA_COMBATLOG_PLAYERSTATS";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_MULTIKILL: return "DOTA_COMBATLOG_MULTIKILL";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_KILLSTREAK: return "DOTA_COMBATLOG_KILLSTREAK";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_TEAM_BUILDING_KILL: return "DOTA_COMBATLOG_TEAM_BUILDING_KILL";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_FIRST_BLOOD: return "DOTA_COMBATLOG_FIRST_BLOOD";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_MODIFIER_STACK_EVENT: return "DOTA_COMBATLOG_MODIFIER_STACK_EVENT";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_NEUTRAL_CAMP_STACK: return "DOTA_COMBATLOG_NEUTRAL_CAMP_STACK";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_PICKUP_RUNE: return "DOTA_COMBATLOG_PICKUP_RUNE";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_REVEALED_INVISIBLE: return "DOTA_COMBATLOG_REVEALED_INVISIBLE";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_HERO_SAVED: return "DOTA_COMBATLOG_HERO_SAVED";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_MANA_RESTORED: return "DOTA_COMBATLOG_MANA_RESTORED";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_HERO_LEVELUP: return "DOTA_COMBATLOG_HERO_LEVELUP";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_BOTTLE_HEAL_ALLY: return "DOTA_COMBATLOG_BOTTLE_HEAL_ALLY";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_ENDGAME_STATS: return "DOTA_COMBATLOG_ENDGAME_STATS";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_INTERRUPT_CHANNEL: return "DOTA_COMBATLOG_INTERRUPT_CHANNEL";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_ALLIED_GOLD: return "DOTA_COMBATLOG_ALLIED_GOLD";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_AEGIS_TAKEN: return "DOTA_COMBATLOG_AEGIS_TAKEN";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_MANA_DAMAGE: return "DOTA_COMBATLOG_MANA_DAMAGE";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_PHYSICAL_DAMAGE_PREVENTED: return "DOTA_COMBATLOG_PHYSICAL_DAMAGE_PREVENTED";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_UNIT_SUMMONED: return "DOTA_COMBATLOG_UNIT_SUMMONED";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_ATTACK_EVADE: return "DOTA_COMBATLOG_ATTACK_EVADE";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_TREE_CUT: return "DOTA_COMBATLOG_TREE_CUT";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_SUCCESSFUL_SCAN: return "DOTA_COMBATLOG_SUCCESSFUL_SCAN";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_END_KILLSTREAK: return "DOTA_COMBATLOG_END_KILLSTREAK";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_BLOODSTONE_CHARGE: return "DOTA_COMBATLOG_BLOODSTONE_CHARGE";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_CRITICAL_DAMAGE: return "DOTA_COMBATLOG_CRITICAL_DAMAGE";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_SPELL_ABSORB: return "DOTA_COMBATLOG_SPELL_ABSORB";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_UNIT_TELEPORTED: return "DOTA_COMBATLOG_UNIT_TELEPORTED";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_KILL_EATER_EVENT: return "DOTA_COMBATLOG_KILL_EATER_EVENT";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_NEUTRAL_ITEM_EARNED: return "DOTA_COMBATLOG_NEUTRAL_ITEM_EARNED";
    case DOTA_COMBATLOG_TYPES::DOTA_COMBATLOG_STAT_TRACKER_PLAYER: return "DOTA_COMBATLOG_STAT_TRACKER_PLAYER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_GC_TEAM v) noexcept {
    switch (v) {
    case DOTA_GC_TEAM::DOTA_GC_TEAM_GOOD_GUYS: return "DOTA_GC_TEAM_GOOD_GUYS";
    case DOTA_GC_TEAM::DOTA_GC_TEAM_BAD_GUYS: return "DOTA_GC_TEAM_BAD_GUYS";
    case DOTA_GC_TEAM::DOTA_GC_TEAM_BROADCASTER: return "DOTA_GC_TEAM_BROADCASTER";
    case DOTA_GC_TEAM::DOTA_GC_TEAM_SPECTATOR: return "DOTA_GC_TEAM_SPECTATOR";
    case DOTA_GC_TEAM::DOTA_GC_TEAM_PLAYER_POOL: return "DOTA_GC_TEAM_PLAYER_POOL";
    case DOTA_GC_TEAM::DOTA_GC_TEAM_NOTEAM: return "DOTA_GC_TEAM_NOTEAM";
    case DOTA_GC_TEAM::DOTA_GC_TEAM_CUSTOM_1: return "DOTA_GC_TEAM_CUSTOM_1";
    case DOTA_GC_TEAM::DOTA_GC_TEAM_CUSTOM_2: return "DOTA_GC_TEAM_CUSTOM_2";
    case DOTA_GC_TEAM::DOTA_GC_TEAM_CUSTOM_3: return "DOTA_GC_TEAM_CUSTOM_3";
    case DOTA_GC_TEAM::DOTA_GC_TEAM_CUSTOM_4: return "DOTA_GC_TEAM_CUSTOM_4";
    case DOTA_GC_TEAM::DOTA_GC_TEAM_CUSTOM_5: return "DOTA_GC_TEAM_CUSTOM_5";
    case DOTA_GC_TEAM::DOTA_GC_TEAM_CUSTOM_6: return "DOTA_GC_TEAM_CUSTOM_6";
    case DOTA_GC_TEAM::DOTA_GC_TEAM_CUSTOM_7: return "DOTA_GC_TEAM_CUSTOM_7";
    case DOTA_GC_TEAM::DOTA_GC_TEAM_CUSTOM_8: return "DOTA_GC_TEAM_CUSTOM_8";
    case DOTA_GC_TEAM::DOTA_GC_TEAM_NEUTRALS: return "DOTA_GC_TEAM_NEUTRALS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_GameMode v) noexcept {
    switch (v) {
    case DOTA_GameMode::DOTA_GAMEMODE_NONE: return "DOTA_GAMEMODE_NONE";
    case DOTA_GameMode::DOTA_GAMEMODE_AP: return "DOTA_GAMEMODE_AP";
    case DOTA_GameMode::DOTA_GAMEMODE_CM: return "DOTA_GAMEMODE_CM";
    case DOTA_GameMode::DOTA_GAMEMODE_RD: return "DOTA_GAMEMODE_RD";
    case DOTA_GameMode::DOTA_GAMEMODE_SD: return "DOTA_GAMEMODE_SD";
    case DOTA_GameMode::DOTA_GAMEMODE_AR: return "DOTA_GAMEMODE_AR";
    case DOTA_GameMode::DOTA_GAMEMODE_INTRO: return "DOTA_GAMEMODE_INTRO";
    case DOTA_GameMode::DOTA_GAMEMODE_HW: return "DOTA_GAMEMODE_HW";
    case DOTA_GameMode::DOTA_GAMEMODE_REVERSE_CM: return "DOTA_GAMEMODE_REVERSE_CM";
    case DOTA_GameMode::DOTA_GAMEMODE_XMAS: return "DOTA_GAMEMODE_XMAS";
    case DOTA_GameMode::DOTA_GAMEMODE_TUTORIAL: return "DOTA_GAMEMODE_TUTORIAL";
    case DOTA_GameMode::DOTA_GAMEMODE_MO: return "DOTA_GAMEMODE_MO";
    case DOTA_GameMode::DOTA_GAMEMODE_LP: return "DOTA_GAMEMODE_LP";
    case DOTA_GameMode::DOTA_GAMEMODE_POOL1: return "DOTA_GAMEMODE_POOL1";
    case DOTA_GameMode::DOTA_GAMEMODE_FH: return "DOTA_GAMEMODE_FH";
    case DOTA_GameMode::DOTA_GAMEMODE_CUSTOM: return "DOTA_GAMEMODE_CUSTOM";
    case DOTA_GameMode::DOTA_GAMEMODE_CD: return "DOTA_GAMEMODE_CD";
    case DOTA_GameMode::DOTA_GAMEMODE_BD: return "DOTA_GAMEMODE_BD";
    case DOTA_GameMode::DOTA_GAMEMODE_ABILITY_DRAFT: return "DOTA_GAMEMODE_ABILITY_DRAFT";
    case DOTA_GameMode::DOTA_GAMEMODE_EVENT: return "DOTA_GAMEMODE_EVENT";
    case DOTA_GameMode::DOTA_GAMEMODE_ARDM: return "DOTA_GAMEMODE_ARDM";
    case DOTA_GameMode::DOTA_GAMEMODE_1V1MID: return "DOTA_GAMEMODE_1V1MID";
    case DOTA_GameMode::DOTA_GAMEMODE_ALL_DRAFT: return "DOTA_GAMEMODE_ALL_DRAFT";
    case DOTA_GameMode::DOTA_GAMEMODE_TURBO: return "DOTA_GAMEMODE_TURBO";
    case DOTA_GameMode::DOTA_GAMEMODE_MUTATION: return "DOTA_GAMEMODE_MUTATION";
    case DOTA_GameMode::DOTA_GAMEMODE_COACHES_CHALLENGE: return "DOTA_GAMEMODE_COACHES_CHALLENGE";
    case DOTA_GameMode::DOTA_GAMEMODE_BOT_CHALLENGE: return "DOTA_GAMEMODE_BOT_CHALLENGE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_GameState v) noexcept {
    switch (v) {
    case DOTA_GameState::DOTA_GAMERULES_STATE_INIT: return "DOTA_GAMERULES_STATE_INIT";
    case DOTA_GameState::DOTA_GAMERULES_STATE_WAIT_FOR_PLAYERS_TO_LOAD: return "DOTA_GAMERULES_STATE_WAIT_FOR_PLAYERS_TO_LOAD";
    case DOTA_GameState::DOTA_GAMERULES_STATE_HERO_SELECTION: return "DOTA_GAMERULES_STATE_HERO_SELECTION";
    case DOTA_GameState::DOTA_GAMERULES_STATE_STRATEGY_TIME: return "DOTA_GAMERULES_STATE_STRATEGY_TIME";
    case DOTA_GameState::DOTA_GAMERULES_STATE_PRE_GAME: return "DOTA_GAMERULES_STATE_PRE_GAME";
    case DOTA_GameState::DOTA_GAMERULES_STATE_GAME_IN_PROGRESS: return "DOTA_GAMERULES_STATE_GAME_IN_PROGRESS";
    case DOTA_GameState::DOTA_GAMERULES_STATE_POST_GAME: return "DOTA_GAMERULES_STATE_POST_GAME";
    case DOTA_GameState::DOTA_GAMERULES_STATE_DISCONNECT: return "DOTA_GAMERULES_STATE_DISCONNECT";
    case DOTA_GameState::DOTA_GAMERULES_STATE_TEAM_SHOWCASE: return "DOTA_GAMERULES_STATE_TEAM_SHOWCASE";
    case DOTA_GameState::DOTA_GAMERULES_STATE_CUSTOM_GAME_SETUP: return "DOTA_GAMERULES_STATE_CUSTOM_GAME_SETUP";
    case DOTA_GameState::DOTA_GAMERULES_STATE_WAIT_FOR_MAP_TO_LOAD: return "DOTA_GAMERULES_STATE_WAIT_FOR_MAP_TO_LOAD";
    case DOTA_GameState::DOTA_GAMERULES_STATE_SCENARIO_SETUP: return "DOTA_GAMERULES_STATE_SCENARIO_SETUP";
    case DOTA_GameState::DOTA_GAMERULES_STATE_PLAYER_DRAFT: return "DOTA_GAMERULES_STATE_PLAYER_DRAFT";
    case DOTA_GameState::DOTA_GAMERULES_STATE_LAST: return "DOTA_GAMERULES_STATE_LAST";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_HOLDOUT_TOWER_TYPE v) noexcept {
    switch (v) {
    case DOTA_HOLDOUT_TOWER_TYPE::DOTA_HOLDOUT_TOWER_NONE: return "DOTA_HOLDOUT_TOWER_NONE";
    case DOTA_HOLDOUT_TOWER_TYPE::DOTA_HOLDOUT_TOWER_LIGHTFAST: return "DOTA_HOLDOUT_TOWER_LIGHTFAST";
    case DOTA_HOLDOUT_TOWER_TYPE::DOTA_HOLDOUT_TOWER_HEAVYSLOW: return "DOTA_HOLDOUT_TOWER_HEAVYSLOW";
    case DOTA_HOLDOUT_TOWER_TYPE::DOTA_HOLDOUT_TOWER_REDUCESPEED: return "DOTA_HOLDOUT_TOWER_REDUCESPEED";
    case DOTA_HOLDOUT_TOWER_TYPE::DOTA_HOLDOUT_TOWER_COUNT: return "DOTA_HOLDOUT_TOWER_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_HeroPickState v) noexcept {
    switch (v) {
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_NONE: return "DOTA_HEROPICK_STATE_NONE";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_AP_SELECT: return "DOTA_HEROPICK_STATE_AP_SELECT";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_SD_SELECT: return "DOTA_HEROPICK_STATE_SD_SELECT";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_INTRO_SELECT_UNUSED: return "DOTA_HEROPICK_STATE_INTRO_SELECT_UNUSED";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_RD_SELECT_UNUSED: return "DOTA_HEROPICK_STATE_RD_SELECT_UNUSED";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_INTRO: return "DOTA_HEROPICK_STATE_CM_INTRO";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_CAPTAINPICK: return "DOTA_HEROPICK_STATE_CM_CAPTAINPICK";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_BAN1: return "DOTA_HEROPICK_STATE_CM_BAN1";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_BAN2: return "DOTA_HEROPICK_STATE_CM_BAN2";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_BAN3: return "DOTA_HEROPICK_STATE_CM_BAN3";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_BAN4: return "DOTA_HEROPICK_STATE_CM_BAN4";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_BAN5: return "DOTA_HEROPICK_STATE_CM_BAN5";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_BAN6: return "DOTA_HEROPICK_STATE_CM_BAN6";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_BAN7: return "DOTA_HEROPICK_STATE_CM_BAN7";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_BAN8: return "DOTA_HEROPICK_STATE_CM_BAN8";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_BAN9: return "DOTA_HEROPICK_STATE_CM_BAN9";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_BAN10: return "DOTA_HEROPICK_STATE_CM_BAN10";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_BAN11: return "DOTA_HEROPICK_STATE_CM_BAN11";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_BAN12: return "DOTA_HEROPICK_STATE_CM_BAN12";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_BAN13: return "DOTA_HEROPICK_STATE_CM_BAN13";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_BAN14: return "DOTA_HEROPICK_STATE_CM_BAN14";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_SELECT1: return "DOTA_HEROPICK_STATE_CM_SELECT1";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_SELECT2: return "DOTA_HEROPICK_STATE_CM_SELECT2";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_SELECT3: return "DOTA_HEROPICK_STATE_CM_SELECT3";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_SELECT4: return "DOTA_HEROPICK_STATE_CM_SELECT4";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_SELECT5: return "DOTA_HEROPICK_STATE_CM_SELECT5";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_SELECT6: return "DOTA_HEROPICK_STATE_CM_SELECT6";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_SELECT7: return "DOTA_HEROPICK_STATE_CM_SELECT7";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_SELECT8: return "DOTA_HEROPICK_STATE_CM_SELECT8";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_SELECT9: return "DOTA_HEROPICK_STATE_CM_SELECT9";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_SELECT10: return "DOTA_HEROPICK_STATE_CM_SELECT10";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CM_PICK: return "DOTA_HEROPICK_STATE_CM_PICK";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_AR_SELECT: return "DOTA_HEROPICK_STATE_AR_SELECT";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_MO_SELECT: return "DOTA_HEROPICK_STATE_MO_SELECT";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_FH_SELECT: return "DOTA_HEROPICK_STATE_FH_SELECT";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_INTRO: return "DOTA_HEROPICK_STATE_CD_INTRO";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_CAPTAINPICK: return "DOTA_HEROPICK_STATE_CD_CAPTAINPICK";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_BAN1: return "DOTA_HEROPICK_STATE_CD_BAN1";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_BAN2: return "DOTA_HEROPICK_STATE_CD_BAN2";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_BAN3: return "DOTA_HEROPICK_STATE_CD_BAN3";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_BAN4: return "DOTA_HEROPICK_STATE_CD_BAN4";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_BAN5: return "DOTA_HEROPICK_STATE_CD_BAN5";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_BAN6: return "DOTA_HEROPICK_STATE_CD_BAN6";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_SELECT1: return "DOTA_HEROPICK_STATE_CD_SELECT1";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_SELECT2: return "DOTA_HEROPICK_STATE_CD_SELECT2";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_SELECT3: return "DOTA_HEROPICK_STATE_CD_SELECT3";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_SELECT4: return "DOTA_HEROPICK_STATE_CD_SELECT4";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_SELECT5: return "DOTA_HEROPICK_STATE_CD_SELECT5";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_SELECT6: return "DOTA_HEROPICK_STATE_CD_SELECT6";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_SELECT7: return "DOTA_HEROPICK_STATE_CD_SELECT7";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_SELECT8: return "DOTA_HEROPICK_STATE_CD_SELECT8";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_SELECT9: return "DOTA_HEROPICK_STATE_CD_SELECT9";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_SELECT10: return "DOTA_HEROPICK_STATE_CD_SELECT10";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CD_PICK: return "DOTA_HEROPICK_STATE_CD_PICK";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_BD_SELECT: return "DOTA_HEROPICK_STATE_BD_SELECT";
    case DOTA_HeroPickState::DOTA_HERO_PICK_STATE_ABILITY_DRAFT_SELECT: return "DOTA_HERO_PICK_STATE_ABILITY_DRAFT_SELECT";
    case DOTA_HeroPickState::DOTA_HERO_PICK_STATE_ARDM_SELECT: return "DOTA_HERO_PICK_STATE_ARDM_SELECT";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_ALL_DRAFT_SELECT: return "DOTA_HEROPICK_STATE_ALL_DRAFT_SELECT";
    case DOTA_HeroPickState::DOTA_HERO_PICK_STATE_CUSTOMGAME_SELECT: return "DOTA_HERO_PICK_STATE_CUSTOMGAME_SELECT";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_SELECT_PENALTY: return "DOTA_HEROPICK_STATE_SELECT_PENALTY";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_CUSTOM_PICK_RULES: return "DOTA_HEROPICK_STATE_CUSTOM_PICK_RULES";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_SCENARIO_PICK: return "DOTA_HEROPICK_STATE_SCENARIO_PICK";
    case DOTA_HeroPickState::DOTA_HEROPICK_STATE_COUNT: return "DOTA_HEROPICK_STATE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_INVALID_ORDERS v) noexcept {
    switch (v) {
    case DOTA_INVALID_ORDERS::DOTA_ORDER_SUCCESS: return "DOTA_ORDER_SUCCESS";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_NOT_CONTROLLABLE_BY_PLAYER: return "DOTA_INVALID_ORDER_NOT_CONTROLLABLE_BY_PLAYER";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_UNIT_IS_NOT_NPC: return "DOTA_INVALID_ORDER_UNIT_IS_NOT_NPC";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_BAD_ABILITY_ENTITY: return "DOTA_INVALID_ORDER_BAD_ABILITY_ENTITY";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_UNRECOGNIZED_ORDER: return "DOTA_INVALID_ORDER_UNRECOGNIZED_ORDER";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_REQUIRED: return "DOTA_INVALID_ORDER_ABILITY_REQUIRED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_NPC_TARGET_REQUIRED: return "DOTA_INVALID_ORDER_NPC_TARGET_REQUIRED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_TARGET_TREE_INDEX_NOT_A_TREE: return "DOTA_INVALID_ORDER_TARGET_TREE_INDEX_NOT_A_TREE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_TARGET_ENTITY_INDEX_OUT_OF_RANGE: return "DOTA_INVALID_ORDER_TARGET_ENTITY_INDEX_OUT_OF_RANGE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_NOT_AN_ITEM: return "DOTA_INVALID_ORDER_ABILITY_NOT_AN_ITEM";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_PHYSICAL_ITEM_TARGET_REQUIRED: return "DOTA_INVALID_ORDER_PHYSICAL_ITEM_TARGET_REQUIRED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_RUNE_TARGET_REQUIRED: return "DOTA_INVALID_ORDER_RUNE_TARGET_REQUIRED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_NOT_OWNED_BY_UNIT: return "DOTA_INVALID_ORDER_ABILITY_NOT_OWNED_BY_UNIT";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_CANT_BE_UPGRADED: return "DOTA_INVALID_ORDER_ABILITY_CANT_BE_UPGRADED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_NO_POINTS_FOR_ABILITY_UPGRADE: return "DOTA_INVALID_ORDER_NO_POINTS_FOR_ABILITY_UPGRADE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_NOT_ENOUGH_MANA: return "DOTA_INVALID_ORDER_NOT_ENOUGH_MANA";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_IN_COOLDOWN: return "DOTA_INVALID_ORDER_ABILITY_IN_COOLDOWN";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_NOT_LEARNED: return "DOTA_INVALID_ORDER_ABILITY_NOT_LEARNED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_CAST_PASSIVE_ABILITY: return "DOTA_INVALID_ORDER_CANT_CAST_PASSIVE_ABILITY";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_PHANTOM_TARGET: return "DOTA_INVALID_ORDER_PHANTOM_TARGET";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_DEAD_TARGET: return "DOTA_INVALID_ORDER_DEAD_TARGET";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_UNIT_IS_DEAD: return "DOTA_INVALID_ORDER_UNIT_IS_DEAD";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_TARGET_MAGIC_IMMUNE_ENEMY: return "DOTA_INVALID_ORDER_TARGET_MAGIC_IMMUNE_ENEMY";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_TARGET_INVULNERABLE: return "DOTA_INVALID_ORDER_TARGET_INVULNERABLE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_TARGET_ATTACK_IMMUNE: return "DOTA_INVALID_ORDER_TARGET_ATTACK_IMMUNE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_UNIT_SILENCED: return "DOTA_INVALID_ORDER_UNIT_SILENCED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_CANT_BE_TOGGLED: return "DOTA_INVALID_ORDER_ABILITY_CANT_BE_TOGGLED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_TARGET_CANT_BE_SEEN: return "DOTA_INVALID_ORDER_TARGET_CANT_BE_SEEN";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_TARGET_INVISIBLE: return "DOTA_INVALID_ORDER_TARGET_INVISIBLE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_HERO_CANT_BE_DENIED: return "DOTA_INVALID_ORDER_HERO_CANT_BE_DENIED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_CAST_ON_TEAMMATE: return "DOTA_INVALID_ORDER_CANT_CAST_ON_TEAMMATE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_CAST_ON_ENEMY: return "DOTA_INVALID_ORDER_CANT_CAST_ON_ENEMY";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_UNIT_CANT_MOVE: return "DOTA_INVALID_ORDER_UNIT_CANT_MOVE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_CAST_ON_ATTACK_IMMUNE: return "DOTA_INVALID_ORDER_CANT_CAST_ON_ATTACK_IMMUNE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_PURCHASE_INVALID_ITEM: return "DOTA_INVALID_ORDER_PURCHASE_INVALID_ITEM";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ITEM_NOT_IN_INVENTORY: return "DOTA_INVALID_ORDER_ITEM_NOT_IN_INVENTORY";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ITEM_NOT_IN_UNIT_INVENTORY: return "DOTA_INVALID_ORDER_ITEM_NOT_IN_UNIT_INVENTORY";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_TARGET_UNSELECTABLE: return "DOTA_INVALID_ORDER_TARGET_UNSELECTABLE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ITEM_NOT_IN_ACTIVE_INVENTORY: return "DOTA_INVALID_ORDER_ITEM_NOT_IN_ACTIVE_INVENTORY";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_UNIT_CANT_PICK_UP_RUNES: return "DOTA_INVALID_ORDER_UNIT_CANT_PICK_UP_RUNES";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_UNIT_CANT_MANIPULATE_ITEMS: return "DOTA_INVALID_ORDER_UNIT_CANT_MANIPULATE_ITEMS";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_UNIT_IS_ILLUSION: return "DOTA_INVALID_ORDER_UNIT_IS_ILLUSION";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_UNIT_CANT_ATTACK: return "DOTA_INVALID_ORDER_UNIT_CANT_ATTACK";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ITEM_CANT_BE_DROPPED: return "DOTA_INVALID_ORDER_ITEM_CANT_BE_DROPPED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_TARGET_TREE_NOT_ACTIVE: return "DOTA_INVALID_ORDER_TARGET_TREE_NOT_ACTIVE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_CANT_AUTO_CAST: return "DOTA_INVALID_ORDER_ABILITY_CANT_AUTO_CAST";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_TARGET_POSITION_OFF_MAP: return "DOTA_INVALID_ORDER_TARGET_POSITION_OFF_MAP";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_UNIT_CANT_MOVE_TARGET_OUT_OF_RANGE: return "DOTA_INVALID_ORDER_UNIT_CANT_MOVE_TARGET_OUT_OF_RANGE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_CAST_ON_HERO: return "DOTA_INVALID_ORDER_CANT_CAST_ON_HERO";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_CAST_ON_OTHER: return "DOTA_INVALID_ORDER_CANT_CAST_ON_OTHER";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_CAST_ON_BUILDING: return "DOTA_INVALID_ORDER_CANT_CAST_ON_BUILDING";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_CAST_ON_ANCIENT: return "DOTA_INVALID_ORDER_CANT_CAST_ON_ANCIENT";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ITEM_CANT_BE_MOVED_TO_STASH: return "DOTA_INVALID_ORDER_ITEM_CANT_BE_MOVED_TO_STASH";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ITEM_CANT_BE_MOVED_TO_SLOT: return "DOTA_INVALID_ORDER_ITEM_CANT_BE_MOVED_TO_SLOT";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_CAST_ON_MECHANICAL: return "DOTA_INVALID_ORDER_CANT_CAST_ON_MECHANICAL";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_ACCEPT_ATTACK_TARGET: return "DOTA_INVALID_ORDER_CANT_ACCEPT_ATTACK_TARGET";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_CAST_NO_CHARGES: return "DOTA_INVALID_ORDER_CANT_CAST_NO_CHARGES";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_CAST_ON_CREEP: return "DOTA_INVALID_ORDER_CANT_CAST_ON_CREEP";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_TARGET_CANT_TAKE_ITEMS: return "DOTA_INVALID_ORDER_TARGET_CANT_TAKE_ITEMS";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_GIVE_ITEM_TO_ENEMY: return "DOTA_INVALID_ORDER_CANT_GIVE_ITEM_TO_ENEMY";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_CAST_ON_COURIER: return "DOTA_INVALID_ORDER_CANT_CAST_ON_COURIER";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_IS_HIDDEN: return "DOTA_INVALID_ORDER_ABILITY_IS_HIDDEN";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ITEM_IN_COOLDOWN: return "DOTA_INVALID_ORDER_ITEM_IN_COOLDOWN";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_SECRET_SHOP_NOT_IN_RANGE: return "DOTA_INVALID_ORDER_SECRET_SHOP_NOT_IN_RANGE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_NOT_ENOUGH_GOLD: return "DOTA_INVALID_ORDER_NOT_ENOUGH_GOLD";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_PURCHASE_AUTOCOMBINE_RECIPE: return "DOTA_INVALID_ORDER_PURCHASE_AUTOCOMBINE_RECIPE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_DENY_HEALTH_TOO_HIGH: return "DOTA_INVALID_ORDER_CANT_DENY_HEALTH_TOO_HIGH";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_SIDE_SHOP_NOT_IN_RANGE: return "DOTA_INVALID_ORDER_SIDE_SHOP_NOT_IN_RANGE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_HOME_SHOP_NOT_IN_RANGE: return "DOTA_INVALID_ORDER_HOME_SHOP_NOT_IN_RANGE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_PICK_UP_ITEM: return "DOTA_INVALID_ORDER_CANT_PICK_UP_ITEM";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_SELL_NO_SHOP_IN_RANGE: return "DOTA_INVALID_ORDER_CANT_SELL_NO_SHOP_IN_RANGE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_SELL_ITEM: return "DOTA_INVALID_ORDER_CANT_SELL_ITEM";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_SELL_ITEM_WHILE_DEAD: return "DOTA_INVALID_ORDER_CANT_SELL_ITEM_WHILE_DEAD";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_TARGET_CANT_BE_DENIED: return "DOTA_INVALID_ORDER_TARGET_CANT_BE_DENIED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_DISABLED_BY_ROOT: return "DOTA_INVALID_ORDER_ABILITY_DISABLED_BY_ROOT";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_UNIT_COMMAND_RESTRICTED: return "DOTA_INVALID_ORDER_UNIT_COMMAND_RESTRICTED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_UNIT_MUTED: return "DOTA_INVALID_ORDER_UNIT_MUTED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_CAST_ON_SUMMONED: return "DOTA_INVALID_ORDER_CANT_CAST_ON_SUMMONED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_TARGET_MAGIC_IMMUNE_ALLY: return "DOTA_INVALID_ORDER_TARGET_MAGIC_IMMUNE_ALLY";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_PURCHASE_DISALLOWED_ITEM: return "DOTA_INVALID_ORDER_CANT_PURCHASE_DISALLOWED_ITEM";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_CAST_ON_DOMINATED: return "DOTA_INVALID_ORDER_CANT_CAST_ON_DOMINATED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CAST_CUSTOM: return "DOTA_INVALID_ORDER_CAST_CUSTOM";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ITEM_NOT_DISASSEMBLABLE: return "DOTA_INVALID_ORDER_ITEM_NOT_DISASSEMBLABLE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ITEM_OUT_OF_STOCK: return "DOTA_INVALID_ORDER_ITEM_OUT_OF_STOCK";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_CANT_BE_UPGRADED_AT_MAX: return "DOTA_INVALID_ORDER_ABILITY_CANT_BE_UPGRADED_AT_MAX";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_INACTIVE: return "DOTA_INVALID_ORDER_ABILITY_INACTIVE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ITEM_NOT_IN_MAIN_INVENTORY: return "DOTA_INVALID_ORDER_ITEM_NOT_IN_MAIN_INVENTORY";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_GLYPH: return "DOTA_INVALID_ORDER_CANT_GLYPH";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_DRAG_CHANNELING_ITEM: return "DOTA_INVALID_ORDER_CANT_DRAG_CHANNELING_ITEM";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_BUYBACK_UNIT_NOT_A_HERO: return "DOTA_INVALID_ORDER_CANT_BUYBACK_UNIT_NOT_A_HERO";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_BUYBACK_UNIT_NOT_DEAD: return "DOTA_INVALID_ORDER_CANT_BUYBACK_UNIT_NOT_DEAD";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_BUYBACK_NOT_ENOUGH_GOLD: return "DOTA_INVALID_ORDER_CANT_BUYBACK_NOT_ENOUGH_GOLD";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_BUYBACK_IN_COOLDOWN: return "DOTA_INVALID_ORDER_CANT_BUYBACK_IN_COOLDOWN";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_DISASSEMBLE_STASH_OUT_OF_RANGE: return "DOTA_INVALID_ORDER_CANT_DISASSEMBLE_STASH_OUT_OF_RANGE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_EJECT_ITEM_NOT_IN_STASH: return "DOTA_INVALID_ORDER_CANT_EJECT_ITEM_NOT_IN_STASH";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_GAME_IS_PAUSED: return "DOTA_INVALID_ORDER_GAME_IS_PAUSED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_CAST_ON_CONSIDERED_HERO: return "DOTA_INVALID_ORDER_CANT_CAST_ON_CONSIDERED_HERO";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_SHOP_AUTO_BUY_ENABLED: return "DOTA_INVALID_ORDER_CANT_SHOP_AUTO_BUY_ENABLED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ONLY_DELIBERATE_CHANNELING_CANCEL: return "DOTA_INVALID_ORDER_ONLY_DELIBERATE_CHANNELING_CANCEL";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_BUYBACK_DEVILS_BARGAIN: return "DOTA_INVALID_ORDER_CANT_BUYBACK_DEVILS_BARGAIN";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_BUYBACK_DISABLED_BY_GAME_MODE: return "DOTA_INVALID_ORDER_CANT_BUYBACK_DISABLED_BY_GAME_MODE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_ABILITY_PING_BAD_TEAM: return "DOTA_INVALID_ORDER_CANT_ABILITY_PING_BAD_TEAM";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_NOT_POSITIONED: return "DOTA_INVALID_ORDER_ABILITY_NOT_POSITIONED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_NOT_TARGETTED: return "DOTA_INVALID_ORDER_ABILITY_NOT_TARGETTED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_REQUIRES_TARGET: return "DOTA_INVALID_ORDER_ABILITY_REQUIRES_TARGET";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_RADAR: return "DOTA_INVALID_ORDER_CANT_RADAR";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_NO_COURIER: return "DOTA_INVALID_ORDER_NO_COURIER";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CUSTOM_SHOP_NOT_IN_RANGE: return "DOTA_INVALID_ORDER_CUSTOM_SHOP_NOT_IN_RANGE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_CAST_RIVER_PAINT: return "DOTA_INVALID_ORDER_CANT_CAST_RIVER_PAINT";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_UNIT_OBSTRUCTED: return "DOTA_INVALID_ORDER_UNIT_OBSTRUCTED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_CAST_DRAG_REQUIRED: return "DOTA_INVALID_ORDER_CANT_CAST_DRAG_REQUIRED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_DISABLED_BY_TETHER: return "DOTA_INVALID_ORDER_ABILITY_DISABLED_BY_TETHER";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_NOT_UNLOCKED: return "DOTA_INVALID_ORDER_ABILITY_NOT_UNLOCKED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_FOUNTAIN_DROP_UNIT_NOT_DEAD: return "DOTA_INVALID_ORDER_CANT_FOUNTAIN_DROP_UNIT_NOT_DEAD";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ITEM_NOT_IN_NEUTRAL_ITEM_STASH: return "DOTA_INVALID_ORDER_ITEM_NOT_IN_NEUTRAL_ITEM_STASH";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ITEM_ALREADY_PURCHASED: return "DOTA_INVALID_ORDER_ITEM_ALREADY_PURCHASED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_BEYOND_PHYSICAL_ITEM_LIMIT: return "DOTA_INVALID_ORDER_BEYOND_PHYSICAL_ITEM_LIMIT";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_PING_DEAD_ALLY: return "DOTA_INVALID_ORDER_ABILITY_PING_DEAD_ALLY";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_LOCKCOMBINE_NEUTRAL_ITEMS: return "DOTA_INVALID_ORDER_CANT_LOCKCOMBINE_NEUTRAL_ITEMS";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ABILITY_CANT_ALT_CAST: return "DOTA_INVALID_ORDER_ABILITY_CANT_ALT_CAST";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_ITEM_CANNOT_BE_CONSUMED: return "DOTA_INVALID_ORDER_ITEM_CANNOT_BE_CONSUMED";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_BUYBACK_CEASELESS_DIRGE: return "DOTA_INVALID_ORDER_CANT_BUYBACK_CEASELESS_DIRGE";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_CANT_ATTACK_BUILDINGS: return "DOTA_INVALID_ORDER_CANT_ATTACK_BUILDINGS";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_PURCHASE_LEVEL: return "DOTA_INVALID_ORDER_PURCHASE_LEVEL";
    case DOTA_INVALID_ORDERS::DOTA_INVALID_ORDER_COUNT: return "DOTA_INVALID_ORDER_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_ITEM_STATE v) noexcept {
    switch (v) {
    case DOTA_ITEM_STATE::DOTA_ITEM_NEEDS_EQUIPPED: return "DOTA_ITEM_NEEDS_EQUIPPED";
    case DOTA_ITEM_STATE::DOTA_ITEM_READY: return "DOTA_ITEM_READY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_LANE v) noexcept {
    switch (v) {
    case DOTA_LANE::DOTA_LANE_NONE: return "DOTA_LANE_NONE";
    case DOTA_LANE::DOTA_LANE_TOP: return "DOTA_LANE_TOP";
    case DOTA_LANE::DOTA_LANE_MIDDLE: return "DOTA_LANE_MIDDLE";
    case DOTA_LANE::DOTA_LANE_BOTTOM: return "DOTA_LANE_BOTTOM";
    case DOTA_LANE::DOTA_LANE_MAX: return "DOTA_LANE_MAX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_MODIFIER_ENTRY_TYPE v) noexcept {
    switch (v) {
    case DOTA_MODIFIER_ENTRY_TYPE::DOTA_MODIFIER_ENTRY_TYPE_ACTIVE: return "DOTA_MODIFIER_ENTRY_TYPE_ACTIVE";
    case DOTA_MODIFIER_ENTRY_TYPE::DOTA_MODIFIER_ENTRY_TYPE_REMOVED: return "DOTA_MODIFIER_ENTRY_TYPE_REMOVED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_MOTION_CONTROLLER_PRIORITY v) noexcept {
    switch (v) {
    case DOTA_MOTION_CONTROLLER_PRIORITY::DOTA_MOTION_CONTROLLER_PRIORITY_LOWEST: return "DOTA_MOTION_CONTROLLER_PRIORITY_LOWEST";
    case DOTA_MOTION_CONTROLLER_PRIORITY::DOTA_MOTION_CONTROLLER_PRIORITY_LOW: return "DOTA_MOTION_CONTROLLER_PRIORITY_LOW";
    case DOTA_MOTION_CONTROLLER_PRIORITY::DOTA_MOTION_CONTROLLER_PRIORITY_MEDIUM: return "DOTA_MOTION_CONTROLLER_PRIORITY_MEDIUM";
    case DOTA_MOTION_CONTROLLER_PRIORITY::DOTA_MOTION_CONTROLLER_PRIORITY_HIGH: return "DOTA_MOTION_CONTROLLER_PRIORITY_HIGH";
    case DOTA_MOTION_CONTROLLER_PRIORITY::DOTA_MOTION_CONTROLLER_PRIORITY_HIGHEST: return "DOTA_MOTION_CONTROLLER_PRIORITY_HIGHEST";
    case DOTA_MOTION_CONTROLLER_PRIORITY::DOTA_MOTION_CONTROLLER_PRIORITY_ULTRA: return "DOTA_MOTION_CONTROLLER_PRIORITY_ULTRA";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_NO_BATTLE_POINTS_REASONS v) noexcept {
    switch (v) {
    case DOTA_NO_BATTLE_POINTS_REASONS::NO_BATTLE_POINTS_WRONG_LOBBY_TYPE: return "NO_BATTLE_POINTS_WRONG_LOBBY_TYPE";
    case DOTA_NO_BATTLE_POINTS_REASONS::NO_BATTLE_POINTS_PRACTICE_BOTS: return "NO_BATTLE_POINTS_PRACTICE_BOTS";
    case DOTA_NO_BATTLE_POINTS_REASONS::NO_BATTLE_POINTS_CHEATS_ENABLED: return "NO_BATTLE_POINTS_CHEATS_ENABLED";
    case DOTA_NO_BATTLE_POINTS_REASONS::NO_BATTLE_POINTS_LOW_PRIORITY: return "NO_BATTLE_POINTS_LOW_PRIORITY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_OVERHEAD_ALERT v) noexcept {
    switch (v) {
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_GOLD: return "OVERHEAD_ALERT_GOLD";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_DENY: return "OVERHEAD_ALERT_DENY";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_CRITICAL: return "OVERHEAD_ALERT_CRITICAL";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_XP: return "OVERHEAD_ALERT_XP";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_BONUS_SPELL_DAMAGE: return "OVERHEAD_ALERT_BONUS_SPELL_DAMAGE";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_MISS: return "OVERHEAD_ALERT_MISS";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_DAMAGE: return "OVERHEAD_ALERT_DAMAGE";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_EVADE: return "OVERHEAD_ALERT_EVADE";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_BLOCK: return "OVERHEAD_ALERT_BLOCK";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_BONUS_POISON_DAMAGE: return "OVERHEAD_ALERT_BONUS_POISON_DAMAGE";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_HEAL: return "OVERHEAD_ALERT_HEAL";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_MANA_ADD: return "OVERHEAD_ALERT_MANA_ADD";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_MANA_LOSS: return "OVERHEAD_ALERT_MANA_LOSS";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_MAGICAL_BLOCK: return "OVERHEAD_ALERT_MAGICAL_BLOCK";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_INCOMING_DAMAGE: return "OVERHEAD_ALERT_INCOMING_DAMAGE";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_OUTGOING_DAMAGE: return "OVERHEAD_ALERT_OUTGOING_DAMAGE";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_DISABLE_RESIST: return "OVERHEAD_ALERT_DISABLE_RESIST";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_DEATH: return "OVERHEAD_ALERT_DEATH";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_BLOCKED: return "OVERHEAD_ALERT_BLOCKED";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_ITEM_RECEIVED: return "OVERHEAD_ALERT_ITEM_RECEIVED";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_SHARD: return "OVERHEAD_ALERT_SHARD";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_DEADLY_BLOW: return "OVERHEAD_ALERT_DEADLY_BLOW";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_FORCE_MISS: return "OVERHEAD_ALERT_FORCE_MISS";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_AEGIS: return "OVERHEAD_ALERT_AEGIS";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_DISPEL: return "OVERHEAD_ALERT_DISPEL";
    case DOTA_OVERHEAD_ALERT::OVERHEAD_ALERT_BONUS_PURE_DAMAGE: return "OVERHEAD_ALERT_BONUS_PURE_DAMAGE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_POSITION_CATEGORY v) noexcept {
    switch (v) {
    case DOTA_POSITION_CATEGORY::DOTA_POSITION_NONE: return "DOTA_POSITION_NONE";
    case DOTA_POSITION_CATEGORY::DOTA_POSITION_BOTTOM_LANE: return "DOTA_POSITION_BOTTOM_LANE";
    case DOTA_POSITION_CATEGORY::DOTA_POSITION_MID_LANE: return "DOTA_POSITION_MID_LANE";
    case DOTA_POSITION_CATEGORY::DOTA_POSITION_TOP_LANE: return "DOTA_POSITION_TOP_LANE";
    case DOTA_POSITION_CATEGORY::DOTA_POSITION_RADIANT_JUNGLE: return "DOTA_POSITION_RADIANT_JUNGLE";
    case DOTA_POSITION_CATEGORY::DOTA_POSITION_DIRE_JUNGLE: return "DOTA_POSITION_DIRE_JUNGLE";
    case DOTA_POSITION_CATEGORY::DOTA_POSITION_RADIANT_ANCIENTS: return "DOTA_POSITION_RADIANT_ANCIENTS";
    case DOTA_POSITION_CATEGORY::DOTA_POSITION_DIRE_ANCIENTS: return "DOTA_POSITION_DIRE_ANCIENTS";
    case DOTA_POSITION_CATEGORY::DOTA_POSITION_RADIANT_SECRET_SHOP: return "DOTA_POSITION_RADIANT_SECRET_SHOP";
    case DOTA_POSITION_CATEGORY::DOTA_POSITION_DIRE_SECRET_SHOP: return "DOTA_POSITION_DIRE_SECRET_SHOP";
    case DOTA_POSITION_CATEGORY::DOTA_POSITION_RIVER: return "DOTA_POSITION_RIVER";
    case DOTA_POSITION_CATEGORY::DOTA_POSITION_ROSHAN_PIT: return "DOTA_POSITION_ROSHAN_PIT";
    case DOTA_POSITION_CATEGORY::DOTA_POSITION_RADIANT_BASE: return "DOTA_POSITION_RADIANT_BASE";
    case DOTA_POSITION_CATEGORY::DOTA_POSITION_DIRE_BASE: return "DOTA_POSITION_DIRE_BASE";
    case DOTA_POSITION_CATEGORY::DOTA_POSITION_FOUNTAIN: return "DOTA_POSITION_FOUNTAIN";
    case DOTA_POSITION_CATEGORY::DOTA_POSITION_OTHER: return "DOTA_POSITION_OTHER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_PURGE_FLAGS v) noexcept {
    switch (v) {
    case DOTA_PURGE_FLAGS::DOTA_PURGE_FLAG_NONE: return "DOTA_PURGE_FLAG_NONE";
    case DOTA_PURGE_FLAGS::DOTA_PURGE_FLAG_REMOVE_BUFFS: return "DOTA_PURGE_FLAG_REMOVE_BUFFS";
    case DOTA_PURGE_FLAGS::DOTA_PURGE_FLAG_REMOVE_DEBUFFS: return "DOTA_PURGE_FLAG_REMOVE_DEBUFFS";
    case DOTA_PURGE_FLAGS::DOTA_PURGE_FLAG_REMOVE_STUNS: return "DOTA_PURGE_FLAG_REMOVE_STUNS";
    case DOTA_PURGE_FLAGS::DOTA_PURGE_FLAG_REMOVE_EXCEPTIONS: return "DOTA_PURGE_FLAG_REMOVE_EXCEPTIONS";
    case DOTA_PURGE_FLAGS::DOTA_PURGE_FLAG_REMOVE_THIS_FRAME_ONLY: return "DOTA_PURGE_FLAG_REMOVE_THIS_FRAME_ONLY";
    case DOTA_PURGE_FLAGS::DOTA_PURGE_FLAG_REMOVE_UNPURGABLE: return "DOTA_PURGE_FLAG_REMOVE_UNPURGABLE";
    case DOTA_PURGE_FLAGS::DOTA_PURGE_FLAG_STRONG_DISPEL: return "DOTA_PURGE_FLAG_STRONG_DISPEL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_PlayerDraftState v) noexcept {
    switch (v) {
    case DOTA_PlayerDraftState::DOTA_PLAYERDRAFT_STATE_INACTIVE: return "DOTA_PLAYERDRAFT_STATE_INACTIVE";
    case DOTA_PlayerDraftState::DOTA_PLAYERDRAFT_STATE_INTRO: return "DOTA_PLAYERDRAFT_STATE_INTRO";
    case DOTA_PlayerDraftState::DOTA_PLAYERDRAFT_STATE_DRAFT: return "DOTA_PLAYERDRAFT_STATE_DRAFT";
    case DOTA_PlayerDraftState::DOTA_PLAYERDRAFT_STATE_OUTRO: return "DOTA_PLAYERDRAFT_STATE_OUTRO";
    case DOTA_PlayerDraftState::DOTA_PLAYERDRAFT_STATE_COUNT: return "DOTA_PLAYERDRAFT_STATE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_REPLAY_STATE_EVENT v) noexcept {
    switch (v) {
    case DOTA_REPLAY_STATE_EVENT::DOTA_REPLAY_STATE_EVENT_GAME_START: return "DOTA_REPLAY_STATE_EVENT_GAME_START";
    case DOTA_REPLAY_STATE_EVENT::DOTA_REPLAY_STATE_EVENT_STARTING_HORN: return "DOTA_REPLAY_STATE_EVENT_STARTING_HORN";
    case DOTA_REPLAY_STATE_EVENT::DOTA_REPLAY_STATE_EVENT_FIRST_BLOOD: return "DOTA_REPLAY_STATE_EVENT_FIRST_BLOOD";
    case DOTA_REPLAY_STATE_EVENT::DOTA_REPLAY_STATE_EVENT_SHOWCASE: return "DOTA_REPLAY_STATE_EVENT_SHOWCASE";
    case DOTA_REPLAY_STATE_EVENT::DOTA_REPLAY_STATE_EVENT_POST_GAME: return "DOTA_REPLAY_STATE_EVENT_POST_GAME";
    case DOTA_REPLAY_STATE_EVENT::DOTA_REPLAY_STATE_EVENT_WAIT_FOR_MAP: return "DOTA_REPLAY_STATE_EVENT_WAIT_FOR_MAP";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_ROSHAN_PHASE v) noexcept {
    switch (v) {
    case DOTA_ROSHAN_PHASE::k_SRSP_ROSHAN_ALIVE: return "k_SRSP_ROSHAN_ALIVE";
    case DOTA_ROSHAN_PHASE::k_SRSP_ROSHAN_BASE_TIMER: return "k_SRSP_ROSHAN_BASE_TIMER";
    case DOTA_ROSHAN_PHASE::k_SRSP_ROSHAN_VISIBLE_TIMER: return "k_SRSP_ROSHAN_VISIBLE_TIMER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_RUNES v) noexcept {
    switch (v) {
    case DOTA_RUNES::DOTA_RUNE_INVALID: return "DOTA_RUNE_INVALID";
    case DOTA_RUNES::DOTA_RUNE_DOUBLEDAMAGE: return "DOTA_RUNE_DOUBLEDAMAGE";
    case DOTA_RUNES::DOTA_RUNE_HASTE: return "DOTA_RUNE_HASTE";
    case DOTA_RUNES::DOTA_RUNE_ILLUSION: return "DOTA_RUNE_ILLUSION";
    case DOTA_RUNES::DOTA_RUNE_INVISIBILITY: return "DOTA_RUNE_INVISIBILITY";
    case DOTA_RUNES::DOTA_RUNE_REGENERATION: return "DOTA_RUNE_REGENERATION";
    case DOTA_RUNES::DOTA_RUNE_BOUNTY: return "DOTA_RUNE_BOUNTY";
    case DOTA_RUNES::DOTA_RUNE_ARCANE: return "DOTA_RUNE_ARCANE";
    case DOTA_RUNES::DOTA_RUNE_WATER: return "DOTA_RUNE_WATER";
    case DOTA_RUNES::DOTA_RUNE_XP: return "DOTA_RUNE_XP";
    case DOTA_RUNES::DOTA_RUNE_SHIELD: return "DOTA_RUNE_SHIELD";
    case DOTA_RUNES::DOTA_RUNE_COUNT: return "DOTA_RUNE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_SHOP_CATEGORY v) noexcept {
    switch (v) {
    case DOTA_SHOP_CATEGORY::DOTA_SHOP_CATEGORY_NONE: return "DOTA_SHOP_CATEGORY_NONE";
    case DOTA_SHOP_CATEGORY::DOTA_SHOP_CATEGORY_CONSUMABLES: return "DOTA_SHOP_CATEGORY_CONSUMABLES";
    case DOTA_SHOP_CATEGORY::DOTA_SHOP_CATEGORY_ATTRIBUTES: return "DOTA_SHOP_CATEGORY_ATTRIBUTES";
    case DOTA_SHOP_CATEGORY::DOTA_SHOP_CATEGORY_WEAPONS_ARMOR: return "DOTA_SHOP_CATEGORY_WEAPONS_ARMOR";
    case DOTA_SHOP_CATEGORY::DOTA_SHOP_CATEGORY_MISC: return "DOTA_SHOP_CATEGORY_MISC";
    case DOTA_SHOP_CATEGORY::DOTA_SHOP_CATEGORY_BASICS: return "DOTA_SHOP_CATEGORY_BASICS";
    case DOTA_SHOP_CATEGORY::DOTA_SHOP_CATEGORY_SUPPORT: return "DOTA_SHOP_CATEGORY_SUPPORT";
    case DOTA_SHOP_CATEGORY::DOTA_SHOP_CATEGORY_MAGICS: return "DOTA_SHOP_CATEGORY_MAGICS";
    case DOTA_SHOP_CATEGORY::DOTA_SHOP_CATEGORY_WEAPONS: return "DOTA_SHOP_CATEGORY_WEAPONS";
    case DOTA_SHOP_CATEGORY::DOTA_SHOP_CATEGORY_DEFENSE: return "DOTA_SHOP_CATEGORY_DEFENSE";
    case DOTA_SHOP_CATEGORY::DOTA_SHOP_CATEGORY_ARTIFACTS: return "DOTA_SHOP_CATEGORY_ARTIFACTS";
    case DOTA_SHOP_CATEGORY::DOTA_SHOP_CATEGORY_SIDE_SHOP_PAGE_1: return "DOTA_SHOP_CATEGORY_SIDE_SHOP_PAGE_1";
    case DOTA_SHOP_CATEGORY::DOTA_SHOP_CATEGORY_SIDE_SHOP_PAGE_2: return "DOTA_SHOP_CATEGORY_SIDE_SHOP_PAGE_2";
    case DOTA_SHOP_CATEGORY::DOTA_SHOP_CATEGORY_SECRET_SHOP: return "DOTA_SHOP_CATEGORY_SECRET_SHOP";
    case DOTA_SHOP_CATEGORY::DOTA_SHOP_CATEGORY_RECOMMENDED_ITEMS: return "DOTA_SHOP_CATEGORY_RECOMMENDED_ITEMS";
    case DOTA_SHOP_CATEGORY::DOTA_SHOP_CATEGORY_SEARCH_RESULTS: return "DOTA_SHOP_CATEGORY_SEARCH_RESULTS";
    case DOTA_SHOP_CATEGORY::NUM_SHOP_CATEGORIES: return "NUM_SHOP_CATEGORIES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_SHOP_TYPE v) noexcept {
    switch (v) {
    case DOTA_SHOP_TYPE::DOTA_SHOP_HOME: return "DOTA_SHOP_HOME";
    case DOTA_SHOP_TYPE::DOTA_SHOP_SIDE: return "DOTA_SHOP_SIDE";
    case DOTA_SHOP_TYPE::DOTA_SHOP_SECRET: return "DOTA_SHOP_SECRET";
    case DOTA_SHOP_TYPE::DOTA_SHOP_GROUND: return "DOTA_SHOP_GROUND";
    case DOTA_SHOP_TYPE::DOTA_SHOP_SIDE2: return "DOTA_SHOP_SIDE2";
    case DOTA_SHOP_TYPE::DOTA_SHOP_SECRET2: return "DOTA_SHOP_SECRET2";
    case DOTA_SHOP_TYPE::DOTA_SHOP_CUSTOM: return "DOTA_SHOP_CUSTOM";
    case DOTA_SHOP_TYPE::DOTA_SHOP_NEUTRALS: return "DOTA_SHOP_NEUTRALS";
    case DOTA_SHOP_TYPE::DOTA_SHOP_NONE: return "DOTA_SHOP_NONE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_ThreatLevel v) noexcept {
    switch (v) {
    case DOTA_ThreatLevel::DOTA_THREATLEVEL_Ultra: return "DOTA_THREATLEVEL_Ultra";
    case DOTA_ThreatLevel::DOTA_THREATLEVEL_High: return "DOTA_THREATLEVEL_High";
    case DOTA_ThreatLevel::DOTA_THREATLEVEL_Medium: return "DOTA_THREATLEVEL_Medium";
    case DOTA_ThreatLevel::DOTA_THREATLEVEL_Low: return "DOTA_THREATLEVEL_Low";
    case DOTA_ThreatLevel::DOTA_THREATLEVEL_None: return "DOTA_THREATLEVEL_None";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_TournamentEvents v) noexcept {
    switch (v) {
    case DOTA_TournamentEvents::TE_FIRST_BLOOD: return "TE_FIRST_BLOOD";
    case DOTA_TournamentEvents::TE_GAME_END: return "TE_GAME_END";
    case DOTA_TournamentEvents::TE_MULTI_KILL: return "TE_MULTI_KILL";
    case DOTA_TournamentEvents::TE_HERO_DENY: return "TE_HERO_DENY";
    case DOTA_TournamentEvents::TE_AEGIS_DENY: return "TE_AEGIS_DENY";
    case DOTA_TournamentEvents::TE_AEGIS_STOLEN: return "TE_AEGIS_STOLEN";
    case DOTA_TournamentEvents::TE_GODLIKE: return "TE_GODLIKE";
    case DOTA_TournamentEvents::TE_COURIER_KILL: return "TE_COURIER_KILL";
    case DOTA_TournamentEvents::TE_ECHOSLAM: return "TE_ECHOSLAM";
    case DOTA_TournamentEvents::TE_RAPIER: return "TE_RAPIER";
    case DOTA_TournamentEvents::TE_EARLY_ROSHAN: return "TE_EARLY_ROSHAN";
    case DOTA_TournamentEvents::TE_BLACK_HOLE: return "TE_BLACK_HOLE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_UNIT_TARGET_FLAGS v) noexcept {
    switch (v) {
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_NONE: return "DOTA_UNIT_TARGET_FLAG_NONE";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_RANGED_ONLY: return "DOTA_UNIT_TARGET_FLAG_RANGED_ONLY";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_MELEE_ONLY: return "DOTA_UNIT_TARGET_FLAG_MELEE_ONLY";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_DEAD: return "DOTA_UNIT_TARGET_FLAG_DEAD";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_MAGIC_IMMUNE_ENEMIES: return "DOTA_UNIT_TARGET_FLAG_MAGIC_IMMUNE_ENEMIES";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_NOT_MAGIC_IMMUNE_ALLIES: return "DOTA_UNIT_TARGET_FLAG_NOT_MAGIC_IMMUNE_ALLIES";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_INVULNERABLE: return "DOTA_UNIT_TARGET_FLAG_INVULNERABLE";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_FOW_VISIBLE: return "DOTA_UNIT_TARGET_FLAG_FOW_VISIBLE";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_NO_INVIS: return "DOTA_UNIT_TARGET_FLAG_NO_INVIS";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_NOT_ANCIENTS: return "DOTA_UNIT_TARGET_FLAG_NOT_ANCIENTS";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_PLAYER_CONTROLLED: return "DOTA_UNIT_TARGET_FLAG_PLAYER_CONTROLLED";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_NOT_DOMINATED: return "DOTA_UNIT_TARGET_FLAG_NOT_DOMINATED";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_NOT_SUMMONED: return "DOTA_UNIT_TARGET_FLAG_NOT_SUMMONED";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_NOT_ILLUSIONS: return "DOTA_UNIT_TARGET_FLAG_NOT_ILLUSIONS";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_NOT_ATTACK_IMMUNE: return "DOTA_UNIT_TARGET_FLAG_NOT_ATTACK_IMMUNE";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_MANA_ONLY: return "DOTA_UNIT_TARGET_FLAG_MANA_ONLY";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_CHECK_DISABLE_HELP: return "DOTA_UNIT_TARGET_FLAG_CHECK_DISABLE_HELP";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_NOT_CREEP_HERO: return "DOTA_UNIT_TARGET_FLAG_NOT_CREEP_HERO";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_OUT_OF_WORLD: return "DOTA_UNIT_TARGET_FLAG_OUT_OF_WORLD";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_NOT_NIGHTMARED: return "DOTA_UNIT_TARGET_FLAG_NOT_NIGHTMARED";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_PREFER_ENEMIES: return "DOTA_UNIT_TARGET_FLAG_PREFER_ENEMIES";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_RESPECT_OBSTRUCTIONS: return "DOTA_UNIT_TARGET_FLAG_RESPECT_OBSTRUCTIONS";
    case DOTA_UNIT_TARGET_FLAGS::DOTA_UNIT_TARGET_FLAG_CAN_BE_SEEN: return "DOTA_UNIT_TARGET_FLAG_CAN_BE_SEEN";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_UNIT_TARGET_TEAM v) noexcept {
    switch (v) {
    case DOTA_UNIT_TARGET_TEAM::DOTA_UNIT_TARGET_TEAM_NONE: return "DOTA_UNIT_TARGET_TEAM_NONE";
    case DOTA_UNIT_TARGET_TEAM::DOTA_UNIT_TARGET_TEAM_FRIENDLY: return "DOTA_UNIT_TARGET_TEAM_FRIENDLY";
    case DOTA_UNIT_TARGET_TEAM::DOTA_UNIT_TARGET_TEAM_ENEMY: return "DOTA_UNIT_TARGET_TEAM_ENEMY";
    case DOTA_UNIT_TARGET_TEAM::DOTA_UNIT_TARGET_TEAM_CUSTOM: return "DOTA_UNIT_TARGET_TEAM_CUSTOM";
    case DOTA_UNIT_TARGET_TEAM::DOTA_UNIT_TARGET_TEAM_BOTH: return "DOTA_UNIT_TARGET_TEAM_BOTH";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_UNIT_TARGET_TYPE v) noexcept {
    switch (v) {
    case DOTA_UNIT_TARGET_TYPE::DOTA_UNIT_TARGET_NONE: return "DOTA_UNIT_TARGET_NONE";
    case DOTA_UNIT_TARGET_TYPE::DOTA_UNIT_TARGET_HERO: return "DOTA_UNIT_TARGET_HERO";
    case DOTA_UNIT_TARGET_TYPE::DOTA_UNIT_TARGET_CREEP: return "DOTA_UNIT_TARGET_CREEP";
    case DOTA_UNIT_TARGET_TYPE::DOTA_UNIT_TARGET_BUILDING: return "DOTA_UNIT_TARGET_BUILDING";
    case DOTA_UNIT_TARGET_TYPE::DOTA_UNIT_TARGET_COURIER: return "DOTA_UNIT_TARGET_COURIER";
    case DOTA_UNIT_TARGET_TYPE::DOTA_UNIT_TARGET_OTHER: return "DOTA_UNIT_TARGET_OTHER";
    case DOTA_UNIT_TARGET_TYPE::DOTA_UNIT_TARGET_TREE: return "DOTA_UNIT_TARGET_TREE";
    case DOTA_UNIT_TARGET_TYPE::DOTA_UNIT_TARGET_CUSTOM: return "DOTA_UNIT_TARGET_CUSTOM";
    case DOTA_UNIT_TARGET_TYPE::DOTA_UNIT_TARGET_SELF: return "DOTA_UNIT_TARGET_SELF";
    case DOTA_UNIT_TARGET_TYPE::DOTA_UNIT_TARGET_BASIC: return "DOTA_UNIT_TARGET_BASIC";
    case DOTA_UNIT_TARGET_TYPE::DOTA_UNIT_TARGET_ALL: return "DOTA_UNIT_TARGET_ALL";
    case DOTA_UNIT_TARGET_TYPE::DOTA_UNIT_TARGET_HEROES_AND_CREEPS: return "DOTA_UNIT_TARGET_HEROES_AND_CREEPS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DamageCategory_t v) noexcept {
    switch (v) {
    case DamageCategory_t::DOTA_DAMAGE_CATEGORY_SPELL: return "DOTA_DAMAGE_CATEGORY_SPELL";
    case DamageCategory_t::DOTA_DAMAGE_CATEGORY_ATTACK: return "DOTA_DAMAGE_CATEGORY_ATTACK";
    case DamageCategory_t::DOTA_DAMAGE_CATEGORY_BARRIER: return "DOTA_DAMAGE_CATEGORY_BARRIER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DamageOptions_t v) noexcept {
    switch (v) {
    case DamageOptions_t::DAMAGE_NO: return "DAMAGE_NO";
    case DamageOptions_t::DAMAGE_EVENTS_ONLY: return "DAMAGE_EVENTS_ONLY";
    case DamageOptions_t::DAMAGE_YES: return "DAMAGE_YES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DamageTypes_t v) noexcept {
    switch (v) {
    case DamageTypes_t::DMG_GENERIC: return "DMG_GENERIC";
    case DamageTypes_t::DMG_CRUSH: return "DMG_CRUSH";
    case DamageTypes_t::DMG_BULLET: return "DMG_BULLET";
    case DamageTypes_t::DMG_SLASH: return "DMG_SLASH";
    case DamageTypes_t::DMG_BURN: return "DMG_BURN";
    case DamageTypes_t::DMG_VEHICLE: return "DMG_VEHICLE";
    case DamageTypes_t::DMG_FALL: return "DMG_FALL";
    case DamageTypes_t::DMG_BLAST: return "DMG_BLAST";
    case DamageTypes_t::DMG_CLUB: return "DMG_CLUB";
    case DamageTypes_t::DMG_SHOCK: return "DMG_SHOCK";
    case DamageTypes_t::DMG_SONIC: return "DMG_SONIC";
    case DamageTypes_t::DMG_ENERGYBEAM: return "DMG_ENERGYBEAM";
    case DamageTypes_t::DMG_BUCKSHOT: return "DMG_BUCKSHOT";
    case DamageTypes_t::DMG_BLAST_SURFACE: return "DMG_BLAST_SURFACE";
    case DamageTypes_t::DMG_DISSOLVE: return "DMG_DISSOLVE";
    case DamageTypes_t::DMG_DROWN: return "DMG_DROWN";
    case DamageTypes_t::DMG_POISON: return "DMG_POISON";
    case DamageTypes_t::DMG_RADIATION: return "DMG_RADIATION";
    case DamageTypes_t::DMG_DROWNRECOVER: return "DMG_DROWNRECOVER";
    case DamageTypes_t::DMG_ACID: return "DMG_ACID";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DebugOverlayBits_t v) noexcept {
    switch (v) {
    case DebugOverlayBits_t::OVERLAY_TEXT_BIT: return "OVERLAY_TEXT_BIT";
    case DebugOverlayBits_t::OVERLAY_NAME_BIT: return "OVERLAY_NAME_BIT";
    case DebugOverlayBits_t::OVERLAY_BBOX_BIT: return "OVERLAY_BBOX_BIT";
    case DebugOverlayBits_t::OVERLAY_PIVOT_BIT: return "OVERLAY_PIVOT_BIT";
    case DebugOverlayBits_t::OVERLAY_MESSAGE_BIT: return "OVERLAY_MESSAGE_BIT";
    case DebugOverlayBits_t::OVERLAY_ABSBOX_BIT: return "OVERLAY_ABSBOX_BIT";
    case DebugOverlayBits_t::OVERLAY_RBOX_BIT: return "OVERLAY_RBOX_BIT";
    case DebugOverlayBits_t::OVERLAY_SHOW_BLOCKSLOS: return "OVERLAY_SHOW_BLOCKSLOS";
    case DebugOverlayBits_t::OVERLAY_ATTACHMENTS_BIT: return "OVERLAY_ATTACHMENTS_BIT";
    case DebugOverlayBits_t::OVERLAY_INTERPOLATED_ATTACHMENTS_BIT: return "OVERLAY_INTERPOLATED_ATTACHMENTS_BIT";
    case DebugOverlayBits_t::OVERLAY_INTERPOLATED_PIVOT_BIT: return "OVERLAY_INTERPOLATED_PIVOT_BIT";
    case DebugOverlayBits_t::OVERLAY_SKELETON_BIT: return "OVERLAY_SKELETON_BIT";
    case DebugOverlayBits_t::OVERLAY_INTERPOLATED_SKELETON_BIT: return "OVERLAY_INTERPOLATED_SKELETON_BIT";
    case DebugOverlayBits_t::OVERLAY_TRIGGER_BOUNDS_BIT: return "OVERLAY_TRIGGER_BOUNDS_BIT";
    case DebugOverlayBits_t::OVERLAY_HITBOX_BIT: return "OVERLAY_HITBOX_BIT";
    case DebugOverlayBits_t::OVERLAY_INTERPOLATED_HITBOX_BIT: return "OVERLAY_INTERPOLATED_HITBOX_BIT";
    case DebugOverlayBits_t::OVERLAY_AUTOAIM_BIT: return "OVERLAY_AUTOAIM_BIT";
    case DebugOverlayBits_t::OVERLAY_NPC_SELECTED_BIT: return "OVERLAY_NPC_SELECTED_BIT";
    case DebugOverlayBits_t::OVERLAY_JOINT_INFO_BIT: return "OVERLAY_JOINT_INFO_BIT";
    case DebugOverlayBits_t::OVERLAY_NPC_ROUTE_BIT: return "OVERLAY_NPC_ROUTE_BIT";
    case DebugOverlayBits_t::OVERLAY_VISIBILITY_TRACES_BIT: return "OVERLAY_VISIBILITY_TRACES_BIT";
    case DebugOverlayBits_t::OVERLAY_NPC_ENEMIES_BIT: return "OVERLAY_NPC_ENEMIES_BIT";
    case DebugOverlayBits_t::OVERLAY_NPC_CONDITIONS_BIT: return "OVERLAY_NPC_CONDITIONS_BIT";
    case DebugOverlayBits_t::OVERLAY_NPC_COMBAT_BIT: return "OVERLAY_NPC_COMBAT_BIT";
    case DebugOverlayBits_t::OVERLAY_NPC_TASK_BIT: return "OVERLAY_NPC_TASK_BIT";
    case DebugOverlayBits_t::OVERLAY_NPC_BODYLOCATIONS: return "OVERLAY_NPC_BODYLOCATIONS";
    case DebugOverlayBits_t::OVERLAY_NPC_VIEWCONE_BIT: return "OVERLAY_NPC_VIEWCONE_BIT";
    case DebugOverlayBits_t::OVERLAY_NPC_KILL_BIT: return "OVERLAY_NPC_KILL_BIT";
    case DebugOverlayBits_t::OVERLAY_BUDDHA_MODE: return "OVERLAY_BUDDHA_MODE";
    case DebugOverlayBits_t::OVERLAY_NPC_STEERING_REGULATIONS: return "OVERLAY_NPC_STEERING_REGULATIONS";
    case DebugOverlayBits_t::OVERLAY_NPC_TASK_TEXT_BIT: return "OVERLAY_NPC_TASK_TEXT_BIT";
    case DebugOverlayBits_t::OVERLAY_PROP_DEBUG: return "OVERLAY_PROP_DEBUG";
    case DebugOverlayBits_t::OVERLAY_NPC_RELATION_BIT: return "OVERLAY_NPC_RELATION_BIT";
    case DebugOverlayBits_t::OVERLAY_VIEWOFFSET: return "OVERLAY_VIEWOFFSET";
    case DebugOverlayBits_t::OVERLAY_VCOLLIDE_WIREFRAME_BIT: return "OVERLAY_VCOLLIDE_WIREFRAME_BIT";
    case DebugOverlayBits_t::OVERLAY_NPC_SCRIPTED_COMMANDS_BIT: return "OVERLAY_NPC_SCRIPTED_COMMANDS_BIT";
    case DebugOverlayBits_t::OVERLAY_ACTORNAME_BIT: return "OVERLAY_ACTORNAME_BIT";
    case DebugOverlayBits_t::OVERLAY_NPC_CONDITIONS_TEXT_BIT: return "OVERLAY_NPC_CONDITIONS_TEXT_BIT";
    case DebugOverlayBits_t::OVERLAY_NPC_ABILITY_RANGE_DEBUG_BIT: return "OVERLAY_NPC_ABILITY_RANGE_DEBUG_BIT";
    case DebugOverlayBits_t::OVERLAY_MINIMAL_TEXT: return "OVERLAY_MINIMAL_TEXT";
    case DebugOverlayBits_t::OVERLAY_NPC_GOD_MODE: return "OVERLAY_NPC_GOD_MODE";
    case DebugOverlayBits_t::OVERLAY_NPC_ANIM_AI_HANDSHAKES_BIT: return "OVERLAY_NPC_ANIM_AI_HANDSHAKES_BIT";
    case DebugOverlayBits_t::OVERLAY_NPC_PATH_QUERIES_BIT: return "OVERLAY_NPC_PATH_QUERIES_BIT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DecalFlags_t v) noexcept {
    switch (v) {
    case DecalFlags_t::eNone: return "eNone";
    case DecalFlags_t::eCannotClear: return "eCannotClear";
    case DecalFlags_t::eDecalProjectToBackfaces: return "eDecalProjectToBackfaces";
    case DecalFlags_t::eAll: return "eAll";
    case DecalFlags_t::eAllButCannotClear: return "eAllButCannotClear";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DestructiblePartDestructionDeathBehavior_t v) noexcept {
    switch (v) {
    case DestructiblePartDestructionDeathBehavior_t::eDoNotKill: return "eDoNotKill";
    case DestructiblePartDestructionDeathBehavior_t::eKill: return "eKill";
    case DestructiblePartDestructionDeathBehavior_t::eGib: return "eGib";
    case DestructiblePartDestructionDeathBehavior_t::eRemove: return "eRemove";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DirectionAlongSimplePath_t v) noexcept {
    switch (v) {
    case DirectionAlongSimplePath_t::None: return "None";
    case DirectionAlongSimplePath_t::TGoesUp: return "TGoesUp";
    case DirectionAlongSimplePath_t::TGoesDown: return "TGoesDown";
    }
    return std::string_view{};
}
constexpr std::string_view Name(Disposition_t v) noexcept {
    switch (v) {
    case Disposition_t::D_ER: return "D_ER";
    case Disposition_t::D_HT: return "D_HT";
    case Disposition_t::D_FR: return "D_FR";
    case Disposition_t::D_LI: return "D_LI";
    case Disposition_t::D_NU: return "D_NU";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DoorState_t v) noexcept {
    switch (v) {
    case DoorState_t::DOOR_STATE_CLOSED: return "DOOR_STATE_CLOSED";
    case DoorState_t::DOOR_STATE_OPENING: return "DOOR_STATE_OPENING";
    case DoorState_t::DOOR_STATE_OPEN: return "DOOR_STATE_OPEN";
    case DoorState_t::DOOR_STATE_CLOSING: return "DOOR_STATE_CLOSING";
    case DoorState_t::DOOR_STATE_AJAR: return "DOOR_STATE_AJAR";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DotaDefaultUIElement_t v) noexcept {
    switch (v) {
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_INVALID: return "DOTA_DEFAULT_UI_INVALID";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_TOP_TIMEOFDAY: return "DOTA_DEFAULT_UI_TOP_TIMEOFDAY";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_TOP_HEROES: return "DOTA_DEFAULT_UI_TOP_HEROES";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_FLYOUT_SCOREBOARD: return "DOTA_DEFAULT_UI_FLYOUT_SCOREBOARD";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_ACTION_PANEL: return "DOTA_DEFAULT_UI_ACTION_PANEL";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_ACTION_MINIMAP: return "DOTA_DEFAULT_UI_ACTION_MINIMAP";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_INVENTORY_PANEL: return "DOTA_DEFAULT_UI_INVENTORY_PANEL";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_INVENTORY_SHOP: return "DOTA_DEFAULT_UI_INVENTORY_SHOP";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_INVENTORY_ITEMS: return "DOTA_DEFAULT_UI_INVENTORY_ITEMS";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_INVENTORY_QUICKBUY: return "DOTA_DEFAULT_UI_INVENTORY_QUICKBUY";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_INVENTORY_COURIER: return "DOTA_DEFAULT_UI_INVENTORY_COURIER";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_INVENTORY_PROTECT: return "DOTA_DEFAULT_UI_INVENTORY_PROTECT";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_INVENTORY_GOLD: return "DOTA_DEFAULT_UI_INVENTORY_GOLD";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_SHOP_SUGGESTEDITEMS: return "DOTA_DEFAULT_UI_SHOP_SUGGESTEDITEMS";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_SHOP_COMMONITEMS: return "DOTA_DEFAULT_UI_SHOP_COMMONITEMS";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_HERO_SELECTION_TEAMS: return "DOTA_DEFAULT_UI_HERO_SELECTION_TEAMS";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_HERO_SELECTION_GAME_NAME: return "DOTA_DEFAULT_UI_HERO_SELECTION_GAME_NAME";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_HERO_SELECTION_CLOCK: return "DOTA_DEFAULT_UI_HERO_SELECTION_CLOCK";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_HERO_SELECTION_HEADER: return "DOTA_DEFAULT_UI_HERO_SELECTION_HEADER";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_TOP_MENU_BUTTONS: return "DOTA_DEFAULT_UI_TOP_MENU_BUTTONS";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_TOP_BAR_BACKGROUND: return "DOTA_DEFAULT_UI_TOP_BAR_BACKGROUND";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_TOP_BAR_RADIANT_TEAM: return "DOTA_DEFAULT_UI_TOP_BAR_RADIANT_TEAM";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_TOP_BAR_DIRE_TEAM: return "DOTA_DEFAULT_UI_TOP_BAR_DIRE_TEAM";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_TOP_BAR_SCORE: return "DOTA_DEFAULT_UI_TOP_BAR_SCORE";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_ENDGAME: return "DOTA_DEFAULT_UI_ENDGAME";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_ENDGAME_CHAT: return "DOTA_DEFAULT_UI_ENDGAME_CHAT";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_QUICK_STATS: return "DOTA_DEFAULT_UI_QUICK_STATS";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_PREGAME_STRATEGYUI: return "DOTA_DEFAULT_UI_PREGAME_STRATEGYUI";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_KILLCAM: return "DOTA_DEFAULT_UI_KILLCAM";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_FIGHT_RECAP: return "DOTA_DEFAULT_UI_FIGHT_RECAP";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_TOP_BAR: return "DOTA_DEFAULT_UI_TOP_BAR";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_CUSTOMUI_BEHIND_HUD_ELEMENTS: return "DOTA_DEFAULT_UI_CUSTOMUI_BEHIND_HUD_ELEMENTS";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_AGHANIMS_STATUS: return "DOTA_DEFAULT_UI_AGHANIMS_STATUS";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_PREGAME_HERO_SELECTION: return "DOTA_DEFAULT_UI_PREGAME_HERO_SELECTION";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_INVENTORY_NEUTRAL_CRAFT: return "DOTA_DEFAULT_UI_INVENTORY_NEUTRAL_CRAFT";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_INVENTORY_NEUTRAL_SLOT: return "DOTA_DEFAULT_UI_INVENTORY_NEUTRAL_SLOT";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_INVENTORY_TPSCROLL: return "DOTA_DEFAULT_UI_INVENTORY_TPSCROLL";
    case DotaDefaultUIElement_t::DOTA_DEFAULT_UI_ELEMENT_COUNT: return "DOTA_DEFAULT_UI_ELEMENT_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DotaGestureSlot_t v) noexcept {
    switch (v) {
    case DotaGestureSlot_t::GESTURE_SLOT_NONE: return "GESTURE_SLOT_NONE";
    case DotaGestureSlot_t::GESTURE_SLOT_ATTACK: return "GESTURE_SLOT_ATTACK";
    case DotaGestureSlot_t::GESTURE_SLOT_ABILITY: return "GESTURE_SLOT_ABILITY";
    case DotaGestureSlot_t::GESTURE_SLOT_OVERRIDE: return "GESTURE_SLOT_OVERRIDE";
    case DotaGestureSlot_t::GESTURE_SLOT_CUSTOM: return "GESTURE_SLOT_CUSTOM";
    case DotaGestureSlot_t::GESTURE_SLOT_CUSTOM2: return "GESTURE_SLOT_CUSTOM2";
    case DotaGestureSlot_t::GESTURE_SLOT_CUSTOM3: return "GESTURE_SLOT_CUSTOM3";
    case DotaGestureSlot_t::GESTURE_SLOT_CONSTANT: return "GESTURE_SLOT_CONSTANT";
    case DotaGestureSlot_t::GESTURE_SLOT_TAUNT: return "GESTURE_SLOT_TAUNT";
    case DotaGestureSlot_t::GESTURE_SLOT_ABSOLUTE: return "GESTURE_SLOT_ABSOLUTE";
    case DotaGestureSlot_t::GESTURE_SLOT_COUNT: return "GESTURE_SLOT_COUNT";
    case DotaGestureSlot_t::GESTURE_SLOT_STOLEN_ABILITY_BIT: return "GESTURE_SLOT_STOLEN_ABILITY_BIT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DotaPseudoRandomType v) noexcept {
    switch (v) {
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_NONE: return "DOTA_PSEUDO_RANDOM_NONE";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_MAGNUS_SHARD: return "DOTA_PSEUDO_RANDOM_MAGNUS_SHARD";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_PHANTOMASSASSIN_CRIT: return "DOTA_PSEUDO_RANDOM_PHANTOMASSASSIN_CRIT";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_PHANTOMASSASSIN_DAGGER: return "DOTA_PSEUDO_RANDOM_PHANTOMASSASSIN_DAGGER";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_PHANTOMLANCER_JUXTAPOSE: return "DOTA_PSEUDO_RANDOM_PHANTOMLANCER_JUXTAPOSE";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_TINY_CRAGGY: return "DOTA_PSEUDO_RANDOM_TINY_CRAGGY";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_COLD_REBUKE: return "DOTA_PSEUDO_RANDOM_COLD_REBUKE";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_WOLF_CRIT: return "DOTA_PSEUDO_RANDOM_WOLF_CRIT";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_AXE_HELIX: return "DOTA_PSEUDO_RANDOM_AXE_HELIX";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_AXE_HELIX_ATTACK: return "DOTA_PSEUDO_RANDOM_AXE_HELIX_ATTACK";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_LEGION_MOMENT: return "DOTA_PSEUDO_RANDOM_LEGION_MOMENT";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_SLARDAR_BASH: return "DOTA_PSEUDO_RANDOM_SLARDAR_BASH";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_OD_ESSENCE: return "DOTA_PSEUDO_RANDOM_OD_ESSENCE";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_DROW_MARKSMANSHIP: return "DOTA_PSEUDO_RANDOM_DROW_MARKSMANSHIP";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_OGRE_MAGI_FIREBLAST: return "DOTA_PSEUDO_RANDOM_OGRE_MAGI_FIREBLAST";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_OGRE_ITEM_MULTICAST: return "DOTA_PSEUDO_RANDOM_OGRE_ITEM_MULTICAST";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_SPIRITBREAKER_GREATERBASH: return "DOTA_PSEUDO_RANDOM_SPIRITBREAKER_GREATERBASH";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_LONE_DRUID_ENTANGLE: return "DOTA_PSEUDO_RANDOM_LONE_DRUID_ENTANGLE";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_FACELESS_BASH: return "DOTA_PSEUDO_RANDOM_FACELESS_BASH";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_FACELESS_EVADE_SPELL: return "DOTA_PSEUDO_RANDOM_FACELESS_EVADE_SPELL";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_FACELESS_EVADE_ATTACK: return "DOTA_PSEUDO_RANDOM_FACELESS_EVADE_ATTACK";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_FACELESS_VOID_BACKTRACK: return "DOTA_PSEUDO_RANDOM_FACELESS_VOID_BACKTRACK";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_BREWMASTER_CRIT: return "DOTA_PSEUDO_RANDOM_BREWMASTER_CRIT";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_BREWMASTER_CINDER_BREW: return "DOTA_PSEUDO_RANDOM_BREWMASTER_CINDER_BREW";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_SNIPER_HEADSHOT: return "DOTA_PSEUDO_RANDOM_SNIPER_HEADSHOT";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ATOS: return "DOTA_PSEUDO_RANDOM_ATOS";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_JUGG_CRIT: return "DOTA_PSEUDO_RANDOM_JUGG_CRIT";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_DAZZLE_SCEPTER: return "DOTA_PSEUDO_RANDOM_DAZZLE_SCEPTER";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_CHAOS_CRIT: return "DOTA_PSEUDO_RANDOM_CHAOS_CRIT";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_LYCAN_CRIT: return "DOTA_PSEUDO_RANDOM_LYCAN_CRIT";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_TUSK_CRIT: return "DOTA_PSEUDO_RANDOM_TUSK_CRIT";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_CM_FREEZING_FIELD: return "DOTA_PSEUDO_RANDOM_CM_FREEZING_FIELD";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_GENERIC_BASHER: return "DOTA_PSEUDO_RANDOM_GENERIC_BASHER";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_SKELETONKING_CRIT: return "DOTA_PSEUDO_RANDOM_SKELETONKING_CRIT";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_SKELETONKING_CRIT_MORTAL: return "DOTA_PSEUDO_RANDOM_SKELETONKING_CRIT_MORTAL";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_GREATERCRIT: return "DOTA_PSEUDO_RANDOM_ITEM_GREATERCRIT";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_LESSERCRIT: return "DOTA_PSEUDO_RANDOM_ITEM_LESSERCRIT";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_BASHER: return "DOTA_PSEUDO_RANDOM_ITEM_BASHER";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_SOLAR_CREST: return "DOTA_PSEUDO_RANDOM_ITEM_SOLAR_CREST";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_JAVELIN_ACCURACY: return "DOTA_PSEUDO_RANDOM_ITEM_JAVELIN_ACCURACY";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_TRIDENT: return "DOTA_PSEUDO_RANDOM_ITEM_TRIDENT";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_ABYSSAL: return "DOTA_PSEUDO_RANDOM_ITEM_ABYSSAL";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_ABYSSAL_BLOCK: return "DOTA_PSEUDO_RANDOM_ITEM_ABYSSAL_BLOCK";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_STOUT: return "DOTA_PSEUDO_RANDOM_ITEM_STOUT";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_VANGUARD: return "DOTA_PSEUDO_RANDOM_ITEM_VANGUARD";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_CRIMSON_GUARD: return "DOTA_PSEUDO_RANDOM_ITEM_CRIMSON_GUARD";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_PMS: return "DOTA_PSEUDO_RANDOM_ITEM_PMS";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_HALBRED_MAIM: return "DOTA_PSEUDO_RANDOM_ITEM_HALBRED_MAIM";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_SANGEYASHA_MAIM: return "DOTA_PSEUDO_RANDOM_ITEM_SANGEYASHA_MAIM";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_SANGEKAYA_MAIM: return "DOTA_PSEUDO_RANDOM_ITEM_SANGEKAYA_MAIM";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_SANGE_MAIM: return "DOTA_PSEUDO_RANDOM_ITEM_SANGE_MAIM";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_BUTTERFLY: return "DOTA_PSEUDO_RANDOM_ITEM_BUTTERFLY";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_MAELSTROM: return "DOTA_PSEUDO_RANDOM_ITEM_MAELSTROM";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_MJOLLNIR: return "DOTA_PSEUDO_RANDOM_ITEM_MJOLLNIR";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_MJOLLNIR_STATIC: return "DOTA_PSEUDO_RANDOM_ITEM_MJOLLNIR_STATIC";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_MKB: return "DOTA_PSEUDO_RANDOM_ITEM_MKB";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_SILVER_EDGE: return "DOTA_PSEUDO_RANDOM_ITEM_SILVER_EDGE";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ITEM_NAGINATA: return "DOTA_PSEUDO_RANDOM_ITEM_NAGINATA";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_TROLL_BASH: return "DOTA_PSEUDO_RANDOM_TROLL_BASH";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_RIKI_SMOKE_SCREEN: return "DOTA_PSEUDO_RANDOM_RIKI_SMOKE_SCREEN";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_CHAOS_DOUBLE_CRIT: return "DOTA_PSEUDO_RANDOM_CHAOS_DOUBLE_CRIT";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_CHAOS_TRIPLE_CRIT: return "DOTA_PSEUDO_RANDOM_CHAOS_TRIPLE_CRIT";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_GENERIC_EVASION: return "DOTA_PSEUDO_RANDOM_GENERIC_EVASION";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_GENERIC_HEIGHT_MISS: return "DOTA_PSEUDO_RANDOM_GENERIC_HEIGHT_MISS";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_GENERIC_MISS: return "DOTA_PSEUDO_RANDOM_GENERIC_MISS";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_ARMADILLO_HEARTPIERCER: return "DOTA_PSEUDO_RANDOM_ARMADILLO_HEARTPIERCER";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_MARS_SHIELD: return "DOTA_PSEUDO_RANDOM_MARS_SHIELD";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_CHAOS_KNIGHT_INNATE_REFUND: return "DOTA_PSEUDO_RANDOM_CHAOS_KNIGHT_INNATE_REFUND";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_NEUTRAL_DROP_TIER1: return "DOTA_PSEUDO_RANDOM_NEUTRAL_DROP_TIER1";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_NEUTRAL_DROP_TIER2: return "DOTA_PSEUDO_RANDOM_NEUTRAL_DROP_TIER2";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_NEUTRAL_DROP_TIER3: return "DOTA_PSEUDO_RANDOM_NEUTRAL_DROP_TIER3";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_NEUTRAL_DROP_TIER4: return "DOTA_PSEUDO_RANDOM_NEUTRAL_DROP_TIER4";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_NEUTRAL_DROP_TIER5: return "DOTA_PSEUDO_RANDOM_NEUTRAL_DROP_TIER5";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_MARS_BULWARK: return "DOTA_PSEUDO_RANDOM_MARS_BULWARK";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_MUERTA_GUNSLINGER: return "DOTA_PSEUDO_RANDOM_MUERTA_GUNSLINGER";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_TROLL_FERVOR_SHARD: return "DOTA_PSEUDO_RANDOM_TROLL_FERVOR_SHARD";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_SNAPFIRE_GLANCING: return "DOTA_PSEUDO_RANDOM_SNAPFIRE_GLANCING";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_PANGOLIER_PARRY: return "DOTA_PSEUDO_RANDOM_PANGOLIER_PARRY";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_HOODWINK_REDIRECT: return "DOTA_PSEUDO_RANDOM_HOODWINK_REDIRECT";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_KEZ_SAI: return "DOTA_PSEUDO_RANDOM_KEZ_SAI";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_CHAOS_KNIGHT_HAVOC: return "DOTA_PSEUDO_RANDOM_CHAOS_KNIGHT_HAVOC";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_LARGO_FROGSTOMP: return "DOTA_PSEUDO_RANDOM_LARGO_FROGSTOMP";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_NAGA_RIPTIDE: return "DOTA_PSEUDO_RANDOM_NAGA_RIPTIDE";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_CUSTOM_GENERIC: return "DOTA_PSEUDO_RANDOM_CUSTOM_GENERIC";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_CUSTOM_GAME_1: return "DOTA_PSEUDO_RANDOM_CUSTOM_GAME_1";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_CUSTOM_GAME_2: return "DOTA_PSEUDO_RANDOM_CUSTOM_GAME_2";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_CUSTOM_GAME_3: return "DOTA_PSEUDO_RANDOM_CUSTOM_GAME_3";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_CUSTOM_GAME_4: return "DOTA_PSEUDO_RANDOM_CUSTOM_GAME_4";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_CUSTOM_GAME_5: return "DOTA_PSEUDO_RANDOM_CUSTOM_GAME_5";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_CUSTOM_GAME_6: return "DOTA_PSEUDO_RANDOM_CUSTOM_GAME_6";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_CUSTOM_GAME_7: return "DOTA_PSEUDO_RANDOM_CUSTOM_GAME_7";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_CUSTOM_GAME_8: return "DOTA_PSEUDO_RANDOM_CUSTOM_GAME_8";
    case DotaPseudoRandomType::DOTA_PSEUDO_RANDOM_CUSTOM_GAME_9: return "DOTA_PSEUDO_RANDOM_CUSTOM_GAME_9";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EBadgeType v) noexcept {
    switch (v) {
    case EBadgeType::k_EBadgeType_Invalid: return "k_EBadgeType_Invalid";
    case EBadgeType::k_EBadgeType_TI7_Midweek: return "k_EBadgeType_TI7_Midweek";
    case EBadgeType::k_EBadgeType_TI7_Finals: return "k_EBadgeType_TI7_Finals";
    case EBadgeType::k_EBadgeType_TI7_AllEvent: return "k_EBadgeType_TI7_AllEvent";
    case EBadgeType::k_EBadgeType_TI8_Midweek: return "k_EBadgeType_TI8_Midweek";
    case EBadgeType::k_EBadgeType_TI8_Finals: return "k_EBadgeType_TI8_Finals";
    case EBadgeType::k_EBadgeType_TI8_AllEvent: return "k_EBadgeType_TI8_AllEvent";
    case EBadgeType::k_EBadgeType_TI10: return "k_EBadgeType_TI10";
    case EBadgeType::k_EBadgeType_TI11_PlayoffsDay1: return "k_EBadgeType_TI11_PlayoffsDay1";
    case EBadgeType::k_EBadgeType_TI11_PlayoffsDay2: return "k_EBadgeType_TI11_PlayoffsDay2";
    case EBadgeType::k_EBadgeType_TI11_PlayoffsDay3: return "k_EBadgeType_TI11_PlayoffsDay3";
    case EBadgeType::k_EBadgeType_TI11_PlayoffsDay4: return "k_EBadgeType_TI11_PlayoffsDay4";
    case EBadgeType::k_EBadgeType_TI11_FinalsWeekend: return "k_EBadgeType_TI11_FinalsWeekend";
    case EBadgeType::k_EBadgeType_TI12_PlayoffsDay1: return "k_EBadgeType_TI12_PlayoffsDay1";
    case EBadgeType::k_EBadgeType_TI12_PlayoffsDay2: return "k_EBadgeType_TI12_PlayoffsDay2";
    case EBadgeType::k_EBadgeType_TI12_PlayoffsDay3: return "k_EBadgeType_TI12_PlayoffsDay3";
    case EBadgeType::k_EBadgeType_TI12_FinalsWeekend: return "k_EBadgeType_TI12_FinalsWeekend";
    case EBadgeType::k_EBadgeType_TI12_Special: return "k_EBadgeType_TI12_Special";
    case EBadgeType::k_EBadgeType_TI13_FinalsDay1: return "k_EBadgeType_TI13_FinalsDay1";
    case EBadgeType::k_EBadgeType_TI13_FinalsDay2: return "k_EBadgeType_TI13_FinalsDay2";
    case EBadgeType::k_EBadgeType_TI13_FinalsDay3: return "k_EBadgeType_TI13_FinalsDay3";
    case EBadgeType::k_EBadgeType_TI13_Special: return "k_EBadgeType_TI13_Special";
    case EBadgeType::k_EBadgeType_TI14_FinalsDay1: return "k_EBadgeType_TI14_FinalsDay1";
    case EBadgeType::k_EBadgeType_TI14_FinalsDay2: return "k_EBadgeType_TI14_FinalsDay2";
    case EBadgeType::k_EBadgeType_TI14_FinalsDay3: return "k_EBadgeType_TI14_FinalsDay3";
    case EBadgeType::k_EBadgeType_TI14_FinalsDay4: return "k_EBadgeType_TI14_FinalsDay4";
    case EBadgeType::k_EBadgeType_TI14_Special: return "k_EBadgeType_TI14_Special";
    case EBadgeType::k_EBadgeType_TI15_FinalsDay1: return "k_EBadgeType_TI15_FinalsDay1";
    case EBadgeType::k_EBadgeType_TI15_FinalsDay2: return "k_EBadgeType_TI15_FinalsDay2";
    case EBadgeType::k_EBadgeType_TI15_FinalsDay3: return "k_EBadgeType_TI15_FinalsDay3";
    case EBadgeType::k_EBadgeType_TI15_FinalsDay4: return "k_EBadgeType_TI15_FinalsDay4";
    case EBadgeType::k_EBadgeType_TI15_Special: return "k_EBadgeType_TI15_Special";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EBaseClientMessages v) noexcept {
    switch (v) {
    case EBaseClientMessages::CM_CustomGameEvent: return "CM_CustomGameEvent";
    case EBaseClientMessages::CM_CustomGameEventBounce: return "CM_CustomGameEventBounce";
    case EBaseClientMessages::CM_ClientUIEvent: return "CM_ClientUIEvent";
    case EBaseClientMessages::CM_DevPaletteVisibilityChanged: return "CM_DevPaletteVisibilityChanged";
    case EBaseClientMessages::CM_WorldUIControllerHasPanelChanged: return "CM_WorldUIControllerHasPanelChanged";
    case EBaseClientMessages::CM_RotateAnchor: return "CM_RotateAnchor";
    case EBaseClientMessages::CM_MAX_BASE: return "CM_MAX_BASE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EBaseEntityMessages v) noexcept {
    switch (v) {
    case EBaseEntityMessages::EM_PlayJingle: return "EM_PlayJingle";
    case EBaseEntityMessages::EM_ScreenOverlay: return "EM_ScreenOverlay";
    case EBaseEntityMessages::EM_PropagateForce: return "EM_PropagateForce";
    case EBaseEntityMessages::EM_DoSpark: return "EM_DoSpark";
    case EBaseEntityMessages::EM_FixAngle: return "EM_FixAngle";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EBaseGameEvents v) noexcept {
    switch (v) {
    case EBaseGameEvents::GE_VDebugGameSessionIDEvent: return "GE_VDebugGameSessionIDEvent";
    case EBaseGameEvents::GE_PlaceDecalEvent: return "GE_PlaceDecalEvent";
    case EBaseGameEvents::GE_ClearWorldDecalsEvent: return "GE_ClearWorldDecalsEvent";
    case EBaseGameEvents::GE_ClearEntityDecalsEvent: return "GE_ClearEntityDecalsEvent";
    case EBaseGameEvents::GE_ClearDecalsForEntityEvent: return "GE_ClearDecalsForEntityEvent";
    case EBaseGameEvents::GE_Source1LegacyGameEventList: return "GE_Source1LegacyGameEventList";
    case EBaseGameEvents::GE_Source1LegacyListenEvents: return "GE_Source1LegacyListenEvents";
    case EBaseGameEvents::GE_Source1LegacyGameEvent: return "GE_Source1LegacyGameEvent";
    case EBaseGameEvents::GE_SosStartSoundEvent: return "GE_SosStartSoundEvent";
    case EBaseGameEvents::GE_SosStopSoundEvent: return "GE_SosStopSoundEvent";
    case EBaseGameEvents::GE_SosSetSoundEventParams: return "GE_SosSetSoundEventParams";
    case EBaseGameEvents::GE_SosSetLibraryStackFields: return "GE_SosSetLibraryStackFields";
    case EBaseGameEvents::GE_SosStopSoundEventHash: return "GE_SosStopSoundEventHash";
    case EBaseGameEvents::GE_ClothStiffenAnimEvent: return "GE_ClothStiffenAnimEvent";
    case EBaseGameEvents::GE_ClothEffectAnimEvent: return "GE_ClothEffectAnimEvent";
    case EBaseGameEvents::GE_MoveWorldDecalsEvent: return "GE_MoveWorldDecalsEvent";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EBasePredictionEvents v) noexcept {
    switch (v) {
    case EBasePredictionEvents::BPE_StringCommand: return "BPE_StringCommand";
    case EBasePredictionEvents::BPE_Teleport: return "BPE_Teleport";
    case EBasePredictionEvents::BPE_Diagnostic: return "BPE_Diagnostic";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EBaseUserMessages v) noexcept {
    switch (v) {
    case EBaseUserMessages::UM_AchievementEvent: return "UM_AchievementEvent";
    case EBaseUserMessages::UM_CurrentTimescale: return "UM_CurrentTimescale";
    case EBaseUserMessages::UM_DesiredTimescale: return "UM_DesiredTimescale";
    case EBaseUserMessages::UM_Fade: return "UM_Fade";
    case EBaseUserMessages::UM_GameTitle: return "UM_GameTitle";
    case EBaseUserMessages::UM_HudMsg: return "UM_HudMsg";
    case EBaseUserMessages::UM_HudText: return "UM_HudText";
    case EBaseUserMessages::UM_ColoredText: return "UM_ColoredText";
    case EBaseUserMessages::UM_RequestState: return "UM_RequestState";
    case EBaseUserMessages::UM_ResetHUD: return "UM_ResetHUD";
    case EBaseUserMessages::UM_Rumble: return "UM_Rumble";
    case EBaseUserMessages::UM_SayText: return "UM_SayText";
    case EBaseUserMessages::UM_SayText2: return "UM_SayText2";
    case EBaseUserMessages::UM_SayTextChannel: return "UM_SayTextChannel";
    case EBaseUserMessages::UM_Shake: return "UM_Shake";
    case EBaseUserMessages::UM_ShakeDir: return "UM_ShakeDir";
    case EBaseUserMessages::UM_WaterShake: return "UM_WaterShake";
    case EBaseUserMessages::UM_TextMsg: return "UM_TextMsg";
    case EBaseUserMessages::UM_ScreenTilt: return "UM_ScreenTilt";
    case EBaseUserMessages::UM_VoiceMask: return "UM_VoiceMask";
    case EBaseUserMessages::UM_SendAudio: return "UM_SendAudio";
    case EBaseUserMessages::UM_ItemPickup: return "UM_ItemPickup";
    case EBaseUserMessages::UM_AmmoDenied: return "UM_AmmoDenied";
    case EBaseUserMessages::UM_ShowMenu: return "UM_ShowMenu";
    case EBaseUserMessages::UM_CreditsMsg: return "UM_CreditsMsg";
    case EBaseUserMessages::UM_CloseCaptionPlaceholder: return "UM_CloseCaptionPlaceholder";
    case EBaseUserMessages::UM_CameraTransition: return "UM_CameraTransition";
    case EBaseUserMessages::UM_AudioParameter: return "UM_AudioParameter";
    case EBaseUserMessages::UM_ParticleManager: return "UM_ParticleManager";
    case EBaseUserMessages::UM_HudError: return "UM_HudError";
    case EBaseUserMessages::UM_CustomGameEvent: return "UM_CustomGameEvent";
    case EBaseUserMessages::UM_AnimGraphUpdate: return "UM_AnimGraphUpdate";
    case EBaseUserMessages::UM_HapticsManagerPulse: return "UM_HapticsManagerPulse";
    case EBaseUserMessages::UM_HapticsManagerEffect: return "UM_HapticsManagerEffect";
    case EBaseUserMessages::UM_UpdateCssClasses: return "UM_UpdateCssClasses";
    case EBaseUserMessages::UM_ServerFrameTime: return "UM_ServerFrameTime";
    case EBaseUserMessages::UM_LagCompensationError: return "UM_LagCompensationError";
    case EBaseUserMessages::UM_RequestDllStatus: return "UM_RequestDllStatus";
    case EBaseUserMessages::UM_RequestUtilAction: return "UM_RequestUtilAction";
    case EBaseUserMessages::UM_UtilActionResponse: return "UM_UtilActionResponse";
    case EBaseUserMessages::UM_DllStatusResponse: return "UM_DllStatusResponse";
    case EBaseUserMessages::UM_RequestInventory: return "UM_RequestInventory";
    case EBaseUserMessages::UM_InventoryResponse: return "UM_InventoryResponse";
    case EBaseUserMessages::UM_RequestDiagnostic: return "UM_RequestDiagnostic";
    case EBaseUserMessages::UM_DiagnosticResponse: return "UM_DiagnosticResponse";
    case EBaseUserMessages::UM_ExtraUserData: return "UM_ExtraUserData";
    case EBaseUserMessages::UM_NotifyResponseFound: return "UM_NotifyResponseFound";
    case EBaseUserMessages::UM_PlayResponseConditional: return "UM_PlayResponseConditional";
    case EBaseUserMessages::UM_UserSentBugBug: return "UM_UserSentBugBug";
    case EBaseUserMessages::UM_UsageReport: return "UM_UsageReport";
    case EBaseUserMessages::UM_RemoteServerCommand: return "UM_RemoteServerCommand";
    case EBaseUserMessages::UM_RemoteServerResponse: return "UM_RemoteServerResponse";
    case EBaseUserMessages::UM_EntitySpawnGroupChanged: return "UM_EntitySpawnGroupChanged";
    case EBaseUserMessages::UM_MAX_BASE: return "UM_MAX_BASE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EBroadcastTimelineEvent v) noexcept {
    switch (v) {
    case EBroadcastTimelineEvent::EBroadcastTimelineEvent_MatchStarted: return "EBroadcastTimelineEvent_MatchStarted";
    case EBroadcastTimelineEvent::EBroadcastTimelineEvent_GameStateChanged: return "EBroadcastTimelineEvent_GameStateChanged";
    case EBroadcastTimelineEvent::EBroadcastTimelineEvent_TowerDeath: return "EBroadcastTimelineEvent_TowerDeath";
    case EBroadcastTimelineEvent::EBroadcastTimelineEvent_BarracksDeath: return "EBroadcastTimelineEvent_BarracksDeath";
    case EBroadcastTimelineEvent::EBroadcastTimelineEvent_AncientDeath: return "EBroadcastTimelineEvent_AncientDeath";
    case EBroadcastTimelineEvent::EBroadcastTimelineEvent_RoshanDeath: return "EBroadcastTimelineEvent_RoshanDeath";
    case EBroadcastTimelineEvent::EBroadcastTimelineEvent_HeroDeath: return "EBroadcastTimelineEvent_HeroDeath";
    case EBroadcastTimelineEvent::EBroadcastTimelineEvent_TeamFight: return "EBroadcastTimelineEvent_TeamFight";
    case EBroadcastTimelineEvent::EBroadcastTimelineEvent_FirstBlood: return "EBroadcastTimelineEvent_FirstBlood";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ECandyShopUpgrade v) noexcept {
    switch (v) {
    case ECandyShopUpgrade::k_ECandyShopUpgradeInvalid: return "k_ECandyShopUpgradeInvalid";
    case ECandyShopUpgrade::k_ECandyShopUpgrade_InventorySize: return "k_ECandyShopUpgrade_InventorySize";
    case ECandyShopUpgrade::k_ECandyShopUpgrade_RewardShelf: return "k_ECandyShopUpgrade_RewardShelf";
    case ECandyShopUpgrade::k_ECandyShopUpgrade_ExtraExchangeRecipe: return "k_ECandyShopUpgrade_ExtraExchangeRecipe";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EChatSpecialPrivileges v) noexcept {
    switch (v) {
    case EChatSpecialPrivileges::k_EChatSpecialPrivileges_None: return "k_EChatSpecialPrivileges_None";
    case EChatSpecialPrivileges::k_EChatSpecialPrivileges_Moderator: return "k_EChatSpecialPrivileges_Moderator";
    case EChatSpecialPrivileges::k_EChatSpecialPrivileges_SuperModerator: return "k_EChatSpecialPrivileges_SuperModerator";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EClientUIEvent v) noexcept {
    switch (v) {
    case EClientUIEvent::EClientUIEvent_Invalid: return "EClientUIEvent_Invalid";
    case EClientUIEvent::EClientUIEvent_DialogFinished: return "EClientUIEvent_DialogFinished";
    case EClientUIEvent::EClientUIEvent_FireOutput: return "EClientUIEvent_FireOutput";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ECourierState v) noexcept {
    switch (v) {
    case ECourierState::k_eIdle: return "k_eIdle";
    case ECourierState::k_eAtShop: return "k_eAtShop";
    case ECourierState::k_eGoToShop: return "k_eGoToShop";
    case ECourierState::k_eGoToUnit: return "k_eGoToUnit";
    case ECourierState::k_eManual: return "k_eManual";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ECraftworksAuditAction v) noexcept {
    switch (v) {
    case ECraftworksAuditAction::k_eInvalid: return "k_eInvalid";
    case ECraftworksAuditAction::k_eRecipeCrafted: return "k_eRecipeCrafted";
    case ECraftworksAuditAction::k_eMatchRewards: return "k_eMatchRewards";
    case ECraftworksAuditAction::k_eMatchRewardsTurbo: return "k_eMatchRewardsTurbo";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ECreateAttackFlags v) noexcept {
    switch (v) {
    case ECreateAttackFlags::k_CreateAttackFlags_None: return "k_CreateAttackFlags_None";
    case ECreateAttackFlags::k_CreateAttackFlags_ProcessProcs: return "k_CreateAttackFlags_ProcessProcs";
    case ECreateAttackFlags::k_CreateAttackFlags_FakeAttack: return "k_CreateAttackFlags_FakeAttack";
    case ECreateAttackFlags::k_CreateAttackFlags_NeverMiss: return "k_CreateAttackFlags_NeverMiss";
    case ECreateAttackFlags::k_CreateAttackFlags_TriggeredAttack: return "k_CreateAttackFlags_TriggeredAttack";
    case ECreateAttackFlags::k_CreateAttackFlags_NoCrit: return "k_CreateAttackFlags_NoCrit";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ECrowdLevel v) noexcept {
    switch (v) {
    case ECrowdLevel::CROWD_NONE: return "CROWD_NONE";
    case ECrowdLevel::CROWD_LOW: return "CROWD_LOW";
    case ECrowdLevel::CROWD_MEDIUM: return "CROWD_MEDIUM";
    case ECrowdLevel::CROWD_HIGH: return "CROWD_HIGH";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ECustomGameInstallStatus v) noexcept {
    switch (v) {
    case ECustomGameInstallStatus::k_ECustomGameInstallStatus_Unknown: return "k_ECustomGameInstallStatus_Unknown";
    case ECustomGameInstallStatus::k_ECustomGameInstallStatus_Ready: return "k_ECustomGameInstallStatus_Ready";
    case ECustomGameInstallStatus::k_ECustomGameInstallStatus_Busy: return "k_ECustomGameInstallStatus_Busy";
    case ECustomGameInstallStatus::k_ECustomGameInstallStatus_FailedGeneric: return "k_ECustomGameInstallStatus_FailedGeneric";
    case ECustomGameInstallStatus::k_ECustomGameInstallStatus_FailedInternalError: return "k_ECustomGameInstallStatus_FailedInternalError";
    case ECustomGameInstallStatus::k_ECustomGameInstallStatus_RequestedTimestampTooOld: return "k_ECustomGameInstallStatus_RequestedTimestampTooOld";
    case ECustomGameInstallStatus::k_ECustomGameInstallStatus_RequestedTimestampTooNew: return "k_ECustomGameInstallStatus_RequestedTimestampTooNew";
    case ECustomGameInstallStatus::k_ECustomGameInstallStatus_CRCMismatch: return "k_ECustomGameInstallStatus_CRCMismatch";
    case ECustomGameInstallStatus::k_ECustomGameInstallStatus_FailedSteam: return "k_ECustomGameInstallStatus_FailedSteam";
    case ECustomGameInstallStatus::k_ECustomGameInstallStatus_FailedCanceled: return "k_ECustomGameInstallStatus_FailedCanceled";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ECustomGameWhitelistState v) noexcept {
    switch (v) {
    case ECustomGameWhitelistState::CUSTOM_GAME_WHITELIST_STATE_UNKNOWN: return "CUSTOM_GAME_WHITELIST_STATE_UNKNOWN";
    case ECustomGameWhitelistState::CUSTOM_GAME_WHITELIST_STATE_APPROVED: return "CUSTOM_GAME_WHITELIST_STATE_APPROVED";
    case ECustomGameWhitelistState::CUSTOM_GAME_WHITELIST_STATE_REJECTED: return "CUSTOM_GAME_WHITELIST_STATE_REJECTED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTAFacetColor v) noexcept {
    switch (v) {
    case EDOTAFacetColor::FACET_COLOR_RED: return "FACET_COLOR_RED";
    case EDOTAFacetColor::FACET_COLOR_YELLOW: return "FACET_COLOR_YELLOW";
    case EDOTAFacetColor::FACET_COLOR_GREEN: return "FACET_COLOR_GREEN";
    case EDOTAFacetColor::FACET_COLOR_BLUE: return "FACET_COLOR_BLUE";
    case EDOTAFacetColor::FACET_COLOR_PURPLE: return "FACET_COLOR_PURPLE";
    case EDOTAFacetColor::FACET_COLOR_GRAY: return "FACET_COLOR_GRAY";
    case EDOTAFacetColor::FACET_COLOR_COUNT: return "FACET_COLOR_COUNT";
    case EDOTAFacetColor::FACET_COLOR_INVALID: return "FACET_COLOR_INVALID";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTAFacetIcon v) noexcept {
    switch (v) {
    case EDOTAFacetIcon::FACET_ICON_AGHANIMS_SCEPTER: return "FACET_ICON_AGHANIMS_SCEPTER";
    case EDOTAFacetIcon::FACET_ICON_AGILITY: return "FACET_ICON_AGILITY";
    case EDOTAFacetIcon::FACET_ICON_AREA_OF_EFFECT: return "FACET_ICON_AREA_OF_EFFECT";
    case EDOTAFacetIcon::FACET_ICON_ARC_WARDEN: return "FACET_ICON_ARC_WARDEN";
    case EDOTAFacetIcon::FACET_ICON_ARC_WARDEN_ALT: return "FACET_ICON_ARC_WARDEN_ALT";
    case EDOTAFacetIcon::FACET_ICON_ARMOR: return "FACET_ICON_ARMOR";
    case EDOTAFacetIcon::FACET_ICON_ARMOR_BROKEN: return "FACET_ICON_ARMOR_BROKEN";
    case EDOTAFacetIcon::FACET_ICON_BARRIER: return "FACET_ICON_BARRIER";
    case EDOTAFacetIcon::FACET_ICON_BROKEN_CHAIN: return "FACET_ICON_BROKEN_CHAIN";
    case EDOTAFacetIcon::FACET_ICON_BRUSH: return "FACET_ICON_BRUSH";
    case EDOTAFacetIcon::FACET_ICON_BUBBLES: return "FACET_ICON_BUBBLES";
    case EDOTAFacetIcon::FACET_ICON_CHEN: return "FACET_ICON_CHEN";
    case EDOTAFacetIcon::FACET_ICON_CHICKEN: return "FACET_ICON_CHICKEN";
    case EDOTAFacetIcon::FACET_ICON_CHRONO_CUBE: return "FACET_ICON_CHRONO_CUBE";
    case EDOTAFacetIcon::FACET_ICON_COOLDOWN: return "FACET_ICON_COOLDOWN";
    case EDOTAFacetIcon::FACET_ICON_CREEP: return "FACET_ICON_CREEP";
    case EDOTAFacetIcon::FACET_ICON_CURVE_BALL: return "FACET_ICON_CURVE_BALL";
    case EDOTAFacetIcon::FACET_ICON_DAMAGE: return "FACET_ICON_DAMAGE";
    case EDOTAFacetIcon::FACET_ICON_DAWNBREAKER_HAMMER: return "FACET_ICON_DAWNBREAKER_HAMMER";
    case EDOTAFacetIcon::FACET_ICON_DEATH_WARD: return "FACET_ICON_DEATH_WARD";
    case EDOTAFacetIcon::FACET_ICON_DEBUFF: return "FACET_ICON_DEBUFF";
    case EDOTAFacetIcon::FACET_ICON_DOUBLE_BOUNCE: return "FACET_ICON_DOUBLE_BOUNCE";
    case EDOTAFacetIcon::FACET_ICON_DRAGON_FIRE: return "FACET_ICON_DRAGON_FIRE";
    case EDOTAFacetIcon::FACET_ICON_DRAGON_FROST: return "FACET_ICON_DRAGON_FROST";
    case EDOTAFacetIcon::FACET_ICON_DRAGON_POISON: return "FACET_ICON_DRAGON_POISON";
    case EDOTAFacetIcon::FACET_ICON_EMPOWER: return "FACET_ICON_EMPOWER";
    case EDOTAFacetIcon::FACET_ICON_EXECUTE: return "FACET_ICON_EXECUTE";
    case EDOTAFacetIcon::FACET_ICON_FENCE: return "FACET_ICON_FENCE";
    case EDOTAFacetIcon::FACET_ICON_FULL_HEART: return "FACET_ICON_FULL_HEART";
    case EDOTAFacetIcon::FACET_ICON_FIST: return "FACET_ICON_FIST";
    case EDOTAFacetIcon::FACET_ICON_FOCUS_FIRE: return "FACET_ICON_FOCUS_FIRE";
    case EDOTAFacetIcon::FACET_ICON_GOLD: return "FACET_ICON_GOLD";
    case EDOTAFacetIcon::FACET_ICON_GUITAR: return "FACET_ICON_GUITAR";
    case EDOTAFacetIcon::FACET_ICON_HEALING: return "FACET_ICON_HEALING";
    case EDOTAFacetIcon::FACET_ICON_ILLUSION: return "FACET_ICON_ILLUSION";
    case EDOTAFacetIcon::FACET_ICON_INTELLIGENCE: return "FACET_ICON_INTELLIGENCE";
    case EDOTAFacetIcon::FACET_ICON_INVOKER_QUAS: return "FACET_ICON_INVOKER_QUAS";
    case EDOTAFacetIcon::FACET_ICON_INVOKER_WEX: return "FACET_ICON_INVOKER_WEX";
    case EDOTAFacetIcon::FACET_ICON_INVOKER_EXORT: return "FACET_ICON_INVOKER_EXORT";
    case EDOTAFacetIcon::FACET_ICON_INVOKER_ACTIVE: return "FACET_ICON_INVOKER_ACTIVE";
    case EDOTAFacetIcon::FACET_ICON_INVOKER_PASSIVE: return "FACET_ICON_INVOKER_PASSIVE";
    case EDOTAFacetIcon::FACET_ICON_ITEM: return "FACET_ICON_ITEM";
    case EDOTAFacetIcon::FACET_ICON_KEZ: return "FACET_ICON_KEZ";
    case EDOTAFacetIcon::FACET_ICON_KEZ_FLUTTER: return "FACET_ICON_KEZ_FLUTTER";
    case EDOTAFacetIcon::FACET_ICON_KEZ_SHADOWHAWK: return "FACET_ICON_KEZ_SHADOWHAWK";
    case EDOTAFacetIcon::FACET_ICON_LIFESTEALER_RAGE: return "FACET_ICON_LIFESTEALER_RAGE";
    case EDOTAFacetIcon::FACET_ICON_MANA: return "FACET_ICON_MANA";
    case EDOTAFacetIcon::FACET_ICON_MOON: return "FACET_ICON_MOON";
    case EDOTAFacetIcon::FACET_ICON_MEAT: return "FACET_ICON_MEAT";
    case EDOTAFacetIcon::FACET_ICON_MOVEMENT: return "FACET_ICON_MOVEMENT";
    case EDOTAFacetIcon::FACET_ICON_MULTI_ARROW: return "FACET_ICON_MULTI_ARROW";
    case EDOTAFacetIcon::FACET_ICON_NO_VISION: return "FACET_ICON_NO_VISION";
    case EDOTAFacetIcon::FACET_ICON_NUKE: return "FACET_ICON_NUKE";
    case EDOTAFacetIcon::FACET_ICON_OGRE: return "FACET_ICON_OGRE";
    case EDOTAFacetIcon::FACET_ICON_OVERSHADOW: return "FACET_ICON_OVERSHADOW";
    case EDOTAFacetIcon::FACET_ICON_PHANTOM_ASS_DAGGER: return "FACET_ICON_PHANTOM_ASS_DAGGER";
    case EDOTAFacetIcon::FACET_ICON_PHANTOM_LANCE: return "FACET_ICON_PHANTOM_LANCE";
    case EDOTAFacetIcon::FACET_ICON_PIE: return "FACET_ICON_PIE";
    case EDOTAFacetIcon::FACET_ICON_PUDGE_HOOK: return "FACET_ICON_PUDGE_HOOK";
    case EDOTAFacetIcon::FACET_ICON_RANGE: return "FACET_ICON_RANGE";
    case EDOTAFacetIcon::FACET_ICON_RICOCHET: return "FACET_ICON_RICOCHET";
    case EDOTAFacetIcon::FACET_ICON_RNG: return "FACET_ICON_RNG";
    case EDOTAFacetIcon::FACET_ICON_RUNE: return "FACET_ICON_RUNE";
    case EDOTAFacetIcon::FACET_ICON_SIEGE: return "FACET_ICON_SIEGE";
    case EDOTAFacetIcon::FACET_ICON_SILENCER: return "FACET_ICON_SILENCER";
    case EDOTAFacetIcon::FACET_ICON_SKULL: return "FACET_ICON_SKULL";
    case EDOTAFacetIcon::FACET_ICON_SLOW: return "FACET_ICON_SLOW";
    case EDOTAFacetIcon::FACET_ICON_SNAKE: return "FACET_ICON_SNAKE";
    case EDOTAFacetIcon::FACET_ICON_SNOT: return "FACET_ICON_SNOT";
    case EDOTAFacetIcon::FACET_ICON_SNOWFLAKE: return "FACET_ICON_SNOWFLAKE";
    case EDOTAFacetIcon::FACET_ICON_SPECTRE: return "FACET_ICON_SPECTRE";
    case EDOTAFacetIcon::FACET_ICON_SPEED: return "FACET_ICON_SPEED";
    case EDOTAFacetIcon::FACET_ICON_SPINNING: return "FACET_ICON_SPINNING";
    case EDOTAFacetIcon::FACET_ICON_SPIRIT: return "FACET_ICON_SPIRIT";
    case EDOTAFacetIcon::FACET_ICON_STRENGTH: return "FACET_ICON_STRENGTH";
    case EDOTAFacetIcon::FACET_ICON_SUMMONS: return "FACET_ICON_SUMMONS";
    case EDOTAFacetIcon::FACET_ICON_SUN: return "FACET_ICON_SUN";
    case EDOTAFacetIcon::FACET_ICON_TELEPORT: return "FACET_ICON_TELEPORT";
    case EDOTAFacetIcon::FACET_ICON_TREE: return "FACET_ICON_TREE";
    case EDOTAFacetIcon::FACET_ICON_TOWER: return "FACET_ICON_TOWER";
    case EDOTAFacetIcon::FACET_ICON_TWIN_HEARTS: return "FACET_ICON_TWIN_HEARTS";
    case EDOTAFacetIcon::FACET_ICON_UNIQUE: return "FACET_ICON_UNIQUE";
    case EDOTAFacetIcon::FACET_ICON_VISION: return "FACET_ICON_VISION";
    case EDOTAFacetIcon::FACET_ICON_VORTEX_IN: return "FACET_ICON_VORTEX_IN";
    case EDOTAFacetIcon::FACET_ICON_VORTEX_OUT: return "FACET_ICON_VORTEX_OUT";
    case EDOTAFacetIcon::FACET_ICON_WEB: return "FACET_ICON_WEB";
    case EDOTAFacetIcon::FACET_ICON_WHOOPEE_CUSHION: return "FACET_ICON_WHOOPEE_CUSHION";
    case EDOTAFacetIcon::FACET_ICON_WOLF: return "FACET_ICON_WOLF";
    case EDOTAFacetIcon::FACET_ICON_XP: return "FACET_ICON_XP";
    case EDOTAFacetIcon::FACET_ICON_NONE: return "FACET_ICON_NONE";
    case EDOTAFacetIcon::FACET_ICON_COUNT: return "FACET_ICON_COUNT";
    case EDOTAFacetIcon::FACET_ICON_INVALID: return "FACET_ICON_INVALID";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTAGCMsg v) noexcept {
    switch (v) {
    case EDOTAGCMsg::k_EMsgGCDOTABase: return "k_EMsgGCDOTABase";
    case EDOTAGCMsg::k_EMsgGCGameMatchSignOut: return "k_EMsgGCGameMatchSignOut";
    case EDOTAGCMsg::k_EMsgGCGameMatchSignOutResponse: return "k_EMsgGCGameMatchSignOutResponse";
    case EDOTAGCMsg::k_EMsgGCJoinChatChannel: return "k_EMsgGCJoinChatChannel";
    case EDOTAGCMsg::k_EMsgGCJoinChatChannelResponse: return "k_EMsgGCJoinChatChannelResponse";
    case EDOTAGCMsg::k_EMsgGCOtherJoinedChannel: return "k_EMsgGCOtherJoinedChannel";
    case EDOTAGCMsg::k_EMsgGCOtherLeftChannel: return "k_EMsgGCOtherLeftChannel";
    case EDOTAGCMsg::k_EMsgServerToGCRequestStatus: return "k_EMsgServerToGCRequestStatus";
    case EDOTAGCMsg::k_EMsgGCStartFindingMatch: return "k_EMsgGCStartFindingMatch";
    case EDOTAGCMsg::k_EMsgGCConnectedPlayers: return "k_EMsgGCConnectedPlayers";
    case EDOTAGCMsg::k_EMsgGCAbandonCurrentGame: return "k_EMsgGCAbandonCurrentGame";
    case EDOTAGCMsg::k_EMsgGCStopFindingMatch: return "k_EMsgGCStopFindingMatch";
    case EDOTAGCMsg::k_EMsgGCPracticeLobbyCreate: return "k_EMsgGCPracticeLobbyCreate";
    case EDOTAGCMsg::k_EMsgGCPracticeLobbyLeave: return "k_EMsgGCPracticeLobbyLeave";
    case EDOTAGCMsg::k_EMsgGCPracticeLobbyLaunch: return "k_EMsgGCPracticeLobbyLaunch";
    case EDOTAGCMsg::k_EMsgGCPracticeLobbyList: return "k_EMsgGCPracticeLobbyList";
    case EDOTAGCMsg::k_EMsgGCPracticeLobbyListResponse: return "k_EMsgGCPracticeLobbyListResponse";
    case EDOTAGCMsg::k_EMsgGCPracticeLobbyJoin: return "k_EMsgGCPracticeLobbyJoin";
    case EDOTAGCMsg::k_EMsgGCPracticeLobbySetDetails: return "k_EMsgGCPracticeLobbySetDetails";
    case EDOTAGCMsg::k_EMsgGCPracticeLobbySetTeamSlot: return "k_EMsgGCPracticeLobbySetTeamSlot";
    case EDOTAGCMsg::k_EMsgGCInitialQuestionnaireResponse: return "k_EMsgGCInitialQuestionnaireResponse";
    case EDOTAGCMsg::k_EMsgGCPracticeLobbyResponse: return "k_EMsgGCPracticeLobbyResponse";
    case EDOTAGCMsg::k_EMsgGCBroadcastNotification: return "k_EMsgGCBroadcastNotification";
    case EDOTAGCMsg::k_EMsgGCLiveScoreboardUpdate: return "k_EMsgGCLiveScoreboardUpdate";
    case EDOTAGCMsg::k_EMsgGCRequestChatChannelList: return "k_EMsgGCRequestChatChannelList";
    case EDOTAGCMsg::k_EMsgGCRequestChatChannelListResponse: return "k_EMsgGCRequestChatChannelListResponse";
    case EDOTAGCMsg::k_EMsgGCReadyUp: return "k_EMsgGCReadyUp";
    case EDOTAGCMsg::k_EMsgGCKickedFromMatchmakingQueue: return "k_EMsgGCKickedFromMatchmakingQueue";
    case EDOTAGCMsg::k_EMsgGCLeaverDetected: return "k_EMsgGCLeaverDetected";
    case EDOTAGCMsg::k_EMsgGCSpectateFriendGame: return "k_EMsgGCSpectateFriendGame";
    case EDOTAGCMsg::k_EMsgGCSpectateFriendGameResponse: return "k_EMsgGCSpectateFriendGameResponse";
    case EDOTAGCMsg::k_EMsgGCReportsRemainingRequest: return "k_EMsgGCReportsRemainingRequest";
    case EDOTAGCMsg::k_EMsgGCReportsRemainingResponse: return "k_EMsgGCReportsRemainingResponse";
    case EDOTAGCMsg::k_EMsgGCSubmitPlayerReport: return "k_EMsgGCSubmitPlayerReport";
    case EDOTAGCMsg::k_EMsgGCSubmitPlayerReportResponse: return "k_EMsgGCSubmitPlayerReportResponse";
    case EDOTAGCMsg::k_EMsgGCPracticeLobbyKick: return "k_EMsgGCPracticeLobbyKick";
    case EDOTAGCMsg::k_EMsgGCSubmitPlayerReportV2: return "k_EMsgGCSubmitPlayerReportV2";
    case EDOTAGCMsg::k_EMsgGCSubmitPlayerReportResponseV2: return "k_EMsgGCSubmitPlayerReportResponseV2";
    case EDOTAGCMsg::k_EMsgGCRequestSaveGames: return "k_EMsgGCRequestSaveGames";
    case EDOTAGCMsg::k_EMsgGCRequestSaveGamesServer: return "k_EMsgGCRequestSaveGamesServer";
    case EDOTAGCMsg::k_EMsgGCRequestSaveGamesResponse: return "k_EMsgGCRequestSaveGamesResponse";
    case EDOTAGCMsg::k_EMsgGCLeaverDetectedResponse: return "k_EMsgGCLeaverDetectedResponse";
    case EDOTAGCMsg::k_EMsgGCPlayerFailedToConnect: return "k_EMsgGCPlayerFailedToConnect";
    case EDOTAGCMsg::k_EMsgGCGCToRelayConnect: return "k_EMsgGCGCToRelayConnect";
    case EDOTAGCMsg::k_EMsgGCGCToRelayConnectresponse: return "k_EMsgGCGCToRelayConnectresponse";
    case EDOTAGCMsg::k_EMsgGCWatchGame: return "k_EMsgGCWatchGame";
    case EDOTAGCMsg::k_EMsgGCWatchGameResponse: return "k_EMsgGCWatchGameResponse";
    case EDOTAGCMsg::k_EMsgGCBanStatusRequest: return "k_EMsgGCBanStatusRequest";
    case EDOTAGCMsg::k_EMsgGCBanStatusResponse: return "k_EMsgGCBanStatusResponse";
    case EDOTAGCMsg::k_EMsgGCMatchDetailsRequest: return "k_EMsgGCMatchDetailsRequest";
    case EDOTAGCMsg::k_EMsgGCMatchDetailsResponse: return "k_EMsgGCMatchDetailsResponse";
    case EDOTAGCMsg::k_EMsgGCCancelWatchGame: return "k_EMsgGCCancelWatchGame";
    case EDOTAGCMsg::k_EMsgGCPopup: return "k_EMsgGCPopup";
    case EDOTAGCMsg::k_EMsgGCFriendPracticeLobbyListRequest: return "k_EMsgGCFriendPracticeLobbyListRequest";
    case EDOTAGCMsg::k_EMsgGCFriendPracticeLobbyListResponse: return "k_EMsgGCFriendPracticeLobbyListResponse";
    case EDOTAGCMsg::k_EMsgGCPracticeLobbyJoinResponse: return "k_EMsgGCPracticeLobbyJoinResponse";
    case EDOTAGCMsg::k_EMsgGCCreateTeam: return "k_EMsgGCCreateTeam";
    case EDOTAGCMsg::k_EMsgGCCreateTeamResponse: return "k_EMsgGCCreateTeamResponse";
    case EDOTAGCMsg::k_EMsgGCTeamInvite_InviterToGC: return "k_EMsgGCTeamInvite_InviterToGC";
    case EDOTAGCMsg::k_EMsgGCTeamInvite_GCImmediateResponseToInviter: return "k_EMsgGCTeamInvite_GCImmediateResponseToInviter";
    case EDOTAGCMsg::k_EMsgGCTeamInvite_GCRequestToInvitee: return "k_EMsgGCTeamInvite_GCRequestToInvitee";
    case EDOTAGCMsg::k_EMsgGCTeamInvite_InviteeResponseToGC: return "k_EMsgGCTeamInvite_InviteeResponseToGC";
    case EDOTAGCMsg::k_EMsgGCTeamInvite_GCResponseToInviter: return "k_EMsgGCTeamInvite_GCResponseToInviter";
    case EDOTAGCMsg::k_EMsgGCTeamInvite_GCResponseToInvitee: return "k_EMsgGCTeamInvite_GCResponseToInvitee";
    case EDOTAGCMsg::k_EMsgGCKickTeamMember: return "k_EMsgGCKickTeamMember";
    case EDOTAGCMsg::k_EMsgGCKickTeamMemberResponse: return "k_EMsgGCKickTeamMemberResponse";
    case EDOTAGCMsg::k_EMsgGCLeaveTeam: return "k_EMsgGCLeaveTeam";
    case EDOTAGCMsg::k_EMsgGCLeaveTeamResponse: return "k_EMsgGCLeaveTeamResponse";
    case EDOTAGCMsg::k_EMsgGCApplyTeamToPracticeLobby: return "k_EMsgGCApplyTeamToPracticeLobby";
    case EDOTAGCMsg::k_EMsgGCTransferTeamAdmin: return "k_EMsgGCTransferTeamAdmin";
    case EDOTAGCMsg::k_EMsgGCPracticeLobbyJoinBroadcastChannel: return "k_EMsgGCPracticeLobbyJoinBroadcastChannel";
    case EDOTAGCMsg::k_EMsgGC_TournamentItemEvent: return "k_EMsgGC_TournamentItemEvent";
    case EDOTAGCMsg::k_EMsgGC_TournamentItemEventResponse: return "k_EMsgGC_TournamentItemEventResponse";
    case EDOTAGCMsg::k_EMsgTeamFanfare: return "k_EMsgTeamFanfare";
    case EDOTAGCMsg::k_EMsgResponseTeamFanfare: return "k_EMsgResponseTeamFanfare";
    case EDOTAGCMsg::k_EMsgGCEditTeamDetails: return "k_EMsgGCEditTeamDetails";
    case EDOTAGCMsg::k_EMsgGCEditTeamDetailsResponse: return "k_EMsgGCEditTeamDetailsResponse";
    case EDOTAGCMsg::k_EMsgGCReadyUpStatus: return "k_EMsgGCReadyUpStatus";
    case EDOTAGCMsg::k_EMsgGCToGCMatchCompleted: return "k_EMsgGCToGCMatchCompleted";
    case EDOTAGCMsg::k_EMsgGCBalancedShuffleLobby: return "k_EMsgGCBalancedShuffleLobby";
    case EDOTAGCMsg::k_EMsgGCMatchmakingStatsRequest: return "k_EMsgGCMatchmakingStatsRequest";
    case EDOTAGCMsg::k_EMsgGCMatchmakingStatsResponse: return "k_EMsgGCMatchmakingStatsResponse";
    case EDOTAGCMsg::k_EMsgGCBotGameCreate: return "k_EMsgGCBotGameCreate";
    case EDOTAGCMsg::k_EMsgGCSetMatchHistoryAccess: return "k_EMsgGCSetMatchHistoryAccess";
    case EDOTAGCMsg::k_EMsgGCSetMatchHistoryAccessResponse: return "k_EMsgGCSetMatchHistoryAccessResponse";
    case EDOTAGCMsg::k_EMsgUpgradeLeagueItem: return "k_EMsgUpgradeLeagueItem";
    case EDOTAGCMsg::k_EMsgUpgradeLeagueItemResponse: return "k_EMsgUpgradeLeagueItemResponse";
    case EDOTAGCMsg::k_EMsgGCWatchDownloadedReplay: return "k_EMsgGCWatchDownloadedReplay";
    case EDOTAGCMsg::k_EMsgClientsRejoinChatChannels: return "k_EMsgClientsRejoinChatChannels";
    case EDOTAGCMsg::k_EMsgGCToGCGetUserChatInfo: return "k_EMsgGCToGCGetUserChatInfo";
    case EDOTAGCMsg::k_EMsgGCToGCGetUserChatInfoResponse: return "k_EMsgGCToGCGetUserChatInfoResponse";
    case EDOTAGCMsg::k_EMsgGCToGCLeaveAllChatChannels: return "k_EMsgGCToGCLeaveAllChatChannels";
    case EDOTAGCMsg::k_EMsgGCToGCUpdateAccountChatBan: return "k_EMsgGCToGCUpdateAccountChatBan";
    case EDOTAGCMsg::k_EMsgGCToGCCanInviteUserToTeam: return "k_EMsgGCToGCCanInviteUserToTeam";
    case EDOTAGCMsg::k_EMsgGCToGCCanInviteUserToTeamResponse: return "k_EMsgGCToGCCanInviteUserToTeamResponse";
    case EDOTAGCMsg::k_EMsgGCToGCGetUserRank: return "k_EMsgGCToGCGetUserRank";
    case EDOTAGCMsg::k_EMsgGCToGCGetUserRankResponse: return "k_EMsgGCToGCGetUserRankResponse";
    case EDOTAGCMsg::k_EMsgGCToGCAdjustUserRank: return "k_EMsgGCToGCAdjustUserRank";
    case EDOTAGCMsg::k_EMsgGCToGCAdjustUserRankResponse: return "k_EMsgGCToGCAdjustUserRankResponse";
    case EDOTAGCMsg::k_EMsgGCToGCUpdateTeamStats: return "k_EMsgGCToGCUpdateTeamStats";
    case EDOTAGCMsg::k_EMsgGCToGCValidateTeam: return "k_EMsgGCToGCValidateTeam";
    case EDOTAGCMsg::k_EMsgGCToGCValidateTeamResponse: return "k_EMsgGCToGCValidateTeamResponse";
    case EDOTAGCMsg::k_EMsgGCToGCGetLeagueAdmin: return "k_EMsgGCToGCGetLeagueAdmin";
    case EDOTAGCMsg::k_EMsgGCToGCGetLeagueAdminResponse: return "k_EMsgGCToGCGetLeagueAdminResponse";
    case EDOTAGCMsg::k_EMsgGCLeaveChatChannel: return "k_EMsgGCLeaveChatChannel";
    case EDOTAGCMsg::k_EMsgGCChatMessage: return "k_EMsgGCChatMessage";
    case EDOTAGCMsg::k_EMsgGCGetHeroStandings: return "k_EMsgGCGetHeroStandings";
    case EDOTAGCMsg::k_EMsgGCGetHeroStandingsResponse: return "k_EMsgGCGetHeroStandingsResponse";
    case EDOTAGCMsg::k_EMsgGCItemEditorReservationsRequest: return "k_EMsgGCItemEditorReservationsRequest";
    case EDOTAGCMsg::k_EMsgGCItemEditorReservationsResponse: return "k_EMsgGCItemEditorReservationsResponse";
    case EDOTAGCMsg::k_EMsgGCItemEditorReserveItemDef: return "k_EMsgGCItemEditorReserveItemDef";
    case EDOTAGCMsg::k_EMsgGCItemEditorReserveItemDefResponse: return "k_EMsgGCItemEditorReserveItemDefResponse";
    case EDOTAGCMsg::k_EMsgGCItemEditorReleaseReservation: return "k_EMsgGCItemEditorReleaseReservation";
    case EDOTAGCMsg::k_EMsgGCItemEditorReleaseReservationResponse: return "k_EMsgGCItemEditorReleaseReservationResponse";
    case EDOTAGCMsg::k_EMsgGCFantasyLivePlayerStats: return "k_EMsgGCFantasyLivePlayerStats";
    case EDOTAGCMsg::k_EMsgGCFantasyFinalPlayerStats: return "k_EMsgGCFantasyFinalPlayerStats";
    case EDOTAGCMsg::k_EMsgGCFlipLobbyTeams: return "k_EMsgGCFlipLobbyTeams";
    case EDOTAGCMsg::k_EMsgGCToGCEvaluateReportedPlayer: return "k_EMsgGCToGCEvaluateReportedPlayer";
    case EDOTAGCMsg::k_EMsgGCToGCEvaluateReportedPlayerResponse: return "k_EMsgGCToGCEvaluateReportedPlayerResponse";
    case EDOTAGCMsg::k_EMsgGCToGCProcessPlayerReportForTarget: return "k_EMsgGCToGCProcessPlayerReportForTarget";
    case EDOTAGCMsg::k_EMsgGCToGCProcessReportSuccess: return "k_EMsgGCToGCProcessReportSuccess";
    case EDOTAGCMsg::k_EMsgGCNotifyAccountFlagsChange: return "k_EMsgGCNotifyAccountFlagsChange";
    case EDOTAGCMsg::k_EMsgGCSetProfilePrivacy: return "k_EMsgGCSetProfilePrivacy";
    case EDOTAGCMsg::k_EMsgGCSetProfilePrivacyResponse: return "k_EMsgGCSetProfilePrivacyResponse";
    case EDOTAGCMsg::k_EMsgGCClientSuspended: return "k_EMsgGCClientSuspended";
    case EDOTAGCMsg::k_EMsgGCPartyMemberSetCoach: return "k_EMsgGCPartyMemberSetCoach";
    case EDOTAGCMsg::k_EMsgGCPracticeLobbySetCoach: return "k_EMsgGCPracticeLobbySetCoach";
    case EDOTAGCMsg::k_EMsgGCChatModeratorBan: return "k_EMsgGCChatModeratorBan";
    case EDOTAGCMsg::k_EMsgGCLobbyUpdateBroadcastChannelInfo: return "k_EMsgGCLobbyUpdateBroadcastChannelInfo";
    case EDOTAGCMsg::k_EMsgGCToGCGrantTournamentItem: return "k_EMsgGCToGCGrantTournamentItem";
    case EDOTAGCMsg::k_EMsgGCToGCUpgradeTwitchViewerItems: return "k_EMsgGCToGCUpgradeTwitchViewerItems";
    case EDOTAGCMsg::k_EMsgGCToGCGetLiveMatchAffiliates: return "k_EMsgGCToGCGetLiveMatchAffiliates";
    case EDOTAGCMsg::k_EMsgGCToGCGetLiveMatchAffiliatesResponse: return "k_EMsgGCToGCGetLiveMatchAffiliatesResponse";
    case EDOTAGCMsg::k_EMsgGCToGCUpdatePlayerPennantCounts: return "k_EMsgGCToGCUpdatePlayerPennantCounts";
    case EDOTAGCMsg::k_EMsgGCToGCGetPlayerPennantCounts: return "k_EMsgGCToGCGetPlayerPennantCounts";
    case EDOTAGCMsg::k_EMsgGCToGCGetPlayerPennantCountsResponse: return "k_EMsgGCToGCGetPlayerPennantCountsResponse";
    case EDOTAGCMsg::k_EMsgGCGameMatchSignOutPermissionRequest: return "k_EMsgGCGameMatchSignOutPermissionRequest";
    case EDOTAGCMsg::k_EMsgGCGameMatchSignOutPermissionResponse: return "k_EMsgGCGameMatchSignOutPermissionResponse";
    case EDOTAGCMsg::k_EMsgDOTAAwardEventPoints: return "k_EMsgDOTAAwardEventPoints";
    case EDOTAGCMsg::k_EMsgDOTAGetEventPoints: return "k_EMsgDOTAGetEventPoints";
    case EDOTAGCMsg::k_EMsgDOTAGetEventPointsResponse: return "k_EMsgDOTAGetEventPointsResponse";
    case EDOTAGCMsg::k_EMsgGCPartyLeaderWatchGamePrompt: return "k_EMsgGCPartyLeaderWatchGamePrompt";
    case EDOTAGCMsg::k_EMsgGCCompendiumSetSelection: return "k_EMsgGCCompendiumSetSelection";
    case EDOTAGCMsg::k_EMsgGCCompendiumDataRequest: return "k_EMsgGCCompendiumDataRequest";
    case EDOTAGCMsg::k_EMsgGCCompendiumDataResponse: return "k_EMsgGCCompendiumDataResponse";
    case EDOTAGCMsg::k_EMsgDOTAGetPlayerMatchHistory: return "k_EMsgDOTAGetPlayerMatchHistory";
    case EDOTAGCMsg::k_EMsgDOTAGetPlayerMatchHistoryResponse: return "k_EMsgDOTAGetPlayerMatchHistoryResponse";
    case EDOTAGCMsg::k_EMsgGCToGCMatchmakingAddParty: return "k_EMsgGCToGCMatchmakingAddParty";
    case EDOTAGCMsg::k_EMsgGCToGCMatchmakingRemoveParty: return "k_EMsgGCToGCMatchmakingRemoveParty";
    case EDOTAGCMsg::k_EMsgGCToGCMatchmakingRemoveAllParties: return "k_EMsgGCToGCMatchmakingRemoveAllParties";
    case EDOTAGCMsg::k_EMsgGCToGCMatchmakingMatchFound: return "k_EMsgGCToGCMatchmakingMatchFound";
    case EDOTAGCMsg::k_EMsgGCToGCUpdateMatchManagementStats: return "k_EMsgGCToGCUpdateMatchManagementStats";
    case EDOTAGCMsg::k_EMsgGCToGCUpdateMatchmakingStats: return "k_EMsgGCToGCUpdateMatchmakingStats";
    case EDOTAGCMsg::k_EMsgGCToServerPingRequest: return "k_EMsgGCToServerPingRequest";
    case EDOTAGCMsg::k_EMsgGCToServerPingResponse: return "k_EMsgGCToServerPingResponse";
    case EDOTAGCMsg::k_EMsgGCToServerEvaluateToxicChat: return "k_EMsgGCToServerEvaluateToxicChat";
    case EDOTAGCMsg::k_EMsgServerToGCEvaluateToxicChat: return "k_EMsgServerToGCEvaluateToxicChat";
    case EDOTAGCMsg::k_EMsgServerToGCEvaluateToxicChatResponse: return "k_EMsgServerToGCEvaluateToxicChatResponse";
    case EDOTAGCMsg::k_EMsgGCToGCProcessMatchLeaver: return "k_EMsgGCToGCProcessMatchLeaver";
    case EDOTAGCMsg::k_EMsgGCNotificationsRequest: return "k_EMsgGCNotificationsRequest";
    case EDOTAGCMsg::k_EMsgGCNotificationsResponse: return "k_EMsgGCNotificationsResponse";
    case EDOTAGCMsg::k_EMsgGCToGCModifyNotification: return "k_EMsgGCToGCModifyNotification";
    case EDOTAGCMsg::k_EMsgGCLeagueAdminList: return "k_EMsgGCLeagueAdminList";
    case EDOTAGCMsg::k_EMsgGCNotificationsMarkReadRequest: return "k_EMsgGCNotificationsMarkReadRequest";
    case EDOTAGCMsg::k_EMsgServerToGCRequestBatchPlayerResources: return "k_EMsgServerToGCRequestBatchPlayerResources";
    case EDOTAGCMsg::k_EMsgServerToGCRequestBatchPlayerResourcesResponse: return "k_EMsgServerToGCRequestBatchPlayerResourcesResponse";
    case EDOTAGCMsg::k_EMsgGCCompendiumSetSelectionResponse: return "k_EMsgGCCompendiumSetSelectionResponse";
    case EDOTAGCMsg::k_EMsgGCRankedPlayerInfoSubmit: return "k_EMsgGCRankedPlayerInfoSubmit";
    case EDOTAGCMsg::k_EMsgGCRankedPlayerInfoSubmitResponse: return "k_EMsgGCRankedPlayerInfoSubmitResponse";
    case EDOTAGCMsg::k_EMsgGCPlayerInfoSubmit: return "k_EMsgGCPlayerInfoSubmit";
    case EDOTAGCMsg::k_EMsgGCPlayerInfoSubmitResponse: return "k_EMsgGCPlayerInfoSubmitResponse";
    case EDOTAGCMsg::k_EMsgGCToGCGetAccountLevel: return "k_EMsgGCToGCGetAccountLevel";
    case EDOTAGCMsg::k_EMsgGCToGCGetAccountLevelResponse: return "k_EMsgGCToGCGetAccountLevelResponse";
    case EDOTAGCMsg::k_EMsgDOTAGetWeekendTourneySchedule: return "k_EMsgDOTAGetWeekendTourneySchedule";
    case EDOTAGCMsg::k_EMsgDOTAWeekendTourneySchedule: return "k_EMsgDOTAWeekendTourneySchedule";
    case EDOTAGCMsg::k_EMsgGCJoinableCustomGameModesRequest: return "k_EMsgGCJoinableCustomGameModesRequest";
    case EDOTAGCMsg::k_EMsgGCJoinableCustomGameModesResponse: return "k_EMsgGCJoinableCustomGameModesResponse";
    case EDOTAGCMsg::k_EMsgGCJoinableCustomLobbiesRequest: return "k_EMsgGCJoinableCustomLobbiesRequest";
    case EDOTAGCMsg::k_EMsgGCJoinableCustomLobbiesResponse: return "k_EMsgGCJoinableCustomLobbiesResponse";
    case EDOTAGCMsg::k_EMsgGCQuickJoinCustomLobby: return "k_EMsgGCQuickJoinCustomLobby";
    case EDOTAGCMsg::k_EMsgGCQuickJoinCustomLobbyResponse: return "k_EMsgGCQuickJoinCustomLobbyResponse";
    case EDOTAGCMsg::k_EMsgGCToGCGrantEventPointAction: return "k_EMsgGCToGCGrantEventPointAction";
    case EDOTAGCMsg::k_EMsgGCToGCSetCompendiumSelection: return "k_EMsgGCToGCSetCompendiumSelection";
    case EDOTAGCMsg::k_EMsgGCHasItemQuery: return "k_EMsgGCHasItemQuery";
    case EDOTAGCMsg::k_EMsgGCHasItemResponse: return "k_EMsgGCHasItemResponse";
    case EDOTAGCMsg::k_EMsgGCToGCGrantEventPointActionMsg: return "k_EMsgGCToGCGrantEventPointActionMsg";
    case EDOTAGCMsg::k_EMsgGCToGCGetCompendiumSelections: return "k_EMsgGCToGCGetCompendiumSelections";
    case EDOTAGCMsg::k_EMsgGCToGCGetCompendiumSelectionsResponse: return "k_EMsgGCToGCGetCompendiumSelectionsResponse";
    case EDOTAGCMsg::k_EMsgServerToGCMatchConnectionStats: return "k_EMsgServerToGCMatchConnectionStats";
    case EDOTAGCMsg::k_EMsgGCToClientTournamentItemDrop: return "k_EMsgGCToClientTournamentItemDrop";
    case EDOTAGCMsg::k_EMsgSQLDelayedGrantLeagueDrop: return "k_EMsgSQLDelayedGrantLeagueDrop";
    case EDOTAGCMsg::k_EMsgServerGCUpdateSpectatorCount: return "k_EMsgServerGCUpdateSpectatorCount";
    case EDOTAGCMsg::k_EMsgGCToGCEmoticonUnlock: return "k_EMsgGCToGCEmoticonUnlock";
    case EDOTAGCMsg::k_EMsgSignOutDraftInfo: return "k_EMsgSignOutDraftInfo";
    case EDOTAGCMsg::k_EMsgClientToGCEmoticonDataRequest: return "k_EMsgClientToGCEmoticonDataRequest";
    case EDOTAGCMsg::k_EMsgGCToClientEmoticonData: return "k_EMsgGCToClientEmoticonData";
    case EDOTAGCMsg::k_EMsgGCPracticeLobbyToggleBroadcastChannelCameramanStatus: return "k_EMsgGCPracticeLobbyToggleBroadcastChannelCameramanStatus";
    case EDOTAGCMsg::k_EMsgDOTARedeemItem: return "k_EMsgDOTARedeemItem";
    case EDOTAGCMsg::k_EMsgDOTARedeemItemResponse: return "k_EMsgDOTARedeemItemResponse";
    case EDOTAGCMsg::k_EMsgClientToGCGetAllHeroProgress: return "k_EMsgClientToGCGetAllHeroProgress";
    case EDOTAGCMsg::k_EMsgClientToGCGetAllHeroProgressResponse: return "k_EMsgClientToGCGetAllHeroProgressResponse";
    case EDOTAGCMsg::k_EMsgGCToGCGetServerForClient: return "k_EMsgGCToGCGetServerForClient";
    case EDOTAGCMsg::k_EMsgGCToGCGetServerForClientResponse: return "k_EMsgGCToGCGetServerForClientResponse";
    case EDOTAGCMsg::k_EMsgSQLProcessTournamentGameOutcome: return "k_EMsgSQLProcessTournamentGameOutcome";
    case EDOTAGCMsg::k_EMsgSQLGrantTrophyToAccount: return "k_EMsgSQLGrantTrophyToAccount";
    case EDOTAGCMsg::k_EMsgClientToGCGetTrophyList: return "k_EMsgClientToGCGetTrophyList";
    case EDOTAGCMsg::k_EMsgClientToGCGetTrophyListResponse: return "k_EMsgClientToGCGetTrophyListResponse";
    case EDOTAGCMsg::k_EMsgGCToClientTrophyAwarded: return "k_EMsgGCToClientTrophyAwarded";
    case EDOTAGCMsg::k_EMsgGCGameBotMatchSignOut: return "k_EMsgGCGameBotMatchSignOut";
    case EDOTAGCMsg::k_EMsgGCGameBotMatchSignOutPermissionRequest: return "k_EMsgGCGameBotMatchSignOutPermissionRequest";
    case EDOTAGCMsg::k_EMsgSignOutBotInfo: return "k_EMsgSignOutBotInfo";
    case EDOTAGCMsg::k_EMsgGCToGCUpdateProfileCards: return "k_EMsgGCToGCUpdateProfileCards";
    case EDOTAGCMsg::k_EMsgClientToGCGetProfileCard: return "k_EMsgClientToGCGetProfileCard";
    case EDOTAGCMsg::k_EMsgClientToGCGetProfileCardResponse: return "k_EMsgClientToGCGetProfileCardResponse";
    case EDOTAGCMsg::k_EMsgClientToGCGetBattleReport: return "k_EMsgClientToGCGetBattleReport";
    case EDOTAGCMsg::k_EMsgClientToGCGetBattleReportResponse: return "k_EMsgClientToGCGetBattleReportResponse";
    case EDOTAGCMsg::k_EMsgClientToGCSetProfileCardSlots: return "k_EMsgClientToGCSetProfileCardSlots";
    case EDOTAGCMsg::k_EMsgGCToClientProfileCardUpdated: return "k_EMsgGCToClientProfileCardUpdated";
    case EDOTAGCMsg::k_EMsgServerToGCVictoryPredictions: return "k_EMsgServerToGCVictoryPredictions";
    case EDOTAGCMsg::k_EMsgClientToGCGetBattleReportAggregateStats: return "k_EMsgClientToGCGetBattleReportAggregateStats";
    case EDOTAGCMsg::k_EMsgClientToGCGetBattleReportAggregateStatsResponse: return "k_EMsgClientToGCGetBattleReportAggregateStatsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCGetBattleReportInfo: return "k_EMsgClientToGCGetBattleReportInfo";
    case EDOTAGCMsg::k_EMsgClientToGCGetBattleReportInfoResponse: return "k_EMsgClientToGCGetBattleReportInfoResponse";
    case EDOTAGCMsg::k_EMsgSignOutCommunicationSummary: return "k_EMsgSignOutCommunicationSummary";
    case EDOTAGCMsg::k_EMsgServerToGCRequestStatus_Response: return "k_EMsgServerToGCRequestStatus_Response";
    case EDOTAGCMsg::k_EMsgClientToGCCreateHeroStatue: return "k_EMsgClientToGCCreateHeroStatue";
    case EDOTAGCMsg::k_EMsgGCToClientHeroStatueCreateResult: return "k_EMsgGCToClientHeroStatueCreateResult";
    case EDOTAGCMsg::k_EMsgGCGCToLANServerRelayConnect: return "k_EMsgGCGCToLANServerRelayConnect";
    case EDOTAGCMsg::k_EMsgClientToGCAcknowledgeBattleReport: return "k_EMsgClientToGCAcknowledgeBattleReport";
    case EDOTAGCMsg::k_EMsgClientToGCAcknowledgeBattleReportResponse: return "k_EMsgClientToGCAcknowledgeBattleReportResponse";
    case EDOTAGCMsg::k_EMsgClientToGCGetBattleReportMatchHistory: return "k_EMsgClientToGCGetBattleReportMatchHistory";
    case EDOTAGCMsg::k_EMsgClientToGCGetBattleReportMatchHistoryResponse: return "k_EMsgClientToGCGetBattleReportMatchHistoryResponse";
    case EDOTAGCMsg::k_EMsgServerToGCReportKillSummaries: return "k_EMsgServerToGCReportKillSummaries";
    case EDOTAGCMsg::k_EMsgGCToGCUpdatePlayerPredictions: return "k_EMsgGCToGCUpdatePlayerPredictions";
    case EDOTAGCMsg::k_EMsgGCToServerPredictionResult: return "k_EMsgGCToServerPredictionResult";
    case EDOTAGCMsg::k_EMsgGCToGCReplayMonitorValidateReplay: return "k_EMsgGCToGCReplayMonitorValidateReplay";
    case EDOTAGCMsg::k_EMsgLobbyEventPoints: return "k_EMsgLobbyEventPoints";
    case EDOTAGCMsg::k_EMsgGCToGCGetCustomGameTickets: return "k_EMsgGCToGCGetCustomGameTickets";
    case EDOTAGCMsg::k_EMsgGCToGCGetCustomGameTicketsResponse: return "k_EMsgGCToGCGetCustomGameTicketsResponse";
    case EDOTAGCMsg::k_EMsgGCToGCCustomGamePlayed: return "k_EMsgGCToGCCustomGamePlayed";
    case EDOTAGCMsg::k_EMsgGCToGCGrantEventPointsToUser: return "k_EMsgGCToGCGrantEventPointsToUser";
    case EDOTAGCMsg::k_EMsgGameserverCrashReport: return "k_EMsgGameserverCrashReport";
    case EDOTAGCMsg::k_EMsgGameserverCrashReportResponse: return "k_EMsgGameserverCrashReportResponse";
    case EDOTAGCMsg::k_EMsgGCToClientSteamDatagramTicket: return "k_EMsgGCToClientSteamDatagramTicket";
    case EDOTAGCMsg::k_EMsgGCToGCSendAccountsEventPoints: return "k_EMsgGCToGCSendAccountsEventPoints";
    case EDOTAGCMsg::k_EMsgClientToGCRerollPlayerChallenge: return "k_EMsgClientToGCRerollPlayerChallenge";
    case EDOTAGCMsg::k_EMsgServerToGCRerollPlayerChallenge: return "k_EMsgServerToGCRerollPlayerChallenge";
    case EDOTAGCMsg::k_EMsgGCRerollPlayerChallengeResponse: return "k_EMsgGCRerollPlayerChallengeResponse";
    case EDOTAGCMsg::k_EMsgSignOutUpdatePlayerChallenge: return "k_EMsgSignOutUpdatePlayerChallenge";
    case EDOTAGCMsg::k_EMsgClientToGCSetPartyLeader: return "k_EMsgClientToGCSetPartyLeader";
    case EDOTAGCMsg::k_EMsgClientToGCCancelPartyInvites: return "k_EMsgClientToGCCancelPartyInvites";
    case EDOTAGCMsg::k_EMsgSQLGrantLeagueMatchToTicketHolders: return "k_EMsgSQLGrantLeagueMatchToTicketHolders";
    case EDOTAGCMsg::k_EMsgGCToGCEmoticonUnlockNoRollback: return "k_EMsgGCToGCEmoticonUnlockNoRollback";
    case EDOTAGCMsg::k_EMsgClientToGCApplyGemCombiner: return "k_EMsgClientToGCApplyGemCombiner";
    case EDOTAGCMsg::k_EMsgClientToGCGetAllHeroOrder: return "k_EMsgClientToGCGetAllHeroOrder";
    case EDOTAGCMsg::k_EMsgClientToGCGetAllHeroOrderResponse: return "k_EMsgClientToGCGetAllHeroOrderResponse";
    case EDOTAGCMsg::k_EMsgSQLGCToGCGrantBadgePoints: return "k_EMsgSQLGCToGCGrantBadgePoints";
    case EDOTAGCMsg::k_EMsgGCToGCCheckOwnsEntireEmoticonRange: return "k_EMsgGCToGCCheckOwnsEntireEmoticonRange";
    case EDOTAGCMsg::k_EMsgGCToGCCheckOwnsEntireEmoticonRangeResponse: return "k_EMsgGCToGCCheckOwnsEntireEmoticonRangeResponse";
    case EDOTAGCMsg::k_EMsgGCToClientRequestLaneSelection: return "k_EMsgGCToClientRequestLaneSelection";
    case EDOTAGCMsg::k_EMsgGCToClientRequestLaneSelectionResponse: return "k_EMsgGCToClientRequestLaneSelectionResponse";
    case EDOTAGCMsg::k_EMsgServerToGCCavernCrawlIsHeroActive: return "k_EMsgServerToGCCavernCrawlIsHeroActive";
    case EDOTAGCMsg::k_EMsgServerToGCCavernCrawlIsHeroActiveResponse: return "k_EMsgServerToGCCavernCrawlIsHeroActiveResponse";
    case EDOTAGCMsg::k_EMsgClientToGCPlayerCardSpecificPurchaseRequest: return "k_EMsgClientToGCPlayerCardSpecificPurchaseRequest";
    case EDOTAGCMsg::k_EMsgClientToGCPlayerCardSpecificPurchaseResponse: return "k_EMsgClientToGCPlayerCardSpecificPurchaseResponse";
    case EDOTAGCMsg::k_EMsgSQLSetIsLeagueAdmin: return "k_EMsgSQLSetIsLeagueAdmin";
    case EDOTAGCMsg::k_EMsgGCToGCGetLiveLeagueMatches: return "k_EMsgGCToGCGetLiveLeagueMatches";
    case EDOTAGCMsg::k_EMsgGCToGCGetLiveLeagueMatchesResponse: return "k_EMsgGCToGCGetLiveLeagueMatchesResponse";
    case EDOTAGCMsg::k_EMsgDOTALeagueInfoListAdminsRequest: return "k_EMsgDOTALeagueInfoListAdminsRequest";
    case EDOTAGCMsg::k_EMsgDOTALeagueInfoListAdminsReponse: return "k_EMsgDOTALeagueInfoListAdminsReponse";
    case EDOTAGCMsg::k_EMsgGCToGCLeagueMatchStarted: return "k_EMsgGCToGCLeagueMatchStarted";
    case EDOTAGCMsg::k_EMsgGCToGCLeagueMatchCompleted: return "k_EMsgGCToGCLeagueMatchCompleted";
    case EDOTAGCMsg::k_EMsgGCToGCLeagueMatchStartedResponse: return "k_EMsgGCToGCLeagueMatchStartedResponse";
    case EDOTAGCMsg::k_EMsgDOTALeagueAvailableLobbyNodesRequest: return "k_EMsgDOTALeagueAvailableLobbyNodesRequest";
    case EDOTAGCMsg::k_EMsgDOTALeagueAvailableLobbyNodes: return "k_EMsgDOTALeagueAvailableLobbyNodes";
    case EDOTAGCMsg::k_EMsgGCToGCLeagueRequest: return "k_EMsgGCToGCLeagueRequest";
    case EDOTAGCMsg::k_EMsgGCToGCLeagueResponse: return "k_EMsgGCToGCLeagueResponse";
    case EDOTAGCMsg::k_EMsgGCToGCLeagueNodeGroupRequest: return "k_EMsgGCToGCLeagueNodeGroupRequest";
    case EDOTAGCMsg::k_EMsgGCToGCLeagueNodeGroupResponse: return "k_EMsgGCToGCLeagueNodeGroupResponse";
    case EDOTAGCMsg::k_EMsgGCToGCLeagueNodeRequest: return "k_EMsgGCToGCLeagueNodeRequest";
    case EDOTAGCMsg::k_EMsgGCToGCLeagueNodeResponse: return "k_EMsgGCToGCLeagueNodeResponse";
    case EDOTAGCMsg::k_EMsgGCToGCRealtimeStatsTerseRequest: return "k_EMsgGCToGCRealtimeStatsTerseRequest";
    case EDOTAGCMsg::k_EMsgGCToGCRealtimeStatsTerseResponse: return "k_EMsgGCToGCRealtimeStatsTerseResponse";
    case EDOTAGCMsg::k_EMsgGCToGCGetTopMatchesRequest: return "k_EMsgGCToGCGetTopMatchesRequest";
    case EDOTAGCMsg::k_EMsgGCToGCGetTopMatchesResponse: return "k_EMsgGCToGCGetTopMatchesResponse";
    case EDOTAGCMsg::k_EMsgClientToGCGetFilteredPlayers: return "k_EMsgClientToGCGetFilteredPlayers";
    case EDOTAGCMsg::k_EMsgGCToClientGetFilteredPlayersResponse: return "k_EMsgGCToClientGetFilteredPlayersResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRemoveFilteredPlayer: return "k_EMsgClientToGCRemoveFilteredPlayer";
    case EDOTAGCMsg::k_EMsgGCToClientRemoveFilteredPlayerResponse: return "k_EMsgGCToClientRemoveFilteredPlayerResponse";
    case EDOTAGCMsg::k_EMsgGCToClientPlayerBeaconState: return "k_EMsgGCToClientPlayerBeaconState";
    case EDOTAGCMsg::k_EMsgGCToClientPartyBeaconUpdate: return "k_EMsgGCToClientPartyBeaconUpdate";
    case EDOTAGCMsg::k_EMsgGCToClientPartySearchInvite: return "k_EMsgGCToClientPartySearchInvite";
    case EDOTAGCMsg::k_EMsgClientToGCUpdatePartyBeacon: return "k_EMsgClientToGCUpdatePartyBeacon";
    case EDOTAGCMsg::k_EMsgClientToGCRequestActiveBeaconParties: return "k_EMsgClientToGCRequestActiveBeaconParties";
    case EDOTAGCMsg::k_EMsgGCToClientRequestActiveBeaconPartiesResponse: return "k_EMsgGCToClientRequestActiveBeaconPartiesResponse";
    case EDOTAGCMsg::k_EMsgClientToGCManageFavorites: return "k_EMsgClientToGCManageFavorites";
    case EDOTAGCMsg::k_EMsgGCToClientManageFavoritesResponse: return "k_EMsgGCToClientManageFavoritesResponse";
    case EDOTAGCMsg::k_EMsgClientToGCJoinPartyFromBeacon: return "k_EMsgClientToGCJoinPartyFromBeacon";
    case EDOTAGCMsg::k_EMsgGCToClientJoinPartyFromBeaconResponse: return "k_EMsgGCToClientJoinPartyFromBeaconResponse";
    case EDOTAGCMsg::k_EMsgClientToGCGetFavoritePlayers: return "k_EMsgClientToGCGetFavoritePlayers";
    case EDOTAGCMsg::k_EMsgGCToClientGetFavoritePlayersResponse: return "k_EMsgGCToClientGetFavoritePlayersResponse";
    case EDOTAGCMsg::k_EMsgClientToGCVerifyFavoritePlayers: return "k_EMsgClientToGCVerifyFavoritePlayers";
    case EDOTAGCMsg::k_EMsgGCToClientVerifyFavoritePlayersResponse: return "k_EMsgGCToClientVerifyFavoritePlayersResponse";
    case EDOTAGCMsg::k_EMsgGCToClientPartySearchInvites: return "k_EMsgGCToClientPartySearchInvites";
    case EDOTAGCMsg::k_EMsgGCToClientRequestMMInfo: return "k_EMsgGCToClientRequestMMInfo";
    case EDOTAGCMsg::k_EMsgClientToGCMMInfo: return "k_EMsgClientToGCMMInfo";
    case EDOTAGCMsg::k_EMsgSignOutTextMuteInfo: return "k_EMsgSignOutTextMuteInfo";
    case EDOTAGCMsg::k_EMsgClientToGCPurchaseLabyrinthBlessings: return "k_EMsgClientToGCPurchaseLabyrinthBlessings";
    case EDOTAGCMsg::k_EMsgClientToGCPurchaseLabyrinthBlessingsResponse: return "k_EMsgClientToGCPurchaseLabyrinthBlessingsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCPurchaseFilteredPlayerSlot: return "k_EMsgClientToGCPurchaseFilteredPlayerSlot";
    case EDOTAGCMsg::k_EMsgGCToClientPurchaseFilteredPlayerSlotResponse: return "k_EMsgGCToClientPurchaseFilteredPlayerSlotResponse";
    case EDOTAGCMsg::k_EMsgClientToGCUpdateFilteredPlayerNote: return "k_EMsgClientToGCUpdateFilteredPlayerNote";
    case EDOTAGCMsg::k_EMsgGCToClientUpdateFilteredPlayerNoteResponse: return "k_EMsgGCToClientUpdateFilteredPlayerNoteResponse";
    case EDOTAGCMsg::k_EMsgClientToGCClaimSwag: return "k_EMsgClientToGCClaimSwag";
    case EDOTAGCMsg::k_EMsgGCToClientClaimSwagResponse: return "k_EMsgGCToClientClaimSwagResponse";
    case EDOTAGCMsg::k_EMsgServerToGCLockCharmTrading: return "k_EMsgServerToGCLockCharmTrading";
    case EDOTAGCMsg::k_EMsgClientToGCPlayerStatsRequest: return "k_EMsgClientToGCPlayerStatsRequest";
    case EDOTAGCMsg::k_EMsgGCToClientPlayerStatsResponse: return "k_EMsgGCToClientPlayerStatsResponse";
    case EDOTAGCMsg::k_EMsgGCClearPracticeLobbyTeam: return "k_EMsgGCClearPracticeLobbyTeam";
    case EDOTAGCMsg::k_EMsgClientToGCFindTopSourceTVGames: return "k_EMsgClientToGCFindTopSourceTVGames";
    case EDOTAGCMsg::k_EMsgGCToClientFindTopSourceTVGamesResponse: return "k_EMsgGCToClientFindTopSourceTVGamesResponse";
    case EDOTAGCMsg::k_EMsgGCLobbyList: return "k_EMsgGCLobbyList";
    case EDOTAGCMsg::k_EMsgGCLobbyListResponse: return "k_EMsgGCLobbyListResponse";
    case EDOTAGCMsg::k_EMsgGCPlayerStatsMatchSignOut: return "k_EMsgGCPlayerStatsMatchSignOut";
    case EDOTAGCMsg::k_EMsgClientToGCSocialFeedPostCommentRequest: return "k_EMsgClientToGCSocialFeedPostCommentRequest";
    case EDOTAGCMsg::k_EMsgGCToClientSocialFeedPostCommentResponse: return "k_EMsgGCToClientSocialFeedPostCommentResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCustomGamesFriendsPlayedRequest: return "k_EMsgClientToGCCustomGamesFriendsPlayedRequest";
    case EDOTAGCMsg::k_EMsgGCToClientCustomGamesFriendsPlayedResponse: return "k_EMsgGCToClientCustomGamesFriendsPlayedResponse";
    case EDOTAGCMsg::k_EMsgClientToGCFriendsPlayedCustomGameRequest: return "k_EMsgClientToGCFriendsPlayedCustomGameRequest";
    case EDOTAGCMsg::k_EMsgGCToClientFriendsPlayedCustomGameResponse: return "k_EMsgGCToClientFriendsPlayedCustomGameResponse";
    case EDOTAGCMsg::k_EMsgGCTopCustomGamesList: return "k_EMsgGCTopCustomGamesList";
    case EDOTAGCMsg::k_EMsgClientToGCSetPartyOpen: return "k_EMsgClientToGCSetPartyOpen";
    case EDOTAGCMsg::k_EMsgClientToGCMergePartyInvite: return "k_EMsgClientToGCMergePartyInvite";
    case EDOTAGCMsg::k_EMsgGCToClientMergeGroupInviteReply: return "k_EMsgGCToClientMergeGroupInviteReply";
    case EDOTAGCMsg::k_EMsgClientToGCMergePartyResponse: return "k_EMsgClientToGCMergePartyResponse";
    case EDOTAGCMsg::k_EMsgGCToClientMergePartyResponseReply: return "k_EMsgGCToClientMergePartyResponseReply";
    case EDOTAGCMsg::k_EMsgClientToGCGetProfileCardStats: return "k_EMsgClientToGCGetProfileCardStats";
    case EDOTAGCMsg::k_EMsgClientToGCGetProfileCardStatsResponse: return "k_EMsgClientToGCGetProfileCardStatsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCTopLeagueMatchesRequest: return "k_EMsgClientToGCTopLeagueMatchesRequest";
    case EDOTAGCMsg::k_EMsgClientToGCTopFriendMatchesRequest: return "k_EMsgClientToGCTopFriendMatchesRequest";
    case EDOTAGCMsg::k_EMsgGCToClientProfileCardStatsUpdated: return "k_EMsgGCToClientProfileCardStatsUpdated";
    case EDOTAGCMsg::k_EMsgServerToGCRealtimeStats: return "k_EMsgServerToGCRealtimeStats";
    case EDOTAGCMsg::k_EMsgGCToServerRealtimeStatsStartStop: return "k_EMsgGCToServerRealtimeStatsStartStop";
    case EDOTAGCMsg::k_EMsgGCToGCGetServersForClients: return "k_EMsgGCToGCGetServersForClients";
    case EDOTAGCMsg::k_EMsgGCToGCGetServersForClientsResponse: return "k_EMsgGCToGCGetServersForClientsResponse";
    case EDOTAGCMsg::k_EMsgGCPracticeLobbyKickFromTeam: return "k_EMsgGCPracticeLobbyKickFromTeam";
    case EDOTAGCMsg::k_EMsgDOTAChatGetMemberCount: return "k_EMsgDOTAChatGetMemberCount";
    case EDOTAGCMsg::k_EMsgDOTAChatGetMemberCountResponse: return "k_EMsgDOTAChatGetMemberCountResponse";
    case EDOTAGCMsg::k_EMsgClientToGCSocialFeedPostMessageRequest: return "k_EMsgClientToGCSocialFeedPostMessageRequest";
    case EDOTAGCMsg::k_EMsgGCToClientSocialFeedPostMessageResponse: return "k_EMsgGCToClientSocialFeedPostMessageResponse";
    case EDOTAGCMsg::k_EMsgCustomGameListenServerStartedLoading: return "k_EMsgCustomGameListenServerStartedLoading";
    case EDOTAGCMsg::k_EMsgCustomGameClientFinishedLoading: return "k_EMsgCustomGameClientFinishedLoading";
    case EDOTAGCMsg::k_EMsgGCPracticeLobbyCloseBroadcastChannel: return "k_EMsgGCPracticeLobbyCloseBroadcastChannel";
    case EDOTAGCMsg::k_EMsgGCStartFindingMatchResponse: return "k_EMsgGCStartFindingMatchResponse";
    case EDOTAGCMsg::k_EMsgSQLGCToGCGrantAccountFlag: return "k_EMsgSQLGCToGCGrantAccountFlag";
    case EDOTAGCMsg::k_EMsgGCToClientTopLeagueMatchesResponse: return "k_EMsgGCToClientTopLeagueMatchesResponse";
    case EDOTAGCMsg::k_EMsgGCToClientTopFriendMatchesResponse: return "k_EMsgGCToClientTopFriendMatchesResponse";
    case EDOTAGCMsg::k_EMsgClientToGCMatchesMinimalRequest: return "k_EMsgClientToGCMatchesMinimalRequest";
    case EDOTAGCMsg::k_EMsgClientToGCMatchesMinimalResponse: return "k_EMsgClientToGCMatchesMinimalResponse";
    case EDOTAGCMsg::k_EMsgGCToClientChatRegionsEnabled: return "k_EMsgGCToClientChatRegionsEnabled";
    case EDOTAGCMsg::k_EMsgClientToGCPingData: return "k_EMsgClientToGCPingData";
    case EDOTAGCMsg::k_EMsgGCToGCEnsureAccountInParty: return "k_EMsgGCToGCEnsureAccountInParty";
    case EDOTAGCMsg::k_EMsgGCToGCEnsureAccountInPartyResponse: return "k_EMsgGCToGCEnsureAccountInPartyResponse";
    case EDOTAGCMsg::k_EMsgClientToGCGetProfileTickets: return "k_EMsgClientToGCGetProfileTickets";
    case EDOTAGCMsg::k_EMsgClientToGCGetProfileTicketsResponse: return "k_EMsgClientToGCGetProfileTicketsResponse";
    case EDOTAGCMsg::k_EMsgGCToClientMatchGroupsVersion: return "k_EMsgGCToClientMatchGroupsVersion";
    case EDOTAGCMsg::k_EMsgClientToGCH264Unsupported: return "k_EMsgClientToGCH264Unsupported";
    case EDOTAGCMsg::k_EMsgClientToGCWatchingBroadcast: return "k_EMsgClientToGCWatchingBroadcast";
    case EDOTAGCMsg::k_EMsgClientToGCGetQuestProgress: return "k_EMsgClientToGCGetQuestProgress";
    case EDOTAGCMsg::k_EMsgClientToGCGetQuestProgressResponse: return "k_EMsgClientToGCGetQuestProgressResponse";
    case EDOTAGCMsg::k_EMsgSignOutXPCoins: return "k_EMsgSignOutXPCoins";
    case EDOTAGCMsg::k_EMsgGCToClientMatchSignedOut: return "k_EMsgGCToClientMatchSignedOut";
    case EDOTAGCMsg::k_EMsgGCGetHeroStatsHistory: return "k_EMsgGCGetHeroStatsHistory";
    case EDOTAGCMsg::k_EMsgGCGetHeroStatsHistoryResponse: return "k_EMsgGCGetHeroStatsHistoryResponse";
    case EDOTAGCMsg::k_EMsgClientToGCPrivateChatInvite: return "k_EMsgClientToGCPrivateChatInvite";
    case EDOTAGCMsg::k_EMsgClientToGCPrivateChatKick: return "k_EMsgClientToGCPrivateChatKick";
    case EDOTAGCMsg::k_EMsgClientToGCPrivateChatPromote: return "k_EMsgClientToGCPrivateChatPromote";
    case EDOTAGCMsg::k_EMsgClientToGCPrivateChatDemote: return "k_EMsgClientToGCPrivateChatDemote";
    case EDOTAGCMsg::k_EMsgGCToClientPrivateChatResponse: return "k_EMsgGCToClientPrivateChatResponse";
    case EDOTAGCMsg::k_EMsgClientToGCLatestConductScorecardRequest: return "k_EMsgClientToGCLatestConductScorecardRequest";
    case EDOTAGCMsg::k_EMsgClientToGCLatestConductScorecard: return "k_EMsgClientToGCLatestConductScorecard";
    case EDOTAGCMsg::k_EMsgClientToGCWageringRequest: return "k_EMsgClientToGCWageringRequest";
    case EDOTAGCMsg::k_EMsgGCToClientWageringResponse: return "k_EMsgGCToClientWageringResponse";
    case EDOTAGCMsg::k_EMsgClientToGCEventGoalsRequest: return "k_EMsgClientToGCEventGoalsRequest";
    case EDOTAGCMsg::k_EMsgClientToGCEventGoalsResponse: return "k_EMsgClientToGCEventGoalsResponse";
    case EDOTAGCMsg::k_EMsgGCToGCLeaguePredictionsUpdate: return "k_EMsgGCToGCLeaguePredictionsUpdate";
    case EDOTAGCMsg::k_EMsgGCToGCAddUserToPostGameChat: return "k_EMsgGCToGCAddUserToPostGameChat";
    case EDOTAGCMsg::k_EMsgClientToGCHasPlayerVotedForMVP: return "k_EMsgClientToGCHasPlayerVotedForMVP";
    case EDOTAGCMsg::k_EMsgClientToGCHasPlayerVotedForMVPResponse: return "k_EMsgClientToGCHasPlayerVotedForMVPResponse";
    case EDOTAGCMsg::k_EMsgClientToGCVoteForMVP: return "k_EMsgClientToGCVoteForMVP";
    case EDOTAGCMsg::k_EMsgClientToGCVoteForMVPResponse: return "k_EMsgClientToGCVoteForMVPResponse";
    case EDOTAGCMsg::k_EMsgGCToClientAutomatedTournamentStateChange: return "k_EMsgGCToClientAutomatedTournamentStateChange";
    case EDOTAGCMsg::k_EMsgClientToGCWeekendTourneyOpts: return "k_EMsgClientToGCWeekendTourneyOpts";
    case EDOTAGCMsg::k_EMsgClientToGCWeekendTourneyOptsResponse: return "k_EMsgClientToGCWeekendTourneyOptsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCWeekendTourneyLeave: return "k_EMsgClientToGCWeekendTourneyLeave";
    case EDOTAGCMsg::k_EMsgClientToGCWeekendTourneyLeaveResponse: return "k_EMsgClientToGCWeekendTourneyLeaveResponse";
    case EDOTAGCMsg::k_EMsgClientToGCTeammateStatsRequest: return "k_EMsgClientToGCTeammateStatsRequest";
    case EDOTAGCMsg::k_EMsgClientToGCTeammateStatsResponse: return "k_EMsgClientToGCTeammateStatsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCGetGiftPermissions: return "k_EMsgClientToGCGetGiftPermissions";
    case EDOTAGCMsg::k_EMsgClientToGCGetGiftPermissionsResponse: return "k_EMsgClientToGCGetGiftPermissionsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCVoteForArcana: return "k_EMsgClientToGCVoteForArcana";
    case EDOTAGCMsg::k_EMsgClientToGCVoteForArcanaResponse: return "k_EMsgClientToGCVoteForArcanaResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRequestArcanaVotesRemaining: return "k_EMsgClientToGCRequestArcanaVotesRemaining";
    case EDOTAGCMsg::k_EMsgClientToGCRequestArcanaVotesRemainingResponse: return "k_EMsgClientToGCRequestArcanaVotesRemainingResponse";
    case EDOTAGCMsg::k_EMsgGCTransferTeamAdminResponse: return "k_EMsgGCTransferTeamAdminResponse";
    case EDOTAGCMsg::k_EMsgGCToClientTeamInfo: return "k_EMsgGCToClientTeamInfo";
    case EDOTAGCMsg::k_EMsgGCToClientTeamsInfo: return "k_EMsgGCToClientTeamsInfo";
    case EDOTAGCMsg::k_EMsgClientToGCMyTeamInfoRequest: return "k_EMsgClientToGCMyTeamInfoRequest";
    case EDOTAGCMsg::k_EMsgClientToGCPublishUserStat: return "k_EMsgClientToGCPublishUserStat";
    case EDOTAGCMsg::k_EMsgGCToGCSignoutSpendWager: return "k_EMsgGCToGCSignoutSpendWager";
    case EDOTAGCMsg::k_EMsgGCSubmitLobbyMVPVote: return "k_EMsgGCSubmitLobbyMVPVote";
    case EDOTAGCMsg::k_EMsgGCSubmitLobbyMVPVoteResponse: return "k_EMsgGCSubmitLobbyMVPVoteResponse";
    case EDOTAGCMsg::k_EMsgSignOutCommunityGoalProgress: return "k_EMsgSignOutCommunityGoalProgress";
    case EDOTAGCMsg::k_EMsgGCToClientLobbyMVPAwarded: return "k_EMsgGCToClientLobbyMVPAwarded";
    case EDOTAGCMsg::k_EMsgGCToClientQuestProgressUpdated: return "k_EMsgGCToClientQuestProgressUpdated";
    case EDOTAGCMsg::k_EMsgGCToClientWageringUpdate: return "k_EMsgGCToClientWageringUpdate";
    case EDOTAGCMsg::k_EMsgGCToClientArcanaVotesUpdate: return "k_EMsgGCToClientArcanaVotesUpdate";
    case EDOTAGCMsg::k_EMsgClientToGCSetSpectatorLobbyDetails: return "k_EMsgClientToGCSetSpectatorLobbyDetails";
    case EDOTAGCMsg::k_EMsgClientToGCSetSpectatorLobbyDetailsResponse: return "k_EMsgClientToGCSetSpectatorLobbyDetailsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCreateSpectatorLobby: return "k_EMsgClientToGCCreateSpectatorLobby";
    case EDOTAGCMsg::k_EMsgClientToGCCreateSpectatorLobbyResponse: return "k_EMsgClientToGCCreateSpectatorLobbyResponse";
    case EDOTAGCMsg::k_EMsgClientToGCSpectatorLobbyList: return "k_EMsgClientToGCSpectatorLobbyList";
    case EDOTAGCMsg::k_EMsgClientToGCSpectatorLobbyListResponse: return "k_EMsgClientToGCSpectatorLobbyListResponse";
    case EDOTAGCMsg::k_EMsgSpectatorLobbyGameDetails: return "k_EMsgSpectatorLobbyGameDetails";
    case EDOTAGCMsg::k_EMsgServerToGCCompendiumInGamePredictionResults: return "k_EMsgServerToGCCompendiumInGamePredictionResults";
    case EDOTAGCMsg::k_EMsgServerToGCCloseCompendiumInGamePredictionVoting: return "k_EMsgServerToGCCloseCompendiumInGamePredictionVoting";
    case EDOTAGCMsg::k_EMsgClientToGCOpenPlayerCardPack: return "k_EMsgClientToGCOpenPlayerCardPack";
    case EDOTAGCMsg::k_EMsgClientToGCOpenPlayerCardPackResponse: return "k_EMsgClientToGCOpenPlayerCardPackResponse";
    case EDOTAGCMsg::k_EMsgClientToGCSelectCompendiumInGamePrediction: return "k_EMsgClientToGCSelectCompendiumInGamePrediction";
    case EDOTAGCMsg::k_EMsgClientToGCSelectCompendiumInGamePredictionResponse: return "k_EMsgClientToGCSelectCompendiumInGamePredictionResponse";
    case EDOTAGCMsg::k_EMsgClientToGCWeekendTourneyGetPlayerStats: return "k_EMsgClientToGCWeekendTourneyGetPlayerStats";
    case EDOTAGCMsg::k_EMsgClientToGCWeekendTourneyGetPlayerStatsResponse: return "k_EMsgClientToGCWeekendTourneyGetPlayerStatsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRecyclePlayerCard: return "k_EMsgClientToGCRecyclePlayerCard";
    case EDOTAGCMsg::k_EMsgClientToGCRecyclePlayerCardResponse: return "k_EMsgClientToGCRecyclePlayerCardResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCreatePlayerCardPack: return "k_EMsgClientToGCCreatePlayerCardPack";
    case EDOTAGCMsg::k_EMsgClientToGCCreatePlayerCardPackResponse: return "k_EMsgClientToGCCreatePlayerCardPackResponse";
    case EDOTAGCMsg::k_EMsgClientToGCGetPlayerCardRosterRequest: return "k_EMsgClientToGCGetPlayerCardRosterRequest";
    case EDOTAGCMsg::k_EMsgClientToGCGetPlayerCardRosterResponse: return "k_EMsgClientToGCGetPlayerCardRosterResponse";
    case EDOTAGCMsg::k_EMsgClientToGCSetPlayerCardRosterRequest: return "k_EMsgClientToGCSetPlayerCardRosterRequest";
    case EDOTAGCMsg::k_EMsgClientToGCSetPlayerCardRosterResponse: return "k_EMsgClientToGCSetPlayerCardRosterResponse";
    case EDOTAGCMsg::k_EMsgServerToGCCloseCompendiumInGamePredictionVotingResponse: return "k_EMsgServerToGCCloseCompendiumInGamePredictionVotingResponse";
    case EDOTAGCMsg::k_EMsgLobbyOverworldFortuneList: return "k_EMsgLobbyOverworldFortuneList";
    case EDOTAGCMsg::k_EMsgLobbyBattleCupVictory: return "k_EMsgLobbyBattleCupVictory";
    case EDOTAGCMsg::k_EMsgGCGetPlayerCardItemInfo: return "k_EMsgGCGetPlayerCardItemInfo";
    case EDOTAGCMsg::k_EMsgGCGetPlayerCardItemInfoResponse: return "k_EMsgGCGetPlayerCardItemInfoResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRequestSteamDatagramTicket: return "k_EMsgClientToGCRequestSteamDatagramTicket";
    case EDOTAGCMsg::k_EMsgClientToGCRequestSteamDatagramTicketResponse: return "k_EMsgClientToGCRequestSteamDatagramTicketResponse";
    case EDOTAGCMsg::k_EMsgGCToClientBattlePassRollupRequest: return "k_EMsgGCToClientBattlePassRollupRequest";
    case EDOTAGCMsg::k_EMsgGCToClientBattlePassRollupResponse: return "k_EMsgGCToClientBattlePassRollupResponse";
    case EDOTAGCMsg::k_EMsgClientToGCTransferSeasonalMMRRequest: return "k_EMsgClientToGCTransferSeasonalMMRRequest";
    case EDOTAGCMsg::k_EMsgClientToGCTransferSeasonalMMRResponse: return "k_EMsgClientToGCTransferSeasonalMMRResponse";
    case EDOTAGCMsg::k_EMsgGCToGCPublicChatCommunicationBan: return "k_EMsgGCToGCPublicChatCommunicationBan";
    case EDOTAGCMsg::k_EMsgGCToGCUpdateAccountInfo: return "k_EMsgGCToGCUpdateAccountInfo";
    case EDOTAGCMsg::k_EMsgGCChatReportPublicSpam: return "k_EMsgGCChatReportPublicSpam";
    case EDOTAGCMsg::k_EMsgClientToGCSetPartyBuilderOptions: return "k_EMsgClientToGCSetPartyBuilderOptions";
    case EDOTAGCMsg::k_EMsgClientToGCSetPartyBuilderOptionsResponse: return "k_EMsgClientToGCSetPartyBuilderOptionsResponse";
    case EDOTAGCMsg::k_EMsgGCToClientPlaytestStatus: return "k_EMsgGCToClientPlaytestStatus";
    case EDOTAGCMsg::k_EMsgClientToGCJoinPlaytest: return "k_EMsgClientToGCJoinPlaytest";
    case EDOTAGCMsg::k_EMsgClientToGCJoinPlaytestResponse: return "k_EMsgClientToGCJoinPlaytestResponse";
    case EDOTAGCMsg::k_EMsgLobbyPlaytestDetails: return "k_EMsgLobbyPlaytestDetails";
    case EDOTAGCMsg::k_EMsgDOTASetFavoriteTeam: return "k_EMsgDOTASetFavoriteTeam";
    case EDOTAGCMsg::k_EMsgGCToClientBattlePassRollupListRequest: return "k_EMsgGCToClientBattlePassRollupListRequest";
    case EDOTAGCMsg::k_EMsgGCToClientBattlePassRollupListResponse: return "k_EMsgGCToClientBattlePassRollupListResponse";
    case EDOTAGCMsg::k_EMsgDOTAClaimEventAction: return "k_EMsgDOTAClaimEventAction";
    case EDOTAGCMsg::k_EMsgDOTAClaimEventActionResponse: return "k_EMsgDOTAClaimEventActionResponse";
    case EDOTAGCMsg::k_EMsgDOTAGetPeriodicResource: return "k_EMsgDOTAGetPeriodicResource";
    case EDOTAGCMsg::k_EMsgDOTAGetPeriodicResourceResponse: return "k_EMsgDOTAGetPeriodicResourceResponse";
    case EDOTAGCMsg::k_EMsgDOTAPeriodicResourceUpdated: return "k_EMsgDOTAPeriodicResourceUpdated";
    case EDOTAGCMsg::k_EMsgServerToGCSpendWager: return "k_EMsgServerToGCSpendWager";
    case EDOTAGCMsg::k_EMsgGCToGCSignoutSpendWagerToken: return "k_EMsgGCToGCSignoutSpendWagerToken";
    case EDOTAGCMsg::k_EMsgSubmitTriviaQuestionAnswer: return "k_EMsgSubmitTriviaQuestionAnswer";
    case EDOTAGCMsg::k_EMsgSubmitTriviaQuestionAnswerResponse: return "k_EMsgSubmitTriviaQuestionAnswerResponse";
    case EDOTAGCMsg::k_EMsgClientToGCGiveTip: return "k_EMsgClientToGCGiveTip";
    case EDOTAGCMsg::k_EMsgClientToGCGiveTipResponse: return "k_EMsgClientToGCGiveTipResponse";
    case EDOTAGCMsg::k_EMsgStartTriviaSession: return "k_EMsgStartTriviaSession";
    case EDOTAGCMsg::k_EMsgStartTriviaSessionResponse: return "k_EMsgStartTriviaSessionResponse";
    case EDOTAGCMsg::k_EMsgAnchorPhoneNumberRequest: return "k_EMsgAnchorPhoneNumberRequest";
    case EDOTAGCMsg::k_EMsgAnchorPhoneNumberResponse: return "k_EMsgAnchorPhoneNumberResponse";
    case EDOTAGCMsg::k_EMsgUnanchorPhoneNumberRequest: return "k_EMsgUnanchorPhoneNumberRequest";
    case EDOTAGCMsg::k_EMsgUnanchorPhoneNumberResponse: return "k_EMsgUnanchorPhoneNumberResponse";
    case EDOTAGCMsg::k_EMsgGCToGCSignoutSpendRankWager: return "k_EMsgGCToGCSignoutSpendRankWager";
    case EDOTAGCMsg::k_EMsgGCToGCGetFavoriteTeam: return "k_EMsgGCToGCGetFavoriteTeam";
    case EDOTAGCMsg::k_EMsgGCToGCGetFavoriteTeamResponse: return "k_EMsgGCToGCGetFavoriteTeamResponse";
    case EDOTAGCMsg::k_EMsgSignOutEventGameData: return "k_EMsgSignOutEventGameData";
    case EDOTAGCMsg::k_EMsgClientToGCQuickStatsRequest: return "k_EMsgClientToGCQuickStatsRequest";
    case EDOTAGCMsg::k_EMsgClientToGCQuickStatsResponse: return "k_EMsgClientToGCQuickStatsResponse";
    case EDOTAGCMsg::k_EMsgGCToGCSubtractEventPointsFromUser: return "k_EMsgGCToGCSubtractEventPointsFromUser";
    case EDOTAGCMsg::k_EMsgSelectionPriorityChoiceRequest: return "k_EMsgSelectionPriorityChoiceRequest";
    case EDOTAGCMsg::k_EMsgSelectionPriorityChoiceResponse: return "k_EMsgSelectionPriorityChoiceResponse";
    case EDOTAGCMsg::k_EMsgGCToGCCompendiumInGamePredictionResults: return "k_EMsgGCToGCCompendiumInGamePredictionResults";
    case EDOTAGCMsg::k_EMsgGameAutographReward: return "k_EMsgGameAutographReward";
    case EDOTAGCMsg::k_EMsgGameAutographRewardResponse: return "k_EMsgGameAutographRewardResponse";
    case EDOTAGCMsg::k_EMsgDestroyLobbyRequest: return "k_EMsgDestroyLobbyRequest";
    case EDOTAGCMsg::k_EMsgDestroyLobbyResponse: return "k_EMsgDestroyLobbyResponse";
    case EDOTAGCMsg::k_EMsgPurchaseItemWithEventPoints: return "k_EMsgPurchaseItemWithEventPoints";
    case EDOTAGCMsg::k_EMsgPurchaseItemWithEventPointsResponse: return "k_EMsgPurchaseItemWithEventPointsResponse";
    case EDOTAGCMsg::k_EMsgServerToGCMatchPlayerItemPurchaseHistory: return "k_EMsgServerToGCMatchPlayerItemPurchaseHistory";
    case EDOTAGCMsg::k_EMsgGCToGCGrantPlusHeroMatchResults: return "k_EMsgGCToGCGrantPlusHeroMatchResults";
    case EDOTAGCMsg::k_EMsgServerToGCMatchStateHistory: return "k_EMsgServerToGCMatchStateHistory";
    case EDOTAGCMsg::k_EMsgPurchaseHeroRandomRelic: return "k_EMsgPurchaseHeroRandomRelic";
    case EDOTAGCMsg::k_EMsgPurchaseHeroRandomRelicResponse: return "k_EMsgPurchaseHeroRandomRelicResponse";
    case EDOTAGCMsg::k_EMsgClientToGCClaimEventActionUsingItem: return "k_EMsgClientToGCClaimEventActionUsingItem";
    case EDOTAGCMsg::k_EMsgClientToGCClaimEventActionUsingItemResponse: return "k_EMsgClientToGCClaimEventActionUsingItemResponse";
    case EDOTAGCMsg::k_EMsgPartyReadyCheckRequest: return "k_EMsgPartyReadyCheckRequest";
    case EDOTAGCMsg::k_EMsgPartyReadyCheckResponse: return "k_EMsgPartyReadyCheckResponse";
    case EDOTAGCMsg::k_EMsgPartyReadyCheckAcknowledge: return "k_EMsgPartyReadyCheckAcknowledge";
    case EDOTAGCMsg::k_EMsgGetRecentPlayTimeFriendsRequest: return "k_EMsgGetRecentPlayTimeFriendsRequest";
    case EDOTAGCMsg::k_EMsgGetRecentPlayTimeFriendsResponse: return "k_EMsgGetRecentPlayTimeFriendsResponse";
    case EDOTAGCMsg::k_EMsgGCToClientCommendNotification: return "k_EMsgGCToClientCommendNotification";
    case EDOTAGCMsg::k_EMsgProfileRequest: return "k_EMsgProfileRequest";
    case EDOTAGCMsg::k_EMsgProfileResponse: return "k_EMsgProfileResponse";
    case EDOTAGCMsg::k_EMsgProfileUpdate: return "k_EMsgProfileUpdate";
    case EDOTAGCMsg::k_EMsgProfileUpdateResponse: return "k_EMsgProfileUpdateResponse";
    case EDOTAGCMsg::k_EMsgHeroGlobalDataRequest: return "k_EMsgHeroGlobalDataRequest";
    case EDOTAGCMsg::k_EMsgHeroGlobalDataResponse: return "k_EMsgHeroGlobalDataResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRequestPlusWeeklyChallengeResult: return "k_EMsgClientToGCRequestPlusWeeklyChallengeResult";
    case EDOTAGCMsg::k_EMsgClientToGCRequestPlusWeeklyChallengeResultResponse: return "k_EMsgClientToGCRequestPlusWeeklyChallengeResultResponse";
    case EDOTAGCMsg::k_EMsgGCToGCGrantPlusPrepaidTime: return "k_EMsgGCToGCGrantPlusPrepaidTime";
    case EDOTAGCMsg::k_EMsgPrivateMetadataKeyRequest: return "k_EMsgPrivateMetadataKeyRequest";
    case EDOTAGCMsg::k_EMsgPrivateMetadataKeyResponse: return "k_EMsgPrivateMetadataKeyResponse";
    case EDOTAGCMsg::k_EMsgGCToGCReconcilePlusStatus: return "k_EMsgGCToGCReconcilePlusStatus";
    case EDOTAGCMsg::k_EMsgGCToGCCheckPlusStatus: return "k_EMsgGCToGCCheckPlusStatus";
    case EDOTAGCMsg::k_EMsgGCToGCCheckPlusStatusResponse: return "k_EMsgGCToGCCheckPlusStatusResponse";
    case EDOTAGCMsg::k_EMsgGCToGCReconcilePlusAutoGrantItems: return "k_EMsgGCToGCReconcilePlusAutoGrantItems";
    case EDOTAGCMsg::k_EMsgGCToGCReconcilePlusStatusUnreliable: return "k_EMsgGCToGCReconcilePlusStatusUnreliable";
    case EDOTAGCMsg::k_EMsgGCToClientCavernCrawlMapPathCompleted: return "k_EMsgGCToClientCavernCrawlMapPathCompleted";
    case EDOTAGCMsg::k_EMsgClientToGCCavernCrawlClaimRoom: return "k_EMsgClientToGCCavernCrawlClaimRoom";
    case EDOTAGCMsg::k_EMsgClientToGCCavernCrawlClaimRoomResponse: return "k_EMsgClientToGCCavernCrawlClaimRoomResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCavernCrawlUseItemOnRoom: return "k_EMsgClientToGCCavernCrawlUseItemOnRoom";
    case EDOTAGCMsg::k_EMsgClientToGCCavernCrawlUseItemOnRoomResponse: return "k_EMsgClientToGCCavernCrawlUseItemOnRoomResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCavernCrawlUseItemOnPath: return "k_EMsgClientToGCCavernCrawlUseItemOnPath";
    case EDOTAGCMsg::k_EMsgClientToGCCavernCrawlUseItemOnPathResponse: return "k_EMsgClientToGCCavernCrawlUseItemOnPathResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCavernCrawlRequestMapState: return "k_EMsgClientToGCCavernCrawlRequestMapState";
    case EDOTAGCMsg::k_EMsgClientToGCCavernCrawlRequestMapStateResponse: return "k_EMsgClientToGCCavernCrawlRequestMapStateResponse";
    case EDOTAGCMsg::k_EMsgSignOutTips: return "k_EMsgSignOutTips";
    case EDOTAGCMsg::k_EMsgClientToGCRequestEventPointLogV2: return "k_EMsgClientToGCRequestEventPointLogV2";
    case EDOTAGCMsg::k_EMsgClientToGCRequestEventPointLogResponseV2: return "k_EMsgClientToGCRequestEventPointLogResponseV2";
    case EDOTAGCMsg::k_EMsgClientToGCRequestEventTipsSummary: return "k_EMsgClientToGCRequestEventTipsSummary";
    case EDOTAGCMsg::k_EMsgClientToGCRequestEventTipsSummaryResponse: return "k_EMsgClientToGCRequestEventTipsSummaryResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRequestSocialFeed: return "k_EMsgClientToGCRequestSocialFeed";
    case EDOTAGCMsg::k_EMsgClientToGCRequestSocialFeedResponse: return "k_EMsgClientToGCRequestSocialFeedResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRequestSocialFeedComments: return "k_EMsgClientToGCRequestSocialFeedComments";
    case EDOTAGCMsg::k_EMsgClientToGCRequestSocialFeedCommentsResponse: return "k_EMsgClientToGCRequestSocialFeedCommentsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCavernCrawlGetClaimedRoomCount: return "k_EMsgClientToGCCavernCrawlGetClaimedRoomCount";
    case EDOTAGCMsg::k_EMsgClientToGCCavernCrawlGetClaimedRoomCountResponse: return "k_EMsgClientToGCCavernCrawlGetClaimedRoomCountResponse";
    case EDOTAGCMsg::k_EMsgGCToGCReconcilePlusAutoGrantItemsUnreliable: return "k_EMsgGCToGCReconcilePlusAutoGrantItemsUnreliable";
    case EDOTAGCMsg::k_EMsgServerToGCAddBroadcastTimelineEvent: return "k_EMsgServerToGCAddBroadcastTimelineEvent";
    case EDOTAGCMsg::k_EMsgGCToServerUpdateSteamBroadcasting: return "k_EMsgGCToServerUpdateSteamBroadcasting";
    case EDOTAGCMsg::k_EMsgClientToGCRecordContestVote: return "k_EMsgClientToGCRecordContestVote";
    case EDOTAGCMsg::k_EMsgGCToClientRecordContestVoteResponse: return "k_EMsgGCToClientRecordContestVoteResponse";
    case EDOTAGCMsg::k_EMsgGCToGCGrantAutograph: return "k_EMsgGCToGCGrantAutograph";
    case EDOTAGCMsg::k_EMsgGCToGCGrantAutographResponse: return "k_EMsgGCToGCGrantAutographResponse";
    case EDOTAGCMsg::k_EMsgSignOutConsumableUsage: return "k_EMsgSignOutConsumableUsage";
    case EDOTAGCMsg::k_EMsgLobbyEventGameDetails: return "k_EMsgLobbyEventGameDetails";
    case EDOTAGCMsg::k_EMsgGCToGCReconcileEventOwnership: return "k_EMsgGCToGCReconcileEventOwnership";
    case EDOTAGCMsg::k_EMsgConsumeEventSupportGrantItem: return "k_EMsgConsumeEventSupportGrantItem";
    case EDOTAGCMsg::k_EMsgConsumeEventSupportGrantItemResponse: return "k_EMsgConsumeEventSupportGrantItemResponse";
    case EDOTAGCMsg::k_EMsgGCToClientCavernCrawlMapUpdated: return "k_EMsgGCToClientCavernCrawlMapUpdated";
    case EDOTAGCMsg::k_EMsgServerToGCRequestPlayerRecentAccomplishments: return "k_EMsgServerToGCRequestPlayerRecentAccomplishments";
    case EDOTAGCMsg::k_EMsgServerToGCRequestPlayerRecentAccomplishmentsResponse: return "k_EMsgServerToGCRequestPlayerRecentAccomplishmentsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRequestPlayerRecentAccomplishments: return "k_EMsgClientToGCRequestPlayerRecentAccomplishments";
    case EDOTAGCMsg::k_EMsgClientToGCRequestPlayerRecentAccomplishmentsResponse: return "k_EMsgClientToGCRequestPlayerRecentAccomplishmentsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRequestPlayerHeroRecentAccomplishments: return "k_EMsgClientToGCRequestPlayerHeroRecentAccomplishments";
    case EDOTAGCMsg::k_EMsgClientToGCRequestPlayerHeroRecentAccomplishmentsResponse: return "k_EMsgClientToGCRequestPlayerHeroRecentAccomplishmentsResponse";
    case EDOTAGCMsg::k_EMsgSignOutEventActionGrants: return "k_EMsgSignOutEventActionGrants";
    case EDOTAGCMsg::k_EMsgClientToGCRequestPlayerCoachMatches: return "k_EMsgClientToGCRequestPlayerCoachMatches";
    case EDOTAGCMsg::k_EMsgClientToGCRequestPlayerCoachMatchesResponse: return "k_EMsgClientToGCRequestPlayerCoachMatchesResponse";
    case EDOTAGCMsg::k_EMsgClientToGCSubmitCoachTeammateRating: return "k_EMsgClientToGCSubmitCoachTeammateRating";
    case EDOTAGCMsg::k_EMsgClientToGCSubmitCoachTeammateRatingResponse: return "k_EMsgClientToGCSubmitCoachTeammateRatingResponse";
    case EDOTAGCMsg::k_EMsgGCToClientCoachTeammateRatingsChanged: return "k_EMsgGCToClientCoachTeammateRatingsChanged";
    case EDOTAGCMsg::k_EMsgClientToGCRequestPlayerCoachMatch: return "k_EMsgClientToGCRequestPlayerCoachMatch";
    case EDOTAGCMsg::k_EMsgClientToGCRequestPlayerCoachMatchResponse: return "k_EMsgClientToGCRequestPlayerCoachMatchResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRequestContestVotes: return "k_EMsgClientToGCRequestContestVotes";
    case EDOTAGCMsg::k_EMsgClientToGCRequestContestVotesResponse: return "k_EMsgClientToGCRequestContestVotesResponse";
    case EDOTAGCMsg::k_EMsgClientToGCMVPVoteTimeout: return "k_EMsgClientToGCMVPVoteTimeout";
    case EDOTAGCMsg::k_EMsgClientToGCMVPVoteTimeoutResponse: return "k_EMsgClientToGCMVPVoteTimeoutResponse";
    case EDOTAGCMsg::k_EMsgMatchMatchmakingStats: return "k_EMsgMatchMatchmakingStats";
    case EDOTAGCMsg::k_EMsgClientToGCSubmitPlayerMatchSurvey: return "k_EMsgClientToGCSubmitPlayerMatchSurvey";
    case EDOTAGCMsg::k_EMsgClientToGCSubmitPlayerMatchSurveyResponse: return "k_EMsgClientToGCSubmitPlayerMatchSurveyResponse";
    case EDOTAGCMsg::k_EMsgSQLGCToGCGrantAllHeroProgressAccount: return "k_EMsgSQLGCToGCGrantAllHeroProgressAccount";
    case EDOTAGCMsg::k_EMsgSQLGCToGCGrantAllHeroProgressVictory: return "k_EMsgSQLGCToGCGrantAllHeroProgressVictory";
    case EDOTAGCMsg::k_EMsgGCToGCGetAllHeroCurrent: return "k_EMsgGCToGCGetAllHeroCurrent";
    case EDOTAGCMsg::k_EMsgGCToGCGetAllHeroCurrentResponse: return "k_EMsgGCToGCGetAllHeroCurrentResponse";
    case EDOTAGCMsg::k_EMsgGCSubmitPlayerAvoidRequest: return "k_EMsgGCSubmitPlayerAvoidRequest";
    case EDOTAGCMsg::k_EMsgGCSubmitPlayerAvoidRequestResponse: return "k_EMsgGCSubmitPlayerAvoidRequestResponse";
    case EDOTAGCMsg::k_EMsgGCToClientNotificationsUpdated: return "k_EMsgGCToClientNotificationsUpdated";
    case EDOTAGCMsg::k_EMsgGCtoGCAssociatedExploiterAccountInfo: return "k_EMsgGCtoGCAssociatedExploiterAccountInfo";
    case EDOTAGCMsg::k_EMsgGCtoGCAssociatedExploiterAccountInfoResponse: return "k_EMsgGCtoGCAssociatedExploiterAccountInfoResponse";
    case EDOTAGCMsg::k_EMsgGCtoGCRequestRecalibrationCheck: return "k_EMsgGCtoGCRequestRecalibrationCheck";
    case EDOTAGCMsg::k_EMsgGCToClientVACReminder: return "k_EMsgGCToClientVACReminder";
    case EDOTAGCMsg::k_EMsgClientToGCUnderDraftBuy: return "k_EMsgClientToGCUnderDraftBuy";
    case EDOTAGCMsg::k_EMsgClientToGCUnderDraftBuyResponse: return "k_EMsgClientToGCUnderDraftBuyResponse";
    case EDOTAGCMsg::k_EMsgClientToGCUnderDraftReroll: return "k_EMsgClientToGCUnderDraftReroll";
    case EDOTAGCMsg::k_EMsgClientToGCUnderDraftRerollResponse: return "k_EMsgClientToGCUnderDraftRerollResponse";
    case EDOTAGCMsg::k_EMsgNeutralItemStats: return "k_EMsgNeutralItemStats";
    case EDOTAGCMsg::k_EMsgClientToGCCreateGuild: return "k_EMsgClientToGCCreateGuild";
    case EDOTAGCMsg::k_EMsgClientToGCCreateGuildResponse: return "k_EMsgClientToGCCreateGuildResponse";
    case EDOTAGCMsg::k_EMsgClientToGCSetGuildInfo: return "k_EMsgClientToGCSetGuildInfo";
    case EDOTAGCMsg::k_EMsgClientToGCSetGuildInfoResponse: return "k_EMsgClientToGCSetGuildInfoResponse";
    case EDOTAGCMsg::k_EMsgClientToGCAddGuildRole: return "k_EMsgClientToGCAddGuildRole";
    case EDOTAGCMsg::k_EMsgClientToGCAddGuildRoleResponse: return "k_EMsgClientToGCAddGuildRoleResponse";
    case EDOTAGCMsg::k_EMsgClientToGCModifyGuildRole: return "k_EMsgClientToGCModifyGuildRole";
    case EDOTAGCMsg::k_EMsgClientToGCModifyGuildRoleResponse: return "k_EMsgClientToGCModifyGuildRoleResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRemoveGuildRole: return "k_EMsgClientToGCRemoveGuildRole";
    case EDOTAGCMsg::k_EMsgClientToGCRemoveGuildRoleResponse: return "k_EMsgClientToGCRemoveGuildRoleResponse";
    case EDOTAGCMsg::k_EMsgClientToGCJoinGuild: return "k_EMsgClientToGCJoinGuild";
    case EDOTAGCMsg::k_EMsgClientToGCJoinGuildResponse: return "k_EMsgClientToGCJoinGuildResponse";
    case EDOTAGCMsg::k_EMsgClientToGCLeaveGuild: return "k_EMsgClientToGCLeaveGuild";
    case EDOTAGCMsg::k_EMsgClientToGCLeaveGuildResponse: return "k_EMsgClientToGCLeaveGuildResponse";
    case EDOTAGCMsg::k_EMsgClientToGCInviteToGuild: return "k_EMsgClientToGCInviteToGuild";
    case EDOTAGCMsg::k_EMsgClientToGCInviteToGuildResponse: return "k_EMsgClientToGCInviteToGuildResponse";
    case EDOTAGCMsg::k_EMsgClientToGCDeclineInviteToGuild: return "k_EMsgClientToGCDeclineInviteToGuild";
    case EDOTAGCMsg::k_EMsgClientToGCDeclineInviteToGuildResponse: return "k_EMsgClientToGCDeclineInviteToGuildResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCancelInviteToGuild: return "k_EMsgClientToGCCancelInviteToGuild";
    case EDOTAGCMsg::k_EMsgClientToGCCancelInviteToGuildResponse: return "k_EMsgClientToGCCancelInviteToGuildResponse";
    case EDOTAGCMsg::k_EMsgClientToGCKickGuildMember: return "k_EMsgClientToGCKickGuildMember";
    case EDOTAGCMsg::k_EMsgClientToGCKickGuildMemberResponse: return "k_EMsgClientToGCKickGuildMemberResponse";
    case EDOTAGCMsg::k_EMsgClientToGCSetGuildMemberRole: return "k_EMsgClientToGCSetGuildMemberRole";
    case EDOTAGCMsg::k_EMsgClientToGCSetGuildMemberRoleResponse: return "k_EMsgClientToGCSetGuildMemberRoleResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRequestGuildData: return "k_EMsgClientToGCRequestGuildData";
    case EDOTAGCMsg::k_EMsgClientToGCRequestGuildDataResponse: return "k_EMsgClientToGCRequestGuildDataResponse";
    case EDOTAGCMsg::k_EMsgGCToClientGuildDataUpdated: return "k_EMsgGCToClientGuildDataUpdated";
    case EDOTAGCMsg::k_EMsgClientToGCRequestGuildMembership: return "k_EMsgClientToGCRequestGuildMembership";
    case EDOTAGCMsg::k_EMsgClientToGCRequestGuildMembershipResponse: return "k_EMsgClientToGCRequestGuildMembershipResponse";
    case EDOTAGCMsg::k_EMsgGCToClientGuildMembershipUpdated: return "k_EMsgGCToClientGuildMembershipUpdated";
    case EDOTAGCMsg::k_EMsgClientToGCAcceptInviteToGuild: return "k_EMsgClientToGCAcceptInviteToGuild";
    case EDOTAGCMsg::k_EMsgClientToGCAcceptInviteToGuildResponse: return "k_EMsgClientToGCAcceptInviteToGuildResponse";
    case EDOTAGCMsg::k_EMsgClientToGCSetGuildRoleOrder: return "k_EMsgClientToGCSetGuildRoleOrder";
    case EDOTAGCMsg::k_EMsgClientToGCSetGuildRoleOrderResponse: return "k_EMsgClientToGCSetGuildRoleOrderResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRequestGuildFeed: return "k_EMsgClientToGCRequestGuildFeed";
    case EDOTAGCMsg::k_EMsgClientToGCRequestGuildFeedResponse: return "k_EMsgClientToGCRequestGuildFeedResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRequestAccountGuildEventData: return "k_EMsgClientToGCRequestAccountGuildEventData";
    case EDOTAGCMsg::k_EMsgClientToGCRequestAccountGuildEventDataResponse: return "k_EMsgClientToGCRequestAccountGuildEventDataResponse";
    case EDOTAGCMsg::k_EMsgGCToClientAccountGuildEventDataUpdated: return "k_EMsgGCToClientAccountGuildEventDataUpdated";
    case EDOTAGCMsg::k_EMsgClientToGCRequestActiveGuildContracts: return "k_EMsgClientToGCRequestActiveGuildContracts";
    case EDOTAGCMsg::k_EMsgClientToGCRequestActiveGuildContractsResponse: return "k_EMsgClientToGCRequestActiveGuildContractsResponse";
    case EDOTAGCMsg::k_EMsgGCToClientActiveGuildContractsUpdated: return "k_EMsgGCToClientActiveGuildContractsUpdated";
    case EDOTAGCMsg::k_EMsgGCToClientGuildFeedUpdated: return "k_EMsgGCToClientGuildFeedUpdated";
    case EDOTAGCMsg::k_EMsgClientToGCSelectGuildContract: return "k_EMsgClientToGCSelectGuildContract";
    case EDOTAGCMsg::k_EMsgClientToGCSelectGuildContractResponse: return "k_EMsgClientToGCSelectGuildContractResponse";
    case EDOTAGCMsg::k_EMsgGCToGCCompleteGuildContracts: return "k_EMsgGCToGCCompleteGuildContracts";
    case EDOTAGCMsg::k_EMsgClientToGCAddPlayerToGuildChat: return "k_EMsgClientToGCAddPlayerToGuildChat";
    case EDOTAGCMsg::k_EMsgClientToGCAddPlayerToGuildChatResponse: return "k_EMsgClientToGCAddPlayerToGuildChatResponse";
    case EDOTAGCMsg::k_EMsgClientToGCUnderDraftSell: return "k_EMsgClientToGCUnderDraftSell";
    case EDOTAGCMsg::k_EMsgClientToGCUnderDraftSellResponse: return "k_EMsgClientToGCUnderDraftSellResponse";
    case EDOTAGCMsg::k_EMsgClientToGCUnderDraftRequest: return "k_EMsgClientToGCUnderDraftRequest";
    case EDOTAGCMsg::k_EMsgClientToGCUnderDraftResponse: return "k_EMsgClientToGCUnderDraftResponse";
    case EDOTAGCMsg::k_EMsgClientToGCUnderDraftRedeemReward: return "k_EMsgClientToGCUnderDraftRedeemReward";
    case EDOTAGCMsg::k_EMsgClientToGCUnderDraftRedeemRewardResponse: return "k_EMsgClientToGCUnderDraftRedeemRewardResponse";
    case EDOTAGCMsg::k_EMsgGCToServerLobbyHeroBanRates: return "k_EMsgGCToServerLobbyHeroBanRates";
    case EDOTAGCMsg::k_EMsgSignOutGuildContractProgress: return "k_EMsgSignOutGuildContractProgress";
    case EDOTAGCMsg::k_EMsgSignOutMVPStats: return "k_EMsgSignOutMVPStats";
    case EDOTAGCMsg::k_EMsgClientToGCRequestActiveGuildChallenge: return "k_EMsgClientToGCRequestActiveGuildChallenge";
    case EDOTAGCMsg::k_EMsgClientToGCRequestActiveGuildChallengeResponse: return "k_EMsgClientToGCRequestActiveGuildChallengeResponse";
    case EDOTAGCMsg::k_EMsgGCToClientActiveGuildChallengeUpdated: return "k_EMsgGCToClientActiveGuildChallengeUpdated";
    case EDOTAGCMsg::k_EMsgClientToGCRequestReporterUpdates: return "k_EMsgClientToGCRequestReporterUpdates";
    case EDOTAGCMsg::k_EMsgClientToGCRequestReporterUpdatesResponse: return "k_EMsgClientToGCRequestReporterUpdatesResponse";
    case EDOTAGCMsg::k_EMsgClientToGCAcknowledgeReporterUpdates: return "k_EMsgClientToGCAcknowledgeReporterUpdates";
    case EDOTAGCMsg::k_EMsgSignOutGuildChallengeProgress: return "k_EMsgSignOutGuildChallengeProgress";
    case EDOTAGCMsg::k_EMsgClientToGCRequestGuildEventMembers: return "k_EMsgClientToGCRequestGuildEventMembers";
    case EDOTAGCMsg::k_EMsgClientToGCRequestGuildEventMembersResponse: return "k_EMsgClientToGCRequestGuildEventMembersResponse";
    case EDOTAGCMsg::k_EMsgClientToGCReportGuildContent: return "k_EMsgClientToGCReportGuildContent";
    case EDOTAGCMsg::k_EMsgClientToGCReportGuildContentResponse: return "k_EMsgClientToGCReportGuildContentResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRequestAccountGuildPersonaInfo: return "k_EMsgClientToGCRequestAccountGuildPersonaInfo";
    case EDOTAGCMsg::k_EMsgClientToGCRequestAccountGuildPersonaInfoResponse: return "k_EMsgClientToGCRequestAccountGuildPersonaInfoResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRequestAccountGuildPersonaInfoBatch: return "k_EMsgClientToGCRequestAccountGuildPersonaInfoBatch";
    case EDOTAGCMsg::k_EMsgClientToGCRequestAccountGuildPersonaInfoBatchResponse: return "k_EMsgClientToGCRequestAccountGuildPersonaInfoBatchResponse";
    case EDOTAGCMsg::k_EMsgGCToClientUnderDraftGoldUpdated: return "k_EMsgGCToClientUnderDraftGoldUpdated";
    case EDOTAGCMsg::k_EMsgSignOutBounties: return "k_EMsgSignOutBounties";
    case EDOTAGCMsg::k_EMsgLobbyFeaturedGamemodeProgress: return "k_EMsgLobbyFeaturedGamemodeProgress";
    case EDOTAGCMsg::k_EMsgLobbyGauntletProgress: return "k_EMsgLobbyGauntletProgress";
    case EDOTAGCMsg::k_EMsgClientToGCSubmitDraftTriviaMatchAnswer: return "k_EMsgClientToGCSubmitDraftTriviaMatchAnswer";
    case EDOTAGCMsg::k_EMsgClientToGCSubmitDraftTriviaMatchAnswerResponse: return "k_EMsgClientToGCSubmitDraftTriviaMatchAnswerResponse";
    case EDOTAGCMsg::k_EMsgGCToGCSignoutSpendBounty: return "k_EMsgGCToGCSignoutSpendBounty";
    case EDOTAGCMsg::k_EMsgClientToGCApplyGauntletTicket: return "k_EMsgClientToGCApplyGauntletTicket";
    case EDOTAGCMsg::k_EMsgClientToGCUnderDraftRollBackBench: return "k_EMsgClientToGCUnderDraftRollBackBench";
    case EDOTAGCMsg::k_EMsgClientToGCUnderDraftRollBackBenchResponse: return "k_EMsgClientToGCUnderDraftRollBackBenchResponse";
    case EDOTAGCMsg::k_EMsgServerToGCGetGuildContracts: return "k_EMsgServerToGCGetGuildContracts";
    case EDOTAGCMsg::k_EMsgServerToGCGetGuildContractsResponse: return "k_EMsgServerToGCGetGuildContractsResponse";
    case EDOTAGCMsg::k_EMsgLobbyEventGameData: return "k_EMsgLobbyEventGameData";
    case EDOTAGCMsg::k_EMsgGCToClientGuildMembersDataUpdated: return "k_EMsgGCToClientGuildMembersDataUpdated";
    case EDOTAGCMsg::k_EMsgSignOutReportActivityMarkers: return "k_EMsgSignOutReportActivityMarkers";
    case EDOTAGCMsg::k_EMsgSignOutDiretideCandy: return "k_EMsgSignOutDiretideCandy";
    case EDOTAGCMsg::k_EMsgClientToGCGetOWMatchDetails: return "k_EMsgClientToGCGetOWMatchDetails";
    case EDOTAGCMsg::k_EMsgClientToGCGetOWMatchDetailsResponse: return "k_EMsgClientToGCGetOWMatchDetailsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCSubmitOWConviction: return "k_EMsgClientToGCSubmitOWConviction";
    case EDOTAGCMsg::k_EMsgClientToGCSubmitOWConvictionResponse: return "k_EMsgClientToGCSubmitOWConvictionResponse";
    case EDOTAGCMsg::k_EMsgGCToGCGetAccountSteamChina: return "k_EMsgGCToGCGetAccountSteamChina";
    case EDOTAGCMsg::k_EMsgGCToGCGetAccountSteamChinaResponse: return "k_EMsgGCToGCGetAccountSteamChinaResponse";
    case EDOTAGCMsg::k_EMsgClientToGCClaimLeaderboardRewards: return "k_EMsgClientToGCClaimLeaderboardRewards";
    case EDOTAGCMsg::k_EMsgClientToGCClaimLeaderboardRewardsResponse: return "k_EMsgClientToGCClaimLeaderboardRewardsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRecalibrateMMR: return "k_EMsgClientToGCRecalibrateMMR";
    case EDOTAGCMsg::k_EMsgClientToGCRecalibrateMMRResponse: return "k_EMsgClientToGCRecalibrateMMRResponse";
    case EDOTAGCMsg::k_EMsgGCToGCGrantEventPointActionList: return "k_EMsgGCToGCGrantEventPointActionList";
    case EDOTAGCMsg::k_EMsgClientToGCChinaSSAURLRequest: return "k_EMsgClientToGCChinaSSAURLRequest";
    case EDOTAGCMsg::k_EMsgClientToGCChinaSSAURLResponse: return "k_EMsgClientToGCChinaSSAURLResponse";
    case EDOTAGCMsg::k_EMsgClientToGCChinaSSAAcceptedRequest: return "k_EMsgClientToGCChinaSSAAcceptedRequest";
    case EDOTAGCMsg::k_EMsgClientToGCChinaSSAAcceptedResponse: return "k_EMsgClientToGCChinaSSAAcceptedResponse";
    case EDOTAGCMsg::k_EMsgSignOutOverwatchSuspicion: return "k_EMsgSignOutOverwatchSuspicion";
    case EDOTAGCMsg::k_EMsgServerToGCGetSuspicionConfig: return "k_EMsgServerToGCGetSuspicionConfig";
    case EDOTAGCMsg::k_EMsgServerToGCGetSuspicionConfigResponse: return "k_EMsgServerToGCGetSuspicionConfigResponse";
    case EDOTAGCMsg::k_EMsgGCToGCGrantPlusHeroChallengeMatchResults: return "k_EMsgGCToGCGrantPlusHeroChallengeMatchResults";
    case EDOTAGCMsg::k_EMsgGCToClientOverwatchCasesAvailable: return "k_EMsgGCToClientOverwatchCasesAvailable";
    case EDOTAGCMsg::k_EMsgServerToGCAccountCheck: return "k_EMsgServerToGCAccountCheck";
    case EDOTAGCMsg::k_EMsgClientToGCStartWatchingOverwatch: return "k_EMsgClientToGCStartWatchingOverwatch";
    case EDOTAGCMsg::k_EMsgClientToGCStopWatchingOverwatch: return "k_EMsgClientToGCStopWatchingOverwatch";
    case EDOTAGCMsg::k_EMsgSignOutPerfData: return "k_EMsgSignOutPerfData";
    case EDOTAGCMsg::k_EMsgClientToGCGetDPCFavorites: return "k_EMsgClientToGCGetDPCFavorites";
    case EDOTAGCMsg::k_EMsgClientToGCGetDPCFavoritesResponse: return "k_EMsgClientToGCGetDPCFavoritesResponse";
    case EDOTAGCMsg::k_EMsgClientToGCSetDPCFavoriteState: return "k_EMsgClientToGCSetDPCFavoriteState";
    case EDOTAGCMsg::k_EMsgClientToGCSetDPCFavoriteStateResponse: return "k_EMsgClientToGCSetDPCFavoriteStateResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverwatchReplayError: return "k_EMsgClientToGCOverwatchReplayError";
    case EDOTAGCMsg::k_EMsgServerToGCPlayerChallengeHistory: return "k_EMsgServerToGCPlayerChallengeHistory";
    case EDOTAGCMsg::k_EMsgSignOutBanData: return "k_EMsgSignOutBanData";
    case EDOTAGCMsg::k_EMsgWebapiDPCSeasonResults: return "k_EMsgWebapiDPCSeasonResults";
    case EDOTAGCMsg::k_EMsgClientToGCCoachFriend: return "k_EMsgClientToGCCoachFriend";
    case EDOTAGCMsg::k_EMsgClientToGCCoachFriendResponse: return "k_EMsgClientToGCCoachFriendResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRequestPrivateCoachingSession: return "k_EMsgClientToGCRequestPrivateCoachingSession";
    case EDOTAGCMsg::k_EMsgClientToGCRequestPrivateCoachingSessionResponse: return "k_EMsgClientToGCRequestPrivateCoachingSessionResponse";
    case EDOTAGCMsg::k_EMsgClientToGCAcceptPrivateCoachingSession: return "k_EMsgClientToGCAcceptPrivateCoachingSession";
    case EDOTAGCMsg::k_EMsgClientToGCAcceptPrivateCoachingSessionResponse: return "k_EMsgClientToGCAcceptPrivateCoachingSessionResponse";
    case EDOTAGCMsg::k_EMsgClientToGCLeavePrivateCoachingSession: return "k_EMsgClientToGCLeavePrivateCoachingSession";
    case EDOTAGCMsg::k_EMsgClientToGCLeavePrivateCoachingSessionResponse: return "k_EMsgClientToGCLeavePrivateCoachingSessionResponse";
    case EDOTAGCMsg::k_EMsgClientToGCGetCurrentPrivateCoachingSession: return "k_EMsgClientToGCGetCurrentPrivateCoachingSession";
    case EDOTAGCMsg::k_EMsgClientToGCGetCurrentPrivateCoachingSessionResponse: return "k_EMsgClientToGCGetCurrentPrivateCoachingSessionResponse";
    case EDOTAGCMsg::k_EMsgGCToClientPrivateCoachingSessionUpdated: return "k_EMsgGCToClientPrivateCoachingSessionUpdated";
    case EDOTAGCMsg::k_EMsgClientToGCSubmitPrivateCoachingSessionRating: return "k_EMsgClientToGCSubmitPrivateCoachingSessionRating";
    case EDOTAGCMsg::k_EMsgClientToGCSubmitPrivateCoachingSessionRatingResponse: return "k_EMsgClientToGCSubmitPrivateCoachingSessionRatingResponse";
    case EDOTAGCMsg::k_EMsgClientToGCGetAvailablePrivateCoachingSessions: return "k_EMsgClientToGCGetAvailablePrivateCoachingSessions";
    case EDOTAGCMsg::k_EMsgClientToGCGetAvailablePrivateCoachingSessionsResponse: return "k_EMsgClientToGCGetAvailablePrivateCoachingSessionsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCGetAvailablePrivateCoachingSessionsSummary: return "k_EMsgClientToGCGetAvailablePrivateCoachingSessionsSummary";
    case EDOTAGCMsg::k_EMsgClientToGCGetAvailablePrivateCoachingSessionsSummaryResponse: return "k_EMsgClientToGCGetAvailablePrivateCoachingSessionsSummaryResponse";
    case EDOTAGCMsg::k_EMsgClientToGCJoinPrivateCoachingSessionLobby: return "k_EMsgClientToGCJoinPrivateCoachingSessionLobby";
    case EDOTAGCMsg::k_EMsgClientToGCJoinPrivateCoachingSessionLobbyResponse: return "k_EMsgClientToGCJoinPrivateCoachingSessionLobbyResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRespondToCoachFriendRequest: return "k_EMsgClientToGCRespondToCoachFriendRequest";
    case EDOTAGCMsg::k_EMsgClientToGCRespondToCoachFriendRequestResponse: return "k_EMsgClientToGCRespondToCoachFriendRequestResponse";
    case EDOTAGCMsg::k_EMsgClientToGCSetEventActiveSeasonID: return "k_EMsgClientToGCSetEventActiveSeasonID";
    case EDOTAGCMsg::k_EMsgClientToGCSetEventActiveSeasonIDResponse: return "k_EMsgClientToGCSetEventActiveSeasonIDResponse";
    case EDOTAGCMsg::k_EMsgServerToGCMatchPlayerNeutralItemEquipHistory: return "k_EMsgServerToGCMatchPlayerNeutralItemEquipHistory";
    case EDOTAGCMsg::k_EMsgServerToGCCompendiumChosenInGamePredictions: return "k_EMsgServerToGCCompendiumChosenInGamePredictions";
    case EDOTAGCMsg::k_EMsgClientToGCCreateTeamPlayerCardPack: return "k_EMsgClientToGCCreateTeamPlayerCardPack";
    case EDOTAGCMsg::k_EMsgClientToGCCreateTeamPlayerCardPackResponse: return "k_EMsgClientToGCCreateTeamPlayerCardPackResponse";
    case EDOTAGCMsg::k_EMsgGCToServerSubmitCheerData: return "k_EMsgGCToServerSubmitCheerData";
    case EDOTAGCMsg::k_EMsgGCToServerCheerConfig: return "k_EMsgGCToServerCheerConfig";
    case EDOTAGCMsg::k_EMsgServerToGCGetCheerConfig: return "k_EMsgServerToGCGetCheerConfig";
    case EDOTAGCMsg::k_EMsgServerToGCGetCheerConfigResponse: return "k_EMsgServerToGCGetCheerConfigResponse";
    case EDOTAGCMsg::k_EMsgGCToGCGrantAutographByID: return "k_EMsgGCToGCGrantAutographByID";
    case EDOTAGCMsg::k_EMsgGCToServerCheerScalesOverride: return "k_EMsgGCToServerCheerScalesOverride";
    case EDOTAGCMsg::k_EMsgGCToServerGetCheerState: return "k_EMsgGCToServerGetCheerState";
    case EDOTAGCMsg::k_EMsgServerToGCReportCheerState: return "k_EMsgServerToGCReportCheerState";
    case EDOTAGCMsg::k_EMsgGCToServerScenarioSave: return "k_EMsgGCToServerScenarioSave";
    case EDOTAGCMsg::k_EMsgGCToServerAbilityDraftLobbyData: return "k_EMsgGCToServerAbilityDraftLobbyData";
    case EDOTAGCMsg::k_EMsgSignOutReportCommunications: return "k_EMsgSignOutReportCommunications";
    case EDOTAGCMsg::k_EMsgClientToGCBatchGetPlayerCardRosterRequest: return "k_EMsgClientToGCBatchGetPlayerCardRosterRequest";
    case EDOTAGCMsg::k_EMsgClientToGCBatchGetPlayerCardRosterResponse: return "k_EMsgClientToGCBatchGetPlayerCardRosterResponse";
    case EDOTAGCMsg::k_EMsgClientToGCGetStickerbookRequest: return "k_EMsgClientToGCGetStickerbookRequest";
    case EDOTAGCMsg::k_EMsgClientToGCGetStickerbookResponse: return "k_EMsgClientToGCGetStickerbookResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCreateStickerbookPageRequest: return "k_EMsgClientToGCCreateStickerbookPageRequest";
    case EDOTAGCMsg::k_EMsgClientToGCCreateStickerbookPageResponse: return "k_EMsgClientToGCCreateStickerbookPageResponse";
    case EDOTAGCMsg::k_EMsgClientToGCDeleteStickerbookPageRequest: return "k_EMsgClientToGCDeleteStickerbookPageRequest";
    case EDOTAGCMsg::k_EMsgClientToGCDeleteStickerbookPageResponse: return "k_EMsgClientToGCDeleteStickerbookPageResponse";
    case EDOTAGCMsg::k_EMsgClientToGCPlaceStickersRequest: return "k_EMsgClientToGCPlaceStickersRequest";
    case EDOTAGCMsg::k_EMsgClientToGCPlaceStickersResponse: return "k_EMsgClientToGCPlaceStickersResponse";
    case EDOTAGCMsg::k_EMsgClientToGCPlaceCollectionStickersRequest: return "k_EMsgClientToGCPlaceCollectionStickersRequest";
    case EDOTAGCMsg::k_EMsgClientToGCPlaceCollectionStickersResponse: return "k_EMsgClientToGCPlaceCollectionStickersResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOrderStickerbookTeamPageRequest: return "k_EMsgClientToGCOrderStickerbookTeamPageRequest";
    case EDOTAGCMsg::k_EMsgClientToGCOrderStickerbookTeamPageResponse: return "k_EMsgClientToGCOrderStickerbookTeamPageResponse";
    case EDOTAGCMsg::k_EMsgServerToGCGetStickerHeroes: return "k_EMsgServerToGCGetStickerHeroes";
    case EDOTAGCMsg::k_EMsgServerToGCGetStickerHeroesResponse: return "k_EMsgServerToGCGetStickerHeroesResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopGetUserData: return "k_EMsgClientToGCCandyShopGetUserData";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopGetUserDataResponse: return "k_EMsgClientToGCCandyShopGetUserDataResponse";
    case EDOTAGCMsg::k_EMsgGCToClientCandyShopUserDataUpdated: return "k_EMsgGCToClientCandyShopUserDataUpdated";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopPurchaseReward: return "k_EMsgClientToGCCandyShopPurchaseReward";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopPurchaseRewardResponse: return "k_EMsgClientToGCCandyShopPurchaseRewardResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopDoExchange: return "k_EMsgClientToGCCandyShopDoExchange";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopDoExchangeResponse: return "k_EMsgClientToGCCandyShopDoExchangeResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopDoVariableExchange: return "k_EMsgClientToGCCandyShopDoVariableExchange";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopDoVariableExchangeResponse: return "k_EMsgClientToGCCandyShopDoVariableExchangeResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopRerollRewards: return "k_EMsgClientToGCCandyShopRerollRewards";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopRerollRewardsResponse: return "k_EMsgClientToGCCandyShopRerollRewardsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCSetHeroSticker: return "k_EMsgClientToGCSetHeroSticker";
    case EDOTAGCMsg::k_EMsgClientToGCSetHeroStickerResponse: return "k_EMsgClientToGCSetHeroStickerResponse";
    case EDOTAGCMsg::k_EMsgClientToGCGetHeroStickers: return "k_EMsgClientToGCGetHeroStickers";
    case EDOTAGCMsg::k_EMsgClientToGCGetHeroStickersResponse: return "k_EMsgClientToGCGetHeroStickersResponse";
    case EDOTAGCMsg::k_EMsgClientToGCSetFavoritePage: return "k_EMsgClientToGCSetFavoritePage";
    case EDOTAGCMsg::k_EMsgClientToGCSetFavoritePageResponse: return "k_EMsgClientToGCSetFavoritePageResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopDevGrantCandy: return "k_EMsgClientToGCCandyShopDevGrantCandy";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopDevGrantCandyResponse: return "k_EMsgClientToGCCandyShopDevGrantCandyResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopDevClearInventory: return "k_EMsgClientToGCCandyShopDevClearInventory";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopDevClearInventoryResponse: return "k_EMsgClientToGCCandyShopDevClearInventoryResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopOpenBags: return "k_EMsgClientToGCCandyShopOpenBags";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopOpenBagsResponse: return "k_EMsgClientToGCCandyShopOpenBagsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopDevGrantCandyBags: return "k_EMsgClientToGCCandyShopDevGrantCandyBags";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopDevGrantCandyBagsResponse: return "k_EMsgClientToGCCandyShopDevGrantCandyBagsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopDevShuffleExchange: return "k_EMsgClientToGCCandyShopDevShuffleExchange";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopDevShuffleExchangeResponse: return "k_EMsgClientToGCCandyShopDevShuffleExchangeResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopDevGrantRerollCharges: return "k_EMsgClientToGCCandyShopDevGrantRerollCharges";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopDevGrantRerollChargesResponse: return "k_EMsgClientToGCCandyShopDevGrantRerollChargesResponse";
    case EDOTAGCMsg::k_EMsgLobbyAdditionalAccountData: return "k_EMsgLobbyAdditionalAccountData";
    case EDOTAGCMsg::k_EMsgServerToGCLobbyInitialized: return "k_EMsgServerToGCLobbyInitialized";
    case EDOTAGCMsg::k_EMsgClientToGCCollectorsCacheAvailableDataRequest: return "k_EMsgClientToGCCollectorsCacheAvailableDataRequest";
    case EDOTAGCMsg::k_EMsgGCToClientCollectorsCacheAvailableDataResponse: return "k_EMsgGCToClientCollectorsCacheAvailableDataResponse";
    case EDOTAGCMsg::k_EMsgClientToGCUploadMatchClip: return "k_EMsgClientToGCUploadMatchClip";
    case EDOTAGCMsg::k_EMsgGCToClientUploadMatchClipResponse: return "k_EMsgGCToClientUploadMatchClipResponse";
    case EDOTAGCMsg::k_EMsgSignOutMuertaMinigame: return "k_EMsgSignOutMuertaMinigame";
    case EDOTAGCMsg::k_EMsgGCToServerLobbyHeroRoleStats: return "k_EMsgGCToServerLobbyHeroRoleStats";
    case EDOTAGCMsg::k_EMsgClientToGCRankRequest: return "k_EMsgClientToGCRankRequest";
    case EDOTAGCMsg::k_EMsgGCToClientRankResponse: return "k_EMsgGCToClientRankResponse";
    case EDOTAGCMsg::k_EMsgGCToClientRankUpdate: return "k_EMsgGCToClientRankUpdate";
    case EDOTAGCMsg::k_EMsgSignOutMapStats: return "k_EMsgSignOutMapStats";
    case EDOTAGCMsg::k_EMsgClientToGCMapStatsRequest: return "k_EMsgClientToGCMapStatsRequest";
    case EDOTAGCMsg::k_EMsgGCToClientMapStatsResponse: return "k_EMsgGCToClientMapStatsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseGetUserData: return "k_EMsgClientToGCShowcaseGetUserData";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseGetUserDataResponse: return "k_EMsgClientToGCShowcaseGetUserDataResponse";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseSetUserData: return "k_EMsgClientToGCShowcaseSetUserData";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseSetUserDataResponse: return "k_EMsgClientToGCShowcaseSetUserDataResponse";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingGetData: return "k_EMsgClientToGCFantasyCraftingGetData";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingGetDataResponse: return "k_EMsgClientToGCFantasyCraftingGetDataResponse";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingPerformOperation: return "k_EMsgClientToGCFantasyCraftingPerformOperation";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingPerformOperationResponse: return "k_EMsgClientToGCFantasyCraftingPerformOperationResponse";
    case EDOTAGCMsg::k_EMsgGCToClientFantasyCraftingGetDataUpdated: return "k_EMsgGCToClientFantasyCraftingGetDataUpdated";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingDevModifyTablet: return "k_EMsgClientToGCFantasyCraftingDevModifyTablet";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingDevModifyTabletResponse: return "k_EMsgClientToGCFantasyCraftingDevModifyTabletResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRoadToTIGetQuests: return "k_EMsgClientToGCRoadToTIGetQuests";
    case EDOTAGCMsg::k_EMsgClientToGCRoadToTIGetQuestsResponse: return "k_EMsgClientToGCRoadToTIGetQuestsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRoadToTIGetActiveQuest: return "k_EMsgClientToGCRoadToTIGetActiveQuest";
    case EDOTAGCMsg::k_EMsgClientToGCRoadToTIGetActiveQuestResponse: return "k_EMsgClientToGCRoadToTIGetActiveQuestResponse";
    case EDOTAGCMsg::k_EMsgClientToGCBingoGetUserData: return "k_EMsgClientToGCBingoGetUserData";
    case EDOTAGCMsg::k_EMsgClientToGCBingoGetUserDataResponse: return "k_EMsgClientToGCBingoGetUserDataResponse";
    case EDOTAGCMsg::k_EMsgClientToGCBingoClaimRow: return "k_EMsgClientToGCBingoClaimRow";
    case EDOTAGCMsg::k_EMsgClientToGCBingoClaimRowResponse: return "k_EMsgClientToGCBingoClaimRowResponse";
    case EDOTAGCMsg::k_EMsgClientToGCBingoDevRerollCard: return "k_EMsgClientToGCBingoDevRerollCard";
    case EDOTAGCMsg::k_EMsgClientToGCBingoDevRerollCardResponse: return "k_EMsgClientToGCBingoDevRerollCardResponse";
    case EDOTAGCMsg::k_EMsgClientToGCBingoGetStatsData: return "k_EMsgClientToGCBingoGetStatsData";
    case EDOTAGCMsg::k_EMsgClientToGCBingoGetStatsDataResponse: return "k_EMsgClientToGCBingoGetStatsDataResponse";
    case EDOTAGCMsg::k_EMsgGCToClientBingoUserDataUpdated: return "k_EMsgGCToClientBingoUserDataUpdated";
    case EDOTAGCMsg::k_EMsgGCToClientRoadToTIQuestDataUpdated: return "k_EMsgGCToClientRoadToTIQuestDataUpdated";
    case EDOTAGCMsg::k_EMsgClientToGCRoadToTIUseItem: return "k_EMsgClientToGCRoadToTIUseItem";
    case EDOTAGCMsg::k_EMsgClientToGCRoadToTIUseItemResponse: return "k_EMsgClientToGCRoadToTIUseItemResponse";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseSubmitReport: return "k_EMsgClientToGCShowcaseSubmitReport";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseSubmitReportResponse: return "k_EMsgClientToGCShowcaseSubmitReportResponse";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseAdminGetReportsRollupList: return "k_EMsgClientToGCShowcaseAdminGetReportsRollupList";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseAdminGetReportsRollupListResponse: return "k_EMsgClientToGCShowcaseAdminGetReportsRollupListResponse";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseAdminGetReportsRollup: return "k_EMsgClientToGCShowcaseAdminGetReportsRollup";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseAdminGetReportsRollupResponse: return "k_EMsgClientToGCShowcaseAdminGetReportsRollupResponse";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseAdminGetUserDetails: return "k_EMsgClientToGCShowcaseAdminGetUserDetails";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseAdminGetUserDetailsResponse: return "k_EMsgClientToGCShowcaseAdminGetUserDetailsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseAdminConvict: return "k_EMsgClientToGCShowcaseAdminConvict";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseAdminConvictResponse: return "k_EMsgClientToGCShowcaseAdminConvictResponse";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseAdminExonerate: return "k_EMsgClientToGCShowcaseAdminExonerate";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseAdminExonerateResponse: return "k_EMsgClientToGCShowcaseAdminExonerateResponse";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseAdminReset: return "k_EMsgClientToGCShowcaseAdminReset";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseAdminResetResponse: return "k_EMsgClientToGCShowcaseAdminResetResponse";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseAdminLockAccount: return "k_EMsgClientToGCShowcaseAdminLockAccount";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseAdminLockAccountResponse: return "k_EMsgClientToGCShowcaseAdminLockAccountResponse";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingSelectPlayer: return "k_EMsgClientToGCFantasyCraftingSelectPlayer";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingSelectPlayerResponse: return "k_EMsgClientToGCFantasyCraftingSelectPlayerResponse";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingGenerateTablets: return "k_EMsgClientToGCFantasyCraftingGenerateTablets";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingGenerateTabletsResponse: return "k_EMsgClientToGCFantasyCraftingGenerateTabletsResponse";
    case EDOTAGCMsg::k_EMsgClientToGcFantasyCraftingUpgradeTablets: return "k_EMsgClientToGcFantasyCraftingUpgradeTablets";
    case EDOTAGCMsg::k_EMsgClientToGcFantasyCraftingUpgradeTabletsResponse: return "k_EMsgClientToGcFantasyCraftingUpgradeTabletsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingRerollOptions: return "k_EMsgClientToGCFantasyCraftingRerollOptions";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingRerollOptionsResponse: return "k_EMsgClientToGCFantasyCraftingRerollOptionsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCRoadToTIDevForceQuest: return "k_EMsgClientToGCRoadToTIDevForceQuest";
    case EDOTAGCMsg::k_EMsgLobbyRoadToTIMatchQuestData: return "k_EMsgLobbyRoadToTIMatchQuestData";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseModerationGetQueue: return "k_EMsgClientToGCShowcaseModerationGetQueue";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseModerationGetQueueResponse: return "k_EMsgClientToGCShowcaseModerationGetQueueResponse";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseModerationApplyModeration: return "k_EMsgClientToGCShowcaseModerationApplyModeration";
    case EDOTAGCMsg::k_EMsgClientToGCShowcaseModerationApplyModerationResponse: return "k_EMsgClientToGCShowcaseModerationApplyModerationResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldGetUserData: return "k_EMsgClientToGCOverworldGetUserData";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldGetUserDataResponse: return "k_EMsgClientToGCOverworldGetUserDataResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldCompletePath: return "k_EMsgClientToGCOverworldCompletePath";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldCompletePathResponse: return "k_EMsgClientToGCOverworldCompletePathResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldClaimEncounterReward: return "k_EMsgClientToGCOverworldClaimEncounterReward";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldClaimEncounterRewardResponse: return "k_EMsgClientToGCOverworldClaimEncounterRewardResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldDevResetAll: return "k_EMsgClientToGCOverworldDevResetAll";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldDevResetAllResponse: return "k_EMsgClientToGCOverworldDevResetAllResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldDevResetNode: return "k_EMsgClientToGCOverworldDevResetNode";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldDevResetNodeResponse: return "k_EMsgClientToGCOverworldDevResetNodeResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldDevResetPath: return "k_EMsgClientToGCOverworldDevResetPath";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldDevResetPathResponse: return "k_EMsgClientToGCOverworldDevResetPathResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldDevGrantTokens: return "k_EMsgClientToGCOverworldDevGrantTokens";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldDevGrantTokensResponse: return "k_EMsgClientToGCOverworldDevGrantTokensResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldDevClearInventory: return "k_EMsgClientToGCOverworldDevClearInventory";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldDevClearInventoryResponse: return "k_EMsgClientToGCOverworldDevClearInventoryResponse";
    case EDOTAGCMsg::k_EMsgServerToGCNewBloomGift: return "k_EMsgServerToGCNewBloomGift";
    case EDOTAGCMsg::k_EMsgServerToGCNewBloomGiftResponse: return "k_EMsgServerToGCNewBloomGiftResponse";
    case EDOTAGCMsg::k_EMsgGCToClientOverworldUserDataUpdated: return "k_EMsgGCToClientOverworldUserDataUpdated";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldMoveToNode: return "k_EMsgClientToGCOverworldMoveToNode";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldMoveToNodeResponse: return "k_EMsgClientToGCOverworldMoveToNodeResponse";
    case EDOTAGCMsg::k_EMsgClientToGCNewBloomGift: return "k_EMsgClientToGCNewBloomGift";
    case EDOTAGCMsg::k_EMsgClientToGCNewBloomGiftResponse: return "k_EMsgClientToGCNewBloomGiftResponse";
    case EDOTAGCMsg::k_EMsgSignOutOverworld: return "k_EMsgSignOutOverworld";
    case EDOTAGCMsg::k_EMsgClientToGCSetBannedHeroes: return "k_EMsgClientToGCSetBannedHeroes";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldTradeTokens: return "k_EMsgClientToGCOverworldTradeTokens";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldTradeTokensResponse: return "k_EMsgClientToGCOverworldTradeTokensResponse";
    case EDOTAGCMsg::k_EMsgOverworldEncounterTokenTreasureData: return "k_EMsgOverworldEncounterTokenTreasureData";
    case EDOTAGCMsg::k_EMsgOverworldEncounterTokenQuestData: return "k_EMsgOverworldEncounterTokenQuestData";
    case EDOTAGCMsg::k_EMsgOverworldEncounterChooseHeroData: return "k_EMsgOverworldEncounterChooseHeroData";
    case EDOTAGCMsg::k_EMsgClientToGCUpdateComicBookStats: return "k_EMsgClientToGCUpdateComicBookStats";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopDevResetShop: return "k_EMsgClientToGCCandyShopDevResetShop";
    case EDOTAGCMsg::k_EMsgClientToGCCandyShopDevResetShopResponse: return "k_EMsgClientToGCCandyShopDevResetShopResponse";
    case EDOTAGCMsg::k_EMsgOverworldEncounterProgressData: return "k_EMsgOverworldEncounterProgressData";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldFeedback: return "k_EMsgClientToGCOverworldFeedback";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldFeedbackResponse: return "k_EMsgClientToGCOverworldFeedbackResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldVisitEncounter: return "k_EMsgClientToGCOverworldVisitEncounter";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldVisitEncounterResponse: return "k_EMsgClientToGCOverworldVisitEncounterResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldGiftTokens: return "k_EMsgClientToGCOverworldGiftTokens";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldGiftTokensResponse: return "k_EMsgClientToGCOverworldGiftTokensResponse";
    case EDOTAGCMsg::k_EMsgClientToGCDotaLabsFeedback: return "k_EMsgClientToGCDotaLabsFeedback";
    case EDOTAGCMsg::k_EMsgClientToGCDotaLabsFeedbackResponse: return "k_EMsgClientToGCDotaLabsFeedbackResponse";
    case EDOTAGCMsg::k_EMsgOverworldEncounterPitFighterRewardData: return "k_EMsgOverworldEncounterPitFighterRewardData";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldGetDynamicImage: return "k_EMsgClientToGCOverworldGetDynamicImage";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldGetDynamicImageResponse: return "k_EMsgClientToGCOverworldGetDynamicImageResponse";
    case EDOTAGCMsg::k_EMsgClientToGCFightingGameChallengeFriend: return "k_EMsgClientToGCFightingGameChallengeFriend";
    case EDOTAGCMsg::k_EMsgClientToGCFightingGameChallengeFriendResponse: return "k_EMsgClientToGCFightingGameChallengeFriendResponse";
    case EDOTAGCMsg::k_EMsgClientToGCFightingGameCancelChallengeFriend: return "k_EMsgClientToGCFightingGameCancelChallengeFriend";
    case EDOTAGCMsg::k_EMsgClientToGCFightingGameAnswerChallenge: return "k_EMsgClientToGCFightingGameAnswerChallenge";
    case EDOTAGCMsg::k_EMsgClientToGCFightingGameAnswerChallengeResponse: return "k_EMsgClientToGCFightingGameAnswerChallengeResponse";
    case EDOTAGCMsg::k_EMsgGCToClientFightingGameChallenge: return "k_EMsgGCToClientFightingGameChallenge";
    case EDOTAGCMsg::k_EMsgGCToClientFightingGameStartMatch: return "k_EMsgGCToClientFightingGameStartMatch";
    case EDOTAGCMsg::k_EMsgGCToClientFightingGameChallengeCanceled: return "k_EMsgGCToClientFightingGameChallengeCanceled";
    case EDOTAGCMsg::k_EMsgClientToGCBingoShuffleCard: return "k_EMsgClientToGCBingoShuffleCard";
    case EDOTAGCMsg::k_EMsgClientToGCBingoShuffleCardResponse: return "k_EMsgClientToGCBingoShuffleCardResponse";
    case EDOTAGCMsg::k_EMsgClientToGCBingoModifySquare: return "k_EMsgClientToGCBingoModifySquare";
    case EDOTAGCMsg::k_EMsgClientToGCBingoModifySquareResponse: return "k_EMsgClientToGCBingoModifySquareResponse";
    case EDOTAGCMsg::k_EMsgClientToGCBingoDevAddTokens: return "k_EMsgClientToGCBingoDevAddTokens";
    case EDOTAGCMsg::k_EMsgClientToGCBingoDevAddTokensResponse: return "k_EMsgClientToGCBingoDevAddTokensResponse";
    case EDOTAGCMsg::k_EMsgClientToGCBingoDevClearInventory: return "k_EMsgClientToGCBingoDevClearInventory";
    case EDOTAGCMsg::k_EMsgClientToGCBingoDevClearInventoryResponse: return "k_EMsgClientToGCBingoDevClearInventoryResponse";
    case EDOTAGCMsg::k_EMsgGCCompendiumRemoveAllSelections: return "k_EMsgGCCompendiumRemoveAllSelections";
    case EDOTAGCMsg::k_EMsgGCCompendiumRemoveAllSelectionsResponse: return "k_EMsgGCCompendiumRemoveAllSelectionsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldMinigameAction: return "k_EMsgClientToGCOverworldMinigameAction";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldMinigameActionResponse: return "k_EMsgClientToGCOverworldMinigameActionResponse";
    case EDOTAGCMsg::k_EMsgClientToGCSurvivorsTelemetry: return "k_EMsgClientToGCSurvivorsTelemetry";
    case EDOTAGCMsg::k_EMsgClientToGCSurvivorsTelemetryResponse: return "k_EMsgClientToGCSurvivorsTelemetryResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldRequestTokensNeededByFriend: return "k_EMsgClientToGCOverworldRequestTokensNeededByFriend";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldRequestTokensNeededByFriendResponse: return "k_EMsgClientToGCOverworldRequestTokensNeededByFriendResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCraftworksGetUserData: return "k_EMsgClientToGCCraftworksGetUserData";
    case EDOTAGCMsg::k_EMsgClientToGCCraftworksGetUserDataResponse: return "k_EMsgClientToGCCraftworksGetUserDataResponse";
    case EDOTAGCMsg::k_EMsgGCToClientCraftworksUserDataUpdated: return "k_EMsgGCToClientCraftworksUserDataUpdated";
    case EDOTAGCMsg::k_EMsgClientToGCCraftworksCraftRecipe: return "k_EMsgClientToGCCraftworksCraftRecipe";
    case EDOTAGCMsg::k_EMsgClientToGCCraftworksCraftRecipeResponse: return "k_EMsgClientToGCCraftworksCraftRecipeResponse";
    case EDOTAGCMsg::k_EMsgClientToGCCraftworksDevModifyComponents: return "k_EMsgClientToGCCraftworksDevModifyComponents";
    case EDOTAGCMsg::k_EMsgClientToGCCraftworksDevModifyComponentsResponse: return "k_EMsgClientToGCCraftworksDevModifyComponentsResponse";
    case EDOTAGCMsg::k_EMsgSignOutCraftworks: return "k_EMsgSignOutCraftworks";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterGetUserData: return "k_EMsgClientToGCMonsterHunterGetUserData";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterGetUserDataResponse: return "k_EMsgClientToGCMonsterHunterGetUserDataResponse";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterClaimReward: return "k_EMsgClientToGCMonsterHunterClaimReward";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterClaimRewardResponse: return "k_EMsgClientToGCMonsterHunterClaimRewardResponse";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterTradeMaterials: return "k_EMsgClientToGCMonsterHunterTradeMaterials";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterTradeMaterialsResponse: return "k_EMsgClientToGCMonsterHunterTradeMaterialsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterGiftMaterials: return "k_EMsgClientToGCMonsterHunterGiftMaterials";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterGiftMaterialsResponse: return "k_EMsgClientToGCMonsterHunterGiftMaterialsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterRequestMaterialsNeededByFriend: return "k_EMsgClientToGCMonsterHunterRequestMaterialsNeededByFriend";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterRequestMaterialsNeededByFriendResponse: return "k_EMsgClientToGCMonsterHunterRequestMaterialsNeededByFriendResponse";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterDevResetAll: return "k_EMsgClientToGCMonsterHunterDevResetAll";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterDevResetAllResponse: return "k_EMsgClientToGCMonsterHunterDevResetAllResponse";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterDevGrantMaterials: return "k_EMsgClientToGCMonsterHunterDevGrantMaterials";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterDevGrantMaterialsResponse: return "k_EMsgClientToGCMonsterHunterDevGrantMaterialsResponse";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterDevClearInventory: return "k_EMsgClientToGCMonsterHunterDevClearInventory";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterDevClearInventoryResponse: return "k_EMsgClientToGCMonsterHunterDevClearInventoryResponse";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterDevClaimInvestigationRewards: return "k_EMsgClientToGCMonsterHunterDevClaimInvestigationRewards";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterDevClaimInvestigationRewardsResponse: return "k_EMsgClientToGCMonsterHunterDevClaimInvestigationRewardsResponse";
    case EDOTAGCMsg::k_EMsgGCToClientMonsterHunterUserDataUpdated: return "k_EMsgGCToClientMonsterHunterUserDataUpdated";
    case EDOTAGCMsg::k_EMsgSignOutMonsterHunter: return "k_EMsgSignOutMonsterHunter";
    case EDOTAGCMsg::k_EMsgClientToGCClaimGatedEvent: return "k_EMsgClientToGCClaimGatedEvent";
    case EDOTAGCMsg::k_EMsgClientToGCClaimGatedEventResponse: return "k_EMsgClientToGCClaimGatedEventResponse";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterDevModifyHeroCodex: return "k_EMsgClientToGCMonsterHunterDevModifyHeroCodex";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterDevModifyHeroCodexResponse: return "k_EMsgClientToGCMonsterHunterDevModifyHeroCodexResponse";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterClaimCodexReward: return "k_EMsgClientToGCMonsterHunterClaimCodexReward";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterClaimCodexRewardResponse: return "k_EMsgClientToGCMonsterHunterClaimCodexRewardResponse";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterClaimSetReward: return "k_EMsgClientToGCMonsterHunterClaimSetReward";
    case EDOTAGCMsg::k_EMsgClientToGCMonsterHunterClaimSetRewardResponse: return "k_EMsgClientToGCMonsterHunterClaimSetRewardResponse";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingSelectTeam: return "k_EMsgClientToGCFantasyCraftingSelectTeam";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingSelectTeamResponse: return "k_EMsgClientToGCFantasyCraftingSelectTeamResponse";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingSelectGlobalPrefix: return "k_EMsgClientToGCFantasyCraftingSelectGlobalPrefix";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingSelectGlobalPrefixResponse: return "k_EMsgClientToGCFantasyCraftingSelectGlobalPrefixResponse";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingSelectGlobalSuffix: return "k_EMsgClientToGCFantasyCraftingSelectGlobalSuffix";
    case EDOTAGCMsg::k_EMsgClientToGCFantasyCraftingSelectGlobalSuffixResponse: return "k_EMsgClientToGCFantasyCraftingSelectGlobalSuffixResponse";
    case EDOTAGCMsg::k_EMsgClientToGCItemBattlerGetUserData: return "k_EMsgClientToGCItemBattlerGetUserData";
    case EDOTAGCMsg::k_EMsgClientToGCItemBattlerGetUserDataResponse: return "k_EMsgClientToGCItemBattlerGetUserDataResponse";
    case EDOTAGCMsg::k_EMsgClientToGCItemBattlerGameAction: return "k_EMsgClientToGCItemBattlerGameAction";
    case EDOTAGCMsg::k_EMsgClientToGCItemBattlerGameActionResponse: return "k_EMsgClientToGCItemBattlerGameActionResponse";
    case EDOTAGCMsg::k_EMsgGCToClientItemBattlerUserDataUpdated: return "k_EMsgGCToClientItemBattlerUserDataUpdated";
    case EDOTAGCMsg::k_EMsgClientToGCItemBattlerDevGrantItem: return "k_EMsgClientToGCItemBattlerDevGrantItem";
    case EDOTAGCMsg::k_EMsgClientToGCItemBattlerDevGrantItemResponse: return "k_EMsgClientToGCItemBattlerDevGrantItemResponse";
    case EDOTAGCMsg::k_EMsgClientToGCGetEventRanking: return "k_EMsgClientToGCGetEventRanking";
    case EDOTAGCMsg::k_EMsgClientToGCGetEventRankingResponse: return "k_EMsgClientToGCGetEventRankingResponse";
    case EDOTAGCMsg::k_EMsgClientToGCGetEventCoupon: return "k_EMsgClientToGCGetEventCoupon";
    case EDOTAGCMsg::k_EMsgClientToGCGetEventCouponResponse: return "k_EMsgClientToGCGetEventCouponResponse";
    case EDOTAGCMsg::k_EMsgClientToGCConvertEventPoints: return "k_EMsgClientToGCConvertEventPoints";
    case EDOTAGCMsg::k_EMsgClientToGCConvertEventPointsResponse: return "k_EMsgClientToGCConvertEventPointsResponse";
    case EDOTAGCMsg::k_EMsgServerToGCWarningLowServerFramerate: return "k_EMsgServerToGCWarningLowServerFramerate";
    case EDOTAGCMsg::k_EMsgServerToGCWarningInvalidBotAbilityUsage: return "k_EMsgServerToGCWarningInvalidBotAbilityUsage";
    case EDOTAGCMsg::k_EMsgClientToGCInviteToDemoMode: return "k_EMsgClientToGCInviteToDemoMode";
    case EDOTAGCMsg::k_EMsgGCToClientInviteToDemoMode: return "k_EMsgGCToClientInviteToDemoMode";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldDevSetFortune: return "k_EMsgClientToGCOverworldDevSetFortune";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldDevSetFortuneResponse: return "k_EMsgClientToGCOverworldDevSetFortuneResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldRequestFortune: return "k_EMsgClientToGCOverworldRequestFortune";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldRequestFortuneResponse: return "k_EMsgClientToGCOverworldRequestFortuneResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldDevClearFortune: return "k_EMsgClientToGCOverworldDevClearFortune";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldDevClearFortuneResponse: return "k_EMsgClientToGCOverworldDevClearFortuneResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldClaimFortuneReward: return "k_EMsgClientToGCOverworldClaimFortuneReward";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldClaimFortuneRewardResponse: return "k_EMsgClientToGCOverworldClaimFortuneRewardResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldDevGrantFortuneTellerCoin: return "k_EMsgClientToGCOverworldDevGrantFortuneTellerCoin";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldDevGrantFortuneTellerCoinResponse: return "k_EMsgClientToGCOverworldDevGrantFortuneTellerCoinResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldClaimFortunePermanentReward: return "k_EMsgClientToGCOverworldClaimFortunePermanentReward";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldClaimFortunePermanentRewardResponse: return "k_EMsgClientToGCOverworldClaimFortunePermanentRewardResponse";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldClaimFortuneTellerStoryNode: return "k_EMsgClientToGCOverworldClaimFortuneTellerStoryNode";
    case EDOTAGCMsg::k_EMsgClientToGCOverworldClaimFortuneTellerStoryNodeResponse: return "k_EMsgClientToGCOverworldClaimFortuneTellerStoryNodeResponse";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTAGCSessionNeed v) noexcept {
    switch (v) {
    case EDOTAGCSessionNeed::k_EDOTAGCSessionNeed_Unknown: return "k_EDOTAGCSessionNeed_Unknown";
    case EDOTAGCSessionNeed::k_EDOTAGCSessionNeed_UserNoSessionNeeded: return "k_EDOTAGCSessionNeed_UserNoSessionNeeded";
    case EDOTAGCSessionNeed::k_EDOTAGCSessionNeed_UserInOnlineGame: return "k_EDOTAGCSessionNeed_UserInOnlineGame";
    case EDOTAGCSessionNeed::k_EDOTAGCSessionNeed_UserInLocalGame: return "k_EDOTAGCSessionNeed_UserInLocalGame";
    case EDOTAGCSessionNeed::k_EDOTAGCSessionNeed_UserInUIWasConnected: return "k_EDOTAGCSessionNeed_UserInUIWasConnected";
    case EDOTAGCSessionNeed::k_EDOTAGCSessionNeed_UserInUINeverConnected: return "k_EDOTAGCSessionNeed_UserInUINeverConnected";
    case EDOTAGCSessionNeed::k_EDOTAGCSessionNeed_UserTutorials: return "k_EDOTAGCSessionNeed_UserTutorials";
    case EDOTAGCSessionNeed::k_EDOTAGCSessionNeed_UserInUIWasConnectedIdle: return "k_EDOTAGCSessionNeed_UserInUIWasConnectedIdle";
    case EDOTAGCSessionNeed::k_EDOTAGCSessionNeed_UserInUINeverConnectedIdle: return "k_EDOTAGCSessionNeed_UserInUINeverConnectedIdle";
    case EDOTAGCSessionNeed::k_EDOTAGCSessionNeed_GameServerOnline: return "k_EDOTAGCSessionNeed_GameServerOnline";
    case EDOTAGCSessionNeed::k_EDOTAGCSessionNeed_GameServerLocal: return "k_EDOTAGCSessionNeed_GameServerLocal";
    case EDOTAGCSessionNeed::k_EDOTAGCSessionNeed_GameServerIdle: return "k_EDOTAGCSessionNeed_GameServerIdle";
    case EDOTAGCSessionNeed::k_EDOTAGCSessionNeed_GameServerRelay: return "k_EDOTAGCSessionNeed_GameServerRelay";
    case EDOTAGCSessionNeed::k_EDOTAGCSessionNeed_GameServerLocalUpload: return "k_EDOTAGCSessionNeed_GameServerLocalUpload";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTAMMRBoostType v) noexcept {
    switch (v) {
    case EDOTAMMRBoostType::k_EDOTAMMRBoostType_None: return "k_EDOTAMMRBoostType_None";
    case EDOTAMMRBoostType::k_EDOTAMMRBoostType_Leader: return "k_EDOTAMMRBoostType_Leader";
    case EDOTAMMRBoostType::k_EDOTAMMRBoostType_Follower: return "k_EDOTAMMRBoostType_Follower";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTAMatchPlayerTimeCustomStat v) noexcept {
    switch (v) {
    case EDOTAMatchPlayerTimeCustomStat::k_EDOTA_MatchPlayerTimeCustomStat_HPRegenUnderT1Towers: return "k_EDOTA_MatchPlayerTimeCustomStat_HPRegenUnderT1Towers";
    case EDOTAMatchPlayerTimeCustomStat::k_EDOTA_MatchPlayerTimeCustomStat_MagicDamageReducedWithNewFormula_Absolute: return "k_EDOTA_MatchPlayerTimeCustomStat_MagicDamageReducedWithNewFormula_Absolute";
    case EDOTAMatchPlayerTimeCustomStat::k_EDOTA_MatchPlayerTimeCustomStat_MagicDamageReducedWithNewFormula_PercentOfTotalHP: return "k_EDOTA_MatchPlayerTimeCustomStat_MagicDamageReducedWithNewFormula_PercentOfTotalHP";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTAPlayerMMRType v) noexcept {
    switch (v) {
    case EDOTAPlayerMMRType::k_EDOTAPlayerMMRType_Invalid: return "k_EDOTAPlayerMMRType_Invalid";
    case EDOTAPlayerMMRType::k_EDOTAPlayerMMRType_GeneralHidden: return "k_EDOTAPlayerMMRType_GeneralHidden";
    case EDOTAPlayerMMRType::k_EDOTAPlayerMMRType_GeneralCompetitive: return "k_EDOTAPlayerMMRType_GeneralCompetitive";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTASpecialBonusOperation v) noexcept {
    switch (v) {
    case EDOTASpecialBonusOperation::SPECIAL_BONUS_ADD: return "SPECIAL_BONUS_ADD";
    case EDOTASpecialBonusOperation::SPECIAL_BONUS_MULTIPLY: return "SPECIAL_BONUS_MULTIPLY";
    case EDOTASpecialBonusOperation::SPECIAL_BONUS_SUBTRACT: return "SPECIAL_BONUS_SUBTRACT";
    case EDOTASpecialBonusOperation::SPECIAL_BONUS_PERCENTAGE_ADD: return "SPECIAL_BONUS_PERCENTAGE_ADD";
    case EDOTASpecialBonusOperation::SPECIAL_BONUS_PERCENTAGE_SUBTRACT: return "SPECIAL_BONUS_PERCENTAGE_SUBTRACT";
    case EDOTASpecialBonusOperation::SPECIAL_BONUS_SET: return "SPECIAL_BONUS_SET";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTAStatPopupTypes v) noexcept {
    switch (v) {
    case EDOTAStatPopupTypes::k_EDOTA_SPT_Textline: return "k_EDOTA_SPT_Textline";
    case EDOTAStatPopupTypes::k_EDOTA_SPT_Basic: return "k_EDOTA_SPT_Basic";
    case EDOTAStatPopupTypes::k_EDOTA_SPT_Poll: return "k_EDOTA_SPT_Poll";
    case EDOTAStatPopupTypes::k_EDOTA_SPT_Grid: return "k_EDOTA_SPT_Grid";
    case EDOTAStatPopupTypes::k_EDOTA_SPT_DualImage: return "k_EDOTA_SPT_DualImage";
    case EDOTAStatPopupTypes::k_EDOTA_SPT_Movie: return "k_EDOTA_SPT_Movie";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTATriviaQuestionCategory v) noexcept {
    switch (v) {
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_AbilityIcon: return "k_EDOTATriviaQuestionCategory_AbilityIcon";
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_AbilityCooldown: return "k_EDOTATriviaQuestionCategory_AbilityCooldown";
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_HeroAttributes: return "k_EDOTATriviaQuestionCategory_HeroAttributes";
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_HeroMovementSpeed: return "k_EDOTATriviaQuestionCategory_HeroMovementSpeed";
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_TalentTree: return "k_EDOTATriviaQuestionCategory_TalentTree";
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_HeroStats: return "k_EDOTATriviaQuestionCategory_HeroStats";
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_ItemPrice: return "k_EDOTATriviaQuestionCategory_ItemPrice";
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_AbilitySound: return "k_EDOTATriviaQuestionCategory_AbilitySound";
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_InvokerSpells: return "k_EDOTATriviaQuestionCategory_InvokerSpells";
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_AbilityManaCost: return "k_EDOTATriviaQuestionCategory_AbilityManaCost";
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_HeroAttackSound: return "k_EDOTATriviaQuestionCategory_HeroAttackSound";
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_AbilityName: return "k_EDOTATriviaQuestionCategory_AbilityName";
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_ItemComponents: return "k_EDOTATriviaQuestionCategory_ItemComponents";
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_ItemLore: return "k_EDOTATriviaQuestionCategory_ItemLore";
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_ItemPassives: return "k_EDOTATriviaQuestionCategory_ItemPassives";
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_STATIC_QUESTIONS_END: return "k_EDOTATriviaQuestionCategory_STATIC_QUESTIONS_END";
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_DYNAMIC_QUESTIONS_START: return "k_EDOTATriviaQuestionCategory_DYNAMIC_QUESTIONS_START";
    case EDOTATriviaQuestionCategory::k_EDOTATriviaQuestionCategory_Dynamic_ItemBuild: return "k_EDOTATriviaQuestionCategory_Dynamic_ItemBuild";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTAVersusScenePlayerBehavior v) noexcept {
    switch (v) {
    case EDOTAVersusScenePlayerBehavior::VS_PLAYER_BEHAVIOR_PLAY_ACTIVITY: return "VS_PLAYER_BEHAVIOR_PLAY_ACTIVITY";
    case EDOTAVersusScenePlayerBehavior::VS_PLAYER_BEHAVIOR_CHAT_WHEEL: return "VS_PLAYER_BEHAVIOR_CHAT_WHEEL";
    case EDOTAVersusScenePlayerBehavior::VS_PLAYER_BEHAVIOR_PLAYBACK_RATE: return "VS_PLAYER_BEHAVIOR_PLAYBACK_RATE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTA_ModifyGold_Reason v) noexcept {
    switch (v) {
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_Unspecified: return "DOTA_ModifyGold_Unspecified";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_Death: return "DOTA_ModifyGold_Death";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_Buyback: return "DOTA_ModifyGold_Buyback";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_PurchaseConsumable: return "DOTA_ModifyGold_PurchaseConsumable";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_PurchaseItem: return "DOTA_ModifyGold_PurchaseItem";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_AbandonedRedistribute: return "DOTA_ModifyGold_AbandonedRedistribute";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_SellItem: return "DOTA_ModifyGold_SellItem";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_AbilityCost: return "DOTA_ModifyGold_AbilityCost";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_CheatCommand: return "DOTA_ModifyGold_CheatCommand";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_SelectionPenalty: return "DOTA_ModifyGold_SelectionPenalty";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_GameTick: return "DOTA_ModifyGold_GameTick";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_Building: return "DOTA_ModifyGold_Building";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_HeroKill: return "DOTA_ModifyGold_HeroKill";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_CreepKill: return "DOTA_ModifyGold_CreepKill";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_NeutralKill: return "DOTA_ModifyGold_NeutralKill";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_RoshanKill: return "DOTA_ModifyGold_RoshanKill";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_CourierKill: return "DOTA_ModifyGold_CourierKill";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_BountyRune: return "DOTA_ModifyGold_BountyRune";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_SharedGold: return "DOTA_ModifyGold_SharedGold";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_AbilityGold: return "DOTA_ModifyGold_AbilityGold";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_WardKill: return "DOTA_ModifyGold_WardKill";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_CourierKilledByThisPlayer: return "DOTA_ModifyGold_CourierKilledByThisPlayer";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_SummonKill: return "DOTA_ModifyGold_SummonKill";
    case EDOTA_ModifyGold_Reason::DOTA_ModifyGold_Midas: return "DOTA_ModifyGold_Midas";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTA_ModifyXP_Reason v) noexcept {
    switch (v) {
    case EDOTA_ModifyXP_Reason::DOTA_ModifyXP_Unspecified: return "DOTA_ModifyXP_Unspecified";
    case EDOTA_ModifyXP_Reason::DOTA_ModifyXP_HeroKill: return "DOTA_ModifyXP_HeroKill";
    case EDOTA_ModifyXP_Reason::DOTA_ModifyXP_CreepKill: return "DOTA_ModifyXP_CreepKill";
    case EDOTA_ModifyXP_Reason::DOTA_ModifyXP_RoshanKill: return "DOTA_ModifyXP_RoshanKill";
    case EDOTA_ModifyXP_Reason::DOTA_ModifyXP_TomeOfKnowledge: return "DOTA_ModifyXP_TomeOfKnowledge";
    case EDOTA_ModifyXP_Reason::DOTA_ModifyXP_Outpost: return "DOTA_ModifyXP_Outpost";
    case EDOTA_ModifyXP_Reason::DOTA_ModifyXP_CatchUp: return "DOTA_ModifyXP_CatchUp";
    case EDOTA_ModifyXP_Reason::DOTA_ModifyXP_HeroAbility: return "DOTA_ModifyXP_HeroAbility";
    case EDOTA_ModifyXP_Reason::DOTA_ModifyXP_SummonKill: return "DOTA_ModifyXP_SummonKill";
    case EDOTA_ModifyXP_Reason::DOTA_ModifyXP_MAX: return "DOTA_ModifyXP_MAX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDPCFavoriteType v) noexcept {
    switch (v) {
    case EDPCFavoriteType::FAVORITE_TYPE_ALL: return "FAVORITE_TYPE_ALL";
    case EDPCFavoriteType::FAVORITE_TYPE_PLAYER: return "FAVORITE_TYPE_PLAYER";
    case EDPCFavoriteType::FAVORITE_TYPE_TEAM: return "FAVORITE_TYPE_TEAM";
    case EDPCFavoriteType::FAVORITE_TYPE_LEAGUE: return "FAVORITE_TYPE_LEAGUE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDPCPushNotification v) noexcept {
    switch (v) {
    case EDPCPushNotification::DPC_PUSH_NOTIFICATION_MATCH_STARTING: return "DPC_PUSH_NOTIFICATION_MATCH_STARTING";
    case EDPCPushNotification::DPC_PUSH_NOTIFICATION_PLAYER_LEFT_TEAM: return "DPC_PUSH_NOTIFICATION_PLAYER_LEFT_TEAM";
    case EDPCPushNotification::DPC_PUSH_NOTIFICATION_PLAYER_JOINED_TEAM: return "DPC_PUSH_NOTIFICATION_PLAYER_JOINED_TEAM";
    case EDPCPushNotification::DPC_PUSH_NOTIFICATION_PLAYER_JOINED_TEAM_AS_COACH: return "DPC_PUSH_NOTIFICATION_PLAYER_JOINED_TEAM_AS_COACH";
    case EDPCPushNotification::DPC_PUSH_NOTIFICATION_PLAYER_LEFT_TEAM_AS_COACH: return "DPC_PUSH_NOTIFICATION_PLAYER_LEFT_TEAM_AS_COACH";
    case EDPCPushNotification::DPC_PUSH_NOTIFICATION_LEAGUE_RESULT: return "DPC_PUSH_NOTIFICATION_LEAGUE_RESULT";
    case EDPCPushNotification::DPC_PUSH_NOTIFICATION_PREDICTION_MATCHES_AVAILABLE: return "DPC_PUSH_NOTIFICATION_PREDICTION_MATCHES_AVAILABLE";
    case EDPCPushNotification::DPC_PUSH_NOTIFICATION_PREDICTION_RESULT: return "DPC_PUSH_NOTIFICATION_PREDICTION_RESULT";
    case EDPCPushNotification::DPC_PUSH_NOTIFICATION_FANTASY_PLAYER_CLEARED: return "DPC_PUSH_NOTIFICATION_FANTASY_PLAYER_CLEARED";
    case EDPCPushNotification::DPC_PUSH_NOTIFICATION_FANTASY_DAILY_SUMMARY: return "DPC_PUSH_NOTIFICATION_FANTASY_DAILY_SUMMARY";
    case EDPCPushNotification::DPC_PUSH_NOTIFICATION_FANTASY_FINAL_RESULTS: return "DPC_PUSH_NOTIFICATION_FANTASY_FINAL_RESULTS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDemoCommands v) noexcept {
    switch (v) {
    case EDemoCommands::DEM_Error: return "DEM_Error";
    case EDemoCommands::DEM_Stop: return "DEM_Stop";
    case EDemoCommands::DEM_FileHeader: return "DEM_FileHeader";
    case EDemoCommands::DEM_FileInfo: return "DEM_FileInfo";
    case EDemoCommands::DEM_SyncTick: return "DEM_SyncTick";
    case EDemoCommands::DEM_SendTables: return "DEM_SendTables";
    case EDemoCommands::DEM_ClassInfo: return "DEM_ClassInfo";
    case EDemoCommands::DEM_StringTables: return "DEM_StringTables";
    case EDemoCommands::DEM_Packet: return "DEM_Packet";
    case EDemoCommands::DEM_SignonPacket: return "DEM_SignonPacket";
    case EDemoCommands::DEM_ConsoleCmd: return "DEM_ConsoleCmd";
    case EDemoCommands::DEM_CustomData: return "DEM_CustomData";
    case EDemoCommands::DEM_CustomDataCallbacks: return "DEM_CustomDataCallbacks";
    case EDemoCommands::DEM_UserCmd: return "DEM_UserCmd";
    case EDemoCommands::DEM_FullPacket: return "DEM_FullPacket";
    case EDemoCommands::DEM_SaveGame: return "DEM_SaveGame";
    case EDemoCommands::DEM_SpawnGroups: return "DEM_SpawnGroups";
    case EDemoCommands::DEM_AnimationData: return "DEM_AnimationData";
    case EDemoCommands::DEM_AnimationHeader: return "DEM_AnimationHeader";
    case EDemoCommands::DEM_Recovery: return "DEM_Recovery";
    case EDemoCommands::DEM_Max: return "DEM_Max";
    case EDemoCommands::DEM_IsCompressed: return "DEM_IsCompressed";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDestructiblePartDamagePassThroughType v) noexcept {
    switch (v) {
    case EDestructiblePartDamagePassThroughType::Normal: return "Normal";
    case EDestructiblePartDamagePassThroughType::Absorb: return "Absorb";
    case EDestructiblePartDamagePassThroughType::InvincibleAbsorb: return "InvincibleAbsorb";
    case EDestructiblePartDamagePassThroughType::InvinciblePassthrough: return "InvinciblePassthrough";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDestructiblePartRadiusDamageApplyType v) noexcept {
    switch (v) {
    case EDestructiblePartRadiusDamageApplyType::ScaleByExplosionRadius: return "ScaleByExplosionRadius";
    case EDestructiblePartRadiusDamageApplyType::PrioritizeClosestPart: return "PrioritizeClosestPart";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDestructibleParts_DestroyParameterFlags v) noexcept {
    switch (v) {
    case EDestructibleParts_DestroyParameterFlags::None: return "None";
    case EDestructibleParts_DestroyParameterFlags::GenerateBreakpieces: return "GenerateBreakpieces";
    case EDestructibleParts_DestroyParameterFlags::SetBodyGroupAndCollisionState: return "SetBodyGroupAndCollisionState";
    case EDestructibleParts_DestroyParameterFlags::EnableFlinches: return "EnableFlinches";
    case EDestructibleParts_DestroyParameterFlags::ForceDamageApply: return "ForceDamageApply";
    case EDestructibleParts_DestroyParameterFlags::IgnoreKillEntityFlag: return "IgnoreKillEntityFlag";
    case EDestructibleParts_DestroyParameterFlags::IgnoreHealthCheck: return "IgnoreHealthCheck";
    case EDestructibleParts_DestroyParameterFlags::ApplyPhysicsForceToOwner: return "ApplyPhysicsForceToOwner";
    case EDestructibleParts_DestroyParameterFlags::Default: return "Default";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDotaBroadcastMessages v) noexcept {
    switch (v) {
    case EDotaBroadcastMessages::DOTA_BM_LANLobbyRequest: return "DOTA_BM_LANLobbyRequest";
    case EDotaBroadcastMessages::DOTA_BM_LANLobbyReply: return "DOTA_BM_LANLobbyReply";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDotaClientMessages v) noexcept {
    switch (v) {
    case EDotaClientMessages::DOTA_CM_MapLine: return "DOTA_CM_MapLine";
    case EDotaClientMessages::DOTA_CM_AspectRatio: return "DOTA_CM_AspectRatio";
    case EDotaClientMessages::DOTA_CM_MapPing: return "DOTA_CM_MapPing";
    case EDotaClientMessages::DOTA_CM_UnitsAutoAttack: return "DOTA_CM_UnitsAutoAttack";
    case EDotaClientMessages::DOTA_CM_SearchString: return "DOTA_CM_SearchString";
    case EDotaClientMessages::DOTA_CM_Pause: return "DOTA_CM_Pause";
    case EDotaClientMessages::DOTA_CM_ShopViewMode: return "DOTA_CM_ShopViewMode";
    case EDotaClientMessages::DOTA_CM_SetUnitShareFlag: return "DOTA_CM_SetUnitShareFlag";
    case EDotaClientMessages::DOTA_CM_SwapRequest: return "DOTA_CM_SwapRequest";
    case EDotaClientMessages::DOTA_CM_SwapAccept: return "DOTA_CM_SwapAccept";
    case EDotaClientMessages::DOTA_CM_WorldLine: return "DOTA_CM_WorldLine";
    case EDotaClientMessages::DOTA_CM_RequestGraphUpdate: return "DOTA_CM_RequestGraphUpdate";
    case EDotaClientMessages::DOTA_CM_ItemAlert: return "DOTA_CM_ItemAlert";
    case EDotaClientMessages::DOTA_CM_ChatWheel: return "DOTA_CM_ChatWheel";
    case EDotaClientMessages::DOTA_CM_SendStatPopup: return "DOTA_CM_SendStatPopup";
    case EDotaClientMessages::DOTA_CM_BeginLastHitChallenge: return "DOTA_CM_BeginLastHitChallenge";
    case EDotaClientMessages::DOTA_CM_UpdateQuickBuy: return "DOTA_CM_UpdateQuickBuy";
    case EDotaClientMessages::DOTA_CM_UpdateCoachListen: return "DOTA_CM_UpdateCoachListen";
    case EDotaClientMessages::DOTA_CM_CoachHUDPing: return "DOTA_CM_CoachHUDPing";
    case EDotaClientMessages::DOTA_CM_RecordVote: return "DOTA_CM_RecordVote";
    case EDotaClientMessages::DOTA_CM_UnitsAutoAttackAfterSpell: return "DOTA_CM_UnitsAutoAttackAfterSpell";
    case EDotaClientMessages::DOTA_CM_WillPurchaseAlert: return "DOTA_CM_WillPurchaseAlert";
    case EDotaClientMessages::DOTA_CM_PlayerShowCase: return "DOTA_CM_PlayerShowCase";
    case EDotaClientMessages::DOTA_CM_TeleportRequiresHalt: return "DOTA_CM_TeleportRequiresHalt";
    case EDotaClientMessages::DOTA_CM_CameraZoomAmount: return "DOTA_CM_CameraZoomAmount";
    case EDotaClientMessages::DOTA_CM_BroadcasterUsingCamerman: return "DOTA_CM_BroadcasterUsingCamerman";
    case EDotaClientMessages::DOTA_CM_BroadcasterUsingAssistedCameraOperator: return "DOTA_CM_BroadcasterUsingAssistedCameraOperator";
    case EDotaClientMessages::DOTA_CM_EnemyItemAlert: return "DOTA_CM_EnemyItemAlert";
    case EDotaClientMessages::DOTA_CM_FreeInventory: return "DOTA_CM_FreeInventory";
    case EDotaClientMessages::DOTA_CM_BuyBackStateAlert: return "DOTA_CM_BuyBackStateAlert";
    case EDotaClientMessages::DOTA_CM_QuickBuyAlert: return "DOTA_CM_QuickBuyAlert";
    case EDotaClientMessages::DOTA_CM_HeroStatueLike: return "DOTA_CM_HeroStatueLike";
    case EDotaClientMessages::DOTA_CM_ModifierAlert: return "DOTA_CM_ModifierAlert";
    case EDotaClientMessages::DOTA_CM_TeamShowcaseEditor: return "DOTA_CM_TeamShowcaseEditor";
    case EDotaClientMessages::DOTA_CM_HPManaAlert: return "DOTA_CM_HPManaAlert";
    case EDotaClientMessages::DOTA_CM_GlyphAlert: return "DOTA_CM_GlyphAlert";
    case EDotaClientMessages::DOTA_CM_TeamShowcaseClientData: return "DOTA_CM_TeamShowcaseClientData";
    case EDotaClientMessages::DOTA_CM_PlayTeamShowcase: return "DOTA_CM_PlayTeamShowcase";
    case EDotaClientMessages::DOTA_CM_EventCNY2015Cmd: return "DOTA_CM_EventCNY2015Cmd";
    case EDotaClientMessages::DOTA_CM_FillEmptySlotsWithBots: return "DOTA_CM_FillEmptySlotsWithBots";
    case EDotaClientMessages::DOTA_CM_DemoHero: return "DOTA_CM_DemoHero";
    case EDotaClientMessages::DOTA_CM_AbilityLearnModeToggled: return "DOTA_CM_AbilityLearnModeToggled";
    case EDotaClientMessages::DOTA_CM_AbilityStartUse: return "DOTA_CM_AbilityStartUse";
    case EDotaClientMessages::DOTA_CM_ChallengeSelect: return "DOTA_CM_ChallengeSelect";
    case EDotaClientMessages::DOTA_CM_ChallengeReroll: return "DOTA_CM_ChallengeReroll";
    case EDotaClientMessages::DOTA_CM_ClickedBuff: return "DOTA_CM_ClickedBuff";
    case EDotaClientMessages::DOTA_CM_CoinWager: return "DOTA_CM_CoinWager";
    case EDotaClientMessages::DOTA_CM_ExecuteOrders: return "DOTA_CM_ExecuteOrders";
    case EDotaClientMessages::DOTA_CM_XPAlert: return "DOTA_CM_XPAlert";
    case EDotaClientMessages::DOTA_CM_EventPointsTip: return "DOTA_CM_EventPointsTip";
    case EDotaClientMessages::DOTA_CM_KillMyHero: return "DOTA_CM_KillMyHero";
    case EDotaClientMessages::DOTA_CM_QuestStatus: return "DOTA_CM_QuestStatus";
    case EDotaClientMessages::DOTA_CM_ToggleAutoattack: return "DOTA_CM_ToggleAutoattack";
    case EDotaClientMessages::DOTA_CM_SpecialAbility: return "DOTA_CM_SpecialAbility";
    case EDotaClientMessages::DOTA_CM_KillcamDamageTaken: return "DOTA_CM_KillcamDamageTaken";
    case EDotaClientMessages::DOTA_CM_SetEnemyStartingPosition: return "DOTA_CM_SetEnemyStartingPosition";
    case EDotaClientMessages::DOTA_CM_SetDesiredWardPlacement: return "DOTA_CM_SetDesiredWardPlacement";
    case EDotaClientMessages::DOTA_CM_RollDice: return "DOTA_CM_RollDice";
    case EDotaClientMessages::DOTA_CM_FlipCoin: return "DOTA_CM_FlipCoin";
    case EDotaClientMessages::DOTA_CM_RequestItemSuggestions: return "DOTA_CM_RequestItemSuggestions";
    case EDotaClientMessages::DOTA_CM_MakeTeamCaptain: return "DOTA_CM_MakeTeamCaptain";
    case EDotaClientMessages::DOTA_CM_CoinWagerToken: return "DOTA_CM_CoinWagerToken";
    case EDotaClientMessages::DOTA_CM_RankWager: return "DOTA_CM_RankWager";
    case EDotaClientMessages::DOTA_CM_DismissAllStatPopups: return "DOTA_CM_DismissAllStatPopups";
    case EDotaClientMessages::DOTA_CM_HelpTipSystemStateChanged: return "DOTA_CM_HelpTipSystemStateChanged";
    case EDotaClientMessages::DOTA_CM_ChannelRequiresHalt: return "DOTA_CM_ChannelRequiresHalt";
    case EDotaClientMessages::DOTA_CM_RequestBulkCombatLog: return "DOTA_CM_RequestBulkCombatLog";
    case EDotaClientMessages::DOTA_CM_AbilityDraftRequestAbility: return "DOTA_CM_AbilityDraftRequestAbility";
    case EDotaClientMessages::DOTA_CM_GuideSelectOption: return "DOTA_CM_GuideSelectOption";
    case EDotaClientMessages::DOTA_CM_GuideSelected: return "DOTA_CM_GuideSelected";
    case EDotaClientMessages::DOTA_CM_DamageReport: return "DOTA_CM_DamageReport";
    case EDotaClientMessages::DOTA_CM_SalutePlayer: return "DOTA_CM_SalutePlayer";
    case EDotaClientMessages::DOTA_CM_SprayWheel: return "DOTA_CM_SprayWheel";
    case EDotaClientMessages::DOTA_CM_TipAlert: return "DOTA_CM_TipAlert";
    case EDotaClientMessages::DOTA_CM_EmptyTeleportAlert: return "DOTA_CM_EmptyTeleportAlert";
    case EDotaClientMessages::DOTA_CM_RadarAlert: return "DOTA_CM_RadarAlert";
    case EDotaClientMessages::DOTA_CM_TalentTreeAlert: return "DOTA_CM_TalentTreeAlert";
    case EDotaClientMessages::DOTA_CM_SetCavernMapVariant: return "DOTA_CM_SetCavernMapVariant";
    case EDotaClientMessages::DOTA_CM_PauseGameOrder: return "DOTA_CM_PauseGameOrder";
    case EDotaClientMessages::DOTA_CM_VersusScene_PlayerBehavior: return "DOTA_CM_VersusScene_PlayerBehavior";
    case EDotaClientMessages::DOTA_CM_PlayerBounty: return "DOTA_CM_PlayerBounty";
    case EDotaClientMessages::DOTA_CM_PlayerBountyCancel: return "DOTA_CM_PlayerBountyCancel";
    case EDotaClientMessages::DOTA_CM_EmptyItemSlotAlert: return "DOTA_CM_EmptyItemSlotAlert";
    case EDotaClientMessages::DOTA_CM_AddOverwatchReportMarker: return "DOTA_CM_AddOverwatchReportMarker";
    case EDotaClientMessages::DOTA_CM_AghsStatusAlert: return "DOTA_CM_AghsStatusAlert";
    case EDotaClientMessages::DOTA_CM_PerfReport: return "DOTA_CM_PerfReport";
    case EDotaClientMessages::DOTA_CM_ContextualTips_Subscribe: return "DOTA_CM_ContextualTips_Subscribe";
    case EDotaClientMessages::DOTA_CM_ChatMessage: return "DOTA_CM_ChatMessage";
    case EDotaClientMessages::DOTA_CM_AddCommunicationsReportMarker: return "DOTA_CM_AddCommunicationsReportMarker";
    case EDotaClientMessages::DOTA_CM_AddCommunicationsBlockMarker: return "DOTA_CM_AddCommunicationsBlockMarker";
    case EDotaClientMessages::DOTA_CM_NeutralCampAlert: return "DOTA_CM_NeutralCampAlert";
    case EDotaClientMessages::DOTA_CM_DuelAccepted: return "DOTA_CM_DuelAccepted";
    case EDotaClientMessages::DOTA_CM_ChooseNeutralItem: return "DOTA_CM_ChooseNeutralItem";
    case EDotaClientMessages::DOTA_CM_PlayerDraftPick: return "DOTA_CM_PlayerDraftPick";
    case EDotaClientMessages::DOTA_CM_PlayerDraftSuggest: return "DOTA_CM_PlayerDraftSuggest";
    case EDotaClientMessages::DOTA_CM_PlayerDraftPreferRole: return "DOTA_CM_PlayerDraftPreferRole";
    case EDotaClientMessages::DOTA_CM_PlayerDraftPreferTeam: return "DOTA_CM_PlayerDraftPreferTeam";
    case EDotaClientMessages::DOTA_CM_ChatWheelAlert: return "DOTA_CM_ChatWheelAlert";
    case EDotaClientMessages::DOTA_CM_AbilityAlert: return "DOTA_CM_AbilityAlert";
    case EDotaClientMessages::DOTA_CM_AllyAbilityAlert: return "DOTA_CM_AllyAbilityAlert";
    case EDotaClientMessages::DOTA_CM_GiftPlayer: return "DOTA_CM_GiftPlayer";
    case EDotaClientMessages::DOTA_CM_GiftEveryone: return "DOTA_CM_GiftEveryone";
    case EDotaClientMessages::DOTA_CM_SelectOverworldTokenRewards: return "DOTA_CM_SelectOverworldTokenRewards";
    case EDotaClientMessages::DOTA_CM_FacetAlert: return "DOTA_CM_FacetAlert";
    case EDotaClientMessages::DOTA_CM_InnateAlert: return "DOTA_CM_InnateAlert";
    case EDotaClientMessages::DOTA_CM_SelectOverworldID: return "DOTA_CM_SelectOverworldID";
    case EDotaClientMessages::DOTA_CM_RerollNeutralItem: return "DOTA_CM_RerollNeutralItem";
    case EDotaClientMessages::DOTA_CM_RoshanTimer: return "DOTA_CM_RoshanTimer";
    case EDotaClientMessages::DOTA_CM_SuggestItemPreference: return "DOTA_CM_SuggestItemPreference";
    case EDotaClientMessages::DOTA_CM_CraftNeutralItem: return "DOTA_CM_CraftNeutralItem";
    case EDotaClientMessages::DOTA_CM_ChooseCraftedNeutral: return "DOTA_CM_ChooseCraftedNeutral";
    case EDotaClientMessages::DOTA_CM_TimerAlert: return "DOTA_CM_TimerAlert";
    case EDotaClientMessages::DOTA_CM_MadstoneAlert: return "DOTA_CM_MadstoneAlert";
    case EDotaClientMessages::DOTA_CM_UpdateAutoCourierSettings: return "DOTA_CM_UpdateAutoCourierSettings";
    case EDotaClientMessages::DOTA_CM_AutoCourierExecute: return "DOTA_CM_AutoCourierExecute";
    case EDotaClientMessages::DOTA_CM_QuickBuyAction: return "DOTA_CM_QuickBuyAction";
    case EDotaClientMessages::DOTA_CM_InteractionChannelsRequireHalt: return "DOTA_CM_InteractionChannelsRequireHalt";
    case EDotaClientMessages::DOTA_CM_SuggestItemRefresh: return "DOTA_CM_SuggestItemRefresh";
    case EDotaClientMessages::DOTA_CM_SuggestItemVariantRequest: return "DOTA_CM_SuggestItemVariantRequest";
    case EDotaClientMessages::DOTA_CM_SuggestItemVariantSelect: return "DOTA_CM_SuggestItemVariantSelect";
    case EDotaClientMessages::DOTA_CM_MonsterHunter_SelectInvestigation: return "DOTA_CM_MonsterHunter_SelectInvestigation";
    case EDotaClientMessages::DOTA_CM_MonsterHunter_HuntAlert: return "DOTA_CM_MonsterHunter_HuntAlert";
    case EDotaClientMessages::DOTA_CM_AbilitySpecificChannelRequiresHalt: return "DOTA_CM_AbilitySpecificChannelRequiresHalt";
    case EDotaClientMessages::DOTA_CM_TormentorTimer: return "DOTA_CM_TormentorTimer";
    case EDotaClientMessages::DOTA_CM_ChooseDeityBlessing: return "DOTA_CM_ChooseDeityBlessing";
    case EDotaClientMessages::DOTA_CM_ChooseAghanimUpgrade: return "DOTA_CM_ChooseAghanimUpgrade";
    case EDotaClientMessages::DOTA_CM_ChooseAbilityImbue: return "DOTA_CM_ChooseAbilityImbue";
    case EDotaClientMessages::DOTA_CM_NetworkStats: return "DOTA_CM_NetworkStats";
    case EDotaClientMessages::DOTA_CM_BrewmasterAssignScepterItem: return "DOTA_CM_BrewmasterAssignScepterItem";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDotaEntityMessages v) noexcept {
    switch (v) {
    case EDotaEntityMessages::DOTA_UNIT_SPEECH: return "DOTA_UNIT_SPEECH";
    case EDotaEntityMessages::DOTA_UNIT_SPEECH_MUTE: return "DOTA_UNIT_SPEECH_MUTE";
    case EDotaEntityMessages::DOTA_UNIT_ADD_GESTURE: return "DOTA_UNIT_ADD_GESTURE";
    case EDotaEntityMessages::DOTA_UNIT_REMOVE_GESTURE: return "DOTA_UNIT_REMOVE_GESTURE";
    case EDotaEntityMessages::DOTA_UNIT_REMOVE_ALL_GESTURES: return "DOTA_UNIT_REMOVE_ALL_GESTURES";
    case EDotaEntityMessages::DOTA_UNIT_FADE_GESTURE: return "DOTA_UNIT_FADE_GESTURE";
    case EDotaEntityMessages::DOTA_UNIT_SPEECH_CLIENTSIDE_RULES: return "DOTA_UNIT_SPEECH_CLIENTSIDE_RULES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDotaUserMessages v) noexcept {
    switch (v) {
    case EDotaUserMessages::DOTA_UM_AddUnitToSelection: return "DOTA_UM_AddUnitToSelection";
    case EDotaUserMessages::DOTA_UM_AIDebugLine: return "DOTA_UM_AIDebugLine";
    case EDotaUserMessages::DOTA_UM_ChatEvent: return "DOTA_UM_ChatEvent";
    case EDotaUserMessages::DOTA_UM_CombatHeroPositions: return "DOTA_UM_CombatHeroPositions";
    case EDotaUserMessages::DOTA_UM_CombatLogData: return "DOTA_UM_CombatLogData";
    case EDotaUserMessages::DOTA_UM_CombatLogBulkData: return "DOTA_UM_CombatLogBulkData";
    case EDotaUserMessages::DOTA_UM_CreateLinearProjectile: return "DOTA_UM_CreateLinearProjectile";
    case EDotaUserMessages::DOTA_UM_DestroyLinearProjectile: return "DOTA_UM_DestroyLinearProjectile";
    case EDotaUserMessages::DOTA_UM_DodgeTrackingProjectiles: return "DOTA_UM_DodgeTrackingProjectiles";
    case EDotaUserMessages::DOTA_UM_GlobalLightColor: return "DOTA_UM_GlobalLightColor";
    case EDotaUserMessages::DOTA_UM_GlobalLightDirection: return "DOTA_UM_GlobalLightDirection";
    case EDotaUserMessages::DOTA_UM_InvalidCommand: return "DOTA_UM_InvalidCommand";
    case EDotaUserMessages::DOTA_UM_LocationPing: return "DOTA_UM_LocationPing";
    case EDotaUserMessages::DOTA_UM_MapLine: return "DOTA_UM_MapLine";
    case EDotaUserMessages::DOTA_UM_MiniKillCamInfo: return "DOTA_UM_MiniKillCamInfo";
    case EDotaUserMessages::DOTA_UM_MinimapDebugPoint: return "DOTA_UM_MinimapDebugPoint";
    case EDotaUserMessages::DOTA_UM_MinimapEvent: return "DOTA_UM_MinimapEvent";
    case EDotaUserMessages::DOTA_UM_NevermoreRequiem: return "DOTA_UM_NevermoreRequiem";
    case EDotaUserMessages::DOTA_UM_OverheadEvent: return "DOTA_UM_OverheadEvent";
    case EDotaUserMessages::DOTA_UM_SetNextAutobuyItem: return "DOTA_UM_SetNextAutobuyItem";
    case EDotaUserMessages::DOTA_UM_SharedCooldown: return "DOTA_UM_SharedCooldown";
    case EDotaUserMessages::DOTA_UM_SpectatorPlayerClick: return "DOTA_UM_SpectatorPlayerClick";
    case EDotaUserMessages::DOTA_UM_TutorialTipInfo: return "DOTA_UM_TutorialTipInfo";
    case EDotaUserMessages::DOTA_UM_UnitEvent: return "DOTA_UM_UnitEvent";
    case EDotaUserMessages::DOTA_UM_ParticleManager: return "DOTA_UM_ParticleManager";
    case EDotaUserMessages::DOTA_UM_BotChat: return "DOTA_UM_BotChat";
    case EDotaUserMessages::DOTA_UM_HudError: return "DOTA_UM_HudError";
    case EDotaUserMessages::DOTA_UM_ItemPurchased: return "DOTA_UM_ItemPurchased";
    case EDotaUserMessages::DOTA_UM_Ping: return "DOTA_UM_Ping";
    case EDotaUserMessages::DOTA_UM_ItemFound: return "DOTA_UM_ItemFound";
    case EDotaUserMessages::DOTA_UM_CharacterSpeakConcept: return "DOTA_UM_CharacterSpeakConcept";
    case EDotaUserMessages::DOTA_UM_SwapVerify: return "DOTA_UM_SwapVerify";
    case EDotaUserMessages::DOTA_UM_WorldLine: return "DOTA_UM_WorldLine";
    case EDotaUserMessages::DOTA_UM_TournamentDrop: return "DOTA_UM_TournamentDrop";
    case EDotaUserMessages::DOTA_UM_ItemAlert: return "DOTA_UM_ItemAlert";
    case EDotaUserMessages::DOTA_UM_HalloweenDrops: return "DOTA_UM_HalloweenDrops";
    case EDotaUserMessages::DOTA_UM_ChatWheel: return "DOTA_UM_ChatWheel";
    case EDotaUserMessages::DOTA_UM_ReceivedXmasGift: return "DOTA_UM_ReceivedXmasGift";
    case EDotaUserMessages::DOTA_UM_UpdateSharedContent: return "DOTA_UM_UpdateSharedContent";
    case EDotaUserMessages::DOTA_UM_TutorialRequestExp: return "DOTA_UM_TutorialRequestExp";
    case EDotaUserMessages::DOTA_UM_TutorialPingMinimap: return "DOTA_UM_TutorialPingMinimap";
    case EDotaUserMessages::DOTA_UM_GamerulesStateChanged: return "DOTA_UM_GamerulesStateChanged";
    case EDotaUserMessages::DOTA_UM_ShowSurvey: return "DOTA_UM_ShowSurvey";
    case EDotaUserMessages::DOTA_UM_TutorialFade: return "DOTA_UM_TutorialFade";
    case EDotaUserMessages::DOTA_UM_AddQuestLogEntry: return "DOTA_UM_AddQuestLogEntry";
    case EDotaUserMessages::DOTA_UM_SendStatPopup: return "DOTA_UM_SendStatPopup";
    case EDotaUserMessages::DOTA_UM_TutorialFinish: return "DOTA_UM_TutorialFinish";
    case EDotaUserMessages::DOTA_UM_SendRoshanPopup: return "DOTA_UM_SendRoshanPopup";
    case EDotaUserMessages::DOTA_UM_SendGenericToolTip: return "DOTA_UM_SendGenericToolTip";
    case EDotaUserMessages::DOTA_UM_SendFinalGold: return "DOTA_UM_SendFinalGold";
    case EDotaUserMessages::DOTA_UM_CustomMsg: return "DOTA_UM_CustomMsg";
    case EDotaUserMessages::DOTA_UM_CoachHUDPing: return "DOTA_UM_CoachHUDPing";
    case EDotaUserMessages::DOTA_UM_ClientLoadGridNav: return "DOTA_UM_ClientLoadGridNav";
    case EDotaUserMessages::DOTA_UM_TE_Projectile: return "DOTA_UM_TE_Projectile";
    case EDotaUserMessages::DOTA_UM_TE_ProjectileLoc: return "DOTA_UM_TE_ProjectileLoc";
    case EDotaUserMessages::DOTA_UM_TE_DotaBloodImpact: return "DOTA_UM_TE_DotaBloodImpact";
    case EDotaUserMessages::DOTA_UM_TE_UnitAnimation: return "DOTA_UM_TE_UnitAnimation";
    case EDotaUserMessages::DOTA_UM_TE_UnitAnimationEnd: return "DOTA_UM_TE_UnitAnimationEnd";
    case EDotaUserMessages::DOTA_UM_AbilityPing: return "DOTA_UM_AbilityPing";
    case EDotaUserMessages::DOTA_UM_ShowGenericPopup: return "DOTA_UM_ShowGenericPopup";
    case EDotaUserMessages::DOTA_UM_VoteStart: return "DOTA_UM_VoteStart";
    case EDotaUserMessages::DOTA_UM_VoteUpdate: return "DOTA_UM_VoteUpdate";
    case EDotaUserMessages::DOTA_UM_VoteEnd: return "DOTA_UM_VoteEnd";
    case EDotaUserMessages::DOTA_UM_BoosterState: return "DOTA_UM_BoosterState";
    case EDotaUserMessages::DOTA_UM_WillPurchaseAlert: return "DOTA_UM_WillPurchaseAlert";
    case EDotaUserMessages::DOTA_UM_TutorialMinimapPosition: return "DOTA_UM_TutorialMinimapPosition";
    case EDotaUserMessages::DOTA_UM_AbilitySteal: return "DOTA_UM_AbilitySteal";
    case EDotaUserMessages::DOTA_UM_CourierKilledAlert: return "DOTA_UM_CourierKilledAlert";
    case EDotaUserMessages::DOTA_UM_EnemyItemAlert: return "DOTA_UM_EnemyItemAlert";
    case EDotaUserMessages::DOTA_UM_StatsMatchDetails: return "DOTA_UM_StatsMatchDetails";
    case EDotaUserMessages::DOTA_UM_MiniTaunt: return "DOTA_UM_MiniTaunt";
    case EDotaUserMessages::DOTA_UM_BuyBackStateAlert: return "DOTA_UM_BuyBackStateAlert";
    case EDotaUserMessages::DOTA_UM_SpeechBubble: return "DOTA_UM_SpeechBubble";
    case EDotaUserMessages::DOTA_UM_CustomHeaderMessage: return "DOTA_UM_CustomHeaderMessage";
    case EDotaUserMessages::DOTA_UM_QuickBuyAlert: return "DOTA_UM_QuickBuyAlert";
    case EDotaUserMessages::DOTA_UM_StatsHeroDetails: return "DOTA_UM_StatsHeroDetails";
    case EDotaUserMessages::DOTA_UM_PredictionResult: return "DOTA_UM_PredictionResult";
    case EDotaUserMessages::DOTA_UM_ModifierAlert: return "DOTA_UM_ModifierAlert";
    case EDotaUserMessages::DOTA_UM_HPManaAlert: return "DOTA_UM_HPManaAlert";
    case EDotaUserMessages::DOTA_UM_GlyphAlert: return "DOTA_UM_GlyphAlert";
    case EDotaUserMessages::DOTA_UM_BeastChat: return "DOTA_UM_BeastChat";
    case EDotaUserMessages::DOTA_UM_SpectatorPlayerUnitOrders: return "DOTA_UM_SpectatorPlayerUnitOrders";
    case EDotaUserMessages::DOTA_UM_CustomHudElement_Create: return "DOTA_UM_CustomHudElement_Create";
    case EDotaUserMessages::DOTA_UM_CustomHudElement_Modify: return "DOTA_UM_CustomHudElement_Modify";
    case EDotaUserMessages::DOTA_UM_CustomHudElement_Destroy: return "DOTA_UM_CustomHudElement_Destroy";
    case EDotaUserMessages::DOTA_UM_CompendiumState: return "DOTA_UM_CompendiumState";
    case EDotaUserMessages::DOTA_UM_ProjectionAbility: return "DOTA_UM_ProjectionAbility";
    case EDotaUserMessages::DOTA_UM_ProjectionEvent: return "DOTA_UM_ProjectionEvent";
    case EDotaUserMessages::DOTA_UM_CombatLogDataHLTV: return "DOTA_UM_CombatLogDataHLTV";
    case EDotaUserMessages::DOTA_UM_XPAlert: return "DOTA_UM_XPAlert";
    case EDotaUserMessages::DOTA_UM_UpdateQuestProgress: return "DOTA_UM_UpdateQuestProgress";
    case EDotaUserMessages::DOTA_UM_MatchMetadata: return "DOTA_UM_MatchMetadata";
    case EDotaUserMessages::DOTA_UM_MatchDetails: return "DOTA_UM_MatchDetails";
    case EDotaUserMessages::DOTA_UM_QuestStatus: return "DOTA_UM_QuestStatus";
    case EDotaUserMessages::DOTA_UM_SuggestHeroPick: return "DOTA_UM_SuggestHeroPick";
    case EDotaUserMessages::DOTA_UM_SuggestHeroRole: return "DOTA_UM_SuggestHeroRole";
    case EDotaUserMessages::DOTA_UM_KillcamDamageTaken: return "DOTA_UM_KillcamDamageTaken";
    case EDotaUserMessages::DOTA_UM_SelectPenaltyGold: return "DOTA_UM_SelectPenaltyGold";
    case EDotaUserMessages::DOTA_UM_RollDiceResult: return "DOTA_UM_RollDiceResult";
    case EDotaUserMessages::DOTA_UM_FlipCoinResult: return "DOTA_UM_FlipCoinResult";
    case EDotaUserMessages::DOTA_UM_RequestItemSuggestions: return "DOTA_UM_RequestItemSuggestions";
    case EDotaUserMessages::DOTA_UM_TeamCaptainChanged: return "DOTA_UM_TeamCaptainChanged";
    case EDotaUserMessages::DOTA_UM_SendRoshanSpectatorPhase: return "DOTA_UM_SendRoshanSpectatorPhase";
    case EDotaUserMessages::DOTA_UM_ChatWheelCooldown: return "DOTA_UM_ChatWheelCooldown";
    case EDotaUserMessages::DOTA_UM_DismissAllStatPopups: return "DOTA_UM_DismissAllStatPopups";
    case EDotaUserMessages::DOTA_UM_TE_DestroyProjectile: return "DOTA_UM_TE_DestroyProjectile";
    case EDotaUserMessages::DOTA_UM_HeroRelicProgress: return "DOTA_UM_HeroRelicProgress";
    case EDotaUserMessages::DOTA_UM_AbilityDraftRequestAbility: return "DOTA_UM_AbilityDraftRequestAbility";
    case EDotaUserMessages::DOTA_UM_ItemSold: return "DOTA_UM_ItemSold";
    case EDotaUserMessages::DOTA_UM_DamageReport: return "DOTA_UM_DamageReport";
    case EDotaUserMessages::DOTA_UM_SalutePlayer: return "DOTA_UM_SalutePlayer";
    case EDotaUserMessages::DOTA_UM_TipAlert: return "DOTA_UM_TipAlert";
    case EDotaUserMessages::DOTA_UM_ReplaceQueryUnit: return "DOTA_UM_ReplaceQueryUnit";
    case EDotaUserMessages::DOTA_UM_EmptyTeleportAlert: return "DOTA_UM_EmptyTeleportAlert";
    case EDotaUserMessages::DOTA_UM_MarsArenaOfBloodAttack: return "DOTA_UM_MarsArenaOfBloodAttack";
    case EDotaUserMessages::DOTA_UM_ESArcanaCombo: return "DOTA_UM_ESArcanaCombo";
    case EDotaUserMessages::DOTA_UM_ESArcanaComboSummary: return "DOTA_UM_ESArcanaComboSummary";
    case EDotaUserMessages::DOTA_UM_HighFiveLeftHanging: return "DOTA_UM_HighFiveLeftHanging";
    case EDotaUserMessages::DOTA_UM_HighFiveCompleted: return "DOTA_UM_HighFiveCompleted";
    case EDotaUserMessages::DOTA_UM_ShovelUnearth: return "DOTA_UM_ShovelUnearth";
    case EDotaUserMessages::DOTA_UM_RadarAlert: return "DOTA_UM_RadarAlert";
    case EDotaUserMessages::DOTA_UM_AllStarEvent: return "DOTA_UM_AllStarEvent";
    case EDotaUserMessages::DOTA_UM_TalentTreeAlert: return "DOTA_UM_TalentTreeAlert";
    case EDotaUserMessages::DOTA_UM_QueuedOrderRemoved: return "DOTA_UM_QueuedOrderRemoved";
    case EDotaUserMessages::DOTA_UM_DebugChallenge: return "DOTA_UM_DebugChallenge";
    case EDotaUserMessages::DOTA_UM_OMArcanaCombo: return "DOTA_UM_OMArcanaCombo";
    case EDotaUserMessages::DOTA_UM_FoundNeutralItem: return "DOTA_UM_FoundNeutralItem";
    case EDotaUserMessages::DOTA_UM_OutpostCaptured: return "DOTA_UM_OutpostCaptured";
    case EDotaUserMessages::DOTA_UM_OutpostGrantedXP: return "DOTA_UM_OutpostGrantedXP";
    case EDotaUserMessages::DOTA_UM_MoveCameraToUnit: return "DOTA_UM_MoveCameraToUnit";
    case EDotaUserMessages::DOTA_UM_PauseMinigameData: return "DOTA_UM_PauseMinigameData";
    case EDotaUserMessages::DOTA_UM_VersusScene_PlayerBehavior: return "DOTA_UM_VersusScene_PlayerBehavior";
    case EDotaUserMessages::DOTA_UM_QoP_ArcanaSummary: return "DOTA_UM_QoP_ArcanaSummary";
    case EDotaUserMessages::DOTA_UM_HotPotato_Created: return "DOTA_UM_HotPotato_Created";
    case EDotaUserMessages::DOTA_UM_HotPotato_Exploded: return "DOTA_UM_HotPotato_Exploded";
    case EDotaUserMessages::DOTA_UM_WK_Arcana_Progress: return "DOTA_UM_WK_Arcana_Progress";
    case EDotaUserMessages::DOTA_UM_GuildChallenge_Progress: return "DOTA_UM_GuildChallenge_Progress";
    case EDotaUserMessages::DOTA_UM_WRArcanaProgress: return "DOTA_UM_WRArcanaProgress";
    case EDotaUserMessages::DOTA_UM_WRArcanaSummary: return "DOTA_UM_WRArcanaSummary";
    case EDotaUserMessages::DOTA_UM_EmptyItemSlotAlert: return "DOTA_UM_EmptyItemSlotAlert";
    case EDotaUserMessages::DOTA_UM_AghsStatusAlert: return "DOTA_UM_AghsStatusAlert";
    case EDotaUserMessages::DOTA_UM_PingConfirmation: return "DOTA_UM_PingConfirmation";
    case EDotaUserMessages::DOTA_UM_MutedPlayers: return "DOTA_UM_MutedPlayers";
    case EDotaUserMessages::DOTA_UM_ContextualTip: return "DOTA_UM_ContextualTip";
    case EDotaUserMessages::DOTA_UM_ChatMessage: return "DOTA_UM_ChatMessage";
    case EDotaUserMessages::DOTA_UM_NeutralCampAlert: return "DOTA_UM_NeutralCampAlert";
    case EDotaUserMessages::DOTA_UM_RockPaperScissorsStarted: return "DOTA_UM_RockPaperScissorsStarted";
    case EDotaUserMessages::DOTA_UM_RockPaperScissorsFinished: return "DOTA_UM_RockPaperScissorsFinished";
    case EDotaUserMessages::DOTA_UM_DuelOpponentKilled: return "DOTA_UM_DuelOpponentKilled";
    case EDotaUserMessages::DOTA_UM_DuelAccepted: return "DOTA_UM_DuelAccepted";
    case EDotaUserMessages::DOTA_UM_DuelRequested: return "DOTA_UM_DuelRequested";
    case EDotaUserMessages::DOTA_UM_MuertaReleaseEvent_AssignedTargetKilled: return "DOTA_UM_MuertaReleaseEvent_AssignedTargetKilled";
    case EDotaUserMessages::DOTA_UM_PlayerDraftSuggestPick: return "DOTA_UM_PlayerDraftSuggestPick";
    case EDotaUserMessages::DOTA_UM_PlayerDraftPick: return "DOTA_UM_PlayerDraftPick";
    case EDotaUserMessages::DOTA_UM_UpdateLinearProjectileCPData: return "DOTA_UM_UpdateLinearProjectileCPData";
    case EDotaUserMessages::DOTA_UM_GiftPlayer: return "DOTA_UM_GiftPlayer";
    case EDotaUserMessages::DOTA_UM_FacetPing: return "DOTA_UM_FacetPing";
    case EDotaUserMessages::DOTA_UM_InnatePing: return "DOTA_UM_InnatePing";
    case EDotaUserMessages::DOTA_UM_RoshanTimer: return "DOTA_UM_RoshanTimer";
    case EDotaUserMessages::DOTA_UM_NeutralCraftAvailable: return "DOTA_UM_NeutralCraftAvailable";
    case EDotaUserMessages::DOTA_UM_TimerAlert: return "DOTA_UM_TimerAlert";
    case EDotaUserMessages::DOTA_UM_MadstoneAlert: return "DOTA_UM_MadstoneAlert";
    case EDotaUserMessages::DOTA_UM_CourierLeftFountainAlert: return "DOTA_UM_CourierLeftFountainAlert";
    case EDotaUserMessages::DOTA_UM_MonsterHunter_InvestigationsAvailable: return "DOTA_UM_MonsterHunter_InvestigationsAvailable";
    case EDotaUserMessages::DOTA_UM_MonsterHunter_InvestigationGameState: return "DOTA_UM_MonsterHunter_InvestigationGameState";
    case EDotaUserMessages::DOTA_UM_MonsterHunter_HuntAlert: return "DOTA_UM_MonsterHunter_HuntAlert";
    case EDotaUserMessages::DOTA_UM_TormentorTimer: return "DOTA_UM_TormentorTimer";
    case EDotaUserMessages::DOTA_UM_KillEffect: return "DOTA_UM_KillEffect";
    case EDotaUserMessages::DOTA_UM_GiveItem: return "DOTA_UM_GiveItem";
    case EDotaUserMessages::DOTA_UM_TidehunterArcanaProgress_Ravages: return "DOTA_UM_TidehunterArcanaProgress_Ravages";
    case EDotaUserMessages::DOTA_UM_TidehunterArcanaProgress_Fish: return "DOTA_UM_TidehunterArcanaProgress_Fish";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EEconItemQuality v) noexcept {
    switch (v) {
    case EEconItemQuality::AE_UNDEFINED: return "AE_UNDEFINED";
    case EEconItemQuality::AE_BASE: return "AE_BASE";
    case EEconItemQuality::AE_GENUINE: return "AE_GENUINE";
    case EEconItemQuality::AE_VINTAGE: return "AE_VINTAGE";
    case EEconItemQuality::AE_UNUSUAL: return "AE_UNUSUAL";
    case EEconItemQuality::AE_UNIQUE: return "AE_UNIQUE";
    case EEconItemQuality::AE_COMMUNITY: return "AE_COMMUNITY";
    case EEconItemQuality::AE_DEVELOPER: return "AE_DEVELOPER";
    case EEconItemQuality::AE_SELFMADE: return "AE_SELFMADE";
    case EEconItemQuality::AE_CUSTOMIZED: return "AE_CUSTOMIZED";
    case EEconItemQuality::AE_STRANGE: return "AE_STRANGE";
    case EEconItemQuality::AE_COMPLETED: return "AE_COMPLETED";
    case EEconItemQuality::AE_HAUNTED: return "AE_HAUNTED";
    case EEconItemQuality::AE_TOURNAMENT: return "AE_TOURNAMENT";
    case EEconItemQuality::AE_FAVORED: return "AE_FAVORED";
    case EEconItemQuality::AE_ASCENDANT: return "AE_ASCENDANT";
    case EEconItemQuality::AE_AUTOGRAPHED: return "AE_AUTOGRAPHED";
    case EEconItemQuality::AE_LEGACY: return "AE_LEGACY";
    case EEconItemQuality::AE_EXALTED: return "AE_EXALTED";
    case EEconItemQuality::AE_FROZEN: return "AE_FROZEN";
    case EEconItemQuality::AE_CORRUPTED: return "AE_CORRUPTED";
    case EEconItemQuality::AE_LUCKY: return "AE_LUCKY";
    case EEconItemQuality::AE_INFUSED: return "AE_INFUSED";
    case EEconItemQuality::AE_GLITTER: return "AE_GLITTER";
    case EEconItemQuality::AE_HOLO: return "AE_HOLO";
    case EEconItemQuality::AE_GOLD: return "AE_GOLD";
    case EEconItemQuality::AE_MAX_TYPES: return "AE_MAX_TYPES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EEvent v) noexcept {
    switch (v) {
    case EEvent::EVENT_ID_NONE: return "EVENT_ID_NONE";
    case EEvent::EVENT_ID_DIRETIDE: return "EVENT_ID_DIRETIDE";
    case EEvent::EVENT_ID_SPRING_FESTIVAL: return "EVENT_ID_SPRING_FESTIVAL";
    case EEvent::EVENT_ID_FROSTIVUS_2013: return "EVENT_ID_FROSTIVUS_2013";
    case EEvent::EVENT_ID_COMPENDIUM_2014: return "EVENT_ID_COMPENDIUM_2014";
    case EEvent::EVENT_ID_NEXON_PC_BANG: return "EVENT_ID_NEXON_PC_BANG";
    case EEvent::EVENT_ID_PWRD_DAC_2015: return "EVENT_ID_PWRD_DAC_2015";
    case EEvent::EVENT_ID_NEW_BLOOM_2015: return "EVENT_ID_NEW_BLOOM_2015";
    case EEvent::EVENT_ID_INTERNATIONAL_2015: return "EVENT_ID_INTERNATIONAL_2015";
    case EEvent::EVENT_ID_FALL_MAJOR_2015: return "EVENT_ID_FALL_MAJOR_2015";
    case EEvent::EVENT_ID_ORACLE_PA: return "EVENT_ID_ORACLE_PA";
    case EEvent::EVENT_ID_NEW_BLOOM_2015_PREBEAST: return "EVENT_ID_NEW_BLOOM_2015_PREBEAST";
    case EEvent::EVENT_ID_FROSTIVUS: return "EVENT_ID_FROSTIVUS";
    case EEvent::EVENT_ID_WINTER_MAJOR_2016: return "EVENT_ID_WINTER_MAJOR_2016";
    case EEvent::EVENT_ID_INTERNATIONAL_2016: return "EVENT_ID_INTERNATIONAL_2016";
    case EEvent::EVENT_ID_FALL_MAJOR_2016: return "EVENT_ID_FALL_MAJOR_2016";
    case EEvent::EVENT_ID_WINTER_MAJOR_2017: return "EVENT_ID_WINTER_MAJOR_2017";
    case EEvent::EVENT_ID_NEW_BLOOM_2017: return "EVENT_ID_NEW_BLOOM_2017";
    case EEvent::EVENT_ID_INTERNATIONAL_2017: return "EVENT_ID_INTERNATIONAL_2017";
    case EEvent::EVENT_ID_PLUS_SUBSCRIPTION: return "EVENT_ID_PLUS_SUBSCRIPTION";
    case EEvent::EVENT_ID_SINGLES_DAY_2017: return "EVENT_ID_SINGLES_DAY_2017";
    case EEvent::EVENT_ID_FROSTIVUS_2017: return "EVENT_ID_FROSTIVUS_2017";
    case EEvent::EVENT_ID_INTERNATIONAL_2018: return "EVENT_ID_INTERNATIONAL_2018";
    case EEvent::EVENT_ID_FROSTIVUS_2018: return "EVENT_ID_FROSTIVUS_2018";
    case EEvent::EVENT_ID_NEW_BLOOM_2019: return "EVENT_ID_NEW_BLOOM_2019";
    case EEvent::EVENT_ID_INTERNATIONAL_2019: return "EVENT_ID_INTERNATIONAL_2019";
    case EEvent::EVENT_ID_NEW_PLAYER_EXPERIENCE: return "EVENT_ID_NEW_PLAYER_EXPERIENCE";
    case EEvent::EVENT_ID_FROSTIVUS_2019: return "EVENT_ID_FROSTIVUS_2019";
    case EEvent::EVENT_ID_NEW_BLOOM_2020: return "EVENT_ID_NEW_BLOOM_2020";
    case EEvent::EVENT_ID_INTERNATIONAL_2020: return "EVENT_ID_INTERNATIONAL_2020";
    case EEvent::EVENT_ID_TEAM_FANDOM: return "EVENT_ID_TEAM_FANDOM";
    case EEvent::EVENT_ID_DIRETIDE_2020: return "EVENT_ID_DIRETIDE_2020";
    case EEvent::EVENT_ID_SPRING_2021: return "EVENT_ID_SPRING_2021";
    case EEvent::EVENT_ID_FALL_2021: return "EVENT_ID_FALL_2021";
    case EEvent::EVENT_ID_TEAM_FANDOM_FALL_2021: return "EVENT_ID_TEAM_FANDOM_FALL_2021";
    case EEvent::EVENT_ID_TEAM_2021_2022_TOUR2: return "EVENT_ID_TEAM_2021_2022_TOUR2";
    case EEvent::EVENT_ID_INTERNATIONAL_2022: return "EVENT_ID_INTERNATIONAL_2022";
    case EEvent::EVENT_ID_TEAM_2021_2022_TOUR3: return "EVENT_ID_TEAM_2021_2022_TOUR3";
    case EEvent::EVENT_ID_TEAM_INTERNATIONAL_2022: return "EVENT_ID_TEAM_INTERNATIONAL_2022";
    case EEvent::EVENT_ID_PERMANENT_GRANTS: return "EVENT_ID_PERMANENT_GRANTS";
    case EEvent::EVENT_ID_MUERTA_RELEASE_SPRING2023: return "EVENT_ID_MUERTA_RELEASE_SPRING2023";
    case EEvent::EVENT_ID_TEAM_2023_TOUR1: return "EVENT_ID_TEAM_2023_TOUR1";
    case EEvent::EVENT_ID_TEAM_2023_TOUR2: return "EVENT_ID_TEAM_2023_TOUR2";
    case EEvent::EVENT_ID_TEAM_2023_TOUR3: return "EVENT_ID_TEAM_2023_TOUR3";
    case EEvent::EVENT_ID_INTERNATIONAL_2023: return "EVENT_ID_INTERNATIONAL_2023";
    case EEvent::EVENT_ID_10TH_ANNIVERSARY: return "EVENT_ID_10TH_ANNIVERSARY";
    case EEvent::EVENT_ID_CROWNFALL: return "EVENT_ID_CROWNFALL";
    case EEvent::EVENT_ID_FROSTIVUS_2023: return "EVENT_ID_FROSTIVUS_2023";
    case EEvent::EVENT_ID_INTERNATIONAL_2024: return "EVENT_ID_INTERNATIONAL_2024";
    case EEvent::EVENT_ID_FROSTIVUS_2024: return "EVENT_ID_FROSTIVUS_2024";
    case EEvent::EVENT_ID_MONSTER_HUNTER: return "EVENT_ID_MONSTER_HUNTER";
    case EEvent::EVENT_ID_INTERNATIONAL_2025: return "EVENT_ID_INTERNATIONAL_2025";
    case EEvent::EVENT_ID_FALL_2025: return "EVENT_ID_FALL_2025";
    case EEvent::EVENT_ID_DARK_CARNIVAL: return "EVENT_ID_DARK_CARNIVAL";
    case EEvent::EVENT_ID_WINTER_2025: return "EVENT_ID_WINTER_2025";
    case EEvent::EVENT_ID_SPRING_2026: return "EVENT_ID_SPRING_2026";
    case EEvent::EVENT_ID_SUMMER_2026: return "EVENT_ID_SUMMER_2026";
    case EEvent::EVENT_ID_FALL_2026: return "EVENT_ID_FALL_2026";
    case EEvent::EVENT_ID_WINTER_2026: return "EVENT_ID_WINTER_2026";
    case EEvent::EVENT_ID_INTERNATIONAL_2026: return "EVENT_ID_INTERNATIONAL_2026";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EEventActionPrerequisiteScoreType v) noexcept {
    switch (v) {
    case EEventActionPrerequisiteScoreType::Scalar: return "Scalar";
    case EEventActionPrerequisiteScoreType::Automatic: return "Automatic";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EEventActionScoreMode v) noexcept {
    switch (v) {
    case EEventActionScoreMode::k_eEventActionScoreMode_Add: return "k_eEventActionScoreMode_Add";
    case EEventActionScoreMode::k_eEventActionScoreMode_Min: return "k_eEventActionScoreMode_Min";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EEventPointAuditAction v) noexcept {
    switch (v) {
    case EEventPointAuditAction::eEventAudit_GrantMatchPoints: return "eEventAudit_GrantMatchPoints";
    case EEventPointAuditAction::eEventAudit_RedeemPrize: return "eEventAudit_RedeemPrize";
    case EEventPointAuditAction::eEventAudit_ManualGrant: return "eEventAudit_ManualGrant";
    case EEventPointAuditAction::eEventAudit_GrantAction_Points: return "eEventAudit_GrantAction_Points";
    case EEventPointAuditAction::eEventAudit_GrantOwnership: return "eEventAudit_GrantOwnership";
    case EEventPointAuditAction::eEventAudit_PointItemUsed: return "eEventAudit_PointItemUsed";
    case EEventPointAuditAction::eEventAudit_OfferingPoints: return "eEventAudit_OfferingPoints";
    case EEventPointAuditAction::eEventAudit_CafeLoginReward_DEPRECATED: return "eEventAudit_CafeLoginReward_DEPRECATED";
    case EEventPointAuditAction::eEventAudit_CafeSessionTime_DEPRECATED: return "eEventAudit_CafeSessionTime_DEPRECATED";
    case EEventPointAuditAction::eEventAudit_CafeMatchTimeReward_DEPRECATED: return "eEventAudit_CafeMatchTimeReward_DEPRECATED";
    case EEventPointAuditAction::eEventAudit_CafeMatchPlayed_DEPRECATED: return "eEventAudit_CafeMatchPlayed_DEPRECATED";
    case EEventPointAuditAction::eEventAudit_Reward: return "eEventAudit_Reward";
    case EEventPointAuditAction::eEventAudit_SupportGrant: return "eEventAudit_SupportGrant";
    case EEventPointAuditAction::eEventAudit_CompendiumSelection: return "eEventAudit_CompendiumSelection";
    case EEventPointAuditAction::eEventAudit_CompendiumSpectateMatch: return "eEventAudit_CompendiumSpectateMatch";
    case EEventPointAuditAction::eEventAudit_CompendiumGrant: return "eEventAudit_CompendiumGrant";
    case EEventPointAuditAction::eEventAudit_CompendiumDailyWin: return "eEventAudit_CompendiumDailyWin";
    case EEventPointAuditAction::eEventAudit_ChallengeCompleted: return "eEventAudit_ChallengeCompleted";
    case EEventPointAuditAction::eEventAudit_CharmReward: return "eEventAudit_CharmReward";
    case EEventPointAuditAction::eEventAudit_CompendiumUse: return "eEventAudit_CompendiumUse";
    case EEventPointAuditAction::eEventAudit_CompendiumMatch: return "eEventAudit_CompendiumMatch";
    case EEventPointAuditAction::eEventAudit_ChestOpended: return "eEventAudit_ChestOpended";
    case EEventPointAuditAction::eEventAudit_ActionItemUsed: return "eEventAudit_ActionItemUsed";
    case EEventPointAuditAction::eEventAudit_WagerCoinsEarned: return "eEventAudit_WagerCoinsEarned";
    case EEventPointAuditAction::eEventAudit_QuestChallenge: return "eEventAudit_QuestChallenge";
    case EEventPointAuditAction::eEventAudit_WagerCoinsSpent: return "eEventAudit_WagerCoinsSpent";
    case EEventPointAuditAction::eEventAudit_WagerXPEarned: return "eEventAudit_WagerXPEarned";
    case EEventPointAuditAction::eEventAudit_TipTransfer: return "eEventAudit_TipTransfer";
    case EEventPointAuditAction::eEventAudit_MysteryItemGranted: return "eEventAudit_MysteryItemGranted";
    case EEventPointAuditAction::eEventAudit_PlayedMatch: return "eEventAudit_PlayedMatch";
    case EEventPointAuditAction::eEventAudit_WagersSpent: return "eEventAudit_WagersSpent";
    case EEventPointAuditAction::eEventAudit_WagersGames: return "eEventAudit_WagersGames";
    case EEventPointAuditAction::eEventAudit_WagersGamesWon: return "eEventAudit_WagersGamesWon";
    case EEventPointAuditAction::eEventAudit_TipGiven: return "eEventAudit_TipGiven";
    case EEventPointAuditAction::eEventAudit_Unused1: return "eEventAudit_Unused1";
    case EEventPointAuditAction::eEventAudit_Unused2: return "eEventAudit_Unused2";
    case EEventPointAuditAction::eEventAudit_WeekendTourneyPayout: return "eEventAudit_WeekendTourneyPayout";
    case EEventPointAuditAction::eEventAudit_RewardRedeemed: return "eEventAudit_RewardRedeemed";
    case EEventPointAuditAction::eEventAudit_InGamePredictionCorrect: return "eEventAudit_InGamePredictionCorrect";
    case EEventPointAuditAction::eEventAudit_FantasyReward: return "eEventAudit_FantasyReward";
    case EEventPointAuditAction::eEventAudit_BracketReward: return "eEventAudit_BracketReward";
    case EEventPointAuditAction::eEventAudit_BattleCupPoints: return "eEventAudit_BattleCupPoints";
    case EEventPointAuditAction::eEventAudit_ClaimAction: return "eEventAudit_ClaimAction";
    case EEventPointAuditAction::eEventAudit_ClaimActionPointCost: return "eEventAudit_ClaimActionPointCost";
    case EEventPointAuditAction::eEventAudit_ClaimActionPremiumPointCost: return "eEventAudit_ClaimActionPremiumPointCost";
    case EEventPointAuditAction::eEventAudit_CustomGameWin: return "eEventAudit_CustomGameWin";
    case EEventPointAuditAction::eEventAudit_EligibleForWeeklyDraw: return "eEventAudit_EligibleForWeeklyDraw";
    case EEventPointAuditAction::eEventAudit_ClaimedWeeklyDraw: return "eEventAudit_ClaimedWeeklyDraw";
    case EEventPointAuditAction::eEventAudit_WeeklyGameResult: return "eEventAudit_WeeklyGameResult";
    case EEventPointAuditAction::eEventAudit_TriviaPointsEarned: return "eEventAudit_TriviaPointsEarned";
    case EEventPointAuditAction::eEventAudit_CompendiumPrediction: return "eEventAudit_CompendiumPrediction";
    case EEventPointAuditAction::eEventAudit_CompendiumBracketPrediction: return "eEventAudit_CompendiumBracketPrediction";
    case EEventPointAuditAction::eEventAudit_ItemGifted: return "eEventAudit_ItemGifted";
    case EEventPointAuditAction::eEventAudit_ExploitCorrection: return "eEventAudit_ExploitCorrection";
    case EEventPointAuditAction::eEventAudit_EventGameReward: return "eEventAudit_EventGameReward";
    case EEventPointAuditAction::eEventAudit_RewardNotify: return "eEventAudit_RewardNotify";
    case EEventPointAuditAction::eEventAudit_EventGameSpend: return "eEventAudit_EventGameSpend";
    case EEventPointAuditAction::eEventAudit_WonMatchWithPlus: return "eEventAudit_WonMatchWithPlus";
    case EEventPointAuditAction::eEventAudit_LostMatchWithPlus: return "eEventAudit_LostMatchWithPlus";
    case EEventPointAuditAction::eEventAudit_FirstMatchWithPlus: return "eEventAudit_FirstMatchWithPlus";
    case EEventPointAuditAction::eEventAudit_WonMatch: return "eEventAudit_WonMatch";
    case EEventPointAuditAction::eEventAudit_RecycleHeroRelic: return "eEventAudit_RecycleHeroRelic";
    case EEventPointAuditAction::eEventAudit_PurchaseHeroRelic: return "eEventAudit_PurchaseHeroRelic";
    case EEventPointAuditAction::eEventAudit_PurchaseRandomHeroRelic: return "eEventAudit_PurchaseRandomHeroRelic";
    case EEventPointAuditAction::eEventAudit_RevokeOwnership: return "eEventAudit_RevokeOwnership";
    case EEventPointAuditAction::eEventAudit_PlusInitialActivation: return "eEventAudit_PlusInitialActivation";
    case EEventPointAuditAction::eEventAudit_CavernCrawlRoomClaimed: return "eEventAudit_CavernCrawlRoomClaimed";
    case EEventPointAuditAction::eEventAudit_TipReceived: return "eEventAudit_TipReceived";
    case EEventPointAuditAction::eEventAudit_SuccessfulProPrediction: return "eEventAudit_SuccessfulProPrediction";
    case EEventPointAuditAction::eEventAudit_Mutation: return "eEventAudit_Mutation";
    case EEventPointAuditAction::eEventAudit_BonusTreasure: return "eEventAudit_BonusTreasure";
    case EEventPointAuditAction::eEventAudit_ProPrediction: return "eEventAudit_ProPrediction";
    case EEventPointAuditAction::eEventAudit_DuplicateRelicRefund: return "eEventAudit_DuplicateRelicRefund";
    case EEventPointAuditAction::eEventAudit_WonMatchDuringEvent: return "eEventAudit_WonMatchDuringEvent";
    case EEventPointAuditAction::eEventAudit_CommendGiven: return "eEventAudit_CommendGiven";
    case EEventPointAuditAction::eEventAudit_DevGrant: return "eEventAudit_DevGrant";
    case EEventPointAuditAction::eEventAudit_InstallDPCApp: return "eEventAudit_InstallDPCApp";
    case EEventPointAuditAction::eEventAudit_ItemConsumed: return "eEventAudit_ItemConsumed";
    case EEventPointAuditAction::eEventAudit_DugUpTreasure: return "eEventAudit_DugUpTreasure";
    case EEventPointAuditAction::eEventAudit_CoachedMatch: return "eEventAudit_CoachedMatch";
    case EEventPointAuditAction::eEventAudit_CoachTeammateRating: return "eEventAudit_CoachTeammateRating";
    case EEventPointAuditAction::eEventAudit_AddedPartyFinder: return "eEventAudit_AddedPartyFinder";
    case EEventPointAuditAction::eEventAudit_AbilityUsed: return "eEventAudit_AbilityUsed";
    case EEventPointAuditAction::eEventAudit_RewardForTreasureOpened: return "eEventAudit_RewardForTreasureOpened";
    case EEventPointAuditAction::eEventAudit_AllStarGame: return "eEventAudit_AllStarGame";
    case EEventPointAuditAction::eEventAudit_UnderDraft: return "eEventAudit_UnderDraft";
    case EEventPointAuditAction::eEventAudit_GuildContract: return "eEventAudit_GuildContract";
    case EEventPointAuditAction::eEventAudit_BountyClaimed: return "eEventAudit_BountyClaimed";
    case EEventPointAuditAction::eEventAudit_WagerStreakCompleted: return "eEventAudit_WagerStreakCompleted";
    case EEventPointAuditAction::eEventAudit_SuccessfulBountyIssued: return "eEventAudit_SuccessfulBountyIssued";
    case EEventPointAuditAction::eEventAudit_GauntletCompleted: return "eEventAudit_GauntletCompleted";
    case EEventPointAuditAction::eEventAudit_CandyGained: return "eEventAudit_CandyGained";
    case EEventPointAuditAction::eEventAudit_GuildWeeklyLeaderboard: return "eEventAudit_GuildWeeklyLeaderboard";
    case EEventPointAuditAction::eEventAudit_MatchMVP: return "eEventAudit_MatchMVP";
    case EEventPointAuditAction::eEventAudit_GainedRelicLevels: return "eEventAudit_GainedRelicLevels";
    case EEventPointAuditAction::eEventAudit_InGameAction: return "eEventAudit_InGameAction";
    case EEventPointAuditAction::eEventAudit_ActionListGrant: return "eEventAudit_ActionListGrant";
    case EEventPointAuditAction::eEventAudit_WeeklyQuestReward: return "eEventAudit_WeeklyQuestReward";
    case EEventPointAuditAction::eEventAudit_TwitchDrop: return "eEventAudit_TwitchDrop";
    case EEventPointAuditAction::eEventAudit_SupportersClubTeamWon: return "eEventAudit_SupportersClubTeamWon";
    case EEventPointAuditAction::eEventAudit_PlayerCardFullTeams: return "eEventAudit_PlayerCardFullTeams";
    case EEventPointAuditAction::eEventAudit_ContestVote: return "eEventAudit_ContestVote";
    case EEventPointAuditAction::eEventAudit_CompendiumPredictionSet: return "eEventAudit_CompendiumPredictionSet";
    case EEventPointAuditAction::eEventAudit_BlessingPurchase: return "eEventAudit_BlessingPurchase";
    case EEventPointAuditAction::eEventAudit_MysteryBoxReward: return "eEventAudit_MysteryBoxReward";
    case EEventPointAuditAction::eEventAudit_PurchaseAvoidPlayerSlot: return "eEventAudit_PurchaseAvoidPlayerSlot";
    case EEventPointAuditAction::eEventAudit_FeaturedGamemodePlayed: return "eEventAudit_FeaturedGamemodePlayed";
    case EEventPointAuditAction::eEventAudit_BattleReport: return "eEventAudit_BattleReport";
    case EEventPointAuditAction::eEventAudit_StickerTeamPageCompletion: return "eEventAudit_StickerTeamPageCompletion";
    case EEventPointAuditAction::eEventAudit_StickerPlaced: return "eEventAudit_StickerPlaced";
    case EEventPointAuditAction::eEventAudit_LostMatch: return "eEventAudit_LostMatch";
    case EEventPointAuditAction::eEventAudit_CandyShopPurchase: return "eEventAudit_CandyShopPurchase";
    case EEventPointAuditAction::eEventAudit_FantasyCraftingMats: return "eEventAudit_FantasyCraftingMats";
    case EEventPointAuditAction::eEventAudit_FantasyClaimReward: return "eEventAudit_FantasyClaimReward";
    case EEventPointAuditAction::eEventAudit_OverworldNodeReward: return "eEventAudit_OverworldNodeReward";
    case EEventPointAuditAction::eEventAudit_OverworldEncounterReward: return "eEventAudit_OverworldEncounterReward";
    case EEventPointAuditAction::eEventAudit_OverworldNodeUnlocked: return "eEventAudit_OverworldNodeUnlocked";
    case EEventPointAuditAction::eEventAudit_CraftworksPurchase: return "eEventAudit_CraftworksPurchase";
    case EEventPointAuditAction::eEventAudit_MonsterHunterCraft: return "eEventAudit_MonsterHunterCraft";
    case EEventPointAuditAction::eEventAudit_MonsterHunterRankReward: return "eEventAudit_MonsterHunterRankReward";
    case EEventPointAuditAction::eEventAudit_MonsterHunterCodexReward: return "eEventAudit_MonsterHunterCodexReward";
    case EEventPointAuditAction::eEventAudit_MonsterHunterCraftSet: return "eEventAudit_MonsterHunterCraftSet";
    case EEventPointAuditAction::eEventAudit_CompanionPrediction: return "eEventAudit_CompanionPrediction";
    case EEventPointAuditAction::eEventAudit_EventRankingReward: return "eEventAudit_EventRankingReward";
    case EEventPointAuditAction::eEventAudit_ConvertPoints: return "eEventAudit_ConvertPoints";
    case EEventPointAuditAction::eEventAudit_MonsterHunterAutoCraft: return "eEventAudit_MonsterHunterAutoCraft";
    case EEventPointAuditAction::eEventAudit_QuarteroAntiqueCashIn: return "eEventAudit_QuarteroAntiqueCashIn";
    case EEventPointAuditAction::eEventAudit_OverworldFortuneReward: return "eEventAudit_OverworldFortuneReward";
    case EEventPointAuditAction::eEventAudit_OverworldFortuneRequest: return "eEventAudit_OverworldFortuneRequest";
    case EEventPointAuditAction::eEventAudit_OverworldFortunePermanentReward: return "eEventAudit_OverworldFortunePermanentReward";
    case EEventPointAuditAction::eEventAudit_OverworldFortuneTellerStoryNodeReward: return "eEventAudit_OverworldFortuneTellerStoryNodeReward";
    case EEventPointAuditAction::eEventAudit_Count: return "eEventAudit_Count";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EFantasyMutationOperation v) noexcept {
    switch (v) {
    case EFantasyMutationOperation::k_eFantasyMutationOperation_RollEverything: return "k_eFantasyMutationOperation_RollEverything";
    case EFantasyMutationOperation::k_eFantasyMutationOperation_RollShape: return "k_eFantasyMutationOperation_RollShape";
    case EFantasyMutationOperation::k_eFantasyMutationOperation_RollQuality: return "k_eFantasyMutationOperation_RollQuality";
    case EFantasyMutationOperation::k_eFantasyMutationOperation_RollStat: return "k_eFantasyMutationOperation_RollStat";
    case EFantasyMutationOperation::k_eFantasyMutationOperation_IncreaseQuality: return "k_eFantasyMutationOperation_IncreaseQuality";
    case EFantasyMutationOperation::k_eFantasyMutationOperation_DecreaseQuality: return "k_eFantasyMutationOperation_DecreaseQuality";
    case EFantasyMutationOperation::k_eFantasyMutationOperation_IncreaseOneQuality: return "k_eFantasyMutationOperation_IncreaseOneQuality";
    case EFantasyMutationOperation::k_eFantasyMutationOperation_IncreaseTwoQualitiesDecreaseOne: return "k_eFantasyMutationOperation_IncreaseTwoQualitiesDecreaseOne";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EFantasyMutationTarget v) noexcept {
    switch (v) {
    case EFantasyMutationTarget::k_eFantasyMutationTarget_None: return "k_eFantasyMutationTarget_None";
    case EFantasyMutationTarget::k_eFantasyMutationTarget_Prefix: return "k_eFantasyMutationTarget_Prefix";
    case EFantasyMutationTarget::k_eFantasyMutationTarget_Player: return "k_eFantasyMutationTarget_Player";
    case EFantasyMutationTarget::k_eFantasyMutationTarget_Suffix: return "k_eFantasyMutationTarget_Suffix";
    case EFantasyMutationTarget::k_eFantasyMutationTarget_Rubies: return "k_eFantasyMutationTarget_Rubies";
    case EFantasyMutationTarget::k_eFantasyMutationTarget_Sapphires: return "k_eFantasyMutationTarget_Sapphires";
    case EFantasyMutationTarget::k_eFantasyMutationTarget_Emeralds: return "k_eFantasyMutationTarget_Emeralds";
    case EFantasyMutationTarget::k_eFantasyMutationTarget_Adjacent: return "k_eFantasyMutationTarget_Adjacent";
    case EFantasyMutationTarget::k_eFantasyMutationTarget_OperationChoice: return "k_eFantasyMutationTarget_OperationChoice";
    case EFantasyMutationTarget::k_eFantasyMutationTarget_AllColor: return "k_eFantasyMutationTarget_AllColor";
    case EFantasyMutationTarget::k_eFantasyMutationTarget_OneColor: return "k_eFantasyMutationTarget_OneColor";
    case EFantasyMutationTarget::k_eFantasyMutationTarget_FirstColor: return "k_eFantasyMutationTarget_FirstColor";
    case EFantasyMutationTarget::k_eFantasyMutationTarget_LastColor: return "k_eFantasyMutationTarget_LastColor";
    case EFantasyMutationTarget::k_eFantasyMutationTarget_All: return "k_eFantasyMutationTarget_All";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EFantasyOperationTarget v) noexcept {
    switch (v) {
    case EFantasyOperationTarget::k_eFantasyOperationTarget_None: return "k_eFantasyOperationTarget_None";
    case EFantasyOperationTarget::k_eFantasyOperationTarget_GemType: return "k_eFantasyOperationTarget_GemType";
    case EFantasyOperationTarget::k_eFantasyOperationTarget_Region: return "k_eFantasyOperationTarget_Region";
    case EFantasyOperationTarget::k_eFantasyOperationTarget_SpecificGem: return "k_eFantasyOperationTarget_SpecificGem";
    case EFantasyOperationTarget::k_eFantasyOperationTarget_Title: return "k_eFantasyOperationTarget_Title";
    case EFantasyOperationTarget::k_eFantasyOperationTarget_ExtraInput: return "k_eFantasyOperationTarget_ExtraInput";
    case EFantasyOperationTarget::k_eFantasyOperationTarget_PlayerDraft: return "k_eFantasyOperationTarget_PlayerDraft";
    case EFantasyOperationTarget::k_eFantasyOperationTarget_TitleDraft: return "k_eFantasyOperationTarget_TitleDraft";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EFantasyShapeBehavior v) noexcept {
    switch (v) {
    case EFantasyShapeBehavior::k_eFantasyShapeBehavior_Invalid: return "k_eFantasyShapeBehavior_Invalid";
    case EFantasyShapeBehavior::k_eFantasyShapeBehavior_MinQuality: return "k_eFantasyShapeBehavior_MinQuality";
    case EFantasyShapeBehavior::k_eFantasyShapeBehavior_AdjBonus: return "k_eFantasyShapeBehavior_AdjBonus";
    case EFantasyShapeBehavior::k_eFantasyShapeBehavior_StealBonus: return "k_eFantasyShapeBehavior_StealBonus";
    case EFantasyShapeBehavior::k_eFantasyShapeBehavior_OnlyOne: return "k_eFantasyShapeBehavior_OnlyOne";
    case EFantasyShapeBehavior::k_eFantasyShapeBehavior_NeedMultiples: return "k_eFantasyShapeBehavior_NeedMultiples";
    case EFantasyShapeBehavior::k_eFantasyShapeBehavior_UniqueQualities: return "k_eFantasyShapeBehavior_UniqueQualities";
    case EFantasyShapeBehavior::k_eFantasyShapeBehavior_COUNT: return "k_eFantasyShapeBehavior_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EFantasyStatMatchMode v) noexcept {
    switch (v) {
    case EFantasyStatMatchMode::k_FantasyStatMatchMode_Any: return "k_FantasyStatMatchMode_Any";
    case EFantasyStatMatchMode::k_FantasyStatMatchMode_All: return "k_FantasyStatMatchMode_All";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EFantasyStatType v) noexcept {
    switch (v) {
    case EFantasyStatType::k_eFantasyStatType_Player: return "k_eFantasyStatType_Player";
    case EFantasyStatType::k_eFantasyStatType_Team: return "k_eFantasyStatType_Team";
    case EFantasyStatType::k_eFantasyStatType_Game: return "k_eFantasyStatType_Game";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EGCBaseClientMsg v) noexcept {
    switch (v) {
    case EGCBaseClientMsg::k_EMsgGCPingRequest: return "k_EMsgGCPingRequest";
    case EGCBaseClientMsg::k_EMsgGCPingResponse: return "k_EMsgGCPingResponse";
    case EGCBaseClientMsg::k_EMsgGCToClientPollConvarRequest: return "k_EMsgGCToClientPollConvarRequest";
    case EGCBaseClientMsg::k_EMsgGCToClientPollConvarResponse: return "k_EMsgGCToClientPollConvarResponse";
    case EGCBaseClientMsg::k_EMsgGCCompressedMsgToClient: return "k_EMsgGCCompressedMsgToClient";
    case EGCBaseClientMsg::k_EMsgGCCompressedMsgToClient_Legacy: return "k_EMsgGCCompressedMsgToClient_Legacy";
    case EGCBaseClientMsg::k_EMsgGCToClientRequestDropped: return "k_EMsgGCToClientRequestDropped";
    case EGCBaseClientMsg::k_EMsgGCClientWelcome: return "k_EMsgGCClientWelcome";
    case EGCBaseClientMsg::k_EMsgGCServerWelcome: return "k_EMsgGCServerWelcome";
    case EGCBaseClientMsg::k_EMsgGCClientHello: return "k_EMsgGCClientHello";
    case EGCBaseClientMsg::k_EMsgGCServerHello: return "k_EMsgGCServerHello";
    case EGCBaseClientMsg::k_EMsgGCClientConnectionStatus: return "k_EMsgGCClientConnectionStatus";
    case EGCBaseClientMsg::k_EMsgGCServerConnectionStatus: return "k_EMsgGCServerConnectionStatus";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EGCBaseMsg v) noexcept {
    switch (v) {
    case EGCBaseMsg::k_EMsgGCInviteToParty: return "k_EMsgGCInviteToParty";
    case EGCBaseMsg::k_EMsgGCInvitationCreated: return "k_EMsgGCInvitationCreated";
    case EGCBaseMsg::k_EMsgGCPartyInviteResponse: return "k_EMsgGCPartyInviteResponse";
    case EGCBaseMsg::k_EMsgGCKickFromParty: return "k_EMsgGCKickFromParty";
    case EGCBaseMsg::k_EMsgGCLeaveParty: return "k_EMsgGCLeaveParty";
    case EGCBaseMsg::k_EMsgGCServerAvailable: return "k_EMsgGCServerAvailable";
    case EGCBaseMsg::k_EMsgGCClientConnectToServer: return "k_EMsgGCClientConnectToServer";
    case EGCBaseMsg::k_EMsgGCGameServerInfo: return "k_EMsgGCGameServerInfo";
    case EGCBaseMsg::k_EMsgGCLANServerAvailable: return "k_EMsgGCLANServerAvailable";
    case EGCBaseMsg::k_EMsgGCInviteToLobby: return "k_EMsgGCInviteToLobby";
    case EGCBaseMsg::k_EMsgGCLobbyInviteResponse: return "k_EMsgGCLobbyInviteResponse";
    case EGCBaseMsg::k_EMsgGCToClientPollFileRequest: return "k_EMsgGCToClientPollFileRequest";
    case EGCBaseMsg::k_EMsgGCToClientPollFileResponse: return "k_EMsgGCToClientPollFileResponse";
    case EGCBaseMsg::k_EMsgGCToGCPerformManualOp: return "k_EMsgGCToGCPerformManualOp";
    case EGCBaseMsg::k_EMsgGCToGCPerformManualOpCompleted: return "k_EMsgGCToGCPerformManualOpCompleted";
    case EGCBaseMsg::k_EMsgGCToGCReloadServerRegionSettings: return "k_EMsgGCToGCReloadServerRegionSettings";
    case EGCBaseMsg::k_EMsgGCAdditionalWelcomeMsgList: return "k_EMsgGCAdditionalWelcomeMsgList";
    case EGCBaseMsg::k_EMsgGCToClientApplyRemoteConVars: return "k_EMsgGCToClientApplyRemoteConVars";
    case EGCBaseMsg::k_EMsgGCToServerApplyRemoteConVars: return "k_EMsgGCToServerApplyRemoteConVars";
    case EGCBaseMsg::k_EMsgClientToGCIntegrityStatus: return "k_EMsgClientToGCIntegrityStatus";
    case EGCBaseMsg::k_EMsgClientToGCAggregateMetrics: return "k_EMsgClientToGCAggregateMetrics";
    case EGCBaseMsg::k_EMsgGCToClientAggregateMetricsBackoff: return "k_EMsgGCToClientAggregateMetricsBackoff";
    case EGCBaseMsg::k_EMsgGCToServerSteamLearnAccessTokensChanged: return "k_EMsgGCToServerSteamLearnAccessTokensChanged";
    case EGCBaseMsg::k_EMsgGCToServerSteamLearnUseHTTP: return "k_EMsgGCToServerSteamLearnUseHTTP";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EGCEconBaseMsg v) noexcept {
    switch (v) {
    case EGCEconBaseMsg::k_EMsgGCGenericResult: return "k_EMsgGCGenericResult";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EGCItemMsg v) noexcept {
    switch (v) {
    case EGCItemMsg::k_EMsgGCBase: return "k_EMsgGCBase";
    case EGCItemMsg::k_EMsgGCSetItemPosition: return "k_EMsgGCSetItemPosition";
    case EGCItemMsg::k_EMsgClientToGCPackBundle: return "k_EMsgClientToGCPackBundle";
    case EGCItemMsg::k_EMsgClientToGCPackBundleResponse: return "k_EMsgClientToGCPackBundleResponse";
    case EGCItemMsg::k_EMsgGCDelete: return "k_EMsgGCDelete";
    case EGCItemMsg::k_EMsgGCVerifyCacheSubscription: return "k_EMsgGCVerifyCacheSubscription";
    case EGCItemMsg::k_EMsgClientToGCNameItem: return "k_EMsgClientToGCNameItem";
    case EGCItemMsg::k_EMsgGCPaintItem: return "k_EMsgGCPaintItem";
    case EGCItemMsg::k_EMsgGCPaintItemResponse: return "k_EMsgGCPaintItemResponse";
    case EGCItemMsg::k_EMsgGCNameBaseItem: return "k_EMsgGCNameBaseItem";
    case EGCItemMsg::k_EMsgGCNameBaseItemResponse: return "k_EMsgGCNameBaseItemResponse";
    case EGCItemMsg::k_EMsgGCUseItemRequest: return "k_EMsgGCUseItemRequest";
    case EGCItemMsg::k_EMsgGCUseItemResponse: return "k_EMsgGCUseItemResponse";
    case EGCItemMsg::k_EMsgGCGiftedItems: return "k_EMsgGCGiftedItems";
    case EGCItemMsg::k_EMsgGCUnwrapGiftRequest: return "k_EMsgGCUnwrapGiftRequest";
    case EGCItemMsg::k_EMsgGCUnwrapGiftResponse: return "k_EMsgGCUnwrapGiftResponse";
    case EGCItemMsg::k_EMsgGCDeleteItem: return "k_EMsgGCDeleteItem";
    case EGCItemMsg::k_EMsgGCSortItems: return "k_EMsgGCSortItems";
    case EGCItemMsg::k_EMsgGCBackpackSortFinished: return "k_EMsgGCBackpackSortFinished";
    case EGCItemMsg::k_EMsgGCAdjustItemEquippedState: return "k_EMsgGCAdjustItemEquippedState";
    case EGCItemMsg::k_EMsgGCItemAcknowledged: return "k_EMsgGCItemAcknowledged";
    case EGCItemMsg::k_EMsgClientToGCNameItemResponse: return "k_EMsgClientToGCNameItemResponse";
    case EGCItemMsg::k_EMsgGCApplyStrangePart: return "k_EMsgGCApplyStrangePart";
    case EGCItemMsg::k_EMsgGCApplyPennantUpgrade: return "k_EMsgGCApplyPennantUpgrade";
    case EGCItemMsg::k_EMsgGCSetItemPositions: return "k_EMsgGCSetItemPositions";
    case EGCItemMsg::k_EMsgGCApplyEggEssence: return "k_EMsgGCApplyEggEssence";
    case EGCItemMsg::k_EMsgGCNameEggEssenceResponse: return "k_EMsgGCNameEggEssenceResponse";
    case EGCItemMsg::k_EMsgGCExtractGems: return "k_EMsgGCExtractGems";
    case EGCItemMsg::k_EMsgGCAddSocket: return "k_EMsgGCAddSocket";
    case EGCItemMsg::k_EMsgGCAddItemToSocket: return "k_EMsgGCAddItemToSocket";
    case EGCItemMsg::k_EMsgGCAddItemToSocketResponse: return "k_EMsgGCAddItemToSocketResponse";
    case EGCItemMsg::k_EMsgGCAddSocketResponse: return "k_EMsgGCAddSocketResponse";
    case EGCItemMsg::k_EMsgGCResetStrangeGemCount: return "k_EMsgGCResetStrangeGemCount";
    case EGCItemMsg::k_EMsgGCRequestCrateItems: return "k_EMsgGCRequestCrateItems";
    case EGCItemMsg::k_EMsgGCRequestCrateItemsResponse: return "k_EMsgGCRequestCrateItemsResponse";
    case EGCItemMsg::k_EMsgGCExtractGemsResponse: return "k_EMsgGCExtractGemsResponse";
    case EGCItemMsg::k_EMsgGCResetStrangeGemCountResponse: return "k_EMsgGCResetStrangeGemCountResponse";
    case EGCItemMsg::k_EMsgGCServerUseItemRequest: return "k_EMsgGCServerUseItemRequest";
    case EGCItemMsg::k_EMsgGCAddGiftItem: return "k_EMsgGCAddGiftItem";
    case EGCItemMsg::k_EMsgSQLGCToGCRevokeUntrustedGift: return "k_EMsgSQLGCToGCRevokeUntrustedGift";
    case EGCItemMsg::k_EMsgClientToGCRemoveItemGifterAttributes: return "k_EMsgClientToGCRemoveItemGifterAttributes";
    case EGCItemMsg::k_EMsgClientToGCRemoveItemName: return "k_EMsgClientToGCRemoveItemName";
    case EGCItemMsg::k_EMsgClientToGCRemoveItemDescription: return "k_EMsgClientToGCRemoveItemDescription";
    case EGCItemMsg::k_EMsgClientToGCRemoveItemAttributeResponse: return "k_EMsgClientToGCRemoveItemAttributeResponse";
    case EGCItemMsg::k_EMsgGCDev_NewItemRequest: return "k_EMsgGCDev_NewItemRequest";
    case EGCItemMsg::k_EMsgGCDev_NewItemRequestResponse: return "k_EMsgGCDev_NewItemRequestResponse";
    case EGCItemMsg::k_EMsgGCDev_UnlockAllItemStylesRequest: return "k_EMsgGCDev_UnlockAllItemStylesRequest";
    case EGCItemMsg::k_EMsgGCDev_UnlockAllItemStylesResponse: return "k_EMsgGCDev_UnlockAllItemStylesResponse";
    case EGCItemMsg::k_EMsgGCStorePurchaseFinalize: return "k_EMsgGCStorePurchaseFinalize";
    case EGCItemMsg::k_EMsgGCStorePurchaseFinalizeResponse: return "k_EMsgGCStorePurchaseFinalizeResponse";
    case EGCItemMsg::k_EMsgGCStorePurchaseCancel: return "k_EMsgGCStorePurchaseCancel";
    case EGCItemMsg::k_EMsgGCStorePurchaseCancelResponse: return "k_EMsgGCStorePurchaseCancelResponse";
    case EGCItemMsg::k_EMsgGCStorePurchaseInit: return "k_EMsgGCStorePurchaseInit";
    case EGCItemMsg::k_EMsgGCStorePurchaseInitResponse: return "k_EMsgGCStorePurchaseInitResponse";
    case EGCItemMsg::k_EMsgGCToGCBannedWordListUpdated: return "k_EMsgGCToGCBannedWordListUpdated";
    case EGCItemMsg::k_EMsgGCToGCDirtySDOCache: return "k_EMsgGCToGCDirtySDOCache";
    case EGCItemMsg::k_EMsgGCToGCUpdateSQLKeyValue: return "k_EMsgGCToGCUpdateSQLKeyValue";
    case EGCItemMsg::k_EMsgGCToGCBroadcastConsoleCommand: return "k_EMsgGCToGCBroadcastConsoleCommand";
    case EGCItemMsg::k_EMsgGCServerVersionUpdated: return "k_EMsgGCServerVersionUpdated";
    case EGCItemMsg::k_EMsgGCApplyAutograph: return "k_EMsgGCApplyAutograph";
    case EGCItemMsg::k_EMsgGCToGCWebAPIAccountChanged: return "k_EMsgGCToGCWebAPIAccountChanged";
    case EGCItemMsg::k_EMsgGCClientVersionUpdated: return "k_EMsgGCClientVersionUpdated";
    case EGCItemMsg::k_EMsgGCToGCUpdateWelcomeMsg: return "k_EMsgGCToGCUpdateWelcomeMsg";
    case EGCItemMsg::k_EMsgGCToGCPlayerStrangeCountAdjustments: return "k_EMsgGCToGCPlayerStrangeCountAdjustments";
    case EGCItemMsg::k_EMsgGCRequestStoreSalesData: return "k_EMsgGCRequestStoreSalesData";
    case EGCItemMsg::k_EMsgGCRequestStoreSalesDataResponse: return "k_EMsgGCRequestStoreSalesDataResponse";
    case EGCItemMsg::k_EMsgGCRequestStoreSalesDataUpToDateResponse: return "k_EMsgGCRequestStoreSalesDataUpToDateResponse";
    case EGCItemMsg::k_EMsgGCToGCPingRequest: return "k_EMsgGCToGCPingRequest";
    case EGCItemMsg::k_EMsgGCToGCPingResponse: return "k_EMsgGCToGCPingResponse";
    case EGCItemMsg::k_EMsgGCToGCGetUserSessionServer: return "k_EMsgGCToGCGetUserSessionServer";
    case EGCItemMsg::k_EMsgGCToGCGetUserSessionServerResponse: return "k_EMsgGCToGCGetUserSessionServerResponse";
    case EGCItemMsg::k_EMsgGCToGCGetUserServerMembers: return "k_EMsgGCToGCGetUserServerMembers";
    case EGCItemMsg::k_EMsgGCToGCGetUserServerMembersResponse: return "k_EMsgGCToGCGetUserServerMembersResponse";
    case EGCItemMsg::k_EMsgGCToGCCanUseDropRateBonus: return "k_EMsgGCToGCCanUseDropRateBonus";
    case EGCItemMsg::k_EMsgSQLAddDropRateBonus: return "k_EMsgSQLAddDropRateBonus";
    case EGCItemMsg::k_EMsgGCToGCRefreshSOCache: return "k_EMsgGCToGCRefreshSOCache";
    case EGCItemMsg::k_EMsgGCToGCGrantAccountRolledItems: return "k_EMsgGCToGCGrantAccountRolledItems";
    case EGCItemMsg::k_EMsgGCToGCGrantSelfMadeItemToAccount: return "k_EMsgGCToGCGrantSelfMadeItemToAccount";
    case EGCItemMsg::k_EMsgGCToGCUnlockCrate: return "k_EMsgGCToGCUnlockCrate";
    case EGCItemMsg::k_EMsgGCStatueCraft: return "k_EMsgGCStatueCraft";
    case EGCItemMsg::k_EMsgGCRedeemCode: return "k_EMsgGCRedeemCode";
    case EGCItemMsg::k_EMsgGCRedeemCodeResponse: return "k_EMsgGCRedeemCodeResponse";
    case EGCItemMsg::k_EMsgGCToGCItemConsumptionRollback: return "k_EMsgGCToGCItemConsumptionRollback";
    case EGCItemMsg::k_EMsgClientToGCWrapAndDeliverGift: return "k_EMsgClientToGCWrapAndDeliverGift";
    case EGCItemMsg::k_EMsgClientToGCWrapAndDeliverGiftResponse: return "k_EMsgClientToGCWrapAndDeliverGiftResponse";
    case EGCItemMsg::k_EMsgClientToGCUnpackBundleResponse: return "k_EMsgClientToGCUnpackBundleResponse";
    case EGCItemMsg::k_EMsgGCToClientStoreTransactionCompleted: return "k_EMsgGCToClientStoreTransactionCompleted";
    case EGCItemMsg::k_EMsgClientToGCEquipItems: return "k_EMsgClientToGCEquipItems";
    case EGCItemMsg::k_EMsgClientToGCEquipItemsResponse: return "k_EMsgClientToGCEquipItemsResponse";
    case EGCItemMsg::k_EMsgClientToGCUnlockItemStyle: return "k_EMsgClientToGCUnlockItemStyle";
    case EGCItemMsg::k_EMsgClientToGCUnlockItemStyleResponse: return "k_EMsgClientToGCUnlockItemStyleResponse";
    case EGCItemMsg::k_EMsgClientToGCSetItemInventoryCategory: return "k_EMsgClientToGCSetItemInventoryCategory";
    case EGCItemMsg::k_EMsgClientToGCUnlockCrate: return "k_EMsgClientToGCUnlockCrate";
    case EGCItemMsg::k_EMsgClientToGCUnlockCrateResponse: return "k_EMsgClientToGCUnlockCrateResponse";
    case EGCItemMsg::k_EMsgClientToGCUnpackBundle: return "k_EMsgClientToGCUnpackBundle";
    case EGCItemMsg::k_EMsgClientToGCSetItemStyle: return "k_EMsgClientToGCSetItemStyle";
    case EGCItemMsg::k_EMsgClientToGCSetItemStyleResponse: return "k_EMsgClientToGCSetItemStyleResponse";
    case EGCItemMsg::k_EMsgSQLGCToGCGrantBackpackSlots: return "k_EMsgSQLGCToGCGrantBackpackSlots";
    case EGCItemMsg::k_EMsgClientToGCLookupAccountName: return "k_EMsgClientToGCLookupAccountName";
    case EGCItemMsg::k_EMsgClientToGCLookupAccountNameResponse: return "k_EMsgClientToGCLookupAccountNameResponse";
    case EGCItemMsg::k_EMsgClientToGCCreateStaticRecipe: return "k_EMsgClientToGCCreateStaticRecipe";
    case EGCItemMsg::k_EMsgClientToGCCreateStaticRecipeResponse: return "k_EMsgClientToGCCreateStaticRecipeResponse";
    case EGCItemMsg::k_EMsgGCToGCStoreProcessCDKeyTransaction: return "k_EMsgGCToGCStoreProcessCDKeyTransaction";
    case EGCItemMsg::k_EMsgGCToGCStoreProcessCDKeyTransactionResponse: return "k_EMsgGCToGCStoreProcessCDKeyTransactionResponse";
    case EGCItemMsg::k_EMsgGCToGCStoreProcessSettlement: return "k_EMsgGCToGCStoreProcessSettlement";
    case EGCItemMsg::k_EMsgGCToGCStoreProcessSettlementResponse: return "k_EMsgGCToGCStoreProcessSettlementResponse";
    case EGCItemMsg::k_EMsgGCToGCConsoleOutput: return "k_EMsgGCToGCConsoleOutput";
    case EGCItemMsg::k_EMsgGCToClientItemAges: return "k_EMsgGCToClientItemAges";
    case EGCItemMsg::k_EMsgGCToGCInternalTestMsg: return "k_EMsgGCToGCInternalTestMsg";
    case EGCItemMsg::k_EMsgGCToGCClientServerVersionsUpdated: return "k_EMsgGCToGCClientServerVersionsUpdated";
    case EGCItemMsg::k_EMsgGCUseMultipleItemsRequest: return "k_EMsgGCUseMultipleItemsRequest";
    case EGCItemMsg::k_EMsgGCGetAccountSubscriptionItem: return "k_EMsgGCGetAccountSubscriptionItem";
    case EGCItemMsg::k_EMsgGCGetAccountSubscriptionItemResponse: return "k_EMsgGCGetAccountSubscriptionItemResponse";
    case EGCItemMsg::k_EMsgGCToGCBroadcastMessageFromSub: return "k_EMsgGCToGCBroadcastMessageFromSub";
    case EGCItemMsg::k_EMsgGCToClientCurrencyPricePoints: return "k_EMsgGCToClientCurrencyPricePoints";
    case EGCItemMsg::k_EMsgGCToGCAddSubscriptionTime: return "k_EMsgGCToGCAddSubscriptionTime";
    case EGCItemMsg::k_EMsgGCToGCFlushSteamInventoryCache: return "k_EMsgGCToGCFlushSteamInventoryCache";
    case EGCItemMsg::k_EMsgGCRequestCrateEscalationLevel: return "k_EMsgGCRequestCrateEscalationLevel";
    case EGCItemMsg::k_EMsgGCRequestCrateEscalationLevelResponse: return "k_EMsgGCRequestCrateEscalationLevelResponse";
    case EGCItemMsg::k_EMsgGCToGCUpdateSubscriptionItems: return "k_EMsgGCToGCUpdateSubscriptionItems";
    case EGCItemMsg::k_EMsgGCToGCSelfPing: return "k_EMsgGCToGCSelfPing";
    case EGCItemMsg::k_EMsgGCToGCGetInfuxIntervalStats: return "k_EMsgGCToGCGetInfuxIntervalStats";
    case EGCItemMsg::k_EMsgGCToGCGetInfuxIntervalStatsResponse: return "k_EMsgGCToGCGetInfuxIntervalStatsResponse";
    case EGCItemMsg::k_EMsgGCToGCPurchaseSucceeded: return "k_EMsgGCToGCPurchaseSucceeded";
    case EGCItemMsg::k_EMsgClientToGCGetLimitedItemPurchaseQuantity: return "k_EMsgClientToGCGetLimitedItemPurchaseQuantity";
    case EGCItemMsg::k_EMsgClientToGCGetLimitedItemPurchaseQuantityResponse: return "k_EMsgClientToGCGetLimitedItemPurchaseQuantityResponse";
    case EGCItemMsg::k_EMsgGCToGCBetaDeleteItems: return "k_EMsgGCToGCBetaDeleteItems";
    case EGCItemMsg::k_EMsgClientToGCGetInFlightItemCharges: return "k_EMsgClientToGCGetInFlightItemCharges";
    case EGCItemMsg::k_EMsgClientToGCGetInFlightItemChargesResponse: return "k_EMsgClientToGCGetInFlightItemChargesResponse";
    case EGCItemMsg::k_EMsgGCToClientInFlightChargesUpdated: return "k_EMsgGCToClientInFlightChargesUpdated";
    case EGCItemMsg::k_EMsgClientToGCPurchaseChargeCostItems: return "k_EMsgClientToGCPurchaseChargeCostItems";
    case EGCItemMsg::k_EMsgClientToGCPurchaseChargeCostItemsResponse: return "k_EMsgClientToGCPurchaseChargeCostItemsResponse";
    case EGCItemMsg::k_EMsgClientToGCCancelUnfinalizedTransactions: return "k_EMsgClientToGCCancelUnfinalizedTransactions";
    case EGCItemMsg::k_EMsgClientToGCCancelUnfinalizedTransactionsResponse: return "k_EMsgClientToGCCancelUnfinalizedTransactionsResponse";
    case EGCItemMsg::k_EMsgClientToGCRecycleMultipleItems: return "k_EMsgClientToGCRecycleMultipleItems";
    case EGCItemMsg::k_EMsgClientToGCRecycleMultipleItemsResponse: return "k_EMsgClientToGCRecycleMultipleItemsResponse";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EGCMsgInitiateTradeResponse v) noexcept {
    switch (v) {
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_Accepted: return "k_EGCMsgInitiateTradeResponse_Accepted";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_Declined: return "k_EGCMsgInitiateTradeResponse_Declined";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_VAC_Banned_Initiator: return "k_EGCMsgInitiateTradeResponse_VAC_Banned_Initiator";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_VAC_Banned_Target: return "k_EGCMsgInitiateTradeResponse_VAC_Banned_Target";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_Target_Already_Trading: return "k_EGCMsgInitiateTradeResponse_Target_Already_Trading";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_Disabled: return "k_EGCMsgInitiateTradeResponse_Disabled";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_NotLoggedIn: return "k_EGCMsgInitiateTradeResponse_NotLoggedIn";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_Cancel: return "k_EGCMsgInitiateTradeResponse_Cancel";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_TooSoon: return "k_EGCMsgInitiateTradeResponse_TooSoon";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_TooSoonPenalty: return "k_EGCMsgInitiateTradeResponse_TooSoonPenalty";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_Trade_Banned_Initiator: return "k_EGCMsgInitiateTradeResponse_Trade_Banned_Initiator";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_Trade_Banned_Target: return "k_EGCMsgInitiateTradeResponse_Trade_Banned_Target";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_Free_Account_Initiator_DEPRECATED: return "k_EGCMsgInitiateTradeResponse_Free_Account_Initiator_DEPRECATED";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_Shared_Account_Initiator: return "k_EGCMsgInitiateTradeResponse_Shared_Account_Initiator";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_Service_Unavailable: return "k_EGCMsgInitiateTradeResponse_Service_Unavailable";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_Target_Blocked: return "k_EGCMsgInitiateTradeResponse_Target_Blocked";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_NeedVerifiedEmail: return "k_EGCMsgInitiateTradeResponse_NeedVerifiedEmail";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_NeedSteamGuard: return "k_EGCMsgInitiateTradeResponse_NeedSteamGuard";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_SteamGuardDuration: return "k_EGCMsgInitiateTradeResponse_SteamGuardDuration";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_TheyCannotTrade: return "k_EGCMsgInitiateTradeResponse_TheyCannotTrade";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_Recent_Password_Reset: return "k_EGCMsgInitiateTradeResponse_Recent_Password_Reset";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_Using_New_Device: return "k_EGCMsgInitiateTradeResponse_Using_New_Device";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_Sent_Invalid_Cookie: return "k_EGCMsgInitiateTradeResponse_Sent_Invalid_Cookie";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_TooRecentFriend: return "k_EGCMsgInitiateTradeResponse_TooRecentFriend";
    case EGCMsgInitiateTradeResponse::k_EGCMsgInitiateTradeResponse_WalledFundsNotTrusted: return "k_EGCMsgInitiateTradeResponse_WalledFundsNotTrusted";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EGCMsgResponse v) noexcept {
    switch (v) {
    case EGCMsgResponse::k_EGCMsgResponseOK: return "k_EGCMsgResponseOK";
    case EGCMsgResponse::k_EGCMsgResponseDenied: return "k_EGCMsgResponseDenied";
    case EGCMsgResponse::k_EGCMsgResponseServerError: return "k_EGCMsgResponseServerError";
    case EGCMsgResponse::k_EGCMsgResponseTimeout: return "k_EGCMsgResponseTimeout";
    case EGCMsgResponse::k_EGCMsgResponseInvalid: return "k_EGCMsgResponseInvalid";
    case EGCMsgResponse::k_EGCMsgResponseNoMatch: return "k_EGCMsgResponseNoMatch";
    case EGCMsgResponse::k_EGCMsgResponseUnknownError: return "k_EGCMsgResponseUnknownError";
    case EGCMsgResponse::k_EGCMsgResponseNotLoggedOn: return "k_EGCMsgResponseNotLoggedOn";
    case EGCMsgResponse::k_EGCMsgFailedToCreate: return "k_EGCMsgFailedToCreate";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EGCMsgUseItemResponse v) noexcept {
    switch (v) {
    case EGCMsgUseItemResponse::k_EGCMsgUseItemResponse_ItemUsed: return "k_EGCMsgUseItemResponse_ItemUsed";
    case EGCMsgUseItemResponse::k_EGCMsgUseItemResponse_GiftNoOtherPlayers: return "k_EGCMsgUseItemResponse_GiftNoOtherPlayers";
    case EGCMsgUseItemResponse::k_EGCMsgUseItemResponse_ServerError: return "k_EGCMsgUseItemResponse_ServerError";
    case EGCMsgUseItemResponse::k_EGCMsgUseItemResponse_MiniGameAlreadyStarted: return "k_EGCMsgUseItemResponse_MiniGameAlreadyStarted";
    case EGCMsgUseItemResponse::k_EGCMsgUseItemResponse_ItemUsed_ItemsGranted: return "k_EGCMsgUseItemResponse_ItemUsed_ItemsGranted";
    case EGCMsgUseItemResponse::k_EGCMsgUseItemResponse_DropRateBonusAlreadyGranted: return "k_EGCMsgUseItemResponse_DropRateBonusAlreadyGranted";
    case EGCMsgUseItemResponse::k_EGCMsgUseItemResponse_NotInLowPriorityPool: return "k_EGCMsgUseItemResponse_NotInLowPriorityPool";
    case EGCMsgUseItemResponse::k_EGCMsgUseItemResponse_NotHighEnoughLevel: return "k_EGCMsgUseItemResponse_NotHighEnoughLevel";
    case EGCMsgUseItemResponse::k_EGCMsgUseItemResponse_EventNotActive: return "k_EGCMsgUseItemResponse_EventNotActive";
    case EGCMsgUseItemResponse::k_EGCMsgUseItemResponse_ItemUsed_EventPointsGranted: return "k_EGCMsgUseItemResponse_ItemUsed_EventPointsGranted";
    case EGCMsgUseItemResponse::k_EGCMsgUseItemResponse_MissingRequirement: return "k_EGCMsgUseItemResponse_MissingRequirement";
    case EGCMsgUseItemResponse::k_EGCMsgUseItemResponse_EmoticonUnlock_NoNew: return "k_EGCMsgUseItemResponse_EmoticonUnlock_NoNew";
    case EGCMsgUseItemResponse::k_EGCMsgUseItemResponse_EmoticonUnlock_Complete: return "k_EGCMsgUseItemResponse_EmoticonUnlock_Complete";
    case EGCMsgUseItemResponse::k_EGCMsgUseItemResponse_ItemUsed_Compendium: return "k_EGCMsgUseItemResponse_ItemUsed_Compendium";
    case EGCMsgUseItemResponse::k_EGCMsgUseItemResponse_CannotUseWhileUntradable: return "k_EGCMsgUseItemResponse_CannotUseWhileUntradable";
    case EGCMsgUseItemResponse::k_EGCMsgUseItemResponse_CannotBeUsedByAccount: return "k_EGCMsgUseItemResponse_CannotBeUsedByAccount";
    case EGCMsgUseItemResponse::k_EGCMsgUseItemResponse_RecipientCannotRecieve: return "k_EGCMsgUseItemResponse_RecipientCannotRecieve";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EGCPlatform v) noexcept {
    switch (v) {
    case EGCPlatform::k_eGCPlatform_None: return "k_eGCPlatform_None";
    case EGCPlatform::k_eGCPlatform_PC: return "k_eGCPlatform_PC";
    case EGCPlatform::k_eGCPlatform_Mac: return "k_eGCPlatform_Mac";
    case EGCPlatform::k_eGCPlatform_Linux: return "k_eGCPlatform_Linux";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EHapticPulseType v) noexcept {
    switch (v) {
    case EHapticPulseType::VR_HAND_HAPTIC_PULSE_LIGHT: return "VR_HAND_HAPTIC_PULSE_LIGHT";
    case EHapticPulseType::VR_HAND_HAPTIC_PULSE_MEDIUM: return "VR_HAND_HAPTIC_PULSE_MEDIUM";
    case EHapticPulseType::VR_HAND_HAPTIC_PULSE_STRONG: return "VR_HAND_HAPTIC_PULSE_STRONG";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EHeroCodexEntryStatType v) noexcept {
    switch (v) {
    case EHeroCodexEntryStatType::k_eHeroCodexEntryStatType_Killed: return "k_eHeroCodexEntryStatType_Killed";
    case EHeroCodexEntryStatType::k_eHeroCodexEntryStatType_WinsPlayingAsHero: return "k_eHeroCodexEntryStatType_WinsPlayingAsHero";
    case EHeroCodexEntryStatType::k_eHeroCodexEntryStatType_WinsWith: return "k_eHeroCodexEntryStatType_WinsWith";
    case EHeroCodexEntryStatType::k_eHeroCodexEntryStatType_LossesPlayingAsHero: return "k_eHeroCodexEntryStatType_LossesPlayingAsHero";
    case EHeroCodexEntryStatType::k_eHeroCodexEntryStatType_LossesWith: return "k_eHeroCodexEntryStatType_LossesWith";
    case EHeroCodexEntryStatType::k_eHeroCodexEntryStatType_TurboWinsPlayingAsHero: return "k_eHeroCodexEntryStatType_TurboWinsPlayingAsHero";
    case EHeroCodexEntryStatType::k_eHeroCodexEntryStatType_TurboWinsWith: return "k_eHeroCodexEntryStatType_TurboWinsWith";
    case EHeroCodexEntryStatType::k_eHeroCodexEntryStatType_TurboLossesPlayingAsHero: return "k_eHeroCodexEntryStatType_TurboLossesPlayingAsHero";
    case EHeroCodexEntryStatType::k_eHeroCodexEntryStatType_TurboLossesWith: return "k_eHeroCodexEntryStatType_TurboLossesWith";
    case EHeroCodexEntryStatType::k_eHeroCodexEntryStatType_Count: return "k_eHeroCodexEntryStatType_Count";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EHeroRelicRarity v) noexcept {
    switch (v) {
    case EHeroRelicRarity::HERO_RELIC_RARITY_INVALID: return "HERO_RELIC_RARITY_INVALID";
    case EHeroRelicRarity::HERO_RELIC_RARITY_COMMON: return "HERO_RELIC_RARITY_COMMON";
    case EHeroRelicRarity::HERO_RELIC_RARITY_RARE: return "HERO_RELIC_RARITY_RARE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EHeroStatType v) noexcept {
    switch (v) {
    case EHeroStatType::k_EHeroStatType_None: return "k_EHeroStatType_None";
    case EHeroStatType::k_EHeroStatType_AxeTotalDamage: return "k_EHeroStatType_AxeTotalDamage";
    case EHeroStatType::k_EHeroStatType_BattleHungerDamage: return "k_EHeroStatType_BattleHungerDamage";
    case EHeroStatType::k_EHeroStatType_CounterHelixDamage: return "k_EHeroStatType_CounterHelixDamage";
    case EHeroStatType::k_EHeroStatType_CullingBladeDamage: return "k_EHeroStatType_CullingBladeDamage";
    case EHeroStatType::k_EHeroStatType_BerserkersCallCastCount: return "k_EHeroStatType_BerserkersCallCastCount";
    case EHeroStatType::k_EHeroStatType_BerserkersCallHeroesHitAverage: return "k_EHeroStatType_BerserkersCallHeroesHitAverage";
    case EHeroStatType::k_EHeroStatType_BerserkersCallOtherUnitsHit: return "k_EHeroStatType_BerserkersCallOtherUnitsHit";
    case EHeroStatType::k_EHeroStatType_BerserkersCallHeroAttacksTaken: return "k_EHeroStatType_BerserkersCallHeroAttacksTaken";
    case EHeroStatType::k_EHeroStatType_BerserkersCallOtherAttacksTaken: return "k_EHeroStatType_BerserkersCallOtherAttacksTaken";
    case EHeroStatType::k_EHeroStatType_BattleHungerCastCount: return "k_EHeroStatType_BattleHungerCastCount";
    case EHeroStatType::k_EHeroStatType_BattleHungerPotentialDuration: return "k_EHeroStatType_BattleHungerPotentialDuration";
    case EHeroStatType::k_EHeroStatType_BattleHungerAverageDuration: return "k_EHeroStatType_BattleHungerAverageDuration";
    case EHeroStatType::k_EHeroStatType_CounterHelixProcCount: return "k_EHeroStatType_CounterHelixProcCount";
    case EHeroStatType::k_EHeroStatType_CounterHelixHeroProcCount: return "k_EHeroStatType_CounterHelixHeroProcCount";
    case EHeroStatType::k_EHeroStatType_CounterHelixHeroesHitAverage: return "k_EHeroStatType_CounterHelixHeroesHitAverage";
    case EHeroStatType::k_EHeroStatType_CounterHelixOtherUnitsHitCount: return "k_EHeroStatType_CounterHelixOtherUnitsHitCount";
    case EHeroStatType::k_EHeroStatType_CullingBladeCastCount: return "k_EHeroStatType_CullingBladeCastCount";
    case EHeroStatType::k_EHeroStatType_CullingBladeKillCount: return "k_EHeroStatType_CullingBladeKillCount";
    case EHeroStatType::k_EHeroStatType_CullingBladeAverageHealthCulled: return "k_EHeroStatType_CullingBladeAverageHealthCulled";
    case EHeroStatType::k_EHeroStatType_CullingBladeAverageDamageAvailable: return "k_EHeroStatType_CullingBladeAverageDamageAvailable";
    case EHeroStatType::k_EHeroStatType_CullingBladeHeroBuffAverage: return "k_EHeroStatType_CullingBladeHeroBuffAverage";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EHighPriorityMMState v) noexcept {
    switch (v) {
    case EHighPriorityMMState::k_EHighPriorityMM_Unknown: return "k_EHighPriorityMM_Unknown";
    case EHighPriorityMMState::k_EHighPriorityMM_MissingMMData: return "k_EHighPriorityMM_MissingMMData";
    case EHighPriorityMMState::k_EHighPriorityMM_ResourceMissing: return "k_EHighPriorityMM_ResourceMissing";
    case EHighPriorityMMState::k_EHighPriorityMM_ManuallyDisabled: return "k_EHighPriorityMM_ManuallyDisabled";
    case EHighPriorityMMState::k_EHighPriorityMM_Min_Enabled: return "k_EHighPriorityMM_Min_Enabled";
    case EHighPriorityMMState::k_EHighPriorityMM_AllRolesSelected: return "k_EHighPriorityMM_AllRolesSelected";
    case EHighPriorityMMState::k_EHighPriorityMM_UsingResource: return "k_EHighPriorityMM_UsingResource";
    case EHighPriorityMMState::k_EHighPriorityMM_FiveStack: return "k_EHighPriorityMM_FiveStack";
    case EHighPriorityMMState::k_EHighPriorityMM_HighDemand: return "k_EHighPriorityMM_HighDemand";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EHighlightNumberFormat v) noexcept {
    switch (v) {
    case EHighlightNumberFormat::k_eFloat: return "k_eFloat";
    case EHighlightNumberFormat::k_eInteger: return "k_eInteger";
    case EHighlightNumberFormat::k_ePercentage: return "k_ePercentage";
    case EHighlightNumberFormat::k_eTime: return "k_eTime";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EHighlightScoreComparison v) noexcept {
    switch (v) {
    case EHighlightScoreComparison::k_eScoreLessThan: return "k_eScoreLessThan";
    case EHighlightScoreComparison::k_eScoreLessThanOrEqual: return "k_eScoreLessThanOrEqual";
    case EHighlightScoreComparison::k_eScoreEqual: return "k_eScoreEqual";
    case EHighlightScoreComparison::k_eScoreGreaterThanOrEqual: return "k_eScoreGreaterThanOrEqual";
    case EHighlightScoreComparison::k_eScoreGreaterThan: return "k_eScoreGreaterThan";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EInButtonState v) noexcept {
    switch (v) {
    case EInButtonState::IN_BUTTON_UP: return "IN_BUTTON_UP";
    case EInButtonState::IN_BUTTON_DOWN: return "IN_BUTTON_DOWN";
    case EInButtonState::IN_BUTTON_DOWN_UP: return "IN_BUTTON_DOWN_UP";
    case EInButtonState::IN_BUTTON_UP_DOWN: return "IN_BUTTON_UP_DOWN";
    case EInButtonState::IN_BUTTON_UP_DOWN_UP: return "IN_BUTTON_UP_DOWN_UP";
    case EInButtonState::IN_BUTTON_DOWN_UP_DOWN: return "IN_BUTTON_DOWN_UP_DOWN";
    case EInButtonState::IN_BUTTON_DOWN_UP_DOWN_UP: return "IN_BUTTON_DOWN_UP_DOWN_UP";
    case EInButtonState::IN_BUTTON_UP_DOWN_UP_DOWN: return "IN_BUTTON_UP_DOWN_UP_DOWN";
    case EInButtonState::IN_BUTTON_STATE_COUNT: return "IN_BUTTON_STATE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EItemBattlerAuditAction v) noexcept {
    switch (v) {
    case EItemBattlerAuditAction::k_eItemBattlerAuditAction_Invalid: return "k_eItemBattlerAuditAction_Invalid";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EItemBattlerGameState v) noexcept {
    switch (v) {
    case EItemBattlerGameState::k_eGameState_Invalid: return "k_eGameState_Invalid";
    case EItemBattlerGameState::k_eGameState_ChoosingEncounter: return "k_eGameState_ChoosingEncounter";
    case EItemBattlerGameState::k_eGameState_Encounter_Choice: return "k_eGameState_Encounter_Choice";
    case EItemBattlerGameState::k_eGameState_Encounter_Shop: return "k_eGameState_Encounter_Shop";
    case EItemBattlerGameState::k_eGameState_ChoosingMonster: return "k_eGameState_ChoosingMonster";
    case EItemBattlerGameState::k_eGameState_SearchingForOpponent: return "k_eGameState_SearchingForOpponent";
    case EItemBattlerGameState::k_eGameState_ShowingOpponent: return "k_eGameState_ShowingOpponent";
    case EItemBattlerGameState::k_eGameState_PreFight: return "k_eGameState_PreFight";
    case EItemBattlerGameState::k_eGameState_Fight: return "k_eGameState_Fight";
    case EItemBattlerGameState::k_eGameState_PostFight: return "k_eGameState_PostFight";
    case EItemBattlerGameState::k_eGameState_GameOver: return "k_eGameState_GameOver";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EItemSuggestPreference v) noexcept {
    switch (v) {
    case EItemSuggestPreference::k_EItemSuggestPreference_None: return "k_EItemSuggestPreference_None";
    case EItemSuggestPreference::k_EItemSuggestPreference_Liked: return "k_EItemSuggestPreference_Liked";
    case EItemSuggestPreference::k_EItemSuggestPreference_Disliked: return "k_EItemSuggestPreference_Disliked";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ELaneSelection v) noexcept {
    switch (v) {
    case ELaneSelection::k_ELaneSelection_SAFELANE: return "k_ELaneSelection_SAFELANE";
    case ELaneSelection::k_ELaneSelection_OFFLANE: return "k_ELaneSelection_OFFLANE";
    case ELaneSelection::k_ELaneSelection_MIDLANE: return "k_ELaneSelection_MIDLANE";
    case ELaneSelection::k_ELaneSelection_SUPPORT: return "k_ELaneSelection_SUPPORT";
    case ELaneSelection::k_ELaneSelection_HARDSUPPORT: return "k_ELaneSelection_HARDSUPPORT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ELaneSelectionFlags v) noexcept {
    switch (v) {
    case ELaneSelectionFlags::k_ELaneSelectionFlags_SAFELANE: return "k_ELaneSelectionFlags_SAFELANE";
    case ELaneSelectionFlags::k_ELaneSelectionFlags_OFFLANE: return "k_ELaneSelectionFlags_OFFLANE";
    case ELaneSelectionFlags::k_ELaneSelectionFlags_MIDLANE: return "k_ELaneSelectionFlags_MIDLANE";
    case ELaneSelectionFlags::k_ELaneSelectionFlags_SUPPORT: return "k_ELaneSelectionFlags_SUPPORT";
    case ELaneSelectionFlags::k_ELaneSelectionFlags_HARDSUPPORT: return "k_ELaneSelectionFlags_HARDSUPPORT";
    case ELaneSelectionFlags::k_ELaneSelectionFlagGroup_None: return "k_ELaneSelectionFlagGroup_None";
    case ELaneSelectionFlags::k_ELaneSelectionFlagGroup_CORE: return "k_ELaneSelectionFlagGroup_CORE";
    case ELaneSelectionFlags::k_ELaneSelectionFlagGroup_SUPPORT: return "k_ELaneSelectionFlagGroup_SUPPORT";
    case ELaneSelectionFlags::k_ELaneSelectionFlagGroup_ALL: return "k_ELaneSelectionFlagGroup_ALL";
    case ELaneSelectionFlags::k_ELaneSelectionFlagGroup_HIGHDEMAND: return "k_ELaneSelectionFlagGroup_HIGHDEMAND";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ELaneType v) noexcept {
    switch (v) {
    case ELaneType::LANE_TYPE_UNKNOWN: return "LANE_TYPE_UNKNOWN";
    case ELaneType::LANE_TYPE_SAFE: return "LANE_TYPE_SAFE";
    case ELaneType::LANE_TYPE_OFF: return "LANE_TYPE_OFF";
    case ELaneType::LANE_TYPE_MID: return "LANE_TYPE_MID";
    case ELaneType::LANE_TYPE_JUNGLE: return "LANE_TYPE_JUNGLE";
    case ELaneType::LANE_TYPE_ROAM: return "LANE_TYPE_ROAM";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ELanguage v) noexcept {
    switch (v) {
    case ELanguage::k_Lang_None: return "k_Lang_None";
    case ELanguage::k_Lang_First: return "k_Lang_First";
    case ELanguage::k_Lang_German: return "k_Lang_German";
    case ELanguage::k_Lang_French: return "k_Lang_French";
    case ELanguage::k_Lang_Italian: return "k_Lang_Italian";
    case ELanguage::k_Lang_Korean: return "k_Lang_Korean";
    case ELanguage::k_Lang_Spanish: return "k_Lang_Spanish";
    case ELanguage::k_Lang_Simplified_Chinese: return "k_Lang_Simplified_Chinese";
    case ELanguage::k_Lang_Traditional_Chinese: return "k_Lang_Traditional_Chinese";
    case ELanguage::k_Lang_Russian: return "k_Lang_Russian";
    case ELanguage::k_Lang_Thai: return "k_Lang_Thai";
    case ELanguage::k_Lang_Japanese: return "k_Lang_Japanese";
    case ELanguage::k_Lang_Portuguese: return "k_Lang_Portuguese";
    case ELanguage::k_Lang_Polish: return "k_Lang_Polish";
    case ELanguage::k_Lang_Danish: return "k_Lang_Danish";
    case ELanguage::k_Lang_Dutch: return "k_Lang_Dutch";
    case ELanguage::k_Lang_Finnish: return "k_Lang_Finnish";
    case ELanguage::k_Lang_Norwegian: return "k_Lang_Norwegian";
    case ELanguage::k_Lang_Swedish: return "k_Lang_Swedish";
    case ELanguage::k_Lang_Hungarian: return "k_Lang_Hungarian";
    case ELanguage::k_Lang_Czech: return "k_Lang_Czech";
    case ELanguage::k_Lang_Romanian: return "k_Lang_Romanian";
    case ELanguage::k_Lang_Turkish: return "k_Lang_Turkish";
    case ELanguage::k_Lang_Brazilian: return "k_Lang_Brazilian";
    case ELanguage::k_Lang_Bulgarian: return "k_Lang_Bulgarian";
    case ELanguage::k_Lang_Greek: return "k_Lang_Greek";
    case ELanguage::k_Lang_Ukrainian: return "k_Lang_Ukrainian";
    case ELanguage::k_Lang_Latam_Spanish: return "k_Lang_Latam_Spanish";
    case ELanguage::k_Lang_Vietnamese: return "k_Lang_Vietnamese";
    case ELanguage::k_Lang_Indonesian: return "k_Lang_Indonesian";
    case ELanguage::k_Lang_MAX: return "k_Lang_MAX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ELeagueAuditAction v) noexcept {
    switch (v) {
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_INVALID: return "LEAGUE_AUDIT_ACTION_INVALID";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_CREATE: return "LEAGUE_AUDIT_ACTION_LEAGUE_CREATE";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_EDIT: return "LEAGUE_AUDIT_ACTION_LEAGUE_EDIT";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_DELETE: return "LEAGUE_AUDIT_ACTION_LEAGUE_DELETE";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_ADMIN_ADD: return "LEAGUE_AUDIT_ACTION_LEAGUE_ADMIN_ADD";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_ADMIN_REVOKE: return "LEAGUE_AUDIT_ACTION_LEAGUE_ADMIN_REVOKE";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_ADMIN_PROMOTE: return "LEAGUE_AUDIT_ACTION_LEAGUE_ADMIN_PROMOTE";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_STREAM_ADD: return "LEAGUE_AUDIT_ACTION_LEAGUE_STREAM_ADD";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_STREAM_REMOVE: return "LEAGUE_AUDIT_ACTION_LEAGUE_STREAM_REMOVE";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_IMAGE_UPDATED: return "LEAGUE_AUDIT_ACTION_LEAGUE_IMAGE_UPDATED";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_MESSAGE_ADDED: return "LEAGUE_AUDIT_ACTION_LEAGUE_MESSAGE_ADDED";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_SUBMITTED: return "LEAGUE_AUDIT_ACTION_LEAGUE_SUBMITTED";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_SET_PRIZE_POOL: return "LEAGUE_AUDIT_ACTION_LEAGUE_SET_PRIZE_POOL";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_ADD_PRIZE_POOL_ITEM: return "LEAGUE_AUDIT_ACTION_LEAGUE_ADD_PRIZE_POOL_ITEM";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_REMOVE_PRIZE_POOL_ITEM: return "LEAGUE_AUDIT_ACTION_LEAGUE_REMOVE_PRIZE_POOL_ITEM";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_MATCH_START: return "LEAGUE_AUDIT_ACTION_LEAGUE_MATCH_START";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_MATCH_END: return "LEAGUE_AUDIT_ACTION_LEAGUE_MATCH_END";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_ADD_INVITED_TEAM: return "LEAGUE_AUDIT_ACTION_LEAGUE_ADD_INVITED_TEAM";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_REMOVE_INVITED_TEAM: return "LEAGUE_AUDIT_ACTION_LEAGUE_REMOVE_INVITED_TEAM";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_STATUS_CHANGED: return "LEAGUE_AUDIT_ACTION_LEAGUE_STATUS_CHANGED";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_STREAM_EDIT: return "LEAGUE_AUDIT_ACTION_LEAGUE_STREAM_EDIT";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_LEAGUE_TEAM_SWAP: return "LEAGUE_AUDIT_ACTION_LEAGUE_TEAM_SWAP";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODEGROUP_CREATE: return "LEAGUE_AUDIT_ACTION_NODEGROUP_CREATE";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODEGROUP_DESTROY: return "LEAGUE_AUDIT_ACTION_NODEGROUP_DESTROY";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODEGROUP_ADD_TEAM: return "LEAGUE_AUDIT_ACTION_NODEGROUP_ADD_TEAM";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODEGROUP_REMOVE_TEAM: return "LEAGUE_AUDIT_ACTION_NODEGROUP_REMOVE_TEAM";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODEGROUP_SET_ADVANCING: return "LEAGUE_AUDIT_ACTION_NODEGROUP_SET_ADVANCING";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODEGROUP_EDIT: return "LEAGUE_AUDIT_ACTION_NODEGROUP_EDIT";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODEGROUP_POPULATE: return "LEAGUE_AUDIT_ACTION_NODEGROUP_POPULATE";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODEGROUP_COMPLETED: return "LEAGUE_AUDIT_ACTION_NODEGROUP_COMPLETED";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODEGROUP_SET_SECONDARY_ADVANCING: return "LEAGUE_AUDIT_ACTION_NODEGROUP_SET_SECONDARY_ADVANCING";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODEGROUP_SET_TERTIARY_ADVANCING: return "LEAGUE_AUDIT_ACTION_NODEGROUP_SET_TERTIARY_ADVANCING";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODE_CREATE: return "LEAGUE_AUDIT_ACTION_NODE_CREATE";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODE_DESTROY: return "LEAGUE_AUDIT_ACTION_NODE_DESTROY";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODE_AUTOCREATE: return "LEAGUE_AUDIT_ACTION_NODE_AUTOCREATE";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODE_SET_TEAM: return "LEAGUE_AUDIT_ACTION_NODE_SET_TEAM";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODE_SET_SERIES_ID: return "LEAGUE_AUDIT_ACTION_NODE_SET_SERIES_ID";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODE_SET_ADVANCING: return "LEAGUE_AUDIT_ACTION_NODE_SET_ADVANCING";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODE_SET_TIME: return "LEAGUE_AUDIT_ACTION_NODE_SET_TIME";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODE_MATCH_COMPLETED: return "LEAGUE_AUDIT_ACTION_NODE_MATCH_COMPLETED";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODE_COMPLETED: return "LEAGUE_AUDIT_ACTION_NODE_COMPLETED";
    case ELeagueAuditAction::LEAGUE_AUDIT_ACTION_NODE_EDIT: return "LEAGUE_AUDIT_ACTION_NODE_EDIT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ELeagueBroadcastProvider v) noexcept {
    switch (v) {
    case ELeagueBroadcastProvider::LEAGUE_BROADCAST_UNKNOWN: return "LEAGUE_BROADCAST_UNKNOWN";
    case ELeagueBroadcastProvider::LEAGUE_BROADCAST_STEAM: return "LEAGUE_BROADCAST_STEAM";
    case ELeagueBroadcastProvider::LEAGUE_BROADCAST_TWITCH: return "LEAGUE_BROADCAST_TWITCH";
    case ELeagueBroadcastProvider::LEAGUE_BROADCAST_YOUTUBE: return "LEAGUE_BROADCAST_YOUTUBE";
    case ELeagueBroadcastProvider::LEAGUE_BROADCAST_OTHER: return "LEAGUE_BROADCAST_OTHER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ELeagueDivision v) noexcept {
    switch (v) {
    case ELeagueDivision::LEAGUE_DIVISION_UNSET: return "LEAGUE_DIVISION_UNSET";
    case ELeagueDivision::LEAGUE_DIVISION_I: return "LEAGUE_DIVISION_I";
    case ELeagueDivision::LEAGUE_DIVISION_II: return "LEAGUE_DIVISION_II";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ELeagueNodeGroupType v) noexcept {
    switch (v) {
    case ELeagueNodeGroupType::INVALID_GROUP_TYPE: return "INVALID_GROUP_TYPE";
    case ELeagueNodeGroupType::ORGANIZATIONAL: return "ORGANIZATIONAL";
    case ELeagueNodeGroupType::ROUND_ROBIN: return "ROUND_ROBIN";
    case ELeagueNodeGroupType::SWISS: return "SWISS";
    case ELeagueNodeGroupType::BRACKET_SINGLE: return "BRACKET_SINGLE";
    case ELeagueNodeGroupType::BRACKET_DOUBLE_SEED_LOSER: return "BRACKET_DOUBLE_SEED_LOSER";
    case ELeagueNodeGroupType::BRACKET_DOUBLE_ALL_WINNER: return "BRACKET_DOUBLE_ALL_WINNER";
    case ELeagueNodeGroupType::SHOWMATCH: return "SHOWMATCH";
    case ELeagueNodeGroupType::GSL: return "GSL";
    case ELeagueNodeGroupType::PLACEMENT: return "PLACEMENT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ELeagueNodeType v) noexcept {
    switch (v) {
    case ELeagueNodeType::INVALID_NODE_TYPE: return "INVALID_NODE_TYPE";
    case ELeagueNodeType::BEST_OF_ONE: return "BEST_OF_ONE";
    case ELeagueNodeType::BEST_OF_THREE: return "BEST_OF_THREE";
    case ELeagueNodeType::BEST_OF_FIVE: return "BEST_OF_FIVE";
    case ELeagueNodeType::BEST_OF_TWO: return "BEST_OF_TWO";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ELeaguePhase v) noexcept {
    switch (v) {
    case ELeaguePhase::LEAGUE_PHASE_UNSET: return "LEAGUE_PHASE_UNSET";
    case ELeaguePhase::LEAGUE_PHASE_REGIONAL_QUALIFIER: return "LEAGUE_PHASE_REGIONAL_QUALIFIER";
    case ELeaguePhase::LEAGUE_PHASE_GROUP_STAGE: return "LEAGUE_PHASE_GROUP_STAGE";
    case ELeaguePhase::LEAGUE_PHASE_MAIN_EVENT: return "LEAGUE_PHASE_MAIN_EVENT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ELeagueRegion v) noexcept {
    switch (v) {
    case ELeagueRegion::LEAGUE_REGION_UNSET: return "LEAGUE_REGION_UNSET";
    case ELeagueRegion::LEAGUE_REGION_NA: return "LEAGUE_REGION_NA";
    case ELeagueRegion::LEAGUE_REGION_SA: return "LEAGUE_REGION_SA";
    case ELeagueRegion::LEAGUE_REGION_WEU: return "LEAGUE_REGION_WEU";
    case ELeagueRegion::LEAGUE_REGION_EEU: return "LEAGUE_REGION_EEU";
    case ELeagueRegion::LEAGUE_REGION_CHINA: return "LEAGUE_REGION_CHINA";
    case ELeagueRegion::LEAGUE_REGION_SEA: return "LEAGUE_REGION_SEA";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ELeagueStatus v) noexcept {
    switch (v) {
    case ELeagueStatus::LEAGUE_STATUS_UNSET: return "LEAGUE_STATUS_UNSET";
    case ELeagueStatus::LEAGUE_STATUS_UNSUBMITTED: return "LEAGUE_STATUS_UNSUBMITTED";
    case ELeagueStatus::LEAGUE_STATUS_SUBMITTED: return "LEAGUE_STATUS_SUBMITTED";
    case ELeagueStatus::LEAGUE_STATUS_ACCEPTED: return "LEAGUE_STATUS_ACCEPTED";
    case ELeagueStatus::LEAGUE_STATUS_REJECTED: return "LEAGUE_STATUS_REJECTED";
    case ELeagueStatus::LEAGUE_STATUS_CONCLUDED: return "LEAGUE_STATUS_CONCLUDED";
    case ELeagueStatus::LEAGUE_STATUS_DELETED: return "LEAGUE_STATUS_DELETED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ELeagueTier v) noexcept {
    switch (v) {
    case ELeagueTier::LEAGUE_TIER_UNSET: return "LEAGUE_TIER_UNSET";
    case ELeagueTier::LEAGUE_TIER_AMATEUR: return "LEAGUE_TIER_AMATEUR";
    case ELeagueTier::LEAGUE_TIER_PROFESSIONAL: return "LEAGUE_TIER_PROFESSIONAL";
    case ELeagueTier::LEAGUE_TIER_MINOR: return "LEAGUE_TIER_MINOR";
    case ELeagueTier::LEAGUE_TIER_MAJOR: return "LEAGUE_TIER_MAJOR";
    case ELeagueTier::LEAGUE_TIER_INTERNATIONAL: return "LEAGUE_TIER_INTERNATIONAL";
    case ELeagueTier::LEAGUE_TIER_DPC_QUALIFIER: return "LEAGUE_TIER_DPC_QUALIFIER";
    case ELeagueTier::LEAGUE_TIER_DPC_LEAGUE_QUALIFIER: return "LEAGUE_TIER_DPC_LEAGUE_QUALIFIER";
    case ELeagueTier::LEAGUE_TIER_DPC_LEAGUE: return "LEAGUE_TIER_DPC_LEAGUE";
    case ELeagueTier::LEAGUE_TIER_DPC_LEAGUE_FINALS: return "LEAGUE_TIER_DPC_LEAGUE_FINALS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ELeagueTierCategory v) noexcept {
    switch (v) {
    case ELeagueTierCategory::LEAGUE_TIER_CATEGORY_AMATEUR: return "LEAGUE_TIER_CATEGORY_AMATEUR";
    case ELeagueTierCategory::LEAGUE_TIER_CATEGORY_PROFESSIONAL: return "LEAGUE_TIER_CATEGORY_PROFESSIONAL";
    case ELeagueTierCategory::LEAGUE_TIER_CATEGORY_DPC: return "LEAGUE_TIER_CATEGORY_DPC";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ELobbyMemberCoachRequestState v) noexcept {
    switch (v) {
    case ELobbyMemberCoachRequestState::k_eLobbyMemberCoachRequestState_None: return "k_eLobbyMemberCoachRequestState_None";
    case ELobbyMemberCoachRequestState::k_eLobbyMemberCoachRequestState_Accepted: return "k_eLobbyMemberCoachRequestState_Accepted";
    case ELobbyMemberCoachRequestState::k_eLobbyMemberCoachRequestState_Rejected: return "k_eLobbyMemberCoachRequestState_Rejected";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EMatchBehaviorScoreVariance v) noexcept {
    switch (v) {
    case EMatchBehaviorScoreVariance::k_EMatchBehaviorScoreVariance_Invalid: return "k_EMatchBehaviorScoreVariance_Invalid";
    case EMatchBehaviorScoreVariance::k_EMatchBehaviorScoreVariance_Low: return "k_EMatchBehaviorScoreVariance_Low";
    case EMatchBehaviorScoreVariance::k_EMatchBehaviorScoreVariance_Medium: return "k_EMatchBehaviorScoreVariance_Medium";
    case EMatchBehaviorScoreVariance::k_EMatchBehaviorScoreVariance_High: return "k_EMatchBehaviorScoreVariance_High";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EMatchGroupServerStatus v) noexcept {
    switch (v) {
    case EMatchGroupServerStatus::k_EMatchGroupServerStatus_OK: return "k_EMatchGroupServerStatus_OK";
    case EMatchGroupServerStatus::k_EMatchGroupServerStatus_LimitedAvailability: return "k_EMatchGroupServerStatus_LimitedAvailability";
    case EMatchGroupServerStatus::k_EMatchGroupServerStatus_Offline: return "k_EMatchGroupServerStatus_Offline";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EMatchOutcome v) noexcept {
    switch (v) {
    case EMatchOutcome::k_EMatchOutcome_Unknown: return "k_EMatchOutcome_Unknown";
    case EMatchOutcome::k_EMatchOutcome_RadVictory: return "k_EMatchOutcome_RadVictory";
    case EMatchOutcome::k_EMatchOutcome_DireVictory: return "k_EMatchOutcome_DireVictory";
    case EMatchOutcome::k_EMatchOutcome_NeutralVictory: return "k_EMatchOutcome_NeutralVictory";
    case EMatchOutcome::k_EMatchOutcome_NoTeamWinner: return "k_EMatchOutcome_NoTeamWinner";
    case EMatchOutcome::k_EMatchOutcome_Custom1Victory: return "k_EMatchOutcome_Custom1Victory";
    case EMatchOutcome::k_EMatchOutcome_Custom2Victory: return "k_EMatchOutcome_Custom2Victory";
    case EMatchOutcome::k_EMatchOutcome_Custom3Victory: return "k_EMatchOutcome_Custom3Victory";
    case EMatchOutcome::k_EMatchOutcome_Custom4Victory: return "k_EMatchOutcome_Custom4Victory";
    case EMatchOutcome::k_EMatchOutcome_Custom5Victory: return "k_EMatchOutcome_Custom5Victory";
    case EMatchOutcome::k_EMatchOutcome_Custom6Victory: return "k_EMatchOutcome_Custom6Victory";
    case EMatchOutcome::k_EMatchOutcome_Custom7Victory: return "k_EMatchOutcome_Custom7Victory";
    case EMatchOutcome::k_EMatchOutcome_Custom8Victory: return "k_EMatchOutcome_Custom8Victory";
    case EMatchOutcome::k_EMatchOutcome_NotScored_PoorNetworkConditions: return "k_EMatchOutcome_NotScored_PoorNetworkConditions";
    case EMatchOutcome::k_EMatchOutcome_NotScored_Leaver: return "k_EMatchOutcome_NotScored_Leaver";
    case EMatchOutcome::k_EMatchOutcome_NotScored_ServerCrash: return "k_EMatchOutcome_NotScored_ServerCrash";
    case EMatchOutcome::k_EMatchOutcome_NotScored_NeverStarted: return "k_EMatchOutcome_NotScored_NeverStarted";
    case EMatchOutcome::k_EMatchOutcome_NotScored_Canceled: return "k_EMatchOutcome_NotScored_Canceled";
    case EMatchOutcome::k_EMatchOutcome_NotScored_Suspicious: return "k_EMatchOutcome_NotScored_Suspicious";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EMatchTrackedStatImpl v) noexcept {
    switch (v) {
    case EMatchTrackedStatImpl::k_eMatchTrackedStatImpl_Invalid: return "k_eMatchTrackedStatImpl_Invalid";
    case EMatchTrackedStatImpl::k_eMatchTrackedStatImpl_Direct: return "k_eMatchTrackedStatImpl_Direct";
    case EMatchTrackedStatImpl::k_eMatchTrackedStatImpl_Expression: return "k_eMatchTrackedStatImpl_Expression";
    case EMatchTrackedStatImpl::k_eMatchTrackedStatImpl_PlayerAggregate: return "k_eMatchTrackedStatImpl_PlayerAggregate";
    case EMatchTrackedStatImpl::k_eMatchTrackedStatImpl_TeamAggregate: return "k_eMatchTrackedStatImpl_TeamAggregate";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EMonsterHunterAuditAction v) noexcept {
    switch (v) {
    case EMonsterHunterAuditAction::k_eMonsterHunterAuditAction_Invalid: return "k_eMonsterHunterAuditAction_Invalid";
    case EMonsterHunterAuditAction::k_eMonsterHunterAuditAction_DevModifyMaterials: return "k_eMonsterHunterAuditAction_DevModifyMaterials";
    case EMonsterHunterAuditAction::k_eMonsterHunterAuditAction_DevGrantMaterials: return "k_eMonsterHunterAuditAction_DevGrantMaterials";
    case EMonsterHunterAuditAction::k_eMonsterHunterAuditAction_DevResetAll: return "k_eMonsterHunterAuditAction_DevResetAll";
    case EMonsterHunterAuditAction::k_eMonsterHunterAuditAction_ClaimReward: return "k_eMonsterHunterAuditAction_ClaimReward";
    case EMonsterHunterAuditAction::k_eMonsterHunterAuditAction_MatchRewardsWin: return "k_eMonsterHunterAuditAction_MatchRewardsWin";
    case EMonsterHunterAuditAction::k_eMonsterHunterAuditAction_MatchRewardsLose: return "k_eMonsterHunterAuditAction_MatchRewardsLose";
    case EMonsterHunterAuditAction::k_eMonsterHunterAuditAction_MaterialTraderLost: return "k_eMonsterHunterAuditAction_MaterialTraderLost";
    case EMonsterHunterAuditAction::k_eMonsterHunterAuditAction_MaterialTraderGained: return "k_eMonsterHunterAuditAction_MaterialTraderGained";
    case EMonsterHunterAuditAction::k_eMonsterHunterAuditAction_RewardMaterialCost: return "k_eMonsterHunterAuditAction_RewardMaterialCost";
    case EMonsterHunterAuditAction::k_eMonsterHunterAuditAction_SupportGrantMaterials: return "k_eMonsterHunterAuditAction_SupportGrantMaterials";
    case EMonsterHunterAuditAction::k_eMonsterHunterAuditAction_MaterialGiftSent: return "k_eMonsterHunterAuditAction_MaterialGiftSent";
    case EMonsterHunterAuditAction::k_eMonsterHunterAuditAction_DevClaimInvestigationRewards: return "k_eMonsterHunterAuditAction_DevClaimInvestigationRewards";
    case EMonsterHunterAuditAction::k_eMonsterHunterAuditAction_HeroCodexUpdate: return "k_eMonsterHunterAuditAction_HeroCodexUpdate";
    case EMonsterHunterAuditAction::k_eMonsterHunterAuditAction_EventActionReward: return "k_eMonsterHunterAuditAction_EventActionReward";
    case EMonsterHunterAuditAction::k_eMonsterHunterAuditAction_AutoCraft: return "k_eMonsterHunterAuditAction_AutoCraft";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EMonsterHunterCodexAuthor v) noexcept {
    switch (v) {
    case EMonsterHunterCodexAuthor::k_eInvalid: return "k_eInvalid";
    case EMonsterHunterCodexAuthor::k_eGoodkind: return "k_eGoodkind";
    case EMonsterHunterCodexAuthor::k_eMossgrave: return "k_eMossgrave";
    case EMonsterHunterCodexAuthor::k_eQuibbins: return "k_eQuibbins";
    case EMonsterHunterCodexAuthor::k_eQuibbinsDrunk: return "k_eQuibbinsDrunk";
    case EMonsterHunterCodexAuthor::k_eKerrick: return "k_eKerrick";
    case EMonsterHunterCodexAuthor::k_eNoAuthor: return "k_eNoAuthor";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EMonsterHunterCodexEntryReward v) noexcept {
    switch (v) {
    case EMonsterHunterCodexEntryReward::k_eCodex_Reward_StandardSticker: return "k_eCodex_Reward_StandardSticker";
    case EMonsterHunterCodexEntryReward::k_eCodex_Reward_HeroMaterials: return "k_eCodex_Reward_HeroMaterials";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EMonsterHunterMaterialRarity v) noexcept {
    switch (v) {
    case EMonsterHunterMaterialRarity::k_eMonsterHunterMaterialRarity_Invalid: return "k_eMonsterHunterMaterialRarity_Invalid";
    case EMonsterHunterMaterialRarity::k_eMonsterHunterMaterialRarity_Common: return "k_eMonsterHunterMaterialRarity_Common";
    case EMonsterHunterMaterialRarity::k_eMonsterHunterMaterialRarity_Uncommon: return "k_eMonsterHunterMaterialRarity_Uncommon";
    case EMonsterHunterMaterialRarity::k_eMonsterHunterMaterialRarity_Rare: return "k_eMonsterHunterMaterialRarity_Rare";
    case EMonsterHunterMaterialRarity::k_eMonsterHunterMaterialRarity_SuperRare: return "k_eMonsterHunterMaterialRarity_SuperRare";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EMonsterHunterMaterialTradeConversion v) noexcept {
    switch (v) {
    case EMonsterHunterMaterialTradeConversion::k_eMonsterHunterMaterialTradeConversion_Invalid: return "k_eMonsterHunterMaterialTradeConversion_Invalid";
    case EMonsterHunterMaterialTradeConversion::k_eMonsterHunterMaterialTradeConversion_SameRarity: return "k_eMonsterHunterMaterialTradeConversion_SameRarity";
    case EMonsterHunterMaterialTradeConversion::k_eMonsterHunterMaterialTradeConversion_HigherRarity: return "k_eMonsterHunterMaterialTradeConversion_HigherRarity";
    case EMonsterHunterMaterialTradeConversion::k_eMonsterHunterMaterialTradeConversion_StickerScrap: return "k_eMonsterHunterMaterialTradeConversion_StickerScrap";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EMonsterHunterMaterialsSource_t v) noexcept {
    switch (v) {
    case EMonsterHunterMaterialsSource_t::Invalid: return "Invalid";
    case EMonsterHunterMaterialsSource_t::PremiumPass: return "PremiumPass";
    case EMonsterHunterMaterialsSource_t::Tutorial: return "Tutorial";
    case EMonsterHunterMaterialsSource_t::HunterRankReward: return "HunterRankReward";
    case EMonsterHunterMaterialsSource_t::HeroAtlasReward: return "HeroAtlasReward";
    case EMonsterHunterMaterialsSource_t::MaterialTrader: return "MaterialTrader";
    case EMonsterHunterMaterialsSource_t::HolidayReward: return "HolidayReward";
    case EMonsterHunterMaterialsSource_t::EarlyPremiumPassHolder: return "EarlyPremiumPassHolder";
    case EMonsterHunterMaterialsSource_t::UniversalMaterials: return "UniversalMaterials";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EMonsterHunterSmallRewardCategory v) noexcept {
    switch (v) {
    case EMonsterHunterSmallRewardCategory::k_eMonsterHunterSmallReward_Invalid: return "k_eMonsterHunterSmallReward_Invalid";
    case EMonsterHunterSmallRewardCategory::k_eMonsterHunterSmallReward_Sprays: return "k_eMonsterHunterSmallReward_Sprays";
    case EMonsterHunterSmallRewardCategory::k_eMonsterHunterSmallReward_Emoticons: return "k_eMonsterHunterSmallReward_Emoticons";
    case EMonsterHunterSmallRewardCategory::k_eMonsterHunterSmallReward_ChatWheelLines: return "k_eMonsterHunterSmallReward_ChatWheelLines";
    case EMonsterHunterSmallRewardCategory::k_eMonsterHunterSmallReward_StickerScrapSmall: return "k_eMonsterHunterSmallReward_StickerScrapSmall";
    case EMonsterHunterSmallRewardCategory::k_eMonsterHunterSmallReward_StickerScrapLarge: return "k_eMonsterHunterSmallReward_StickerScrapLarge";
    case EMonsterHunterSmallRewardCategory::k_eMonsterHunterSmallReward_UnlockMaterialTrader: return "k_eMonsterHunterSmallReward_UnlockMaterialTrader";
    case EMonsterHunterSmallRewardCategory::k_eMonsterHunterSmallReward_UnlockMaterialTraderStickerRecipe: return "k_eMonsterHunterSmallReward_UnlockMaterialTraderStickerRecipe";
    case EMonsterHunterSmallRewardCategory::k_eMonsterHunterSmallReward_Materials: return "k_eMonsterHunterSmallReward_Materials";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ENetworkDisconnectionReason v) noexcept {
    switch (v) {
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_INVALID: return "NETWORK_DISCONNECT_INVALID";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_SHUTDOWN: return "NETWORK_DISCONNECT_SHUTDOWN";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_DISCONNECT_BY_USER: return "NETWORK_DISCONNECT_DISCONNECT_BY_USER";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_DISCONNECT_BY_SERVER: return "NETWORK_DISCONNECT_DISCONNECT_BY_SERVER";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_LOST: return "NETWORK_DISCONNECT_LOST";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_OVERFLOW: return "NETWORK_DISCONNECT_OVERFLOW";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_STEAM_BANNED: return "NETWORK_DISCONNECT_STEAM_BANNED";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_STEAM_INUSE: return "NETWORK_DISCONNECT_STEAM_INUSE";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_STEAM_TICKET: return "NETWORK_DISCONNECT_STEAM_TICKET";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_STEAM_LOGON: return "NETWORK_DISCONNECT_STEAM_LOGON";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_STEAM_AUTHCANCELLED: return "NETWORK_DISCONNECT_STEAM_AUTHCANCELLED";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_STEAM_AUTHALREADYUSED: return "NETWORK_DISCONNECT_STEAM_AUTHALREADYUSED";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_STEAM_AUTHINVALID: return "NETWORK_DISCONNECT_STEAM_AUTHINVALID";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_STEAM_VACBANSTATE: return "NETWORK_DISCONNECT_STEAM_VACBANSTATE";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_STEAM_LOGGED_IN_ELSEWHERE: return "NETWORK_DISCONNECT_STEAM_LOGGED_IN_ELSEWHERE";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_STEAM_VAC_CHECK_TIMEDOUT: return "NETWORK_DISCONNECT_STEAM_VAC_CHECK_TIMEDOUT";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_STEAM_DROPPED: return "NETWORK_DISCONNECT_STEAM_DROPPED";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_STEAM_OWNERSHIP: return "NETWORK_DISCONNECT_STEAM_OWNERSHIP";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_SERVERINFO_OVERFLOW: return "NETWORK_DISCONNECT_SERVERINFO_OVERFLOW";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_TICKMSG_OVERFLOW: return "NETWORK_DISCONNECT_TICKMSG_OVERFLOW";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_STRINGTABLEMSG_OVERFLOW: return "NETWORK_DISCONNECT_STRINGTABLEMSG_OVERFLOW";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_DELTAENTMSG_OVERFLOW: return "NETWORK_DISCONNECT_DELTAENTMSG_OVERFLOW";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_TEMPENTMSG_OVERFLOW: return "NETWORK_DISCONNECT_TEMPENTMSG_OVERFLOW";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_SOUNDSMSG_OVERFLOW: return "NETWORK_DISCONNECT_SOUNDSMSG_OVERFLOW";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_SNAPSHOTOVERFLOW: return "NETWORK_DISCONNECT_SNAPSHOTOVERFLOW";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_SNAPSHOTERROR: return "NETWORK_DISCONNECT_SNAPSHOTERROR";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_RELIABLEOVERFLOW: return "NETWORK_DISCONNECT_RELIABLEOVERFLOW";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_BADDELTATICK: return "NETWORK_DISCONNECT_BADDELTATICK";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_NOMORESPLITS: return "NETWORK_DISCONNECT_NOMORESPLITS";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_TIMEDOUT: return "NETWORK_DISCONNECT_TIMEDOUT";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_DISCONNECTED: return "NETWORK_DISCONNECT_DISCONNECTED";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_LEAVINGSPLIT: return "NETWORK_DISCONNECT_LEAVINGSPLIT";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_DIFFERENTCLASSTABLES: return "NETWORK_DISCONNECT_DIFFERENTCLASSTABLES";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_BADRELAYPASSWORD: return "NETWORK_DISCONNECT_BADRELAYPASSWORD";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_BADSPECTATORPASSWORD: return "NETWORK_DISCONNECT_BADSPECTATORPASSWORD";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_HLTVRESTRICTED: return "NETWORK_DISCONNECT_HLTVRESTRICTED";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_NOSPECTATORS: return "NETWORK_DISCONNECT_NOSPECTATORS";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_HLTVUNAVAILABLE: return "NETWORK_DISCONNECT_HLTVUNAVAILABLE";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_HLTVSTOP: return "NETWORK_DISCONNECT_HLTVSTOP";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_KICKED: return "NETWORK_DISCONNECT_KICKED";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_BANADDED: return "NETWORK_DISCONNECT_BANADDED";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_KICKBANADDED: return "NETWORK_DISCONNECT_KICKBANADDED";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_HLTVDIRECT: return "NETWORK_DISCONNECT_HLTVDIRECT";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_PURESERVER_CLIENTEXTRA: return "NETWORK_DISCONNECT_PURESERVER_CLIENTEXTRA";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_PURESERVER_MISMATCH: return "NETWORK_DISCONNECT_PURESERVER_MISMATCH";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_USERCMD: return "NETWORK_DISCONNECT_USERCMD";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECTED_BY_GAME: return "NETWORK_DISCONNECT_REJECTED_BY_GAME";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_MESSAGE_PARSE_ERROR: return "NETWORK_DISCONNECT_MESSAGE_PARSE_ERROR";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_INVALID_MESSAGE_ERROR: return "NETWORK_DISCONNECT_INVALID_MESSAGE_ERROR";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_BAD_SERVER_PASSWORD: return "NETWORK_DISCONNECT_BAD_SERVER_PASSWORD";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_DIRECT_CONNECT_RESERVATION: return "NETWORK_DISCONNECT_DIRECT_CONNECT_RESERVATION";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_CONNECTION_FAILURE: return "NETWORK_DISCONNECT_CONNECTION_FAILURE";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_NO_PEER_GROUP_HANDLERS: return "NETWORK_DISCONNECT_NO_PEER_GROUP_HANDLERS";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_RECONNECTION: return "NETWORK_DISCONNECT_RECONNECTION";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_LOOPSHUTDOWN: return "NETWORK_DISCONNECT_LOOPSHUTDOWN";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_LOOPDEACTIVATE: return "NETWORK_DISCONNECT_LOOPDEACTIVATE";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_HOST_ENDGAME: return "NETWORK_DISCONNECT_HOST_ENDGAME";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_LOOP_LEVELLOAD_ACTIVATE: return "NETWORK_DISCONNECT_LOOP_LEVELLOAD_ACTIVATE";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_CREATE_SERVER_FAILED: return "NETWORK_DISCONNECT_CREATE_SERVER_FAILED";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_EXITING: return "NETWORK_DISCONNECT_EXITING";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REQUEST_HOSTSTATE_IDLE: return "NETWORK_DISCONNECT_REQUEST_HOSTSTATE_IDLE";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REQUEST_HOSTSTATE_HLTVRELAY: return "NETWORK_DISCONNECT_REQUEST_HOSTSTATE_HLTVRELAY";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_CLIENT_CONSISTENCY_FAIL: return "NETWORK_DISCONNECT_CLIENT_CONSISTENCY_FAIL";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_CLIENT_UNABLE_TO_CRC_MAP: return "NETWORK_DISCONNECT_CLIENT_UNABLE_TO_CRC_MAP";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_CLIENT_NO_MAP: return "NETWORK_DISCONNECT_CLIENT_NO_MAP";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_CLIENT_DIFFERENT_MAP: return "NETWORK_DISCONNECT_CLIENT_DIFFERENT_MAP";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_SERVER_REQUIRES_STEAM: return "NETWORK_DISCONNECT_SERVER_REQUIRES_STEAM";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_STEAM_DENY_MISC: return "NETWORK_DISCONNECT_STEAM_DENY_MISC";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_STEAM_DENY_BAD_ANTI_CHEAT: return "NETWORK_DISCONNECT_STEAM_DENY_BAD_ANTI_CHEAT";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_SERVER_SHUTDOWN: return "NETWORK_DISCONNECT_SERVER_SHUTDOWN";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REPLAY_INCOMPATIBLE: return "NETWORK_DISCONNECT_REPLAY_INCOMPATIBLE";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_CONNECT_REQUEST_TIMEDOUT: return "NETWORK_DISCONNECT_CONNECT_REQUEST_TIMEDOUT";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_SERVER_INCOMPATIBLE: return "NETWORK_DISCONNECT_SERVER_INCOMPATIBLE";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_LOCALPROBLEM_MANYRELAYS: return "NETWORK_DISCONNECT_LOCALPROBLEM_MANYRELAYS";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_LOCALPROBLEM_HOSTEDSERVERPRIMARYRELAY: return "NETWORK_DISCONNECT_LOCALPROBLEM_HOSTEDSERVERPRIMARYRELAY";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_LOCALPROBLEM_NETWORKCONFIG: return "NETWORK_DISCONNECT_LOCALPROBLEM_NETWORKCONFIG";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_LOCALPROBLEM_OTHER: return "NETWORK_DISCONNECT_LOCALPROBLEM_OTHER";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REMOTE_TIMEOUT: return "NETWORK_DISCONNECT_REMOTE_TIMEOUT";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REMOTE_TIMEOUT_CONNECTING: return "NETWORK_DISCONNECT_REMOTE_TIMEOUT_CONNECTING";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REMOTE_OTHER: return "NETWORK_DISCONNECT_REMOTE_OTHER";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REMOTE_BADCRYPT: return "NETWORK_DISCONNECT_REMOTE_BADCRYPT";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REMOTE_CERTNOTTRUSTED: return "NETWORK_DISCONNECT_REMOTE_CERTNOTTRUSTED";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_UNUSUAL: return "NETWORK_DISCONNECT_UNUSUAL";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_INTERNAL_ERROR: return "NETWORK_DISCONNECT_INTERNAL_ERROR";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_STEAM_GROUPMEMBERSHIP: return "NETWORK_DISCONNECT_STEAM_GROUPMEMBERSHIP";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_BADCHALLENGE: return "NETWORK_DISCONNECT_REJECT_BADCHALLENGE";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_NOLOBBY: return "NETWORK_DISCONNECT_REJECT_NOLOBBY";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_BACKGROUND_MAP: return "NETWORK_DISCONNECT_REJECT_BACKGROUND_MAP";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_SINGLE_PLAYER: return "NETWORK_DISCONNECT_REJECT_SINGLE_PLAYER";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_HIDDEN_GAME: return "NETWORK_DISCONNECT_REJECT_HIDDEN_GAME";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_LANRESTRICT: return "NETWORK_DISCONNECT_REJECT_LANRESTRICT";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_BADPASSWORD: return "NETWORK_DISCONNECT_REJECT_BADPASSWORD";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_SERVERFULL: return "NETWORK_DISCONNECT_REJECT_SERVERFULL";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_INVALIDRESERVATION: return "NETWORK_DISCONNECT_REJECT_INVALIDRESERVATION";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_FAILEDCHANNEL: return "NETWORK_DISCONNECT_REJECT_FAILEDCHANNEL";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_CONNECT_FROM_LOBBY: return "NETWORK_DISCONNECT_REJECT_CONNECT_FROM_LOBBY";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_RESERVED_FOR_LOBBY: return "NETWORK_DISCONNECT_REJECT_RESERVED_FOR_LOBBY";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_INVALIDKEYLENGTH: return "NETWORK_DISCONNECT_REJECT_INVALIDKEYLENGTH";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_OLDPROTOCOL: return "NETWORK_DISCONNECT_REJECT_OLDPROTOCOL";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_NEWPROTOCOL: return "NETWORK_DISCONNECT_REJECT_NEWPROTOCOL";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_INVALIDCONNECTION: return "NETWORK_DISCONNECT_REJECT_INVALIDCONNECTION";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_INVALIDCERTLEN: return "NETWORK_DISCONNECT_REJECT_INVALIDCERTLEN";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_INVALIDSTEAMCERTLEN: return "NETWORK_DISCONNECT_REJECT_INVALIDSTEAMCERTLEN";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_STEAM: return "NETWORK_DISCONNECT_REJECT_STEAM";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_SERVERAUTHDISABLED: return "NETWORK_DISCONNECT_REJECT_SERVERAUTHDISABLED";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_SERVERCDKEYAUTHINVALID: return "NETWORK_DISCONNECT_REJECT_SERVERCDKEYAUTHINVALID";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_REJECT_BANNED: return "NETWORK_DISCONNECT_REJECT_BANNED";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_KICKED_TEAMKILLING: return "NETWORK_DISCONNECT_KICKED_TEAMKILLING";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_KICKED_TK_START: return "NETWORK_DISCONNECT_KICKED_TK_START";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_KICKED_UNTRUSTEDACCOUNT: return "NETWORK_DISCONNECT_KICKED_UNTRUSTEDACCOUNT";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_KICKED_CONVICTEDACCOUNT: return "NETWORK_DISCONNECT_KICKED_CONVICTEDACCOUNT";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_KICKED_COMPETITIVECOOLDOWN: return "NETWORK_DISCONNECT_KICKED_COMPETITIVECOOLDOWN";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_KICKED_TEAMHURTING: return "NETWORK_DISCONNECT_KICKED_TEAMHURTING";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_KICKED_HOSTAGEKILLING: return "NETWORK_DISCONNECT_KICKED_HOSTAGEKILLING";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_KICKED_VOTEDOFF: return "NETWORK_DISCONNECT_KICKED_VOTEDOFF";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_KICKED_IDLE: return "NETWORK_DISCONNECT_KICKED_IDLE";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_KICKED_SUICIDE: return "NETWORK_DISCONNECT_KICKED_SUICIDE";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_KICKED_NOSTEAMLOGIN: return "NETWORK_DISCONNECT_KICKED_NOSTEAMLOGIN";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_KICKED_NOSTEAMTICKET: return "NETWORK_DISCONNECT_KICKED_NOSTEAMTICKET";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_KICKED_INPUTAUTOMATION: return "NETWORK_DISCONNECT_KICKED_INPUTAUTOMATION";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_KICKED_VACNETABNORMALBEHAVIOR: return "NETWORK_DISCONNECT_KICKED_VACNETABNORMALBEHAVIOR";
    case ENetworkDisconnectionReason::NETWORK_DISCONNECT_KICKED_INSECURECLIENT: return "NETWORK_DISCONNECT_KICKED_INSECURECLIENT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ENewBloomGiftingResponse v) noexcept {
    switch (v) {
    case ENewBloomGiftingResponse::kENewBloomGifting_Success: return "kENewBloomGifting_Success";
    case ENewBloomGiftingResponse::kENewBloomGifting_UnknownFailure: return "kENewBloomGifting_UnknownFailure";
    case ENewBloomGiftingResponse::kENewBloomGifting_MalformedRequest: return "kENewBloomGifting_MalformedRequest";
    case ENewBloomGiftingResponse::kENewBloomGifting_FeatureDisabled: return "kENewBloomGifting_FeatureDisabled";
    case ENewBloomGiftingResponse::kENewBloomGifting_ItemNotFound: return "kENewBloomGifting_ItemNotFound";
    case ENewBloomGiftingResponse::kENewBloomGifting_PlayerNotAllowedToGiveGifts: return "kENewBloomGifting_PlayerNotAllowedToGiveGifts";
    case ENewBloomGiftingResponse::kENewBloomGifting_TargetNotAllowedToReceiveGifts: return "kENewBloomGifting_TargetNotAllowedToReceiveGifts";
    case ENewBloomGiftingResponse::kENewBloomGifting_ServerNotAuthorized: return "kENewBloomGifting_ServerNotAuthorized";
    case ENewBloomGiftingResponse::kENewBloomGifting_PlayerNotInLobby: return "kENewBloomGifting_PlayerNotInLobby";
    case ENewBloomGiftingResponse::kENewBloomGifting_TargetNotInLobby: return "kENewBloomGifting_TargetNotInLobby";
    case ENewBloomGiftingResponse::kENewBloomGifting_LobbyNotEligible: return "kENewBloomGifting_LobbyNotEligible";
    case ENewBloomGiftingResponse::kENewBloomGifting_TargetNotFriend: return "kENewBloomGifting_TargetNotFriend";
    case ENewBloomGiftingResponse::kENewBloomGifting_TargetFriendDurationTooShort: return "kENewBloomGifting_TargetFriendDurationTooShort";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ENotificationType v) noexcept {
    switch (v) {
    case ENotificationType::kENotificationType_None: return "kENotificationType_None";
    case ENotificationType::kENotificationType_Item_RETIRED: return "kENotificationType_Item_RETIRED";
    case ENotificationType::kENotificationType_ReportActionTaken: return "kENotificationType_ReportActionTaken";
    case ENotificationType::kENotificationType_RecruitmentAccepted: return "kENotificationType_RecruitmentAccepted";
    case ENotificationType::kENotificationType_FantasyDraftScheduled: return "kENotificationType_FantasyDraftScheduled";
    case ENotificationType::kENotificationType_FantasyOwnerJoined: return "kENotificationType_FantasyOwnerJoined";
    case ENotificationType::kENotificationType_FantasyInvited: return "kENotificationType_FantasyInvited";
    case ENotificationType::kENotificationType_FantasyCreate: return "kENotificationType_FantasyCreate";
    case ENotificationType::kENotificationType_NeedOfficialInfoForLeaderboard_RETIRED: return "kENotificationType_NeedOfficialInfoForLeaderboard_RETIRED";
    case ENotificationType::kENotificationType_LowPriorityBanForReports: return "kENotificationType_LowPriorityBanForReports";
    case ENotificationType::kENotificationType_GenericMessage: return "kENotificationType_GenericMessage";
    case ENotificationType::kENotificationType_CompendiumGoal: return "kENotificationType_CompendiumGoal";
    case ENotificationType::kENotificationType_CompendiumLevel: return "kENotificationType_CompendiumLevel";
    case ENotificationType::kENotificationType_CompendiumMessage: return "kENotificationType_CompendiumMessage";
    case ENotificationType::kENotificationType_CompendiumPoints: return "kENotificationType_CompendiumPoints";
    case ENotificationType::kENotificationType_FantasyMatchupResult: return "kENotificationType_FantasyMatchupResult";
    case ENotificationType::kENotificationType_TrophyAwarded: return "kENotificationType_TrophyAwarded";
    case ENotificationType::kENotificationType_TrophyLevelUp: return "kENotificationType_TrophyLevelUp";
    case ENotificationType::kENotificationType_FantasyTradeSuccess: return "kENotificationType_FantasyTradeSuccess";
    case ENotificationType::kENotificationType_FantasyTradeFailure: return "kENotificationType_FantasyTradeFailure";
    case ENotificationType::kENotificationType_AllHeroChallengeUpdated: return "kENotificationType_AllHeroChallengeUpdated";
    case ENotificationType::kENotificationType_FantasyNewSeason: return "kENotificationType_FantasyNewSeason";
    case ENotificationType::kENotificationType_LowPriorityBanForAbandons: return "kENotificationType_LowPriorityBanForAbandons";
    case ENotificationType::kENotificationType_BattlePassCollectibles_2017: return "kENotificationType_BattlePassCollectibles_2017";
    case ENotificationType::kENotificationType_BattlePassCollectibles_2018: return "kENotificationType_BattlePassCollectibles_2018";
    case ENotificationType::kENotificationType_BattlePassCollectibles_2019: return "kENotificationType_BattlePassCollectibles_2019";
    case ENotificationType::kENotificationType_KickedFromGuild: return "kENotificationType_KickedFromGuild";
    case ENotificationType::kENotificationType_GuildLevelUp: return "kENotificationType_GuildLevelUp";
    case ENotificationType::kENotificationType_GuildPromoted: return "kENotificationType_GuildPromoted";
    case ENotificationType::kENotificationType_PlusFreeTrial: return "kENotificationType_PlusFreeTrial";
    case ENotificationType::kENotificationType_OverwatchConviction: return "kENotificationType_OverwatchConviction";
    case ENotificationType::kENotificationType_FromEvent: return "kENotificationType_FromEvent";
    case ENotificationType::kENotificationType_IndividualRankUpdate: return "kENotificationType_IndividualRankUpdate";
    case ENotificationType::kENotificationType_SmurfAssociationWarning: return "kENotificationType_SmurfAssociationWarning";
    case ENotificationType::kENotificationType_ShowcaseConvicted: return "kENotificationType_ShowcaseConvicted";
    case ENotificationType::kENotificationType_BehaviorScoreupdate: return "kENotificationType_BehaviorScoreupdate";
    case ENotificationType::kENotificationType_Exploit2023: return "kENotificationType_Exploit2023";
    case ENotificationType::kENotificationType_AccountSharingBan: return "kENotificationType_AccountSharingBan";
    case ENotificationType::kENotificationType_GiftOpened: return "kENotificationType_GiftOpened";
    case ENotificationType::kENotificationType_ImmortalRankUpdate_2026: return "kENotificationType_ImmortalRankUpdate_2026";
    case ENotificationType::kENotificationType_OtherRankUpdate_2026: return "kENotificationType_OtherRankUpdate_2026";
    case ENotificationType::kENotificationTypeCount: return "kENotificationTypeCount";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EOverrideBlockLOS_t v) noexcept {
    switch (v) {
    case EOverrideBlockLOS_t::BLOCK_LOS_DEFAULT: return "BLOCK_LOS_DEFAULT";
    case EOverrideBlockLOS_t::BLOCK_LOS_FORCE_FALSE: return "BLOCK_LOS_FORCE_FALSE";
    case EOverrideBlockLOS_t::BLOCK_LOS_FORCE_TRUE: return "BLOCK_LOS_FORCE_TRUE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EOverwatchConviction v) noexcept {
    switch (v) {
    case EOverwatchConviction::k_EOverwatchConviction_None: return "k_EOverwatchConviction_None";
    case EOverwatchConviction::k_EOverwatchConviction_NotGuilty: return "k_EOverwatchConviction_NotGuilty";
    case EOverwatchConviction::k_EOverwatchConviction_GuiltUnclear: return "k_EOverwatchConviction_GuiltUnclear";
    case EOverwatchConviction::k_EOverwatchConviction_Guilty: return "k_EOverwatchConviction_Guilty";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EOverwatchReportReason v) noexcept {
    switch (v) {
    case EOverwatchReportReason::k_EOverwatchReportReason_Unknown: return "k_EOverwatchReportReason_Unknown";
    case EOverwatchReportReason::k_EOverwatchReportReason_Cheating: return "k_EOverwatchReportReason_Cheating";
    case EOverwatchReportReason::k_EOverwatchReportReason_Feeding: return "k_EOverwatchReportReason_Feeding";
    case EOverwatchReportReason::k_EOverwatchReportReason_Griefing: return "k_EOverwatchReportReason_Griefing";
    case EOverwatchReportReason::k_EOverwatchReportReason_Suspicious: return "k_EOverwatchReportReason_Suspicious";
    case EOverwatchReportReason::k_EOverwatchReportReason_AbilityAbuse: return "k_EOverwatchReportReason_AbilityAbuse";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EOverworldAuditAction v) noexcept {
    switch (v) {
    case EOverworldAuditAction::k_eOverworldAuditAction_Invalid: return "k_eOverworldAuditAction_Invalid";
    case EOverworldAuditAction::k_eOverworldAuditAction_DevModifyTokens: return "k_eOverworldAuditAction_DevModifyTokens";
    case EOverworldAuditAction::k_eOverworldAuditAction_DevClearInventory: return "k_eOverworldAuditAction_DevClearInventory";
    case EOverworldAuditAction::k_eOverworldAuditAction_DevGrantTokens: return "k_eOverworldAuditAction_DevGrantTokens";
    case EOverworldAuditAction::k_eOverworldAuditAction_CompletePath: return "k_eOverworldAuditAction_CompletePath";
    case EOverworldAuditAction::k_eOverworldAuditAction_ClaimEncounterReward: return "k_eOverworldAuditAction_ClaimEncounterReward";
    case EOverworldAuditAction::k_eOverworldAuditAction_DevResetNode: return "k_eOverworldAuditAction_DevResetNode";
    case EOverworldAuditAction::k_eOverworldAuditAction_DevResetPath: return "k_eOverworldAuditAction_DevResetPath";
    case EOverworldAuditAction::k_eOverworldAuditAction_MatchRewardsFull: return "k_eOverworldAuditAction_MatchRewardsFull";
    case EOverworldAuditAction::k_eOverworldAuditAction_MatchRewardsHalf: return "k_eOverworldAuditAction_MatchRewardsHalf";
    case EOverworldAuditAction::k_eOverworldAuditAction_EventActionTokenGrant: return "k_eOverworldAuditAction_EventActionTokenGrant";
    case EOverworldAuditAction::k_eOverworldAuditAction_TokenTraderLost: return "k_eOverworldAuditAction_TokenTraderLost";
    case EOverworldAuditAction::k_eOverworldAuditAction_TokenTraderGained: return "k_eOverworldAuditAction_TokenTraderGained";
    case EOverworldAuditAction::k_eOverworldAuditAction_EncounterRewardTokenCost: return "k_eOverworldAuditAction_EncounterRewardTokenCost";
    case EOverworldAuditAction::k_eOverworldAuditAction_EncounterRewardTokenReward: return "k_eOverworldAuditAction_EncounterRewardTokenReward";
    case EOverworldAuditAction::k_eOverworldAuditAction_SupportGrantTokens: return "k_eOverworldAuditAction_SupportGrantTokens";
    case EOverworldAuditAction::k_eOverworldAuditAction_TokenGiftSent: return "k_eOverworldAuditAction_TokenGiftSent";
    case EOverworldAuditAction::k_eOverworldAuditAction_DevSetFortune: return "k_eOverworldAuditAction_DevSetFortune";
    case EOverworldAuditAction::k_eOverworldAuditAction_DevClearFortune: return "k_eOverworldAuditAction_DevClearFortune";
    case EOverworldAuditAction::k_eOverworldAuditAction_RequestFortune: return "k_eOverworldAuditAction_RequestFortune";
    case EOverworldAuditAction::k_eOverworldAuditAction_ClaimFortuneReward: return "k_eOverworldAuditAction_ClaimFortuneReward";
    case EOverworldAuditAction::k_eOverworldAuditAction_DevGrantFortuneTellerCoin: return "k_eOverworldAuditAction_DevGrantFortuneTellerCoin";
    case EOverworldAuditAction::k_eOverworldAuditAction_ClaimFortuneTellerStoryNodeReward: return "k_eOverworldAuditAction_ClaimFortuneTellerStoryNodeReward";
    case EOverworldAuditAction::k_eOverworldAuditAction_MatchRewardsAbilityDraft: return "k_eOverworldAuditAction_MatchRewardsAbilityDraft";
    case EOverworldAuditAction::k_eOverworldAuditAction_MatchRewardsCoopBotMatch: return "k_eOverworldAuditAction_MatchRewardsCoopBotMatch";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EOverworldMinigameAction v) noexcept {
    switch (v) {
    case EOverworldMinigameAction::k_eOverworldMinigameAction_Invalid: return "k_eOverworldMinigameAction_Invalid";
    case EOverworldMinigameAction::k_eOverworldMinigameAction_DevReset: return "k_eOverworldMinigameAction_DevReset";
    case EOverworldMinigameAction::k_eOverworldMinigameAction_DevGiveCurrency: return "k_eOverworldMinigameAction_DevGiveCurrency";
    case EOverworldMinigameAction::k_eOverworldMinigameAction_Purchase: return "k_eOverworldMinigameAction_Purchase";
    case EOverworldMinigameAction::k_eOverworldMinigameAction_SetOption: return "k_eOverworldMinigameAction_SetOption";
    case EOverworldMinigameAction::k_eOverworldMinigameAction_ReportCurrencyGained: return "k_eOverworldMinigameAction_ReportCurrencyGained";
    case EOverworldMinigameAction::k_eOverworldMinigameAction_UnlockDifficulty: return "k_eOverworldMinigameAction_UnlockDifficulty";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EOverworldNodeState v) noexcept {
    switch (v) {
    case EOverworldNodeState::k_eOverworldNodeState_Invalid: return "k_eOverworldNodeState_Invalid";
    case EOverworldNodeState::k_eOverworldNodeState_Locked: return "k_eOverworldNodeState_Locked";
    case EOverworldNodeState::k_eOverworldNodeState_Unlocked: return "k_eOverworldNodeState_Unlocked";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EOverworldPathState v) noexcept {
    switch (v) {
    case EOverworldPathState::k_eOverworldPathState_Invalid: return "k_eOverworldPathState_Invalid";
    case EOverworldPathState::k_eOverworldPathState_Incomplete: return "k_eOverworldPathState_Incomplete";
    case EOverworldPathState::k_eOverworldPathState_Complete: return "k_eOverworldPathState_Complete";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EPartyMatchmakingFlags v) noexcept {
    switch (v) {
    case EPartyMatchmakingFlags::k_EPartyMatchmakingFlags_None: return "k_EPartyMatchmakingFlags_None";
    case EPartyMatchmakingFlags::k_EPartyMatchmakingFlags_LargeRankSpread: return "k_EPartyMatchmakingFlags_LargeRankSpread";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EPerformAttackFlags v) noexcept {
    switch (v) {
    case EPerformAttackFlags::k_PerformAttackFlags_None: return "k_PerformAttackFlags_None";
    case EPerformAttackFlags::k_PerformAttackFlags_SkipCooldown: return "k_PerformAttackFlags_SkipCooldown";
    case EPerformAttackFlags::k_PerformAttackFlags_DontBreakInvis: return "k_PerformAttackFlags_DontBreakInvis";
    case EPerformAttackFlags::k_PerformAttackFlags_UseProjectile: return "k_PerformAttackFlags_UseProjectile";
    case EPerformAttackFlags::k_PerformAttackFlags_SkipRangeCheck: return "k_PerformAttackFlags_SkipRangeCheck";
    case EPerformAttackFlags::k_PerformAttackFlags_ForceDefaultProjectile: return "k_PerformAttackFlags_ForceDefaultProjectile";
    case EPerformAttackFlags::k_PerformAttackFlags_NoLifesteal: return "k_PerformAttackFlags_NoLifesteal";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EPingMinimapAnimType v) noexcept {
    switch (v) {
    case EPingMinimapAnimType::k_ePingMinimapAnimType_None: return "k_ePingMinimapAnimType_None";
    case EPingMinimapAnimType::k_ePingMinimapAnimType_Pulse: return "k_ePingMinimapAnimType_Pulse";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EPingMinimapDrawCondition v) noexcept {
    switch (v) {
    case EPingMinimapDrawCondition::k_ePingMinimapDrawCondition_Always: return "k_ePingMinimapDrawCondition_Always";
    case EPingMinimapDrawCondition::k_ePingMinimapDrawCondition_HaveHeroTarget: return "k_ePingMinimapDrawCondition_HaveHeroTarget";
    case EPingMinimapDrawCondition::k_ePingMinimapDrawCondition_HaveNonHeroTarget: return "k_ePingMinimapDrawCondition_HaveNonHeroTarget";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EPingSource v) noexcept {
    switch (v) {
    case EPingSource::k_ePingSource_Default: return "k_ePingSource_Default";
    case EPingSource::k_ePingSource_Warning: return "k_ePingSource_Warning";
    case EPingSource::k_ePingSource_Wheel: return "k_ePingSource_Wheel";
    case EPingSource::k_ePingSource_System: return "k_ePingSource_System";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EPlayerChallengeHistoryType v) noexcept {
    switch (v) {
    case EPlayerChallengeHistoryType::k_EPlayerChallengeHistoryType_Invalid: return "k_EPlayerChallengeHistoryType_Invalid";
    case EPlayerChallengeHistoryType::k_EPlayerChallengeHistoryType_KillEater: return "k_EPlayerChallengeHistoryType_KillEater";
    case EPlayerChallengeHistoryType::k_EPlayerChallengeHistoryType_DotaPlusRelic: return "k_EPlayerChallengeHistoryType_DotaPlusRelic";
    case EPlayerChallengeHistoryType::k_EPlayerChallengeHistoryType_DotaPlusHeroPlayerChallenge: return "k_EPlayerChallengeHistoryType_DotaPlusHeroPlayerChallenge";
    case EPlayerChallengeHistoryType::k_EPlayerChallengeHistoryType_InGameEventChallenge: return "k_EPlayerChallengeHistoryType_InGameEventChallenge";
    case EPlayerChallengeHistoryType::k_EPlayerChallengeHistoryType_GuildContract: return "k_EPlayerChallengeHistoryType_GuildContract";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EPlayerInventorySnapshotFlags v) noexcept {
    switch (v) {
    case EPlayerInventorySnapshotFlags::EPlayerInventorySnapshotFlags_HasScepter: return "EPlayerInventorySnapshotFlags_HasScepter";
    case EPlayerInventorySnapshotFlags::EPlayerInventorySnapshotFlags_HasShard: return "EPlayerInventorySnapshotFlags_HasShard";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EPlayerTrackedStatImpl v) noexcept {
    switch (v) {
    case EPlayerTrackedStatImpl::k_ePlayerTrackedStatImpl_Invalid: return "k_ePlayerTrackedStatImpl_Invalid";
    case EPlayerTrackedStatImpl::k_ePlayerTrackedStatImpl_Direct: return "k_ePlayerTrackedStatImpl_Direct";
    case EPlayerTrackedStatImpl::k_ePlayerTrackedStatImpl_KillEater: return "k_ePlayerTrackedStatImpl_KillEater";
    case EPlayerTrackedStatImpl::k_ePlayerTrackedStatImpl_CombatQuery: return "k_ePlayerTrackedStatImpl_CombatQuery";
    case EPlayerTrackedStatImpl::k_ePlayerTrackedStatImpl_Expression: return "k_ePlayerTrackedStatImpl_Expression";
    case EPlayerTrackedStatImpl::k_ePlayerTrackedStatImpl_HeroAdjective: return "k_ePlayerTrackedStatImpl_HeroAdjective";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EPlayerVoiceListenState v) noexcept {
    switch (v) {
    case EPlayerVoiceListenState::kPVLS_None: return "kPVLS_None";
    case EPlayerVoiceListenState::kPVLS_DeniedChatBanned: return "kPVLS_DeniedChatBanned";
    case EPlayerVoiceListenState::kPVLS_DeniedPartner: return "kPVLS_DeniedPartner";
    case EPlayerVoiceListenState::kPVLS_DeniedHLTVTalkerNotSpectator: return "kPVLS_DeniedHLTVTalkerNotSpectator";
    case EPlayerVoiceListenState::kPVLS_DeniedHLTVNoTalkerPlayerID: return "kPVLS_DeniedHLTVNoTalkerPlayerID";
    case EPlayerVoiceListenState::kPVLS_DeniedHLTVTalkerNotBroadcaster: return "kPVLS_DeniedHLTVTalkerNotBroadcaster";
    case EPlayerVoiceListenState::kPVLS_DeniedTeamSpectator: return "kPVLS_DeniedTeamSpectator";
    case EPlayerVoiceListenState::kPVLS_DeniedStudent: return "kPVLS_DeniedStudent";
    case EPlayerVoiceListenState::kPVLS_DeniedPrivateCoach: return "kPVLS_DeniedPrivateCoach";
    case EPlayerVoiceListenState::kPVLS_Denied: return "kPVLS_Denied";
    case EPlayerVoiceListenState::kPVLS_AllowHLTVTalkerIsBroadcaster: return "kPVLS_AllowHLTVTalkerIsBroadcaster";
    case EPlayerVoiceListenState::kPVLS_AllowCoBroadcaster: return "kPVLS_AllowCoBroadcaster";
    case EPlayerVoiceListenState::kPVLS_AllowAllChat: return "kPVLS_AllowAllChat";
    case EPlayerVoiceListenState::kPVLS_AllowStudentToCoach: return "kPVLS_AllowStudentToCoach";
    case EPlayerVoiceListenState::kPVLS_AllowFellowStudent: return "kPVLS_AllowFellowStudent";
    case EPlayerVoiceListenState::kPVLS_AllowTalkerIsCoach: return "kPVLS_AllowTalkerIsCoach";
    case EPlayerVoiceListenState::kPVLS_AllowCoachHearTeam: return "kPVLS_AllowCoachHearTeam";
    case EPlayerVoiceListenState::kPVLS_AllowSameTeam: return "kPVLS_AllowSameTeam";
    case EPlayerVoiceListenState::kPVLS_AllowShowcase: return "kPVLS_AllowShowcase";
    case EPlayerVoiceListenState::kPVLS_AllowPrivateCoach: return "kPVLS_AllowPrivateCoach";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EPoorNetworkConditionsType v) noexcept {
    switch (v) {
    case EPoorNetworkConditionsType::k_EPoorNetworkConditions_None: return "k_EPoorNetworkConditions_None";
    case EPoorNetworkConditionsType::k_EPoorNetworkConditions_Unknown: return "k_EPoorNetworkConditions_Unknown";
    case EPoorNetworkConditionsType::k_EPoorNetworkConditions_MassDisconnect: return "k_EPoorNetworkConditions_MassDisconnect";
    case EPoorNetworkConditionsType::k_EPoorNetworkConditions_ExcessBadQosIntervals: return "k_EPoorNetworkConditions_ExcessBadQosIntervals";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EProceduralRagdollWeightIndexPropagationMethod v) noexcept {
    switch (v) {
    case EProceduralRagdollWeightIndexPropagationMethod::Bone: return "Bone";
    case EProceduralRagdollWeightIndexPropagationMethod::BoneAndChildren: return "BoneAndChildren";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EProfileCardSlotType v) noexcept {
    switch (v) {
    case EProfileCardSlotType::k_EProfileCardSlotType_Empty: return "k_EProfileCardSlotType_Empty";
    case EProfileCardSlotType::k_EProfileCardSlotType_Stat: return "k_EProfileCardSlotType_Stat";
    case EProfileCardSlotType::k_EProfileCardSlotType_Trophy: return "k_EProfileCardSlotType_Trophy";
    case EProfileCardSlotType::k_EProfileCardSlotType_Item: return "k_EProfileCardSlotType_Item";
    case EProfileCardSlotType::k_EProfileCardSlotType_Hero: return "k_EProfileCardSlotType_Hero";
    case EProfileCardSlotType::k_EProfileCardSlotType_Emoticon: return "k_EProfileCardSlotType_Emoticon";
    case EProfileCardSlotType::k_EProfileCardSlotType_Team: return "k_EProfileCardSlotType_Team";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EProjectionEvent v) noexcept {
    switch (v) {
    case EProjectionEvent::ePE_FirstBlood: return "ePE_FirstBlood";
    case EProjectionEvent::ePE_Killstreak_godlike: return "ePE_Killstreak_godlike";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EProtoDebugVisiblity v) noexcept {
    switch (v) {
    case EProtoDebugVisiblity::k_EProtoDebugVisibility_Always: return "k_EProtoDebugVisibility_Always";
    case EProtoDebugVisiblity::k_EProtoDebugVisibility_Server: return "k_EProtoDebugVisibility_Server";
    case EProtoDebugVisiblity::k_EProtoDebugVisibility_ValveServer: return "k_EProtoDebugVisibility_ValveServer";
    case EProtoDebugVisiblity::k_EProtoDebugVisibility_GC: return "k_EProtoDebugVisibility_GC";
    case EProtoDebugVisiblity::k_EProtoDebugVisibility_Never: return "k_EProtoDebugVisibility_Never";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EQueryCvarValueStatus v) noexcept {
    switch (v) {
    case EQueryCvarValueStatus::eQueryCvarValueStatus_ValueIntact: return "eQueryCvarValueStatus_ValueIntact";
    case EQueryCvarValueStatus::eQueryCvarValueStatus_CvarNotFound: return "eQueryCvarValueStatus_CvarNotFound";
    case EQueryCvarValueStatus::eQueryCvarValueStatus_NotACvar: return "eQueryCvarValueStatus_NotACvar";
    case EQueryCvarValueStatus::eQueryCvarValueStatus_CvarProtected: return "eQueryCvarValueStatus_CvarProtected";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ERankType v) noexcept {
    switch (v) {
    case ERankType::k_ERankType_Invalid: return "k_ERankType_Invalid";
    case ERankType::k_ERankType_Casual: return "k_ERankType_Casual";
    case ERankType::k_ERankType_Ranked: return "k_ERankType_Ranked";
    case ERankType::k_ERankType_CasualLegacy: return "k_ERankType_CasualLegacy";
    case ERankType::k_ERankType_RankedLegacy: return "k_ERankType_RankedLegacy";
    case ERankType::k_ERankType_CasualGlicko: return "k_ERankType_CasualGlicko";
    case ERankType::k_ERankType_RankedGlicko: return "k_ERankType_RankedGlicko";
    case ERankType::k_ERankType_RankMax: return "k_ERankType_RankMax";
    case ERankType::k_ERankType_BehaviorPrivate: return "k_ERankType_BehaviorPrivate";
    case ERankType::k_ERankType_BehaviorPublic: return "k_ERankType_BehaviorPublic";
    case ERankType::k_ERankType_Max: return "k_ERankType_Max";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EReadyCheckRequestResult v) noexcept {
    switch (v) {
    case EReadyCheckRequestResult::k_EReadyCheckRequestResult_Success: return "k_EReadyCheckRequestResult_Success";
    case EReadyCheckRequestResult::k_EReadyCheckRequestResult_AlreadyInProgress: return "k_EReadyCheckRequestResult_AlreadyInProgress";
    case EReadyCheckRequestResult::k_EReadyCheckRequestResult_NotInParty: return "k_EReadyCheckRequestResult_NotInParty";
    case EReadyCheckRequestResult::k_EReadyCheckRequestResult_SendError: return "k_EReadyCheckRequestResult_SendError";
    case EReadyCheckRequestResult::k_EReadyCheckRequestResult_UnknownError: return "k_EReadyCheckRequestResult_UnknownError";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EReadyCheckStatus v) noexcept {
    switch (v) {
    case EReadyCheckStatus::k_EReadyCheckStatus_Unknown: return "k_EReadyCheckStatus_Unknown";
    case EReadyCheckStatus::k_EReadyCheckStatus_NotReady: return "k_EReadyCheckStatus_NotReady";
    case EReadyCheckStatus::k_EReadyCheckStatus_Ready: return "k_EReadyCheckStatus_Ready";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ERoshanSpawnPhase v) noexcept {
    switch (v) {
    case ERoshanSpawnPhase::ROSHAN_SPAWN_PHASE_ALIVE: return "ROSHAN_SPAWN_PHASE_ALIVE";
    case ERoshanSpawnPhase::ROSHAN_SPAWN_PHASE_BASE_TIMER: return "ROSHAN_SPAWN_PHASE_BASE_TIMER";
    case ERoshanSpawnPhase::ROSHAN_SPAWN_PHASE_VARIABLE_TIMER: return "ROSHAN_SPAWN_PHASE_VARIABLE_TIMER";
    case ERoshanSpawnPhase::ROSHAN_SPAWN_PHASE_AEGIS_HELD: return "ROSHAN_SPAWN_PHASE_AEGIS_HELD";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESOMsg v) noexcept {
    switch (v) {
    case ESOMsg::k_ESOMsg_Create: return "k_ESOMsg_Create";
    case ESOMsg::k_ESOMsg_Update: return "k_ESOMsg_Update";
    case ESOMsg::k_ESOMsg_Destroy: return "k_ESOMsg_Destroy";
    case ESOMsg::k_ESOMsg_CacheSubscribed: return "k_ESOMsg_CacheSubscribed";
    case ESOMsg::k_ESOMsg_CacheUnsubscribed: return "k_ESOMsg_CacheUnsubscribed";
    case ESOMsg::k_ESOMsg_UpdateMultiple: return "k_ESOMsg_UpdateMultiple";
    case ESOMsg::k_ESOMsg_CacheSubscriptionRefresh: return "k_ESOMsg_CacheSubscriptionRefresh";
    case ESOMsg::k_ESOMsg_CacheSubscribedUpToDate: return "k_ESOMsg_CacheSubscribedUpToDate";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EShareAbility v) noexcept {
    switch (v) {
    case EShareAbility::ITEM_FULLY_SHAREABLE: return "ITEM_FULLY_SHAREABLE";
    case EShareAbility::ITEM_PARTIALLY_SHAREABLE: return "ITEM_PARTIALLY_SHAREABLE";
    case EShareAbility::ITEM_NOT_SHAREABLE: return "ITEM_NOT_SHAREABLE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESocialFeedEventType v) noexcept {
    switch (v) {
    case ESocialFeedEventType::k_ESocialFeedEventType_Invalid: return "k_ESocialFeedEventType_Invalid";
    case ESocialFeedEventType::k_ESocialFeedEventType_MatchEvent: return "k_ESocialFeedEventType_MatchEvent";
    case ESocialFeedEventType::k_ESocialFeedEventType_EconomyEvent: return "k_ESocialFeedEventType_EconomyEvent";
    case ESocialFeedEventType::k_ESocialFeedEventType_TrophyLevelEvent: return "k_ESocialFeedEventType_TrophyLevelEvent";
    case ESocialFeedEventType::k_ESocialFeedEventType_MessageEvent: return "k_ESocialFeedEventType_MessageEvent";
    case ESocialFeedEventType::k_ESocialFeedEventType_WeekendTourney: return "k_ESocialFeedEventType_WeekendTourney";
    case ESocialFeedEventType::k_ESocialFeedEventType_RankTier: return "k_ESocialFeedEventType_RankTier";
    case ESocialFeedEventType::k_ESocialFeedEventType_PlusActivated: return "k_ESocialFeedEventType_PlusActivated";
    case ESocialFeedEventType::k_ESocialFeedEventType_PlusHeroLevelTier: return "k_ESocialFeedEventType_PlusHeroLevelTier";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESource2PlayStatsFieldType v) noexcept {
    switch (v) {
    case ESource2PlayStatsFieldType::Source2PlayStats_Invalid: return "Source2PlayStats_Invalid";
    case ESource2PlayStatsFieldType::Source2PlayStats_UInt64: return "Source2PlayStats_UInt64";
    case ESource2PlayStatsFieldType::Source2PlayStats_UInt32: return "Source2PlayStats_UInt32";
    case ESource2PlayStatsFieldType::Source2PlayStats_UInt16: return "Source2PlayStats_UInt16";
    case ESource2PlayStatsFieldType::Source2PlayStats_UInt8: return "Source2PlayStats_UInt8";
    case ESource2PlayStatsFieldType::Source2PlayStats_Int64: return "Source2PlayStats_Int64";
    case ESource2PlayStatsFieldType::Source2PlayStats_Int32: return "Source2PlayStats_Int32";
    case ESource2PlayStatsFieldType::Source2PlayStats_Int16: return "Source2PlayStats_Int16";
    case ESource2PlayStatsFieldType::Source2PlayStats_Int8: return "Source2PlayStats_Int8";
    case ESource2PlayStatsFieldType::Source2PlayStats_Float64: return "Source2PlayStats_Float64";
    case ESource2PlayStatsFieldType::Source2PlayStats_Float32: return "Source2PlayStats_Float32";
    case ESource2PlayStatsFieldType::Source2PlayStats_Bool: return "Source2PlayStats_Bool";
    case ESource2PlayStatsFieldType::Source2PlayStats_String: return "Source2PlayStats_String";
    case ESource2PlayStatsFieldType::Source2PlayStats_LowCardinalityString: return "Source2PlayStats_LowCardinalityString";
    case ESource2PlayStatsFieldType::Source2PlayStats_UTCDateTime: return "Source2PlayStats_UTCDateTime";
    case ESource2PlayStatsFieldType::Source2PlayStats_SteamIDTrustBucket: return "Source2PlayStats_SteamIDTrustBucket";
    case ESource2PlayStatsFieldType::Source2PlayStats_SteamIDTrustBucketMin: return "Source2PlayStats_SteamIDTrustBucketMin";
    case ESource2PlayStatsFieldType::Source2PlayStats_SteamID: return "Source2PlayStats_SteamID";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESourceEngine v) noexcept {
    switch (v) {
    case ESourceEngine::k_ESE_Source1: return "k_ESE_Source1";
    case ESourceEngine::k_ESE_Source2: return "k_ESE_Source2";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESpecialPingValue v) noexcept {
    switch (v) {
    case ESpecialPingValue::k_ESpecialPingValue_NoData: return "k_ESpecialPingValue_NoData";
    case ESpecialPingValue::k_ESpecialPingValue_Failed: return "k_ESpecialPingValue_Failed";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESplitScreenMessageType v) noexcept {
    switch (v) {
    case ESplitScreenMessageType::MSG_SPLITSCREEN_ADDUSER: return "MSG_SPLITSCREEN_ADDUSER";
    case ESplitScreenMessageType::MSG_SPLITSCREEN_REMOVEUSER: return "MSG_SPLITSCREEN_REMOVEUSER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EStickerQualityTableType_t v) noexcept {
    switch (v) {
    case EStickerQualityTableType_t::Default: return "Default";
    case EStickerQualityTableType_t::MonsterHunter: return "MonsterHunter";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EStickerbookAuditAction v) noexcept {
    switch (v) {
    case EStickerbookAuditAction::STICKERBOOK_AUDIT_CREATE_PAGE: return "STICKERBOOK_AUDIT_CREATE_PAGE";
    case EStickerbookAuditAction::STICKERBOOK_AUDIT_DELETE_PAGE: return "STICKERBOOK_AUDIT_DELETE_PAGE";
    case EStickerbookAuditAction::STICKERBOOK_AUDIT_STICK_STICKERS: return "STICKERBOOK_AUDIT_STICK_STICKERS";
    case EStickerbookAuditAction::STICKERBOOK_AUDIT_REPLACE_STICKERS: return "STICKERBOOK_AUDIT_REPLACE_STICKERS";
    case EStickerbookAuditAction::STICKERBOOK_AUDIT_HERO_STICKER: return "STICKERBOOK_AUDIT_HERO_STICKER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EStickerbookPageType v) noexcept {
    switch (v) {
    case EStickerbookPageType::STICKER_PAGE_GENERIC: return "STICKER_PAGE_GENERIC";
    case EStickerbookPageType::STICKER_PAGE_TEAM: return "STICKER_PAGE_TEAM";
    case EStickerbookPageType::STICKER_PAGE_TALENT: return "STICKER_PAGE_TALENT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETEProtobufIds v) noexcept {
    switch (v) {
    case ETEProtobufIds::TE_EffectDispatchId: return "TE_EffectDispatchId";
    case ETEProtobufIds::TE_ArmorRicochetId: return "TE_ArmorRicochetId";
    case ETEProtobufIds::TE_BeamEntPointId: return "TE_BeamEntPointId";
    case ETEProtobufIds::TE_BeamEntsId: return "TE_BeamEntsId";
    case ETEProtobufIds::TE_BeamPointsId: return "TE_BeamPointsId";
    case ETEProtobufIds::TE_BeamRingId: return "TE_BeamRingId";
    case ETEProtobufIds::TE_BubblesId: return "TE_BubblesId";
    case ETEProtobufIds::TE_BubbleTrailId: return "TE_BubbleTrailId";
    case ETEProtobufIds::TE_DecalId: return "TE_DecalId";
    case ETEProtobufIds::TE_WorldDecalId: return "TE_WorldDecalId";
    case ETEProtobufIds::TE_EnergySplashId: return "TE_EnergySplashId";
    case ETEProtobufIds::TE_FizzId: return "TE_FizzId";
    case ETEProtobufIds::TE_ShatterSurfaceId: return "TE_ShatterSurfaceId";
    case ETEProtobufIds::TE_GlowSpriteId: return "TE_GlowSpriteId";
    case ETEProtobufIds::TE_ImpactId: return "TE_ImpactId";
    case ETEProtobufIds::TE_MuzzleFlashId: return "TE_MuzzleFlashId";
    case ETEProtobufIds::TE_BloodStreamId: return "TE_BloodStreamId";
    case ETEProtobufIds::TE_ExplosionId: return "TE_ExplosionId";
    case ETEProtobufIds::TE_DustId: return "TE_DustId";
    case ETEProtobufIds::TE_LargeFunnelId: return "TE_LargeFunnelId";
    case ETEProtobufIds::TE_SparksId: return "TE_SparksId";
    case ETEProtobufIds::TE_PhysicsPropId: return "TE_PhysicsPropId";
    case ETEProtobufIds::TE_SmokeId: return "TE_SmokeId";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETeamTrackedStatImpl v) noexcept {
    switch (v) {
    case ETeamTrackedStatImpl::k_eTeamTrackedStatImpl_Invalid: return "k_eTeamTrackedStatImpl_Invalid";
    case ETeamTrackedStatImpl::k_eTeamTrackedStatImpl_Direct: return "k_eTeamTrackedStatImpl_Direct";
    case ETeamTrackedStatImpl::k_eTeamTrackedStatImpl_Expression: return "k_eTeamTrackedStatImpl_Expression";
    case ETeamTrackedStatImpl::k_eTeamTrackedStatImpl_PlayerAggregate: return "k_eTeamTrackedStatImpl_PlayerAggregate";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETimerAlertType v) noexcept {
    switch (v) {
    case ETimerAlertType::k_TimerAlertType_PowerRune: return "k_TimerAlertType_PowerRune";
    case ETimerAlertType::k_TimerAlertType_BountyRune: return "k_TimerAlertType_BountyRune";
    case ETimerAlertType::k_TimerAlertType_WisdomShrine: return "k_TimerAlertType_WisdomShrine";
    case ETimerAlertType::k_TimerAlertType_JungleCamps: return "k_TimerAlertType_JungleCamps";
    case ETimerAlertType::k_TimerAlertType_LotusPool: return "k_TimerAlertType_LotusPool";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETormentorLocation v) noexcept {
    switch (v) {
    case ETormentorLocation::TORMENTOR_LOCATION_TOP: return "TORMENTOR_LOCATION_TOP";
    case ETormentorLocation::TORMENTOR_LOCATION_BOTTOM: return "TORMENTOR_LOCATION_BOTTOM";
    case ETormentorLocation::TORMENTOR_LOCATION_COUNT: return "TORMENTOR_LOCATION_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETormentorSpawnPhase v) noexcept {
    switch (v) {
    case ETormentorSpawnPhase::TORMENTOR_SPAWN_PHASE_HAS_NOT_SPAWNED: return "TORMENTOR_SPAWN_PHASE_HAS_NOT_SPAWNED";
    case ETormentorSpawnPhase::TORMENTOR_SPAWN_PHASE_ALIVE: return "TORMENTOR_SPAWN_PHASE_ALIVE";
    case ETormentorSpawnPhase::TORMENTOR_SPAWN_PHASE_RESPAWNING: return "TORMENTOR_SPAWN_PHASE_RESPAWNING";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETourneyQueueDeadlineState v) noexcept {
    switch (v) {
    case ETourneyQueueDeadlineState::k_ETourneyQueueDeadlineState_Normal: return "k_ETourneyQueueDeadlineState_Normal";
    case ETourneyQueueDeadlineState::k_ETourneyQueueDeadlineState_Missed: return "k_ETourneyQueueDeadlineState_Missed";
    case ETourneyQueueDeadlineState::k_ETourneyQueueDeadlineState_ExpiredOK: return "k_ETourneyQueueDeadlineState_ExpiredOK";
    case ETourneyQueueDeadlineState::k_ETourneyQueueDeadlineState_SeekingBye: return "k_ETourneyQueueDeadlineState_SeekingBye";
    case ETourneyQueueDeadlineState::k_ETourneyQueueDeadlineState_EligibleForRefund: return "k_ETourneyQueueDeadlineState_EligibleForRefund";
    case ETourneyQueueDeadlineState::k_ETourneyQueueDeadlineState_NA: return "k_ETourneyQueueDeadlineState_NA";
    case ETourneyQueueDeadlineState::k_ETourneyQueueDeadlineState_ExpiringSoon: return "k_ETourneyQueueDeadlineState_ExpiringSoon";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETrackedStatAggregate v) noexcept {
    switch (v) {
    case ETrackedStatAggregate::k_eTrackedStatAggregate_Invalid: return "k_eTrackedStatAggregate_Invalid";
    case ETrackedStatAggregate::k_eTrackedStatAggregate_Sum: return "k_eTrackedStatAggregate_Sum";
    case ETrackedStatAggregate::k_eTrackedStatAggregate_Max: return "k_eTrackedStatAggregate_Max";
    case ETrackedStatAggregate::k_eTrackedStatAggregate_Min: return "k_eTrackedStatAggregate_Min";
    case ETrackedStatAggregate::k_eTrackedStatAggregate_Or: return "k_eTrackedStatAggregate_Or";
    case ETrackedStatAggregate::k_eTrackedStatAggregate_And: return "k_eTrackedStatAggregate_And";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETrophyScoreMode v) noexcept {
    switch (v) {
    case ETrophyScoreMode::eTrophyScoreMode_Add: return "eTrophyScoreMode_Add";
    case ETrophyScoreMode::eTrophyScoreMode_Min: return "eTrophyScoreMode_Min";
    case ETrophyScoreMode::eTrophyScoreMode_Set: return "eTrophyScoreMode_Set";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EconEntityParticleDisableMode_t v) noexcept {
    switch (v) {
    case EconEntityParticleDisableMode_t::ECON_ENTITY_PARTICLES_ENABLED: return "ECON_ENTITY_PARTICLES_ENABLED";
    case EconEntityParticleDisableMode_t::ECON_ENTITY_PARTICLES_DISABLED: return "ECON_ENTITY_PARTICLES_DISABLED";
    case EconEntityParticleDisableMode_t::ECON_ENTITY_PARTICLES_DISABLED_BUT_PLAY_ENDCAPS_TO_STOP: return "ECON_ENTITY_PARTICLES_DISABLED_BUT_PLAY_ENDCAPS_TO_STOP";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EntFinderMethod_t v) noexcept {
    switch (v) {
    case EntFinderMethod_t::ENT_FIND_METHOD_NEAREST: return "ENT_FIND_METHOD_NEAREST";
    case EntFinderMethod_t::ENT_FIND_METHOD_FARTHEST: return "ENT_FIND_METHOD_FARTHEST";
    case EntFinderMethod_t::ENT_FIND_METHOD_RANDOM: return "ENT_FIND_METHOD_RANDOM";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EntityAttachmentType_t v) noexcept {
    switch (v) {
    case EntityAttachmentType_t::eAbsOrigin: return "eAbsOrigin";
    case EntityAttachmentType_t::eCenter: return "eCenter";
    case EntityAttachmentType_t::eEyes: return "eEyes";
    case EntityAttachmentType_t::eAttachment: return "eAttachment";
    case EntityAttachmentType_t::eLocalOffset: return "eLocalOffset";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EntityDissolveType_t v) noexcept {
    switch (v) {
    case EntityDissolveType_t::ENTITY_DISSOLVE_INVALID: return "ENTITY_DISSOLVE_INVALID";
    case EntityDissolveType_t::ENTITY_DISSOLVE_NORMAL: return "ENTITY_DISSOLVE_NORMAL";
    case EntityDissolveType_t::ENTITY_DISSOLVE_ELECTRICAL: return "ENTITY_DISSOLVE_ELECTRICAL";
    case EntityDissolveType_t::ENTITY_DISSOLVE_ELECTRICAL_LIGHT: return "ENTITY_DISSOLVE_ELECTRICAL_LIGHT";
    case EntityDissolveType_t::ENTITY_DISSOLVE_CORE: return "ENTITY_DISSOLVE_CORE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EntityDistanceMode_t v) noexcept {
    switch (v) {
    case EntityDistanceMode_t::eOriginToOrigin: return "eOriginToOrigin";
    case EntityDistanceMode_t::eCenterToCenter: return "eCenterToCenter";
    case EntityDistanceMode_t::eAxisToAxis: return "eAxisToAxis";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EntityEffects_t v) noexcept {
    switch (v) {
    case EntityEffects_t::EF_USE_INFINITE_AXIS_FOR_DISTANCE_COMPUTATION: return "EF_USE_INFINITE_AXIS_FOR_DISTANCE_COMPUTATION";
    case EntityEffects_t::DEPRICATED_EF_NOINTERP: return "DEPRICATED_EF_NOINTERP";
    case EntityEffects_t::EF_NOSHADOW: return "EF_NOSHADOW";
    case EntityEffects_t::EF_NODRAW: return "EF_NODRAW";
    case EntityEffects_t::EF_NORECEIVESHADOW: return "EF_NORECEIVESHADOW";
    case EntityEffects_t::EF_PARENT_ANIMATES: return "EF_PARENT_ANIMATES";
    case EntityEffects_t::EF_NODRAW_BUT_TRANSMIT: return "EF_NODRAW_BUT_TRANSMIT";
    case EntityEffects_t::EF_MAX_BITS: return "EF_MAX_BITS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EntityPlatformTypes_t v) noexcept {
    switch (v) {
    case EntityPlatformTypes_t::ENTITY_NOT_PLATFORM: return "ENTITY_NOT_PLATFORM";
    case EntityPlatformTypes_t::ENTITY_PLATFORM_PLAYER_FOLLOWS_YAW: return "ENTITY_PLATFORM_PLAYER_FOLLOWS_YAW";
    case EntityPlatformTypes_t::ENTITY_PLATFORM_PLAYER_IGNORES_YAW: return "ENTITY_PLATFORM_PLAYER_IGNORES_YAW";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EntitySubclassScope_t v) noexcept {
    switch (v) {
    case EntitySubclassScope_t::SUBCLASS_SCOPE_NONE: return "SUBCLASS_SCOPE_NONE";
    case EntitySubclassScope_t::SUBCLASS_SCOPE_COUNT: return "SUBCLASS_SCOPE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(Explosions v) noexcept {
    switch (v) {
    case Explosions::expRandom: return "expRandom";
    case Explosions::expDirected: return "expDirected";
    case Explosions::expUsePrecise: return "expUsePrecise";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ExternalAnimGraphInactiveBehavior_t v) noexcept {
    switch (v) {
    case ExternalAnimGraphInactiveBehavior_t::eNone: return "eNone";
    case ExternalAnimGraphInactiveBehavior_t::eUnbind: return "eUnbind";
    case ExternalAnimGraphInactiveBehavior_t::eUnbindAndDelete: return "eUnbindAndDelete";
    }
    return std::string_view{};
}
constexpr std::string_view Name(Fantasy_Gem_Type v) noexcept {
    switch (v) {
    case Fantasy_Gem_Type::FANTASY_GEM_TYPE_RUBY: return "FANTASY_GEM_TYPE_RUBY";
    case Fantasy_Gem_Type::FANTASY_GEM_TYPE_SAPPHIRE: return "FANTASY_GEM_TYPE_SAPPHIRE";
    case Fantasy_Gem_Type::FANTASY_GEM_TYPE_EMERALD: return "FANTASY_GEM_TYPE_EMERALD";
    }
    return std::string_view{};
}
constexpr std::string_view Name(Fantasy_Roles v) noexcept {
    switch (v) {
    case Fantasy_Roles::FANTASY_ROLE_UNDEFINED: return "FANTASY_ROLE_UNDEFINED";
    case Fantasy_Roles::FANTASY_ROLE_CORE: return "FANTASY_ROLE_CORE";
    case Fantasy_Roles::FANTASY_ROLE_SUPPORT: return "FANTASY_ROLE_SUPPORT";
    case Fantasy_Roles::FANTASY_ROLE_OFFLANE: return "FANTASY_ROLE_OFFLANE";
    case Fantasy_Roles::FANTASY_ROLE_MID: return "FANTASY_ROLE_MID";
    }
    return std::string_view{};
}
constexpr std::string_view Name(Fantasy_Scoring v) noexcept {
    switch (v) {
    case Fantasy_Scoring::FANTASY_SCORING_KILLS: return "FANTASY_SCORING_KILLS";
    case Fantasy_Scoring::FANTASY_SCORING_DEATHS: return "FANTASY_SCORING_DEATHS";
    case Fantasy_Scoring::FANTASY_SCORING_CS: return "FANTASY_SCORING_CS";
    case Fantasy_Scoring::FANTASY_SCORING_GPM: return "FANTASY_SCORING_GPM";
    case Fantasy_Scoring::FANTASY_SCORING_TOWER_KILLS: return "FANTASY_SCORING_TOWER_KILLS";
    case Fantasy_Scoring::FANTASY_SCORING_ROSHAN_KILLS: return "FANTASY_SCORING_ROSHAN_KILLS";
    case Fantasy_Scoring::FANTASY_SCORING_TEAMFIGHT_PARTICIPATION: return "FANTASY_SCORING_TEAMFIGHT_PARTICIPATION";
    case Fantasy_Scoring::FANTASY_SCORING_WARDS_PLANTED: return "FANTASY_SCORING_WARDS_PLANTED";
    case Fantasy_Scoring::FANTASY_SCORING_CAMPS_STACKED: return "FANTASY_SCORING_CAMPS_STACKED";
    case Fantasy_Scoring::FANTASY_SCORING_RUNES_GRABBED: return "FANTASY_SCORING_RUNES_GRABBED";
    case Fantasy_Scoring::FANTASY_SCORING_FIRST_BLOOD: return "FANTASY_SCORING_FIRST_BLOOD";
    case Fantasy_Scoring::FANTASY_SCORING_STUNS: return "FANTASY_SCORING_STUNS";
    case Fantasy_Scoring::FANTASY_SCORING_SMOKES_USED: return "FANTASY_SCORING_SMOKES_USED";
    case Fantasy_Scoring::FANTASY_SCORING_MADSTONE: return "FANTASY_SCORING_MADSTONE";
    case Fantasy_Scoring::FANTASY_SCORING_WATCHERS_TAKEN: return "FANTASY_SCORING_WATCHERS_TAKEN";
    case Fantasy_Scoring::FANTASY_SCORING_LOTUSES_GAINED: return "FANTASY_SCORING_LOTUSES_GAINED";
    case Fantasy_Scoring::FANTASY_SCORING_TORMENTOR_KILLS: return "FANTASY_SCORING_TORMENTOR_KILLS";
    case Fantasy_Scoring::FANTASY_SCORING_COURIER_KILLS: return "FANTASY_SCORING_COURIER_KILLS";
    case Fantasy_Scoring::FANTASY_SCORING_TYPES: return "FANTASY_SCORING_TYPES";
    case Fantasy_Scoring::FANTASY_SCORING_INVALID: return "FANTASY_SCORING_INVALID";
    }
    return std::string_view{};
}
constexpr std::string_view Name(Fantasy_Selection_Mode v) noexcept {
    switch (v) {
    case Fantasy_Selection_Mode::FANTASY_SELECTION_INVALID: return "FANTASY_SELECTION_INVALID";
    case Fantasy_Selection_Mode::FANTASY_SELECTION_LOCKED: return "FANTASY_SELECTION_LOCKED";
    case Fantasy_Selection_Mode::FANTASY_SELECTION_SHUFFLE: return "FANTASY_SELECTION_SHUFFLE";
    case Fantasy_Selection_Mode::FANTASY_SELECTION_FREE_PICK: return "FANTASY_SELECTION_FREE_PICK";
    case Fantasy_Selection_Mode::FANTASY_SELECTION_ENDED: return "FANTASY_SELECTION_ENDED";
    case Fantasy_Selection_Mode::FANTASY_SELECTION_PRE_SEASON: return "FANTASY_SELECTION_PRE_SEASON";
    case Fantasy_Selection_Mode::FANTASY_SELECTION_PRE_DRAFT: return "FANTASY_SELECTION_PRE_DRAFT";
    case Fantasy_Selection_Mode::FANTASY_SELECTION_DRAFTING: return "FANTASY_SELECTION_DRAFTING";
    case Fantasy_Selection_Mode::FANTASY_SELECTION_REGULAR_SEASON: return "FANTASY_SELECTION_REGULAR_SEASON";
    case Fantasy_Selection_Mode::FANTASY_SELECTION_CARD_BASED: return "FANTASY_SELECTION_CARD_BASED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(Fantasy_Team_Slots v) noexcept {
    switch (v) {
    case Fantasy_Team_Slots::FANTASY_SLOT_NONE: return "FANTASY_SLOT_NONE";
    case Fantasy_Team_Slots::FANTASY_SLOT_CORE: return "FANTASY_SLOT_CORE";
    case Fantasy_Team_Slots::FANTASY_SLOT_SUPPORT: return "FANTASY_SLOT_SUPPORT";
    case Fantasy_Team_Slots::FANTASY_SLOT_ANY: return "FANTASY_SLOT_ANY";
    case Fantasy_Team_Slots::FANTASY_SLOT_BENCH: return "FANTASY_SLOT_BENCH";
    }
    return std::string_view{};
}
constexpr std::string_view Name(Flags_t v) noexcept {
    switch (v) {
    case Flags_t::FL_ONGROUND: return "FL_ONGROUND";
    case Flags_t::FL_DUCKING: return "FL_DUCKING";
    case Flags_t::FL_WATERJUMP: return "FL_WATERJUMP";
    case Flags_t::FL_BOT: return "FL_BOT";
    case Flags_t::FL_FROZEN: return "FL_FROZEN";
    case Flags_t::FL_ATCONTROLS: return "FL_ATCONTROLS";
    case Flags_t::FL_CLIENT: return "FL_CLIENT";
    case Flags_t::FL_FAKECLIENT: return "FL_FAKECLIENT";
    case Flags_t::FL_FLY: return "FL_FLY";
    case Flags_t::FL_SUPPRESS_SAVE: return "FL_SUPPRESS_SAVE";
    case Flags_t::FL_IN_VEHICLE: return "FL_IN_VEHICLE";
    case Flags_t::FL_GODMODE: return "FL_GODMODE";
    case Flags_t::FL_NOTARGET: return "FL_NOTARGET";
    case Flags_t::FL_AIMTARGET: return "FL_AIMTARGET";
    case Flags_t::FL_GRENADE: return "FL_GRENADE";
    case Flags_t::FL_DONTTOUCH: return "FL_DONTTOUCH";
    case Flags_t::FL_ONFIRE: return "FL_ONFIRE";
    case Flags_t::FL_DISSOLVING: return "FL_DISSOLVING";
    case Flags_t::FL_TRANSRAGDOLL: return "FL_TRANSRAGDOLL";
    case Flags_t::FL_UNBLOCKABLE_BY_PLAYER: return "FL_UNBLOCKABLE_BY_PLAYER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ForcedCrouchState_t v) noexcept {
    switch (v) {
    case ForcedCrouchState_t::FORCEDCROUCH_NONE: return "FORCEDCROUCH_NONE";
    case ForcedCrouchState_t::FORCEDCROUCH_CROUCHED: return "FORCEDCROUCH_CROUCHED";
    case ForcedCrouchState_t::FORCEDCROUCH_UNCROUCHED: return "FORCEDCROUCH_UNCROUCHED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(FowBlockerShape_t v) noexcept {
    switch (v) {
    case FowBlockerShape_t::FOW_BLOCKER_SHAPE_RECTANGLE: return "FOW_BLOCKER_SHAPE_RECTANGLE";
    case FowBlockerShape_t::FOW_BLOCKER_SHAPE_RECTANGLE_OUTLINE: return "FOW_BLOCKER_SHAPE_RECTANGLE_OUTLINE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(FowCustomTeams_t v) noexcept {
    switch (v) {
    case FowCustomTeams_t::FOW_TEAM_NONE: return "FOW_TEAM_NONE";
    case FowCustomTeams_t::FOW_TEAM_NIGHTSTALKER: return "FOW_TEAM_NIGHTSTALKER";
    case FowCustomTeams_t::FOW_TEAM_ARENA_OF_BLOOD: return "FOW_TEAM_ARENA_OF_BLOOD";
    case FowCustomTeams_t::FOW_TEAM_TUNNEL_VISION: return "FOW_TEAM_TUNNEL_VISION";
    case FowCustomTeams_t::FOW_TEAM_WEIGHTED_PIE: return "FOW_TEAM_WEIGHTED_PIE";
    case FowCustomTeams_t::FOW_TEAM_BLOB: return "FOW_TEAM_BLOB";
    case FowCustomTeams_t::FOW_TEAM_UNUSED5: return "FOW_TEAM_UNUSED5";
    case FowCustomTeams_t::FOW_TEAM_UNUSED6: return "FOW_TEAM_UNUSED6";
    case FowCustomTeams_t::FOW_TEAM_UNUSED7: return "FOW_TEAM_UNUSED7";
    }
    return std::string_view{};
}
constexpr std::string_view Name(FuncMoverMovementSummaryFlags_t v) noexcept {
    switch (v) {
    case FuncMoverMovementSummaryFlags_t::eNone: return "eNone";
    case FuncMoverMovementSummaryFlags_t::eMovementBegin: return "eMovementBegin";
    case FuncMoverMovementSummaryFlags_t::eStopBegin: return "eStopBegin";
    case FuncMoverMovementSummaryFlags_t::eStopComplete: return "eStopComplete";
    case FuncMoverMovementSummaryFlags_t::eReversing: return "eReversing";
    case FuncMoverMovementSummaryFlags_t::eEventsDispatched: return "eEventsDispatched";
    case FuncMoverMovementSummaryFlags_t::eLoopToStart: return "eLoopToStart";
    case FuncMoverMovementSummaryFlags_t::eLoopToEnd: return "eLoopToEnd";
    case FuncMoverMovementSummaryFlags_t::eTransitionComplete: return "eTransitionComplete";
    case FuncMoverMovementSummaryFlags_t::eStoppedDuringTransition: return "eStoppedDuringTransition";
    }
    return std::string_view{};
}
constexpr std::string_view Name(FuncRotatorRotationSummaryFlags_t v) noexcept {
    switch (v) {
    case FuncRotatorRotationSummaryFlags_t::eNone: return "eNone";
    case FuncRotatorRotationSummaryFlags_t::eRotateBegin: return "eRotateBegin";
    case FuncRotatorRotationSummaryFlags_t::eEventsDispatched: return "eEventsDispatched";
    case FuncRotatorRotationSummaryFlags_t::eRotateCompleted: return "eRotateCompleted";
    case FuncRotatorRotationSummaryFlags_t::eOscillateStart: return "eOscillateStart";
    case FuncRotatorRotationSummaryFlags_t::eOscillateEnd: return "eOscillateEnd";
    case FuncRotatorRotationSummaryFlags_t::eOscillateArrived: return "eOscillateArrived";
    case FuncRotatorRotationSummaryFlags_t::eOscillateDepart: return "eOscillateDepart";
    }
    return std::string_view{};
}
constexpr std::string_view Name(GCConnectionStatus v) noexcept {
    switch (v) {
    case GCConnectionStatus::GCConnectionStatus_HAVE_SESSION: return "GCConnectionStatus_HAVE_SESSION";
    case GCConnectionStatus::GCConnectionStatus_GC_GOING_DOWN: return "GCConnectionStatus_GC_GOING_DOWN";
    case GCConnectionStatus::GCConnectionStatus_NO_SESSION: return "GCConnectionStatus_NO_SESSION";
    case GCConnectionStatus::GCConnectionStatus_NO_SESSION_IN_LOGON_QUEUE: return "GCConnectionStatus_NO_SESSION_IN_LOGON_QUEUE";
    case GCConnectionStatus::GCConnectionStatus_NO_STEAM: return "GCConnectionStatus_NO_STEAM";
    case GCConnectionStatus::GCConnectionStatus_SUSPENDED: return "GCConnectionStatus_SUSPENDED";
    case GCConnectionStatus::GCConnectionStatus_STEAM_GOING_DOWN: return "GCConnectionStatus_STEAM_GOING_DOWN";
    }
    return std::string_view{};
}
constexpr std::string_view Name(GCProtoBufMsgSrc v) noexcept {
    switch (v) {
    case GCProtoBufMsgSrc::GCProtoBufMsgSrc_Unspecified: return "GCProtoBufMsgSrc_Unspecified";
    case GCProtoBufMsgSrc::GCProtoBufMsgSrc_FromSystem: return "GCProtoBufMsgSrc_FromSystem";
    case GCProtoBufMsgSrc::GCProtoBufMsgSrc_FromSteamID: return "GCProtoBufMsgSrc_FromSteamID";
    case GCProtoBufMsgSrc::GCProtoBufMsgSrc_FromGC: return "GCProtoBufMsgSrc_FromGC";
    case GCProtoBufMsgSrc::GCProtoBufMsgSrc_ReplySystem: return "GCProtoBufMsgSrc_ReplySystem";
    case GCProtoBufMsgSrc::GCProtoBufMsgSrc_SpoofedSteamID: return "GCProtoBufMsgSrc_SpoofedSteamID";
    }
    return std::string_view{};
}
constexpr std::string_view Name(GLOBALESTATE v) noexcept {
    switch (v) {
    case GLOBALESTATE::GLOBAL_OFF: return "GLOBAL_OFF";
    case GLOBALESTATE::GLOBAL_ON: return "GLOBAL_ON";
    case GLOBALESTATE::GLOBAL_DEAD: return "GLOBAL_DEAD";
    }
    return std::string_view{};
}
constexpr std::string_view Name(GameActivity_t v) noexcept {
    switch (v) {
    case GameActivity_t::ACT_DOTA_IDLE: return "ACT_DOTA_IDLE";
    case GameActivity_t::ACT_DOTA_IDLE_RARE: return "ACT_DOTA_IDLE_RARE";
    case GameActivity_t::ACT_DOTA_RUN: return "ACT_DOTA_RUN";
    case GameActivity_t::ACT_DOTA_ATTACK: return "ACT_DOTA_ATTACK";
    case GameActivity_t::ACT_DOTA_ATTACK2: return "ACT_DOTA_ATTACK2";
    case GameActivity_t::ACT_DOTA_ATTACK_EVENT: return "ACT_DOTA_ATTACK_EVENT";
    case GameActivity_t::ACT_DOTA_DIE: return "ACT_DOTA_DIE";
    case GameActivity_t::ACT_DOTA_FLINCH: return "ACT_DOTA_FLINCH";
    case GameActivity_t::ACT_DOTA_FLAIL: return "ACT_DOTA_FLAIL";
    case GameActivity_t::ACT_DOTA_DISABLED: return "ACT_DOTA_DISABLED";
    case GameActivity_t::ACT_DOTA_CAST_ABILITY_1: return "ACT_DOTA_CAST_ABILITY_1";
    case GameActivity_t::ACT_DOTA_CAST_ABILITY_2: return "ACT_DOTA_CAST_ABILITY_2";
    case GameActivity_t::ACT_DOTA_CAST_ABILITY_3: return "ACT_DOTA_CAST_ABILITY_3";
    case GameActivity_t::ACT_DOTA_CAST_ABILITY_4: return "ACT_DOTA_CAST_ABILITY_4";
    case GameActivity_t::ACT_DOTA_CAST_ABILITY_5: return "ACT_DOTA_CAST_ABILITY_5";
    case GameActivity_t::ACT_DOTA_CAST_ABILITY_6: return "ACT_DOTA_CAST_ABILITY_6";
    case GameActivity_t::ACT_DOTA_OVERRIDE_ABILITY_1: return "ACT_DOTA_OVERRIDE_ABILITY_1";
    case GameActivity_t::ACT_DOTA_OVERRIDE_ABILITY_2: return "ACT_DOTA_OVERRIDE_ABILITY_2";
    case GameActivity_t::ACT_DOTA_OVERRIDE_ABILITY_3: return "ACT_DOTA_OVERRIDE_ABILITY_3";
    case GameActivity_t::ACT_DOTA_OVERRIDE_ABILITY_4: return "ACT_DOTA_OVERRIDE_ABILITY_4";
    case GameActivity_t::ACT_DOTA_CHANNEL_ABILITY_1: return "ACT_DOTA_CHANNEL_ABILITY_1";
    case GameActivity_t::ACT_DOTA_CHANNEL_ABILITY_2: return "ACT_DOTA_CHANNEL_ABILITY_2";
    case GameActivity_t::ACT_DOTA_CHANNEL_ABILITY_3: return "ACT_DOTA_CHANNEL_ABILITY_3";
    case GameActivity_t::ACT_DOTA_CHANNEL_ABILITY_4: return "ACT_DOTA_CHANNEL_ABILITY_4";
    case GameActivity_t::ACT_DOTA_CHANNEL_ABILITY_5: return "ACT_DOTA_CHANNEL_ABILITY_5";
    case GameActivity_t::ACT_DOTA_CHANNEL_ABILITY_6: return "ACT_DOTA_CHANNEL_ABILITY_6";
    case GameActivity_t::ACT_DOTA_CHANNEL_END_ABILITY_1: return "ACT_DOTA_CHANNEL_END_ABILITY_1";
    case GameActivity_t::ACT_DOTA_CHANNEL_END_ABILITY_2: return "ACT_DOTA_CHANNEL_END_ABILITY_2";
    case GameActivity_t::ACT_DOTA_CHANNEL_END_ABILITY_3: return "ACT_DOTA_CHANNEL_END_ABILITY_3";
    case GameActivity_t::ACT_DOTA_CHANNEL_END_ABILITY_4: return "ACT_DOTA_CHANNEL_END_ABILITY_4";
    case GameActivity_t::ACT_DOTA_CHANNEL_END_ABILITY_5: return "ACT_DOTA_CHANNEL_END_ABILITY_5";
    case GameActivity_t::ACT_DOTA_CHANNEL_END_ABILITY_6: return "ACT_DOTA_CHANNEL_END_ABILITY_6";
    case GameActivity_t::ACT_DOTA_CONSTANT_LAYER: return "ACT_DOTA_CONSTANT_LAYER";
    case GameActivity_t::ACT_DOTA_CAPTURE: return "ACT_DOTA_CAPTURE";
    case GameActivity_t::ACT_DOTA_SPAWN: return "ACT_DOTA_SPAWN";
    case GameActivity_t::ACT_DOTA_KILLTAUNT: return "ACT_DOTA_KILLTAUNT";
    case GameActivity_t::ACT_DOTA_TAUNT: return "ACT_DOTA_TAUNT";
    case GameActivity_t::ACT_DOTA_THIRST: return "ACT_DOTA_THIRST";
    case GameActivity_t::ACT_DOTA_CAST_DRAGONBREATH: return "ACT_DOTA_CAST_DRAGONBREATH";
    case GameActivity_t::ACT_DOTA_ECHO_SLAM: return "ACT_DOTA_ECHO_SLAM";
    case GameActivity_t::ACT_DOTA_CAST_ABILITY_1_END: return "ACT_DOTA_CAST_ABILITY_1_END";
    case GameActivity_t::ACT_DOTA_CAST_ABILITY_2_END: return "ACT_DOTA_CAST_ABILITY_2_END";
    case GameActivity_t::ACT_DOTA_CAST_ABILITY_3_END: return "ACT_DOTA_CAST_ABILITY_3_END";
    case GameActivity_t::ACT_DOTA_CAST_ABILITY_4_END: return "ACT_DOTA_CAST_ABILITY_4_END";
    case GameActivity_t::ACT_MIRANA_LEAP_END: return "ACT_MIRANA_LEAP_END";
    case GameActivity_t::ACT_WAVEFORM_START: return "ACT_WAVEFORM_START";
    case GameActivity_t::ACT_WAVEFORM_END: return "ACT_WAVEFORM_END";
    case GameActivity_t::ACT_DOTA_CAST_ABILITY_ROT: return "ACT_DOTA_CAST_ABILITY_ROT";
    case GameActivity_t::ACT_DOTA_DIE_SPECIAL: return "ACT_DOTA_DIE_SPECIAL";
    case GameActivity_t::ACT_DOTA_RATTLETRAP_BATTERYASSAULT: return "ACT_DOTA_RATTLETRAP_BATTERYASSAULT";
    case GameActivity_t::ACT_DOTA_RATTLETRAP_POWERCOGS: return "ACT_DOTA_RATTLETRAP_POWERCOGS";
    case GameActivity_t::ACT_DOTA_RATTLETRAP_HOOKSHOT_START: return "ACT_DOTA_RATTLETRAP_HOOKSHOT_START";
    case GameActivity_t::ACT_DOTA_RATTLETRAP_HOOKSHOT_LOOP: return "ACT_DOTA_RATTLETRAP_HOOKSHOT_LOOP";
    case GameActivity_t::ACT_DOTA_RATTLETRAP_HOOKSHOT_END: return "ACT_DOTA_RATTLETRAP_HOOKSHOT_END";
    case GameActivity_t::ACT_STORM_SPIRIT_OVERLOAD_RUN_OVERRIDE: return "ACT_STORM_SPIRIT_OVERLOAD_RUN_OVERRIDE";
    case GameActivity_t::ACT_DOTA_TINKER_REARM1: return "ACT_DOTA_TINKER_REARM1";
    case GameActivity_t::ACT_DOTA_TINKER_REARM2: return "ACT_DOTA_TINKER_REARM2";
    case GameActivity_t::ACT_DOTA_TINKER_REARM3: return "ACT_DOTA_TINKER_REARM3";
    case GameActivity_t::ACT_TINY_AVALANCHE: return "ACT_TINY_AVALANCHE";
    case GameActivity_t::ACT_TINY_TOSS: return "ACT_TINY_TOSS";
    case GameActivity_t::ACT_TINY_GROWL: return "ACT_TINY_GROWL";
    case GameActivity_t::ACT_DOTA_WEAVERBUG_ATTACH: return "ACT_DOTA_WEAVERBUG_ATTACH";
    case GameActivity_t::ACT_DOTA_CAST_WILD_AXES_END: return "ACT_DOTA_CAST_WILD_AXES_END";
    case GameActivity_t::ACT_DOTA_CAST_LIFE_BREAK_START: return "ACT_DOTA_CAST_LIFE_BREAK_START";
    case GameActivity_t::ACT_DOTA_CAST_LIFE_BREAK_END: return "ACT_DOTA_CAST_LIFE_BREAK_END";
    case GameActivity_t::ACT_DOTA_NIGHTSTALKER_TRANSITION: return "ACT_DOTA_NIGHTSTALKER_TRANSITION";
    case GameActivity_t::ACT_DOTA_LIFESTEALER_RAGE: return "ACT_DOTA_LIFESTEALER_RAGE";
    case GameActivity_t::ACT_DOTA_LIFESTEALER_OPEN_WOUNDS: return "ACT_DOTA_LIFESTEALER_OPEN_WOUNDS";
    case GameActivity_t::ACT_DOTA_SAND_KING_BURROW_IN: return "ACT_DOTA_SAND_KING_BURROW_IN";
    case GameActivity_t::ACT_DOTA_SAND_KING_BURROW_OUT: return "ACT_DOTA_SAND_KING_BURROW_OUT";
    case GameActivity_t::ACT_DOTA_EARTHSHAKER_TOTEM_ATTACK: return "ACT_DOTA_EARTHSHAKER_TOTEM_ATTACK";
    case GameActivity_t::ACT_DOTA_WHEEL_LAYER: return "ACT_DOTA_WHEEL_LAYER";
    case GameActivity_t::ACT_DOTA_ALCHEMIST_CHEMICAL_RAGE_START: return "ACT_DOTA_ALCHEMIST_CHEMICAL_RAGE_START";
    case GameActivity_t::ACT_DOTA_ALCHEMIST_CONCOCTION: return "ACT_DOTA_ALCHEMIST_CONCOCTION";
    case GameActivity_t::ACT_DOTA_JAKIRO_LIQUIDFIRE_START: return "ACT_DOTA_JAKIRO_LIQUIDFIRE_START";
    case GameActivity_t::ACT_DOTA_JAKIRO_LIQUIDFIRE_LOOP: return "ACT_DOTA_JAKIRO_LIQUIDFIRE_LOOP";
    case GameActivity_t::ACT_DOTA_LIFESTEALER_INFEST: return "ACT_DOTA_LIFESTEALER_INFEST";
    case GameActivity_t::ACT_DOTA_LIFESTEALER_INFEST_END: return "ACT_DOTA_LIFESTEALER_INFEST_END";
    case GameActivity_t::ACT_DOTA_LASSO_LOOP: return "ACT_DOTA_LASSO_LOOP";
    case GameActivity_t::ACT_DOTA_ALCHEMIST_CONCOCTION_THROW: return "ACT_DOTA_ALCHEMIST_CONCOCTION_THROW";
    case GameActivity_t::ACT_DOTA_ALCHEMIST_CHEMICAL_RAGE_END: return "ACT_DOTA_ALCHEMIST_CHEMICAL_RAGE_END";
    case GameActivity_t::ACT_DOTA_CAST_COLD_SNAP: return "ACT_DOTA_CAST_COLD_SNAP";
    case GameActivity_t::ACT_DOTA_CAST_GHOST_WALK: return "ACT_DOTA_CAST_GHOST_WALK";
    case GameActivity_t::ACT_DOTA_CAST_TORNADO: return "ACT_DOTA_CAST_TORNADO";
    case GameActivity_t::ACT_DOTA_CAST_EMP: return "ACT_DOTA_CAST_EMP";
    case GameActivity_t::ACT_DOTA_CAST_ALACRITY: return "ACT_DOTA_CAST_ALACRITY";
    case GameActivity_t::ACT_DOTA_CAST_CHAOS_METEOR: return "ACT_DOTA_CAST_CHAOS_METEOR";
    case GameActivity_t::ACT_DOTA_CAST_SUN_STRIKE: return "ACT_DOTA_CAST_SUN_STRIKE";
    case GameActivity_t::ACT_DOTA_CAST_FORGE_SPIRIT: return "ACT_DOTA_CAST_FORGE_SPIRIT";
    case GameActivity_t::ACT_DOTA_CAST_ICE_WALL: return "ACT_DOTA_CAST_ICE_WALL";
    case GameActivity_t::ACT_DOTA_CAST_DEAFENING_BLAST: return "ACT_DOTA_CAST_DEAFENING_BLAST";
    case GameActivity_t::ACT_DOTA_VICTORY: return "ACT_DOTA_VICTORY";
    case GameActivity_t::ACT_DOTA_DEFEAT: return "ACT_DOTA_DEFEAT";
    case GameActivity_t::ACT_DOTA_SPIRIT_BREAKER_CHARGE_POSE: return "ACT_DOTA_SPIRIT_BREAKER_CHARGE_POSE";
    case GameActivity_t::ACT_DOTA_SPIRIT_BREAKER_CHARGE_END: return "ACT_DOTA_SPIRIT_BREAKER_CHARGE_END";
    case GameActivity_t::ACT_DOTA_TELEPORT: return "ACT_DOTA_TELEPORT";
    case GameActivity_t::ACT_DOTA_TELEPORT_END: return "ACT_DOTA_TELEPORT_END";
    case GameActivity_t::ACT_DOTA_CAST_REFRACTION: return "ACT_DOTA_CAST_REFRACTION";
    case GameActivity_t::ACT_DOTA_CAST_ABILITY_7: return "ACT_DOTA_CAST_ABILITY_7";
    case GameActivity_t::ACT_DOTA_CANCEL_SIREN_SONG: return "ACT_DOTA_CANCEL_SIREN_SONG";
    case GameActivity_t::ACT_DOTA_CHANNEL_ABILITY_7: return "ACT_DOTA_CHANNEL_ABILITY_7";
    case GameActivity_t::ACT_DOTA_LOADOUT: return "ACT_DOTA_LOADOUT";
    case GameActivity_t::ACT_DOTA_FORCESTAFF_END: return "ACT_DOTA_FORCESTAFF_END";
    case GameActivity_t::ACT_DOTA_POOF_END: return "ACT_DOTA_POOF_END";
    case GameActivity_t::ACT_DOTA_SLARK_POUNCE: return "ACT_DOTA_SLARK_POUNCE";
    case GameActivity_t::ACT_DOTA_MAGNUS_SKEWER_START: return "ACT_DOTA_MAGNUS_SKEWER_START";
    case GameActivity_t::ACT_DOTA_MAGNUS_SKEWER_END: return "ACT_DOTA_MAGNUS_SKEWER_END";
    case GameActivity_t::ACT_DOTA_MEDUSA_STONE_GAZE: return "ACT_DOTA_MEDUSA_STONE_GAZE";
    case GameActivity_t::ACT_DOTA_RELAX_START: return "ACT_DOTA_RELAX_START";
    case GameActivity_t::ACT_DOTA_RELAX_LOOP: return "ACT_DOTA_RELAX_LOOP";
    case GameActivity_t::ACT_DOTA_RELAX_END: return "ACT_DOTA_RELAX_END";
    case GameActivity_t::ACT_DOTA_CENTAUR_STAMPEDE: return "ACT_DOTA_CENTAUR_STAMPEDE";
    case GameActivity_t::ACT_DOTA_BELLYACHE_START: return "ACT_DOTA_BELLYACHE_START";
    case GameActivity_t::ACT_DOTA_BELLYACHE_LOOP: return "ACT_DOTA_BELLYACHE_LOOP";
    case GameActivity_t::ACT_DOTA_BELLYACHE_END: return "ACT_DOTA_BELLYACHE_END";
    case GameActivity_t::ACT_DOTA_ROQUELAIRE_LAND: return "ACT_DOTA_ROQUELAIRE_LAND";
    case GameActivity_t::ACT_DOTA_ROQUELAIRE_LAND_IDLE: return "ACT_DOTA_ROQUELAIRE_LAND_IDLE";
    case GameActivity_t::ACT_DOTA_GREEVIL_CAST: return "ACT_DOTA_GREEVIL_CAST";
    case GameActivity_t::ACT_DOTA_GREEVIL_OVERRIDE_ABILITY: return "ACT_DOTA_GREEVIL_OVERRIDE_ABILITY";
    case GameActivity_t::ACT_DOTA_GREEVIL_HOOK_START: return "ACT_DOTA_GREEVIL_HOOK_START";
    case GameActivity_t::ACT_DOTA_GREEVIL_HOOK_END: return "ACT_DOTA_GREEVIL_HOOK_END";
    case GameActivity_t::ACT_DOTA_GREEVIL_BLINK_BONE: return "ACT_DOTA_GREEVIL_BLINK_BONE";
    case GameActivity_t::ACT_DOTA_IDLE_SLEEPING: return "ACT_DOTA_IDLE_SLEEPING";
    case GameActivity_t::ACT_DOTA_INTRO: return "ACT_DOTA_INTRO";
    case GameActivity_t::ACT_DOTA_GESTURE_POINT: return "ACT_DOTA_GESTURE_POINT";
    case GameActivity_t::ACT_DOTA_GESTURE_ACCENT: return "ACT_DOTA_GESTURE_ACCENT";
    case GameActivity_t::ACT_DOTA_SLEEPING_END: return "ACT_DOTA_SLEEPING_END";
    case GameActivity_t::ACT_DOTA_AMBUSH: return "ACT_DOTA_AMBUSH";
    case GameActivity_t::ACT_DOTA_ITEM_LOOK: return "ACT_DOTA_ITEM_LOOK";
    case GameActivity_t::ACT_DOTA_STARTLE: return "ACT_DOTA_STARTLE";
    case GameActivity_t::ACT_DOTA_FRUSTRATION: return "ACT_DOTA_FRUSTRATION";
    case GameActivity_t::ACT_DOTA_TELEPORT_REACT: return "ACT_DOTA_TELEPORT_REACT";
    case GameActivity_t::ACT_DOTA_TELEPORT_END_REACT: return "ACT_DOTA_TELEPORT_END_REACT";
    case GameActivity_t::ACT_DOTA_SHRUG: return "ACT_DOTA_SHRUG";
    case GameActivity_t::ACT_DOTA_RELAX_LOOP_END: return "ACT_DOTA_RELAX_LOOP_END";
    case GameActivity_t::ACT_DOTA_PRESENT_ITEM: return "ACT_DOTA_PRESENT_ITEM";
    case GameActivity_t::ACT_DOTA_IDLE_IMPATIENT: return "ACT_DOTA_IDLE_IMPATIENT";
    case GameActivity_t::ACT_DOTA_SHARPEN_WEAPON: return "ACT_DOTA_SHARPEN_WEAPON";
    case GameActivity_t::ACT_DOTA_SHARPEN_WEAPON_OUT: return "ACT_DOTA_SHARPEN_WEAPON_OUT";
    case GameActivity_t::ACT_DOTA_IDLE_SLEEPING_END: return "ACT_DOTA_IDLE_SLEEPING_END";
    case GameActivity_t::ACT_DOTA_BRIDGE_DESTROY: return "ACT_DOTA_BRIDGE_DESTROY";
    case GameActivity_t::ACT_DOTA_TAUNT_SNIPER: return "ACT_DOTA_TAUNT_SNIPER";
    case GameActivity_t::ACT_DOTA_DEATH_BY_SNIPER: return "ACT_DOTA_DEATH_BY_SNIPER";
    case GameActivity_t::ACT_DOTA_LOOK_AROUND: return "ACT_DOTA_LOOK_AROUND";
    case GameActivity_t::ACT_DOTA_CAGED_CREEP_RAGE: return "ACT_DOTA_CAGED_CREEP_RAGE";
    case GameActivity_t::ACT_DOTA_CAGED_CREEP_RAGE_OUT: return "ACT_DOTA_CAGED_CREEP_RAGE_OUT";
    case GameActivity_t::ACT_DOTA_CAGED_CREEP_SMASH: return "ACT_DOTA_CAGED_CREEP_SMASH";
    case GameActivity_t::ACT_DOTA_CAGED_CREEP_SMASH_OUT: return "ACT_DOTA_CAGED_CREEP_SMASH_OUT";
    case GameActivity_t::ACT_DOTA_IDLE_IMPATIENT_SWORD_TAP: return "ACT_DOTA_IDLE_IMPATIENT_SWORD_TAP";
    case GameActivity_t::ACT_DOTA_INTRO_LOOP: return "ACT_DOTA_INTRO_LOOP";
    case GameActivity_t::ACT_DOTA_BRIDGE_THREAT: return "ACT_DOTA_BRIDGE_THREAT";
    case GameActivity_t::ACT_DOTA_DAGON: return "ACT_DOTA_DAGON";
    case GameActivity_t::ACT_DOTA_CAST_ABILITY_2_ES_ROLL_START: return "ACT_DOTA_CAST_ABILITY_2_ES_ROLL_START";
    case GameActivity_t::ACT_DOTA_CAST_ABILITY_2_ES_ROLL: return "ACT_DOTA_CAST_ABILITY_2_ES_ROLL";
    case GameActivity_t::ACT_DOTA_CAST_ABILITY_2_ES_ROLL_END: return "ACT_DOTA_CAST_ABILITY_2_ES_ROLL_END";
    case GameActivity_t::ACT_DOTA_NIAN_PIN_START: return "ACT_DOTA_NIAN_PIN_START";
    case GameActivity_t::ACT_DOTA_NIAN_PIN_LOOP: return "ACT_DOTA_NIAN_PIN_LOOP";
    case GameActivity_t::ACT_DOTA_NIAN_PIN_END: return "ACT_DOTA_NIAN_PIN_END";
    case GameActivity_t::ACT_DOTA_LEAP_STUN: return "ACT_DOTA_LEAP_STUN";
    case GameActivity_t::ACT_DOTA_LEAP_SWIPE: return "ACT_DOTA_LEAP_SWIPE";
    case GameActivity_t::ACT_DOTA_NIAN_INTRO_LEAP: return "ACT_DOTA_NIAN_INTRO_LEAP";
    case GameActivity_t::ACT_DOTA_AREA_DENY: return "ACT_DOTA_AREA_DENY";
    case GameActivity_t::ACT_DOTA_NIAN_PIN_TO_STUN: return "ACT_DOTA_NIAN_PIN_TO_STUN";
    case GameActivity_t::ACT_DOTA_RAZE_1: return "ACT_DOTA_RAZE_1";
    case GameActivity_t::ACT_DOTA_RAZE_2: return "ACT_DOTA_RAZE_2";
    case GameActivity_t::ACT_DOTA_RAZE_3: return "ACT_DOTA_RAZE_3";
    case GameActivity_t::ACT_DOTA_UNDYING_DECAY: return "ACT_DOTA_UNDYING_DECAY";
    case GameActivity_t::ACT_DOTA_UNDYING_SOUL_RIP: return "ACT_DOTA_UNDYING_SOUL_RIP";
    case GameActivity_t::ACT_DOTA_UNDYING_TOMBSTONE: return "ACT_DOTA_UNDYING_TOMBSTONE";
    case GameActivity_t::ACT_DOTA_WHIRLING_AXES_RANGED: return "ACT_DOTA_WHIRLING_AXES_RANGED";
    case GameActivity_t::ACT_DOTA_SHALLOW_GRAVE: return "ACT_DOTA_SHALLOW_GRAVE";
    case GameActivity_t::ACT_DOTA_COLD_FEET: return "ACT_DOTA_COLD_FEET";
    case GameActivity_t::ACT_DOTA_ICE_VORTEX: return "ACT_DOTA_ICE_VORTEX";
    case GameActivity_t::ACT_DOTA_CHILLING_TOUCH: return "ACT_DOTA_CHILLING_TOUCH";
    case GameActivity_t::ACT_DOTA_ENFEEBLE: return "ACT_DOTA_ENFEEBLE";
    case GameActivity_t::ACT_DOTA_FATAL_BONDS: return "ACT_DOTA_FATAL_BONDS";
    case GameActivity_t::ACT_DOTA_MIDNIGHT_PULSE: return "ACT_DOTA_MIDNIGHT_PULSE";
    case GameActivity_t::ACT_DOTA_ANCESTRAL_SPIRIT: return "ACT_DOTA_ANCESTRAL_SPIRIT";
    case GameActivity_t::ACT_DOTA_THUNDER_STRIKE: return "ACT_DOTA_THUNDER_STRIKE";
    case GameActivity_t::ACT_DOTA_KINETIC_FIELD: return "ACT_DOTA_KINETIC_FIELD";
    case GameActivity_t::ACT_DOTA_STATIC_STORM: return "ACT_DOTA_STATIC_STORM";
    case GameActivity_t::ACT_DOTA_MINI_TAUNT: return "ACT_DOTA_MINI_TAUNT";
    case GameActivity_t::ACT_DOTA_ARCTIC_BURN_END: return "ACT_DOTA_ARCTIC_BURN_END";
    case GameActivity_t::ACT_DOTA_LOADOUT_RARE: return "ACT_DOTA_LOADOUT_RARE";
    case GameActivity_t::ACT_DOTA_SWIM: return "ACT_DOTA_SWIM";
    case GameActivity_t::ACT_DOTA_FLEE: return "ACT_DOTA_FLEE";
    case GameActivity_t::ACT_DOTA_TROT: return "ACT_DOTA_TROT";
    case GameActivity_t::ACT_DOTA_SHAKE: return "ACT_DOTA_SHAKE";
    case GameActivity_t::ACT_DOTA_SWIM_IDLE: return "ACT_DOTA_SWIM_IDLE";
    case GameActivity_t::ACT_DOTA_WAIT_IDLE: return "ACT_DOTA_WAIT_IDLE";
    case GameActivity_t::ACT_DOTA_GREET: return "ACT_DOTA_GREET";
    case GameActivity_t::ACT_DOTA_TELEPORT_COOP_START: return "ACT_DOTA_TELEPORT_COOP_START";
    case GameActivity_t::ACT_DOTA_TELEPORT_COOP_WAIT: return "ACT_DOTA_TELEPORT_COOP_WAIT";
    case GameActivity_t::ACT_DOTA_TELEPORT_COOP_END: return "ACT_DOTA_TELEPORT_COOP_END";
    case GameActivity_t::ACT_DOTA_TELEPORT_COOP_EXIT: return "ACT_DOTA_TELEPORT_COOP_EXIT";
    case GameActivity_t::ACT_DOTA_SHOPKEEPER_PET_INTERACT: return "ACT_DOTA_SHOPKEEPER_PET_INTERACT";
    case GameActivity_t::ACT_DOTA_ITEM_PICKUP: return "ACT_DOTA_ITEM_PICKUP";
    case GameActivity_t::ACT_DOTA_ITEM_DROP: return "ACT_DOTA_ITEM_DROP";
    case GameActivity_t::ACT_DOTA_CAPTURE_PET: return "ACT_DOTA_CAPTURE_PET";
    case GameActivity_t::ACT_DOTA_PET_WARD_OBSERVER: return "ACT_DOTA_PET_WARD_OBSERVER";
    case GameActivity_t::ACT_DOTA_PET_WARD_SENTRY: return "ACT_DOTA_PET_WARD_SENTRY";
    case GameActivity_t::ACT_DOTA_PET_LEVEL: return "ACT_DOTA_PET_LEVEL";
    case GameActivity_t::ACT_DOTA_CAST_BURROW_END: return "ACT_DOTA_CAST_BURROW_END";
    case GameActivity_t::ACT_DOTA_LIFESTEALER_ASSIMILATE: return "ACT_DOTA_LIFESTEALER_ASSIMILATE";
    case GameActivity_t::ACT_DOTA_LIFESTEALER_EJECT: return "ACT_DOTA_LIFESTEALER_EJECT";
    case GameActivity_t::ACT_DOTA_ATTACK_EVENT_BASH: return "ACT_DOTA_ATTACK_EVENT_BASH";
    case GameActivity_t::ACT_DOTA_CAPTURE_RARE: return "ACT_DOTA_CAPTURE_RARE";
    case GameActivity_t::ACT_DOTA_AW_MAGNETIC_FIELD: return "ACT_DOTA_AW_MAGNETIC_FIELD";
    case GameActivity_t::ACT_DOTA_CAST_GHOST_SHIP: return "ACT_DOTA_CAST_GHOST_SHIP";
    case GameActivity_t::ACT_DOTA_FXANIM: return "ACT_DOTA_FXANIM";
    case GameActivity_t::ACT_DOTA_VICTORY_START: return "ACT_DOTA_VICTORY_START";
    case GameActivity_t::ACT_DOTA_DEFEAT_START: return "ACT_DOTA_DEFEAT_START";
    case GameActivity_t::ACT_DOTA_DP_SPIRIT_SIPHON: return "ACT_DOTA_DP_SPIRIT_SIPHON";
    case GameActivity_t::ACT_DOTA_TRICKS_END: return "ACT_DOTA_TRICKS_END";
    case GameActivity_t::ACT_DOTA_ES_STONE_CALLER: return "ACT_DOTA_ES_STONE_CALLER";
    case GameActivity_t::ACT_DOTA_MK_STRIKE: return "ACT_DOTA_MK_STRIKE";
    case GameActivity_t::ACT_DOTA_VERSUS: return "ACT_DOTA_VERSUS";
    case GameActivity_t::ACT_DOTA_CAPTURE_CARD: return "ACT_DOTA_CAPTURE_CARD";
    case GameActivity_t::ACT_DOTA_MK_SPRING_SOAR: return "ACT_DOTA_MK_SPRING_SOAR";
    case GameActivity_t::ACT_DOTA_MK_SPRING_END: return "ACT_DOTA_MK_SPRING_END";
    case GameActivity_t::ACT_DOTA_MK_TREE_SOAR: return "ACT_DOTA_MK_TREE_SOAR";
    case GameActivity_t::ACT_DOTA_MK_TREE_END: return "ACT_DOTA_MK_TREE_END";
    case GameActivity_t::ACT_DOTA_MK_FUR_ARMY: return "ACT_DOTA_MK_FUR_ARMY";
    case GameActivity_t::ACT_DOTA_MK_SPRING_CAST: return "ACT_DOTA_MK_SPRING_CAST";
    case GameActivity_t::ACT_DOTA_NECRO_GHOST_SHROUD: return "ACT_DOTA_NECRO_GHOST_SHROUD";
    case GameActivity_t::ACT_DOTA_OVERRIDE_ARCANA: return "ACT_DOTA_OVERRIDE_ARCANA";
    case GameActivity_t::ACT_DOTA_SLIDE: return "ACT_DOTA_SLIDE";
    case GameActivity_t::ACT_DOTA_SLIDE_LOOP: return "ACT_DOTA_SLIDE_LOOP";
    case GameActivity_t::ACT_DOTA_GENERIC_CHANNEL_1: return "ACT_DOTA_GENERIC_CHANNEL_1";
    case GameActivity_t::ACT_DOTA_GS_SOUL_CHAIN: return "ACT_DOTA_GS_SOUL_CHAIN";
    case GameActivity_t::ACT_DOTA_GS_INK_CREATURE: return "ACT_DOTA_GS_INK_CREATURE";
    case GameActivity_t::ACT_DOTA_TRANSITION: return "ACT_DOTA_TRANSITION";
    case GameActivity_t::ACT_DOTA_BLINK_DAGGER: return "ACT_DOTA_BLINK_DAGGER";
    case GameActivity_t::ACT_DOTA_BLINK_DAGGER_END: return "ACT_DOTA_BLINK_DAGGER_END";
    case GameActivity_t::ACT_DOTA_CUSTOM_TOWER_ATTACK: return "ACT_DOTA_CUSTOM_TOWER_ATTACK";
    case GameActivity_t::ACT_DOTA_CUSTOM_TOWER_IDLE: return "ACT_DOTA_CUSTOM_TOWER_IDLE";
    case GameActivity_t::ACT_DOTA_CUSTOM_TOWER_DIE: return "ACT_DOTA_CUSTOM_TOWER_DIE";
    case GameActivity_t::ACT_DOTA_CAST_COLD_SNAP_ORB: return "ACT_DOTA_CAST_COLD_SNAP_ORB";
    case GameActivity_t::ACT_DOTA_CAST_GHOST_WALK_ORB: return "ACT_DOTA_CAST_GHOST_WALK_ORB";
    case GameActivity_t::ACT_DOTA_CAST_TORNADO_ORB: return "ACT_DOTA_CAST_TORNADO_ORB";
    case GameActivity_t::ACT_DOTA_CAST_EMP_ORB: return "ACT_DOTA_CAST_EMP_ORB";
    case GameActivity_t::ACT_DOTA_CAST_ALACRITY_ORB: return "ACT_DOTA_CAST_ALACRITY_ORB";
    case GameActivity_t::ACT_DOTA_CAST_CHAOS_METEOR_ORB: return "ACT_DOTA_CAST_CHAOS_METEOR_ORB";
    case GameActivity_t::ACT_DOTA_CAST_SUN_STRIKE_ORB: return "ACT_DOTA_CAST_SUN_STRIKE_ORB";
    case GameActivity_t::ACT_DOTA_CAST_FORGE_SPIRIT_ORB: return "ACT_DOTA_CAST_FORGE_SPIRIT_ORB";
    case GameActivity_t::ACT_DOTA_CAST_ICE_WALL_ORB: return "ACT_DOTA_CAST_ICE_WALL_ORB";
    case GameActivity_t::ACT_DOTA_CAST_DEAFENING_BLAST_ORB: return "ACT_DOTA_CAST_DEAFENING_BLAST_ORB";
    case GameActivity_t::ACT_DOTA_NOTICE: return "ACT_DOTA_NOTICE";
    case GameActivity_t::ACT_DOTA_CAST_ABILITY_2_ALLY: return "ACT_DOTA_CAST_ABILITY_2_ALLY";
    case GameActivity_t::ACT_DOTA_SHUFFLE_L: return "ACT_DOTA_SHUFFLE_L";
    case GameActivity_t::ACT_DOTA_SHUFFLE_R: return "ACT_DOTA_SHUFFLE_R";
    case GameActivity_t::ACT_DOTA_OVERRIDE_LOADOUT: return "ACT_DOTA_OVERRIDE_LOADOUT";
    case GameActivity_t::ACT_DOTA_TAUNT_SPECIAL: return "ACT_DOTA_TAUNT_SPECIAL";
    case GameActivity_t::ACT_DOTA_TELEPORT_START: return "ACT_DOTA_TELEPORT_START";
    case GameActivity_t::ACT_DOTA_GENERIC_CHANNEL_1_START: return "ACT_DOTA_GENERIC_CHANNEL_1_START";
    case GameActivity_t::ACT_DOTA_CUSTOM_TOWER_IDLE_RARE: return "ACT_DOTA_CUSTOM_TOWER_IDLE_RARE";
    case GameActivity_t::ACT_DOTA_CUSTOM_TOWER_TAUNT: return "ACT_DOTA_CUSTOM_TOWER_TAUNT";
    case GameActivity_t::ACT_DOTA_CUSTOM_TOWER_HIGH_FIVE: return "ACT_DOTA_CUSTOM_TOWER_HIGH_FIVE";
    case GameActivity_t::ACT_DOTA_ATTACK_SPECIAL: return "ACT_DOTA_ATTACK_SPECIAL";
    case GameActivity_t::ACT_DOTA_TRANSITION_IDLE: return "ACT_DOTA_TRANSITION_IDLE";
    case GameActivity_t::ACT_DOTA_PIERCE_THE_VEIL: return "ACT_DOTA_PIERCE_THE_VEIL";
    case GameActivity_t::ACT_DOTA_RUN_RARE: return "ACT_DOTA_RUN_RARE";
    case GameActivity_t::ACT_DOTA_VIPER_DIVE: return "ACT_DOTA_VIPER_DIVE";
    case GameActivity_t::ACT_DOTA_VIPER_DIVE_END: return "ACT_DOTA_VIPER_DIVE_END";
    case GameActivity_t::ACT_DOTA_MK_STRIKE_END: return "ACT_DOTA_MK_STRIKE_END";
    case GameActivity_t::ACT_DOTA_SHADOW_VAULT: return "ACT_DOTA_SHADOW_VAULT";
    case GameActivity_t::ACT_DOTA_KEZ_KATANA_ULT_START: return "ACT_DOTA_KEZ_KATANA_ULT_START";
    case GameActivity_t::ACT_DOTA_KEZ_KATANA_ULT_CHAIN_A: return "ACT_DOTA_KEZ_KATANA_ULT_CHAIN_A";
    case GameActivity_t::ACT_DOTA_KEZ_KATANA_ULT_CHAIN_B: return "ACT_DOTA_KEZ_KATANA_ULT_CHAIN_B";
    case GameActivity_t::ACT_DOTA_KEZ_KATANA_ULT_END: return "ACT_DOTA_KEZ_KATANA_ULT_END";
    case GameActivity_t::ACT_DOTA_KEZ_KATANA_IMPALE: return "ACT_DOTA_KEZ_KATANA_IMPALE";
    case GameActivity_t::ACT_DOTA_KEZ_KATANA_IMPALE_FAST: return "ACT_DOTA_KEZ_KATANA_IMPALE_FAST";
    case GameActivity_t::ACT_DOTA_UNICYCLE: return "ACT_DOTA_UNICYCLE";
    case GameActivity_t::ACT_DOTA_UNICYCLE_END: return "ACT_DOTA_UNICYCLE_END";
    case GameActivity_t::ACT_DOTA_LARGO_ULT_STRUM_SUCCESS: return "ACT_DOTA_LARGO_ULT_STRUM_SUCCESS";
    case GameActivity_t::ACT_DOTA_LARGO_ULT_STRUM_FAIL: return "ACT_DOTA_LARGO_ULT_STRUM_FAIL";
    case GameActivity_t::ACT_DOTA_MVP_SCREEN: return "ACT_DOTA_MVP_SCREEN";
    case GameActivity_t::ACT_DOTA_LARGO_ULT_TOGGLE_ON: return "ACT_DOTA_LARGO_ULT_TOGGLE_ON";
    case GameActivity_t::ACT_DOTA_LARGO_ULT_TOGGLE_OFF: return "ACT_DOTA_LARGO_ULT_TOGGLE_OFF";
    }
    return std::string_view{};
}
constexpr std::string_view Name(GameAnimEventIndex_t v) noexcept {
    switch (v) {
    case GameAnimEventIndex_t::AE_EMPTY: return "AE_EMPTY";
    case GameAnimEventIndex_t::AE_STATE_CHANGE_IN_PROGRESS: return "AE_STATE_CHANGE_IN_PROGRESS";
    case GameAnimEventIndex_t::AE_CL_PLAYSOUND: return "AE_CL_PLAYSOUND";
    case GameAnimEventIndex_t::AE_CL_PLAYSOUND_ATTACHMENT: return "AE_CL_PLAYSOUND_ATTACHMENT";
    case GameAnimEventIndex_t::AE_CL_PLAYSOUND_POSITION: return "AE_CL_PLAYSOUND_POSITION";
    case GameAnimEventIndex_t::AE_SV_PLAYSOUND: return "AE_SV_PLAYSOUND";
    case GameAnimEventIndex_t::AE_CL_STOPSOUND: return "AE_CL_STOPSOUND";
    case GameAnimEventIndex_t::AE_CL_PLAYSOUND_LOOPING: return "AE_CL_PLAYSOUND_LOOPING";
    case GameAnimEventIndex_t::AE_CL_CREATE_PARTICLE_EFFECT: return "AE_CL_CREATE_PARTICLE_EFFECT";
    case GameAnimEventIndex_t::AE_CL_STOP_PARTICLE_EFFECT: return "AE_CL_STOP_PARTICLE_EFFECT";
    case GameAnimEventIndex_t::AE_CL_CREATE_PARTICLE_EFFECT_CFG: return "AE_CL_CREATE_PARTICLE_EFFECT_CFG";
    case GameAnimEventIndex_t::AE_SV_CREATE_PARTICLE_EFFECT_CFG: return "AE_SV_CREATE_PARTICLE_EFFECT_CFG";
    case GameAnimEventIndex_t::AE_SV_STOP_PARTICLE_EFFECT: return "AE_SV_STOP_PARTICLE_EFFECT";
    case GameAnimEventIndex_t::AE_FOOTSTEP: return "AE_FOOTSTEP";
    case GameAnimEventIndex_t::AE_CL_STOP_RAGDOLL_CONTROL: return "AE_CL_STOP_RAGDOLL_CONTROL";
    case GameAnimEventIndex_t::AE_BODYGROUP_SET_VALUE: return "AE_BODYGROUP_SET_VALUE";
    case GameAnimEventIndex_t::AE_WEAPON_PERFORM_ATTACK: return "AE_WEAPON_PERFORM_ATTACK";
    case GameAnimEventIndex_t::AE_FIRE_INPUT: return "AE_FIRE_INPUT";
    case GameAnimEventIndex_t::AE_CL_CLOTH_ATTR: return "AE_CL_CLOTH_ATTR";
    case GameAnimEventIndex_t::AE_CL_CLOTH_GROUND_OFFSET: return "AE_CL_CLOTH_GROUND_OFFSET";
    case GameAnimEventIndex_t::AE_CL_CLOTH_STIFFEN: return "AE_CL_CLOTH_STIFFEN";
    case GameAnimEventIndex_t::AE_CL_CLOTH_EFFECT: return "AE_CL_CLOTH_EFFECT";
    case GameAnimEventIndex_t::AE_CL_CREATE_ANIM_SCOPE_PROP: return "AE_CL_CREATE_ANIM_SCOPE_PROP";
    case GameAnimEventIndex_t::AE_SV_IKLOCK: return "AE_SV_IKLOCK";
    case GameAnimEventIndex_t::AE_PULSE_GRAPH: return "AE_PULSE_GRAPH";
    case GameAnimEventIndex_t::AE_DISABLE_PLATFORM: return "AE_DISABLE_PLATFORM";
    case GameAnimEventIndex_t::AE_ENABLE_PLATFORM_PLAYER_FOLLOWS_YAW: return "AE_ENABLE_PLATFORM_PLAYER_FOLLOWS_YAW";
    case GameAnimEventIndex_t::AE_ENABLE_PLATFORM_PLAYER_IGNORES_YAW: return "AE_ENABLE_PLATFORM_PLAYER_IGNORES_YAW";
    case GameAnimEventIndex_t::AE_DESTRUCTIBLE_PART_DESTROY: return "AE_DESTRUCTIBLE_PART_DESTROY";
    case GameAnimEventIndex_t::AE_VEHICLE_ENTER_FINISHED: return "AE_VEHICLE_ENTER_FINISHED";
    case GameAnimEventIndex_t::AE_VEHICLE_EXIT_FINISHED: return "AE_VEHICLE_EXIT_FINISHED";
    case GameAnimEventIndex_t::AE_SCRIPT_FIRE_EVENT_01: return "AE_SCRIPT_FIRE_EVENT_01";
    case GameAnimEventIndex_t::AE_SCRIPT_FIRE_EVENT_02: return "AE_SCRIPT_FIRE_EVENT_02";
    case GameAnimEventIndex_t::AE_SCRIPT_FIRE_EVENT_03: return "AE_SCRIPT_FIRE_EVENT_03";
    case GameAnimEventIndex_t::AE_SCRIPT_FIRE_EVENT_04: return "AE_SCRIPT_FIRE_EVENT_04";
    case GameAnimEventIndex_t::AE_SCRIPT_FIRE_EVENT_05: return "AE_SCRIPT_FIRE_EVENT_05";
    case GameAnimEventIndex_t::AE_SCRIPT_FIRE_EVENT_06: return "AE_SCRIPT_FIRE_EVENT_06";
    case GameAnimEventIndex_t::AE_SCRIPT_FIRE_EVENT_07: return "AE_SCRIPT_FIRE_EVENT_07";
    case GameAnimEventIndex_t::AE_SCRIPT_FIRE_EVENT_08: return "AE_SCRIPT_FIRE_EVENT_08";
    case GameAnimEventIndex_t::AE_SCRIPT_FIRE_EVENT_09: return "AE_SCRIPT_FIRE_EVENT_09";
    case GameAnimEventIndex_t::AE_SCRIPT_FIRE_EVENT_10: return "AE_SCRIPT_FIRE_EVENT_10";
    case GameAnimEventIndex_t::AE_CL_SUPPRESS_EVENTS_WITH_TAG: return "AE_CL_SUPPRESS_EVENTS_WITH_TAG";
    case GameAnimEventIndex_t::AE_CL_HIDE_PARTICLE_EFFECT: return "AE_CL_HIDE_PARTICLE_EFFECT";
    case GameAnimEventIndex_t::AE_CL_SHOW_PARTICLE_EFFECT: return "AE_CL_SHOW_PARTICLE_EFFECT";
    case GameAnimEventIndex_t::AE_CL_ADD_PARTICLE_EFFECT_CP: return "AE_CL_ADD_PARTICLE_EFFECT_CP";
    case GameAnimEventIndex_t::AE_CL_SPEECH: return "AE_CL_SPEECH";
    case GameAnimEventIndex_t::AE_CL_PANORAMA_EVENT: return "AE_CL_PANORAMA_EVENT";
    case GameAnimEventIndex_t::AE_CL_DOTA_PLAY_STATUS_EFFECT: return "AE_CL_DOTA_PLAY_STATUS_EFFECT";
    case GameAnimEventIndex_t::AE_CL_DOTA_STOP_STATUS_EFFECT: return "AE_CL_DOTA_STOP_STATUS_EFFECT";
    case GameAnimEventIndex_t::AE_CL_DOTA_NPC_CREATE_PARTICLE_EFFECT: return "AE_CL_DOTA_NPC_CREATE_PARTICLE_EFFECT";
    case GameAnimEventIndex_t::AE_CL_DOTA_RUBICK_ARCANA_CREATE_PARTICLE_EFFECT: return "AE_CL_DOTA_RUBICK_ARCANA_CREATE_PARTICLE_EFFECT";
    case GameAnimEventIndex_t::AE_DOTA_PET_ITEM_PICKUP: return "AE_DOTA_PET_ITEM_PICKUP";
    case GameAnimEventIndex_t::AE_DOTA_PET_ITEM_DROP: return "AE_DOTA_PET_ITEM_DROP";
    case GameAnimEventIndex_t::AE_DOTA_SUPPRESS_CONSTANT_LAYER: return "AE_DOTA_SUPPRESS_CONSTANT_LAYER";
    case GameAnimEventIndex_t::AE_DOTA_PLAY_SOUND_ATTACK_SPECIAL: return "AE_DOTA_PLAY_SOUND_ATTACK_SPECIAL";
    case GameAnimEventIndex_t::AE_DOTA_CREATE_CLINKZ_ATTACK: return "AE_DOTA_CREATE_CLINKZ_ATTACK";
    case GameAnimEventIndex_t::AE_DOTA_PLAY_SOUND_ATTACK_BACKSTAB: return "AE_DOTA_PLAY_SOUND_ATTACK_BACKSTAB";
    case GameAnimEventIndex_t::AE_DOTA_DIE_PHANTOM_DEATH_PARTICLES: return "AE_DOTA_DIE_PHANTOM_DEATH_PARTICLES";
    case GameAnimEventIndex_t::AE_DOTA_SWITCH_ATTACK_COMBO: return "AE_DOTA_SWITCH_ATTACK_COMBO";
    case GameAnimEventIndex_t::AE_CL_ENABLE_BODYGROUP: return "AE_CL_ENABLE_BODYGROUP";
    case GameAnimEventIndex_t::AE_CL_DISABLE_BODYGROUP: return "AE_CL_DISABLE_BODYGROUP";
    case GameAnimEventIndex_t::AE_COUNT: return "AE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(HeroPickType v) noexcept {
    switch (v) {
    case HeroPickType::HERO_PICK: return "HERO_PICK";
    case HeroPickType::HERO_BAN: return "HERO_BAN";
    }
    return std::string_view{};
}
constexpr std::string_view Name(HierarchyType_t v) noexcept {
    switch (v) {
    case HierarchyType_t::HIERARCHY_NONE: return "HIERARCHY_NONE";
    case HierarchyType_t::HIERARCHY_BONE_MERGE: return "HIERARCHY_BONE_MERGE";
    case HierarchyType_t::HIERARCHY_ATTACHMENT: return "HIERARCHY_ATTACHMENT";
    case HierarchyType_t::HIERARCHY_ABSORIGIN: return "HIERARCHY_ABSORIGIN";
    case HierarchyType_t::HIERARCHY_BONE: return "HIERARCHY_BONE";
    case HierarchyType_t::HIERARCHY_TYPE_COUNT: return "HIERARCHY_TYPE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(HitGroup_t v) noexcept {
    switch (v) {
    case HitGroup_t::HITGROUP_INVALID: return "HITGROUP_INVALID";
    case HitGroup_t::HITGROUP_GENERIC: return "HITGROUP_GENERIC";
    case HitGroup_t::HITGROUP_HEAD: return "HITGROUP_HEAD";
    case HitGroup_t::HITGROUP_CHEST: return "HITGROUP_CHEST";
    case HitGroup_t::HITGROUP_STOMACH: return "HITGROUP_STOMACH";
    case HitGroup_t::HITGROUP_LEFTARM: return "HITGROUP_LEFTARM";
    case HitGroup_t::HITGROUP_RIGHTARM: return "HITGROUP_RIGHTARM";
    case HitGroup_t::HITGROUP_LEFTLEG: return "HITGROUP_LEFTLEG";
    case HitGroup_t::HITGROUP_RIGHTLEG: return "HITGROUP_RIGHTLEG";
    case HitGroup_t::HITGROUP_NECK: return "HITGROUP_NECK";
    case HitGroup_t::HITGROUP_UNUSED: return "HITGROUP_UNUSED";
    case HitGroup_t::HITGROUP_GEAR: return "HITGROUP_GEAR";
    case HitGroup_t::HITGROUP_SPECIAL: return "HITGROUP_SPECIAL";
    case HitGroup_t::HITGROUP_COUNT: return "HITGROUP_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(HoverPoseFlags_t v) noexcept {
    switch (v) {
    case HoverPoseFlags_t::eNone: return "eNone";
    case HoverPoseFlags_t::ePosition: return "ePosition";
    case HoverPoseFlags_t::eAngles: return "eAngles";
    }
    return std::string_view{};
}
constexpr std::string_view Name(Hull_t v) noexcept {
    switch (v) {
    case Hull_t::HULL_HUMAN: return "HULL_HUMAN";
    case Hull_t::HULL_SMALL_CENTERED: return "HULL_SMALL_CENTERED";
    case Hull_t::HULL_WIDE_HUMAN: return "HULL_WIDE_HUMAN";
    case Hull_t::HULL_TINY: return "HULL_TINY";
    case Hull_t::HULL_MEDIUM: return "HULL_MEDIUM";
    case Hull_t::HULL_TINY_CENTERED: return "HULL_TINY_CENTERED";
    case Hull_t::HULL_LARGE: return "HULL_LARGE";
    case Hull_t::HULL_LARGE_CENTERED: return "HULL_LARGE_CENTERED";
    case Hull_t::HULL_MEDIUM_TALL: return "HULL_MEDIUM_TALL";
    case Hull_t::HULL_SMALL: return "HULL_SMALL";
    case Hull_t::NUM_HULLS: return "NUM_HULLS";
    case Hull_t::HULL_NONE: return "HULL_NONE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(IChoreoServices_ChoreoState_t v) noexcept {
    switch (v) {
    case IChoreoServices_ChoreoState_t::STATE_PRE_SCRIPT: return "STATE_PRE_SCRIPT";
    case IChoreoServices_ChoreoState_t::STATE_WAIT_FOR_SCRIPT: return "STATE_WAIT_FOR_SCRIPT";
    case IChoreoServices_ChoreoState_t::STATE_WALK_TO_MARK: return "STATE_WALK_TO_MARK";
    case IChoreoServices_ChoreoState_t::STATE_SYNCHRONIZE_SCRIPT: return "STATE_SYNCHRONIZE_SCRIPT";
    case IChoreoServices_ChoreoState_t::STATE_PLAY_SCRIPT: return "STATE_PLAY_SCRIPT";
    case IChoreoServices_ChoreoState_t::STATE_PLAY_SCRIPT_POST_IDLE: return "STATE_PLAY_SCRIPT_POST_IDLE";
    case IChoreoServices_ChoreoState_t::STATE_PLAY_SCRIPT_POST_IDLE_DONE: return "STATE_PLAY_SCRIPT_POST_IDLE_DONE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(IChoreoServices_ScriptState_t v) noexcept {
    switch (v) {
    case IChoreoServices_ScriptState_t::SCRIPT_PLAYING: return "SCRIPT_PLAYING";
    case IChoreoServices_ScriptState_t::SCRIPT_WAIT: return "SCRIPT_WAIT";
    case IChoreoServices_ScriptState_t::SCRIPT_POST_IDLE: return "SCRIPT_POST_IDLE";
    case IChoreoServices_ScriptState_t::SCRIPT_CLEANUP: return "SCRIPT_CLEANUP";
    case IChoreoServices_ScriptState_t::SCRIPT_MOVE_TO_MARK: return "SCRIPT_MOVE_TO_MARK";
    }
    return std::string_view{};
}
constexpr std::string_view Name(INavObstacle_NavObstacleType_t v) noexcept {
    switch (v) {
    case INavObstacle_NavObstacleType_t::NAV_OBSTACLE_TYPE_INVALID: return "NAV_OBSTACLE_TYPE_INVALID";
    case INavObstacle_NavObstacleType_t::NAV_OBSTACLE_TYPE_NONE: return "NAV_OBSTACLE_TYPE_NONE";
    case INavObstacle_NavObstacleType_t::NAV_OBSTACLE_TYPE_AVOID: return "NAV_OBSTACLE_TYPE_AVOID";
    case INavObstacle_NavObstacleType_t::NAV_OBSTACLE_TYPE_CONN: return "NAV_OBSTACLE_TYPE_CONN";
    case INavObstacle_NavObstacleType_t::NAV_OBSTACLE_TYPE_BLOCK: return "NAV_OBSTACLE_TYPE_BLOCK";
    case INavObstacle_NavObstacleType_t::NAV_OBSTACLE_TYPE_PERMANENT_BLOCK: return "NAV_OBSTACLE_TYPE_PERMANENT_BLOCK";
    }
    return std::string_view{};
}
constexpr std::string_view Name(INextBotBody_PostureType v) noexcept {
    switch (v) {
    case INextBotBody_PostureType::STAND: return "STAND";
    case INextBotBody_PostureType::CROUCH: return "CROUCH";
    case INextBotBody_PostureType::SIT: return "SIT";
    case INextBotBody_PostureType::CRAWL: return "CRAWL";
    case INextBotBody_PostureType::LIE: return "LIE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(InputBitMask_t v) noexcept {
    switch (v) {
    case InputBitMask_t::IN_NONE: return "IN_NONE";
    case InputBitMask_t::IN_ATTACK: return "IN_ATTACK";
    case InputBitMask_t::IN_JUMP: return "IN_JUMP";
    case InputBitMask_t::IN_DUCK: return "IN_DUCK";
    case InputBitMask_t::IN_FORWARD: return "IN_FORWARD";
    case InputBitMask_t::IN_BACK: return "IN_BACK";
    case InputBitMask_t::IN_USE: return "IN_USE";
    case InputBitMask_t::IN_TURNLEFT: return "IN_TURNLEFT";
    case InputBitMask_t::IN_TURNRIGHT: return "IN_TURNRIGHT";
    case InputBitMask_t::IN_MOVELEFT: return "IN_MOVELEFT";
    case InputBitMask_t::IN_MOVERIGHT: return "IN_MOVERIGHT";
    case InputBitMask_t::IN_ATTACK2: return "IN_ATTACK2";
    case InputBitMask_t::IN_RELOAD: return "IN_RELOAD";
    case InputBitMask_t::IN_SPEED: return "IN_SPEED";
    case InputBitMask_t::IN_JOYAUTOSPRINT: return "IN_JOYAUTOSPRINT";
    case InputBitMask_t::IN_FIRST_MOD_SPECIFIC_BIT: return "IN_FIRST_MOD_SPECIFIC_BIT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ItemFlagTypes_t v) noexcept {
    switch (v) {
    case ItemFlagTypes_t::ITEM_FLAG_NONE: return "ITEM_FLAG_NONE";
    case ItemFlagTypes_t::ITEM_FLAG_CAN_SELECT_WITHOUT_AMMO: return "ITEM_FLAG_CAN_SELECT_WITHOUT_AMMO";
    case ItemFlagTypes_t::ITEM_FLAG_NOAUTORELOAD: return "ITEM_FLAG_NOAUTORELOAD";
    case ItemFlagTypes_t::ITEM_FLAG_NOAUTOSWITCHEMPTY: return "ITEM_FLAG_NOAUTOSWITCHEMPTY";
    case ItemFlagTypes_t::ITEM_FLAG_LIMITINWORLD: return "ITEM_FLAG_LIMITINWORLD";
    case ItemFlagTypes_t::ITEM_FLAG_EXHAUSTIBLE: return "ITEM_FLAG_EXHAUSTIBLE";
    case ItemFlagTypes_t::ITEM_FLAG_DOHITLOCATIONDMG: return "ITEM_FLAG_DOHITLOCATIONDMG";
    case ItemFlagTypes_t::ITEM_FLAG_NOAMMOPICKUPS: return "ITEM_FLAG_NOAMMOPICKUPS";
    case ItemFlagTypes_t::ITEM_FLAG_NOITEMPICKUP: return "ITEM_FLAG_NOITEMPICKUP";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ItemQuality_t v) noexcept {
    switch (v) {
    case ItemQuality_t::DOTA_ITEM_QUALITY_CONSUMABLE: return "DOTA_ITEM_QUALITY_CONSUMABLE";
    case ItemQuality_t::DOTA_ITEM_QUALITY_PLAIN: return "DOTA_ITEM_QUALITY_PLAIN";
    case ItemQuality_t::DOTA_ITEM_QUALITY_COMMON: return "DOTA_ITEM_QUALITY_COMMON";
    case ItemQuality_t::DOTA_ITEM_QUALITY_RARE: return "DOTA_ITEM_QUALITY_RARE";
    case ItemQuality_t::DOTA_ITEM_QUALITY_EPIC: return "DOTA_ITEM_QUALITY_EPIC";
    case ItemQuality_t::DOTA_ITEM_QUALITY_ARTIFACT: return "DOTA_ITEM_QUALITY_ARTIFACT";
    case ItemQuality_t::DOTA_ITEM_QUALITY_SECRET_SHOP: return "DOTA_ITEM_QUALITY_SECRET_SHOP";
    case ItemQuality_t::NUM_ITEM_QUALITY_LEVELS: return "NUM_ITEM_QUALITY_LEVELS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(LatchDirtyPermission_t v) noexcept {
    switch (v) {
    case LatchDirtyPermission_t::LATCH_DIRTY_DISALLOW: return "LATCH_DIRTY_DISALLOW";
    case LatchDirtyPermission_t::LATCH_DIRTY_SERVER_CONTROLLED: return "LATCH_DIRTY_SERVER_CONTROLLED";
    case LatchDirtyPermission_t::LATCH_DIRTY_CLIENT_SIMULATED: return "LATCH_DIRTY_CLIENT_SIMULATED";
    case LatchDirtyPermission_t::LATCH_DIRTY_PREDICTION: return "LATCH_DIRTY_PREDICTION";
    case LatchDirtyPermission_t::LATCH_DIRTY_FRAMESIMULATE: return "LATCH_DIRTY_FRAMESIMULATE";
    case LatchDirtyPermission_t::LATCH_DIRTY_PARTICLE_SIMULATE: return "LATCH_DIRTY_PARTICLE_SIMULATE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(LessonPanelLayoutFileTypes_t v) noexcept {
    switch (v) {
    case LessonPanelLayoutFileTypes_t::LAYOUT_HAND_DEFAULT: return "LAYOUT_HAND_DEFAULT";
    case LessonPanelLayoutFileTypes_t::LAYOUT_WORLD_DEFAULT: return "LAYOUT_WORLD_DEFAULT";
    case LessonPanelLayoutFileTypes_t::LAYOUT_CUSTOM: return "LAYOUT_CUSTOM";
    }
    return std::string_view{};
}
constexpr std::string_view Name(LifeState_t v) noexcept {
    switch (v) {
    case LifeState_t::LIFE_ALIVE: return "LIFE_ALIVE";
    case LifeState_t::LIFE_DYING: return "LIFE_DYING";
    case LifeState_t::LIFE_DEAD: return "LIFE_DEAD";
    case LifeState_t::LIFE_RESPAWNABLE: return "LIFE_RESPAWNABLE";
    case LifeState_t::LIFE_RESPAWNING: return "LIFE_RESPAWNING";
    case LifeState_t::NUM_LIFESTATES: return "NUM_LIFESTATES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(LobbyDotaPauseSetting v) noexcept {
    switch (v) {
    case LobbyDotaPauseSetting::LobbyDotaPauseSetting_Unlimited: return "LobbyDotaPauseSetting_Unlimited";
    case LobbyDotaPauseSetting::LobbyDotaPauseSetting_Limited: return "LobbyDotaPauseSetting_Limited";
    case LobbyDotaPauseSetting::LobbyDotaPauseSetting_Disabled: return "LobbyDotaPauseSetting_Disabled";
    }
    return std::string_view{};
}
constexpr std::string_view Name(LobbyDotaTVDelay v) noexcept {
    switch (v) {
    case LobbyDotaTVDelay::LobbyDotaTV_10: return "LobbyDotaTV_10";
    case LobbyDotaTVDelay::LobbyDotaTV_60: return "LobbyDotaTV_60";
    case LobbyDotaTVDelay::LobbyDotaTV_120: return "LobbyDotaTV_120";
    case LobbyDotaTVDelay::LobbyDotaTV_300: return "LobbyDotaTV_300";
    case LobbyDotaTVDelay::LobbyDotaTV_900: return "LobbyDotaTV_900";
    }
    return std::string_view{};
}
constexpr std::string_view Name(LuaModifierType v) noexcept {
    switch (v) {
    case LuaModifierType::LUA_MODIFIER_MOTION_NONE: return "LUA_MODIFIER_MOTION_NONE";
    case LuaModifierType::LUA_MODIFIER_MOTION_HORIZONTAL: return "LUA_MODIFIER_MOTION_HORIZONTAL";
    case LuaModifierType::LUA_MODIFIER_MOTION_VERTICAL: return "LUA_MODIFIER_MOTION_VERTICAL";
    case LuaModifierType::LUA_MODIFIER_MOTION_BOTH: return "LUA_MODIFIER_MOTION_BOTH";
    case LuaModifierType::LUA_MODIFIER_INVALID: return "LUA_MODIFIER_INVALID";
    }
    return std::string_view{};
}
constexpr std::string_view Name(MatchLanguages v) noexcept {
    switch (v) {
    case MatchLanguages::MATCH_LANGUAGE_INVALID: return "MATCH_LANGUAGE_INVALID";
    case MatchLanguages::MATCH_LANGUAGE_ENGLISH: return "MATCH_LANGUAGE_ENGLISH";
    case MatchLanguages::MATCH_LANGUAGE_RUSSIAN: return "MATCH_LANGUAGE_RUSSIAN";
    case MatchLanguages::MATCH_LANGUAGE_CHINESE: return "MATCH_LANGUAGE_CHINESE";
    case MatchLanguages::MATCH_LANGUAGE_KOREAN: return "MATCH_LANGUAGE_KOREAN";
    case MatchLanguages::MATCH_LANGUAGE_SPANISH: return "MATCH_LANGUAGE_SPANISH";
    case MatchLanguages::MATCH_LANGUAGE_PORTUGUESE: return "MATCH_LANGUAGE_PORTUGUESE";
    case MatchLanguages::MATCH_LANGUAGE_ENGLISH2: return "MATCH_LANGUAGE_ENGLISH2";
    }
    return std::string_view{};
}
constexpr std::string_view Name(MatchType v) noexcept {
    switch (v) {
    case MatchType::MATCH_TYPE_CASUAL: return "MATCH_TYPE_CASUAL";
    case MatchType::MATCH_TYPE_COOP_BOTS: return "MATCH_TYPE_COOP_BOTS";
    case MatchType::MATCH_TYPE_COMPETITIVE: return "MATCH_TYPE_COMPETITIVE";
    case MatchType::MATCH_TYPE_WEEKEND_TOURNEY: return "MATCH_TYPE_WEEKEND_TOURNEY";
    case MatchType::MATCH_TYPE_EVENT: return "MATCH_TYPE_EVENT";
    case MatchType::MATCH_TYPE_COACHES_CHALLENGE: return "MATCH_TYPE_COACHES_CHALLENGE";
    case MatchType::MATCH_TYPE_NEW_PLAYER_POOL: return "MATCH_TYPE_NEW_PLAYER_POOL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(Materials v) noexcept {
    switch (v) {
    case Materials::matGlass: return "matGlass";
    case Materials::matWood: return "matWood";
    case Materials::matMetal: return "matMetal";
    case Materials::matFlesh: return "matFlesh";
    case Materials::matCinderBlock: return "matCinderBlock";
    case Materials::matCeilingTile: return "matCeilingTile";
    case Materials::matComputer: return "matComputer";
    case Materials::matUnbreakableGlass: return "matUnbreakableGlass";
    case Materials::matRocks: return "matRocks";
    case Materials::matWeb: return "matWeb";
    case Materials::matNone: return "matNone";
    case Materials::matLastMaterial: return "matLastMaterial";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ModifyDamageReturn_t v) noexcept {
    switch (v) {
    case ModifyDamageReturn_t::CONTINUE_TO_APPLY_DAMAGE: return "CONTINUE_TO_APPLY_DAMAGE";
    case ModifyDamageReturn_t::ABORT_DO_NOT_APPLY_DAMAGE: return "ABORT_DO_NOT_APPLY_DAMAGE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(MoveCollide_t v) noexcept {
    switch (v) {
    case MoveCollide_t::MOVECOLLIDE_DEFAULT: return "MOVECOLLIDE_DEFAULT";
    case MoveCollide_t::MOVECOLLIDE_FLY_BOUNCE: return "MOVECOLLIDE_FLY_BOUNCE";
    case MoveCollide_t::MOVECOLLIDE_FLY_CUSTOM: return "MOVECOLLIDE_FLY_CUSTOM";
    case MoveCollide_t::MOVECOLLIDE_FLY_SLIDE: return "MOVECOLLIDE_FLY_SLIDE";
    case MoveCollide_t::MOVECOLLIDE_COUNT: return "MOVECOLLIDE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(MoveLinearAuthoredPos_t v) noexcept {
    switch (v) {
    case MoveLinearAuthoredPos_t::MOVELINEAR_AUTHORED_AT_START_POSITION: return "MOVELINEAR_AUTHORED_AT_START_POSITION";
    case MoveLinearAuthoredPos_t::MOVELINEAR_AUTHORED_AT_OPEN_POSITION: return "MOVELINEAR_AUTHORED_AT_OPEN_POSITION";
    case MoveLinearAuthoredPos_t::MOVELINEAR_AUTHORED_AT_CLOSED_POSITION: return "MOVELINEAR_AUTHORED_AT_CLOSED_POSITION";
    }
    return std::string_view{};
}
constexpr std::string_view Name(MoveType_t v) noexcept {
    switch (v) {
    case MoveType_t::MOVETYPE_NONE: return "MOVETYPE_NONE";
    case MoveType_t::MOVETYPE_OBSOLETE: return "MOVETYPE_OBSOLETE";
    case MoveType_t::MOVETYPE_WALK: return "MOVETYPE_WALK";
    case MoveType_t::MOVETYPE_FLY: return "MOVETYPE_FLY";
    case MoveType_t::MOVETYPE_FLYGRAVITY: return "MOVETYPE_FLYGRAVITY";
    case MoveType_t::MOVETYPE_VPHYSICS: return "MOVETYPE_VPHYSICS";
    case MoveType_t::MOVETYPE_PUSH: return "MOVETYPE_PUSH";
    case MoveType_t::MOVETYPE_NOCLIP: return "MOVETYPE_NOCLIP";
    case MoveType_t::MOVETYPE_OBSERVER: return "MOVETYPE_OBSERVER";
    case MoveType_t::MOVETYPE_CUSTOM: return "MOVETYPE_CUSTOM";
    case MoveType_t::MOVETYPE_LAST: return "MOVETYPE_LAST";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NET_Messages v) noexcept {
    switch (v) {
    case NET_Messages::net_NOP: return "net_NOP";
    case NET_Messages::net_Disconnect_Legacy: return "net_Disconnect_Legacy";
    case NET_Messages::net_SplitScreenUser: return "net_SplitScreenUser";
    case NET_Messages::net_Tick: return "net_Tick";
    case NET_Messages::net_StringCmd: return "net_StringCmd";
    case NET_Messages::net_SetConVar: return "net_SetConVar";
    case NET_Messages::net_SignonState: return "net_SignonState";
    case NET_Messages::net_SpawnGroup_Load: return "net_SpawnGroup_Load";
    case NET_Messages::net_SpawnGroup_ManifestUpdate: return "net_SpawnGroup_ManifestUpdate";
    case NET_Messages::net_SpawnGroup_SetCreationTick: return "net_SpawnGroup_SetCreationTick";
    case NET_Messages::net_SpawnGroup_Unload: return "net_SpawnGroup_Unload";
    case NET_Messages::net_SpawnGroup_LoadCompleted: return "net_SpawnGroup_LoadCompleted";
    case NET_Messages::net_DebugOverlay: return "net_DebugOverlay";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NavAttributeDynamicType v) noexcept {
    switch (v) {
    case NavAttributeDynamicType::NAV_AREA_NONE: return "NAV_AREA_NONE";
    case NavAttributeDynamicType::NAV_AREA_UNDER_WATER: return "NAV_AREA_UNDER_WATER";
    case NavAttributeDynamicType::NAV_AREA_UNDER_WATER_DEEP: return "NAV_AREA_UNDER_WATER_DEEP";
    case NavAttributeDynamicType::NAV_AREA_EXTERNALLY_CREATED: return "NAV_AREA_EXTERNALLY_CREATED";
    case NavAttributeDynamicType::NAV_AREA_SHOULD_BE_DESTROYED: return "NAV_AREA_SHOULD_BE_DESTROYED";
    case NavAttributeDynamicType::NAV_AREA_CREATED_BY_OBSTACLE_MGR: return "NAV_AREA_CREATED_BY_OBSTACLE_MGR";
    case NavAttributeDynamicType::NAV_AREA_SPLIT_BY_OBSTACLE_MGR: return "NAV_AREA_SPLIT_BY_OBSTACLE_MGR";
    case NavAttributeDynamicType::NAV_AREA_SPLIT_OBS_CONTAINED: return "NAV_AREA_SPLIT_OBS_CONTAINED";
    case NavAttributeDynamicType::NAV_AREA_SPLIT_OBS_BASE_CONTAINED: return "NAV_AREA_SPLIT_OBS_BASE_CONTAINED";
    case NavAttributeDynamicType::NAV_AREA_HAS_LADDERS: return "NAV_AREA_HAS_LADDERS";
    case NavAttributeDynamicType::NAV_AREA_NAV_LINK: return "NAV_AREA_NAV_LINK";
    case NavAttributeDynamicType::NAV_AREA_NAV_LINK_TERMINUS: return "NAV_AREA_NAV_LINK_TERMINUS";
    case NavAttributeDynamicType::NAV_AREA_CONNECTED_TO_NAV_LINK_OUT: return "NAV_AREA_CONNECTED_TO_NAV_LINK_OUT";
    case NavAttributeDynamicType::NAV_AREA_CONNECTED_TO_NAV_LINK_IN: return "NAV_AREA_CONNECTED_TO_NAV_LINK_IN";
    case NavAttributeDynamicType::NAV_AREA_MOVABLE: return "NAV_AREA_MOVABLE";
    case NavAttributeDynamicType::NAV_AREA_DOCK: return "NAV_AREA_DOCK";
    case NavAttributeDynamicType::NAV_AREA_DOCKING_CANDIDATE: return "NAV_AREA_DOCKING_CANDIDATE";
    case NavAttributeDynamicType::NAV_AREA_BOUNDARY: return "NAV_AREA_BOUNDARY";
    case NavAttributeDynamicType::NAV_AREA_HAS_TACTICAL_SEARCH_ANNOTATIONS: return "NAV_AREA_HAS_TACTICAL_SEARCH_ANNOTATIONS";
    case NavAttributeDynamicType::NAV_AREA_DEFORMABLE: return "NAV_AREA_DEFORMABLE";
    case NavAttributeDynamicType::NAV_AREA_DEFORMABLE_DOCK: return "NAV_AREA_DEFORMABLE_DOCK";
    case NavAttributeDynamicType::NAV_AREA_LINK_AUTO_ADJUST: return "NAV_AREA_LINK_AUTO_ADJUST";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NavAttributeEnum v) noexcept {
    switch (v) {
    case NavAttributeEnum::NAV_MESH_NONE: return "NAV_MESH_NONE";
    case NavAttributeEnum::NAV_MESH_AVOID: return "NAV_MESH_AVOID";
    case NavAttributeEnum::NAV_MESH_STAIRS: return "NAV_MESH_STAIRS";
    case NavAttributeEnum::NAV_MESH_NON_ZUP: return "NAV_MESH_NON_ZUP";
    case NavAttributeEnum::NAV_MESH_CROUCH_HEIGHT: return "NAV_MESH_CROUCH_HEIGHT";
    case NavAttributeEnum::NAV_MESH_NON_ZUP_TRANSITION: return "NAV_MESH_NON_ZUP_TRANSITION";
    case NavAttributeEnum::NAV_MESH_CRAWL_HEIGHT: return "NAV_MESH_CRAWL_HEIGHT";
    case NavAttributeEnum::NAV_MESH_JUMP: return "NAV_MESH_JUMP";
    case NavAttributeEnum::NAV_MESH_NO_JUMP: return "NAV_MESH_NO_JUMP";
    case NavAttributeEnum::NAV_MESH_STOP: return "NAV_MESH_STOP";
    case NavAttributeEnum::NAV_MESH_RUN: return "NAV_MESH_RUN";
    case NavAttributeEnum::NAV_MESH_WALK: return "NAV_MESH_WALK";
    case NavAttributeEnum::NAV_MESH_TRANSIENT: return "NAV_MESH_TRANSIENT";
    case NavAttributeEnum::NAV_MESH_DONT_HIDE: return "NAV_MESH_DONT_HIDE";
    case NavAttributeEnum::NAV_MESH_STAND: return "NAV_MESH_STAND";
    case NavAttributeEnum::NAV_MESH_NO_HOSTAGES: return "NAV_MESH_NO_HOSTAGES";
    case NavAttributeEnum::NAV_MESH_NO_MERGE: return "NAV_MESH_NO_MERGE";
    case NavAttributeEnum::NAV_MESH_OBSTACLE_TOP: return "NAV_MESH_OBSTACLE_TOP";
    case NavAttributeEnum::NAV_ATTR_FIRST_GAME_INDEX: return "NAV_ATTR_FIRST_GAME_INDEX";
    case NavAttributeEnum::NAV_ATTR_LAST_INDEX: return "NAV_ATTR_LAST_INDEX";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NavDirType v) noexcept {
    switch (v) {
    case NavDirType::NORTH: return "NORTH";
    case NavDirType::EAST: return "EAST";
    case NavDirType::SOUTH: return "SOUTH";
    case NavDirType::WEST: return "WEST";
    case NavDirType::NUM_NAV_DIR_TYPE_DIRECTIONS: return "NUM_NAV_DIR_TYPE_DIRECTIONS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NavScopeFlags_t v) noexcept {
    switch (v) {
    case NavScopeFlags_t::eGround: return "eGround";
    case NavScopeFlags_t::eAir: return "eAir";
    case NavScopeFlags_t::eAll: return "eAll";
    case NavScopeFlags_t::eNone: return "eNone";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NavScope_t v) noexcept {
    switch (v) {
    case NavScope_t::eGround: return "eGround";
    case NavScope_t::eAir: return "eAir";
    case NavScope_t::eCount: return "eCount";
    case NavScope_t::eInvalid: return "eInvalid";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ObserverInterpState_t v) noexcept {
    switch (v) {
    case ObserverInterpState_t::OBSERVER_INTERP_NONE: return "OBSERVER_INTERP_NONE";
    case ObserverInterpState_t::OBSERVER_INTERP_STARTING: return "OBSERVER_INTERP_STARTING";
    case ObserverInterpState_t::OBSERVER_INTERP_TRAVELING: return "OBSERVER_INTERP_TRAVELING";
    case ObserverInterpState_t::OBSERVER_INTERP_SETTLING: return "OBSERVER_INTERP_SETTLING";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ObserverMode_t v) noexcept {
    switch (v) {
    case ObserverMode_t::OBS_MODE_NONE: return "OBS_MODE_NONE";
    case ObserverMode_t::OBS_MODE_FIXED: return "OBS_MODE_FIXED";
    case ObserverMode_t::OBS_MODE_IN_EYE: return "OBS_MODE_IN_EYE";
    case ObserverMode_t::OBS_MODE_CHASE: return "OBS_MODE_CHASE";
    case ObserverMode_t::OBS_MODE_ROAMING: return "OBS_MODE_ROAMING";
    case ObserverMode_t::NUM_OBSERVER_MODES: return "NUM_OBSERVER_MODES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ObstructionRelationshipClass_t v) noexcept {
    switch (v) {
    case ObstructionRelationshipClass_t::DOTA_OBSTRUCTION_RELATIONSHIP_NONE: return "DOTA_OBSTRUCTION_RELATIONSHIP_NONE";
    case ObstructionRelationshipClass_t::DOTA_OBSTRUCTION_RELATIONSHIP_BUILDING: return "DOTA_OBSTRUCTION_RELATIONSHIP_BUILDING";
    case ObstructionRelationshipClass_t::DOTA_OBSTRUCTION_RELATIONSHIP_PLAYER_CONTROLLED: return "DOTA_OBSTRUCTION_RELATIONSHIP_PLAYER_CONTROLLED";
    case ObstructionRelationshipClass_t::DOTA_OBSTRUCTION_RELATIONSHIP_NPC: return "DOTA_OBSTRUCTION_RELATIONSHIP_NPC";
    case ObstructionRelationshipClass_t::DOTA_OBSTRUCTION_RELATIONSHIP_LAST: return "DOTA_OBSTRUCTION_RELATIONSHIP_LAST";
    }
    return std::string_view{};
}
constexpr std::string_view Name(OriginalModelFlags_t v) noexcept {
    switch (v) {
    case OriginalModelFlags_t::ORIGINAL_MODEL_FLAGS_NOT_SET: return "ORIGINAL_MODEL_FLAGS_NOT_SET";
    case OriginalModelFlags_t::ORIGINAL_MODEL_IS_ORIGINAL_MODEL: return "ORIGINAL_MODEL_IS_ORIGINAL_MODEL";
    case OriginalModelFlags_t::ORIGINAL_MODEL_IS_NOT_ORIGINAL_MODEL: return "ORIGINAL_MODEL_IS_NOT_ORIGINAL_MODEL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PARTICLE_MESSAGE v) noexcept {
    switch (v) {
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_CREATE: return "GAME_PARTICLE_MANAGER_EVENT_CREATE";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_UPDATE: return "GAME_PARTICLE_MANAGER_EVENT_UPDATE";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_UPDATE_FORWARD: return "GAME_PARTICLE_MANAGER_EVENT_UPDATE_FORWARD";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_UPDATE_ORIENTATION: return "GAME_PARTICLE_MANAGER_EVENT_UPDATE_ORIENTATION";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_UPDATE_FALLBACK: return "GAME_PARTICLE_MANAGER_EVENT_UPDATE_FALLBACK";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_UPDATE_ENT: return "GAME_PARTICLE_MANAGER_EVENT_UPDATE_ENT";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_UPDATE_OFFSET: return "GAME_PARTICLE_MANAGER_EVENT_UPDATE_OFFSET";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_DESTROY: return "GAME_PARTICLE_MANAGER_EVENT_DESTROY";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_DESTROY_INVOLVING: return "GAME_PARTICLE_MANAGER_EVENT_DESTROY_INVOLVING";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_RELEASE: return "GAME_PARTICLE_MANAGER_EVENT_RELEASE";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_LATENCY: return "GAME_PARTICLE_MANAGER_EVENT_LATENCY";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_SHOULD_DRAW: return "GAME_PARTICLE_MANAGER_EVENT_SHOULD_DRAW";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_FROZEN: return "GAME_PARTICLE_MANAGER_EVENT_FROZEN";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_CHANGE_CONTROL_POINT_ATTACHMENT: return "GAME_PARTICLE_MANAGER_EVENT_CHANGE_CONTROL_POINT_ATTACHMENT";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_UPDATE_ENTITY_POSITION: return "GAME_PARTICLE_MANAGER_EVENT_UPDATE_ENTITY_POSITION";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_SET_FOW_PROPERTIES: return "GAME_PARTICLE_MANAGER_EVENT_SET_FOW_PROPERTIES";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_SET_TEXT: return "GAME_PARTICLE_MANAGER_EVENT_SET_TEXT";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_SET_SHOULD_CHECK_FOW: return "GAME_PARTICLE_MANAGER_EVENT_SET_SHOULD_CHECK_FOW";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_SET_CONTROL_POINT_MODEL: return "GAME_PARTICLE_MANAGER_EVENT_SET_CONTROL_POINT_MODEL";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_SET_CONTROL_POINT_SNAPSHOT: return "GAME_PARTICLE_MANAGER_EVENT_SET_CONTROL_POINT_SNAPSHOT";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_SET_TEXTURE_ATTRIBUTE: return "GAME_PARTICLE_MANAGER_EVENT_SET_TEXTURE_ATTRIBUTE";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_SET_SCENE_OBJECT_GENERIC_FLAG: return "GAME_PARTICLE_MANAGER_EVENT_SET_SCENE_OBJECT_GENERIC_FLAG";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_SET_SCENE_OBJECT_TINT_AND_DESAT: return "GAME_PARTICLE_MANAGER_EVENT_SET_SCENE_OBJECT_TINT_AND_DESAT";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_DESTROY_NAMED: return "GAME_PARTICLE_MANAGER_EVENT_DESTROY_NAMED";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_SKIP_TO_TIME: return "GAME_PARTICLE_MANAGER_EVENT_SKIP_TO_TIME";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_CAN_FREEZE: return "GAME_PARTICLE_MANAGER_EVENT_CAN_FREEZE";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_SET_NAMED_VALUE_CONTEXT: return "GAME_PARTICLE_MANAGER_EVENT_SET_NAMED_VALUE_CONTEXT";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_UPDATE_TRANSFORM: return "GAME_PARTICLE_MANAGER_EVENT_UPDATE_TRANSFORM";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_FREEZE_TRANSITION_OVERRIDE: return "GAME_PARTICLE_MANAGER_EVENT_FREEZE_TRANSITION_OVERRIDE";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_FREEZE_INVOLVING: return "GAME_PARTICLE_MANAGER_EVENT_FREEZE_INVOLVING";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_ADD_MODELLIST_OVERRIDE_ELEMENT: return "GAME_PARTICLE_MANAGER_EVENT_ADD_MODELLIST_OVERRIDE_ELEMENT";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_CLEAR_MODELLIST_OVERRIDE: return "GAME_PARTICLE_MANAGER_EVENT_CLEAR_MODELLIST_OVERRIDE";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_CREATE_PHYSICS_SIM: return "GAME_PARTICLE_MANAGER_EVENT_CREATE_PHYSICS_SIM";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_DESTROY_PHYSICS_SIM: return "GAME_PARTICLE_MANAGER_EVENT_DESTROY_PHYSICS_SIM";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_SET_VDATA: return "GAME_PARTICLE_MANAGER_EVENT_SET_VDATA";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_SET_MATERIAL_OVERRIDE: return "GAME_PARTICLE_MANAGER_EVENT_SET_MATERIAL_OVERRIDE";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_ADD_FAN: return "GAME_PARTICLE_MANAGER_EVENT_ADD_FAN";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_UPDATE_FAN: return "GAME_PARTICLE_MANAGER_EVENT_UPDATE_FAN";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_SET_CLUSTER_GROWTH: return "GAME_PARTICLE_MANAGER_EVENT_SET_CLUSTER_GROWTH";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_REMOVE_FAN: return "GAME_PARTICLE_MANAGER_EVENT_REMOVE_FAN";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_CREATE_SMOKE_GRID: return "GAME_PARTICLE_MANAGER_EVENT_CREATE_SMOKE_GRID";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_SET_OVERRIDE_TEXTURE: return "GAME_PARTICLE_MANAGER_EVENT_SET_OVERRIDE_TEXTURE";
    case PARTICLE_MESSAGE::GAME_PARTICLE_MANAGER_EVENT_SET_CONTROL_POINT_CLIENT_SNAPSHOT: return "GAME_PARTICLE_MANAGER_EVENT_SET_CONTROL_POINT_CLIENT_SNAPSHOT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PartnerAccountType v) noexcept {
    switch (v) {
    case PartnerAccountType::PARTNER_NONE: return "PARTNER_NONE";
    case PartnerAccountType::PARTNER_PERFECT_WORLD: return "PARTNER_PERFECT_WORLD";
    case PartnerAccountType::PARTNER_INVALID: return "PARTNER_INVALID";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PerformanceMode_t v) noexcept {
    switch (v) {
    case PerformanceMode_t::PM_NORMAL: return "PM_NORMAL";
    case PerformanceMode_t::PM_NO_GIBS: return "PM_NO_GIBS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PetCoopStates_t v) noexcept {
    switch (v) {
    case PetCoopStates_t::COOP_IGNORE: return "COOP_IGNORE";
    case PetCoopStates_t::COOPTELEPORT_START_PERFORMING: return "COOPTELEPORT_START_PERFORMING";
    case PetCoopStates_t::COOPTELEPORT_PLAY_ENDANIM: return "COOPTELEPORT_PLAY_ENDANIM";
    case PetCoopStates_t::COOPTELEPORT_PLAY_EXITANIM: return "COOPTELEPORT_PLAY_EXITANIM";
    case PetCoopStates_t::COOP_WARD_OBSERVER: return "COOP_WARD_OBSERVER";
    case PetCoopStates_t::COOP_WARD_SENTRY: return "COOP_WARD_SENTRY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PetLevelup_Rule_t v) noexcept {
    switch (v) {
    case PetLevelup_Rule_t::PETLEVELFROM_NOTHING: return "PETLEVELFROM_NOTHING";
    case PetLevelup_Rule_t::PETLEVELFROM_KILLEATER: return "PETLEVELFROM_KILLEATER";
    case PetLevelup_Rule_t::PETLEVELFROM_COMPENDIUM_LEVEL: return "PETLEVELFROM_COMPENDIUM_LEVEL";
    case PetLevelup_Rule_t::NUM_PETLEVELUPRULES: return "NUM_PETLEVELUPRULES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PingConfirmationIconType v) noexcept {
    switch (v) {
    case PingConfirmationIconType::PING_CONFIRMATION_STATE_ICON_TYPE_ATTACK: return "PING_CONFIRMATION_STATE_ICON_TYPE_ATTACK";
    case PingConfirmationIconType::PING_CONFIRMATION_STATE_ICON_TYPE_DEFEND: return "PING_CONFIRMATION_STATE_ICON_TYPE_DEFEND";
    case PingConfirmationIconType::PING_CONFIRMATION_STATE_ICON_TYPE_SMOKE: return "PING_CONFIRMATION_STATE_ICON_TYPE_SMOKE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PlayerConnectedState v) noexcept {
    switch (v) {
    case PlayerConnectedState::NeverConnected: return "NeverConnected";
    case PlayerConnectedState::Connected: return "Connected";
    case PlayerConnectedState::Connecting: return "Connecting";
    case PlayerConnectedState::Reconnecting: return "Reconnecting";
    case PlayerConnectedState::Disconnecting: return "Disconnecting";
    case PlayerConnectedState::Disconnected: return "Disconnected";
    case PlayerConnectedState::Reserved: return "Reserved";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PointOrientConstraint_t v) noexcept {
    switch (v) {
    case PointOrientConstraint_t::eNone: return "eNone";
    case PointOrientConstraint_t::ePreserveUpAxis: return "ePreserveUpAxis";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PointOrientGoalDirectionType_t v) noexcept {
    switch (v) {
    case PointOrientGoalDirectionType_t::eAbsOrigin: return "eAbsOrigin";
    case PointOrientGoalDirectionType_t::eCenter: return "eCenter";
    case PointOrientGoalDirectionType_t::eHead: return "eHead";
    case PointOrientGoalDirectionType_t::eForward: return "eForward";
    case PointOrientGoalDirectionType_t::eEyesForward: return "eEyesForward";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PointTemplateClientOnlyEntityBehavior_t v) noexcept {
    switch (v) {
    case PointTemplateClientOnlyEntityBehavior_t::CREATE_FOR_CURRENTLY_CONNECTED_CLIENTS_ONLY: return "CREATE_FOR_CURRENTLY_CONNECTED_CLIENTS_ONLY";
    case PointTemplateClientOnlyEntityBehavior_t::CREATE_FOR_CLIENTS_WHO_CONNECT_LATER: return "CREATE_FOR_CLIENTS_WHO_CONNECT_LATER";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PointTemplateOwnerSpawnGroupType_t v) noexcept {
    switch (v) {
    case PointTemplateOwnerSpawnGroupType_t::INSERT_INTO_POINT_TEMPLATE_SPAWN_GROUP: return "INSERT_INTO_POINT_TEMPLATE_SPAWN_GROUP";
    case PointTemplateOwnerSpawnGroupType_t::INSERT_INTO_CURRENTLY_ACTIVE_SPAWN_GROUP: return "INSERT_INTO_CURRENTLY_ACTIVE_SPAWN_GROUP";
    case PointTemplateOwnerSpawnGroupType_t::INSERT_INTO_NEWLY_CREATED_SPAWN_GROUP: return "INSERT_INTO_NEWLY_CREATED_SPAWN_GROUP";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PointWorldTextJustifyHorizontal_t v) noexcept {
    switch (v) {
    case PointWorldTextJustifyHorizontal_t::POINT_WORLD_TEXT_JUSTIFY_HORIZONTAL_LEFT: return "POINT_WORLD_TEXT_JUSTIFY_HORIZONTAL_LEFT";
    case PointWorldTextJustifyHorizontal_t::POINT_WORLD_TEXT_JUSTIFY_HORIZONTAL_CENTER: return "POINT_WORLD_TEXT_JUSTIFY_HORIZONTAL_CENTER";
    case PointWorldTextJustifyHorizontal_t::POINT_WORLD_TEXT_JUSTIFY_HORIZONTAL_RIGHT: return "POINT_WORLD_TEXT_JUSTIFY_HORIZONTAL_RIGHT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PointWorldTextJustifyVertical_t v) noexcept {
    switch (v) {
    case PointWorldTextJustifyVertical_t::POINT_WORLD_TEXT_JUSTIFY_VERTICAL_BOTTOM: return "POINT_WORLD_TEXT_JUSTIFY_VERTICAL_BOTTOM";
    case PointWorldTextJustifyVertical_t::POINT_WORLD_TEXT_JUSTIFY_VERTICAL_CENTER: return "POINT_WORLD_TEXT_JUSTIFY_VERTICAL_CENTER";
    case PointWorldTextJustifyVertical_t::POINT_WORLD_TEXT_JUSTIFY_VERTICAL_TOP: return "POINT_WORLD_TEXT_JUSTIFY_VERTICAL_TOP";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PointWorldTextReorientMode_t v) noexcept {
    switch (v) {
    case PointWorldTextReorientMode_t::POINT_WORLD_TEXT_REORIENT_NONE: return "POINT_WORLD_TEXT_REORIENT_NONE";
    case PointWorldTextReorientMode_t::POINT_WORLD_TEXT_REORIENT_AROUND_UP: return "POINT_WORLD_TEXT_REORIENT_AROUND_UP";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PortraitSoundMode_t v) noexcept {
    switch (v) {
    case PortraitSoundMode_t::PORTRAIT_SOUND_MODE_INVALID: return "PORTRAIT_SOUND_MODE_INVALID";
    case PortraitSoundMode_t::PORTRAIT_SOUND_MODE_NO_SOUNDS: return "PORTRAIT_SOUND_MODE_NO_SOUNDS";
    case PortraitSoundMode_t::PORTRAIT_SOUND_MODE_ONLY_TAUNT_SOUNDS: return "PORTRAIT_SOUND_MODE_ONLY_TAUNT_SOUNDS";
    case PortraitSoundMode_t::PORTRAIT_SOUND_MODE_ALL_SOUNDS: return "PORTRAIT_SOUND_MODE_ALL_SOUNDS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PortraitSummonsDisplayMode_t v) noexcept {
    switch (v) {
    case PortraitSummonsDisplayMode_t::PORTRAIT_SUMMONS_DISPLAY_MODE_INVALID: return "PORTRAIT_SUMMONS_DISPLAY_MODE_INVALID";
    case PortraitSummonsDisplayMode_t::PORTRAIT_SUMMONS_DISPLAY_MODE_NONE: return "PORTRAIT_SUMMONS_DISPLAY_MODE_NONE";
    case PortraitSummonsDisplayMode_t::PORTRAIT_SUMMONS_DISPLAY_MODE_ALL: return "PORTRAIT_SUMMONS_DISPLAY_MODE_ALL";
    case PortraitSummonsDisplayMode_t::PORTRAIT_SUMMONS_DISPLAY_MODE_NON_DEFAULT: return "PORTRAIT_SUMMONS_DISPLAY_MODE_NON_DEFAULT";
    case PortraitSummonsDisplayMode_t::PORTRAIT_SUMMONS_DISPLAY_MODE_TYPE_COUNT: return "PORTRAIT_SUMMONS_DISPLAY_MODE_TYPE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PrefetchType v) noexcept {
    switch (v) {
    case PrefetchType::PFT_SOUND: return "PFT_SOUND";
    }
    return std::string_view{};
}
constexpr std::string_view Name(QuickBuyPurchasable_t v) noexcept {
    switch (v) {
    case QuickBuyPurchasable_t::QUICK_BUY_PURCHASABLE_INVALID: return "QUICK_BUY_PURCHASABLE_INVALID";
    case QuickBuyPurchasable_t::QUICK_BUY_NOT_PURCHASABLE_GOLD: return "QUICK_BUY_NOT_PURCHASABLE_GOLD";
    case QuickBuyPurchasable_t::QUICK_BUY_NOT_PURCHASABLE_BUYBACK_PROTECTION: return "QUICK_BUY_NOT_PURCHASABLE_BUYBACK_PROTECTION";
    case QuickBuyPurchasable_t::QUICK_BUY_NOT_PURCHASABLE_SECRET_SHOP: return "QUICK_BUY_NOT_PURCHASABLE_SECRET_SHOP";
    case QuickBuyPurchasable_t::QUICK_BUY_NOT_PURCHASABLE_OUT_OF_STOCK: return "QUICK_BUY_NOT_PURCHASABLE_OUT_OF_STOCK";
    case QuickBuyPurchasable_t::QUICK_BUY_NOT_PURCHASABLE_GOLD_AND_OTHER_SHOP: return "QUICK_BUY_NOT_PURCHASABLE_GOLD_AND_OTHER_SHOP";
    case QuickBuyPurchasable_t::QUICK_BUY_NOT_PURCHASABLE_SECRET_SHOP_AND_OTHER_SHOP: return "QUICK_BUY_NOT_PURCHASABLE_SECRET_SHOP_AND_OTHER_SHOP";
    case QuickBuyPurchasable_t::QUICK_BUY_PURCHASABLE_AT_OTHER_SHOP: return "QUICK_BUY_PURCHASABLE_AT_OTHER_SHOP";
    case QuickBuyPurchasable_t::QUICK_BUY_PURCHASABLE: return "QUICK_BUY_PURCHASABLE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(RadiusDmgOverride_t v) noexcept {
    switch (v) {
    case RadiusDmgOverride_t::RADIUS_DMG_OVERRIDE_NONE: return "RADIUS_DMG_OVERRIDE_NONE";
    case RadiusDmgOverride_t::RADIUS_DMG_OVERRIDE_POSITION_ONLY: return "RADIUS_DMG_OVERRIDE_POSITION_ONLY";
    case RadiusDmgOverride_t::RADIUS_DMG_OVERRIDE_POSITION_SKIP_TRACES: return "RADIUS_DMG_OVERRIDE_POSITION_SKIP_TRACES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(RelativeLocationType_t v) noexcept {
    switch (v) {
    case RelativeLocationType_t::WORLD_SPACE_POSITION: return "WORLD_SPACE_POSITION";
    case RelativeLocationType_t::RELATIVE_TO_ENTITY_IN_LOCAL_SPACE: return "RELATIVE_TO_ENTITY_IN_LOCAL_SPACE";
    case RelativeLocationType_t::RELATIVE_TO_ENTITY_YAW_ONLY: return "RELATIVE_TO_ENTITY_YAW_ONLY";
    case RelativeLocationType_t::RELATIVE_TO_ENTITY_IN_WORLD_SPACE: return "RELATIVE_TO_ENTITY_IN_WORLD_SPACE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(RenderFx_t v) noexcept {
    switch (v) {
    case RenderFx_t::kRenderFxNone: return "kRenderFxNone";
    case RenderFx_t::kRenderFxPulseSlow: return "kRenderFxPulseSlow";
    case RenderFx_t::kRenderFxPulseFast: return "kRenderFxPulseFast";
    case RenderFx_t::kRenderFxPulseSlowWide: return "kRenderFxPulseSlowWide";
    case RenderFx_t::kRenderFxPulseFastWide: return "kRenderFxPulseFastWide";
    case RenderFx_t::kRenderFxFadeSlow: return "kRenderFxFadeSlow";
    case RenderFx_t::kRenderFxFadeFast: return "kRenderFxFadeFast";
    case RenderFx_t::kRenderFxSolidSlow: return "kRenderFxSolidSlow";
    case RenderFx_t::kRenderFxSolidFast: return "kRenderFxSolidFast";
    case RenderFx_t::kRenderFxStrobeSlow: return "kRenderFxStrobeSlow";
    case RenderFx_t::kRenderFxStrobeFast: return "kRenderFxStrobeFast";
    case RenderFx_t::kRenderFxStrobeFaster: return "kRenderFxStrobeFaster";
    case RenderFx_t::kRenderFxFlickerSlow: return "kRenderFxFlickerSlow";
    case RenderFx_t::kRenderFxFlickerFast: return "kRenderFxFlickerFast";
    case RenderFx_t::kRenderFxFadeOut: return "kRenderFxFadeOut";
    case RenderFx_t::kRenderFxFadeIn: return "kRenderFxFadeIn";
    case RenderFx_t::kRenderFxPulseFastWider: return "kRenderFxPulseFastWider";
    case RenderFx_t::kRenderFxMax: return "kRenderFxMax";
    }
    return std::string_view{};
}
constexpr std::string_view Name(RenderMode_t v) noexcept {
    switch (v) {
    case RenderMode_t::kRenderNormal: return "kRenderNormal";
    case RenderMode_t::kRenderTransAlpha: return "kRenderTransAlpha";
    case RenderMode_t::kRenderNone: return "kRenderNone";
    case RenderMode_t::kRenderModeCount: return "kRenderModeCount";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ReplayEventType_t v) noexcept {
    switch (v) {
    case ReplayEventType_t::REPLAY_EVENT_CANCEL: return "REPLAY_EVENT_CANCEL";
    case ReplayEventType_t::REPLAY_EVENT_DEATH: return "REPLAY_EVENT_DEATH";
    case ReplayEventType_t::REPLAY_EVENT_GENERIC: return "REPLAY_EVENT_GENERIC";
    case ReplayEventType_t::REPLAY_EVENT_STUCK_NEED_FULL_UPDATE: return "REPLAY_EVENT_STUCK_NEED_FULL_UPDATE";
    case ReplayEventType_t::REPLAY_EVENT_VICTORY: return "REPLAY_EVENT_VICTORY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(RequestPause_t v) noexcept {
    switch (v) {
    case RequestPause_t::RP_PAUSE: return "RP_PAUSE";
    case RequestPause_t::RP_UNPAUSE: return "RP_UNPAUSE";
    case RequestPause_t::RP_TOGGLEPAUSE: return "RP_TOGGLEPAUSE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(RumbleEffect_t v) noexcept {
    switch (v) {
    case RumbleEffect_t::RUMBLE_INVALID: return "RUMBLE_INVALID";
    case RumbleEffect_t::RUMBLE_STOP_ALL: return "RUMBLE_STOP_ALL";
    case RumbleEffect_t::RUMBLE_PISTOL: return "RUMBLE_PISTOL";
    case RumbleEffect_t::RUMBLE_357: return "RUMBLE_357";
    case RumbleEffect_t::RUMBLE_SMG1: return "RUMBLE_SMG1";
    case RumbleEffect_t::RUMBLE_AR2: return "RUMBLE_AR2";
    case RumbleEffect_t::RUMBLE_SHOTGUN_SINGLE: return "RUMBLE_SHOTGUN_SINGLE";
    case RumbleEffect_t::RUMBLE_SHOTGUN_DOUBLE: return "RUMBLE_SHOTGUN_DOUBLE";
    case RumbleEffect_t::RUMBLE_AR2_ALT_FIRE: return "RUMBLE_AR2_ALT_FIRE";
    case RumbleEffect_t::RUMBLE_RPG_MISSILE: return "RUMBLE_RPG_MISSILE";
    case RumbleEffect_t::RUMBLE_CROWBAR_SWING: return "RUMBLE_CROWBAR_SWING";
    case RumbleEffect_t::RUMBLE_AIRBOAT_GUN: return "RUMBLE_AIRBOAT_GUN";
    case RumbleEffect_t::RUMBLE_JEEP_ENGINE_LOOP: return "RUMBLE_JEEP_ENGINE_LOOP";
    case RumbleEffect_t::RUMBLE_FLAT_LEFT: return "RUMBLE_FLAT_LEFT";
    case RumbleEffect_t::RUMBLE_FLAT_RIGHT: return "RUMBLE_FLAT_RIGHT";
    case RumbleEffect_t::RUMBLE_FLAT_BOTH: return "RUMBLE_FLAT_BOTH";
    case RumbleEffect_t::RUMBLE_DMG_LOW: return "RUMBLE_DMG_LOW";
    case RumbleEffect_t::RUMBLE_DMG_MED: return "RUMBLE_DMG_MED";
    case RumbleEffect_t::RUMBLE_DMG_HIGH: return "RUMBLE_DMG_HIGH";
    case RumbleEffect_t::RUMBLE_FALL_LONG: return "RUMBLE_FALL_LONG";
    case RumbleEffect_t::RUMBLE_FALL_SHORT: return "RUMBLE_FALL_SHORT";
    case RumbleEffect_t::RUMBLE_PHYSCANNON_OPEN: return "RUMBLE_PHYSCANNON_OPEN";
    case RumbleEffect_t::RUMBLE_PHYSCANNON_PUNT: return "RUMBLE_PHYSCANNON_PUNT";
    case RumbleEffect_t::RUMBLE_PHYSCANNON_LOW: return "RUMBLE_PHYSCANNON_LOW";
    case RumbleEffect_t::RUMBLE_PHYSCANNON_MEDIUM: return "RUMBLE_PHYSCANNON_MEDIUM";
    case RumbleEffect_t::RUMBLE_PHYSCANNON_HIGH: return "RUMBLE_PHYSCANNON_HIGH";
    case RumbleEffect_t::NUM_RUMBLE_EFFECTS: return "NUM_RUMBLE_EFFECTS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SPELL_DISPELLABLE_TYPES v) noexcept {
    switch (v) {
    case SPELL_DISPELLABLE_TYPES::SPELL_DISPELLABLE_NONE: return "SPELL_DISPELLABLE_NONE";
    case SPELL_DISPELLABLE_TYPES::SPELL_DISPELLABLE_YES_STRONG: return "SPELL_DISPELLABLE_YES_STRONG";
    case SPELL_DISPELLABLE_TYPES::SPELL_DISPELLABLE_YES: return "SPELL_DISPELLABLE_YES";
    case SPELL_DISPELLABLE_TYPES::SPELL_DISPELLABLE_NO: return "SPELL_DISPELLABLE_NO";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SPELL_IMMUNITY_TYPES v) noexcept {
    switch (v) {
    case SPELL_IMMUNITY_TYPES::SPELL_IMMUNITY_NONE: return "SPELL_IMMUNITY_NONE";
    case SPELL_IMMUNITY_TYPES::SPELL_IMMUNITY_ALLIES_YES: return "SPELL_IMMUNITY_ALLIES_YES";
    case SPELL_IMMUNITY_TYPES::SPELL_IMMUNITY_ALLIES_NO: return "SPELL_IMMUNITY_ALLIES_NO";
    case SPELL_IMMUNITY_TYPES::SPELL_IMMUNITY_ENEMIES_YES: return "SPELL_IMMUNITY_ENEMIES_YES";
    case SPELL_IMMUNITY_TYPES::SPELL_IMMUNITY_ENEMIES_NO: return "SPELL_IMMUNITY_ENEMIES_NO";
    case SPELL_IMMUNITY_TYPES::SPELL_IMMUNITY_ALLIES_YES_ENEMIES_NO: return "SPELL_IMMUNITY_ALLIES_YES_ENEMIES_NO";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SVC_Messages v) noexcept {
    switch (v) {
    case SVC_Messages::svc_ServerInfo: return "svc_ServerInfo";
    case SVC_Messages::svc_FlattenedSerializer: return "svc_FlattenedSerializer";
    case SVC_Messages::svc_ClassInfo: return "svc_ClassInfo";
    case SVC_Messages::svc_SetPause: return "svc_SetPause";
    case SVC_Messages::svc_CreateStringTable: return "svc_CreateStringTable";
    case SVC_Messages::svc_UpdateStringTable: return "svc_UpdateStringTable";
    case SVC_Messages::svc_VoiceInit: return "svc_VoiceInit";
    case SVC_Messages::svc_VoiceData: return "svc_VoiceData";
    case SVC_Messages::svc_Print: return "svc_Print";
    case SVC_Messages::svc_Sounds: return "svc_Sounds";
    case SVC_Messages::svc_SetView: return "svc_SetView";
    case SVC_Messages::svc_ClearAllStringTables: return "svc_ClearAllStringTables";
    case SVC_Messages::svc_CmdKeyValues: return "svc_CmdKeyValues";
    case SVC_Messages::svc_BSPDecal: return "svc_BSPDecal";
    case SVC_Messages::svc_SplitScreen: return "svc_SplitScreen";
    case SVC_Messages::svc_PacketEntities: return "svc_PacketEntities";
    case SVC_Messages::svc_Prefetch: return "svc_Prefetch";
    case SVC_Messages::svc_Menu: return "svc_Menu";
    case SVC_Messages::svc_GetCvarValue: return "svc_GetCvarValue";
    case SVC_Messages::svc_StopSound: return "svc_StopSound";
    case SVC_Messages::svc_PeerList: return "svc_PeerList";
    case SVC_Messages::svc_PacketReliable: return "svc_PacketReliable";
    case SVC_Messages::svc_HLTVStatus: return "svc_HLTVStatus";
    case SVC_Messages::svc_ServerSteamID: return "svc_ServerSteamID";
    case SVC_Messages::svc_FullFrameSplit: return "svc_FullFrameSplit";
    case SVC_Messages::svc_RconServerDetails: return "svc_RconServerDetails";
    case SVC_Messages::svc_UserMessage: return "svc_UserMessage";
    case SVC_Messages::svc_Broadcast_Command: return "svc_Broadcast_Command";
    case SVC_Messages::svc_HltvFixupOperatorStatus: return "svc_HltvFixupOperatorStatus";
    case SVC_Messages::svc_UserCmds: return "svc_UserCmds";
    case SVC_Messages::svc_NextMsgPredicted: return "svc_NextMsgPredicted";
    case SVC_Messages::svc_EncryptedData: return "svc_EncryptedData";
    case SVC_Messages::svc_UserCmdKeyframe: return "svc_UserCmdKeyframe";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SVC_Messages_LowFrequency v) noexcept {
    switch (v) {
    case SVC_Messages_LowFrequency::svc_dummy: return "svc_dummy";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SaveRestoreTableFlags_t v) noexcept {
    switch (v) {
    case SaveRestoreTableFlags_t::FENTTABLE_NONE: return "FENTTABLE_NONE";
    case SaveRestoreTableFlags_t::FENTTABLE_PLAYER: return "FENTTABLE_PLAYER";
    case SaveRestoreTableFlags_t::FENTTABLE_REMOVED: return "FENTTABLE_REMOVED";
    case SaveRestoreTableFlags_t::FENTTABLE_MOVEABLE: return "FENTTABLE_MOVEABLE";
    case SaveRestoreTableFlags_t::FENTTABLE_GLOBAL: return "FENTTABLE_GLOBAL";
    case SaveRestoreTableFlags_t::FENTTABLE_PLAYERCHILD: return "FENTTABLE_PLAYERCHILD";
    case SaveRestoreTableFlags_t::FENTTABLE_PERSISTENT: return "FENTTABLE_PERSISTENT";
    case SaveRestoreTableFlags_t::LEVELMASK_BIT_0: return "LEVELMASK_BIT_0";
    case SaveRestoreTableFlags_t::LEVELMASK_BIT_1: return "LEVELMASK_BIT_1";
    case SaveRestoreTableFlags_t::LEVELMASK_BIT_2: return "LEVELMASK_BIT_2";
    case SaveRestoreTableFlags_t::LEVELMASK_BIT_3: return "LEVELMASK_BIT_3";
    case SaveRestoreTableFlags_t::LEVELMASK_BIT_4: return "LEVELMASK_BIT_4";
    case SaveRestoreTableFlags_t::LEVELMASK_BIT_5: return "LEVELMASK_BIT_5";
    case SaveRestoreTableFlags_t::LEVELMASK_BIT_6: return "LEVELMASK_BIT_6";
    case SaveRestoreTableFlags_t::LEVELMASK_BIT_7: return "LEVELMASK_BIT_7";
    case SaveRestoreTableFlags_t::LEVELMASK_BIT_8: return "LEVELMASK_BIT_8";
    case SaveRestoreTableFlags_t::LEVELMASK_BIT_9: return "LEVELMASK_BIT_9";
    case SaveRestoreTableFlags_t::LEVELMASK_BIT_10: return "LEVELMASK_BIT_10";
    case SaveRestoreTableFlags_t::LEVELMASK_BIT_11: return "LEVELMASK_BIT_11";
    case SaveRestoreTableFlags_t::LEVELMASK_BIT_12: return "LEVELMASK_BIT_12";
    case SaveRestoreTableFlags_t::LEVELMASK_BIT_13: return "LEVELMASK_BIT_13";
    case SaveRestoreTableFlags_t::LEVELMASK_BIT_14: return "LEVELMASK_BIT_14";
    case SaveRestoreTableFlags_t::LEVELMASK_BIT_15: return "LEVELMASK_BIT_15";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SceneOnPlayerDeath_t v) noexcept {
    switch (v) {
    case SceneOnPlayerDeath_t::SCENE_ONPLAYERDEATH_DO_NOTHING: return "SCENE_ONPLAYERDEATH_DO_NOTHING";
    case SceneOnPlayerDeath_t::SCENE_ONPLAYERDEATH_CANCEL: return "SCENE_ONPLAYERDEATH_CANCEL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ScoutState_t v) noexcept {
    switch (v) {
    case ScoutState_t::SCOUT_STATE_INIT: return "SCOUT_STATE_INIT";
    case ScoutState_t::SCOUT_STATE_IDLE: return "SCOUT_STATE_IDLE";
    case ScoutState_t::SCOUT_STATE_AT_BASE: return "SCOUT_STATE_AT_BASE";
    case ScoutState_t::SCOUT_STATE_MOVING: return "SCOUT_STATE_MOVING";
    case ScoutState_t::SCOUT_STATE_DEAD: return "SCOUT_STATE_DEAD";
    case ScoutState_t::SCOUT_NUM_STATES: return "SCOUT_NUM_STATES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ScriptedConflictResponse_t v) noexcept {
    switch (v) {
    case ScriptedConflictResponse_t::SS_CONFLICT_ENQUEUE: return "SS_CONFLICT_ENQUEUE";
    case ScriptedConflictResponse_t::SS_CONFLICT_INTERRUPT: return "SS_CONFLICT_INTERRUPT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ScriptedOnDeath_t v) noexcept {
    switch (v) {
    case ScriptedOnDeath_t::SS_ONDEATH_NOT_APPLICABLE: return "SS_ONDEATH_NOT_APPLICABLE";
    case ScriptedOnDeath_t::SS_ONDEATH_UNDEFINED: return "SS_ONDEATH_UNDEFINED";
    case ScriptedOnDeath_t::SS_ONDEATH_RAGDOLL: return "SS_ONDEATH_RAGDOLL";
    case ScriptedOnDeath_t::SS_ONDEATH_ANIMATED_DEATH: return "SS_ONDEATH_ANIMATED_DEATH";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SequenceFinishNotifyState_t v) noexcept {
    switch (v) {
    case SequenceFinishNotifyState_t::eDoNotNotify: return "eDoNotNotify";
    case SequenceFinishNotifyState_t::eNotifyWhenFinished: return "eNotifyWhenFinished";
    case SequenceFinishNotifyState_t::eNotifyTriggered: return "eNotifyTriggered";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ShadowType_t v) noexcept {
    switch (v) {
    case ShadowType_t::SHADOWS_NONE: return "SHADOWS_NONE";
    case ShadowType_t::SHADOWS_SIMPLE: return "SHADOWS_SIMPLE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ShakeCommand_t v) noexcept {
    switch (v) {
    case ShakeCommand_t::SHAKE_START: return "SHAKE_START";
    case ShakeCommand_t::SHAKE_STOP: return "SHAKE_STOP";
    case ShakeCommand_t::SHAKE_AMPLITUDE: return "SHAKE_AMPLITUDE";
    case ShakeCommand_t::SHAKE_FREQUENCY: return "SHAKE_FREQUENCY";
    case ShakeCommand_t::SHAKE_START_RUMBLEONLY: return "SHAKE_START_RUMBLEONLY";
    case ShakeCommand_t::SHAKE_START_NORUMBLE: return "SHAKE_START_NORUMBLE";
    case ShakeCommand_t::SHAKE_DURATION: return "SHAKE_DURATION";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ShopItemViewMode_t v) noexcept {
    switch (v) {
    case ShopItemViewMode_t::SHOP_VIEW_MODE_LIST: return "SHOP_VIEW_MODE_LIST";
    case ShopItemViewMode_t::SHOP_VIEW_MODE_GRID: return "SHOP_VIEW_MODE_GRID";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SignonState_t v) noexcept {
    switch (v) {
    case SignonState_t::SIGNONSTATE_NONE: return "SIGNONSTATE_NONE";
    case SignonState_t::SIGNONSTATE_CHALLENGE: return "SIGNONSTATE_CHALLENGE";
    case SignonState_t::SIGNONSTATE_CONNECTED: return "SIGNONSTATE_CONNECTED";
    case SignonState_t::SIGNONSTATE_NEW: return "SIGNONSTATE_NEW";
    case SignonState_t::SIGNONSTATE_PRESPAWN: return "SIGNONSTATE_PRESPAWN";
    case SignonState_t::SIGNONSTATE_SPAWN: return "SIGNONSTATE_SPAWN";
    case SignonState_t::SIGNONSTATE_FULL: return "SIGNONSTATE_FULL";
    case SignonState_t::SIGNONSTATE_CHANGELEVEL: return "SIGNONSTATE_CHANGELEVEL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SolidType_t v) noexcept {
    switch (v) {
    case SolidType_t::SOLID_NONE: return "SOLID_NONE";
    case SolidType_t::SOLID_BSP: return "SOLID_BSP";
    case SolidType_t::SOLID_BBOX: return "SOLID_BBOX";
    case SolidType_t::SOLID_OBB: return "SOLID_OBB";
    case SolidType_t::SOLID_SPHERE: return "SOLID_SPHERE";
    case SolidType_t::SOLID_POINT: return "SOLID_POINT";
    case SolidType_t::SOLID_VPHYSICS: return "SOLID_VPHYSICS";
    case SolidType_t::SOLID_CAPSULE: return "SOLID_CAPSULE";
    case SolidType_t::SOLID_CYLINDER: return "SOLID_CYLINDER";
    case SolidType_t::SOLID_LAST: return "SOLID_LAST";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SpawnGroupFlags_t v) noexcept {
    switch (v) {
    case SpawnGroupFlags_t::SPAWN_GROUP_LOAD_ENTITIES_FROM_SAVE: return "SPAWN_GROUP_LOAD_ENTITIES_FROM_SAVE";
    case SpawnGroupFlags_t::SPAWN_GROUP_DONT_SPAWN_ENTITIES: return "SPAWN_GROUP_DONT_SPAWN_ENTITIES";
    case SpawnGroupFlags_t::SPAWN_GROUP_SYNCHRONOUS_SPAWN: return "SPAWN_GROUP_SYNCHRONOUS_SPAWN";
    case SpawnGroupFlags_t::SPAWN_GROUP_IS_INITIAL_SPAWN_GROUP: return "SPAWN_GROUP_IS_INITIAL_SPAWN_GROUP";
    case SpawnGroupFlags_t::SPAWN_GROUP_CREATE_CLIENT_ONLY_ENTITIES: return "SPAWN_GROUP_CREATE_CLIENT_ONLY_ENTITIES";
    case SpawnGroupFlags_t::SPAWN_GROUP_BLOCK_UNTIL_LOADED: return "SPAWN_GROUP_BLOCK_UNTIL_LOADED";
    case SpawnGroupFlags_t::SPAWN_GROUP_LOAD_STREAMING_DATA: return "SPAWN_GROUP_LOAD_STREAMING_DATA";
    case SpawnGroupFlags_t::SPAWN_GROUP_CREATE_NEW_SCENE_WORLD: return "SPAWN_GROUP_CREATE_NEW_SCENE_WORLD";
    case SpawnGroupFlags_t::SPAWN_GROUP_DONT_SAVE_RESTORE: return "SPAWN_GROUP_DONT_SAVE_RESTORE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(StanceType_t v) noexcept {
    switch (v) {
    case StanceType_t::STANCE_CURRENT: return "STANCE_CURRENT";
    case StanceType_t::STANCE_DEFAULT: return "STANCE_DEFAULT";
    case StanceType_t::STANCE_CROUCHING: return "STANCE_CROUCHING";
    case StanceType_t::STANCE_PRONE: return "STANCE_PRONE";
    case StanceType_t::NUM_STANCES: return "NUM_STANCES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SubclassVDataChangeType_t v) noexcept {
    switch (v) {
    case SubclassVDataChangeType_t::SUBCLASS_VDATA_CREATED: return "SUBCLASS_VDATA_CREATED";
    case SubclassVDataChangeType_t::SUBCLASS_VDATA_SUBCLASS_CHANGED: return "SUBCLASS_VDATA_SUBCLASS_CHANGED";
    case SubclassVDataChangeType_t::SUBCLASS_VDATA_RELOADED: return "SUBCLASS_VDATA_RELOADED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SurroundingBoundsType_t v) noexcept {
    switch (v) {
    case SurroundingBoundsType_t::USE_OBB_COLLISION_BOUNDS: return "USE_OBB_COLLISION_BOUNDS";
    case SurroundingBoundsType_t::USE_BEST_COLLISION_BOUNDS: return "USE_BEST_COLLISION_BOUNDS";
    case SurroundingBoundsType_t::USE_HITBOXES: return "USE_HITBOXES";
    case SurroundingBoundsType_t::USE_SPECIFIED_BOUNDS: return "USE_SPECIFIED_BOUNDS";
    case SurroundingBoundsType_t::USE_GAME_CODE: return "USE_GAME_CODE";
    case SurroundingBoundsType_t::USE_ROTATION_EXPANDED_BOUNDS: return "USE_ROTATION_EXPANDED_BOUNDS";
    case SurroundingBoundsType_t::USE_ROTATION_EXPANDED_ORIENTED_BOUNDS: return "USE_ROTATION_EXPANDED_ORIENTED_BOUNDS";
    case SurroundingBoundsType_t::USE_COLLISION_BOUNDS_NEVER_VPHYSICS: return "USE_COLLISION_BOUNDS_NEVER_VPHYSICS";
    case SurroundingBoundsType_t::USE_ROTATION_EXPANDED_SEQUENCE_BOUNDS: return "USE_ROTATION_EXPANDED_SEQUENCE_BOUNDS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(TOGGLE_STATE v) noexcept {
    switch (v) {
    case TOGGLE_STATE::TS_AT_TOP: return "TS_AT_TOP";
    case TOGGLE_STATE::TS_AT_BOTTOM: return "TS_AT_BOTTOM";
    case TOGGLE_STATE::TS_GOING_UP: return "TS_GOING_UP";
    case TOGGLE_STATE::TS_GOING_DOWN: return "TS_GOING_DOWN";
    }
    return std::string_view{};
}
constexpr std::string_view Name(TRAIN_CODE v) noexcept {
    switch (v) {
    case TRAIN_CODE::TRAIN_SAFE: return "TRAIN_SAFE";
    case TRAIN_CODE::TRAIN_BLOCKING: return "TRAIN_BLOCKING";
    case TRAIN_CODE::TRAIN_FOLLOWING: return "TRAIN_FOLLOWING";
    }
    return std::string_view{};
}
constexpr std::string_view Name(TakeDamageFlags_t v) noexcept {
    switch (v) {
    case TakeDamageFlags_t::DFLAG_NONE: return "DFLAG_NONE";
    case TakeDamageFlags_t::DFLAG_SUPPRESS_HEALTH_CHANGES: return "DFLAG_SUPPRESS_HEALTH_CHANGES";
    case TakeDamageFlags_t::DFLAG_SUPPRESS_PHYSICS_FORCE: return "DFLAG_SUPPRESS_PHYSICS_FORCE";
    case TakeDamageFlags_t::DFLAG_SUPPRESS_EFFECTS: return "DFLAG_SUPPRESS_EFFECTS";
    case TakeDamageFlags_t::DFLAG_PREVENT_DEATH: return "DFLAG_PREVENT_DEATH";
    case TakeDamageFlags_t::DFLAG_FORCE_DEATH: return "DFLAG_FORCE_DEATH";
    case TakeDamageFlags_t::DFLAG_ALWAYS_GIB: return "DFLAG_ALWAYS_GIB";
    case TakeDamageFlags_t::DFLAG_NEVER_GIB: return "DFLAG_NEVER_GIB";
    case TakeDamageFlags_t::DFLAG_REMOVE_NO_RAGDOLL: return "DFLAG_REMOVE_NO_RAGDOLL";
    case TakeDamageFlags_t::DFLAG_SUPPRESS_DAMAGE_MODIFICATION: return "DFLAG_SUPPRESS_DAMAGE_MODIFICATION";
    case TakeDamageFlags_t::DFLAG_ALWAYS_FIRE_DAMAGE_EVENTS: return "DFLAG_ALWAYS_FIRE_DAMAGE_EVENTS";
    case TakeDamageFlags_t::DFLAG_RADIUS_DMG: return "DFLAG_RADIUS_DMG";
    case TakeDamageFlags_t::DFLAG_FORCEREDUCEARMOR_DMG: return "DFLAG_FORCEREDUCEARMOR_DMG";
    case TakeDamageFlags_t::DFLAG_SUPPRESS_INTERRUPT_FLINCH: return "DFLAG_SUPPRESS_INTERRUPT_FLINCH";
    case TakeDamageFlags_t::DFLAG_IGNORE_DESTRUCTIBLE_PARTS: return "DFLAG_IGNORE_DESTRUCTIBLE_PARTS";
    case TakeDamageFlags_t::DFLAG_SUPPRESS_BREAKABLES: return "DFLAG_SUPPRESS_BREAKABLES";
    case TakeDamageFlags_t::DFLAG_FORCE_PHYSICS_FORCE: return "DFLAG_FORCE_PHYSICS_FORCE";
    case TakeDamageFlags_t::DFLAG_SUPPRESS_SCREENSPACE_DAMAGE_FX: return "DFLAG_SUPPRESS_SCREENSPACE_DAMAGE_FX";
    case TakeDamageFlags_t::DFLAG_ALLOW_NON_AUTHORITATIVE: return "DFLAG_ALLOW_NON_AUTHORITATIVE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(TimelineCompression_t v) noexcept {
    switch (v) {
    case TimelineCompression_t::TIMELINE_COMPRESSION_SUM: return "TIMELINE_COMPRESSION_SUM";
    case TimelineCompression_t::TIMELINE_COMPRESSION_COUNT_PER_INTERVAL: return "TIMELINE_COMPRESSION_COUNT_PER_INTERVAL";
    case TimelineCompression_t::TIMELINE_COMPRESSION_AVERAGE: return "TIMELINE_COMPRESSION_AVERAGE";
    case TimelineCompression_t::TIMELINE_COMPRESSION_AVERAGE_BLEND: return "TIMELINE_COMPRESSION_AVERAGE_BLEND";
    case TimelineCompression_t::TIMELINE_COMPRESSION_TOTAL: return "TIMELINE_COMPRESSION_TOTAL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(Touch_t v) noexcept {
    switch (v) {
    case Touch_t::touch_none: return "touch_none";
    case Touch_t::touch_player_only: return "touch_player_only";
    case Touch_t::touch_npc_only: return "touch_npc_only";
    case Touch_t::touch_player_or_npc: return "touch_player_or_npc";
    case Touch_t::touch_player_or_npc_or_physicsprop: return "touch_player_or_npc_or_physicsprop";
    }
    return std::string_view{};
}
constexpr std::string_view Name(TowerState_t v) noexcept {
    switch (v) {
    case TowerState_t::TOWER_STATE_ACTIVE: return "TOWER_STATE_ACTIVE";
    case TowerState_t::TOWER_STATE_SELECTED: return "TOWER_STATE_SELECTED";
    case TowerState_t::TOWER_STATE_INACTIVE: return "TOWER_STATE_INACTIVE";
    case TowerState_t::TOWER_STATE_NO_BEAM_MOVEMENT: return "TOWER_STATE_NO_BEAM_MOVEMENT";
    case TowerState_t::TOWER_STATE_ACTIVE_CHANNELED: return "TOWER_STATE_ACTIVE_CHANNELED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(TrackOrientationType_t v) noexcept {
    switch (v) {
    case TrackOrientationType_t::TrackOrientation_Fixed: return "TrackOrientation_Fixed";
    case TrackOrientationType_t::TrackOrientation_FacePath: return "TrackOrientation_FacePath";
    case TrackOrientationType_t::TrackOrientation_FacePathAngles: return "TrackOrientation_FacePathAngles";
    }
    return std::string_view{};
}
constexpr std::string_view Name(TrainOrientationType_t v) noexcept {
    switch (v) {
    case TrainOrientationType_t::TrainOrientation_Fixed: return "TrainOrientation_Fixed";
    case TrainOrientationType_t::TrainOrientation_AtPathTracks: return "TrainOrientation_AtPathTracks";
    case TrainOrientationType_t::TrainOrientation_LinearBlend: return "TrainOrientation_LinearBlend";
    case TrainOrientationType_t::TrainOrientation_EaseInEaseOut: return "TrainOrientation_EaseInEaseOut";
    }
    return std::string_view{};
}
constexpr std::string_view Name(TrainVelocityType_t v) noexcept {
    switch (v) {
    case TrainVelocityType_t::TrainVelocity_Instantaneous: return "TrainVelocity_Instantaneous";
    case TrainVelocityType_t::TrainVelocity_LinearBlend: return "TrainVelocity_LinearBlend";
    case TrainVelocityType_t::TrainVelocity_EaseInEaseOut: return "TrainVelocity_EaseInEaseOut";
    }
    return std::string_view{};
}
constexpr std::string_view Name(UnitFilterResult v) noexcept {
    switch (v) {
    case UnitFilterResult::UF_SUCCESS: return "UF_SUCCESS";
    case UnitFilterResult::UF_FAIL_FRIENDLY: return "UF_FAIL_FRIENDLY";
    case UnitFilterResult::UF_FAIL_ENEMY: return "UF_FAIL_ENEMY";
    case UnitFilterResult::UF_FAIL_HERO: return "UF_FAIL_HERO";
    case UnitFilterResult::UF_FAIL_CONSIDERED_HERO: return "UF_FAIL_CONSIDERED_HERO";
    case UnitFilterResult::UF_FAIL_CREEP: return "UF_FAIL_CREEP";
    case UnitFilterResult::UF_FAIL_BUILDING: return "UF_FAIL_BUILDING";
    case UnitFilterResult::UF_FAIL_COURIER: return "UF_FAIL_COURIER";
    case UnitFilterResult::UF_FAIL_OTHER: return "UF_FAIL_OTHER";
    case UnitFilterResult::UF_FAIL_ANCIENT: return "UF_FAIL_ANCIENT";
    case UnitFilterResult::UF_FAIL_ILLUSION: return "UF_FAIL_ILLUSION";
    case UnitFilterResult::UF_FAIL_SUMMONED: return "UF_FAIL_SUMMONED";
    case UnitFilterResult::UF_FAIL_DOMINATED: return "UF_FAIL_DOMINATED";
    case UnitFilterResult::UF_FAIL_MELEE: return "UF_FAIL_MELEE";
    case UnitFilterResult::UF_FAIL_RANGED: return "UF_FAIL_RANGED";
    case UnitFilterResult::UF_FAIL_DEAD: return "UF_FAIL_DEAD";
    case UnitFilterResult::UF_FAIL_MAGIC_IMMUNE_ALLY: return "UF_FAIL_MAGIC_IMMUNE_ALLY";
    case UnitFilterResult::UF_FAIL_MAGIC_IMMUNE_ENEMY: return "UF_FAIL_MAGIC_IMMUNE_ENEMY";
    case UnitFilterResult::UF_FAIL_INVULNERABLE: return "UF_FAIL_INVULNERABLE";
    case UnitFilterResult::UF_FAIL_IN_FOW: return "UF_FAIL_IN_FOW";
    case UnitFilterResult::UF_FAIL_INVISIBLE: return "UF_FAIL_INVISIBLE";
    case UnitFilterResult::UF_FAIL_NOT_PLAYER_CONTROLLED: return "UF_FAIL_NOT_PLAYER_CONTROLLED";
    case UnitFilterResult::UF_FAIL_ATTACK_IMMUNE: return "UF_FAIL_ATTACK_IMMUNE";
    case UnitFilterResult::UF_FAIL_CUSTOM: return "UF_FAIL_CUSTOM";
    case UnitFilterResult::UF_FAIL_INVALID_LOCATION: return "UF_FAIL_INVALID_LOCATION";
    case UnitFilterResult::UF_FAIL_DISABLE_HELP: return "UF_FAIL_DISABLE_HELP";
    case UnitFilterResult::UF_FAIL_OUT_OF_WORLD: return "UF_FAIL_OUT_OF_WORLD";
    case UnitFilterResult::UF_FAIL_NIGHTMARED: return "UF_FAIL_NIGHTMARED";
    case UnitFilterResult::UF_FAIL_OBSTRUCTED: return "UF_FAIL_OBSTRUCTED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ValueRemapperHapticsType_t v) noexcept {
    switch (v) {
    case ValueRemapperHapticsType_t::HaticsType_Default: return "HaticsType_Default";
    case ValueRemapperHapticsType_t::HaticsType_None: return "HaticsType_None";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ValueRemapperInputType_t v) noexcept {
    switch (v) {
    case ValueRemapperInputType_t::InputType_PlayerShootPosition: return "InputType_PlayerShootPosition";
    case ValueRemapperInputType_t::InputType_PlayerShootPositionAroundAxis: return "InputType_PlayerShootPositionAroundAxis";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ValueRemapperMomentumType_t v) noexcept {
    switch (v) {
    case ValueRemapperMomentumType_t::MomentumType_None: return "MomentumType_None";
    case ValueRemapperMomentumType_t::MomentumType_Friction: return "MomentumType_Friction";
    case ValueRemapperMomentumType_t::MomentumType_SpringTowardSnapValue: return "MomentumType_SpringTowardSnapValue";
    case ValueRemapperMomentumType_t::MomentumType_SpringAwayFromSnapValue: return "MomentumType_SpringAwayFromSnapValue";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ValueRemapperOutputType_t v) noexcept {
    switch (v) {
    case ValueRemapperOutputType_t::OutputType_AnimationCycle: return "OutputType_AnimationCycle";
    case ValueRemapperOutputType_t::OutputType_RotationX: return "OutputType_RotationX";
    case ValueRemapperOutputType_t::OutputType_RotationY: return "OutputType_RotationY";
    case ValueRemapperOutputType_t::OutputType_RotationZ: return "OutputType_RotationZ";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ValueRemapperRatchetType_t v) noexcept {
    switch (v) {
    case ValueRemapperRatchetType_t::RatchetType_Absolute: return "RatchetType_Absolute";
    case ValueRemapperRatchetType_t::RatchetType_EachEngage: return "RatchetType_EachEngage";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VoiceDataFormat_t v) noexcept {
    switch (v) {
    case VoiceDataFormat_t::VOICEDATA_FORMAT_STEAM: return "VOICEDATA_FORMAT_STEAM";
    case VoiceDataFormat_t::VOICEDATA_FORMAT_ENGINE: return "VOICEDATA_FORMAT_ENGINE";
    case VoiceDataFormat_t::VOICEDATA_FORMAT_OPUS: return "VOICEDATA_FORMAT_OPUS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(WaterLevel_t v) noexcept {
    switch (v) {
    case WaterLevel_t::WL_NotInWater: return "WL_NotInWater";
    case WaterLevel_t::WL_Feet: return "WL_Feet";
    case WaterLevel_t::WL_Waist: return "WL_Waist";
    case WaterLevel_t::WL_Chest: return "WL_Chest";
    case WaterLevel_t::WL_FullyUnderwater: return "WL_FullyUnderwater";
    case WaterLevel_t::WL_Count: return "WL_Count";
    }
    return std::string_view{};
}
constexpr std::string_view Name(WeaponAttackType_t v) noexcept {
    switch (v) {
    case WeaponAttackType_t::eInvalid: return "eInvalid";
    case WeaponAttackType_t::ePrimary: return "ePrimary";
    case WeaponAttackType_t::eSecondary: return "eSecondary";
    case WeaponAttackType_t::eCount: return "eCount";
    }
    return std::string_view{};
}
constexpr std::string_view Name(WeaponSound_t v) noexcept {
    switch (v) {
    case WeaponSound_t::WEAPON_SOUND_EMPTY: return "WEAPON_SOUND_EMPTY";
    case WeaponSound_t::WEAPON_SOUND_SECONDARY_EMPTY: return "WEAPON_SOUND_SECONDARY_EMPTY";
    case WeaponSound_t::WEAPON_SOUND_SINGLE: return "WEAPON_SOUND_SINGLE";
    case WeaponSound_t::WEAPON_SOUND_SECONDARY_ATTACK: return "WEAPON_SOUND_SECONDARY_ATTACK";
    case WeaponSound_t::WEAPON_SOUND_MELEE_MISS: return "WEAPON_SOUND_MELEE_MISS";
    case WeaponSound_t::WEAPON_SOUND_MELEE_HIT: return "WEAPON_SOUND_MELEE_HIT";
    case WeaponSound_t::WEAPON_SOUND_MELEE_HIT_WORLD: return "WEAPON_SOUND_MELEE_HIT_WORLD";
    case WeaponSound_t::WEAPON_SOUND_MELEE_HIT_PLAYER: return "WEAPON_SOUND_MELEE_HIT_PLAYER";
    case WeaponSound_t::WEAPON_SOUND_MELEE_HIT_NPC: return "WEAPON_SOUND_MELEE_HIT_NPC";
    case WeaponSound_t::WEAPON_SOUND_SPECIAL1: return "WEAPON_SOUND_SPECIAL1";
    case WeaponSound_t::WEAPON_SOUND_SPECIAL2: return "WEAPON_SOUND_SPECIAL2";
    case WeaponSound_t::WEAPON_SOUND_SPECIAL3: return "WEAPON_SOUND_SPECIAL3";
    case WeaponSound_t::WEAPON_SOUND_NEARLYEMPTY: return "WEAPON_SOUND_NEARLYEMPTY";
    case WeaponSound_t::WEAPON_SOUND_IMPACT: return "WEAPON_SOUND_IMPACT";
    case WeaponSound_t::WEAPON_SOUND_REFLECT: return "WEAPON_SOUND_REFLECT";
    case WeaponSound_t::WEAPON_SOUND_SECONDARY_IMPACT: return "WEAPON_SOUND_SECONDARY_IMPACT";
    case WeaponSound_t::WEAPON_SOUND_SECONDARY_REFLECT: return "WEAPON_SOUND_SECONDARY_REFLECT";
    case WeaponSound_t::WEAPON_SOUND_NUM_TYPES: return "WEAPON_SOUND_NUM_TYPES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(WeaponSwitchReason_t v) noexcept {
    switch (v) {
    case WeaponSwitchReason_t::eDrawn: return "eDrawn";
    case WeaponSwitchReason_t::eEquipped: return "eEquipped";
    case WeaponSwitchReason_t::eUserInitiatedSwitchToLast: return "eUserInitiatedSwitchToLast";
    case WeaponSwitchReason_t::eUserInitiatedUIKeyPress: return "eUserInitiatedUIKeyPress";
    }
    return std::string_view{};
}
constexpr std::string_view Name(WorldTextPanelHorizontalAlign_t v) noexcept {
    switch (v) {
    case WorldTextPanelHorizontalAlign_t::WORLDTEXT_HORIZONTAL_ALIGN_LEFT: return "WORLDTEXT_HORIZONTAL_ALIGN_LEFT";
    case WorldTextPanelHorizontalAlign_t::WORLDTEXT_HORIZONTAL_ALIGN_CENTER: return "WORLDTEXT_HORIZONTAL_ALIGN_CENTER";
    case WorldTextPanelHorizontalAlign_t::WORLDTEXT_HORIZONTAL_ALIGN_RIGHT: return "WORLDTEXT_HORIZONTAL_ALIGN_RIGHT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(WorldTextPanelOrientation_t v) noexcept {
    switch (v) {
    case WorldTextPanelOrientation_t::WORLDTEXT_ORIENTATION_DEFAULT: return "WORLDTEXT_ORIENTATION_DEFAULT";
    case WorldTextPanelOrientation_t::WORLDTEXT_ORIENTATION_FACEUSER: return "WORLDTEXT_ORIENTATION_FACEUSER";
    case WorldTextPanelOrientation_t::WORLDTEXT_ORIENTATION_FACEUSER_UPRIGHT: return "WORLDTEXT_ORIENTATION_FACEUSER_UPRIGHT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(WorldTextPanelVerticalAlign_t v) noexcept {
    switch (v) {
    case WorldTextPanelVerticalAlign_t::WORLDTEXT_VERTICAL_ALIGN_TOP: return "WORLDTEXT_VERTICAL_ALIGN_TOP";
    case WorldTextPanelVerticalAlign_t::WORLDTEXT_VERTICAL_ALIGN_CENTER: return "WORLDTEXT_VERTICAL_ALIGN_CENTER";
    case WorldTextPanelVerticalAlign_t::WORLDTEXT_VERTICAL_ALIGN_BOTTOM: return "WORLDTEXT_VERTICAL_ALIGN_BOTTOM";
    }
    return std::string_view{};
}
constexpr std::string_view Name(attackfail v) noexcept {
    switch (v) {
    case attackfail::DOTA_ATTACK_RECORD_FAIL_NO: return "DOTA_ATTACK_RECORD_FAIL_NO";
    case attackfail::DOTA_ATTACK_RECORD_FAIL_TERRAIN_MISS: return "DOTA_ATTACK_RECORD_FAIL_TERRAIN_MISS";
    case attackfail::DOTA_ATTACK_RECORD_FAIL_SOURCE_MISS: return "DOTA_ATTACK_RECORD_FAIL_SOURCE_MISS";
    case attackfail::DOTA_ATTACK_RECORD_FAIL_TARGET_EVADED: return "DOTA_ATTACK_RECORD_FAIL_TARGET_EVADED";
    case attackfail::DOTA_ATTACK_RECORD_FAIL_TARGET_INVULNERABLE: return "DOTA_ATTACK_RECORD_FAIL_TARGET_INVULNERABLE";
    case attackfail::DOTA_ATTACK_RECORD_FAIL_TARGET_OUT_OF_RANGE: return "DOTA_ATTACK_RECORD_FAIL_TARGET_OUT_OF_RANGE";
    case attackfail::DOTA_ATTACK_RECORD_CANNOT_FAIL: return "DOTA_ATTACK_RECORD_CANNOT_FAIL";
    case attackfail::DOTA_ATTACK_RECORD_FAIL_BLOCKED_BY_OBSTRUCTION: return "DOTA_ATTACK_RECORD_FAIL_BLOCKED_BY_OBSTRUCTION";
    }
    return std::string_view{};
}
constexpr std::string_view Name(attributeprovidertypes_t v) noexcept {
    switch (v) {
    case attributeprovidertypes_t::PROVIDER_GENERIC: return "PROVIDER_GENERIC";
    case attributeprovidertypes_t::PROVIDER_WEAPON: return "PROVIDER_WEAPON";
    }
    return std::string_view{};
}
constexpr std::string_view Name(dotaunitorder_t v) noexcept {
    switch (v) {
    case dotaunitorder_t::DOTA_UNIT_ORDER_NONE: return "DOTA_UNIT_ORDER_NONE";
    case dotaunitorder_t::DOTA_UNIT_ORDER_MOVE_TO_POSITION: return "DOTA_UNIT_ORDER_MOVE_TO_POSITION";
    case dotaunitorder_t::DOTA_UNIT_ORDER_MOVE_TO_TARGET: return "DOTA_UNIT_ORDER_MOVE_TO_TARGET";
    case dotaunitorder_t::DOTA_UNIT_ORDER_ATTACK_MOVE: return "DOTA_UNIT_ORDER_ATTACK_MOVE";
    case dotaunitorder_t::DOTA_UNIT_ORDER_ATTACK_TARGET: return "DOTA_UNIT_ORDER_ATTACK_TARGET";
    case dotaunitorder_t::DOTA_UNIT_ORDER_CAST_POSITION: return "DOTA_UNIT_ORDER_CAST_POSITION";
    case dotaunitorder_t::DOTA_UNIT_ORDER_CAST_TARGET: return "DOTA_UNIT_ORDER_CAST_TARGET";
    case dotaunitorder_t::DOTA_UNIT_ORDER_CAST_TARGET_TREE: return "DOTA_UNIT_ORDER_CAST_TARGET_TREE";
    case dotaunitorder_t::DOTA_UNIT_ORDER_CAST_NO_TARGET: return "DOTA_UNIT_ORDER_CAST_NO_TARGET";
    case dotaunitorder_t::DOTA_UNIT_ORDER_CAST_TOGGLE: return "DOTA_UNIT_ORDER_CAST_TOGGLE";
    case dotaunitorder_t::DOTA_UNIT_ORDER_HOLD_POSITION: return "DOTA_UNIT_ORDER_HOLD_POSITION";
    case dotaunitorder_t::DOTA_UNIT_ORDER_TRAIN_ABILITY: return "DOTA_UNIT_ORDER_TRAIN_ABILITY";
    case dotaunitorder_t::DOTA_UNIT_ORDER_DROP_ITEM: return "DOTA_UNIT_ORDER_DROP_ITEM";
    case dotaunitorder_t::DOTA_UNIT_ORDER_GIVE_ITEM: return "DOTA_UNIT_ORDER_GIVE_ITEM";
    case dotaunitorder_t::DOTA_UNIT_ORDER_PICKUP_ITEM: return "DOTA_UNIT_ORDER_PICKUP_ITEM";
    case dotaunitorder_t::DOTA_UNIT_ORDER_PICKUP_RUNE: return "DOTA_UNIT_ORDER_PICKUP_RUNE";
    case dotaunitorder_t::DOTA_UNIT_ORDER_PURCHASE_ITEM: return "DOTA_UNIT_ORDER_PURCHASE_ITEM";
    case dotaunitorder_t::DOTA_UNIT_ORDER_SELL_ITEM: return "DOTA_UNIT_ORDER_SELL_ITEM";
    case dotaunitorder_t::DOTA_UNIT_ORDER_DISASSEMBLE_ITEM: return "DOTA_UNIT_ORDER_DISASSEMBLE_ITEM";
    case dotaunitorder_t::DOTA_UNIT_ORDER_MOVE_ITEM: return "DOTA_UNIT_ORDER_MOVE_ITEM";
    case dotaunitorder_t::DOTA_UNIT_ORDER_CAST_TOGGLE_AUTO: return "DOTA_UNIT_ORDER_CAST_TOGGLE_AUTO";
    case dotaunitorder_t::DOTA_UNIT_ORDER_STOP: return "DOTA_UNIT_ORDER_STOP";
    case dotaunitorder_t::DOTA_UNIT_ORDER_TAUNT: return "DOTA_UNIT_ORDER_TAUNT";
    case dotaunitorder_t::DOTA_UNIT_ORDER_BUYBACK: return "DOTA_UNIT_ORDER_BUYBACK";
    case dotaunitorder_t::DOTA_UNIT_ORDER_GLYPH: return "DOTA_UNIT_ORDER_GLYPH";
    case dotaunitorder_t::DOTA_UNIT_ORDER_EJECT_ITEM_FROM_STASH: return "DOTA_UNIT_ORDER_EJECT_ITEM_FROM_STASH";
    case dotaunitorder_t::DOTA_UNIT_ORDER_CAST_RUNE: return "DOTA_UNIT_ORDER_CAST_RUNE";
    case dotaunitorder_t::DOTA_UNIT_ORDER_PING_ABILITY: return "DOTA_UNIT_ORDER_PING_ABILITY";
    case dotaunitorder_t::DOTA_UNIT_ORDER_MOVE_TO_DIRECTION: return "DOTA_UNIT_ORDER_MOVE_TO_DIRECTION";
    case dotaunitorder_t::DOTA_UNIT_ORDER_PATROL: return "DOTA_UNIT_ORDER_PATROL";
    case dotaunitorder_t::DOTA_UNIT_ORDER_VECTOR_TARGET_POSITION: return "DOTA_UNIT_ORDER_VECTOR_TARGET_POSITION";
    case dotaunitorder_t::DOTA_UNIT_ORDER_RADAR: return "DOTA_UNIT_ORDER_RADAR";
    case dotaunitorder_t::DOTA_UNIT_ORDER_SET_ITEM_COMBINE_LOCK: return "DOTA_UNIT_ORDER_SET_ITEM_COMBINE_LOCK";
    case dotaunitorder_t::DOTA_UNIT_ORDER_CONTINUE: return "DOTA_UNIT_ORDER_CONTINUE";
    case dotaunitorder_t::DOTA_UNIT_ORDER_VECTOR_TARGET_CANCELED: return "DOTA_UNIT_ORDER_VECTOR_TARGET_CANCELED";
    case dotaunitorder_t::DOTA_UNIT_ORDER_CAST_RIVER_PAINT: return "DOTA_UNIT_ORDER_CAST_RIVER_PAINT";
    case dotaunitorder_t::DOTA_UNIT_ORDER_PREGAME_ADJUST_ITEM_ASSIGNMENT: return "DOTA_UNIT_ORDER_PREGAME_ADJUST_ITEM_ASSIGNMENT";
    case dotaunitorder_t::DOTA_UNIT_ORDER_DROP_ITEM_AT_FOUNTAIN: return "DOTA_UNIT_ORDER_DROP_ITEM_AT_FOUNTAIN";
    case dotaunitorder_t::DOTA_UNIT_ORDER_TAKE_ITEM_FROM_NEUTRAL_ITEM_STASH: return "DOTA_UNIT_ORDER_TAKE_ITEM_FROM_NEUTRAL_ITEM_STASH";
    case dotaunitorder_t::DOTA_UNIT_ORDER_MOVE_RELATIVE: return "DOTA_UNIT_ORDER_MOVE_RELATIVE";
    case dotaunitorder_t::DOTA_UNIT_ORDER_CAST_TOGGLE_ALT: return "DOTA_UNIT_ORDER_CAST_TOGGLE_ALT";
    case dotaunitorder_t::DOTA_UNIT_ORDER_CONSUME_ITEM: return "DOTA_UNIT_ORDER_CONSUME_ITEM";
    case dotaunitorder_t::DOTA_UNIT_ORDER_SET_ITEM_MARK_FOR_SELL: return "DOTA_UNIT_ORDER_SET_ITEM_MARK_FOR_SELL";
    case dotaunitorder_t::DOTA_UNIT_ORDER_INTERACT_WITH_TARGET: return "DOTA_UNIT_ORDER_INTERACT_WITH_TARGET";
    }
    return std::string_view{};
}
constexpr std::string_view Name(eEconItemOrigin v) noexcept {
    switch (v) {
    case eEconItemOrigin::kEconItemOrigin_Invalid: return "kEconItemOrigin_Invalid";
    case eEconItemOrigin::kEconItemOrigin_Drop: return "kEconItemOrigin_Drop";
    case eEconItemOrigin::kEconItemOrigin_Achievement: return "kEconItemOrigin_Achievement";
    case eEconItemOrigin::kEconItemOrigin_Purchased: return "kEconItemOrigin_Purchased";
    case eEconItemOrigin::kEconItemOrigin_Traded: return "kEconItemOrigin_Traded";
    case eEconItemOrigin::kEconItemOrigin_Crafted: return "kEconItemOrigin_Crafted";
    case eEconItemOrigin::kEconItemOrigin_StorePromotion: return "kEconItemOrigin_StorePromotion";
    case eEconItemOrigin::kEconItemOrigin_Gifted: return "kEconItemOrigin_Gifted";
    case eEconItemOrigin::kEconItemOrigin_SupportGranted: return "kEconItemOrigin_SupportGranted";
    case eEconItemOrigin::kEconItemOrigin_FoundInCrate: return "kEconItemOrigin_FoundInCrate";
    case eEconItemOrigin::kEconItemOrigin_Earned: return "kEconItemOrigin_Earned";
    case eEconItemOrigin::kEconItemOrigin_ThirdPartyPromotion: return "kEconItemOrigin_ThirdPartyPromotion";
    case eEconItemOrigin::kEconItemOrigin_GiftWrapped: return "kEconItemOrigin_GiftWrapped";
    case eEconItemOrigin::kEconItemOrigin_HalloweenDrop: return "kEconItemOrigin_HalloweenDrop";
    case eEconItemOrigin::kEconItemOrigin_PackageItem: return "kEconItemOrigin_PackageItem";
    case eEconItemOrigin::kEconItemOrigin_Foreign: return "kEconItemOrigin_Foreign";
    case eEconItemOrigin::kEconItemOrigin_CDKey: return "kEconItemOrigin_CDKey";
    case eEconItemOrigin::kEconItemOrigin_CollectionReward: return "kEconItemOrigin_CollectionReward";
    case eEconItemOrigin::kEconItemOrigin_PreviewItem: return "kEconItemOrigin_PreviewItem";
    case eEconItemOrigin::kEconItemOrigin_SteamWorkshopContribution: return "kEconItemOrigin_SteamWorkshopContribution";
    case eEconItemOrigin::kEconItemOrigin_PeriodicScoreReward: return "kEconItemOrigin_PeriodicScoreReward";
    case eEconItemOrigin::kEconItemOrigin_Recycling: return "kEconItemOrigin_Recycling";
    case eEconItemOrigin::kEconItemOrigin_TournamentDrop: return "kEconItemOrigin_TournamentDrop";
    case eEconItemOrigin::kEconItemOrigin_PassportReward: return "kEconItemOrigin_PassportReward";
    case eEconItemOrigin::kEconItemOrigin_TutorialDrop: return "kEconItemOrigin_TutorialDrop";
    case eEconItemOrigin::kEconItemOrigin_RecipeOutput: return "kEconItemOrigin_RecipeOutput";
    case eEconItemOrigin::kEconItemOrigin_GemExtract: return "kEconItemOrigin_GemExtract";
    case eEconItemOrigin::kEconItemOrigin_EventPointReward: return "kEconItemOrigin_EventPointReward";
    case eEconItemOrigin::kEconItemOrigin_ItemRedemption: return "kEconItemOrigin_ItemRedemption";
    case eEconItemOrigin::kEconItemOrigin_FantasyTicketRefund: return "kEconItemOrigin_FantasyTicketRefund";
    case eEconItemOrigin::kEconItemOrigin_VictoryPredictionReward: return "kEconItemOrigin_VictoryPredictionReward";
    case eEconItemOrigin::kEconItemOrigin_AssassinEventReward: return "kEconItemOrigin_AssassinEventReward";
    case eEconItemOrigin::kEconItemOrigin_CompendiumReward: return "kEconItemOrigin_CompendiumReward";
    case eEconItemOrigin::kEconItemOrigin_CompendiumDrop: return "kEconItemOrigin_CompendiumDrop";
    case eEconItemOrigin::kEconItemOrigin_MysteryItem: return "kEconItemOrigin_MysteryItem";
    case eEconItemOrigin::kEconItemOrigin_UnpackedFromBundle: return "kEconItemOrigin_UnpackedFromBundle";
    case eEconItemOrigin::kEconItemOrigin_WonFromWeeklyGame: return "kEconItemOrigin_WonFromWeeklyGame";
    case eEconItemOrigin::kEconItemOrigin_SeasonalItemGrant: return "kEconItemOrigin_SeasonalItemGrant";
    case eEconItemOrigin::kEconItemOrigin_PackOpening: return "kEconItemOrigin_PackOpening";
    case eEconItemOrigin::kEconItemOrigin_InitialGrant: return "kEconItemOrigin_InitialGrant";
    case eEconItemOrigin::kEconItemOrigin_MarketPurchase: return "kEconItemOrigin_MarketPurchase";
    case eEconItemOrigin::kEconItemOrigin_MarketRefunded: return "kEconItemOrigin_MarketRefunded";
    case eEconItemOrigin::kEconItemOrigin_LimitedDraft: return "kEconItemOrigin_LimitedDraft";
    case eEconItemOrigin::kEconItemOrigin_GauntletReward: return "kEconItemOrigin_GauntletReward";
    case eEconItemOrigin::kEconItemOrigin_CompendiumGift: return "kEconItemOrigin_CompendiumGift";
    case eEconItemOrigin::kEconItemOrigin_CandyShopPurchase: return "kEconItemOrigin_CandyShopPurchase";
    case eEconItemOrigin::kEconItemOrigin_Transmuted: return "kEconItemOrigin_Transmuted";
    case eEconItemOrigin::kEconItemOrigin_PurchaseWithCharges: return "kEconItemOrigin_PurchaseWithCharges";
    case eEconItemOrigin::kEconItemOrigin_Max: return "kEconItemOrigin_Max";
    }
    return std::string_view{};
}
constexpr std::string_view Name(eRollType v) noexcept {
    switch (v) {
    case eRollType::ROLL_NONE: return "ROLL_NONE";
    case eRollType::ROLL_STATS: return "ROLL_STATS";
    case eRollType::ROLL_CREDITS: return "ROLL_CREDITS";
    case eRollType::ROLL_LATE_JOIN_LOGO: return "ROLL_LATE_JOIN_LOGO";
    case eRollType::ROLL_OUTTRO: return "ROLL_OUTTRO";
    }
    return std::string_view{};
}
constexpr std::string_view Name(eSplinePushType v) noexcept {
    switch (v) {
    case eSplinePushType::k_eSplinePushAlong: return "k_eSplinePushAlong";
    case eSplinePushType::k_eSplinePushAway: return "k_eSplinePushAway";
    case eSplinePushType::k_eSplinePushTowards: return "k_eSplinePushTowards";
    }
    return std::string_view{};
}
constexpr std::string_view Name(filter_t v) noexcept {
    switch (v) {
    case filter_t::FILTER_AND: return "FILTER_AND";
    case filter_t::FILTER_OR: return "FILTER_OR";
    }
    return std::string_view{};
}
constexpr std::string_view Name(modifierfunction v) noexcept {
    switch (v) {
    case modifierfunction::MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE: return "MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE";
    case modifierfunction::MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE_TARGET: return "MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE_TARGET";
    case modifierfunction::MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE_PROC: return "MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE_PROC";
    case modifierfunction::MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE_POST_CRIT: return "MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE_POST_CRIT";
    case modifierfunction::MODIFIER_PROPERTY_BASEATTACK_BONUSDAMAGE: return "MODIFIER_PROPERTY_BASEATTACK_BONUSDAMAGE";
    case modifierfunction::MODIFIER_PROPERTY_PROCATTACK_BONUS_DAMAGE_PHYSICAL: return "MODIFIER_PROPERTY_PROCATTACK_BONUS_DAMAGE_PHYSICAL";
    case modifierfunction::MODIFIER_PROPERTY_PROCATTACK_CONVERT_PHYSICAL_TO_MAGICAL: return "MODIFIER_PROPERTY_PROCATTACK_CONVERT_PHYSICAL_TO_MAGICAL";
    case modifierfunction::MODIFIER_PROPERTY_PROCATTACK_BONUS_DAMAGE_MAGICAL: return "MODIFIER_PROPERTY_PROCATTACK_BONUS_DAMAGE_MAGICAL";
    case modifierfunction::MODIFIER_PROPERTY_PROCATTACK_BONUS_DAMAGE_PURE: return "MODIFIER_PROPERTY_PROCATTACK_BONUS_DAMAGE_PURE";
    case modifierfunction::MODIFIER_PROPERTY_PROCATTACK_BONUS_DAMAGE_MAGICAL_TARGET: return "MODIFIER_PROPERTY_PROCATTACK_BONUS_DAMAGE_MAGICAL_TARGET";
    case modifierfunction::MODIFIER_PROPERTY_PROCATTACK_FEEDBACK: return "MODIFIER_PROPERTY_PROCATTACK_FEEDBACK";
    case modifierfunction::MODIFIER_PROPERTY_OVERRIDE_ATTACK_DAMAGE: return "MODIFIER_PROPERTY_OVERRIDE_ATTACK_DAMAGE";
    case modifierfunction::MODIFIER_PROPERTY_PRE_ATTACK: return "MODIFIER_PROPERTY_PRE_ATTACK";
    case modifierfunction::MODIFIER_PROPERTY_INVISIBILITY_LEVEL: return "MODIFIER_PROPERTY_INVISIBILITY_LEVEL";
    case modifierfunction::MODIFIER_PROPERTY_INVISIBILITY_ATTACK_BEHAVIOR_EXCEPTION: return "MODIFIER_PROPERTY_INVISIBILITY_ATTACK_BEHAVIOR_EXCEPTION";
    case modifierfunction::MODIFIER_PROPERTY_PERSISTENT_INVISIBILITY: return "MODIFIER_PROPERTY_PERSISTENT_INVISIBILITY";
    case modifierfunction::MODIFIER_PROPERTY_MOVESPEED_BONUS_CONSTANT: return "MODIFIER_PROPERTY_MOVESPEED_BONUS_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_MOVESPEED_BASE_OVERRIDE: return "MODIFIER_PROPERTY_MOVESPEED_BASE_OVERRIDE";
    case modifierfunction::MODIFIER_PROPERTY_MOVESPEED_MIN_OVERRIDE: return "MODIFIER_PROPERTY_MOVESPEED_MIN_OVERRIDE";
    case modifierfunction::MODIFIER_PROPERTY_MOVESPEED_MAX_OVERRIDE: return "MODIFIER_PROPERTY_MOVESPEED_MAX_OVERRIDE";
    case modifierfunction::MODIFIER_PROPERTY_MOVESPEED_BONUS_PERCENTAGE: return "MODIFIER_PROPERTY_MOVESPEED_BONUS_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_MOVESPEED_BONUS_PERCENTAGE_UNIQUE: return "MODIFIER_PROPERTY_MOVESPEED_BONUS_PERCENTAGE_UNIQUE";
    case modifierfunction::MODIFIER_PROPERTY_MOVESPEED_BONUS_UNIQUE: return "MODIFIER_PROPERTY_MOVESPEED_BONUS_UNIQUE";
    case modifierfunction::MODIFIER_PROPERTY_MOVESPEED_BONUS_UNIQUE_2: return "MODIFIER_PROPERTY_MOVESPEED_BONUS_UNIQUE_2";
    case modifierfunction::MODIFIER_PROPERTY_MOVESPEED_BONUS_CONSTANT_UNIQUE: return "MODIFIER_PROPERTY_MOVESPEED_BONUS_CONSTANT_UNIQUE";
    case modifierfunction::MODIFIER_PROPERTY_MOVESPEED_BONUS_CONSTANT_UNIQUE_2: return "MODIFIER_PROPERTY_MOVESPEED_BONUS_CONSTANT_UNIQUE_2";
    case modifierfunction::MODIFIER_PROPERTY_MOVESPEED_ABSOLUTE: return "MODIFIER_PROPERTY_MOVESPEED_ABSOLUTE";
    case modifierfunction::MODIFIER_PROPERTY_MOVESPEED_ABSOLUTE_MIN: return "MODIFIER_PROPERTY_MOVESPEED_ABSOLUTE_MIN";
    case modifierfunction::MODIFIER_PROPERTY_MOVESPEED_ABSOLUTE_MAX: return "MODIFIER_PROPERTY_MOVESPEED_ABSOLUTE_MAX";
    case modifierfunction::MODIFIER_PROPERTY_IGNORE_MOVESPEED_LIMIT: return "MODIFIER_PROPERTY_IGNORE_MOVESPEED_LIMIT";
    case modifierfunction::MODIFIER_PROPERTY_MOVESPEED_LIMIT: return "MODIFIER_PROPERTY_MOVESPEED_LIMIT";
    case modifierfunction::MODIFIER_PROPERTY_ATTACKSPEED_BASE_OVERRIDE: return "MODIFIER_PROPERTY_ATTACKSPEED_BASE_OVERRIDE";
    case modifierfunction::MODIFIER_PROPERTY_FIXED_ATTACK_RATE: return "MODIFIER_PROPERTY_FIXED_ATTACK_RATE";
    case modifierfunction::MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT: return "MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_IGNORE_ATTACKSPEED_LIMIT: return "MODIFIER_PROPERTY_IGNORE_ATTACKSPEED_LIMIT";
    case modifierfunction::MODIFIER_PROPERTY_COOLDOWN_REDUCTION_CONSTANT: return "MODIFIER_PROPERTY_COOLDOWN_REDUCTION_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_MANACOST_REDUCTION_CONSTANT: return "MODIFIER_PROPERTY_MANACOST_REDUCTION_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_HEALTHCOST_REDUCTION_CONSTANT: return "MODIFIER_PROPERTY_HEALTHCOST_REDUCTION_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_BASE_ATTACK_TIME_CONSTANT: return "MODIFIER_PROPERTY_BASE_ATTACK_TIME_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_BASE_ATTACK_TIME_CONSTANT_ADJUST: return "MODIFIER_PROPERTY_BASE_ATTACK_TIME_CONSTANT_ADJUST";
    case modifierfunction::MODIFIER_PROPERTY_BASE_ATTACK_TIME_PERCENTAGE: return "MODIFIER_PROPERTY_BASE_ATTACK_TIME_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_ATTACK_POINT_CONSTANT: return "MODIFIER_PROPERTY_ATTACK_POINT_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_BONUSDAMAGEOUTGOING_PERCENTAGE: return "MODIFIER_PROPERTY_BONUSDAMAGEOUTGOING_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE: return "MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE_ILLUSION: return "MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE_ILLUSION";
    case modifierfunction::MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE_ILLUSION_AMPLIFY: return "MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE_ILLUSION_AMPLIFY";
    case modifierfunction::MODIFIER_PROPERTY_TOTALDAMAGEOUTGOING_PERCENTAGE: return "MODIFIER_PROPERTY_TOTALDAMAGEOUTGOING_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_SPELL_AMPLIFY_PERCENTAGE: return "MODIFIER_PROPERTY_SPELL_AMPLIFY_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_SPELL_AMPLIFY_PERCENTAGE_UNIQUE: return "MODIFIER_PROPERTY_SPELL_AMPLIFY_PERCENTAGE_UNIQUE";
    case modifierfunction::MODIFIER_PROPERTY_SPELL_AMPLIFY_PERCENTAGE_UNIQUE_2: return "MODIFIER_PROPERTY_SPELL_AMPLIFY_PERCENTAGE_UNIQUE_2";
    case modifierfunction::MODIFIER_PROPERTY_SPELL_AMPLIFY_PERCENTAGE_TARGET: return "MODIFIER_PROPERTY_SPELL_AMPLIFY_PERCENTAGE_TARGET";
    case modifierfunction::MODIFIER_PROPERTY_HEAL_AMPLIFY_PERCENTAGE_SOURCE: return "MODIFIER_PROPERTY_HEAL_AMPLIFY_PERCENTAGE_SOURCE";
    case modifierfunction::MODIFIER_PROPERTY_HEAL_AMPLIFY_PERCENTAGE_TARGET: return "MODIFIER_PROPERTY_HEAL_AMPLIFY_PERCENTAGE_TARGET";
    case modifierfunction::MODIFIER_PROPERTY_HP_REGEN_AMPLIFY_PERCENTAGE: return "MODIFIER_PROPERTY_HP_REGEN_AMPLIFY_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_LIFESTEAL_AMPLIFY_PERCENTAGE: return "MODIFIER_PROPERTY_LIFESTEAL_AMPLIFY_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_SPELL_LIFESTEAL_AMPLIFY_PERCENTAGE: return "MODIFIER_PROPERTY_SPELL_LIFESTEAL_AMPLIFY_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_SPELL_LIFESTEAL_AMPLIFY_PERCENTAGE_UNIQUE: return "MODIFIER_PROPERTY_SPELL_LIFESTEAL_AMPLIFY_PERCENTAGE_UNIQUE";
    case modifierfunction::MODIFIER_PROPERTY_MP_REGEN_AMPLIFY_PERCENTAGE: return "MODIFIER_PROPERTY_MP_REGEN_AMPLIFY_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_MP_REGEN_AMPLIFY_PERCENTAGE_UNIQUE: return "MODIFIER_PROPERTY_MP_REGEN_AMPLIFY_PERCENTAGE_UNIQUE";
    case modifierfunction::MODIFIER_PROPERTY_MANA_DRAIN_AMPLIFY_PERCENTAGE: return "MODIFIER_PROPERTY_MANA_DRAIN_AMPLIFY_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_MP_RESTORE_AMPLIFY_PERCENTAGE: return "MODIFIER_PROPERTY_MP_RESTORE_AMPLIFY_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_BASEDAMAGEOUTGOING_PERCENTAGE: return "MODIFIER_PROPERTY_BASEDAMAGEOUTGOING_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_BASEDAMAGEOUTGOING_PERCENTAGE_UNIQUE: return "MODIFIER_PROPERTY_BASEDAMAGEOUTGOING_PERCENTAGE_UNIQUE";
    case modifierfunction::MODIFIER_PROPERTY_INCOMING_DAMAGE_PERCENTAGE: return "MODIFIER_PROPERTY_INCOMING_DAMAGE_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_INCOMING_PHYSICAL_DAMAGE_PERCENTAGE: return "MODIFIER_PROPERTY_INCOMING_PHYSICAL_DAMAGE_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_INCOMING_PHYSICAL_DAMAGE_CONSTANT: return "MODIFIER_PROPERTY_INCOMING_PHYSICAL_DAMAGE_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_INCOMING_SPELL_DAMAGE_CONSTANT: return "MODIFIER_PROPERTY_INCOMING_SPELL_DAMAGE_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_EVASION_CONSTANT: return "MODIFIER_PROPERTY_EVASION_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_NEGATIVE_EVASION_CONSTANT: return "MODIFIER_PROPERTY_NEGATIVE_EVASION_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_STATUS_RESISTANCE: return "MODIFIER_PROPERTY_STATUS_RESISTANCE";
    case modifierfunction::MODIFIER_PROPERTY_STATUS_RESISTANCE_STACKING: return "MODIFIER_PROPERTY_STATUS_RESISTANCE_STACKING";
    case modifierfunction::MODIFIER_PROPERTY_STATUS_RESISTANCE_CASTER: return "MODIFIER_PROPERTY_STATUS_RESISTANCE_CASTER";
    case modifierfunction::MODIFIER_PROPERTY_AVOID_DAMAGE: return "MODIFIER_PROPERTY_AVOID_DAMAGE";
    case modifierfunction::MODIFIER_PROPERTY_AVOID_SPELL: return "MODIFIER_PROPERTY_AVOID_SPELL";
    case modifierfunction::MODIFIER_PROPERTY_MISS_PERCENTAGE: return "MODIFIER_PROPERTY_MISS_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_PHYSICAL_ARMOR_BASE_PERCENTAGE: return "MODIFIER_PROPERTY_PHYSICAL_ARMOR_BASE_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_PHYSICAL_ARMOR_TOTAL_PERCENTAGE: return "MODIFIER_PROPERTY_PHYSICAL_ARMOR_TOTAL_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS: return "MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS_UNIQUE: return "MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS_UNIQUE";
    case modifierfunction::MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS_UNIQUE_ACTIVE: return "MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS_UNIQUE_ACTIVE";
    case modifierfunction::MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS_POST: return "MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS_POST";
    case modifierfunction::MODIFIER_PROPERTY_MIN_PHYSICAL_ARMOR: return "MODIFIER_PROPERTY_MIN_PHYSICAL_ARMOR";
    case modifierfunction::MODIFIER_PROPERTY_IGNORE_PHYSICAL_ARMOR: return "MODIFIER_PROPERTY_IGNORE_PHYSICAL_ARMOR";
    case modifierfunction::MODIFIER_PROPERTY_MAGICAL_RESISTANCE_BASE_REDUCTION: return "MODIFIER_PROPERTY_MAGICAL_RESISTANCE_BASE_REDUCTION";
    case modifierfunction::MODIFIER_PROPERTY_MAGICAL_RESISTANCE_DIRECT_MODIFICATION: return "MODIFIER_PROPERTY_MAGICAL_RESISTANCE_DIRECT_MODIFICATION";
    case modifierfunction::MODIFIER_PROPERTY_MAGICAL_RESISTANCE_BONUS: return "MODIFIER_PROPERTY_MAGICAL_RESISTANCE_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_MAGICAL_RESISTANCE_BONUS_ILLUSIONS: return "MODIFIER_PROPERTY_MAGICAL_RESISTANCE_BONUS_ILLUSIONS";
    case modifierfunction::MODIFIER_PROPERTY_MAGICAL_RESISTANCE_BONUS_UNIQUE: return "MODIFIER_PROPERTY_MAGICAL_RESISTANCE_BONUS_UNIQUE";
    case modifierfunction::MODIFIER_PROPERTY_MAGICAL_RESISTANCE_DECREPIFY_UNIQUE: return "MODIFIER_PROPERTY_MAGICAL_RESISTANCE_DECREPIFY_UNIQUE";
    case modifierfunction::MODIFIER_PROPERTY_BASE_MANA_REGEN: return "MODIFIER_PROPERTY_BASE_MANA_REGEN";
    case modifierfunction::MODIFIER_PROPERTY_MANA_REGEN_CONSTANT: return "MODIFIER_PROPERTY_MANA_REGEN_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_MANA_REGEN_CONSTANT_UNIQUE: return "MODIFIER_PROPERTY_MANA_REGEN_CONSTANT_UNIQUE";
    case modifierfunction::MODIFIER_PROPERTY_MANA_REGEN_TOTAL_PERCENTAGE: return "MODIFIER_PROPERTY_MANA_REGEN_TOTAL_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_HEALTH_REGEN_CONSTANT: return "MODIFIER_PROPERTY_HEALTH_REGEN_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_HEALTH_REGEN_PERCENTAGE: return "MODIFIER_PROPERTY_HEALTH_REGEN_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_HEALTH_REGEN_PERCENTAGE_UNIQUE: return "MODIFIER_PROPERTY_HEALTH_REGEN_PERCENTAGE_UNIQUE";
    case modifierfunction::MODIFIER_PROPERTY_HEALTH_BONUS: return "MODIFIER_PROPERTY_HEALTH_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_MANA_BONUS: return "MODIFIER_PROPERTY_MANA_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_EXTRA_STRENGTH_BONUS: return "MODIFIER_PROPERTY_EXTRA_STRENGTH_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_EXTRA_HEALTH_BONUS: return "MODIFIER_PROPERTY_EXTRA_HEALTH_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_EXTRA_MANA_BONUS: return "MODIFIER_PROPERTY_EXTRA_MANA_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_EXTRA_MANA_BONUS_PERCENTAGE: return "MODIFIER_PROPERTY_EXTRA_MANA_BONUS_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_EXTRA_HEALTH_PERCENTAGE: return "MODIFIER_PROPERTY_EXTRA_HEALTH_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_EXTRA_MANA_PERCENTAGE: return "MODIFIER_PROPERTY_EXTRA_MANA_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_STATS_STRENGTH_BONUS: return "MODIFIER_PROPERTY_STATS_STRENGTH_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_STATS_AGILITY_BONUS: return "MODIFIER_PROPERTY_STATS_AGILITY_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_STATS_INTELLECT_BONUS: return "MODIFIER_PROPERTY_STATS_INTELLECT_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_STATS_STRENGTH_BONUS_PERCENTAGE: return "MODIFIER_PROPERTY_STATS_STRENGTH_BONUS_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_STATS_AGILITY_BONUS_PERCENTAGE: return "MODIFIER_PROPERTY_STATS_AGILITY_BONUS_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_STATS_INTELLECT_BONUS_PERCENTAGE: return "MODIFIER_PROPERTY_STATS_INTELLECT_BONUS_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_STATS_INTELLECT_NONE: return "MODIFIER_PROPERTY_STATS_INTELLECT_NONE";
    case modifierfunction::MODIFIER_PROPERTY_CAST_RANGE_BONUS: return "MODIFIER_PROPERTY_CAST_RANGE_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_CAST_RANGE_BONUS_PERCENTAGE: return "MODIFIER_PROPERTY_CAST_RANGE_BONUS_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_CAST_RANGE_BONUS_TARGET: return "MODIFIER_PROPERTY_CAST_RANGE_BONUS_TARGET";
    case modifierfunction::MODIFIER_PROPERTY_CAST_RANGE_BONUS_STACKING: return "MODIFIER_PROPERTY_CAST_RANGE_BONUS_STACKING";
    case modifierfunction::MODIFIER_PROPERTY_ATTACK_RANGE_BASE_OVERRIDE: return "MODIFIER_PROPERTY_ATTACK_RANGE_BASE_OVERRIDE";
    case modifierfunction::MODIFIER_PROPERTY_ATTACK_RANGE_BONUS: return "MODIFIER_PROPERTY_ATTACK_RANGE_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_ATTACK_RANGE_BONUS_UNIQUE: return "MODIFIER_PROPERTY_ATTACK_RANGE_BONUS_UNIQUE";
    case modifierfunction::MODIFIER_PROPERTY_ATTACK_RANGE_BONUS_PERCENTAGE: return "MODIFIER_PROPERTY_ATTACK_RANGE_BONUS_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_MIN_ATTACK_RANGE: return "MODIFIER_PROPERTY_MIN_ATTACK_RANGE";
    case modifierfunction::MODIFIER_PROPERTY_MAX_ATTACK_RANGE: return "MODIFIER_PROPERTY_MAX_ATTACK_RANGE";
    case modifierfunction::MODIFIER_PROPERTY_PROJECTILE_SPEED_BONUS: return "MODIFIER_PROPERTY_PROJECTILE_SPEED_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_PROJECTILE_SPEED_BONUS_PERCENTAGE: return "MODIFIER_PROPERTY_PROJECTILE_SPEED_BONUS_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_PROJECTILE_NAME: return "MODIFIER_PROPERTY_PROJECTILE_NAME";
    case modifierfunction::MODIFIER_PROPERTY_REINCARNATION: return "MODIFIER_PROPERTY_REINCARNATION";
    case modifierfunction::MODIFIER_PROPERTY_REINCARNATION_SUPPRESS_FX: return "MODIFIER_PROPERTY_REINCARNATION_SUPPRESS_FX";
    case modifierfunction::MODIFIER_PROPERTY_RESPAWNTIME: return "MODIFIER_PROPERTY_RESPAWNTIME";
    case modifierfunction::MODIFIER_PROPERTY_RESPAWNTIME_PERCENTAGE: return "MODIFIER_PROPERTY_RESPAWNTIME_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_RESPAWNTIME_STACKING: return "MODIFIER_PROPERTY_RESPAWNTIME_STACKING";
    case modifierfunction::MODIFIER_PROPERTY_COOLDOWN_PERCENTAGE: return "MODIFIER_PROPERTY_COOLDOWN_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_COOLDOWN_PERCENTAGE_ONGOING: return "MODIFIER_PROPERTY_COOLDOWN_PERCENTAGE_ONGOING";
    case modifierfunction::MODIFIER_PROPERTY_CASTTIME_PERCENTAGE: return "MODIFIER_PROPERTY_CASTTIME_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_CASTTIME_CONSTANT: return "MODIFIER_PROPERTY_CASTTIME_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_ATTACK_ANIM_TIME_PERCENTAGE: return "MODIFIER_PROPERTY_ATTACK_ANIM_TIME_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_MANACOST_PERCENTAGE: return "MODIFIER_PROPERTY_MANACOST_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_MANACOST_PERCENTAGE_STACKING: return "MODIFIER_PROPERTY_MANACOST_PERCENTAGE_STACKING";
    case modifierfunction::MODIFIER_PROPERTY_HEALTHCOST_PERCENTAGE: return "MODIFIER_PROPERTY_HEALTHCOST_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_HEALTHCOST_PERCENTAGE_STACKING: return "MODIFIER_PROPERTY_HEALTHCOST_PERCENTAGE_STACKING";
    case modifierfunction::MODIFIER_PROPERTY_DEATHGOLDCOST: return "MODIFIER_PROPERTY_DEATHGOLDCOST";
    case modifierfunction::MODIFIER_PROPERTY_PERCENTAGE_DEATHGOLDCOST: return "MODIFIER_PROPERTY_PERCENTAGE_DEATHGOLDCOST";
    case modifierfunction::MODIFIER_PROPERTY_EXP_RATE_BOOST: return "MODIFIER_PROPERTY_EXP_RATE_BOOST";
    case modifierfunction::MODIFIER_PROPERTY_GOLD_RATE_BOOST: return "MODIFIER_PROPERTY_GOLD_RATE_BOOST";
    case modifierfunction::MODIFIER_PROPERTY_KILL_ASSIST_GOLD_BOOST: return "MODIFIER_PROPERTY_KILL_ASSIST_GOLD_BOOST";
    case modifierfunction::MODIFIER_PROPERTY_CONVERT_EXP_TO_GOLD_PCT: return "MODIFIER_PROPERTY_CONVERT_EXP_TO_GOLD_PCT";
    case modifierfunction::MODIFIER_PROPERTY_PREATTACK_CRITICALSTRIKE: return "MODIFIER_PROPERTY_PREATTACK_CRITICALSTRIKE";
    case modifierfunction::MODIFIER_PROPERTY_PREATTACK_TARGET_CRITICALSTRIKE: return "MODIFIER_PROPERTY_PREATTACK_TARGET_CRITICALSTRIKE";
    case modifierfunction::MODIFIER_PROPERTY_MAGICAL_CONSTANT_BLOCK: return "MODIFIER_PROPERTY_MAGICAL_CONSTANT_BLOCK";
    case modifierfunction::MODIFIER_PROPERTY_PHYSICAL_CONSTANT_BLOCK: return "MODIFIER_PROPERTY_PHYSICAL_CONSTANT_BLOCK";
    case modifierfunction::MODIFIER_PROPERTY_PHYSICAL_CONSTANT_BLOCK_SPECIAL: return "MODIFIER_PROPERTY_PHYSICAL_CONSTANT_BLOCK_SPECIAL";
    case modifierfunction::MODIFIER_PROPERTY_PHYSICAL_CONSTANT_BLOCK_BONUS: return "MODIFIER_PROPERTY_PHYSICAL_CONSTANT_BLOCK_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_INNATE_DAMAGE_BLOCK_PCT_OVERRIDE: return "MODIFIER_PROPERTY_INNATE_DAMAGE_BLOCK_PCT_OVERRIDE";
    case modifierfunction::MODIFIER_PROPERTY_TOTAL_CONSTANT_BLOCK_UNAVOIDABLE_PRE_ARMOR: return "MODIFIER_PROPERTY_TOTAL_CONSTANT_BLOCK_UNAVOIDABLE_PRE_ARMOR";
    case modifierfunction::MODIFIER_PROPERTY_TOTAL_CONSTANT_BLOCK: return "MODIFIER_PROPERTY_TOTAL_CONSTANT_BLOCK";
    case modifierfunction::MODIFIER_PROPERTY_OVERRIDE_ANIMATION: return "MODIFIER_PROPERTY_OVERRIDE_ANIMATION";
    case modifierfunction::MODIFIER_PROPERTY_OVERRIDE_ANIMATION_RATE: return "MODIFIER_PROPERTY_OVERRIDE_ANIMATION_RATE";
    case modifierfunction::MODIFIER_PROPERTY_ABSORB_SPELL: return "MODIFIER_PROPERTY_ABSORB_SPELL";
    case modifierfunction::MODIFIER_PROPERTY_REFLECT_SPELL: return "MODIFIER_PROPERTY_REFLECT_SPELL";
    case modifierfunction::MODIFIER_PROPERTY_DISABLE_AUTOATTACK: return "MODIFIER_PROPERTY_DISABLE_AUTOATTACK";
    case modifierfunction::MODIFIER_PROPERTY_BONUS_DAY_VISION: return "MODIFIER_PROPERTY_BONUS_DAY_VISION";
    case modifierfunction::MODIFIER_PROPERTY_BONUS_DAY_VISION_PERCENTAGE: return "MODIFIER_PROPERTY_BONUS_DAY_VISION_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_BONUS_NIGHT_VISION: return "MODIFIER_PROPERTY_BONUS_NIGHT_VISION";
    case modifierfunction::MODIFIER_PROPERTY_BONUS_NIGHT_VISION_UNIQUE: return "MODIFIER_PROPERTY_BONUS_NIGHT_VISION_UNIQUE";
    case modifierfunction::MODIFIER_PROPERTY_BONUS_VISION_PERCENTAGE: return "MODIFIER_PROPERTY_BONUS_VISION_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_FIXED_DAY_VISION: return "MODIFIER_PROPERTY_FIXED_DAY_VISION";
    case modifierfunction::MODIFIER_PROPERTY_FIXED_NIGHT_VISION: return "MODIFIER_PROPERTY_FIXED_NIGHT_VISION";
    case modifierfunction::MODIFIER_PROPERTY_MIN_HEALTH: return "MODIFIER_PROPERTY_MIN_HEALTH";
    case modifierfunction::MODIFIER_PROPERTY_MIN_MANA: return "MODIFIER_PROPERTY_MIN_MANA";
    case modifierfunction::MODIFIER_PROPERTY_ABSOLUTE_NO_DAMAGE_PHYSICAL: return "MODIFIER_PROPERTY_ABSOLUTE_NO_DAMAGE_PHYSICAL";
    case modifierfunction::MODIFIER_PROPERTY_ABSOLUTE_NO_DAMAGE_MAGICAL: return "MODIFIER_PROPERTY_ABSOLUTE_NO_DAMAGE_MAGICAL";
    case modifierfunction::MODIFIER_PROPERTY_ABSOLUTE_NO_DAMAGE_PURE: return "MODIFIER_PROPERTY_ABSOLUTE_NO_DAMAGE_PURE";
    case modifierfunction::MODIFIER_PROPERTY_IS_ILLUSION: return "MODIFIER_PROPERTY_IS_ILLUSION";
    case modifierfunction::MODIFIER_PROPERTY_ILLUSION_LABEL: return "MODIFIER_PROPERTY_ILLUSION_LABEL";
    case modifierfunction::MODIFIER_PROPERTY_STRONG_ILLUSION: return "MODIFIER_PROPERTY_STRONG_ILLUSION";
    case modifierfunction::MODIFIER_PROPERTY_SUPER_ILLUSION: return "MODIFIER_PROPERTY_SUPER_ILLUSION";
    case modifierfunction::MODIFIER_PROPERTY_SUPER_ILLUSION_WITH_ULTIMATE: return "MODIFIER_PROPERTY_SUPER_ILLUSION_WITH_ULTIMATE";
    case modifierfunction::MODIFIER_PROPERTY_XP_DURING_DEATH: return "MODIFIER_PROPERTY_XP_DURING_DEATH";
    case modifierfunction::MODIFIER_PROPERTY_TURN_RATE_PERCENTAGE: return "MODIFIER_PROPERTY_TURN_RATE_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_TURN_RATE_OVERRIDE: return "MODIFIER_PROPERTY_TURN_RATE_OVERRIDE";
    case modifierfunction::MODIFIER_PROPERTY_DISABLE_HEALING: return "MODIFIER_PROPERTY_DISABLE_HEALING";
    case modifierfunction::MODIFIER_PROPERTY_DISABLE_MANA_GAIN: return "MODIFIER_PROPERTY_DISABLE_MANA_GAIN";
    case modifierfunction::MODIFIER_PROPERTY_ALWAYS_ALLOW_ATTACK: return "MODIFIER_PROPERTY_ALWAYS_ALLOW_ATTACK";
    case modifierfunction::MODIFIER_PROPERTY_ALWAYS_ETHEREAL_ATTACK: return "MODIFIER_PROPERTY_ALWAYS_ETHEREAL_ATTACK";
    case modifierfunction::MODIFIER_PROPERTY_OVERRIDE_ATTACK_MAGICAL: return "MODIFIER_PROPERTY_OVERRIDE_ATTACK_MAGICAL";
    case modifierfunction::MODIFIER_PROPERTY_UNIT_STATS_NEEDS_REFRESH: return "MODIFIER_PROPERTY_UNIT_STATS_NEEDS_REFRESH";
    case modifierfunction::MODIFIER_PROPERTY_BOUNTY_CREEP_MULTIPLIER: return "MODIFIER_PROPERTY_BOUNTY_CREEP_MULTIPLIER";
    case modifierfunction::MODIFIER_PROPERTY_BOUNTY_OTHER_MULTIPLIER: return "MODIFIER_PROPERTY_BOUNTY_OTHER_MULTIPLIER";
    case modifierfunction::MODIFIER_PROPERTY_UNIT_DISALLOW_UPGRADING: return "MODIFIER_PROPERTY_UNIT_DISALLOW_UPGRADING";
    case modifierfunction::MODIFIER_PROPERTY_DODGE_PROJECTILE: return "MODIFIER_PROPERTY_DODGE_PROJECTILE";
    case modifierfunction::MODIFIER_PROPERTY_TRIGGER_COSMETIC_AND_END_ATTACK: return "MODIFIER_PROPERTY_TRIGGER_COSMETIC_AND_END_ATTACK";
    case modifierfunction::MODIFIER_PROPERTY_PRIMARY_STAT_DAMAGE_MULTIPLIER: return "MODIFIER_PROPERTY_PRIMARY_STAT_DAMAGE_MULTIPLIER";
    case modifierfunction::MODIFIER_PROPERTY_PREATTACK_DEADLY_BLOW: return "MODIFIER_PROPERTY_PREATTACK_DEADLY_BLOW";
    case modifierfunction::MODIFIER_PROPERTY_ALWAYS_AUTOATTACK_WHILE_HOLD_POSITION: return "MODIFIER_PROPERTY_ALWAYS_AUTOATTACK_WHILE_HOLD_POSITION";
    case modifierfunction::MODIFIER_PROPERTY_PHYSICAL_ARMOR_PIERCING_PERCENTAGE_TARGET: return "MODIFIER_PROPERTY_PHYSICAL_ARMOR_PIERCING_PERCENTAGE_TARGET";
    case modifierfunction::MODIFIER_PROPERTY_MAGICAL_ARMOR_PIERCING_PERCENTAGE_TARGET: return "MODIFIER_PROPERTY_MAGICAL_ARMOR_PIERCING_PERCENTAGE_TARGET";
    case modifierfunction::MODIFIER_PROPERTY_CRITICAL_STRIKE_BONUS: return "MODIFIER_PROPERTY_CRITICAL_STRIKE_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_CONVERT_ATTACK_PHYSICAL_TO_PURE: return "MODIFIER_PROPERTY_CONVERT_ATTACK_PHYSICAL_TO_PURE";
    case modifierfunction::MODIFIER_PROPERTY_BUFF_AMPLIFICATION: return "MODIFIER_PROPERTY_BUFF_AMPLIFICATION";
    case modifierfunction::MODIFIER_EVENT_ON_SPELL_TARGET_READY: return "MODIFIER_EVENT_ON_SPELL_TARGET_READY";
    case modifierfunction::MODIFIER_EVENT_ON_ATTACK_RECORD: return "MODIFIER_EVENT_ON_ATTACK_RECORD";
    case modifierfunction::MODIFIER_EVENT_ON_ATTACK_START: return "MODIFIER_EVENT_ON_ATTACK_START";
    case modifierfunction::MODIFIER_EVENT_ON_ATTACK: return "MODIFIER_EVENT_ON_ATTACK";
    case modifierfunction::MODIFIER_EVENT_ON_ATTACK_LANDED: return "MODIFIER_EVENT_ON_ATTACK_LANDED";
    case modifierfunction::MODIFIER_EVENT_ON_ATTACK_FAIL: return "MODIFIER_EVENT_ON_ATTACK_FAIL";
    case modifierfunction::MODIFIER_EVENT_ON_ATTACK_ALLIED: return "MODIFIER_EVENT_ON_ATTACK_ALLIED";
    case modifierfunction::MODIFIER_EVENT_ON_PROJECTILE_DODGE: return "MODIFIER_EVENT_ON_PROJECTILE_DODGE";
    case modifierfunction::MODIFIER_EVENT_ON_ORDER: return "MODIFIER_EVENT_ON_ORDER";
    case modifierfunction::MODIFIER_EVENT_ON_ORDER_RECEIVED: return "MODIFIER_EVENT_ON_ORDER_RECEIVED";
    case modifierfunction::MODIFIER_EVENT_ON_UNIT_MOVED: return "MODIFIER_EVENT_ON_UNIT_MOVED";
    case modifierfunction::MODIFIER_EVENT_ON_ABILITY_START: return "MODIFIER_EVENT_ON_ABILITY_START";
    case modifierfunction::MODIFIER_EVENT_ON_ABILITY_EXECUTED: return "MODIFIER_EVENT_ON_ABILITY_EXECUTED";
    case modifierfunction::MODIFIER_EVENT_ON_ABILITY_FULLY_CAST: return "MODIFIER_EVENT_ON_ABILITY_FULLY_CAST";
    case modifierfunction::MODIFIER_EVENT_ON_BREAK_INVISIBILITY: return "MODIFIER_EVENT_ON_BREAK_INVISIBILITY";
    case modifierfunction::MODIFIER_EVENT_ON_ABILITY_END_CHANNEL: return "MODIFIER_EVENT_ON_ABILITY_END_CHANNEL";
    case modifierfunction::MODIFIER_EVENT_ON_PROCESS_UPGRADE: return "MODIFIER_EVENT_ON_PROCESS_UPGRADE";
    case modifierfunction::MODIFIER_EVENT_ON_REFRESH: return "MODIFIER_EVENT_ON_REFRESH";
    case modifierfunction::MODIFIER_EVENT_ON_TAKEDAMAGE: return "MODIFIER_EVENT_ON_TAKEDAMAGE";
    case modifierfunction::MODIFIER_EVENT_ON_DEATH_PREVENTED: return "MODIFIER_EVENT_ON_DEATH_PREVENTED";
    case modifierfunction::MODIFIER_EVENT_ON_STATE_CHANGED: return "MODIFIER_EVENT_ON_STATE_CHANGED";
    case modifierfunction::MODIFIER_EVENT_ON_ORB_EFFECT: return "MODIFIER_EVENT_ON_ORB_EFFECT";
    case modifierfunction::MODIFIER_EVENT_ON_PROCESS_CLEAVE: return "MODIFIER_EVENT_ON_PROCESS_CLEAVE";
    case modifierfunction::MODIFIER_EVENT_ON_DAMAGE_CALCULATED: return "MODIFIER_EVENT_ON_DAMAGE_CALCULATED";
    case modifierfunction::MODIFIER_EVENT_ON_MAGIC_DAMAGE_CALCULATED: return "MODIFIER_EVENT_ON_MAGIC_DAMAGE_CALCULATED";
    case modifierfunction::MODIFIER_EVENT_ON_ATTACKED: return "MODIFIER_EVENT_ON_ATTACKED";
    case modifierfunction::MODIFIER_EVENT_ON_DEATH: return "MODIFIER_EVENT_ON_DEATH";
    case modifierfunction::MODIFIER_EVENT_ON_DEATH_COMPLETED: return "MODIFIER_EVENT_ON_DEATH_COMPLETED";
    case modifierfunction::MODIFIER_EVENT_ON_RESPAWN: return "MODIFIER_EVENT_ON_RESPAWN";
    case modifierfunction::MODIFIER_EVENT_ON_SPENT_MANA: return "MODIFIER_EVENT_ON_SPENT_MANA";
    case modifierfunction::MODIFIER_EVENT_ON_SPENT_HEALTH: return "MODIFIER_EVENT_ON_SPENT_HEALTH";
    case modifierfunction::MODIFIER_EVENT_ON_SPENT_ITEM_CHARGE: return "MODIFIER_EVENT_ON_SPENT_ITEM_CHARGE";
    case modifierfunction::MODIFIER_EVENT_ON_TELEPORTING: return "MODIFIER_EVENT_ON_TELEPORTING";
    case modifierfunction::MODIFIER_EVENT_ON_TELEPORTED: return "MODIFIER_EVENT_ON_TELEPORTED";
    case modifierfunction::MODIFIER_EVENT_ON_SET_LOCATION: return "MODIFIER_EVENT_ON_SET_LOCATION";
    case modifierfunction::MODIFIER_EVENT_ON_HEALTH_GAINED: return "MODIFIER_EVENT_ON_HEALTH_GAINED";
    case modifierfunction::MODIFIER_EVENT_ON_MANA_GAINED: return "MODIFIER_EVENT_ON_MANA_GAINED";
    case modifierfunction::MODIFIER_EVENT_ON_TAKEDAMAGE_KILLCREDIT: return "MODIFIER_EVENT_ON_TAKEDAMAGE_KILLCREDIT";
    case modifierfunction::MODIFIER_EVENT_ON_HERO_KILLED: return "MODIFIER_EVENT_ON_HERO_KILLED";
    case modifierfunction::MODIFIER_EVENT_ON_HEAL_RECEIVED: return "MODIFIER_EVENT_ON_HEAL_RECEIVED";
    case modifierfunction::MODIFIER_EVENT_ON_REDIRECT_HEALTH_GAIN: return "MODIFIER_EVENT_ON_REDIRECT_HEALTH_GAIN";
    case modifierfunction::MODIFIER_EVENT_ON_BUILDING_KILLED: return "MODIFIER_EVENT_ON_BUILDING_KILLED";
    case modifierfunction::MODIFIER_EVENT_ON_MODEL_CHANGED: return "MODIFIER_EVENT_ON_MODEL_CHANGED";
    case modifierfunction::MODIFIER_EVENT_ON_MODIFIER_ADDED: return "MODIFIER_EVENT_ON_MODIFIER_ADDED";
    case modifierfunction::MODIFIER_EVENT_ON_MODIFIER_REMOVED: return "MODIFIER_EVENT_ON_MODIFIER_REMOVED";
    case modifierfunction::MODIFIER_EVENT_ON_SCEPTER_UPGRADE_SELECTED: return "MODIFIER_EVENT_ON_SCEPTER_UPGRADE_SELECTED";
    case modifierfunction::MODIFIER_EVENT_ON_SHARD_UPGRADE_SELECTED: return "MODIFIER_EVENT_ON_SHARD_UPGRADE_SELECTED";
    case modifierfunction::MODIFIER_PROPERTY_TOOLTIP: return "MODIFIER_PROPERTY_TOOLTIP";
    case modifierfunction::MODIFIER_PROPERTY_MODEL_CHANGE: return "MODIFIER_PROPERTY_MODEL_CHANGE";
    case modifierfunction::MODIFIER_PROPERTY_MODEL_SCALE: return "MODIFIER_PROPERTY_MODEL_SCALE";
    case modifierfunction::MODIFIER_PROPERTY_MODEL_SCALE_ANIMATE_TIME: return "MODIFIER_PROPERTY_MODEL_SCALE_ANIMATE_TIME";
    case modifierfunction::MODIFIER_PROPERTY_MODEL_SCALE_USE_IN_OUT_EASE: return "MODIFIER_PROPERTY_MODEL_SCALE_USE_IN_OUT_EASE";
    case modifierfunction::MODIFIER_PROPERTY_MODEL_SCALE_CONSTANT: return "MODIFIER_PROPERTY_MODEL_SCALE_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_IS_SCEPTER: return "MODIFIER_PROPERTY_IS_SCEPTER";
    case modifierfunction::MODIFIER_PROPERTY_IS_SHARD: return "MODIFIER_PROPERTY_IS_SHARD";
    case modifierfunction::MODIFIER_PROPERTY_RADAR_COOLDOWN_REDUCTION: return "MODIFIER_PROPERTY_RADAR_COOLDOWN_REDUCTION";
    case modifierfunction::MODIFIER_PROPERTY_TRANSLATE_ACTIVITY_MODIFIERS: return "MODIFIER_PROPERTY_TRANSLATE_ACTIVITY_MODIFIERS";
    case modifierfunction::MODIFIER_PROPERTY_TRANSLATE_ATTACK_SOUND: return "MODIFIER_PROPERTY_TRANSLATE_ATTACK_SOUND";
    case modifierfunction::MODIFIER_PROPERTY_LIFETIME_FRACTION: return "MODIFIER_PROPERTY_LIFETIME_FRACTION";
    case modifierfunction::MODIFIER_PROPERTY_PROVIDES_FOW_POSITION: return "MODIFIER_PROPERTY_PROVIDES_FOW_POSITION";
    case modifierfunction::MODIFIER_PROPERTY_SPELLS_REQUIRE_HP: return "MODIFIER_PROPERTY_SPELLS_REQUIRE_HP";
    case modifierfunction::MODIFIER_PROPERTY_CONVERT_MANA_COST_TO_HEALTH_COST: return "MODIFIER_PROPERTY_CONVERT_MANA_COST_TO_HEALTH_COST";
    case modifierfunction::MODIFIER_PROPERTY_FORCE_DRAW_MINIMAP: return "MODIFIER_PROPERTY_FORCE_DRAW_MINIMAP";
    case modifierfunction::MODIFIER_PROPERTY_DISABLE_TURNING: return "MODIFIER_PROPERTY_DISABLE_TURNING";
    case modifierfunction::MODIFIER_PROPERTY_IGNORE_CAST_ANGLE: return "MODIFIER_PROPERTY_IGNORE_CAST_ANGLE";
    case modifierfunction::MODIFIER_PROPERTY_CHANGE_ABILITY_VALUE: return "MODIFIER_PROPERTY_CHANGE_ABILITY_VALUE";
    case modifierfunction::MODIFIER_PROPERTY_OVERRIDE_ABILITY_SPECIAL: return "MODIFIER_PROPERTY_OVERRIDE_ABILITY_SPECIAL";
    case modifierfunction::MODIFIER_PROPERTY_OVERRIDE_ABILITY_SPECIAL_VALUE: return "MODIFIER_PROPERTY_OVERRIDE_ABILITY_SPECIAL_VALUE";
    case modifierfunction::MODIFIER_PROPERTY_ABILITY_LAYOUT: return "MODIFIER_PROPERTY_ABILITY_LAYOUT";
    case modifierfunction::MODIFIER_EVENT_ON_DOMINATED: return "MODIFIER_EVENT_ON_DOMINATED";
    case modifierfunction::MODIFIER_EVENT_ON_KILL: return "MODIFIER_EVENT_ON_KILL";
    case modifierfunction::MODIFIER_EVENT_ON_ASSIST: return "MODIFIER_EVENT_ON_ASSIST";
    case modifierfunction::MODIFIER_PROPERTY_TEMPEST_DOUBLE: return "MODIFIER_PROPERTY_TEMPEST_DOUBLE";
    case modifierfunction::MODIFIER_PROPERTY_PRESERVE_PARTICLES_ON_MODEL_CHANGE: return "MODIFIER_PROPERTY_PRESERVE_PARTICLES_ON_MODEL_CHANGE";
    case modifierfunction::MODIFIER_EVENT_ON_ATTACK_FINISHED: return "MODIFIER_EVENT_ON_ATTACK_FINISHED";
    case modifierfunction::MODIFIER_PROPERTY_IGNORE_COOLDOWN: return "MODIFIER_PROPERTY_IGNORE_COOLDOWN";
    case modifierfunction::MODIFIER_PROPERTY_CAN_ATTACK_TREES: return "MODIFIER_PROPERTY_CAN_ATTACK_TREES";
    case modifierfunction::MODIFIER_PROPERTY_VISUAL_Z_DELTA: return "MODIFIER_PROPERTY_VISUAL_Z_DELTA";
    case modifierfunction::MODIFIER_PROPERTY_VISUAL_Z_SPEED_BASE_OVERRIDE: return "MODIFIER_PROPERTY_VISUAL_Z_SPEED_BASE_OVERRIDE";
    case modifierfunction::MODIFIER_PROPERTY_INCOMING_DAMAGE_ILLUSION: return "MODIFIER_PROPERTY_INCOMING_DAMAGE_ILLUSION";
    case modifierfunction::MODIFIER_PROPERTY_DONT_GIVE_VISION_OF_ATTACKER: return "MODIFIER_PROPERTY_DONT_GIVE_VISION_OF_ATTACKER";
    case modifierfunction::MODIFIER_PROPERTY_TOOLTIP2: return "MODIFIER_PROPERTY_TOOLTIP2";
    case modifierfunction::MODIFIER_EVENT_ON_ATTACK_RECORD_DESTROY: return "MODIFIER_EVENT_ON_ATTACK_RECORD_DESTROY";
    case modifierfunction::MODIFIER_EVENT_ON_PROJECTILE_OBSTRUCTION_HIT: return "MODIFIER_EVENT_ON_PROJECTILE_OBSTRUCTION_HIT";
    case modifierfunction::MODIFIER_PROPERTY_SUPPRESS_TELEPORT: return "MODIFIER_PROPERTY_SUPPRESS_TELEPORT";
    case modifierfunction::MODIFIER_EVENT_ON_ATTACK_CANCELLED: return "MODIFIER_EVENT_ON_ATTACK_CANCELLED";
    case modifierfunction::MODIFIER_PROPERTY_SUPPRESS_CLEAVE: return "MODIFIER_PROPERTY_SUPPRESS_CLEAVE";
    case modifierfunction::MODIFIER_PROPERTY_BOT_ATTACK_SCORE_BONUS: return "MODIFIER_PROPERTY_BOT_ATTACK_SCORE_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_ATTACKSPEED_REDUCTION_PERCENTAGE: return "MODIFIER_PROPERTY_ATTACKSPEED_REDUCTION_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_MOVESPEED_REDUCTION_PERCENTAGE: return "MODIFIER_PROPERTY_MOVESPEED_REDUCTION_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_ATTACK_WHILE_MOVING_TARGET: return "MODIFIER_PROPERTY_ATTACK_WHILE_MOVING_TARGET";
    case modifierfunction::MODIFIER_PROPERTY_ATTACKSPEED_PERCENTAGE: return "MODIFIER_PROPERTY_ATTACKSPEED_PERCENTAGE";
    case modifierfunction::MODIFIER_EVENT_ON_ATTEMPT_PROJECTILE_DODGE: return "MODIFIER_EVENT_ON_ATTEMPT_PROJECTILE_DODGE";
    case modifierfunction::MODIFIER_PROPERTY_COOLDOWN_PERCENTAGE_STACKING: return "MODIFIER_PROPERTY_COOLDOWN_PERCENTAGE_STACKING";
    case modifierfunction::MODIFIER_PROPERTY_SPELL_REDIRECT_TARGET: return "MODIFIER_PROPERTY_SPELL_REDIRECT_TARGET";
    case modifierfunction::MODIFIER_PROPERTY_TURN_RATE_CONSTANT: return "MODIFIER_PROPERTY_TURN_RATE_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_PACK_RAT: return "MODIFIER_PROPERTY_PACK_RAT";
    case modifierfunction::MODIFIER_PROPERTY_PHYSICALDAMAGEOUTGOING_PERCENTAGE: return "MODIFIER_PROPERTY_PHYSICALDAMAGEOUTGOING_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_KNOCKBACK_AMPLIFICATION_PERCENTAGE: return "MODIFIER_PROPERTY_KNOCKBACK_AMPLIFICATION_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_HEALTHBAR_PIPS: return "MODIFIER_PROPERTY_HEALTHBAR_PIPS";
    case modifierfunction::MODIFIER_PROPERTY_INCOMING_DAMAGE_CONSTANT: return "MODIFIER_PROPERTY_INCOMING_DAMAGE_CONSTANT";
    case modifierfunction::MODIFIER_EVENT_SPELL_APPLIED_SUCCESSFULLY: return "MODIFIER_EVENT_SPELL_APPLIED_SUCCESSFULLY";
    case modifierfunction::MODIFIER_PROPERTY_AVOID_DAMAGE_AFTER_REDUCTIONS: return "MODIFIER_PROPERTY_AVOID_DAMAGE_AFTER_REDUCTIONS";
    case modifierfunction::MODIFIER_PROPERTY_FAIL_ATTACK: return "MODIFIER_PROPERTY_FAIL_ATTACK";
    case modifierfunction::MODIFIER_PROPERTY_PREREDUCE_INCOMING_DAMAGE_MULT: return "MODIFIER_PROPERTY_PREREDUCE_INCOMING_DAMAGE_MULT";
    case modifierfunction::MODIFIER_PROPERTY_SUPPRESS_FULLSCREEN_DEATH_FX: return "MODIFIER_PROPERTY_SUPPRESS_FULLSCREEN_DEATH_FX";
    case modifierfunction::MODIFIER_PROPERTY_INCOMING_DAMAGE_CONSTANT_POST: return "MODIFIER_PROPERTY_INCOMING_DAMAGE_CONSTANT_POST";
    case modifierfunction::MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE_MULTIPLICATIVE: return "MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE_MULTIPLICATIVE";
    case modifierfunction::MODIFIER_PROPERTY_TICK_GOLD_MULTIPLIER: return "MODIFIER_PROPERTY_TICK_GOLD_MULTIPLIER";
    case modifierfunction::MODIFIER_PROPERTY_SLOW_RESISTANCE_UNIQUE: return "MODIFIER_PROPERTY_SLOW_RESISTANCE_UNIQUE";
    case modifierfunction::MODIFIER_PROPERTY_SLOW_RESISTANCE_STACKING: return "MODIFIER_PROPERTY_SLOW_RESISTANCE_STACKING";
    case modifierfunction::MODIFIER_PROPERTY_SLOW_RESISTANCE_APPLIES_TO_ATTACKS: return "MODIFIER_PROPERTY_SLOW_RESISTANCE_APPLIES_TO_ATTACKS";
    case modifierfunction::MODIFIER_PROPERTY_AOE_BONUS_PERCENTAGE: return "MODIFIER_PROPERTY_AOE_BONUS_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_PROJECTILE_SPEED: return "MODIFIER_PROPERTY_PROJECTILE_SPEED";
    case modifierfunction::MODIFIER_PROPERTY_PROJECTILE_SPEED_TARGET: return "MODIFIER_PROPERTY_PROJECTILE_SPEED_TARGET";
    case modifierfunction::MODIFIER_PROPERTY_BECOME_STRENGTH: return "MODIFIER_PROPERTY_BECOME_STRENGTH";
    case modifierfunction::MODIFIER_PROPERTY_BECOME_AGILITY: return "MODIFIER_PROPERTY_BECOME_AGILITY";
    case modifierfunction::MODIFIER_PROPERTY_BECOME_INTELLIGENCE: return "MODIFIER_PROPERTY_BECOME_INTELLIGENCE";
    case modifierfunction::MODIFIER_PROPERTY_BECOME_UNIVERSAL: return "MODIFIER_PROPERTY_BECOME_UNIVERSAL";
    case modifierfunction::MODIFIER_EVENT_ON_FORCE_PROC_MAGIC_STICK: return "MODIFIER_EVENT_ON_FORCE_PROC_MAGIC_STICK";
    case modifierfunction::MODIFIER_EVENT_ON_DAMAGE_HPLOSS: return "MODIFIER_EVENT_ON_DAMAGE_HPLOSS";
    case modifierfunction::MODIFIER_PROPERTY_SHARE_XPRUNE: return "MODIFIER_PROPERTY_SHARE_XPRUNE";
    case modifierfunction::MODIFIER_PROPERTY_XP_FOUNTAIN_COUNTDOWN_TIME_OVERRIDE: return "MODIFIER_PROPERTY_XP_FOUNTAIN_COUNTDOWN_TIME_OVERRIDE";
    case modifierfunction::MODIFIER_PROPERTY_NO_FREE_TP_SCROLL_ON_DEATH: return "MODIFIER_PROPERTY_NO_FREE_TP_SCROLL_ON_DEATH";
    case modifierfunction::MODIFIER_PROPERTY_HAS_BONUS_NEUTRAL_ITEM_CHOICE: return "MODIFIER_PROPERTY_HAS_BONUS_NEUTRAL_ITEM_CHOICE";
    case modifierfunction::MODIFIER_PROPERTY_HAS_BONUS_NEUTRAL_ITEM_PASSIVE: return "MODIFIER_PROPERTY_HAS_BONUS_NEUTRAL_ITEM_PASSIVE";
    case modifierfunction::MODIFIER_PROPERTY_PRESERVE_NEUTRAL_ITEM_PASSIVES: return "MODIFIER_PROPERTY_PRESERVE_NEUTRAL_ITEM_PASSIVES";
    case modifierfunction::MODIFIER_PROPERTY_FORCE_MAX_HEALTH: return "MODIFIER_PROPERTY_FORCE_MAX_HEALTH";
    case modifierfunction::MODIFIER_PROPERTY_FORCE_MAX_MANA: return "MODIFIER_PROPERTY_FORCE_MAX_MANA";
    case modifierfunction::MODIFIER_PROPERTY_AOE_BONUS_CONSTANT: return "MODIFIER_PROPERTY_AOE_BONUS_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_AOE_BONUS_CONSTANT_STACKING: return "MODIFIER_PROPERTY_AOE_BONUS_CONSTANT_STACKING";
    case modifierfunction::MODIFIER_EVENT_ON_TAKEDAMAGE_POST_UNAVOIDABLE_BLOCK: return "MODIFIER_EVENT_ON_TAKEDAMAGE_POST_UNAVOIDABLE_BLOCK";
    case modifierfunction::MODIFIER_EVENT_ON_MUTE_DAMAGE_ABILITIES: return "MODIFIER_EVENT_ON_MUTE_DAMAGE_ABILITIES";
    case modifierfunction::MODIFIER_PROPERTY_SUPPRESS_CRIT: return "MODIFIER_PROPERTY_SUPPRESS_CRIT";
    case modifierfunction::MODIFIER_PROPERTY_ABILITY_POINTS: return "MODIFIER_PROPERTY_ABILITY_POINTS";
    case modifierfunction::MODIFIER_PROPERTY_BUYBACK_PENALTY_PERCENT: return "MODIFIER_PROPERTY_BUYBACK_PENALTY_PERCENT";
    case modifierfunction::MODIFIER_PROPERTY_ITEM_SELLBACK_COST: return "MODIFIER_PROPERTY_ITEM_SELLBACK_COST";
    case modifierfunction::MODIFIER_PROPERTY_DISASSEMBLE_ANYTHING: return "MODIFIER_PROPERTY_DISASSEMBLE_ANYTHING";
    case modifierfunction::MODIFIER_PROPERTY_FIXED_MANA_REGEN: return "MODIFIER_PROPERTY_FIXED_MANA_REGEN";
    case modifierfunction::MODIFIER_PROPERTY_BONUS_UPHILL_MISS_CHANCE: return "MODIFIER_PROPERTY_BONUS_UPHILL_MISS_CHANCE";
    case modifierfunction::MODIFIER_PROPERTY_CREEP_DENY_PERCENT: return "MODIFIER_PROPERTY_CREEP_DENY_PERCENT";
    case modifierfunction::MODIFIER_PROPERTY_ATTACKSPEED_ABSOLUTE_MAX: return "MODIFIER_PROPERTY_ATTACKSPEED_ABSOLUTE_MAX";
    case modifierfunction::MODIFIER_PROPERTY_FOW_TEAM: return "MODIFIER_PROPERTY_FOW_TEAM";
    case modifierfunction::MODIFIER_EVENT_ON_HERO_BEGIN_DYING: return "MODIFIER_EVENT_ON_HERO_BEGIN_DYING";
    case modifierfunction::MODIFIER_PROPERTY_BONUS_LOTUS_HEAL: return "MODIFIER_PROPERTY_BONUS_LOTUS_HEAL";
    case modifierfunction::MODIFIER_PROPERTY_BASE_HP_REGEN_PER_STR_BONUS_PERCENTAGE: return "MODIFIER_PROPERTY_BASE_HP_REGEN_PER_STR_BONUS_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_BASE_ARMOR_PER_AGI_BONUS_PERCENTAGE: return "MODIFIER_PROPERTY_BASE_ARMOR_PER_AGI_BONUS_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_BASE_ATTACKSPEED_PER_AGI_BONUS_PERCENTAGE: return "MODIFIER_PROPERTY_BASE_ATTACKSPEED_PER_AGI_BONUS_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_BASE_MP_REGEN_PER_INT_BONUS_PERCENTAGE: return "MODIFIER_PROPERTY_BASE_MP_REGEN_PER_INT_BONUS_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_BASE_MRES_PER_INT_BONUS_PERCENTAGE: return "MODIFIER_PROPERTY_BASE_MRES_PER_INT_BONUS_PERCENTAGE";
    case modifierfunction::MODIFIER_EVENT_ON_DAY_STARTED: return "MODIFIER_EVENT_ON_DAY_STARTED";
    case modifierfunction::MODIFIER_EVENT_ON_NIGHT_STARTED: return "MODIFIER_EVENT_ON_NIGHT_STARTED";
    case modifierfunction::MODIFIER_PROPERTY_CREATE_BONUS_ILLUSION_CHANCE: return "MODIFIER_PROPERTY_CREATE_BONUS_ILLUSION_CHANCE";
    case modifierfunction::MODIFIER_PROPERTY_CREATE_BONUS_ILLUSION_COUNT: return "MODIFIER_PROPERTY_CREATE_BONUS_ILLUSION_COUNT";
    case modifierfunction::MODIFIER_PROPERTY_PSEUDORANDOM_BONUS: return "MODIFIER_PROPERTY_PSEUDORANDOM_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_ATTACK_HEIGHT_BONUS: return "MODIFIER_PROPERTY_ATTACK_HEIGHT_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_SKIP_ATTACK_REGULATOR: return "MODIFIER_PROPERTY_SKIP_ATTACK_REGULATOR";
    case modifierfunction::MODIFIER_PROPERTY_MISS_PERCENTAGE_TARGET: return "MODIFIER_PROPERTY_MISS_PERCENTAGE_TARGET";
    case modifierfunction::MODIFIER_PROPERTY_ADDITIONAL_NEUTRAL_ITEM_DROPS: return "MODIFIER_PROPERTY_ADDITIONAL_NEUTRAL_ITEM_DROPS";
    case modifierfunction::MODIFIER_PROPERTY_KILL_STREAK_BONUS_GOLD_PERCENTAGE: return "MODIFIER_PROPERTY_KILL_STREAK_BONUS_GOLD_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_HP_REGEN_MULTIPLIER_PRE_AMPLIFICATION: return "MODIFIER_PROPERTY_HP_REGEN_MULTIPLIER_PRE_AMPLIFICATION";
    case modifierfunction::MODIFIER_PROPERTY_HEROFACET_OVERRIDE: return "MODIFIER_PROPERTY_HEROFACET_OVERRIDE";
    case modifierfunction::MODIFIER_EVENT_ON_TREE_CUT_DOWN: return "MODIFIER_EVENT_ON_TREE_CUT_DOWN";
    case modifierfunction::MODIFIER_EVENT_ON_CLEAVE_ATTACK_LANDED: return "MODIFIER_EVENT_ON_CLEAVE_ATTACK_LANDED";
    case modifierfunction::MODIFIER_PROPERTY_MIN_ATTRIBUTE_LEVEL: return "MODIFIER_PROPERTY_MIN_ATTRIBUTE_LEVEL";
    case modifierfunction::MODIFIER_PROPERTY_TIER_TOKEN_REROLL: return "MODIFIER_PROPERTY_TIER_TOKEN_REROLL";
    case modifierfunction::MODIFIER_PROPERTY_VISION_DEGREES_RESTRICTION: return "MODIFIER_PROPERTY_VISION_DEGREES_RESTRICTION";
    case modifierfunction::MODIFIER_PROPERTY_TOTAL_CONSTANT_BLOCK_STACKING: return "MODIFIER_PROPERTY_TOTAL_CONSTANT_BLOCK_STACKING";
    case modifierfunction::MODIFIER_PROPERTY_INVENTORY_SLOT_RESTRICTED: return "MODIFIER_PROPERTY_INVENTORY_SLOT_RESTRICTED";
    case modifierfunction::MODIFIER_EVENT_ON_TIER_TOKEN_REROLLED: return "MODIFIER_EVENT_ON_TIER_TOKEN_REROLLED";
    case modifierfunction::MODIFIER_PROPERTY_REDIRECT_SPELL: return "MODIFIER_PROPERTY_REDIRECT_SPELL";
    case modifierfunction::MODIFIER_PROPERTY_BASEATTACK_POSTBONUS: return "MODIFIER_PROPERTY_BASEATTACK_POSTBONUS";
    case modifierfunction::MODIFIER_EVENT_ON_FOW_TEAM_CHANGED: return "MODIFIER_EVENT_ON_FOW_TEAM_CHANGED";
    case modifierfunction::MODIFIER_PROPERTY_SUPPRESS_ATTACK_PROCS: return "MODIFIER_PROPERTY_SUPPRESS_ATTACK_PROCS";
    case modifierfunction::MODIFIER_EVENT_ON_ABILITY_TOGGLED: return "MODIFIER_EVENT_ON_ABILITY_TOGGLED";
    case modifierfunction::MODIFIER_PROPERTY_AVOID_ATTACK_PROCS: return "MODIFIER_PROPERTY_AVOID_ATTACK_PROCS";
    case modifierfunction::MODIFIER_EVENT_ON_RUNE_SPAWN: return "MODIFIER_EVENT_ON_RUNE_SPAWN";
    case modifierfunction::MODIFIER_PROPERTY_PHYSICAL_LIFESTEAL: return "MODIFIER_PROPERTY_PHYSICAL_LIFESTEAL";
    case modifierfunction::MODIFIER_PROPERTY_MAGICAL_LIFESTEAL: return "MODIFIER_PROPERTY_MAGICAL_LIFESTEAL";
    case modifierfunction::MODIFIER_EVENT_ON_PURE_DAMAGE_CALCULATED: return "MODIFIER_EVENT_ON_PURE_DAMAGE_CALCULATED";
    case modifierfunction::MODIFIER_EVENT_NEUTRAL_TRINKET_OPTIONS: return "MODIFIER_EVENT_NEUTRAL_TRINKET_OPTIONS";
    case modifierfunction::MODIFIER_EVENT_NEUTRAL_ENHANCEMENT_OPTIONS: return "MODIFIER_EVENT_NEUTRAL_ENHANCEMENT_OPTIONS";
    case modifierfunction::MODIFIER_PROPERTY_MOVESPEED_MAX_BONUS_CONSTANT: return "MODIFIER_PROPERTY_MOVESPEED_MAX_BONUS_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_MOVESPEED_POST_MULTIPLIER_BONUS_CONSTANT: return "MODIFIER_PROPERTY_MOVESPEED_POST_MULTIPLIER_BONUS_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_FORBID_ILLUSIONS: return "MODIFIER_PROPERTY_FORBID_ILLUSIONS";
    case modifierfunction::MODIFIER_PROPERTY_MANACOST_OVERRIDE: return "MODIFIER_PROPERTY_MANACOST_OVERRIDE";
    case modifierfunction::MODIFIER_PROPERTY_RESTORATION_AMPLIFICATION: return "MODIFIER_PROPERTY_RESTORATION_AMPLIFICATION";
    case modifierfunction::MODIFIER_PROPERTY_RESTORATION_AMPLIFICATION_UNIQUE: return "MODIFIER_PROPERTY_RESTORATION_AMPLIFICATION_UNIQUE";
    case modifierfunction::MODIFIER_PROPERTY_HEAL_AMPLIFY_PERCENTAGE_SOURCE_UNIQUE: return "MODIFIER_PROPERTY_HEAL_AMPLIFY_PERCENTAGE_SOURCE_UNIQUE";
    case modifierfunction::MODIFIER_PROPERTY_REDIRECT_HEALTH_GAIN: return "MODIFIER_PROPERTY_REDIRECT_HEALTH_GAIN";
    case modifierfunction::MODIFIER_PROPERTY_SUPPRESS_INCOMING_CRIT: return "MODIFIER_PROPERTY_SUPPRESS_INCOMING_CRIT";
    case modifierfunction::MODIFIER_PROPERTY_UPGRADE_NEUTRAL_ARTIFACTS: return "MODIFIER_PROPERTY_UPGRADE_NEUTRAL_ARTIFACTS";
    case modifierfunction::MODIFIER_PROPERTY_SUPPRESS_INVALID_MOVE_ATTACK_ORDERS: return "MODIFIER_PROPERTY_SUPPRESS_INVALID_MOVE_ATTACK_ORDERS";
    case modifierfunction::MODIFIER_PROPERTY_CONSUMABLE_USE_SPEED: return "MODIFIER_PROPERTY_CONSUMABLE_USE_SPEED";
    case modifierfunction::MODIFIER_PROPERTY_REQUIRED_LEVEL: return "MODIFIER_PROPERTY_REQUIRED_LEVEL";
    case modifierfunction::MODIFIER_EVENT_ON_MODIFIER_REFRESHED: return "MODIFIER_EVENT_ON_MODIFIER_REFRESHED";
    case modifierfunction::MODIFIER_EVENT_ON_ABILITY_SWAPPED: return "MODIFIER_EVENT_ON_ABILITY_SWAPPED";
    case modifierfunction::MODIFIER_PROPERTY_OVERRIDE_CREEP_BOUNTY: return "MODIFIER_PROPERTY_OVERRIDE_CREEP_BOUNTY";
    case modifierfunction::MODIFIER_PROPERTY_OVERRIDE_BASE_DAMAGE: return "MODIFIER_PROPERTY_OVERRIDE_BASE_DAMAGE";
    case modifierfunction::MODIFIER_PROPERTY_UNTARGETABLE_FROM: return "MODIFIER_PROPERTY_UNTARGETABLE_FROM";
    case modifierfunction::MODIFIER_PROPERTY_UNTARGETABLE_TO: return "MODIFIER_PROPERTY_UNTARGETABLE_TO";
    case modifierfunction::MODIFIER_PROPERTY_SUPER_ILLUSION_WITH_ITEMS: return "MODIFIER_PROPERTY_SUPER_ILLUSION_WITH_ITEMS";
    case modifierfunction::MODIFIER_EVENT_ON_PURGE: return "MODIFIER_EVENT_ON_PURGE";
    case modifierfunction::MODIFIER_EVENT_ON_ILLUSION_CREATED: return "MODIFIER_EVENT_ON_ILLUSION_CREATED";
    case modifierfunction::MODIFIER_PROPERTY_HEROLEVELSCALE: return "MODIFIER_PROPERTY_HEROLEVELSCALE";
    case modifierfunction::MODIFIER_PROPERTY_REPLACE_ATTACK: return "MODIFIER_PROPERTY_REPLACE_ATTACK";
    case modifierfunction::MODIFIER_PROPERTY_CUSTOM1: return "MODIFIER_PROPERTY_CUSTOM1";
    case modifierfunction::MODIFIER_PROPERTY_CUSTOM2: return "MODIFIER_PROPERTY_CUSTOM2";
    case modifierfunction::MODIFIER_PROPERTY_CUSTOM3: return "MODIFIER_PROPERTY_CUSTOM3";
    case modifierfunction::MODIFIER_EVENT_ON_CUSTOM1: return "MODIFIER_EVENT_ON_CUSTOM1";
    case modifierfunction::MODIFIER_EVENT_ON_CUSTOM2: return "MODIFIER_EVENT_ON_CUSTOM2";
    case modifierfunction::MODIFIER_EVENT_ON_CUSTOM3: return "MODIFIER_EVENT_ON_CUSTOM3";
    case modifierfunction::MODIFIER_PROPERTY_IGNORE_FORCE_ATTACK_TARGET: return "MODIFIER_PROPERTY_IGNORE_FORCE_ATTACK_TARGET";
    case modifierfunction::MODIFIER_EVENT_ON_TREE_PLANTED: return "MODIFIER_EVENT_ON_TREE_PLANTED";
    case modifierfunction::MODIFIER_EVENT_ON_DAMAGE_HP_LOSS_SELF: return "MODIFIER_EVENT_ON_DAMAGE_HP_LOSS_SELF";
    case modifierfunction::MODIFIER_PROPERTY_HERO_KILL_BOUNTY_BONUS: return "MODIFIER_PROPERTY_HERO_KILL_BOUNTY_BONUS";
    case modifierfunction::MODIFIER_PROPERTY_ATTACK_POTENCY: return "MODIFIER_PROPERTY_ATTACK_POTENCY";
    case modifierfunction::MODIFIER_PROPERTY_HEALTH_DRAIN_CONSTANT: return "MODIFIER_PROPERTY_HEALTH_DRAIN_CONSTANT";
    case modifierfunction::MODIFIER_PROPERTY_HEALTH_DRAIN_PERCENTAGE: return "MODIFIER_PROPERTY_HEALTH_DRAIN_PERCENTAGE";
    case modifierfunction::MODIFIER_PROPERTY_HEALTHBAR_PIPS_FRAGILE: return "MODIFIER_PROPERTY_HEALTHBAR_PIPS_FRAGILE";
    case modifierfunction::MODIFIER_FUNCTION_LAST: return "MODIFIER_FUNCTION_LAST";
    case modifierfunction::MODIFIER_FUNCTION_INVALID: return "MODIFIER_FUNCTION_INVALID";
    }
    return std::string_view{};
}
constexpr std::string_view Name(modifierpriority v) noexcept {
    switch (v) {
    case modifierpriority::MODIFIER_PRIORITY_LOW: return "MODIFIER_PRIORITY_LOW";
    case modifierpriority::MODIFIER_PRIORITY_NORMAL: return "MODIFIER_PRIORITY_NORMAL";
    case modifierpriority::MODIFIER_PRIORITY_HIGH: return "MODIFIER_PRIORITY_HIGH";
    case modifierpriority::MODIFIER_PRIORITY_ULTRA: return "MODIFIER_PRIORITY_ULTRA";
    case modifierpriority::MODIFIER_PRIORITY_SUPER_ULTRA: return "MODIFIER_PRIORITY_SUPER_ULTRA";
    }
    return std::string_view{};
}
constexpr std::string_view Name(modifierremove v) noexcept {
    switch (v) {
    case modifierremove::DOTA_BUFF_REMOVE_ALL: return "DOTA_BUFF_REMOVE_ALL";
    case modifierremove::DOTA_BUFF_REMOVE_ENEMY: return "DOTA_BUFF_REMOVE_ENEMY";
    case modifierremove::DOTA_BUFF_REMOVE_ALLY: return "DOTA_BUFF_REMOVE_ALLY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(modifierstate v) noexcept {
    switch (v) {
    case modifierstate::MODIFIER_STATE_ROOTED: return "MODIFIER_STATE_ROOTED";
    case modifierstate::MODIFIER_STATE_DISARMED: return "MODIFIER_STATE_DISARMED";
    case modifierstate::MODIFIER_STATE_ATTACK_IMMUNE: return "MODIFIER_STATE_ATTACK_IMMUNE";
    case modifierstate::MODIFIER_STATE_SILENCED: return "MODIFIER_STATE_SILENCED";
    case modifierstate::MODIFIER_STATE_MUTED: return "MODIFIER_STATE_MUTED";
    case modifierstate::MODIFIER_STATE_STUNNED: return "MODIFIER_STATE_STUNNED";
    case modifierstate::MODIFIER_STATE_HEXED: return "MODIFIER_STATE_HEXED";
    case modifierstate::MODIFIER_STATE_INVISIBLE: return "MODIFIER_STATE_INVISIBLE";
    case modifierstate::MODIFIER_STATE_INVULNERABLE: return "MODIFIER_STATE_INVULNERABLE";
    case modifierstate::MODIFIER_STATE_MAGIC_IMMUNE: return "MODIFIER_STATE_MAGIC_IMMUNE";
    case modifierstate::MODIFIER_STATE_PROVIDES_VISION: return "MODIFIER_STATE_PROVIDES_VISION";
    case modifierstate::MODIFIER_STATE_NIGHTMARED: return "MODIFIER_STATE_NIGHTMARED";
    case modifierstate::MODIFIER_STATE_BLOCK_DISABLED: return "MODIFIER_STATE_BLOCK_DISABLED";
    case modifierstate::MODIFIER_STATE_EVADE_DISABLED: return "MODIFIER_STATE_EVADE_DISABLED";
    case modifierstate::MODIFIER_STATE_UNSELECTABLE: return "MODIFIER_STATE_UNSELECTABLE";
    case modifierstate::MODIFIER_STATE_CANNOT_TARGET_ENEMIES: return "MODIFIER_STATE_CANNOT_TARGET_ENEMIES";
    case modifierstate::MODIFIER_STATE_CANNOT_TARGET_BUILDINGS: return "MODIFIER_STATE_CANNOT_TARGET_BUILDINGS";
    case modifierstate::MODIFIER_STATE_CANNOT_MISS: return "MODIFIER_STATE_CANNOT_MISS";
    case modifierstate::MODIFIER_STATE_SPECIALLY_DENIABLE: return "MODIFIER_STATE_SPECIALLY_DENIABLE";
    case modifierstate::MODIFIER_STATE_FROZEN: return "MODIFIER_STATE_FROZEN";
    case modifierstate::MODIFIER_STATE_COMMAND_RESTRICTED: return "MODIFIER_STATE_COMMAND_RESTRICTED";
    case modifierstate::MODIFIER_STATE_NOT_ON_MINIMAP: return "MODIFIER_STATE_NOT_ON_MINIMAP";
    case modifierstate::MODIFIER_STATE_LOW_ATTACK_PRIORITY: return "MODIFIER_STATE_LOW_ATTACK_PRIORITY";
    case modifierstate::MODIFIER_STATE_NO_HEALTH_BAR: return "MODIFIER_STATE_NO_HEALTH_BAR";
    case modifierstate::MODIFIER_STATE_NO_HEALTH_BAR_FOR_ENEMIES: return "MODIFIER_STATE_NO_HEALTH_BAR_FOR_ENEMIES";
    case modifierstate::MODIFIER_STATE_NO_HEALTH_BAR_FOR_OTHER_PLAYERS: return "MODIFIER_STATE_NO_HEALTH_BAR_FOR_OTHER_PLAYERS";
    case modifierstate::MODIFIER_STATE_FLYING: return "MODIFIER_STATE_FLYING";
    case modifierstate::MODIFIER_STATE_NO_UNIT_COLLISION: return "MODIFIER_STATE_NO_UNIT_COLLISION";
    case modifierstate::MODIFIER_STATE_NO_TEAM_MOVE_TO: return "MODIFIER_STATE_NO_TEAM_MOVE_TO";
    case modifierstate::MODIFIER_STATE_NO_TEAM_SELECT: return "MODIFIER_STATE_NO_TEAM_SELECT";
    case modifierstate::MODIFIER_STATE_PASSIVES_DISABLED: return "MODIFIER_STATE_PASSIVES_DISABLED";
    case modifierstate::MODIFIER_STATE_DOMINATED: return "MODIFIER_STATE_DOMINATED";
    case modifierstate::MODIFIER_STATE_BLIND: return "MODIFIER_STATE_BLIND";
    case modifierstate::MODIFIER_STATE_OUT_OF_GAME: return "MODIFIER_STATE_OUT_OF_GAME";
    case modifierstate::MODIFIER_STATE_FAKE_ALLY: return "MODIFIER_STATE_FAKE_ALLY";
    case modifierstate::MODIFIER_STATE_FLYING_FOR_PATHING_PURPOSES_ONLY: return "MODIFIER_STATE_FLYING_FOR_PATHING_PURPOSES_ONLY";
    case modifierstate::MODIFIER_STATE_TRUESIGHT_IMMUNE: return "MODIFIER_STATE_TRUESIGHT_IMMUNE";
    case modifierstate::MODIFIER_STATE_UNTARGETABLE: return "MODIFIER_STATE_UNTARGETABLE";
    case modifierstate::MODIFIER_STATE_UNTARGETABLE_ALLIED: return "MODIFIER_STATE_UNTARGETABLE_ALLIED";
    case modifierstate::MODIFIER_STATE_UNTARGETABLE_ENEMY: return "MODIFIER_STATE_UNTARGETABLE_ENEMY";
    case modifierstate::MODIFIER_STATE_UNTARGETABLE_SELF: return "MODIFIER_STATE_UNTARGETABLE_SELF";
    case modifierstate::MODIFIER_STATE_IGNORING_MOVE_AND_ATTACK_ORDERS: return "MODIFIER_STATE_IGNORING_MOVE_AND_ATTACK_ORDERS";
    case modifierstate::MODIFIER_STATE_ALLOW_PATHING_THROUGH_TREES: return "MODIFIER_STATE_ALLOW_PATHING_THROUGH_TREES";
    case modifierstate::MODIFIER_STATE_NOT_ON_MINIMAP_FOR_ENEMIES: return "MODIFIER_STATE_NOT_ON_MINIMAP_FOR_ENEMIES";
    case modifierstate::MODIFIER_STATE_UNSLOWABLE: return "MODIFIER_STATE_UNSLOWABLE";
    case modifierstate::MODIFIER_STATE_TETHERED: return "MODIFIER_STATE_TETHERED";
    case modifierstate::MODIFIER_STATE_IGNORING_STOP_ORDERS: return "MODIFIER_STATE_IGNORING_STOP_ORDERS";
    case modifierstate::MODIFIER_STATE_FEARED: return "MODIFIER_STATE_FEARED";
    case modifierstate::MODIFIER_STATE_TAUNTED: return "MODIFIER_STATE_TAUNTED";
    case modifierstate::MODIFIER_STATE_CANNOT_BE_MOTION_CONTROLLED: return "MODIFIER_STATE_CANNOT_BE_MOTION_CONTROLLED";
    case modifierstate::MODIFIER_STATE_FORCED_FLYING_VISION: return "MODIFIER_STATE_FORCED_FLYING_VISION";
    case modifierstate::MODIFIER_STATE_ATTACK_ALLIES: return "MODIFIER_STATE_ATTACK_ALLIES";
    case modifierstate::MODIFIER_STATE_ALLOW_PATHING_THROUGH_CLIFFS: return "MODIFIER_STATE_ALLOW_PATHING_THROUGH_CLIFFS";
    case modifierstate::MODIFIER_STATE_ALLOW_PATHING_THROUGH_POWER_COGS: return "MODIFIER_STATE_ALLOW_PATHING_THROUGH_POWER_COGS";
    case modifierstate::MODIFIER_STATE_SPECIALLY_UNDENIABLE: return "MODIFIER_STATE_SPECIALLY_UNDENIABLE";
    case modifierstate::MODIFIER_STATE_ALLOW_PATHING_THROUGH_OBSTRUCTIONS: return "MODIFIER_STATE_ALLOW_PATHING_THROUGH_OBSTRUCTIONS";
    case modifierstate::MODIFIER_STATE_DEBUFF_IMMUNE: return "MODIFIER_STATE_DEBUFF_IMMUNE";
    case modifierstate::MODIFIER_STATE_ALLOW_PATHING_THROUGH_BASE_BLOCKER: return "MODIFIER_STATE_ALLOW_PATHING_THROUGH_BASE_BLOCKER";
    case modifierstate::MODIFIER_STATE_IGNORING_MOVE_ORDERS: return "MODIFIER_STATE_IGNORING_MOVE_ORDERS";
    case modifierstate::MODIFIER_STATE_ATTACKS_ARE_MELEE: return "MODIFIER_STATE_ATTACKS_ARE_MELEE";
    case modifierstate::MODIFIER_STATE_CAN_USE_BACKPACK_ITEMS: return "MODIFIER_STATE_CAN_USE_BACKPACK_ITEMS";
    case modifierstate::MODIFIER_STATE_CASTS_IGNORE_CHANNELING: return "MODIFIER_STATE_CASTS_IGNORE_CHANNELING";
    case modifierstate::MODIFIER_STATE_ATTACK_SELF: return "MODIFIER_STATE_ATTACK_SELF";
    case modifierstate::MODIFIER_STATE_NEUTRALS_DONT_ATTACK: return "MODIFIER_STATE_NEUTRALS_DONT_ATTACK";
    case modifierstate::MODIFIER_STATE_LAST: return "MODIFIER_STATE_LAST";
    }
    return std::string_view{};
}
constexpr std::string_view Name(navproperties_t v) noexcept {
    switch (v) {
    case navproperties_t::NAV_IGNORE: return "NAV_IGNORE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(quest_hud_types_t v) noexcept {
    switch (v) {
    case quest_hud_types_t::QUEST_HUD_TYPE_DEFAULT: return "QUEST_HUD_TYPE_DEFAULT";
    case quest_hud_types_t::QUEST_HUD_TYPE_GOLD: return "QUEST_HUD_TYPE_GOLD";
    case quest_hud_types_t::QUEST_HUD_TYPE_ATTACK: return "QUEST_HUD_TYPE_ATTACK";
    case quest_hud_types_t::QUEST_HUD_TYPE_DEFEND: return "QUEST_HUD_TYPE_DEFEND";
    case quest_hud_types_t::QUEST_NUM_HUD_TYPES: return "QUEST_NUM_HUD_TYPES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(quest_text_replace_values_t v) noexcept {
    switch (v) {
    case quest_text_replace_values_t::QUEST_TEXT_REPLACE_VALUE_CURRENT_VALUE: return "QUEST_TEXT_REPLACE_VALUE_CURRENT_VALUE";
    case quest_text_replace_values_t::QUEST_TEXT_REPLACE_VALUE_TARGET_VALUE: return "QUEST_TEXT_REPLACE_VALUE_TARGET_VALUE";
    case quest_text_replace_values_t::QUEST_TEXT_REPLACE_VALUE_ROUND: return "QUEST_TEXT_REPLACE_VALUE_ROUND";
    case quest_text_replace_values_t::QUEST_TEXT_REPLACE_VALUE_REWARD: return "QUEST_TEXT_REPLACE_VALUE_REWARD";
    case quest_text_replace_values_t::QUEST_NUM_TEXT_REPLACE_VALUES: return "QUEST_NUM_TEXT_REPLACE_VALUES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(soundcommands_t v) noexcept {
    switch (v) {
    case soundcommands_t::SOUNDCTRL_CHANGE_VOLUME: return "SOUNDCTRL_CHANGE_VOLUME";
    case soundcommands_t::SOUNDCTRL_CHANGE_PITCH: return "SOUNDCTRL_CHANGE_PITCH";
    case soundcommands_t::SOUNDCTRL_STOP: return "SOUNDCTRL_STOP";
    case soundcommands_t::SOUNDCTRL_DESTROY: return "SOUNDCTRL_DESTROY";
    case soundcommands_t::SOUNDCTRL_FADEOUT: return "SOUNDCTRL_FADEOUT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(subquest_player_stat_types_t v) noexcept {
    switch (v) {
    case subquest_player_stat_types_t::SUBQUEST_PLAYER_STAT_GOLD: return "SUBQUEST_PLAYER_STAT_GOLD";
    case subquest_player_stat_types_t::SUBQUEST_PLAYER_STAT_LEVEL: return "SUBQUEST_PLAYER_STAT_LEVEL";
    case subquest_player_stat_types_t::SUBQUEST_PLAYER_STAT_LAST_HITS: return "SUBQUEST_PLAYER_STAT_LAST_HITS";
    case subquest_player_stat_types_t::SUBQUEST_PLAYER_STAT_DENIES: return "SUBQUEST_PLAYER_STAT_DENIES";
    case subquest_player_stat_types_t::SUBQUEST_NUM_PLAYER_STATS: return "SUBQUEST_NUM_PLAYER_STATS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(subquest_text_replace_values_t v) noexcept {
    switch (v) {
    case subquest_text_replace_values_t::SUBQUEST_TEXT_REPLACE_VALUE_CURRENT_VALUE: return "SUBQUEST_TEXT_REPLACE_VALUE_CURRENT_VALUE";
    case subquest_text_replace_values_t::SUBQUEST_TEXT_REPLACE_VALUE_TARGET_VALUE: return "SUBQUEST_TEXT_REPLACE_VALUE_TARGET_VALUE";
    case subquest_text_replace_values_t::SUBQUEST_NUM_TEXT_REPLACE_VALUES: return "SUBQUEST_NUM_TEXT_REPLACE_VALUES";
    }
    return std::string_view{};
}
constexpr std::string_view Name(unacknowledged_item_inventory_positions_t v) noexcept {
    switch (v) {
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_UNKNOWN: return "UNACK_ITEM_UNKNOWN";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_DROPPED: return "UNACK_ITEM_DROPPED";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_CRAFTED: return "UNACK_ITEM_CRAFTED";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_TRADED: return "UNACK_ITEM_TRADED";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_PURCHASED: return "UNACK_ITEM_PURCHASED";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_FOUND_IN_CRATE: return "UNACK_ITEM_FOUND_IN_CRATE";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_GIFTED: return "UNACK_ITEM_GIFTED";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_SUPPORT: return "UNACK_ITEM_SUPPORT";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_PROMOTION: return "UNACK_ITEM_PROMOTION";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_EARNED: return "UNACK_ITEM_EARNED";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_REFUNDED: return "UNACK_ITEM_REFUNDED";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_GIFT_WRAPPED: return "UNACK_ITEM_GIFT_WRAPPED";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_FOREIGN: return "UNACK_ITEM_FOREIGN";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_COLLECTION_REWARD: return "UNACK_ITEM_COLLECTION_REWARD";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_PREVIEW_ITEM: return "UNACK_ITEM_PREVIEW_ITEM";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_PREVIEW_ITEM_PURCHASED: return "UNACK_ITEM_PREVIEW_ITEM_PURCHASED";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_PERIODIC_SCORE_REWARD: return "UNACK_ITEM_PERIODIC_SCORE_REWARD";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_RECYCLING: return "UNACK_ITEM_RECYCLING";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_TOURNAMENT_DROP: return "UNACK_ITEM_TOURNAMENT_DROP";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_RECIPE_OUTPUT: return "UNACK_ITEM_RECIPE_OUTPUT";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_COMMUNITY_MARKET_PURCHASE: return "UNACK_ITEM_COMMUNITY_MARKET_PURCHASE";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_GEM_EXTRACT: return "UNACK_ITEM_GEM_EXTRACT";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_COMPENDIUM_REWARD: return "UNACK_ITEM_COMPENDIUM_REWARD";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_COMPENDIUM_DROP: return "UNACK_ITEM_COMPENDIUM_DROP";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_SEASONAL_ITEM_GRANT: return "UNACK_ITEM_SEASONAL_ITEM_GRANT";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_PLUS_REWARD: return "UNACK_ITEM_PLUS_REWARD";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_FROSTIVUS_REWARD: return "UNACK_ITEM_FROSTIVUS_REWARD";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_COMPENDIUM_GIFT: return "UNACK_ITEM_COMPENDIUM_GIFT";
    case unacknowledged_item_inventory_positions_t::UNACK_ITEM_TRANSMUTED: return "UNACK_ITEM_TRANSMUTED";
    case unacknowledged_item_inventory_positions_t::UNACK_NUM_METHODS: return "UNACK_NUM_METHODS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(vote_create_failed_t v) noexcept {
    switch (v) {
    case vote_create_failed_t::VOTE_FAILED_GENERIC: return "VOTE_FAILED_GENERIC";
    case vote_create_failed_t::VOTE_FAILED_TRANSITIONING_PLAYERS: return "VOTE_FAILED_TRANSITIONING_PLAYERS";
    case vote_create_failed_t::VOTE_FAILED_RATE_EXCEEDED: return "VOTE_FAILED_RATE_EXCEEDED";
    case vote_create_failed_t::VOTE_FAILED_YES_MUST_EXCEED_NO: return "VOTE_FAILED_YES_MUST_EXCEED_NO";
    case vote_create_failed_t::VOTE_FAILED_QUORUM_FAILURE: return "VOTE_FAILED_QUORUM_FAILURE";
    case vote_create_failed_t::VOTE_FAILED_ISSUE_DISABLED: return "VOTE_FAILED_ISSUE_DISABLED";
    case vote_create_failed_t::VOTE_FAILED_MAP_NOT_FOUND: return "VOTE_FAILED_MAP_NOT_FOUND";
    case vote_create_failed_t::VOTE_FAILED_MAP_NAME_REQUIRED: return "VOTE_FAILED_MAP_NAME_REQUIRED";
    case vote_create_failed_t::VOTE_FAILED_FAILED_RECENTLY: return "VOTE_FAILED_FAILED_RECENTLY";
    case vote_create_failed_t::VOTE_FAILED_TEAM_CANT_CALL: return "VOTE_FAILED_TEAM_CANT_CALL";
    case vote_create_failed_t::VOTE_FAILED_WAITINGFORPLAYERS: return "VOTE_FAILED_WAITINGFORPLAYERS";
    case vote_create_failed_t::VOTE_FAILED_PLAYERNOTFOUND: return "VOTE_FAILED_PLAYERNOTFOUND";
    case vote_create_failed_t::VOTE_FAILED_CANNOT_KICK_ADMIN: return "VOTE_FAILED_CANNOT_KICK_ADMIN";
    case vote_create_failed_t::VOTE_FAILED_SCRAMBLE_IN_PROGRESS: return "VOTE_FAILED_SCRAMBLE_IN_PROGRESS";
    case vote_create_failed_t::VOTE_FAILED_SPECTATOR: return "VOTE_FAILED_SPECTATOR";
    case vote_create_failed_t::VOTE_FAILED_MAX: return "VOTE_FAILED_MAX";
    }
    return std::string_view{};
}

} // namespace dota::schema_enum::server
