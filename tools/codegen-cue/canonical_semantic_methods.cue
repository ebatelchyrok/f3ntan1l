package codegen

// K6: curated semantic methods and SpecialKey renames (SAM-143).
//
// A semantic accessor (`StunDuration()`, `HexDuration()`, `AoERadius()`)
// renders ONLY from a row below: `method` names the game meaning,
// `special` names the raw special carrying it, `note` records the
// justification (K4 modifier states + K3 type pin). No row, no method:
// heuristics never enter the ability surface (codegen_v4.md §1 п.3).
// The consumed special renders only as the semantic method, never as a
// plain accessor (`duration` in LionImpale is `StunDuration()`, not
// `Duration()`).
#SemanticMethod: {
    ability: string & =~"^[a-z0-9_]+$"
    method:  string & =~"^[A-Za-z][A-Za-z0-9]*$"
    special: string & =~"^[A-Za-z0-9_]+$"
    note:    string
}

semanticMethods: [...#SemanticMethod] & [
    {ability: "lion_impale", method: "StunDuration", special: "duration",
     note: "K4: modifier_lion_impale states=[Stunned]; duration is the stun length (K3 Duration pin)"},
    {ability: "lion_voodoo", method: "HexDuration", special: "duration",
     note: "K4: modifier_lion_voodoo states=[Hexed]; duration is the hex length (K3 Duration pin)"},
    {ability: "invoker_sun_strike", method: "AoERadius", special: "area_of_effect",
     note: "point nuke; area_of_effect is the strike radius (K3 area_of_effect rule -> Distance)"},
]

// K6: exact SpecialKey ties that no naming rule can resolve. Each row moves
// one raw to its final enumerator; the generator keeps the old spelling as
// a deprecated alias. Empty today: the 15 orthographic ties coexist by
// faithful spelling (Movespeed next to MoveSpeed) and shield_duration
// inherits ShieldDuration after buff_duration took BuffDuration.
#SpecialKeyRename: {
    raw:  string & =~"^[A-Za-z0-9_]+$"
    name: string & =~"^[A-Za-z][A-Za-z0-9]*$"
    note: string
}

specialKeyRenames: [...#SpecialKeyRename] & [
]
