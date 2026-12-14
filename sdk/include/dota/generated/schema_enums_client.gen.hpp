#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates - schema enums (client).

#include <cstdint>

namespace dota::schema_enum::client {

enum class C_BaseCombatCharacter_WaterWakeMode_t : uint32_t {
    WATER_WAKE_NONE = 0,
    WATER_WAKE_IDLE = 1,
    WATER_WAKE_WALKING = 2,
    WATER_WAKE_RUNNING = 3,
    WATER_WAKE_WATER_OVERHEAD = 4,
};
inline constexpr size_t kC_BaseCombatCharacter_WaterWakeMode_tMemberCount = 5;
static_assert(sizeof(C_BaseCombatCharacter_WaterWakeMode_t) == sizeof(uint32_t), "C_BaseCombatCharacter_WaterWakeMode_t width");

enum class DOTAKeybindCommand_t : uint32_t {
    DOTA_KEYBIND_NONE = 0,
    DOTA_KEYBIND_FIRST = 1,
    DOTA_KEYBIND_CAMERA_UP = 1,
    DOTA_KEYBIND_CAMERA_DOWN = 2,
    DOTA_KEYBIND_CAMERA_LEFT = 3,
    DOTA_KEYBIND_CAMERA_RIGHT = 4,
    DOTA_KEYBIND_CAMERA_GRIP = 5,
    DOTA_KEYBIND_CAMERA_YAW_GRIP = 6,
    DOTA_KEYBIND_CAMERA_SAVED_POSITION_1 = 7,
    DOTA_KEYBIND_CAMERA_SAVED_POSITION_2 = 8,
    DOTA_KEYBIND_CAMERA_SAVED_POSITION_3 = 9,
    DOTA_KEYBIND_CAMERA_SAVED_POSITION_4 = 10,
    DOTA_KEYBIND_CAMERA_SAVED_POSITION_5 = 11,
    DOTA_KEYBIND_CAMERA_SAVED_POSITION_6 = 12,
    DOTA_KEYBIND_CAMERA_SAVED_POSITION_7 = 13,
    DOTA_KEYBIND_CAMERA_SAVED_POSITION_8 = 14,
    DOTA_KEYBIND_CAMERA_SAVED_POSITION_9 = 15,
    DOTA_KEYBIND_CAMERA_SAVED_POSITION_10 = 16,
    DOTA_KEYBIND_HERO_ATTACK = 17,
    DOTA_KEYBIND_HERO_MOVE = 18,
    DOTA_KEYBIND_HERO_MOVE_DIRECTION = 19,
    DOTA_KEYBIND_PATROL = 20,
    DOTA_KEYBIND_HERO_STOP = 21,
    DOTA_KEYBIND_HERO_HOLD = 22,
    DOTA_KEYBIND_HERO_SELECT = 23,
    DOTA_KEYBIND_COURIER_SELECT = 24,
    DOTA_KEYBIND_COURIER_DELIVER = 25,
    DOTA_KEYBIND_COURIER_BURST = 26,
    DOTA_KEYBIND_COURIER_SHIELD = 27,
    DOTA_KEYBIND_PAUSE = 28,
    DOTA_SELECT_ALL = 29,
    DOTA_SELECT_ALL_OTHERS = 30,
    DOTA_RECENT_EVENT = 31,
    DOTA_KEYBIND_CHAT_TEAM = 32,
    DOTA_KEYBIND_CHAT_GLOBAL = 33,
    DOTA_KEYBIND_CHAT_TEAM2 = 34,
    DOTA_KEYBIND_CHAT_GLOBAL2 = 35,
    DOTA_KEYBIND_CHAT_VOICE_PARTY = 36,
    DOTA_KEYBIND_CHAT_VOICE_TEAM = 37,
    DOTA_KEYBIND_CHAT_WHEEL = 38,
    DOTA_KEYBIND_CHAT_WHEEL2 = 39,
    DOTA_KEYBIND_CHAT_WHEEL_CARE = 40,
    DOTA_KEYBIND_CHAT_WHEEL_BACK = 41,
    DOTA_KEYBIND_CHAT_WHEEL_NEED_WARDS = 42,
    DOTA_KEYBIND_CHAT_WHEEL_STUN = 43,
    DOTA_KEYBIND_CHAT_WHEEL_HELP = 44,
    DOTA_KEYBIND_CHAT_WHEEL_GET_PUSH = 45,
    DOTA_KEYBIND_CHAT_WHEEL_GOOD_JOB = 46,
    DOTA_KEYBIND_CHAT_WHEEL_MISSING = 47,
    DOTA_KEYBIND_CHAT_WHEEL_MISSING_TOP = 48,
    DOTA_KEYBIND_CHAT_WHEEL_MISSING_MIDDLE = 49,
    DOTA_KEYBIND_CHAT_WHEEL_MISSING_BOTTOM = 50,
    DOTA_KEYBIND_HERO_CHAT_WHEEL = 51,
    DOTA_KEYBIND_SPRAY_WHEEL = 52,
    DOTA_KEYBIND_ABILITY_PRIMARY1 = 53,
    DOTA_KEYBIND_ABILITY_PRIMARY2 = 54,
    DOTA_KEYBIND_ABILITY_PRIMARY3 = 55,
    DOTA_KEYBIND_ABILITY_SECONDARY1 = 56,
    DOTA_KEYBIND_ABILITY_SECONDARY2 = 57,
    DOTA_KEYBIND_ABILITY_ULTIMATE = 58,
    DOTA_KEYBIND_TALENT_UPGRADE_LEFT = 59,
    DOTA_KEYBIND_TALENT_UPGRADE_RIGHT = 60,
    DOTA_KEYBIND_TALENT_UPGRADE_ATTRIBUTE = 61,
    DOTA_KEYBIND_NEUTRAL_ITEM_SELECT1 = 62,
    DOTA_KEYBIND_NEUTRAL_ITEM_SELECT2 = 63,
    DOTA_KEYBIND_NEUTRAL_ITEM_SELECT3 = 64,
    DOTA_KEYBIND_NEUTRAL_ITEM_SELECT4 = 65,
    DOTA_KEYBIND_NEUTRAL_ITEM_SELECT5 = 66,
    DOTA_KEYBIND_ABILITY_PRIMARY1_QUICKCAST = 67,
    DOTA_KEYBIND_ABILITY_PRIMARY2_QUICKCAST = 68,
    DOTA_KEYBIND_ABILITY_PRIMARY3_QUICKCAST = 69,
    DOTA_KEYBIND_ABILITY_SECONDARY1_QUICKCAST = 70,
    DOTA_KEYBIND_ABILITY_SECONDARY2_QUICKCAST = 71,
    DOTA_KEYBIND_ABILITY_ULTIMATE_QUICKCAST = 72,
    DOTA_KEYBIND_ABILITY_PRIMARY1_EXPLICIT_AUTOCAST = 73,
    DOTA_KEYBIND_ABILITY_PRIMARY2_EXPLICIT_AUTOCAST = 74,
    DOTA_KEYBIND_ABILITY_PRIMARY3_EXPLICIT_AUTOCAST = 75,
    DOTA_KEYBIND_ABILITY_SECONDARY1_EXPLICIT_AUTOCAST = 76,
    DOTA_KEYBIND_ABILITY_SECONDARY2_EXPLICIT_AUTOCAST = 77,
    DOTA_KEYBIND_ABILITY_ULTIMATE_EXPLICIT_AUTOCAST = 78,
    DOTA_KEYBIND_ABILITY_PRIMARY1_QUICKCAST_AUTOCAST = 79,
    DOTA_KEYBIND_ABILITY_PRIMARY2_QUICKCAST_AUTOCAST = 80,
    DOTA_KEYBIND_ABILITY_PRIMARY3_QUICKCAST_AUTOCAST = 81,
    DOTA_KEYBIND_ABILITY_SECONDARY1_QUICKCAST_AUTOCAST = 82,
    DOTA_KEYBIND_ABILITY_SECONDARY2_QUICKCAST_AUTOCAST = 83,
    DOTA_KEYBIND_ABILITY_ULTIMATE_QUICKCAST_AUTOCAST = 84,
    DOTA_KEYBIND_ABILITY_PRIMARY1_AUTOMATIC_AUTOCAST = 85,
    DOTA_KEYBIND_ABILITY_PRIMARY2_AUTOMATIC_AUTOCAST = 86,
    DOTA_KEYBIND_ABILITY_PRIMARY3_AUTOMATIC_AUTOCAST = 87,
    DOTA_KEYBIND_ABILITY_SECONDARY1_AUTOMATIC_AUTOCAST = 88,
    DOTA_KEYBIND_ABILITY_SECONDARY2_AUTOMATIC_AUTOCAST = 89,
    DOTA_KEYBIND_ABILITY_ULTIMATE_AUTOMATIC_AUTOCAST = 90,
    DOTA_KEYBIND_INVENTORY1 = 91,
    DOTA_KEYBIND_INVENTORY2 = 92,
    DOTA_KEYBIND_INVENTORY3 = 93,
    DOTA_KEYBIND_INVENTORY4 = 94,
    DOTA_KEYBIND_INVENTORY5 = 95,
    DOTA_KEYBIND_INVENTORY6 = 96,
    DOTA_KEYBIND_INVENTORYTP = 97,
    DOTA_KEYBIND_INVENTORYNEUTRAL = 98,
    DOTA_KEYBIND_INVENTORY1_QUICKCAST = 99,
    DOTA_KEYBIND_INVENTORY2_QUICKCAST = 100,
    DOTA_KEYBIND_INVENTORY3_QUICKCAST = 101,
    DOTA_KEYBIND_INVENTORY4_QUICKCAST = 102,
    DOTA_KEYBIND_INVENTORY5_QUICKCAST = 103,
    DOTA_KEYBIND_INVENTORY6_QUICKCAST = 104,
    DOTA_KEYBIND_INVENTORYTP_QUICKCAST = 105,
    DOTA_KEYBIND_INVENTORYNEUTRAL_QUICKCAST = 106,
    DOTA_KEYBIND_INVENTORY1_AUTOCAST = 107,
    DOTA_KEYBIND_INVENTORY2_AUTOCAST = 108,
    DOTA_KEYBIND_INVENTORY3_AUTOCAST = 109,
    DOTA_KEYBIND_INVENTORY4_AUTOCAST = 110,
    DOTA_KEYBIND_INVENTORY5_AUTOCAST = 111,
    DOTA_KEYBIND_INVENTORY6_AUTOCAST = 112,
    DOTA_KEYBIND_INVENTORYTP_AUTOCAST = 113,
    DOTA_KEYBIND_INVENTORYNEUTRAL_AUTOCAST = 114,
    DOTA_KEYBIND_INVENTORY1_QUICKAUTOCAST = 115,
    DOTA_KEYBIND_INVENTORY2_QUICKAUTOCAST = 116,
    DOTA_KEYBIND_INVENTORY3_QUICKAUTOCAST = 117,
    DOTA_KEYBIND_INVENTORY4_QUICKAUTOCAST = 118,
    DOTA_KEYBIND_INVENTORY5_QUICKAUTOCAST = 119,
    DOTA_KEYBIND_INVENTORY6_QUICKAUTOCAST = 120,
    DOTA_KEYBIND_INVENTORYTP_QUICKAUTOCAST = 121,
    DOTA_KEYBIND_INVENTORYNEUTRAL_QUICKAUTOCAST = 122,
    DOTA_KEYBIND_CONTROL_GROUP1 = 123,
    DOTA_KEYBIND_CONTROL_GROUP2 = 124,
    DOTA_KEYBIND_CONTROL_GROUP3 = 125,
    DOTA_KEYBIND_CONTROL_GROUP4 = 126,
    DOTA_KEYBIND_CONTROL_GROUP5 = 127,
    DOTA_KEYBIND_CONTROL_GROUP6 = 128,
    DOTA_KEYBIND_CONTROL_GROUP7 = 129,
    DOTA_KEYBIND_CONTROL_GROUP8 = 130,
    DOTA_KEYBIND_CONTROL_GROUP9 = 131,
    DOTA_KEYBIND_CONTROL_GROUP10 = 132,
    DOTA_KEYBIND_CONTROL_GROUPCYCLE = 133,
    DOTA_KEYBIND_SELECT_ALLY1 = 134,
    DOTA_KEYBIND_SELECT_ALLY2 = 135,
    DOTA_KEYBIND_SELECT_ALLY3 = 136,
    DOTA_KEYBIND_SELECT_ALLY4 = 137,
    DOTA_KEYBIND_SELECT_ALLY5 = 138,
    DOTA_KEYBIND_SHOP_TOGGLE = 139,
    DOTA_KEYBIND_SCOREBOARD_TOGGLE = 140,
    DOTA_KEYBIND_COMBATLOG_TOGGLE = 141,
    DOTA_KEYBIND_SCREENSHOT = 142,
    DOTA_KEYBIND_ESCAPE = 143,
    DOTA_KEYBIND_CONSOLE = 144,
    DOTA_KEYBIND_DEATH_SUMMARY = 145,
    DOTA_KEYBIND_LEARN_ABILITIES = 146,
    DOTA_KEYBIND_LEARN_STATS = 147,
    DOTA_KEYBIND_ACTIVATE_GLYPH = 148,
    DOTA_KEYBIND_ACTIVATE_RADAR = 149,
    DOTA_KEYBIND_PURCHASE_QUICKBUY = 150,
    DOTA_KEYBIND_PURCHASE_STICKY = 151,
    DOTA_KEYBIND_TOGGLE_BUYBACK_PROTECTION = 152,
    DOTA_KEYBIND_GRAB_STASH_ITEMS = 153,
    DOTA_KEYBIND_TOGGLE_AUTOATTACK = 154,
    DOTA_KEYBIND_TOGGLE_OVERLAYMAP = 155,
    DOTA_KEYBIND_OVERLAYMAP_INPUTKEY = 156,
    DOTA_KEYBIND_FILTER_ENEMY = 157,
    DOTA_KEYBIND_FILTER_ALLY = 158,
    DOTA_KEYBIND_FILTER_HERO = 159,
    DOTA_KEYBIND_FILTER_NONHERO = 160,
    DOTA_KEYBIND_TAUNT = 161,
    DOTA_KEYBIND_SHOP_CONSUMABLES = 162,
    DOTA_KEYBIND_SHOP_ATTRIBUTES = 163,
    DOTA_KEYBIND_SHOP_ARMAMENTS = 164,
    DOTA_KEYBIND_SHOP_ARCANE = 165,
    DOTA_KEYBIND_SHOP_BASICS = 166,
    DOTA_KEYBIND_SHOP_SUPPORT = 167,
    DOTA_KEYBIND_SHOP_CASTER = 168,
    DOTA_KEYBIND_SHOP_WEAPONS = 169,
    DOTA_KEYBIND_SHOP_ARMOR = 170,
    DOTA_KEYBIND_SHOP_ARTIFACTS = 171,
    DOTA_KEYBIND_SHOP_SIDE_PAGE_1 = 172,
    DOTA_KEYBIND_SHOP_SIDE_PAGE_2 = 173,
    DOTA_KEYBIND_SHOP_SECRET = 174,
    DOTA_KEYBIND_SHOP_SEARCHBOX = 175,
    DOTA_KEYBIND_SHOP_SLOT_1 = 176,
    DOTA_KEYBIND_SHOP_SLOT_2 = 177,
    DOTA_KEYBIND_SHOP_SLOT_3 = 178,
    DOTA_KEYBIND_SHOP_SLOT_4 = 179,
    DOTA_KEYBIND_SHOP_SLOT_5 = 180,
    DOTA_KEYBIND_SHOP_SLOT_6 = 181,
    DOTA_KEYBIND_SHOP_SLOT_7 = 182,
    DOTA_KEYBIND_SHOP_SLOT_8 = 183,
    DOTA_KEYBIND_SHOP_SLOT_9 = 184,
    DOTA_KEYBIND_SHOP_SLOT_10 = 185,
    DOTA_KEYBIND_SHOP_SLOT_11 = 186,
    DOTA_KEYBIND_SHOP_SLOT_12 = 187,
    DOTA_KEYBIND_SHOP_SLOT_13 = 188,
    DOTA_KEYBIND_SHOP_SLOT_14 = 189,
    DOTA_KEYBIND_SPEC_CAMERA_UP = 190,
    DOTA_KEYBIND_SPEC_CAMERA_DOWN = 191,
    DOTA_KEYBIND_SPEC_CAMERA_LEFT = 192,
    DOTA_KEYBIND_SPEC_CAMERA_RIGHT = 193,
    DOTA_KEYBIND_SPEC_CAMERA_GRIP = 194,
    DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_1 = 195,
    DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_2 = 196,
    DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_3 = 197,
    DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_4 = 198,
    DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_5 = 199,
    DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_6 = 200,
    DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_7 = 201,
    DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_8 = 202,
    DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_9 = 203,
    DOTA_KEYBIND_SPEC_CAMERA_SAVED_POSITION_10 = 204,
    DOTA_KEYBIND_SPEC_UNIT_SELECT = 205,
    DOTA_KEYBIND_SPEC_HERO_SELECT = 206,
    DOTA_KEYBIND_SPEC_PAUSE = 207,
    DOTA_KEYBIND_SPEC_CHAT = 208,
    DOTA_KEYBIND_SPEC_SCOREBOARD = 209,
    DOTA_KEYBIND_SPEC_INCREASE_REPLAY_SPEED = 210,
    DOTA_KEYBIND_SPEC_DECREASE_REPLAY_SPEED = 211,
    DOTA_KEYBIND_SPEC_STATS_ITEM = 212,
    DOTA_KEYBIND_SPEC_STATS_GOLD = 213,
    DOTA_KEYBIND_SPEC_STATS_XP = 214,
    DOTA_KEYBIND_SPEC_STATS_FANTASY = 215,
    DOTA_KEYBIND_SPEC_STATS_WINCHANCE = 216,
    DOTA_KEYBIND_SPEC_FOW_TOGGLEBOTH = 217,
    DOTA_KEYBIND_SPEC_FOW_TOGGLERADIENT = 218,
    DOTA_KEYBIND_SPEC_FOW_TOGGLEDIRE = 219,
    DOTA_KEYBIND_SPEC_OPEN_BROADCASTER_MENU = 220,
    DOTA_KEYBIND_SPEC_DROPDOWN_KDA = 221,
    DOTA_KEYBIND_SPEC_DROPDOWN_LASTHITS_DENIES = 222,
    DOTA_KEYBIND_SPEC_DROPDOWN_LEVEL = 223,
    DOTA_KEYBIND_SPEC_DROPDOWN_XP_PER_MIN = 224,
    DOTA_KEYBIND_SPEC_DROPDOWN_GOLD = 225,
    DOTA_KEYBIND_SPEC_DROPDOWN_TOTALGOLD = 226,
    DOTA_KEYBIND_SPEC_DROPDOWN_GOLD_PER_MIN = 227,
    DOTA_KEYBIND_SPEC_DROPDOWN_BUYBACK = 228,
    DOTA_KEYBIND_SPEC_DROPDOWN_NETWORTH = 229,
    DOTA_KEYBIND_SPEC_DROPDOWN_FANTASY = 230,
    DOTA_KEYBIND_SPEC_DROPDOWN_SORT = 231,
    DOTA_KEYBIND_SPEC_DROPDOWN_CLOSE = 232,
    DOTA_KEYBIND_SPEC_FOCUS_PLAYER_1 = 233,
    DOTA_KEYBIND_SPEC_FOCUS_PLAYER_2 = 234,
    DOTA_KEYBIND_SPEC_FOCUS_PLAYER_3 = 235,
    DOTA_KEYBIND_SPEC_FOCUS_PLAYER_4 = 236,
    DOTA_KEYBIND_SPEC_FOCUS_PLAYER_5 = 237,
    DOTA_KEYBIND_SPEC_FOCUS_PLAYER_6 = 238,
    DOTA_KEYBIND_SPEC_FOCUS_PLAYER_7 = 239,
    DOTA_KEYBIND_SPEC_FOCUS_PLAYER_8 = 240,
    DOTA_KEYBIND_SPEC_FOCUS_PLAYER_9 = 241,
    DOTA_KEYBIND_SPEC_FOCUS_PLAYER_10 = 242,
    DOTA_KEYBIND_SPEC_COACH_VIEWTOGGLE = 243,
    DOTA_KEYBIND_INSPECTHEROINWORLD = 244,
    DOTA_KEYBIND_CAMERA_ZOOM_IN = 245,
    DOTA_KEYBIND_CAMERA_ZOOM_OUT = 246,
    DOTA_KEYBIND_CONTROL_GROUPCYCLEPREV = 247,
    DOTA_KEYBIND_DOTA_ALT = 248,
    DOTA_KEYBIND_DOTA_ALTERNATIVE_CAST_SWITCH = 249,
    DOTA_KEYBIND_COUNT = 250,
};
inline constexpr size_t kDOTAKeybindCommand_tMemberCount = 252;
static_assert(sizeof(DOTAKeybindCommand_t) == sizeof(uint32_t), "DOTAKeybindCommand_t width");

enum class DOTAKeybindTemplate_t : uint32_t {
    DOTA_KEYBIND_TEMPLATE_ARROW = 0,
    DOTA_KEYBIND_TEMPLATE_WASD = 1,
    DOTA_KEYBIND_TEMPLATE_LEGACY = 2,
    DOTA_KEYBIND_TEMPLATE_MMO = 3,
    DOTA_KEYBIND_TEMPLATE_LOL = 4,
    DOTA_KEYBIND_TEMPLATE_HON = 5,
    DOTA_KEYBIND_TEMPLATE_SMITE = 6,
    DOTA_KEYBIND_TEMPLATE_COUNT = 7,
};
inline constexpr size_t kDOTAKeybindTemplate_tMemberCount = 8;
static_assert(sizeof(DOTAKeybindTemplate_t) == sizeof(uint32_t), "DOTAKeybindTemplate_t width");

enum class DOTA_WatchReplayType : uint32_t {
    DOTA_WATCH_REPLAY_NORMAL = 0,
    DOTA_WATCH_REPLAY_HIGHLIGHTS = 1,
};
inline constexpr size_t kDOTA_WatchReplayTypeMemberCount = 2;
static_assert(sizeof(DOTA_WatchReplayType) == sizeof(uint32_t), "DOTA_WatchReplayType width");

enum class DarkCarnivalRewardVisual_t : int32_t {
    k_eDarkCarnivalRewardVisual_Invalid = -1,
    k_eDarkCarnivalRewardVisual_Coin = 0,
    k_eDarkCarnivalRewardVisual_Tome = 1,
    k_eDarkCarnivalRewardVisual_Chest = 2,
    k_eDarkCarnivalRewardVisual_Chest_Small = 3,
    k_eDarkCarnivalRewardVisual_Encounter = 4,
    k_eDarkCarnivalRewardVisual_CandyBag = 5,
    k_eDarkCarnivalRewardVisual_Emoticon = 6,
    k_eDarkCarnivalRewardVisual_Spray = 7,
    k_eDarkCarnivalRewardVisual_LoadingScreen = 8,
    k_eDarkCarnivalRewardVisual_Oracle = 9,
    k_eDarkCarnivalRewardVisual_HeroItemSet = 10,
    k_eDarkCarnivalRewardVisual_ShowcaseDecoration = 11,
    k_eDarkCarnivalRewardVisual_EconItem = 12,
    k_eDarkCarnivalRewardVisual_Start = 13,
    k_eDarkCarnivalRewardVisual_End = 14,
    k_eDarkCarnivalRewardVisual_Completed = 15,
};
inline constexpr size_t kDarkCarnivalRewardVisual_tMemberCount = 17;
static_assert(sizeof(DarkCarnivalRewardVisual_t) == sizeof(int32_t), "DarkCarnivalRewardVisual_t width");

enum class DotaCustomUIType_t : int32_t {
    DOTA_CUSTOM_UI_TYPE_HUD = 0,
    DOTA_CUSTOM_UI_TYPE_HERO_SELECTION = 1,
    DOTA_CUSTOM_UI_TYPE_PREGAME_STRATEGY = 2,
    DOTA_CUSTOM_UI_TYPE_GAME_INFO = 3,
    DOTA_CUSTOM_UI_TYPE_GAME_SETUP = 4,
    DOTA_CUSTOM_UI_TYPE_FLYOUT_SCOREBOARD = 5,
    DOTA_CUSTOM_UI_TYPE_HUD_TOP_BAR = 6,
    DOTA_CUSTOM_UI_TYPE_END_SCREEN = 7,
    DOTA_CUSTOM_UI_TYPE_COUNT = 8,
    DOTA_CUSTOM_UI_TYPE_INVALID = -1,
};
inline constexpr size_t kDotaCustomUIType_tMemberCount = 10;
static_assert(sizeof(DotaCustomUIType_t) == sizeof(int32_t), "DotaCustomUIType_t width");

enum class EArtyGameObjectType : uint32_t {
    k_eTypeObject = 0,
    k_eTypeShot = 1,
    k_eTypeTrail = 2,
    k_eTypeCannon = 3,
    k_eTypePlayer = 4,
    k_eTypeEnemy = 5,
    k_eTypeFX = 6,
    k_eTypeUI = 7,
};
inline constexpr size_t kEArtyGameObjectTypeMemberCount = 8;
static_assert(sizeof(EArtyGameObjectType) == sizeof(uint32_t), "EArtyGameObjectType width");

enum class EArtyGraphicsType : uint32_t {
    k_eSprite = 0,
    k_eAnimatedSprite = 1,
    k_eProgressBar = 2,
    k_eUnit = 3,
    k_eHero = 4,
    k_eParticle = 5,
};
inline constexpr size_t kEArtyGraphicsTypeMemberCount = 6;
static_assert(sizeof(EArtyGraphicsType) == sizeof(uint32_t), "EArtyGraphicsType width");

enum class EArtyHitboxType : uint32_t {
    k_eAABB = 0,
    k_eCircle = 1,
    k_eLine = 2,
    k_eRay = 3,
};
inline constexpr size_t kEArtyHitboxTypeMemberCount = 4;
static_assert(sizeof(EArtyHitboxType) == sizeof(uint32_t), "EArtyHitboxType width");

enum class EArtyLayer : uint32_t {
    k_eDefault = 1,
    k_eTerrain = 2,
    k_eShots = 4,
    k_eRays = 8,
    k_eFX = 16,
    k_ePhysical = 7,
    k_eFullObjects = 3,
    k_eAllLayers = 4294967295,
};
inline constexpr size_t kEArtyLayerMemberCount = 8;
static_assert(sizeof(EArtyLayer) == sizeof(uint32_t), "EArtyLayer width");

enum class EArtyOrderFlag : uint32_t {
    k_EArtyOrderFlag_None = 0,
    k_EArtyOrderFlag_MoveLeft = 1,
    k_EArtyOrderFlag_MoveRight = 2,
    k_EArtyOrderFlag_AimUp = 4,
    k_EArtyOrderFlag_AimDown = 8,
    k_EArtyOrderFlag_NextWeapon = 16,
    k_EArtyOrderFlag_PrevWeapon = 32,
    k_EArtyOrderFlag_FireStart = 64,
    k_EArtyOrderFlag_FireStop = 128,
    k_EArtyOrderFlag_FineControl = 256,
    k_EArtyOrderFlag_PowerUp = 512,
    k_EArtyOrderFlag_PowerDown = 1024,
    k_EArtyOrderFlag_MoveUp = 2048,
    k_EArtyOrderFlag_MoveDown = 4096,
};
inline constexpr size_t kEArtyOrderFlagMemberCount = 14;
static_assert(sizeof(EArtyOrderFlag) == sizeof(uint32_t), "EArtyOrderFlag width");

enum class EArtyTeam : uint32_t {
    k_eNoTeam = 0,
    k_eYou = 1,
    k_eThem = 2,
    k_eNeutral = 4,
    k_ePlayers = 3,
    k_eAllTeams = 255,
};
inline constexpr size_t kEArtyTeamMemberCount = 6;
static_assert(sizeof(EArtyTeam) == sizeof(uint32_t), "EArtyTeam width");

enum class EBingoAuditAction : uint32_t {
    k_eBingoAuditAction_Invalid = 0,
    k_eBingoAuditAction_DevModifyTokens = 1,
    k_eBingoAuditAction_DevClearInventory = 2,
    k_eBingoAuditAction_DevRerollCard = 3,
    k_eBingoAuditAction_ShuffleCard = 4,
    k_eBingoAuditAction_RerollSquare = 5,
    k_eBingoAuditAction_UpgradeSquare = 6,
    k_eBingoAuditAction_ClaimRow = 7,
    k_eBingoAuditAction_EventActionTokenGrant = 8,
    k_eBingoAuditAction_SupportGrantTokens = 9,
    k_eBingoAuditAction_SupportStatThresholdFixup = 10,
};
inline constexpr size_t kEBingoAuditActionMemberCount = 11;
static_assert(sizeof(EBingoAuditAction) == sizeof(uint32_t), "EBingoAuditAction width");

enum class ECandyShopAuditAction : uint32_t {
    k_ECandyShopAuditAction_Invalid = 0,
    k_ECandyShopAuditAction_SupportModify = 1,
    k_ECandyShopAuditAction_PurchaseReward = 2,
    k_ECandyShopAuditAction_OpenBags = 3,
    k_ECandyShopAuditAction_RerollRewards = 4,
    k_ECandyShopAuditAction_DoVariableExchange = 5,
    k_ECandyShopAuditAction_DoExchange = 6,
    k_ECandyShopAuditAction_DEPRECATED_EventActionGrantInventorySizeIncrease = 7,
    k_ECandyShopAuditAction_EventActionGrantRerollChargesIncrease = 8,
    k_ECandyShopAuditAction_EventActionGrantUpgrade_InventorySize = 100,
    k_ECandyShopAuditAction_EventActionGrantUpgrade_RewardShelf = 101,
    k_ECandyShopAuditAction_EventActionGrantUpgrade_ExtraExchangeRecipe = 102,
};
inline constexpr size_t kECandyShopAuditActionMemberCount = 12;
static_assert(sizeof(ECandyShopAuditAction) == sizeof(uint32_t), "ECandyShopAuditAction width");

enum class ECandyShopRewardOptionType : int32_t {
    k_eCandyShopRewardOptionType_Invalid = -1,
    k_eCandyShopRewardOptionType_SingleItem = 0,
    k_eCandyShopRewardOptionType_LootList = 1,
    k_eCandyShopRewardOptionType_SingleEventAction = 2,
    k_eCandyShopRewardOptionType_EventPoints = 3,
};
inline constexpr size_t kECandyShopRewardOptionTypeMemberCount = 5;
static_assert(sizeof(ECandyShopRewardOptionType) == sizeof(int32_t), "ECandyShopRewardOptionType width");

enum class ECandyShopRewardType : uint32_t {
    k_eCandyShopRewardType_None = 0,
    k_eCandyShopRewardType_Item = 1,
    k_eCandyShopRewardType_EventAction = 2,
    k_eCandyShopRewardType_EventPoints = 3,
};
inline constexpr size_t kECandyShopRewardTypeMemberCount = 4;
static_assert(sizeof(ECandyShopRewardType) == sizeof(uint32_t), "ECandyShopRewardType width");

enum class ECoachTeammateRating : uint32_t {
    k_ECoachTeammateRating_None = 0,
    k_ECoachTeammateRating_Positive = 1,
    k_ECoachTeammateRating_Negative = 2,
    k_ECoachTeammateRating_Abusive = 3,
};
inline constexpr size_t kECoachTeammateRatingMemberCount = 4;
static_assert(sizeof(ECoachTeammateRating) == sizeof(uint32_t), "ECoachTeammateRating width");

enum class EDOTACrateDropHazardType : uint32_t {
    k_eCrateDropHazardType_Invalid = 0,
    k_eCrateDropHazardType_Bomb = 1,
    k_eCrateDropHazardType_Nuke = 2,
    k_eCrateDropHazardType_Goop = 4,
};
inline constexpr size_t kEDOTACrateDropHazardTypeMemberCount = 4;
static_assert(sizeof(EDOTACrateDropHazardType) == sizeof(uint32_t), "EDOTACrateDropHazardType width");

enum class EDOTACrateDropObjectType : uint32_t {
    k_eCrateDropType_Invalid = 0,
    k_eCrateDropType_Object = 1,
    k_eCrateDropType_Droppable = 3,
    k_eCrateDropType_Trigger = 5,
    k_eCrateDropType_Hazard = 11,
    k_eCrateDropType_Platform = 17,
    k_eCrateDropType_TrackLight = 33,
    k_eCrateDropType_Powerup = 67,
};
inline constexpr size_t kEDOTACrateDropObjectTypeMemberCount = 8;
static_assert(sizeof(EDOTACrateDropObjectType) == sizeof(uint32_t), "EDOTACrateDropObjectType width");

enum class EDOTACrateDropPowerupType : uint32_t {
    k_eCrateDropPowerupType_Invalid = 0,
    k_eCrateDropPowerupType_Shield = 1,
    k_eCrateDropPowerupType_Regen = 2,
};
inline constexpr size_t kEDOTACrateDropPowerupTypeMemberCount = 3;
static_assert(sizeof(EDOTACrateDropPowerupType) == sizeof(uint32_t), "EDOTACrateDropPowerupType width");

enum class EDOTADraftTriviaAnswerResult : uint32_t {
    k_EDOTADraftTriviaAnswerResult_Success = 0,
    k_EDOTADraftTriviaAnswerResult_InvalidMatchID = 1,
    k_EDOTADraftTriviaAnswerResult_AlreadyAnswered = 2,
    k_EDOTADraftTriviaAnswerResult_InternalError = 3,
    k_EDOTADraftTriviaAnswerResult_TriviaDisabled = 4,
    k_EDOTADraftTriviaAnswerResult_GCDown = 5,
};
inline constexpr size_t kEDOTADraftTriviaAnswerResultMemberCount = 6;
static_assert(sizeof(EDOTADraftTriviaAnswerResult) == sizeof(uint32_t), "EDOTADraftTriviaAnswerResult width");

enum class EDOTAFightingGameAILevel : int32_t {
    FG_AI_LEVEL_NONE = -1,
    FG_AI_LEVEL_EASY = 0,
    FG_AI_LEVEL_MEDIUM = 1,
    FG_AI_LEVEL_HARD = 2,
};
inline constexpr size_t kEDOTAFightingGameAILevelMemberCount = 4;
static_assert(sizeof(EDOTAFightingGameAILevel) == sizeof(int32_t), "EDOTAFightingGameAILevel width");

enum class EDOTAGroupMergeResult : uint32_t {
    k_EDOTAGroupMergeResult_OK = 0,
    k_EDOTAGroupMergeResult_FAILED_GENERIC = 1,
    k_EDOTAGroupMergeResult_NOT_LEADER = 2,
    k_EDOTAGroupMergeResult_TOO_MANY_PLAYERS = 3,
    k_EDOTAGroupMergeResult_TOO_MANY_COACHES = 4,
    k_EDOTAGroupMergeResult_ENGINE_MISMATCH = 5,
    k_EDOTAGroupMergeResult_NO_SUCH_GROUP = 6,
    k_EDOTAGroupMergeResult_OTHER_GROUP_NOT_OPEN = 7,
    k_EDOTAGroupMergeResult_ALREADY_INVITED = 8,
    k_EDOTAGroupMergeResult_NOT_INVITED = 9,
};
inline constexpr size_t kEDOTAGroupMergeResultMemberCount = 10;
static_assert(sizeof(EDOTAGroupMergeResult) == sizeof(uint32_t), "EDOTAGroupMergeResult width");

enum class EDOTATriviaAnswerResult : uint32_t {
    k_EDOTATriviaAnswerResult_Success = 0,
    k_EDOTATriviaAnswerResult_InvalidQuestion = 1,
    k_EDOTATriviaAnswerResult_InvalidAnswer = 2,
    k_EDOTATriviaAnswerResult_QuestionLocked = 3,
    k_EDOTATriviaAnswerResult_AlreadyAnswered = 4,
    k_EDOTATriviaAnswerResult_TriviaDisabled = 5,
};
inline constexpr size_t kEDOTATriviaAnswerResultMemberCount = 6;
static_assert(sizeof(EDOTATriviaAnswerResult) == sizeof(uint32_t), "EDOTATriviaAnswerResult width");

enum class EFightingGameActionID : int32_t {
    INVALID_ACTION_DEFINITION = -1,
    IDLE_ACTION_DEFINITION = 0,
    BLOCKSTUN_ACTION_DEFINITION = 1,
    HITSTUN_ACTION_DEFINITION = 2,
    KNOCKED_DOWN_ACTION_DEFINITION = 3,
    DASH_ACTION_DEFINITION = 4,
    BACKDASH_ACTION_DEFINITION = 5,
    GUARDBREAK_ACTION_DEFINITION = 6,
    VICTORY_ACTION_DEFINITION = 7,
    DEFEAT_ACTION_DEFINITION = 8,
    JAB_ACTION_DEFINITION = 9,
    JAB_2_ACTION_DEFINITION = 10,
    JAB_3_ACTION_DEFINITION = 11,
    JAB_4_ACTION_DEFINITION = 12,
    CROSS_ACTION_DEFINITION = 13,
    CROSS_2_ACTION_DEFINITION = 14,
    CROSS_3_ACTION_DEFINITION = 15,
    HEAVY_ACTION_DEFINITION = 16,
    SWEEP_ACTION_DEFINITION = 17,
    SWEEP_2_ACTION_DEFINITION = 18,
    KICK_1_ACTION_DEFINITION = 19,
    KICK_2_ACTION_DEFINITION = 20,
    KICK_3_ACTION_DEFINITION = 21,
    FINISHER_ACTION_DEFINITION = 22,
    FINISHER_2_ACTION_DEFINITION = 23,
    PROJECTILE_ACTION_DEFINITION = 24,
    WALRUS_PUNCH_ACTION_DEFINITION = 25,
    SWAP_ACTION_DEFINITION = 26,
    SWAP_RECOVERY_ACTION_DEFINITION = 27,
    QUILLSPRAY_START_ACTION_DEFINITION = 28,
    QUILLSPRAY_2_ACTION_DEFINITION = 29,
    QUILLSPRAY_3_ACTION_DEFINITION = 30,
    QUILLSPRAY_4_ACTION_DEFINITION = 31,
    QUILLSPRAY_FINISH_ACTION_DEFINITION = 32,
    UNLEASH_ACTION_DEFINITION = 33,
    DASH_STRIKE_ACTION_DEFINITION = 34,
    DASH_STRIKE_2_ACTION_DEFINITION = 35,
    STARBREAKER_1_ACTION_DEFINITION = 36,
    STARBREAKER_2_ACTION_DEFINITION = 37,
    STARBREAKER_3_ACTION_DEFINITION = 38,
    LUMINOSITY_ACTION_DEFINITION = 39,
};
inline constexpr size_t kEFightingGameActionIDMemberCount = 41;
static_assert(sizeof(EFightingGameActionID) == sizeof(int32_t), "EFightingGameActionID width");

enum class EFightingGameButtonBit : uint32_t {
    kNONE_BIT = 0,
    kBUTTON_FORWARD_BIT = 1,
    kBUTTON_BACK_BIT = 2,
    kBUTTON_DOWN_BIT = 4,
    kBUTTON_UP_BIT = 8,
    kBUTTON_ATTACK_BIT = 16,
    kBUTTON_SPECIAL_BIT = 32,
};
inline constexpr size_t kEFightingGameButtonBitMemberCount = 7;
static_assert(sizeof(EFightingGameButtonBit) == sizeof(uint32_t), "EFightingGameButtonBit width");

enum class EFightingGameInvulnerabilityFlags : uint32_t {
    FG_INVULNERABILITY_NONE = 0,
    FG_INVULNERABILITY_STRIKE = 1,
    FG_INVULNERABILITY_PROJECTILE = 2,
};
inline constexpr size_t kEFightingGameInvulnerabilityFlagsMemberCount = 3;
static_assert(sizeof(EFightingGameInvulnerabilityFlags) == sizeof(uint32_t), "EFightingGameInvulnerabilityFlags width");

enum class EFishingGameFishCategory : uint32_t {
    k_eFishingGameFishCategory_Invalid = 0,
    k_eFishingGameFishCategory_Trash = 1,
    k_eFishingGameFishCategory_Common = 2,
    k_eFishingGameFishCategory_Uncommon = 3,
    k_eFishingGameFishCategory_Rare = 4,
    k_eFishingGameFishCategory_UltraRare = 5,
};
inline constexpr size_t kEFishingGameFishCategoryMemberCount = 6;
static_assert(sizeof(EFishingGameFishCategory) == sizeof(uint32_t), "EFishingGameFishCategory width");

enum class EFlappySkywrathInputAction : int32_t {
    Jump = 0,
    Dash = 1,
    Dive = 2,
    Glide = 3,
    COUNT = 4,
    None = -1,
};
inline constexpr size_t kEFlappySkywrathInputActionMemberCount = 6;
static_assert(sizeof(EFlappySkywrathInputAction) == sizeof(int32_t), "EFlappySkywrathInputAction width");

enum class EGCEventClientMessages : uint32_t {
    k_EMsgClientToGCGetEventPoints = 15000,
    k_EMsgClientToGCGetEventPointsResponse = 15001,
    k_EMsgGCToClientEventPointsUpdated = 15002,
    k_EMsgClientToGCDevGrantEventPoints = 15003,
    k_EMsgClientToGCDevGrantEventPointsResponse = 15004,
    k_EMsgClientToGCDevReloadEventSchema = 15005,
    k_EMsgClientToGCDevReloadEventSchemaResponse = 15006,
    k_EMsgClientToGCDevResetEventState = 15007,
    k_EMsgClientToGCDevResetEventStateResponse = 15008,
    k_EMsgClientToGCDevGrantEventAction = 15009,
    k_EMsgClientToGCDevGrantEventActionResponse = 15010,
    k_EMsgClientToGCDevResetEventActions = 15011,
    k_EMsgClientToGCDevResetEventActionsResponse = 15012,
    k_EMsgClientToGCClaimEventAction = 15020,
    k_EMsgClientToGCClaimEventActionResponse = 15021,
    k_EMsgClientToGCGetPeriodicResource = 15100,
    k_EMsgClientToGCGetPeriodicResourceResponse = 15101,
    k_EMsgGCToClientPeriodicResourceUpdated = 15102,
};
inline constexpr size_t kEGCEventClientMessagesMemberCount = 18;
static_assert(sizeof(EGCEventClientMessages) == sizeof(uint32_t), "EGCEventClientMessages width");

enum class EGuildAuditAction : uint32_t {
    k_EGuildAuditAction_Invalid = 0,
    k_EGuildAuditAction_GuildCreated = 1,
    k_EGuildAuditAction_GuildLanguageChanged = 2,
    k_EGuildAuditAction_GuildFlagsChanged = 3,
    k_EGuildAuditAction_GuildMemberJoined = 5,
    k_EGuildAuditAction_GuildMemberLeft = 6,
    k_EGuildAuditAction_GuildMemberKicked = 7,
    k_EGuildAuditAction_GuildMemberRoleChanged = 8,
    k_EGuildAuditAction_GuildLogoChanged = 9,
    k_EGuildAuditAction_GuildRegionChanged = 10,
    k_EGuildAuditAction_GuildDescriptionChanged = 11,
    k_EGuildAuditAction_GuildPrimaryColorChanged = 12,
    k_EGuildAuditAction_GuildSecondaryColorChanged = 13,
    k_EGuildAuditAction_GuildPatternChanged = 14,
    k_EGuildAuditAction_AdminClearedLogo = 15,
    k_EGuildAuditAction_GuildRequiredRankChanged = 16,
    k_EGuildAuditAction_GuildMotDChanged = 18,
    k_EGuildAuditAction_AdminResetName = 19,
    k_EGuildAuditAction_AdminResetTag = 20,
    k_EGuildAuditAction_AdminLock = 21,
    k_EGuildAuditAction_GuildNameChanged = 22,
    k_EGuildAuditAction_GuildTagChanged = 23,
    k_EGuildAuditAction_AdminPermitted = 24,
    k_EGuildAuditAction_AdminBlocked = 25,
    k_EGuildAuditAction_AdminBannedUser = 26,
    k_EGuildAuditAction_AdminExonerated = 27,
};
inline constexpr size_t kEGuildAuditActionMemberCount = 26;
static_assert(sizeof(EGuildAuditAction) == sizeof(uint32_t), "EGuildAuditAction width");

enum class EGuildChatType : uint32_t {
    k_EGuildChatType_Unspecified = 0,
    k_EGuildChatType_SteamChatGroup = 1,
    k_EGuildChatType_GC = 2,
};
inline constexpr size_t kEGuildChatTypeMemberCount = 3;
static_assert(sizeof(EGuildChatType) == sizeof(uint32_t), "EGuildChatType width");

enum class EGuildEventAuditAction : uint32_t {
    k_EGuildEventAuditAction_Invalid = 0,
    k_EGuildEventAuditAction_DevGrant = 1,
    k_EGuildEventAuditAction_CompleteContract = 2,
    k_EGuildEventAuditAction_CompleteChallenge = 3,
    k_EGuildEventAuditAction_CompleteMatch_Winner = 4,
    k_EGuildEventAuditAction_ChallengeProgress = 5,
    k_EGuildEventAuditAction_CompleteMatch_Loser = 6,
    k_EGuildEventAuditAction_WeeklyLeaderboard = 7,
    k_EGuildEventAuditAction_ManualGrant = 8,
};
inline constexpr size_t kEGuildEventAuditActionMemberCount = 9;
static_assert(sizeof(EGuildEventAuditAction) == sizeof(uint32_t), "EGuildEventAuditAction width");

enum class EHeroSelectionText : int32_t {
    k_EHeroSelectionText_Invalid = -1,
    k_EHeroSelectionText_None = 0,
    k_EHeroSelectionText_ChooseHero = 1,
    k_EHeroSelectionText_AllDraft_Planning_YouFirst = 2,
    k_EHeroSelectionText_AllDraft_Planning_TheyFirst = 3,
    k_EHeroSelectionText_AllDraft_Banning = 4,
    k_EHeroSelectionText_AllDraft_Ban_Waiting = 5,
    k_EHeroSelectionText_AllDraft_PickTwo = 6,
    k_EHeroSelectionText_AllDraft_PickOneMore = 7,
    k_EHeroSelectionText_AllDraft_PickOne = 8,
    k_EHeroSelectionText_AllDraft_WaitingRadiant = 9,
    k_EHeroSelectionText_AllDraft_WaitingDire = 10,
    k_EHeroSelectionText_AllDraft_TeammateRandomed = 11,
    k_EHeroSelectionText_AllDraft_YouPicking_LosingGold = 12,
    k_EHeroSelectionText_AllDraft_TheyPicking_LosingGold = 13,
    k_EHeroSelectionText_CaptainsMode_ChooseCaptain = 14,
    k_EHeroSelectionText_CaptainsMode_WaitingForChooseCaptain = 15,
    k_EHeroSelectionText_CaptainsMode_YouSelect = 16,
    k_EHeroSelectionText_CaptainsMode_TheySelect = 17,
    k_EHeroSelectionText_CaptainsMode_YouBan = 18,
    k_EHeroSelectionText_CaptainsMode_TheyBan = 19,
    k_EHeroSelectionText_RandomDraft_HeroReview = 20,
    k_EHeroSelectionText_RandomDraft_RoundDisplay = 21,
    k_EHeroSelectionText_RandomDraft_Waiting = 22,
    k_EHeroSelectionText_EventGame_BanPhase = 23,
};
inline constexpr size_t kEHeroSelectionTextMemberCount = 25;
static_assert(sizeof(EHeroSelectionText) == sizeof(int32_t), "EHeroSelectionText width");

enum class EItemEditorReservationResult : uint32_t {
    k_EItemEditorReservationResult_OK = 1,
    k_EItemEditorReservationResult_AlreadyExists = 2,
    k_EItemEditorReservationResult_Reserved = 3,
    k_EItemEditorReservationResult_TimedOut = 4,
};
inline constexpr size_t kEItemEditorReservationResultMemberCount = 4;
static_assert(sizeof(EItemEditorReservationResult) == sizeof(uint32_t), "EItemEditorReservationResult width");

enum class ELockpickingStageMode : uint32_t {
    INVALID = 0,
    TIME_ATTACK = 1,
};
inline constexpr size_t kELockpickingStageModeMemberCount = 2;
static_assert(sizeof(ELockpickingStageMode) == sizeof(uint32_t), "ELockpickingStageMode width");

enum class EMatch3LevelFlags : uint32_t {
    k_eMatch3LevelFlag_None = 0,
    k_eMatch3LevelFlag_Boss = 1,
    k_eMatch3LevelFlag_Friendly = 2,
};
inline constexpr size_t kEMatch3LevelFlagsMemberCount = 3;
static_assert(sizeof(EMatch3LevelFlags) == sizeof(uint32_t), "EMatch3LevelFlags width");

enum class ENewSettingsBadge : uint32_t {
    eNewSettingsBadge_New = 0,
    eNewSettingsBadge_Updated = 1,
};
inline constexpr size_t kENewSettingsBadgeMemberCount = 2;
static_assert(sizeof(ENewSettingsBadge) == sizeof(uint32_t), "ENewSettingsBadge width");

enum class EOverworldCharacterVisibility : uint32_t {
    CompleteNode = 1,
    ActiveNode = 2,
    LockedNode = 4,
    AlwaysVisible = 8,
};
inline constexpr size_t kEOverworldCharacterVisibilityMemberCount = 4;
static_assert(sizeof(EOverworldCharacterVisibility) == sizeof(uint32_t), "EOverworldCharacterVisibility width");

enum class EOverworldEncounterRewardStyle : uint32_t {
    k_eOverworldEncounterRewardStyle_Invalid = 0,
    k_eOverworldEncounterRewardStyle_Choice = 1,
    k_eOverworldEncounterRewardStyle_Random = 2,
    k_eOverworldEncounterRewardStyle_HighScore = 3,
    k_eOverworldEncounterRewardStyle_ClaimCredits = 4,
    k_eOverworldEncounterRewardStyle_Quest = 5,
    k_eOverworldEncounterRewardStyle_ClaimCreditsRange = 6,
    k_eOverworldEncounterRewardStyle_Custom = 10,
    k_eOverworldEncounterRewardStyle_RepeatableChoice = 11,
};
inline constexpr size_t kEOverworldEncounterRewardStyleMemberCount = 9;
static_assert(sizeof(EOverworldEncounterRewardStyle) == sizeof(uint32_t), "EOverworldEncounterRewardStyle width");

enum class EOverworldFortuneModifier : uint32_t {
    k_eOverworldFortuneModifier_Invalid = 0,
    k_eOverworldFortuneModifier_NoModifier = 1,
    k_eOverworldFortuneModifier_DoubleReward = 2,
    k_eOverworldFortuneModifier_OneAttempt = 3,
    k_eOverworldFortuneModifier_ReceiveAdditionalRandomToken = 4,
    k_eOverworldFortuneModifier_RerollFortune = 5,
    k_eOverworldFortuneModifier_ImmediatelyReceiveReward = 6,
    k_eOverworldFortuneModifier_EarnRewardTwice = 7,
};
inline constexpr size_t kEOverworldFortuneModifierMemberCount = 8;
static_assert(sizeof(EOverworldFortuneModifier) == sizeof(uint32_t), "EOverworldFortuneModifier width");

enum class EOverworldFortuneRequirement : uint32_t {
    k_eOverworldFortuneRequirement_Invalid = 0,
    k_eOverworldFortuneRequirement_WinGame = 1,
    k_eOverworldFortuneRequirement_WinGameStrengthHero = 2,
    k_eOverworldFortuneRequirement_WinGameIntelligenceHero = 3,
    k_eOverworldFortuneRequirement_WinGameAgilityHero = 4,
    k_eOverworldFortuneRequirement_WinGameUniversalHero = 5,
    k_eOverworldFortuneRequirement_KillRoshan = 6,
    k_eOverworldFortuneRequirement_KillTormentor = 7,
    k_eOverworldFortuneRequirement_WinGameWithScepterShard = 8,
    k_eOverworldFortuneRequirement_GetMultipleKills = 9,
    k_eOverworldFortuneRequirement_Top3Networth = 10,
};
inline constexpr size_t kEOverworldFortuneRequirementMemberCount = 11;
static_assert(sizeof(EOverworldFortuneRequirement) == sizeof(uint32_t), "EOverworldFortuneRequirement width");

enum class EOverworldFortuneReward : uint32_t {
    k_eOverworldFortuneReward_Invalid = 0,
    k_eOverworldFortuneReward_RandomToken = 1,
    k_eOverworldFortuneReward_ExtraToken = 2,
    k_eOverworldFortuneReward_CandyBag = 3,
    k_eOverworldFortuneReward_DiscountCoin = 4,
    k_eOverworldFortuneReward_Treasure = 5,
    k_eOverworldFortuneReward_SmallEconItem = 6,
    k_eOverworldFortuneReward_Rerolls = 7,
    k_eOverworldFortuneReward_OneRandomToken = 8,
    k_eOverworldFortuneReward_TwoRandomTokens = 9,
    k_eOverworldFortuneReward_ThreeRandomTokens = 10,
    k_eOverworldFortuneReward_OracleCoin = 11,
    k_eOverworldFortuneReward_CandyBagSmall = 12,
    k_eOverworldFortuneReward_CandyBagLarge = 13,
    k_eOverworldFortuneReward_BalloonCharges = 14,
    k_eOverworldFortuneReward_TwoNodeUnlocks = 15,
    k_eOverworldFortuneReward_TwoLeastTokens = 16,
    k_eOverworldFortuneReward_ThreeMostTokens = 17,
    k_eOverworldFortuneReward_OneNodeUnlock = 18,
    k_eOverworldFortuneReward_FireworksCharges = 19,
    k_eOverworldFortuneReward_PieCharges = 20,
    k_eOverworldFortuneReward_LastHeroPlayedTokens = 21,
};
inline constexpr size_t kEOverworldFortuneRewardMemberCount = 22;
static_assert(sizeof(EOverworldFortuneReward) == sizeof(uint32_t), "EOverworldFortuneReward width");

enum class EOverworldIntroProgressState : uint32_t {
    k_eOverworldIntroProgressState_StoryRecap = 0,
    k_eOverworldIntroProgressState_GetStarted = 1,
    k_eOverworldIntroProgressState_HowToPlay = 2,
    k_eOverworldIntroProgressState_FreeToken = 3,
    k_eOverworldIntroProgressState_RevealInventory = 4,
    k_eOverworldIntroProgressState_UnlockNode = 5,
    k_eOverworldIntroProgressState_ShowLearnMore = 6,
    k_eOverworldIntroProgressState_Complete = 7,
};
inline constexpr size_t kEOverworldIntroProgressStateMemberCount = 8;
static_assert(sizeof(EOverworldIntroProgressState) == sizeof(uint32_t), "EOverworldIntroProgressState width");

enum class EOverworldNodeAlertState : uint32_t {
    k_eOverworldNodeAlertState_Unset = 0,
    k_eOverworldNodeAlertState_Show = 1,
    k_eOverworldNodeAlertState_Hide = 2,
};
inline constexpr size_t kEOverworldNodeAlertStateMemberCount = 3;
static_assert(sizeof(EOverworldNodeAlertState) == sizeof(uint32_t), "EOverworldNodeAlertState width");

enum class EOverworldNodeFlags : uint32_t {
    Premium = 1,
    MainQuest = 2,
    SideQuest = 4,
    DelayStyles = 8,
    Shortcut = 16,
    InvisibleUntilNearby = 32,
    Secret = 64,
    FinalNode = 128,
    Invisible = 256,
};
inline constexpr size_t kEOverworldNodeFlagsMemberCount = 9;
static_assert(sizeof(EOverworldNodeFlags) == sizeof(uint32_t), "EOverworldNodeFlags width");

enum class EOverworldProgressionType : uint32_t {
    k_eOverworldProgressionType_NodesAndPaths = 0,
    k_eOverworldProgressionType_NodesPathsAndRooms = 1,
};
inline constexpr size_t kEOverworldProgressionTypeMemberCount = 2;
static_assert(sizeof(EOverworldProgressionType) == sizeof(uint32_t), "EOverworldProgressionType width");

enum class EOverworldTokenType : uint32_t {
    k_eOverworldTokenType_Invalid = 0,
    k_eOverworldTokenType_Generic = 1,
    k_eOverworldTokenType_Hidden = 2,
    k_eOverworldTokenType_Premium = 3,
    k_eOverworldTokenType_Scrap = 4,
    k_eOverworldTokenType_Internal = 5,
};
inline constexpr size_t kEOverworldTokenTypeMemberCount = 6;
static_assert(sizeof(EOverworldTokenType) == sizeof(uint32_t), "EOverworldTokenType width");

enum class EPartyBeaconType : uint32_t {
    k_EPartyBeaconType_Available = 0,
    k_EPartyBeaconType_Joinable = 1,
};
inline constexpr size_t kEPartyBeaconTypeMemberCount = 2;
static_assert(sizeof(EPartyBeaconType) == sizeof(uint32_t), "EPartyBeaconType width");

enum class EPlayerCoachMatchFlag : uint32_t {
    k_EPlayerCoachMatchFlag_EligibleForRewards = 1,
    k_EPlayerCoachMatchFlag_PrivateCoach = 2,
};
inline constexpr size_t kEPlayerCoachMatchFlagMemberCount = 2;
static_assert(sizeof(EPlayerCoachMatchFlag) == sizeof(uint32_t), "EPlayerCoachMatchFlag width");

enum class EPrivateCoachingSessionMemberFlag : uint32_t {
    k_EPrivateCoachingSessionMemberFlag_Requester = 1,
    k_EPrivateCoachingSessionMemberFlag_Coach = 2,
    k_EPrivateCoachingSessionMemberFlag_LeftSession = 4,
};
inline constexpr size_t kEPrivateCoachingSessionMemberFlagMemberCount = 3;
static_assert(sizeof(EPrivateCoachingSessionMemberFlag) == sizeof(uint32_t), "EPrivateCoachingSessionMemberFlag width");

enum class EPrivateCoachingSessionState : uint32_t {
    k_ePrivateCoachingSessionState_Invalid = 0,
    k_ePrivateCoachingSessionState_SearchingForCoach = 1,
    k_ePrivateCoachingSessionState_CoachAssigned = 2,
    k_ePrivateCoachingSessionState_Finished = 3,
    k_ePrivateCoachingSessionState_Expired = 4,
    k_ePrivateCoachingSessionState_Abandoned = 5,
};
inline constexpr size_t kEPrivateCoachingSessionStateMemberCount = 6;
static_assert(sizeof(EPrivateCoachingSessionState) == sizeof(uint32_t), "EPrivateCoachingSessionState width");

enum class EPurchaseHeroRelicResult : uint32_t {
    k_EPurchaseHeroRelicResult_Success = 0,
    k_EPurchaseHeroRelicResult_FailedToSend = 1,
    k_EPurchaseHeroRelicResult_NotEnoughPoints = 2,
    k_EPurchaseHeroRelicResult_InternalServerError = 3,
    k_EPurchaseHeroRelicResult_PurchaseNotAllowed = 4,
    k_EPurchaseHeroRelicResult_InvalidRelic = 5,
    k_EPurchaseHeroRelicResult_AlreadyOwned = 6,
    k_EPurchaseHeroRelicResult_InvalidRarity = 7,
};
inline constexpr size_t kEPurchaseHeroRelicResultMemberCount = 8;
static_assert(sizeof(EPurchaseHeroRelicResult) == sizeof(uint32_t), "EPurchaseHeroRelicResult width");

enum class ERoadToTIQuestType : uint32_t {
    k_RoadToTIQuestType_Match = 0,
    k_RoadToTIQuestType_Player = 1,
};
inline constexpr size_t kERoadToTIQuestTypeMemberCount = 2;
static_assert(sizeof(ERoadToTIQuestType) == sizeof(uint32_t), "ERoadToTIQuestType width");

enum class EShmupBulletPattern : int32_t {
    k_eShmupBulletPattern_Invalid = -1,
    k_eShmupBulletPattern_Radial = 0,
    k_eShmupBulletPattern_HorizontalLeft = 1,
    k_eShmupBulletPattern_HorizontalRight = 2,
    k_eShmupBulletPattern_VerticalInwards = 3,
    k_eShmupBulletPattern_VerticalOutwards = 4,
    k_eShmupBulletPattern_FixedDirection = 5,
    k_eShmupBulletPattern_Player = 6,
    k_eShmupBulletPattern_PlayerSpreadRandom = 7,
    k_eShmupBulletPattern_PlayerSpreadEven = 8,
};
inline constexpr size_t kEShmupBulletPatternMemberCount = 10;
static_assert(sizeof(EShmupBulletPattern) == sizeof(int32_t), "EShmupBulletPattern width");

enum class EShmupEventType : int32_t {
    k_eShmupEventType_Invalid = -1,
    k_eShmupEventType_SpawnEnemy = 0,
    k_eShmupEventType_UI = 1,
};
inline constexpr size_t kEShmupEventTypeMemberCount = 3;
static_assert(sizeof(EShmupEventType) == sizeof(int32_t), "EShmupEventType width");

enum class EShmupPathEventType : int32_t {
    k_eShmupPathEventType_Invalid = -1,
    k_eShmupPathEventType_Speed = 0,
    k_eShmupPathEventType_Shoot = 1,
    k_eShmupPathEventType_StorePlayerPosition = 2,
    k_eShmupPathEventType_DestroySelf = 3,
};
inline constexpr size_t kEShmupPathEventTypeMemberCount = 5;
static_assert(sizeof(EShmupPathEventType) == sizeof(int32_t), "EShmupPathEventType width");

enum class EShowcaseAuditAction : uint32_t {
    k_eShowcaseAuditAction_Invalid = 0,
    k_eShowcaseAuditAction_ShowcaseChanged = 1,
    k_eShowcaseAuditAction_AdminShowcaseReset = 2,
    k_eShowcaseAuditAction_AdminShowcaseAccountLocked = 3,
    k_eShowcaseAuditAction_AdminShowcaseExonerated = 4,
    k_eShowcaseAuditAction_AdminShowcaseConvicted = 5,
    k_eShowcaseAuditAction_AdminModerationApproved = 6,
    k_eShowcaseAuditAction_AdminModerationRejected = 7,
};
inline constexpr size_t kEShowcaseAuditActionMemberCount = 8;
static_assert(sizeof(EShowcaseAuditAction) == sizeof(uint32_t), "EShowcaseAuditAction width");

enum class EShowcaseHeroPlusFlag : uint32_t {
    k_eShowcaseHeroPlusFlag_None = 0,
    k_eShowcaseHeroPlusFlag_BadgePosTop = 1,
    k_eShowcaseHeroPlusFlag_BadgePosBottom = 2,
    k_eShowcaseHeroPlusFlag_BadgePosLeft = 4,
    k_eShowcaseHeroPlusFlag_BadgePosRight = 8,
    k_eShowcaseHeroPlusFlag_ShowRelics = 16,
};
inline constexpr size_t kEShowcaseHeroPlusFlagMemberCount = 6;
static_assert(sizeof(EShowcaseHeroPlusFlag) == sizeof(uint32_t), "EShowcaseHeroPlusFlag width");

enum class EShowcaseItemFlag : uint32_t {
    k_eShowcaseItemFlag_None = 0,
    k_eShowcaseItemFlag_FlipHorizontally = 1,
};
inline constexpr size_t kEShowcaseItemFlagMemberCount = 2;
static_assert(sizeof(EShowcaseItemFlag) == sizeof(uint32_t), "EShowcaseItemFlag width");

enum class EShowcaseItemFlag_Hero : uint32_t {
    k_eShowcaseItemFlag_Hero_None = 0,
    k_eShowcaseItemFlag_Hero_ShowPedestal = 1,
    k_eShowcaseItemFlag_Hero_UseCurrentLoadout = 2,
    k_eShowcaseItemFlag_Hero_ShowHeroCard = 4,
    k_eShowcaseItemFlag_Hero_HeroCardHideName = 8,
    k_eShowcaseItemFlag_Hero_HeroCardUseMovie = 16,
};
inline constexpr size_t kEShowcaseItemFlag_HeroMemberCount = 6;
static_assert(sizeof(EShowcaseItemFlag_Hero) == sizeof(uint32_t), "EShowcaseItemFlag_Hero width");

enum class EShowcaseItemState : uint32_t {
    k_eShowcaseItemState_Ok = 0,
    k_eShowcaseItemState_MinorModifications = 1,
    k_eShowcaseItemState_ValidityUnknown = 2,
    k_eShowcaseItemState_PartiallyInvalid = 3,
    k_eShowcaseItemState_Invalid = 4,
    k_eShowcaseItemState_Failure = 5,
};
inline constexpr size_t kEShowcaseItemStateMemberCount = 6;
static_assert(sizeof(EShowcaseItemState) == sizeof(uint32_t), "EShowcaseItemState width");

enum class EShowcaseType : uint32_t {
    k_eShowcaseType_Invalid = 0,
    k_eShowcaseType_Profile = 1,
    k_eShowcaseType_MiniProfile = 2,
    k_eShowcaseType_DefaultProfile = 3,
    k_eShowcaseType_DefaultMiniProfile = 4,
};
inline constexpr size_t kEShowcaseTypeMemberCount = 5;
static_assert(sizeof(EShowcaseType) == sizeof(uint32_t), "EShowcaseType width");

enum class EStartFindingMatchResult : uint32_t {
    k_EStartFindingMatchResult_Invalid = 0,
    k_EStartFindingMatchResult_OK = 1,
    k_EStartFindingMatchResult_AlreadySearching = 2,
    k_EStartFindingMatchResult_FailGeneric = 100,
    k_EStartFindingMatchResult_FailedIgnore = 101,
    k_EStartFindingMatchResult_MatchmakingDisabled = 102,
    k_EStartFindingMatchResult_RegionOffline = 103,
    k_EStartFindingMatchResult_MatchmakingCooldown = 104,
    k_EStartFindingMatchResult_ClientOutOfDate = 105,
    k_EStartFindingMatchResult_CompetitiveNoLowPriority = 106,
    k_EStartFindingMatchResult_CompetitiveNotUnlocked = 107,
    k_EStartFindingMatchResult_GameModeNotUnlocked = 108,
    k_EStartFindingMatchResult_CompetitiveNotEnoughPlayTime = 109,
    k_EStartFindingMatchResult_MissingInitialSkill = 110,
    k_EStartFindingMatchResult_CompetitiveRankSpreadTooLarge = 111,
    k_EStartFindingMatchResult_MemberAlreadyInLobby = 112,
    k_EStartFindingMatchResult_MemberNotVACVerified = 113,
    k_EStartFindingMatchResult_WeekendTourneyBadPartySize = 114,
    k_EStartFindingMatchResult_WeekendTourneyTeamBuyInTooSmall = 115,
    k_EStartFindingMatchResult_WeekendTourneyIndividualBuyInTooLarge = 116,
    k_EStartFindingMatchResult_WeekendTourneyTeamBuyInTooLarge = 117,
    k_EStartFindingMatchResult_MemberMissingEventOwnership = 118,
    k_EStartFindingMatchResult_WeekendTourneyNotUnlocked = 119,
    k_EStartFindingMatchResult_WeekendTourneyRecentParticipation = 120,
    k_EStartFindingMatchResult_MemberMissingAnchoredPhoneNumber = 121,
    k_EStartFindingMatchResult_NotMemberOfClan = 122,
    k_EStartFindingMatchResult_CoachesChallengeBadPartySize = 123,
    k_EStartFindingMatchResult_CoachesChallengeRequirementsNotMet = 124,
    k_EStartFindingMatchResult_InvalidRoleSelections = 125,
    k_EStartFindingMatchResult_PhoneNumberDiscrepancy = 126,
    k_EStartFindingMatchResult_NoQueuePoints = 127,
    k_EStartFindingMatchResult_MemberMissingGauntletFlag = 128,
    k_EStartFindingMatchResult_MemberGauntletTooRecent = 129,
    k_EStartFindingMatchResult_DifficultyNotUnlocked = 130,
    k_EStartFindingMatchResult_CoachesNotAllowedInParty = 131,
    k_EStartFindingMatchResult_MatchmakingBusy = 132,
    k_EStartFindingMatchResult_SteamChinaBanned = 133,
    k_EStartFindingMatchResult_SteamChinaInvalidMixedParty = 134,
    k_EStartFindingMatchResult_RestrictedFromRanked = 135,
    k_EStartFindingMatchResult_RankPreventsParties = 136,
    k_EStartFindingMatchResult_RegisteredNameRequired = 137,
};
inline constexpr size_t kEStartFindingMatchResultMemberCount = 41;
static_assert(sizeof(EStartFindingMatchResult) == sizeof(uint32_t), "EStartFindingMatchResult width");

enum class ESupportEventRequestResult : uint32_t {
    k_ESupportEventRequestResult_Success = 0,
    k_ESupportEventRequestResult_Timeout = 1,
    k_ESupportEventRequestResult_CantLockSOCache = 2,
    k_ESupportEventRequestResult_ItemNotInInventory = 3,
    k_ESupportEventRequestResult_InvalidItemDef = 4,
    k_ESupportEventRequestResult_InvalidEvent = 5,
    k_ESupportEventRequestResult_EventExpired = 6,
    k_ESupportEventRequestResult_InvalidSupportAccount = 7,
    k_ESupportEventRequestResult_InvalidSupportMessage = 8,
    k_ESupportEventRequestResult_InvalidEventPoints = 9,
    k_ESupportEventRequestResult_InvalidPremiumPoints = 10,
    k_ESupportEventRequestResult_InvalidActionID = 11,
    k_ESupportEventRequestResult_InvalidActionScore = 12,
    k_ESupportEventRequestResult_TransactionFailed = 13,
};
inline constexpr size_t kESupportEventRequestResultMemberCount = 14;
static_assert(sizeof(ESupportEventRequestResult) == sizeof(uint32_t), "ESupportEventRequestResult width");

enum class ESurvivorsAreaAttackOrigin : int32_t {
    INVALID_ORIGIN = -1,
    PLAYER_ORIGIN = 0,
    RANDOM_ENEMY_ORIGIN = 1,
};
inline constexpr size_t kESurvivorsAreaAttackOriginMemberCount = 3;
static_assert(sizeof(ESurvivorsAreaAttackOrigin) == sizeof(int32_t), "ESurvivorsAreaAttackOrigin width");

enum class ESurvivorsAttackTargeting : int32_t {
    INVALID_TARGET = -1,
    CLOSEST_TARGET = 0,
    RANDOM_TARGET_IN_RANGE = 1,
    STRONGEST_TARGET_IN_RANGE = 2,
    RANDOM_TARGET_AT_RANGE = 3,
    PLAYER_FACING = 4,
};
inline constexpr size_t kESurvivorsAttackTargetingMemberCount = 6;
static_assert(sizeof(ESurvivorsAttackTargeting) == sizeof(int32_t), "ESurvivorsAttackTargeting width");

enum class ESurvivorsBossAbility : int32_t {
    INVALID = -1,
    BURNING_GROUND = 0,
    RADIATE_RAYS = 1,
    DEMON_PORTALS = 2,
    MAGIC_MISSILE = 3,
};
inline constexpr size_t kESurvivorsBossAbilityMemberCount = 5;
static_assert(sizeof(ESurvivorsBossAbility) == sizeof(int32_t), "ESurvivorsBossAbility width");

enum class ESurvivorsBossState : int32_t {
    INVALID = -1,
    IDLE = 0,
    CASTING_BURNING_GROUND = 1,
    START_CASTING_RADIATE_RAYS = 2,
    CASTING_RADIATE_RAYS = 3,
    END_CASTING_RADIATE_RAYS = 4,
    CASTING_DEMON_PORTALS = 5,
    START_DESTROYING_TOWER = 6,
    END_DESTROYING_TOWER = 7,
    CASTING_MAGIC_MISSILE = 8,
};
inline constexpr size_t kESurvivorsBossStateMemberCount = 10;
static_assert(sizeof(ESurvivorsBossState) == sizeof(int32_t), "ESurvivorsBossState width");

enum class ESurvivorsEnemyMovementBehavior : int32_t {
    ENEMY_MOVEMENT_BEHAVIOR_INVALID = -1,
    ENEMY_MOVEMENT_BEHAVIOR_TRACKING = 0,
    ENEMY_MOVEMENT_BEHAVIOR_LINEAR = 1,
    ENEMY_MOVEMENT_BEHAVIOR_LINEAR_SIN_WAVE = 2,
    ENEMY_MOVEMENT_BEHAVIOR_STATIONARY = 3,
};
inline constexpr size_t kESurvivorsEnemyMovementBehaviorMemberCount = 5;
static_assert(sizeof(ESurvivorsEnemyMovementBehavior) == sizeof(int32_t), "ESurvivorsEnemyMovementBehavior width");

enum class ESurvivorsEnemyMovementCapability : int32_t {
    ENEMY_MOVEMENT_CAPABILITY_INVALID = -1,
    ENEMY_MOVEMENT_CAPABILITY_GROUND = 0,
    ENEMY_MOVEMENT_CAPABILITY_FLYING = 1,
};
inline constexpr size_t kESurvivorsEnemyMovementCapabilityMemberCount = 3;
static_assert(sizeof(ESurvivorsEnemyMovementCapability) == sizeof(int32_t), "ESurvivorsEnemyMovementCapability width");

enum class ESurvivorsEnemySeparationLayer : int32_t {
    OFF = -1,
    SMALL = 1,
    LARGE = 2,
    ELITE = 3,
};
inline constexpr size_t kESurvivorsEnemySeparationLayerMemberCount = 4;
static_assert(sizeof(ESurvivorsEnemySeparationLayer) == sizeof(int32_t), "ESurvivorsEnemySeparationLayer width");

enum class ESurvivorsEnemySpawnBehavior : int32_t {
    INVALID_SPAWN_BEHAVIOR = -1,
    FIXED_DIRECTION = 0,
    FIXED_DIRECTION_PERPENDICULAR_WALL = 1,
    OVAL_AROUND_PLAYER = 2,
    STATIC_IN_MAP = 3,
    STATIC_IN_MAP_IGNORE_PLAYER_RADIUS = 4,
    RANDOM_DIRECTION = 5,
    SPAWNER_ORIGIN_RADIUS = 6,
};
inline constexpr size_t kESurvivorsEnemySpawnBehaviorMemberCount = 8;
static_assert(sizeof(ESurvivorsEnemySpawnBehavior) == sizeof(int32_t), "ESurvivorsEnemySpawnBehavior width");

enum class ESurvivorsEnemySpawnPositionsLayer : int32_t {
    INVALID = -1,
    ENEMY_MAIN = 1,
    DESTRUCTIBLE_MAIN = 2,
    ENEMY_BOSS_ROOM = 3,
};
inline constexpr size_t kESurvivorsEnemySpawnPositionsLayerMemberCount = 4;
static_assert(sizeof(ESurvivorsEnemySpawnPositionsLayer) == sizeof(int32_t), "ESurvivorsEnemySpawnPositionsLayer width");

enum class ESurvivorsUpgradeRarity : int32_t {
    RARITY_INVALID = -1,
    RARITY_COMMON = 0,
    RARITY_COUNT = 1,
};
inline constexpr size_t kESurvivorsUpgradeRarityMemberCount = 3;
static_assert(sizeof(ESurvivorsUpgradeRarity) == sizeof(int32_t), "ESurvivorsUpgradeRarity width");

enum class ETalentContentAssetStatus : uint32_t {
    k_eTalentContentAssetStatus_None = 0,
    k_eTalentContentAssetStatus_Approved = 1,
    k_eTalentContentAssetStatus_Rejected = 2,
};
inline constexpr size_t kETalentContentAssetStatusMemberCount = 3;
static_assert(sizeof(ETalentContentAssetStatus) == sizeof(uint32_t), "ETalentContentAssetStatus width");

enum class ETalentContentAssetType : uint32_t {
    k_eTalentContentAssetType_Photo = 1,
    k_eTalentContentAssetType_Autograph = 2,
    k_eTalentContentAssetType_Voicelines = 3,
};
inline constexpr size_t kETalentContentAssetTypeMemberCount = 3;
static_assert(sizeof(ETalentContentAssetType) == sizeof(uint32_t), "ETalentContentAssetType width");

enum class ETalentContentStatus : uint32_t {
    TALENT_CONTENT_STATUS_INVALID = 0,
    TALENT_CONTENT_STATUS_PENDING = 1,
    TALENT_CONTENT_STATUS_EVALUATED = 2,
    TALENT_CONTENT_STATUS_REJECTED = 3,
    TALENT_CONTENT_STATUS_APPROVED = 4,
};
inline constexpr size_t kETalentContentStatusMemberCount = 5;
static_assert(sizeof(ETalentContentStatus) == sizeof(uint32_t), "ETalentContentStatus width");

enum class ETeamFanContentAssetStatus : uint32_t {
    k_eFanContentAssetStatus_None = 0,
    k_eFanContentAssetStatus_Approved = 1,
    k_eFanContentAssetStatus_Rejected = 2,
};
inline constexpr size_t kETeamFanContentAssetStatusMemberCount = 3;
static_assert(sizeof(ETeamFanContentAssetStatus) == sizeof(uint32_t), "ETeamFanContentAssetStatus width");

enum class ETeamFanContentAssetType : uint32_t {
    k_eFanContentAssetType_LogoPNG = 1,
    k_eFanContentAssetType_LogoSVG = 2,
    k_eFanContentAssetType_Logo3D = 3,
    k_eFanContentAssetType_Players = 4,
    k_eFanContentAssetType_Sprays = 5,
    k_eFanContentAssetType_Wallpapers = 6,
    k_eFanContentAssetType_Emoticons = 7,
    k_eFanContentAssetType_VoiceLines = 8,
    k_eFanContentAssetType_Localization = 9,
    k_eFanContentAssetType_Banner = 10,
    k_eFanContentAssetType_BaseLogo = 11,
};
inline constexpr size_t kETeamFanContentAssetTypeMemberCount = 11;
static_assert(sizeof(ETeamFanContentAssetType) == sizeof(uint32_t), "ETeamFanContentAssetType width");

enum class ETeamFanContentStatus : uint32_t {
    TEAM_FAN_CONTENT_STATUS_INVALID = 0,
    TEAM_FAN_CONTENT_STATUS_PENDING = 1,
    TEAM_FAN_CONTENT_STATUS_EVALUATED = 2,
};
inline constexpr size_t kETeamFanContentStatusMemberCount = 3;
static_assert(sizeof(ETeamFanContentStatus) == sizeof(uint32_t), "ETeamFanContentStatus width");

enum class ETeamInviteResult : uint32_t {
    TEAM_INVITE_SUCCESS = 0,
    TEAM_INVITE_FAILURE_INVITE_REJECTED = 1,
    TEAM_INVITE_FAILURE_INVITE_TIMEOUT = 2,
    TEAM_INVITE_ERROR_TEAM_AT_MEMBER_LIMIT = 3,
    TEAM_INVITE_ERROR_TEAM_LOCKED = 4,
    TEAM_INVITE_ERROR_INVITEE_NOT_AVAILABLE = 5,
    TEAM_INVITE_ERROR_INVITEE_BUSY = 6,
    TEAM_INVITE_ERROR_INVITEE_ALREADY_MEMBER = 7,
    TEAM_INVITE_ERROR_INVITEE_AT_TEAM_LIMIT = 8,
    TEAM_INVITE_ERROR_INVITEE_INSUFFICIENT_PLAY_TIME = 9,
    TEAM_INVITE_ERROR_INVITER_INVALID_ACCOUNT_TYPE = 10,
    TEAM_INVITE_ERROR_INVITER_NOT_ADMIN = 11,
    TEAM_INVITE_ERROR_INCORRECT_USER_RESPONDED = 12,
    TEAM_INVITE_ERROR_UNSPECIFIED = 13,
};
inline constexpr size_t kETeamInviteResultMemberCount = 14;
static_assert(sizeof(ETeamInviteResult) == sizeof(uint32_t), "ETeamInviteResult width");

enum class ETournamentEvent : uint32_t {
    k_ETournamentEvent_None = 0,
    k_ETournamentEvent_TournamentCreated = 1,
    k_ETournamentEvent_TournamentsMerged = 2,
    k_ETournamentEvent_GameOutcome = 3,
    k_ETournamentEvent_TeamGivenBye = 4,
    k_ETournamentEvent_TournamentCanceledByAdmin = 5,
    k_ETournamentEvent_TeamAbandoned = 6,
    k_ETournamentEvent_ScheduledGameStarted = 7,
    k_ETournamentEvent_Canceled = 8,
    k_ETournamentEvent_TeamParticipationTimedOut_EntryFeeRefund = 9,
    k_ETournamentEvent_TeamParticipationTimedOut_EntryFeeForfeit = 10,
    k_ETournamentEvent_TeamParticipationTimedOut_GrantedVictory = 11,
};
inline constexpr size_t kETournamentEventMemberCount = 12;
static_assert(sizeof(ETournamentEvent) == sizeof(uint32_t), "ETournamentEvent width");

enum class ETournamentGameState : uint32_t {
    k_ETournamentGameState_Unknown = 0,
    k_ETournamentGameState_Canceled = 1,
    k_ETournamentGameState_Scheduled = 2,
    k_ETournamentGameState_Active = 3,
    k_ETournamentGameState_RadVictory = 20,
    k_ETournamentGameState_DireVictory = 21,
    k_ETournamentGameState_RadVictoryByForfeit = 22,
    k_ETournamentGameState_DireVictoryByForfeit = 23,
    k_ETournamentGameState_ServerFailure = 40,
    k_ETournamentGameState_NotNeeded = 41,
};
inline constexpr size_t kETournamentGameStateMemberCount = 10;
static_assert(sizeof(ETournamentGameState) == sizeof(uint32_t), "ETournamentGameState width");

enum class ETournamentNodeState : uint32_t {
    k_ETournamentNodeState_Unknown = 0,
    k_ETournamentNodeState_Canceled = 1,
    k_ETournamentNodeState_TeamsNotYetAssigned = 2,
    k_ETournamentNodeState_InBetweenGames = 3,
    k_ETournamentNodeState_GameInProgress = 4,
    k_ETournamentNodeState_A_Won = 5,
    k_ETournamentNodeState_B_Won = 6,
    k_ETournamentNodeState_A_WonByForfeit = 7,
    k_ETournamentNodeState_B_WonByForfeit = 8,
    k_ETournamentNodeState_A_Bye = 9,
    k_ETournamentNodeState_A_Abandoned = 10,
    k_ETournamentNodeState_ServerFailure = 11,
    k_ETournamentNodeState_A_TimeoutForfeit = 12,
    k_ETournamentNodeState_A_TimeoutRefund = 13,
};
inline constexpr size_t kETournamentNodeStateMemberCount = 14;
static_assert(sizeof(ETournamentNodeState) == sizeof(uint32_t), "ETournamentNodeState width");

enum class ETournamentState : uint32_t {
    k_ETournamentState_Unknown = 0,
    k_ETournamentState_CanceledByAdmin = 1,
    k_ETournamentState_Completed = 2,
    k_ETournamentState_Merged = 3,
    k_ETournamentState_ServerFailure = 4,
    k_ETournamentState_TeamAbandoned = 5,
    k_ETournamentState_TeamTimeoutForfeit = 6,
    k_ETournamentState_TeamTimeoutRefund = 7,
    k_ETournamentState_ServerFailureGrantedVictory = 8,
    k_ETournamentState_TeamTimeoutGrantedVictory = 9,
    k_ETournamentState_InProgress = 100,
    k_ETournamentState_WaitingToMerge = 101,
};
inline constexpr size_t kETournamentStateMemberCount = 12;
static_assert(sizeof(ETournamentState) == sizeof(uint32_t), "ETournamentState width");

enum class ETournamentTeamState : uint32_t {
    k_ETournamentTeamState_Unknown = 0,
    k_ETournamentTeamState_Node1 = 1,
    k_ETournamentTeamState_NodeMax = 1024,
    k_ETournamentTeamState_Eliminated = 14003,
    k_ETournamentTeamState_Forfeited = 14004,
    k_ETournamentTeamState_Finished1st = 15001,
    k_ETournamentTeamState_Finished2nd = 15002,
    k_ETournamentTeamState_Finished3rd = 15003,
    k_ETournamentTeamState_Finished4th = 15004,
    k_ETournamentTeamState_Finished5th = 15005,
    k_ETournamentTeamState_Finished6th = 15006,
    k_ETournamentTeamState_Finished7th = 15007,
    k_ETournamentTeamState_Finished8th = 15008,
    k_ETournamentTeamState_Finished9th = 15009,
    k_ETournamentTeamState_Finished10th = 15010,
    k_ETournamentTeamState_Finished11th = 15011,
    k_ETournamentTeamState_Finished12th = 15012,
    k_ETournamentTeamState_Finished13th = 15013,
    k_ETournamentTeamState_Finished14th = 15014,
    k_ETournamentTeamState_Finished15th = 15015,
    k_ETournamentTeamState_Finished16th = 15016,
};
inline constexpr size_t kETournamentTeamStateMemberCount = 21;
static_assert(sizeof(ETournamentTeamState) == sizeof(uint32_t), "ETournamentTeamState width");

enum class ETournamentTemplate : uint32_t {
    k_ETournamentTemplate_None = 0,
    k_ETournamentTemplate_AutomatedWin3 = 1,
};
inline constexpr size_t kETournamentTemplateMemberCount = 2;
static_assert(sizeof(ETournamentTemplate) == sizeof(uint32_t), "ETournamentTemplate width");

enum class EUnderDraftResponse : uint32_t {
    k_eInternalError = 0,
    k_eSuccess = 1,
    k_eNoGold = 2,
    k_eInvalidSlot = 3,
    k_eNoBenchSpace = 4,
    k_eNoTickets = 5,
    k_eEventNotOwned = 6,
    k_eInvalidReward = 7,
    k_eHasBigReward = 8,
    k_eNoGCConnection = 9,
    k_eTooBusy = 10,
    k_eCantRollBack = 11,
};
inline constexpr size_t kEUnderDraftResponseMemberCount = 12;
static_assert(sizeof(EUnderDraftResponse) == sizeof(uint32_t), "EUnderDraftResponse width");

enum class EWeekendTourneyRichPresenceEvent : uint32_t {
    k_EWeekendTourneyRichPresenceEvent_None = 0,
    k_EWeekendTourneyRichPresenceEvent_StartedMatch = 1,
    k_EWeekendTourneyRichPresenceEvent_WonMatch = 2,
    k_EWeekendTourneyRichPresenceEvent_Eliminated = 3,
};
inline constexpr size_t kEWeekendTourneyRichPresenceEventMemberCount = 4;
static_assert(sizeof(EWeekendTourneyRichPresenceEvent) == sizeof(uint32_t), "EWeekendTourneyRichPresenceEvent width");

enum class NeutralCampStackPullAlarmType_t : uint32_t {
    DOTA_NEUTRAL_CAMP_STACK_PULL_ALARM_TYPE_STACK = 1,
    DOTA_NEUTRAL_CAMP_STACK_PULL_ALARM_TYPE_PULL = 2,
};
inline constexpr size_t kNeutralCampStackPullAlarmType_tMemberCount = 2;
static_assert(sizeof(NeutralCampStackPullAlarmType_t) == sizeof(uint32_t), "NeutralCampStackPullAlarmType_t width");

enum class OrderQueueBehavior_t : uint32_t {
    DOTA_ORDER_QUEUE_DEFAULT = 0,
    DOTA_ORDER_QUEUE_NEVER = 1,
    DOTA_ORDER_QUEUE_ALWAYS = 2,
};
inline constexpr size_t kOrderQueueBehavior_tMemberCount = 3;
static_assert(sizeof(OrderQueueBehavior_t) == sizeof(uint32_t), "OrderQueueBehavior_t width");

enum class P2P_Messages : uint32_t {
    p2p_TextMessage = 256,
    p2p_Voice = 257,
    p2p_Ping = 258,
    p2p_VRAvatarPosition = 259,
    p2p_WatchSynchronization = 260,
    p2p_FightingGame_GameData = 261,
    p2p_FightingGame_Connection = 262,
};
inline constexpr size_t kP2P_MessagesMemberCount = 7;
static_assert(sizeof(P2P_Messages) == sizeof(uint32_t), "P2P_Messages width");

enum class PlayerOrderIssuer_t : uint32_t {
    DOTA_ORDER_ISSUER_SELECTED_UNITS = 0,
    DOTA_ORDER_ISSUER_CURRENT_UNIT_ONLY = 1,
    DOTA_ORDER_ISSUER_HERO_ONLY = 2,
    DOTA_ORDER_ISSUER_PASSED_UNIT_ONLY = 3,
};
inline constexpr size_t kPlayerOrderIssuer_tMemberCount = 4;
static_assert(sizeof(PlayerOrderIssuer_t) == sizeof(uint32_t), "PlayerOrderIssuer_t width");

enum class PlayerUltimateStateOrTime_t : int32_t {
    PLAYER_ULTIMATE_STATE_READY = 0,
    PLAYER_ULTIMATE_STATE_NO_MANA = -1,
    PLAYER_ULTIMATE_STATE_NOT_LEVELED = -2,
    PLAYER_ULTIMATE_STATE_HIDDEN = -3,
};
inline constexpr size_t kPlayerUltimateStateOrTime_tMemberCount = 4;
static_assert(sizeof(PlayerUltimateStateOrTime_t) == sizeof(int32_t), "PlayerUltimateStateOrTime_t width");

enum class PortraitDisplayMode_t : int32_t {
    PORTRAIT_DISPLAY_MODE_INVALID = -1,
    PORTRAIT_DISPLAY_MODE_LOADOUT = 0,
    PORTRAIT_DISPLAY_MODE_LOADOUT_DIRE = 1,
    PORTRAIT_DISPLAY_MODE_LOADOUT_SMALL = 2,
    PORTRAIT_DISPLAY_MODE_TREASURE_SMALL = 3,
};
inline constexpr size_t kPortraitDisplayMode_tMemberCount = 5;
static_assert(sizeof(PortraitDisplayMode_t) == sizeof(int32_t), "PortraitDisplayMode_t width");

enum class PortraitScale_t : int32_t {
    PORTRAIT_SCALE_INVALID = -1,
    PORTRAIT_SCALE_LOADOUT = 0,
    PORTRAIT_SCALE_ALTERNATE_LOADOUT = 1,
    PORTRAIT_SCALE_WORLD = 2,
    PORTRAIT_SCALE_SPECTATOR_LOADOUT = 3,
    PORTRAIT_SCALE_VERSUS_LOADOUT = 4,
};
inline constexpr size_t kPortraitScale_tMemberCount = 6;
static_assert(sizeof(PortraitScale_t) == sizeof(int32_t), "PortraitScale_t width");

enum class PortraitUnitDirection_t : int32_t {
    PORTRAIT_UNIT_DIRECTION_INVALID = -1,
    PORTRAIT_UNIT_DIRECTION_FORWARD = 0,
    PORTRAIT_UNIT_DIRECTION_BACKWARD = 1,
};
inline constexpr size_t kPortraitUnitDirection_tMemberCount = 3;
static_assert(sizeof(PortraitUnitDirection_t) == sizeof(int32_t), "PortraitUnitDirection_t width");

enum class StartupBehavior_t : uint32_t {
    UNIT_STARTUP_BEHAVIOR_DEFAULT = 0,
    UNIT_STARTUP_BEHAVIOR_TAUNT = 1,
};
inline constexpr size_t kStartupBehavior_tMemberCount = 2;
static_assert(sizeof(StartupBehavior_t) == sizeof(uint32_t), "StartupBehavior_t width");

enum class SteamUGCMatchingUGCType : int32_t {
    Items = 0,
    Items_Mtx = 1,
    Items_ReadyToUse = 2,
    Collections = 3,
    Artwork = 4,
    Videos = 5,
    Screenshots = 6,
    AllGuides = 7,
    WebGuides = 8,
    IntegratedGuides = 9,
    UsableInGame = 10,
    ControllerBindings = 11,
    GameManagedItems = 12,
    All = -1,
};
inline constexpr size_t kSteamUGCMatchingUGCTypeMemberCount = 14;
static_assert(sizeof(SteamUGCMatchingUGCType) == sizeof(int32_t), "SteamUGCMatchingUGCType width");

enum class SteamUGCQuery : uint32_t {
    RankedByVote = 0,
    RankedByPublicationDate = 1,
    AcceptedForGameRankedByAcceptanceDate = 2,
    RankedByTrend = 3,
    FavoritedByFriendsRankedByPublicationDate = 4,
    CreatedByFriendsRankedByPublicationDate = 5,
    RankedByNumTimesReported = 6,
    CreatedByFollowedUsersRankedByPublicationDate = 7,
    NotYetRated = 8,
    RankedByTotalVotesAsc = 9,
    RankedByVotesUp = 10,
    RankedByTextSearch = 11,
    RankedByTotalUniqueSubscriptions = 12,
    RankedByPlaytimeTrend = 13,
    RankedByTotalPlaytime = 14,
    RankedByAveragePlaytimeTrend = 15,
    RankedByLifetimeAveragePlaytime = 16,
    RankedByPlaytimeSessionsTrend = 17,
    RankedByLifetimePlaytimeSessions = 18,
};
inline constexpr size_t kSteamUGCQueryMemberCount = 19;
static_assert(sizeof(SteamUGCQuery) == sizeof(uint32_t), "SteamUGCQuery width");

enum class SteamUniverse : uint32_t {
    Invalid = 0,
    Internal = 3,
    Dev = 4,
    Beta = 2,
    Public = 1,
};
inline constexpr size_t kSteamUniverseMemberCount = 5;
static_assert(sizeof(SteamUniverse) == sizeof(uint32_t), "SteamUniverse width");

enum class SurvivorsAttackIndicatorShape_t : uint32_t {
    k_eSurvivorsShape_Undefined = 0,
    k_eSurvivorsShape_Circle = 1,
    k_eSurvivorsShape_Rectangle = 2,
};
inline constexpr size_t kSurvivorsAttackIndicatorShape_tMemberCount = 3;
static_assert(sizeof(SurvivorsAttackIndicatorShape_t) == sizeof(uint32_t), "SurvivorsAttackIndicatorShape_t width");

enum class SurvivorsAttributeType_t : uint32_t {
    k_eSurvivorsAttribute_Invalid = 0,
    k_eSurvivorsAttribute_MaxHP = 1,
    k_eSurvivorsAttribute_HPRegen = 2,
    k_eSurvivorsAttribute_LifeSteal = 3,
    k_eSurvivorsAttribute_Damage = 4,
    k_eSurvivorsAttribute_DamageMultiplier = 5,
    k_eSurvivorsAttribute_Damage_Physical = 6,
    k_eSurvivorsAttribute_DamageMultiplier_Physical = 7,
    k_eSurvivorsAttribute_Damage_Magical = 8,
    k_eSurvivorsAttribute_DamageMultiplier_Magical = 9,
    k_eSurvivorsAttribute_CriticalStrike_Physical_Chance = 10,
    k_eSurvivorsAttribute_CriticalStrike_Physical_DamageMultiplier = 11,
    k_eSurvivorsAttribute_MovementSpeed = 12,
    k_eSurvivorsAttribute_Cooldown = 13,
    k_eSurvivorsAttribute_CooldownReductionMultiplier = 14,
    k_eSurvivorsAttribute_Range = 15,
    k_eSurvivorsAttribute_Armor = 16,
    k_eSurvivorsAttribute_DamageReflection = 17,
    k_eSurvivorsAttribute_Dodge = 18,
    k_eSurvivorsAttribute_ExpMultiplier = 19,
    k_eSurvivorsAttribute_PickupRadius = 20,
    k_eSurvivorsAttribute_Luck = 21,
    k_eSurvivorsAttribute_Lives = 22,
    k_eSurvivorsAttribute_LimitBreak = 23,
    k_eSurvivorsAttribute_DashSpeed = 24,
    k_eSurvivorsAttribute_DashDuration = 25,
    k_eSurvivorsAttribute_DashCooldown = 26,
    k_eSurvivorsAttribute_NumDashes = 27,
    k_eSurvivorsAttribute_TargetCount = 28,
    k_eSurvivorsAttribute_StunDuration = 29,
    k_eSurvivorsAttribute_ProjectileRadius = 30,
    k_eSurvivorsAttribute_ProjectileBounces = 31,
    k_eSurvivorsAttribute_AoEIncrease = 32,
    k_eSurvivorsAttribute_KnockbackDistance = 33,
    k_eSurvivorsAttribute_FreezeDuration = 34,
    k_eSurvivorsAttribute_VulnerabilityDuration = 35,
    k_eSurvivorsAttribute_VulnerabilityDamagePercent = 36,
    k_eSurvivorsAttribute_VulnerabilityStunOnHitDuration = 37,
    k_eSurvivorsAttribute_ModifierDamagePerTick = 38,
    k_eSurvivorsAttribute_ProjectileSpeed = 39,
    k_eSurvivorsAttribute_ProjectileAttackInterval = 40,
    k_eSurvivorsAttribute_Width = 41,
    k_eSurvivorsAttribute_Length = 42,
    k_eSurvivorsAttribute_Radius = 43,
    k_eSurvivorsAttribute_InitialTickDelay = 44,
    k_eSurvivorsAttribute_DamageTicks = 45,
    k_eSurvivorsAttribute_TimeBetweenTicks = 46,
    k_eSurvivorsAttribute_LifeTime = 47,
    k_eSurvivorsAttribute_ArmingTime = 48,
    k_eSurvivorsAttribute_TriggerTime = 49,
    k_eSurvivorsAttribute_MaxRerolls = 50,
    k_eSurvivorsAttribute_ProjectileHitCount = 51,
    k_eSurvivorsAttribute_ProjectileHorizontalOffset = 52,
    k_eSurvivorsAttribute_SplashDamagePercentage = 53,
    k_eSurvivorsAttribute_Directions = 54,
    k_eSurvivorsAttribute_Duration = 55,
    k_eSurvivorsAttribute_DurationExtension = 56,
    k_eSurvivorsAttribute_StampedeMovementSpeed = 57,
    k_eSurvivorsAttribute_ActiveAbilitySlots = 58,
    k_eSurvivorsAttribute_KnockbackDistanceMultiplier = 59,
    k_eSurvivorsAttribute_FreezeSplashRadius = 60,
    k_eSurvivorsAttribute_CriticalStrike_Projectile_Chance = 61,
    k_eSurvivorsAttribute_CriticalStrike_Projectile_DamageMultiplier = 62,
    k_eSurvivorsAttribute_Projectile_BonusMagicDamage = 63,
    k_eSurvivorsAttribute_MagicDamageWeakensPhysicalDamageResistance_Duration = 64,
    k_eSurvivorsAttribute_MagicDamageWeakensPhysicalDamageResistance_Percentage = 65,
    k_eSurvivorsAttribute_BonusPhysicalDamage = 66,
    k_eSurvivorsAttribute_IncomingDamageAmplification = 67,
    k_eSurvivorsAttribute_IncomingDamageAmplificationDuration = 68,
    k_eSurvivorsAttribute_FreezeStrength = 69,
    k_eSurvivorsAttribute_ProjectileDamagePercent = 70,
    k_eSurvivorsAttribute_ProjectileAttack = 71,
    k_eSurvivorsAttribute_DurationEffect = 72,
    k_eSurvivorsAttribute_SlowStrength = 73,
    k_eSurvivorsAttribute_SlowDuration = 74,
    k_eSurvivorsAttribute_Count = 75,
};
inline constexpr size_t kSurvivorsAttributeType_tMemberCount = 76;
static_assert(sizeof(SurvivorsAttributeType_t) == sizeof(uint32_t), "SurvivorsAttributeType_t width");

enum class VisualNovelDialogueLineType_t : uint32_t {
    k_eVisualNovelDialogueLineType_Invalid = 0,
    k_eVisualNovelDialogueLineType_Text = 1,
    k_eVisualNovelDialogueLineType_PopupText = 2,
    k_eVisualNovelDialogueLineType_Comic = 3,
    k_eVisualNovelDialogueLineType_ExternalComic = 4,
    k_eVisualNovelDialogueLineType_Video = 5,
    k_eVisualNovelDialogueLineType_PopupImage = 6,
    k_eVisualNovelDialogueLineType_ConditionalIf = 7,
    k_eVisualNovelDialogueLineType_ConditionalElse = 8,
    k_eVisualNovelDialogueLineType_ActionSwipe = 9,
    k_eVisualNovelDialogueLineType_MotionComic = 10,
    k_eVisualNovelDialogueLineType_PortraitSwap = 11,
};
inline constexpr size_t kVisualNovelDialogueLineType_tMemberCount = 12;
static_assert(sizeof(VisualNovelDialogueLineType_t) == sizeof(uint32_t), "VisualNovelDialogueLineType_t width");

} // namespace dota::schema_enum::client
