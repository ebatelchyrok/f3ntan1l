package codegen

// Registry of every codegen-rs CLI input and its single allowed source
// (SAM-49). Curated data must come from `cue export` of this module;
// anything else must come from a live dump/VPK, a committed repo file,
// or the CLI itself. Adding a new --flag to codegen-rs without an entry
// here fails `just codegen-inputs-check`.
// Sources: cue = this module via `cue export`; live-dump = schema-dump tree;
// live-vpk = game VPK; repo = committed file; legacy-lua = deleted VPK probes
// (JSONs unavailable — do not add new consumers); pipeline = emitter-to-emitter
// intermediate; cli = mode switch, NAME selector or output path.
codegenInputs: [...{
    flag: string
    source: "cue" | "live-dump" | "live-vpk" | "repo" | "legacy-lua" | "pipeline" | "cli"
    note: string
}]

codegenInputs: [
    {flag: "--canonical", note: "canonicalSpecialKeys export", source: "cue"},
    {flag: "--canonical-abilities", note: "canonicalAbilities export", source: "cue"},
    {flag: "--canonical-buffs", note: "canonicalBuffs export", source: "cue"},
    {flag: "--canonical-buff-facts", note: "canonicalBuffFacts export", source: "cue"},
    {flag: "--canonical-heroes", note: "canonicalHeroes export", source: "cue"},
    {flag: "--canonical-items", note: "canonicalItems export", source: "cue"},
    {flag: "--canonical-kinds", note: "specialKindTables export", source: "cue"},
    {flag: "--modifier-states", note: "modifierStates export (K4 modifier semantics)", source: "cue"},
    {flag: "--ability-modifiers", note: "abilityModifiers export (K4 ability pins)", source: "cue"},
    {flag: "--semantic-methods", note: "semanticMethods export (K6 curated accessors)", source: "cue"},
    {flag: "--special-key-renames", note: "specialKeyRenames export (K6 exact SpecialKey ties)", source: "cue"},
    {flag: "--ability-classes", note: "canonicalAbilityClasses export (class pins)", source: "cue"},
    {flag: "--class-tables", note: "classTables export", source: "cue"},
    {flag: "--orders", note: "canonicalOrders export", source: "cue"},
    {flag: "--concommands", note: "canonicalConCommands export", source: "cue"},
    {flag: "--convars", note: "canonicalConVars export", source: "cue"},
    {flag: "--ir", note: "routing/manifests exports (script-config, parity)", source: "cue"},
    {flag: "--dump-dir", note: "schema-dump tree (live game dump)", source: "live-dump"},
    {flag: "--vpk-dir", note: "game dir with pak01_dir.vpk (live game data)", source: "live-vpk"},
    {flag: "--vpk-path", note: "single VPK file (live game data)", source: "live-vpk"},
    {flag: "--schema-tables", note: "schema-dump derived JSON (live game dump)", source: "live-dump"},
    {flag: "--unit-tables", note: "schema-dump derived JSON (live game dump)", source: "live-dump"},
    {flag: "--game-tables", note: "schema-dump derived JSON (live game dump)", source: "live-dump"},
    {flag: "--gc-messages", note: "gcMessages export (per-message GC roster)", source: "cue"},
    {flag: "--schema-views", note: "schemaViews export (schema views roster)", source: "cue"},
    {flag: "--protobuf-fields", note: "committed protobuf_fields.gen.hpp snapshot", source: "repo"},
    {flag: "--domain-ids", note: "domain-ids JSON (live game-database emit only)", source: "live-dump"},
    {flag: "--lua-abilities", note: "deleted lua probe output — unavailable, no new consumers", source: "legacy-lua"},
    {flag: "--lua-behaviors", note: "deleted lua probe output — unavailable, no new consumers", source: "legacy-lua"},
    {flag: "--lua-buffs", note: "deleted lua probe output — unavailable, no new consumers", source: "legacy-lua"},
    {flag: "--lua-facets", note: "deleted lua probe output — unavailable, no new consumers", source: "legacy-lua"},
    {flag: "--lua-gamedb", note: "deleted lua probe output — unavailable, no new consumers", source: "legacy-lua"},
    {flag: "--lua-heroes", note: "deleted lua probe output — unavailable, no new consumers", source: "legacy-lua"},
    {flag: "--lua-hero-specs", note: "deleted lua probe output — unavailable, no new consumers", source: "legacy-lua"},
    {flag: "--lua-items", note: "deleted lua probe output — unavailable, no new consumers", source: "legacy-lua"},
    {flag: "--loc", note: "committed loc_tokens (host/include/generated)", source: "repo"},
    {flag: "--prev-header", note: "committed header as baseline input", source: "repo"},
    {flag: "--repo-root", note: "repo root for schema fallback resolution", source: "repo"},
    {flag: "--schema-enums", note: "committed schema_enums header as input", source: "repo"},
    {flag: "--wrapper-zip", note: "committed third_party/wrapper-master.zip", source: "repo"},
    {flag: "--ability-stems", note: "stems file from a previous ability-stems emit", source: "pipeline"},
    {flag: "--ir-hash", note: "sha256 of the normalized IR snapshot (computed by just gen)", source: "pipeline"},
    {flag: "--dota-build", note: "Dota build under generation (source2-dump/EXPECTED_REVISION)", source: "pipeline"},
    {flag: "--emit", note: "family selector, no data", source: "cli"},
    {flag: "--out", note: "output file path, no data", source: "cli"},
    {flag: "--out-dir", note: "output dir path, no data", source: "cli"},
    {flag: "--check", note: "boolean mode switch, no data", source: "cli"},
    {flag: "--strict", note: "boolean mode switch, no data", source: "cli"},
    {flag: "--script", note: "config NAME selector (easy/hard), no data", source: "cli"},
    {flag: "--suggested-out", note: "suggestions output path, no data", source: "cli"},
]
