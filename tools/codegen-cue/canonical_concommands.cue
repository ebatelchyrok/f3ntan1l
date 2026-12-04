package codegen

// Curated console-command roster for script automation (camera,
// courier, abilities, selection, spectator, demo, fps overlays).
//
// Provenance: IDA-verified client.dll RegisterConCommand call
// sites (name/help/flags per site; flag bits decoded via the
// engine cvarlist printer at 0x180791290). Order matters: the
// generator emits them in this order.

canonicalConCommands: [...#CuratedConCommand] & [
    {
        ident: "CameraCenter"
        name: "dota_camera_center"
        flags: 0
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "CameraCenterOnEntity"
        name: "dota_camera_center_on_entity"
        flags: 0
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "CameraFocusPlayer"
        name: "dota_camera_focus_player"
        flags: 0
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "CameraGetLookatPos"
        name: "dota_camera_get_lookatpos"
        flags: 0
        cheat: false
        help: "Prints the main camera's look-at position."
        parent: ""
        verified: true
    },
    {
        ident: "CameraGetPos"
        name: "dota_camera_get_pos"
        flags: 0
        cheat: false
        help: "Prints the camera position. If you are trying to set DOTA's main camera position, you probably want to use dota_camera_get_lookatpos and dota_camera_set_lookatpos."
        parent: ""
        verified: true
    },
    {
        ident: "CameraLerpPosition"
        name: "dota_camera_lerp_position"
        flags: 0
        cheat: false
        help: "Blend the camera lookat position."
        parent: ""
        verified: true
    },
    {
        ident: "CameraSavedPosition"
        name: "dota_camera_saved_position"
        flags: 0
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "CameraSetLookatPos"
        name: "dota_camera_set_lookatpos"
        flags: 0
        cheat: false
        help: "Sets the main camera's look-at position from (x,y) coordinates."
        parent: ""
        verified: true
    },
    {
        ident: "CameraSetPosition"
        name: "dota_camera_set_position"
        flags: 0
        cheat: false
        help: "Set the camera lookat position."
        parent: ""
        verified: true
    },
    {
        ident: "CourierBurst"
        name: "dota_courier_burst"
        flags: 0
        cheat: false
        help: "Activate speed burst on courier"
        parent: ""
        verified: true
    },
    {
        ident: "CourierDeliver"
        name: "dota_courier_deliver"
        flags: 0
        cheat: false
        help: "Order courier to deliver my items"
        parent: ""
        verified: true
    },
    {
        ident: "CourierShield"
        name: "dota_courier_shield"
        flags: 0
        cheat: false
        help: "Activate speed shield on courier"
        parent: ""
        verified: true
    },
    {
        ident: "AbilityAutocast"
        name: "dota_ability_autocast"
        flags: 0
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "AbilityExecute"
        name: "dota_ability_execute"
        flags: 0
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "AbilityLearnMode"
        name: "dota_ability_learn_mode"
        flags: 0
        cheat: false
        help: "Enter the mode where ability points can be spent"
        parent: ""
        verified: true
    },
    {
        ident: "AbilityQuickcast"
        name: "dota_ability_quickcast"
        flags: 0
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "SelectAll"
        name: "dota_select_all"
        flags: 0
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "SelectAllOthers"
        name: "dota_select_all_others"
        flags: 0
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "SelectAlly"
        name: "dota_select_ally"
        flags: 0
        cheat: false
        help: "selects an ally"
        parent: ""
        verified: true
    },
    {
        ident: "SelectCourier"
        name: "dota_select_courier"
        flags: 0
        cheat: false
        help: "Select a courier, or snap camera to courier if already selected"
        parent: ""
        verified: true
    },
    {
        ident: "SelectNeutralItem"
        name: "dota_select_neutral_item"
        flags: 0
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "SelectScout"
        name: "dota_select_scout"
        flags: 0
        cheat: false
        help: "Select a scout, or snap camera to courier if already selected"
        parent: ""
        verified: true
    },
    {
        ident: "SpectatorFowToggle"
        name: "dota_spectator_fowtoggle"
        flags: 0
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "SpectatorDecreaseReplaySpeed"
        name: "dota_spectator_decreasereplayspeed"
        flags: 0
        cheat: false
        help: "Decrease replay speed"
        parent: ""
        verified: true
    },
    {
        ident: "SpectatorIncreaseReplaySpeed"
        name: "dota_spectator_increasereplayspeed"
        flags: 0
        cheat: false
        help: "Increase replay speed"
        parent: ""
        verified: true
    },
    {
        ident: "ChatWheelReload"
        name: "dota_chat_wheel_reload"
        flags: 3
        cheat: false
        help: "Reload the chat wheel definition files"
        parent: ""
        verified: true
    },
    {
        ident: "DemoHero"
        name: "dota_demo_hero"
        flags: 8912896
        cheat: false
        help: "Enter demo mode with given hero. Usage: dota_demo_hero <hero_name> <optional: demo|fullmap>"
        parent: ""
        verified: true
    },
    {
        ident: "PrintFps"
        name: "cl_printfps"
        flags: 0
        cheat: false
        help: "Print information from cl_showfps."
        parent: ""
        verified: true
    },
    {
        ident: "ResetFps"
        name: "cl_resetfps"
        flags: 0
        cheat: false
        help: "Reset information from cl_showfps."
        parent: ""
        verified: true
    },
    {
        ident: "Apm"
        name: "dota_apm"
        flags: 0
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "MinimapCreate"
        name: "dota_minimap_create"
        flags: 16384
        cheat: true
        help: "Does a bunch of work to create a minimap"
        parent: ""
        verified: true
    },
    {
        ident: "TestBuyback"
        name: "dota_test_buyback"
        flags: 0
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "TestGlyph"
        name: "dota_test_glyph"
        flags: 0
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
    {
        ident: "TutorialStart"
        name: "dota_tutorial_start"
        flags: 0
        cheat: false
        help: ""
        parent: ""
        verified: true
    },
]
