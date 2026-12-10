package codegen

// SAM-139: semantic dictionary for game-event fields (docs/codegen_v4.md §2.2).
//
// Source of truth for typed event accessors (sdk/include/dota/event_semantics.hpp).
// Rules are tried top-down by priority; an explicit per-event field record
// always wins over the generic rules. The curated event list below is the
// K1 coverage scope: every field of every listed event has a semantic type
// (goal 100%). Unlisted events keep raw payload Views until the codegen-rs
// event emitter port (SAM-62 open work) applies these rules to all 276.
//
// Key-type reality check (from game_events.gen.hpp kGameEventKeys):
//   - entindex_* travel as Long, damage floats as Float, damagebits as Long,
//     abilityname/itemname as String (FNV-1a hash in the slot), *_userid and
//     PlayerID as Short, Player-typed slots as Player.

#EventFieldRule: {
	// lower wins; 0 is reserved for explicit per-event records
	priority: int & >=1 & <=100
	// "prefix" | "suffix" | "exact"
	match: "prefix" | "suffix" | "exact"
	// key fragment, e.g. "entindex_" / "_userid" / "damagebits"
	fragment: string & != ""
	// semantic C++ type of the accessor return
	as: string & != ""
	// why this mapping holds (VPK gameevents, schema enum, host verb)
	source: string & != ""
}

#EventField: {
	// raw gameevents key, e.g. "entindex_killed"
	key: string & != ""
	// semantic accessor name, e.g. "Victim"
	name: string & =~"^[A-Za-z][A-Za-z0-9]*$"
	// semantic C++ type, e.g. "CNPC", "fn::Option<CNPC>", "Damage"
	as: string & != ""
	// false => fn::Option wrapper; true => value with default + host-trace
	// counter (Log::Warn) when the raw slot is absent
	required: bool
	// justification for the required flag / exception
	note: string & != ""
}

// Generic rules, priority order (first match wins after explicit records).
eventFieldRules: [...#EventFieldRule] & [
	{priority: 10, match: "prefix", fragment: "entindex_", as: "CNPC", source: "Entity_FromIndex host verb, no new ABI"},
	{priority: 11, match: "suffix", fragment: "_entindex", as: "CNPC", source: "Entity_FromIndex host verb, no new ABI"},
	{priority: 12, match: "exact", fragment: "entindex", as: "CEntity", source: "Entity_FromIndex host verb; non-NPC fallback"},
	{priority: 20, match: "suffix", fragment: "_userid", as: "int32_t", source: "EXCEPTION: engine userid has no host verb mapping to player (see PlayerInfoAbi note); stays raw, see eventFieldExceptions"},
	{priority: 21, match: "suffix", fragment: "_player", as: "CPlayer", source: "Player_GetEconomy host verb, no new ABI"},
	{priority: 22, match: "exact", fragment: "playerid", as: "CPlayer", source: "Player_GetEconomy host verb, no new ABI"},
	{priority: 23, match: "exact", fragment: "PlayerID", as: "CPlayer", source: "Player_GetEconomy host verb, no new ABI"},
	{priority: 30, match: "exact", fragment: "damagebits", as: "DamageFlags", source: "generated schema enum (domain_ids.gen.hpp), static_cast from Long slot"},
	{priority: 31, match: "prefix", fragment: "damage", as: "Damage", source: "Float slot, unit dota::Damage; Short/int-carried damage is the shortDamage exception below"},
	{priority: 40, match: "suffix", fragment: "_ability", as: "AbilityId", source: "FNV-1a name hash in String slot, static_cast (matches AbilityId values)"},
	{priority: 41, match: "exact", fragment: "abilityname", as: "AbilityId", source: "FNV-1a name hash in String slot, static_cast"},
	{priority: 42, match: "suffix", fragment: "_item", as: "ItemId", source: "FNV-1a name hash in String slot, static_cast"},
	{priority: 43, match: "exact", fragment: "itemname", as: "ItemId", source: "FNV-1a name hash in String slot, static_cast"},
	{priority: 50, match: "exact", fragment: "duration", as: "Duration", source: "Float slot, unit dota::Duration"},
	{priority: 51, match: "suffix", fragment: "_time", as: "Duration", source: "Float slot, unit dota::Duration"},
]

// Explicit exceptions to the generic rules above.
eventFieldExceptions: {
	// *_userid looks like a player reference but the engine userid
	// (connection slot) has no host verb resolving it to a player_id
	// (PlayerInfoAbi.userid is -1 without verified source). New mapping
	// needs a host verb via DOTA_SDK_API_TABLE + kCurrentApiVersion bump:
	// [owner-decision].
	useridStaysRaw: {instead: "int32_t", reason: "no userid->player host verb"}
	// damage-like Short slots (e.g. dota_player_take_tower_damage/damage)
	// normalize through the integer value, not the float path.
	shortDamage: {instead: "Damage", via: "int64 value", reason: "same unit, integer carriage"}
}

// Curated events: semantic records. Coverage scope for the K1 metric.
eventFields: {
	entity_hurt: {
		event: "entity_hurt"
		fields: {
			victim: {key: "entindex_killed", name:    "Victim", as:    "CNPC", required: true, note: "always present: the hurt entity"}
			amount: {key: "damage", name:          "Amount", as:           "Damage", required: true, note: "always present, Float slot"}
			flags: {key:  "damagebits", name:     "Flags", as:             "DamageFlags", required: true, note: "always present, Long slot"}
			attacker: {key: "entindex_attacker", name: "Attacker", as:     "fn::Option<CNPC>", required: false, note: "absent for world/periodic damage"}
			inflictor: {key: "entindex_inflictor", name: "Inflictor", as:  "fn::Option<CEntity>", required: false, note: "absent for plain attacks"}
		}
	}
	last_hit: {
		event: "last_hit"
		fields: {
			victim: {key: "EntKilled", name: "Victim", as: "CNPC", required: true, note: "always present: the dead unit index"}
			killer: {key: "PlayerID", name:  "Killer", as: "CPlayer", required: true, note: "always present: credited player"}
			tower: {key: "TowerKill", name:   "TowerKill", as: "fn::Option<bool>", required: false, note: "only one of TowerKill/HeroKill is set"}
			hero: {key: "HeroKill", name:     "HeroKill", as: "fn::Option<bool>", required: false, note: "only one of TowerKill/HeroKill is set"}
			firstBlood: {key: "FirstBlood", name: "FirstBlood", as: "fn::Option<bool>", required: false, note: "set only on first blood"}
		}
	}
	dota_item_purchased: {
		event: "dota_item_purchased"
		fields: {
			item: {key: "itemname", name:  "Item", as:  "ItemId", required: true, note: "always present, FNV-1a String slot"}
			buyer: {key: "PlayerID", name: "Buyer", as: "CPlayer", required: true, note: "always present: buying player"}
			cost: {key: "itemcost", name:  "Cost", as: "fn::Option<Gold>", required: false, note: "absent for free grants"}
		}
	}
}
