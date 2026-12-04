package codegen

// Curated hero roster (transcribed 1:1 from
// tools/gen/gen_domain_sdk.py: CANONICAL_HEROES). Order matters:
// the generator emits them first, in this order.

canonicalHeroes: [...#CuratedHero] & [
    {cls: "Tinker", enumIdent: "Tinker", name: "npc_dota_hero_tinker"},
    {cls: "ArcWarden", enumIdent: "ArcWarden", name: "npc_dota_hero_arc_warden"},
]
