package codegen

// Curated ConVar roster for script automation (camera, mouse,
// minimap, HUD, bots, practice, demo, timers, debug visibility).
//
// Provenance: IDA-verified against client.dll static
// initializers (RegisterConVar direct pattern + float64/string/typed
// constructor wrappers). name/help/flags/type read per call site;
// type indices decoded via the engine type table at 0x185DAB9A0;
// flag bits decoded via the engine flag printer at 0x180791290
// (FCVAR_CHEAT = 0x4000). verified=false marks engine-side entries
// absent from client.dll. Order matters: the generator emits them
// in this order.

canonicalConvars: [...#CuratedConVar] & [
    {
        ident: "CameraDistance"
        name: "dota_camera_distance"
        kind: "float64"
        flags: 16384
        cheat: true
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "ForceRightClick"
        name: "dota_force_right_click_attack"
        kind: "uint32"
        flags: 32896
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "MinimapSize"
        name: "dota_minimap_hero_size"
        kind: "float64"
        flags: 32896
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "HudFlip"
        name: "dota_hud_flip"
        kind: "int8"
        flags: 32896
        cheat: false
        help: "No longer used.  Use dota_minimap_position_option instead."
        parent: ""
        verified: true
    },
    {
        ident: "AbilityQuickCast"
        name: "dota_quickcast_onkeydown"
        kind: "int8"
        flags: 32896
        cheat: false
        help: "Enables mode where quickcast triggers the ability on key down instead of key up."
        parent: ""
        verified: true
    },
    {
        ident: "RenderQuality"
        name: "mat_viewportscale"
        kind: "float64"
        flags: 0
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "FpsMax"
        name: "fps_max"
        kind: "unknown"
        flags: 0
        cheat: false
        help: "Frame rate limit. Engine convar, absent from client.dll."
        parent: ""
        verified: false
    },
    {
        ident: "SvCheats"
        name: "sv_cheats"
        kind: "int8"
        flags: 1024
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "CameraDistanceMin"
        name: "dota_camera_distance_min"
        kind: "float64"
        flags: 16384
        cheat: true
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "CameraFovMax"
        name: "dota_camera_fov_max"
        kind: "float64"
        flags: 16386
        cheat: true
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "CameraFovMin"
        name: "dota_camera_fov_min"
        kind: "float64"
        flags: 16386
        cheat: true
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "CameraFogStart"
        name: "dota_camera_fog_start"
        kind: "float64"
        flags: 16386
        cheat: true
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "CameraFogEnd"
        name: "dota_camera_fog_end"
        kind: "float64"
        flags: 16386
        cheat: true
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "CameraEdgeMove"
        name: "dota_camera_edgemove"
        kind: "int8"
        flags: 648
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "CameraDisableZoom"
        name: "dota_camera_disable_zoom"
        kind: "int8"
        flags: 32896
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "MouseWindowLock"
        name: "dota_mouse_window_lock"
        kind: "int8"
        flags: 128
        cheat: false
        help: "If enabled, mouse will be locked to the window when ingame"
        parent: ""
        verified: true
    },
    {
        ident: "MinimapMisclickTime"
        name: "dota_minimap_misclick_time"
        kind: "float64"
        flags: 32896
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "MinimapDisableRightClick"
        name: "dota_minimap_disable_rightclick"
        kind: "int8"
        flags: 128
        cheat: false
        help: "Disables right clicking on the minimap."
        parent: ""
        verified: true
    },
    {
        ident: "MinimapPosition"
        name: "dota_minimap_position_option"
        kind: "uint32"
        flags: 32896
        cheat: false
        help: "Minimap on Left = 0, Minimap on Right = 1."
        parent: ""
        verified: true
    },
    {
        ident: "MinimapPrimary"
        name: "dota_minimap_primary_option"
        kind: "uint32"
        flags: 32896
        cheat: false
        help: "Display options for primary minimap mode. 0 = Hero icon with arrow, 1 = Arrow with player colors, 2 = Arrow with team colors, 3 = Hero icon only"
        parent: ""
        verified: true
    },
    {
        ident: "MinimapSecondary"
        name: "dota_minimap_secondary_option"
        kind: "uint32"
        flags: 32896
        cheat: false
        help: "Display options for secondary (alt) minimap mode. 0 = Hero icon with arrow, 1 = Arrow with player colors, 2 = Arrow with team colors, 3 = Hero icon only"
        parent: ""
        verified: true
    },
    {
        ident: "MinimapBackground"
        name: "dota_minimap_background_option"
        kind: "uint32"
        flags: 32896
        cheat: false
        help: "Background options for minimap. 0 = None, 1 = Simple, 2 = Realistic"
        parent: ""
        verified: true
    },
    {
        ident: "HudColorblind"
        name: "dota_hud_colorblind"
        kind: "uint32"
        flags: 32896
        cheat: false
        help: "Which color mode to use for HUD elements (name is legacy)"
        parent: ""
        verified: true
    },
    {
        ident: "HudContextualTipsDisable"
        name: "dota_hud_contextual_tips_disable"
        kind: "int8"
        flags: 32896
        cheat: false
        help: "Disable in-game contextual tips"
        parent: ""
        verified: true
    },
    {
        ident: "BotMode"
        name: "dota_bot_mode"
        kind: "int8"
        flags: 8192
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "BotDisable"
        name: "dota_bot_disable"
        kind: "int8"
        flags: 1024
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "BotDifficultyMask"
        name: "dota_bot_difficulty_mask"
        kind: "uint32"
        flags: 32896
        cheat: false
        help: "Difficulties of bots to matchmake for."
        parent: ""
        verified: true
    },
    {
        ident: "BotPracticeDifficulty"
        name: "dota_bot_practice_difficulty"
        kind: "uint32"
        flags: 8192
        cheat: false
        help: "Default difficulty for quick bot practice games"
        parent: ""
        verified: true
    },
    {
        ident: "BotPracticeGameMode"
        name: "dota_bot_practice_gamemode"
        kind: "uint32"
        flags: 8192
        cheat: false
        help: "Default game mode for bot practice games, AP = 1"
        parent: ""
        verified: true
    },
    {
        ident: "BotPracticeScript"
        name: "dota_bot_practice_script"
        kind: "float32"
        flags: 8192
        cheat: false
        help: "Bot script ID to use for local games."
        parent: ""
        verified: true
    },
    {
        ident: "BotPracticeSelectHero"
        name: "dota_bot_practice_select_hero"
        kind: "string"
        flags: 8192
        cheat: false
        help: "Force selection of a hero for the human player in practice games."
        parent: ""
        verified: true
    },
    {
        ident: "BotPracticeStart"
        name: "dota_bot_practice_start"
        kind: "int8"
        flags: 8192
        cheat: false
        help: "Whether to start a local game when the map loads"
        parent: ""
        verified: true
    },
    {
        ident: "BotPracticeTeam"
        name: "dota_bot_practice_team"
        kind: "uint32"
        flags: 8320
        cheat: false
        help: "Default team for quick bot practice games"
        parent: ""
        verified: true
    },
    {
        ident: "HeroDemoDefaultEnemy"
        name: "dota_hero_demo_default_enemy"
        kind: "string"
        flags: 1073741952
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "HeroDemoDefaultEnemyVariant"
        name: "dota_hero_demo_default_enemy_variant"
        kind: "uint32"
        flags: 1073741952
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "AllVision"
        name: "dota_all_vision"
        kind: "int8"
        flags: 24576
        cheat: true
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "AllowInvalidOrders"
        name: "dota_allow_invalid_orders"
        kind: "int8"
        flags: 16392
        cheat: true
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "RoshanInitialMoveTimer"
        name: "dota_roshan_initial_move_timer"
        kind: "float64"
        flags: 24576
        cheat: true
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "BountyRuneSpawnTime"
        name: "dota_bounty_rune_spawn_time"
        kind: "float64"
        flags: 24578
        cheat: true
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "LotusRespawnTime"
        name: "dota_lotus_respawn_time"
        kind: "uint32"
        flags: 24578
        cheat: true
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "NeutralSpawnInterval"
        name: "dota_neutral_spawn_interval"
        kind: "float64"
        flags: 1024
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "NeutralInitialSpawnDelay"
        name: "dota_neutral_initial_spawn_delay"
        kind: "float64"
        flags: 1024
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "PowerupRuneSpawnTime"
        name: "dota_powerup_rune_spawn_time"
        kind: "float64"
        flags: 24578
        cheat: true
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "SavedCameraPos1"
        name: "dota_saved_camera_pos_1"
        kind: "undefined"
        flags: 32896
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "SavedCameraPos2"
        name: "dota_saved_camera_pos_2"
        kind: "undefined"
        flags: 32896
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "SavedCameraPos3"
        name: "dota_saved_camera_pos_3"
        kind: "undefined"
        flags: 32896
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "SavedCameraPos4"
        name: "dota_saved_camera_pos_4"
        kind: "undefined"
        flags: 32896
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "SavedCameraPos5"
        name: "dota_saved_camera_pos_5"
        kind: "undefined"
        flags: 32896
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "SavedCameraPos6"
        name: "dota_saved_camera_pos_6"
        kind: "undefined"
        flags: 32896
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "SavedCameraPos7"
        name: "dota_saved_camera_pos_7"
        kind: "undefined"
        flags: 32896
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "SavedCameraPos8"
        name: "dota_saved_camera_pos_8"
        kind: "undefined"
        flags: 32896
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "SavedCameraPos9"
        name: "dota_saved_camera_pos_9"
        kind: "undefined"
        flags: 32896
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "SavedCameraPos10"
        name: "dota_saved_camera_pos_10"
        kind: "undefined"
        flags: 32896
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
]
