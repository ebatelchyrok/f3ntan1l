package codegen

// Routing IR schema: the contract every overlay must satisfy.
//
// Families drive ScanLiveEntityChunksLocked; pins drive singleton lookups
// and base-class checks. Entries are keyed by their C++ identifier suffix
// (the Var in kScan<Var> / kPin<Var>), so duplicates are a CUE error, not
// a generator special case.

#Family: {
	// scan bucket, e.g. "hero", "courier", "obs_ward"
	family: string & !=""
	// engine class name as spelled by the schema dump, e.g. "C_DOTA_BaseNPC_Hero"
	class: string & =~"^C[A-Za-z0-9_]+$"
}

#Pin: {
	// pin purpose, e.g. "gamerules", "buff_base"
	name: string & !=""
	// engine class name as spelled by the schema dump
	class: string & =~"^C[A-Za-z0-9_]+$"
}

#Routing: {
	families: [string]: #Family
	pins: [string]: #Pin
}

// Script manifest schema: the declarative config surface of one COFF
// script. The generator turns each entry into a typed UI::Var / dx::
// member; the menu path stays a plain string inside the generated
// constant, never in script source.

// Member name must be a valid C++ identifier (used verbatim as the
// generated member name with a trailing underscore).
#MemberName: string & =~"^[A-Za-z][A-Za-z0-9_]{0,63}$"

// Menu path: page + "/" + key, e.g. "easy/enabled". Kept as one string
// because the host menu tree keys widgets by full path.
#MenuPath: string & =~"^[A-Za-z][A-Za-z0-9_]*/[A-Za-z][A-Za-z0-9_./]*$"

#ToggleVar: {
	kind: "toggle"
	default: bool
	path: #MenuPath
}

#SliderVar: {
	kind: "slider"
	default: float
	min: float
	max: float & >=min
	path: #MenuPath
}

#IntVar: {
	kind: "int"
	default: int
	min: int
	max: int & >=min
	path: #MenuPath
}

#KeyVar: {
	kind: "key"
	// Windows virtual-key code, 0 = unbound.
	vk: int & >=0 & <=255
	// "hold" (active while held) or "toggle" (flips on press).
	mode: "hold" | "toggle"
	path: #MenuPath
}

#ScriptVar: #ToggleVar | #SliderVar | #IntVar | #KeyVar

#CuratedSpecial: {
	name: string & =~"^[A-Za-z][A-Za-z0-9_]{0,63}$"
	value: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	// SAM-143/K6: old spelling kept for one release (use = new name).
	deprecated?: string
}

#CuratedItemSpecial: {
	field: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	type: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	key: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
}

#CuratedItem: {
	cls: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	enumIdent: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	name: string & =~"^item_[A-Za-z0-9_]*$"
	class: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	specials: [...#CuratedItemSpecial]
}

#CuratedAbility: {
	enumIdent: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	name: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
}

#CuratedAbilityClass: {
	norm: string & =~"^[a-z0-9]+$"
	cls: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
}

#CuratedHero: {
	cls: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	enumIdent: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	name: string & =~"^npc_dota_hero_[A-Za-z0-9_]*$"
}

#CuratedBuff: {
	cls: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	enumIdent: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	name: string & =~"^modifier_[A-Za-z0-9_]*$"
}

#SpecialRType: "float" | "bool" | "Duration" | "Distance" | "Damage" | "Mana" | "Health" | "Percent" | "Speed" | "int32_t"

#SpecialTypePin: {
	key: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	rtype: #SpecialRType
}

#SpecialDurationPair: {
	first: string & =~"^[a-z][a-z0-9_]*$"
	second: string & =~"^[a-z][a-z0-9_]*$"
}

#SchemaTypeMap: {
	from: string
	to: string
}

#BlobType: {
	size: int & >=0
	type: string
}

#UniformAlias: {
	alias: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	rtype: string
	zero: string
	candidates: [...string]
	banned: [...string]
}

#LuaBehaviorFlag: {
	from: string
	to: string & =~"^DOTA_ABILITY_BEHAVIOR_[A-Z0-9_]+$"
}

// Unit-order descriptor: one DOTA_UNIT_ORDER_* row, curated arg shape,
// default arbitration priority, optional legacy helper alias.
#OrderArg: "target" | "pos" | "dir" | "ability" | "num"

// Console-command registry entry: IDA-verified name, raw flag word,
// cheat bit, help text. Commands take free-form string args at call
// time (see ConCommand::Run); typed arg descriptors are a follow-up
// needing callback-signature analysis.
#CuratedConCommand: {
	// Short C++ identifier, e.g. "CameraCenter".
	ident: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	// Engine command name, e.g. "dota_camera_center".
	name: string & =~"^[a-z][a-z0-9_]*$"
	// Raw FCVAR word from the registration call site.
	flags: int & >= 0
	// Whether flags carry FCVAR_CHEAT (0x4000).
	cheat: bool
	help: string
	// Menu-group parent ident, "" = none.
	parent: string & =~"^[A-Za-z0-9_]*$"
	// False for engine-side entries absent from client.dll.
	verified: bool
}

// ConVar registry entry: IDA-verified name, engine value type, raw flag
// word, cheat bit, help text, optional menu parent group.
#ConVarKind: "int8" | "uint8" | "int16" | "uint16" | "int32" | "uint32" |
	"int64" | "uint64" | "float32" | "float64" | "string" | "color" |
	"vector2" | "vector3" | "vector4" | "qangle" | "vectorws" |
	"undefined" | "unknown"

#CuratedConVar: {
	// Short C++ identifier, e.g. "CameraDistance".
	ident: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	// Engine convar name, e.g. "dota_camera_distance".
	name: string & =~"^[a-z][a-z0-9_]*$"
	kind: #ConVarKind
	// Raw FCVAR word from the registration call site.
	flags: int & >= 0
	// Whether flags carries FCVAR_CHEAT (0x4000).
	cheat: bool
	help: string
	// Menu-group parent ident, "" = none.
	parent: string & =~"^[A-Za-z0-9_]*$"
	// False for engine-side entries absent from client.dll.
	verified: bool
}

#CuratedOrder: {
	// Short C++ identifier, e.g. "MoveToPosition".
	ident: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	// Schema enum spelling, e.g. "DOTA_UNIT_ORDER_MOVE_TO_POSITION".
	schema: string & =~"^DOTA_UNIT_ORDER_[A-Z0-9_]+$"
	// OrderEvent fields this order populates, in call order.
	args: [...#OrderArg]
	// Enum::OrderPriority member used when the caller omits prio.
	prio: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	// Retired handwritten helper name kept as a thin wrapper.
	legacy?: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	doc: string
}

#ScriptManifest: {
	name: string & =~"^[A-Za-z][A-Za-z0-9_]{0,63}$"
	// Menu page, e.g. "easy".
	page: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	// Keyed by C++ member base name; every var path must live under
	// "page/...". The page-prefix rule is enforced here so a typo'd
	// path fails `cue vet` instead of creating an orphan widget.
	vars: [#MemberName]: (#ScriptVar & {path: =~"^\(page)/"})
}

// All script manifests, keyed by script name (matches the generated
// header name "<name>_config.gen.hpp").
manifests: [string]: #ScriptManifest

// Schema view roster (SAM-93): curated engine classes + hot fields for the
// generated SchemaSystem_001 views. Field membership is verified against
// third_party/internal-sdk/<module>/structs/<cls>.hpp; the generator
// resolves (module, class, field) Hash32 -> offset at runtime through
// Schema_ResolveOffsetByHash and caches it per view object — no hardcoded
// offsets anywhere in the output.
#SchemaViewField: {
	// Schema field name, e.g. "m_flMana".
	field: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	// View accessor name, e.g. "Mana".
	accessor: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	// Schema type name, from-side of classTables.schemaTypes.
	type: string & =~"^[A-Za-z][A-Za-z0-9_*]*$"
}

#SchemaView: {
	// View struct name, e.g. "BaseNpcView".
	view: string & =~"^[A-Za-z][A-Za-z0-9_]*$"
	// Engine class name as spelled by the schema dump.
	cls: string & =~"^C[A-Za-z0-9_]+$"
	// Schema module the class lives in.
	module: "client" | "server"
	fields: [...#SchemaViewField]
}

schemaViews: [...#SchemaView]

// SAM-169: enriched class-member IR vocabulary (plan D-04/D-26). This is
// the single schema: the offline JSON-Schema copy is
// tools/ir/ir.schema.json, parity-checked by `python3 tools/ir/ir.py
// --self-test`. Member readers ignore unknown keys and refuse unknown
// ir_version majors; manual fixes live in ir-overrides/*.json (D-26),
// never in generated code.

// D-04 unit vocabulary for one member.
#IrUnit: "float" | "bool" | "Duration" | "Distance" | "Damage" | "Mana" | "Health" | "Percent" | "Speed" | "Angle" | "int32_t"

// Member read level, R-08 verb levels reused.
#IrThreadLevel: "Any" | "ReadPhase" | "Game" | "Draw" | "Raw"

// One enriched class member: base (name/type/offset/size) + D-04 fields.
#IrMember: {
	name: string
	type: string
	offset: int & >=0
	size: int & >=0
	unit?: #IrUnit
	range?: {
		min: number
		max: number
	}
	networked?: bool
	thread_level?: #IrThreadLevel
	snapshot_column?: bool
	confidence?: number & >=0 & <=1
	source?: "offline" | "online" | "kv" | "manual"
	scaling?: {
		stacks?: bool
		aghanim?: bool
	}
	stability?: string
	doc?: string
	game_ref?: string
	since_patch?: string
}

// One manual override (D-26): every entry carries a reason and a
// review_by patch; entries matching no IR field warn as unused.
#IrOverride: {
	class: string & !=""
	field: string & !=""
	patch: {
		unit?: #IrUnit
		range?: {
			min: number
			max: number
		}
		networked?: bool
		thread_level?: #IrThreadLevel
		snapshot_column?: bool
		confidence?: number & >=0 & <=1
		source?: "offline" | "online" | "kv" | "manual"
		scaling?: {
			stacks?: bool
			aghanim?: bool
		}
		stability?: string
		doc?: string
		game_ref?: string
		since_patch?: string
	}
	reason: string & !=""
	review_by: string & !=""
}
