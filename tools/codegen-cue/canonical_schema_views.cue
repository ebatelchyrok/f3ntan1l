package codegen

// Curated schema-view roster (SAM-93). Every (class, field) pair is verified
// against third_party/internal-sdk/client/structs/<cls>.hpp; every type must
// exist from-side in classTables.schemaTypes. The generator
// (codegen-rs --emit schema-views) resolves (module, class, field)
// Hash32 -> offset via Schema_ResolveOffsetByHash (host SchemaSystem_001
// cache) once per view object and caches it — no hardcoded offsets.

schemaViews: [...#SchemaView] & [
	{
		view: "BaseNpcView"
		cls: "C_DOTA_BaseNPC"
		module: "client"
		fields: [
			{field: "m_flMana", accessor: "Mana", type: "float"},
			{field: "m_flMaxMana", accessor: "MaxMana", type: "float"},
			{field: "m_flManaRegen", accessor: "ManaRegen", type: "float"},
		]
	},
	{
		view: "BaseAbilityView"
		cls: "C_DOTABaseAbility"
		module: "client"
		fields: [
			{field: "m_fCooldown", accessor: "Cooldown", type: "float"},
			{field: "m_iManaCost", accessor: "ManaCost", type: "int32_t"},
			{field: "m_iLevel", accessor: "Level", type: "int32_t"},
		]
	},
	{
		view: "BuffView"
		cls: "CDOTA_Buff"
		module: "client"
		fields: [
			{field: "m_flDuration", accessor: "Duration", type: "float"},
			{field: "m_iStackCount", accessor: "StackCount", type: "int32_t"},
			{field: "m_hCaster", accessor: "Caster", type: "CHandle"},
		]
	},
]
