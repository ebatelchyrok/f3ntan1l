#pragma once

// Auto-generated: frozen output of the retired Python generator (tools/gen_domain_sdk.py is gone). DO NOT EDIT; regenerate via `just gen` (tools/codegen-rs) once the family migrates — ALL protobuf message field constants

namespace dota::proto {

namespace Any_fields {
    inline constexpr int type_url = 1;
    inline constexpr int value = 2;
} // namespace Any_fields

namespace BoolValue_fields {
    inline constexpr int value = 1;
} // namespace BoolValue_fields

namespace BytesValue_fields {
    inline constexpr int value = 1;
} // namespace BytesValue_fields

namespace CAttribute_ItemDynamicRecipeComponent_fields {
    inline constexpr int item_def = 1;
    inline constexpr int item_quality = 2;
    inline constexpr int item_flags = 3;
    inline constexpr int attributes_string = 4;
    inline constexpr int item_count = 5;
    inline constexpr int items_fulfilled = 6;
    inline constexpr int item_rarity = 7;
    inline constexpr int lootlist = 8;
    inline constexpr int fulfilled_item_id = 9;
    inline constexpr int associated_item_def = 10;
} // namespace CAttribute_ItemDynamicRecipeComponent_fields

namespace CAttribute_String_fields {
    inline constexpr int value = 1;
} // namespace CAttribute_String_fields

namespace CBaseUserCmdExecutionNotes_fields {
    inline constexpr int ignored_reason = 1;
} // namespace CBaseUserCmdExecutionNotes_fields

namespace CBaseUserCmdPB_fields {
    inline constexpr int legacy_command_number = 1;
    inline constexpr int client_tick = 2;
    inline constexpr int prediction_offset_ticks_x256 = 17;
    inline constexpr int buttons_pb = 3;
    inline constexpr int viewangles = 4;
    inline constexpr int forwardmove = 5;
    inline constexpr int leftmove = 6;
    inline constexpr int upmove = 7;
    inline constexpr int impulse = 8;
    inline constexpr int weaponselect = 9;
    inline constexpr int random_seed = 10;
    inline constexpr int mousedx = 11;
    inline constexpr int mousedy = 12;
    inline constexpr int pawn_entity_handle = 14;
    inline constexpr int subtick_moves = 18;
    inline constexpr int move_crc = 19;
    inline constexpr int consumed_server_angle_changes = 20;
    inline constexpr int cmd_flags = 21;
    inline constexpr int execution_notes = 22;
} // namespace CBaseUserCmdPB_fields

namespace CBidirMsg_RebroadcastGameEvent_fields {
    inline constexpr int posttoserver = 1;
    inline constexpr int buftype = 2;
    inline constexpr int clientbitcount = 3;
    inline constexpr int receivingclients = 4;
} // namespace CBidirMsg_RebroadcastGameEvent_fields

namespace CBidirMsg_RebroadcastSource_fields {
    inline constexpr int eventsource = 1;
} // namespace CBidirMsg_RebroadcastSource_fields

namespace CBroadcast_PostGameDataFrame_Request_fields {
    inline constexpr int appid = 1;
    inline constexpr int steamid = 2;
    inline constexpr int broadcast_id = 3;
    inline constexpr int frame_data = 4;
} // namespace CBroadcast_PostGameDataFrame_Request_fields

namespace CCLCMsg_BaselineAck_fields {
    inline constexpr int baseline_tick = 1;
    inline constexpr int baseline_nr = 2;
} // namespace CCLCMsg_BaselineAck_fields

namespace CCLCMsg_ClientInfo_fields {
    inline constexpr int send_table_crc = 1;
    inline constexpr int server_count = 2;
    inline constexpr int is_hltv = 3;
    inline constexpr int friends_id = 5;
    inline constexpr int friends_name = 6;
} // namespace CCLCMsg_ClientInfo_fields

namespace CCLCMsg_CmdKeyValues_fields {
    inline constexpr int data = 1;
} // namespace CCLCMsg_CmdKeyValues_fields

namespace CCLCMsg_Diagnostic_fields {
    inline constexpr int system_specs = 1;
    inline constexpr int vprof_report = 2;
    inline constexpr int downstream_flow = 3;
    inline constexpr int upstream_flow = 4;
    inline constexpr int perf_samples = 5;
} // namespace CCLCMsg_Diagnostic_fields

namespace CCLCMsg_HltvFixupOperatorTick_fields {
    inline constexpr int tick = 1;
    inline constexpr int props_data = 2;
    inline constexpr int origin = 3;
    inline constexpr int eye_angles = 4;
    inline constexpr int observer_mode = 5;
    inline constexpr int cameraman_scoreboard = 6;
    inline constexpr int observer_target = 7;
    inline constexpr int view_offset = 8;
} // namespace CCLCMsg_HltvFixupOperatorTick_fields

namespace CCLCMsg_HltvReplay_fields {
    inline constexpr int request = 1;
    inline constexpr int slowdown_length = 2;
    inline constexpr int slowdown_rate = 3;
    inline constexpr int primary_target = 4;
    inline constexpr int event_time = 5;
} // namespace CCLCMsg_HltvReplay_fields

namespace CCLCMsg_ListenEvents_fields {
    inline constexpr int event_mask = 1;
} // namespace CCLCMsg_ListenEvents_fields

namespace CCLCMsg_LoadingProgress_fields {
    inline constexpr int progress = 1;
} // namespace CCLCMsg_LoadingProgress_fields

namespace CCLCMsg_Move_fields {
    inline constexpr int data = 3;
    inline constexpr int last_command_number = 4;
} // namespace CCLCMsg_Move_fields

namespace CCLCMsg_RconServerDetails_fields {
    inline constexpr int token = 1;
} // namespace CCLCMsg_RconServerDetails_fields

namespace CCLCMsg_RequestPause_fields {
    inline constexpr int pause_type = 1;
    inline constexpr int pause_group = 2;
} // namespace CCLCMsg_RequestPause_fields

namespace CCLCMsg_RespondCvarValue_fields {
    inline constexpr int cookie = 1;
    inline constexpr int status_code = 2;
    inline constexpr int name = 3;
    inline constexpr int value = 4;
} // namespace CCLCMsg_RespondCvarValue_fields

namespace CCLCMsg_ServerStatus_fields {
    inline constexpr int simplified = 1;
} // namespace CCLCMsg_ServerStatus_fields

namespace CCLCMsg_SplitPlayerConnect_fields {
    inline constexpr int playername = 1;
} // namespace CCLCMsg_SplitPlayerConnect_fields

namespace CCLCMsg_SplitPlayerDisconnect_fields {
    inline constexpr int slot = 1;
} // namespace CCLCMsg_SplitPlayerDisconnect_fields

namespace CCLCMsg_VoiceData_fields {
    inline constexpr int audio = 1;
    inline constexpr int xuid = 2;
    inline constexpr int tick = 3;
} // namespace CCLCMsg_VoiceData_fields

namespace CClientMsg_ClientUIEvent_fields {
    inline constexpr int event = 1;
    inline constexpr int ent_ehandle = 2;
    inline constexpr int client_ehandle = 3;
    inline constexpr int data1 = 4;
    inline constexpr int data2 = 5;
} // namespace CClientMsg_ClientUIEvent_fields

namespace CClientMsg_CustomGameEvent_fields {
    inline constexpr int event_name = 1;
    inline constexpr int data = 2;
} // namespace CClientMsg_CustomGameEvent_fields

namespace CClientMsg_CustomGameEventBounce_fields {
    inline constexpr int event_name = 1;
    inline constexpr int data = 2;
    inline constexpr int player_slot = 3;
} // namespace CClientMsg_CustomGameEventBounce_fields

namespace CClientMsg_DevPaletteVisibilityChangedEvent_fields {
    inline constexpr int visible = 1;
} // namespace CClientMsg_DevPaletteVisibilityChangedEvent_fields

namespace CClientMsg_RotateAnchor_fields {
    inline constexpr int angle = 1;
} // namespace CClientMsg_RotateAnchor_fields

namespace CClientMsg_WorldUIControllerHasPanelChangedEvent_fields {
    inline constexpr int has_panel = 1;
    inline constexpr int client_ehandle = 2;
    inline constexpr int literal_hand_type = 3;
} // namespace CClientMsg_WorldUIControllerHasPanelChangedEvent_fields

namespace CCloud_Delete_Request_fields {
    inline constexpr int filename = 1;
    inline constexpr int appid = 2;
} // namespace CCloud_Delete_Request_fields

namespace CCloud_EnumerateUserFiles_Request_fields {
    inline constexpr int appid = 1;
    inline constexpr int extended_details = 2;
    inline constexpr int count = 3;
    inline constexpr int start_index = 4;
} // namespace CCloud_EnumerateUserFiles_Request_fields

namespace CCloud_EnumerateUserFiles_Response_fields {
    inline constexpr int files = 1;
    inline constexpr int total_files = 2;
} // namespace CCloud_EnumerateUserFiles_Response_fields

namespace CCloud_GetFileDetails_Request_fields {
    inline constexpr int ugcid = 1;
    inline constexpr int appid = 2;
} // namespace CCloud_GetFileDetails_Request_fields

namespace CCloud_GetFileDetails_Response_fields {
    inline constexpr int details = 1;
} // namespace CCloud_GetFileDetails_Response_fields

namespace CCloud_GetUploadServerInfo_Request_fields {
    inline constexpr int appid = 1;
} // namespace CCloud_GetUploadServerInfo_Request_fields

namespace CCloud_GetUploadServerInfo_Response_fields {
    inline constexpr int server_url = 1;
} // namespace CCloud_GetUploadServerInfo_Response_fields

namespace CCloud_UserFile_fields {
    inline constexpr int appid = 1;
    inline constexpr int ugcid = 2;
    inline constexpr int filename = 3;
    inline constexpr int timestamp = 4;
    inline constexpr int file_size = 5;
    inline constexpr int url = 6;
    inline constexpr int steamid_creator = 7;
} // namespace CCloud_UserFile_fields

namespace CCommunity_ClanAnnouncementInfo_fields {
    inline constexpr int gid = 1;
    inline constexpr int clanid = 2;
    inline constexpr int posterid = 3;
    inline constexpr int headline = 4;
    inline constexpr int posttime = 5;
    inline constexpr int updatetime = 6;
    inline constexpr int body = 7;
    inline constexpr int commentcount = 8;
    inline constexpr int tags = 9;
    inline constexpr int language = 10;
    inline constexpr int hidden = 11;
    inline constexpr int forum_topic_id = 12;
} // namespace CCommunity_ClanAnnouncementInfo_fields

namespace CCommunity_GetClanAnnouncements_Request_fields {
    inline constexpr int steamid = 1;
    inline constexpr int offset = 2;
    inline constexpr int count = 3;
    inline constexpr int maxchars = 4;
    inline constexpr int strip_html = 5;
    inline constexpr int required_tags = 6;
    inline constexpr int require_no_tags = 7;
    inline constexpr int language_preference = 8;
    inline constexpr int hidden_only = 9;
    inline constexpr int only_gid = 10;
    inline constexpr int rtime_oldest_date = 11;
    inline constexpr int include_hidden = 12;
    inline constexpr int include_partner_events = 13;
} // namespace CCommunity_GetClanAnnouncements_Request_fields

namespace CCommunity_GetClanAnnouncements_Response_fields {
    inline constexpr int maxchars = 1;
    inline constexpr int strip_html = 2;
    inline constexpr int announcements = 3;
} // namespace CCommunity_GetClanAnnouncements_Response_fields

namespace CDOTABroadcastMsg_fields {
    inline constexpr int type = 1;
    inline constexpr int msg = 2;
} // namespace CDOTABroadcastMsg_fields

namespace CDOTABroadcastMsg_LANLobbyReply_fields {
    inline constexpr int account_id = 1;
    inline constexpr int player_name = 2;
} // namespace CDOTABroadcastMsg_LANLobbyReply_fields

namespace CDOTABroadcasterInfo_fields {
    inline constexpr int account_id = 1;
    inline constexpr int server_steam_id = 2;
    inline constexpr int live = 3;
    inline constexpr int team_name_radiant = 4;
    inline constexpr int team_name_dire = 5;
    inline constexpr int series_game = 7;
    inline constexpr int upcoming_broadcast_timestamp = 9;
    inline constexpr int allow_live_video = 10;
    inline constexpr int node_type = 11;
    inline constexpr int node_name = 12;
} // namespace CDOTABroadcasterInfo_fields

namespace CDOTAClientHardwareSpecs_fields {
    inline constexpr int logical_processors = 1;
    inline constexpr int cpu_cycles_per_second = 2;
    inline constexpr int total_physical_memory = 3;
    inline constexpr int is_64_bit_os = 4;
    inline constexpr int upload_measurement = 5;
    inline constexpr int prefer_not_host = 6;
    inline constexpr int crc = 7;
} // namespace CDOTAClientHardwareSpecs_fields

namespace CDOTAClientMsg_AbilityAlert_fields {
    inline constexpr int ability_entindex = 1;
    inline constexpr int ctrl_held = 2;
    inline constexpr int owner_entindex = 3;
    inline constexpr int ability_id = 4;
    inline constexpr int primary_charges = 5;
    inline constexpr int secondary_charges = 6;
    inline constexpr int reclaim_time = 7;
} // namespace CDOTAClientMsg_AbilityAlert_fields

namespace CDOTAClientMsg_AbilityDraftRequestAbility_fields {
    inline constexpr int requested_ability_id = 1;
    inline constexpr int ctrl_is_down = 2;
    inline constexpr int requested_hero_id = 3;
    inline constexpr int requested_facet_key = 4;
} // namespace CDOTAClientMsg_AbilityDraftRequestAbility_fields

namespace CDOTAClientMsg_AbilitySpecificChannelRequiresHalt_fields {
    inline constexpr int ability_id = 1;
    inline constexpr int default_ = 2;
    inline constexpr int enabled = 3;
} // namespace CDOTAClientMsg_AbilitySpecificChannelRequiresHalt_fields

namespace CDOTAClientMsg_AddCommunicationsBlockMarker_fields {
    inline constexpr int target_player_id = 1;
} // namespace CDOTAClientMsg_AddCommunicationsBlockMarker_fields

namespace CDOTAClientMsg_AddCommunicationsReportMarker_fields {
    inline constexpr int target_player_id = 1;
} // namespace CDOTAClientMsg_AddCommunicationsReportMarker_fields

namespace CDOTAClientMsg_AddOverwatchReportMarker_fields {
    inline constexpr int target_player_id = 1;
    inline constexpr int reason = 2;
    inline constexpr int seconds_ago = 4;
} // namespace CDOTAClientMsg_AddOverwatchReportMarker_fields

namespace CDOTAClientMsg_AghsStatusAlert_fields {
    inline constexpr int source_player_id = 1;
    inline constexpr int target_player_id = 2;
    inline constexpr int target_entindex = 3;
    inline constexpr int alert_type = 4;
} // namespace CDOTAClientMsg_AghsStatusAlert_fields

namespace CDOTAClientMsg_AspectRatio_fields {
    inline constexpr int ratio = 1;
} // namespace CDOTAClientMsg_AspectRatio_fields

namespace CDOTAClientMsg_AutoCourierExecute_fields {
    inline constexpr int target_entindex = 1;
    inline constexpr int is_auto_deliver = 2;
} // namespace CDOTAClientMsg_AutoCourierExecute_fields

namespace CDOTAClientMsg_BeginLastHitChallenge_fields {
    inline constexpr int chosen_lane = 1;
    inline constexpr int helper_enabled = 2;
} // namespace CDOTAClientMsg_BeginLastHitChallenge_fields

namespace CDOTAClientMsg_BrewmasterAssignScepterItem_fields {
    inline constexpr int brewling = 1;
    inline constexpr int item_entindex = 2;
} // namespace CDOTAClientMsg_BrewmasterAssignScepterItem_fields

namespace CDOTAClientMsg_BroadcasterUsingAssistedCameraOperator_fields {
    inline constexpr int enabled = 1;
} // namespace CDOTAClientMsg_BroadcasterUsingAssistedCameraOperator_fields

namespace CDOTAClientMsg_BroadcasterUsingCameraman_fields {
    inline constexpr int cameraman = 1;
} // namespace CDOTAClientMsg_BroadcasterUsingCameraman_fields

namespace CDOTAClientMsg_CameraZoomAmount_fields {
    inline constexpr int zoom_amount = 1;
} // namespace CDOTAClientMsg_CameraZoomAmount_fields

namespace CDOTAClientMsg_ChallengeReroll_fields {
    inline constexpr int event_id = 1;
    inline constexpr int slot_id = 2;
    inline constexpr int sequence_id = 3;
    inline constexpr int hero_id = 4;
} // namespace CDOTAClientMsg_ChallengeReroll_fields

namespace CDOTAClientMsg_ChallengeSelect_fields {
    inline constexpr int event_id = 1;
    inline constexpr int slot_id = 2;
    inline constexpr int sequence_id = 3;
} // namespace CDOTAClientMsg_ChallengeSelect_fields

namespace CDOTAClientMsg_ChannelRequiresHalt_fields {
    inline constexpr int enabled = 1;
} // namespace CDOTAClientMsg_ChannelRequiresHalt_fields

namespace CDOTAClientMsg_ChatMessage_fields {
    inline constexpr int channel_type = 1;
    inline constexpr int message_text = 2;
} // namespace CDOTAClientMsg_ChatMessage_fields

namespace CDOTAClientMsg_ChatWheel_fields {
    inline constexpr int chat_message_id = 1;
    inline constexpr int param_hero_id = 2;
    inline constexpr int emoticon_id = 3;
} // namespace CDOTAClientMsg_ChatWheel_fields

namespace CDOTAClientMsg_ChooseAbilityImbue_fields {
    inline constexpr int ability_to_imbue = 1;
} // namespace CDOTAClientMsg_ChooseAbilityImbue_fields

namespace CDOTAClientMsg_ChooseAghanimUpgrade_fields {
    inline constexpr int aghanim_id = 1;
    inline constexpr int scepter = 2;
    inline constexpr int target_entindex = 3;
} // namespace CDOTAClientMsg_ChooseAghanimUpgrade_fields

namespace CDOTAClientMsg_ChooseCraftedNeutralItem_fields {
    inline constexpr int neutral_item_index = 1;
    inline constexpr int item_tier = 2;
    inline constexpr int enhancement_index = 3;
} // namespace CDOTAClientMsg_ChooseCraftedNeutralItem_fields

namespace CDOTAClientMsg_ChooseDeityBlessing_fields {
    inline constexpr int blessing = 1;
} // namespace CDOTAClientMsg_ChooseDeityBlessing_fields

namespace CDOTAClientMsg_ChooseNeutralItem_fields {
    inline constexpr int neutral_item_index = 1;
    inline constexpr int target_entindex = 2;
    inline constexpr int slot_index = 3;
} // namespace CDOTAClientMsg_ChooseNeutralItem_fields

namespace CDOTAClientMsg_ClickedBuff_fields {
    inline constexpr int buff_internal_index = 1;
    inline constexpr int target_entindex = 2;
} // namespace CDOTAClientMsg_ClickedBuff_fields

namespace CDOTAClientMsg_CoinWager_fields {
    inline constexpr int wager_amount = 1;
} // namespace CDOTAClientMsg_CoinWager_fields

namespace CDOTAClientMsg_CoinWagerToken_fields {
    inline constexpr int wager_token_item_id = 1;
} // namespace CDOTAClientMsg_CoinWagerToken_fields

namespace CDOTAClientMsg_ContextualTips_Subscribe_fields {
    inline constexpr int tips = 1;
} // namespace CDOTAClientMsg_ContextualTips_Subscribe_fields

namespace CDOTAClientMsg_ContextualTips_Subscribe_Entry_fields {
    inline constexpr int unsubscribe = 1;
    inline constexpr int tip_id = 2;
    inline constexpr int prior_display_count = 3;
    inline constexpr int variants_seen = 4;
} // namespace CDOTAClientMsg_ContextualTips_Subscribe_Entry_fields

namespace CDOTAClientMsg_DamageReport_fields {
    inline constexpr int target_hero_id = 1;
    inline constexpr int source_hero_id = 2;
    inline constexpr int damage_amount = 3;
    inline constexpr int broadcast = 4;
} // namespace CDOTAClientMsg_DamageReport_fields

namespace CDOTAClientMsg_DemoHero_fields {
    inline constexpr int item_def = 1;
    inline constexpr int item_style = 2;
} // namespace CDOTAClientMsg_DemoHero_fields

namespace CDOTAClientMsg_DismissAllStatPopups_fields {
    inline constexpr int dismissallmsg = 1;
} // namespace CDOTAClientMsg_DismissAllStatPopups_fields

namespace CDOTAClientMsg_DuelAccepted_fields {
    inline constexpr int challenger_player_id = 1;
    inline constexpr int accepter_player_id = 2;
} // namespace CDOTAClientMsg_DuelAccepted_fields

namespace CDOTAClientMsg_EmptyItemSlotAlert_fields {
    inline constexpr int target_entindex = 1;
    inline constexpr int slot_index = 2;
} // namespace CDOTAClientMsg_EmptyItemSlotAlert_fields

namespace CDOTAClientMsg_EmptyTeleportAlert_fields {
    inline constexpr int target_entindex = 1;
} // namespace CDOTAClientMsg_EmptyTeleportAlert_fields

namespace CDOTAClientMsg_EnemyItemAlert_fields {
    inline constexpr int item_entindex = 1;
    inline constexpr int rune_type = 2;
    inline constexpr int item_level = 3;
    inline constexpr int primary_charges = 4;
    inline constexpr int secondary_charges = 5;
    inline constexpr int ability_id = 6;
    inline constexpr int owner_entindex = 7;
} // namespace CDOTAClientMsg_EnemyItemAlert_fields

namespace CDOTAClientMsg_EventCNY2015Cmd_fields {
    inline constexpr int data = 1;
} // namespace CDOTAClientMsg_EventCNY2015Cmd_fields

namespace CDOTAClientMsg_EventPointsTip_fields {
    inline constexpr int recipient_player_id = 1;
} // namespace CDOTAClientMsg_EventPointsTip_fields

namespace CDOTAClientMsg_ExecuteOrders_fields {
    inline constexpr int orders = 1;
    inline constexpr int last_order_latency = 2;
} // namespace CDOTAClientMsg_ExecuteOrders_fields

namespace CDOTAClientMsg_FacetAlert_fields {
    inline constexpr int facet_strhash = 1;
    inline constexpr int hero_entindex = 2;
    inline constexpr int ctrl_held = 3;
} // namespace CDOTAClientMsg_FacetAlert_fields

namespace CDOTAClientMsg_FillEmptySlotsWithBots_fields {
    inline constexpr int fillwithbots = 1;
} // namespace CDOTAClientMsg_FillEmptySlotsWithBots_fields

namespace CDOTAClientMsg_FlipCoin_fields {
    inline constexpr int channel_type = 1;
} // namespace CDOTAClientMsg_FlipCoin_fields

namespace CDOTAClientMsg_GiftEveryone_fields {
    inline constexpr int item_def_index = 1;
} // namespace CDOTAClientMsg_GiftEveryone_fields

namespace CDOTAClientMsg_GiftPlayer_fields {
    inline constexpr int target_player_id = 1;
    inline constexpr int item_def_index = 2;
} // namespace CDOTAClientMsg_GiftPlayer_fields

namespace CDOTAClientMsg_GlyphAlert_fields {
    inline constexpr int negative = 1;
} // namespace CDOTAClientMsg_GlyphAlert_fields

namespace CDOTAClientMsg_GuideSelectOption_fields {
    inline constexpr int option = 1;
    inline constexpr int force_recalculate = 2;
} // namespace CDOTAClientMsg_GuideSelectOption_fields

namespace CDOTAClientMsg_GuideSelected_fields {
    inline constexpr int guide_workshop_id = 1;
    inline constexpr int is_plus_guide = 2;
} // namespace CDOTAClientMsg_GuideSelected_fields

namespace CDOTAClientMsg_HPManaAlert_fields {
    inline constexpr int target_entindex = 1;
    inline constexpr int show_raw_values = 2;
} // namespace CDOTAClientMsg_HPManaAlert_fields

namespace CDOTAClientMsg_HelpTipSystemStateChanged_fields {
    inline constexpr int tip_displayed = 1;
} // namespace CDOTAClientMsg_HelpTipSystemStateChanged_fields

namespace CDOTAClientMsg_HeroStatueLike_fields {
    inline constexpr int owner_player_id = 1;
} // namespace CDOTAClientMsg_HeroStatueLike_fields

namespace CDOTAClientMsg_InnateAlert_fields {
    inline constexpr int ability_entindex = 1;
    inline constexpr int ctrl_held = 2;
} // namespace CDOTAClientMsg_InnateAlert_fields

namespace CDOTAClientMsg_InteractionChannelsRequireHalt_fields {
    inline constexpr int enabled = 1;
} // namespace CDOTAClientMsg_InteractionChannelsRequireHalt_fields

namespace CDOTAClientMsg_ItemAlert_fields {
    inline constexpr int item_alert = 1;
} // namespace CDOTAClientMsg_ItemAlert_fields

namespace CDOTAClientMsg_KillcamDamageTaken_fields {
    inline constexpr int target_entindex = 1;
    inline constexpr int damage_taken = 2;
    inline constexpr int item_type = 3;
    inline constexpr int item_ability_id = 4;
    inline constexpr int hero_name = 5;
    inline constexpr int damage_color = 6;
} // namespace CDOTAClientMsg_KillcamDamageTaken_fields

namespace CDOTAClientMsg_MadstoneAlert_fields {
    inline constexpr int target_entindex = 1;
} // namespace CDOTAClientMsg_MadstoneAlert_fields

namespace CDOTAClientMsg_MakeTeamCaptain_fields {
    inline constexpr int player_id = 1;
} // namespace CDOTAClientMsg_MakeTeamCaptain_fields

namespace CDOTAClientMsg_MapLine_fields {
    inline constexpr int mapline = 1;
} // namespace CDOTAClientMsg_MapLine_fields

namespace CDOTAClientMsg_MapPing_fields {
    inline constexpr int location_ping = 1;
} // namespace CDOTAClientMsg_MapPing_fields

namespace CDOTAClientMsg_ModifierAlert_fields {
    inline constexpr int buff_internal_index = 1;
    inline constexpr int target_entindex = 2;
} // namespace CDOTAClientMsg_ModifierAlert_fields

namespace CDOTAClientMsg_MonsterHunter_HuntAlert_fields {
    inline constexpr int investigation_state_index = 1;
    inline constexpr int ctrl_pressed = 2;
} // namespace CDOTAClientMsg_MonsterHunter_HuntAlert_fields

namespace CDOTAClientMsg_MonsterHunter_SelectInvestigation_fields {
    inline constexpr int investigation_index = 1;
} // namespace CDOTAClientMsg_MonsterHunter_SelectInvestigation_fields

namespace CDOTAClientMsg_NetworkStats_fields {
    inline constexpr int tick = 1;
    inline constexpr int missed_snapshot_rate = 2;
} // namespace CDOTAClientMsg_NetworkStats_fields

namespace CDOTAClientMsg_NeutralCampAlert_fields {
    inline constexpr int spawner_entindex = 1;
    inline constexpr int unit_entindex = 2;
    inline constexpr int stack_request = 3;
} // namespace CDOTAClientMsg_NeutralCampAlert_fields

namespace CDOTAClientMsg_PauseGameOrder_fields {
    inline constexpr int order_id = 1;
    inline constexpr int data = 2;
} // namespace CDOTAClientMsg_PauseGameOrder_fields

namespace CDOTAClientMsg_PerfReport_fields {
    inline constexpr int average_frame_time = 1;
    inline constexpr int max_frame_time = 2;
    inline constexpr int average_compute_time = 3;
    inline constexpr int max_compute_time = 4;
    inline constexpr int average_client_tick_time = 5;
    inline constexpr int max_client_tick_time = 6;
    inline constexpr int average_client_simulate_time = 7;
    inline constexpr int max_client_simulate_time = 8;
    inline constexpr int average_output_time = 9;
    inline constexpr int max_output_time = 10;
    inline constexpr int average_wait_for_rendering_to_complete_time = 11;
    inline constexpr int max_wait_for_rendering_to_complete_time = 12;
    inline constexpr int average_swap_time = 13;
    inline constexpr int max_swap_time = 14;
    inline constexpr int average_frame_update_time = 15;
    inline constexpr int max_frame_update_time = 16;
    inline constexpr int average_idle_time = 17;
    inline constexpr int max_idle_time = 18;
    inline constexpr int average_input_processing_time = 19;
    inline constexpr int max_input_processing_time = 20;
    inline constexpr int average_missed_snapshot_rate = 21;
    inline constexpr int max_missed_snapshot_rate = 22;
} // namespace CDOTAClientMsg_PerfReport_fields

namespace CDOTAClientMsg_PlayerBounty_fields {
    inline constexpr int player_id = 1;
} // namespace CDOTAClientMsg_PlayerBounty_fields

namespace CDOTAClientMsg_PlayerDraftPick_fields {
    inline constexpr int player_id = 1;
} // namespace CDOTAClientMsg_PlayerDraftPick_fields

namespace CDOTAClientMsg_PlayerDraftPreferRole_fields {
    inline constexpr int role_idx = 1;
    inline constexpr int desired = 2;
} // namespace CDOTAClientMsg_PlayerDraftPreferRole_fields

namespace CDOTAClientMsg_PlayerDraftPreferTeam_fields {
    inline constexpr int team = 1;
} // namespace CDOTAClientMsg_PlayerDraftPreferTeam_fields

namespace CDOTAClientMsg_PlayerDraftSuggest_fields {
    inline constexpr int player_id = 1;
} // namespace CDOTAClientMsg_PlayerDraftSuggest_fields

namespace CDOTAClientMsg_PlayerShowCase_fields {
    inline constexpr int showcase = 1;
} // namespace CDOTAClientMsg_PlayerShowCase_fields

namespace CDOTAClientMsg_QuestStatus_fields {
    inline constexpr int quest_id = 1;
    inline constexpr int challenge_id = 2;
    inline constexpr int progress = 3;
    inline constexpr int goal = 4;
    inline constexpr int query = 5;
    inline constexpr int fail_gametime = 6;
    inline constexpr int item_ability_id = 7;
} // namespace CDOTAClientMsg_QuestStatus_fields

namespace CDOTAClientMsg_QuickBuyAlert_fields {
    inline constexpr int item_ability_id = 1;
    inline constexpr int gold_cost = 2;
    inline constexpr int item_cooldown_seconds = 3;
    inline constexpr int show_buyback = 4;
} // namespace CDOTAClientMsg_QuickBuyAlert_fields

namespace CDOTAClientMsg_RadarAlert_fields {
    inline constexpr int negative = 1;
} // namespace CDOTAClientMsg_RadarAlert_fields

namespace CDOTAClientMsg_RankWager_fields {
    inline constexpr int announce_wager = 1;
} // namespace CDOTAClientMsg_RankWager_fields

namespace CDOTAClientMsg_RecordVote_fields {
    inline constexpr int choice_index = 1;
} // namespace CDOTAClientMsg_RecordVote_fields

namespace CDOTAClientMsg_RequestBulkCombatLog_fields {
    inline constexpr int game_time = 1;
    inline constexpr int duration = 2;
    inline constexpr int recent_player_death = 3;
    inline constexpr int player_id = 4;
} // namespace CDOTAClientMsg_RequestBulkCombatLog_fields

namespace CDOTAClientMsg_RerollNeutralItem_fields {
    inline constexpr int target_entindex = 1;
    inline constexpr int slot_index = 2;
} // namespace CDOTAClientMsg_RerollNeutralItem_fields

namespace CDOTAClientMsg_RollDice_fields {
    inline constexpr int channel_type = 1;
    inline constexpr int roll_min = 2;
    inline constexpr int roll_max = 3;
} // namespace CDOTAClientMsg_RollDice_fields

namespace CDOTAClientMsg_RoshanTimer_fields {
    inline constexpr int negative = 1;
} // namespace CDOTAClientMsg_RoshanTimer_fields

namespace CDOTAClientMsg_SalutePlayer_fields {
    inline constexpr int target_player_id = 1;
    inline constexpr int event_id = 2;
} // namespace CDOTAClientMsg_SalutePlayer_fields

namespace CDOTAClientMsg_SearchString_fields {
    inline constexpr int search = 1;
} // namespace CDOTAClientMsg_SearchString_fields

namespace CDOTAClientMsg_SelectOverworldID_fields {
    inline constexpr int overworld_id = 1;
} // namespace CDOTAClientMsg_SelectOverworldID_fields

namespace CDOTAClientMsg_SelectOverworldTokenRewards_fields {
    inline constexpr int token_ids = 1;
} // namespace CDOTAClientMsg_SelectOverworldTokenRewards_fields

namespace CDOTAClientMsg_SendStatPopup_fields {
    inline constexpr int statpopup = 1;
} // namespace CDOTAClientMsg_SendStatPopup_fields

namespace CDOTAClientMsg_SetCavernMapVariant_fields {
    inline constexpr int map_variant = 1;
} // namespace CDOTAClientMsg_SetCavernMapVariant_fields

namespace CDOTAClientMsg_SetDesiredWardPlacement_fields {
    inline constexpr int ward_index = 1;
    inline constexpr int ward_x = 2;
    inline constexpr int ward_y = 3;
} // namespace CDOTAClientMsg_SetDesiredWardPlacement_fields

namespace CDOTAClientMsg_SetEnemyStartingPosition_fields {
    inline constexpr int enemy_player_id = 1;
    inline constexpr int enemy_starting_position = 2;
} // namespace CDOTAClientMsg_SetEnemyStartingPosition_fields

namespace CDOTAClientMsg_SetUnitShareFlag_fields {
    inline constexpr int player_id = 1;
    inline constexpr int flag = 2;
    inline constexpr int state = 3;
} // namespace CDOTAClientMsg_SetUnitShareFlag_fields

namespace CDOTAClientMsg_ShopViewMode_fields {
    inline constexpr int mode = 1;
} // namespace CDOTAClientMsg_ShopViewMode_fields

namespace CDOTAClientMsg_SpecialAbility_fields {
    inline constexpr int ability_index = 1;
    inline constexpr int target_entindex = 2;
} // namespace CDOTAClientMsg_SpecialAbility_fields

namespace CDOTAClientMsg_SuggestItemGetVariants_fields {
    inline constexpr int is_out_of_items = 1;
} // namespace CDOTAClientMsg_SuggestItemGetVariants_fields

namespace CDOTAClientMsg_SuggestItemPreference_fields {
    inline constexpr int item_id = 1;
    inline constexpr int preference = 2;
} // namespace CDOTAClientMsg_SuggestItemPreference_fields

namespace CDOTAClientMsg_SuggestItemRefresh_fields {
    inline constexpr int is_out_of_items = 1;
} // namespace CDOTAClientMsg_SuggestItemRefresh_fields

namespace CDOTAClientMsg_SuggestItemSelectVariant_fields {
    inline constexpr int variant = 1;
} // namespace CDOTAClientMsg_SuggestItemSelectVariant_fields

namespace CDOTAClientMsg_SwapAccept_fields {
    inline constexpr int player_id = 1;
} // namespace CDOTAClientMsg_SwapAccept_fields

namespace CDOTAClientMsg_SwapRequest_fields {
    inline constexpr int player_id = 1;
} // namespace CDOTAClientMsg_SwapRequest_fields

namespace CDOTAClientMsg_TalentTreeAlert_fields {
    inline constexpr int target_entindex = 1;
    inline constexpr int ability_id = 2;
    inline constexpr int slot = 3;
    inline constexpr int learned = 4;
} // namespace CDOTAClientMsg_TalentTreeAlert_fields

namespace CDOTAClientMsg_TeleportRequiresHalt_fields {
    inline constexpr int enabled = 1;
} // namespace CDOTAClientMsg_TeleportRequiresHalt_fields

namespace CDOTAClientMsg_TimerAlert_fields {
    inline constexpr int timer_alert_type = 1;
} // namespace CDOTAClientMsg_TimerAlert_fields

namespace CDOTAClientMsg_TipAlert_fields {
    inline constexpr int tip_text = 1;
} // namespace CDOTAClientMsg_TipAlert_fields

namespace CDOTAClientMsg_ToggleAutoattack_fields {
    inline constexpr int mode = 1;
    inline constexpr int show_message = 2;
} // namespace CDOTAClientMsg_ToggleAutoattack_fields

namespace CDOTAClientMsg_TormentorTimer_fields {
    inline constexpr int negative = 1;
} // namespace CDOTAClientMsg_TormentorTimer_fields

namespace CDOTAClientMsg_UnitsAutoAttackAfterSpell_fields {
    inline constexpr int enabled = 1;
} // namespace CDOTAClientMsg_UnitsAutoAttackAfterSpell_fields

namespace CDOTAClientMsg_UpdateAutoCourierSettings_fields {
    inline constexpr int auto_deliver = 1;
} // namespace CDOTAClientMsg_UpdateAutoCourierSettings_fields

namespace CDOTAClientMsg_UpdateQuickBuy_fields {
    inline constexpr int items = 1;
    inline constexpr int goal_item_ability_ids = 2;
} // namespace CDOTAClientMsg_UpdateQuickBuy_fields

namespace CDOTAClientMsg_UpdateQuickBuyItem_fields {
    inline constexpr int item_ability_id = 1;
    inline constexpr int purchasable = 2;
    inline constexpr int top_level_item_ability_id = 3;
} // namespace CDOTAClientMsg_UpdateQuickBuyItem_fields

namespace CDOTAClientMsg_VersusScene_PlayerBehavior_fields {
    inline constexpr int behavior = 1;
    inline constexpr int play_activity = 2;
    inline constexpr int chat_wheel = 3;
    inline constexpr int playback_rate = 4;
} // namespace CDOTAClientMsg_VersusScene_PlayerBehavior_fields

namespace CDOTAClientMsg_WillPurchaseAlert_fields {
    inline constexpr int item_ability_id = 1;
    inline constexpr int gold_remaining = 2;
    inline constexpr int suggestion_player_id = 3;
} // namespace CDOTAClientMsg_WillPurchaseAlert_fields

namespace CDOTAClientMsg_WorldLine_fields {
    inline constexpr int worldline = 1;
} // namespace CDOTAClientMsg_WorldLine_fields

namespace CDOTAClientMsg_XPAlert_fields {
    inline constexpr int target_entindex = 1;
    inline constexpr int damage_taken = 2;
} // namespace CDOTAClientMsg_XPAlert_fields

namespace CDOTALobbyMatchQualityData_fields {
    inline constexpr int overall_quality = 1;
    inline constexpr int team_balance = 2;
    inline constexpr int match_skill_range = 3;
    inline constexpr int match_behavior = 4;
} // namespace CDOTALobbyMatchQualityData_fields

namespace CDOTALuaModifierEntry_fields {
    inline constexpr int modifier_type = 1;
    inline constexpr int modifier_filename = 2;
} // namespace CDOTALuaModifierEntry_fields

namespace CDOTAMatchMetadata_fields {
    inline constexpr int def_index = 1;
    inline constexpr int quality = 2;
    inline constexpr int attribute = 3;
    inline constexpr int style = 4;
    inline constexpr int equipped_state = 5;
} // namespace CDOTAMatchMetadata_fields

namespace CDOTAMatchMetadataFile_fields {
    inline constexpr int version = 1;
    inline constexpr int match_id = 2;
    inline constexpr int metadata = 3;
    inline constexpr int private_metadata = 5;
} // namespace CDOTAMatchMetadataFile_fields

namespace CDOTAMatchPrivateMetadata_fields {
    inline constexpr int id = 1;
    inline constexpr int name = 2;
} // namespace CDOTAMatchPrivateMetadata_fields

namespace CDOTAModifierBuffTableEntry_fields {
    inline constexpr int entry_type = 1;
    inline constexpr int parent = 2;
    inline constexpr int index = 3;
    inline constexpr int serial_num = 4;
    inline constexpr int modifier_class = 5;
    inline constexpr int ability_level = 6;
    inline constexpr int stack_count = 7;
    inline constexpr int creation_time = 8;
    inline constexpr int duration = 9;
    inline constexpr int caster = 10;
    inline constexpr int ability = 11;
    inline constexpr int armor = 12;
    inline constexpr int fade_time = 13;
    inline constexpr int subtle = 14;
    inline constexpr int channel_time = 15;
    inline constexpr int v_start = 16;
    inline constexpr int v_end = 17;
    inline constexpr int portal_loop_appear = 18;
    inline constexpr int portal_loop_disappear = 19;
    inline constexpr int hero_loop_appear = 20;
    inline constexpr int hero_loop_disappear = 21;
    inline constexpr int movement_speed = 22;
    inline constexpr int aura = 23;
    inline constexpr int activity = 24;
    inline constexpr int damage = 25;
    inline constexpr int range = 26;
    inline constexpr int dd_modifier_index = 27;
    inline constexpr int dd_ability_id = 28;
    inline constexpr int illusion_label = 29;
    inline constexpr int active = 30;
    inline constexpr int player_ids = 31;
    inline constexpr int lua_name = 32;
    inline constexpr int attack_speed = 33;
    inline constexpr int aura_owner = 34;
    inline constexpr int bonus_all_stats = 35;
    inline constexpr int bonus_health = 36;
    inline constexpr int bonus_mana = 37;
    inline constexpr int custom_entity = 38;
    inline constexpr int aura_within_range = 39;
    inline constexpr int move_slow = 40;
    inline constexpr int has_scepter = 41;
    inline constexpr int has_shard = 42;
    inline constexpr int custom_int_values = 43;
    inline constexpr int custom_float_values = 44;
    inline constexpr int effectiveness = 45;
} // namespace CDOTAModifierBuffTableEntry_fields

namespace CDOTAMsg_CoachHUDPing_fields {
    inline constexpr int x = 1;
    inline constexpr int y = 2;
    inline constexpr int tgtpath = 3;
} // namespace CDOTAMsg_CoachHUDPing_fields

namespace CDOTAMsg_DismissAllStatPopups_fields {
    inline constexpr int time_delay = 1;
} // namespace CDOTAMsg_DismissAllStatPopups_fields

namespace CDOTAMsg_ItemAlert_fields {
    inline constexpr int x = 1;
    inline constexpr int y = 2;
    inline constexpr int item_ability_id = 3;
} // namespace CDOTAMsg_ItemAlert_fields

namespace CDOTAMsg_LocationPing_fields {
    inline constexpr int x = 1;
    inline constexpr int y = 2;
    inline constexpr int target = 3;
    inline constexpr int direct_ping = 4;
    inline constexpr int type = 5;
    inline constexpr int ping_source = 6;
    inline constexpr int waypoint_path = 7;
} // namespace CDOTAMsg_LocationPing_fields

namespace CDOTAMsg_MapLine_fields {
    inline constexpr int x = 1;
    inline constexpr int y = 2;
    inline constexpr int initial = 3;
} // namespace CDOTAMsg_MapLine_fields

namespace CDOTAMsg_PingWaypointPath_fields {
    inline constexpr int x = 1;
    inline constexpr int y = 2;
    inline constexpr int grid_nav_directions = 3;
} // namespace CDOTAMsg_PingWaypointPath_fields

namespace CDOTAMsg_SendStatPopup_fields {
    inline constexpr int style = 1;
    inline constexpr int stat_strings = 2;
    inline constexpr int stat_images = 3;
    inline constexpr int stat_image_types = 4;
    inline constexpr int duration = 5;
    inline constexpr int use_html = 6;
    inline constexpr int movie_name = 7;
} // namespace CDOTAMsg_SendStatPopup_fields

namespace CDOTAMsg_UnitOrder_fields {
    inline constexpr int order_type = 2;
    inline constexpr int units = 3;
    inline constexpr int target_index = 4;
    inline constexpr int ability_index = 5;
    inline constexpr int position = 6;
    inline constexpr int sequence_number = 8;
    inline constexpr int flags = 9;
} // namespace CDOTAMsg_UnitOrder_fields

namespace CDOTAMsg_WorldLine_fields {
    inline constexpr int x = 1;
    inline constexpr int y = 2;
    inline constexpr int z = 3;
    inline constexpr int initial = 4;
    inline constexpr int end = 5;
} // namespace CDOTAMsg_WorldLine_fields

namespace CDOTAReplayDownloadInfo_fields {
    inline constexpr int timestamp = 1;
    inline constexpr int description = 2;
} // namespace CDOTAReplayDownloadInfo_fields

namespace CDOTASaveGame_fields {
    inline constexpr int team = 1;
    inline constexpr int name = 2;
    inline constexpr int hero = 3;
} // namespace CDOTASaveGame_fields

namespace CDOTASpeechMatchOnClient_fields {
    inline constexpr int speech_concept = 1;
    inline constexpr int recipient_type = 2;
    inline constexpr int responsequery = 3;
    inline constexpr int randomseed = 4;
} // namespace CDOTASpeechMatchOnClient_fields

namespace CDOTAUserMessage_RequestItemSuggestions_fields {
    inline constexpr int player_id = 1;
} // namespace CDOTAUserMessage_RequestItemSuggestions_fields

namespace CDOTAUserMessage_TeamCaptainChanged_fields {
    inline constexpr int team = 1;
    inline constexpr int captain_player_id = 2;
} // namespace CDOTAUserMessage_TeamCaptainChanged_fields

namespace CDOTAUserMsg_AIDebugLine_fields {
    inline constexpr int message = 1;
} // namespace CDOTAUserMsg_AIDebugLine_fields

namespace CDOTAUserMsg_AbilityDraftRequestAbility_fields {
    inline constexpr int player_id = 1;
    inline constexpr int requested_ability_id = 2;
    inline constexpr int ctrl_is_down = 3;
    inline constexpr int requested_hero_id = 4;
    inline constexpr int requested_facet_key = 5;
} // namespace CDOTAUserMsg_AbilityDraftRequestAbility_fields

namespace CDOTAUserMsg_AbilityPing_fields {
    inline constexpr int player_id = 1;
    inline constexpr int ability_id = 2;
    inline constexpr int type = 3;
    inline constexpr int cooldown_seconds = 4;
    inline constexpr int level = 5;
    inline constexpr int passive = 6;
    inline constexpr int mana_needed = 7;
    inline constexpr int entity_id = 8;
    inline constexpr int primary_charges = 9;
    inline constexpr int secondary_charges = 10;
    inline constexpr int ctrl_held = 12;
    inline constexpr int reclaim_time = 13;
    inline constexpr int owner_entity = 14;
} // namespace CDOTAUserMsg_AbilityPing_fields

namespace CDOTAUserMsg_AbilitySteal_fields {
    inline constexpr int player_id = 1;
    inline constexpr int ability_id = 2;
    inline constexpr int ability_level = 3;
} // namespace CDOTAUserMsg_AbilitySteal_fields

namespace CDOTAUserMsg_AddQuestLogEntry_fields {
    inline constexpr int npc_name = 1;
    inline constexpr int npc_dialog = 2;
} // namespace CDOTAUserMsg_AddQuestLogEntry_fields

namespace CDOTAUserMsg_AghsStatusAlert_fields {
    inline constexpr int source_player_id = 1;
    inline constexpr int target_player_id = 2;
    inline constexpr int target_entindex = 3;
    inline constexpr int alert_type = 4;
    inline constexpr int has_scepter = 5;
    inline constexpr int has_shard = 6;
} // namespace CDOTAUserMsg_AghsStatusAlert_fields

namespace CDOTAUserMsg_AllStarEvent_fields {
    inline constexpr int player_id = 1;
    inline constexpr int score_sans_kda = 2;
} // namespace CDOTAUserMsg_AllStarEvent_fields

namespace CDOTAUserMsg_BeastChat_fields {
    inline constexpr int team = 1;
    inline constexpr int format = 2;
    inline constexpr int message = 3;
    inline constexpr int target = 4;
} // namespace CDOTAUserMsg_BeastChat_fields

namespace CDOTAUserMsg_BoosterState_fields {
    inline constexpr int boosted_players = 1;
} // namespace CDOTAUserMsg_BoosterState_fields

namespace CDOTAUserMsg_BoosterStatePlayer_fields {
    inline constexpr int player_id = 1;
    inline constexpr int bonus = 2;
    inline constexpr int event_bonus = 3;
    inline constexpr int bonus_item_id = 4;
    inline constexpr int event_bonus_item_id = 5;
} // namespace CDOTAUserMsg_BoosterStatePlayer_fields

namespace CDOTAUserMsg_BotChat_fields {
    inline constexpr int player_id = 1;
    inline constexpr int message = 3;
    inline constexpr int target = 4;
    inline constexpr int team_only = 5;
} // namespace CDOTAUserMsg_BotChat_fields

namespace CDOTAUserMsg_BuyBackStateAlert_fields {
    inline constexpr int player_id = 1;
} // namespace CDOTAUserMsg_BuyBackStateAlert_fields

namespace CDOTAUserMsg_ChatEvent_fields {
    inline constexpr int type = 1;
    inline constexpr int value = 2;
    inline constexpr int playerid_1 = 3;
    inline constexpr int playerid_2 = 4;
    inline constexpr int playerid_3 = 5;
    inline constexpr int playerid_4 = 6;
    inline constexpr int playerid_5 = 7;
    inline constexpr int playerid_6 = 8;
    inline constexpr int value2 = 9;
    inline constexpr int value3 = 10;
    inline constexpr int time = 11;
} // namespace CDOTAUserMsg_ChatEvent_fields

namespace CDOTAUserMsg_ChatMessage_fields {
    inline constexpr int source_player_id = 1;
    inline constexpr int channel_type = 2;
    inline constexpr int message_text = 3;
} // namespace CDOTAUserMsg_ChatMessage_fields

namespace CDOTAUserMsg_ChatWheel_fields {
    inline constexpr int chat_message_id = 1;
    inline constexpr int player_id = 2;
    inline constexpr int account_id = 3;
    inline constexpr int param_hero_id = 4;
    inline constexpr int emoticon_id = 5;
} // namespace CDOTAUserMsg_ChatWheel_fields

namespace CDOTAUserMsg_ChatWheelCooldown_fields {
    inline constexpr int message_id = 1;
    inline constexpr int cooldown_remaining = 2;
} // namespace CDOTAUserMsg_ChatWheelCooldown_fields

namespace CDOTAUserMsg_CoachHUDPing_fields {
    inline constexpr int player_id = 1;
    inline constexpr int hud_ping = 2;
} // namespace CDOTAUserMsg_CoachHUDPing_fields

namespace CDOTAUserMsg_CombatHeroPositions_fields {
    inline constexpr int index = 1;
    inline constexpr int time = 2;
    inline constexpr int world_pos = 3;
    inline constexpr int health = 4;
} // namespace CDOTAUserMsg_CombatHeroPositions_fields

namespace CDOTAUserMsg_CombatLogBulkData_fields {
    inline constexpr int combat_entries = 1;
    inline constexpr int timestamp = 2;
    inline constexpr int duration = 3;
    inline constexpr int player_id = 4;
    inline constexpr int request_time = 5;
} // namespace CDOTAUserMsg_CombatLogBulkData_fields

namespace CDOTAUserMsg_CompendiumState_fields {
    inline constexpr int compendium_players = 1;
} // namespace CDOTAUserMsg_CompendiumState_fields

namespace CDOTAUserMsg_CompendiumStatePlayer_fields {
    inline constexpr int player_id = 1;
    inline constexpr int level = 2;
} // namespace CDOTAUserMsg_CompendiumStatePlayer_fields

namespace CDOTAUserMsg_ContextualTip_fields {
    inline constexpr int tip_id = 1;
    inline constexpr int referenced_abilities = 2;
    inline constexpr int referenced_units = 3;
    inline constexpr int panorama_classes = 4;
    inline constexpr int force_annotation = 5;
    inline constexpr int variant = 6;
    inline constexpr int int_param = 7;
    inline constexpr int int_param2 = 8;
    inline constexpr int float_param = 9;
    inline constexpr int float_param2 = 10;
    inline constexpr int string_param = 11;
    inline constexpr int string_param2 = 12;
    inline constexpr int tip_text_override = 13;
    inline constexpr int tip_annotation_override = 14;
    inline constexpr int panorama_snippet = 15;
} // namespace CDOTAUserMsg_ContextualTip_fields

namespace CDOTAUserMsg_CourierKilledAlert_fields {
    inline constexpr int item_ability_id = 1;
    inline constexpr int quantity = 2;
} // namespace CDOTAUserMsg_CourierKilledAlert_fields

namespace CDOTAUserMsg_CourierLeftFountainAlert_fields {
    inline constexpr int owning_player_id = 1;
} // namespace CDOTAUserMsg_CourierLeftFountainAlert_fields

namespace CDOTAUserMsg_CreateLinearProjectile_fields {
    inline constexpr int origin = 1;
    inline constexpr int velocity = 2;
    inline constexpr int entindex = 4;
    inline constexpr int particle_index = 5;
    inline constexpr int handle = 6;
    inline constexpr int acceleration = 7;
    inline constexpr int max_speed = 8;
    inline constexpr int fow_radius = 9;
    inline constexpr int sticky_fow_reveal = 10;
    inline constexpr int distance = 11;
    inline constexpr int colorgemcolor = 12;
    inline constexpr int particle_cp_data = 13;
} // namespace CDOTAUserMsg_CreateLinearProjectile_fields

namespace CDOTAUserMsg_CustomHeaderMessage_fields {
    inline constexpr int player_id = 1;
    inline constexpr int duration = 2;
    inline constexpr int message = 3;
    inline constexpr int value = 4;
} // namespace CDOTAUserMsg_CustomHeaderMessage_fields

namespace CDOTAUserMsg_CustomHudElement_Create_fields {
    inline constexpr int element_id = 1;
    inline constexpr int layout_filename = 2;
    inline constexpr int data = 3;
} // namespace CDOTAUserMsg_CustomHudElement_Create_fields

namespace CDOTAUserMsg_CustomHudElement_Destroy_fields {
    inline constexpr int element_id = 1;
} // namespace CDOTAUserMsg_CustomHudElement_Destroy_fields

namespace CDOTAUserMsg_CustomHudElement_Modify_fields {
    inline constexpr int element_id = 1;
    inline constexpr int modify_visible = 2;
    inline constexpr int data = 3;
} // namespace CDOTAUserMsg_CustomHudElement_Modify_fields

namespace CDOTAUserMsg_CustomMsg_fields {
    inline constexpr int message = 1;
    inline constexpr int player_id = 2;
    inline constexpr int value = 3;
} // namespace CDOTAUserMsg_CustomMsg_fields

namespace CDOTAUserMsg_DamageReport_fields {
    inline constexpr int player_id = 1;
    inline constexpr int target_hero_id = 2;
    inline constexpr int source_hero_id = 3;
    inline constexpr int damage_amount = 4;
    inline constexpr int broadcast = 5;
} // namespace CDOTAUserMsg_DamageReport_fields

namespace CDOTAUserMsg_DebugChallenge_fields {
    inline constexpr int challenge_type = 1;
    inline constexpr int challenge_query_id = 2;
    inline constexpr int event_id = 3;
    inline constexpr int instance_id = 4;
    inline constexpr int challenge_var_0 = 5;
    inline constexpr int challenge_var_1 = 6;
    inline constexpr int challenge_max_rank = 7;
} // namespace CDOTAUserMsg_DebugChallenge_fields

namespace CDOTAUserMsg_DestroyLinearProjectile_fields {
    inline constexpr int handle = 1;
} // namespace CDOTAUserMsg_DestroyLinearProjectile_fields

namespace CDOTAUserMsg_DismissAllStatPopups_fields {
    inline constexpr int dismissallmsg = 1;
} // namespace CDOTAUserMsg_DismissAllStatPopups_fields

namespace CDOTAUserMsg_DodgeTrackingProjectiles_fields {
    inline constexpr int entindex = 1;
    inline constexpr int attacks_only = 2;
} // namespace CDOTAUserMsg_DodgeTrackingProjectiles_fields

namespace CDOTAUserMsg_DuelAccepted_fields {
    inline constexpr int player_id_1 = 1;
    inline constexpr int player_id_2 = 2;
} // namespace CDOTAUserMsg_DuelAccepted_fields

namespace CDOTAUserMsg_DuelOpponentKilled_fields {
    inline constexpr int player_id_winner = 1;
    inline constexpr int player_id_loser = 2;
} // namespace CDOTAUserMsg_DuelOpponentKilled_fields

namespace CDOTAUserMsg_DuelRequested_fields {
    inline constexpr int player_id_requestor = 1;
} // namespace CDOTAUserMsg_DuelRequested_fields

namespace CDOTAUserMsg_ESArcanaCombo_fields {
    inline constexpr int ehandle = 1;
    inline constexpr int combo_count = 2;
    inline constexpr int arcana_level = 3;
} // namespace CDOTAUserMsg_ESArcanaCombo_fields

namespace CDOTAUserMsg_ESArcanaComboSummary_fields {
    inline constexpr int ehandle = 1;
    inline constexpr int combo_count = 2;
    inline constexpr int damage_amount = 3;
} // namespace CDOTAUserMsg_ESArcanaComboSummary_fields

namespace CDOTAUserMsg_EmptyItemSlotAlert_fields {
    inline constexpr int source_player_id = 1;
    inline constexpr int target_player_id = 2;
    inline constexpr int slot_index = 3;
    inline constexpr int cooldown_seconds = 4;
} // namespace CDOTAUserMsg_EmptyItemSlotAlert_fields

namespace CDOTAUserMsg_EmptyTeleportAlert_fields {
    inline constexpr int source_player_id = 1;
    inline constexpr int target_player_id = 2;
    inline constexpr int cooldown_seconds = 3;
} // namespace CDOTAUserMsg_EmptyTeleportAlert_fields

namespace CDOTAUserMsg_EnemyItemAlert_fields {
    inline constexpr int player_id = 1;
    inline constexpr int target_player_id = 2;
    inline constexpr int item_ability_id = 3;
    inline constexpr int rune_type = 4;
    inline constexpr int entity_id = 5;
    inline constexpr int item_level = 6;
    inline constexpr int primary_charges = 7;
    inline constexpr int secondary_charges = 8;
} // namespace CDOTAUserMsg_EnemyItemAlert_fields

namespace CDOTAUserMsg_FacetPing_fields {
    inline constexpr int player_id = 1;
    inline constexpr int facet_strhash = 2;
    inline constexpr int entity_id = 3;
    inline constexpr int all_chat = 4;
} // namespace CDOTAUserMsg_FacetPing_fields

namespace CDOTAUserMsg_FlipCoinResult_fields {
    inline constexpr int player_id = 1;
    inline constexpr int channel_type = 2;
    inline constexpr int result = 3;
} // namespace CDOTAUserMsg_FlipCoinResult_fields

namespace CDOTAUserMsg_FoundNeutralItem_fields {
    inline constexpr int player_id = 1;
    inline constexpr int item_ability_id = 2;
    inline constexpr int item_tier = 3;
    inline constexpr int tier_item_count = 4;
    inline constexpr int enhancement_ability_id = 5;
    inline constexpr int enhancement_level = 6;
    inline constexpr int trinket_level = 7;
} // namespace CDOTAUserMsg_FoundNeutralItem_fields

namespace CDOTAUserMsg_GamerulesStateChanged_fields {
    inline constexpr int state = 1;
} // namespace CDOTAUserMsg_GamerulesStateChanged_fields

namespace CDOTAUserMsg_GiftPlayer_fields {
    inline constexpr int source_player_id = 1;
    inline constexpr int target_player_id = 2;
    inline constexpr int gift_item_def_index = 3;
} // namespace CDOTAUserMsg_GiftPlayer_fields

namespace CDOTAUserMsg_GlobalLightColor_fields {
    inline constexpr int color = 1;
    inline constexpr int duration = 2;
} // namespace CDOTAUserMsg_GlobalLightColor_fields

namespace CDOTAUserMsg_GlobalLightDirection_fields {
    inline constexpr int direction = 1;
    inline constexpr int duration = 2;
} // namespace CDOTAUserMsg_GlobalLightDirection_fields

namespace CDOTAUserMsg_GlyphAlert_fields {
    inline constexpr int player_id = 1;
    inline constexpr int negative = 2;
} // namespace CDOTAUserMsg_GlyphAlert_fields

namespace CDOTAUserMsg_HPManaAlert_fields {
    inline constexpr int player_id = 1;
    inline constexpr int target_entindex = 2;
    inline constexpr int show_raw_values = 3;
} // namespace CDOTAUserMsg_HPManaAlert_fields

namespace CDOTAUserMsg_HalloweenDrops_fields {
    inline constexpr int item_defs = 1;
    inline constexpr int player_ids = 2;
    inline constexpr int prize_list = 3;
} // namespace CDOTAUserMsg_HalloweenDrops_fields

namespace CDOTAUserMsg_HeroRelicProgress_fields {
    inline constexpr int hero_relic_type = 1;
    inline constexpr int value = 2;
    inline constexpr int ehandle = 3;
    inline constexpr int event_id = 4;
    inline constexpr int value_display = 5;
} // namespace CDOTAUserMsg_HeroRelicProgress_fields

namespace CDOTAUserMsg_HighFiveCompleted_fields {
    inline constexpr int player_id_1 = 1;
    inline constexpr int player_id_2 = 2;
    inline constexpr int special_high_five = 3;
    inline constexpr int special_entindex = 4;
} // namespace CDOTAUserMsg_HighFiveCompleted_fields

namespace CDOTAUserMsg_HighFiveLeftHanging_fields {
    inline constexpr int player_id = 1;
} // namespace CDOTAUserMsg_HighFiveLeftHanging_fields

namespace CDOTAUserMsg_HotPotato_Created_fields {
    inline constexpr int player_id_1 = 1;
    inline constexpr int player_id_2 = 2;
} // namespace CDOTAUserMsg_HotPotato_Created_fields

namespace CDOTAUserMsg_HotPotato_Exploded_fields {
    inline constexpr int player_id = 1;
} // namespace CDOTAUserMsg_HotPotato_Exploded_fields

namespace CDOTAUserMsg_HudError_fields {
    inline constexpr int order_id = 1;
    inline constexpr int sequence_number = 2;
} // namespace CDOTAUserMsg_HudError_fields

namespace CDOTAUserMsg_InnatePing_fields {
    inline constexpr int player_id = 1;
    inline constexpr int entity_id = 2;
    inline constexpr int all_chat = 3;
} // namespace CDOTAUserMsg_InnatePing_fields

namespace CDOTAUserMsg_InvalidCommand_fields {
    inline constexpr int message = 1;
    inline constexpr int sequence_number = 2;
} // namespace CDOTAUserMsg_InvalidCommand_fields

namespace CDOTAUserMsg_ItemAlert_fields {
    inline constexpr int player_id = 1;
    inline constexpr int item_alert = 2;
} // namespace CDOTAUserMsg_ItemAlert_fields

namespace CDOTAUserMsg_ItemFound_fields {
    inline constexpr int player = 1;
    inline constexpr int quality = 2;
    inline constexpr int rarity = 3;
    inline constexpr int method = 4;
    inline constexpr int itemdef = 5;
} // namespace CDOTAUserMsg_ItemFound_fields

namespace CDOTAUserMsg_ItemPurchased_fields {
    inline constexpr int item_ability_id = 1;
    inline constexpr int from_combine = 2;
} // namespace CDOTAUserMsg_ItemPurchased_fields

namespace CDOTAUserMsg_ItemSold_fields {
    inline constexpr int item_ability_id = 1;
} // namespace CDOTAUserMsg_ItemSold_fields

namespace CDOTAUserMsg_KillEffect_fields {
    inline constexpr int victim_ent_index = 1;
    inline constexpr int killer_player_id = 2;
} // namespace CDOTAUserMsg_KillEffect_fields

namespace CDOTAUserMsg_KillcamDamageTaken_fields {
    inline constexpr int player_id = 1;
    inline constexpr int damage_taken = 2;
    inline constexpr int item_type = 3;
    inline constexpr int item_ability_id = 4;
    inline constexpr int hero_name = 5;
    inline constexpr int damage_color = 6;
} // namespace CDOTAUserMsg_KillcamDamageTaken_fields

namespace CDOTAUserMsg_LocationPing_fields {
    inline constexpr int player_id = 1;
    inline constexpr int location_ping = 2;
} // namespace CDOTAUserMsg_LocationPing_fields

namespace CDOTAUserMsg_MapLine_fields {
    inline constexpr int player_id = 1;
    inline constexpr int mapline = 2;
} // namespace CDOTAUserMsg_MapLine_fields

namespace CDOTAUserMsg_MarsArenaOfBloodAttack_fields {
    inline constexpr int source_ehandle = 1;
    inline constexpr int target_ehandle = 2;
    inline constexpr int warrior_index = 3;
} // namespace CDOTAUserMsg_MarsArenaOfBloodAttack_fields

namespace CDOTAUserMsg_MiniKillCamInfo_fields {
    inline constexpr int ability_id = 1;
    inline constexpr int damage = 2;
} // namespace CDOTAUserMsg_MiniKillCamInfo_fields

namespace CDOTAUserMsg_MiniTaunt_fields {
    inline constexpr int taunting_player_id = 1;
} // namespace CDOTAUserMsg_MiniTaunt_fields

namespace CDOTAUserMsg_MinimapDebugPoint_fields {
    inline constexpr int location = 1;
    inline constexpr int color = 2;
    inline constexpr int size = 3;
    inline constexpr int duration = 4;
    inline constexpr int index = 5;
} // namespace CDOTAUserMsg_MinimapDebugPoint_fields

namespace CDOTAUserMsg_MinimapEvent_fields {
    inline constexpr int event_type = 1;
    inline constexpr int entity_handle = 2;
    inline constexpr int x = 3;
    inline constexpr int y = 4;
    inline constexpr int duration = 5;
    inline constexpr int target_entity_handle = 6;
} // namespace CDOTAUserMsg_MinimapEvent_fields

namespace CDOTAUserMsg_ModifierAlert_fields {
    inline constexpr int player_id = 1;
    inline constexpr int class_name = 2;
    inline constexpr int stack_count = 3;
    inline constexpr int is_debuff = 4;
    inline constexpr int target_entindex = 5;
    inline constexpr int seconds_remaining = 6;
} // namespace CDOTAUserMsg_ModifierAlert_fields

namespace CDOTAUserMsg_MonsterHunter_InvestigationGameState_fields {
    inline constexpr int investigation_game_state = 1;
    inline constexpr int investigations_locked = 2;
} // namespace CDOTAUserMsg_MonsterHunter_InvestigationGameState_fields

namespace CDOTAUserMsg_MonsterHunter_InvestigationsAvailable_fields {
    inline constexpr int investigations = 1;
} // namespace CDOTAUserMsg_MonsterHunter_InvestigationsAvailable_fields

namespace CDOTAUserMsg_MoveCameraToUnit_fields {
    inline constexpr int unit_ehandle = 1;
} // namespace CDOTAUserMsg_MoveCameraToUnit_fields

namespace CDOTAUserMsg_MuertaReleaseEvent_AssignedTargetKilled_fields {
    inline constexpr int player_id_killer = 1;
    inline constexpr int player_id_target = 2;
    inline constexpr int points = 3;
    inline constexpr int points_total = 4;
    inline constexpr int last_hit = 5;
} // namespace CDOTAUserMsg_MuertaReleaseEvent_AssignedTargetKilled_fields

namespace CDOTAUserMsg_MutedPlayers_fields {
    inline constexpr int text_muted_player_ids = 1;
    inline constexpr int voice_muted_player_ids = 2;
} // namespace CDOTAUserMsg_MutedPlayers_fields

namespace CDOTAUserMsg_NeutralCampAlert_fields {
    inline constexpr int player_id = 1;
    inline constexpr int spawner_entindex = 2;
    inline constexpr int unit_entindex = 3;
    inline constexpr int stack_count = 4;
    inline constexpr int camp_type = 5;
    inline constexpr int stack_request = 6;
    inline constexpr int stack_intention = 7;
} // namespace CDOTAUserMsg_NeutralCampAlert_fields

namespace CDOTAUserMsg_NevermoreRequiem_fields {
    inline constexpr int entity_handle = 1;
    inline constexpr int lines = 2;
    inline constexpr int origin = 3;
    inline constexpr int reverse = 4;
} // namespace CDOTAUserMsg_NevermoreRequiem_fields

namespace CDOTAUserMsg_OMArcanaCombo_fields {
    inline constexpr int ehandle = 1;
    inline constexpr int multicast_amount = 2;
    inline constexpr int arcana_level = 3;
    inline constexpr int multicast_chance = 4;
} // namespace CDOTAUserMsg_OMArcanaCombo_fields

namespace CDOTAUserMsg_OutpostCaptured_fields {
    inline constexpr int outpost_entindex = 1;
    inline constexpr int team_id = 2;
} // namespace CDOTAUserMsg_OutpostCaptured_fields

namespace CDOTAUserMsg_OutpostGrantedXP_fields {
    inline constexpr int team_id = 1;
    inline constexpr int xp_amount = 2;
} // namespace CDOTAUserMsg_OutpostGrantedXP_fields

namespace CDOTAUserMsg_OverheadEvent_fields {
    inline constexpr int message_type = 1;
    inline constexpr int value = 2;
    inline constexpr int target_player_entindex = 3;
    inline constexpr int target_entindex = 4;
    inline constexpr int source_player_entindex = 5;
} // namespace CDOTAUserMsg_OverheadEvent_fields

namespace CDOTAUserMsg_PauseMinigameData_fields {
    inline constexpr int index = 1;
    inline constexpr int data = 2;
    inline constexpr int data_extra = 3;
} // namespace CDOTAUserMsg_PauseMinigameData_fields

namespace CDOTAUserMsg_Ping_fields {
    inline constexpr int ping = 2;
    inline constexpr int loss = 3;
} // namespace CDOTAUserMsg_Ping_fields

namespace CDOTAUserMsg_PingConfirmation_fields {
    inline constexpr int player_id_of_original_pinger = 1;
    inline constexpr int entity_index = 2;
    inline constexpr int icon_type = 3;
    inline constexpr int location = 4;
} // namespace CDOTAUserMsg_PingConfirmation_fields

namespace CDOTAUserMsg_PlayerDraftPick_fields {
    inline constexpr int player_id_captain = 1;
    inline constexpr int player_id_target = 2;
    inline constexpr int team = 3;
} // namespace CDOTAUserMsg_PlayerDraftPick_fields

namespace CDOTAUserMsg_PlayerDraftSuggestPick_fields {
    inline constexpr int player_id = 1;
    inline constexpr int suggestion_player_id = 2;
} // namespace CDOTAUserMsg_PlayerDraftSuggestPick_fields

namespace CDOTAUserMsg_ProjectileParticleCPData_fields {
    inline constexpr int control_point = 1;
    inline constexpr int vector = 2;
} // namespace CDOTAUserMsg_ProjectileParticleCPData_fields

namespace CDOTAUserMsg_ProjectionAbility_fields {
    inline constexpr int ability_id = 1;
    inline constexpr int caster_ent_index = 2;
    inline constexpr int caster_team = 3;
    inline constexpr int channel_end = 4;
    inline constexpr int origin = 5;
    inline constexpr int track_caster_only = 6;
    inline constexpr int end_time = 7;
    inline constexpr int victim_ent_index = 8;
} // namespace CDOTAUserMsg_ProjectionAbility_fields

namespace CDOTAUserMsg_ProjectionEvent_fields {
    inline constexpr int event_id = 1;
    inline constexpr int team = 2;
} // namespace CDOTAUserMsg_ProjectionEvent_fields

namespace CDOTAUserMsg_QoP_ArcanaSummary_fields {
    inline constexpr int ehandle = 1;
    inline constexpr int arcana_level = 2;
    inline constexpr int players_hit = 3;
    inline constexpr int players_killed = 4;
} // namespace CDOTAUserMsg_QoP_ArcanaSummary_fields

namespace CDOTAUserMsg_QuestStatus_fields {
    inline constexpr int player_id = 1;
    inline constexpr int quest_id = 2;
    inline constexpr int challenge_id = 3;
    inline constexpr int progress = 4;
    inline constexpr int goal = 5;
    inline constexpr int query = 6;
    inline constexpr int fail_gametime = 7;
    inline constexpr int item_ability_id = 8;
} // namespace CDOTAUserMsg_QuestStatus_fields

namespace CDOTAUserMsg_QueuedOrderRemoved_fields {
    inline constexpr int unit_order_sequence = 1;
} // namespace CDOTAUserMsg_QueuedOrderRemoved_fields

namespace CDOTAUserMsg_QuickBuyAlert_fields {
    inline constexpr int player_id = 1;
    inline constexpr int item_ability_id = 2;
    inline constexpr int gold_cost = 3;
    inline constexpr int item_cooldown_seconds = 4;
    inline constexpr int show_buyback = 5;
} // namespace CDOTAUserMsg_QuickBuyAlert_fields

namespace CDOTAUserMsg_RadarAlert_fields {
    inline constexpr int player_id = 1;
    inline constexpr int negative = 2;
} // namespace CDOTAUserMsg_RadarAlert_fields

namespace CDOTAUserMsg_ReceivedXmasGift_fields {
    inline constexpr int player_id = 1;
    inline constexpr int item_name = 2;
    inline constexpr int inventory_slot = 3;
} // namespace CDOTAUserMsg_ReceivedXmasGift_fields

namespace CDOTAUserMsg_ReplaceQueryUnit_fields {
    inline constexpr int player_id = 1;
    inline constexpr int source_entindex = 2;
    inline constexpr int target_entindex = 3;
} // namespace CDOTAUserMsg_ReplaceQueryUnit_fields

namespace CDOTAUserMsg_RockPaperScissorsFinished_fields {
    inline constexpr int player_id_1 = 1;
    inline constexpr int player_id_2 = 2;
    inline constexpr int player_1_choice = 3;
    inline constexpr int player_2_choice = 4;
} // namespace CDOTAUserMsg_RockPaperScissorsFinished_fields

namespace CDOTAUserMsg_RockPaperScissorsStarted_fields {
    inline constexpr int player_id_source = 1;
    inline constexpr int player_id_target = 2;
} // namespace CDOTAUserMsg_RockPaperScissorsStarted_fields

namespace CDOTAUserMsg_RollDiceResult_fields {
    inline constexpr int player_id = 1;
    inline constexpr int channel_type = 2;
    inline constexpr int roll_min = 3;
    inline constexpr int roll_max = 4;
    inline constexpr int result = 5;
} // namespace CDOTAUserMsg_RollDiceResult_fields

namespace CDOTAUserMsg_RoshanTimer_fields {
    inline constexpr int player_id = 1;
    inline constexpr int negative = 2;
} // namespace CDOTAUserMsg_RoshanTimer_fields

namespace CDOTAUserMsg_SalutePlayer_fields {
    inline constexpr int source_player_id = 1;
    inline constexpr int target_player_id = 2;
    inline constexpr int tip_amount = 3;
    inline constexpr int event_id = 4;
    inline constexpr int custom_tip_style = 5;
    inline constexpr int num_recent_tips = 6;
} // namespace CDOTAUserMsg_SalutePlayer_fields

namespace CDOTAUserMsg_SelectPenaltyGold_fields {
    inline constexpr int player_id = 1;
    inline constexpr int cost = 2;
} // namespace CDOTAUserMsg_SelectPenaltyGold_fields

namespace CDOTAUserMsg_SendFinalGold_fields {
    inline constexpr int reliable_gold = 1;
    inline constexpr int unreliable_gold = 2;
} // namespace CDOTAUserMsg_SendFinalGold_fields

namespace CDOTAUserMsg_SendGenericToolTip_fields {
    inline constexpr int title = 1;
    inline constexpr int text = 2;
    inline constexpr int entindex = 3;
    inline constexpr int close = 4;
} // namespace CDOTAUserMsg_SendGenericToolTip_fields

namespace CDOTAUserMsg_SendRoshanPopup_fields {
    inline constexpr int reclaimed = 1;
    inline constexpr int gametime = 2;
} // namespace CDOTAUserMsg_SendRoshanPopup_fields

namespace CDOTAUserMsg_SendRoshanSpectatorPhase_fields {
    inline constexpr int phase = 1;
    inline constexpr int phase_start_time = 2;
    inline constexpr int phase_length = 3;
} // namespace CDOTAUserMsg_SendRoshanSpectatorPhase_fields

namespace CDOTAUserMsg_SendStatPopup_fields {
    inline constexpr int player_id = 1;
    inline constexpr int statpopup = 2;
} // namespace CDOTAUserMsg_SendStatPopup_fields

namespace CDOTAUserMsg_SetNextAutobuyItem_fields {
    inline constexpr int name = 1;
} // namespace CDOTAUserMsg_SetNextAutobuyItem_fields

namespace CDOTAUserMsg_SharedCooldown_fields {
    inline constexpr int entindex = 1;
    inline constexpr int name = 2;
    inline constexpr int cooldown = 3;
    inline constexpr int name_index = 4;
} // namespace CDOTAUserMsg_SharedCooldown_fields

namespace CDOTAUserMsg_ShovelUnearth_fields {
    inline constexpr int player_id = 1;
    inline constexpr int all_chat = 2;
    inline constexpr int locstring = 3;
    inline constexpr int quantity = 4;
} // namespace CDOTAUserMsg_ShovelUnearth_fields

namespace CDOTAUserMsg_ShowGenericPopup_fields {
    inline constexpr int header = 1;
    inline constexpr int body = 2;
    inline constexpr int param1 = 3;
    inline constexpr int param2 = 4;
    inline constexpr int tint_screen = 5;
    inline constexpr int show_no_other_dialogs = 6;
} // namespace CDOTAUserMsg_ShowGenericPopup_fields

namespace CDOTAUserMsg_ShowSurvey_fields {
    inline constexpr int survey_id = 1;
    inline constexpr int match_id = 2;
    inline constexpr int response_style = 3;
    inline constexpr int teammate_hero_id = 4;
    inline constexpr int teammate_name = 5;
    inline constexpr int teammate_account_id = 6;
} // namespace CDOTAUserMsg_ShowSurvey_fields

namespace CDOTAUserMsg_SpectatorPlayerClick_fields {
    inline constexpr int entindex = 1;
    inline constexpr int order_type = 2;
    inline constexpr int target_index = 3;
} // namespace CDOTAUserMsg_SpectatorPlayerClick_fields

namespace CDOTAUserMsg_SpectatorPlayerUnitOrders_fields {
    inline constexpr int entindex = 1;
    inline constexpr int order_type = 2;
    inline constexpr int units = 3;
    inline constexpr int target_index = 4;
    inline constexpr int ability_id = 5;
    inline constexpr int position = 6;
    inline constexpr int queue = 7;
    inline constexpr int sequence_number = 8;
    inline constexpr int flags = 9;
    inline constexpr int last_order_latency = 10;
    inline constexpr int ping = 11;
} // namespace CDOTAUserMsg_SpectatorPlayerUnitOrders_fields

namespace CDOTAUserMsg_SpeechBubble_fields {
    inline constexpr int destroy_all = 1;
} // namespace CDOTAUserMsg_SpeechBubble_fields

namespace CDOTAUserMsg_StatsHeroLookup_fields {
    inline constexpr int player_id = 1;
    inline constexpr int hero_id = 2;
    inline constexpr int hero_name = 3;
    inline constexpr int persona = 4;
} // namespace CDOTAUserMsg_StatsHeroLookup_fields

namespace CDOTAUserMsg_StatsHeroMinuteDetails_fields {
    inline constexpr int last_hits = 1;
    inline constexpr int hero_kills = 2;
    inline constexpr int hero_damage = 3;
    inline constexpr int tower_damage = 4;
    inline constexpr int position_info = 5;
    inline constexpr int total_xp = 6;
    inline constexpr int net_worth = 7;
    inline constexpr int harvested_creep_gold = 8;
    inline constexpr int claimed_farm = 9;
    inline constexpr int wards_placed = 10;
    inline constexpr int runes_collected = 11;
    inline constexpr int tps_used = 12;
    inline constexpr int mana_spent = 13;
    inline constexpr int damage_absorbed = 14;
    inline constexpr int damage_done = 15;
} // namespace CDOTAUserMsg_StatsHeroMinuteDetails_fields

namespace CDOTAUserMsg_StatsHeroPositionInfo_fields {
    inline constexpr int position_category = 1;
    inline constexpr int position_count = 2;
} // namespace CDOTAUserMsg_StatsHeroPositionInfo_fields

namespace CDOTAUserMsg_StatsKillDetails_fields {
    inline constexpr int victim_id = 1;
    inline constexpr int kill_shares = 2;
    inline constexpr int damage_to_kill = 3;
    inline constexpr int effective_health = 4;
    inline constexpr int death_time = 5;
    inline constexpr int killer_id = 6;
} // namespace CDOTAUserMsg_StatsKillDetails_fields

namespace CDOTAUserMsg_StatsMatchDetails_fields {
    inline constexpr int participants = 1;
    inline constexpr int deaths = 2;
    inline constexpr int gold_delta = 3;
    inline constexpr int xp_delta = 4;
} // namespace CDOTAUserMsg_StatsMatchDetails_fields

namespace CDOTAUserMsg_StatsPlayerKillShare_fields {
    inline constexpr int player_id = 1;
    inline constexpr int kill_share_percent = 2;
    inline constexpr int player_loc_x = 3;
    inline constexpr int player_loc_y = 4;
    inline constexpr int health_percent = 5;
    inline constexpr int mana_percent = 6;
} // namespace CDOTAUserMsg_StatsPlayerKillShare_fields

namespace CDOTAUserMsg_StatsTeamMinuteDetails_fields {
    inline constexpr int location_category = 1;
    inline constexpr int stat_type = 2;
    inline constexpr int value = 3;
} // namespace CDOTAUserMsg_StatsTeamMinuteDetails_fields

namespace CDOTAUserMsg_SuggestHeroPick_fields {
    inline constexpr int player_id = 1;
    inline constexpr int hero_id = 2;
    inline constexpr int ban = 3;
    inline constexpr int facet_id = 4;
} // namespace CDOTAUserMsg_SuggestHeroPick_fields

namespace CDOTAUserMsg_SuggestHeroRole_fields {
    inline constexpr int player_id = 1;
    inline constexpr int hero_role = 2;
} // namespace CDOTAUserMsg_SuggestHeroRole_fields

namespace CDOTAUserMsg_SwapVerify_fields {
    inline constexpr int player_id = 1;
} // namespace CDOTAUserMsg_SwapVerify_fields

namespace CDOTAUserMsg_TE_DestroyProjectile_fields {
    inline constexpr int handle = 1;
} // namespace CDOTAUserMsg_TE_DestroyProjectile_fields

namespace CDOTAUserMsg_TE_DotaBloodImpact_fields {
    inline constexpr int entity = 1;
    inline constexpr int scale = 2;
    inline constexpr int xnormal = 3;
    inline constexpr int ynormal = 4;
} // namespace CDOTAUserMsg_TE_DotaBloodImpact_fields

namespace CDOTAUserMsg_TE_Projectile_fields {
    inline constexpr int source = 1;
    inline constexpr int target = 2;
    inline constexpr int move_speed = 3;
    inline constexpr int source_attachment = 4;
    inline constexpr int particle_system_handle = 5;
    inline constexpr int dodgeable = 6;
    inline constexpr int is_attack = 7;
    inline constexpr int expire_time = 9;
    inline constexpr int maximpacttime = 10;
    inline constexpr int colorgemcolor = 11;
    inline constexpr int launch_tick = 12;
    inline constexpr int handle = 13;
    inline constexpr int target_loc = 14;
    inline constexpr int particle_cp_data = 15;
    inline constexpr int additional_particle_system_handle = 16;
    inline constexpr int original_move_speed = 17;
    inline constexpr int ability = 18;
    inline constexpr int target_projectile_handle = 19;
} // namespace CDOTAUserMsg_TE_Projectile_fields

namespace CDOTAUserMsg_TE_ProjectileLoc_fields {
    inline constexpr int source_loc = 1;
    inline constexpr int target = 2;
    inline constexpr int move_speed = 3;
    inline constexpr int particle_system_handle = 4;
    inline constexpr int dodgeable = 5;
    inline constexpr int is_attack = 6;
    inline constexpr int expire_time = 9;
    inline constexpr int target_loc = 10;
    inline constexpr int colorgemcolor = 11;
    inline constexpr int launch_tick = 12;
    inline constexpr int handle = 13;
    inline constexpr int source = 14;
    inline constexpr int source_attachment = 15;
    inline constexpr int particle_cp_data = 16;
    inline constexpr int additional_particle_system_handle = 17;
    inline constexpr int original_move_speed = 18;
} // namespace CDOTAUserMsg_TE_ProjectileLoc_fields

namespace CDOTAUserMsg_TE_UnitAnimation_fields {
    inline constexpr int entity = 1;
    inline constexpr int sequence_variant = 2;
    inline constexpr int playbackrate = 3;
    inline constexpr int castpoint = 4;
    inline constexpr int type = 5;
    inline constexpr int activity = 6;
    inline constexpr int lag_compensation_time = 7;
} // namespace CDOTAUserMsg_TE_UnitAnimation_fields

namespace CDOTAUserMsg_TE_UnitAnimationEnd_fields {
    inline constexpr int entity = 1;
    inline constexpr int snap = 2;
} // namespace CDOTAUserMsg_TE_UnitAnimationEnd_fields

namespace CDOTAUserMsg_TalentTreeAlert_fields {
    inline constexpr int player_id = 1;
    inline constexpr int target_entindex = 2;
    inline constexpr int ability_id = 3;
    inline constexpr int slot = 4;
    inline constexpr int learned = 5;
} // namespace CDOTAUserMsg_TalentTreeAlert_fields

namespace CDOTAUserMsg_TimerAlert_fields {
    inline constexpr int player_id = 1;
    inline constexpr int timer_alert_type = 2;
} // namespace CDOTAUserMsg_TimerAlert_fields

namespace CDOTAUserMsg_TipAlert_fields {
    inline constexpr int player_id = 1;
    inline constexpr int tip_text = 2;
} // namespace CDOTAUserMsg_TipAlert_fields

namespace CDOTAUserMsg_TormentorTimer_fields {
    inline constexpr int player_id = 1;
    inline constexpr int negative = 2;
} // namespace CDOTAUserMsg_TormentorTimer_fields

namespace CDOTAUserMsg_TutorialFade_fields {
    inline constexpr int tgt_alpha = 1;
} // namespace CDOTAUserMsg_TutorialFade_fields

namespace CDOTAUserMsg_TutorialFinish_fields {
    inline constexpr int heading = 1;
    inline constexpr int emblem = 2;
    inline constexpr int body = 3;
    inline constexpr int success = 4;
} // namespace CDOTAUserMsg_TutorialFinish_fields

namespace CDOTAUserMsg_TutorialPingMinimap_fields {
    inline constexpr int player_id = 1;
    inline constexpr int pos_x = 2;
    inline constexpr int pos_y = 3;
    inline constexpr int pos_z = 4;
    inline constexpr int entity_index = 5;
} // namespace CDOTAUserMsg_TutorialPingMinimap_fields

namespace CDOTAUserMsg_TutorialTipInfo_fields {
    inline constexpr int name = 1;
    inline constexpr int progress = 2;
} // namespace CDOTAUserMsg_TutorialTipInfo_fields

namespace CDOTAUserMsg_UnitEvent_fields {
    inline constexpr int start = 1;
    inline constexpr int range = 2;
} // namespace CDOTAUserMsg_UnitEvent_fields

namespace CDOTAUserMsg_UpdateLinearProjectileCPData_fields {
    inline constexpr int handle = 1;
    inline constexpr int control_point = 2;
    inline constexpr int vector = 3;
} // namespace CDOTAUserMsg_UpdateLinearProjectileCPData_fields

namespace CDOTAUserMsg_UpdateSharedContent_fields {
    inline constexpr int slot_type = 1;
} // namespace CDOTAUserMsg_UpdateSharedContent_fields

namespace CDOTAUserMsg_VersusScene_PlayerBehavior_fields {
    inline constexpr int player_id = 1;
    inline constexpr int behavior = 2;
    inline constexpr int play_activity = 3;
    inline constexpr int chat_wheel = 4;
    inline constexpr int playback_rate = 5;
} // namespace CDOTAUserMsg_VersusScene_PlayerBehavior_fields

namespace CDOTAUserMsg_VoteEnd_fields {
    inline constexpr int selected_choice = 1;
} // namespace CDOTAUserMsg_VoteEnd_fields

namespace CDOTAUserMsg_VoteStart_fields {
    inline constexpr int title = 1;
    inline constexpr int duration = 2;
    inline constexpr int choice_count = 3;
    inline constexpr int choices = 4;
} // namespace CDOTAUserMsg_VoteStart_fields

namespace CDOTAUserMsg_VoteUpdate_fields {
    inline constexpr int choice_counts = 1;
} // namespace CDOTAUserMsg_VoteUpdate_fields

namespace CDOTAUserMsg_WK_Arcana_Progress_fields {
    inline constexpr int ehandle = 1;
    inline constexpr int arcana_level = 2;
    inline constexpr int hero_id = 3;
} // namespace CDOTAUserMsg_WK_Arcana_Progress_fields

namespace CDOTAUserMsg_WRArcanaProgress_fields {
    inline constexpr int ehandle = 1;
    inline constexpr int target_ehandle = 2;
    inline constexpr int arrows_landed = 3;
    inline constexpr int damage_dealt = 4;
    inline constexpr int target_hp = 5;
    inline constexpr int target_max_hp = 6;
    inline constexpr int arcana_level = 7;
} // namespace CDOTAUserMsg_WRArcanaProgress_fields

namespace CDOTAUserMsg_WRArcanaSummary_fields {
    inline constexpr int ehandle = 1;
    inline constexpr int target_ehandle = 2;
    inline constexpr int arrows_landed = 3;
    inline constexpr int damage_dealt = 4;
    inline constexpr int target_hp = 5;
    inline constexpr int target_max_hp = 6;
    inline constexpr int arcana_level = 7;
    inline constexpr int success = 8;
} // namespace CDOTAUserMsg_WRArcanaSummary_fields

namespace CDOTAUserMsg_WillPurchaseAlert_fields {
    inline constexpr int item_ability_id = 1;
    inline constexpr int player_id = 2;
    inline constexpr int gold_remaining = 3;
    inline constexpr int suggestion_player_id = 4;
} // namespace CDOTAUserMsg_WillPurchaseAlert_fields

namespace CDOTAUserMsg_WorldLine_fields {
    inline constexpr int player_id = 1;
    inline constexpr int worldline = 2;
} // namespace CDOTAUserMsg_WorldLine_fields

namespace CDOTAUserMsg_XPAlert_fields {
    inline constexpr int player_id = 1;
    inline constexpr int target_entindex = 2;
} // namespace CDOTAUserMsg_XPAlert_fields

namespace CDemoAnimationData_fields {
    inline constexpr int entity_id = 1;
    inline constexpr int start_tick = 2;
    inline constexpr int end_tick = 3;
    inline constexpr int data = 4;
    inline constexpr int data_checksum = 5;
} // namespace CDemoAnimationData_fields

namespace CDemoAnimationHeader_fields {
    inline constexpr int entity_id = 1;
    inline constexpr int tick = 2;
    inline constexpr int data = 3;
} // namespace CDemoAnimationHeader_fields

namespace CDemoClassInfo_fields {
    inline constexpr int class_id = 1;
    inline constexpr int network_name = 2;
    inline constexpr int table_name = 3;
} // namespace CDemoClassInfo_fields

namespace CDemoConsoleCmd_fields {
    inline constexpr int cmdstring = 1;
} // namespace CDemoConsoleCmd_fields

namespace CDemoCustomData_fields {
    inline constexpr int callback_index = 1;
    inline constexpr int data = 2;
} // namespace CDemoCustomData_fields

namespace CDemoCustomDataCallbacks_fields {
    inline constexpr int save_id = 1;
} // namespace CDemoCustomDataCallbacks_fields

namespace CDemoFileHeader_fields {
    inline constexpr int demo_file_stamp = 1;
    inline constexpr int patch_version = 2;
    inline constexpr int server_name = 3;
    inline constexpr int client_name = 4;
    inline constexpr int map_name = 5;
    inline constexpr int game_directory = 6;
    inline constexpr int fullpackets_version = 7;
    inline constexpr int allow_clientside_entities = 8;
    inline constexpr int allow_clientside_particles = 9;
    inline constexpr int addons = 10;
    inline constexpr int demo_version_name = 11;
    inline constexpr int demo_version_guid = 12;
    inline constexpr int build_num = 13;
    inline constexpr int game = 14;
    inline constexpr int server_start_tick = 15;
} // namespace CDemoFileHeader_fields

namespace CDemoFileInfo_fields {
    inline constexpr int playback_time = 1;
    inline constexpr int playback_ticks = 2;
    inline constexpr int playback_frames = 3;
    inline constexpr int game_info = 4;
} // namespace CDemoFileInfo_fields

namespace CDemoFullPacket_fields {
    inline constexpr int string_table = 1;
    inline constexpr int packet = 2;
} // namespace CDemoFullPacket_fields

namespace CDemoPacket_fields {
    inline constexpr int data = 3;
} // namespace CDemoPacket_fields

namespace CDemoRecovery_fields {
    inline constexpr int spawngrouphandle = 1;
    inline constexpr int was_created = 2;
} // namespace CDemoRecovery_fields

namespace CDemoSaveGame_fields {
    inline constexpr int data = 1;
    inline constexpr int steam_id = 2;
    inline constexpr int signature = 3;
    inline constexpr int version = 4;
} // namespace CDemoSaveGame_fields

namespace CDemoSendTables_fields {
    inline constexpr int data = 1;
} // namespace CDemoSendTables_fields

namespace CDemoSpawnGroups_fields {
    inline constexpr int msgs = 3;
} // namespace CDemoSpawnGroups_fields

namespace CDemoSpawnGroupsHLTVBroadcast_fields {
    inline constexpr int data = 1;
} // namespace CDemoSpawnGroupsHLTVBroadcast_fields

namespace CDemoStringTables_fields {
    inline constexpr int str = 1;
    inline constexpr int data = 2;
} // namespace CDemoStringTables_fields

namespace CDemoUserCmd_fields {
    inline constexpr int cmd_number = 1;
    inline constexpr int data = 2;
} // namespace CDemoUserCmd_fields

namespace CDota2UserCmdPB_fields {
    inline constexpr int base = 1;
    inline constexpr int spectator_query_unit_entindex = 2;
    inline constexpr int crosshairtrace = 3;
    inline constexpr int cameraposition_x = 4;
    inline constexpr int cameraposition_y = 5;
    inline constexpr int clickbehavior = 6;
    inline constexpr int statspanel = 7;
    inline constexpr int shoppanel = 8;
    inline constexpr int stats_dropdown = 9;
    inline constexpr int stats_dropdown_sort = 10;
} // namespace CDota2UserCmdPB_fields

namespace CEngineGotvSyncPacket_fields {
    inline constexpr int match_id = 1;
    inline constexpr int instance_id = 2;
    inline constexpr int signupfragment = 3;
    inline constexpr int currentfragment = 4;
    inline constexpr int tickrate = 5;
    inline constexpr int tick = 6;
    inline constexpr int rtdelay = 8;
    inline constexpr int rcvage = 9;
    inline constexpr int keyframe_interval = 10;
    inline constexpr int cdndelay = 11;
} // namespace CEngineGotvSyncPacket_fields

namespace CEntityMessageDoSpark_fields {
    inline constexpr int origin = 1;
    inline constexpr int entityindex = 2;
    inline constexpr int radius = 3;
    inline constexpr int color = 4;
    inline constexpr int beams = 5;
    inline constexpr int thick = 6;
    inline constexpr int duration = 7;
    inline constexpr int entity_msg = 8;
} // namespace CEntityMessageDoSpark_fields

namespace CEntityMessageFixAngle_fields {
    inline constexpr int relative_ = 1;
    inline constexpr int angle = 2;
    inline constexpr int entity_msg = 3;
} // namespace CEntityMessageFixAngle_fields

namespace CEntityMessagePlayJingle_fields {
    inline constexpr int entity_msg = 1;
} // namespace CEntityMessagePlayJingle_fields

namespace CEntityMessagePropagateForce_fields {
    inline constexpr int impulse = 1;
    inline constexpr int entity_msg = 2;
} // namespace CEntityMessagePropagateForce_fields

namespace CEntityMessageScreenOverlay_fields {
    inline constexpr int start_effect = 1;
    inline constexpr int entity_msg = 2;
} // namespace CEntityMessageScreenOverlay_fields

namespace CEntityMsg_fields {
    inline constexpr int target_entity = 1;
} // namespace CEntityMsg_fields

namespace CExtraMsgBlock_fields {
    inline constexpr int msg_type = 1;
    inline constexpr int contents = 2;
    inline constexpr int msg_key = 3;
    inline constexpr int is_compressed = 4;
} // namespace CExtraMsgBlock_fields

namespace CGCMsgCompressedMsgToClient_fields {
    inline constexpr int msg_id = 1;
    inline constexpr int compressed_msg = 2;
} // namespace CGCMsgCompressedMsgToClient_fields

namespace CGCMsgGetIPASN_fields {
    inline constexpr int ips = 1;
} // namespace CGCMsgGetIPASN_fields

namespace CGCMsgGetIPASNResponse_fields {
    inline constexpr int infos = 1;
} // namespace CGCMsgGetIPASNResponse_fields

namespace CGCMsgGetIPLocation_fields {
    inline constexpr int ips = 1;
} // namespace CGCMsgGetIPLocation_fields

namespace CGCMsgGetIPLocationResponse_fields {
    inline constexpr int infos = 1;
} // namespace CGCMsgGetIPLocationResponse_fields

namespace CGCMsgMemCachedDelete_fields {
    inline constexpr int keys = 1;
} // namespace CGCMsgMemCachedDelete_fields

namespace CGCMsgMemCachedGet_fields {
    inline constexpr int keys = 1;
} // namespace CGCMsgMemCachedGet_fields

namespace CGCMsgMemCachedGetResponse_fields {
    inline constexpr int found = 1;
    inline constexpr int value = 2;
} // namespace CGCMsgMemCachedGetResponse_fields

namespace CGCMsgMemCachedSet_fields {
    inline constexpr int name = 1;
    inline constexpr int value = 2;
} // namespace CGCMsgMemCachedSet_fields

namespace CGCMsgMemCachedStatsResponse_fields {
    inline constexpr int curr_connections = 1;
    inline constexpr int cmd_get = 2;
    inline constexpr int cmd_set = 3;
    inline constexpr int cmd_flush = 4;
    inline constexpr int get_hits = 5;
    inline constexpr int get_misses = 6;
    inline constexpr int delete_hits = 7;
    inline constexpr int delete_misses = 8;
    inline constexpr int bytes_read = 9;
    inline constexpr int bytes_written = 10;
    inline constexpr int limit_maxbytes = 11;
    inline constexpr int curr_items = 12;
    inline constexpr int evictions = 13;
    inline constexpr int bytes = 14;
} // namespace CGCMsgMemCachedStatsResponse_fields

namespace CGCMsgSQLStats_fields {
    inline constexpr int schema_catalog = 1;
} // namespace CGCMsgSQLStats_fields

namespace CGCMsgSQLStatsResponse_fields {
    inline constexpr int threads = 1;
    inline constexpr int threads_connected = 2;
    inline constexpr int threads_active = 3;
    inline constexpr int operations_submitted = 4;
    inline constexpr int prepared_statements_executed = 5;
    inline constexpr int non_prepared_statements_executed = 6;
    inline constexpr int deadlock_retries = 7;
    inline constexpr int operations_timed_out_in_queue = 8;
    inline constexpr int errors = 9;
} // namespace CGCMsgSQLStatsResponse_fields

namespace CGCStorePurchaseInit_LineItem_fields {
    inline constexpr int item_def_id = 1;
    inline constexpr int quantity = 2;
    inline constexpr int cost_in_local_currency = 3;
    inline constexpr int purchase_type = 4;
    inline constexpr int source_reference_id = 5;
    inline constexpr int price_index = 6;
} // namespace CGCStorePurchaseInit_LineItem_fields

namespace CGCStoreRechargeRedirect_LineItem_fields {
    inline constexpr int item_def_id = 1;
    inline constexpr int quantity = 2;
} // namespace CGCStoreRechargeRedirect_LineItem_fields

namespace CGCSystemMsg_GetAccountDetails_fields {
    inline constexpr int steamid = 1;
    inline constexpr int appid = 2;
} // namespace CGCSystemMsg_GetAccountDetails_fields

namespace CGCSystemMsg_GetAccountDetails_Response_fields {
    inline constexpr int eresult_deprecated = 1;
    inline constexpr int account_name = 2;
    inline constexpr int persona_name = 3;
    inline constexpr int is_profile_created = 26;
    inline constexpr int is_profile_public = 4;
    inline constexpr int is_inventory_public = 5;
    inline constexpr int is_vac_banned = 7;
    inline constexpr int is_cyber_cafe = 8;
    inline constexpr int is_school_account = 9;
    inline constexpr int is_limited = 10;
    inline constexpr int is_subscribed = 11;
    inline constexpr int package = 12;
    inline constexpr int is_free_trial_account = 13;
    inline constexpr int free_trial_expiration = 14;
    inline constexpr int is_low_violence = 15;
    inline constexpr int is_account_locked_down = 16;
    inline constexpr int is_community_banned = 17;
    inline constexpr int is_trade_banned = 18;
    inline constexpr int trade_ban_expiration = 19;
    inline constexpr int accountid = 20;
    inline constexpr int suspension_end_time = 21;
    inline constexpr int currency = 22;
    inline constexpr int steam_level = 23;
    inline constexpr int friend_count = 24;
    inline constexpr int account_creation_time = 25;
    inline constexpr int is_steamguard_enabled = 27;
    inline constexpr int is_phone_verified = 28;
    inline constexpr int is_two_factor_auth_enabled = 29;
    inline constexpr int two_factor_enabled_time = 30;
    inline constexpr int phone_verification_time = 31;
    inline constexpr int phone_id = 33;
    inline constexpr int is_phone_identifying = 34;
    inline constexpr int rt_identity_linked = 35;
    inline constexpr int rt_birth_date = 36;
    inline constexpr int txn_country_code = 37;
    inline constexpr int has_accepted_china_ssa = 38;
    inline constexpr int is_banned_steam_china = 39;
} // namespace CGCSystemMsg_GetAccountDetails_Response_fields

namespace CGCSystemMsg_GetPurchaseTrust_Request_fields {
    inline constexpr int steamid = 1;
} // namespace CGCSystemMsg_GetPurchaseTrust_Request_fields

namespace CGCSystemMsg_GetPurchaseTrust_Response_fields {
    inline constexpr int has_prior_purchase_history = 1;
    inline constexpr int has_no_recent_password_resets = 2;
    inline constexpr int is_wallet_cash_trusted = 3;
    inline constexpr int time_all_trusted = 4;
} // namespace CGCSystemMsg_GetPurchaseTrust_Response_fields

namespace CGCToGCMsgMasterAck_fields {
    inline constexpr int dir_index = 1;
    inline constexpr int type_instances = 2;
} // namespace CGCToGCMsgMasterAck_fields

namespace CGCToGCMsgMasterAck_Response_fields {
    inline constexpr int eresult = 1;
} // namespace CGCToGCMsgMasterAck_Response_fields

namespace CGCToGCMsgMasterStartupComplete_fields {
    inline constexpr int dir_index = 1;
    inline constexpr int machine_name = 2;
} // namespace CGCToGCMsgMasterStartupComplete_fields

namespace CGCToGCMsgRouted_fields {
    inline constexpr int msg_type = 1;
    inline constexpr int sender_id = 2;
    inline constexpr int net_message = 3;
} // namespace CGCToGCMsgRouted_fields

namespace CGCToGCMsgRoutedReply_fields {
    inline constexpr int msg_type = 1;
    inline constexpr int net_message = 2;
} // namespace CGCToGCMsgRoutedReply_fields

namespace CGameInfo_fields {
    inline constexpr int hero_name = 1;
    inline constexpr int player_name = 2;
    inline constexpr int is_fake_client = 3;
    inline constexpr int steamid = 4;
    inline constexpr int game_team = 5;
} // namespace CGameInfo_fields

namespace CHelpRequestLogs_UploadUserApplicationLog_Request_fields {
    inline constexpr int appid = 1;
    inline constexpr int log_type = 2;
    inline constexpr int version_string = 3;
    inline constexpr int log_contents = 4;
} // namespace CHelpRequestLogs_UploadUserApplicationLog_Request_fields

namespace CHelpRequestLogs_UploadUserApplicationLog_Response_fields {
    inline constexpr int id = 1;
} // namespace CHelpRequestLogs_UploadUserApplicationLog_Response_fields

namespace CIPASNInfo_fields {
    inline constexpr int ip = 1;
    inline constexpr int asn = 2;
} // namespace CIPASNInfo_fields

namespace CIPLocationInfo_fields {
    inline constexpr int ip = 1;
    inline constexpr int latitude = 2;
    inline constexpr int longitude = 3;
    inline constexpr int country = 4;
    inline constexpr int state = 5;
    inline constexpr int city = 6;
} // namespace CIPLocationInfo_fields

namespace CInButtonStatePB_fields {
    inline constexpr int buttonstate1 = 1;
    inline constexpr int buttonstate2 = 2;
    inline constexpr int buttonstate3 = 3;
} // namespace CInButtonStatePB_fields

namespace CLobbyBroadcastChannelInfo_fields {
    inline constexpr int channel_id = 1;
    inline constexpr int country_code = 2;
    inline constexpr int description = 3;
    inline constexpr int language_code = 4;
} // namespace CLobbyBroadcastChannelInfo_fields

namespace CLobbyGuildChallenge_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int event_id = 2;
    inline constexpr int challenge_instance_id = 3;
    inline constexpr int challenge_parameter = 4;
    inline constexpr int challenge_timestamp = 5;
    inline constexpr int challenge_period_serial = 6;
    inline constexpr int challenge_progress_at_start = 7;
    inline constexpr int eligible_account_ids = 8;
} // namespace CLobbyGuildChallenge_fields

namespace CLobbyGuildDetails_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int guild_primary_color = 2;
    inline constexpr int guild_secondary_color = 3;
    inline constexpr int guild_pattern = 4;
    inline constexpr int guild_logo = 5;
    inline constexpr int guild_points = 6;
    inline constexpr int guild_event = 7;
    inline constexpr int guild_flags = 8;
    inline constexpr int team_for_guild = 9;
    inline constexpr int guild_tag = 10;
    inline constexpr int guild_weekly_percentile = 11;
} // namespace CLobbyGuildDetails_fields

namespace CLobbyTeamDetails_fields {
    inline constexpr int team_name = 1;
    inline constexpr int team_tag = 3;
    inline constexpr int team_id = 4;
    inline constexpr int team_logo = 5;
    inline constexpr int team_base_logo = 6;
    inline constexpr int team_banner_logo = 7;
    inline constexpr int team_complete = 8;
    inline constexpr int rank = 15;
    inline constexpr int rank_change = 16;
    inline constexpr int is_home_team = 17;
    inline constexpr int is_challenge_match = 18;
    inline constexpr int challenge_match_token_account = 19;
    inline constexpr int team_logo_url = 20;
    inline constexpr int team_abbreviation = 21;
} // namespace CLobbyTeamDetails_fields

namespace CLobbyTimedRewardDetails_fields {
    inline constexpr int item_def_index = 2;
    inline constexpr int is_supply_crate = 3;
    inline constexpr int is_timed_drop = 4;
    inline constexpr int account_id = 5;
    inline constexpr int origin = 6;
} // namespace CLobbyTimedRewardDetails_fields

namespace CMatchAdditionalUnitInventory_fields {
    inline constexpr int unit_name = 1;
    inline constexpr int items = 2;
} // namespace CMatchAdditionalUnitInventory_fields

namespace CMatchClip_fields {
    inline constexpr int match_id = 1;
    inline constexpr int player_account_id = 2;
    inline constexpr int game_time_seconds = 3;
    inline constexpr int duration_seconds = 4;
    inline constexpr int player_id = 5;
    inline constexpr int hero_id = 6;
    inline constexpr int ability_id = 7;
    inline constexpr int camera_mode = 8;
    inline constexpr int comment = 9;
} // namespace CMatchClip_fields

namespace CMatchHeroSelectEvent_fields {
    inline constexpr int is_pick = 1;
    inline constexpr int team = 2;
    inline constexpr int hero_id = 3;
} // namespace CMatchHeroSelectEvent_fields

namespace CMatchPlayerAbilityUpgrade_fields {
    inline constexpr int ability = 1;
    inline constexpr int time = 2;
} // namespace CMatchPlayerAbilityUpgrade_fields

namespace CMatchPlayerPermanentBuff_fields {
    inline constexpr int permanent_buff = 1;
    inline constexpr int stack_count = 2;
    inline constexpr int grant_time = 3;
} // namespace CMatchPlayerPermanentBuff_fields

namespace CMatchPlayerTimedCustomStat_fields {
    inline constexpr int stat = 2;
    inline constexpr int value = 3;
} // namespace CMatchPlayerTimedCustomStat_fields

namespace CMatchPlayerTimedStatAverages_fields {
    inline constexpr int kills = 2;
    inline constexpr int deaths = 3;
    inline constexpr int assists = 4;
    inline constexpr int net_worth = 5;
    inline constexpr int last_hits = 6;
    inline constexpr int denies = 7;
    inline constexpr int item_value = 8;
    inline constexpr int support_gold_spent = 9;
    inline constexpr int camps_stacked = 10;
    inline constexpr int wards_placed = 11;
    inline constexpr int dewards = 12;
    inline constexpr int triple_kills = 13;
    inline constexpr int rampages = 14;
} // namespace CMatchPlayerTimedStatAverages_fields

namespace CMatchPlayerTimedStatStdDeviations_fields {
    inline constexpr int kills = 2;
    inline constexpr int deaths = 3;
    inline constexpr int assists = 4;
    inline constexpr int net_worth = 5;
    inline constexpr int last_hits = 6;
    inline constexpr int denies = 7;
    inline constexpr int item_value = 8;
    inline constexpr int support_gold_spent = 9;
    inline constexpr int camps_stacked = 10;
    inline constexpr int wards_placed = 11;
    inline constexpr int dewards = 12;
    inline constexpr int triple_kills = 13;
    inline constexpr int rampages = 14;
} // namespace CMatchPlayerTimedStatStdDeviations_fields

namespace CMatchPlayerTimedStats_fields {
    inline constexpr int time = 1;
    inline constexpr int kills = 2;
    inline constexpr int deaths = 3;
    inline constexpr int assists = 4;
    inline constexpr int net_worth = 5;
    inline constexpr int xp = 6;
    inline constexpr int last_hits = 7;
    inline constexpr int denies = 8;
    inline constexpr int bounty_rune_gold = 9;
    inline constexpr int range_creep_upgrade_gold = 10;
    inline constexpr int observer_wards_dewarded = 11;
    inline constexpr int reliable_gold_earned = 12;
    inline constexpr int gold_loss_prevented = 13;
    inline constexpr int hero_kill_gold = 14;
    inline constexpr int creep_kill_gold = 15;
    inline constexpr int building_gold = 16;
    inline constexpr int other_gold = 17;
    inline constexpr int comeback_gold = 18;
    inline constexpr int experimental_gold = 19;
    inline constexpr int experimental2_gold = 20;
    inline constexpr int creep_deny_gold = 21;
    inline constexpr int tp_scrolls_purchased_1 = 22;
    inline constexpr int tp_scrolls_purchased_2 = 23;
    inline constexpr int tp_scrolls_purchased_3 = 24;
    inline constexpr int tp_scrolls_purchased_4 = 25;
    inline constexpr int tp_scrolls_purchased_5 = 26;
    inline constexpr int neutral_gold = 27;
    inline constexpr int courier_gold = 28;
    inline constexpr int roshan_gold = 29;
    inline constexpr int income_gold = 30;
    inline constexpr int item_value = 36;
    inline constexpr int support_gold_spent = 37;
    inline constexpr int camps_stacked = 38;
    inline constexpr int wards_placed = 39;
    inline constexpr int triple_kills = 40;
    inline constexpr int rampages = 41;
    inline constexpr int custom_stats = 42;
    inline constexpr int summon_kill_gold = 43;
} // namespace CMatchPlayerTimedStats_fields

namespace CMatchTeamTimedStats_fields {
    inline constexpr int time = 1;
    inline constexpr int enemy_towers_killed = 2;
    inline constexpr int enemy_barracks_killed = 3;
    inline constexpr int enemy_towers_status = 4;
    inline constexpr int enemy_barracks_status = 5;
} // namespace CMatchTeamTimedStats_fields

namespace CMsgAMAddFreeLicense_fields {
    inline constexpr int steamid = 1;
    inline constexpr int ip_public = 2;
    inline constexpr int packageid = 3;
    inline constexpr int store_country_code = 4;
} // namespace CMsgAMAddFreeLicense_fields

namespace CMsgAMAddFreeLicenseResponse_fields {
    inline constexpr int eresult = 1;
    inline constexpr int purchase_result_detail = 2;
    inline constexpr int transid = 3;
} // namespace CMsgAMAddFreeLicenseResponse_fields

namespace CMsgAMFindAccounts_fields {
    inline constexpr int search_type = 1;
    inline constexpr int search_string = 2;
} // namespace CMsgAMFindAccounts_fields

namespace CMsgAMFindAccountsResponse_fields {
    inline constexpr int steam_id = 1;
} // namespace CMsgAMFindAccountsResponse_fields

namespace CMsgAMGetLicenses_fields {
    inline constexpr int steamid = 1;
} // namespace CMsgAMGetLicenses_fields

namespace CMsgAMGetLicensesResponse_fields {
    inline constexpr int license = 1;
    inline constexpr int result = 2;
} // namespace CMsgAMGetLicensesResponse_fields

namespace CMsgAMGrantGuestPasses2_fields {
    inline constexpr int steam_id = 1;
    inline constexpr int package_id = 2;
    inline constexpr int passes_to_grant = 3;
    inline constexpr int days_to_expiration = 4;
    inline constexpr int action = 5;
} // namespace CMsgAMGrantGuestPasses2_fields

namespace CMsgAMGrantGuestPasses2Response_fields {
    inline constexpr int eresult = 1;
    inline constexpr int passes_granted = 2;
} // namespace CMsgAMGrantGuestPasses2Response_fields

namespace CMsgAMSendEmail_fields {
    inline constexpr int token_name = 1;
    inline constexpr int token_value = 2;
} // namespace CMsgAMSendEmail_fields

namespace CMsgAMSendEmailResponse_fields {
    inline constexpr int eresult = 1;
} // namespace CMsgAMSendEmailResponse_fields

namespace CMsgAccountGuildEventData_fields {
    inline constexpr int guild_points = 1;
    inline constexpr int contracts_refreshed_timestamp = 2;
    inline constexpr int contract_slots = 3;
    inline constexpr int completed_challenge_count = 4;
    inline constexpr int challenges_refresh_timestamp = 5;
    inline constexpr int guild_weekly_percentile = 6;
    inline constexpr int guild_weekly_last_timestamp = 7;
    inline constexpr int last_weekly_claim_time = 8;
    inline constexpr int guild_current_percentile = 9;
} // namespace CMsgAccountGuildEventData_fields

namespace CMsgAccountGuildInvite_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int requester_account_id = 2;
    inline constexpr int timestamp_sent = 3;
} // namespace CMsgAccountGuildInvite_fields

namespace CMsgAccountGuildMemberships_fields {
    inline constexpr int guild_ids = 1;
    inline constexpr int guild_invites = 2;
} // namespace CMsgAccountGuildMemberships_fields

namespace CMsgAccountGuildsPersonaInfo_fields {
    inline constexpr int guild_persona_infos = 1;
} // namespace CMsgAccountGuildsPersonaInfo_fields

namespace CMsgAddItemToSocket_fields {
    inline constexpr int item_item_id = 1;
    inline constexpr int gems_to_socket = 2;
} // namespace CMsgAddItemToSocket_fields

namespace CMsgAddItemToSocketData_fields {
    inline constexpr int gem_item_id = 1;
    inline constexpr int socket_index = 2;
} // namespace CMsgAddItemToSocketData_fields

namespace CMsgAddSocket_fields {
    inline constexpr int tool_item_id = 1;
    inline constexpr int item_item_id = 2;
    inline constexpr int unusual = 3;
} // namespace CMsgAddSocket_fields

namespace CMsgAdditionalLobbyStartupAccountData_fields {
    inline constexpr int message_id_start = 1;
    inline constexpr int message_id_end = 2;
} // namespace CMsgAdditionalLobbyStartupAccountData_fields

namespace CMsgAdjustItemEquippedState_fields {
    inline constexpr int item_id = 1;
    inline constexpr int new_class = 2;
    inline constexpr int new_slot = 3;
    inline constexpr int style_index = 4;
} // namespace CMsgAdjustItemEquippedState_fields

namespace CMsgApplyAutograph_fields {
    inline constexpr int autograph_item_id = 1;
    inline constexpr int item_item_id = 2;
} // namespace CMsgApplyAutograph_fields

namespace CMsgApplyEggEssence_fields {
    inline constexpr int essence_item_id = 1;
    inline constexpr int egg_item_id = 2;
} // namespace CMsgApplyEggEssence_fields

namespace CMsgApplyPennantUpgrade_fields {
    inline constexpr int upgrade_item_id = 1;
    inline constexpr int pennant_item_id = 2;
} // namespace CMsgApplyPennantUpgrade_fields

namespace CMsgApplyRemoteConVars_fields {
    inline constexpr int name = 1;
    inline constexpr int value = 2;
    inline constexpr int version_min = 3;
    inline constexpr int version_max = 4;
    inline constexpr int platform = 5;
} // namespace CMsgApplyRemoteConVars_fields

namespace CMsgApplyStrangePart_fields {
    inline constexpr int strange_part_item_id = 1;
    inline constexpr int item_item_id = 2;
} // namespace CMsgApplyStrangePart_fields

namespace CMsgApplyTeamToPracticeLobby_fields {
    inline constexpr int team_id = 1;
} // namespace CMsgApplyTeamToPracticeLobby_fields

namespace CMsgArcanaVoteMatchVotes_fields {
    inline constexpr int match_id = 1;
    inline constexpr int hero_id = 2;
    inline constexpr int vote_count = 3;
} // namespace CMsgArcanaVoteMatchVotes_fields

namespace CMsgAvailablePredictions_fields {
    inline constexpr int match_id = 1;
    inline constexpr int predictions = 2;
} // namespace CMsgAvailablePredictions_fields

namespace CMsgAvailablePrivateCoachingSession_fields {
    inline constexpr int coaching_session = 1;
    inline constexpr int coaching_session_status = 2;
} // namespace CMsgAvailablePrivateCoachingSession_fields

namespace CMsgAvailablePrivateCoachingSessionList_fields {
    inline constexpr int available_coaching_sessions = 1;
} // namespace CMsgAvailablePrivateCoachingSessionList_fields

namespace CMsgAvailablePrivateCoachingSessionSummary_fields {
    inline constexpr int coaching_session_count = 1;
} // namespace CMsgAvailablePrivateCoachingSessionSummary_fields

namespace CMsgBannedWordList_fields {
    inline constexpr int version = 1;
    inline constexpr int banned_words = 2;
} // namespace CMsgBannedWordList_fields

namespace CMsgBattleCupVictory_fields {
    inline constexpr int account_id = 1;
    inline constexpr int win_date = 2;
    inline constexpr int valid_until = 3;
    inline constexpr int skill_level = 4;
    inline constexpr int tournament_id = 5;
    inline constexpr int division_id = 6;
    inline constexpr int team_id = 7;
    inline constexpr int streak = 8;
    inline constexpr int trophy_id = 9;
} // namespace CMsgBattleCupVictory_fields

namespace CMsgBattleReport_fields {
    inline constexpr int win_loss_window = 1;
    inline constexpr int win_percent = 2;
    inline constexpr int mmr_delta = 3;
    inline constexpr int highlight_score = 4;
} // namespace CMsgBattleReport_fields

namespace CMsgBattleReportAggregateStats_fields {
    inline constexpr int mean = 1;
    inline constexpr int stdev = 2;
} // namespace CMsgBattleReportAggregateStats_fields

namespace CMsgBattleReportHighlights_fields {
    inline constexpr int highlights = 1;
} // namespace CMsgBattleReportHighlights_fields

namespace CMsgBattleReportInfo_fields {
    inline constexpr int timestamp = 1;
    inline constexpr int duration = 2;
    inline constexpr int acknowledged = 3;
    inline constexpr int featured_hero_id = 4;
    inline constexpr int featured_position = 5;
    inline constexpr int games_played = 6;
    inline constexpr int medal_counts = 7;
} // namespace CMsgBattleReportInfo_fields

namespace CMsgBattleReportInfoList_fields {
    inline constexpr int battle_report_info = 1;
} // namespace CMsgBattleReportInfoList_fields

namespace CMsgBattleReport_Game_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int kills = 2;
    inline constexpr int deaths = 3;
    inline constexpr int assists = 4;
    inline constexpr int rank_change = 5;
    inline constexpr int last_hits = 6;
    inline constexpr int denies = 21;
    inline constexpr int gpm = 7;
    inline constexpr int xpm = 8;
    inline constexpr int role = 9;
    inline constexpr int outcome = 10;
    inline constexpr int lane_outcome = 11;
    inline constexpr int ranked = 12;
    inline constexpr int match_id = 13;
    inline constexpr int lane_selection_flags = 14;
    inline constexpr int predicted_position = 15;
    inline constexpr int seconds_dead = 16;
    inline constexpr int winning_team = 17;
    inline constexpr int player_slot = 28;
    inline constexpr int party_game = 19;
    inline constexpr int start_time = 20;
    inline constexpr int bounty_runes = 22;
    inline constexpr int water_runes = 23;
    inline constexpr int power_runes = 24;
    inline constexpr int time_enemy_t1_tower_destroyed = 25;
    inline constexpr int time_friendly_t1_tower_destroyed = 26;
    inline constexpr int enemy_roshan_kills = 27;
    inline constexpr int teleports_used = 29;
    inline constexpr int dewards = 30;
    inline constexpr int camps_stacked = 31;
    inline constexpr int support_gold = 32;
    inline constexpr int hero_damage = 33;
    inline constexpr int hero_healing = 34;
    inline constexpr int tower_damage = 35;
    inline constexpr int successful_smokes = 36;
    inline constexpr int stun_duration = 37;
    inline constexpr int duration = 38;
    inline constexpr int friendly_roshan_kills = 39;
    inline constexpr int previous_rank = 40;
    inline constexpr int game_mode = 41;
    inline constexpr int lobby_type = 42;
    inline constexpr int time_purchased_shard = 43;
    inline constexpr int time_purchased_scepter = 44;
    inline constexpr int item0 = 45;
    inline constexpr int item1 = 46;
    inline constexpr int item2 = 47;
    inline constexpr int item3 = 48;
    inline constexpr int item4 = 49;
    inline constexpr int item5 = 50;
    inline constexpr int selected_facet = 51;
} // namespace CMsgBattleReport_Game_fields

namespace CMsgBattleReport_GameList_fields {
    inline constexpr int games = 1;
} // namespace CMsgBattleReport_GameList_fields

namespace CMsgBingoCard_fields {
    inline constexpr int squares = 1;
} // namespace CMsgBingoCard_fields

namespace CMsgBingoIndividualStatData_fields {
    inline constexpr int stat_id = 1;
    inline constexpr int stat_value = 2;
} // namespace CMsgBingoIndividualStatData_fields

namespace CMsgBingoSquare_fields {
    inline constexpr int stat_id = 1;
    inline constexpr int stat_threshold = 2;
    inline constexpr int upgrade_level = 3;
} // namespace CMsgBingoSquare_fields

namespace CMsgBingoStatsData_fields {
    inline constexpr int stats_data = 1;
} // namespace CMsgBingoStatsData_fields

namespace CMsgBingoTokens_fields {
    inline constexpr int token_count = 1;
} // namespace CMsgBingoTokens_fields

namespace CMsgBingoUserData_fields {
    inline constexpr int key = 1;
    inline constexpr int value = 2;
} // namespace CMsgBingoUserData_fields

namespace CMsgBotGameCreate_fields {
    inline constexpr int search_key = 1;
    inline constexpr int client_version = 2;
    inline constexpr int difficulty_radiant = 3;
    inline constexpr int team = 4;
    inline constexpr int game_mode = 5;
    inline constexpr int difficulty_dire = 6;
} // namespace CMsgBotGameCreate_fields

namespace CMsgCandyShopCandyCount_fields {
    inline constexpr int candy_type = 1;
    inline constexpr int candy_count = 2;
} // namespace CMsgCandyShopCandyCount_fields

namespace CMsgCandyShopCandyQuantity_fields {
    inline constexpr int candy_counts = 1;
} // namespace CMsgCandyShopCandyQuantity_fields

namespace CMsgCandyShopExchangeRecipe_fields {
    inline constexpr int recipe_id = 1;
    inline constexpr int input = 2;
    inline constexpr int output = 3;
} // namespace CMsgCandyShopExchangeRecipe_fields

namespace CMsgCandyShopReward_fields {
    inline constexpr int reward_id = 1;
    inline constexpr int reward_option_id = 2;
    inline constexpr int price = 3;
    inline constexpr int reward_type = 4;
    inline constexpr int item_data = 5;
    inline constexpr int event_action_data = 6;
    inline constexpr int event_points_data = 7;
} // namespace CMsgCandyShopReward_fields

namespace CMsgCandyShopRewardData_EventAction_fields {
    inline constexpr int event_id = 1;
    inline constexpr int action_id = 2;
} // namespace CMsgCandyShopRewardData_EventAction_fields

namespace CMsgCandyShopRewardData_EventPoints_fields {
    inline constexpr int event_id = 1;
    inline constexpr int points = 2;
} // namespace CMsgCandyShopRewardData_EventPoints_fields

namespace CMsgCandyShopRewardData_Item_fields {
    inline constexpr int item_def = 1;
} // namespace CMsgCandyShopRewardData_Item_fields

namespace CMsgCandyShopUserData_fields {
    inline constexpr int inventory_max = 1;
    inline constexpr int inventory = 2;
    inline constexpr int exchange_recipe_max = 3;
    inline constexpr int exchange_reset_timestamp = 4;
    inline constexpr int exchange_recipes = 5;
    inline constexpr int active_reward_max = 6;
    inline constexpr int active_rewards = 7;
    inline constexpr int reroll_charges_max = 8;
    inline constexpr int reroll_charges = 9;
} // namespace CMsgCandyShopUserData_fields

namespace CMsgChatToxicityReport_fields {
    inline constexpr int num_matches_seen = 1;
    inline constexpr int num_messages = 2;
    inline constexpr int num_messages_ml_thinks_toxic = 4;
    inline constexpr int status = 5;
    inline constexpr int result = 6;
    inline constexpr int message = 7;
} // namespace CMsgChatToxicityReport_fields

namespace CMsgChatToxicityToxicPlayerMatchesReport_fields {
    inline constexpr int player_account_id = 1;
    inline constexpr int num_matches_seen = 2;
    inline constexpr int num_messages = 3;
    inline constexpr int num_messages_toxic = 4;
    inline constexpr int first_match_seen = 5;
    inline constexpr int last_match_seen = 6;
} // namespace CMsgChatToxicityToxicPlayerMatchesReport_fields

namespace CMsgCheerConfig_fields {
    inline constexpr int cheers_enabled = 1;
    inline constexpr int is_valid_league_id = 2;
    inline constexpr int window_duration = 3;
    inline constexpr int window_bucket_count = 4;
    inline constexpr int crowd_level_push_time = 6;
    inline constexpr int crowd_level_low = 10;
    inline constexpr int crowd_level_medium = 11;
    inline constexpr int crowd_level_high = 12;
    inline constexpr int cheer_scale_start = 13;
    inline constexpr int cheer_scale_speed = 14;
    inline constexpr int cheer_scale_push_mark = 15;
    inline constexpr int cheer_scale_pull_mark = 16;
    inline constexpr int cheer_scale_pct_of_max_cps_clamp = 17;
    inline constexpr int cheer_scale_dampener_value = 21;
    inline constexpr int cheer_scale_dampener_lerp_time = 22;
    inline constexpr int cheer_factor_bronze = 18;
    inline constexpr int cheer_factor_silver = 19;
    inline constexpr int cheer_factor_gold = 20;
} // namespace CMsgCheerConfig_fields

namespace CMsgCheerState_fields {
    inline constexpr int cheer_types = 1;
    inline constexpr int radiant_crowd_level = 2;
    inline constexpr int dire_crowd_level = 3;
} // namespace CMsgCheerState_fields

namespace CMsgCheerTypeState_fields {
    inline constexpr int cheer_counts = 1;
    inline constexpr int max_per_second = 2;
    inline constexpr int cheer_scale = 3;
    inline constexpr int override_scale = 4;
} // namespace CMsgCheerTypeState_fields

namespace CMsgClaimEventActionData_ItemChoice_fields {
    inline constexpr int grant_item_choice_item_def = 1;
} // namespace CMsgClaimEventActionData_ItemChoice_fields

namespace CMsgClaimEventActionData_ItemGift_fields {
    inline constexpr int give_to_account_id = 1;
    inline constexpr int gift_message = 2;
} // namespace CMsgClaimEventActionData_ItemGift_fields

namespace CMsgClearDecalsForEntityEvent_fields {
    inline constexpr int flagstoclear = 1;
    inline constexpr int entityhandle = 2;
} // namespace CMsgClearDecalsForEntityEvent_fields

namespace CMsgClearEntityDecalsEvent_fields {
    inline constexpr int flagstoclear = 1;
} // namespace CMsgClearEntityDecalsEvent_fields

namespace CMsgClearWorldDecalsEvent_fields {
    inline constexpr int flagstoclear = 1;
} // namespace CMsgClearWorldDecalsEvent_fields

namespace CMsgClientHello_fields {
    inline constexpr int version = 1;
    inline constexpr int socache_have_versions = 2;
    inline constexpr int client_session_need = 3;
    inline constexpr int client_launcher = 4;
    inline constexpr int client_language = 6;
    inline constexpr int engine = 7;
    inline constexpr int steamdatagram_login = 8;
    inline constexpr int platform_id = 9;
    inline constexpr int game_msg = 10;
    inline constexpr int os_type = 11;
    inline constexpr int render_system = 12;
    inline constexpr int render_system_req = 13;
    inline constexpr int screen_width = 14;
    inline constexpr int screen_height = 15;
    inline constexpr int screen_refresh = 16;
    inline constexpr int render_width = 17;
    inline constexpr int render_height = 18;
    inline constexpr int swap_width = 19;
    inline constexpr int swap_height = 20;
    inline constexpr int is_steam_china = 22;
    inline constexpr int is_steam_china_client = 24;
    inline constexpr int platform_name = 23;
} // namespace CMsgClientHello_fields

namespace CMsgClientPingData_fields {
    inline constexpr int relay_codes = 4;
    inline constexpr int relay_pings = 5;
    inline constexpr int region_codes = 8;
    inline constexpr int region_pings = 9;
    inline constexpr int region_ping_failed_bitmask = 10;
} // namespace CMsgClientPingData_fields

namespace CMsgClientSuspended_fields {
    inline constexpr int time_end = 1;
} // namespace CMsgClientSuspended_fields

namespace CMsgClientToGCAcceptInviteToGuild_fields {
    inline constexpr int guild_id = 1;
} // namespace CMsgClientToGCAcceptInviteToGuild_fields

namespace CMsgClientToGCAcceptPrivateCoachingSession_fields {
    inline constexpr int coaching_session_id = 1;
} // namespace CMsgClientToGCAcceptPrivateCoachingSession_fields

namespace CMsgClientToGCAcknowledgeBattleReport_fields {
    inline constexpr int account_id = 1;
    inline constexpr int timestamp = 2;
    inline constexpr int duration = 3;
} // namespace CMsgClientToGCAcknowledgeBattleReport_fields

namespace CMsgClientToGCAcknowledgeReporterUpdates_fields {
    inline constexpr int match_ids = 1;
} // namespace CMsgClientToGCAcknowledgeReporterUpdates_fields

namespace CMsgClientToGCAddGuildRole_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int role_name = 2;
    inline constexpr int role_flags = 3;
} // namespace CMsgClientToGCAddGuildRole_fields

namespace CMsgClientToGCAddPlayerToGuildChat_fields {
    inline constexpr int guild_id = 1;
} // namespace CMsgClientToGCAddPlayerToGuildChat_fields

namespace CMsgClientToGCAggregateMetrics_fields {
    inline constexpr int metric_name = 1;
    inline constexpr int metric_count = 2;
} // namespace CMsgClientToGCAggregateMetrics_fields

namespace CMsgClientToGCApplyGemCombiner_fields {
    inline constexpr int item_id_1 = 1;
    inline constexpr int item_id_2 = 2;
} // namespace CMsgClientToGCApplyGemCombiner_fields

namespace CMsgClientToGCBatchGetPlayerCardRosterRequest_fields {
    inline constexpr int league_id = 1;
    inline constexpr int fantasy_period = 3;
} // namespace CMsgClientToGCBatchGetPlayerCardRosterRequest_fields

namespace CMsgClientToGCBingoClaimRow_fields {
    inline constexpr int league_id = 1;
    inline constexpr int league_phase = 2;
    inline constexpr int row_index = 3;
} // namespace CMsgClientToGCBingoClaimRow_fields

namespace CMsgClientToGCBingoDevAddTokens_fields {
    inline constexpr int league_id = 1;
    inline constexpr int league_phase = 2;
    inline constexpr int token_count = 3;
} // namespace CMsgClientToGCBingoDevAddTokens_fields

namespace CMsgClientToGCBingoDevClearInventory_fields {
    inline constexpr int league_id = 1;
} // namespace CMsgClientToGCBingoDevClearInventory_fields

namespace CMsgClientToGCBingoDevRerollCard_fields {
    inline constexpr int league_id = 1;
    inline constexpr int league_phase = 2;
} // namespace CMsgClientToGCBingoDevRerollCard_fields

namespace CMsgClientToGCBingoGetStatsData_fields {
    inline constexpr int league_id = 1;
    inline constexpr int league_phase = 2;
} // namespace CMsgClientToGCBingoGetStatsData_fields

namespace CMsgClientToGCBingoGetUserData_fields {
    inline constexpr int league_id = 1;
} // namespace CMsgClientToGCBingoGetUserData_fields

namespace CMsgClientToGCBingoShuffleCard_fields {
    inline constexpr int league_id = 1;
    inline constexpr int league_phase = 2;
} // namespace CMsgClientToGCBingoShuffleCard_fields

namespace CMsgClientToGCCancelInviteToGuild_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int target_account_id = 2;
} // namespace CMsgClientToGCCancelInviteToGuild_fields

namespace CMsgClientToGCCancelUnfinalizedTransactions_fields {
    inline constexpr int unused = 1;
} // namespace CMsgClientToGCCancelUnfinalizedTransactions_fields

namespace CMsgClientToGCCancelUnfinalizedTransactionsResponse_fields {
    inline constexpr int result = 1;
} // namespace CMsgClientToGCCancelUnfinalizedTransactionsResponse_fields

namespace CMsgClientToGCCandyShopDevClearInventory_fields {
    inline constexpr int candy_shop_id = 1;
} // namespace CMsgClientToGCCandyShopDevClearInventory_fields

namespace CMsgClientToGCCandyShopDevClearInventoryResponse_fields {
    inline constexpr int response = 1;
} // namespace CMsgClientToGCCandyShopDevClearInventoryResponse_fields

namespace CMsgClientToGCCandyShopDevGrantCandy_fields {
    inline constexpr int candy_shop_id = 1;
    inline constexpr int candy_quantity = 2;
} // namespace CMsgClientToGCCandyShopDevGrantCandy_fields

namespace CMsgClientToGCCandyShopDevGrantCandyBags_fields {
    inline constexpr int candy_shop_id = 1;
    inline constexpr int quantity = 2;
} // namespace CMsgClientToGCCandyShopDevGrantCandyBags_fields

namespace CMsgClientToGCCandyShopDevGrantCandyBagsResponse_fields {
    inline constexpr int response = 1;
} // namespace CMsgClientToGCCandyShopDevGrantCandyBagsResponse_fields

namespace CMsgClientToGCCandyShopDevGrantCandyResponse_fields {
    inline constexpr int response = 1;
} // namespace CMsgClientToGCCandyShopDevGrantCandyResponse_fields

namespace CMsgClientToGCCandyShopDevGrantRerollCharges_fields {
    inline constexpr int candy_shop_id = 1;
    inline constexpr int reroll_charges = 2;
} // namespace CMsgClientToGCCandyShopDevGrantRerollCharges_fields

namespace CMsgClientToGCCandyShopDevGrantRerollChargesResponse_fields {
    inline constexpr int response = 1;
} // namespace CMsgClientToGCCandyShopDevGrantRerollChargesResponse_fields

namespace CMsgClientToGCCandyShopDevResetShop_fields {
    inline constexpr int candy_shop_id = 1;
} // namespace CMsgClientToGCCandyShopDevResetShop_fields

namespace CMsgClientToGCCandyShopDevResetShopResponse_fields {
    inline constexpr int response = 1;
} // namespace CMsgClientToGCCandyShopDevResetShopResponse_fields

namespace CMsgClientToGCCandyShopDevShuffleExchange_fields {
    inline constexpr int candy_shop_id = 1;
} // namespace CMsgClientToGCCandyShopDevShuffleExchange_fields

namespace CMsgClientToGCCandyShopDevShuffleExchangeResponse_fields {
    inline constexpr int response = 1;
} // namespace CMsgClientToGCCandyShopDevShuffleExchangeResponse_fields

namespace CMsgClientToGCCandyShopDoExchange_fields {
    inline constexpr int candy_shop_id = 1;
    inline constexpr int recipe_id = 2;
} // namespace CMsgClientToGCCandyShopDoExchange_fields

namespace CMsgClientToGCCandyShopDoVariableExchange_fields {
    inline constexpr int candy_shop_id = 1;
    inline constexpr int input = 2;
    inline constexpr int output = 3;
} // namespace CMsgClientToGCCandyShopDoVariableExchange_fields

namespace CMsgClientToGCCandyShopGetUserData_fields {
    inline constexpr int candy_shop_id = 1;
} // namespace CMsgClientToGCCandyShopGetUserData_fields

namespace CMsgClientToGCCandyShopOpenBags_fields {
    inline constexpr int candy_shop_id = 1;
    inline constexpr int bag_count = 2;
} // namespace CMsgClientToGCCandyShopOpenBags_fields

namespace CMsgClientToGCCandyShopPurchaseReward_fields {
    inline constexpr int candy_shop_id = 1;
    inline constexpr int reward_id = 2;
} // namespace CMsgClientToGCCandyShopPurchaseReward_fields

namespace CMsgClientToGCCandyShopRerollRewards_fields {
    inline constexpr int candy_shop_id = 1;
} // namespace CMsgClientToGCCandyShopRerollRewards_fields

namespace CMsgClientToGCCavernCrawlClaimRoom_fields {
    inline constexpr int event_id = 1;
    inline constexpr int room_id = 2;
    inline constexpr int map_variant = 3;
} // namespace CMsgClientToGCCavernCrawlClaimRoom_fields

namespace CMsgClientToGCCavernCrawlGetClaimedRoomCount_fields {
    inline constexpr int event_id = 1;
} // namespace CMsgClientToGCCavernCrawlGetClaimedRoomCount_fields

namespace CMsgClientToGCCavernCrawlRequestMapState_fields {
    inline constexpr int event_id = 1;
} // namespace CMsgClientToGCCavernCrawlRequestMapState_fields

namespace CMsgClientToGCCavernCrawlUseItemOnPath_fields {
    inline constexpr int event_id = 1;
    inline constexpr int path_id = 2;
    inline constexpr int item_type = 3;
    inline constexpr int map_variant = 4;
} // namespace CMsgClientToGCCavernCrawlUseItemOnPath_fields

namespace CMsgClientToGCCavernCrawlUseItemOnRoom_fields {
    inline constexpr int event_id = 1;
    inline constexpr int room_id = 2;
    inline constexpr int item_type = 3;
    inline constexpr int map_variant = 4;
} // namespace CMsgClientToGCCavernCrawlUseItemOnRoom_fields

namespace CMsgClientToGCChinaSSAAcceptedResponse_fields {
    inline constexpr int agreement_accepted = 1;
} // namespace CMsgClientToGCChinaSSAAcceptedResponse_fields

namespace CMsgClientToGCChinaSSAURLResponse_fields {
    inline constexpr int agreement_url = 1;
} // namespace CMsgClientToGCChinaSSAURLResponse_fields

namespace CMsgClientToGCClaimEventAction_fields {
    inline constexpr int event_id = 1;
    inline constexpr int action_id = 2;
    inline constexpr int quantity = 3;
    inline constexpr int score_mode = 4;
    inline constexpr int suppress_rewards = 5;
    inline constexpr int claim_data = 6;
    inline constexpr int consume_item_id = 7;
} // namespace CMsgClientToGCClaimEventAction_fields

namespace CMsgClientToGCClaimEventActionUsingItem_fields {
    inline constexpr int event_id = 1;
    inline constexpr int action_id = 2;
    inline constexpr int item_id = 3;
    inline constexpr int quantity = 4;
    inline constexpr int suppress_rewards = 5;
} // namespace CMsgClientToGCClaimEventActionUsingItem_fields

namespace CMsgClientToGCClaimEventActionUsingItemResponse_fields {
    inline constexpr int action_results = 1;
} // namespace CMsgClientToGCClaimEventActionUsingItemResponse_fields

namespace CMsgClientToGCClaimLeaderboardRewards_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int event_id = 2;
} // namespace CMsgClientToGCClaimLeaderboardRewards_fields

namespace CMsgClientToGCClaimSwag_fields {
    inline constexpr int event_id = 1;
    inline constexpr int action_id = 2;
    inline constexpr int data = 3;
} // namespace CMsgClientToGCClaimSwag_fields

namespace CMsgClientToGCCoachFriend_fields {
    inline constexpr int target_account_id = 1;
} // namespace CMsgClientToGCCoachFriend_fields

namespace CMsgClientToGCCollectorsCacheAvailableDataRequest_fields {
    inline constexpr int contest_id = 1;
} // namespace CMsgClientToGCCollectorsCacheAvailableDataRequest_fields

namespace CMsgClientToGCConvertEventPoints_fields {
    inline constexpr int event_id_points_to_buy = 1;
    inline constexpr int event_id_points_to_spend = 2;
    inline constexpr int num_points_to_buy = 3;
    inline constexpr int num_points_to_spend = 4;
} // namespace CMsgClientToGCConvertEventPoints_fields

namespace CMsgClientToGCCraftworksCraftRecipe_fields {
    inline constexpr int craftworks_id = 1;
    inline constexpr int recipe_id = 2;
} // namespace CMsgClientToGCCraftworksCraftRecipe_fields

namespace CMsgClientToGCCraftworksGetUserData_fields {
    inline constexpr int craftworks_id = 1;
} // namespace CMsgClientToGCCraftworksGetUserData_fields

namespace CMsgClientToGCCreateGuild_fields {
    inline constexpr int guild_info = 1;
    inline constexpr int guild_chat_type = 2;
} // namespace CMsgClientToGCCreateGuild_fields

namespace CMsgClientToGCCreateHeroStatue_fields {
    inline constexpr int source_item_id = 1;
    inline constexpr int hero_id = 3;
    inline constexpr int sequence_name = 4;
    inline constexpr int cycle = 5;
    inline constexpr int wearables = 6;
    inline constexpr int inscription = 7;
    inline constexpr int styles = 8;
    inline constexpr int reforger_item_id = 9;
    inline constexpr int tournament_drop = 10;
} // namespace CMsgClientToGCCreateHeroStatue_fields

namespace CMsgClientToGCCreatePlayerCardPack_fields {
    inline constexpr int card_dust_item_id = 1;
    inline constexpr int event_id = 2;
    inline constexpr int premium_pack = 3;
} // namespace CMsgClientToGCCreatePlayerCardPack_fields

namespace CMsgClientToGCCreateStaticRecipe_fields {
    inline constexpr int item_id = 1;
    inline constexpr int slot_id = 2;
} // namespace CMsgClientToGCCreateStaticRecipe_fields

namespace CMsgClientToGCCreateStickerbookPageRequest_fields {
    inline constexpr int team_id = 1;
    inline constexpr int event_id = 2;
    inline constexpr int page_type = 3;
} // namespace CMsgClientToGCCreateStickerbookPageRequest_fields

namespace CMsgClientToGCCreateTeamPlayerCardPack_fields {
    inline constexpr int card_dust_item_id = 1;
    inline constexpr int event_id = 2;
    inline constexpr int premium_pack = 3;
    inline constexpr int team_id = 4;
} // namespace CMsgClientToGCCreateTeamPlayerCardPack_fields

namespace CMsgClientToGCDeclineInviteToGuild_fields {
    inline constexpr int guild_id = 1;
} // namespace CMsgClientToGCDeclineInviteToGuild_fields

namespace CMsgClientToGCDeleteStickerbookPageRequest_fields {
    inline constexpr int page_num = 1;
    inline constexpr int sticker_count = 2;
    inline constexpr int sticker_max = 3;
} // namespace CMsgClientToGCDeleteStickerbookPageRequest_fields

namespace CMsgClientToGCDevGrantEventAction_fields {
    inline constexpr int event_id = 1;
    inline constexpr int action_id = 2;
    inline constexpr int action_score = 3;
} // namespace CMsgClientToGCDevGrantEventAction_fields

namespace CMsgClientToGCDevGrantEventPoints_fields {
    inline constexpr int event_id = 1;
    inline constexpr int event_points = 2;
    inline constexpr int premium_points = 3;
} // namespace CMsgClientToGCDevGrantEventPoints_fields

namespace CMsgClientToGCDevResetEventActions_fields {
    inline constexpr int event_id = 1;
    inline constexpr int start_action_id = 2;
    inline constexpr int end_action_id = 3;
    inline constexpr int remove_audit = 4;
} // namespace CMsgClientToGCDevResetEventActions_fields

namespace CMsgClientToGCDevResetEventState_fields {
    inline constexpr int event_id = 1;
    inline constexpr int remove_audit = 2;
} // namespace CMsgClientToGCDevResetEventState_fields

namespace CMsgClientToGCDotaLabsFeedback_fields {
    inline constexpr int language = 1;
    inline constexpr int feedback_item = 2;
    inline constexpr int feedback = 3;
} // namespace CMsgClientToGCDotaLabsFeedback_fields

namespace CMsgClientToGCEquipItems_fields {
    inline constexpr int equips = 1;
} // namespace CMsgClientToGCEquipItems_fields

namespace CMsgClientToGCEquipItemsResponse_fields {
    inline constexpr int so_cache_version_id = 1;
} // namespace CMsgClientToGCEquipItemsResponse_fields

namespace CMsgClientToGCFantasyCraftingDevModifyTablet_fields {
    inline constexpr int fantasy_league = 1;
    inline constexpr int reset_tablet = 2;
    inline constexpr int modify_tokens = 3;
    inline constexpr int upgrade_tablets = 6;
    inline constexpr int fantasy_period = 5;
} // namespace CMsgClientToGCFantasyCraftingDevModifyTablet_fields

namespace CMsgClientToGCFantasyCraftingGenerateTablets_fields {
    inline constexpr int fantasy_role = 1;
    inline constexpr int team_id = 2;
} // namespace CMsgClientToGCFantasyCraftingGenerateTablets_fields

namespace CMsgClientToGCFantasyCraftingGetData_fields {
    inline constexpr int fantasy_league = 1;
    inline constexpr int account_id = 2;
} // namespace CMsgClientToGCFantasyCraftingGetData_fields

namespace CMsgClientToGCFantasyCraftingPerformOperation_fields {
    inline constexpr int fantasy_league = 1;
    inline constexpr int tablet_id = 2;
    inline constexpr int operation_id = 3;
    inline constexpr int extra_data = 4;
} // namespace CMsgClientToGCFantasyCraftingPerformOperation_fields

namespace CMsgClientToGCFantasyCraftingRerollOptions_fields {
    inline constexpr int fantasy_league = 1;
} // namespace CMsgClientToGCFantasyCraftingRerollOptions_fields

namespace CMsgClientToGCFantasyCraftingSelectGlobalPrefix_fields {
    inline constexpr int fantasy_league = 1;
    inline constexpr int prefix = 2;
} // namespace CMsgClientToGCFantasyCraftingSelectGlobalPrefix_fields

namespace CMsgClientToGCFantasyCraftingSelectGlobalSuffix_fields {
    inline constexpr int fantasy_league = 1;
    inline constexpr int suffix = 2;
} // namespace CMsgClientToGCFantasyCraftingSelectGlobalSuffix_fields

namespace CMsgClientToGCFantasyCraftingSelectPlayer_fields {
    inline constexpr int fantasy_league = 1;
    inline constexpr int account_id = 2;
} // namespace CMsgClientToGCFantasyCraftingSelectPlayer_fields

namespace CMsgClientToGCFantasyCraftingSelectTeam_fields {
    inline constexpr int fantasy_league = 1;
    inline constexpr int role = 2;
    inline constexpr int team_id = 3;
} // namespace CMsgClientToGCFantasyCraftingSelectTeam_fields

namespace CMsgClientToGCFightingGameAnswerChallenge_fields {
    inline constexpr int challenger_account_id = 1;
    inline constexpr int accept = 2;
} // namespace CMsgClientToGCFightingGameAnswerChallenge_fields

namespace CMsgClientToGCFightingGameCancelChallengeFriend_fields {
    inline constexpr int friend_account_id = 1;
} // namespace CMsgClientToGCFightingGameCancelChallengeFriend_fields

namespace CMsgClientToGCFightingGameChallengeFriend_fields {
    inline constexpr int friend_account_id = 1;
} // namespace CMsgClientToGCFightingGameChallengeFriend_fields

namespace CMsgClientToGCFindTopSourceTVGames_fields {
    inline constexpr int search_key = 1;
    inline constexpr int league_id = 2;
    inline constexpr int hero_id = 3;
    inline constexpr int start_game = 4;
    inline constexpr int game_list_index = 5;
    inline constexpr int lobby_ids = 6;
} // namespace CMsgClientToGCFindTopSourceTVGames_fields

namespace CMsgClientToGCFriendsPlayedCustomGameRequest_fields {
    inline constexpr int custom_game_id = 1;
} // namespace CMsgClientToGCFriendsPlayedCustomGameRequest_fields

namespace CMsgClientToGCGetAllHeroOrderResponse_fields {
    inline constexpr int hero_ids = 1;
} // namespace CMsgClientToGCGetAllHeroOrderResponse_fields

namespace CMsgClientToGCGetAllHeroProgress_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgClientToGCGetAllHeroProgress_fields

namespace CMsgClientToGCGetAllHeroProgressResponse_fields {
    inline constexpr int account_id = 1;
    inline constexpr int curr_hero_id = 2;
    inline constexpr int laps_completed = 3;
    inline constexpr int curr_hero_games = 4;
    inline constexpr int curr_lap_time_started = 5;
    inline constexpr int curr_lap_games = 6;
    inline constexpr int best_lap_games = 7;
    inline constexpr int best_lap_time = 8;
    inline constexpr int lap_heroes_completed = 9;
    inline constexpr int lap_heroes_remaining = 10;
    inline constexpr int next_hero_id = 11;
    inline constexpr int prev_hero_id = 12;
    inline constexpr int prev_hero_games = 13;
    inline constexpr int prev_avg_tries = 14;
    inline constexpr int curr_avg_tries = 15;
    inline constexpr int next_avg_tries = 16;
    inline constexpr int full_lap_avg_tries = 17;
    inline constexpr int curr_lap_avg_tries = 18;
    inline constexpr int profile_name = 19;
    inline constexpr int start_hero_id = 20;
} // namespace CMsgClientToGCGetAllHeroProgressResponse_fields

namespace CMsgClientToGCGetAvailablePrivateCoachingSessions_fields {
    inline constexpr int language = 1;
} // namespace CMsgClientToGCGetAvailablePrivateCoachingSessions_fields

namespace CMsgClientToGCGetBattleReport_fields {
    inline constexpr int account_id = 1;
    inline constexpr int timestamp = 2;
    inline constexpr int duration = 3;
} // namespace CMsgClientToGCGetBattleReport_fields

namespace CMsgClientToGCGetBattleReportAggregateStats_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int predicted_position = 2;
} // namespace CMsgClientToGCGetBattleReportAggregateStats_fields

namespace CMsgClientToGCGetBattleReportInfo_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgClientToGCGetBattleReportInfo_fields

namespace CMsgClientToGCGetBattleReportMatchHistory_fields {
    inline constexpr int account_id = 1;
    inline constexpr int timestamp = 2;
    inline constexpr int duration = 3;
} // namespace CMsgClientToGCGetBattleReportMatchHistory_fields

namespace CMsgClientToGCGetEventCoupon_fields {
    inline constexpr int event_id = 1;
} // namespace CMsgClientToGCGetEventCoupon_fields

namespace CMsgClientToGCGetEventGoals_fields {
    inline constexpr int event_ids = 1;
} // namespace CMsgClientToGCGetEventGoals_fields

namespace CMsgClientToGCGetEventPoints_fields {
    inline constexpr int event_id = 1;
    inline constexpr int account_id = 2;
} // namespace CMsgClientToGCGetEventPoints_fields

namespace CMsgClientToGCGetEventRanking_fields {
    inline constexpr int event_id = 1;
    inline constexpr int account_id = 2;
} // namespace CMsgClientToGCGetEventRanking_fields

namespace CMsgClientToGCGetEventRankingResponse_fields {
    inline constexpr int event_id = 1;
    inline constexpr int account_id = 2;
    inline constexpr int score = 3;
    inline constexpr int percentile = 4;
    inline constexpr int final_rank_bucket = 5;
    inline constexpr int update_in_progress = 6;
} // namespace CMsgClientToGCGetEventRankingResponse_fields

namespace CMsgClientToGCGetFavoritePlayers_fields {
    inline constexpr int pagination_key = 1;
    inline constexpr int pagination_count = 2;
} // namespace CMsgClientToGCGetFavoritePlayers_fields

namespace CMsgClientToGCGetGiftPermissionsResponse_fields {
    inline constexpr int account_id = 1;
    inline constexpr int permission = 2;
} // namespace CMsgClientToGCGetGiftPermissionsResponse_fields

namespace CMsgClientToGCGetInFlightItemCharges_fields {
    inline constexpr int item_def = 1;
} // namespace CMsgClientToGCGetInFlightItemCharges_fields

namespace CMsgClientToGCGetLimitedItemPurchaseQuantity_fields {
    inline constexpr int item_def = 1;
} // namespace CMsgClientToGCGetLimitedItemPurchaseQuantity_fields

namespace CMsgClientToGCGetPeriodicResource_fields {
    inline constexpr int account_id = 1;
    inline constexpr int periodic_resource_id = 2;
    inline constexpr int timestamp = 3;
} // namespace CMsgClientToGCGetPeriodicResource_fields

namespace CMsgClientToGCGetPlayerCardRosterRequest_fields {
    inline constexpr int league_id = 1;
    inline constexpr int fantasy_period = 3;
} // namespace CMsgClientToGCGetPlayerCardRosterRequest_fields

namespace CMsgClientToGCGetProfileCard_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgClientToGCGetProfileCard_fields

namespace CMsgClientToGCGetProfileTickets_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgClientToGCGetProfileTickets_fields

namespace CMsgClientToGCGetQuestProgress_fields {
    inline constexpr int quest_ids = 1;
} // namespace CMsgClientToGCGetQuestProgress_fields

namespace CMsgClientToGCGetQuestProgressResponse_fields {
    inline constexpr int challenge_id = 1;
    inline constexpr int time_completed = 2;
    inline constexpr int attempts = 3;
    inline constexpr int hero_id = 4;
    inline constexpr int template_id = 5;
    inline constexpr int quest_rank = 6;
} // namespace CMsgClientToGCGetQuestProgressResponse_fields

namespace CMsgClientToGCGetStickerbookRequest_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgClientToGCGetStickerbookRequest_fields

namespace CMsgClientToGCGetTrophyList_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgClientToGCGetTrophyList_fields

namespace CMsgClientToGCGetTrophyListResponse_fields {
    inline constexpr int trophy_id = 1;
    inline constexpr int trophy_score = 2;
    inline constexpr int last_updated = 3;
} // namespace CMsgClientToGCGetTrophyListResponse_fields

namespace CMsgClientToGCGuildFeedRequest_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int last_seen_id = 2;
} // namespace CMsgClientToGCGuildFeedRequest_fields

namespace CMsgClientToGCHasPlayerVotedForMVP_fields {
    inline constexpr int match_id = 1;
} // namespace CMsgClientToGCHasPlayerVotedForMVP_fields

namespace CMsgClientToGCHasPlayerVotedForMVPResponse_fields {
    inline constexpr int result = 1;
} // namespace CMsgClientToGCHasPlayerVotedForMVPResponse_fields

namespace CMsgClientToGCIntegrityStatus_fields {
    inline constexpr int id = 1;
    inline constexpr int extended = 2;
    inline constexpr int value = 3;
    inline constexpr int string_value = 4;
} // namespace CMsgClientToGCIntegrityStatus_fields

namespace CMsgClientToGCInviteToDemoMode_fields {
    inline constexpr int server_id = 1;
    inline constexpr int invited_player_id = 2;
} // namespace CMsgClientToGCInviteToDemoMode_fields

namespace CMsgClientToGCInviteToGuild_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int target_account_id = 2;
} // namespace CMsgClientToGCInviteToGuild_fields

namespace CMsgClientToGCItemBattlerDevGrantItem_fields {
    inline constexpr int item_definition_id = 1;
} // namespace CMsgClientToGCItemBattlerDevGrantItem_fields

namespace CMsgClientToGCJoinGuild_fields {
    inline constexpr int guild_id = 1;
} // namespace CMsgClientToGCJoinGuild_fields

namespace CMsgClientToGCJoinPartyFromBeacon_fields {
    inline constexpr int party_id = 1;
    inline constexpr int account_id = 2;
    inline constexpr int beacon_type = 3;
} // namespace CMsgClientToGCJoinPartyFromBeacon_fields

namespace CMsgClientToGCJoinPlaytest_fields {
    inline constexpr int client_version = 1;
} // namespace CMsgClientToGCJoinPlaytest_fields

namespace CMsgClientToGCJoinPlaytestResponse_fields {
    inline constexpr int error = 1;
} // namespace CMsgClientToGCJoinPlaytestResponse_fields

namespace CMsgClientToGCKickGuildMember_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int target_account_id = 2;
} // namespace CMsgClientToGCKickGuildMember_fields

namespace CMsgClientToGCLeaveGuild_fields {
    inline constexpr int guild_id = 1;
} // namespace CMsgClientToGCLeaveGuild_fields

namespace CMsgClientToGCLookupAccountName_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgClientToGCLookupAccountName_fields

namespace CMsgClientToGCLookupAccountNameResponse_fields {
    inline constexpr int account_id = 1;
    inline constexpr int account_name = 2;
} // namespace CMsgClientToGCLookupAccountNameResponse_fields

namespace CMsgClientToGCMMInfo_fields {
    inline constexpr int lane_selection_flags = 1;
    inline constexpr int high_priority_disabled = 2;
} // namespace CMsgClientToGCMMInfo_fields

namespace CMsgClientToGCMVPVoteTimeout_fields {
    inline constexpr int match_id = 1;
} // namespace CMsgClientToGCMVPVoteTimeout_fields

namespace CMsgClientToGCMVPVoteTimeoutResponse_fields {
    inline constexpr int result = 1;
} // namespace CMsgClientToGCMVPVoteTimeoutResponse_fields

namespace CMsgClientToGCMatchesMinimalRequest_fields {
    inline constexpr int match_ids = 1;
} // namespace CMsgClientToGCMatchesMinimalRequest_fields

namespace CMsgClientToGCMatchesMinimalResponse_fields {
    inline constexpr int matches = 1;
    inline constexpr int last_match = 2;
} // namespace CMsgClientToGCMatchesMinimalResponse_fields

namespace CMsgClientToGCModifyGuildRole_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int role_id = 2;
    inline constexpr int role_name = 3;
    inline constexpr int role_flags = 4;
} // namespace CMsgClientToGCModifyGuildRole_fields

namespace CMsgClientToGCMonsterHunterClaimCodexReward_fields {
    inline constexpr int codex_id = 1;
    inline constexpr int reward = 2;
} // namespace CMsgClientToGCMonsterHunterClaimCodexReward_fields

namespace CMsgClientToGCMonsterHunterClaimReward_fields {
    inline constexpr int item_id = 1;
    inline constexpr int hunter_rank_reward = 2;
} // namespace CMsgClientToGCMonsterHunterClaimReward_fields

namespace CMsgClientToGCMonsterHunterClaimSetReward_fields {
    inline constexpr int item_sets = 1;
} // namespace CMsgClientToGCMonsterHunterClaimSetReward_fields

namespace CMsgClientToGCMonsterHunterDevClaimInvestigationRewards_fields {
    inline constexpr int investigation_game_state = 1;
    inline constexpr int win = 2;
} // namespace CMsgClientToGCMonsterHunterDevClaimInvestigationRewards_fields

namespace CMsgClientToGCMonsterHunterDevGrantMaterials_fields {
    inline constexpr int material_quantity = 1;
} // namespace CMsgClientToGCMonsterHunterDevGrantMaterials_fields

namespace CMsgClientToGCMonsterHunterDevModifyHeroCodex_fields {
    inline constexpr int actions = 1;
} // namespace CMsgClientToGCMonsterHunterDevModifyHeroCodex_fields

namespace CMsgClientToGCMonsterHunterDevResetAll_fields {
    inline constexpr int reset_codex_only = 1;
} // namespace CMsgClientToGCMonsterHunterDevResetAll_fields

namespace CMsgClientToGCMonsterHunterFeedback_fields {
    inline constexpr int language = 1;
    inline constexpr int feedback = 2;
} // namespace CMsgClientToGCMonsterHunterFeedback_fields

namespace CMsgClientToGCMonsterHunterGiftMaterials_fields {
    inline constexpr int token_gift = 1;
    inline constexpr int recipient_account_id = 2;
    inline constexpr int periodic_resource_id = 3;
} // namespace CMsgClientToGCMonsterHunterGiftMaterials_fields

namespace CMsgClientToGCMonsterHunterRequestMaterialsNeededByFriend_fields {
    inline constexpr int friend_account_id = 1;
} // namespace CMsgClientToGCMonsterHunterRequestMaterialsNeededByFriend_fields

namespace CMsgClientToGCMonsterHunterTradeMaterials_fields {
    inline constexpr int material_offer = 1;
    inline constexpr int material_request = 2;
    inline constexpr int recipe_id = 3;
} // namespace CMsgClientToGCMonsterHunterTradeMaterials_fields

namespace CMsgClientToGCNameItem_fields {
    inline constexpr int subject_item_id = 1;
    inline constexpr int tool_item_id = 2;
    inline constexpr int name = 3;
} // namespace CMsgClientToGCNameItem_fields

namespace CMsgClientToGCNewBloomGift_fields {
    inline constexpr int defindex = 1;
    inline constexpr int lobby_id = 2;
    inline constexpr int target_account_ids = 3;
} // namespace CMsgClientToGCNewBloomGift_fields

namespace CMsgClientToGCNewBloomGiftResponse_fields {
    inline constexpr int result = 1;
    inline constexpr int received_account_ids = 2;
} // namespace CMsgClientToGCNewBloomGiftResponse_fields

namespace CMsgClientToGCOpenPlayerCardPack_fields {
    inline constexpr int player_card_pack_item_id = 1;
    inline constexpr int team_id = 2;
    inline constexpr int deprecated_league_id = 3;
    inline constexpr int region = 4;
} // namespace CMsgClientToGCOpenPlayerCardPack_fields

namespace CMsgClientToGCOrderStickerbookTeamPageRequest_fields {
    inline constexpr int page_order_sequence = 1;
} // namespace CMsgClientToGCOrderStickerbookTeamPageRequest_fields

namespace CMsgClientToGCOverwatchReplayError_fields {
    inline constexpr int overwatch_replay_id = 1;
} // namespace CMsgClientToGCOverwatchReplayError_fields

namespace CMsgClientToGCOverworldClaimEncounterReward_fields {
    inline constexpr int overworld_id = 1;
    inline constexpr int node_id = 2;
    inline constexpr int reward_data = 3;
    inline constexpr int periodic_resource_id = 4;
    inline constexpr int extra_reward_data = 5;
    inline constexpr int leaderboard_data = 6;
    inline constexpr int leaderboard_index = 7;
    inline constexpr int should_claim_reward = 8;
} // namespace CMsgClientToGCOverworldClaimEncounterReward_fields

namespace CMsgClientToGCOverworldClaimFortunePermanentReward_fields {
    inline constexpr int overworld_id = 1;
    inline constexpr int fortune_id = 2;
} // namespace CMsgClientToGCOverworldClaimFortunePermanentReward_fields

namespace CMsgClientToGCOverworldClaimFortuneReward_fields {
    inline constexpr int overworld_id = 1;
} // namespace CMsgClientToGCOverworldClaimFortuneReward_fields

namespace CMsgClientToGCOverworldClaimFortuneTellerStoryNode_fields {
    inline constexpr int overworld_id = 1;
    inline constexpr int story_node_id = 2;
} // namespace CMsgClientToGCOverworldClaimFortuneTellerStoryNode_fields

namespace CMsgClientToGCOverworldCompletePath_fields {
    inline constexpr int overworld_id = 1;
    inline constexpr int path_id = 2;
    inline constexpr int use_path_unlocker = 3;
    inline constexpr int dev_ignore_release_schedule = 4;
} // namespace CMsgClientToGCOverworldCompletePath_fields

namespace CMsgClientToGCOverworldDevClearFortune_fields {
    inline constexpr int overworld_id = 1;
    inline constexpr int fortune_id = 2;
} // namespace CMsgClientToGCOverworldDevClearFortune_fields

namespace CMsgClientToGCOverworldDevClearInventory_fields {
    inline constexpr int overworld_id = 1;
} // namespace CMsgClientToGCOverworldDevClearInventory_fields

namespace CMsgClientToGCOverworldDevGrantFortuneTellerCoin_fields {
    inline constexpr int overworld_id = 1;
} // namespace CMsgClientToGCOverworldDevGrantFortuneTellerCoin_fields

namespace CMsgClientToGCOverworldDevGrantTokens_fields {
    inline constexpr int overworld_id = 1;
    inline constexpr int token_quantity = 2;
} // namespace CMsgClientToGCOverworldDevGrantTokens_fields

namespace CMsgClientToGCOverworldDevResetAll_fields {
    inline constexpr int overworld_id = 1;
} // namespace CMsgClientToGCOverworldDevResetAll_fields

namespace CMsgClientToGCOverworldDevResetNode_fields {
    inline constexpr int overworld_id = 1;
    inline constexpr int node_id = 2;
} // namespace CMsgClientToGCOverworldDevResetNode_fields

namespace CMsgClientToGCOverworldDevSetFortune_fields {
    inline constexpr int overworld_id = 1;
    inline constexpr int fortune_id = 2;
} // namespace CMsgClientToGCOverworldDevSetFortune_fields

namespace CMsgClientToGCOverworldFeedback_fields {
    inline constexpr int language = 1;
    inline constexpr int overworld_id = 2;
    inline constexpr int feedback = 3;
} // namespace CMsgClientToGCOverworldFeedback_fields

namespace CMsgClientToGCOverworldGetDynamicImage_fields {
    inline constexpr int magic = 1;
    inline constexpr int image_id = 2;
    inline constexpr int language = 3;
} // namespace CMsgClientToGCOverworldGetDynamicImage_fields

namespace CMsgClientToGCOverworldGetUserData_fields {
    inline constexpr int overworld_id = 1;
} // namespace CMsgClientToGCOverworldGetUserData_fields

namespace CMsgClientToGCOverworldGiftTokens_fields {
    inline constexpr int overworld_id = 1;
    inline constexpr int token_gift = 2;
    inline constexpr int recipient_account_id = 3;
    inline constexpr int periodic_resource_id = 4;
} // namespace CMsgClientToGCOverworldGiftTokens_fields

namespace CMsgClientToGCOverworldMinigameAction_fields {
    inline constexpr int overworld_id = 1;
    inline constexpr int node_id = 2;
    inline constexpr int action = 3;
    inline constexpr int selection = 4;
    inline constexpr int option_value = 5;
    inline constexpr int currency_amount = 6;
} // namespace CMsgClientToGCOverworldMinigameAction_fields

namespace CMsgClientToGCOverworldMoveToNode_fields {
    inline constexpr int overworld_id = 1;
    inline constexpr int node_id = 2;
} // namespace CMsgClientToGCOverworldMoveToNode_fields

namespace CMsgClientToGCOverworldRequestFortune_fields {
    inline constexpr int overworld_id = 1;
} // namespace CMsgClientToGCOverworldRequestFortune_fields

namespace CMsgClientToGCOverworldRequestTokensNeededByFriend_fields {
    inline constexpr int friend_account_id = 1;
    inline constexpr int overworld_id = 2;
} // namespace CMsgClientToGCOverworldRequestTokensNeededByFriend_fields

namespace CMsgClientToGCOverworldTradeTokens_fields {
    inline constexpr int overworld_id = 1;
    inline constexpr int token_offer = 2;
    inline constexpr int token_request = 3;
    inline constexpr int recipe = 4;
    inline constexpr int encounter_id = 5;
} // namespace CMsgClientToGCOverworldTradeTokens_fields

namespace CMsgClientToGCOverworldVisitEncounter_fields {
    inline constexpr int overworld_id = 1;
    inline constexpr int node_id = 2;
} // namespace CMsgClientToGCOverworldVisitEncounter_fields

namespace CMsgClientToGCPackBundle_fields {
    inline constexpr int item_ids = 1;
    inline constexpr int bundle_item_def_index = 2;
} // namespace CMsgClientToGCPackBundle_fields

namespace CMsgClientToGCPlaceCollectionStickersRequest_fields {
    inline constexpr int page_num = 1;
    inline constexpr int slot = 2;
    inline constexpr int new_item_id = 3;
    inline constexpr int old_item_def_id = 4;
    inline constexpr int old_quality = 5;
} // namespace CMsgClientToGCPlaceCollectionStickersRequest_fields

namespace CMsgClientToGCPlaceStickersRequest_fields {
    inline constexpr int page_num = 2;
    inline constexpr int sticker = 3;
} // namespace CMsgClientToGCPlaceStickersRequest_fields

namespace CMsgClientToGCPlayerCardSpecificPurchaseRequest_fields {
    inline constexpr int player_account_id = 1;
    inline constexpr int event_id = 2;
    inline constexpr int card_dust_item_id = 3;
} // namespace CMsgClientToGCPlayerCardSpecificPurchaseRequest_fields

namespace CMsgClientToGCPlayerStatsRequest_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgClientToGCPlayerStatsRequest_fields

namespace CMsgClientToGCPrivateChatDemote_fields {
    inline constexpr int private_chat_channel_name = 1;
    inline constexpr int demote_account_id = 2;
} // namespace CMsgClientToGCPrivateChatDemote_fields

namespace CMsgClientToGCPrivateChatInvite_fields {
    inline constexpr int private_chat_channel_name = 1;
    inline constexpr int invited_account_id = 2;
} // namespace CMsgClientToGCPrivateChatInvite_fields

namespace CMsgClientToGCPrivateChatKick_fields {
    inline constexpr int private_chat_channel_name = 1;
    inline constexpr int kick_account_id = 2;
} // namespace CMsgClientToGCPrivateChatKick_fields

namespace CMsgClientToGCPrivateChatPromote_fields {
    inline constexpr int private_chat_channel_name = 1;
    inline constexpr int promote_account_id = 2;
} // namespace CMsgClientToGCPrivateChatPromote_fields

namespace CMsgClientToGCPublishUserStat_fields {
    inline constexpr int user_stats_event = 1;
    inline constexpr int reference_data = 2;
} // namespace CMsgClientToGCPublishUserStat_fields

namespace CMsgClientToGCPurchaseChargeCostItems_fields {
    inline constexpr int item_def_index = 1;
    inline constexpr int quantity = 2;
    inline constexpr int source_reference_id = 3;
    inline constexpr int price_index = 4;
} // namespace CMsgClientToGCPurchaseChargeCostItems_fields

namespace CMsgClientToGCPurchaseFilteredPlayerSlot_fields {
    inline constexpr int additional_slots_current = 1;
} // namespace CMsgClientToGCPurchaseFilteredPlayerSlot_fields

namespace CMsgClientToGCPurchaseLabyrinthBlessings_fields {
    inline constexpr int event_id = 1;
    inline constexpr int blessing_ids = 2;
    inline constexpr int debug = 3;
    inline constexpr int debug_remove = 4;
} // namespace CMsgClientToGCPurchaseLabyrinthBlessings_fields

namespace CMsgClientToGCRankRequest_fields {
    inline constexpr int rank_type = 1;
} // namespace CMsgClientToGCRankRequest_fields

namespace CMsgClientToGCRecordContestVote_fields {
    inline constexpr int contest_id = 1;
    inline constexpr int contest_item_id = 2;
    inline constexpr int vote = 3;
} // namespace CMsgClientToGCRecordContestVote_fields

namespace CMsgClientToGCRecycleMultipleItems_fields {
    inline constexpr int item_id = 1;
    inline constexpr int slot_id = 2;
    inline constexpr int recipe_def_index = 3;
} // namespace CMsgClientToGCRecycleMultipleItems_fields

namespace CMsgClientToGCRecycleMultipleItemsResponse_fields {
    inline constexpr int responses = 1;
} // namespace CMsgClientToGCRecycleMultipleItemsResponse_fields

namespace CMsgClientToGCRecyclePlayerCard_fields {
    inline constexpr int player_card_item_ids = 3;
    inline constexpr int event_id = 2;
} // namespace CMsgClientToGCRecyclePlayerCard_fields

namespace CMsgClientToGCRemoveFilteredPlayer_fields {
    inline constexpr int account_id_to_remove = 1;
} // namespace CMsgClientToGCRemoveFilteredPlayer_fields

namespace CMsgClientToGCRemoveGuildRole_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int role_id = 2;
} // namespace CMsgClientToGCRemoveGuildRole_fields

namespace CMsgClientToGCRemoveItemAttribute_fields {
    inline constexpr int item_id = 1;
} // namespace CMsgClientToGCRemoveItemAttribute_fields

namespace CMsgClientToGCRequestAccountGuildEventData_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int event_id = 2;
} // namespace CMsgClientToGCRequestAccountGuildEventData_fields

namespace CMsgClientToGCRequestAccountGuildPersonaInfo_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgClientToGCRequestAccountGuildPersonaInfo_fields

namespace CMsgClientToGCRequestAccountGuildPersonaInfoBatch_fields {
    inline constexpr int account_ids = 1;
} // namespace CMsgClientToGCRequestAccountGuildPersonaInfoBatch_fields

namespace CMsgClientToGCRequestActiveGuildChallenge_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int event_id = 2;
} // namespace CMsgClientToGCRequestActiveGuildChallenge_fields

namespace CMsgClientToGCRequestActiveGuildContracts_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int event_id = 2;
} // namespace CMsgClientToGCRequestActiveGuildContracts_fields

namespace CMsgClientToGCRequestArcanaVotesRemainingResponse_fields {
    inline constexpr int result = 1;
    inline constexpr int votes_remaining = 2;
    inline constexpr int votes_total = 3;
    inline constexpr int matches_previously_voted_for = 4;
} // namespace CMsgClientToGCRequestArcanaVotesRemainingResponse_fields

namespace CMsgClientToGCRequestContestVotes_fields {
    inline constexpr int contest_id = 1;
} // namespace CMsgClientToGCRequestContestVotes_fields

namespace CMsgClientToGCRequestEventPointLogResponseV2_fields {
    inline constexpr int timestamp = 1;
    inline constexpr int audit_action = 2;
    inline constexpr int event_points = 3;
    inline constexpr int audit_data = 4;
} // namespace CMsgClientToGCRequestEventPointLogResponseV2_fields

namespace CMsgClientToGCRequestEventPointLogV2_fields {
    inline constexpr int event_id = 1;
} // namespace CMsgClientToGCRequestEventPointLogV2_fields

namespace CMsgClientToGCRequestGuildData_fields {
    inline constexpr int guild_id = 1;
} // namespace CMsgClientToGCRequestGuildData_fields

namespace CMsgClientToGCRequestGuildEventMembers_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int event_id = 2;
} // namespace CMsgClientToGCRequestGuildEventMembers_fields

namespace CMsgClientToGCRequestPlayerCoachMatch_fields {
    inline constexpr int match_id = 1;
} // namespace CMsgClientToGCRequestPlayerCoachMatch_fields

namespace CMsgClientToGCRequestPlayerHeroRecentAccomplishments_fields {
    inline constexpr int account_id = 1;
    inline constexpr int hero_id = 2;
} // namespace CMsgClientToGCRequestPlayerHeroRecentAccomplishments_fields

namespace CMsgClientToGCRequestPlayerRecentAccomplishments_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgClientToGCRequestPlayerRecentAccomplishments_fields

namespace CMsgClientToGCRequestPlusWeeklyChallengeResult_fields {
    inline constexpr int event_id = 1;
    inline constexpr int week = 2;
} // namespace CMsgClientToGCRequestPlusWeeklyChallengeResult_fields

namespace CMsgClientToGCRequestPrivateCoachingSession_fields {
    inline constexpr int language = 1;
} // namespace CMsgClientToGCRequestPrivateCoachingSession_fields

namespace CMsgClientToGCRequestSlarkGameResult_fields {
    inline constexpr int event_id = 1;
    inline constexpr int slot_chosen = 2;
    inline constexpr int week = 3;
} // namespace CMsgClientToGCRequestSlarkGameResult_fields

namespace CMsgClientToGCRequestSlarkGameResultResponse_fields {
    inline constexpr int points_won = 1;
    inline constexpr int aura_won = 2;
} // namespace CMsgClientToGCRequestSlarkGameResultResponse_fields

namespace CMsgClientToGCRequestSteamDatagramTicket_fields {
    inline constexpr int server_steam_id = 1;
} // namespace CMsgClientToGCRequestSteamDatagramTicket_fields

namespace CMsgClientToGCRequestSteamDatagramTicketResponse_fields {
    inline constexpr int serialized_ticket = 1;
    inline constexpr int message = 2;
} // namespace CMsgClientToGCRequestSteamDatagramTicketResponse_fields

namespace CMsgClientToGCRerollPlayerChallenge_fields {
    inline constexpr int event_id = 1;
    inline constexpr int sequence_id = 3;
    inline constexpr int hero_id = 4;
} // namespace CMsgClientToGCRerollPlayerChallenge_fields

namespace CMsgClientToGCRespondToCoachFriendRequest_fields {
    inline constexpr int coach_account_id = 1;
    inline constexpr int response = 2;
} // namespace CMsgClientToGCRespondToCoachFriendRequest_fields

namespace CMsgClientToGCRoadToTIDevForceQuest_fields {
    inline constexpr int event_id = 1;
    inline constexpr int force_match_type = 2;
    inline constexpr int force_id = 3;
} // namespace CMsgClientToGCRoadToTIDevForceQuest_fields

namespace CMsgClientToGCRoadToTIGetActiveQuest_fields {
    inline constexpr int event_id = 1;
} // namespace CMsgClientToGCRoadToTIGetActiveQuest_fields

namespace CMsgClientToGCRoadToTIGetQuests_fields {
    inline constexpr int event_id = 1;
} // namespace CMsgClientToGCRoadToTIGetQuests_fields

namespace CMsgClientToGCRoadToTIUseItem_fields {
    inline constexpr int event_id = 1;
    inline constexpr int item_type = 2;
    inline constexpr int hero_index = 3;
} // namespace CMsgClientToGCRoadToTIUseItem_fields

namespace CMsgClientToGCSelectCompendiumInGamePrediction_fields {
    inline constexpr int prediction_id = 1;
    inline constexpr int prediction_value = 2;
} // namespace CMsgClientToGCSelectCompendiumInGamePrediction_fields

namespace CMsgClientToGCSelectGuildContract_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int event_id = 2;
    inline constexpr int contract_id = 3;
    inline constexpr int contract_slot = 4;
} // namespace CMsgClientToGCSelectGuildContract_fields

namespace CMsgClientToGCSetBannedHeroes_fields {
    inline constexpr int banned_hero_ids = 1;
} // namespace CMsgClientToGCSetBannedHeroes_fields

namespace CMsgClientToGCSetDPCFavoriteState_fields {
    inline constexpr int favorite_type = 1;
    inline constexpr int favorite_id = 2;
    inline constexpr int enabled = 3;
} // namespace CMsgClientToGCSetDPCFavoriteState_fields

namespace CMsgClientToGCSetEventActiveSeasonID_fields {
    inline constexpr int event_id = 1;
    inline constexpr int active_season_id = 2;
} // namespace CMsgClientToGCSetEventActiveSeasonID_fields

namespace CMsgClientToGCSetFavoritePage_fields {
    inline constexpr int page_num = 1;
    inline constexpr int clear = 2;
} // namespace CMsgClientToGCSetFavoritePage_fields

namespace CMsgClientToGCSetGuildInfo_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int guild_info = 2;
    inline constexpr int guild_chat_type = 3;
} // namespace CMsgClientToGCSetGuildInfo_fields

namespace CMsgClientToGCSetGuildMemberRole_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int target_account_id = 2;
    inline constexpr int target_role_id = 3;
} // namespace CMsgClientToGCSetGuildMemberRole_fields

namespace CMsgClientToGCSetGuildRoleOrder_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int requested_role_ids = 2;
    inline constexpr int previous_role_ids = 3;
} // namespace CMsgClientToGCSetGuildRoleOrder_fields

namespace CMsgClientToGCSetHeroSticker_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int new_item_id = 2;
    inline constexpr int old_item_id = 3;
} // namespace CMsgClientToGCSetHeroSticker_fields

namespace CMsgClientToGCSetItemInventoryCategory_fields {
    inline constexpr int item_ids = 1;
    inline constexpr int set_to_value = 2;
    inline constexpr int remove_categories = 3;
    inline constexpr int add_categories = 4;
} // namespace CMsgClientToGCSetItemInventoryCategory_fields

namespace CMsgClientToGCSetItemStyle_fields {
    inline constexpr int item_id = 1;
    inline constexpr int style_index = 2;
} // namespace CMsgClientToGCSetItemStyle_fields

namespace CMsgClientToGCSetPlayerCardRosterRequest_fields {
    inline constexpr int league_id = 1;
    inline constexpr int deprecated_timestamp = 2;
    inline constexpr int slot = 3;
    inline constexpr int player_card_item_id = 4;
    inline constexpr int event_id = 5;
    inline constexpr int fantasy_period = 6;
} // namespace CMsgClientToGCSetPlayerCardRosterRequest_fields

namespace CMsgClientToGCSetProfileCardSlots_fields {
    inline constexpr int slot_id = 1;
    inline constexpr int slot_type = 2;
    inline constexpr int slot_value = 3;
} // namespace CMsgClientToGCSetProfileCardSlots_fields

namespace CMsgClientToGCShowcaseAdminConvict_fields {
    inline constexpr int target_account_id = 1;
    inline constexpr int showcase_type = 2;
} // namespace CMsgClientToGCShowcaseAdminConvict_fields

namespace CMsgClientToGCShowcaseAdminExonerate_fields {
    inline constexpr int target_account_id = 1;
    inline constexpr int showcase_type = 2;
} // namespace CMsgClientToGCShowcaseAdminExonerate_fields

namespace CMsgClientToGCShowcaseAdminGetReportsRollup_fields {
    inline constexpr int rollup_id = 1;
} // namespace CMsgClientToGCShowcaseAdminGetReportsRollup_fields

namespace CMsgClientToGCShowcaseAdminGetUserDetails_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgClientToGCShowcaseAdminGetUserDetails_fields

namespace CMsgClientToGCShowcaseAdminLockAccount_fields {
    inline constexpr int target_account_id = 1;
    inline constexpr int locked_until_timestamp = 2;
} // namespace CMsgClientToGCShowcaseAdminLockAccount_fields

namespace CMsgClientToGCShowcaseAdminReset_fields {
    inline constexpr int target_account_id = 1;
    inline constexpr int showcase_type = 2;
} // namespace CMsgClientToGCShowcaseAdminReset_fields

namespace CMsgClientToGCShowcaseGetUserData_fields {
    inline constexpr int account_id = 1;
    inline constexpr int showcase_type = 2;
} // namespace CMsgClientToGCShowcaseGetUserData_fields

namespace CMsgClientToGCShowcaseModerationApplyModeration_fields {
    inline constexpr int account_id = 1;
    inline constexpr int showcase_type = 2;
    inline constexpr int showcase_timestamp = 3;
    inline constexpr int approve = 4;
} // namespace CMsgClientToGCShowcaseModerationApplyModeration_fields

namespace CMsgClientToGCShowcaseModerationGetQueue_fields {
    inline constexpr int start_timestamp = 1;
    inline constexpr int result_count = 2;
} // namespace CMsgClientToGCShowcaseModerationGetQueue_fields

namespace CMsgClientToGCShowcaseSetUserData_fields {
    inline constexpr int showcase_type = 1;
    inline constexpr int showcase = 2;
    inline constexpr int format_version = 3;
} // namespace CMsgClientToGCShowcaseSetUserData_fields

namespace CMsgClientToGCShowcaseSubmitReport_fields {
    inline constexpr int target_account_id = 1;
    inline constexpr int showcase_type = 2;
    inline constexpr int report_comment = 3;
} // namespace CMsgClientToGCShowcaseSubmitReport_fields

namespace CMsgClientToGCSocialFeedPostCommentRequest_fields {
    inline constexpr int event_id = 1;
    inline constexpr int comment = 2;
} // namespace CMsgClientToGCSocialFeedPostCommentRequest_fields

namespace CMsgClientToGCSocialFeedPostMessageRequest_fields {
    inline constexpr int message = 1;
    inline constexpr int match_id = 2;
    inline constexpr int match_timestamp = 3;
} // namespace CMsgClientToGCSocialFeedPostMessageRequest_fields

namespace CMsgClientToGCStartWatchingOverwatch_fields {
    inline constexpr int overwatch_replay_id = 1;
    inline constexpr int target_player_slot = 2;
} // namespace CMsgClientToGCStartWatchingOverwatch_fields

namespace CMsgClientToGCStopWatchingOverwatch_fields {
    inline constexpr int overwatch_replay_id = 1;
    inline constexpr int target_player_slot = 2;
} // namespace CMsgClientToGCStopWatchingOverwatch_fields

namespace CMsgClientToGCSubmitCoachTeammateRating_fields {
    inline constexpr int match_id = 1;
    inline constexpr int coach_account_id = 2;
    inline constexpr int rating = 3;
    inline constexpr int reason = 4;
} // namespace CMsgClientToGCSubmitCoachTeammateRating_fields

namespace CMsgClientToGCSubmitDraftTriviaMatchAnswer_fields {
    inline constexpr int chose_radiant_as_winner = 1;
    inline constexpr int event_id = 2;
    inline constexpr int end_time = 3;
} // namespace CMsgClientToGCSubmitDraftTriviaMatchAnswer_fields

namespace CMsgClientToGCSubmitDraftTriviaMatchAnswerResponse_fields {
    inline constexpr int result = 1;
} // namespace CMsgClientToGCSubmitDraftTriviaMatchAnswerResponse_fields

namespace CMsgClientToGCSubmitOWConviction_fields {
    inline constexpr int overwatch_replay_id = 1;
    inline constexpr int target_player_slot = 2;
    inline constexpr int cheating_conviction = 3;
    inline constexpr int griefing_conviction = 4;
} // namespace CMsgClientToGCSubmitOWConviction_fields

namespace CMsgClientToGCSubmitPlayerMatchSurvey_fields {
    inline constexpr int match_id = 1;
    inline constexpr int rating = 3;
    inline constexpr int flags = 4;
} // namespace CMsgClientToGCSubmitPlayerMatchSurvey_fields

namespace CMsgClientToGCSubmitPrivateCoachingSessionRating_fields {
    inline constexpr int coaching_session_id = 1;
    inline constexpr int session_rating = 2;
} // namespace CMsgClientToGCSubmitPrivateCoachingSessionRating_fields

namespace CMsgClientToGCSurvivorsGameTelemetryData_fields {
    inline constexpr int time_survived = 1;
    inline constexpr int player_level = 2;
    inline constexpr int game_result = 3;
    inline constexpr int gold_earned = 4;
    inline constexpr int powerups = 5;
    inline constexpr int difficulty = 6;
    inline constexpr int metaprogression_level = 7;
} // namespace CMsgClientToGCSurvivorsGameTelemetryData_fields

namespace CMsgClientToGCSurvivorsPowerUpTelemetryData_fields {
    inline constexpr int powerup_id = 1;
    inline constexpr int level = 2;
    inline constexpr int time_received = 3;
    inline constexpr int time_held = 4;
    inline constexpr int total_damage = 5;
    inline constexpr int dps = 6;
    inline constexpr int has_scepter = 7;
} // namespace CMsgClientToGCSurvivorsPowerUpTelemetryData_fields

namespace CMsgClientToGCTeammateStatsResponse_fields {
    inline constexpr int account_id = 1;
    inline constexpr int games = 2;
    inline constexpr int wins = 3;
    inline constexpr int most_recent_game_timestamp = 4;
    inline constexpr int most_recent_game_match_id = 5;
    inline constexpr int performance = 100;
} // namespace CMsgClientToGCTeammateStatsResponse_fields

namespace CMsgClientToGCTransferSeasonalMMRRequest_fields {
    inline constexpr int is_party = 1;
} // namespace CMsgClientToGCTransferSeasonalMMRRequest_fields

namespace CMsgClientToGCTransferSeasonalMMRResponse_fields {
    inline constexpr int success = 1;
} // namespace CMsgClientToGCTransferSeasonalMMRResponse_fields

namespace CMsgClientToGCUnderDraftBuy_fields {
    inline constexpr int event_id = 1;
    inline constexpr int slot_id = 2;
} // namespace CMsgClientToGCUnderDraftBuy_fields

namespace CMsgClientToGCUnderDraftBuyResponse_fields {
    inline constexpr int result = 1;
    inline constexpr int event_id = 2;
    inline constexpr int slot_id = 3;
    inline constexpr int draft_data = 4;
} // namespace CMsgClientToGCUnderDraftBuyResponse_fields

namespace CMsgClientToGCUnderDraftRedeemReward_fields {
    inline constexpr int event_id = 1;
    inline constexpr int action_id = 2;
} // namespace CMsgClientToGCUnderDraftRedeemReward_fields

namespace CMsgClientToGCUnderDraftRedeemRewardResponse_fields {
    inline constexpr int result = 1;
} // namespace CMsgClientToGCUnderDraftRedeemRewardResponse_fields

namespace CMsgClientToGCUnderDraftRequest_fields {
    inline constexpr int account_id = 1;
    inline constexpr int event_id = 2;
} // namespace CMsgClientToGCUnderDraftRequest_fields

namespace CMsgClientToGCUnderDraftReroll_fields {
    inline constexpr int event_id = 1;
} // namespace CMsgClientToGCUnderDraftReroll_fields

namespace CMsgClientToGCUnderDraftRerollResponse_fields {
    inline constexpr int result = 1;
    inline constexpr int event_id = 2;
    inline constexpr int draft_data = 3;
} // namespace CMsgClientToGCUnderDraftRerollResponse_fields

namespace CMsgClientToGCUnderDraftResponse_fields {
    inline constexpr int result = 1;
    inline constexpr int account_id = 2;
    inline constexpr int event_id = 3;
    inline constexpr int draft_data = 4;
} // namespace CMsgClientToGCUnderDraftResponse_fields

namespace CMsgClientToGCUnderDraftRollBackBench_fields {
    inline constexpr int event_id = 1;
} // namespace CMsgClientToGCUnderDraftRollBackBench_fields

namespace CMsgClientToGCUnderDraftRollBackBenchResponse_fields {
    inline constexpr int result = 1;
    inline constexpr int event_id = 2;
    inline constexpr int draft_data = 3;
} // namespace CMsgClientToGCUnderDraftRollBackBenchResponse_fields

namespace CMsgClientToGCUnderDraftSell_fields {
    inline constexpr int event_id = 1;
    inline constexpr int slot_id = 2;
} // namespace CMsgClientToGCUnderDraftSell_fields

namespace CMsgClientToGCUnderDraftSellResponse_fields {
    inline constexpr int result = 1;
    inline constexpr int event_id = 2;
    inline constexpr int slot_id = 3;
    inline constexpr int draft_data = 4;
} // namespace CMsgClientToGCUnderDraftSellResponse_fields

namespace CMsgClientToGCUnlockCrate_fields {
    inline constexpr int crate_item_id = 1;
    inline constexpr int key_item_id = 2;
} // namespace CMsgClientToGCUnlockCrate_fields

namespace CMsgClientToGCUnlockCrateResponse_fields {
    inline constexpr int item_id = 1;
    inline constexpr int def_index = 2;
} // namespace CMsgClientToGCUnlockCrateResponse_fields

namespace CMsgClientToGCUnlockItemStyle_fields {
    inline constexpr int item_to_unlock = 1;
    inline constexpr int style_index = 2;
    inline constexpr int consumable_item_ids = 3;
} // namespace CMsgClientToGCUnlockItemStyle_fields

namespace CMsgClientToGCUnpackBundle_fields {
    inline constexpr int item_id = 1;
} // namespace CMsgClientToGCUnpackBundle_fields

namespace CMsgClientToGCUnwrapGift_fields {
    inline constexpr int item_id = 1;
} // namespace CMsgClientToGCUnwrapGift_fields

namespace CMsgClientToGCUpdateComicBookStats_fields {
    inline constexpr int stat_type = 1;
    inline constexpr int stat_value = 2;
} // namespace CMsgClientToGCUpdateComicBookStats_fields

namespace CMsgClientToGCUpdateFilteredPlayerNote_fields {
    inline constexpr int target_account_id = 1;
    inline constexpr int new_note = 2;
} // namespace CMsgClientToGCUpdateFilteredPlayerNote_fields

namespace CMsgClientToGCUploadMatchClip_fields {
    inline constexpr int match_clip = 1;
} // namespace CMsgClientToGCUploadMatchClip_fields

namespace CMsgClientToGCVerifyFavoritePlayers_fields {
    inline constexpr int account_ids = 1;
} // namespace CMsgClientToGCVerifyFavoritePlayers_fields

namespace CMsgClientToGCVoteForArcana_fields {
    inline constexpr int matches = 1;
} // namespace CMsgClientToGCVoteForArcana_fields

namespace CMsgClientToGCVoteForMVP_fields {
    inline constexpr int match_id = 1;
    inline constexpr int account_id = 3;
} // namespace CMsgClientToGCVoteForMVP_fields

namespace CMsgClientToGCVoteForMVPResponse_fields {
    inline constexpr int result = 1;
} // namespace CMsgClientToGCVoteForMVPResponse_fields

namespace CMsgClientToGCWageringRequest_fields {
    inline constexpr int event_id = 1;
} // namespace CMsgClientToGCWageringRequest_fields

namespace CMsgClientToGCWatchingBroadcast_fields {
    inline constexpr int match_id = 1;
} // namespace CMsgClientToGCWatchingBroadcast_fields

namespace CMsgClientToGCWrapAndDeliverGift_fields {
    inline constexpr int item_id = 1;
    inline constexpr int give_to_account_id = 2;
    inline constexpr int gift_message = 3;
} // namespace CMsgClientToGCWrapAndDeliverGift_fields

namespace CMsgClientToGCWrapAndDeliverGiftResponse_fields {
    inline constexpr int response = 1;
    inline constexpr int gifting_charge_uses = 2;
    inline constexpr int gifting_charge_max = 3;
    inline constexpr int gifting_uses = 4;
    inline constexpr int gifting_max = 5;
    inline constexpr int gifting_window_hours = 6;
    inline constexpr int trade_restriction = 7;
} // namespace CMsgClientToGCWrapAndDeliverGiftResponse_fields

namespace CMsgClientToGcFantasyCraftingUpgradeTablets_fields {
    inline constexpr int fantasy_league = 1;
} // namespace CMsgClientToGcFantasyCraftingUpgradeTablets_fields

namespace CMsgClientWelcome_fields {
    inline constexpr int latitude = 1;
    inline constexpr int longitude = 2;
    inline constexpr int country = 3;
} // namespace CMsgClientWelcome_fields

namespace CMsgClothEffectAnimEvent_fields {
    inline constexpr int source_entity_index = 1;
    inline constexpr int effect_name_hash = 2;
    inline constexpr int operation = 3;
    inline constexpr int flags = 4;
    inline constexpr int tags = 5;
    inline constexpr int pte = 6;
} // namespace CMsgClothEffectAnimEvent_fields

namespace CMsgClothStiffenAnimEvent_fields {
    inline constexpr int source_entity_index = 1;
    inline constexpr int vertex_set_hash = 2;
    inline constexpr int intensity = 3;
    inline constexpr int length = 4;
    inline constexpr int speed_in = 5;
    inline constexpr int speed_out = 6;
} // namespace CMsgClothStiffenAnimEvent_fields

namespace CMsgCombatAnalyzerPlayerStat_fields {
    inline constexpr int account_id = 1;
    inline constexpr int hero_ability_stats = 2;
} // namespace CMsgCombatAnalyzerPlayerStat_fields

namespace CMsgCombatAnalyzerStats_fields {
    inline constexpr int match_id = 1;
    inline constexpr int player_stats = 2;
} // namespace CMsgCombatAnalyzerStats_fields

namespace CMsgConnectionStatus_fields {
    inline constexpr int status = 1;
    inline constexpr int client_session_need = 2;
    inline constexpr int queue_position = 3;
    inline constexpr int queue_size = 4;
    inline constexpr int wait_seconds = 5;
    inline constexpr int estimated_wait_seconds_remaining = 6;
} // namespace CMsgConnectionStatus_fields

namespace CMsgConsumableUsage_fields {
    inline constexpr int item_def = 1;
    inline constexpr int quantity_change = 2;
} // namespace CMsgConsumableUsage_fields

namespace CMsgConsumeEventSupportGrantItem_fields {
    inline constexpr int item_id = 1;
} // namespace CMsgConsumeEventSupportGrantItem_fields

namespace CMsgConsumeEventSupportGrantItemResponse_fields {
    inline constexpr int result = 1;
} // namespace CMsgConsumeEventSupportGrantItemResponse_fields

namespace CMsgCraftStatue_fields {
    inline constexpr int heroid = 1;
    inline constexpr int sequencename = 2;
    inline constexpr int cycle = 3;
    inline constexpr int description = 4;
    inline constexpr int pedestal_itemdef = 5;
    inline constexpr int toolid = 6;
} // namespace CMsgCraftStatue_fields

namespace CMsgCraftingResponse_fields {
    inline constexpr int item_ids = 1;
} // namespace CMsgCraftingResponse_fields

namespace CMsgCraftworksComponents_fields {
    inline constexpr int key = 1;
    inline constexpr int value = 2;
} // namespace CMsgCraftworksComponents_fields

namespace CMsgCraftworksQuestReward_fields {
    inline constexpr int quest_id = 1;
    inline constexpr int reward_components = 2;
    inline constexpr int stat_value = 3;
} // namespace CMsgCraftworksQuestReward_fields

namespace CMsgCraftworksUserData_fields {
    inline constexpr int component_inventory = 1;
} // namespace CMsgCraftworksUserData_fields

namespace CMsgCreateSpectatorLobby_fields {
    inline constexpr int client_version = 1;
    inline constexpr int details = 2;
} // namespace CMsgCreateSpectatorLobby_fields

namespace CMsgCustomGameInstallStatus_fields {
    inline constexpr int status = 1;
    inline constexpr int message = 2;
    inline constexpr int latest_timestamp_from_steam = 3;
} // namespace CMsgCustomGameInstallStatus_fields

namespace CMsgCustomGameWhitelist_fields {
    inline constexpr int version = 1;
    inline constexpr int custom_games_whitelist = 2;
    inline constexpr int disable_whitelist = 3;
} // namespace CMsgCustomGameWhitelist_fields

namespace CMsgCustomGameWhitelistForEdit_fields {
    inline constexpr int custom_game_id = 1;
    inline constexpr int whitelist_state = 2;
} // namespace CMsgCustomGameWhitelistForEdit_fields

namespace CMsgDOTAAwardEventPoints_fields {
    inline constexpr int account_id = 1;
    inline constexpr int points = 2;
    inline constexpr int premium_points = 3;
    inline constexpr int trade_ban_time = 5;
    inline constexpr int eligible_for_periodic_adjustment = 6;
    inline constexpr int point_cap_periodic_resource_id = 7;
} // namespace CMsgDOTAAwardEventPoints_fields

namespace CMsgDOTABetaParticipation_fields {
    inline constexpr int access_rights = 1;
} // namespace CMsgDOTABetaParticipation_fields

namespace CMsgDOTABotDebugInfo_fields {
    inline constexpr int mode_id = 1;
    inline constexpr int desire = 2;
    inline constexpr int target_entity = 3;
    inline constexpr int target_x = 4;
    inline constexpr int target_y = 5;
    inline constexpr int target_z = 6;
} // namespace CMsgDOTABotDebugInfo_fields

namespace CMsgDOTABroadcastNotification_fields {
    inline constexpr int message = 1;
} // namespace CMsgDOTABroadcastNotification_fields

namespace CMsgDOTABroadcastTimelineEvent_fields {
    inline constexpr int event = 1;
    inline constexpr int timestamp = 2;
    inline constexpr int data = 3;
    inline constexpr int string_data = 4;
} // namespace CMsgDOTABroadcastTimelineEvent_fields

namespace CMsgDOTACancelGroupInvites_fields {
    inline constexpr int invited_steamids = 1;
    inline constexpr int invited_groupids = 2;
} // namespace CMsgDOTACancelGroupInvites_fields

namespace CMsgDOTAChatGetMemberCount_fields {
    inline constexpr int channel_name = 1;
    inline constexpr int channel_type = 2;
} // namespace CMsgDOTAChatGetMemberCount_fields

namespace CMsgDOTAChatGetMemberCountResponse_fields {
    inline constexpr int channel_name = 1;
    inline constexpr int channel_type = 2;
    inline constexpr int member_count = 3;
} // namespace CMsgDOTAChatGetMemberCountResponse_fields

namespace CMsgDOTAChatGetUserListResponse_fields {
    inline constexpr int steam_id = 1;
    inline constexpr int persona_name = 2;
    inline constexpr int channel_user_id = 3;
    inline constexpr int status = 4;
} // namespace CMsgDOTAChatGetUserListResponse_fields

namespace CMsgDOTAChatMember_fields {
    inline constexpr int steam_id = 1;
    inline constexpr int persona_name = 2;
    inline constexpr int channel_user_id = 3;
    inline constexpr int status = 4;
} // namespace CMsgDOTAChatMember_fields

namespace CMsgDOTAChatMessage_fields {
    inline constexpr int roll_min = 1;
    inline constexpr int roll_max = 2;
    inline constexpr int result = 3;
} // namespace CMsgDOTAChatMessage_fields

namespace CMsgDOTAChatModeratorBan_fields {
    inline constexpr int channel_id = 1;
    inline constexpr int account_id = 2;
    inline constexpr int duration = 3;
} // namespace CMsgDOTAChatModeratorBan_fields

namespace CMsgDOTAChatRegionsEnabled_fields {
    inline constexpr int min_latitude = 1;
    inline constexpr int max_latitude = 2;
    inline constexpr int min_longitude = 3;
    inline constexpr int max_longitude = 4;
} // namespace CMsgDOTAChatRegionsEnabled_fields

namespace CMsgDOTAClaimEventAction_fields {
    inline constexpr int event_id = 1;
    inline constexpr int action_id = 2;
    inline constexpr int quantity = 3;
    inline constexpr int data = 4;
    inline constexpr int score_mode = 5;
    inline constexpr int suppress_rewards = 6;
} // namespace CMsgDOTAClaimEventAction_fields

namespace CMsgDOTAClaimEventActionData_fields {
    inline constexpr int give_to_account_id = 1;
    inline constexpr int gift_message = 2;
} // namespace CMsgDOTAClaimEventActionData_fields

namespace CMsgDOTAClaimGatedEvent_fields {
    inline constexpr int event_id = 1;
} // namespace CMsgDOTAClaimGatedEvent_fields

namespace CMsgDOTAClientToGCQuickStatsRequest_fields {
    inline constexpr int player_account_id = 1;
    inline constexpr int hero_id = 2;
    inline constexpr int item_id = 3;
    inline constexpr int league_id = 4;
} // namespace CMsgDOTAClientToGCQuickStatsRequest_fields

namespace CMsgDOTAClientToGCQuickStatsResponse_fields {
    inline constexpr int win_percent = 1;
    inline constexpr int pick_percent = 2;
    inline constexpr int win_count = 3;
    inline constexpr int pick_count = 4;
} // namespace CMsgDOTAClientToGCQuickStatsResponse_fields

namespace CMsgDOTACombatLogEntry_fields {
    inline constexpr int type = 1;
    inline constexpr int target_name = 2;
    inline constexpr int target_source_name = 3;
    inline constexpr int attacker_name = 4;
    inline constexpr int damage_source_name = 5;
    inline constexpr int inflictor_name = 6;
    inline constexpr int is_attacker_illusion = 7;
    inline constexpr int is_attacker_hero = 8;
    inline constexpr int is_target_illusion = 9;
    inline constexpr int is_target_hero = 10;
    inline constexpr int is_visible_radiant = 11;
    inline constexpr int is_visible_dire = 12;
    inline constexpr int value = 13;
    inline constexpr int health = 14;
    inline constexpr int timestamp = 15;
    inline constexpr int stun_duration = 16;
    inline constexpr int slow_duration = 17;
    inline constexpr int is_ability_toggle_on = 18;
    inline constexpr int is_ability_toggle_off = 19;
    inline constexpr int ability_level = 20;
    inline constexpr int location_x = 21;
    inline constexpr int location_y = 22;
    inline constexpr int gold_reason = 23;
    inline constexpr int timestamp_raw = 24;
    inline constexpr int modifier_duration = 25;
    inline constexpr int xp_reason = 26;
    inline constexpr int last_hits = 27;
    inline constexpr int attacker_team = 28;
    inline constexpr int target_team = 29;
    inline constexpr int obs_wards_placed = 30;
    inline constexpr int assist_player0 = 31;
    inline constexpr int assist_player1 = 32;
    inline constexpr int assist_player2 = 33;
    inline constexpr int assist_player3 = 34;
    inline constexpr int stack_count = 35;
    inline constexpr int hidden_modifier = 36;
    inline constexpr int is_target_building = 37;
    inline constexpr int neutral_camp_type = 38;
    inline constexpr int rune_type = 39;
    inline constexpr int assist_players = 40;
    inline constexpr int is_heal_save = 41;
    inline constexpr int is_ultimate_ability = 42;
    inline constexpr int attacker_hero_level = 43;
    inline constexpr int target_hero_level = 44;
    inline constexpr int xpm = 45;
    inline constexpr int gpm = 46;
    inline constexpr int event_location = 47;
    inline constexpr int target_is_self = 48;
    inline constexpr int damage_type = 49;
    inline constexpr int invisibility_modifier = 50;
    inline constexpr int damage_category = 51;
    inline constexpr int networth = 52;
    inline constexpr int building_type = 53;
    inline constexpr int modifier_elapsed_duration = 54;
    inline constexpr int silence_modifier = 55;
    inline constexpr int heal_from_lifesteal = 56;
    inline constexpr int modifier_purged = 57;
    inline constexpr int spell_evaded = 58;
    inline constexpr int motion_controller_modifier = 59;
    inline constexpr int long_range_kill = 60;
    inline constexpr int modifier_purge_ability = 61;
    inline constexpr int modifier_purge_npc = 62;
    inline constexpr int root_modifier = 63;
    inline constexpr int total_unit_death_count = 64;
    inline constexpr int aura_modifier = 65;
    inline constexpr int armor_debuff_modifier = 66;
    inline constexpr int no_physical_damage_modifier = 67;
    inline constexpr int modifier_ability = 68;
    inline constexpr int modifier_hidden = 69;
    inline constexpr int inflictor_is_stolen_ability = 70;
    inline constexpr int kill_eater_event = 71;
    inline constexpr int unit_status_label = 72;
    inline constexpr int spell_generated_attack = 73;
    inline constexpr int at_night_time = 74;
    inline constexpr int attacker_has_scepter = 75;
    inline constexpr int neutral_camp_team = 76;
    inline constexpr int regenerated_health = 77;
    inline constexpr int will_reincarnate = 78;
    inline constexpr int uses_charges = 79;
    inline constexpr int tracked_stat_id = 80;
    inline constexpr int modifier_purged_duration = 81;
    inline constexpr int heal_from_regen = 82;
} // namespace CMsgDOTACombatLogEntry_fields

namespace CMsgDOTACompendiumData_fields {
    inline constexpr int selections = 1;
} // namespace CMsgDOTACompendiumData_fields

namespace CMsgDOTACompendiumDataRequest_fields {
    inline constexpr int account_id = 1;
    inline constexpr int leagueid = 2;
} // namespace CMsgDOTACompendiumDataRequest_fields

namespace CMsgDOTACompendiumDataResponse_fields {
    inline constexpr int account_id = 1;
    inline constexpr int leagueid = 2;
    inline constexpr int result = 3;
    inline constexpr int compendium_data = 4;
} // namespace CMsgDOTACompendiumDataResponse_fields

namespace CMsgDOTACompendiumRemoveAllSelections_fields {
    inline constexpr int leagueid = 1;
} // namespace CMsgDOTACompendiumRemoveAllSelections_fields

namespace CMsgDOTACompendiumRemoveAllSelectionsResponse_fields {
    inline constexpr int eresult = 1;
} // namespace CMsgDOTACompendiumRemoveAllSelectionsResponse_fields

namespace CMsgDOTACompendiumSelection_fields {
    inline constexpr int selection_index = 1;
    inline constexpr int selection = 2;
    inline constexpr int leagueid = 3;
} // namespace CMsgDOTACompendiumSelection_fields

namespace CMsgDOTACompendiumSelectionResponse_fields {
    inline constexpr int eresult = 1;
} // namespace CMsgDOTACompendiumSelectionResponse_fields

namespace CMsgDOTACreateTeam_fields {
    inline constexpr int name = 1;
    inline constexpr int tag = 2;
    inline constexpr int logo = 3;
    inline constexpr int base_logo = 4;
    inline constexpr int banner_logo = 5;
    inline constexpr int sponsor_logo = 6;
    inline constexpr int country_code = 7;
    inline constexpr int url = 8;
    inline constexpr int pickup_team = 9;
    inline constexpr int abbreviation = 10;
} // namespace CMsgDOTACreateTeam_fields

namespace CMsgDOTACustomGameClientFinishedLoading_fields {
    inline constexpr int lobby_id = 1;
    inline constexpr int loading_duration = 2;
    inline constexpr int result_code = 3;
    inline constexpr int result_string = 4;
    inline constexpr int signon_states = 5;
    inline constexpr int comment = 6;
} // namespace CMsgDOTACustomGameClientFinishedLoading_fields

namespace CMsgDOTACustomGameListenServerStartedLoading_fields {
    inline constexpr int lobby_id = 1;
    inline constexpr int custom_game_id = 2;
    inline constexpr int lobby_members = 3;
    inline constexpr int start_time = 4;
} // namespace CMsgDOTACustomGameListenServerStartedLoading_fields

namespace CMsgDOTADPCLeagueResults_fields {
    inline constexpr int standing = 1;
    inline constexpr int team_id = 2;
    inline constexpr int team_name = 3;
    inline constexpr int team_logo = 4;
    inline constexpr int team_logo_url = 5;
    inline constexpr int points = 6;
    inline constexpr int earnings = 7;
    inline constexpr int timestamp = 8;
    inline constexpr int phase = 9;
    inline constexpr int team_abbreviation = 10;
} // namespace CMsgDOTADPCLeagueResults_fields

namespace CMsgDOTADPCMatch_fields {
    inline constexpr int match = 1;
    inline constexpr int metadata = 2;
} // namespace CMsgDOTADPCMatch_fields

namespace CMsgDOTADPCProfileInfo_fields {
    inline constexpr int percent = 1;
    inline constexpr int shard_winnings = 2;
} // namespace CMsgDOTADPCProfileInfo_fields

namespace CMsgDOTADPCSeasonResults_fields {
    inline constexpr int timestamp = 1;
    inline constexpr int league_id = 2;
    inline constexpr int standing = 3;
    inline constexpr int points = 4;
    inline constexpr int earnings = 5;
    inline constexpr int audit_action = 6;
    inline constexpr int audit_data = 7;
} // namespace CMsgDOTADPCSeasonResults_fields

namespace CMsgDOTADPCSeasonSpoilerResults_fields {
    inline constexpr int time_last_updated = 1;
    inline constexpr int saved_results = 2;
} // namespace CMsgDOTADPCSeasonSpoilerResults_fields

namespace CMsgDOTADPCTeamFavoriteRankings_fields {
    inline constexpr int team_id = 1;
    inline constexpr int favorites = 2;
} // namespace CMsgDOTADPCTeamFavoriteRankings_fields

namespace CMsgDOTADPCTeamResults_fields {
    inline constexpr int league_id = 1;
    inline constexpr int standing = 2;
    inline constexpr int points = 3;
    inline constexpr int earnings = 4;
    inline constexpr int timestamp = 5;
} // namespace CMsgDOTADPCTeamResults_fields

namespace CMsgDOTADPCUserInfo_fields {
    inline constexpr int is_plus_subscriber = 1;
} // namespace CMsgDOTADPCUserInfo_fields

namespace CMsgDOTAEditTeamDetails_fields {
    inline constexpr int team_id = 1;
    inline constexpr int name = 2;
    inline constexpr int tag = 3;
    inline constexpr int logo = 4;
    inline constexpr int base_logo = 5;
    inline constexpr int banner_logo = 6;
    inline constexpr int sponsor_logo = 7;
    inline constexpr int country_code = 8;
    inline constexpr int url = 9;
    inline constexpr int in_use_by_party = 10;
    inline constexpr int abbreviation = 11;
} // namespace CMsgDOTAEditTeamDetails_fields

namespace CMsgDOTAEmoticonAccessSDO_fields {
    inline constexpr int account_id = 1;
    inline constexpr int unlocked_emoticons = 2;
} // namespace CMsgDOTAEmoticonAccessSDO_fields

namespace CMsgDOTAFantasyCardLineup_fields {
    inline constexpr int bonus_stat = 1;
    inline constexpr int bonus_value = 2;
} // namespace CMsgDOTAFantasyCardLineup_fields

namespace CMsgDOTAFantasyCardList_fields {
    inline constexpr int bonus_stat = 1;
    inline constexpr int bonus_value = 2;
} // namespace CMsgDOTAFantasyCardList_fields

namespace CMsgDOTAFantasyFinalPlayerStats_fields {
    inline constexpr int stats = 2;
} // namespace CMsgDOTAFantasyFinalPlayerStats_fields

namespace CMsgDOTAFantasyLivePlayerStats_fields {
    inline constexpr int stats = 2;
} // namespace CMsgDOTAFantasyLivePlayerStats_fields

namespace CMsgDOTAFantasyPlayerMatchStats_fields {
    inline constexpr int matches = 1;
} // namespace CMsgDOTAFantasyPlayerMatchStats_fields

namespace CMsgDOTAFantasyPlayerStats_fields {
    inline constexpr int player_account_id = 1;
    inline constexpr int match_id = 2;
    inline constexpr int match_completed = 3;
    inline constexpr int team_id = 4;
    inline constexpr int league_id = 5;
    inline constexpr int delay = 6;
    inline constexpr int series_id = 7;
    inline constexpr int series_type = 8;
    inline constexpr int kills = 10;
    inline constexpr int deaths = 11;
    inline constexpr int cs = 12;
    inline constexpr int gpm = 13;
    inline constexpr int tower_kills = 14;
    inline constexpr int roshan_kills = 15;
    inline constexpr int teamfight_participation = 16;
    inline constexpr int wards_placed = 17;
    inline constexpr int camps_stacked = 18;
    inline constexpr int runes_grabbed = 19;
    inline constexpr int first_blood = 20;
    inline constexpr int stuns = 21;
    inline constexpr int smokes = 22;
    inline constexpr int watchers = 24;
    inline constexpr int lotuses = 25;
    inline constexpr int tormentors = 26;
    inline constexpr int courier_kills = 27;
    inline constexpr int title_stats = 28;
    inline constexpr int madstone = 29;
} // namespace CMsgDOTAFantasyPlayerStats_fields

namespace CMsgDOTAGameAutographReward_fields {
    inline constexpr int badge_id = 1;
} // namespace CMsgDOTAGameAutographReward_fields

namespace CMsgDOTAGetEventPoints_fields {
    inline constexpr int event_id = 1;
    inline constexpr int account_id = 2;
} // namespace CMsgDOTAGetEventPoints_fields

namespace CMsgDOTAGetEventPointsResponse_fields {
    inline constexpr int action_id = 1;
    inline constexpr int times_completed = 2;
} // namespace CMsgDOTAGetEventPointsResponse_fields

namespace CMsgDOTAGetPeriodicResource_fields {
    inline constexpr int account_id = 1;
    inline constexpr int periodic_resource_id = 2;
    inline constexpr int timestamp = 3;
} // namespace CMsgDOTAGetPeriodicResource_fields

namespace CMsgDOTAGetPeriodicResourceResponse_fields {
    inline constexpr int periodic_resource_max = 1;
    inline constexpr int periodic_resource_used = 2;
} // namespace CMsgDOTAGetPeriodicResourceResponse_fields

namespace CMsgDOTAGetPlayerMatchHistory_fields {
    inline constexpr int account_id = 1;
    inline constexpr int start_at_match_id = 2;
    inline constexpr int matches_requested = 3;
    inline constexpr int hero_id = 4;
    inline constexpr int request_id = 5;
    inline constexpr int include_practice_matches = 7;
    inline constexpr int include_custom_games = 8;
    inline constexpr int include_event_games = 9;
} // namespace CMsgDOTAGetPlayerMatchHistory_fields

namespace CMsgDOTAGetPlayerMatchHistoryResponse_fields {
    inline constexpr int match_id = 1;
    inline constexpr int start_time = 2;
    inline constexpr int hero_id = 3;
    inline constexpr int winner = 4;
    inline constexpr int game_mode = 5;
    inline constexpr int rank_change = 6;
    inline constexpr int previous_rank = 7;
    inline constexpr int lobby_type = 8;
    inline constexpr int solo_rank = 9;
    inline constexpr int abandon = 10;
    inline constexpr int duration = 11;
    inline constexpr int engine = 12;
    inline constexpr int active_plus_subscription = 13;
    inline constexpr int seasonal_rank = 14;
    inline constexpr int tourney_id = 15;
    inline constexpr int tourney_round = 16;
    inline constexpr int tourney_tier = 17;
    inline constexpr int tourney_division = 18;
    inline constexpr int team_id = 19;
    inline constexpr int team_name = 20;
    inline constexpr int ugc_team_ui_logo = 21;
    inline constexpr int selected_facet = 22;
} // namespace CMsgDOTAGetPlayerMatchHistoryResponse_fields

namespace CMsgDOTAGetRecentPlayTimeFriendsResponse_fields {
    inline constexpr int account_ids = 1;
} // namespace CMsgDOTAGetRecentPlayTimeFriendsResponse_fields

namespace CMsgDOTAGroupMergeInvite_fields {
    inline constexpr int other_group_id = 1;
} // namespace CMsgDOTAGroupMergeInvite_fields

namespace CMsgDOTAGroupMergeReply_fields {
    inline constexpr int result = 1;
} // namespace CMsgDOTAGroupMergeReply_fields

namespace CMsgDOTAGroupMergeResponse_fields {
    inline constexpr int initiator_group_id = 1;
    inline constexpr int accept = 2;
} // namespace CMsgDOTAGroupMergeResponse_fields

namespace CMsgDOTAHasItemQuery_fields {
    inline constexpr int account_id = 1;
    inline constexpr int item_id = 2;
} // namespace CMsgDOTAHasItemQuery_fields

namespace CMsgDOTAHasItemResponse_fields {
    inline constexpr int has_item = 1;
} // namespace CMsgDOTAHasItemResponse_fields

namespace CMsgDOTAJoinChatChannel_fields {
    inline constexpr int channel_name = 2;
    inline constexpr int channel_type = 4;
    inline constexpr int silent_rejection = 5;
} // namespace CMsgDOTAJoinChatChannel_fields

namespace CMsgDOTAKickTeamMember_fields {
    inline constexpr int account_id = 1;
    inline constexpr int team_id = 2;
} // namespace CMsgDOTAKickTeamMember_fields

namespace CMsgDOTAKickedFromMatchmakingQueue_fields {
    inline constexpr int match_type = 1;
} // namespace CMsgDOTAKickedFromMatchmakingQueue_fields

namespace CMsgDOTALeaderboards_fields {
    inline constexpr int division = 1;
    inline constexpr int account_ids = 2;
} // namespace CMsgDOTALeaderboards_fields

namespace CMsgDOTALeague_fields {
    inline constexpr int league_id = 1;
    inline constexpr int name = 2;
    inline constexpr int tier = 3;
    inline constexpr int region = 4;
    inline constexpr int url = 5;
    inline constexpr int description = 6;
    inline constexpr int notes = 7;
    inline constexpr int start_timestamp = 8;
    inline constexpr int end_timestamp = 9;
    inline constexpr int pro_circuit_points = 10;
    inline constexpr int image_bits = 11;
    inline constexpr int status = 12;
    inline constexpr int most_recent_activity = 13;
    inline constexpr int registration_period = 14;
} // namespace CMsgDOTALeague_fields

namespace CMsgDOTALeagueAvailableLobbyNodes_fields {
    inline constexpr int node_id = 1;
    inline constexpr int node_name = 2;
    inline constexpr int node_group_name = 3;
    inline constexpr int team_id_1 = 4;
    inline constexpr int team_id_2 = 5;
} // namespace CMsgDOTALeagueAvailableLobbyNodes_fields

namespace CMsgDOTALeagueAvailableLobbyNodesRequest_fields {
    inline constexpr int league_id = 1;
} // namespace CMsgDOTALeagueAvailableLobbyNodesRequest_fields

namespace CMsgDOTALeagueInfo_fields {
    inline constexpr int league_id = 1;
    inline constexpr int name = 2;
    inline constexpr int tier = 3;
    inline constexpr int region = 4;
    inline constexpr int most_recent_activity = 5;
    inline constexpr int total_prize_pool = 6;
    inline constexpr int start_timestamp = 7;
    inline constexpr int end_timestamp = 8;
    inline constexpr int status = 9;
} // namespace CMsgDOTALeagueInfo_fields

namespace CMsgDOTALeagueInfoList_fields {
    inline constexpr int infos = 1;
} // namespace CMsgDOTALeagueInfoList_fields

namespace CMsgDOTALeagueList_fields {
    inline constexpr int leagues = 1;
} // namespace CMsgDOTALeagueList_fields

namespace CMsgDOTALeagueLiveGames_fields {
    inline constexpr int league_id = 1;
    inline constexpr int server_steam_id = 2;
    inline constexpr int radiant_name = 3;
    inline constexpr int radiant_logo = 4;
    inline constexpr int radiant_team_id = 9;
    inline constexpr int dire_name = 5;
    inline constexpr int dire_logo = 6;
    inline constexpr int dire_team_id = 10;
    inline constexpr int time = 7;
    inline constexpr int spectators = 8;
    inline constexpr int league_node_id = 11;
    inline constexpr int series_id = 12;
    inline constexpr int match_id = 13;
} // namespace CMsgDOTALeagueLiveGames_fields

namespace CMsgDOTALeagueMessages_fields {
    inline constexpr int author_account_id = 1;
    inline constexpr int timestamp = 2;
    inline constexpr int message = 3;
} // namespace CMsgDOTALeagueMessages_fields

namespace CMsgDOTALeagueNode_fields {
    inline constexpr int match_id = 1;
    inline constexpr int winning_team_id = 2;
    inline constexpr int duration = 3;
} // namespace CMsgDOTALeagueNode_fields

namespace CMsgDOTALeagueNodeGroup_fields {
    inline constexpr int standing = 1;
    inline constexpr int team_id = 2;
    inline constexpr int team_name = 3;
    inline constexpr int team_tag = 4;
    inline constexpr int team_logo = 5;
    inline constexpr int team_logo_url = 6;
    inline constexpr int wins = 7;
    inline constexpr int losses = 8;
    inline constexpr int score = 9;
    inline constexpr int team_abbreviation = 10;
    inline constexpr int is_pro = 14;
    inline constexpr int tiebreak_game_win_pct = 15;
    inline constexpr int tiebreak_opponent_match_wins = 16;
    inline constexpr int tiebreak_opponent_game_win_pct = 17;
    inline constexpr int tiebreak_coinflip = 18;
    inline constexpr int tiebereak_average_game_length = 19;
} // namespace CMsgDOTALeagueNodeGroup_fields

namespace CMsgDOTALeagueNodeResults_fields {
    inline constexpr int node_id = 1;
    inline constexpr int winning_node_id = 2;
    inline constexpr int losing_node_id = 3;
    inline constexpr int incoming_node_id_1 = 4;
    inline constexpr int incoming_node_id_2 = 5;
    inline constexpr int team_id_1 = 6;
    inline constexpr int team_id_2 = 7;
    inline constexpr int team_1_name = 8;
    inline constexpr int team_2_name = 9;
    inline constexpr int team_1_wins = 10;
    inline constexpr int team_2_wins = 11;
    inline constexpr int winning_team_id = 12;
    inline constexpr int losing_team_id = 13;
    inline constexpr int has_started = 14;
    inline constexpr int is_completed = 15;
    inline constexpr int scheduled_time = 16;
    inline constexpr int match_ids = 17;
} // namespace CMsgDOTALeagueNodeResults_fields

namespace CMsgDOTALeaguePrizePool_fields {
    inline constexpr int prize_pool = 1;
    inline constexpr int increment_per_second = 2;
} // namespace CMsgDOTALeaguePrizePool_fields

namespace CMsgDOTALeaveChatChannel_fields {
    inline constexpr int channel_id = 1;
} // namespace CMsgDOTALeaveChatChannel_fields

namespace CMsgDOTALeaveTeam_fields {
    inline constexpr int team_id = 1;
} // namespace CMsgDOTALeaveTeam_fields

namespace CMsgDOTALobbyMVPAwarded_fields {
    inline constexpr int match_id = 1;
    inline constexpr int mvp_account_id = 2;
} // namespace CMsgDOTALobbyMVPAwarded_fields

namespace CMsgDOTALobbyRichPresence_fields {
    inline constexpr int lobby_id = 1;
    inline constexpr int lobby_state = 2;
    inline constexpr int password = 3;
    inline constexpr int game_mode = 4;
    inline constexpr int member_count = 5;
    inline constexpr int max_member_count = 6;
    inline constexpr int custom_game_id = 7;
    inline constexpr int name = 8;
    inline constexpr int lobby_type = 9;
} // namespace CMsgDOTALobbyRichPresence_fields

namespace CMsgDOTAMatchMinimal_fields {
    inline constexpr int account_id = 1;
    inline constexpr int hero_id = 2;
    inline constexpr int kills = 3;
    inline constexpr int deaths = 4;
    inline constexpr int assists = 5;
    inline constexpr int items = 6;
    inline constexpr int player_slot = 7;
    inline constexpr int pro_name = 8;
    inline constexpr int level = 9;
    inline constexpr int team_number = 10;
} // namespace CMsgDOTAMatchMinimal_fields

namespace CMsgDOTAMatchVotes_fields {
    inline constexpr int account_id = 1;
    inline constexpr int vote = 2;
} // namespace CMsgDOTAMatchVotes_fields

namespace CMsgDOTAMatchmakingStatsResponse_fields {
    inline constexpr int matchgroups_version = 1;
    inline constexpr int legacy_searching_players_by_group_source2 = 7;
    inline constexpr int match_groups = 8;
} // namespace CMsgDOTAMatchmakingStatsResponse_fields

namespace CMsgDOTAMutationList_fields {
    inline constexpr int id = 1;
    inline constexpr int name = 2;
    inline constexpr int description = 3;
} // namespace CMsgDOTAMutationList_fields

namespace CMsgDOTANotifyAccountFlagsChange_fields {
    inline constexpr int accountid = 1;
    inline constexpr int account_flags = 2;
} // namespace CMsgDOTANotifyAccountFlagsChange_fields

namespace CMsgDOTAOtherJoinedChatChannel_fields {
    inline constexpr int channel_id = 1;
    inline constexpr int persona_name = 2;
    inline constexpr int steam_id = 3;
    inline constexpr int channel_user_id = 4;
    inline constexpr int status = 5;
} // namespace CMsgDOTAOtherJoinedChatChannel_fields

namespace CMsgDOTAOtherLeftChatChannel_fields {
    inline constexpr int channel_id = 1;
    inline constexpr int steam_id = 2;
    inline constexpr int channel_user_id = 3;
} // namespace CMsgDOTAOtherLeftChatChannel_fields

namespace CMsgDOTAPartyMemberSetCoach_fields {
    inline constexpr int wants_coach = 1;
} // namespace CMsgDOTAPartyMemberSetCoach_fields

namespace CMsgDOTAPartyRichPresence_fields {
    inline constexpr int steam_id = 1;
    inline constexpr int coach = 2;
} // namespace CMsgDOTAPartyRichPresence_fields

namespace CMsgDOTAPassportPlayerCardChallenge_fields {
    inline constexpr int challenge_id = 1;
} // namespace CMsgDOTAPassportPlayerCardChallenge_fields

namespace CMsgDOTAPassportStampedPlayer_fields {
    inline constexpr int steam_id = 1;
    inline constexpr int stamp_level = 2;
} // namespace CMsgDOTAPassportStampedPlayer_fields

namespace CMsgDOTAPassportVote_fields {
    inline constexpr int team_votes = 1;
    inline constexpr int generic_selections = 2;
    inline constexpr int stamped_players = 3;
    inline constexpr int player_card_challenges = 4;
} // namespace CMsgDOTAPassportVote_fields

namespace CMsgDOTAPassportVoteGenericSelection_fields {
    inline constexpr int selection_index = 1;
    inline constexpr int selection = 2;
} // namespace CMsgDOTAPassportVoteGenericSelection_fields

namespace CMsgDOTAPassportVoteTeamGuess_fields {
    inline constexpr int league_id = 1;
    inline constexpr int winner_id = 2;
    inline constexpr int runnerup_id = 3;
} // namespace CMsgDOTAPassportVoteTeamGuess_fields

namespace CMsgDOTAPeriodicResourceUpdated_fields {
    inline constexpr int periodic_resource_key = 1;
    inline constexpr int periodic_resource_value = 2;
} // namespace CMsgDOTAPeriodicResourceUpdated_fields

namespace CMsgDOTAPlayerFailedToConnect_fields {
    inline constexpr int failed_loaders = 1;
    inline constexpr int abandoned_loaders = 2;
} // namespace CMsgDOTAPlayerFailedToConnect_fields

namespace CMsgDOTAPlayerInfo_fields {
    inline constexpr int league_id = 1;
    inline constexpr int placement = 2;
    inline constexpr int earnings = 3;
} // namespace CMsgDOTAPlayerInfo_fields

namespace CMsgDOTAPlayerInfoList_fields {
    inline constexpr int player_infos = 1;
    inline constexpr int retry_time = 2;
} // namespace CMsgDOTAPlayerInfoList_fields

namespace CMsgDOTAProfileTickets_fields {
    inline constexpr int league_id = 1;
    inline constexpr int item_def = 2;
} // namespace CMsgDOTAProfileTickets_fields

namespace CMsgDOTARealtimeGameStats_fields {
    inline constexpr int team_number = 1;
    inline constexpr int team_id = 2;
    inline constexpr int team_name = 3;
    inline constexpr int team_logo = 4;
    inline constexpr int team_tag = 10;
    inline constexpr int score = 5;
    inline constexpr int net_worth = 9;
    inline constexpr int players = 6;
    inline constexpr int only_team = 7;
    inline constexpr int cheers = 8;
    inline constexpr int team_logo_url = 11;
} // namespace CMsgDOTARealtimeGameStats_fields

namespace CMsgDOTARealtimeGameStatsTerse_fields {
    inline constexpr int team_number = 1;
    inline constexpr int team_id = 2;
    inline constexpr int team_name = 3;
    inline constexpr int team_tag = 8;
    inline constexpr int team_logo = 4;
    inline constexpr int score = 5;
    inline constexpr int net_worth = 7;
    inline constexpr int team_logo_url = 9;
    inline constexpr int players = 6;
} // namespace CMsgDOTARealtimeGameStatsTerse_fields

namespace CMsgDOTARedeemItem_fields {
    inline constexpr int currency_id = 1;
    inline constexpr int purchase_def = 2;
    inline constexpr int claim_as_points = 3;
} // namespace CMsgDOTARedeemItem_fields

namespace CMsgDOTAReportsRemainingResponse_fields {
    inline constexpr int num_positive_reports_remaining = 1;
    inline constexpr int num_negative_reports_remaining = 2;
    inline constexpr int num_positive_reports_total = 3;
    inline constexpr int num_negative_reports_total = 4;
    inline constexpr int num_comms_reports_remaining = 5;
    inline constexpr int num_comms_reports_total = 6;
} // namespace CMsgDOTAReportsRemainingResponse_fields

namespace CMsgDOTARequestChatChannelListResponse_fields {
    inline constexpr int channel_name = 1;
    inline constexpr int num_members = 2;
    inline constexpr int channel_type = 3;
} // namespace CMsgDOTARequestChatChannelListResponse_fields

namespace CMsgDOTARequestMatchesResponse_fields {
    inline constexpr int matches = 1;
    inline constexpr int series_id = 2;
    inline constexpr int series_type = 3;
} // namespace CMsgDOTARequestMatchesResponse_fields

namespace CMsgDOTASDOHeroStatsHistory_fields {
    inline constexpr int match_id = 1;
    inline constexpr int game_mode = 2;
    inline constexpr int lobby_type = 3;
    inline constexpr int start_time = 4;
    inline constexpr int won = 5;
    inline constexpr int gpm = 6;
    inline constexpr int xpm = 7;
    inline constexpr int kills = 8;
    inline constexpr int deaths = 9;
    inline constexpr int assists = 10;
} // namespace CMsgDOTASDOHeroStatsHistory_fields

namespace CMsgDOTASelectionPriorityChoiceRequest_fields {
    inline constexpr int choice = 1;
} // namespace CMsgDOTASelectionPriorityChoiceRequest_fields

namespace CMsgDOTASeries_fields {
    inline constexpr int team_id = 1;
    inline constexpr int team_name = 2;
    inline constexpr int team_logo_url = 3;
    inline constexpr int wager_count = 4;
} // namespace CMsgDOTASeries_fields

namespace CMsgDOTASetFavoriteTeam_fields {
    inline constexpr int team_id = 1;
    inline constexpr int event_id = 2;
} // namespace CMsgDOTASetFavoriteTeam_fields

namespace CMsgDOTASetGroupLeader_fields {
    inline constexpr int new_leader_steamid = 1;
} // namespace CMsgDOTASetGroupLeader_fields

namespace CMsgDOTASetGroupOpenStatus_fields {
    inline constexpr int open = 1;
} // namespace CMsgDOTASetGroupOpenStatus_fields

namespace CMsgDOTASetMatchHistoryAccess_fields {
    inline constexpr int allow_3rd_party_match_history = 1;
} // namespace CMsgDOTASetMatchHistoryAccess_fields

namespace CMsgDOTASetMatchHistoryAccessResponse_fields {
    inline constexpr int eresult = 1;
} // namespace CMsgDOTASetMatchHistoryAccessResponse_fields

namespace CMsgDOTASetProfilePrivacy_fields {
    inline constexpr int profile_private = 1;
} // namespace CMsgDOTASetProfilePrivacy_fields

namespace CMsgDOTASetProfilePrivacyResponse_fields {
    inline constexpr int eresult = 1;
} // namespace CMsgDOTASetProfilePrivacyResponse_fields

namespace CMsgDOTAStartTriviaSessionResponse_fields {
    inline constexpr int trivia_enabled = 1;
    inline constexpr int current_timestamp = 2;
} // namespace CMsgDOTAStartTriviaSessionResponse_fields

namespace CMsgDOTASubmitLobbyMVPVote_fields {
    inline constexpr int target_account_id = 1;
} // namespace CMsgDOTASubmitLobbyMVPVote_fields

namespace CMsgDOTASubmitLobbyMVPVoteResponse_fields {
    inline constexpr int target_account_id = 1;
    inline constexpr int eresult = 2;
} // namespace CMsgDOTASubmitLobbyMVPVoteResponse_fields

namespace CMsgDOTASubmitPlayerAvoidRequest_fields {
    inline constexpr int target_account_id = 1;
    inline constexpr int lobby_id = 4;
    inline constexpr int user_note = 5;
} // namespace CMsgDOTASubmitPlayerAvoidRequest_fields

namespace CMsgDOTASubmitPlayerAvoidRequestResponse_fields {
    inline constexpr int target_account_id = 1;
    inline constexpr int result = 2;
    inline constexpr int debug_message = 3;
} // namespace CMsgDOTASubmitPlayerAvoidRequestResponse_fields

namespace CMsgDOTASubmitPlayerReport_fields {
    inline constexpr int target_account_id = 1;
    inline constexpr int report_flags = 2;
    inline constexpr int lobby_id = 4;
    inline constexpr int comment = 5;
} // namespace CMsgDOTASubmitPlayerReport_fields

namespace CMsgDOTASubmitPlayerReportV2_fields {
    inline constexpr int target_account_id = 1;
    inline constexpr int report_reason = 2;
    inline constexpr int lobby_id = 3;
    inline constexpr int game_time = 4;
    inline constexpr int debug_slot = 5;
    inline constexpr int debug_match_id = 6;
} // namespace CMsgDOTASubmitPlayerReportV2_fields

namespace CMsgDOTASubmitTriviaQuestionAnswer_fields {
    inline constexpr int question_id = 1;
    inline constexpr int answer_index = 2;
} // namespace CMsgDOTASubmitTriviaQuestionAnswer_fields

namespace CMsgDOTASubmitTriviaQuestionAnswerResponse_fields {
    inline constexpr int result = 1;
} // namespace CMsgDOTASubmitTriviaQuestionAnswerResponse_fields

namespace CMsgDOTATeamInfo_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int picks = 2;
    inline constexpr int wins = 3;
    inline constexpr int bans = 4;
    inline constexpr int avg_kills = 5;
    inline constexpr int avg_deaths = 6;
    inline constexpr int avg_assists = 7;
    inline constexpr int avg_gpm = 8;
    inline constexpr int avg_xpm = 9;
} // namespace CMsgDOTATeamInfo_fields

namespace CMsgDOTATeamInfoCache_fields {
    inline constexpr int cache_timestamp = 1;
    inline constexpr int team_list = 2;
} // namespace CMsgDOTATeamInfoCache_fields

namespace CMsgDOTATeamInfoList_fields {
    inline constexpr int teams = 1;
} // namespace CMsgDOTATeamInfoList_fields

namespace CMsgDOTATeamInvite_GCImmediateResponseToInviter_fields {
    inline constexpr int result = 1;
    inline constexpr int invitee_name = 2;
    inline constexpr int required_play_time = 3;
} // namespace CMsgDOTATeamInvite_GCImmediateResponseToInviter_fields

namespace CMsgDOTATeamInvite_GCRequestToInvitee_fields {
    inline constexpr int inviter_account_id = 1;
    inline constexpr int team_name = 2;
    inline constexpr int team_tag = 3;
    inline constexpr int logo = 4;
} // namespace CMsgDOTATeamInvite_GCRequestToInvitee_fields

namespace CMsgDOTATeamInvite_GCResponseToInvitee_fields {
    inline constexpr int result = 1;
    inline constexpr int team_name = 2;
} // namespace CMsgDOTATeamInvite_GCResponseToInvitee_fields

namespace CMsgDOTATeamInvite_GCResponseToInviter_fields {
    inline constexpr int result = 1;
    inline constexpr int invitee_name = 2;
} // namespace CMsgDOTATeamInvite_GCResponseToInviter_fields

namespace CMsgDOTATeamInvite_InviteeResponseToGC_fields {
    inline constexpr int result = 1;
} // namespace CMsgDOTATeamInvite_InviteeResponseToGC_fields

namespace CMsgDOTATeamInvite_InviterToGC_fields {
    inline constexpr int account_id = 1;
    inline constexpr int team_id = 2;
} // namespace CMsgDOTATeamInvite_InviterToGC_fields

namespace CMsgDOTATeamRoster_fields {
    inline constexpr int timestamp = 1;
    inline constexpr int team_id = 2;
    inline constexpr int member_account_ids = 3;
    inline constexpr int coach_account_id = 4;
} // namespace CMsgDOTATeamRoster_fields

namespace CMsgDOTATeamsInfo_fields {
    inline constexpr int league_id = 1;
    inline constexpr int teams = 2;
} // namespace CMsgDOTATeamsInfo_fields

namespace CMsgDOTATournament_fields {
    inline constexpr int team_gid = 1;
    inline constexpr int node_or_state = 2;
    inline constexpr int players = 3;
    inline constexpr int player_buyin = 9;
    inline constexpr int player_skill_level = 10;
    inline constexpr int match_group_mask = 12;
    inline constexpr int team_id = 4;
    inline constexpr int team_name = 5;
    inline constexpr int team_base_logo = 7;
    inline constexpr int team_ui_logo = 8;
} // namespace CMsgDOTATournament_fields

namespace CMsgDOTATournamentStateChange_fields {
    inline constexpr int match_id = 1;
    inline constexpr int new_state = 2;
} // namespace CMsgDOTATournamentStateChange_fields

namespace CMsgDOTATransferTeamAdmin_fields {
    inline constexpr int new_admin_account_id = 1;
    inline constexpr int team_id = 2;
} // namespace CMsgDOTATransferTeamAdmin_fields

namespace CMsgDOTATriviaCurrentQuestions_fields {
    inline constexpr int questions = 1;
    inline constexpr int trivia_enabled = 2;
} // namespace CMsgDOTATriviaCurrentQuestions_fields

namespace CMsgDOTATriviaQuestion_fields {
    inline constexpr int question_id = 1;
    inline constexpr int category = 2;
    inline constexpr int timestamp = 3;
    inline constexpr int question_value = 4;
    inline constexpr int answer_values = 5;
    inline constexpr int correct_answer_index = 6;
} // namespace CMsgDOTATriviaQuestion_fields

namespace CMsgDOTATriviaQuestionAnswersSummary_fields {
    inline constexpr int summary_available = 1;
    inline constexpr int picked_count = 2;
} // namespace CMsgDOTATriviaQuestionAnswersSummary_fields

namespace CMsgDOTAUpdateMatchManagementStats_fields {
    inline constexpr int stats = 1;
} // namespace CMsgDOTAUpdateMatchManagementStats_fields

namespace CMsgDOTAUpdateMatchmakingStats_fields {
    inline constexpr int stats = 1;
} // namespace CMsgDOTAUpdateMatchmakingStats_fields

namespace CMsgDOTAWeekendTourneyParticipationDetails_fields {
    inline constexpr int tier = 1;
    inline constexpr int players = 2;
    inline constexpr int teams = 3;
    inline constexpr int winning_teams = 4;
    inline constexpr int players_streak_2 = 5;
    inline constexpr int players_streak_3 = 6;
    inline constexpr int players_streak_4 = 7;
    inline constexpr int players_streak_5 = 8;
} // namespace CMsgDOTAWeekendTourneyParticipationDetails_fields

namespace CMsgDOTAWeekendTourneyPlayerHistory_fields {
    inline constexpr int tournament_id = 1;
    inline constexpr int start_time = 2;
    inline constexpr int tournament_tier = 3;
    inline constexpr int team_id = 4;
    inline constexpr int team_date = 5;
    inline constexpr int team_result = 6;
    inline constexpr int account_id = 7;
    inline constexpr int team_name = 8;
    inline constexpr int season_trophy_id = 9;
} // namespace CMsgDOTAWeekendTourneyPlayerHistory_fields

namespace CMsgDOTAWeekendTourneyPlayerSkillLevelStats_fields {
    inline constexpr int skill_level = 1;
    inline constexpr int times_won_0 = 2;
    inline constexpr int times_won_1 = 3;
    inline constexpr int times_won_2 = 4;
    inline constexpr int times_won_3 = 5;
    inline constexpr int times_bye_and_lost = 6;
    inline constexpr int times_bye_and_won = 7;
    inline constexpr int times_unusual_champ = 10;
    inline constexpr int total_games_won = 8;
    inline constexpr int score = 9;
} // namespace CMsgDOTAWeekendTourneyPlayerSkillLevelStats_fields

namespace CMsgDOTAWeekendTourneyPlayerStats_fields {
    inline constexpr int account_id = 1;
    inline constexpr int season_trophy_id = 2;
    inline constexpr int skill_levels = 3;
    inline constexpr int current_tier = 4;
} // namespace CMsgDOTAWeekendTourneyPlayerStats_fields

namespace CMsgDOTAWeekendTourneyPlayerStatsRequest_fields {
    inline constexpr int account_id = 1;
    inline constexpr int season_trophy_id = 2;
} // namespace CMsgDOTAWeekendTourneyPlayerStatsRequest_fields

namespace CMsgDOTAWelcome_fields {
    inline constexpr int id = 1;
    inline constexpr int contents = 2;
} // namespace CMsgDOTAWelcome_fields

namespace CMsgDPCEventList_fields {
    inline constexpr int events = 1;
} // namespace CMsgDPCEventList_fields

namespace CMsgDeleteItem_fields {
    inline constexpr int item_id = 1;
} // namespace CMsgDeleteItem_fields

namespace CMsgDevNewItemRequest_fields {
    inline constexpr int item_def_name = 3;
    inline constexpr int loot_list_name = 4;
    inline constexpr int attr_def_name = 5;
    inline constexpr int attr_value = 6;
    inline constexpr int item_quality = 7;
} // namespace CMsgDevNewItemRequest_fields

namespace CMsgDevUnlockAllItemStyles_fields {
    inline constexpr int item_id = 1;
} // namespace CMsgDevUnlockAllItemStyles_fields

namespace CMsgDevUnlockAllItemStylesResponse_fields {
    inline constexpr int success = 1;
} // namespace CMsgDevUnlockAllItemStylesResponse_fields

namespace CMsgDotaFantasyCraftingDataCache_fields {
    inline constexpr int account_id = 1;
    inline constexpr int fantasy_league = 2;
    inline constexpr int cache_data = 3;
} // namespace CMsgDotaFantasyCraftingDataCache_fields

namespace CMsgDotaFantasyCraftingTabletData_fields {
    inline constexpr int key = 1;
    inline constexpr int value = 2;
} // namespace CMsgDotaFantasyCraftingTabletData_fields

namespace CMsgDotaFantasyCraftingTabletPeriodData_fields {
    inline constexpr int type = 1;
    inline constexpr int slot = 2;
    inline constexpr int shape = 3;
    inline constexpr int quality = 4;
    inline constexpr int stat = 5;
} // namespace CMsgDotaFantasyCraftingTabletPeriodData_fields

namespace CMsgDotaFantasyCraftingUserData_fields {
    inline constexpr int total_score = 1;
    inline constexpr int percentile = 2;
} // namespace CMsgDotaFantasyCraftingUserData_fields

namespace CMsgDotaScenario_fields {
    inline constexpr int player_id = 1;
    inline constexpr int neutral_stash_id = 2;
    inline constexpr int entity_idx = 3;
    inline constexpr int roshan = 4;
    inline constexpr int ability_name = 10;
} // namespace CMsgDotaScenario_fields

namespace CMsgDraftTrivia_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int role = 2;
} // namespace CMsgDraftTrivia_fields

namespace CMsgDraftTriviaVoteCount_fields {
    inline constexpr int total_votes = 1;
    inline constexpr int radiant_votes = 2;
    inline constexpr int dire_votes = 3;
} // namespace CMsgDraftTriviaVoteCount_fields

namespace CMsgEconPlayerStrangeCountAdjustment_fields {
    inline constexpr int event_type = 1;
    inline constexpr int item_id = 2;
    inline constexpr int adjustment = 3;
} // namespace CMsgEconPlayerStrangeCountAdjustment_fields

namespace CMsgEffectData_fields {
    inline constexpr int origin = 1;
    inline constexpr int start = 2;
    inline constexpr int normal = 3;
    inline constexpr int angles = 4;
    inline constexpr int entity = 5;
    inline constexpr int otherentity = 6;
    inline constexpr int scale = 7;
    inline constexpr int magnitude = 8;
    inline constexpr int radius = 9;
    inline constexpr int surfaceprop = 10;
    inline constexpr int effectindex = 11;
    inline constexpr int damagetype = 12;
    inline constexpr int material = 13;
    inline constexpr int hitbox = 14;
    inline constexpr int color = 15;
    inline constexpr int flags = 16;
    inline constexpr int attachmentindex = 17;
    inline constexpr int effectname = 18;
    inline constexpr int attachmentname = 19;
} // namespace CMsgEffectData_fields

namespace CMsgEventAction_fields {
    inline constexpr int action_id = 1;
    inline constexpr int times_completed = 2;
} // namespace CMsgEventAction_fields

namespace CMsgEventActionData_fields {
    inline constexpr int action_id = 1;
    inline constexpr int action_score = 2;
} // namespace CMsgEventActionData_fields

namespace CMsgEventActionGrantLootListRewardData_fields {
    inline constexpr int item_def = 1;
} // namespace CMsgEventActionGrantLootListRewardData_fields

namespace CMsgEventActionGrantResult_fields {
    inline constexpr int action_id = 1;
    inline constexpr int grant_index = 2;
    inline constexpr int score_index = 3;
    inline constexpr int reward_index = 4;
    inline constexpr int grant_data = 5;
} // namespace CMsgEventActionGrantResult_fields

namespace CMsgEventGoals_fields {
    inline constexpr int event_id = 1;
    inline constexpr int goal_id = 2;
    inline constexpr int value = 3;
} // namespace CMsgEventGoals_fields

namespace CMsgEventTipsSummaryRequest_fields {
    inline constexpr int event_id = 1;
    inline constexpr int account_id = 2;
} // namespace CMsgEventTipsSummaryRequest_fields

namespace CMsgEventTipsSummaryResponse_fields {
    inline constexpr int tipper_account_id = 1;
    inline constexpr int tip_count = 2;
} // namespace CMsgEventTipsSummaryResponse_fields

namespace CMsgExtractGems_fields {
    inline constexpr int tool_item_id = 1;
    inline constexpr int item_item_id = 2;
    inline constexpr int item_socket_id = 3;
} // namespace CMsgExtractGems_fields

namespace CMsgFightingGame_GameData_CharacterSelect_fields {
    inline constexpr int item_def = 1;
    inline constexpr int style_index = 2;
} // namespace CMsgFightingGame_GameData_CharacterSelect_fields

namespace CMsgFightingGame_GameData_Fighting_fields {
    inline constexpr int button_mask = 1;
} // namespace CMsgFightingGame_GameData_Fighting_fields

namespace CMsgFightingGame_GameData_Loaded_fields {
    inline constexpr int now = 1;
    inline constexpr int peer_ack_time = 2;
    inline constexpr int proposed_start_time = 3;
    inline constexpr int accepted_start_time = 4;
} // namespace CMsgFightingGame_GameData_Loaded_fields

namespace CMsgFriendPracticeLobbyListRequest_fields {
    inline constexpr int friends = 1;
} // namespace CMsgFriendPracticeLobbyListRequest_fields

namespace CMsgFriendPracticeLobbyListResponse_fields {
    inline constexpr int lobbies = 1;
} // namespace CMsgFriendPracticeLobbyListResponse_fields

namespace CMsgGCAddGiftItem_fields {
    inline constexpr int gifter_account_id = 1;
    inline constexpr int receiver_account_id = 2;
    inline constexpr int wrapped_item = 3;
    inline constexpr int gift_message = 4;
    inline constexpr int is_wallet_cash_trusted = 5;
} // namespace CMsgGCAddGiftItem_fields

namespace CMsgGCAdditionalWelcomeMsgList_fields {
    inline constexpr int welcome_messages = 1;
} // namespace CMsgGCAdditionalWelcomeMsgList_fields

namespace CMsgGCAssertJobData_fields {
    inline constexpr int message_type = 1;
    inline constexpr int message_data = 2;
} // namespace CMsgGCAssertJobData_fields

namespace CMsgGCBanStatusRequest_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgGCBanStatusRequest_fields

namespace CMsgGCBanStatusResponse_fields {
    inline constexpr int result = 1;
    inline constexpr int low_priority = 2;
    inline constexpr int text_chat_banned = 3;
    inline constexpr int voice_chat_banned = 4;
} // namespace CMsgGCBanStatusResponse_fields

namespace CMsgGCChatReportPublicSpam_fields {
    inline constexpr int channel_id = 1;
    inline constexpr int channel_user_id = 2;
} // namespace CMsgGCChatReportPublicSpam_fields

namespace CMsgGCCheckClanMembership_fields {
    inline constexpr int steamid = 1;
    inline constexpr int clanid = 2;
} // namespace CMsgGCCheckClanMembership_fields

namespace CMsgGCCheckClanMembership_Response_fields {
    inline constexpr int ismember = 1;
} // namespace CMsgGCCheckClanMembership_Response_fields

namespace CMsgGCCheckFriendship_fields {
    inline constexpr int steamid_left = 1;
    inline constexpr int steamid_right = 2;
} // namespace CMsgGCCheckFriendship_fields

namespace CMsgGCCheckFriendship_Response_fields {
    inline constexpr int success = 1;
    inline constexpr int found_friendship = 2;
} // namespace CMsgGCCheckFriendship_Response_fields

namespace CMsgGCClientVersionUpdated_fields {
    inline constexpr int client_version = 1;
} // namespace CMsgGCClientVersionUpdated_fields

namespace CMsgGCConCommand_fields {
    inline constexpr int command = 1;
} // namespace CMsgGCConCommand_fields

namespace CMsgGCEconSQLWorkItemEmbeddedRollbackData_fields {
    inline constexpr int account_id = 1;
    inline constexpr int deleted_item_id = 2;
    inline constexpr int old_audit_action = 3;
    inline constexpr int new_audit_action = 4;
    inline constexpr int expected_audit_action = 5;
} // namespace CMsgGCEconSQLWorkItemEmbeddedRollbackData_fields

namespace CMsgGCGCToLANServerRelayConnect_fields {
    inline constexpr int relay_steamid = 1;
} // namespace CMsgGCGCToLANServerRelayConnect_fields

namespace CMsgGCGetAccountSubscriptionItem_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgGCGetAccountSubscriptionItem_fields

namespace CMsgGCGetAccountSubscriptionItemResponse_fields {
    inline constexpr int def_index = 1;
} // namespace CMsgGCGetAccountSubscriptionItemResponse_fields

namespace CMsgGCGetAppFriendsList_fields {
    inline constexpr int steamid = 1;
    inline constexpr int include_friendship_timestamps = 2;
    inline constexpr int include_friends_with_no_play_time = 3;
} // namespace CMsgGCGetAppFriendsList_fields

namespace CMsgGCGetAppFriendsList_Response_fields {
    inline constexpr int success = 1;
    inline constexpr int steamids = 2;
    inline constexpr int friendship_timestamps = 3;
    inline constexpr int last_playtimes = 4;
} // namespace CMsgGCGetAppFriendsList_Response_fields

namespace CMsgGCGetCommandList_fields {
    inline constexpr int app_id = 1;
    inline constexpr int command_prefix = 2;
} // namespace CMsgGCGetCommandList_fields

namespace CMsgGCGetCommandListResponse_fields {
    inline constexpr int command_name = 1;
} // namespace CMsgGCGetCommandListResponse_fields

namespace CMsgGCGetEmailTemplate_fields {
    inline constexpr int app_id = 1;
    inline constexpr int email_msg_type = 2;
    inline constexpr int email_lang = 3;
    inline constexpr int email_format = 4;
} // namespace CMsgGCGetEmailTemplate_fields

namespace CMsgGCGetEmailTemplateResponse_fields {
    inline constexpr int eresult = 1;
    inline constexpr int template_exists = 2;
    inline constexpr int template_ = 3;
} // namespace CMsgGCGetEmailTemplateResponse_fields

namespace CMsgGCGetHeroStandingsResponse_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int wins = 2;
    inline constexpr int losses = 3;
    inline constexpr int win_streak = 4;
    inline constexpr int best_win_streak = 5;
    inline constexpr int avg_kills = 6;
    inline constexpr int avg_deaths = 7;
    inline constexpr int avg_assists = 8;
    inline constexpr int avg_gpm = 9;
    inline constexpr int avg_xpm = 10;
    inline constexpr int best_kills = 11;
    inline constexpr int best_assists = 12;
    inline constexpr int best_gpm = 13;
    inline constexpr int best_xpm = 14;
    inline constexpr int performance = 15;
    inline constexpr int wins_with_ally = 16;
    inline constexpr int losses_with_ally = 17;
    inline constexpr int wins_against_enemy = 18;
    inline constexpr int losses_against_enemy = 19;
    inline constexpr int networth_peak = 20;
    inline constexpr int lasthit_peak = 21;
    inline constexpr int deny_peak = 22;
    inline constexpr int damage_peak = 23;
    inline constexpr int longest_game_peak = 24;
    inline constexpr int healing_peak = 25;
    inline constexpr int avg_lasthits = 26;
    inline constexpr int avg_denies = 27;
} // namespace CMsgGCGetHeroStandingsResponse_fields

namespace CMsgGCGetHeroStatsHistory_fields {
    inline constexpr int hero_id = 1;
} // namespace CMsgGCGetHeroStatsHistory_fields

namespace CMsgGCGetHeroTimedStatsResponse_fields {
    inline constexpr int time = 1;
    inline constexpr int all_stats = 2;
    inline constexpr int winning_stats = 3;
    inline constexpr int losing_stats = 4;
    inline constexpr int winning_stddevs = 5;
    inline constexpr int losing_stddevs = 6;
} // namespace CMsgGCGetHeroTimedStatsResponse_fields

namespace CMsgGCGetPersonaNames_fields {
    inline constexpr int steamids = 1;
} // namespace CMsgGCGetPersonaNames_fields

namespace CMsgGCGetPersonaNames_Response_fields {
    inline constexpr int steamid = 1;
    inline constexpr int persona_name = 2;
} // namespace CMsgGCGetPersonaNames_Response_fields

namespace CMsgGCGetPlayerCardItemInfo_fields {
    inline constexpr int account_id = 1;
    inline constexpr int player_card_item_ids = 2;
    inline constexpr int all_for_event = 3;
} // namespace CMsgGCGetPlayerCardItemInfo_fields

namespace CMsgGCGetPlayerCardItemInfoResponse_fields {
    inline constexpr int player_card_item_id = 1;
    inline constexpr int account_id = 2;
    inline constexpr int packed_bonuses = 3;
} // namespace CMsgGCGetPlayerCardItemInfoResponse_fields

namespace CMsgGCGiftedItems_fields {
    inline constexpr int gifter_account_id = 1;
    inline constexpr int was_random_person = 2;
    inline constexpr int recipient_account_ids = 3;
} // namespace CMsgGCGiftedItems_fields

namespace CMsgGCHAccountPhoneNumberChange_fields {
    inline constexpr int steamid = 1;
    inline constexpr int appid = 2;
    inline constexpr int phone_id = 3;
    inline constexpr int is_verified = 4;
    inline constexpr int is_identifying = 5;
} // namespace CMsgGCHAccountPhoneNumberChange_fields

namespace CMsgGCHAccountTwoFactorChange_fields {
    inline constexpr int steamid = 1;
    inline constexpr int appid = 2;
    inline constexpr int twofactor_enabled = 3;
} // namespace CMsgGCHAccountTwoFactorChange_fields

namespace CMsgGCHAccountVacStatusChange_fields {
    inline constexpr int steam_id = 1;
    inline constexpr int app_id = 2;
    inline constexpr int rtime_vacban_starts = 3;
    inline constexpr int is_banned_now = 4;
    inline constexpr int is_banned_future = 5;
} // namespace CMsgGCHAccountVacStatusChange_fields

namespace CMsgGCHAppCheersGetAllowedTypes_fields {
    inline constexpr int appid = 1;
    inline constexpr int cheer_target = 2;
} // namespace CMsgGCHAppCheersGetAllowedTypes_fields

namespace CMsgGCHAppCheersGetAllowedTypesResponse_fields {
    inline constexpr int original_cheer_type = 1;
    inline constexpr int remapped_cheer_type = 2;
    inline constexpr int account_ids = 3;
} // namespace CMsgGCHAppCheersGetAllowedTypesResponse_fields

namespace CMsgGCHAppCheersReceived_fields {
    inline constexpr int cheer_type = 1;
    inline constexpr int cheer_amount = 2;
} // namespace CMsgGCHAppCheersReceived_fields

namespace CMsgGCHUpdateSession_fields {
    inline constexpr int name = 1;
    inline constexpr int value = 2;
} // namespace CMsgGCHUpdateSession_fields

namespace CMsgGCHVacVerificationChange_fields {
    inline constexpr int steamid = 1;
    inline constexpr int appid = 2;
    inline constexpr int is_verified = 3;
} // namespace CMsgGCHVacVerificationChange_fields

namespace CMsgGCItemEditorReleaseReservation_fields {
    inline constexpr int def_index = 1;
    inline constexpr int username = 2;
} // namespace CMsgGCItemEditorReleaseReservation_fields

namespace CMsgGCItemEditorReleaseReservationResponse_fields {
    inline constexpr int def_index = 1;
    inline constexpr int released = 2;
} // namespace CMsgGCItemEditorReleaseReservationResponse_fields

namespace CMsgGCItemEditorReservation_fields {
    inline constexpr int def_index = 1;
    inline constexpr int name = 2;
} // namespace CMsgGCItemEditorReservation_fields

namespace CMsgGCItemEditorReservationsResponse_fields {
    inline constexpr int reservations = 1;
} // namespace CMsgGCItemEditorReservationsResponse_fields

namespace CMsgGCItemEditorReserveItemDef_fields {
    inline constexpr int def_index = 1;
    inline constexpr int username = 2;
} // namespace CMsgGCItemEditorReserveItemDef_fields

namespace CMsgGCItemEditorReserveItemDefResponse_fields {
    inline constexpr int def_index = 1;
    inline constexpr int username = 2;
    inline constexpr int result = 3;
} // namespace CMsgGCItemEditorReserveItemDefResponse_fields

namespace CMsgGCLobbyUpdateBroadcastChannelInfo_fields {
    inline constexpr int channel_id = 1;
    inline constexpr int country_code = 2;
    inline constexpr int description = 3;
    inline constexpr int language_code = 4;
} // namespace CMsgGCLobbyUpdateBroadcastChannelInfo_fields

namespace CMsgGCMatchDetailsRequest_fields {
    inline constexpr int match_id = 1;
} // namespace CMsgGCMatchDetailsRequest_fields

namespace CMsgGCMatchDetailsResponse_fields {
    inline constexpr int result = 1;
    inline constexpr int match = 2;
    inline constexpr int vote = 3;
} // namespace CMsgGCMatchDetailsResponse_fields

namespace CMsgGCMsgMasterSetClientMsgRouting_fields {
    inline constexpr int msg_type = 1;
    inline constexpr int routing = 2;
} // namespace CMsgGCMsgMasterSetClientMsgRouting_fields

namespace CMsgGCMsgMasterSetClientMsgRouting_Response_fields {
    inline constexpr int eresult = 1;
} // namespace CMsgGCMsgMasterSetClientMsgRouting_Response_fields

namespace CMsgGCMsgMasterSetDirectory_fields {
    inline constexpr int dir_index = 1;
    inline constexpr int name = 2;
    inline constexpr int box = 3;
    inline constexpr int command_line = 4;
    inline constexpr int gc_binary = 5;
} // namespace CMsgGCMsgMasterSetDirectory_fields

namespace CMsgGCMsgMasterSetDirectory_Response_fields {
    inline constexpr int eresult = 1;
    inline constexpr int message = 2;
} // namespace CMsgGCMsgMasterSetDirectory_Response_fields

namespace CMsgGCMsgMasterSetWebAPIRouting_fields {
    inline constexpr int interface_name = 1;
    inline constexpr int method_name = 2;
    inline constexpr int routing = 3;
} // namespace CMsgGCMsgMasterSetWebAPIRouting_fields

namespace CMsgGCMsgMasterSetWebAPIRouting_Response_fields {
    inline constexpr int eresult = 1;
} // namespace CMsgGCMsgMasterSetWebAPIRouting_Response_fields

namespace CMsgGCMsgWebAPIJobRequestForwardResponse_fields {
    inline constexpr int dir_index = 1;
} // namespace CMsgGCMsgWebAPIJobRequestForwardResponse_fields

namespace CMsgGCMultiplexMessage_fields {
    inline constexpr int msgtype = 1;
    inline constexpr int payload = 2;
    inline constexpr int steamids = 3;
} // namespace CMsgGCMultiplexMessage_fields

namespace CMsgGCNotificationsResponse_fields {
    inline constexpr int update = 1;
} // namespace CMsgGCNotificationsResponse_fields

namespace CMsgGCNotifications_Notification_fields {
    inline constexpr int id = 1;
    inline constexpr int type = 2;
    inline constexpr int timestamp = 3;
    inline constexpr int reference_a = 4;
    inline constexpr int reference_b = 5;
    inline constexpr int reference_c = 6;
    inline constexpr int message = 7;
    inline constexpr int unread = 8;
} // namespace CMsgGCNotifications_Notification_fields

namespace CMsgGCPlayerInfoSubmit_fields {
    inline constexpr int player_name = 1;
    inline constexpr int country_code = 2;
    inline constexpr int fantasy_role = 3;
    inline constexpr int team_id = 4;
    inline constexpr int sponsor = 5;
    inline constexpr int accepted_pro_agreement = 6;
    inline constexpr int registration_period = 7;
    inline constexpr int real_name = 8;
} // namespace CMsgGCPlayerInfoSubmit_fields

namespace CMsgGCRankedPlayerInfoSubmit_fields {
    inline constexpr int name = 1;
} // namespace CMsgGCRankedPlayerInfoSubmit_fields

namespace CMsgGCReportMetrics_fields {
    inline constexpr int name = 1;
    inline constexpr int value_string = 2;
    inline constexpr int value_integer = 3;
    inline constexpr int value_boolean = 4;
} // namespace CMsgGCReportMetrics_fields

namespace CMsgGCReportMetrics_Response_fields {
    inline constexpr int eresult = 1;
    inline constexpr int failed_entry_count = 2;
} // namespace CMsgGCReportMetrics_Response_fields

namespace CMsgGCRequestStoreSalesData_fields {
    inline constexpr int version = 1;
    inline constexpr int currency = 2;
} // namespace CMsgGCRequestStoreSalesData_fields

namespace CMsgGCRequestStoreSalesDataResponse_fields {
    inline constexpr int item_def = 1;
    inline constexpr int price = 2;
} // namespace CMsgGCRequestStoreSalesDataResponse_fields

namespace CMsgGCRequestStoreSalesDataUpToDateResponse_fields {
    inline constexpr int version = 1;
    inline constexpr int expiration_time = 2;
} // namespace CMsgGCRequestStoreSalesDataUpToDateResponse_fields

namespace CMsgGCRequestSubGCSessionInfo_fields {
    inline constexpr int steamid = 1;
} // namespace CMsgGCRequestSubGCSessionInfo_fields

namespace CMsgGCRequestSubGCSessionInfoResponse_fields {
    inline constexpr int ip = 1;
    inline constexpr int trusted = 2;
    inline constexpr int port = 3;
    inline constexpr int success = 4;
} // namespace CMsgGCRequestSubGCSessionInfoResponse_fields

namespace CMsgGCServerVersionUpdated_fields {
    inline constexpr int server_version = 1;
} // namespace CMsgGCServerVersionUpdated_fields

namespace CMsgGCSetItemPosition_fields {
    inline constexpr int item_id = 1;
    inline constexpr int new_position = 2;
} // namespace CMsgGCSetItemPosition_fields

namespace CMsgGCStorePurchaseCancel_fields {
    inline constexpr int txn_id = 1;
} // namespace CMsgGCStorePurchaseCancel_fields

namespace CMsgGCStorePurchaseCancelResponse_fields {
    inline constexpr int result = 1;
} // namespace CMsgGCStorePurchaseCancelResponse_fields

namespace CMsgGCStorePurchaseFinalize_fields {
    inline constexpr int txn_id = 1;
} // namespace CMsgGCStorePurchaseFinalize_fields

namespace CMsgGCStorePurchaseFinalizeResponse_fields {
    inline constexpr int result = 1;
    inline constexpr int item_ids = 2;
} // namespace CMsgGCStorePurchaseFinalizeResponse_fields

namespace CMsgGCStorePurchaseInit_fields {
    inline constexpr int country = 1;
    inline constexpr int language = 2;
    inline constexpr int currency = 3;
    inline constexpr int line_items = 4;
} // namespace CMsgGCStorePurchaseInit_fields

namespace CMsgGCStorePurchaseInitResponse_fields {
    inline constexpr int result = 1;
    inline constexpr int txn_id = 2;
} // namespace CMsgGCStorePurchaseInitResponse_fields

namespace CMsgGCToClientAccountGuildEventDataUpdated_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int event_id = 2;
    inline constexpr int update_flags = 3;
    inline constexpr int guild_event_data = 4;
    inline constexpr int contracts_updated = 5;
} // namespace CMsgGCToClientAccountGuildEventDataUpdated_fields

namespace CMsgGCToClientActiveGuildChallengeUpdated_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int event_id = 2;
    inline constexpr int active_challenge = 3;
} // namespace CMsgGCToClientActiveGuildChallengeUpdated_fields

namespace CMsgGCToClientActiveGuildContractsUpdated_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int event_id = 2;
} // namespace CMsgGCToClientActiveGuildContractsUpdated_fields

namespace CMsgGCToClientAggregateMetricsBackoff_fields {
    inline constexpr int upload_rate_modifier = 1;
} // namespace CMsgGCToClientAggregateMetricsBackoff_fields

namespace CMsgGCToClientApplyRemoteConVars_fields {
    inline constexpr int msg = 1;
} // namespace CMsgGCToClientApplyRemoteConVars_fields

namespace CMsgGCToClientArcanaVotesUpdate_fields {
    inline constexpr int event_id = 1;
    inline constexpr int arcana_votes = 2;
} // namespace CMsgGCToClientArcanaVotesUpdate_fields

namespace CMsgGCToClientBattlePassRollupListRequest_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgGCToClientBattlePassRollupListRequest_fields

namespace CMsgGCToClientBattlePassRollupListResponse_fields {
    inline constexpr int event_id = 1;
    inline constexpr int level = 2;
} // namespace CMsgGCToClientBattlePassRollupListResponse_fields

namespace CMsgGCToClientBattlePassRollupRequest_fields {
    inline constexpr int event_id = 1;
    inline constexpr int account_id = 2;
} // namespace CMsgGCToClientBattlePassRollupRequest_fields

namespace CMsgGCToClientBattlePassRollupResponse_fields {
    inline constexpr int event_ti6 = 1;
    inline constexpr int event_fall2016 = 2;
    inline constexpr int event_winter2017 = 3;
    inline constexpr int event_ti7 = 4;
    inline constexpr int event_ti8 = 5;
    inline constexpr int event_ti9 = 6;
    inline constexpr int event_ti10 = 7;
} // namespace CMsgGCToClientBattlePassRollupResponse_fields

namespace CMsgGCToClientBattlePassRollup_Fall2016_fields {
    inline constexpr int name = 1;
    inline constexpr int onestar = 2;
    inline constexpr int twostar = 3;
    inline constexpr int threestar = 4;
    inline constexpr int total = 5;
} // namespace CMsgGCToClientBattlePassRollup_Fall2016_fields

namespace CMsgGCToClientBattlePassRollup_International2016_fields {
    inline constexpr int name = 1;
    inline constexpr int onestar = 2;
    inline constexpr int twostar = 3;
    inline constexpr int threestar = 4;
    inline constexpr int total = 5;
} // namespace CMsgGCToClientBattlePassRollup_International2016_fields

namespace CMsgGCToClientBattlePassRollup_TI10_fields {
    inline constexpr int battle_pass_level = 1;
} // namespace CMsgGCToClientBattlePassRollup_TI10_fields

namespace CMsgGCToClientBattlePassRollup_TI7_fields {
    inline constexpr int name = 1;
    inline constexpr int onestar = 2;
    inline constexpr int twostar = 3;
    inline constexpr int threestar = 4;
    inline constexpr int total = 5;
} // namespace CMsgGCToClientBattlePassRollup_TI7_fields

namespace CMsgGCToClientBattlePassRollup_TI8_fields {
    inline constexpr int rooms_cleared = 1;
    inline constexpr int carry_completed = 2;
    inline constexpr int support_completed = 3;
    inline constexpr int utility_completed = 4;
} // namespace CMsgGCToClientBattlePassRollup_TI8_fields

namespace CMsgGCToClientBattlePassRollup_TI9_fields {
    inline constexpr int battle_pass_level = 1;
} // namespace CMsgGCToClientBattlePassRollup_TI9_fields

namespace CMsgGCToClientBattlePassRollup_Winter2017_fields {
    inline constexpr int name = 1;
    inline constexpr int onestar = 2;
    inline constexpr int twostar = 3;
    inline constexpr int threestar = 4;
    inline constexpr int total = 5;
} // namespace CMsgGCToClientBattlePassRollup_Winter2017_fields

namespace CMsgGCToClientBingoUserDataUpdated_fields {
    inline constexpr int league_id = 1;
    inline constexpr int user_data = 2;
} // namespace CMsgGCToClientBingoUserDataUpdated_fields

namespace CMsgGCToClientCandyShopUserDataUpdated_fields {
    inline constexpr int candy_shop_id = 1;
    inline constexpr int user_data = 2;
} // namespace CMsgGCToClientCandyShopUserDataUpdated_fields

namespace CMsgGCToClientCavernCrawlMapPathCompleted_fields {
    inline constexpr int path_id_completed = 1;
    inline constexpr int received_ultra_rare_reward = 2;
    inline constexpr int half_completed = 3;
} // namespace CMsgGCToClientCavernCrawlMapPathCompleted_fields

namespace CMsgGCToClientCavernCrawlMapUpdated_fields {
    inline constexpr int event_id = 1;
} // namespace CMsgGCToClientCavernCrawlMapUpdated_fields

namespace CMsgGCToClientCoachTeammateRatingsChanged_fields {
    inline constexpr int coach_match = 1;
} // namespace CMsgGCToClientCoachTeammateRatingsChanged_fields

namespace CMsgGCToClientCommendNotification_fields {
    inline constexpr int commender_account_id = 1;
    inline constexpr int commender_name = 2;
    inline constexpr int flags = 3;
    inline constexpr int commender_hero_id = 4;
} // namespace CMsgGCToClientCommendNotification_fields

namespace CMsgGCToClientCraftworksUserDataUpdated_fields {
    inline constexpr int craftworks_id = 1;
    inline constexpr int user_data = 2;
} // namespace CMsgGCToClientCraftworksUserDataUpdated_fields

namespace CMsgGCToClientCurrencyPricePoints_fields {
    inline constexpr int currency_id = 1;
    inline constexpr int currency_price = 2;
} // namespace CMsgGCToClientCurrencyPricePoints_fields

namespace CMsgGCToClientCustomGamesFriendsPlayedResponse_fields {
    inline constexpr int custom_game_id = 1;
    inline constexpr int account_ids = 2;
} // namespace CMsgGCToClientCustomGamesFriendsPlayedResponse_fields

namespace CMsgGCToClientEmoticonData_fields {
    inline constexpr int emoticon_access = 1;
} // namespace CMsgGCToClientEmoticonData_fields

namespace CMsgGCToClientEventPointsUpdated_fields {
    inline constexpr int event_id = 1;
    inline constexpr int event_points = 2;
    inline constexpr int audit_action = 3;
} // namespace CMsgGCToClientEventPointsUpdated_fields

namespace CMsgGCToClientFantasyCraftingDataUpdated_fields {
    inline constexpr int fantasy_league = 1;
    inline constexpr int user_data = 2;
    inline constexpr int tablet_data = 4;
} // namespace CMsgGCToClientFantasyCraftingDataUpdated_fields

namespace CMsgGCToClientFightingGameChallenge_fields {
    inline constexpr int challenger_account_id = 1;
} // namespace CMsgGCToClientFightingGameChallenge_fields

namespace CMsgGCToClientFightingGameChallengeCanceled_fields {
    inline constexpr int challenger_account_id = 1;
    inline constexpr int responder_account_id = 2;
} // namespace CMsgGCToClientFightingGameChallengeCanceled_fields

namespace CMsgGCToClientFightingGameStartMatch_fields {
    inline constexpr int challenger_account_id = 1;
    inline constexpr int responder_account_id = 2;
} // namespace CMsgGCToClientFightingGameStartMatch_fields

namespace CMsgGCToClientFindTopSourceTVGamesResponse_fields {
    inline constexpr int search_key = 1;
    inline constexpr int league_id = 2;
    inline constexpr int hero_id = 3;
    inline constexpr int start_game = 4;
    inline constexpr int num_games = 5;
    inline constexpr int game_list_index = 6;
    inline constexpr int game_list = 7;
    inline constexpr int specific_games = 8;
    inline constexpr int bot_game = 9;
} // namespace CMsgGCToClientFindTopSourceTVGamesResponse_fields

namespace CMsgGCToClientFriendsPlayedCustomGameResponse_fields {
    inline constexpr int custom_game_id = 1;
    inline constexpr int account_ids = 2;
} // namespace CMsgGCToClientFriendsPlayedCustomGameResponse_fields

namespace CMsgGCToClientGuildDataUpdated_fields {
    inline constexpr int guild_data = 1;
    inline constexpr int update_flags = 2;
} // namespace CMsgGCToClientGuildDataUpdated_fields

namespace CMsgGCToClientGuildFeedUpdated_fields {
    inline constexpr int guild_id = 1;
} // namespace CMsgGCToClientGuildFeedUpdated_fields

namespace CMsgGCToClientGuildMembersDataUpdated_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int members_data = 2;
} // namespace CMsgGCToClientGuildMembersDataUpdated_fields

namespace CMsgGCToClientGuildMembershipUpdated_fields {
    inline constexpr int guild_memberships = 1;
} // namespace CMsgGCToClientGuildMembershipUpdated_fields

namespace CMsgGCToClientGuildUnderDraftGoldUpdated_fields {
    inline constexpr int event_id = 1;
} // namespace CMsgGCToClientGuildUnderDraftGoldUpdated_fields

namespace CMsgGCToClientHeroStatueCreateResult_fields {
    inline constexpr int resulting_item_id = 1;
} // namespace CMsgGCToClientHeroStatueCreateResult_fields

namespace CMsgGCToClientInFlightChargesUpdated_fields {
    inline constexpr int item_def = 1;
    inline constexpr int charges_in_flight = 2;
} // namespace CMsgGCToClientInFlightChargesUpdated_fields

namespace CMsgGCToClientInviteToDemoMode_fields {
    inline constexpr int server_id = 1;
    inline constexpr int from_player = 2;
    inline constexpr int party_invite = 3;
} // namespace CMsgGCToClientInviteToDemoMode_fields

namespace CMsgGCToClientItemBattlerUserDataUpdated_fields {
    inline constexpr int world_data = 1;
} // namespace CMsgGCToClientItemBattlerUserDataUpdated_fields

namespace CMsgGCToClientMatchGroupsVersion_fields {
    inline constexpr int matchgroups_version = 1;
} // namespace CMsgGCToClientMatchGroupsVersion_fields

namespace CMsgGCToClientMatchSignedOut_fields {
    inline constexpr int match_id = 1;
} // namespace CMsgGCToClientMatchSignedOut_fields

namespace CMsgGCToClientMonsterHunterUserDataUpdated_fields {
    inline constexpr int user_data = 1;
} // namespace CMsgGCToClientMonsterHunterUserDataUpdated_fields

namespace CMsgGCToClientOverwatchCasesAvailable_fields {
    inline constexpr int expire_time = 1;
} // namespace CMsgGCToClientOverwatchCasesAvailable_fields

namespace CMsgGCToClientOverworldUserDataUpdated_fields {
    inline constexpr int overworld_id = 1;
    inline constexpr int user_data = 2;
} // namespace CMsgGCToClientOverworldUserDataUpdated_fields

namespace CMsgGCToClientPartyBeaconUpdate_fields {
    inline constexpr int beacon_added = 1;
    inline constexpr int beacon_type = 2;
    inline constexpr int account_id = 3;
} // namespace CMsgGCToClientPartyBeaconUpdate_fields

namespace CMsgGCToClientPartySearchInvite_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgGCToClientPartySearchInvite_fields

namespace CMsgGCToClientPartySearchInvites_fields {
    inline constexpr int invites = 1;
} // namespace CMsgGCToClientPartySearchInvites_fields

namespace CMsgGCToClientPeriodicResourceUpdated_fields {
    inline constexpr int periodic_resource_key = 1;
    inline constexpr int periodic_resource_value = 2;
} // namespace CMsgGCToClientPeriodicResourceUpdated_fields

namespace CMsgGCToClientPlayerBeaconState_fields {
    inline constexpr int num_active_beacons = 1;
} // namespace CMsgGCToClientPlayerBeaconState_fields

namespace CMsgGCToClientPlayerStatsResponse_fields {
    inline constexpr int account_id = 1;
    inline constexpr int player_stats = 2;
    inline constexpr int match_count = 3;
    inline constexpr int mean_gpm = 4;
    inline constexpr int mean_xppm = 5;
    inline constexpr int mean_lasthits = 6;
    inline constexpr int rampages = 7;
    inline constexpr int triple_kills = 8;
    inline constexpr int first_blood_claimed = 9;
    inline constexpr int first_blood_given = 10;
    inline constexpr int couriers_killed = 11;
    inline constexpr int aegises_snatched = 12;
    inline constexpr int cheeses_eaten = 13;
    inline constexpr int creeps_stacked = 14;
    inline constexpr int fight_score = 15;
    inline constexpr int farm_score = 16;
    inline constexpr int support_score = 17;
    inline constexpr int push_score = 18;
    inline constexpr int versatility_score = 19;
    inline constexpr int mean_networth = 20;
    inline constexpr int mean_damage = 21;
    inline constexpr int mean_heals = 22;
    inline constexpr int rapiers_purchased = 23;
} // namespace CMsgGCToClientPlayerStatsResponse_fields

namespace CMsgGCToClientPlaytestStatus_fields {
    inline constexpr int active = 1;
} // namespace CMsgGCToClientPlaytestStatus_fields

namespace CMsgGCToClientPollConvarRequest_fields {
    inline constexpr int convar_name = 1;
    inline constexpr int poll_id = 2;
} // namespace CMsgGCToClientPollConvarRequest_fields

namespace CMsgGCToClientPollConvarResponse_fields {
    inline constexpr int poll_id = 1;
    inline constexpr int convar_value = 2;
} // namespace CMsgGCToClientPollConvarResponse_fields

namespace CMsgGCToClientPollFileRequest_fields {
    inline constexpr int file_name = 1;
    inline constexpr int client_version = 2;
    inline constexpr int poll_id = 3;
} // namespace CMsgGCToClientPollFileRequest_fields

namespace CMsgGCToClientPollFileResponse_fields {
    inline constexpr int poll_id = 1;
    inline constexpr int file_size = 2;
    inline constexpr int file_crc = 3;
} // namespace CMsgGCToClientPollFileResponse_fields

namespace CMsgGCToClientPrivateCoachingSessionUpdated_fields {
    inline constexpr int coaching_session = 1;
} // namespace CMsgGCToClientPrivateCoachingSessionUpdated_fields

namespace CMsgGCToClientQuestProgressUpdated_fields {
    inline constexpr int challenge_id = 1;
    inline constexpr int time_completed = 2;
    inline constexpr int attempts = 3;
    inline constexpr int hero_id = 4;
    inline constexpr int template_id = 5;
    inline constexpr int quest_rank = 6;
    inline constexpr int max_quest_rank = 7;
} // namespace CMsgGCToClientQuestProgressUpdated_fields

namespace CMsgGCToClientRankUpdate_fields {
    inline constexpr int rank_type = 1;
    inline constexpr int rank_info = 2;
} // namespace CMsgGCToClientRankUpdate_fields

namespace CMsgGCToClientRequestLaneSelectionResponse_fields {
    inline constexpr int lane_selection_flags = 1;
    inline constexpr int high_priority_disabled = 2;
} // namespace CMsgGCToClientRequestLaneSelectionResponse_fields

namespace CMsgGCToClientRoadToTIQuestDataUpdated_fields {
    inline constexpr int event_id = 1;
    inline constexpr int quest_data = 2;
} // namespace CMsgGCToClientRoadToTIQuestDataUpdated_fields

namespace CMsgGCToClientSocialFeedPostCommentResponse_fields {
    inline constexpr int success = 1;
} // namespace CMsgGCToClientSocialFeedPostCommentResponse_fields

namespace CMsgGCToClientSocialFeedPostMessageResponse_fields {
    inline constexpr int success = 1;
} // namespace CMsgGCToClientSocialFeedPostMessageResponse_fields

namespace CMsgGCToClientSteamDatagramTicket_fields {
    inline constexpr int legacy_time_expiry = 1;
    inline constexpr int legacy_authorized_steam_id = 2;
    inline constexpr int legacy_authorized_public_ip = 3;
    inline constexpr int legacy_gameserver_steam_id = 4;
    inline constexpr int legacy_gameserver_net_id = 5;
    inline constexpr int legacy_signature = 6;
    inline constexpr int legacy_app_id = 7;
    inline constexpr int legacy_extra_fields = 8;
    inline constexpr int serialized_ticket = 16;
} // namespace CMsgGCToClientSteamDatagramTicket_fields

namespace CMsgGCToClientStoreTransactionCompleted_fields {
    inline constexpr int txn_id = 1;
    inline constexpr int item_ids = 2;
} // namespace CMsgGCToClientStoreTransactionCompleted_fields

namespace CMsgGCToClientTopFriendMatchesResponse_fields {
    inline constexpr int matches = 1;
} // namespace CMsgGCToClientTopFriendMatchesResponse_fields

namespace CMsgGCToClientTopLeagueMatchesResponse_fields {
    inline constexpr int matches = 2;
} // namespace CMsgGCToClientTopLeagueMatchesResponse_fields

namespace CMsgGCToClientTopWeekendTourneyGames_fields {
    inline constexpr int live_games = 1;
} // namespace CMsgGCToClientTopWeekendTourneyGames_fields

namespace CMsgGCToClientTournamentItemDrop_fields {
    inline constexpr int item_def = 1;
    inline constexpr int event_type = 2;
} // namespace CMsgGCToClientTournamentItemDrop_fields

namespace CMsgGCToClientTrophyAwarded_fields {
    inline constexpr int trophy_id = 1;
    inline constexpr int trophy_score = 2;
    inline constexpr int trophy_old_score = 3;
    inline constexpr int last_updated = 4;
} // namespace CMsgGCToClientTrophyAwarded_fields

namespace CMsgGCToClientVerifyFavoritePlayersResponse_fields {
    inline constexpr int player = 1;
    inline constexpr int is_favorite = 2;
} // namespace CMsgGCToClientVerifyFavoritePlayersResponse_fields

namespace CMsgGCToClientWageringResponse_fields {
    inline constexpr int coins_remaining = 1;
    inline constexpr int total_points_won = 2;
    inline constexpr int total_points_wagered = 3;
    inline constexpr int total_points_tipped = 4;
    inline constexpr int success_rate = 5;
    inline constexpr int total_games_wagered = 6;
    inline constexpr int coins_max = 7;
    inline constexpr int rank_wagers_remaining = 8;
    inline constexpr int rank_wagers_max = 9;
    inline constexpr int prediction_tokens_remaining = 10;
    inline constexpr int prediction_tokens_max = 11;
    inline constexpr int bounties_remaining = 12;
    inline constexpr int bounties_max = 13;
} // namespace CMsgGCToClientWageringResponse_fields

namespace CMsgGCToClientWageringUpdate_fields {
    inline constexpr int event_id = 1;
    inline constexpr int wagering_info = 2;
} // namespace CMsgGCToClientWageringUpdate_fields

namespace CMsgGCToGCAddSubscriptionTime_fields {
    inline constexpr int account_id = 1;
    inline constexpr int matching_subscription_def_indexes = 2;
    inline constexpr int additional_seconds = 3;
} // namespace CMsgGCToGCAddSubscriptionTime_fields

namespace CMsgGCToGCBannedWordListUpdated_fields {
    inline constexpr int group_id = 1;
} // namespace CMsgGCToGCBannedWordListUpdated_fields

namespace CMsgGCToGCBetaDeleteItems_fields {
    inline constexpr int account_id = 1;
    inline constexpr int item_ids = 2;
    inline constexpr int item_defs = 3;
} // namespace CMsgGCToGCBetaDeleteItems_fields

namespace CMsgGCToGCBroadcastConsoleCommand_fields {
    inline constexpr int con_command = 1;
    inline constexpr int report_output = 2;
    inline constexpr int sending_gc = 3;
    inline constexpr int output_initiator = 4;
    inline constexpr int sender_source = 5;
} // namespace CMsgGCToGCBroadcastConsoleCommand_fields

namespace CMsgGCToGCBroadcastMessageFromSub_fields {
    inline constexpr int msg_id = 1;
    inline constexpr int serialized_msg = 2;
    inline constexpr int account_id_list = 3;
    inline constexpr int steam_id_list = 4;
} // namespace CMsgGCToGCBroadcastMessageFromSub_fields

namespace CMsgGCToGCCanUseDropRateBonus_fields {
    inline constexpr int account_id = 1;
    inline constexpr int drop_rate_bonus = 2;
    inline constexpr int booster_type = 3;
    inline constexpr int exclusive_item_def = 4;
    inline constexpr int allow_equal_rate = 5;
} // namespace CMsgGCToGCCanUseDropRateBonus_fields

namespace CMsgGCToGCClientServerVersionsUpdated_fields {
    inline constexpr int client_min_allowed_version = 1;
    inline constexpr int client_active_version = 2;
    inline constexpr int server_active_version = 3;
    inline constexpr int server_deployed_version = 4;
    inline constexpr int what_changed = 5;
} // namespace CMsgGCToGCClientServerVersionsUpdated_fields

namespace CMsgGCToGCCompendiumInGamePredictionResults_fields {
    inline constexpr int results = 1;
} // namespace CMsgGCToGCCompendiumInGamePredictionResults_fields

namespace CMsgGCToGCConsoleOutput_fields {
    inline constexpr int text = 1;
    inline constexpr int spew_level = 2;
} // namespace CMsgGCToGCConsoleOutput_fields

namespace CMsgGCToGCDirtySDOCache_fields {
    inline constexpr int sdo_type = 1;
    inline constexpr int key_uint64 = 2;
} // namespace CMsgGCToGCDirtySDOCache_fields

namespace CMsgGCToGCFlushSteamInventoryCache_fields {
    inline constexpr int steamid = 1;
    inline constexpr int contextid = 2;
} // namespace CMsgGCToGCFlushSteamInventoryCache_fields

namespace CMsgGCToGCForwardAccountDetails_fields {
    inline constexpr int steamid = 1;
    inline constexpr int account_details = 2;
    inline constexpr int age_seconds = 3;
} // namespace CMsgGCToGCForwardAccountDetails_fields

namespace CMsgGCToGCGetInfuxIntervalStatsResponse_fields {
    inline constexpr int stat_ids = 1;
    inline constexpr int stat_total = 2;
    inline constexpr int stat_samples = 3;
    inline constexpr int stat_max = 4;
    inline constexpr int sample_duration_ms = 5;
} // namespace CMsgGCToGCGetInfuxIntervalStatsResponse_fields

namespace CMsgGCToGCGetUserServerMembers_fields {
    inline constexpr int account_id = 1;
    inline constexpr int max_spectators = 2;
} // namespace CMsgGCToGCGetUserServerMembers_fields

namespace CMsgGCToGCGetUserServerMembersResponse_fields {
    inline constexpr int member_account_id = 1;
} // namespace CMsgGCToGCGetUserServerMembersResponse_fields

namespace CMsgGCToGCGetUserSessionServer_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgGCToGCGetUserSessionServer_fields

namespace CMsgGCToGCGetUserSessionServerResponse_fields {
    inline constexpr int server_steam_id = 1;
    inline constexpr int is_online = 2;
} // namespace CMsgGCToGCGetUserSessionServerResponse_fields

namespace CMsgGCToGCGrantAccountRolledItems_fields {
    inline constexpr int name = 1;
    inline constexpr int value_uint32 = 2;
    inline constexpr int value_float = 3;
    inline constexpr int value_string = 4;
} // namespace CMsgGCToGCGrantAccountRolledItems_fields

namespace CMsgGCToGCGrantSelfMadeItemToAccount_fields {
    inline constexpr int item_def_index = 1;
    inline constexpr int accountid = 2;
} // namespace CMsgGCToGCGrantSelfMadeItemToAccount_fields

namespace CMsgGCToGCInternalTestMsg_fields {
    inline constexpr int sending_gc = 1;
    inline constexpr int sender_id = 2;
    inline constexpr int context = 3;
    inline constexpr int message_id = 4;
    inline constexpr int message_body = 5;
    inline constexpr int job_id_source = 6;
    inline constexpr int job_id_target = 7;
} // namespace CMsgGCToGCInternalTestMsg_fields

namespace CMsgGCToGCLeaguePredictions_fields {
    inline constexpr int league_id = 1;
} // namespace CMsgGCToGCLeaguePredictions_fields

namespace CMsgGCToGCLoadSessionSOCache_fields {
    inline constexpr int account_id = 1;
    inline constexpr int forward_account_details = 2;
} // namespace CMsgGCToGCLoadSessionSOCache_fields

namespace CMsgGCToGCMasterBroadcastMessage_fields {
    inline constexpr int users_per_second = 1;
    inline constexpr int send_to_users = 2;
    inline constexpr int send_to_servers = 3;
    inline constexpr int msg_id = 4;
    inline constexpr int msg_data = 5;
    inline constexpr int trusted_servers_only = 6;
} // namespace CMsgGCToGCMasterBroadcastMessage_fields

namespace CMsgGCToGCMasterDestroyCache_fields {
    inline constexpr int soid_type = 1;
    inline constexpr int soid_id = 2;
} // namespace CMsgGCToGCMasterDestroyCache_fields

namespace CMsgGCToGCMasterSubscribeToCache_fields {
    inline constexpr int soid_type = 1;
    inline constexpr int soid_id = 2;
    inline constexpr int account_ids = 3;
    inline constexpr int steam_ids = 4;
} // namespace CMsgGCToGCMasterSubscribeToCache_fields

namespace CMsgGCToGCMasterSubscribeToCacheAsync_fields {
    inline constexpr int subscribe_msg = 1;
} // namespace CMsgGCToGCMasterSubscribeToCacheAsync_fields

namespace CMsgGCToGCMasterUnsubscribeFromCache_fields {
    inline constexpr int soid_type = 1;
    inline constexpr int soid_id = 2;
    inline constexpr int account_ids = 3;
    inline constexpr int steam_ids = 4;
} // namespace CMsgGCToGCMasterUnsubscribeFromCache_fields

namespace CMsgGCToGCPerformManualOp_fields {
    inline constexpr int op_id = 1;
    inline constexpr int group_code = 2;
} // namespace CMsgGCToGCPerformManualOp_fields

namespace CMsgGCToGCPerformManualOpCompleted_fields {
    inline constexpr int success = 1;
    inline constexpr int source_gc = 2;
} // namespace CMsgGCToGCPerformManualOpCompleted_fields

namespace CMsgGCToGCRefreshSOCache_fields {
    inline constexpr int account_id = 1;
    inline constexpr int reload = 2;
} // namespace CMsgGCToGCRefreshSOCache_fields

namespace CMsgGCToGCSOCacheSubscribe_fields {
    inline constexpr int service_id = 1;
    inline constexpr int version = 2;
} // namespace CMsgGCToGCSOCacheSubscribe_fields

namespace CMsgGCToGCSOCacheUnsubscribe_fields {
    inline constexpr int subscriber = 1;
    inline constexpr int unsubscribe_from_id = 2;
    inline constexpr int unsubscribe_from_type = 3;
} // namespace CMsgGCToGCSOCacheUnsubscribe_fields

namespace CMsgGCToGCSelfPing_fields {
    inline constexpr int sample_id = 1;
} // namespace CMsgGCToGCSelfPing_fields

namespace CMsgGCToGCStoreProcessCDKeyTransaction_fields {
    inline constexpr int order = 1;
    inline constexpr int reason_code = 2;
    inline constexpr int partner = 3;
} // namespace CMsgGCToGCStoreProcessCDKeyTransaction_fields

namespace CMsgGCToGCStoreProcessCDKeyTransactionResponse_fields {
    inline constexpr int success = 1;
} // namespace CMsgGCToGCStoreProcessCDKeyTransactionResponse_fields

namespace CMsgGCToGCStoreProcessSettlement_fields {
    inline constexpr int order = 1;
} // namespace CMsgGCToGCStoreProcessSettlement_fields

namespace CMsgGCToGCStoreProcessSettlementResponse_fields {
    inline constexpr int success = 1;
} // namespace CMsgGCToGCStoreProcessSettlementResponse_fields

namespace CMsgGCToGCSubGCStarting_fields {
    inline constexpr int dir_index = 1;
} // namespace CMsgGCToGCSubGCStarting_fields

namespace CMsgGCToGCUniverseStartup_fields {
    inline constexpr int is_initial_startup = 1;
} // namespace CMsgGCToGCUniverseStartup_fields

namespace CMsgGCToGCUniverseStartupResponse_fields {
    inline constexpr int eresult = 1;
} // namespace CMsgGCToGCUniverseStartupResponse_fields

namespace CMsgGCToGCUnlockCrate_fields {
    inline constexpr int account_id = 1;
    inline constexpr int crate_item_id = 2;
    inline constexpr int key_item_id = 3;
} // namespace CMsgGCToGCUnlockCrate_fields

namespace CMsgGCToGCUpdateSQLKeyValue_fields {
    inline constexpr int key_name = 1;
} // namespace CMsgGCToGCUpdateSQLKeyValue_fields

namespace CMsgGCToGCUpdateSessionStats_fields {
    inline constexpr int user_sessions = 1;
    inline constexpr int server_sessions = 2;
    inline constexpr int in_logon_surge = 3;
} // namespace CMsgGCToGCUpdateSessionStats_fields

namespace CMsgGCToGCUpdateSubscriptionItems_fields {
    inline constexpr int account_id = 1;
    inline constexpr int always_notify = 2;
} // namespace CMsgGCToGCUpdateSubscriptionItems_fields

namespace CMsgGCToGCUpdateWelcomeMsg_fields {
    inline constexpr int server = 1;
    inline constexpr int new_msg = 2;
    inline constexpr int broadcast = 3;
} // namespace CMsgGCToGCUpdateWelcomeMsg_fields

namespace CMsgGCToRelayConnect_fields {
    inline constexpr int source_tv_public_addr = 1;
    inline constexpr int source_tv_private_addr = 2;
    inline constexpr int source_tv_port = 3;
    inline constexpr int game_server_steam_id = 4;
    inline constexpr int parent_count = 5;
    inline constexpr int tv_unique_secret_code = 6;
    inline constexpr int source_tv_steamid = 7;
} // namespace CMsgGCToRelayConnect_fields

namespace CMsgGCToServerApplyRemoteConVars_fields {
    inline constexpr int msg = 1;
} // namespace CMsgGCToServerApplyRemoteConVars_fields

namespace CMsgGCToServerCheerConfig_fields {
    inline constexpr int cheer_config = 1;
} // namespace CMsgGCToServerCheerConfig_fields

namespace CMsgGCToServerCheerData_fields {
    inline constexpr int cheer_type = 1;
    inline constexpr int cheer_count = 2;
} // namespace CMsgGCToServerCheerData_fields

namespace CMsgGCToServerCheerScalesOverride_fields {
    inline constexpr int scales = 1;
} // namespace CMsgGCToServerCheerScalesOverride_fields

namespace CMsgGCToServerEvaluateToxicChat_fields {
    inline constexpr int target_account_id = 1;
    inline constexpr int reporter_account_id = 2;
} // namespace CMsgGCToServerEvaluateToxicChat_fields

namespace CMsgGCToServerLobbyHeroBanRates_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int ban_count = 2;
    inline constexpr int pick_count = 3;
} // namespace CMsgGCToServerLobbyHeroBanRates_fields

namespace CMsgGCToServerPingRequest_fields {
    inline constexpr int request_id = 1;
    inline constexpr int request_time = 2;
} // namespace CMsgGCToServerPingRequest_fields

namespace CMsgGCToServerPingResponse_fields {
    inline constexpr int request_id = 1;
    inline constexpr int request_time = 2;
    inline constexpr int cluster = 3;
} // namespace CMsgGCToServerPingResponse_fields

namespace CMsgGCToServerRealtimeStatsStartStop_fields {
    inline constexpr int delayed = 1;
} // namespace CMsgGCToServerRealtimeStatsStartStop_fields

namespace CMsgGCToServerSteamLearnAccessTokensChanged_fields {
    inline constexpr int access_tokens = 1;
} // namespace CMsgGCToServerSteamLearnAccessTokensChanged_fields

namespace CMsgGCToServerSteamLearnUseHTTP_fields {
    inline constexpr int use_http = 1;
} // namespace CMsgGCToServerSteamLearnUseHTTP_fields

namespace CMsgGCToServerUpdateSteamBroadcasting_fields {
    inline constexpr int active = 1;
} // namespace CMsgGCToServerUpdateSteamBroadcasting_fields

namespace CMsgGCTopCustomGamesList_fields {
    inline constexpr int top_custom_games = 1;
    inline constexpr int game_of_the_day = 2;
} // namespace CMsgGCTopCustomGamesList_fields

namespace CMsgGCUpdateSubGCSessionInfo_fields {
    inline constexpr int steamid = 1;
    inline constexpr int ip = 2;
    inline constexpr int trusted = 3;
} // namespace CMsgGCUpdateSubGCSessionInfo_fields

namespace CMsgGCUseItemResponse_fields {
    inline constexpr int response = 1;
    inline constexpr int defindex = 2;
} // namespace CMsgGCUseItemResponse_fields

namespace CMsgGCWatchDownloadedReplay_fields {
    inline constexpr int match_id = 1;
    inline constexpr int watch_type = 2;
} // namespace CMsgGCWatchDownloadedReplay_fields

namespace CMsgGCtoGCAssociatedExploiterAccountInfo_fields {
    inline constexpr int account_id = 1;
    inline constexpr int num_matches_to_search = 2;
    inline constexpr int min_shared_match_count = 3;
    inline constexpr int num_additional_players = 4;
} // namespace CMsgGCtoGCAssociatedExploiterAccountInfo_fields

namespace CMsgGCtoGCAssociatedExploiterAccountInfoResponse_fields {
    inline constexpr int account_id = 1;
    inline constexpr int num_common_matches = 2;
    inline constexpr int earliest_common_match = 3;
    inline constexpr int latest_common_match = 4;
    inline constexpr int generation = 5;
    inline constexpr int persona = 6;
    inline constexpr int already_banned = 7;
} // namespace CMsgGCtoGCAssociatedExploiterAccountInfoResponse_fields

namespace CMsgGameDataAbilities_fields {
    inline constexpr int abilities = 1;
} // namespace CMsgGameDataAbilities_fields

namespace CMsgGameDataAbilityOrItem_fields {
    inline constexpr int id = 1;
    inline constexpr int name = 2;
    inline constexpr int name_loc = 5;
    inline constexpr int desc_loc = 6;
    inline constexpr int lore_loc = 7;
    inline constexpr int notes_loc = 8;
    inline constexpr int shard_loc = 9;
    inline constexpr int scepter_loc = 10;
    inline constexpr int facets_loc = 11;
    inline constexpr int type = 20;
    inline constexpr int behavior = 21;
    inline constexpr int target_team = 22;
    inline constexpr int target_type = 23;
    inline constexpr int flags = 24;
    inline constexpr int damage = 25;
    inline constexpr int immunity = 26;
    inline constexpr int dispellable = 27;
    inline constexpr int max_level = 28;
    inline constexpr int cast_ranges = 30;
    inline constexpr int cast_points = 31;
    inline constexpr int channel_times = 32;
    inline constexpr int cooldowns = 33;
    inline constexpr int durations = 34;
    inline constexpr int damages = 35;
    inline constexpr int mana_costs = 36;
    inline constexpr int gold_costs = 37;
    inline constexpr int health_costs = 38;
    inline constexpr int special_values = 40;
    inline constexpr int is_item = 50;
    inline constexpr int ability_has_scepter = 60;
    inline constexpr int ability_has_shard = 61;
    inline constexpr int ability_is_granted_by_scepter = 62;
    inline constexpr int ability_is_granted_by_shard = 63;
    inline constexpr int ability_is_innate = 64;
    inline constexpr int item_cost = 70;
    inline constexpr int item_initial_charges = 71;
    inline constexpr int item_neutral_tier = 72;
    inline constexpr int item_stock_max = 73;
    inline constexpr int item_stock_time = 74;
    inline constexpr int item_quality = 85;
} // namespace CMsgGameDataAbilityOrItem_fields

namespace CMsgGameDataAbilityOrItemList_fields {
    inline constexpr int abilities = 1;
} // namespace CMsgGameDataAbilityOrItemList_fields

namespace CMsgGameDataFacetAbilityBonus_fields {
    inline constexpr int name = 1;
    inline constexpr int values = 2;
    inline constexpr int operation = 3;
} // namespace CMsgGameDataFacetAbilityBonus_fields

namespace CMsgGameDataHero_fields {
    inline constexpr int color = 1;
    inline constexpr int title_loc = 2;
    inline constexpr int description_loc = 3;
    inline constexpr int name = 4;
    inline constexpr int icon = 5;
    inline constexpr int gradient_id = 6;
    inline constexpr int index = 7;
} // namespace CMsgGameDataHero_fields

namespace CMsgGameDataHeroList_fields {
    inline constexpr int id = 1;
    inline constexpr int name = 2;
    inline constexpr int name_loc = 3;
    inline constexpr int name_english_loc = 4;
    inline constexpr int primary_attr = 5;
    inline constexpr int complexity = 6;
} // namespace CMsgGameDataHeroList_fields

namespace CMsgGameDataHeroes_fields {
    inline constexpr int heroes = 1;
} // namespace CMsgGameDataHeroes_fields

namespace CMsgGameDataItemAbilityList_fields {
    inline constexpr int items = 1;
} // namespace CMsgGameDataItemAbilityList_fields

namespace CMsgGameDataItems_fields {
    inline constexpr int items = 1;
} // namespace CMsgGameDataItems_fields

namespace CMsgGameDataSpecialValueBonus_fields {
    inline constexpr int name = 1;
    inline constexpr int value = 2;
    inline constexpr int operation = 3;
} // namespace CMsgGameDataSpecialValueBonus_fields

namespace CMsgGameDataSpecialValues_fields {
    inline constexpr int name = 1;
    inline constexpr int values_float = 2;
    inline constexpr int is_percentage = 4;
    inline constexpr int heading_loc = 5;
    inline constexpr int bonuses = 6;
    inline constexpr int values_shard = 7;
    inline constexpr int values_scepter = 8;
    inline constexpr int facet_bonus = 9;
    inline constexpr int required_facet = 10;
} // namespace CMsgGameDataSpecialValues_fields

namespace CMsgGameMatchSignOutBanData_fields {
    inline constexpr int hero_bans = 1;
    inline constexpr int hero_ban_votes = 2;
} // namespace CMsgGameMatchSignOutBanData_fields

namespace CMsgGameMatchSignOutEventGameData_fields {
    inline constexpr int event_id = 1;
    inline constexpr int game_name = 2;
    inline constexpr int map_name = 3;
    inline constexpr int event_game_data = 4;
    inline constexpr int start_time = 5;
} // namespace CMsgGameMatchSignOutEventGameData_fields

namespace CMsgGameMatchSignOutPerfData_fields {
    inline constexpr int average_frame_time = 1;
    inline constexpr int max_frame_time = 2;
    inline constexpr int server_average_frame_time = 3;
    inline constexpr int server_max_frame_time = 4;
    inline constexpr int average_compute_time = 5;
    inline constexpr int max_compute_time = 6;
    inline constexpr int average_client_tick_time = 7;
    inline constexpr int max_client_tick_time = 8;
    inline constexpr int average_client_simulate_time = 9;
    inline constexpr int max_client_simulate_time = 10;
    inline constexpr int average_output_time = 11;
    inline constexpr int max_output_time = 12;
    inline constexpr int average_wait_for_rendering_to_complete_time = 13;
    inline constexpr int max_wait_for_rendering_to_complete_time = 14;
    inline constexpr int average_swap_time = 15;
    inline constexpr int max_swap_time = 16;
    inline constexpr int average_frame_update_time = 17;
    inline constexpr int max_frame_update_time = 18;
    inline constexpr int average_idle_time = 19;
    inline constexpr int max_idle_time = 20;
    inline constexpr int average_input_processing_time = 21;
    inline constexpr int max_input_processing_time = 22;
    inline constexpr int num_slow_frames = 23;
    inline constexpr int server_average_oversleep_frame_time = 24;
    inline constexpr int server_max_oversleep_frame_time = 25;
    inline constexpr int server_average_sleep_frame_time = 26;
    inline constexpr int server_max_sleep_frame_time = 27;
    inline constexpr int num_multitick_frames = 28;
    inline constexpr int average_missed_snapshot_rate = 29;
    inline constexpr int max_missed_snapshot_rate = 30;
} // namespace CMsgGameMatchSignOutPerfData_fields

namespace CMsgGameMatchSignOutPermissionRequest_fields {
    inline constexpr int server_version = 1;
    inline constexpr int local_attempt = 2;
    inline constexpr int total_attempt = 3;
    inline constexpr int seconds_waited = 4;
} // namespace CMsgGameMatchSignOutPermissionRequest_fields

namespace CMsgGameMatchSignOutPermissionResponse_fields {
    inline constexpr int permission_granted = 1;
    inline constexpr int abandon_signout = 2;
    inline constexpr int retry_delay_seconds = 3;
} // namespace CMsgGameMatchSignOutPermissionResponse_fields

namespace CMsgGameMatchSignoutResponse_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int avg_kills_x16 = 2;
    inline constexpr int avg_deaths_x16 = 3;
    inline constexpr int avg_assists_x16 = 4;
    inline constexpr int avg_gpm_x16 = 5;
    inline constexpr int avg_xpm_x16 = 6;
    inline constexpr int best_kills_x16 = 7;
    inline constexpr int best_assists_x16 = 8;
    inline constexpr int best_gpm_x16 = 9;
    inline constexpr int best_xpm_x16 = 10;
    inline constexpr int win_streak = 11;
    inline constexpr int best_win_streak = 12;
    inline constexpr int games_played = 13;
} // namespace CMsgGameMatchSignoutResponse_fields

namespace CMsgGameserverCrash_fields {
    inline constexpr int match_id = 1;
    inline constexpr int lobby_id = 2;
    inline constexpr int game_state = 3;
    inline constexpr int sentinel_save_time = 4;
    inline constexpr int custom_game_id = 11;
    inline constexpr int tournament_id = 12;
    inline constexpr int server_steam_id = 5;
    inline constexpr int server_public_ip_addr = 6;
    inline constexpr int server_port = 7;
    inline constexpr int server_cluster = 8;
    inline constexpr int pid = 9;
    inline constexpr int engine = 10;
} // namespace CMsgGameserverCrash_fields

namespace CMsgGenericResult_fields {
    inline constexpr int eresult = 1;
    inline constexpr int debug_message = 2;
} // namespace CMsgGenericResult_fields

namespace CMsgGetTeamAuditInformation_fields {
    inline constexpr int registration_period = 1;
    inline constexpr int account_id = 2;
    inline constexpr int action = 3;
    inline constexpr int timestamp = 4;
    inline constexpr int player_name = 5;
    inline constexpr int player_real_name = 6;
} // namespace CMsgGetTeamAuditInformation_fields

namespace CMsgGlobalHeroAverages_fields {
    inline constexpr int last_run = 1;
    inline constexpr int avg_gold_per_min = 3;
    inline constexpr int avg_xp_per_min = 4;
    inline constexpr int avg_kills = 5;
    inline constexpr int avg_deaths = 6;
    inline constexpr int avg_assists = 7;
    inline constexpr int avg_last_hits = 8;
    inline constexpr int avg_denies = 9;
    inline constexpr int avg_net_worth = 10;
} // namespace CMsgGlobalHeroAverages_fields

namespace CMsgGlobalMapStats_fields {
    inline constexpr int current = 1;
    inline constexpr int window_start = 2;
    inline constexpr int window_end = 3;
} // namespace CMsgGlobalMapStats_fields

namespace CMsgGuildActiveContracts_fields {
    inline constexpr int contracts_refreshed_timestamp = 1;
    inline constexpr int contracts = 2;
} // namespace CMsgGuildActiveContracts_fields

namespace CMsgGuildChallenge_fields {
    inline constexpr int challenge_instance_id = 1;
    inline constexpr int challenge_parameter = 2;
    inline constexpr int challenge_timestamp = 3;
    inline constexpr int challenge_progress = 4;
    inline constexpr int challenge_flags = 5;
} // namespace CMsgGuildChallenge_fields

namespace CMsgGuildContract_fields {
    inline constexpr int contract_id = 1;
    inline constexpr int challenge_instance_id = 2;
    inline constexpr int challenge_parameter = 3;
    inline constexpr int challenge_timestamp = 4;
    inline constexpr int assigned_account_id = 5;
    inline constexpr int contract_flags = 6;
} // namespace CMsgGuildContract_fields

namespace CMsgGuildContractSlot_fields {
    inline constexpr int contract = 1;
} // namespace CMsgGuildContractSlot_fields

namespace CMsgGuildData_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int guild_info = 2;
    inline constexpr int guild_roles = 3;
    inline constexpr int guild_members = 4;
    inline constexpr int guild_invites = 5;
} // namespace CMsgGuildData_fields

namespace CMsgGuildEventMember_fields {
    inline constexpr int account_id = 1;
    inline constexpr int guild_points_earned = 2;
} // namespace CMsgGuildEventMember_fields

namespace CMsgGuildFeedEvent_fields {
    inline constexpr int feed_event_id = 1;
    inline constexpr int timestamp = 2;
    inline constexpr int event_type = 3;
    inline constexpr int param_uint_1 = 4;
    inline constexpr int param_uint_2 = 5;
    inline constexpr int param_uint_3 = 6;
} // namespace CMsgGuildFeedEvent_fields

namespace CMsgGuildInfo_fields {
    inline constexpr int guild_name = 1;
    inline constexpr int guild_tag = 2;
    inline constexpr int created_timestamp = 3;
    inline constexpr int guild_language = 4;
    inline constexpr int guild_flags = 5;
    inline constexpr int guild_logo = 7;
    inline constexpr int guild_region = 8;
    inline constexpr int guild_chat_group_id = 9;
    inline constexpr int guild_description = 10;
    inline constexpr int default_chat_channel_id = 11;
    inline constexpr int guild_primary_color = 12;
    inline constexpr int guild_secondary_color = 13;
    inline constexpr int guild_pattern = 14;
    inline constexpr int guild_refresh_time_offset = 15;
    inline constexpr int guild_required_rank_tier = 16;
    inline constexpr int guild_motd_timestamp = 17;
    inline constexpr int guild_motd = 18;
} // namespace CMsgGuildInfo_fields

namespace CMsgGuildInvite_fields {
    inline constexpr int requester_account_id = 1;
    inline constexpr int target_account_id = 2;
    inline constexpr int timestamp_sent = 3;
} // namespace CMsgGuildInvite_fields

namespace CMsgGuildLeaderboardCombinedResponse_fields {
    inline constexpr int event_id = 1;
    inline constexpr int region = 2;
    inline constexpr int last_updated = 3;
    inline constexpr int guild_id = 4;
    inline constexpr int rank = 5;
    inline constexpr int current_percentile = 6;
    inline constexpr int weekly_percentile = 7;
    inline constexpr int points = 8;
} // namespace CMsgGuildLeaderboardCombinedResponse_fields

namespace CMsgGuildMember_fields {
    inline constexpr int member_account_id = 1;
    inline constexpr int member_role_id = 2;
    inline constexpr int member_joined_timestamp = 3;
    inline constexpr int member_last_active_timestamp = 4;
} // namespace CMsgGuildMember_fields

namespace CMsgGuildPersonaInfo_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int guild_tag = 2;
    inline constexpr int guild_flags = 3;
} // namespace CMsgGuildPersonaInfo_fields

namespace CMsgGuildRole_fields {
    inline constexpr int role_id = 1;
    inline constexpr int role_name = 2;
    inline constexpr int role_flags = 3;
    inline constexpr int role_order = 4;
} // namespace CMsgGuildRole_fields

namespace CMsgGuildSummary_fields {
    inline constexpr int event_id = 1;
    inline constexpr int guild_points = 2;
    inline constexpr int guild_rank = 3;
    inline constexpr int guild_weekly_rank = 4;
    inline constexpr int guild_weekly_percentile = 5;
    inline constexpr int guild_current_percentile = 6;
} // namespace CMsgGuildSummary_fields

namespace CMsgHeroAbilityStat_fields {
    inline constexpr int stat_type = 1;
    inline constexpr int int_value = 2;
    inline constexpr int float_value = 3;
} // namespace CMsgHeroAbilityStat_fields

namespace CMsgHeroGlobalDataAllHeroes_fields {
    inline constexpr int heroes = 1;
} // namespace CMsgHeroGlobalDataAllHeroes_fields

namespace CMsgHeroGlobalDataHeroesAlliesAndEnemies_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int win_rate = 2;
    inline constexpr int first_other_hero_id = 3;
    inline constexpr int ally_win_rate = 5;
    inline constexpr int enemy_win_rate = 6;
} // namespace CMsgHeroGlobalDataHeroesAlliesAndEnemies_fields

namespace CMsgHeroGlobalDataRequest_fields {
    inline constexpr int hero_id = 1;
} // namespace CMsgHeroGlobalDataRequest_fields

namespace CMsgHeroGlobalDataResponse_fields {
    inline constexpr int day = 1;
    inline constexpr int win_percent = 2;
    inline constexpr int pick_percent = 3;
    inline constexpr int ban_percent = 4;
} // namespace CMsgHeroGlobalDataResponse_fields

namespace CMsgHeroPlusInfo_fields {
    inline constexpr int flags = 1;
} // namespace CMsgHeroPlusInfo_fields

namespace CMsgHeroRoleAllRanksStats_fields {
    inline constexpr int start_timestamp = 1;
    inline constexpr int end_timestamp = 2;
    inline constexpr int rank_stats = 3;
} // namespace CMsgHeroRoleAllRanksStats_fields

namespace CMsgHeroRoleHeroStats_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int role_stats = 2;
} // namespace CMsgHeroRoleHeroStats_fields

namespace CMsgHeroRoleRankStats_fields {
    inline constexpr int rank_tier = 1;
    inline constexpr int hero_stats = 2;
} // namespace CMsgHeroRoleRankStats_fields

namespace CMsgHeroRoleStats_fields {
    inline constexpr int lane_selection_flags = 1;
    inline constexpr int match_count = 2;
    inline constexpr int win_count = 3;
} // namespace CMsgHeroRoleStats_fields

namespace CMsgHttpRequest_fields {
    inline constexpr int name = 1;
    inline constexpr int value = 2;
} // namespace CMsgHttpRequest_fields

namespace CMsgHttpResponse_fields {
    inline constexpr int name = 1;
    inline constexpr int value = 2;
} // namespace CMsgHttpResponse_fields

namespace CMsgIPCAddress_fields {
    inline constexpr int computer_guid = 1;
    inline constexpr int process_id = 2;
} // namespace CMsgIPCAddress_fields

namespace CMsgInferenceIterateBeamSearch_fields {
    inline constexpr int item = 1;
    inline constexpr int scale = 2;
} // namespace CMsgInferenceIterateBeamSearch_fields

namespace CMsgInitialQuestionnaireResponse_fields {
    inline constexpr int initial_skill = 1;
} // namespace CMsgInitialQuestionnaireResponse_fields

namespace CMsgInvitationCreated_fields {
    inline constexpr int group_id = 1;
    inline constexpr int steam_id = 2;
    inline constexpr int user_offline = 3;
} // namespace CMsgInvitationCreated_fields

namespace CMsgInviteToLobby_fields {
    inline constexpr int steam_id = 1;
    inline constexpr int client_version = 2;
} // namespace CMsgInviteToLobby_fields

namespace CMsgInviteToParty_fields {
    inline constexpr int steam_id = 1;
    inline constexpr int client_version = 2;
    inline constexpr int team_id = 3;
    inline constexpr int as_coach = 4;
    inline constexpr int ping_data = 5;
} // namespace CMsgInviteToParty_fields

namespace CMsgItemAcknowledged_fields {
    inline constexpr int account_id = 1;
    inline constexpr int inventory = 2;
    inline constexpr int def_index = 3;
    inline constexpr int quality = 4;
    inline constexpr int rarity = 5;
    inline constexpr int origin = 6;
} // namespace CMsgItemAcknowledged_fields

namespace CMsgItemAges_fields {
    inline constexpr int timestamp = 1;
    inline constexpr int max_item_id = 2;
} // namespace CMsgItemAges_fields

namespace CMsgItemBattlerEncounterData_fields {
    inline constexpr int is_shop = 1;
    inline constexpr int encounter_id = 2;
    inline constexpr int shop_items = 3;
} // namespace CMsgItemBattlerEncounterData_fields

namespace CMsgItemBattlerFightEvent_fields {
    inline constexpr int item_instance_id = 1;
    inline constexpr int item_target_instance_ids = 2;
    inline constexpr int tick = 3;
    inline constexpr int effect = 4;
    inline constexpr int value = 5;
    inline constexpr int critical = 6;
    inline constexpr int lifesteal_healing = 7;
} // namespace CMsgItemBattlerFightEvent_fields

namespace CMsgItemBattlerFightResult_fields {
    inline constexpr int win = 1;
    inline constexpr int events = 2;
    inline constexpr int error = 3;
} // namespace CMsgItemBattlerFightResult_fields

namespace CMsgItemBattlerGameData_fields {
    inline constexpr int seed = 1;
    inline constexpr int world_data = 2;
} // namespace CMsgItemBattlerGameData_fields

namespace CMsgItemBattlerGhostData_fields {
    inline constexpr int key = 1;
    inline constexpr int value = 2;
} // namespace CMsgItemBattlerGhostData_fields

namespace CMsgItemBattlerItem_fields {
    inline constexpr int item_definition_id = 1;
    inline constexpr int item_instance_id = 2;
    inline constexpr int item_container_id = 3;
    inline constexpr int position_x = 4;
    inline constexpr int position_y = 5;
    inline constexpr int permanent_modifiers = 6;
} // namespace CMsgItemBattlerItem_fields

namespace CMsgItemBattlerItemContainer_fields {
    inline constexpr int item_container_id = 1;
    inline constexpr int item_slot_ids = 2;
    inline constexpr int width = 3;
    inline constexpr int height = 4;
    inline constexpr int is_shop = 5;
} // namespace CMsgItemBattlerItemContainer_fields

namespace CMsgItemBattlerItemModifier_fields {
    inline constexpr int type = 1;
    inline constexpr int value = 2;
    inline constexpr int multiplicative = 3;
} // namespace CMsgItemBattlerItemModifier_fields

namespace CMsgItemBattlerPlayerData_fields {
    inline constexpr int account_id = 1;
    inline constexpr int hero_id = 2;
    inline constexpr int monster_id = 3;
    inline constexpr int board = 4;
    inline constexpr int wins = 5;
    inline constexpr int losses = 6;
    inline constexpr int prestige = 7;
    inline constexpr int level = 8;
    inline constexpr int experience = 9;
    inline constexpr int skills = 10;
    inline constexpr int income = 11;
    inline constexpr int gold = 12;
    inline constexpr int base_max_health = 13;
    inline constexpr int bonus_max_health = 14;
    inline constexpr int abilities = 15;
} // namespace CMsgItemBattlerPlayerData_fields

namespace CMsgItemBattlerPlayerInfo_fields {
    inline constexpr int account_id = 1;
    inline constexpr int rank = 2;
    inline constexpr int run_count = 3;
    inline constexpr int victory_count = 4;
    inline constexpr int concede_count = 5;
} // namespace CMsgItemBattlerPlayerInfo_fields

namespace CMsgItemBattlerWorldData_fields {
    inline constexpr int key = 1;
    inline constexpr int value = 2;
} // namespace CMsgItemBattlerWorldData_fields

namespace CMsgJoinableCustomGameModesRequest_fields {
    inline constexpr int server_region = 1;
} // namespace CMsgJoinableCustomGameModesRequest_fields

namespace CMsgJoinableCustomGameModesResponse_fields {
    inline constexpr int game_modes = 1;
} // namespace CMsgJoinableCustomGameModesResponse_fields

namespace CMsgJoinableCustomGameModesResponseEntry_fields {
    inline constexpr int custom_game_id = 1;
    inline constexpr int lobby_count = 2;
    inline constexpr int player_count = 3;
} // namespace CMsgJoinableCustomGameModesResponseEntry_fields

namespace CMsgJoinableCustomLobbiesRequest_fields {
    inline constexpr int server_region = 1;
    inline constexpr int custom_game_id = 2;
} // namespace CMsgJoinableCustomLobbiesRequest_fields

namespace CMsgJoinableCustomLobbiesResponse_fields {
    inline constexpr int lobbies = 1;
} // namespace CMsgJoinableCustomLobbiesResponse_fields

namespace CMsgJoinableCustomLobbiesResponseEntry_fields {
    inline constexpr int lobby_id = 1;
    inline constexpr int custom_game_id = 2;
    inline constexpr int lobby_name = 3;
    inline constexpr int member_count = 4;
    inline constexpr int leader_account_id = 5;
    inline constexpr int leader_name = 6;
    inline constexpr int custom_map_name = 7;
    inline constexpr int max_player_count = 8;
    inline constexpr int server_region = 9;
    inline constexpr int has_pass_key = 11;
    inline constexpr int lan_host_ping_location = 12;
    inline constexpr int lobby_creation_time = 13;
    inline constexpr int custom_game_timestamp = 14;
    inline constexpr int custom_game_crc = 15;
    inline constexpr int min_player_count = 16;
    inline constexpr int penalties_enabled = 17;
} // namespace CMsgJoinableCustomLobbiesResponseEntry_fields

namespace CMsgKickFromParty_fields {
    inline constexpr int steam_id = 1;
} // namespace CMsgKickFromParty_fields

namespace CMsgLANServerAvailable_fields {
    inline constexpr int lobby_id = 1;
    inline constexpr int nonce = 2;
} // namespace CMsgLANServerAvailable_fields

namespace CMsgLeagueAdminList_fields {
    inline constexpr int account_ids = 1;
} // namespace CMsgLeagueAdminList_fields

namespace CMsgLeagueWatchedGames_fields {
    inline constexpr int node_id = 1;
    inline constexpr int game = 2;
} // namespace CMsgLeagueWatchedGames_fields

namespace CMsgLeaverDetected_fields {
    inline constexpr int steam_id = 1;
    inline constexpr int leaver_status = 2;
    inline constexpr int leaver_state = 4;
    inline constexpr int server_cluster = 5;
    inline constexpr int disconnect_reason = 6;
    inline constexpr int poor_network_conditions = 7;
} // namespace CMsgLeaverDetected_fields

namespace CMsgLeaverDetectedResponse_fields {
    inline constexpr int result = 1;
} // namespace CMsgLeaverDetectedResponse_fields

namespace CMsgLeaverState_fields {
    inline constexpr int lobby_state = 1;
    inline constexpr int game_state = 2;
    inline constexpr int leaver_detected = 3;
    inline constexpr int first_blood_happened = 4;
    inline constexpr int discard_match_results = 5;
    inline constexpr int mass_disconnect = 6;
} // namespace CMsgLeaverState_fields

namespace CMsgLobbyAbilityDraftData_fields {
    inline constexpr int shuffle_draft_order = 1;
} // namespace CMsgLobbyAbilityDraftData_fields

namespace CMsgLobbyBattleCupVictoryList_fields {
    inline constexpr int winners = 1;
} // namespace CMsgLobbyBattleCupVictoryList_fields

namespace CMsgLobbyCoachFriendRequest_fields {
    inline constexpr int coach_account_id = 1;
    inline constexpr int player_account_id = 2;
    inline constexpr int request_state = 3;
} // namespace CMsgLobbyCoachFriendRequest_fields

namespace CMsgLobbyEventGameData_fields {
    inline constexpr int game_seed = 1;
    inline constexpr int event_window_start_time = 2;
} // namespace CMsgLobbyEventGameData_fields

namespace CMsgLobbyEventGameDetails_fields {
    inline constexpr int kv_data = 1;
} // namespace CMsgLobbyEventGameDetails_fields

namespace CMsgLobbyEventPoints_fields {
    inline constexpr int account_id = 1;
    inline constexpr int normal_points = 2;
    inline constexpr int premium_points = 3;
    inline constexpr int owned = 4;
    inline constexpr int event_level = 7;
    inline constexpr int active_effects_mask = 12;
    inline constexpr int wager_streak = 23;
    inline constexpr int event_game_custom_actions = 25;
    inline constexpr int tip_amount_index = 26;
    inline constexpr int active_event_season_id = 27;
    inline constexpr int teleport_fx_level = 28;
    inline constexpr int networked_event_actions = 30;
    inline constexpr int periodic_resources = 31;
    inline constexpr int extra_event_messages = 32;
} // namespace CMsgLobbyEventPoints_fields

namespace CMsgLobbyFeaturedGamemodeProgress_fields {
    inline constexpr int account_id = 1;
    inline constexpr int current_value = 2;
    inline constexpr int max_value = 3;
} // namespace CMsgLobbyFeaturedGamemodeProgress_fields

namespace CMsgLobbyInviteResponse_fields {
    inline constexpr int lobby_id = 1;
    inline constexpr int accept = 2;
    inline constexpr int client_version = 3;
    inline constexpr int custom_game_crc = 6;
    inline constexpr int custom_game_timestamp = 7;
} // namespace CMsgLobbyInviteResponse_fields

namespace CMsgLobbyList_fields {
    inline constexpr int server_region = 1;
    inline constexpr int game_mode = 2;
} // namespace CMsgLobbyList_fields

namespace CMsgLobbyListResponse_fields {
    inline constexpr int lobbies = 1;
} // namespace CMsgLobbyListResponse_fields

namespace CMsgLobbyOverworldFortuneList_fields {
    inline constexpr int account_id = 1;
    inline constexpr int fortune = 2;
} // namespace CMsgLobbyOverworldFortuneList_fields

namespace CMsgLobbyPlayerPlusSubscriptionData_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int hero_badge_xp = 2;
} // namespace CMsgLobbyPlayerPlusSubscriptionData_fields

namespace CMsgLobbyPlaytestDetails_fields {
    inline constexpr int json = 1;
} // namespace CMsgLobbyPlaytestDetails_fields

namespace CMsgLobbyRoadToTIMatchQuestData_fields {
    inline constexpr int quest_data = 1;
    inline constexpr int quest_period = 2;
    inline constexpr int quest_number = 3;
} // namespace CMsgLobbyRoadToTIMatchQuestData_fields

namespace CMsgLobbyScenarioSave_fields {
    inline constexpr int version = 1;
    inline constexpr int data = 2;
} // namespace CMsgLobbyScenarioSave_fields

namespace CMsgLocalServerFakeLobbyData_fields {
    inline constexpr int account_id = 1;
    inline constexpr int event_points = 2;
    inline constexpr int is_plus_subscriber = 3;
    inline constexpr int primary_event_id = 4;
    inline constexpr int favorite_team = 5;
    inline constexpr int favorite_team_quality = 6;
    inline constexpr int guild_info = 7;
    inline constexpr int teleport_fx_level = 8;
    inline constexpr int additional_data = 9;
} // namespace CMsgLocalServerFakeLobbyData_fields

namespace CMsgLocalServerGuildData_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int event_id = 2;
    inline constexpr int guild_points = 3;
    inline constexpr int guild_logo = 4;
    inline constexpr int guild_primary_color = 5;
    inline constexpr int guild_secondary_color = 6;
    inline constexpr int guild_pattern = 7;
    inline constexpr int guild_flags = 8;
    inline constexpr int guild_weekly_percentile = 9;
} // namespace CMsgLocalServerGuildData_fields

namespace CMsgLookupMultipleAccountNames_fields {
    inline constexpr int accountids = 1;
} // namespace CMsgLookupMultipleAccountNames_fields

namespace CMsgLookupMultipleAccountNamesResponse_fields {
    inline constexpr int accountid = 1;
    inline constexpr int persona = 2;
} // namespace CMsgLookupMultipleAccountNamesResponse_fields

namespace CMsgMapStatsSnapshot_fields {
    inline constexpr int timestamp = 1;
    inline constexpr int lotuses_gained = 2;
    inline constexpr int wisdom_runes_gained = 3;
    inline constexpr int roshan_kills_day = 4;
    inline constexpr int roshan_kills_night = 5;
    inline constexpr int portals_used = 6;
    inline constexpr int watchers_taken = 7;
    inline constexpr int tormentor_kills = 8;
    inline constexpr int outposts_captured = 9;
    inline constexpr int shield_runes_gained = 10;
} // namespace CMsgMapStatsSnapshot_fields

namespace CMsgMatchConsumableUsage_fields {
    inline constexpr int account_id = 1;
    inline constexpr int consumables_used = 2;
} // namespace CMsgMatchConsumableUsage_fields

namespace CMsgMatchDiretideCandy_fields {
    inline constexpr int amount = 1;
    inline constexpr int audit = 2;
} // namespace CMsgMatchDiretideCandy_fields

namespace CMsgMatchEventActionGrants_fields {
    inline constexpr int account_id = 1;
    inline constexpr int actions_granted = 3;
} // namespace CMsgMatchEventActionGrants_fields

namespace CMsgMatchMatchmakingStats_fields {
    inline constexpr int average_queue_time = 1;
    inline constexpr int maximum_queue_time = 2;
    inline constexpr int behavior_score_variance = 3;
} // namespace CMsgMatchMatchmakingStats_fields

namespace CMsgMatchTips_fields {
    inline constexpr int source_account_id = 1;
    inline constexpr int target_account_id = 2;
    inline constexpr int tip_amount = 3;
    inline constexpr int event_id = 4;
} // namespace CMsgMatchTips_fields

namespace CMsgMatchmakingMatchGroupInfo_fields {
    inline constexpr int players_searching = 1;
    inline constexpr int auto_region_select_ping_penalty = 2;
    inline constexpr int auto_region_select_ping_penalty_custom = 4;
    inline constexpr int status = 3;
} // namespace CMsgMatchmakingMatchGroupInfo_fields

namespace CMsgMonsterHunterCodexUpdateData_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int kill_count = 2;
} // namespace CMsgMonsterHunterCodexUpdateData_fields

namespace CMsgMonsterHunterHeroCodexEntry_fields {
    inline constexpr int stats = 1;
    inline constexpr int unlocked = 2;
} // namespace CMsgMonsterHunterHeroCodexEntry_fields

namespace CMsgMonsterHunterInvestigation_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int persona_id = 2;
    inline constexpr int match_rewards = 3;
    inline constexpr int hunt_rewards = 4;
    inline constexpr int success_state = 5;
} // namespace CMsgMonsterHunterInvestigation_fields

namespace CMsgMonsterHunterInvestigationGameState_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int persona_id = 2;
    inline constexpr int hunt_rewards = 3;
    inline constexpr int success_state = 4;
} // namespace CMsgMonsterHunterInvestigationGameState_fields

namespace CMsgMonsterHunterItemSet_fields {
    inline constexpr int econ_item_id = 1;
    inline constexpr int set_index = 2;
} // namespace CMsgMonsterHunterItemSet_fields

namespace CMsgMonsterHunterMatchRewards_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int materials = 2;
    inline constexpr int success = 3;
} // namespace CMsgMonsterHunterMatchRewards_fields

namespace CMsgMonsterHunterMaterialCount_fields {
    inline constexpr int material_id = 1;
    inline constexpr int material_count = 2;
} // namespace CMsgMonsterHunterMaterialCount_fields

namespace CMsgMonsterHunterMaterialQuantity_fields {
    inline constexpr int key = 1;
    inline constexpr int value = 2;
} // namespace CMsgMonsterHunterMaterialQuantity_fields

namespace CMsgMonsterHunterUserData_fields {
    inline constexpr int key = 1;
    inline constexpr int value = 2;
} // namespace CMsgMonsterHunterUserData_fields

namespace CMsgMoveWorldDecalsEvent_fields {
    inline constexpr int mins = 1;
    inline constexpr int maxs = 2;
    inline constexpr int offset = 3;
} // namespace CMsgMoveWorldDecalsEvent_fields

namespace CMsgNeutralItemStats_fields {
    inline constexpr int item_id = 1;
    inline constexpr int time_dropped = 2;
    inline constexpr int team = 3;
    inline constexpr int time_last_equipped = 4;
    inline constexpr int time_last_unequipped = 5;
    inline constexpr int duration_equipped = 6;
} // namespace CMsgNeutralItemStats_fields

namespace CMsgNotificationOfSuspiciousActivity_fields {
    inline constexpr int app_instance_count = 1;
    inline constexpr int other_steamids = 2;
} // namespace CMsgNotificationOfSuspiciousActivity_fields

namespace CMsgNotifyWatchdog_fields {
    inline constexpr int source = 1;
    inline constexpr int alert_type = 2;
    inline constexpr int critical = 4;
    inline constexpr int time = 5;
    inline constexpr int appid = 6;
    inline constexpr int text = 7;
    inline constexpr int recipient = 12;
} // namespace CMsgNotifyWatchdog_fields

namespace CMsgOverworldEncounterChooseHeroData_fields {
    inline constexpr int hero_list = 1;
    inline constexpr int additive = 2;
} // namespace CMsgOverworldEncounterChooseHeroData_fields

namespace CMsgOverworldEncounterData_fields {
    inline constexpr int extra_encounter_data = 1;
} // namespace CMsgOverworldEncounterData_fields

namespace CMsgOverworldEncounterPitFighterRewardData_fields {
    inline constexpr int token_id = 1;
    inline constexpr int choice = 2;
} // namespace CMsgOverworldEncounterPitFighterRewardData_fields

namespace CMsgOverworldEncounterProgressData_fields {
    inline constexpr int choice = 1;
    inline constexpr int progress = 2;
    inline constexpr int max_progress = 3;
    inline constexpr int visited = 4;
} // namespace CMsgOverworldEncounterProgressData_fields

namespace CMsgOverworldEncounterTokenQuestData_fields {
    inline constexpr int reward_data = 1;
    inline constexpr int token_cost = 2;
    inline constexpr int token_reward = 3;
} // namespace CMsgOverworldEncounterTokenQuestData_fields

namespace CMsgOverworldEncounterTokenTreasureData_fields {
    inline constexpr int reward_data = 1;
    inline constexpr int token_cost = 2;
    inline constexpr int token_reward = 3;
} // namespace CMsgOverworldEncounterTokenTreasureData_fields

namespace CMsgOverworldFortune_fields {
    inline constexpr int fortune = 1;
    inline constexpr int count = 2;
} // namespace CMsgOverworldFortune_fields

namespace CMsgOverworldHeroList_fields {
    inline constexpr int hero_ids = 1;
} // namespace CMsgOverworldHeroList_fields

namespace CMsgOverworldMatchRewards_fields {
    inline constexpr int player_slot = 1;
    inline constexpr int tokens = 2;
    inline constexpr int overworld_id = 3;
} // namespace CMsgOverworldMatchRewards_fields

namespace CMsgOverworldMinigameCustomData_fields {
    inline constexpr int survivors_data = 1;
} // namespace CMsgOverworldMinigameCustomData_fields

namespace CMsgOverworldMinigameUserData_fields {
    inline constexpr int node_id = 1;
    inline constexpr int currency_amount = 2;
    inline constexpr int custom_data = 3;
} // namespace CMsgOverworldMinigameUserData_fields

namespace CMsgOverworldNode_fields {
    inline constexpr int node_id = 1;
    inline constexpr int node_state = 2;
    inline constexpr int node_encounter_data = 3;
} // namespace CMsgOverworldNode_fields

namespace CMsgOverworldPath_fields {
    inline constexpr int path_id = 1;
    inline constexpr int path_cost = 2;
    inline constexpr int path_state = 3;
} // namespace CMsgOverworldPath_fields

namespace CMsgOverworldTokenCount_fields {
    inline constexpr int token_id = 1;
    inline constexpr int token_count = 2;
} // namespace CMsgOverworldTokenCount_fields

namespace CMsgOverworldTokenQuantity_fields {
    inline constexpr int token_counts = 1;
} // namespace CMsgOverworldTokenQuantity_fields

namespace CMsgOverworldUserData_fields {
    inline constexpr int key = 1;
    inline constexpr int value = 2;
} // namespace CMsgOverworldUserData_fields

namespace CMsgPackageLicense_fields {
    inline constexpr int package_id = 1;
    inline constexpr int time_created = 2;
    inline constexpr int owner_id = 3;
} // namespace CMsgPackageLicense_fields

namespace CMsgPartyBuilderOptions_fields {
    inline constexpr int additional_slots = 1;
    inline constexpr int match_type = 2;
    inline constexpr int matchgroups = 3;
    inline constexpr int client_version = 4;
    inline constexpr int language = 5;
} // namespace CMsgPartyBuilderOptions_fields

namespace CMsgPartyInviteResponse_fields {
    inline constexpr int party_id = 1;
    inline constexpr int accept = 2;
    inline constexpr int client_version = 3;
    inline constexpr int ping_data = 8;
} // namespace CMsgPartyInviteResponse_fields

namespace CMsgPartyLeaderWatchGamePrompt_fields {
    inline constexpr int game_server_steamid = 5;
} // namespace CMsgPartyLeaderWatchGamePrompt_fields

namespace CMsgPartyReadyCheckAcknowledge_fields {
    inline constexpr int ready_status = 1;
} // namespace CMsgPartyReadyCheckAcknowledge_fields

namespace CMsgPartyReadyCheckResponse_fields {
    inline constexpr int result = 1;
} // namespace CMsgPartyReadyCheckResponse_fields

namespace CMsgPartySearchPlayer_fields {
    inline constexpr int account_id = 1;
    inline constexpr int match_id = 2;
    inline constexpr int creation_time = 3;
} // namespace CMsgPartySearchPlayer_fields

namespace CMsgPendingEventAward_fields {
    inline constexpr int event_id = 1;
    inline constexpr int action_id = 2;
    inline constexpr int num_to_grant = 3;
    inline constexpr int score_mode = 4;
    inline constexpr int audit_action = 5;
    inline constexpr int audit_data = 6;
} // namespace CMsgPendingEventAward_fields

namespace CMsgPeriodicResourceData_fields {
    inline constexpr int periodic_resource_id = 1;
    inline constexpr int remaining = 2;
    inline constexpr int max_ = 3;
} // namespace CMsgPeriodicResourceData_fields

namespace CMsgPeriodicResourceKey_fields {
    inline constexpr int account_id = 1;
    inline constexpr int periodic_resource_id = 2;
    inline constexpr int timestamp = 3;
} // namespace CMsgPeriodicResourceKey_fields

namespace CMsgPeriodicResourceValue_fields {
    inline constexpr int periodic_resource_max = 1;
    inline constexpr int periodic_resource_used = 2;
} // namespace CMsgPeriodicResourceValue_fields

namespace CMsgPlaceDecalEvent_fields {
    inline constexpr int position = 1;
    inline constexpr int normal = 2;
    inline constexpr int saxis = 3;
    inline constexpr int boneindex = 4;
    inline constexpr int triangleindex = 13;
    inline constexpr int flags = 5;
    inline constexpr int color = 6;
    inline constexpr int random_seed = 7;
    inline constexpr int decal_group_name = 8;
    inline constexpr int size_override = 9;
    inline constexpr int entityhandle = 10;
    inline constexpr int material_id = 11;
    inline constexpr int sequence_name = 12;
    inline constexpr int position_objectspace = 14;
    inline constexpr int normal_objectspace = 15;
} // namespace CMsgPlaceDecalEvent_fields

namespace CMsgPlayerCard_fields {
    inline constexpr int stat = 1;
    inline constexpr int value = 2;
} // namespace CMsgPlayerCard_fields

namespace CMsgPlayerCoachMatch_fields {
    inline constexpr int match_id = 1;
    inline constexpr int match_outcome = 2;
    inline constexpr int coached_team = 3;
    inline constexpr int start_time = 4;
    inline constexpr int duration = 5;
    inline constexpr int teammate_ratings = 6;
    inline constexpr int coach_flags = 7;
} // namespace CMsgPlayerCoachMatch_fields

namespace CMsgPlayerHeroRecentAccomplishments_fields {
    inline constexpr int recent_outcomes = 1;
    inline constexpr int total_record = 2;
    inline constexpr int last_match = 3;
} // namespace CMsgPlayerHeroRecentAccomplishments_fields

namespace CMsgPlayerInfo_fields {
    inline constexpr int name = 1;
    inline constexpr int xuid = 2;
    inline constexpr int userid = 3;
    inline constexpr int steamid = 4;
    inline constexpr int fakeplayer = 5;
    inline constexpr int ishltv = 6;
    inline constexpr int clan_member = 9;
    inline constexpr int clan_officer = 10;
} // namespace CMsgPlayerInfo_fields

namespace CMsgPlayerMatchRecord_fields {
    inline constexpr int wins = 1;
    inline constexpr int losses = 2;
} // namespace CMsgPlayerMatchRecord_fields

namespace CMsgPlayerRecentAccomplishments_fields {
    inline constexpr int recent_outcomes = 1;
    inline constexpr int total_record = 2;
    inline constexpr int prediction_streak = 3;
    inline constexpr int plus_prediction_streak = 4;
    inline constexpr int recent_commends = 5;
    inline constexpr int first_match_timestamp = 6;
    inline constexpr int last_match = 7;
    inline constexpr int recent_mvps = 8;
} // namespace CMsgPlayerRecentAccomplishments_fields

namespace CMsgPlayerRecentCommends_fields {
    inline constexpr int commends = 1;
    inline constexpr int match_count = 2;
} // namespace CMsgPlayerRecentCommends_fields

namespace CMsgPlayerRecentMatchInfo_fields {
    inline constexpr int match_id = 1;
    inline constexpr int timestamp = 2;
    inline constexpr int duration = 3;
    inline constexpr int win = 4;
    inline constexpr int hero_id = 5;
    inline constexpr int kills = 6;
    inline constexpr int deaths = 7;
    inline constexpr int assists = 8;
} // namespace CMsgPlayerRecentMatchInfo_fields

namespace CMsgPlayerRecentMatchOutcomes_fields {
    inline constexpr int outcomes = 1;
    inline constexpr int match_count = 2;
} // namespace CMsgPlayerRecentMatchOutcomes_fields

namespace CMsgPlayerTitleData_fields {
    inline constexpr int title = 1;
    inline constexpr int event_id = 2;
    inline constexpr int active = 3;
} // namespace CMsgPlayerTitleData_fields

namespace CMsgPoorNetworkConditions_fields {
    inline constexpr int account_id = 1;
    inline constexpr int disconnect_reason = 2;
    inline constexpr int num_bad_intervals = 3;
    inline constexpr int peak_loss_pct = 4;
} // namespace CMsgPoorNetworkConditions_fields

namespace CMsgPracticeLobbyCloseBroadcastChannel_fields {
    inline constexpr int channel = 1;
} // namespace CMsgPracticeLobbyCloseBroadcastChannel_fields

namespace CMsgPracticeLobbyCreate_fields {
    inline constexpr int search_key = 1;
    inline constexpr int pass_key = 5;
    inline constexpr int client_version = 6;
    inline constexpr int lobby_details = 7;
} // namespace CMsgPracticeLobbyCreate_fields

namespace CMsgPracticeLobbyJoin_fields {
    inline constexpr int lobby_id = 1;
    inline constexpr int client_version = 2;
    inline constexpr int pass_key = 3;
    inline constexpr int custom_game_crc = 4;
    inline constexpr int custom_game_timestamp = 5;
} // namespace CMsgPracticeLobbyJoin_fields

namespace CMsgPracticeLobbyJoinBroadcastChannel_fields {
    inline constexpr int channel = 1;
    inline constexpr int preferred_description = 2;
    inline constexpr int preferred_country_code = 3;
    inline constexpr int preferred_language_code = 4;
} // namespace CMsgPracticeLobbyJoinBroadcastChannel_fields

namespace CMsgPracticeLobbyJoinResponse_fields {
    inline constexpr int result = 1;
} // namespace CMsgPracticeLobbyJoinResponse_fields

namespace CMsgPracticeLobbyKick_fields {
    inline constexpr int account_id = 3;
} // namespace CMsgPracticeLobbyKick_fields

namespace CMsgPracticeLobbyKickFromTeam_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgPracticeLobbyKickFromTeam_fields

namespace CMsgPracticeLobbyLaunch_fields {
    inline constexpr int client_version = 5;
    inline constexpr int nonce = 6;
} // namespace CMsgPracticeLobbyLaunch_fields

namespace CMsgPracticeLobbyList_fields {
    inline constexpr int pass_key = 2;
    inline constexpr int region = 3;
    inline constexpr int game_mode = 4;
} // namespace CMsgPracticeLobbyList_fields

namespace CMsgPracticeLobbyListResponse_fields {
    inline constexpr int lobbies = 2;
} // namespace CMsgPracticeLobbyListResponse_fields

namespace CMsgPracticeLobbyListResponseEntry_fields {
    inline constexpr int account_id = 1;
    inline constexpr int player_name = 2;
} // namespace CMsgPracticeLobbyListResponseEntry_fields

namespace CMsgPracticeLobbySetCoach_fields {
    inline constexpr int team = 1;
} // namespace CMsgPracticeLobbySetCoach_fields

namespace CMsgPracticeLobbySetDetails_fields {
    inline constexpr int shuffle_draft_order = 1;
} // namespace CMsgPracticeLobbySetDetails_fields

namespace CMsgPracticeLobbySetTeamSlot_fields {
    inline constexpr int team = 1;
    inline constexpr int slot = 2;
    inline constexpr int bot_difficulty = 3;
} // namespace CMsgPracticeLobbySetTeamSlot_fields

namespace CMsgPredictionChoice_fields {
    inline constexpr int value = 1;
    inline constexpr int name = 2;
    inline constexpr int min_raw_value = 3;
    inline constexpr int max_raw_value = 4;
} // namespace CMsgPredictionChoice_fields

namespace CMsgPredictionRankings_fields {
    inline constexpr int answer_id = 1;
    inline constexpr int answer_name = 2;
    inline constexpr int answer_logo = 3;
    inline constexpr int answer_value = 4;
} // namespace CMsgPredictionRankings_fields

namespace CMsgPredictionResults_fields {
    inline constexpr int answer_selection = 2;
    inline constexpr int answer_value = 3;
} // namespace CMsgPredictionResults_fields

namespace CMsgPrivateCoachingSession_fields {
    inline constexpr int private_coaching_session_id = 1;
    inline constexpr int requested_timestamp = 2;
    inline constexpr int requested_language = 3;
    inline constexpr int coaching_session_state = 4;
    inline constexpr int session_members = 5;
    inline constexpr int current_lobby_id = 6;
    inline constexpr int current_server_steam_id = 7;
    inline constexpr int accepted_timestamp = 8;
    inline constexpr int completed_timestamp = 9;
} // namespace CMsgPrivateCoachingSession_fields

namespace CMsgPrivateCoachingSessionMember_fields {
    inline constexpr int account_id = 1;
    inline constexpr int member_flags = 2;
    inline constexpr int member_session_rating = 3;
} // namespace CMsgPrivateCoachingSessionMember_fields

namespace CMsgPrivateCoachingSessionStatus_fields {
    inline constexpr int requester_competitive_rank_tier = 1;
    inline constexpr int requester_games_played = 2;
} // namespace CMsgPrivateCoachingSessionStatus_fields

namespace CMsgPrivateMetadataKeyRequest_fields {
    inline constexpr int match_id = 1;
} // namespace CMsgPrivateMetadataKeyRequest_fields

namespace CMsgPrivateMetadataKeyResponse_fields {
    inline constexpr int private_key = 1;
} // namespace CMsgPrivateMetadataKeyResponse_fields

namespace CMsgProcessTransactionOrder_fields {
    inline constexpr int item_def_index = 1;
    inline constexpr int item_price = 2;
    inline constexpr int quantity = 3;
    inline constexpr int category_desc = 4;
    inline constexpr int store_purchase_type = 5;
    inline constexpr int source_reference_id = 6;
    inline constexpr int parent_stack_index = 7;
    inline constexpr int default_price = 8;
    inline constexpr int price_index = 11;
} // namespace CMsgProcessTransactionOrder_fields

namespace CMsgProfileRequest_fields {
    inline constexpr int account_id = 1;
} // namespace CMsgProfileRequest_fields

namespace CMsgProfileUpdate_fields {
    inline constexpr int background_item_id = 1;
    inline constexpr int featured_hero_ids = 2;
} // namespace CMsgProfileUpdate_fields

namespace CMsgProtoBufHeader_fields {
    inline constexpr int client_steam_id = 1;
    inline constexpr int client_session_id = 2;
    inline constexpr int source_app_id = 3;
    inline constexpr int job_id_source = 10;
    inline constexpr int job_id_target = 11;
    inline constexpr int target_job_name = 12;
    inline constexpr int eresult = 13;
    inline constexpr int error_message = 14;
    inline constexpr int gc_msg_src = 200;
    inline constexpr int gc_dir_index_source = 201;
} // namespace CMsgProtoBufHeader_fields

namespace CMsgPullTabsData_fields {
    inline constexpr int event_id = 1;
    inline constexpr int board_id = 2;
    inline constexpr int hero_id = 3;
    inline constexpr int action_id = 4;
    inline constexpr int redeemed = 5;
} // namespace CMsgPullTabsData_fields

namespace CMsgPurchaseHeroRandomRelic_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int relic_rarity = 2;
} // namespace CMsgPurchaseHeroRandomRelic_fields

namespace CMsgPurchaseHeroRandomRelicResponse_fields {
    inline constexpr int result = 1;
    inline constexpr int kill_eater_type = 2;
} // namespace CMsgPurchaseHeroRandomRelicResponse_fields

namespace CMsgPurchaseItemWithEventPoints_fields {
    inline constexpr int item_def = 1;
    inline constexpr int quantity = 2;
    inline constexpr int event_id = 3;
    inline constexpr int use_premium_points = 4;
} // namespace CMsgPurchaseItemWithEventPoints_fields

namespace CMsgQAngle_fields {
    inline constexpr int x = 1;
    inline constexpr int y = 2;
    inline constexpr int z = 3;
} // namespace CMsgQAngle_fields

namespace CMsgQuaternion_fields {
    inline constexpr int x = 1;
    inline constexpr int y = 2;
    inline constexpr int z = 3;
    inline constexpr int w = 4;
} // namespace CMsgQuaternion_fields

namespace CMsgQuickJoinCustomLobby_fields {
    inline constexpr int server_region = 1;
    inline constexpr int ping = 2;
    inline constexpr int region_code = 3;
} // namespace CMsgQuickJoinCustomLobby_fields

namespace CMsgQuickJoinCustomLobbyResponse_fields {
    inline constexpr int result = 1;
} // namespace CMsgQuickJoinCustomLobbyResponse_fields

namespace CMsgRGBA_fields {
    inline constexpr int r = 1;
    inline constexpr int g = 2;
    inline constexpr int b = 3;
    inline constexpr int a = 4;
} // namespace CMsgRGBA_fields

namespace CMsgReadyCheckStatus_fields {
    inline constexpr int account_id = 1;
    inline constexpr int ready_status = 2;
} // namespace CMsgReadyCheckStatus_fields

namespace CMsgReadyUp_fields {
    inline constexpr int state = 1;
    inline constexpr int ready_up_key = 2;
    inline constexpr int hardware_specs = 3;
} // namespace CMsgReadyUp_fields

namespace CMsgReadyUpStatus_fields {
    inline constexpr int lobby_id = 1;
    inline constexpr int accepted_ids = 2;
    inline constexpr int declined_ids = 3;
    inline constexpr int accepted_indices = 4;
    inline constexpr int declined_indices = 5;
    inline constexpr int local_ready_state = 6;
} // namespace CMsgReadyUpStatus_fields

namespace CMsgRecentAccomplishments_fields {
    inline constexpr int player_accomplishments = 1;
    inline constexpr int hero_accomplishments = 2;
} // namespace CMsgRecentAccomplishments_fields

namespace CMsgRecentMatchInfo_fields {
    inline constexpr int match_id = 1;
    inline constexpr int game_mode = 2;
    inline constexpr int kills = 3;
    inline constexpr int deaths = 4;
    inline constexpr int assists = 5;
    inline constexpr int duration = 6;
    inline constexpr int player_slot = 7;
    inline constexpr int match_outcome = 8;
    inline constexpr int timestamp = 9;
    inline constexpr int lobby_type = 10;
    inline constexpr int team_number = 11;
} // namespace CMsgRecentMatchInfo_fields

namespace CMsgRedeemCode_fields {
    inline constexpr int code = 1;
} // namespace CMsgRedeemCode_fields

namespace CMsgRequestCrateEscalationLevel_fields {
    inline constexpr int crate_item_def = 1;
} // namespace CMsgRequestCrateEscalationLevel_fields

namespace CMsgRequestCrateItems_fields {
    inline constexpr int crate_item_def = 1;
} // namespace CMsgRequestCrateItems_fields

namespace CMsgResetStrangeGemCount_fields {
    inline constexpr int item_item_id = 1;
    inline constexpr int socket_index = 2;
} // namespace CMsgResetStrangeGemCount_fields

namespace CMsgResponseTeamFanfare_fields {
    inline constexpr int fanfare_goodguys = 1;
    inline constexpr int fanfare_badguys = 2;
} // namespace CMsgResponseTeamFanfare_fields

namespace CMsgRoadToTIAssignedQuest_fields {
    inline constexpr int quest_id = 1;
    inline constexpr int difficulty = 2;
    inline constexpr int progress_flags = 3;
    inline constexpr int half_credit_flags = 4;
    inline constexpr int completed = 5;
} // namespace CMsgRoadToTIAssignedQuest_fields

namespace CMsgRoadToTIUserData_fields {
    inline constexpr int quests = 1;
} // namespace CMsgRoadToTIUserData_fields

namespace CMsgSDOAssert_fields {
    inline constexpr int key = 1;
    inline constexpr int requesting_job = 2;
} // namespace CMsgSDOAssert_fields

namespace CMsgSOCacheHaveVersion_fields {
    inline constexpr int soid = 1;
    inline constexpr int version = 2;
    inline constexpr int service_id = 3;
    inline constexpr int cached_file_version = 4;
} // namespace CMsgSOCacheHaveVersion_fields

namespace CMsgSOCacheSubscribed_fields {
    inline constexpr int type_id = 1;
    inline constexpr int object_data = 2;
} // namespace CMsgSOCacheSubscribed_fields

namespace CMsgSOCacheSubscribedUpToDate_fields {
    inline constexpr int version = 1;
    inline constexpr int owner_soid = 2;
    inline constexpr int service_id = 3;
    inline constexpr int service_list = 4;
    inline constexpr int sync_version = 5;
} // namespace CMsgSOCacheSubscribedUpToDate_fields

namespace CMsgSOCacheSubscriptionCheck_fields {
    inline constexpr int version = 2;
    inline constexpr int owner_soid = 3;
    inline constexpr int service_id = 4;
    inline constexpr int service_list = 5;
    inline constexpr int sync_version = 6;
} // namespace CMsgSOCacheSubscriptionCheck_fields

namespace CMsgSOCacheSubscriptionRefresh_fields {
    inline constexpr int owner_soid = 2;
} // namespace CMsgSOCacheSubscriptionRefresh_fields

namespace CMsgSOCacheUnsubscribed_fields {
    inline constexpr int owner_soid = 2;
} // namespace CMsgSOCacheUnsubscribed_fields

namespace CMsgSOCacheVersion_fields {
    inline constexpr int version = 1;
} // namespace CMsgSOCacheVersion_fields

namespace CMsgSOIDOwner_fields {
    inline constexpr int type = 1;
    inline constexpr int id = 2;
} // namespace CMsgSOIDOwner_fields

namespace CMsgSOMultipleObjects_fields {
    inline constexpr int type_id = 1;
    inline constexpr int object_data = 2;
} // namespace CMsgSOMultipleObjects_fields

namespace CMsgSOSingleObject_fields {
    inline constexpr int type_id = 2;
    inline constexpr int object_data = 3;
    inline constexpr int version = 4;
    inline constexpr int owner_soid = 5;
    inline constexpr int service_id = 6;
} // namespace CMsgSOSingleObject_fields

namespace CMsgSQLAddDropRateBonus_fields {
    inline constexpr int account_id = 1;
    inline constexpr int item_id = 2;
    inline constexpr int item_def = 3;
    inline constexpr int drop_rate_bonus = 4;
    inline constexpr int booster_type = 5;
    inline constexpr int seconds_duration = 6;
    inline constexpr int end_time_stamp = 7;
} // namespace CMsgSQLAddDropRateBonus_fields

namespace CMsgSQLGCToGCGrantBackpackSlots_fields {
    inline constexpr int account_id = 1;
    inline constexpr int add_slots = 2;
} // namespace CMsgSQLGCToGCGrantBackpackSlots_fields

namespace CMsgSQLGCToGCRevokeUntrustedGift_fields {
    inline constexpr int account_id = 1;
    inline constexpr int sent_item_id = 4;
} // namespace CMsgSQLGCToGCRevokeUntrustedGift_fields

namespace CMsgSQLUpgradeBattleBooster_fields {
    inline constexpr int account_id = 1;
    inline constexpr int item_def = 2;
    inline constexpr int bonus_to_add = 3;
    inline constexpr int booster_type = 4;
} // namespace CMsgSQLUpgradeBattleBooster_fields

namespace CMsgSerializedSOCache_fields {
    inline constexpr int type = 1;
    inline constexpr int objects = 2;
    inline constexpr int service_id = 3;
} // namespace CMsgSerializedSOCache_fields

namespace CMsgServerAvailable_fields {
    inline constexpr int custom_game_install_status = 1;
} // namespace CMsgServerAvailable_fields

namespace CMsgServerGCUpdateSpectatorCount_fields {
    inline constexpr int spectator_count = 1;
} // namespace CMsgServerGCUpdateSpectatorCount_fields

namespace CMsgServerNetworkStats_fields {
    inline constexpr int port = 1;
    inline constexpr int name = 2;
} // namespace CMsgServerNetworkStats_fields

namespace CMsgServerPeer_fields {
    inline constexpr int player_slot = 1;
    inline constexpr int steamid = 2;
    inline constexpr int ipc = 3;
    inline constexpr int they_hear_you = 4;
    inline constexpr int you_hear_them = 5;
    inline constexpr int is_listenserver_host = 6;
} // namespace CMsgServerPeer_fields

namespace CMsgServerToGCCavernCrawlIsHeroActive_fields {
    inline constexpr int event_id = 1;
    inline constexpr int account_id = 2;
    inline constexpr int preferred_map_variant = 3;
    inline constexpr int hero_id = 4;
    inline constexpr int turbo_mode = 5;
} // namespace CMsgServerToGCCavernCrawlIsHeroActive_fields

namespace CMsgServerToGCCavernCrawlIsHeroActiveResponse_fields {
    inline constexpr int path_id_completed = 1;
    inline constexpr int room_id_claimed = 2;
} // namespace CMsgServerToGCCavernCrawlIsHeroActiveResponse_fields

namespace CMsgServerToGCCloseCompendiumInGamePredictionVoting_fields {
    inline constexpr int match_id = 1;
    inline constexpr int hltv_delay = 2;
    inline constexpr int league_id = 3;
} // namespace CMsgServerToGCCloseCompendiumInGamePredictionVoting_fields

namespace CMsgServerToGCCloseCompendiumInGamePredictionVotingResponse_fields {
    inline constexpr int result = 1;
} // namespace CMsgServerToGCCloseCompendiumInGamePredictionVotingResponse_fields

namespace CMsgServerToGCCompendiumChosenInGamePredictions_fields {
    inline constexpr int prediction_id = 1;
} // namespace CMsgServerToGCCompendiumChosenInGamePredictions_fields

namespace CMsgServerToGCCompendiumInGamePredictionResults_fields {
    inline constexpr int prediction_id = 1;
    inline constexpr int prediction_value = 2;
    inline constexpr int prediction_value_is_mask = 3;
} // namespace CMsgServerToGCCompendiumInGamePredictionResults_fields

namespace CMsgServerToGCEvaluateToxicChat_fields {
    inline constexpr int target_account_id = 1;
    inline constexpr int reporter_account_id = 2;
    inline constexpr int match_id = 3;
    inline constexpr int timestamp = 4;
    inline constexpr int line = 5;
} // namespace CMsgServerToGCEvaluateToxicChat_fields

namespace CMsgServerToGCEvaluateToxicChatResponse_fields {
    inline constexpr int target_account_id = 1;
    inline constexpr int reporter_account_id = 2;
    inline constexpr int ban_reason = 3;
    inline constexpr int ban_duration = 4;
    inline constexpr int toxicity_score = 5;
} // namespace CMsgServerToGCEvaluateToxicChatResponse_fields

namespace CMsgServerToGCGetCheerConfig_fields {
    inline constexpr int league_id = 1;
} // namespace CMsgServerToGCGetCheerConfig_fields

namespace CMsgServerToGCGetCheerConfigResponse_fields {
    inline constexpr int cheer_config = 2;
} // namespace CMsgServerToGCGetCheerConfigResponse_fields

namespace CMsgServerToGCGetGuildContracts_fields {
    inline constexpr int account_ids = 1;
} // namespace CMsgServerToGCGetGuildContracts_fields

namespace CMsgServerToGCGetGuildContractsResponse_fields {
    inline constexpr int contract_id = 1;
    inline constexpr int challenge_instance_id = 2;
    inline constexpr int challenge_parameter = 3;
    inline constexpr int contract_stars = 4;
    inline constexpr int contract_slot = 5;
} // namespace CMsgServerToGCGetGuildContractsResponse_fields

namespace CMsgServerToGCGetStickerHeroes_fields {
    inline constexpr int account_ids = 1;
} // namespace CMsgServerToGCGetStickerHeroes_fields

namespace CMsgServerToGCGetStickerHeroesResponse_fields {
    inline constexpr int account_id = 1;
    inline constexpr int stickers = 2;
} // namespace CMsgServerToGCGetStickerHeroesResponse_fields

namespace CMsgServerToGCKillSummaries_fields {
    inline constexpr int killer_hero_id = 1;
    inline constexpr int victim_hero_id = 2;
    inline constexpr int kill_count = 3;
} // namespace CMsgServerToGCKillSummaries_fields

namespace CMsgServerToGCLockCharmTrading_fields {
    inline constexpr int account_id = 1;
    inline constexpr int item_id = 2;
} // namespace CMsgServerToGCLockCharmTrading_fields

namespace CMsgServerToGCMatchConnectionStats_fields {
    inline constexpr int account_id = 1;
    inline constexpr int ip = 2;
    inline constexpr int avg_ping_ms = 3;
    inline constexpr int packet_loss = 5;
    inline constexpr int ping_deviation = 6;
    inline constexpr int full_resends = 7;
} // namespace CMsgServerToGCMatchConnectionStats_fields

namespace CMsgServerToGCNewBloomGift_fields {
    inline constexpr int defindex = 1;
    inline constexpr int gifter_account_id = 2;
    inline constexpr int target_account_ids = 3;
} // namespace CMsgServerToGCNewBloomGift_fields

namespace CMsgServerToGCNewBloomGiftResponse_fields {
    inline constexpr int result = 1;
    inline constexpr int received_account_ids = 2;
} // namespace CMsgServerToGCNewBloomGiftResponse_fields

namespace CMsgServerToGCPlayerChallengeHistory_fields {
    inline constexpr int account_id = 1;
    inline constexpr int challenge_type = 2;
    inline constexpr int challenge_id1 = 3;
    inline constexpr int challenge_id2 = 4;
    inline constexpr int progress_value_start = 5;
    inline constexpr int progress_value_end = 6;
    inline constexpr int team_won = 7;
    inline constexpr int audit_data = 8;
    inline constexpr int hero_id = 9;
    inline constexpr int rank_completed = 10;
} // namespace CMsgServerToGCPlayerChallengeHistory_fields

namespace CMsgServerToGCRealtimeStats_fields {
    inline constexpr int delayed = 1;
} // namespace CMsgServerToGCRealtimeStats_fields

namespace CMsgServerToGCReportCheerState_fields {
    inline constexpr int cheer_config = 1;
    inline constexpr int cheer_state = 2;
} // namespace CMsgServerToGCReportCheerState_fields

namespace CMsgServerToGCRequestBatchPlayerResources_fields {
    inline constexpr int account_ids = 1;
    inline constexpr int rank_types = 4;
    inline constexpr int lobby_type = 5;
} // namespace CMsgServerToGCRequestBatchPlayerResources_fields

namespace CMsgServerToGCRequestBatchPlayerResourcesResponse_fields {
    inline constexpr int account_id = 1;
    inline constexpr int rank = 4;
    inline constexpr int rank_calibrated = 5;
    inline constexpr int low_priority = 6;
    inline constexpr int is_new_player = 7;
    inline constexpr int is_guide_player = 8;
    inline constexpr int comm_level = 9;
    inline constexpr int behavior_level = 10;
    inline constexpr int wins = 11;
    inline constexpr int losses = 12;
    inline constexpr int smurf_category = 13;
    inline constexpr int comm_score = 14;
    inline constexpr int behavior_score = 15;
    inline constexpr int rank_uncertainty = 16;
} // namespace CMsgServerToGCRequestBatchPlayerResourcesResponse_fields

namespace CMsgServerToGCRequestPlayerRecentAccomplishments_fields {
    inline constexpr int account_id = 1;
    inline constexpr int hero_id = 2;
} // namespace CMsgServerToGCRequestPlayerRecentAccomplishments_fields

namespace CMsgServerToGCRequestStatus_Response_fields {
    inline constexpr int response = 1;
} // namespace CMsgServerToGCRequestStatus_Response_fields

namespace CMsgServerToGCRerollPlayerChallenge_fields {
    inline constexpr int account_id = 1;
    inline constexpr int reroll_msg = 2;
} // namespace CMsgServerToGCRerollPlayerChallenge_fields

namespace CMsgServerToGCVictoryPredictions_fields {
    inline constexpr int item_id = 1;
    inline constexpr int item_def = 2;
} // namespace CMsgServerToGCVictoryPredictions_fields

namespace CMsgServerToGCWarningInvalidBotAbilityUsage_fields {
    inline constexpr int description = 1;
    inline constexpr int unit_name = 2;
    inline constexpr int ability_name = 3;
} // namespace CMsgServerToGCWarningInvalidBotAbilityUsage_fields

namespace CMsgServerToGCWarningLowServerFramerate_fields {
    inline constexpr int match_id = 1;
    inline constexpr int ticks_per_interval_average = 2;
    inline constexpr int custom_game_id = 3;
    inline constexpr int bot_script_id_radiant = 4;
    inline constexpr int bot_script_id_dire = 5;
} // namespace CMsgServerToGCWarningLowServerFramerate_fields

namespace CMsgServerUseItem_fields {
    inline constexpr int initiator_account_id = 1;
    inline constexpr int use_item_msg = 2;
} // namespace CMsgServerUseItem_fields

namespace CMsgServerUserCmd_fields {
    inline constexpr int data = 1;
    inline constexpr int cmd_number = 2;
    inline constexpr int player_slot = 3;
    inline constexpr int server_tick_executed = 4;
    inline constexpr int client_tick = 5;
    inline constexpr int delta_data = 6;
    inline constexpr int delta_processed = 7;
} // namespace CMsgServerUserCmd_fields

namespace CMsgSetItemPositions_fields {
    inline constexpr int item_id = 1;
    inline constexpr int position = 2;
} // namespace CMsgSetItemPositions_fields

namespace CMsgSetSpectatorLobbyDetails_fields {
    inline constexpr int lobby_id = 1;
    inline constexpr int lobby_name = 2;
    inline constexpr int pass_key = 3;
    inline constexpr int game_details = 4;
} // namespace CMsgSetSpectatorLobbyDetails_fields

namespace CMsgShowcaseAdminUserDetails_fields {
    inline constexpr int locked_until_timestamp = 1;
    inline constexpr int audit_entries = 2;
    inline constexpr int reports = 3;
} // namespace CMsgShowcaseAdminUserDetails_fields

namespace CMsgShowcaseAuditEntry_fields {
    inline constexpr int showcase_type = 1;
    inline constexpr int audit_action = 2;
    inline constexpr int audit_data = 3;
    inline constexpr int timestamp = 4;
} // namespace CMsgShowcaseAuditEntry_fields

namespace CMsgShowcaseBackground_fields {
    inline constexpr int loading_screen = 1;
} // namespace CMsgShowcaseBackground_fields

namespace CMsgShowcaseEconItemReference_fields {
    inline constexpr int id = 1;
    inline constexpr int original_id = 2;
    inline constexpr int definition_index = 3;
    inline constexpr int equipment_slot_index = 4;
} // namespace CMsgShowcaseEconItemReference_fields

namespace CMsgShowcaseItem_fields {
    inline constexpr int showcase_item_id = 1;
    inline constexpr int item_position = 2;
    inline constexpr int item_data = 3;
    inline constexpr int state = 4;
    inline constexpr int flags = 5;
} // namespace CMsgShowcaseItem_fields

namespace CMsgShowcaseItemData_fields {
    inline constexpr int trophy = 1;
    inline constexpr int econ_item_icon = 2;
    inline constexpr int sticker = 3;
    inline constexpr int hero_model = 4;
    inline constexpr int player_match = 5;
    inline constexpr int chat_wheel = 6;
    inline constexpr int spray = 7;
    inline constexpr int emoticon = 8;
    inline constexpr int courier = 10;
    inline constexpr int ward = 11;
    inline constexpr int hero_icon = 12;
    inline constexpr int spider_graph = 13;
    inline constexpr int user_feed = 14;
    inline constexpr int stat = 15;
    inline constexpr int roshan = 16;
    inline constexpr int creep = 17;
    inline constexpr int tower = 18;
    inline constexpr int effigy = 19;
    inline constexpr int decoration = 20;
    inline constexpr int background = 100;
} // namespace CMsgShowcaseItemData_fields

namespace CMsgShowcaseItemPosition_fields {
    inline constexpr int position_x = 1;
    inline constexpr int position_y = 2;
    inline constexpr int scale = 3;
    inline constexpr int width = 4;
    inline constexpr int height = 5;
    inline constexpr int rotation = 6;
    inline constexpr int parent_id = 7;
    inline constexpr int parent_attachment_point_id = 8;
    inline constexpr int attachment_anchor_x = 9;
    inline constexpr int attachment_anchor_y = 10;
} // namespace CMsgShowcaseItemPosition_fields

namespace CMsgShowcaseItem_EconItem_fields {
    inline constexpr int econ_item = 1;
} // namespace CMsgShowcaseItem_EconItem_fields

namespace CMsgShowcaseItem_Hero_fields {
    inline constexpr int econ_items = 1;
    inline constexpr int actual_hero_id = 2;
    inline constexpr int plus_hero_xp = 3;
} // namespace CMsgShowcaseItem_Hero_fields

namespace CMsgShowcaseItem_HeroIcon_fields {
    inline constexpr int econ_item = 1;
} // namespace CMsgShowcaseItem_HeroIcon_fields

namespace CMsgShowcaseItem_Stat_fields {
    inline constexpr int stat_score = 1;
} // namespace CMsgShowcaseItem_Stat_fields

namespace CMsgShowcaseItem_Trophy_fields {
    inline constexpr int trophy_score = 1;
} // namespace CMsgShowcaseItem_Trophy_fields

namespace CMsgShowcaseModerationInfo_fields {
    inline constexpr int account_id = 1;
    inline constexpr int showcase_type = 2;
    inline constexpr int showcase_timestamp = 3;
} // namespace CMsgShowcaseModerationInfo_fields

namespace CMsgShowcaseReport_fields {
    inline constexpr int reporter_account_id = 1;
    inline constexpr int showcase_type = 2;
    inline constexpr int report_timestamp = 3;
    inline constexpr int report_comment = 4;
} // namespace CMsgShowcaseReport_fields

namespace CMsgShowcaseReportsRollup_fields {
    inline constexpr int rollup_info = 1;
    inline constexpr int rollup_entries = 2;
} // namespace CMsgShowcaseReportsRollup_fields

namespace CMsgShowcaseReportsRollupEntry_fields {
    inline constexpr int account_id = 1;
    inline constexpr int showcase_type = 2;
    inline constexpr int report_count = 3;
} // namespace CMsgShowcaseReportsRollupEntry_fields

namespace CMsgShowcaseReportsRollupInfo_fields {
    inline constexpr int rollup_id = 1;
    inline constexpr int start_timestamp = 2;
    inline constexpr int end_timestamp = 3;
} // namespace CMsgShowcaseReportsRollupInfo_fields

namespace CMsgShowcaseReportsRollupList_fields {
    inline constexpr int rollups = 1;
} // namespace CMsgShowcaseReportsRollupList_fields

namespace CMsgSignOutAssassinMiniGameInfo_fields {
    inline constexpr int winning_players = 1;
    inline constexpr int losing_players = 2;
    inline constexpr int arcana_owners = 3;
    inline constexpr int assassin_won = 4;
    inline constexpr int target_hero_id = 5;
    inline constexpr int contract_completed = 6;
    inline constexpr int contract_complete_time = 7;
    inline constexpr int pa_is_radiant = 8;
} // namespace CMsgSignOutAssassinMiniGameInfo_fields

namespace CMsgSignOutBotInfo_fields {
    inline constexpr int allow_cheats = 1;
    inline constexpr int bot_difficulty_radiant = 2;
    inline constexpr int created_lobby = 3;
    inline constexpr int bot_difficulty_dire = 5;
} // namespace CMsgSignOutBotInfo_fields

namespace CMsgSignOutBounties_fields {
    inline constexpr int issuer_account_id = 1;
    inline constexpr int completer_account_id = 2;
    inline constexpr int target_account_id = 3;
} // namespace CMsgSignOutBounties_fields

namespace CMsgSignOutCommunicationSummary_fields {
    inline constexpr int type = 1;
    inline constexpr int count = 2;
} // namespace CMsgSignOutCommunicationSummary_fields

namespace CMsgSignOutCommunityGoalProgress_fields {
    inline constexpr int event_goal_id = 1;
    inline constexpr int increment_amount = 2;
} // namespace CMsgSignOutCommunityGoalProgress_fields

namespace CMsgSignOutCraftworks_fields {
    inline constexpr int account_id = 1;
    inline constexpr int components = 2;
} // namespace CMsgSignOutCraftworks_fields

namespace CMsgSignOutDraftInfo_fields {
    inline constexpr int radiant_captain_account_id = 1;
    inline constexpr int dire_captain_account_id = 2;
    inline constexpr int picks_bans = 3;
} // namespace CMsgSignOutDraftInfo_fields

namespace CMsgSignOutGameplayStats_fields {
    inline constexpr int steam_id = 1;
    inline constexpr int player_slot = 2;
    inline constexpr int hero_id = 3;
    inline constexpr int timed_player_stats = 4;
} // namespace CMsgSignOutGameplayStats_fields

namespace CMsgSignOutGuildChallengeProgress_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int event_id = 2;
    inline constexpr int challenge_instance_id = 3;
    inline constexpr int challenge_instance_timestamp = 4;
    inline constexpr int challenge_period_serial = 5;
    inline constexpr int progress = 6;
    inline constexpr int challenge_parameter = 7;
} // namespace CMsgSignOutGuildChallengeProgress_fields

namespace CMsgSignOutGuildContractProgress_fields {
    inline constexpr int guild_id = 1;
    inline constexpr int event_id = 2;
    inline constexpr int contracts = 3;
} // namespace CMsgSignOutGuildContractProgress_fields

namespace CMsgSignOutMVPStats_fields {
    inline constexpr int event_type = 1;
    inline constexpr int amount = 2;
} // namespace CMsgSignOutMVPStats_fields

namespace CMsgSignOutMapStats_fields {
    inline constexpr int account_id = 1;
    inline constexpr int personal_stats = 2;
} // namespace CMsgSignOutMapStats_fields

namespace CMsgSignOutMonsterHunter_fields {
    inline constexpr int account_id = 1;
    inline constexpr int investigation_game_state = 2;
    inline constexpr int codex_update_data = 3;
} // namespace CMsgSignOutMonsterHunter_fields

namespace CMsgSignOutMuertaMinigame_fields {
    inline constexpr int event_game_data = 1;
} // namespace CMsgSignOutMuertaMinigame_fields

namespace CMsgSignOutOverworld_fields {
    inline constexpr int account_id = 1;
    inline constexpr int overworld_id = 2;
    inline constexpr int desired_token_rewards = 3;
    inline constexpr int fortune = 4;
} // namespace CMsgSignOutOverworld_fields

namespace CMsgSignOutPlayerStats_fields {
    inline constexpr int account_id = 1;
    inline constexpr int match_id = 2;
    inline constexpr int rank = 3;
    inline constexpr int hero_id = 4;
    inline constexpr int rampages = 5;
    inline constexpr int triple_kills = 6;
    inline constexpr int first_blood_claimed = 7;
    inline constexpr int first_blood_given = 8;
    inline constexpr int couriers_killed = 9;
    inline constexpr int aegises_snatched = 10;
    inline constexpr int cheeses_eaten = 11;
    inline constexpr int creeps_stacked = 12;
    inline constexpr int fight_score = 13;
    inline constexpr int farm_score = 14;
    inline constexpr int support_score = 15;
    inline constexpr int push_score = 16;
    inline constexpr int kills = 17;
    inline constexpr int deaths = 18;
    inline constexpr int assists = 19;
    inline constexpr int last_hits = 20;
    inline constexpr int denies = 21;
    inline constexpr int gpm = 22;
    inline constexpr int xppm = 23;
    inline constexpr int net_worth = 24;
    inline constexpr int damage = 25;
    inline constexpr int heals = 26;
    inline constexpr int rapiers_purchased = 27;
    inline constexpr int observer_wards_placed = 28;
    inline constexpr int wards_destroyed = 29;
    inline constexpr int lobby_type = 30;
    inline constexpr int wisdom_shrines_taken = 31;
} // namespace CMsgSignOutPlayerStats_fields

namespace CMsgSignOutTextMuteInfo_fields {
    inline constexpr int region = 1;
    inline constexpr int caused_text_mute = 2;
    inline constexpr int chat_message = 3;
} // namespace CMsgSignOutTextMuteInfo_fields

namespace CMsgSignOutUpdatePlayerChallenge_fields {
    inline constexpr int event_id = 1;
    inline constexpr int slot_id = 2;
    inline constexpr int sequence_id = 3;
    inline constexpr int progress = 4;
    inline constexpr int challenge_rank = 5;
} // namespace CMsgSignOutUpdatePlayerChallenge_fields

namespace CMsgSignOutXPCoins_fields {
    inline constexpr int account_id = 1;
    inline constexpr int xp_gained = 2;
    inline constexpr int coins_spent = 3;
    inline constexpr int wager_token_item_id = 4;
    inline constexpr int rank_wager = 5;
    inline constexpr int wager_streak = 6;
} // namespace CMsgSignOutXPCoins_fields

namespace CMsgSocialFeedCommentsRequest_fields {
    inline constexpr int feed_event_id = 1;
} // namespace CMsgSocialFeedCommentsRequest_fields

namespace CMsgSocialFeedRequest_fields {
    inline constexpr int account_id = 1;
    inline constexpr int self_only = 2;
} // namespace CMsgSocialFeedRequest_fields

namespace CMsgSortItems_fields {
    inline constexpr int sort_type = 1;
} // namespace CMsgSortItems_fields

namespace CMsgSosSetLibraryStackFields_fields {
    inline constexpr int stack_hash = 1;
    inline constexpr int packed_fields = 5;
} // namespace CMsgSosSetLibraryStackFields_fields

namespace CMsgSosSetSoundEventParams_fields {
    inline constexpr int soundevent_guid = 1;
    inline constexpr int packed_params = 5;
} // namespace CMsgSosSetSoundEventParams_fields

namespace CMsgSosStartSoundEvent_fields {
    inline constexpr int soundevent_guid = 1;
    inline constexpr int soundevent_hash = 2;
    inline constexpr int source_entity_index = 3;
    inline constexpr int seed = 4;
    inline constexpr int packed_params = 5;
    inline constexpr int start_time = 6;
} // namespace CMsgSosStartSoundEvent_fields

namespace CMsgSosStopSoundEvent_fields {
    inline constexpr int soundevent_guid = 1;
} // namespace CMsgSosStopSoundEvent_fields

namespace CMsgSosStopSoundEventHash_fields {
    inline constexpr int soundevent_hash = 1;
    inline constexpr int source_entity_index = 2;
} // namespace CMsgSosStopSoundEventHash_fields

namespace CMsgSource1LegacyGameEvent_fields {
    inline constexpr int type = 1;
    inline constexpr int val_string = 2;
    inline constexpr int val_float = 3;
    inline constexpr int val_long = 4;
    inline constexpr int val_short = 5;
    inline constexpr int val_byte = 6;
    inline constexpr int val_bool = 7;
    inline constexpr int val_uint64 = 8;
} // namespace CMsgSource1LegacyGameEvent_fields

namespace CMsgSource1LegacyGameEventList_fields {
    inline constexpr int type = 1;
    inline constexpr int name = 2;
} // namespace CMsgSource1LegacyGameEventList_fields

namespace CMsgSource1LegacyListenEvents_fields {
    inline constexpr int playerslot = 1;
    inline constexpr int eventarraybits = 2;
} // namespace CMsgSource1LegacyListenEvents_fields

namespace CMsgSource2FramePerfSample_fields {
    inline constexpr int tag = 1;
    inline constexpr int value_uint16 = 2;
} // namespace CMsgSource2FramePerfSample_fields

namespace CMsgSource2NetworkFlowQuality_fields {
    inline constexpr int duration = 1;
    inline constexpr int bytes_total = 5;
    inline constexpr int bytes_total_reliable = 6;
    inline constexpr int bytes_total_voice = 7;
    inline constexpr int bytes_sec_p95 = 10;
    inline constexpr int bytes_sec_p99 = 11;
    inline constexpr int enginemsgs_total = 20;
    inline constexpr int enginemsgs_sec_p95 = 21;
    inline constexpr int enginemsgs_sec_p99 = 22;
    inline constexpr int netframes_total = 30;
    inline constexpr int netframes_dropped = 31;
    inline constexpr int netframes_outoforder = 32;
    inline constexpr int netframes_size_exceeds_mtu = 34;
    inline constexpr int netframes_size_p95 = 35;
    inline constexpr int netframes_size_p99 = 36;
    inline constexpr int netframes_size_uncompressed_p50 = 12;
    inline constexpr int netframes_size_uncompressed_p95 = 13;
    inline constexpr int netframes_size_uncompressed_p99 = 14;
    inline constexpr int netframes_size_uncompressed_max = 15;
    inline constexpr int netframes_msgs_p50 = 16;
    inline constexpr int netframes_msgs_p95 = 17;
    inline constexpr int netframes_msgs_p99 = 18;
    inline constexpr int netframes_msgs_max = 19;
    inline constexpr int ticks_total = 40;
    inline constexpr int ticks_good = 41;
    inline constexpr int ticks_good_almost_late = 42;
    inline constexpr int ticks_fixed_dropped = 43;
    inline constexpr int ticks_fixed_late = 44;
    inline constexpr int ticks_bad_dropped = 45;
    inline constexpr int ticks_bad_late = 46;
    inline constexpr int ticks_bad_other = 47;
    inline constexpr int tick_missrate_samples_total = 50;
    inline constexpr int tick_missrate_samples_perfect = 51;
    inline constexpr int tick_missrate_samples_perfectnet = 52;
    inline constexpr int tick_missratenet_p75_x10 = 53;
    inline constexpr int tick_missratenet_p95_x10 = 54;
    inline constexpr int tick_missratenet_p99_x10 = 55;
    inline constexpr int recvmargin_p1 = 61;
    inline constexpr int recvmargin_p5 = 62;
    inline constexpr int recvmargin_p25 = 63;
    inline constexpr int recvmargin_p50 = 64;
    inline constexpr int recvmargin_p75 = 65;
    inline constexpr int recvmargin_p95 = 66;
    inline constexpr int netframe_jitter_p50 = 70;
    inline constexpr int netframe_jitter_p99 = 71;
    inline constexpr int interval_peakjitter_p50 = 72;
    inline constexpr int interval_peakjitter_p95 = 73;
    inline constexpr int packet_misdelivery_rate_p50_x4 = 74;
    inline constexpr int packet_misdelivery_rate_p95_x4 = 75;
    inline constexpr int net_ping_p5 = 80;
    inline constexpr int net_ping_p50 = 81;
    inline constexpr int net_ping_p95 = 82;
    inline constexpr int msgproc_usec_p50 = 90;
    inline constexpr int msgproc_usec_p95 = 91;
    inline constexpr int msgproc_usec_p99 = 92;
    inline constexpr int msgproc_usec_max = 93;
    inline constexpr int msgproc_usec_avg_p50 = 94;
    inline constexpr int msgproc_usec_avg_p95 = 95;
    inline constexpr int msgproc_usec_avg_p99 = 96;
    inline constexpr int msgproc_usec_avg_max = 97;
    inline constexpr int queuedmsgs_p50 = 100;
    inline constexpr int queuedmsgs_p95 = 101;
    inline constexpr int queuedmsgs_p99 = 102;
    inline constexpr int queuedmsgs_max = 103;
} // namespace CMsgSource2NetworkFlowQuality_fields

namespace CMsgSource2PlayStatsPackedRecordList_fields {
    inline constexpr int field_name = 1;
    inline constexpr int field_type = 2;
} // namespace CMsgSource2PlayStatsPackedRecordList_fields

namespace CMsgSource2SystemSpecs_fields {
    inline constexpr int cpu_id = 1;
    inline constexpr int cpu_brand = 2;
    inline constexpr int cpu_model = 3;
    inline constexpr int cpu_num_physical = 4;
    inline constexpr int cpu_num_logical = 5;
    inline constexpr int cpu_num_performance = 6;
    inline constexpr int cpu_num_efficiency = 7;
    inline constexpr int ram_physical_total_mb = 21;
    inline constexpr int gpu_rendersystem_dll_name = 41;
    inline constexpr int gpu_vendor_id = 42;
    inline constexpr int gpu_driver_name = 43;
    inline constexpr int gpu_driver_version_high = 44;
    inline constexpr int gpu_driver_version_low = 45;
    inline constexpr int gpu_dx_support_level = 46;
    inline constexpr int gpu_texture_memory_size_mb = 47;
    inline constexpr int backbuffer_width = 51;
    inline constexpr int backbuffer_height = 52;
    inline constexpr int thread_pool_workers = 61;
} // namespace CMsgSource2SystemSpecs_fields

namespace CMsgSource2VProfLiteReport_fields {
    inline constexpr int total = 1;
    inline constexpr int items = 2;
    inline constexpr int discarded_frames = 3;
} // namespace CMsgSource2VProfLiteReport_fields

namespace CMsgSource2VProfLiteReportItem_fields {
    inline constexpr int name = 1;
    inline constexpr int active_samples = 2;
    inline constexpr int active_samples_1secmax = 4;
    inline constexpr int usec_max = 3;
    inline constexpr int usec_avg_active = 11;
    inline constexpr int usec_p50_active = 12;
    inline constexpr int usec_p99_active = 13;
    inline constexpr int usec_avg_all = 21;
    inline constexpr int usec_p50_all = 22;
    inline constexpr int usec_p99_all = 23;
    inline constexpr int usec_1secmax_avg_active = 31;
    inline constexpr int usec_1secmax_p50_active = 32;
    inline constexpr int usec_1secmax_p95_active = 33;
    inline constexpr int usec_1secmax_p99_active = 34;
    inline constexpr int usec_1secmax_avg_all = 41;
    inline constexpr int usec_1secmax_p50_all = 42;
    inline constexpr int usec_1secmax_p95_all = 43;
    inline constexpr int usec_1secmax_p99_all = 44;
} // namespace CMsgSource2VProfLiteReportItem_fields

namespace CMsgSpectateFriendGame_fields {
    inline constexpr int steam_id = 1;
    inline constexpr int live = 2;
} // namespace CMsgSpectateFriendGame_fields

namespace CMsgSpectatorLobbyGameDetails_fields {
    inline constexpr int team_id = 1;
    inline constexpr int team_name = 2;
    inline constexpr int team_logo = 3;
} // namespace CMsgSpectatorLobbyGameDetails_fields

namespace CMsgSpectatorLobbyListResponse_fields {
    inline constexpr int lobby_id = 1;
    inline constexpr int game_name = 2;
    inline constexpr int requires_pass_key = 3;
    inline constexpr int leader_account_id = 4;
    inline constexpr int member_count = 5;
    inline constexpr int game_details = 7;
} // namespace CMsgSpectatorLobbyListResponse_fields

namespace CMsgSpendWager_fields {
    inline constexpr int account_id = 1;
    inline constexpr int wager = 2;
    inline constexpr int wager_token_item_id = 3;
} // namespace CMsgSpendWager_fields

namespace CMsgStartFindingMatch_fields {
    inline constexpr int key = 1;
    inline constexpr int matchgroups = 2;
    inline constexpr int client_version = 3;
    inline constexpr int game_modes = 4;
    inline constexpr int match_type = 6;
    inline constexpr int matchlanguages = 7;
    inline constexpr int team_id = 8;
    inline constexpr int game_language_enum = 10;
    inline constexpr int game_language_name = 11;
    inline constexpr int ping_data = 12;
    inline constexpr int region_select_flags = 13;
    inline constexpr int solo_queue = 14;
    inline constexpr int steam_clan_account_id = 16;
    inline constexpr int is_challenge_match = 17;
    inline constexpr int lane_selection_flags = 18;
    inline constexpr int high_priority_disabled = 19;
    inline constexpr int disable_experimental_gameplay = 20;
    inline constexpr int custom_game_difficulty_mask = 21;
    inline constexpr int bot_difficulty_mask = 22;
    inline constexpr int bot_script_index_mask = 23;
    inline constexpr int custom_game_difficulty_level = 24;
} // namespace CMsgStartFindingMatch_fields

namespace CMsgStartFindingMatchResult_fields {
    inline constexpr int legacy_generic_eresult = 1;
    inline constexpr int result = 2;
    inline constexpr int error_token = 3;
    inline constexpr int debug_message = 4;
    inline constexpr int responsible_party_members = 5;
    inline constexpr int result_metadata = 6;
} // namespace CMsgStartFindingMatchResult_fields

namespace CMsgSteamLearnAbilitySkill_fields {
    inline constexpr int ability_id = 1;
    inline constexpr int skilled_abilities = 2;
    inline constexpr int game_time = 3;
    inline constexpr int is_using_dota_plus = 4;
} // namespace CMsgSteamLearnAbilitySkill_fields

namespace CMsgSteamLearnAccessTokens_fields {
    inline constexpr int data_source_id = 1;
    inline constexpr int access_token = 2;
} // namespace CMsgSteamLearnAccessTokens_fields

namespace CMsgSteamLearnData_fields {
    inline constexpr int data_source_id = 1;
    inline constexpr int keys = 2;
    inline constexpr int data_object = 3;
} // namespace CMsgSteamLearnData_fields

namespace CMsgSteamLearnDataElement_fields {
    inline constexpr int name = 1;
    inline constexpr int data_int32s = 20;
    inline constexpr int data_floats = 21;
    inline constexpr int data_bools = 22;
    inline constexpr int data_strings = 23;
    inline constexpr int data_objects = 24;
} // namespace CMsgSteamLearnDataElement_fields

namespace CMsgSteamLearnDataList_fields {
    inline constexpr int data = 1;
} // namespace CMsgSteamLearnDataList_fields

namespace CMsgSteamLearnDataObject_fields {
    inline constexpr int elements = 1;
} // namespace CMsgSteamLearnDataObject_fields

namespace CMsgSteamLearnDataSource_fields {
    inline constexpr int id = 1;
    inline constexpr int name = 2;
    inline constexpr int version = 3;
    inline constexpr int source_description = 4;
    inline constexpr int structure = 5;
    inline constexpr int structure_crc = 6;
    inline constexpr int cache_duration_seconds = 7;
} // namespace CMsgSteamLearnDataSource_fields

namespace CMsgSteamLearnDataSourceDescElement_fields {
    inline constexpr int name = 1;
    inline constexpr int data_type = 2;
    inline constexpr int object = 3;
    inline constexpr int count = 4;
} // namespace CMsgSteamLearnDataSourceDescElement_fields

namespace CMsgSteamLearnDataSourceDescObject_fields {
    inline constexpr int elements = 1;
} // namespace CMsgSteamLearnDataSourceDescObject_fields

namespace CMsgSteamLearnItemPurchaseV7_fields {
    inline constexpr int item_id = 1;
    inline constexpr int purchase_history = 2;
} // namespace CMsgSteamLearnItemPurchaseV7_fields

namespace CMsgSteamLearnMatchHeroV6_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int facet = 2;
    inline constexpr int hero_and_facet = 3;
    inline constexpr int lane = 4;
    inline constexpr int position = 5;
    inline constexpr int allied_hero_and_facet = 6;
    inline constexpr int enemy_hero_and_facet = 7;
} // namespace CMsgSteamLearnMatchHeroV6_fields

namespace CMsgSteamLearnMatchHeroV8_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int lane = 2;
    inline constexpr int position = 3;
    inline constexpr int allied_heroes = 4;
    inline constexpr int enemy_heroes = 5;
} // namespace CMsgSteamLearnMatchHeroV8_fields

namespace CMsgSteamLearnMatchHeroesV3_fields {
    inline constexpr int radiant_hero_ids = 1;
    inline constexpr int dire_hero_ids = 2;
    inline constexpr int radiant_lanes = 3;
    inline constexpr int dire_lanes = 4;
    inline constexpr int radiant_hero_facets = 5;
    inline constexpr int dire_hero_facets = 6;
    inline constexpr int radiant_positions = 7;
    inline constexpr int dire_positions = 8;
} // namespace CMsgSteamLearnMatchHeroesV3_fields

namespace CMsgSteamLearnMatchHeroesV4_fields {
    inline constexpr int radiant_hero_ids = 1;
    inline constexpr int dire_hero_ids = 2;
    inline constexpr int radiant_lanes = 3;
    inline constexpr int dire_lanes = 4;
    inline constexpr int radiant_positions = 5;
    inline constexpr int dire_positions = 6;
} // namespace CMsgSteamLearnMatchHeroesV4_fields

namespace CMsgSteamLearnMatchInfo_fields {
    inline constexpr int average_mmr = 1;
    inline constexpr int radiant_won = 2;
    inline constexpr int duration = 3;
    inline constexpr int game_mode = 4;
    inline constexpr int lobby_type = 5;
} // namespace CMsgSteamLearnMatchInfo_fields

namespace CMsgSteamLearnMatchInfoPlayer_fields {
    inline constexpr int average_mmr = 1;
    inline constexpr int team_won = 2;
    inline constexpr int duration = 3;
    inline constexpr int game_mode = 4;
    inline constexpr int lobby_type = 5;
    inline constexpr int player_mmr = 6;
} // namespace CMsgSteamLearnMatchInfoPlayer_fields

namespace CMsgSteamLearnMatchInfoTeam_fields {
    inline constexpr int prematch_mmr = 1;
    inline constexpr int prematch_rank_uncertainty = 2;
    inline constexpr int prematch_behavior_score = 3;
    inline constexpr int prematch_comm_score = 4;
    inline constexpr int num_players_in_party = 5;
} // namespace CMsgSteamLearnMatchInfoTeam_fields

namespace CMsgSteamLearnMatchStateV5_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int net_worth = 2;
    inline constexpr int level = 3;
    inline constexpr int deaths = 4;
    inline constexpr int respawn_time = 5;
    inline constexpr int has_buyback = 6;
    inline constexpr int has_aegis = 7;
    inline constexpr int has_rapier = 8;
    inline constexpr int distance = 9;
    inline constexpr int hero_facet = 10;
} // namespace CMsgSteamLearnMatchStateV5_fields

namespace CMsgSteamLearnNeutralItemPurchaseV4_fields {
    inline constexpr int tier = 1;
    inline constexpr int trinket_options = 2;
    inline constexpr int enhancement_options = 3;
    inline constexpr int trinket_id = 4;
    inline constexpr int enhancement_id = 5;
} // namespace CMsgSteamLearnNeutralItemPurchaseV4_fields

namespace CMsgSteamLearnNeutralItemPurchaseV6_fields {
    inline constexpr int tier = 1;
    inline constexpr int trinket_options = 2;
    inline constexpr int enhancement_options = 3;
    inline constexpr int trinket_id = 4;
    inline constexpr int enhancement_id = 5;
} // namespace CMsgSteamLearnNeutralItemPurchaseV6_fields

namespace CMsgSteamLearnPlayerMatchState_fields {
    inline constexpr int net_worth = 1;
    inline constexpr int level = 2;
    inline constexpr int deaths = 3;
    inline constexpr int respawn_time = 4;
    inline constexpr int has_buyback = 5;
    inline constexpr int has_aegis = 6;
    inline constexpr int has_rapier = 7;
    inline constexpr int team_net_worth = 8;
    inline constexpr int enemy_team_net_worth = 9;
    inline constexpr int team_kills = 10;
    inline constexpr int enemy_team_kills = 11;
    inline constexpr int game_time = 12;
} // namespace CMsgSteamLearnPlayerMatchState_fields

namespace CMsgSteamLearnPlayerTimedStats_fields {
    inline constexpr int game_time = 1;
    inline constexpr int kills = 2;
    inline constexpr int deaths = 3;
    inline constexpr int assists = 4;
    inline constexpr int experience = 5;
    inline constexpr int last_hits = 6;
    inline constexpr int denies = 7;
    inline constexpr int net_worth = 8;
    inline constexpr int idle_time = 9;
    inline constexpr int commands_issued = 10;
    inline constexpr int sentry_wards_placed = 11;
    inline constexpr int observer_wards_placed = 12;
} // namespace CMsgSteamLearnPlayerTimedStats_fields

namespace CMsgSteamLearnPreGameItemPurchase_fields {
    inline constexpr int purchase_history = 1;
    inline constexpr int item_id = 2;
} // namespace CMsgSteamLearnPreGameItemPurchase_fields

namespace CMsgSteamLearnPreGameItemPurchases_fields {
    inline constexpr int item_ids = 1;
    inline constexpr int is_radiant_team = 2;
    inline constexpr int is_using_dota_plus = 3;
} // namespace CMsgSteamLearnPreGameItemPurchases_fields

namespace CMsgSteamLearnServerInfo_fields {
    inline constexpr int project_id = 1;
    inline constexpr int snapshot_published_version = 2;
    inline constexpr int inference_published_version = 3;
    inline constexpr int snapshot_percentage = 6;
    inline constexpr int snapshot_enabled = 7;
} // namespace CMsgSteamLearnServerInfo_fields

namespace CMsgSteamLearnWardPlacement_fields {
    inline constexpr int x = 1;
    inline constexpr int y = 2;
} // namespace CMsgSteamLearnWardPlacement_fields

namespace CMsgSteamLearn_BatchOperation_Request_fields {
    inline constexpr int cache_data_requests = 1;
    inline constexpr int snapshot_requests = 2;
    inline constexpr int inference_requests = 3;
} // namespace CMsgSteamLearn_BatchOperation_Request_fields

namespace CMsgSteamLearn_BatchOperation_Response_fields {
    inline constexpr int cache_data_responses = 1;
    inline constexpr int snapshot_responses = 2;
    inline constexpr int inference_responses = 3;
} // namespace CMsgSteamLearn_BatchOperation_Response_fields

namespace CMsgSteamLearn_CacheData_Request_fields {
    inline constexpr int access_token = 1;
    inline constexpr int data = 3;
} // namespace CMsgSteamLearn_CacheData_Request_fields

namespace CMsgSteamLearn_CacheData_Response_fields {
    inline constexpr int cache_data_result = 1;
} // namespace CMsgSteamLearn_CacheData_Response_fields

namespace CMsgSteamLearn_GetAccessTokens_Request_fields {
    inline constexpr int appid = 1;
} // namespace CMsgSteamLearn_GetAccessTokens_Request_fields

namespace CMsgSteamLearn_GetAccessTokens_Response_fields {
    inline constexpr int result = 1;
    inline constexpr int access_tokens = 2;
} // namespace CMsgSteamLearn_GetAccessTokens_Response_fields

namespace CMsgSteamLearn_InferenceBackend_Response_fields {
    inline constexpr int value = 1;
} // namespace CMsgSteamLearn_InferenceBackend_Response_fields

namespace CMsgSteamLearn_InferenceMetadataBackend_Request_fields {
    inline constexpr int project_id = 1;
    inline constexpr int fetch_id = 2;
} // namespace CMsgSteamLearn_InferenceMetadataBackend_Request_fields

namespace CMsgSteamLearn_InferenceMetadata_Request_fields {
    inline constexpr int access_token = 1;
    inline constexpr int project_id = 3;
    inline constexpr int published_version = 4;
    inline constexpr int override_train_id = 5;
} // namespace CMsgSteamLearn_InferenceMetadata_Request_fields

namespace CMsgSteamLearn_InferenceMetadata_Response_fields {
    inline constexpr int min_row = 1;
    inline constexpr int max_row = 2;
} // namespace CMsgSteamLearn_InferenceMetadata_Response_fields

namespace CMsgSteamLearn_Inference_Request_fields {
    inline constexpr int access_token = 1;
    inline constexpr int project_id = 3;
    inline constexpr int published_version = 4;
    inline constexpr int override_train_id = 5;
    inline constexpr int data = 6;
    inline constexpr int additional_data = 7;
    inline constexpr int keys = 8;
    inline constexpr int named_inference = 9;
    inline constexpr int iterate_beam_search = 13;
    inline constexpr int debug_spew = 14;
} // namespace CMsgSteamLearn_Inference_Request_fields

namespace CMsgSteamLearn_Inference_Response_fields {
    inline constexpr int inference_result = 1;
    inline constexpr int backend_response = 2;
    inline constexpr int keys = 3;
} // namespace CMsgSteamLearn_Inference_Response_fields

namespace CMsgSteamLearn_RegisterDataSource_Request_fields {
    inline constexpr int access_token = 1;
    inline constexpr int data_source = 3;
} // namespace CMsgSteamLearn_RegisterDataSource_Request_fields

namespace CMsgSteamLearn_RegisterDataSource_Response_fields {
    inline constexpr int result = 1;
    inline constexpr int data_source = 2;
} // namespace CMsgSteamLearn_RegisterDataSource_Response_fields

namespace CMsgSteamLearn_SnapshotProject_Request_fields {
    inline constexpr int access_token = 1;
    inline constexpr int project_id = 3;
    inline constexpr int published_version = 7;
    inline constexpr int keys = 4;
    inline constexpr int data = 5;
    inline constexpr int pending_data_limit_seconds = 6;
} // namespace CMsgSteamLearn_SnapshotProject_Request_fields

namespace CMsgSteamLearn_SnapshotProject_Response_fields {
    inline constexpr int snapshot_result = 1;
} // namespace CMsgSteamLearn_SnapshotProject_Response_fields

namespace CMsgStickerHero_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int item_def_id = 2;
    inline constexpr int quality = 3;
    inline constexpr int source_item_id = 4;
} // namespace CMsgStickerHero_fields

namespace CMsgStickerHeroes_fields {
    inline constexpr int heroes = 1;
} // namespace CMsgStickerHeroes_fields

namespace CMsgStickerbook_fields {
    inline constexpr int pages = 1;
    inline constexpr int team_page_order_sequence = 2;
    inline constexpr int favorite_page_num = 3;
} // namespace CMsgStickerbook_fields

namespace CMsgStickerbookPage_fields {
    inline constexpr int page_num = 1;
    inline constexpr int event_id = 2;
    inline constexpr int team_id = 3;
    inline constexpr int stickers = 4;
    inline constexpr int page_type = 5;
} // namespace CMsgStickerbookPage_fields

namespace CMsgStickerbookSticker_fields {
    inline constexpr int item_def_id = 1;
    inline constexpr int sticker_num = 2;
    inline constexpr int quality = 3;
    inline constexpr int position_x = 4;
    inline constexpr int position_y = 5;
    inline constexpr int position_z = 8;
    inline constexpr int rotation = 6;
    inline constexpr int scale = 7;
    inline constexpr int source_item_id = 9;
    inline constexpr int depth_bias = 10;
} // namespace CMsgStickerbookSticker_fields

namespace CMsgStickerbookTeamPageOrderSequence_fields {
    inline constexpr int page_numbers = 1;
} // namespace CMsgStickerbookTeamPageOrderSequence_fields

namespace CMsgStopFindingMatch_fields {
    inline constexpr int accept_cooldown = 1;
} // namespace CMsgStopFindingMatch_fields

namespace CMsgSuccessfulHero_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int win_percent = 2;
    inline constexpr int longest_streak = 3;
} // namespace CMsgSuccessfulHero_fields

namespace CMsgSurvivorsUserData_fields {
    inline constexpr int key = 1;
    inline constexpr int value = 2;
} // namespace CMsgSurvivorsUserData_fields

namespace CMsgTEArmorRicochet_fields {
    inline constexpr int pos = 1;
    inline constexpr int dir = 2;
} // namespace CMsgTEArmorRicochet_fields

namespace CMsgTEBaseBeam_fields {
    inline constexpr int modelindex = 1;
    inline constexpr int haloindex = 2;
    inline constexpr int startframe = 3;
    inline constexpr int framerate = 4;
    inline constexpr int life = 5;
    inline constexpr int width = 6;
    inline constexpr int endwidth = 7;
    inline constexpr int fadelength = 8;
    inline constexpr int amplitude = 9;
    inline constexpr int color = 10;
    inline constexpr int speed = 11;
    inline constexpr int flags = 12;
} // namespace CMsgTEBaseBeam_fields

namespace CMsgTEBeamEntPoint_fields {
    inline constexpr int base = 1;
    inline constexpr int startentity = 2;
    inline constexpr int endentity = 3;
    inline constexpr int start = 4;
    inline constexpr int end = 5;
} // namespace CMsgTEBeamEntPoint_fields

namespace CMsgTEBeamEnts_fields {
    inline constexpr int base = 1;
    inline constexpr int startentity = 2;
    inline constexpr int endentity = 3;
} // namespace CMsgTEBeamEnts_fields

namespace CMsgTEBeamPoints_fields {
    inline constexpr int base = 1;
    inline constexpr int start = 2;
    inline constexpr int end = 3;
} // namespace CMsgTEBeamPoints_fields

namespace CMsgTEBeamRing_fields {
    inline constexpr int base = 1;
    inline constexpr int startentity = 2;
    inline constexpr int endentity = 3;
} // namespace CMsgTEBeamRing_fields

namespace CMsgTEBloodStream_fields {
    inline constexpr int origin = 1;
    inline constexpr int direction = 2;
    inline constexpr int color = 3;
    inline constexpr int amount = 4;
} // namespace CMsgTEBloodStream_fields

namespace CMsgTEBubbleTrail_fields {
    inline constexpr int mins = 1;
    inline constexpr int maxs = 2;
    inline constexpr int waterz = 3;
    inline constexpr int count = 4;
    inline constexpr int speed = 5;
} // namespace CMsgTEBubbleTrail_fields

namespace CMsgTEBubbles_fields {
    inline constexpr int mins = 1;
    inline constexpr int maxs = 2;
    inline constexpr int height = 3;
    inline constexpr int count = 4;
    inline constexpr int speed = 5;
} // namespace CMsgTEBubbles_fields

namespace CMsgTEDecal_fields {
    inline constexpr int origin = 1;
    inline constexpr int start = 2;
    inline constexpr int entity = 3;
    inline constexpr int hitbox = 4;
    inline constexpr int index = 5;
} // namespace CMsgTEDecal_fields

namespace CMsgTEDust_fields {
    inline constexpr int origin = 1;
    inline constexpr int size = 2;
    inline constexpr int speed = 3;
    inline constexpr int direction = 4;
} // namespace CMsgTEDust_fields

namespace CMsgTEEffectDispatch_fields {
    inline constexpr int effectdata = 1;
} // namespace CMsgTEEffectDispatch_fields

namespace CMsgTEEnergySplash_fields {
    inline constexpr int pos = 1;
    inline constexpr int dir = 2;
    inline constexpr int explosive = 3;
} // namespace CMsgTEEnergySplash_fields

namespace CMsgTEExplosion_fields {
    inline constexpr int origin = 1;
    inline constexpr int flags = 3;
    inline constexpr int normal = 4;
    inline constexpr int radius = 6;
    inline constexpr int magnitude = 7;
    inline constexpr int affect_ragdolls = 9;
    inline constexpr int sound_name = 10;
    inline constexpr int explosion_type = 11;
    inline constexpr int explosion_type_name = 15;
    inline constexpr int create_debris = 12;
    inline constexpr int debris_origin = 13;
    inline constexpr int debris_surfaceprop = 14;
} // namespace CMsgTEExplosion_fields

namespace CMsgTEFizz_fields {
    inline constexpr int entity = 1;
    inline constexpr int density = 2;
    inline constexpr int current = 3;
} // namespace CMsgTEFizz_fields

namespace CMsgTEGlowSprite_fields {
    inline constexpr int origin = 1;
    inline constexpr int scale = 2;
    inline constexpr int life = 3;
    inline constexpr int brightness = 4;
} // namespace CMsgTEGlowSprite_fields

namespace CMsgTEImpact_fields {
    inline constexpr int origin = 1;
    inline constexpr int normal = 2;
    inline constexpr int type = 3;
} // namespace CMsgTEImpact_fields

namespace CMsgTELargeFunnel_fields {
    inline constexpr int origin = 1;
    inline constexpr int reversed = 2;
} // namespace CMsgTELargeFunnel_fields

namespace CMsgTEMuzzleFlash_fields {
    inline constexpr int origin = 1;
    inline constexpr int angles = 2;
    inline constexpr int scale = 3;
    inline constexpr int type = 4;
} // namespace CMsgTEMuzzleFlash_fields

namespace CMsgTEPhysicsProp_fields {
    inline constexpr int origin = 1;
    inline constexpr int velocity = 2;
    inline constexpr int angles = 3;
    inline constexpr int skin = 4;
    inline constexpr int flags = 5;
    inline constexpr int effects = 6;
    inline constexpr int color = 7;
    inline constexpr int modelindex = 8;
    inline constexpr int unused_breakmodelsnottomake = 9;
    inline constexpr int scale = 10;
    inline constexpr int dmgpos = 11;
    inline constexpr int dmgdir = 12;
    inline constexpr int dmgtype = 13;
} // namespace CMsgTEPhysicsProp_fields

namespace CMsgTEShatterSurface_fields {
    inline constexpr int origin = 1;
    inline constexpr int angles = 2;
    inline constexpr int force = 3;
    inline constexpr int forcepos = 4;
    inline constexpr int width = 5;
    inline constexpr int height = 6;
    inline constexpr int shardsize = 7;
    inline constexpr int surfacetype = 8;
    inline constexpr int frontcolor = 9;
    inline constexpr int backcolor = 10;
} // namespace CMsgTEShatterSurface_fields

namespace CMsgTESmoke_fields {
    inline constexpr int origin = 1;
    inline constexpr int scale = 2;
} // namespace CMsgTESmoke_fields

namespace CMsgTESparks_fields {
    inline constexpr int origin = 1;
    inline constexpr int magnitude = 2;
    inline constexpr int length = 3;
    inline constexpr int direction = 4;
} // namespace CMsgTESparks_fields

namespace CMsgTEWorldDecal_fields {
    inline constexpr int origin = 1;
    inline constexpr int normal = 2;
    inline constexpr int index = 3;
} // namespace CMsgTEWorldDecal_fields

namespace CMsgTalentContentAssetStatus_fields {
    inline constexpr int asset_type = 1;
    inline constexpr int asset_index = 2;
    inline constexpr int asset_status = 3;
    inline constexpr int revision = 4;
} // namespace CMsgTalentContentAssetStatus_fields

namespace CMsgTalentWinRates_fields {
    inline constexpr int last_run = 1;
    inline constexpr int ability_id = 2;
    inline constexpr int game_count = 3;
    inline constexpr int win_count = 4;
} // namespace CMsgTalentWinRates_fields

namespace CMsgTeamFanContentAssetStatus_fields {
    inline constexpr int asset_type = 1;
    inline constexpr int asset_index = 2;
    inline constexpr int asset_status = 3;
    inline constexpr int crc = 4;
} // namespace CMsgTeamFanContentAssetStatus_fields

namespace CMsgTeamFanContentAutographStatus_fields {
    inline constexpr int pro_name = 1;
    inline constexpr int account_id = 2;
    inline constexpr int timestamp = 3;
    inline constexpr int file = 4;
} // namespace CMsgTeamFanContentAutographStatus_fields

namespace CMsgTeamFanContentStatus_fields {
    inline constexpr int name = 1;
    inline constexpr int team_id = 2;
    inline constexpr int logo_url = 3;
    inline constexpr int status = 4;
    inline constexpr int timestamp = 5;
    inline constexpr int ugc_logo = 7;
    inline constexpr int workshop_account_id = 8;
    inline constexpr int abbreviation = 9;
    inline constexpr int voiceline_count = 10;
    inline constexpr int spray_count = 11;
    inline constexpr int emoticon_count = 12;
    inline constexpr int wallpaper_count = 13;
    inline constexpr int comment = 14;
    inline constexpr int comment_timestamp = 15;
    inline constexpr int asset_status = 16;
    inline constexpr int email_timestamp = 17;
    inline constexpr int email_tier = 18;
    inline constexpr int languages = 19;
} // namespace CMsgTeamFanContentStatus_fields

namespace CMsgTeamFanfare_fields {
    inline constexpr int match_id = 1;
} // namespace CMsgTeamFanfare_fields

namespace CMsgTournamentItemEvent_fields {
    inline constexpr int killer_account_id = 1;
    inline constexpr int victim_account_id = 2;
    inline constexpr int event_type = 3;
    inline constexpr int tv_delay = 4;
    inline constexpr int dota_time = 5;
    inline constexpr int loot_list = 7;
    inline constexpr int event_team = 8;
    inline constexpr int multi_kill_count = 9;
    inline constexpr int winner_score = 10;
    inline constexpr int loser_score = 11;
    inline constexpr int hero_statues = 12;
} // namespace CMsgTournamentItemEvent_fields

namespace CMsgTournamentItemEventResponse_fields {
    inline constexpr int event_type = 1;
    inline constexpr int viewers_granted = 6;
} // namespace CMsgTournamentItemEventResponse_fields

namespace CMsgTrackedStat_fields {
    inline constexpr int tracked_stat_id = 1;
    inline constexpr int tracked_stat_value = 2;
} // namespace CMsgTrackedStat_fields

namespace CMsgTransform_fields {
    inline constexpr int position = 1;
    inline constexpr int scale = 2;
    inline constexpr int orientation = 3;
} // namespace CMsgTransform_fields

namespace CMsgUnderDraftData_fields {
    inline constexpr int slot_id = 1;
    inline constexpr int hero_id = 2;
    inline constexpr int stars = 3;
} // namespace CMsgUnderDraftData_fields

namespace CMsgUpgradeLeagueItem_fields {
    inline constexpr int match_id = 1;
    inline constexpr int league_id = 2;
} // namespace CMsgUpgradeLeagueItem_fields

namespace CMsgUseItem_fields {
    inline constexpr int item_id = 1;
    inline constexpr int target_steam_id = 2;
    inline constexpr int gift__potential_targets = 3;
    inline constexpr int duel__class_lock = 4;
    inline constexpr int initiator_steam_id = 5;
    inline constexpr int itempack__ack_immediately = 6;
} // namespace CMsgUseItem_fields

namespace CMsgUseMultipleItems_fields {
    inline constexpr int item_ids = 1;
} // namespace CMsgUseMultipleItems_fields

namespace CMsgUserEventPoints_fields {
    inline constexpr int account_id = 1;
    inline constexpr int event_id = 2;
    inline constexpr int total_points = 3;
    inline constexpr int total_premium_points = 4;
    inline constexpr int points = 5;
    inline constexpr int premium_points = 6;
    inline constexpr int completed_actions = 7;
    inline constexpr int owned = 8;
    inline constexpr int active_season_id = 9;
} // namespace CMsgUserEventPoints_fields

namespace CMsgVDebugGameSessionIDEvent_fields {
    inline constexpr int clientid = 1;
    inline constexpr int gamesessionid = 2;
} // namespace CMsgVDebugGameSessionIDEvent_fields

namespace CMsgVector_fields {
    inline constexpr int x = 1;
    inline constexpr int y = 2;
    inline constexpr int z = 3;
    inline constexpr int w = 4;
} // namespace CMsgVector_fields

namespace CMsgVector2D_fields {
    inline constexpr int x = 1;
    inline constexpr int y = 2;
} // namespace CMsgVector2D_fields

namespace CMsgVoiceAudio_fields {
    inline constexpr int format = 1;
    inline constexpr int voice_data = 2;
    inline constexpr int sequence_bytes = 3;
    inline constexpr int section_number = 4;
    inline constexpr int sample_rate = 5;
    inline constexpr int uncompressed_sample_offset = 6;
    inline constexpr int num_packets = 7;
    inline constexpr int packet_offsets = 8;
    inline constexpr int voice_level = 9;
} // namespace CMsgVoiceAudio_fields

namespace CMsgWatchGame_fields {
    inline constexpr int server_steamid = 1;
    inline constexpr int client_version = 2;
    inline constexpr int watch_server_steamid = 3;
    inline constexpr int lobby_id = 4;
    inline constexpr int regions = 5;
} // namespace CMsgWatchGame_fields

namespace CMsgWebAPIKey_fields {
    inline constexpr int status = 1;
    inline constexpr int account_id = 2;
    inline constexpr int publisher_group_id = 3;
    inline constexpr int key_id = 4;
    inline constexpr int domain = 5;
} // namespace CMsgWebAPIKey_fields

namespace CMsgWebAPIRequest_fields {
    inline constexpr int interface_name = 2;
    inline constexpr int method_name = 3;
    inline constexpr int version = 4;
    inline constexpr int api_key = 5;
    inline constexpr int request = 6;
    inline constexpr int routing_app_id = 7;
} // namespace CMsgWebAPIRequest_fields

namespace CMsgWeekendTourneyOpts_fields {
    inline constexpr int participating = 1;
    inline constexpr int division_id = 2;
    inline constexpr int buyin = 3;
    inline constexpr int skill_level = 4;
    inline constexpr int match_groups = 5;
    inline constexpr int team_id = 6;
    inline constexpr int pickup_team_name = 7;
    inline constexpr int pickup_team_logo = 8;
} // namespace CMsgWeekendTourneyOpts_fields

namespace CMsgWeekendTourneySchedule_fields {
    inline constexpr int division_code = 1;
    inline constexpr int time_window_open = 2;
    inline constexpr int time_window_close = 3;
    inline constexpr int time_window_open_next = 4;
    inline constexpr int trophy_id = 5;
    inline constexpr int free_weekend = 6;
} // namespace CMsgWeekendTourneySchedule_fields

namespace CMsg_CVars_fields {
    inline constexpr int name = 1;
    inline constexpr int value = 2;
} // namespace CMsg_CVars_fields

namespace CNETMsg_DebugOverlay_fields {
    inline constexpr int etype = 1;
    inline constexpr int vectors = 2;
    inline constexpr int colors = 3;
    inline constexpr int dimensions = 4;
    inline constexpr int times = 5;
    inline constexpr int bools = 6;
    inline constexpr int uint64s = 7;
    inline constexpr int strings = 8;
} // namespace CNETMsg_DebugOverlay_fields

namespace CNETMsg_SetConVar_fields {
    inline constexpr int convars = 1;
} // namespace CNETMsg_SetConVar_fields

namespace CNETMsg_SignonState_fields {
    inline constexpr int signon_state = 1;
    inline constexpr int spawn_count = 2;
    inline constexpr int num_server_players = 3;
    inline constexpr int players_networkids = 4;
    inline constexpr int map_name = 5;
    inline constexpr int addons = 6;
} // namespace CNETMsg_SignonState_fields

namespace CNETMsg_SpawnGroup_Load_fields {
    inline constexpr int worldname = 1;
    inline constexpr int entitylumpname = 2;
    inline constexpr int entityfiltername = 3;
    inline constexpr int spawngrouphandle = 4;
    inline constexpr int spawngroupownerhandle = 5;
    inline constexpr int world_offset_pos = 6;
    inline constexpr int world_offset_angle = 7;
    inline constexpr int spawngroupmanifest = 8;
    inline constexpr int flags = 9;
    inline constexpr int tickcount = 10;
    inline constexpr int manifestincomplete = 11;
    inline constexpr int localnamefixup = 12;
    inline constexpr int parentnamefixup = 13;
    inline constexpr int manifestloadpriority = 14;
    inline constexpr int worldgroupid = 15;
    inline constexpr int creationsequence = 16;
    inline constexpr int savegamefilename = 17;
    inline constexpr int spawngroupparenthandle = 18;
    inline constexpr int leveltransition = 19;
    inline constexpr int worldgroupname = 20;
} // namespace CNETMsg_SpawnGroup_Load_fields

namespace CNETMsg_SpawnGroup_LoadCompleted_fields {
    inline constexpr int spawngrouphandle = 1;
} // namespace CNETMsg_SpawnGroup_LoadCompleted_fields

namespace CNETMsg_SpawnGroup_ManifestUpdate_fields {
    inline constexpr int spawngrouphandle = 1;
    inline constexpr int spawngroupmanifest = 2;
    inline constexpr int manifestincomplete = 3;
} // namespace CNETMsg_SpawnGroup_ManifestUpdate_fields

namespace CNETMsg_SpawnGroup_SetCreationTick_fields {
    inline constexpr int spawngrouphandle = 1;
    inline constexpr int tickcount = 2;
    inline constexpr int creationsequence = 3;
} // namespace CNETMsg_SpawnGroup_SetCreationTick_fields

namespace CNETMsg_SpawnGroup_Unload_fields {
    inline constexpr int spawngrouphandle = 1;
    inline constexpr int flags = 2;
    inline constexpr int tickcount = 3;
} // namespace CNETMsg_SpawnGroup_Unload_fields

namespace CNETMsg_SplitScreenUser_fields {
    inline constexpr int slot = 1;
} // namespace CNETMsg_SplitScreenUser_fields

namespace CNETMsg_StringCmd_fields {
    inline constexpr int command = 1;
    inline constexpr int prediction_sync = 2;
} // namespace CNETMsg_StringCmd_fields

namespace CNETMsg_Tick_fields {
    inline constexpr int tick = 1;
    inline constexpr int host_computationtime = 4;
    inline constexpr int host_computationtime_std_deviation = 5;
    inline constexpr int legacy_host_loss = 7;
    inline constexpr int host_unfiltered_frametime = 8;
    inline constexpr int hltv_replay_flags = 9;
    inline constexpr int expected_long_tick = 10;
    inline constexpr int expected_long_tick_reason = 11;
    inline constexpr int host_frame_dropped_pct_x10 = 12;
    inline constexpr int host_frame_irregular_arrival_pct_x10 = 13;
} // namespace CNETMsg_Tick_fields

namespace COAuthToken_ImplicitGrantNoPrompt_Request_fields {
    inline constexpr int clientid = 1;
} // namespace COAuthToken_ImplicitGrantNoPrompt_Request_fields

namespace COAuthToken_ImplicitGrantNoPrompt_Response_fields {
    inline constexpr int access_token = 1;
    inline constexpr int redirect_uri = 2;
} // namespace COAuthToken_ImplicitGrantNoPrompt_Response_fields

namespace CP2P_Ping_fields {
    inline constexpr int send_time = 1;
    inline constexpr int is_reply = 2;
} // namespace CP2P_Ping_fields

namespace CP2P_TextMessage_fields {
    inline constexpr int text = 1;
} // namespace CP2P_TextMessage_fields

namespace CP2P_VRAvatarPosition_fields {
    inline constexpr int pos = 1;
    inline constexpr int ang = 2;
} // namespace CP2P_VRAvatarPosition_fields

namespace CP2P_WatchSynchronization_fields {
    inline constexpr int demo_tick = 1;
    inline constexpr int paused = 2;
    inline constexpr int tv_listen_voice_indices = 3;
    inline constexpr int dota_spectator_mode = 4;
    inline constexpr int dota_spectator_watching_broadcaster = 5;
    inline constexpr int dota_spectator_hero_index = 6;
    inline constexpr int dota_spectator_autospeed = 7;
    inline constexpr int dota_replay_speed = 8;
} // namespace CP2P_WatchSynchronization_fields

namespace CPartySearchClientParty_fields {
    inline constexpr int party_id = 1;
    inline constexpr int beacon_type = 2;
    inline constexpr int party_members = 3;
} // namespace CPartySearchClientParty_fields

namespace CPlayer_AddFriend_Request_fields {
    inline constexpr int steamid = 1;
} // namespace CPlayer_AddFriend_Request_fields

namespace CPlayer_AddFriend_Response_fields {
    inline constexpr int invite_sent = 1;
    inline constexpr int friend_relationship = 2;
} // namespace CPlayer_AddFriend_Response_fields

namespace CPlayer_CommunityPreferences_fields {
    inline constexpr int hide_adult_content_violence = 1;
    inline constexpr int hide_adult_content_sex = 2;
    inline constexpr int parenthesize_nicknames = 4;
    inline constexpr int timestamp_updated = 3;
} // namespace CPlayer_CommunityPreferences_fields

namespace CPlayer_GetCommunityPreferences_Response_fields {
    inline constexpr int preferences = 1;
} // namespace CPlayer_GetCommunityPreferences_Response_fields

namespace CPlayer_GetFriendsGameplayInfo_Request_fields {
    inline constexpr int appid = 1;
} // namespace CPlayer_GetFriendsGameplayInfo_Request_fields

namespace CPlayer_GetFriendsGameplayInfo_Response_fields {
    inline constexpr int steamid = 1;
    inline constexpr int minutes_played = 2;
    inline constexpr int minutes_played_forever = 3;
} // namespace CPlayer_GetFriendsGameplayInfo_Response_fields

namespace CPlayer_GetGameBadgeLevels_Request_fields {
    inline constexpr int appid = 1;
} // namespace CPlayer_GetGameBadgeLevels_Request_fields

namespace CPlayer_GetGameBadgeLevels_Response_fields {
    inline constexpr int level = 1;
    inline constexpr int series = 2;
    inline constexpr int border_color = 3;
} // namespace CPlayer_GetGameBadgeLevels_Response_fields

namespace CPlayer_GetLastPlayedTimes_Request_fields {
    inline constexpr int min_last_played = 1;
} // namespace CPlayer_GetLastPlayedTimes_Request_fields

namespace CPlayer_GetLastPlayedTimes_Response_fields {
    inline constexpr int appid = 1;
    inline constexpr int last_playtime = 2;
    inline constexpr int playtime_2weeks = 3;
    inline constexpr int playtime_forever = 4;
    inline constexpr int first_playtime = 5;
} // namespace CPlayer_GetLastPlayedTimes_Response_fields

namespace CPlayer_GetMutualFriendsForIncomingInvites_Response_fields {
    inline constexpr int incoming_invite_mutual_friends_lists = 1;
} // namespace CPlayer_GetMutualFriendsForIncomingInvites_Response_fields

namespace CPlayer_GetNewSteamAnnouncementState_Request_fields {
    inline constexpr int language = 1;
} // namespace CPlayer_GetNewSteamAnnouncementState_Request_fields

namespace CPlayer_GetNewSteamAnnouncementState_Response_fields {
    inline constexpr int state = 1;
    inline constexpr int announcement_headline = 2;
    inline constexpr int announcement_url = 3;
    inline constexpr int time_posted = 4;
    inline constexpr int announcement_gid = 5;
} // namespace CPlayer_GetNewSteamAnnouncementState_Response_fields

namespace CPlayer_GetNicknameList_Response_fields {
    inline constexpr int accountid = 1;
    inline constexpr int nickname = 2;
} // namespace CPlayer_GetNicknameList_Response_fields

namespace CPlayer_GetPerFriendPreferences_Response_fields {
    inline constexpr int preferences = 1;
} // namespace CPlayer_GetPerFriendPreferences_Response_fields

namespace CPlayer_IgnoreFriend_Request_fields {
    inline constexpr int steamid = 1;
    inline constexpr int unignore = 2;
} // namespace CPlayer_IgnoreFriend_Request_fields

namespace CPlayer_IgnoreFriend_Response_fields {
    inline constexpr int friend_relationship = 1;
} // namespace CPlayer_IgnoreFriend_Response_fields

namespace CPlayer_IncomingInviteMutualFriendList_fields {
    inline constexpr int steamid = 1;
    inline constexpr int mutual_friend_account_ids = 2;
} // namespace CPlayer_IncomingInviteMutualFriendList_fields

namespace CPlayer_RemoveFriend_Request_fields {
    inline constexpr int steamid = 1;
} // namespace CPlayer_RemoveFriend_Request_fields

namespace CPlayer_RemoveFriend_Response_fields {
    inline constexpr int friend_relationship = 1;
} // namespace CPlayer_RemoveFriend_Response_fields

namespace CPlayer_SetCommunityPreferences_Request_fields {
    inline constexpr int preferences = 1;
} // namespace CPlayer_SetCommunityPreferences_Request_fields

namespace CPlayer_SetPerFriendPreferences_Request_fields {
    inline constexpr int preferences = 1;
} // namespace CPlayer_SetPerFriendPreferences_Request_fields

namespace CPlayer_UpdateSteamAnnouncementLastRead_Request_fields {
    inline constexpr int announcement_gid = 1;
    inline constexpr int time_posted = 2;
} // namespace CPlayer_UpdateSteamAnnouncementLastRead_Request_fields

namespace CPredictionEvent_Diagnostic_fields {
    inline constexpr int id = 1;
    inline constexpr int requested_sync = 2;
    inline constexpr int requested_player_index = 3;
    inline constexpr int execution_sync = 4;
} // namespace CPredictionEvent_Diagnostic_fields

namespace CPredictionEvent_StringCommand_fields {
    inline constexpr int command = 1;
} // namespace CPredictionEvent_StringCommand_fields

namespace CPredictionEvent_Teleport_fields {
    inline constexpr int origin = 1;
    inline constexpr int angles = 2;
    inline constexpr int drop_to_ground_range = 3;
    inline constexpr int velocity = 4;
} // namespace CPredictionEvent_Teleport_fields

namespace CProtoItemHeroStatue_fields {
    inline constexpr int hero_id = 1;
    inline constexpr int status_effect_index = 2;
    inline constexpr int sequence_name = 3;
    inline constexpr int cycle = 4;
    inline constexpr int wearable = 5;
    inline constexpr int inscription = 6;
    inline constexpr int style = 7;
    inline constexpr int tournament_drop = 8;
} // namespace CProtoItemHeroStatue_fields

namespace CProtoItemSocket_fields {
    inline constexpr int item_id = 1;
    inline constexpr int attr_def_index = 2;
    inline constexpr int required_type = 3;
    inline constexpr int required_hero = 4;
    inline constexpr int gem_def_index = 5;
    inline constexpr int not_tradable = 6;
    inline constexpr int required_item_slot = 7;
} // namespace CProtoItemSocket_fields

namespace CProtoItemSocket_AssetModifier_fields {
    inline constexpr int socket = 1;
    inline constexpr int asset_modifier = 2;
} // namespace CProtoItemSocket_AssetModifier_fields

namespace CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY_fields {
    inline constexpr int socket = 1;
    inline constexpr int asset_modifier = 2;
    inline constexpr int anim_modifier = 3;
    inline constexpr int ability_effect = 4;
} // namespace CProtoItemSocket_AssetModifier_DESERIALIZE_FROM_STRING_ONLY_fields

namespace CProtoItemSocket_Autograph_fields {
    inline constexpr int socket = 1;
    inline constexpr int autograph = 2;
    inline constexpr int autograph_id = 3;
    inline constexpr int autograph_score = 4;
} // namespace CProtoItemSocket_Autograph_fields

namespace CProtoItemSocket_Color_fields {
    inline constexpr int socket = 1;
    inline constexpr int red = 2;
    inline constexpr int green = 3;
    inline constexpr int blue = 4;
} // namespace CProtoItemSocket_Color_fields

namespace CProtoItemSocket_Effect_fields {
    inline constexpr int socket = 1;
    inline constexpr int effect = 2;
} // namespace CProtoItemSocket_Effect_fields

namespace CProtoItemSocket_Empty_fields {
    inline constexpr int socket = 1;
} // namespace CProtoItemSocket_Empty_fields

namespace CProtoItemSocket_Spectator_fields {
    inline constexpr int socket = 1;
    inline constexpr int games_viewed = 2;
    inline constexpr int corporation_id = 3;
    inline constexpr int league_id = 4;
    inline constexpr int team_id = 5;
} // namespace CProtoItemSocket_Spectator_fields

namespace CProtoItemSocket_StaticVisuals_fields {
    inline constexpr int socket = 1;
} // namespace CProtoItemSocket_StaticVisuals_fields

namespace CProtoItemSocket_Strange_fields {
    inline constexpr int socket = 1;
    inline constexpr int strange_type = 2;
    inline constexpr int strange_value = 3;
} // namespace CProtoItemSocket_Strange_fields

namespace CProtoItemSocket_Strange_DESERIALIZE_FROM_STRING_ONLY_fields {
    inline constexpr int socket = 1;
    inline constexpr int strange_type = 2;
    inline constexpr int strange_value = 3;
    inline constexpr int ability_effect = 4;
} // namespace CProtoItemSocket_Strange_DESERIALIZE_FROM_STRING_ONLY_fields

namespace CPublishedFile_GetDetails_Request_fields {
    inline constexpr int publishedfileids = 1;
    inline constexpr int includetags = 2;
    inline constexpr int includeadditionalpreviews = 3;
    inline constexpr int includechildren = 4;
    inline constexpr int includekvtags = 5;
    inline constexpr int includevotes = 6;
    inline constexpr int short_description = 8;
} // namespace CPublishedFile_GetDetails_Request_fields

namespace CPublishedFile_GetDetails_Response_fields {
    inline constexpr int publishedfiledetails = 1;
} // namespace CPublishedFile_GetDetails_Response_fields

namespace CPublishedFile_GetUserFiles_Request_fields {
    inline constexpr int appid = 1;
    inline constexpr int page = 3;
    inline constexpr int numperpage = 4;
    inline constexpr int sortmethod = 6;
    inline constexpr int totalonly = 7;
    inline constexpr int privacy = 9;
    inline constexpr int ids_only = 10;
    inline constexpr int requiredtags = 11;
    inline constexpr int excludedtags = 12;
} // namespace CPublishedFile_GetUserFiles_Request_fields

namespace CPublishedFile_GetUserFiles_Response_fields {
    inline constexpr int appid = 1;
    inline constexpr int name = 2;
    inline constexpr int shortcutid = 3;
    inline constexpr int private_ = 4;
} // namespace CPublishedFile_GetUserFiles_Response_fields

namespace CPublishedFile_Publish_Request_fields {
    inline constexpr int appid = 1;
    inline constexpr int consumer_appid = 2;
    inline constexpr int cloudfilename = 3;
    inline constexpr int preview_cloudfilename = 4;
    inline constexpr int title = 5;
    inline constexpr int file_description = 6;
    inline constexpr int file_type = 7;
    inline constexpr int consumer_shortcut_name = 8;
    inline constexpr int youtube_username = 9;
    inline constexpr int youtube_videoid = 10;
    inline constexpr int visibility = 11;
    inline constexpr int redirect_uri = 12;
    inline constexpr int tags = 13;
    inline constexpr int collection_type = 14;
    inline constexpr int game_type = 15;
    inline constexpr int url = 16;
} // namespace CPublishedFile_Publish_Request_fields

namespace CPublishedFile_Publish_Response_fields {
    inline constexpr int publishedfileid = 1;
    inline constexpr int redirect_uri = 2;
} // namespace CPublishedFile_Publish_Response_fields

namespace CPublishedFile_RefreshVotingQueue_Request_fields {
    inline constexpr int appid = 1;
    inline constexpr int matching_file_type = 2;
    inline constexpr int tags = 3;
    inline constexpr int match_all_tags = 4;
    inline constexpr int excluded_tags = 5;
    inline constexpr int desired_queue_size = 6;
} // namespace CPublishedFile_RefreshVotingQueue_Request_fields

namespace CPublishedFile_Subscribe_Request_fields {
    inline constexpr int publishedfileid = 1;
    inline constexpr int list_type = 2;
    inline constexpr int appid = 3;
    inline constexpr int notify_client = 4;
} // namespace CPublishedFile_Subscribe_Request_fields

namespace CPublishedFile_Unsubscribe_Request_fields {
    inline constexpr int publishedfileid = 1;
    inline constexpr int list_type = 2;
    inline constexpr int appid = 3;
    inline constexpr int notify_client = 4;
} // namespace CPublishedFile_Unsubscribe_Request_fields

namespace CPublishedFile_Update_Request_fields {
    inline constexpr int appid = 1;
    inline constexpr int publishedfileid = 2;
    inline constexpr int title = 3;
    inline constexpr int file_description = 4;
    inline constexpr int visibility = 5;
    inline constexpr int tags = 6;
    inline constexpr int filename = 7;
    inline constexpr int preview_filename = 8;
} // namespace CPublishedFile_Update_Request_fields

namespace CSODOTAChatWheel_fields {
    inline constexpr int message_id = 1;
} // namespace CSODOTAChatWheel_fields

namespace CSODOTAGameAccountClient_fields {
    inline constexpr int role = 1;
    inline constexpr int handicap = 2;
} // namespace CSODOTAGameAccountClient_fields

namespace CSODOTAGameAccountPlus_fields {
    inline constexpr int account_id = 1;
    inline constexpr int original_start_date = 2;
    inline constexpr int plus_flags = 3;
    inline constexpr int plus_status = 4;
    inline constexpr int prepaid_time_start = 5;
    inline constexpr int prepaid_time_balance = 6;
    inline constexpr int next_payment_date = 7;
    inline constexpr int steam_agreement_id = 8;
} // namespace CSODOTAGameAccountPlus_fields

namespace CSODOTAGameHeroFavorites_fields {
    inline constexpr int account_id = 1;
    inline constexpr int hero_id = 2;
} // namespace CSODOTAGameHeroFavorites_fields

namespace CSODOTALobbyInvite_fields {
    inline constexpr int name = 1;
    inline constexpr int steam_id = 2;
} // namespace CSODOTALobbyInvite_fields

namespace CSODOTALobbyMember_fields {
    inline constexpr int id = 1;
    inline constexpr int hero_id = 2;
    inline constexpr int team = 3;
    inline constexpr int slot = 7;
    inline constexpr int leaver_status = 16;
    inline constexpr int leaver_actions = 28;
    inline constexpr int coach_team = 23;
    inline constexpr int custom_game_product_ids = 31;
    inline constexpr int live_spectator_team = 40;
    inline constexpr int pending_awards = 44;
    inline constexpr int pending_awards_on_victory = 45;
    inline constexpr int reports_available = 52;
    inline constexpr int live_spectator_account_id = 55;
    inline constexpr int comms_reports_available = 56;
} // namespace CSODOTALobbyMember_fields

namespace CSODOTAMapLocationState_fields {
    inline constexpr int account_id = 1;
    inline constexpr int location_id = 2;
    inline constexpr int completed = 3;
} // namespace CSODOTAMapLocationState_fields

namespace CSODOTAPartyInvite_fields {
    inline constexpr int name = 1;
    inline constexpr int steam_id = 2;
    inline constexpr int is_coach = 4;
} // namespace CSODOTAPartyInvite_fields

namespace CSODOTAPartyMember_fields {
    inline constexpr int event_id = 1;
    inline constexpr int level = 2;
} // namespace CSODOTAPartyMember_fields

namespace CSODOTAPlayerChallenge_fields {
    inline constexpr int account_id = 1;
    inline constexpr int event_id = 2;
    inline constexpr int slot_id = 3;
    inline constexpr int int_param_0 = 5;
    inline constexpr int int_param_1 = 6;
    inline constexpr int created_time = 7;
    inline constexpr int completed = 8;
    inline constexpr int sequence_id = 9;
    inline constexpr int challenge_tier = 10;
    inline constexpr int flags = 11;
    inline constexpr int attempts = 12;
    inline constexpr int complete_limit = 13;
    inline constexpr int quest_rank = 14;
    inline constexpr int max_quest_rank = 15;
    inline constexpr int instance_id = 16;
    inline constexpr int hero_id = 17;
    inline constexpr int template_id = 18;
} // namespace CSODOTAPlayerChallenge_fields

namespace CSODOTAServerLobby_fields {
    inline constexpr int all_members = 1;
    inline constexpr int extra_startup_messages = 2;
    inline constexpr int broadcast_active = 3;
} // namespace CSODOTAServerLobby_fields

namespace CSODOTAServerStaticLobby_fields {
    inline constexpr int all_members = 1;
    inline constexpr int post_patch_strategy_time_buffer = 2;
    inline constexpr int lobby_event_points = 3;
    inline constexpr int broadcast_url = 4;
} // namespace CSODOTAServerStaticLobby_fields

namespace CSODOTAServerStaticLobbyMember_fields {
    inline constexpr int steam_id = 1;
    inline constexpr int rank_tier = 3;
    inline constexpr int leaderboard_rank = 4;
    inline constexpr int lane_selection_flags = 5;
    inline constexpr int rank_mmr_boost_type = 6;
    inline constexpr int coach_rating = 7;
    inline constexpr int coached_account_ids = 8;
    inline constexpr int was_mvp_last_game = 9;
    inline constexpr int can_earn_rewards = 10;
    inline constexpr int is_plus_subscriber = 11;
    inline constexpr int favorite_team_packed = 12;
    inline constexpr int is_steam_china = 13;
    inline constexpr int title = 14;
    inline constexpr int guild_id = 15;
    inline constexpr int disabled_random_hero_bits = 16;
    inline constexpr int disabled_hero_id = 17;
    inline constexpr int enabled_hero_id = 18;
    inline constexpr int banned_hero_ids = 19;
} // namespace CSODOTAServerStaticLobbyMember_fields

namespace CSODOTAStaticLobby_fields {
    inline constexpr int all_members = 1;
    inline constexpr int is_player_draft = 2;
    inline constexpr int is_last_match_in_series = 3;
} // namespace CSODOTAStaticLobby_fields

namespace CSODOTAStaticLobbyMember_fields {
    inline constexpr int name = 1;
    inline constexpr int party_id = 2;
    inline constexpr int channel = 3;
    inline constexpr int cameraman = 4;
} // namespace CSODOTAStaticLobbyMember_fields

namespace CSOEconGameAccountClient_fields {
    inline constexpr int additional_backpack_slots = 1;
    inline constexpr int trial_account = 2;
    inline constexpr int eligible_for_online_play = 3;
    inline constexpr int need_to_choose_most_helpful_friend = 4;
    inline constexpr int in_coaches_list = 5;
    inline constexpr int trade_ban_expiration = 6;
    inline constexpr int duel_ban_expiration = 7;
    inline constexpr int made_first_purchase = 9;
} // namespace CSOEconGameAccountClient_fields

namespace CSOEconItem_fields {
    inline constexpr int id = 1;
    inline constexpr int account_id = 2;
    inline constexpr int inventory = 3;
    inline constexpr int def_index = 4;
    inline constexpr int quantity = 5;
    inline constexpr int level = 6;
    inline constexpr int quality = 7;
    inline constexpr int flags = 8;
    inline constexpr int origin = 9;
    inline constexpr int attribute = 12;
    inline constexpr int interior_item = 13;
    inline constexpr int style = 15;
    inline constexpr int original_id = 16;
    inline constexpr int equipped_state = 18;
} // namespace CSOEconItem_fields

namespace CSOEconItemAttribute_fields {
    inline constexpr int def_index = 1;
    inline constexpr int value = 2;
    inline constexpr int value_bytes = 3;
} // namespace CSOEconItemAttribute_fields

namespace CSOEconItemDropRateBonus_fields {
    inline constexpr int account_id = 1;
    inline constexpr int expiration_date = 2;
    inline constexpr int bonus = 3;
    inline constexpr int bonus_count = 4;
    inline constexpr int item_id = 5;
    inline constexpr int def_index = 6;
    inline constexpr int seconds_left = 7;
    inline constexpr int booster_type = 8;
} // namespace CSOEconItemDropRateBonus_fields

namespace CSOEconItemEquipped_fields {
    inline constexpr int new_class = 1;
    inline constexpr int new_slot = 2;
} // namespace CSOEconItemEquipped_fields

namespace CSOEconItemTournamentPassport_fields {
    inline constexpr int account_id = 1;
    inline constexpr int league_id = 2;
    inline constexpr int item_id = 3;
    inline constexpr int original_purchaser_id = 4;
    inline constexpr int passports_bought = 5;
    inline constexpr int version = 6;
    inline constexpr int def_index = 7;
    inline constexpr int reward_flags = 8;
} // namespace CSOEconItemTournamentPassport_fields

namespace CSVCMsgList_GameEvents_fields {
    inline constexpr int tick = 1;
    inline constexpr int event = 2;
} // namespace CSVCMsgList_GameEvents_fields

namespace CSVCMsg_BSPDecal_fields {
    inline constexpr int pos = 1;
    inline constexpr int decal_texture_index = 2;
    inline constexpr int entity_index = 3;
    inline constexpr int model_index = 4;
    inline constexpr int low_priority = 5;
} // namespace CSVCMsg_BSPDecal_fields

namespace CSVCMsg_Broadcast_Command_fields {
    inline constexpr int cmd = 1;
} // namespace CSVCMsg_Broadcast_Command_fields

namespace CSVCMsg_ClassInfo_fields {
    inline constexpr int class_id = 1;
    inline constexpr int class_name = 3;
} // namespace CSVCMsg_ClassInfo_fields

namespace CSVCMsg_ClearAllStringTables_fields {
    inline constexpr int mapname = 1;
    inline constexpr int create_tables_skipped = 3;
} // namespace CSVCMsg_ClearAllStringTables_fields

namespace CSVCMsg_CmdKeyValues_fields {
    inline constexpr int data = 1;
} // namespace CSVCMsg_CmdKeyValues_fields

namespace CSVCMsg_CreateStringTable_fields {
    inline constexpr int name = 1;
    inline constexpr int num_entries = 2;
    inline constexpr int user_data_fixed_size = 3;
    inline constexpr int user_data_size = 4;
    inline constexpr int user_data_size_bits = 5;
    inline constexpr int flags = 6;
    inline constexpr int string_data = 7;
    inline constexpr int data_compressed = 9;
    inline constexpr int using_varint_bitcounts = 10;
} // namespace CSVCMsg_CreateStringTable_fields

namespace CSVCMsg_CrosshairAngle_fields {
    inline constexpr int angle = 1;
} // namespace CSVCMsg_CrosshairAngle_fields

namespace CSVCMsg_EncryptedData_fields {
    inline constexpr int encrypted = 1;
    inline constexpr int key_type = 2;
} // namespace CSVCMsg_EncryptedData_fields

namespace CSVCMsg_FixAngle_fields {
    inline constexpr int relative_ = 1;
    inline constexpr int angle = 2;
} // namespace CSVCMsg_FixAngle_fields

namespace CSVCMsg_FlattenedSerializer_fields {
    inline constexpr int serializers = 1;
    inline constexpr int symbols = 2;
    inline constexpr int fields = 3;
    inline constexpr int coord_size_params = 4;
} // namespace CSVCMsg_FlattenedSerializer_fields

namespace CSVCMsg_FullFrameSplit_fields {
    inline constexpr int tick = 1;
    inline constexpr int section = 2;
    inline constexpr int total = 3;
    inline constexpr int data = 4;
} // namespace CSVCMsg_FullFrameSplit_fields

namespace CSVCMsg_GameEvent_fields {
    inline constexpr int type = 1;
    inline constexpr int val_string = 2;
    inline constexpr int val_float = 3;
    inline constexpr int val_long = 4;
    inline constexpr int val_short = 5;
    inline constexpr int val_byte = 6;
    inline constexpr int val_bool = 7;
    inline constexpr int val_uint64 = 8;
} // namespace CSVCMsg_GameEvent_fields

namespace CSVCMsg_GameEventList_fields {
    inline constexpr int type = 1;
    inline constexpr int name = 2;
} // namespace CSVCMsg_GameEventList_fields

namespace CSVCMsg_GameSessionConfiguration_fields {
    inline constexpr int is_multiplayer = 1;
    inline constexpr int is_loadsavegame = 2;
    inline constexpr int is_background_map = 3;
    inline constexpr int is_headless = 4;
    inline constexpr int min_client_limit = 5;
    inline constexpr int max_client_limit = 6;
    inline constexpr int max_clients = 7;
    inline constexpr int tick_interval = 8;
    inline constexpr int hostname = 9;
    inline constexpr int savegamename = 10;
    inline constexpr int s1_mapname = 11;
    inline constexpr int gamemode = 12;
    inline constexpr int server_ip_address = 13;
    inline constexpr int data = 14;
    inline constexpr int is_localonly = 15;
    inline constexpr int no_steam_server = 19;
    inline constexpr int is_transition = 16;
    inline constexpr int previouslevel = 17;
    inline constexpr int landmarkname = 18;
    inline constexpr int quantized_float_encoder_aliases = 20;
    inline constexpr int max_coord = 21;
} // namespace CSVCMsg_GameSessionConfiguration_fields

namespace CSVCMsg_GetCvarValue_fields {
    inline constexpr int cookie = 1;
    inline constexpr int cvar_name = 2;
} // namespace CSVCMsg_GetCvarValue_fields

namespace CSVCMsg_HLTVStatus_fields {
    inline constexpr int master = 1;
    inline constexpr int clients = 2;
    inline constexpr int slots = 3;
    inline constexpr int proxies = 4;
} // namespace CSVCMsg_HLTVStatus_fields

namespace CSVCMsg_HltvFixupOperatorStatus_fields {
    inline constexpr int mode = 1;
    inline constexpr int override_operator_name = 2;
} // namespace CSVCMsg_HltvFixupOperatorStatus_fields

namespace CSVCMsg_HltvReplay_fields {
    inline constexpr int delay = 1;
    inline constexpr int primary_target = 2;
    inline constexpr int replay_stop_at = 3;
    inline constexpr int replay_start_at = 4;
    inline constexpr int replay_slowdown_begin = 5;
    inline constexpr int replay_slowdown_end = 6;
    inline constexpr int replay_slowdown_rate = 7;
    inline constexpr int reason = 8;
} // namespace CSVCMsg_HltvReplay_fields

namespace CSVCMsg_Menu_fields {
    inline constexpr int dialog_type = 1;
    inline constexpr int menu_key_values = 2;
} // namespace CSVCMsg_Menu_fields

namespace CSVCMsg_NextMsgPredicted_fields {
    inline constexpr int predicted_by_player_slot = 1;
    inline constexpr int message_type_id = 2;
} // namespace CSVCMsg_NextMsgPredicted_fields

namespace CSVCMsg_PacketEntities_fields {
    inline constexpr int entity_index = 1;
    inline constexpr int baseline_index = 2;
} // namespace CSVCMsg_PacketEntities_fields

namespace CSVCMsg_PacketReliable_fields {
    inline constexpr int tick = 1;
    inline constexpr int messagessize = 2;
    inline constexpr int state = 3;
} // namespace CSVCMsg_PacketReliable_fields

namespace CSVCMsg_PeerList_fields {
    inline constexpr int peer = 1;
} // namespace CSVCMsg_PeerList_fields

namespace CSVCMsg_Prefetch_fields {
    inline constexpr int sound_index = 1;
    inline constexpr int resource_type = 2;
} // namespace CSVCMsg_Prefetch_fields

namespace CSVCMsg_Print_fields {
    inline constexpr int text = 1;
} // namespace CSVCMsg_Print_fields

namespace CSVCMsg_RconServerDetails_fields {
    inline constexpr int token = 1;
    inline constexpr int details = 2;
} // namespace CSVCMsg_RconServerDetails_fields

namespace CSVCMsg_SendTable_fields {
    inline constexpr int type = 1;
    inline constexpr int var_name = 2;
    inline constexpr int flags = 3;
    inline constexpr int priority = 4;
    inline constexpr int dt_name = 5;
    inline constexpr int num_elements = 6;
    inline constexpr int low_value = 7;
    inline constexpr int high_value = 8;
    inline constexpr int num_bits = 9;
} // namespace CSVCMsg_SendTable_fields

namespace CSVCMsg_ServerInfo_fields {
    inline constexpr int protocol = 1;
    inline constexpr int server_count = 2;
    inline constexpr int is_dedicated = 3;
    inline constexpr int is_hltv = 4;
    inline constexpr int c_os = 6;
    inline constexpr int max_clients = 10;
    inline constexpr int max_classes = 11;
    inline constexpr int player_slot = 12;
    inline constexpr int tick_interval = 13;
    inline constexpr int game_dir = 14;
    inline constexpr int map_name = 15;
    inline constexpr int sky_name = 16;
    inline constexpr int host_name = 17;
    inline constexpr int addon_name = 18;
    inline constexpr int game_session_config = 19;
    inline constexpr int game_session_manifest = 20;
} // namespace CSVCMsg_ServerInfo_fields

namespace CSVCMsg_ServerSteamID_fields {
    inline constexpr int steam_id = 1;
} // namespace CSVCMsg_ServerSteamID_fields

namespace CSVCMsg_SetPause_fields {
    inline constexpr int paused = 1;
} // namespace CSVCMsg_SetPause_fields

namespace CSVCMsg_SetView_fields {
    inline constexpr int entity_index = 1;
    inline constexpr int slot = 2;
} // namespace CSVCMsg_SetView_fields

namespace CSVCMsg_Sounds_fields {
    inline constexpr int origin_x = 1;
    inline constexpr int origin_y = 2;
    inline constexpr int origin_z = 3;
    inline constexpr int volume = 4;
    inline constexpr int delay_value = 5;
    inline constexpr int sequence_number = 6;
    inline constexpr int entity_index = 7;
    inline constexpr int channel = 8;
    inline constexpr int pitch = 9;
    inline constexpr int flags = 10;
    inline constexpr int sound_num = 11;
    inline constexpr int sound_num_handle = 12;
    inline constexpr int speaker_entity = 13;
    inline constexpr int random_seed = 14;
    inline constexpr int sound_level = 15;
    inline constexpr int is_sentence = 16;
    inline constexpr int is_ambient = 17;
    inline constexpr int guid = 18;
    inline constexpr int sound_resource_id = 19;
} // namespace CSVCMsg_Sounds_fields

namespace CSVCMsg_SplitScreen_fields {
    inline constexpr int type = 1;
    inline constexpr int slot = 2;
    inline constexpr int player_index = 3;
} // namespace CSVCMsg_SplitScreen_fields

namespace CSVCMsg_StopSound_fields {
    inline constexpr int guid = 1;
} // namespace CSVCMsg_StopSound_fields

namespace CSVCMsg_TempEntities_fields {
    inline constexpr int reliable = 1;
    inline constexpr int num_entries = 2;
    inline constexpr int entity_data = 3;
} // namespace CSVCMsg_TempEntities_fields

namespace CSVCMsg_UpdateStringTable_fields {
    inline constexpr int table_id = 1;
    inline constexpr int num_changed_entries = 2;
    inline constexpr int string_data = 3;
} // namespace CSVCMsg_UpdateStringTable_fields

namespace CSVCMsg_UserCommands_fields {
    inline constexpr int commands = 1;
} // namespace CSVCMsg_UserCommands_fields

namespace CSVCMsg_UserMessage_fields {
    inline constexpr int msg_type = 1;
    inline constexpr int msg_data = 2;
    inline constexpr int passthrough = 3;
} // namespace CSVCMsg_UserMessage_fields

namespace CSVCMsg_VoiceData_fields {
    inline constexpr int audio = 1;
    inline constexpr int client_deprecated = 2;
    inline constexpr int proximity = 3;
    inline constexpr int xuid = 4;
    inline constexpr int audible_mask = 5;
    inline constexpr int tick = 6;
    inline constexpr int passthrough = 7;
    inline constexpr int entity = 8;
    inline constexpr int caster = 9;
} // namespace CSVCMsg_VoiceData_fields

namespace CSVCMsg_VoiceInit_fields {
    inline constexpr int quality = 1;
    inline constexpr int codec = 2;
    inline constexpr int version = 3;
} // namespace CSVCMsg_VoiceInit_fields

namespace CScenarioEnt_Courier_fields {
    inline constexpr int team_number = 1;
    inline constexpr int owner_player_id = 2;
    inline constexpr int cooldown = 3;
} // namespace CScenarioEnt_Courier_fields

namespace CScenarioEnt_DroppedItem_fields {
    inline constexpr int position = 1;
} // namespace CScenarioEnt_DroppedItem_fields

namespace CScenarioEnt_NPC_fields {
    inline constexpr int position = 1;
    inline constexpr int unit_name = 2;
    inline constexpr int team_number = 3;
    inline constexpr int health_frac = 4;
    inline constexpr int owning_camp = 10;
    inline constexpr int owning_camp_position = 11;
    inline constexpr int invade_goal = 20;
} // namespace CScenarioEnt_NPC_fields

namespace CScenarioEnt_SpiritBear_fields {
    inline constexpr int owner_id = 1;
    inline constexpr int team_id = 2;
} // namespace CScenarioEnt_SpiritBear_fields

namespace CScenarioGame_RoshanSpawner_fields {
    inline constexpr int kill_count = 1;
    inline constexpr int state = 2;
    inline constexpr int cooldown = 3;
    inline constexpr int killer_team = 4;
} // namespace CScenarioGame_RoshanSpawner_fields

namespace CScenario_Position_fields {
    inline constexpr int x = 1;
    inline constexpr int y = 2;
} // namespace CScenario_Position_fields

namespace CSerializedCombatLog_fields {
    inline constexpr int id = 1;
    inline constexpr int value = 2;
} // namespace CSerializedCombatLog_fields

namespace CSource2Metrics_FetchMapData_Request_fields {
    inline constexpr int appid = 1;
    inline constexpr int map_name = 2;
    inline constexpr int game_type = 3;
    inline constexpr int game_mode = 4;
    inline constexpr int param = 5;
    inline constexpr int time_span = 6;
} // namespace CSource2Metrics_FetchMapData_Request_fields

namespace CSource2Metrics_FetchMapData_Response_fields {
    inline constexpr int name = 1;
    inline constexpr int type = 2;
    inline constexpr int data = 3;
} // namespace CSource2Metrics_FetchMapData_Response_fields

namespace CSource2Metrics_MatchPerfSummary_Notification_fields {
    inline constexpr int system_specs = 1;
    inline constexpr int profile = 2;
    inline constexpr int build_id = 3;
    inline constexpr int downstream_flow = 4;
    inline constexpr int upstream_flow = 5;
    inline constexpr int steamid = 10;
    inline constexpr int perf_samples = 12;
} // namespace CSource2Metrics_MatchPerfSummary_Notification_fields

namespace CSource2Metrics_RecordPlayStats_Notification_fields {
    inline constexpr int record_types = 1;
    inline constexpr int appid = 2;
} // namespace CSource2Metrics_RecordPlayStats_Notification_fields

namespace CSourceTVGameSmall_fields {
    inline constexpr int account_id = 1;
    inline constexpr int hero_id = 2;
    inline constexpr int team_slot = 3;
    inline constexpr int team = 4;
} // namespace CSourceTVGameSmall_fields

namespace CSteam_Voice_Encoding_fields {
    inline constexpr int voice_data = 1;
} // namespace CSteam_Voice_Encoding_fields

namespace CSubtickMoveStep_fields {
    inline constexpr int button = 1;
    inline constexpr int pressed = 2;
    inline constexpr int when = 3;
    inline constexpr int analog_forward_delta = 4;
    inline constexpr int analog_left_delta = 5;
    inline constexpr int pitch_delta = 8;
    inline constexpr int yaw_delta = 9;
} // namespace CSubtickMoveStep_fields

namespace CUserCmdBasePB_fields {
    inline constexpr int base = 1;
} // namespace CUserCmdBasePB_fields

namespace CUserMessageAchievementEvent_fields {
    inline constexpr int achievement = 1;
    inline constexpr int count = 2;
} // namespace CUserMessageAchievementEvent_fields

namespace CUserMessageAmmoDenied_fields {
    inline constexpr int ammo_id = 1;
} // namespace CUserMessageAmmoDenied_fields

namespace CUserMessageAnimStateGraphState_fields {
    inline constexpr int entity_index = 1;
    inline constexpr int data = 2;
} // namespace CUserMessageAnimStateGraphState_fields

namespace CUserMessageAudioParameter_fields {
    inline constexpr int parameter_type = 1;
    inline constexpr int name_hash_code = 2;
    inline constexpr int value = 3;
    inline constexpr int int_value = 4;
} // namespace CUserMessageAudioParameter_fields

namespace CUserMessageCameraTransition_fields {
    inline constexpr int filename = 1;
    inline constexpr int attach_ent_index = 2;
    inline constexpr int duration = 3;
} // namespace CUserMessageCameraTransition_fields

namespace CUserMessageCloseCaptionPlaceholder_fields {
    inline constexpr int string = 1;
    inline constexpr int duration = 2;
    inline constexpr int from_player = 3;
    inline constexpr int ent_index = 4;
} // namespace CUserMessageCloseCaptionPlaceholder_fields

namespace CUserMessageColoredText_fields {
    inline constexpr int color = 1;
    inline constexpr int text = 2;
    inline constexpr int reset = 3;
    inline constexpr int context_player_slot = 4;
    inline constexpr int context_value = 5;
    inline constexpr int context_team_id = 6;
} // namespace CUserMessageColoredText_fields

namespace CUserMessageCreditsMsg_fields {
    inline constexpr int rolltype = 1;
    inline constexpr int logo_length = 2;
} // namespace CUserMessageCreditsMsg_fields

namespace CUserMessageCurrentTimescale_fields {
    inline constexpr int current = 1;
} // namespace CUserMessageCurrentTimescale_fields

namespace CUserMessageDesiredTimescale_fields {
    inline constexpr int desired = 1;
    inline constexpr int acceleration = 2;
    inline constexpr int minblendrate = 3;
    inline constexpr int blenddeltamultiplier = 4;
} // namespace CUserMessageDesiredTimescale_fields

namespace CUserMessageEntitySpawnGroupChanged_fields {
    inline constexpr int spawn_group_handle = 1;
    inline constexpr int entity_handles = 2;
} // namespace CUserMessageEntitySpawnGroupChanged_fields

namespace CUserMessageFade_fields {
    inline constexpr int duration = 1;
    inline constexpr int hold_time = 2;
    inline constexpr int flags = 3;
    inline constexpr int color = 4;
} // namespace CUserMessageFade_fields

namespace CUserMessageHapticsManagerEffect_fields {
    inline constexpr int hand_id = 1;
    inline constexpr int effect_name_hash_code = 2;
    inline constexpr int effect_scale = 3;
} // namespace CUserMessageHapticsManagerEffect_fields

namespace CUserMessageHapticsManagerPulse_fields {
    inline constexpr int hand_id = 1;
    inline constexpr int effect_amplitude = 2;
    inline constexpr int effect_frequency = 3;
    inline constexpr int effect_duration = 4;
} // namespace CUserMessageHapticsManagerPulse_fields

namespace CUserMessageHudMsg_fields {
    inline constexpr int channel = 1;
    inline constexpr int x = 2;
    inline constexpr int y = 3;
    inline constexpr int color1 = 4;
    inline constexpr int color2 = 5;
    inline constexpr int effect = 6;
    inline constexpr int message = 11;
} // namespace CUserMessageHudMsg_fields

namespace CUserMessageHudText_fields {
    inline constexpr int message = 1;
} // namespace CUserMessageHudText_fields

namespace CUserMessageItemPickup_fields {
    inline constexpr int itemname = 1;
} // namespace CUserMessageItemPickup_fields

namespace CUserMessageLagCompensationError_fields {
    inline constexpr int distance = 1;
} // namespace CUserMessageLagCompensationError_fields

namespace CUserMessageRequestDiagnostic_fields {
    inline constexpr int index = 1;
    inline constexpr int offset = 2;
    inline constexpr int param = 3;
    inline constexpr int length = 4;
    inline constexpr int type = 5;
    inline constexpr int base = 6;
    inline constexpr int range = 7;
    inline constexpr int extent = 8;
    inline constexpr int detail = 9;
    inline constexpr int name = 10;
    inline constexpr int alias = 11;
    inline constexpr int vardetail = 12;
    inline constexpr int context = 13;
} // namespace CUserMessageRequestDiagnostic_fields

namespace CUserMessageRequestDllStatus_fields {
    inline constexpr int dll_action = 1;
    inline constexpr int full_report = 2;
} // namespace CUserMessageRequestDllStatus_fields

namespace CUserMessageRequestInventory_fields {
    inline constexpr int inventory = 1;
    inline constexpr int offset = 2;
    inline constexpr int options = 3;
} // namespace CUserMessageRequestInventory_fields

namespace CUserMessageRequestUtilAction_fields {
    inline constexpr int util1 = 2;
    inline constexpr int util2 = 3;
    inline constexpr int util3 = 4;
    inline constexpr int util4 = 5;
    inline constexpr int util5 = 6;
} // namespace CUserMessageRequestUtilAction_fields

namespace CUserMessageRumble_fields {
    inline constexpr int index = 1;
    inline constexpr int data = 2;
    inline constexpr int flags = 3;
} // namespace CUserMessageRumble_fields

namespace CUserMessageSayText_fields {
    inline constexpr int playerindex = 1;
    inline constexpr int text = 2;
    inline constexpr int chat = 3;
    inline constexpr int textallchat = 4;
} // namespace CUserMessageSayText_fields

namespace CUserMessageSayText2_fields {
    inline constexpr int entityindex = 1;
    inline constexpr int chat = 2;
    inline constexpr int messagename = 3;
    inline constexpr int param1 = 4;
    inline constexpr int param2 = 5;
    inline constexpr int param3 = 6;
    inline constexpr int param4 = 7;
    inline constexpr int textallchat = 8;
} // namespace CUserMessageSayText2_fields

namespace CUserMessageSayTextChannel_fields {
    inline constexpr int player = 1;
    inline constexpr int channel = 2;
    inline constexpr int text = 3;
} // namespace CUserMessageSayTextChannel_fields

namespace CUserMessageScreenTilt_fields {
    inline constexpr int command = 1;
    inline constexpr int ease_in_out = 2;
    inline constexpr int angle = 3;
    inline constexpr int duration = 4;
    inline constexpr int time = 5;
} // namespace CUserMessageScreenTilt_fields

namespace CUserMessageSendAudio_fields {
    inline constexpr int soundname = 1;
    inline constexpr int stop = 2;
} // namespace CUserMessageSendAudio_fields

namespace CUserMessageServerFrameTime_fields {
    inline constexpr int frame_time = 1;
} // namespace CUserMessageServerFrameTime_fields

namespace CUserMessageShake_fields {
    inline constexpr int command = 1;
    inline constexpr int amplitude = 2;
    inline constexpr int frequency = 3;
    inline constexpr int duration = 4;
} // namespace CUserMessageShake_fields

namespace CUserMessageShakeDir_fields {
    inline constexpr int shake = 1;
    inline constexpr int direction = 2;
} // namespace CUserMessageShakeDir_fields

namespace CUserMessageShowMenu_fields {
    inline constexpr int validslots = 1;
    inline constexpr int displaytime = 2;
    inline constexpr int needmore = 3;
    inline constexpr int menustring = 4;
} // namespace CUserMessageShowMenu_fields

namespace CUserMessageTextMsg_fields {
    inline constexpr int dest = 1;
    inline constexpr int param = 2;
} // namespace CUserMessageTextMsg_fields

namespace CUserMessageUpdateCssClasses_fields {
    inline constexpr int target_world_panel = 1;
    inline constexpr int css_classes = 2;
    inline constexpr int is_add = 3;
} // namespace CUserMessageUpdateCssClasses_fields

namespace CUserMessageVoiceMask_fields {
    inline constexpr int gamerules_masks = 1;
    inline constexpr int ban_masks = 2;
    inline constexpr int mod_enable = 3;
} // namespace CUserMessageVoiceMask_fields

namespace CUserMessageWaterShake_fields {
    inline constexpr int command = 1;
    inline constexpr int amplitude = 2;
    inline constexpr int frequency = 3;
    inline constexpr int duration = 4;
} // namespace CUserMessageWaterShake_fields

namespace CUserMessage_Diagnostic_Response_fields {
    inline constexpr int index = 1;
    inline constexpr int offset = 2;
    inline constexpr int param = 3;
    inline constexpr int length = 4;
    inline constexpr int detail = 5;
    inline constexpr int base = 6;
    inline constexpr int range = 7;
    inline constexpr int type = 8;
    inline constexpr int name = 10;
    inline constexpr int alias = 11;
    inline constexpr int backup = 12;
    inline constexpr int context = 13;
    inline constexpr int control = 14;
    inline constexpr int augment = 15;
    inline constexpr int placebo = 16;
} // namespace CUserMessage_Diagnostic_Response_fields

namespace CUserMessage_DllStatus_fields {
    inline constexpr int id = 1;
    inline constexpr int extended = 2;
    inline constexpr int value = 3;
    inline constexpr int string_value = 4;
} // namespace CUserMessage_DllStatus_fields

namespace CUserMessage_ExtraUserData_fields {
    inline constexpr int item = 1;
    inline constexpr int value1 = 2;
    inline constexpr int value2 = 3;
    inline constexpr int detail1 = 4;
    inline constexpr int detail2 = 5;
} // namespace CUserMessage_ExtraUserData_fields

namespace CUserMessage_Inventory_Response_fields {
    inline constexpr int index = 1;
    inline constexpr int primary = 2;
    inline constexpr int offset = 3;
    inline constexpr int first = 4;
    inline constexpr int base = 5;
    inline constexpr int name = 6;
    inline constexpr int base_name = 7;
    inline constexpr int base_detail = 8;
    inline constexpr int base_time = 9;
    inline constexpr int base_hash = 10;
} // namespace CUserMessage_Inventory_Response_fields

namespace CUserMessage_NotifyResponseFound_fields {
    inline constexpr int name_symbol = 1;
    inline constexpr int value = 2;
} // namespace CUserMessage_NotifyResponseFound_fields

namespace CUserMessage_PlayResponseConditional_fields {
    inline constexpr int ent_index = 1;
    inline constexpr int player_slots = 2;
    inline constexpr int response = 3;
    inline constexpr int ent_origin = 4;
    inline constexpr int pre_delay = 5;
    inline constexpr int mix_priority = 6;
} // namespace CUserMessage_PlayResponseConditional_fields

namespace CUserMessage_UsageReport_fields {
    inline constexpr int usage = 1;
} // namespace CUserMessage_UsageReport_fields

namespace CUserMessage_UserSentBugBug_fields {
    inline constexpr int command_line = 1;
    inline constexpr int autoexec_cfg = 2;
    inline constexpr int system_specs = 3;
    inline constexpr int build_id = 4;
    inline constexpr int osversion = 5;
    inline constexpr int command_logs = 6;
    inline constexpr int bugbug_no = 7;
} // namespace CUserMessage_UserSentBugBug_fields

namespace CUserMessage_UtilMsg_Response_fields {
    inline constexpr int index = 1;
    inline constexpr int hash = 2;
    inline constexpr int crc = 3;
    inline constexpr int name = 4;
} // namespace CUserMessage_UtilMsg_Response_fields

namespace CUserMsg_CustomGameEvent_fields {
    inline constexpr int event_name = 1;
    inline constexpr int data = 2;
} // namespace CUserMsg_CustomGameEvent_fields

namespace CUserMsg_HudError_fields {
    inline constexpr int order_id = 1;
} // namespace CUserMsg_HudError_fields

namespace CWorkshop_AddSpecialPayment_Request_fields {
    inline constexpr int appid = 1;
    inline constexpr int gameitemid = 2;
    inline constexpr int date = 3;
    inline constexpr int payment_us_usd = 4;
    inline constexpr int payment_row_usd = 5;
} // namespace CWorkshop_AddSpecialPayment_Request_fields

namespace CWorkshop_GetContributors_Request_fields {
    inline constexpr int appid = 1;
    inline constexpr int gameitemid = 2;
} // namespace CWorkshop_GetContributors_Request_fields

namespace CWorkshop_GetContributors_Response_fields {
    inline constexpr int contributors = 1;
} // namespace CWorkshop_GetContributors_Response_fields

namespace CWorkshop_GetItemDailyRevenue_Request_fields {
    inline constexpr int appid = 1;
    inline constexpr int item_id = 2;
    inline constexpr int date_start = 3;
    inline constexpr int date_end = 4;
} // namespace CWorkshop_GetItemDailyRevenue_Request_fields

namespace CWorkshop_GetItemDailyRevenue_Response_fields {
    inline constexpr int country_code = 1;
    inline constexpr int date = 2;
    inline constexpr int revenue_usd = 3;
    inline constexpr int units = 4;
} // namespace CWorkshop_GetItemDailyRevenue_Response_fields

namespace CWorkshop_GetPackageDailyRevenue_Request_fields {
    inline constexpr int packageid = 1;
    inline constexpr int date_start = 2;
    inline constexpr int date_end = 3;
} // namespace CWorkshop_GetPackageDailyRevenue_Request_fields

namespace CWorkshop_GetPackageDailyRevenue_Response_fields {
    inline constexpr int country_code = 1;
    inline constexpr int date = 2;
    inline constexpr int revenue_usd = 3;
    inline constexpr int units = 4;
} // namespace CWorkshop_GetPackageDailyRevenue_Response_fields

namespace CWorkshop_GetSpecialPayments_Request_fields {
    inline constexpr int appid = 1;
    inline constexpr int gameitemid = 2;
    inline constexpr int date = 3;
} // namespace CWorkshop_GetSpecialPayments_Request_fields

namespace CWorkshop_GetSpecialPayments_Response_fields {
    inline constexpr int appid = 1;
    inline constexpr int gameitemid = 2;
    inline constexpr int date = 3;
    inline constexpr int net_payment_us_usd = 4;
    inline constexpr int net_payment_row_usd = 5;
} // namespace CWorkshop_GetSpecialPayments_Response_fields

namespace CWorkshop_PopulateItemDescriptions_Request_fields {
    inline constexpr int gameitemid = 1;
    inline constexpr int item_description = 2;
} // namespace CWorkshop_PopulateItemDescriptions_Request_fields

namespace CWorkshop_SetItemPaymentRules_Request_fields {
    inline constexpr int workshop_file_id = 1;
    inline constexpr int revenue_percentage = 2;
    inline constexpr int rule_description = 3;
    inline constexpr int rule_type = 4;
} // namespace CWorkshop_SetItemPaymentRules_Request_fields

namespace CWorkshop_SetItemPaymentRules_Response_fields {
    inline constexpr int validation_errors = 1;
} // namespace CWorkshop_SetItemPaymentRules_Response_fields

namespace DescriptorProto_fields {
    inline constexpr int start = 1;
    inline constexpr int end = 2;
    inline constexpr int options = 3;
} // namespace DescriptorProto_fields

namespace DoubleValue_fields {
    inline constexpr int value = 1;
} // namespace DoubleValue_fields

namespace Enum_fields {
    inline constexpr int name = 1;
    inline constexpr int enumvalue = 2;
    inline constexpr int options = 3;
    inline constexpr int source_context = 4;
    inline constexpr int syntax = 5;
} // namespace Enum_fields

namespace EnumDescriptorProto_fields {
    inline constexpr int start = 1;
    inline constexpr int end = 2;
} // namespace EnumDescriptorProto_fields

namespace EnumOptions_fields {
    inline constexpr int allow_alias = 2;
    inline constexpr int deprecated = 3;
    inline constexpr int uninterpreted_option = 999;
} // namespace EnumOptions_fields

namespace EnumValue_fields {
    inline constexpr int name = 1;
    inline constexpr int number = 2;
    inline constexpr int options = 3;
} // namespace EnumValue_fields

namespace EnumValueDescriptorProto_fields {
    inline constexpr int name = 1;
    inline constexpr int number = 2;
    inline constexpr int options = 3;
} // namespace EnumValueDescriptorProto_fields

namespace EnumValueOptions_fields {
    inline constexpr int deprecated = 1;
    inline constexpr int uninterpreted_option = 999;
} // namespace EnumValueOptions_fields

namespace ExtensionRangeOptions_fields {
    inline constexpr int uninterpreted_option = 999;
} // namespace ExtensionRangeOptions_fields

namespace FileDescriptorProto_fields {
    inline constexpr int name = 1;
    inline constexpr int package = 2;
    inline constexpr int dependency = 3;
    inline constexpr int public_dependency = 10;
    inline constexpr int weak_dependency = 11;
    inline constexpr int message_type = 4;
    inline constexpr int enum_type = 5;
    inline constexpr int service = 6;
    inline constexpr int extension = 7;
    inline constexpr int options = 8;
    inline constexpr int source_code_info = 9;
    inline constexpr int syntax = 12;
} // namespace FileDescriptorProto_fields

namespace FileDescriptorSet_fields {
    inline constexpr int file = 1;
} // namespace FileDescriptorSet_fields

namespace FloatValue_fields {
    inline constexpr int value = 1;
} // namespace FloatValue_fields

namespace GeneratedCodeInfo_fields {
    inline constexpr int path = 1;
    inline constexpr int source_file = 2;
    inline constexpr int begin = 3;
    inline constexpr int end = 4;
} // namespace GeneratedCodeInfo_fields

namespace Int32Value_fields {
    inline constexpr int value = 1;
} // namespace Int32Value_fields

namespace Int64Value_fields {
    inline constexpr int value = 1;
} // namespace Int64Value_fields

namespace MessageOptions_fields {
    inline constexpr int message_set_wire_format = 1;
    inline constexpr int no_standard_descriptor_accessor = 2;
    inline constexpr int deprecated = 3;
    inline constexpr int map_entry = 7;
    inline constexpr int uninterpreted_option = 999;
} // namespace MessageOptions_fields

namespace MethodDescriptorProto_fields {
    inline constexpr int name = 1;
    inline constexpr int input_type = 2;
    inline constexpr int output_type = 3;
    inline constexpr int options = 4;
    inline constexpr int client_streaming = 5;
    inline constexpr int server_streaming = 6;
} // namespace MethodDescriptorProto_fields

namespace OneofDescriptorProto_fields {
    inline constexpr int name = 1;
    inline constexpr int options = 2;
} // namespace OneofDescriptorProto_fields

namespace OneofOptions_fields {
    inline constexpr int uninterpreted_option = 999;
} // namespace OneofOptions_fields

namespace Option_fields {
    inline constexpr int name = 1;
    inline constexpr int value = 2;
} // namespace Option_fields

namespace PerFriendPreferences_fields {
    inline constexpr int accountid = 1;
    inline constexpr int nickname = 2;
    inline constexpr int notifications_showingame = 3;
    inline constexpr int notifications_showonline = 4;
    inline constexpr int notifications_showmessages = 5;
    inline constexpr int sounds_showingame = 6;
    inline constexpr int sounds_showonline = 7;
    inline constexpr int sounds_showmessages = 8;
    inline constexpr int notifications_sendmobile = 9;
} // namespace PerFriendPreferences_fields

namespace ProtoCoordSizeParams_t_fields {
    inline constexpr int coord_integer_bits = 1;
    inline constexpr int coord_fractional_bits = 2;
    inline constexpr int coord_integer_bits_mp = 3;
    inline constexpr int coord_fractional_bits_mp = 4;
    inline constexpr int normal_fractional_bits = 5;
    inline constexpr int angle_bits = 6;
} // namespace ProtoCoordSizeParams_t_fields

namespace ProtoFlattenedSerializerField_t_fields {
    inline constexpr int polymorphic_field_serializer_name_sym = 1;
    inline constexpr int polymorphic_field_serializer_version = 2;
} // namespace ProtoFlattenedSerializerField_t_fields

namespace ProtoFlattenedSerializer_t_fields {
    inline constexpr int serializer_name_sym = 1;
    inline constexpr int serializer_version = 2;
    inline constexpr int fields_index = 3;
} // namespace ProtoFlattenedSerializer_t_fields

namespace PublishedFileDetails_fields {
    inline constexpr int tag = 1;
    inline constexpr int adminonly = 2;
} // namespace PublishedFileDetails_fields

namespace QuantizedFloatEncoderAlias_t_fields {
    inline constexpr int name = 1;
    inline constexpr int bit_count = 2;
    inline constexpr int encode_flags = 3;
    inline constexpr int min_value = 4;
    inline constexpr int max_value = 5;
    inline constexpr int validate = 6;
} // namespace QuantizedFloatEncoderAlias_t_fields

namespace ServiceDescriptorProto_fields {
    inline constexpr int name = 1;
    inline constexpr int method = 2;
    inline constexpr int options = 3;
} // namespace ServiceDescriptorProto_fields

namespace ServiceOptions_fields {
    inline constexpr int deprecated = 33;
    inline constexpr int uninterpreted_option = 999;
} // namespace ServiceOptions_fields

namespace SourceCodeInfo_fields {
    inline constexpr int path = 1;
    inline constexpr int span = 2;
    inline constexpr int leading_comments = 3;
    inline constexpr int trailing_comments = 4;
    inline constexpr int leading_detached_comments = 6;
} // namespace SourceCodeInfo_fields

namespace SourceContext_fields {
    inline constexpr int file_name = 1;
} // namespace SourceContext_fields

namespace StringValue_fields {
    inline constexpr int value = 1;
} // namespace StringValue_fields

namespace Type_fields {
    inline constexpr int name = 1;
    inline constexpr int fields = 2;
    inline constexpr int oneofs = 3;
    inline constexpr int options = 4;
    inline constexpr int source_context = 5;
    inline constexpr int syntax = 6;
} // namespace Type_fields

namespace UInt32Value_fields {
    inline constexpr int value = 1;
} // namespace UInt32Value_fields

namespace UInt64Value_fields {
    inline constexpr int value = 1;
} // namespace UInt64Value_fields

namespace UninterpretedOption_fields {
    inline constexpr int name_part = 1;
    inline constexpr int is_extension = 2;
} // namespace UninterpretedOption_fields

namespace VersusScene_ChatWheel_fields {
    inline constexpr int chat_message_id = 1;
    inline constexpr int emoticon_id = 2;
} // namespace VersusScene_ChatWheel_fields

namespace VersusScene_PlayActivity_fields {
    inline constexpr int activity = 1;
    inline constexpr int disable_auto_kill = 2;
    inline constexpr int force_looping = 3;
} // namespace VersusScene_PlayActivity_fields

namespace VersusScene_PlaybackRate_fields {
    inline constexpr int rate = 1;
} // namespace VersusScene_PlaybackRate_fields

} // namespace dota::proto
