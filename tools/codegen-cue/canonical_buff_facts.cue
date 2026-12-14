package codegen

// SAM-141/K7: curated buff facts (codegen_v4.md §3.2).
//
// kind/dispel/source/doc per modifier. Only modifiers with a row render
// kKind/kDispel/kSource members ("no fact, no member", codegen_v4.md §1).
// kStates comes from modifierStates (K4); the buff emitter cross-checks
// every row against the known buff roster (fail-closed).

#BuffSource: "Item" | "Ability"

#BuffFact: {
    modifier: string & =~"^modifier_[a-z0-9_]+$"
    kind: "Buff" | "Debuff"
    dispel: "None" | "Basic" | "Strong"
    sourceKind: #BuffSource
    sourceIdent: string & =~"^[A-Za-z0-9_]+$"
    loc: string
}

canonicalBuffFacts: [...#BuffFact] & [
    {modifier: "modifier_sheepstick_debuff", kind: "Debuff", dispel: "Strong", sourceKind: "Item", sourceIdent: "Sheepstick", loc: "Hex (Scythe of Vyse)"},
    {modifier: "modifier_lion_voodoo", kind: "Debuff", dispel: "Strong", sourceKind: "Ability", sourceIdent: "LionVoodoo", loc: "Hex (Voodoo)"},
]
