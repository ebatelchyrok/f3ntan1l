package codegen

// Base routing data: dump-verified engine class names, keyed by the C++
// identifier suffix (kScan<Var> / kPin<Var>). Transcribed 1:1 from
// tools/codegen/entity_families.json. The producer is `just gen` (codegen-rs,
// CUE export -> committed entity_scan_families.gen.hpp); `just gen-check`
// fails on CUE <-> header drift.
//
// Patch deltas go into overlay files (see overlays/), never by editing a
// hash: this file carries names only, hashes are always recomputed.

routing: #Routing & {
	families: {
		Hero:            {family: "hero",            class: "C_DOTA_BaseNPC_Hero"}
		Creep:           {family: "creep",           class: "C_DOTA_BaseNPC_Creep"}
		Tower:           {family: "tower",           class: "C_DOTA_BaseNPC_Tower"}
		Building:        {family: "building",        class: "C_DOTA_BaseNPC_Building"}
		Courier:         {family: "courier",         class: "C_DOTA_Unit_Courier"}
		ObsWard:         {family: "obs_ward",        class: "CDOTA_NPC_Observer_Ward"}
		SentryWard:      {family: "sentry_ward",     class: "CDOTA_NPC_Observer_Ward_TrueSight"}
		Rune:            {family: "rune",            class: "C_DOTA_Item_Rune"}
		PhysItem:        {family: "phys_item",       class: "C_DOTA_Item_Physical"}
		TempTree:        {family: "temp_tree",        class: "C_DOTA_TempTree"}
		GameRulesPrx:   {family: "gamerules_proxy", class: "C_DOTAGamerulesProxy"}
		PlayerRes:       {family: "player_resource", class: "C_DOTA_PlayerResource"}
		PlayerCtrl:      {family: "player_controller", class: "C_DOTAPlayerController"}
		NpcAdditive:     {family: "npc_additive",    class: "C_DOTA_BaseNPC_Additive"}
		DotaTeam:        {family: "dota_team",       class: "C_DOTATeam"}
		DataNonSpectator: {family: "data_non_spectator", class: "C_DOTA_DataNonSpectator"}
	}
	pins: {
		Gamerules:  {name: "gamerules",  class: "C_DOTAGamerules"}
		Buff:       {name: "buff_base",  class: "CDOTA_Buff"}
		BaseEntity: {name: "base_entity", class: "C_BaseEntity"}
		BaseNPC:    {name: "basenpc",    class: "C_DOTA_BaseNPC"}
		NextBot:    {name: "nextbot",    class: "C_NextBotCombatCharacter"}
		BaseCombat: {name: "base_combat", class: "C_BaseCombatCharacter"}
		AnimGraph:  {name: "anim_graph", class: "CBaseAnimGraph"}
		BaseModel:  {name: "base_model", class: "C_BaseModelEntity"}
		BaseAbility: {name: "base_ability", class: "C_DOTABaseAbility"}
	}
}
