package codegen

// Curated buff roster (transcribed 1:1 from
// the legacy Python generator: CANONICAL_BUFFS). Order matters:
// the generator emits them first, in this order.

canonicalBuffs: [...#CuratedBuff] & [
    {cls: "FountainAura", enumIdent: "Modifier_FountainAuraBuff", name: "modifier_fountain_aura_buff"},
    {cls: "BottleRegen", enumIdent: "Modifier_BottleRegeneration", name: "modifier_bottle_regeneration"},
    {cls: "SheepstickHex", enumIdent: "Modifier_SheepstickDebuff", name: "modifier_sheepstick_debuff"},
    {cls: "EulsCyclone", enumIdent: "Modifier_EulCyclone", name: "modifier_eul_cyclone"},
    {cls: "BlackKingBarImmune", enumIdent: "Modifier_BlackKingBarImmune", name: "modifier_black_king_bar_immune"},
    {cls: "LinkensSphere", enumIdent: "Modifier_ItemSphereTarget", name: "modifier_item_sphere_target"},
    {cls: "LotusOrbActive", enumIdent: "Modifier_ItemLotusOrbActive", name: "modifier_item_lotus_orb_active"},
    {cls: "GlimmerCape", enumIdent: "Modifier_ItemGlimmerCapeFade", name: "modifier_item_glimmer_cape_fade"},
    {cls: "ShallowGrave", enumIdent: "Modifier_DazzleShallowGrave", name: "modifier_dazzle_shallow_grave"},
    {cls: "FalsePromise", enumIdent: "Modifier_OracleFalsePromiseTimer", name: "modifier_oracle_false_promise_timer"},
    {cls: "AphoticShield", enumIdent: "Modifier_AbaddonAphoticShield", name: "modifier_abaddon_aphotic_shield"},
    {cls: "Teleporting", enumIdent: "Modifier_Teleporting", name: "modifier_teleporting"},
    {cls: "ArcFluxAlone", enumIdent: "Modifier_ArcWarden_FluxAlone", name: "modifier_arc_warden_flux_alone"},
    {cls: "TempestDouble", enumIdent: "Modifier_ArcWarden_TempestDouble", name: "modifier_arc_warden_tempest_double"},
    {cls: "RuneDoubleDamage", enumIdent: "Modifier_RuneDoubleDamage", name: "modifier_rune_doubledamage"},
    {cls: "RuneHaste", enumIdent: "Modifier_RuneHaste", name: "modifier_rune_haste"},
    {cls: "RuneArcane", enumIdent: "Modifier_RuneArcane", name: "modifier_rune_arcane"},
    // SAM-141/K7: curated pin (tribunal: эталонный плагин типизирован через
    // buffs::LionVoodoo; схема даёт только Modifier_LionVoodoo в хвосте).
    {cls: "LionVoodoo", enumIdent: "Modifier_LionVoodoo", name: "modifier_lion_voodoo"},
]
