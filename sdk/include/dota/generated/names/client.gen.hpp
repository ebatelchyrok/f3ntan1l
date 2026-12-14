#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (client).
// Name(E) for schema enums of module 'client': include on demand, unused functions cost nothing.

#include "dota/generated/schema_enums_client.gen.hpp"
#include <string_view>

namespace dota::schema_enum::client {

constexpr std::string_view Name(C_BaseCombatCharacter_WaterWakeMode_t v) noexcept {
    switch (v) {
    case C_BaseCombatCharacter_WaterWakeMode_t::WATER_WAKE_NONE: return "WATER_WAKE_NONE";
    case C_BaseCombatCharacter_WaterWakeMode_t::WATER_WAKE_IDLE: return "WATER_WAKE_IDLE";
    case C_BaseCombatCharacter_WaterWakeMode_t::WATER_WAKE_WALKING: return "WATER_WAKE_WALKING";
    case C_BaseCombatCharacter_WaterWakeMode_t::WATER_WAKE_RUNNING: return "WATER_WAKE_RUNNING";
    case C_BaseCombatCharacter_WaterWakeMode_t::WATER_WAKE_WATER_OVERHEAD: return "WATER_WAKE_WATER_OVERHEAD";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAKeybindCommand_t v) noexcept {
    switch (v) {
    case DOTAKeybindCommand_t::DOTA_KEYBIND_NONE: return "DOTA_KEYBIND_NONE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_FIRST: return "DOTA_KEYBIND_FIRST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CAMERA_DOWN: return "DOTA_KEYBIND_CAMERA_DOWN";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CAMERA_LEFT: return "DOTA_KEYBIND_CAMERA_LEFT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CAMERA_RIGHT: return "DOTA_KEYBIND_CAMERA_RIGHT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CAMERA_GRIP: return "DOTA_KEYBIND_CAMERA_GRIP";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CAMERA_YAW_GRIP: return "DOTA_KEYBIND_CAMERA_YAW_GRIP";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CAMERA_SAVED_POSITION_1: return "DOTA_KEYBIND_CAMERA_SAVED_POSITION_1";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CAMERA_SAVED_POSITION_2: return "DOTA_KEYBIND_CAMERA_SAVED_POSITION_2";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CAMERA_SAVED_POSITION_3: return "DOTA_KEYBIND_CAMERA_SAVED_POSITION_3";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CAMERA_SAVED_POSITION_4: return "DOTA_KEYBIND_CAMERA_SAVED_POSITION_4";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CAMERA_SAVED_POSITION_5: return "DOTA_KEYBIND_CAMERA_SAVED_POSITION_5";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CAMERA_SAVED_POSITION_6: return "DOTA_KEYBIND_CAMERA_SAVED_POSITION_6";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CAMERA_SAVED_POSITION_7: return "DOTA_KEYBIND_CAMERA_SAVED_POSITION_7";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CAMERA_SAVED_POSITION_8: return "DOTA_KEYBIND_CAMERA_SAVED_POSITION_8";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CAMERA_SAVED_POSITION_9: return "DOTA_KEYBIND_CAMERA_SAVED_POSITION_9";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CAMERA_SAVED_POSITION_10: return "DOTA_KEYBIND_CAMERA_SAVED_POSITION_10";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_HERO_ATTACK: return "DOTA_KEYBIND_HERO_ATTACK";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_HERO_MOVE: return "DOTA_KEYBIND_HERO_MOVE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_HERO_MOVE_DIRECTION: return "DOTA_KEYBIND_HERO_MOVE_DIRECTION";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_PATROL: return "DOTA_KEYBIND_PATROL";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_HERO_STOP: return "DOTA_KEYBIND_HERO_STOP";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_HERO_HOLD: return "DOTA_KEYBIND_HERO_HOLD";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_HERO_SELECT: return "DOTA_KEYBIND_HERO_SELECT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_COURIER_SELECT: return "DOTA_KEYBIND_COURIER_SELECT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_COURIER_DELIVER: return "DOTA_KEYBIND_COURIER_DELIVER";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_COURIER_BURST: return "DOTA_KEYBIND_COURIER_BURST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_COURIER_SHIELD: return "DOTA_KEYBIND_COURIER_SHIELD";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_PAUSE: return "DOTA_KEYBIND_PAUSE";
    case DOTAKeybindCommand_t::DOTA_SELECT_ALL: return "DOTA_SELECT_ALL";
    case DOTAKeybindCommand_t::DOTA_SELECT_ALL_OTHERS: return "DOTA_SELECT_ALL_OTHERS";
    case DOTAKeybindCommand_t::DOTA_RECENT_EVENT: return "DOTA_RECENT_EVENT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_TEAM: return "DOTA_KEYBIND_CHAT_TEAM";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_GLOBAL: return "DOTA_KEYBIND_CHAT_GLOBAL";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_TEAM2: return "DOTA_KEYBIND_CHAT_TEAM2";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_GLOBAL2: return "DOTA_KEYBIND_CHAT_GLOBAL2";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_VOICE_PARTY: return "DOTA_KEYBIND_CHAT_VOICE_PARTY";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_VOICE_TEAM: return "DOTA_KEYBIND_CHAT_VOICE_TEAM";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_WHEEL: return "DOTA_KEYBIND_CHAT_WHEEL";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_WHEEL2: return "DOTA_KEYBIND_CHAT_WHEEL2";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_WHEEL_CARE: return "DOTA_KEYBIND_CHAT_WHEEL_CARE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_WHEEL_BACK: return "DOTA_KEYBIND_CHAT_WHEEL_BACK";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_WHEEL_NEED_WARDS: return "DOTA_KEYBIND_CHAT_WHEEL_NEED_WARDS";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_WHEEL_STUN: return "DOTA_KEYBIND_CHAT_WHEEL_STUN";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_WHEEL_HELP: return "DOTA_KEYBIND_CHAT_WHEEL_HELP";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_WHEEL_GET_PUSH: return "DOTA_KEYBIND_CHAT_WHEEL_GET_PUSH";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_WHEEL_GOOD_JOB: return "DOTA_KEYBIND_CHAT_WHEEL_GOOD_JOB";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_WHEEL_MISSING: return "DOTA_KEYBIND_CHAT_WHEEL_MISSING";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_WHEEL_MISSING_TOP: return "DOTA_KEYBIND_CHAT_WHEEL_MISSING_TOP";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_WHEEL_MISSING_MIDDLE: return "DOTA_KEYBIND_CHAT_WHEEL_MISSING_MIDDLE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CHAT_WHEEL_MISSING_BOTTOM: return "DOTA_KEYBIND_CHAT_WHEEL_MISSING_BOTTOM";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_HERO_CHAT_WHEEL: return "DOTA_KEYBIND_HERO_CHAT_WHEEL";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPRAY_WHEEL: return "DOTA_KEYBIND_SPRAY_WHEEL";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_PRIMARY1: return "DOTA_KEYBIND_ABILITY_PRIMARY1";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_PRIMARY2: return "DOTA_KEYBIND_ABILITY_PRIMARY2";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_PRIMARY3: return "DOTA_KEYBIND_ABILITY_PRIMARY3";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_SECONDARY1: return "DOTA_KEYBIND_ABILITY_SECONDARY1";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_SECONDARY2: return "DOTA_KEYBIND_ABILITY_SECONDARY2";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_ULTIMATE: return "DOTA_KEYBIND_ABILITY_ULTIMATE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_TALENT_UPGRADE_LEFT: return "DOTA_KEYBIND_TALENT_UPGRADE_LEFT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_TALENT_UPGRADE_RIGHT: return "DOTA_KEYBIND_TALENT_UPGRADE_RIGHT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_TALENT_UPGRADE_ATTRIBUTE: return "DOTA_KEYBIND_TALENT_UPGRADE_ATTRIBUTE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_NEUTRAL_ITEM_SELECT1: return "DOTA_KEYBIND_NEUTRAL_ITEM_SELECT1";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_NEUTRAL_ITEM_SELECT2: return "DOTA_KEYBIND_NEUTRAL_ITEM_SELECT2";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_NEUTRAL_ITEM_SELECT3: return "DOTA_KEYBIND_NEUTRAL_ITEM_SELECT3";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_NEUTRAL_ITEM_SELECT4: return "DOTA_KEYBIND_NEUTRAL_ITEM_SELECT4";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_NEUTRAL_ITEM_SELECT5: return "DOTA_KEYBIND_NEUTRAL_ITEM_SELECT5";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_PRIMARY1_QUICKCAST: return "DOTA_KEYBIND_ABILITY_PRIMARY1_QUICKCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_PRIMARY2_QUICKCAST: return "DOTA_KEYBIND_ABILITY_PRIMARY2_QUICKCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_PRIMARY3_QUICKCAST: return "DOTA_KEYBIND_ABILITY_PRIMARY3_QUICKCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_SECONDARY1_QUICKCAST: return "DOTA_KEYBIND_ABILITY_SECONDARY1_QUICKCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_SECONDARY2_QUICKCAST: return "DOTA_KEYBIND_ABILITY_SECONDARY2_QUICKCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_ULTIMATE_QUICKCAST: return "DOTA_KEYBIND_ABILITY_ULTIMATE_QUICKCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_PRIMARY1_EXPLICIT_AUTOCAST: return "DOTA_KEYBIND_ABILITY_PRIMARY1_EXPLICIT_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_PRIMARY2_EXPLICIT_AUTOCAST: return "DOTA_KEYBIND_ABILITY_PRIMARY2_EXPLICIT_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_PRIMARY3_EXPLICIT_AUTOCAST: return "DOTA_KEYBIND_ABILITY_PRIMARY3_EXPLICIT_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_SECONDARY1_EXPLICIT_AUTOCAST: return "DOTA_KEYBIND_ABILITY_SECONDARY1_EXPLICIT_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_SECONDARY2_EXPLICIT_AUTOCAST: return "DOTA_KEYBIND_ABILITY_SECONDARY2_EXPLICIT_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_ULTIMATE_EXPLICIT_AUTOCAST: return "DOTA_KEYBIND_ABILITY_ULTIMATE_EXPLICIT_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_PRIMARY1_QUICKCAST_AUTOCAST: return "DOTA_KEYBIND_ABILITY_PRIMARY1_QUICKCAST_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_PRIMARY2_QUICKCAST_AUTOCAST: return "DOTA_KEYBIND_ABILITY_PRIMARY2_QUICKCAST_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_PRIMARY3_QUICKCAST_AUTOCAST: return "DOTA_KEYBIND_ABILITY_PRIMARY3_QUICKCAST_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_SECONDARY1_QUICKCAST_AUTOCAST: return "DOTA_KEYBIND_ABILITY_SECONDARY1_QUICKCAST_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_SECONDARY2_QUICKCAST_AUTOCAST: return "DOTA_KEYBIND_ABILITY_SECONDARY2_QUICKCAST_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_ULTIMATE_QUICKCAST_AUTOCAST: return "DOTA_KEYBIND_ABILITY_ULTIMATE_QUICKCAST_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_PRIMARY1_AUTOMATIC_AUTOCAST: return "DOTA_KEYBIND_ABILITY_PRIMARY1_AUTOMATIC_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_PRIMARY2_AUTOMATIC_AUTOCAST: return "DOTA_KEYBIND_ABILITY_PRIMARY2_AUTOMATIC_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_PRIMARY3_AUTOMATIC_AUTOCAST: return "DOTA_KEYBIND_ABILITY_PRIMARY3_AUTOMATIC_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_SECONDARY1_AUTOMATIC_AUTOCAST: return "DOTA_KEYBIND_ABILITY_SECONDARY1_AUTOMATIC_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_SECONDARY2_AUTOMATIC_AUTOCAST: return "DOTA_KEYBIND_ABILITY_SECONDARY2_AUTOMATIC_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ABILITY_ULTIMATE_AUTOMATIC_AUTOCAST: return "DOTA_KEYBIND_ABILITY_ULTIMATE_AUTOMATIC_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY1: return "DOTA_KEYBIND_INVENTORY1";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY2: return "DOTA_KEYBIND_INVENTORY2";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY3: return "DOTA_KEYBIND_INVENTORY3";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY4: return "DOTA_KEYBIND_INVENTORY4";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY5: return "DOTA_KEYBIND_INVENTORY5";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY6: return "DOTA_KEYBIND_INVENTORY6";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORYTP: return "DOTA_KEYBIND_INVENTORYTP";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORYNEUTRAL: return "DOTA_KEYBIND_INVENTORYNEUTRAL";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY1_QUICKCAST: return "DOTA_KEYBIND_INVENTORY1_QUICKCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY2_QUICKCAST: return "DOTA_KEYBIND_INVENTORY2_QUICKCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY3_QUICKCAST: return "DOTA_KEYBIND_INVENTORY3_QUICKCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY4_QUICKCAST: return "DOTA_KEYBIND_INVENTORY4_QUICKCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY5_QUICKCAST: return "DOTA_KEYBIND_INVENTORY5_QUICKCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY6_QUICKCAST: return "DOTA_KEYBIND_INVENTORY6_QUICKCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORYTP_QUICKCAST: return "DOTA_KEYBIND_INVENTORYTP_QUICKCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORYNEUTRAL_QUICKCAST: return "DOTA_KEYBIND_INVENTORYNEUTRAL_QUICKCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY1_AUTOCAST: return "DOTA_KEYBIND_INVENTORY1_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY2_AUTOCAST: return "DOTA_KEYBIND_INVENTORY2_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY3_AUTOCAST: return "DOTA_KEYBIND_INVENTORY3_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY4_AUTOCAST: return "DOTA_KEYBIND_INVENTORY4_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY5_AUTOCAST: return "DOTA_KEYBIND_INVENTORY5_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY6_AUTOCAST: return "DOTA_KEYBIND_INVENTORY6_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORYTP_AUTOCAST: return "DOTA_KEYBIND_INVENTORYTP_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORYNEUTRAL_AUTOCAST: return "DOTA_KEYBIND_INVENTORYNEUTRAL_AUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY1_QUICKAUTOCAST: return "DOTA_KEYBIND_INVENTORY1_QUICKAUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY2_QUICKAUTOCAST: return "DOTA_KEYBIND_INVENTORY2_QUICKAUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY3_QUICKAUTOCAST: return "DOTA_KEYBIND_INVENTORY3_QUICKAUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY4_QUICKAUTOCAST: return "DOTA_KEYBIND_INVENTORY4_QUICKAUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY5_QUICKAUTOCAST: return "DOTA_KEYBIND_INVENTORY5_QUICKAUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORY6_QUICKAUTOCAST: return "DOTA_KEYBIND_INVENTORY6_QUICKAUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORYTP_QUICKAUTOCAST: return "DOTA_KEYBIND_INVENTORYTP_QUICKAUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INVENTORYNEUTRAL_QUICKAUTOCAST: return "DOTA_KEYBIND_INVENTORYNEUTRAL_QUICKAUTOCAST";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CONTROL_GROUP1: return "DOTA_KEYBIND_CONTROL_GROUP1";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CONTROL_GROUP2: return "DOTA_KEYBIND_CONTROL_GROUP2";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CONTROL_GROUP3: return "DOTA_KEYBIND_CONTROL_GROUP3";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CONTROL_GROUP4: return "DOTA_KEYBIND_CONTROL_GROUP4";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CONTROL_GROUP5: return "DOTA_KEYBIND_CONTROL_GROUP5";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CONTROL_GROUP6: return "DOTA_KEYBIND_CONTROL_GROUP6";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CONTROL_GROUP7: return "DOTA_KEYBIND_CONTROL_GROUP7";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CONTROL_GROUP8: return "DOTA_KEYBIND_CONTROL_GROUP8";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CONTROL_GROUP9: return "DOTA_KEYBIND_CONTROL_GROUP9";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CONTROL_GROUP10: return "DOTA_KEYBIND_CONTROL_GROUP10";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CONTROL_GROUPCYCLE: return "DOTA_KEYBIND_CONTROL_GROUPCYCLE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SELECT_ALLY1: return "DOTA_KEYBIND_SELECT_ALLY1";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SELECT_ALLY2: return "DOTA_KEYBIND_SELECT_ALLY2";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SELECT_ALLY3: return "DOTA_KEYBIND_SELECT_ALLY3";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SELECT_ALLY4: return "DOTA_KEYBIND_SELECT_ALLY4";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SELECT_ALLY5: return "DOTA_KEYBIND_SELECT_ALLY5";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_TOGGLE: return "DOTA_KEYBIND_SHOP_TOGGLE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SCOREBOARD_TOGGLE: return "DOTA_KEYBIND_SCOREBOARD_TOGGLE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_COMBATLOG_TOGGLE: return "DOTA_KEYBIND_COMBATLOG_TOGGLE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SCREENSHOT: return "DOTA_KEYBIND_SCREENSHOT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ESCAPE: return "DOTA_KEYBIND_ESCAPE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CONSOLE: return "DOTA_KEYBIND_CONSOLE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_DEATH_SUMMARY: return "DOTA_KEYBIND_DEATH_SUMMARY";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_LEARN_ABILITIES: return "DOTA_KEYBIND_LEARN_ABILITIES";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_LEARN_STATS: return "DOTA_KEYBIND_LEARN_STATS";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ACTIVATE_GLYPH: return "DOTA_KEYBIND_ACTIVATE_GLYPH";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_ACTIVATE_RADAR: return "DOTA_KEYBIND_ACTIVATE_RADAR";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_PURCHASE_QUICKBUY: return "DOTA_KEYBIND_PURCHASE_QUICKBUY";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_PURCHASE_STICKY: return "DOTA_KEYBIND_PURCHASE_STICKY";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_TOGGLE_BUYBACK_PROTECTION: return "DOTA_KEYBIND_TOGGLE_BUYBACK_PROTECTION";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_GRAB_STASH_ITEMS: return "DOTA_KEYBIND_GRAB_STASH_ITEMS";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_TOGGLE_AUTOATTACK: return "DOTA_KEYBIND_TOGGLE_AUTOATTACK";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_TOGGLE_OVERLAYMAP: return "DOTA_KEYBIND_TOGGLE_OVERLAYMAP";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_OVERLAYMAP_INPUTKEY: return "DOTA_KEYBIND_OVERLAYMAP_INPUTKEY";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_FILTER_ENEMY: return "DOTA_KEYBIND_FILTER_ENEMY";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_FILTER_ALLY: return "DOTA_KEYBIND_FILTER_ALLY";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_FILTER_HERO: return "DOTA_KEYBIND_FILTER_HERO";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_FILTER_NONHERO: return "DOTA_KEYBIND_FILTER_NONHERO";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_TAUNT: return "DOTA_KEYBIND_TAUNT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_CONSUMABLES: return "DOTA_KEYBIND_SHOP_CONSUMABLES";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_ATTRIBUTES: return "DOTA_KEYBIND_SHOP_ATTRIBUTES";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_ARMAMENTS: return "DOTA_KEYBIND_SHOP_ARMAMENTS";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_ARCANE: return "DOTA_KEYBIND_SHOP_ARCANE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_BASICS: return "DOTA_KEYBIND_SHOP_BASICS";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SUPPORT: return "DOTA_KEYBIND_SHOP_SUPPORT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_CASTER: return "DOTA_KEYBIND_SHOP_CASTER";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_WEAPONS: return "DOTA_KEYBIND_SHOP_WEAPONS";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_ARMOR: return "DOTA_KEYBIND_SHOP_ARMOR";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_ARTIFACTS: return "DOTA_KEYBIND_SHOP_ARTIFACTS";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SIDE_PAGE_1: return "DOTA_KEYBIND_SHOP_SIDE_PAGE_1";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SIDE_PAGE_2: return "DOTA_KEYBIND_SHOP_SIDE_PAGE_2";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SECRET: return "DOTA_KEYBIND_SHOP_SECRET";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SEARCHBOX: return "DOTA_KEYBIND_SHOP_SEARCHBOX";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SLOT_1: return "DOTA_KEYBIND_SHOP_SLOT_1";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SLOT_2: return "DOTA_KEYBIND_SHOP_SLOT_2";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SLOT_3: return "DOTA_KEYBIND_SHOP_SLOT_3";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SLOT_4: return "DOTA_KEYBIND_SHOP_SLOT_4";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SLOT_5: return "DOTA_KEYBIND_SHOP_SLOT_5";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SLOT_6: return "DOTA_KEYBIND_SHOP_SLOT_6";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SLOT_7: return "DOTA_KEYBIND_SHOP_SLOT_7";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SLOT_8: return "DOTA_KEYBIND_SHOP_SLOT_8";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SLOT_9: return "DOTA_KEYBIND_SHOP_SLOT_9";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SLOT_10: return "DOTA_KEYBIND_SHOP_SLOT_10";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SLOT_11: return "DOTA_KEYBIND_SHOP_SLOT_11";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SLOT_12: return "DOTA_KEYBIND_SHOP_SLOT_12";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SLOT_13: return "DOTA_KEYBIND_SHOP_SLOT_13";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SHOP_SLOT_14: return "DOTA_KEYBIND_SHOP_SLOT_14";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_CAMERA_UP: return "DOTA_KEYBIND_SPEC_CAMERA_UP";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_CAMERA_DOWN: return "DOTA_KEYBIND_SPEC_CAMERA_DOWN";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_CAMERA_LEFT: return "DOTA_KEYBIND_SPEC_CAMERA_LEFT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_CAMERA_RIGHT: return "DOTA_KEYBIND_SPEC_CAMERA_RIGHT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_CAMERA_GRIP: return "DOTA_KEYBIND_SPEC_CAMERA_GRIP";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_1: return "DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_1";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_2: return "DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_2";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_3: return "DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_3";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_4: return "DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_4";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_5: return "DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_5";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_6: return "DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_6";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_7: return "DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_7";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_8: return "DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_8";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_9: return "DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_9";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_10: return "DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_10";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_UNIT_SELECT: return "DOTA_KEYBIND_SPEC_UNIT_SELECT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_HERO_SELECT: return "DOTA_KEYBIND_SPEC_HERO_SELECT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_PAUSE: return "DOTA_KEYBIND_SPEC_PAUSE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_CHAT: return "DOTA_KEYBIND_SPEC_CHAT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_SCOREBOARD: return "DOTA_KEYBIND_SPEC_SCOREBOARD";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_INCREASE_REPLAY_SPEED: return "DOTA_KEYBIND_SPEC_INCREASE_REPLAY_SPEED";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_DECREASE_REPLAY_SPEED: return "DOTA_KEYBIND_SPEC_DECREASE_REPLAY_SPEED";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_STATS_ITEM: return "DOTA_KEYBIND_SPEC_STATS_ITEM";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_STATS_GOLD: return "DOTA_KEYBIND_SPEC_STATS_GOLD";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_STATS_XP: return "DOTA_KEYBIND_SPEC_STATS_XP";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_STATS_FANTASY: return "DOTA_KEYBIND_SPEC_STATS_FANTASY";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_STATS_WINCHANCE: return "DOTA_KEYBIND_SPEC_STATS_WINCHANCE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_FOW_TOGGLEBOTH: return "DOTA_KEYBIND_SPEC_FOW_TOGGLEBOTH";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_FOW_TOGGLERADIENT: return "DOTA_KEYBIND_SPEC_FOW_TOGGLERADIENT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_FOW_TOGGLEDIRE: return "DOTA_KEYBIND_SPEC_FOW_TOGGLEDIRE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_OPEN_BROADCASTER_MENU: return "DOTA_KEYBIND_SPEC_OPEN_BROADCASTER_MENU";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_DROPDOWN_KDA: return "DOTA_KEYBIND_SPEC_DROPDOWN_KDA";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_DROPDOWN_LASTHITS_DENIES: return "DOTA_KEYBIND_SPEC_DROPDOWN_LASTHITS_DENIES";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_DROPDOWN_LEVEL: return "DOTA_KEYBIND_SPEC_DROPDOWN_LEVEL";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_DROPDOWN_XP_PER_MIN: return "DOTA_KEYBIND_SPEC_DROPDOWN_XP_PER_MIN";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_DROPDOWN_GOLD: return "DOTA_KEYBIND_SPEC_DROPDOWN_GOLD";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_DROPDOWN_TOTALGOLD: return "DOTA_KEYBIND_SPEC_DROPDOWN_TOTALGOLD";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_DROPDOWN_GOLD_PER_MIN: return "DOTA_KEYBIND_SPEC_DROPDOWN_GOLD_PER_MIN";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_DROPDOWN_BUYBACK: return "DOTA_KEYBIND_SPEC_DROPDOWN_BUYBACK";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_DROPDOWN_NETWORTH: return "DOTA_KEYBIND_SPEC_DROPDOWN_NETWORTH";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_DROPDOWN_FANTASY: return "DOTA_KEYBIND_SPEC_DROPDOWN_FANTASY";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_DROPDOWN_SORT: return "DOTA_KEYBIND_SPEC_DROPDOWN_SORT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_DROPDOWN_CLOSE: return "DOTA_KEYBIND_SPEC_DROPDOWN_CLOSE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_FOCUS_PLAYER_1: return "DOTA_KEYBIND_SPEC_FOCUS_PLAYER_1";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_FOCUS_PLAYER_2: return "DOTA_KEYBIND_SPEC_FOCUS_PLAYER_2";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_FOCUS_PLAYER_3: return "DOTA_KEYBIND_SPEC_FOCUS_PLAYER_3";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_FOCUS_PLAYER_4: return "DOTA_KEYBIND_SPEC_FOCUS_PLAYER_4";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_FOCUS_PLAYER_5: return "DOTA_KEYBIND_SPEC_FOCUS_PLAYER_5";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_FOCUS_PLAYER_6: return "DOTA_KEYBIND_SPEC_FOCUS_PLAYER_6";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_FOCUS_PLAYER_7: return "DOTA_KEYBIND_SPEC_FOCUS_PLAYER_7";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_FOCUS_PLAYER_8: return "DOTA_KEYBIND_SPEC_FOCUS_PLAYER_8";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_FOCUS_PLAYER_9: return "DOTA_KEYBIND_SPEC_FOCUS_PLAYER_9";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_FOCUS_PLAYER_10: return "DOTA_KEYBIND_SPEC_FOCUS_PLAYER_10";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_SPEC_COACH_VIEWTOGGLE: return "DOTA_KEYBIND_SPEC_COACH_VIEWTOGGLE";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_INSPECTHEROINWORLD: return "DOTA_KEYBIND_INSPECTHEROINWORLD";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CAMERA_ZOOM_IN: return "DOTA_KEYBIND_CAMERA_ZOOM_IN";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CAMERA_ZOOM_OUT: return "DOTA_KEYBIND_CAMERA_ZOOM_OUT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_CONTROL_GROUPCYCLEPREV: return "DOTA_KEYBIND_CONTROL_GROUPCYCLEPREV";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_DOTA_ALT: return "DOTA_KEYBIND_DOTA_ALT";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_DOTA_ALTERNATIVE_CAST_SWITCH: return "DOTA_KEYBIND_DOTA_ALTERNATIVE_CAST_SWITCH";
    case DOTAKeybindCommand_t::DOTA_KEYBIND_COUNT: return "DOTA_KEYBIND_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTAKeybindTemplate_t v) noexcept {
    switch (v) {
    case DOTAKeybindTemplate_t::DOTA_KEYBIND_TEMPLATE_ARROW: return "DOTA_KEYBIND_TEMPLATE_ARROW";
    case DOTAKeybindTemplate_t::DOTA_KEYBIND_TEMPLATE_WASD: return "DOTA_KEYBIND_TEMPLATE_WASD";
    case DOTAKeybindTemplate_t::DOTA_KEYBIND_TEMPLATE_LEGACY: return "DOTA_KEYBIND_TEMPLATE_LEGACY";
    case DOTAKeybindTemplate_t::DOTA_KEYBIND_TEMPLATE_MMO: return "DOTA_KEYBIND_TEMPLATE_MMO";
    case DOTAKeybindTemplate_t::DOTA_KEYBIND_TEMPLATE_LOL: return "DOTA_KEYBIND_TEMPLATE_LOL";
    case DOTAKeybindTemplate_t::DOTA_KEYBIND_TEMPLATE_HON: return "DOTA_KEYBIND_TEMPLATE_HON";
    case DOTAKeybindTemplate_t::DOTA_KEYBIND_TEMPLATE_SMITE: return "DOTA_KEYBIND_TEMPLATE_SMITE";
    case DOTAKeybindTemplate_t::DOTA_KEYBIND_TEMPLATE_COUNT: return "DOTA_KEYBIND_TEMPLATE_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DOTA_WatchReplayType v) noexcept {
    switch (v) {
    case DOTA_WatchReplayType::DOTA_WATCH_REPLAY_NORMAL: return "DOTA_WATCH_REPLAY_NORMAL";
    case DOTA_WatchReplayType::DOTA_WATCH_REPLAY_HIGHLIGHTS: return "DOTA_WATCH_REPLAY_HIGHLIGHTS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DarkCarnivalRewardVisual_t v) noexcept {
    switch (v) {
    case DarkCarnivalRewardVisual_t::k_eDarkCarnivalRewardVisual_Invalid: return "k_eDarkCarnivalRewardVisual_Invalid";
    case DarkCarnivalRewardVisual_t::k_eDarkCarnivalRewardVisual_Coin: return "k_eDarkCarnivalRewardVisual_Coin";
    case DarkCarnivalRewardVisual_t::k_eDarkCarnivalRewardVisual_Tome: return "k_eDarkCarnivalRewardVisual_Tome";
    case DarkCarnivalRewardVisual_t::k_eDarkCarnivalRewardVisual_Chest: return "k_eDarkCarnivalRewardVisual_Chest";
    case DarkCarnivalRewardVisual_t::k_eDarkCarnivalRewardVisual_Chest_Small: return "k_eDarkCarnivalRewardVisual_Chest_Small";
    case DarkCarnivalRewardVisual_t::k_eDarkCarnivalRewardVisual_Encounter: return "k_eDarkCarnivalRewardVisual_Encounter";
    case DarkCarnivalRewardVisual_t::k_eDarkCarnivalRewardVisual_CandyBag: return "k_eDarkCarnivalRewardVisual_CandyBag";
    case DarkCarnivalRewardVisual_t::k_eDarkCarnivalRewardVisual_Emoticon: return "k_eDarkCarnivalRewardVisual_Emoticon";
    case DarkCarnivalRewardVisual_t::k_eDarkCarnivalRewardVisual_Spray: return "k_eDarkCarnivalRewardVisual_Spray";
    case DarkCarnivalRewardVisual_t::k_eDarkCarnivalRewardVisual_LoadingScreen: return "k_eDarkCarnivalRewardVisual_LoadingScreen";
    case DarkCarnivalRewardVisual_t::k_eDarkCarnivalRewardVisual_Oracle: return "k_eDarkCarnivalRewardVisual_Oracle";
    case DarkCarnivalRewardVisual_t::k_eDarkCarnivalRewardVisual_HeroItemSet: return "k_eDarkCarnivalRewardVisual_HeroItemSet";
    case DarkCarnivalRewardVisual_t::k_eDarkCarnivalRewardVisual_ShowcaseDecoration: return "k_eDarkCarnivalRewardVisual_ShowcaseDecoration";
    case DarkCarnivalRewardVisual_t::k_eDarkCarnivalRewardVisual_EconItem: return "k_eDarkCarnivalRewardVisual_EconItem";
    case DarkCarnivalRewardVisual_t::k_eDarkCarnivalRewardVisual_Start: return "k_eDarkCarnivalRewardVisual_Start";
    case DarkCarnivalRewardVisual_t::k_eDarkCarnivalRewardVisual_End: return "k_eDarkCarnivalRewardVisual_End";
    case DarkCarnivalRewardVisual_t::k_eDarkCarnivalRewardVisual_Completed: return "k_eDarkCarnivalRewardVisual_Completed";
    }
    return std::string_view{};
}
constexpr std::string_view Name(DotaCustomUIType_t v) noexcept {
    switch (v) {
    case DotaCustomUIType_t::DOTA_CUSTOM_UI_TYPE_HUD: return "DOTA_CUSTOM_UI_TYPE_HUD";
    case DotaCustomUIType_t::DOTA_CUSTOM_UI_TYPE_HERO_SELECTION: return "DOTA_CUSTOM_UI_TYPE_HERO_SELECTION";
    case DotaCustomUIType_t::DOTA_CUSTOM_UI_TYPE_PREGAME_STRATEGY: return "DOTA_CUSTOM_UI_TYPE_PREGAME_STRATEGY";
    case DotaCustomUIType_t::DOTA_CUSTOM_UI_TYPE_GAME_INFO: return "DOTA_CUSTOM_UI_TYPE_GAME_INFO";
    case DotaCustomUIType_t::DOTA_CUSTOM_UI_TYPE_GAME_SETUP: return "DOTA_CUSTOM_UI_TYPE_GAME_SETUP";
    case DotaCustomUIType_t::DOTA_CUSTOM_UI_TYPE_FLYOUT_SCOREBOARD: return "DOTA_CUSTOM_UI_TYPE_FLYOUT_SCOREBOARD";
    case DotaCustomUIType_t::DOTA_CUSTOM_UI_TYPE_HUD_TOP_BAR: return "DOTA_CUSTOM_UI_TYPE_HUD_TOP_BAR";
    case DotaCustomUIType_t::DOTA_CUSTOM_UI_TYPE_END_SCREEN: return "DOTA_CUSTOM_UI_TYPE_END_SCREEN";
    case DotaCustomUIType_t::DOTA_CUSTOM_UI_TYPE_COUNT: return "DOTA_CUSTOM_UI_TYPE_COUNT";
    case DotaCustomUIType_t::DOTA_CUSTOM_UI_TYPE_INVALID: return "DOTA_CUSTOM_UI_TYPE_INVALID";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EArtyGameObjectType v) noexcept {
    switch (v) {
    case EArtyGameObjectType::k_eTypeObject: return "k_eTypeObject";
    case EArtyGameObjectType::k_eTypeShot: return "k_eTypeShot";
    case EArtyGameObjectType::k_eTypeTrail: return "k_eTypeTrail";
    case EArtyGameObjectType::k_eTypeCannon: return "k_eTypeCannon";
    case EArtyGameObjectType::k_eTypePlayer: return "k_eTypePlayer";
    case EArtyGameObjectType::k_eTypeEnemy: return "k_eTypeEnemy";
    case EArtyGameObjectType::k_eTypeFX: return "k_eTypeFX";
    case EArtyGameObjectType::k_eTypeUI: return "k_eTypeUI";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EArtyGraphicsType v) noexcept {
    switch (v) {
    case EArtyGraphicsType::k_eSprite: return "k_eSprite";
    case EArtyGraphicsType::k_eAnimatedSprite: return "k_eAnimatedSprite";
    case EArtyGraphicsType::k_eProgressBar: return "k_eProgressBar";
    case EArtyGraphicsType::k_eUnit: return "k_eUnit";
    case EArtyGraphicsType::k_eHero: return "k_eHero";
    case EArtyGraphicsType::k_eParticle: return "k_eParticle";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EArtyHitboxType v) noexcept {
    switch (v) {
    case EArtyHitboxType::k_eAABB: return "k_eAABB";
    case EArtyHitboxType::k_eCircle: return "k_eCircle";
    case EArtyHitboxType::k_eLine: return "k_eLine";
    case EArtyHitboxType::k_eRay: return "k_eRay";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EArtyLayer v) noexcept {
    switch (v) {
    case EArtyLayer::k_eDefault: return "k_eDefault";
    case EArtyLayer::k_eTerrain: return "k_eTerrain";
    case EArtyLayer::k_eShots: return "k_eShots";
    case EArtyLayer::k_eRays: return "k_eRays";
    case EArtyLayer::k_eFX: return "k_eFX";
    case EArtyLayer::k_ePhysical: return "k_ePhysical";
    case EArtyLayer::k_eFullObjects: return "k_eFullObjects";
    case EArtyLayer::k_eAllLayers: return "k_eAllLayers";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EArtyOrderFlag v) noexcept {
    switch (v) {
    case EArtyOrderFlag::k_EArtyOrderFlag_None: return "k_EArtyOrderFlag_None";
    case EArtyOrderFlag::k_EArtyOrderFlag_MoveLeft: return "k_EArtyOrderFlag_MoveLeft";
    case EArtyOrderFlag::k_EArtyOrderFlag_MoveRight: return "k_EArtyOrderFlag_MoveRight";
    case EArtyOrderFlag::k_EArtyOrderFlag_AimUp: return "k_EArtyOrderFlag_AimUp";
    case EArtyOrderFlag::k_EArtyOrderFlag_AimDown: return "k_EArtyOrderFlag_AimDown";
    case EArtyOrderFlag::k_EArtyOrderFlag_NextWeapon: return "k_EArtyOrderFlag_NextWeapon";
    case EArtyOrderFlag::k_EArtyOrderFlag_PrevWeapon: return "k_EArtyOrderFlag_PrevWeapon";
    case EArtyOrderFlag::k_EArtyOrderFlag_FireStart: return "k_EArtyOrderFlag_FireStart";
    case EArtyOrderFlag::k_EArtyOrderFlag_FireStop: return "k_EArtyOrderFlag_FireStop";
    case EArtyOrderFlag::k_EArtyOrderFlag_FineControl: return "k_EArtyOrderFlag_FineControl";
    case EArtyOrderFlag::k_EArtyOrderFlag_PowerUp: return "k_EArtyOrderFlag_PowerUp";
    case EArtyOrderFlag::k_EArtyOrderFlag_PowerDown: return "k_EArtyOrderFlag_PowerDown";
    case EArtyOrderFlag::k_EArtyOrderFlag_MoveUp: return "k_EArtyOrderFlag_MoveUp";
    case EArtyOrderFlag::k_EArtyOrderFlag_MoveDown: return "k_EArtyOrderFlag_MoveDown";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EArtyTeam v) noexcept {
    switch (v) {
    case EArtyTeam::k_eNoTeam: return "k_eNoTeam";
    case EArtyTeam::k_eYou: return "k_eYou";
    case EArtyTeam::k_eThem: return "k_eThem";
    case EArtyTeam::k_eNeutral: return "k_eNeutral";
    case EArtyTeam::k_ePlayers: return "k_ePlayers";
    case EArtyTeam::k_eAllTeams: return "k_eAllTeams";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EBingoAuditAction v) noexcept {
    switch (v) {
    case EBingoAuditAction::k_eBingoAuditAction_Invalid: return "k_eBingoAuditAction_Invalid";
    case EBingoAuditAction::k_eBingoAuditAction_DevModifyTokens: return "k_eBingoAuditAction_DevModifyTokens";
    case EBingoAuditAction::k_eBingoAuditAction_DevClearInventory: return "k_eBingoAuditAction_DevClearInventory";
    case EBingoAuditAction::k_eBingoAuditAction_DevRerollCard: return "k_eBingoAuditAction_DevRerollCard";
    case EBingoAuditAction::k_eBingoAuditAction_ShuffleCard: return "k_eBingoAuditAction_ShuffleCard";
    case EBingoAuditAction::k_eBingoAuditAction_RerollSquare: return "k_eBingoAuditAction_RerollSquare";
    case EBingoAuditAction::k_eBingoAuditAction_UpgradeSquare: return "k_eBingoAuditAction_UpgradeSquare";
    case EBingoAuditAction::k_eBingoAuditAction_ClaimRow: return "k_eBingoAuditAction_ClaimRow";
    case EBingoAuditAction::k_eBingoAuditAction_EventActionTokenGrant: return "k_eBingoAuditAction_EventActionTokenGrant";
    case EBingoAuditAction::k_eBingoAuditAction_SupportGrantTokens: return "k_eBingoAuditAction_SupportGrantTokens";
    case EBingoAuditAction::k_eBingoAuditAction_SupportStatThresholdFixup: return "k_eBingoAuditAction_SupportStatThresholdFixup";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ECandyShopAuditAction v) noexcept {
    switch (v) {
    case ECandyShopAuditAction::k_ECandyShopAuditAction_Invalid: return "k_ECandyShopAuditAction_Invalid";
    case ECandyShopAuditAction::k_ECandyShopAuditAction_SupportModify: return "k_ECandyShopAuditAction_SupportModify";
    case ECandyShopAuditAction::k_ECandyShopAuditAction_PurchaseReward: return "k_ECandyShopAuditAction_PurchaseReward";
    case ECandyShopAuditAction::k_ECandyShopAuditAction_OpenBags: return "k_ECandyShopAuditAction_OpenBags";
    case ECandyShopAuditAction::k_ECandyShopAuditAction_RerollRewards: return "k_ECandyShopAuditAction_RerollRewards";
    case ECandyShopAuditAction::k_ECandyShopAuditAction_DoVariableExchange: return "k_ECandyShopAuditAction_DoVariableExchange";
    case ECandyShopAuditAction::k_ECandyShopAuditAction_DoExchange: return "k_ECandyShopAuditAction_DoExchange";
    case ECandyShopAuditAction::k_ECandyShopAuditAction_DEPRECATED_EventActionGrantInventorySizeIncrease: return "k_ECandyShopAuditAction_DEPRECATED_EventActionGrantInventorySizeIncrease";
    case ECandyShopAuditAction::k_ECandyShopAuditAction_EventActionGrantRerollChargesIncrease: return "k_ECandyShopAuditAction_EventActionGrantRerollChargesIncrease";
    case ECandyShopAuditAction::k_ECandyShopAuditAction_EventActionGrantUpgrade_InventorySize: return "k_ECandyShopAuditAction_EventActionGrantUpgrade_InventorySize";
    case ECandyShopAuditAction::k_ECandyShopAuditAction_EventActionGrantUpgrade_RewardShelf: return "k_ECandyShopAuditAction_EventActionGrantUpgrade_RewardShelf";
    case ECandyShopAuditAction::k_ECandyShopAuditAction_EventActionGrantUpgrade_ExtraExchangeRecipe: return "k_ECandyShopAuditAction_EventActionGrantUpgrade_ExtraExchangeRecipe";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ECandyShopRewardOptionType v) noexcept {
    switch (v) {
    case ECandyShopRewardOptionType::k_eCandyShopRewardOptionType_Invalid: return "k_eCandyShopRewardOptionType_Invalid";
    case ECandyShopRewardOptionType::k_eCandyShopRewardOptionType_SingleItem: return "k_eCandyShopRewardOptionType_SingleItem";
    case ECandyShopRewardOptionType::k_eCandyShopRewardOptionType_LootList: return "k_eCandyShopRewardOptionType_LootList";
    case ECandyShopRewardOptionType::k_eCandyShopRewardOptionType_SingleEventAction: return "k_eCandyShopRewardOptionType_SingleEventAction";
    case ECandyShopRewardOptionType::k_eCandyShopRewardOptionType_EventPoints: return "k_eCandyShopRewardOptionType_EventPoints";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ECandyShopRewardType v) noexcept {
    switch (v) {
    case ECandyShopRewardType::k_eCandyShopRewardType_None: return "k_eCandyShopRewardType_None";
    case ECandyShopRewardType::k_eCandyShopRewardType_Item: return "k_eCandyShopRewardType_Item";
    case ECandyShopRewardType::k_eCandyShopRewardType_EventAction: return "k_eCandyShopRewardType_EventAction";
    case ECandyShopRewardType::k_eCandyShopRewardType_EventPoints: return "k_eCandyShopRewardType_EventPoints";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ECoachTeammateRating v) noexcept {
    switch (v) {
    case ECoachTeammateRating::k_ECoachTeammateRating_None: return "k_ECoachTeammateRating_None";
    case ECoachTeammateRating::k_ECoachTeammateRating_Positive: return "k_ECoachTeammateRating_Positive";
    case ECoachTeammateRating::k_ECoachTeammateRating_Negative: return "k_ECoachTeammateRating_Negative";
    case ECoachTeammateRating::k_ECoachTeammateRating_Abusive: return "k_ECoachTeammateRating_Abusive";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTACrateDropHazardType v) noexcept {
    switch (v) {
    case EDOTACrateDropHazardType::k_eCrateDropHazardType_Invalid: return "k_eCrateDropHazardType_Invalid";
    case EDOTACrateDropHazardType::k_eCrateDropHazardType_Bomb: return "k_eCrateDropHazardType_Bomb";
    case EDOTACrateDropHazardType::k_eCrateDropHazardType_Nuke: return "k_eCrateDropHazardType_Nuke";
    case EDOTACrateDropHazardType::k_eCrateDropHazardType_Goop: return "k_eCrateDropHazardType_Goop";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTACrateDropObjectType v) noexcept {
    switch (v) {
    case EDOTACrateDropObjectType::k_eCrateDropType_Invalid: return "k_eCrateDropType_Invalid";
    case EDOTACrateDropObjectType::k_eCrateDropType_Object: return "k_eCrateDropType_Object";
    case EDOTACrateDropObjectType::k_eCrateDropType_Droppable: return "k_eCrateDropType_Droppable";
    case EDOTACrateDropObjectType::k_eCrateDropType_Trigger: return "k_eCrateDropType_Trigger";
    case EDOTACrateDropObjectType::k_eCrateDropType_Hazard: return "k_eCrateDropType_Hazard";
    case EDOTACrateDropObjectType::k_eCrateDropType_Platform: return "k_eCrateDropType_Platform";
    case EDOTACrateDropObjectType::k_eCrateDropType_TrackLight: return "k_eCrateDropType_TrackLight";
    case EDOTACrateDropObjectType::k_eCrateDropType_Powerup: return "k_eCrateDropType_Powerup";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTACrateDropPowerupType v) noexcept {
    switch (v) {
    case EDOTACrateDropPowerupType::k_eCrateDropPowerupType_Invalid: return "k_eCrateDropPowerupType_Invalid";
    case EDOTACrateDropPowerupType::k_eCrateDropPowerupType_Shield: return "k_eCrateDropPowerupType_Shield";
    case EDOTACrateDropPowerupType::k_eCrateDropPowerupType_Regen: return "k_eCrateDropPowerupType_Regen";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTADraftTriviaAnswerResult v) noexcept {
    switch (v) {
    case EDOTADraftTriviaAnswerResult::k_EDOTADraftTriviaAnswerResult_Success: return "k_EDOTADraftTriviaAnswerResult_Success";
    case EDOTADraftTriviaAnswerResult::k_EDOTADraftTriviaAnswerResult_InvalidMatchID: return "k_EDOTADraftTriviaAnswerResult_InvalidMatchID";
    case EDOTADraftTriviaAnswerResult::k_EDOTADraftTriviaAnswerResult_AlreadyAnswered: return "k_EDOTADraftTriviaAnswerResult_AlreadyAnswered";
    case EDOTADraftTriviaAnswerResult::k_EDOTADraftTriviaAnswerResult_InternalError: return "k_EDOTADraftTriviaAnswerResult_InternalError";
    case EDOTADraftTriviaAnswerResult::k_EDOTADraftTriviaAnswerResult_TriviaDisabled: return "k_EDOTADraftTriviaAnswerResult_TriviaDisabled";
    case EDOTADraftTriviaAnswerResult::k_EDOTADraftTriviaAnswerResult_GCDown: return "k_EDOTADraftTriviaAnswerResult_GCDown";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTAFightingGameAILevel v) noexcept {
    switch (v) {
    case EDOTAFightingGameAILevel::FG_AI_LEVEL_NONE: return "FG_AI_LEVEL_NONE";
    case EDOTAFightingGameAILevel::FG_AI_LEVEL_EASY: return "FG_AI_LEVEL_EASY";
    case EDOTAFightingGameAILevel::FG_AI_LEVEL_MEDIUM: return "FG_AI_LEVEL_MEDIUM";
    case EDOTAFightingGameAILevel::FG_AI_LEVEL_HARD: return "FG_AI_LEVEL_HARD";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTAGroupMergeResult v) noexcept {
    switch (v) {
    case EDOTAGroupMergeResult::k_EDOTAGroupMergeResult_OK: return "k_EDOTAGroupMergeResult_OK";
    case EDOTAGroupMergeResult::k_EDOTAGroupMergeResult_FAILED_GENERIC: return "k_EDOTAGroupMergeResult_FAILED_GENERIC";
    case EDOTAGroupMergeResult::k_EDOTAGroupMergeResult_NOT_LEADER: return "k_EDOTAGroupMergeResult_NOT_LEADER";
    case EDOTAGroupMergeResult::k_EDOTAGroupMergeResult_TOO_MANY_PLAYERS: return "k_EDOTAGroupMergeResult_TOO_MANY_PLAYERS";
    case EDOTAGroupMergeResult::k_EDOTAGroupMergeResult_TOO_MANY_COACHES: return "k_EDOTAGroupMergeResult_TOO_MANY_COACHES";
    case EDOTAGroupMergeResult::k_EDOTAGroupMergeResult_ENGINE_MISMATCH: return "k_EDOTAGroupMergeResult_ENGINE_MISMATCH";
    case EDOTAGroupMergeResult::k_EDOTAGroupMergeResult_NO_SUCH_GROUP: return "k_EDOTAGroupMergeResult_NO_SUCH_GROUP";
    case EDOTAGroupMergeResult::k_EDOTAGroupMergeResult_OTHER_GROUP_NOT_OPEN: return "k_EDOTAGroupMergeResult_OTHER_GROUP_NOT_OPEN";
    case EDOTAGroupMergeResult::k_EDOTAGroupMergeResult_ALREADY_INVITED: return "k_EDOTAGroupMergeResult_ALREADY_INVITED";
    case EDOTAGroupMergeResult::k_EDOTAGroupMergeResult_NOT_INVITED: return "k_EDOTAGroupMergeResult_NOT_INVITED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EDOTATriviaAnswerResult v) noexcept {
    switch (v) {
    case EDOTATriviaAnswerResult::k_EDOTATriviaAnswerResult_Success: return "k_EDOTATriviaAnswerResult_Success";
    case EDOTATriviaAnswerResult::k_EDOTATriviaAnswerResult_InvalidQuestion: return "k_EDOTATriviaAnswerResult_InvalidQuestion";
    case EDOTATriviaAnswerResult::k_EDOTATriviaAnswerResult_InvalidAnswer: return "k_EDOTATriviaAnswerResult_InvalidAnswer";
    case EDOTATriviaAnswerResult::k_EDOTATriviaAnswerResult_QuestionLocked: return "k_EDOTATriviaAnswerResult_QuestionLocked";
    case EDOTATriviaAnswerResult::k_EDOTATriviaAnswerResult_AlreadyAnswered: return "k_EDOTATriviaAnswerResult_AlreadyAnswered";
    case EDOTATriviaAnswerResult::k_EDOTATriviaAnswerResult_TriviaDisabled: return "k_EDOTATriviaAnswerResult_TriviaDisabled";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EFightingGameActionID v) noexcept {
    switch (v) {
    case EFightingGameActionID::INVALID_ACTION_DEFINITION: return "INVALID_ACTION_DEFINITION";
    case EFightingGameActionID::IDLE_ACTION_DEFINITION: return "IDLE_ACTION_DEFINITION";
    case EFightingGameActionID::BLOCKSTUN_ACTION_DEFINITION: return "BLOCKSTUN_ACTION_DEFINITION";
    case EFightingGameActionID::HITSTUN_ACTION_DEFINITION: return "HITSTUN_ACTION_DEFINITION";
    case EFightingGameActionID::KNOCKED_DOWN_ACTION_DEFINITION: return "KNOCKED_DOWN_ACTION_DEFINITION";
    case EFightingGameActionID::DASH_ACTION_DEFINITION: return "DASH_ACTION_DEFINITION";
    case EFightingGameActionID::BACKDASH_ACTION_DEFINITION: return "BACKDASH_ACTION_DEFINITION";
    case EFightingGameActionID::GUARDBREAK_ACTION_DEFINITION: return "GUARDBREAK_ACTION_DEFINITION";
    case EFightingGameActionID::VICTORY_ACTION_DEFINITION: return "VICTORY_ACTION_DEFINITION";
    case EFightingGameActionID::DEFEAT_ACTION_DEFINITION: return "DEFEAT_ACTION_DEFINITION";
    case EFightingGameActionID::JAB_ACTION_DEFINITION: return "JAB_ACTION_DEFINITION";
    case EFightingGameActionID::JAB_2_ACTION_DEFINITION: return "JAB_2_ACTION_DEFINITION";
    case EFightingGameActionID::JAB_3_ACTION_DEFINITION: return "JAB_3_ACTION_DEFINITION";
    case EFightingGameActionID::JAB_4_ACTION_DEFINITION: return "JAB_4_ACTION_DEFINITION";
    case EFightingGameActionID::CROSS_ACTION_DEFINITION: return "CROSS_ACTION_DEFINITION";
    case EFightingGameActionID::CROSS_2_ACTION_DEFINITION: return "CROSS_2_ACTION_DEFINITION";
    case EFightingGameActionID::CROSS_3_ACTION_DEFINITION: return "CROSS_3_ACTION_DEFINITION";
    case EFightingGameActionID::HEAVY_ACTION_DEFINITION: return "HEAVY_ACTION_DEFINITION";
    case EFightingGameActionID::SWEEP_ACTION_DEFINITION: return "SWEEP_ACTION_DEFINITION";
    case EFightingGameActionID::SWEEP_2_ACTION_DEFINITION: return "SWEEP_2_ACTION_DEFINITION";
    case EFightingGameActionID::KICK_1_ACTION_DEFINITION: return "KICK_1_ACTION_DEFINITION";
    case EFightingGameActionID::KICK_2_ACTION_DEFINITION: return "KICK_2_ACTION_DEFINITION";
    case EFightingGameActionID::KICK_3_ACTION_DEFINITION: return "KICK_3_ACTION_DEFINITION";
    case EFightingGameActionID::FINISHER_ACTION_DEFINITION: return "FINISHER_ACTION_DEFINITION";
    case EFightingGameActionID::FINISHER_2_ACTION_DEFINITION: return "FINISHER_2_ACTION_DEFINITION";
    case EFightingGameActionID::PROJECTILE_ACTION_DEFINITION: return "PROJECTILE_ACTION_DEFINITION";
    case EFightingGameActionID::WALRUS_PUNCH_ACTION_DEFINITION: return "WALRUS_PUNCH_ACTION_DEFINITION";
    case EFightingGameActionID::SWAP_ACTION_DEFINITION: return "SWAP_ACTION_DEFINITION";
    case EFightingGameActionID::SWAP_RECOVERY_ACTION_DEFINITION: return "SWAP_RECOVERY_ACTION_DEFINITION";
    case EFightingGameActionID::QUILLSPRAY_START_ACTION_DEFINITION: return "QUILLSPRAY_START_ACTION_DEFINITION";
    case EFightingGameActionID::QUILLSPRAY_2_ACTION_DEFINITION: return "QUILLSPRAY_2_ACTION_DEFINITION";
    case EFightingGameActionID::QUILLSPRAY_3_ACTION_DEFINITION: return "QUILLSPRAY_3_ACTION_DEFINITION";
    case EFightingGameActionID::QUILLSPRAY_4_ACTION_DEFINITION: return "QUILLSPRAY_4_ACTION_DEFINITION";
    case EFightingGameActionID::QUILLSPRAY_FINISH_ACTION_DEFINITION: return "QUILLSPRAY_FINISH_ACTION_DEFINITION";
    case EFightingGameActionID::UNLEASH_ACTION_DEFINITION: return "UNLEASH_ACTION_DEFINITION";
    case EFightingGameActionID::DASH_STRIKE_ACTION_DEFINITION: return "DASH_STRIKE_ACTION_DEFINITION";
    case EFightingGameActionID::DASH_STRIKE_2_ACTION_DEFINITION: return "DASH_STRIKE_2_ACTION_DEFINITION";
    case EFightingGameActionID::STARBREAKER_1_ACTION_DEFINITION: return "STARBREAKER_1_ACTION_DEFINITION";
    case EFightingGameActionID::STARBREAKER_2_ACTION_DEFINITION: return "STARBREAKER_2_ACTION_DEFINITION";
    case EFightingGameActionID::STARBREAKER_3_ACTION_DEFINITION: return "STARBREAKER_3_ACTION_DEFINITION";
    case EFightingGameActionID::LUMINOSITY_ACTION_DEFINITION: return "LUMINOSITY_ACTION_DEFINITION";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EFightingGameButtonBit v) noexcept {
    switch (v) {
    case EFightingGameButtonBit::kNONE_BIT: return "kNONE_BIT";
    case EFightingGameButtonBit::kBUTTON_FORWARD_BIT: return "kBUTTON_FORWARD_BIT";
    case EFightingGameButtonBit::kBUTTON_BACK_BIT: return "kBUTTON_BACK_BIT";
    case EFightingGameButtonBit::kBUTTON_DOWN_BIT: return "kBUTTON_DOWN_BIT";
    case EFightingGameButtonBit::kBUTTON_UP_BIT: return "kBUTTON_UP_BIT";
    case EFightingGameButtonBit::kBUTTON_ATTACK_BIT: return "kBUTTON_ATTACK_BIT";
    case EFightingGameButtonBit::kBUTTON_SPECIAL_BIT: return "kBUTTON_SPECIAL_BIT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EFightingGameInvulnerabilityFlags v) noexcept {
    switch (v) {
    case EFightingGameInvulnerabilityFlags::FG_INVULNERABILITY_NONE: return "FG_INVULNERABILITY_NONE";
    case EFightingGameInvulnerabilityFlags::FG_INVULNERABILITY_STRIKE: return "FG_INVULNERABILITY_STRIKE";
    case EFightingGameInvulnerabilityFlags::FG_INVULNERABILITY_PROJECTILE: return "FG_INVULNERABILITY_PROJECTILE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EFishingGameFishCategory v) noexcept {
    switch (v) {
    case EFishingGameFishCategory::k_eFishingGameFishCategory_Invalid: return "k_eFishingGameFishCategory_Invalid";
    case EFishingGameFishCategory::k_eFishingGameFishCategory_Trash: return "k_eFishingGameFishCategory_Trash";
    case EFishingGameFishCategory::k_eFishingGameFishCategory_Common: return "k_eFishingGameFishCategory_Common";
    case EFishingGameFishCategory::k_eFishingGameFishCategory_Uncommon: return "k_eFishingGameFishCategory_Uncommon";
    case EFishingGameFishCategory::k_eFishingGameFishCategory_Rare: return "k_eFishingGameFishCategory_Rare";
    case EFishingGameFishCategory::k_eFishingGameFishCategory_UltraRare: return "k_eFishingGameFishCategory_UltraRare";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EFlappySkywrathInputAction v) noexcept {
    switch (v) {
    case EFlappySkywrathInputAction::Jump: return "Jump";
    case EFlappySkywrathInputAction::Dash: return "Dash";
    case EFlappySkywrathInputAction::Dive: return "Dive";
    case EFlappySkywrathInputAction::Glide: return "Glide";
    case EFlappySkywrathInputAction::COUNT: return "COUNT";
    case EFlappySkywrathInputAction::None: return "None";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EGCEventClientMessages v) noexcept {
    switch (v) {
    case EGCEventClientMessages::k_EMsgClientToGCGetEventPoints: return "k_EMsgClientToGCGetEventPoints";
    case EGCEventClientMessages::k_EMsgClientToGCGetEventPointsResponse: return "k_EMsgClientToGCGetEventPointsResponse";
    case EGCEventClientMessages::k_EMsgGCToClientEventPointsUpdated: return "k_EMsgGCToClientEventPointsUpdated";
    case EGCEventClientMessages::k_EMsgClientToGCDevGrantEventPoints: return "k_EMsgClientToGCDevGrantEventPoints";
    case EGCEventClientMessages::k_EMsgClientToGCDevGrantEventPointsResponse: return "k_EMsgClientToGCDevGrantEventPointsResponse";
    case EGCEventClientMessages::k_EMsgClientToGCDevReloadEventSchema: return "k_EMsgClientToGCDevReloadEventSchema";
    case EGCEventClientMessages::k_EMsgClientToGCDevReloadEventSchemaResponse: return "k_EMsgClientToGCDevReloadEventSchemaResponse";
    case EGCEventClientMessages::k_EMsgClientToGCDevResetEventState: return "k_EMsgClientToGCDevResetEventState";
    case EGCEventClientMessages::k_EMsgClientToGCDevResetEventStateResponse: return "k_EMsgClientToGCDevResetEventStateResponse";
    case EGCEventClientMessages::k_EMsgClientToGCDevGrantEventAction: return "k_EMsgClientToGCDevGrantEventAction";
    case EGCEventClientMessages::k_EMsgClientToGCDevGrantEventActionResponse: return "k_EMsgClientToGCDevGrantEventActionResponse";
    case EGCEventClientMessages::k_EMsgClientToGCDevResetEventActions: return "k_EMsgClientToGCDevResetEventActions";
    case EGCEventClientMessages::k_EMsgClientToGCDevResetEventActionsResponse: return "k_EMsgClientToGCDevResetEventActionsResponse";
    case EGCEventClientMessages::k_EMsgClientToGCClaimEventAction: return "k_EMsgClientToGCClaimEventAction";
    case EGCEventClientMessages::k_EMsgClientToGCClaimEventActionResponse: return "k_EMsgClientToGCClaimEventActionResponse";
    case EGCEventClientMessages::k_EMsgClientToGCGetPeriodicResource: return "k_EMsgClientToGCGetPeriodicResource";
    case EGCEventClientMessages::k_EMsgClientToGCGetPeriodicResourceResponse: return "k_EMsgClientToGCGetPeriodicResourceResponse";
    case EGCEventClientMessages::k_EMsgGCToClientPeriodicResourceUpdated: return "k_EMsgGCToClientPeriodicResourceUpdated";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EGuildAuditAction v) noexcept {
    switch (v) {
    case EGuildAuditAction::k_EGuildAuditAction_Invalid: return "k_EGuildAuditAction_Invalid";
    case EGuildAuditAction::k_EGuildAuditAction_GuildCreated: return "k_EGuildAuditAction_GuildCreated";
    case EGuildAuditAction::k_EGuildAuditAction_GuildLanguageChanged: return "k_EGuildAuditAction_GuildLanguageChanged";
    case EGuildAuditAction::k_EGuildAuditAction_GuildFlagsChanged: return "k_EGuildAuditAction_GuildFlagsChanged";
    case EGuildAuditAction::k_EGuildAuditAction_GuildMemberJoined: return "k_EGuildAuditAction_GuildMemberJoined";
    case EGuildAuditAction::k_EGuildAuditAction_GuildMemberLeft: return "k_EGuildAuditAction_GuildMemberLeft";
    case EGuildAuditAction::k_EGuildAuditAction_GuildMemberKicked: return "k_EGuildAuditAction_GuildMemberKicked";
    case EGuildAuditAction::k_EGuildAuditAction_GuildMemberRoleChanged: return "k_EGuildAuditAction_GuildMemberRoleChanged";
    case EGuildAuditAction::k_EGuildAuditAction_GuildLogoChanged: return "k_EGuildAuditAction_GuildLogoChanged";
    case EGuildAuditAction::k_EGuildAuditAction_GuildRegionChanged: return "k_EGuildAuditAction_GuildRegionChanged";
    case EGuildAuditAction::k_EGuildAuditAction_GuildDescriptionChanged: return "k_EGuildAuditAction_GuildDescriptionChanged";
    case EGuildAuditAction::k_EGuildAuditAction_GuildPrimaryColorChanged: return "k_EGuildAuditAction_GuildPrimaryColorChanged";
    case EGuildAuditAction::k_EGuildAuditAction_GuildSecondaryColorChanged: return "k_EGuildAuditAction_GuildSecondaryColorChanged";
    case EGuildAuditAction::k_EGuildAuditAction_GuildPatternChanged: return "k_EGuildAuditAction_GuildPatternChanged";
    case EGuildAuditAction::k_EGuildAuditAction_AdminClearedLogo: return "k_EGuildAuditAction_AdminClearedLogo";
    case EGuildAuditAction::k_EGuildAuditAction_GuildRequiredRankChanged: return "k_EGuildAuditAction_GuildRequiredRankChanged";
    case EGuildAuditAction::k_EGuildAuditAction_GuildMotDChanged: return "k_EGuildAuditAction_GuildMotDChanged";
    case EGuildAuditAction::k_EGuildAuditAction_AdminResetName: return "k_EGuildAuditAction_AdminResetName";
    case EGuildAuditAction::k_EGuildAuditAction_AdminResetTag: return "k_EGuildAuditAction_AdminResetTag";
    case EGuildAuditAction::k_EGuildAuditAction_AdminLock: return "k_EGuildAuditAction_AdminLock";
    case EGuildAuditAction::k_EGuildAuditAction_GuildNameChanged: return "k_EGuildAuditAction_GuildNameChanged";
    case EGuildAuditAction::k_EGuildAuditAction_GuildTagChanged: return "k_EGuildAuditAction_GuildTagChanged";
    case EGuildAuditAction::k_EGuildAuditAction_AdminPermitted: return "k_EGuildAuditAction_AdminPermitted";
    case EGuildAuditAction::k_EGuildAuditAction_AdminBlocked: return "k_EGuildAuditAction_AdminBlocked";
    case EGuildAuditAction::k_EGuildAuditAction_AdminBannedUser: return "k_EGuildAuditAction_AdminBannedUser";
    case EGuildAuditAction::k_EGuildAuditAction_AdminExonerated: return "k_EGuildAuditAction_AdminExonerated";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EGuildChatType v) noexcept {
    switch (v) {
    case EGuildChatType::k_EGuildChatType_Unspecified: return "k_EGuildChatType_Unspecified";
    case EGuildChatType::k_EGuildChatType_SteamChatGroup: return "k_EGuildChatType_SteamChatGroup";
    case EGuildChatType::k_EGuildChatType_GC: return "k_EGuildChatType_GC";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EGuildEventAuditAction v) noexcept {
    switch (v) {
    case EGuildEventAuditAction::k_EGuildEventAuditAction_Invalid: return "k_EGuildEventAuditAction_Invalid";
    case EGuildEventAuditAction::k_EGuildEventAuditAction_DevGrant: return "k_EGuildEventAuditAction_DevGrant";
    case EGuildEventAuditAction::k_EGuildEventAuditAction_CompleteContract: return "k_EGuildEventAuditAction_CompleteContract";
    case EGuildEventAuditAction::k_EGuildEventAuditAction_CompleteChallenge: return "k_EGuildEventAuditAction_CompleteChallenge";
    case EGuildEventAuditAction::k_EGuildEventAuditAction_CompleteMatch_Winner: return "k_EGuildEventAuditAction_CompleteMatch_Winner";
    case EGuildEventAuditAction::k_EGuildEventAuditAction_ChallengeProgress: return "k_EGuildEventAuditAction_ChallengeProgress";
    case EGuildEventAuditAction::k_EGuildEventAuditAction_CompleteMatch_Loser: return "k_EGuildEventAuditAction_CompleteMatch_Loser";
    case EGuildEventAuditAction::k_EGuildEventAuditAction_WeeklyLeaderboard: return "k_EGuildEventAuditAction_WeeklyLeaderboard";
    case EGuildEventAuditAction::k_EGuildEventAuditAction_ManualGrant: return "k_EGuildEventAuditAction_ManualGrant";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EHeroSelectionText v) noexcept {
    switch (v) {
    case EHeroSelectionText::k_EHeroSelectionText_Invalid: return "k_EHeroSelectionText_Invalid";
    case EHeroSelectionText::k_EHeroSelectionText_None: return "k_EHeroSelectionText_None";
    case EHeroSelectionText::k_EHeroSelectionText_ChooseHero: return "k_EHeroSelectionText_ChooseHero";
    case EHeroSelectionText::k_EHeroSelectionText_AllDraft_Planning_YouFirst: return "k_EHeroSelectionText_AllDraft_Planning_YouFirst";
    case EHeroSelectionText::k_EHeroSelectionText_AllDraft_Planning_TheyFirst: return "k_EHeroSelectionText_AllDraft_Planning_TheyFirst";
    case EHeroSelectionText::k_EHeroSelectionText_AllDraft_Banning: return "k_EHeroSelectionText_AllDraft_Banning";
    case EHeroSelectionText::k_EHeroSelectionText_AllDraft_Ban_Waiting: return "k_EHeroSelectionText_AllDraft_Ban_Waiting";
    case EHeroSelectionText::k_EHeroSelectionText_AllDraft_PickTwo: return "k_EHeroSelectionText_AllDraft_PickTwo";
    case EHeroSelectionText::k_EHeroSelectionText_AllDraft_PickOneMore: return "k_EHeroSelectionText_AllDraft_PickOneMore";
    case EHeroSelectionText::k_EHeroSelectionText_AllDraft_PickOne: return "k_EHeroSelectionText_AllDraft_PickOne";
    case EHeroSelectionText::k_EHeroSelectionText_AllDraft_WaitingRadiant: return "k_EHeroSelectionText_AllDraft_WaitingRadiant";
    case EHeroSelectionText::k_EHeroSelectionText_AllDraft_WaitingDire: return "k_EHeroSelectionText_AllDraft_WaitingDire";
    case EHeroSelectionText::k_EHeroSelectionText_AllDraft_TeammateRandomed: return "k_EHeroSelectionText_AllDraft_TeammateRandomed";
    case EHeroSelectionText::k_EHeroSelectionText_AllDraft_YouPicking_LosingGold: return "k_EHeroSelectionText_AllDraft_YouPicking_LosingGold";
    case EHeroSelectionText::k_EHeroSelectionText_AllDraft_TheyPicking_LosingGold: return "k_EHeroSelectionText_AllDraft_TheyPicking_LosingGold";
    case EHeroSelectionText::k_EHeroSelectionText_CaptainsMode_ChooseCaptain: return "k_EHeroSelectionText_CaptainsMode_ChooseCaptain";
    case EHeroSelectionText::k_EHeroSelectionText_CaptainsMode_WaitingForChooseCaptain: return "k_EHeroSelectionText_CaptainsMode_WaitingForChooseCaptain";
    case EHeroSelectionText::k_EHeroSelectionText_CaptainsMode_YouSelect: return "k_EHeroSelectionText_CaptainsMode_YouSelect";
    case EHeroSelectionText::k_EHeroSelectionText_CaptainsMode_TheySelect: return "k_EHeroSelectionText_CaptainsMode_TheySelect";
    case EHeroSelectionText::k_EHeroSelectionText_CaptainsMode_YouBan: return "k_EHeroSelectionText_CaptainsMode_YouBan";
    case EHeroSelectionText::k_EHeroSelectionText_CaptainsMode_TheyBan: return "k_EHeroSelectionText_CaptainsMode_TheyBan";
    case EHeroSelectionText::k_EHeroSelectionText_RandomDraft_HeroReview: return "k_EHeroSelectionText_RandomDraft_HeroReview";
    case EHeroSelectionText::k_EHeroSelectionText_RandomDraft_RoundDisplay: return "k_EHeroSelectionText_RandomDraft_RoundDisplay";
    case EHeroSelectionText::k_EHeroSelectionText_RandomDraft_Waiting: return "k_EHeroSelectionText_RandomDraft_Waiting";
    case EHeroSelectionText::k_EHeroSelectionText_EventGame_BanPhase: return "k_EHeroSelectionText_EventGame_BanPhase";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EItemEditorReservationResult v) noexcept {
    switch (v) {
    case EItemEditorReservationResult::k_EItemEditorReservationResult_OK: return "k_EItemEditorReservationResult_OK";
    case EItemEditorReservationResult::k_EItemEditorReservationResult_AlreadyExists: return "k_EItemEditorReservationResult_AlreadyExists";
    case EItemEditorReservationResult::k_EItemEditorReservationResult_Reserved: return "k_EItemEditorReservationResult_Reserved";
    case EItemEditorReservationResult::k_EItemEditorReservationResult_TimedOut: return "k_EItemEditorReservationResult_TimedOut";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ELockpickingStageMode v) noexcept {
    switch (v) {
    case ELockpickingStageMode::INVALID: return "INVALID";
    case ELockpickingStageMode::TIME_ATTACK: return "TIME_ATTACK";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EMatch3LevelFlags v) noexcept {
    switch (v) {
    case EMatch3LevelFlags::k_eMatch3LevelFlag_None: return "k_eMatch3LevelFlag_None";
    case EMatch3LevelFlags::k_eMatch3LevelFlag_Boss: return "k_eMatch3LevelFlag_Boss";
    case EMatch3LevelFlags::k_eMatch3LevelFlag_Friendly: return "k_eMatch3LevelFlag_Friendly";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ENewSettingsBadge v) noexcept {
    switch (v) {
    case ENewSettingsBadge::eNewSettingsBadge_New: return "eNewSettingsBadge_New";
    case ENewSettingsBadge::eNewSettingsBadge_Updated: return "eNewSettingsBadge_Updated";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EOverworldCharacterVisibility v) noexcept {
    switch (v) {
    case EOverworldCharacterVisibility::CompleteNode: return "CompleteNode";
    case EOverworldCharacterVisibility::ActiveNode: return "ActiveNode";
    case EOverworldCharacterVisibility::LockedNode: return "LockedNode";
    case EOverworldCharacterVisibility::AlwaysVisible: return "AlwaysVisible";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EOverworldEncounterRewardStyle v) noexcept {
    switch (v) {
    case EOverworldEncounterRewardStyle::k_eOverworldEncounterRewardStyle_Invalid: return "k_eOverworldEncounterRewardStyle_Invalid";
    case EOverworldEncounterRewardStyle::k_eOverworldEncounterRewardStyle_Choice: return "k_eOverworldEncounterRewardStyle_Choice";
    case EOverworldEncounterRewardStyle::k_eOverworldEncounterRewardStyle_Random: return "k_eOverworldEncounterRewardStyle_Random";
    case EOverworldEncounterRewardStyle::k_eOverworldEncounterRewardStyle_HighScore: return "k_eOverworldEncounterRewardStyle_HighScore";
    case EOverworldEncounterRewardStyle::k_eOverworldEncounterRewardStyle_ClaimCredits: return "k_eOverworldEncounterRewardStyle_ClaimCredits";
    case EOverworldEncounterRewardStyle::k_eOverworldEncounterRewardStyle_Quest: return "k_eOverworldEncounterRewardStyle_Quest";
    case EOverworldEncounterRewardStyle::k_eOverworldEncounterRewardStyle_ClaimCreditsRange: return "k_eOverworldEncounterRewardStyle_ClaimCreditsRange";
    case EOverworldEncounterRewardStyle::k_eOverworldEncounterRewardStyle_Custom: return "k_eOverworldEncounterRewardStyle_Custom";
    case EOverworldEncounterRewardStyle::k_eOverworldEncounterRewardStyle_RepeatableChoice: return "k_eOverworldEncounterRewardStyle_RepeatableChoice";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EOverworldFortuneModifier v) noexcept {
    switch (v) {
    case EOverworldFortuneModifier::k_eOverworldFortuneModifier_Invalid: return "k_eOverworldFortuneModifier_Invalid";
    case EOverworldFortuneModifier::k_eOverworldFortuneModifier_NoModifier: return "k_eOverworldFortuneModifier_NoModifier";
    case EOverworldFortuneModifier::k_eOverworldFortuneModifier_DoubleReward: return "k_eOverworldFortuneModifier_DoubleReward";
    case EOverworldFortuneModifier::k_eOverworldFortuneModifier_OneAttempt: return "k_eOverworldFortuneModifier_OneAttempt";
    case EOverworldFortuneModifier::k_eOverworldFortuneModifier_ReceiveAdditionalRandomToken: return "k_eOverworldFortuneModifier_ReceiveAdditionalRandomToken";
    case EOverworldFortuneModifier::k_eOverworldFortuneModifier_RerollFortune: return "k_eOverworldFortuneModifier_RerollFortune";
    case EOverworldFortuneModifier::k_eOverworldFortuneModifier_ImmediatelyReceiveReward: return "k_eOverworldFortuneModifier_ImmediatelyReceiveReward";
    case EOverworldFortuneModifier::k_eOverworldFortuneModifier_EarnRewardTwice: return "k_eOverworldFortuneModifier_EarnRewardTwice";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EOverworldFortuneRequirement v) noexcept {
    switch (v) {
    case EOverworldFortuneRequirement::k_eOverworldFortuneRequirement_Invalid: return "k_eOverworldFortuneRequirement_Invalid";
    case EOverworldFortuneRequirement::k_eOverworldFortuneRequirement_WinGame: return "k_eOverworldFortuneRequirement_WinGame";
    case EOverworldFortuneRequirement::k_eOverworldFortuneRequirement_WinGameStrengthHero: return "k_eOverworldFortuneRequirement_WinGameStrengthHero";
    case EOverworldFortuneRequirement::k_eOverworldFortuneRequirement_WinGameIntelligenceHero: return "k_eOverworldFortuneRequirement_WinGameIntelligenceHero";
    case EOverworldFortuneRequirement::k_eOverworldFortuneRequirement_WinGameAgilityHero: return "k_eOverworldFortuneRequirement_WinGameAgilityHero";
    case EOverworldFortuneRequirement::k_eOverworldFortuneRequirement_WinGameUniversalHero: return "k_eOverworldFortuneRequirement_WinGameUniversalHero";
    case EOverworldFortuneRequirement::k_eOverworldFortuneRequirement_KillRoshan: return "k_eOverworldFortuneRequirement_KillRoshan";
    case EOverworldFortuneRequirement::k_eOverworldFortuneRequirement_KillTormentor: return "k_eOverworldFortuneRequirement_KillTormentor";
    case EOverworldFortuneRequirement::k_eOverworldFortuneRequirement_WinGameWithScepterShard: return "k_eOverworldFortuneRequirement_WinGameWithScepterShard";
    case EOverworldFortuneRequirement::k_eOverworldFortuneRequirement_GetMultipleKills: return "k_eOverworldFortuneRequirement_GetMultipleKills";
    case EOverworldFortuneRequirement::k_eOverworldFortuneRequirement_Top3Networth: return "k_eOverworldFortuneRequirement_Top3Networth";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EOverworldFortuneReward v) noexcept {
    switch (v) {
    case EOverworldFortuneReward::k_eOverworldFortuneReward_Invalid: return "k_eOverworldFortuneReward_Invalid";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_RandomToken: return "k_eOverworldFortuneReward_RandomToken";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_ExtraToken: return "k_eOverworldFortuneReward_ExtraToken";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_CandyBag: return "k_eOverworldFortuneReward_CandyBag";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_DiscountCoin: return "k_eOverworldFortuneReward_DiscountCoin";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_Treasure: return "k_eOverworldFortuneReward_Treasure";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_SmallEconItem: return "k_eOverworldFortuneReward_SmallEconItem";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_Rerolls: return "k_eOverworldFortuneReward_Rerolls";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_OneRandomToken: return "k_eOverworldFortuneReward_OneRandomToken";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_TwoRandomTokens: return "k_eOverworldFortuneReward_TwoRandomTokens";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_ThreeRandomTokens: return "k_eOverworldFortuneReward_ThreeRandomTokens";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_OracleCoin: return "k_eOverworldFortuneReward_OracleCoin";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_CandyBagSmall: return "k_eOverworldFortuneReward_CandyBagSmall";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_CandyBagLarge: return "k_eOverworldFortuneReward_CandyBagLarge";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_BalloonCharges: return "k_eOverworldFortuneReward_BalloonCharges";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_TwoNodeUnlocks: return "k_eOverworldFortuneReward_TwoNodeUnlocks";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_TwoLeastTokens: return "k_eOverworldFortuneReward_TwoLeastTokens";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_ThreeMostTokens: return "k_eOverworldFortuneReward_ThreeMostTokens";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_OneNodeUnlock: return "k_eOverworldFortuneReward_OneNodeUnlock";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_FireworksCharges: return "k_eOverworldFortuneReward_FireworksCharges";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_PieCharges: return "k_eOverworldFortuneReward_PieCharges";
    case EOverworldFortuneReward::k_eOverworldFortuneReward_LastHeroPlayedTokens: return "k_eOverworldFortuneReward_LastHeroPlayedTokens";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EOverworldIntroProgressState v) noexcept {
    switch (v) {
    case EOverworldIntroProgressState::k_eOverworldIntroProgressState_StoryRecap: return "k_eOverworldIntroProgressState_StoryRecap";
    case EOverworldIntroProgressState::k_eOverworldIntroProgressState_GetStarted: return "k_eOverworldIntroProgressState_GetStarted";
    case EOverworldIntroProgressState::k_eOverworldIntroProgressState_HowToPlay: return "k_eOverworldIntroProgressState_HowToPlay";
    case EOverworldIntroProgressState::k_eOverworldIntroProgressState_FreeToken: return "k_eOverworldIntroProgressState_FreeToken";
    case EOverworldIntroProgressState::k_eOverworldIntroProgressState_RevealInventory: return "k_eOverworldIntroProgressState_RevealInventory";
    case EOverworldIntroProgressState::k_eOverworldIntroProgressState_UnlockNode: return "k_eOverworldIntroProgressState_UnlockNode";
    case EOverworldIntroProgressState::k_eOverworldIntroProgressState_ShowLearnMore: return "k_eOverworldIntroProgressState_ShowLearnMore";
    case EOverworldIntroProgressState::k_eOverworldIntroProgressState_Complete: return "k_eOverworldIntroProgressState_Complete";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EOverworldNodeAlertState v) noexcept {
    switch (v) {
    case EOverworldNodeAlertState::k_eOverworldNodeAlertState_Unset: return "k_eOverworldNodeAlertState_Unset";
    case EOverworldNodeAlertState::k_eOverworldNodeAlertState_Show: return "k_eOverworldNodeAlertState_Show";
    case EOverworldNodeAlertState::k_eOverworldNodeAlertState_Hide: return "k_eOverworldNodeAlertState_Hide";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EOverworldNodeFlags v) noexcept {
    switch (v) {
    case EOverworldNodeFlags::Premium: return "Premium";
    case EOverworldNodeFlags::MainQuest: return "MainQuest";
    case EOverworldNodeFlags::SideQuest: return "SideQuest";
    case EOverworldNodeFlags::DelayStyles: return "DelayStyles";
    case EOverworldNodeFlags::Shortcut: return "Shortcut";
    case EOverworldNodeFlags::InvisibleUntilNearby: return "InvisibleUntilNearby";
    case EOverworldNodeFlags::Secret: return "Secret";
    case EOverworldNodeFlags::FinalNode: return "FinalNode";
    case EOverworldNodeFlags::Invisible: return "Invisible";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EOverworldProgressionType v) noexcept {
    switch (v) {
    case EOverworldProgressionType::k_eOverworldProgressionType_NodesAndPaths: return "k_eOverworldProgressionType_NodesAndPaths";
    case EOverworldProgressionType::k_eOverworldProgressionType_NodesPathsAndRooms: return "k_eOverworldProgressionType_NodesPathsAndRooms";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EOverworldTokenType v) noexcept {
    switch (v) {
    case EOverworldTokenType::k_eOverworldTokenType_Invalid: return "k_eOverworldTokenType_Invalid";
    case EOverworldTokenType::k_eOverworldTokenType_Generic: return "k_eOverworldTokenType_Generic";
    case EOverworldTokenType::k_eOverworldTokenType_Hidden: return "k_eOverworldTokenType_Hidden";
    case EOverworldTokenType::k_eOverworldTokenType_Premium: return "k_eOverworldTokenType_Premium";
    case EOverworldTokenType::k_eOverworldTokenType_Scrap: return "k_eOverworldTokenType_Scrap";
    case EOverworldTokenType::k_eOverworldTokenType_Internal: return "k_eOverworldTokenType_Internal";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EPartyBeaconType v) noexcept {
    switch (v) {
    case EPartyBeaconType::k_EPartyBeaconType_Available: return "k_EPartyBeaconType_Available";
    case EPartyBeaconType::k_EPartyBeaconType_Joinable: return "k_EPartyBeaconType_Joinable";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EPlayerCoachMatchFlag v) noexcept {
    switch (v) {
    case EPlayerCoachMatchFlag::k_EPlayerCoachMatchFlag_EligibleForRewards: return "k_EPlayerCoachMatchFlag_EligibleForRewards";
    case EPlayerCoachMatchFlag::k_EPlayerCoachMatchFlag_PrivateCoach: return "k_EPlayerCoachMatchFlag_PrivateCoach";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EPrivateCoachingSessionMemberFlag v) noexcept {
    switch (v) {
    case EPrivateCoachingSessionMemberFlag::k_EPrivateCoachingSessionMemberFlag_Requester: return "k_EPrivateCoachingSessionMemberFlag_Requester";
    case EPrivateCoachingSessionMemberFlag::k_EPrivateCoachingSessionMemberFlag_Coach: return "k_EPrivateCoachingSessionMemberFlag_Coach";
    case EPrivateCoachingSessionMemberFlag::k_EPrivateCoachingSessionMemberFlag_LeftSession: return "k_EPrivateCoachingSessionMemberFlag_LeftSession";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EPrivateCoachingSessionState v) noexcept {
    switch (v) {
    case EPrivateCoachingSessionState::k_ePrivateCoachingSessionState_Invalid: return "k_ePrivateCoachingSessionState_Invalid";
    case EPrivateCoachingSessionState::k_ePrivateCoachingSessionState_SearchingForCoach: return "k_ePrivateCoachingSessionState_SearchingForCoach";
    case EPrivateCoachingSessionState::k_ePrivateCoachingSessionState_CoachAssigned: return "k_ePrivateCoachingSessionState_CoachAssigned";
    case EPrivateCoachingSessionState::k_ePrivateCoachingSessionState_Finished: return "k_ePrivateCoachingSessionState_Finished";
    case EPrivateCoachingSessionState::k_ePrivateCoachingSessionState_Expired: return "k_ePrivateCoachingSessionState_Expired";
    case EPrivateCoachingSessionState::k_ePrivateCoachingSessionState_Abandoned: return "k_ePrivateCoachingSessionState_Abandoned";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EPurchaseHeroRelicResult v) noexcept {
    switch (v) {
    case EPurchaseHeroRelicResult::k_EPurchaseHeroRelicResult_Success: return "k_EPurchaseHeroRelicResult_Success";
    case EPurchaseHeroRelicResult::k_EPurchaseHeroRelicResult_FailedToSend: return "k_EPurchaseHeroRelicResult_FailedToSend";
    case EPurchaseHeroRelicResult::k_EPurchaseHeroRelicResult_NotEnoughPoints: return "k_EPurchaseHeroRelicResult_NotEnoughPoints";
    case EPurchaseHeroRelicResult::k_EPurchaseHeroRelicResult_InternalServerError: return "k_EPurchaseHeroRelicResult_InternalServerError";
    case EPurchaseHeroRelicResult::k_EPurchaseHeroRelicResult_PurchaseNotAllowed: return "k_EPurchaseHeroRelicResult_PurchaseNotAllowed";
    case EPurchaseHeroRelicResult::k_EPurchaseHeroRelicResult_InvalidRelic: return "k_EPurchaseHeroRelicResult_InvalidRelic";
    case EPurchaseHeroRelicResult::k_EPurchaseHeroRelicResult_AlreadyOwned: return "k_EPurchaseHeroRelicResult_AlreadyOwned";
    case EPurchaseHeroRelicResult::k_EPurchaseHeroRelicResult_InvalidRarity: return "k_EPurchaseHeroRelicResult_InvalidRarity";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ERoadToTIQuestType v) noexcept {
    switch (v) {
    case ERoadToTIQuestType::k_RoadToTIQuestType_Match: return "k_RoadToTIQuestType_Match";
    case ERoadToTIQuestType::k_RoadToTIQuestType_Player: return "k_RoadToTIQuestType_Player";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EShmupBulletPattern v) noexcept {
    switch (v) {
    case EShmupBulletPattern::k_eShmupBulletPattern_Invalid: return "k_eShmupBulletPattern_Invalid";
    case EShmupBulletPattern::k_eShmupBulletPattern_Radial: return "k_eShmupBulletPattern_Radial";
    case EShmupBulletPattern::k_eShmupBulletPattern_HorizontalLeft: return "k_eShmupBulletPattern_HorizontalLeft";
    case EShmupBulletPattern::k_eShmupBulletPattern_HorizontalRight: return "k_eShmupBulletPattern_HorizontalRight";
    case EShmupBulletPattern::k_eShmupBulletPattern_VerticalInwards: return "k_eShmupBulletPattern_VerticalInwards";
    case EShmupBulletPattern::k_eShmupBulletPattern_VerticalOutwards: return "k_eShmupBulletPattern_VerticalOutwards";
    case EShmupBulletPattern::k_eShmupBulletPattern_FixedDirection: return "k_eShmupBulletPattern_FixedDirection";
    case EShmupBulletPattern::k_eShmupBulletPattern_Player: return "k_eShmupBulletPattern_Player";
    case EShmupBulletPattern::k_eShmupBulletPattern_PlayerSpreadRandom: return "k_eShmupBulletPattern_PlayerSpreadRandom";
    case EShmupBulletPattern::k_eShmupBulletPattern_PlayerSpreadEven: return "k_eShmupBulletPattern_PlayerSpreadEven";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EShmupEventType v) noexcept {
    switch (v) {
    case EShmupEventType::k_eShmupEventType_Invalid: return "k_eShmupEventType_Invalid";
    case EShmupEventType::k_eShmupEventType_SpawnEnemy: return "k_eShmupEventType_SpawnEnemy";
    case EShmupEventType::k_eShmupEventType_UI: return "k_eShmupEventType_UI";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EShmupPathEventType v) noexcept {
    switch (v) {
    case EShmupPathEventType::k_eShmupPathEventType_Invalid: return "k_eShmupPathEventType_Invalid";
    case EShmupPathEventType::k_eShmupPathEventType_Speed: return "k_eShmupPathEventType_Speed";
    case EShmupPathEventType::k_eShmupPathEventType_Shoot: return "k_eShmupPathEventType_Shoot";
    case EShmupPathEventType::k_eShmupPathEventType_StorePlayerPosition: return "k_eShmupPathEventType_StorePlayerPosition";
    case EShmupPathEventType::k_eShmupPathEventType_DestroySelf: return "k_eShmupPathEventType_DestroySelf";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EShowcaseAuditAction v) noexcept {
    switch (v) {
    case EShowcaseAuditAction::k_eShowcaseAuditAction_Invalid: return "k_eShowcaseAuditAction_Invalid";
    case EShowcaseAuditAction::k_eShowcaseAuditAction_ShowcaseChanged: return "k_eShowcaseAuditAction_ShowcaseChanged";
    case EShowcaseAuditAction::k_eShowcaseAuditAction_AdminShowcaseReset: return "k_eShowcaseAuditAction_AdminShowcaseReset";
    case EShowcaseAuditAction::k_eShowcaseAuditAction_AdminShowcaseAccountLocked: return "k_eShowcaseAuditAction_AdminShowcaseAccountLocked";
    case EShowcaseAuditAction::k_eShowcaseAuditAction_AdminShowcaseExonerated: return "k_eShowcaseAuditAction_AdminShowcaseExonerated";
    case EShowcaseAuditAction::k_eShowcaseAuditAction_AdminShowcaseConvicted: return "k_eShowcaseAuditAction_AdminShowcaseConvicted";
    case EShowcaseAuditAction::k_eShowcaseAuditAction_AdminModerationApproved: return "k_eShowcaseAuditAction_AdminModerationApproved";
    case EShowcaseAuditAction::k_eShowcaseAuditAction_AdminModerationRejected: return "k_eShowcaseAuditAction_AdminModerationRejected";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EShowcaseHeroPlusFlag v) noexcept {
    switch (v) {
    case EShowcaseHeroPlusFlag::k_eShowcaseHeroPlusFlag_None: return "k_eShowcaseHeroPlusFlag_None";
    case EShowcaseHeroPlusFlag::k_eShowcaseHeroPlusFlag_BadgePosTop: return "k_eShowcaseHeroPlusFlag_BadgePosTop";
    case EShowcaseHeroPlusFlag::k_eShowcaseHeroPlusFlag_BadgePosBottom: return "k_eShowcaseHeroPlusFlag_BadgePosBottom";
    case EShowcaseHeroPlusFlag::k_eShowcaseHeroPlusFlag_BadgePosLeft: return "k_eShowcaseHeroPlusFlag_BadgePosLeft";
    case EShowcaseHeroPlusFlag::k_eShowcaseHeroPlusFlag_BadgePosRight: return "k_eShowcaseHeroPlusFlag_BadgePosRight";
    case EShowcaseHeroPlusFlag::k_eShowcaseHeroPlusFlag_ShowRelics: return "k_eShowcaseHeroPlusFlag_ShowRelics";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EShowcaseItemFlag v) noexcept {
    switch (v) {
    case EShowcaseItemFlag::k_eShowcaseItemFlag_None: return "k_eShowcaseItemFlag_None";
    case EShowcaseItemFlag::k_eShowcaseItemFlag_FlipHorizontally: return "k_eShowcaseItemFlag_FlipHorizontally";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EShowcaseItemFlag_Hero v) noexcept {
    switch (v) {
    case EShowcaseItemFlag_Hero::k_eShowcaseItemFlag_Hero_None: return "k_eShowcaseItemFlag_Hero_None";
    case EShowcaseItemFlag_Hero::k_eShowcaseItemFlag_Hero_ShowPedestal: return "k_eShowcaseItemFlag_Hero_ShowPedestal";
    case EShowcaseItemFlag_Hero::k_eShowcaseItemFlag_Hero_UseCurrentLoadout: return "k_eShowcaseItemFlag_Hero_UseCurrentLoadout";
    case EShowcaseItemFlag_Hero::k_eShowcaseItemFlag_Hero_ShowHeroCard: return "k_eShowcaseItemFlag_Hero_ShowHeroCard";
    case EShowcaseItemFlag_Hero::k_eShowcaseItemFlag_Hero_HeroCardHideName: return "k_eShowcaseItemFlag_Hero_HeroCardHideName";
    case EShowcaseItemFlag_Hero::k_eShowcaseItemFlag_Hero_HeroCardUseMovie: return "k_eShowcaseItemFlag_Hero_HeroCardUseMovie";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EShowcaseItemState v) noexcept {
    switch (v) {
    case EShowcaseItemState::k_eShowcaseItemState_Ok: return "k_eShowcaseItemState_Ok";
    case EShowcaseItemState::k_eShowcaseItemState_MinorModifications: return "k_eShowcaseItemState_MinorModifications";
    case EShowcaseItemState::k_eShowcaseItemState_ValidityUnknown: return "k_eShowcaseItemState_ValidityUnknown";
    case EShowcaseItemState::k_eShowcaseItemState_PartiallyInvalid: return "k_eShowcaseItemState_PartiallyInvalid";
    case EShowcaseItemState::k_eShowcaseItemState_Invalid: return "k_eShowcaseItemState_Invalid";
    case EShowcaseItemState::k_eShowcaseItemState_Failure: return "k_eShowcaseItemState_Failure";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EShowcaseType v) noexcept {
    switch (v) {
    case EShowcaseType::k_eShowcaseType_Invalid: return "k_eShowcaseType_Invalid";
    case EShowcaseType::k_eShowcaseType_Profile: return "k_eShowcaseType_Profile";
    case EShowcaseType::k_eShowcaseType_MiniProfile: return "k_eShowcaseType_MiniProfile";
    case EShowcaseType::k_eShowcaseType_DefaultProfile: return "k_eShowcaseType_DefaultProfile";
    case EShowcaseType::k_eShowcaseType_DefaultMiniProfile: return "k_eShowcaseType_DefaultMiniProfile";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EStartFindingMatchResult v) noexcept {
    switch (v) {
    case EStartFindingMatchResult::k_EStartFindingMatchResult_Invalid: return "k_EStartFindingMatchResult_Invalid";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_OK: return "k_EStartFindingMatchResult_OK";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_AlreadySearching: return "k_EStartFindingMatchResult_AlreadySearching";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_FailGeneric: return "k_EStartFindingMatchResult_FailGeneric";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_FailedIgnore: return "k_EStartFindingMatchResult_FailedIgnore";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_MatchmakingDisabled: return "k_EStartFindingMatchResult_MatchmakingDisabled";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_RegionOffline: return "k_EStartFindingMatchResult_RegionOffline";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_MatchmakingCooldown: return "k_EStartFindingMatchResult_MatchmakingCooldown";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_ClientOutOfDate: return "k_EStartFindingMatchResult_ClientOutOfDate";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_CompetitiveNoLowPriority: return "k_EStartFindingMatchResult_CompetitiveNoLowPriority";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_CompetitiveNotUnlocked: return "k_EStartFindingMatchResult_CompetitiveNotUnlocked";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_GameModeNotUnlocked: return "k_EStartFindingMatchResult_GameModeNotUnlocked";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_CompetitiveNotEnoughPlayTime: return "k_EStartFindingMatchResult_CompetitiveNotEnoughPlayTime";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_MissingInitialSkill: return "k_EStartFindingMatchResult_MissingInitialSkill";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_CompetitiveRankSpreadTooLarge: return "k_EStartFindingMatchResult_CompetitiveRankSpreadTooLarge";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_MemberAlreadyInLobby: return "k_EStartFindingMatchResult_MemberAlreadyInLobby";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_MemberNotVACVerified: return "k_EStartFindingMatchResult_MemberNotVACVerified";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_WeekendTourneyBadPartySize: return "k_EStartFindingMatchResult_WeekendTourneyBadPartySize";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_WeekendTourneyTeamBuyInTooSmall: return "k_EStartFindingMatchResult_WeekendTourneyTeamBuyInTooSmall";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_WeekendTourneyIndividualBuyInTooLarge: return "k_EStartFindingMatchResult_WeekendTourneyIndividualBuyInTooLarge";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_WeekendTourneyTeamBuyInTooLarge: return "k_EStartFindingMatchResult_WeekendTourneyTeamBuyInTooLarge";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_MemberMissingEventOwnership: return "k_EStartFindingMatchResult_MemberMissingEventOwnership";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_WeekendTourneyNotUnlocked: return "k_EStartFindingMatchResult_WeekendTourneyNotUnlocked";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_WeekendTourneyRecentParticipation: return "k_EStartFindingMatchResult_WeekendTourneyRecentParticipation";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_MemberMissingAnchoredPhoneNumber: return "k_EStartFindingMatchResult_MemberMissingAnchoredPhoneNumber";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_NotMemberOfClan: return "k_EStartFindingMatchResult_NotMemberOfClan";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_CoachesChallengeBadPartySize: return "k_EStartFindingMatchResult_CoachesChallengeBadPartySize";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_CoachesChallengeRequirementsNotMet: return "k_EStartFindingMatchResult_CoachesChallengeRequirementsNotMet";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_InvalidRoleSelections: return "k_EStartFindingMatchResult_InvalidRoleSelections";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_PhoneNumberDiscrepancy: return "k_EStartFindingMatchResult_PhoneNumberDiscrepancy";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_NoQueuePoints: return "k_EStartFindingMatchResult_NoQueuePoints";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_MemberMissingGauntletFlag: return "k_EStartFindingMatchResult_MemberMissingGauntletFlag";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_MemberGauntletTooRecent: return "k_EStartFindingMatchResult_MemberGauntletTooRecent";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_DifficultyNotUnlocked: return "k_EStartFindingMatchResult_DifficultyNotUnlocked";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_CoachesNotAllowedInParty: return "k_EStartFindingMatchResult_CoachesNotAllowedInParty";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_MatchmakingBusy: return "k_EStartFindingMatchResult_MatchmakingBusy";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_SteamChinaBanned: return "k_EStartFindingMatchResult_SteamChinaBanned";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_SteamChinaInvalidMixedParty: return "k_EStartFindingMatchResult_SteamChinaInvalidMixedParty";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_RestrictedFromRanked: return "k_EStartFindingMatchResult_RestrictedFromRanked";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_RankPreventsParties: return "k_EStartFindingMatchResult_RankPreventsParties";
    case EStartFindingMatchResult::k_EStartFindingMatchResult_RegisteredNameRequired: return "k_EStartFindingMatchResult_RegisteredNameRequired";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESupportEventRequestResult v) noexcept {
    switch (v) {
    case ESupportEventRequestResult::k_ESupportEventRequestResult_Success: return "k_ESupportEventRequestResult_Success";
    case ESupportEventRequestResult::k_ESupportEventRequestResult_Timeout: return "k_ESupportEventRequestResult_Timeout";
    case ESupportEventRequestResult::k_ESupportEventRequestResult_CantLockSOCache: return "k_ESupportEventRequestResult_CantLockSOCache";
    case ESupportEventRequestResult::k_ESupportEventRequestResult_ItemNotInInventory: return "k_ESupportEventRequestResult_ItemNotInInventory";
    case ESupportEventRequestResult::k_ESupportEventRequestResult_InvalidItemDef: return "k_ESupportEventRequestResult_InvalidItemDef";
    case ESupportEventRequestResult::k_ESupportEventRequestResult_InvalidEvent: return "k_ESupportEventRequestResult_InvalidEvent";
    case ESupportEventRequestResult::k_ESupportEventRequestResult_EventExpired: return "k_ESupportEventRequestResult_EventExpired";
    case ESupportEventRequestResult::k_ESupportEventRequestResult_InvalidSupportAccount: return "k_ESupportEventRequestResult_InvalidSupportAccount";
    case ESupportEventRequestResult::k_ESupportEventRequestResult_InvalidSupportMessage: return "k_ESupportEventRequestResult_InvalidSupportMessage";
    case ESupportEventRequestResult::k_ESupportEventRequestResult_InvalidEventPoints: return "k_ESupportEventRequestResult_InvalidEventPoints";
    case ESupportEventRequestResult::k_ESupportEventRequestResult_InvalidPremiumPoints: return "k_ESupportEventRequestResult_InvalidPremiumPoints";
    case ESupportEventRequestResult::k_ESupportEventRequestResult_InvalidActionID: return "k_ESupportEventRequestResult_InvalidActionID";
    case ESupportEventRequestResult::k_ESupportEventRequestResult_InvalidActionScore: return "k_ESupportEventRequestResult_InvalidActionScore";
    case ESupportEventRequestResult::k_ESupportEventRequestResult_TransactionFailed: return "k_ESupportEventRequestResult_TransactionFailed";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESurvivorsAreaAttackOrigin v) noexcept {
    switch (v) {
    case ESurvivorsAreaAttackOrigin::INVALID_ORIGIN: return "INVALID_ORIGIN";
    case ESurvivorsAreaAttackOrigin::PLAYER_ORIGIN: return "PLAYER_ORIGIN";
    case ESurvivorsAreaAttackOrigin::RANDOM_ENEMY_ORIGIN: return "RANDOM_ENEMY_ORIGIN";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESurvivorsAttackTargeting v) noexcept {
    switch (v) {
    case ESurvivorsAttackTargeting::INVALID_TARGET: return "INVALID_TARGET";
    case ESurvivorsAttackTargeting::CLOSEST_TARGET: return "CLOSEST_TARGET";
    case ESurvivorsAttackTargeting::RANDOM_TARGET_IN_RANGE: return "RANDOM_TARGET_IN_RANGE";
    case ESurvivorsAttackTargeting::STRONGEST_TARGET_IN_RANGE: return "STRONGEST_TARGET_IN_RANGE";
    case ESurvivorsAttackTargeting::RANDOM_TARGET_AT_RANGE: return "RANDOM_TARGET_AT_RANGE";
    case ESurvivorsAttackTargeting::PLAYER_FACING: return "PLAYER_FACING";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESurvivorsBossAbility v) noexcept {
    switch (v) {
    case ESurvivorsBossAbility::INVALID: return "INVALID";
    case ESurvivorsBossAbility::BURNING_GROUND: return "BURNING_GROUND";
    case ESurvivorsBossAbility::RADIATE_RAYS: return "RADIATE_RAYS";
    case ESurvivorsBossAbility::DEMON_PORTALS: return "DEMON_PORTALS";
    case ESurvivorsBossAbility::MAGIC_MISSILE: return "MAGIC_MISSILE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESurvivorsBossState v) noexcept {
    switch (v) {
    case ESurvivorsBossState::INVALID: return "INVALID";
    case ESurvivorsBossState::IDLE: return "IDLE";
    case ESurvivorsBossState::CASTING_BURNING_GROUND: return "CASTING_BURNING_GROUND";
    case ESurvivorsBossState::START_CASTING_RADIATE_RAYS: return "START_CASTING_RADIATE_RAYS";
    case ESurvivorsBossState::CASTING_RADIATE_RAYS: return "CASTING_RADIATE_RAYS";
    case ESurvivorsBossState::END_CASTING_RADIATE_RAYS: return "END_CASTING_RADIATE_RAYS";
    case ESurvivorsBossState::CASTING_DEMON_PORTALS: return "CASTING_DEMON_PORTALS";
    case ESurvivorsBossState::START_DESTROYING_TOWER: return "START_DESTROYING_TOWER";
    case ESurvivorsBossState::END_DESTROYING_TOWER: return "END_DESTROYING_TOWER";
    case ESurvivorsBossState::CASTING_MAGIC_MISSILE: return "CASTING_MAGIC_MISSILE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESurvivorsEnemyMovementBehavior v) noexcept {
    switch (v) {
    case ESurvivorsEnemyMovementBehavior::ENEMY_MOVEMENT_BEHAVIOR_INVALID: return "ENEMY_MOVEMENT_BEHAVIOR_INVALID";
    case ESurvivorsEnemyMovementBehavior::ENEMY_MOVEMENT_BEHAVIOR_TRACKING: return "ENEMY_MOVEMENT_BEHAVIOR_TRACKING";
    case ESurvivorsEnemyMovementBehavior::ENEMY_MOVEMENT_BEHAVIOR_LINEAR: return "ENEMY_MOVEMENT_BEHAVIOR_LINEAR";
    case ESurvivorsEnemyMovementBehavior::ENEMY_MOVEMENT_BEHAVIOR_LINEAR_SIN_WAVE: return "ENEMY_MOVEMENT_BEHAVIOR_LINEAR_SIN_WAVE";
    case ESurvivorsEnemyMovementBehavior::ENEMY_MOVEMENT_BEHAVIOR_STATIONARY: return "ENEMY_MOVEMENT_BEHAVIOR_STATIONARY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESurvivorsEnemyMovementCapability v) noexcept {
    switch (v) {
    case ESurvivorsEnemyMovementCapability::ENEMY_MOVEMENT_CAPABILITY_INVALID: return "ENEMY_MOVEMENT_CAPABILITY_INVALID";
    case ESurvivorsEnemyMovementCapability::ENEMY_MOVEMENT_CAPABILITY_GROUND: return "ENEMY_MOVEMENT_CAPABILITY_GROUND";
    case ESurvivorsEnemyMovementCapability::ENEMY_MOVEMENT_CAPABILITY_FLYING: return "ENEMY_MOVEMENT_CAPABILITY_FLYING";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESurvivorsEnemySeparationLayer v) noexcept {
    switch (v) {
    case ESurvivorsEnemySeparationLayer::OFF: return "OFF";
    case ESurvivorsEnemySeparationLayer::SMALL: return "SMALL";
    case ESurvivorsEnemySeparationLayer::LARGE: return "LARGE";
    case ESurvivorsEnemySeparationLayer::ELITE: return "ELITE";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESurvivorsEnemySpawnBehavior v) noexcept {
    switch (v) {
    case ESurvivorsEnemySpawnBehavior::INVALID_SPAWN_BEHAVIOR: return "INVALID_SPAWN_BEHAVIOR";
    case ESurvivorsEnemySpawnBehavior::FIXED_DIRECTION: return "FIXED_DIRECTION";
    case ESurvivorsEnemySpawnBehavior::FIXED_DIRECTION_PERPENDICULAR_WALL: return "FIXED_DIRECTION_PERPENDICULAR_WALL";
    case ESurvivorsEnemySpawnBehavior::OVAL_AROUND_PLAYER: return "OVAL_AROUND_PLAYER";
    case ESurvivorsEnemySpawnBehavior::STATIC_IN_MAP: return "STATIC_IN_MAP";
    case ESurvivorsEnemySpawnBehavior::STATIC_IN_MAP_IGNORE_PLAYER_RADIUS: return "STATIC_IN_MAP_IGNORE_PLAYER_RADIUS";
    case ESurvivorsEnemySpawnBehavior::RANDOM_DIRECTION: return "RANDOM_DIRECTION";
    case ESurvivorsEnemySpawnBehavior::SPAWNER_ORIGIN_RADIUS: return "SPAWNER_ORIGIN_RADIUS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESurvivorsEnemySpawnPositionsLayer v) noexcept {
    switch (v) {
    case ESurvivorsEnemySpawnPositionsLayer::INVALID: return "INVALID";
    case ESurvivorsEnemySpawnPositionsLayer::ENEMY_MAIN: return "ENEMY_MAIN";
    case ESurvivorsEnemySpawnPositionsLayer::DESTRUCTIBLE_MAIN: return "DESTRUCTIBLE_MAIN";
    case ESurvivorsEnemySpawnPositionsLayer::ENEMY_BOSS_ROOM: return "ENEMY_BOSS_ROOM";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ESurvivorsUpgradeRarity v) noexcept {
    switch (v) {
    case ESurvivorsUpgradeRarity::RARITY_INVALID: return "RARITY_INVALID";
    case ESurvivorsUpgradeRarity::RARITY_COMMON: return "RARITY_COMMON";
    case ESurvivorsUpgradeRarity::RARITY_COUNT: return "RARITY_COUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETalentContentAssetStatus v) noexcept {
    switch (v) {
    case ETalentContentAssetStatus::k_eTalentContentAssetStatus_None: return "k_eTalentContentAssetStatus_None";
    case ETalentContentAssetStatus::k_eTalentContentAssetStatus_Approved: return "k_eTalentContentAssetStatus_Approved";
    case ETalentContentAssetStatus::k_eTalentContentAssetStatus_Rejected: return "k_eTalentContentAssetStatus_Rejected";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETalentContentAssetType v) noexcept {
    switch (v) {
    case ETalentContentAssetType::k_eTalentContentAssetType_Photo: return "k_eTalentContentAssetType_Photo";
    case ETalentContentAssetType::k_eTalentContentAssetType_Autograph: return "k_eTalentContentAssetType_Autograph";
    case ETalentContentAssetType::k_eTalentContentAssetType_Voicelines: return "k_eTalentContentAssetType_Voicelines";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETalentContentStatus v) noexcept {
    switch (v) {
    case ETalentContentStatus::TALENT_CONTENT_STATUS_INVALID: return "TALENT_CONTENT_STATUS_INVALID";
    case ETalentContentStatus::TALENT_CONTENT_STATUS_PENDING: return "TALENT_CONTENT_STATUS_PENDING";
    case ETalentContentStatus::TALENT_CONTENT_STATUS_EVALUATED: return "TALENT_CONTENT_STATUS_EVALUATED";
    case ETalentContentStatus::TALENT_CONTENT_STATUS_REJECTED: return "TALENT_CONTENT_STATUS_REJECTED";
    case ETalentContentStatus::TALENT_CONTENT_STATUS_APPROVED: return "TALENT_CONTENT_STATUS_APPROVED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETeamFanContentAssetStatus v) noexcept {
    switch (v) {
    case ETeamFanContentAssetStatus::k_eFanContentAssetStatus_None: return "k_eFanContentAssetStatus_None";
    case ETeamFanContentAssetStatus::k_eFanContentAssetStatus_Approved: return "k_eFanContentAssetStatus_Approved";
    case ETeamFanContentAssetStatus::k_eFanContentAssetStatus_Rejected: return "k_eFanContentAssetStatus_Rejected";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETeamFanContentAssetType v) noexcept {
    switch (v) {
    case ETeamFanContentAssetType::k_eFanContentAssetType_LogoPNG: return "k_eFanContentAssetType_LogoPNG";
    case ETeamFanContentAssetType::k_eFanContentAssetType_LogoSVG: return "k_eFanContentAssetType_LogoSVG";
    case ETeamFanContentAssetType::k_eFanContentAssetType_Logo3D: return "k_eFanContentAssetType_Logo3D";
    case ETeamFanContentAssetType::k_eFanContentAssetType_Players: return "k_eFanContentAssetType_Players";
    case ETeamFanContentAssetType::k_eFanContentAssetType_Sprays: return "k_eFanContentAssetType_Sprays";
    case ETeamFanContentAssetType::k_eFanContentAssetType_Wallpapers: return "k_eFanContentAssetType_Wallpapers";
    case ETeamFanContentAssetType::k_eFanContentAssetType_Emoticons: return "k_eFanContentAssetType_Emoticons";
    case ETeamFanContentAssetType::k_eFanContentAssetType_VoiceLines: return "k_eFanContentAssetType_VoiceLines";
    case ETeamFanContentAssetType::k_eFanContentAssetType_Localization: return "k_eFanContentAssetType_Localization";
    case ETeamFanContentAssetType::k_eFanContentAssetType_Banner: return "k_eFanContentAssetType_Banner";
    case ETeamFanContentAssetType::k_eFanContentAssetType_BaseLogo: return "k_eFanContentAssetType_BaseLogo";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETeamFanContentStatus v) noexcept {
    switch (v) {
    case ETeamFanContentStatus::TEAM_FAN_CONTENT_STATUS_INVALID: return "TEAM_FAN_CONTENT_STATUS_INVALID";
    case ETeamFanContentStatus::TEAM_FAN_CONTENT_STATUS_PENDING: return "TEAM_FAN_CONTENT_STATUS_PENDING";
    case ETeamFanContentStatus::TEAM_FAN_CONTENT_STATUS_EVALUATED: return "TEAM_FAN_CONTENT_STATUS_EVALUATED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETeamInviteResult v) noexcept {
    switch (v) {
    case ETeamInviteResult::TEAM_INVITE_SUCCESS: return "TEAM_INVITE_SUCCESS";
    case ETeamInviteResult::TEAM_INVITE_FAILURE_INVITE_REJECTED: return "TEAM_INVITE_FAILURE_INVITE_REJECTED";
    case ETeamInviteResult::TEAM_INVITE_FAILURE_INVITE_TIMEOUT: return "TEAM_INVITE_FAILURE_INVITE_TIMEOUT";
    case ETeamInviteResult::TEAM_INVITE_ERROR_TEAM_AT_MEMBER_LIMIT: return "TEAM_INVITE_ERROR_TEAM_AT_MEMBER_LIMIT";
    case ETeamInviteResult::TEAM_INVITE_ERROR_TEAM_LOCKED: return "TEAM_INVITE_ERROR_TEAM_LOCKED";
    case ETeamInviteResult::TEAM_INVITE_ERROR_INVITEE_NOT_AVAILABLE: return "TEAM_INVITE_ERROR_INVITEE_NOT_AVAILABLE";
    case ETeamInviteResult::TEAM_INVITE_ERROR_INVITEE_BUSY: return "TEAM_INVITE_ERROR_INVITEE_BUSY";
    case ETeamInviteResult::TEAM_INVITE_ERROR_INVITEE_ALREADY_MEMBER: return "TEAM_INVITE_ERROR_INVITEE_ALREADY_MEMBER";
    case ETeamInviteResult::TEAM_INVITE_ERROR_INVITEE_AT_TEAM_LIMIT: return "TEAM_INVITE_ERROR_INVITEE_AT_TEAM_LIMIT";
    case ETeamInviteResult::TEAM_INVITE_ERROR_INVITEE_INSUFFICIENT_PLAY_TIME: return "TEAM_INVITE_ERROR_INVITEE_INSUFFICIENT_PLAY_TIME";
    case ETeamInviteResult::TEAM_INVITE_ERROR_INVITER_INVALID_ACCOUNT_TYPE: return "TEAM_INVITE_ERROR_INVITER_INVALID_ACCOUNT_TYPE";
    case ETeamInviteResult::TEAM_INVITE_ERROR_INVITER_NOT_ADMIN: return "TEAM_INVITE_ERROR_INVITER_NOT_ADMIN";
    case ETeamInviteResult::TEAM_INVITE_ERROR_INCORRECT_USER_RESPONDED: return "TEAM_INVITE_ERROR_INCORRECT_USER_RESPONDED";
    case ETeamInviteResult::TEAM_INVITE_ERROR_UNSPECIFIED: return "TEAM_INVITE_ERROR_UNSPECIFIED";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETournamentEvent v) noexcept {
    switch (v) {
    case ETournamentEvent::k_ETournamentEvent_None: return "k_ETournamentEvent_None";
    case ETournamentEvent::k_ETournamentEvent_TournamentCreated: return "k_ETournamentEvent_TournamentCreated";
    case ETournamentEvent::k_ETournamentEvent_TournamentsMerged: return "k_ETournamentEvent_TournamentsMerged";
    case ETournamentEvent::k_ETournamentEvent_GameOutcome: return "k_ETournamentEvent_GameOutcome";
    case ETournamentEvent::k_ETournamentEvent_TeamGivenBye: return "k_ETournamentEvent_TeamGivenBye";
    case ETournamentEvent::k_ETournamentEvent_TournamentCanceledByAdmin: return "k_ETournamentEvent_TournamentCanceledByAdmin";
    case ETournamentEvent::k_ETournamentEvent_TeamAbandoned: return "k_ETournamentEvent_TeamAbandoned";
    case ETournamentEvent::k_ETournamentEvent_ScheduledGameStarted: return "k_ETournamentEvent_ScheduledGameStarted";
    case ETournamentEvent::k_ETournamentEvent_Canceled: return "k_ETournamentEvent_Canceled";
    case ETournamentEvent::k_ETournamentEvent_TeamParticipationTimedOut_EntryFeeRefund: return "k_ETournamentEvent_TeamParticipationTimedOut_EntryFeeRefund";
    case ETournamentEvent::k_ETournamentEvent_TeamParticipationTimedOut_EntryFeeForfeit: return "k_ETournamentEvent_TeamParticipationTimedOut_EntryFeeForfeit";
    case ETournamentEvent::k_ETournamentEvent_TeamParticipationTimedOut_GrantedVictory: return "k_ETournamentEvent_TeamParticipationTimedOut_GrantedVictory";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETournamentGameState v) noexcept {
    switch (v) {
    case ETournamentGameState::k_ETournamentGameState_Unknown: return "k_ETournamentGameState_Unknown";
    case ETournamentGameState::k_ETournamentGameState_Canceled: return "k_ETournamentGameState_Canceled";
    case ETournamentGameState::k_ETournamentGameState_Scheduled: return "k_ETournamentGameState_Scheduled";
    case ETournamentGameState::k_ETournamentGameState_Active: return "k_ETournamentGameState_Active";
    case ETournamentGameState::k_ETournamentGameState_RadVictory: return "k_ETournamentGameState_RadVictory";
    case ETournamentGameState::k_ETournamentGameState_DireVictory: return "k_ETournamentGameState_DireVictory";
    case ETournamentGameState::k_ETournamentGameState_RadVictoryByForfeit: return "k_ETournamentGameState_RadVictoryByForfeit";
    case ETournamentGameState::k_ETournamentGameState_DireVictoryByForfeit: return "k_ETournamentGameState_DireVictoryByForfeit";
    case ETournamentGameState::k_ETournamentGameState_ServerFailure: return "k_ETournamentGameState_ServerFailure";
    case ETournamentGameState::k_ETournamentGameState_NotNeeded: return "k_ETournamentGameState_NotNeeded";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETournamentNodeState v) noexcept {
    switch (v) {
    case ETournamentNodeState::k_ETournamentNodeState_Unknown: return "k_ETournamentNodeState_Unknown";
    case ETournamentNodeState::k_ETournamentNodeState_Canceled: return "k_ETournamentNodeState_Canceled";
    case ETournamentNodeState::k_ETournamentNodeState_TeamsNotYetAssigned: return "k_ETournamentNodeState_TeamsNotYetAssigned";
    case ETournamentNodeState::k_ETournamentNodeState_InBetweenGames: return "k_ETournamentNodeState_InBetweenGames";
    case ETournamentNodeState::k_ETournamentNodeState_GameInProgress: return "k_ETournamentNodeState_GameInProgress";
    case ETournamentNodeState::k_ETournamentNodeState_A_Won: return "k_ETournamentNodeState_A_Won";
    case ETournamentNodeState::k_ETournamentNodeState_B_Won: return "k_ETournamentNodeState_B_Won";
    case ETournamentNodeState::k_ETournamentNodeState_A_WonByForfeit: return "k_ETournamentNodeState_A_WonByForfeit";
    case ETournamentNodeState::k_ETournamentNodeState_B_WonByForfeit: return "k_ETournamentNodeState_B_WonByForfeit";
    case ETournamentNodeState::k_ETournamentNodeState_A_Bye: return "k_ETournamentNodeState_A_Bye";
    case ETournamentNodeState::k_ETournamentNodeState_A_Abandoned: return "k_ETournamentNodeState_A_Abandoned";
    case ETournamentNodeState::k_ETournamentNodeState_ServerFailure: return "k_ETournamentNodeState_ServerFailure";
    case ETournamentNodeState::k_ETournamentNodeState_A_TimeoutForfeit: return "k_ETournamentNodeState_A_TimeoutForfeit";
    case ETournamentNodeState::k_ETournamentNodeState_A_TimeoutRefund: return "k_ETournamentNodeState_A_TimeoutRefund";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETournamentState v) noexcept {
    switch (v) {
    case ETournamentState::k_ETournamentState_Unknown: return "k_ETournamentState_Unknown";
    case ETournamentState::k_ETournamentState_CanceledByAdmin: return "k_ETournamentState_CanceledByAdmin";
    case ETournamentState::k_ETournamentState_Completed: return "k_ETournamentState_Completed";
    case ETournamentState::k_ETournamentState_Merged: return "k_ETournamentState_Merged";
    case ETournamentState::k_ETournamentState_ServerFailure: return "k_ETournamentState_ServerFailure";
    case ETournamentState::k_ETournamentState_TeamAbandoned: return "k_ETournamentState_TeamAbandoned";
    case ETournamentState::k_ETournamentState_TeamTimeoutForfeit: return "k_ETournamentState_TeamTimeoutForfeit";
    case ETournamentState::k_ETournamentState_TeamTimeoutRefund: return "k_ETournamentState_TeamTimeoutRefund";
    case ETournamentState::k_ETournamentState_ServerFailureGrantedVictory: return "k_ETournamentState_ServerFailureGrantedVictory";
    case ETournamentState::k_ETournamentState_TeamTimeoutGrantedVictory: return "k_ETournamentState_TeamTimeoutGrantedVictory";
    case ETournamentState::k_ETournamentState_InProgress: return "k_ETournamentState_InProgress";
    case ETournamentState::k_ETournamentState_WaitingToMerge: return "k_ETournamentState_WaitingToMerge";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETournamentTeamState v) noexcept {
    switch (v) {
    case ETournamentTeamState::k_ETournamentTeamState_Unknown: return "k_ETournamentTeamState_Unknown";
    case ETournamentTeamState::k_ETournamentTeamState_Node1: return "k_ETournamentTeamState_Node1";
    case ETournamentTeamState::k_ETournamentTeamState_NodeMax: return "k_ETournamentTeamState_NodeMax";
    case ETournamentTeamState::k_ETournamentTeamState_Eliminated: return "k_ETournamentTeamState_Eliminated";
    case ETournamentTeamState::k_ETournamentTeamState_Forfeited: return "k_ETournamentTeamState_Forfeited";
    case ETournamentTeamState::k_ETournamentTeamState_Finished1st: return "k_ETournamentTeamState_Finished1st";
    case ETournamentTeamState::k_ETournamentTeamState_Finished2nd: return "k_ETournamentTeamState_Finished2nd";
    case ETournamentTeamState::k_ETournamentTeamState_Finished3rd: return "k_ETournamentTeamState_Finished3rd";
    case ETournamentTeamState::k_ETournamentTeamState_Finished4th: return "k_ETournamentTeamState_Finished4th";
    case ETournamentTeamState::k_ETournamentTeamState_Finished5th: return "k_ETournamentTeamState_Finished5th";
    case ETournamentTeamState::k_ETournamentTeamState_Finished6th: return "k_ETournamentTeamState_Finished6th";
    case ETournamentTeamState::k_ETournamentTeamState_Finished7th: return "k_ETournamentTeamState_Finished7th";
    case ETournamentTeamState::k_ETournamentTeamState_Finished8th: return "k_ETournamentTeamState_Finished8th";
    case ETournamentTeamState::k_ETournamentTeamState_Finished9th: return "k_ETournamentTeamState_Finished9th";
    case ETournamentTeamState::k_ETournamentTeamState_Finished10th: return "k_ETournamentTeamState_Finished10th";
    case ETournamentTeamState::k_ETournamentTeamState_Finished11th: return "k_ETournamentTeamState_Finished11th";
    case ETournamentTeamState::k_ETournamentTeamState_Finished12th: return "k_ETournamentTeamState_Finished12th";
    case ETournamentTeamState::k_ETournamentTeamState_Finished13th: return "k_ETournamentTeamState_Finished13th";
    case ETournamentTeamState::k_ETournamentTeamState_Finished14th: return "k_ETournamentTeamState_Finished14th";
    case ETournamentTeamState::k_ETournamentTeamState_Finished15th: return "k_ETournamentTeamState_Finished15th";
    case ETournamentTeamState::k_ETournamentTeamState_Finished16th: return "k_ETournamentTeamState_Finished16th";
    }
    return std::string_view{};
}
constexpr std::string_view Name(ETournamentTemplate v) noexcept {
    switch (v) {
    case ETournamentTemplate::k_ETournamentTemplate_None: return "k_ETournamentTemplate_None";
    case ETournamentTemplate::k_ETournamentTemplate_AutomatedWin3: return "k_ETournamentTemplate_AutomatedWin3";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EUnderDraftResponse v) noexcept {
    switch (v) {
    case EUnderDraftResponse::k_eInternalError: return "k_eInternalError";
    case EUnderDraftResponse::k_eSuccess: return "k_eSuccess";
    case EUnderDraftResponse::k_eNoGold: return "k_eNoGold";
    case EUnderDraftResponse::k_eInvalidSlot: return "k_eInvalidSlot";
    case EUnderDraftResponse::k_eNoBenchSpace: return "k_eNoBenchSpace";
    case EUnderDraftResponse::k_eNoTickets: return "k_eNoTickets";
    case EUnderDraftResponse::k_eEventNotOwned: return "k_eEventNotOwned";
    case EUnderDraftResponse::k_eInvalidReward: return "k_eInvalidReward";
    case EUnderDraftResponse::k_eHasBigReward: return "k_eHasBigReward";
    case EUnderDraftResponse::k_eNoGCConnection: return "k_eNoGCConnection";
    case EUnderDraftResponse::k_eTooBusy: return "k_eTooBusy";
    case EUnderDraftResponse::k_eCantRollBack: return "k_eCantRollBack";
    }
    return std::string_view{};
}
constexpr std::string_view Name(EWeekendTourneyRichPresenceEvent v) noexcept {
    switch (v) {
    case EWeekendTourneyRichPresenceEvent::k_EWeekendTourneyRichPresenceEvent_None: return "k_EWeekendTourneyRichPresenceEvent_None";
    case EWeekendTourneyRichPresenceEvent::k_EWeekendTourneyRichPresenceEvent_StartedMatch: return "k_EWeekendTourneyRichPresenceEvent_StartedMatch";
    case EWeekendTourneyRichPresenceEvent::k_EWeekendTourneyRichPresenceEvent_WonMatch: return "k_EWeekendTourneyRichPresenceEvent_WonMatch";
    case EWeekendTourneyRichPresenceEvent::k_EWeekendTourneyRichPresenceEvent_Eliminated: return "k_EWeekendTourneyRichPresenceEvent_Eliminated";
    }
    return std::string_view{};
}
constexpr std::string_view Name(NeutralCampStackPullAlarmType_t v) noexcept {
    switch (v) {
    case NeutralCampStackPullAlarmType_t::DOTA_NEUTRAL_CAMP_STACK_PULL_ALARM_TYPE_STACK: return "DOTA_NEUTRAL_CAMP_STACK_PULL_ALARM_TYPE_STACK";
    case NeutralCampStackPullAlarmType_t::DOTA_NEUTRAL_CAMP_STACK_PULL_ALARM_TYPE_PULL: return "DOTA_NEUTRAL_CAMP_STACK_PULL_ALARM_TYPE_PULL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(OrderQueueBehavior_t v) noexcept {
    switch (v) {
    case OrderQueueBehavior_t::DOTA_ORDER_QUEUE_DEFAULT: return "DOTA_ORDER_QUEUE_DEFAULT";
    case OrderQueueBehavior_t::DOTA_ORDER_QUEUE_NEVER: return "DOTA_ORDER_QUEUE_NEVER";
    case OrderQueueBehavior_t::DOTA_ORDER_QUEUE_ALWAYS: return "DOTA_ORDER_QUEUE_ALWAYS";
    }
    return std::string_view{};
}
constexpr std::string_view Name(P2P_Messages v) noexcept {
    switch (v) {
    case P2P_Messages::p2p_TextMessage: return "p2p_TextMessage";
    case P2P_Messages::p2p_Voice: return "p2p_Voice";
    case P2P_Messages::p2p_Ping: return "p2p_Ping";
    case P2P_Messages::p2p_VRAvatarPosition: return "p2p_VRAvatarPosition";
    case P2P_Messages::p2p_WatchSynchronization: return "p2p_WatchSynchronization";
    case P2P_Messages::p2p_FightingGame_GameData: return "p2p_FightingGame_GameData";
    case P2P_Messages::p2p_FightingGame_Connection: return "p2p_FightingGame_Connection";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PlayerOrderIssuer_t v) noexcept {
    switch (v) {
    case PlayerOrderIssuer_t::DOTA_ORDER_ISSUER_SELECTED_UNITS: return "DOTA_ORDER_ISSUER_SELECTED_UNITS";
    case PlayerOrderIssuer_t::DOTA_ORDER_ISSUER_CURRENT_UNIT_ONLY: return "DOTA_ORDER_ISSUER_CURRENT_UNIT_ONLY";
    case PlayerOrderIssuer_t::DOTA_ORDER_ISSUER_HERO_ONLY: return "DOTA_ORDER_ISSUER_HERO_ONLY";
    case PlayerOrderIssuer_t::DOTA_ORDER_ISSUER_PASSED_UNIT_ONLY: return "DOTA_ORDER_ISSUER_PASSED_UNIT_ONLY";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PlayerUltimateStateOrTime_t v) noexcept {
    switch (v) {
    case PlayerUltimateStateOrTime_t::PLAYER_ULTIMATE_STATE_READY: return "PLAYER_ULTIMATE_STATE_READY";
    case PlayerUltimateStateOrTime_t::PLAYER_ULTIMATE_STATE_NO_MANA: return "PLAYER_ULTIMATE_STATE_NO_MANA";
    case PlayerUltimateStateOrTime_t::PLAYER_ULTIMATE_STATE_NOT_LEVELED: return "PLAYER_ULTIMATE_STATE_NOT_LEVELED";
    case PlayerUltimateStateOrTime_t::PLAYER_ULTIMATE_STATE_HIDDEN: return "PLAYER_ULTIMATE_STATE_HIDDEN";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PortraitDisplayMode_t v) noexcept {
    switch (v) {
    case PortraitDisplayMode_t::PORTRAIT_DISPLAY_MODE_INVALID: return "PORTRAIT_DISPLAY_MODE_INVALID";
    case PortraitDisplayMode_t::PORTRAIT_DISPLAY_MODE_LOADOUT: return "PORTRAIT_DISPLAY_MODE_LOADOUT";
    case PortraitDisplayMode_t::PORTRAIT_DISPLAY_MODE_LOADOUT_DIRE: return "PORTRAIT_DISPLAY_MODE_LOADOUT_DIRE";
    case PortraitDisplayMode_t::PORTRAIT_DISPLAY_MODE_LOADOUT_SMALL: return "PORTRAIT_DISPLAY_MODE_LOADOUT_SMALL";
    case PortraitDisplayMode_t::PORTRAIT_DISPLAY_MODE_TREASURE_SMALL: return "PORTRAIT_DISPLAY_MODE_TREASURE_SMALL";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PortraitScale_t v) noexcept {
    switch (v) {
    case PortraitScale_t::PORTRAIT_SCALE_INVALID: return "PORTRAIT_SCALE_INVALID";
    case PortraitScale_t::PORTRAIT_SCALE_LOADOUT: return "PORTRAIT_SCALE_LOADOUT";
    case PortraitScale_t::PORTRAIT_SCALE_ALTERNATE_LOADOUT: return "PORTRAIT_SCALE_ALTERNATE_LOADOUT";
    case PortraitScale_t::PORTRAIT_SCALE_WORLD: return "PORTRAIT_SCALE_WORLD";
    case PortraitScale_t::PORTRAIT_SCALE_SPECTATOR_LOADOUT: return "PORTRAIT_SCALE_SPECTATOR_LOADOUT";
    case PortraitScale_t::PORTRAIT_SCALE_VERSUS_LOADOUT: return "PORTRAIT_SCALE_VERSUS_LOADOUT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(PortraitUnitDirection_t v) noexcept {
    switch (v) {
    case PortraitUnitDirection_t::PORTRAIT_UNIT_DIRECTION_INVALID: return "PORTRAIT_UNIT_DIRECTION_INVALID";
    case PortraitUnitDirection_t::PORTRAIT_UNIT_DIRECTION_FORWARD: return "PORTRAIT_UNIT_DIRECTION_FORWARD";
    case PortraitUnitDirection_t::PORTRAIT_UNIT_DIRECTION_BACKWARD: return "PORTRAIT_UNIT_DIRECTION_BACKWARD";
    }
    return std::string_view{};
}
constexpr std::string_view Name(StartupBehavior_t v) noexcept {
    switch (v) {
    case StartupBehavior_t::UNIT_STARTUP_BEHAVIOR_DEFAULT: return "UNIT_STARTUP_BEHAVIOR_DEFAULT";
    case StartupBehavior_t::UNIT_STARTUP_BEHAVIOR_TAUNT: return "UNIT_STARTUP_BEHAVIOR_TAUNT";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SteamUGCMatchingUGCType v) noexcept {
    switch (v) {
    case SteamUGCMatchingUGCType::Items: return "Items";
    case SteamUGCMatchingUGCType::Items_Mtx: return "Items_Mtx";
    case SteamUGCMatchingUGCType::Items_ReadyToUse: return "Items_ReadyToUse";
    case SteamUGCMatchingUGCType::Collections: return "Collections";
    case SteamUGCMatchingUGCType::Artwork: return "Artwork";
    case SteamUGCMatchingUGCType::Videos: return "Videos";
    case SteamUGCMatchingUGCType::Screenshots: return "Screenshots";
    case SteamUGCMatchingUGCType::AllGuides: return "AllGuides";
    case SteamUGCMatchingUGCType::WebGuides: return "WebGuides";
    case SteamUGCMatchingUGCType::IntegratedGuides: return "IntegratedGuides";
    case SteamUGCMatchingUGCType::UsableInGame: return "UsableInGame";
    case SteamUGCMatchingUGCType::ControllerBindings: return "ControllerBindings";
    case SteamUGCMatchingUGCType::GameManagedItems: return "GameManagedItems";
    case SteamUGCMatchingUGCType::All: return "All";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SteamUGCQuery v) noexcept {
    switch (v) {
    case SteamUGCQuery::RankedByVote: return "RankedByVote";
    case SteamUGCQuery::RankedByPublicationDate: return "RankedByPublicationDate";
    case SteamUGCQuery::AcceptedForGameRankedByAcceptanceDate: return "AcceptedForGameRankedByAcceptanceDate";
    case SteamUGCQuery::RankedByTrend: return "RankedByTrend";
    case SteamUGCQuery::FavoritedByFriendsRankedByPublicationDate: return "FavoritedByFriendsRankedByPublicationDate";
    case SteamUGCQuery::CreatedByFriendsRankedByPublicationDate: return "CreatedByFriendsRankedByPublicationDate";
    case SteamUGCQuery::RankedByNumTimesReported: return "RankedByNumTimesReported";
    case SteamUGCQuery::CreatedByFollowedUsersRankedByPublicationDate: return "CreatedByFollowedUsersRankedByPublicationDate";
    case SteamUGCQuery::NotYetRated: return "NotYetRated";
    case SteamUGCQuery::RankedByTotalVotesAsc: return "RankedByTotalVotesAsc";
    case SteamUGCQuery::RankedByVotesUp: return "RankedByVotesUp";
    case SteamUGCQuery::RankedByTextSearch: return "RankedByTextSearch";
    case SteamUGCQuery::RankedByTotalUniqueSubscriptions: return "RankedByTotalUniqueSubscriptions";
    case SteamUGCQuery::RankedByPlaytimeTrend: return "RankedByPlaytimeTrend";
    case SteamUGCQuery::RankedByTotalPlaytime: return "RankedByTotalPlaytime";
    case SteamUGCQuery::RankedByAveragePlaytimeTrend: return "RankedByAveragePlaytimeTrend";
    case SteamUGCQuery::RankedByLifetimeAveragePlaytime: return "RankedByLifetimeAveragePlaytime";
    case SteamUGCQuery::RankedByPlaytimeSessionsTrend: return "RankedByPlaytimeSessionsTrend";
    case SteamUGCQuery::RankedByLifetimePlaytimeSessions: return "RankedByLifetimePlaytimeSessions";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SteamUniverse v) noexcept {
    switch (v) {
    case SteamUniverse::Invalid: return "Invalid";
    case SteamUniverse::Internal: return "Internal";
    case SteamUniverse::Dev: return "Dev";
    case SteamUniverse::Beta: return "Beta";
    case SteamUniverse::Public: return "Public";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SurvivorsAttackIndicatorShape_t v) noexcept {
    switch (v) {
    case SurvivorsAttackIndicatorShape_t::k_eSurvivorsShape_Undefined: return "k_eSurvivorsShape_Undefined";
    case SurvivorsAttackIndicatorShape_t::k_eSurvivorsShape_Circle: return "k_eSurvivorsShape_Circle";
    case SurvivorsAttackIndicatorShape_t::k_eSurvivorsShape_Rectangle: return "k_eSurvivorsShape_Rectangle";
    }
    return std::string_view{};
}
constexpr std::string_view Name(SurvivorsAttributeType_t v) noexcept {
    switch (v) {
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_Invalid: return "k_eSurvivorsAttribute_Invalid";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_MaxHP: return "k_eSurvivorsAttribute_MaxHP";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_HPRegen: return "k_eSurvivorsAttribute_HPRegen";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_LifeSteal: return "k_eSurvivorsAttribute_LifeSteal";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_Damage: return "k_eSurvivorsAttribute_Damage";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_DamageMultiplier: return "k_eSurvivorsAttribute_DamageMultiplier";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_Damage_Physical: return "k_eSurvivorsAttribute_Damage_Physical";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_DamageMultiplier_Physical: return "k_eSurvivorsAttribute_DamageMultiplier_Physical";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_Damage_Magical: return "k_eSurvivorsAttribute_Damage_Magical";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_DamageMultiplier_Magical: return "k_eSurvivorsAttribute_DamageMultiplier_Magical";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_CriticalStrike_Physical_Chance: return "k_eSurvivorsAttribute_CriticalStrike_Physical_Chance";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_CriticalStrike_Physical_DamageMultiplier: return "k_eSurvivorsAttribute_CriticalStrike_Physical_DamageMultiplier";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_MovementSpeed: return "k_eSurvivorsAttribute_MovementSpeed";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_Cooldown: return "k_eSurvivorsAttribute_Cooldown";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_CooldownReductionMultiplier: return "k_eSurvivorsAttribute_CooldownReductionMultiplier";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_Range: return "k_eSurvivorsAttribute_Range";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_Armor: return "k_eSurvivorsAttribute_Armor";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_DamageReflection: return "k_eSurvivorsAttribute_DamageReflection";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_Dodge: return "k_eSurvivorsAttribute_Dodge";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_ExpMultiplier: return "k_eSurvivorsAttribute_ExpMultiplier";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_PickupRadius: return "k_eSurvivorsAttribute_PickupRadius";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_Luck: return "k_eSurvivorsAttribute_Luck";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_Lives: return "k_eSurvivorsAttribute_Lives";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_LimitBreak: return "k_eSurvivorsAttribute_LimitBreak";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_DashSpeed: return "k_eSurvivorsAttribute_DashSpeed";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_DashDuration: return "k_eSurvivorsAttribute_DashDuration";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_DashCooldown: return "k_eSurvivorsAttribute_DashCooldown";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_NumDashes: return "k_eSurvivorsAttribute_NumDashes";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_TargetCount: return "k_eSurvivorsAttribute_TargetCount";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_StunDuration: return "k_eSurvivorsAttribute_StunDuration";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_ProjectileRadius: return "k_eSurvivorsAttribute_ProjectileRadius";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_ProjectileBounces: return "k_eSurvivorsAttribute_ProjectileBounces";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_AoEIncrease: return "k_eSurvivorsAttribute_AoEIncrease";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_KnockbackDistance: return "k_eSurvivorsAttribute_KnockbackDistance";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_FreezeDuration: return "k_eSurvivorsAttribute_FreezeDuration";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_VulnerabilityDuration: return "k_eSurvivorsAttribute_VulnerabilityDuration";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_VulnerabilityDamagePercent: return "k_eSurvivorsAttribute_VulnerabilityDamagePercent";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_VulnerabilityStunOnHitDuration: return "k_eSurvivorsAttribute_VulnerabilityStunOnHitDuration";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_ModifierDamagePerTick: return "k_eSurvivorsAttribute_ModifierDamagePerTick";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_ProjectileSpeed: return "k_eSurvivorsAttribute_ProjectileSpeed";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_ProjectileAttackInterval: return "k_eSurvivorsAttribute_ProjectileAttackInterval";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_Width: return "k_eSurvivorsAttribute_Width";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_Length: return "k_eSurvivorsAttribute_Length";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_Radius: return "k_eSurvivorsAttribute_Radius";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_InitialTickDelay: return "k_eSurvivorsAttribute_InitialTickDelay";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_DamageTicks: return "k_eSurvivorsAttribute_DamageTicks";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_TimeBetweenTicks: return "k_eSurvivorsAttribute_TimeBetweenTicks";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_LifeTime: return "k_eSurvivorsAttribute_LifeTime";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_ArmingTime: return "k_eSurvivorsAttribute_ArmingTime";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_TriggerTime: return "k_eSurvivorsAttribute_TriggerTime";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_MaxRerolls: return "k_eSurvivorsAttribute_MaxRerolls";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_ProjectileHitCount: return "k_eSurvivorsAttribute_ProjectileHitCount";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_ProjectileHorizontalOffset: return "k_eSurvivorsAttribute_ProjectileHorizontalOffset";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_SplashDamagePercentage: return "k_eSurvivorsAttribute_SplashDamagePercentage";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_Directions: return "k_eSurvivorsAttribute_Directions";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_Duration: return "k_eSurvivorsAttribute_Duration";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_DurationExtension: return "k_eSurvivorsAttribute_DurationExtension";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_StampedeMovementSpeed: return "k_eSurvivorsAttribute_StampedeMovementSpeed";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_ActiveAbilitySlots: return "k_eSurvivorsAttribute_ActiveAbilitySlots";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_KnockbackDistanceMultiplier: return "k_eSurvivorsAttribute_KnockbackDistanceMultiplier";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_FreezeSplashRadius: return "k_eSurvivorsAttribute_FreezeSplashRadius";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_CriticalStrike_Projectile_Chance: return "k_eSurvivorsAttribute_CriticalStrike_Projectile_Chance";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_CriticalStrike_Projectile_DamageMultiplier: return "k_eSurvivorsAttribute_CriticalStrike_Projectile_DamageMultiplier";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_Projectile_BonusMagicDamage: return "k_eSurvivorsAttribute_Projectile_BonusMagicDamage";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_MagicDamageWeakensPhysicalDamageResistance_Duration: return "k_eSurvivorsAttribute_MagicDamageWeakensPhysicalDamageResistance_Duration";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_MagicDamageWeakensPhysicalDamageResistance_Percentage: return "k_eSurvivorsAttribute_MagicDamageWeakensPhysicalDamageResistance_Percentage";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_BonusPhysicalDamage: return "k_eSurvivorsAttribute_BonusPhysicalDamage";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_IncomingDamageAmplification: return "k_eSurvivorsAttribute_IncomingDamageAmplification";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_IncomingDamageAmplificationDuration: return "k_eSurvivorsAttribute_IncomingDamageAmplificationDuration";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_FreezeStrength: return "k_eSurvivorsAttribute_FreezeStrength";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_ProjectileDamagePercent: return "k_eSurvivorsAttribute_ProjectileDamagePercent";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_ProjectileAttack: return "k_eSurvivorsAttribute_ProjectileAttack";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_DurationEffect: return "k_eSurvivorsAttribute_DurationEffect";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_SlowStrength: return "k_eSurvivorsAttribute_SlowStrength";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_SlowDuration: return "k_eSurvivorsAttribute_SlowDuration";
    case SurvivorsAttributeType_t::k_eSurvivorsAttribute_Count: return "k_eSurvivorsAttribute_Count";
    }
    return std::string_view{};
}
constexpr std::string_view Name(VisualNovelDialogueLineType_t v) noexcept {
    switch (v) {
    case VisualNovelDialogueLineType_t::k_eVisualNovelDialogueLineType_Invalid: return "k_eVisualNovelDialogueLineType_Invalid";
    case VisualNovelDialogueLineType_t::k_eVisualNovelDialogueLineType_Text: return "k_eVisualNovelDialogueLineType_Text";
    case VisualNovelDialogueLineType_t::k_eVisualNovelDialogueLineType_PopupText: return "k_eVisualNovelDialogueLineType_PopupText";
    case VisualNovelDialogueLineType_t::k_eVisualNovelDialogueLineType_Comic: return "k_eVisualNovelDialogueLineType_Comic";
    case VisualNovelDialogueLineType_t::k_eVisualNovelDialogueLineType_ExternalComic: return "k_eVisualNovelDialogueLineType_ExternalComic";
    case VisualNovelDialogueLineType_t::k_eVisualNovelDialogueLineType_Video: return "k_eVisualNovelDialogueLineType_Video";
    case VisualNovelDialogueLineType_t::k_eVisualNovelDialogueLineType_PopupImage: return "k_eVisualNovelDialogueLineType_PopupImage";
    case VisualNovelDialogueLineType_t::k_eVisualNovelDialogueLineType_ConditionalIf: return "k_eVisualNovelDialogueLineType_ConditionalIf";
    case VisualNovelDialogueLineType_t::k_eVisualNovelDialogueLineType_ConditionalElse: return "k_eVisualNovelDialogueLineType_ConditionalElse";
    case VisualNovelDialogueLineType_t::k_eVisualNovelDialogueLineType_ActionSwipe: return "k_eVisualNovelDialogueLineType_ActionSwipe";
    case VisualNovelDialogueLineType_t::k_eVisualNovelDialogueLineType_MotionComic: return "k_eVisualNovelDialogueLineType_MotionComic";
    case VisualNovelDialogueLineType_t::k_eVisualNovelDialogueLineType_PortraitSwap: return "k_eVisualNovelDialogueLineType_PortraitSwap";
    }
    return std::string_view{};
}

} // namespace dota::schema_enum::client
