package codegen

// Curated item roster (transcribed 1:1 from
// the legacy Python generator: CANONICAL_ITEMS). Order matters:
// the generator emits them first, in this order.

canonicalItems: [...#CuratedItem] & [
    {
        cls: "BlinkDagger",
        enumIdent: "Blink",
        name: "item_blink",
        class: "CTargetedPointItem",
        specials: [
            {field: "MaxBlinkRange", type: "Distance", key: "BlinkRange"},
            {field: "ClampRange", type: "Distance", key: "BlinkRangeClamp"},
            {field: "DamageCooldown", type: "Duration", key: "BlinkDamageCooldown"},
        ],
    },
    {
        cls: "Sheepstick",
        enumIdent: "Sheepstick",
        name: "item_sheepstick",
        class: "CTargetedUnitItem",
        specials: [
            {field: "HexDuration", type: "Duration", key: "SheepDuration"},
            {field: "TargetMoveSpeed", type: "float", key: "SheepMovementSpeed"},
        ],
    },
    {
        cls: "Bottle",
        enumIdent: "Bottle",
        name: "item_bottle",
        class: "CNoTargetItem",
        specials: [
            {field: "ManaPerCharge", type: "Mana", key: "ManaRestore"},
            {field: "HealthPerCharge", type: "Health", key: "HealthRestore"},
        ],
    },
    {
        cls: "PowerTreads",
        enumIdent: "PowerTreads",
        name: "item_power_treads",
        class: "CNoTargetItem",
        specials: [],
    },
    {
        cls: "SoulRing",
        enumIdent: "SoulRing",
        name: "item_soul_ring",
        class: "CNoTargetItem",
        specials: [],
    },
    {
        cls: "ArcaneBoots",
        enumIdent: "ArcaneBoots",
        name: "item_arcane_boots",
        class: "CNoTargetItem",
        specials: [
            {field: "ManaPerCast", type: "Mana", key: "ManaRestore"},
        ],
    },
    {
        cls: "PhaseBoots",
        enumIdent: "PhaseBoots",
        name: "item_phase_boots",
        class: "CNoTargetItem",
        specials: [],
    },
    {
        cls: "BlackKingBar",
        enumIdent: "BlackKingBar",
        name: "item_black_king_bar",
        class: "CNoTargetItem",
        specials: [
            {field: "AvatarDuration", type: "Duration", key: "Duration"},
        ],
    },
    {
        cls: "ForceStaff",
        enumIdent: "ForceStaff",
        name: "item_force_staff",
        class: "CTargetedUnitItem",
        specials: [
            {field: "PushDistance", type: "Distance", key: "PushLength"},
        ],
    },
    {
        cls: "HurricanePike",
        enumIdent: "HurricanePike",
        name: "item_hurricane_pike",
        class: "CTargetedUnitItem",
        specials: [
            {field: "PushDistance", type: "Distance", key: "PushLength"},
        ],
    },
    {
        cls: "EulsScepter",
        enumIdent: "EulsScepter",
        name: "item_cyclone",
        class: "CTargetedUnitItem",
        specials: [
            {field: "CycloneDuration", type: "Duration", key: "Duration"},
        ],
    },
    {
        cls: "WindWaker",
        enumIdent: "WindWaker",
        name: "item_wind_waker",
        class: "CTargetedUnitItem",
        specials: [
            {field: "CycloneDuration", type: "Duration", key: "Duration"},
        ],
    },
    {
        cls: "LotusOrb",
        enumIdent: "LotusOrb",
        name: "item_lotus_orb",
        class: "CTargetedUnitItem",
        specials: [
            {field: "ShellDuration", type: "Duration", key: "Duration"},
        ],
    },
    {
        cls: "Orchid",
        enumIdent: "Orchid",
        name: "item_orchid",
        class: "CTargetedUnitItem",
        specials: [
            {field: "SilenceDuration", type: "Duration", key: "Duration"},
        ],
    },
    {
        cls: "Bloodthorn",
        enumIdent: "Bloodthorn",
        name: "item_bloodthorn",
        class: "CTargetedUnitItem",
        specials: [
            {field: "SilenceDuration", type: "Duration", key: "Duration"},
        ],
    },
    {
        cls: "AbyssalBlade",
        enumIdent: "AbyssalBlade",
        name: "item_abyssal_blade",
        class: "CTargetedUnitItem",
        specials: [],
    },
    {
        cls: "ShivasGuard",
        enumIdent: "ShivasGuard",
        name: "item_shivas_guard",
        class: "CNoTargetItem",
        specials: [
            {field: "BlastRadius", type: "Distance", key: "Radius"},
        ],
    },
    {
        cls: "Dagon",
        enumIdent: "Dagon",
        name: "item_dagon",
        class: "CTargetedUnitItem",
        specials: [
            {field: "BurstDamage", type: "Damage", key: "Damage"},
        ],
    },
    {
        cls: "Dagon5",
        enumIdent: "Dagon5",
        name: "item_dagon_5",
        class: "CTargetedUnitItem",
        specials: [
            {field: "BurstDamage", type: "Damage", key: "Damage"},
        ],
    },
    {
        cls: "EtherealBlade",
        enumIdent: "EtherealBlade",
        name: "item_ethereal_blade",
        class: "CTargetedUnitItem",
        specials: [
            {field: "EtherDuration", type: "Duration", key: "Duration"},
        ],
    },
    {
        cls: "GlimmerCape",
        enumIdent: "GlimmerCape",
        name: "item_glimmer_cape",
        class: "CTargetedUnitItem",
        specials: [
            {field: "BarrierAmount", type: "Damage", key: "DamageAbsorb"},
        ],
    },
    {
        cls: "MantaStyle",
        enumIdent: "MantaStyle",
        name: "item_manta",
        class: "CNoTargetItem",
        specials: [],
    },
    {
        cls: "LinkensSphere",
        enumIdent: "LinkensSphere",
        name: "item_sphere",
        class: "CTargetedUnitItem",
        specials: [],
    },
    {
        cls: "MagicWand",
        enumIdent: "MagicWand",
        name: "item_magic_wand",
        class: "CNoTargetItem",
        specials: [],
    },
    {
        cls: "MagicStick",
        enumIdent: "MagicStick",
        name: "item_magic_stick",
        class: "CNoTargetItem",
        specials: [],
    },
    {
        cls: "Pipe",
        enumIdent: "Pipe",
        name: "item_pipe",
        class: "CNoTargetItem",
        specials: [],
    },
    {
        cls: "CrimsonGuard",
        enumIdent: "CrimsonGuard",
        name: "item_crimson_guard",
        class: "CNoTargetItem",
        specials: [],
    },
    {
        cls: "Mekansm",
        enumIdent: "Mekansm",
        name: "item_mekansm",
        class: "CNoTargetItem",
        specials: [],
    },
    {
        cls: "GuardianGreaves",
        enumIdent: "GuardianGreaves",
        name: "item_guardian_greaves",
        class: "CNoTargetItem",
        specials: [],
    },
    {
        cls: "RodOfAtos",
        enumIdent: "RodOfAtos",
        name: "item_rod_of_atos",
        class: "CTargetedUnitItem",
        specials: [],
    },
    {
        cls: "Gleipnir",
        enumIdent: "Gleipnir",
        name: "item_gungir",
        class: "CTargetedPointItem",
        specials: [
            {field: "RootRadius", type: "Distance", key: "Radius"},
        ],
    },
    {
        cls: "Nullifier",
        enumIdent: "Nullifier",
        name: "item_nullifier",
        class: "CTargetedUnitItem",
        specials: [],
    },
    {
        cls: "ShadowBlade",
        enumIdent: "ShadowBlade",
        name: "item_invis_sword",
        class: "CNoTargetItem",
        specials: [],
    },
    {
        cls: "SilverEdge",
        enumIdent: "SilverEdge",
        name: "item_silver_edge",
        class: "CNoTargetItem",
        specials: [],
    },
]
