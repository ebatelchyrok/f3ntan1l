# fenv-codegen

C++20 code-generation foundation for the Fentanyl SDK. It is the production
replacement for the Python reference model in `tools/fentanyl_codegen/`
(`PROTOTYPE.md`), which stays as specification and fixtures only.

No Python is involved at runtime or build time. The tool reads existing inputs
and writes only its own deterministic artifact; it never guesses an engine
offset and never invents a C++ type.

## Build and test (Windows, MSVC x64)

```powershell
just fenv-codegen-build        # CMake -> tools/fenv-codegen/build/bin/Release
just fenv-codegen-self-test    # 391 checks, golden bytes + determinism
```

`--self-test` adds one more check when a schema dump with `_all-modules.json`
is available (`--dump-dir` or `source2-dump/schema-dump/*`): parity of the four
generated schema registries against the committed headers. The gate requires
exact equality when the dump is complete (`schema` source `dump_json`): every
shared row must match, and no committed row may be missing or extra
(`mismatched`/`missing`/`extra` counters, not just `matched == compared`).
Without a dump the check prints `SKIP` and does not fail; the row-set accounting
itself is always exercised against the golden fixture. Four further checks
compare the emitted event, payload-view, fire-builder and localization
artifacts with the committed headers (`ids/keys/types/views/builders`,
`token/internal/kind`, code line by code line) and fail on any mismatched
line, including when the input came from a VPK rebuild rather than the
committed header; they print `SKIP` when those committed headers are absent. The domain emitters add nineteen checks (fixture
shapes, fixture canonical pins, synthetic recipes/talents/facets/classes, FNV
recomputation, canonical-pin presence, pinned special types, Lua ability
metadata, hero shard determinism and the committed-header parity gates); the
parity gates need a VPK/VPK snapshot plus the wrapper snapshot and Lua gameplay
dumps and print `SKIP` otherwise. The AbilityValues / SpecialKey value-type
emitters add ten more (Python-`repr` literal vectors, a synthetic AbilityValues
fixture covering every delta form and skip path, render byte-stability, the
kind-pin round trip and the committed-header parity gates). The game-database
emitter adds twelve (Lua value-tree semantics, typed ItemSpec/AbilitySpec/
HeroSpec/ThreatSpec fixtures, popper selection, fallback-only threats,
double-render stability and the committed count/struct parity gate). The netprop
emitter adds sixteen (synthetic serializer rows, derived paths, duplicate
collapse, version tie-break, both lookups, private-index alignment, five tamper
rejections and a live-dump check that prints `SKIP` without rows). The wire-id
half adds eighteen (synthetic `FileDescriptorProto` blobs, pinned CLC/NET/SVC
ranges, the three VERIFIED SVC pins, both lookups, duplicate collapse, seven
tamper rejections, byte stability, the address-free contract and a live-blob
check that prints `SKIP` without blobs).

Direct CMake:

```powershell
cmake -S tools/fenv-codegen -B tools/fenv-codegen/build -G "Visual Studio 17 2022" -A x64
cmake --build tools/fenv-codegen/build --config Release --parallel
```

The target is compiled with `/W4 /permissive- /utf-8 /EHsc- /GR-`, the static
CRT, and no exception/RTTI use in project code. `nlohmann/json` is the vendored
`source2-dump/dezlock-dump/vendor/json.hpp`, built with `JSON_NOEXCEPTION`.

The tool is built **Release only**: `CMakeLists.txt` pins
`CMAKE_CONFIGURATION_TYPES` (multi-config generators) / `CMAKE_BUILD_TYPE`
(single-config) to `Release`, so no Debug or RelWithDebInfo tree is ever
produced. `just fenv-codegen-self-test` and CI expect
`build/bin/Release/fenv-codegen.exe`.

### Fast path (Ninja preset)

```powershell
pwsh -NoLogo -NoProfile -File tools/fenv-codegen/build-ninja.ps1
```

`build-ninja.ps1` bootstraps the MSVC x64 environment (`vcvars64.bat`, located
through `VCINSTALLDIR` or `vswhere`), then configures and builds the
`ninja-msvc` preset in `CMakePresets.json` (`-G Ninja`, Release,
`build-ninja/bin/fenv-codegen.exe`). `/MP` is dropped for Ninja because Ninja
already parallelizes at the build-system level; the Visual Studio generator
keeps it.

`sccache` is an explicit, environment-gated compiler launcher: the preset sets
`CMAKE_CXX_COMPILER_LAUNCHER=$env{FENV_CODEGEN_SCCACHE}`, which is empty unless
you set it. `FENV_CODEGEN_SCCACHE=1` resolves `sccache` from `PATH`, or set the
variable to a full path. A broken or unconfigured cache therefore cannot break
`just fenv-codegen-build`.

### Translation units

`main.cpp` is the dispatch table only. The work is split by domain so editing
one family's emitter or checks no longer recompiles one ~28 s TU:

| TU | Contents |
| --- | --- |
| `main.cpp` | `main`, action switch |
| `cli.cpp` / `cli.hpp` | argument parsing, usage text, exit codes, `Cli` |
| `pipeline.cpp` / `pipeline.hpp` | IR -> normalize pipeline, summary/log helpers, `sdk/include` guard |
| `discovery.cpp` / `discovery.hpp` | dump / fenv-IR / wire-blob directory discovery |
| `commands.cpp` / `commands.hpp` / `emit_commands.hpp` | `--emit` family router and command declarations |
| `selftest_runner.cpp` / `selftest_support.cpp` / `selftest.hpp` | self-test driver, shared `TestState`, golden fixture, helper predicates |
| `selftest_core.cpp` | hash/canonical-type/JSON-writer contracts, golden manifest, normalize, degraded sources, `--emit-manifest` + `--check-drift` |
| `selftest_schema.cpp` | `--emit schema-*` and schema registries/parity |
| `selftest_events.cpp` | `--emit events|event-payloads|event-fire|loc` and their parity |
| `selftest_domain.cpp` | `--emit domain-ids|recipes|talents|facets|items|abilities|buffs|heroes|units-buildings` |
| `selftest_gamedb.cpp` | `--emit game-database` (Lua value reader + emitter) |
| `selftest_specials.cpp` | `--emit ability-specials|special-kinds` |
| `selftest_map.cpp` | `--emit map` |
| `selftest_ir.cpp` | fenv DumpIR / offline PE probe IR / numeric hardening |
| `selftest_engine.cpp` | `--emit engine-interfaces` |
| `selftest_netprops.cpp` | `--emit netprops` (serializer rows + wire-ID half) |
| `selftest_wire.cpp` | wire message-ID parsing self-test |
| `selftest_hud.cpp` | `--emit hud` |
| `selftest_globals.cpp` | `--emit globals` |
| `selftest_players_teams.cpp` | `--emit players-teams` |
| `selftest_entities_roles.cpp` | `--emit entities-roles` |

The split is behaviour-preserving by contract: the self-test groups run in the
original block order (`selftest_runner.cpp`), the check count and PASS/FAIL
stream are stable (391 checks), and the emitted artifacts stay byte-identical
(the golden manifest compare inside `--self-test` and the byte-stability checks
in every family enforce it).

## CLI

```
fenv-codegen [options] <action>

  --self-test            golden-fixture semantics + determinism checks
  --emit-manifest        load IR, normalize, write manifest v2
  --check-drift          exit 1 when the manifest differs from the baseline
  --emit <family>        schema-fields|schema-arrays|schema-blobs|
                         schema-strings|events|event-payloads|event-fire|loc|
                         domain-ids|recipes|talents|facets|items|
                         abilities|buffs|heroes|units-buildings|
                         ability-specials|special-kinds|map|game-database|
                         engine-interfaces|netprops|resources|script-ids|netmsgs
                         engine-interfaces|netprops|globals|players-teams|
                         entities-roles
                         write their registry header into --out-dir; the
                         remaining families (schema|interfaces|vdata) stay
                         stubs (exit 3, write nothing)

  --repo-root <dir>      default: discovered from cwd (tools/fentanyl_codegen)
  --dump-dir <dir>       default: $FENTANYL_DUMP_DIR or newest
                         source2-dump/schema-dump/* with internal-sdk/
  --vpk-dir <dir>        directory with pak01_dir.vpk
  --vpk-cache <dir>      extracted VPK snapshot ($FENTANYL_VPK_CACHE,
                         source2-dump/vpk)
  --map <path>           explicit maps/dota.vpk for --emit map
                         (default: <vpk-dir>/maps/dota.vpk)
  --lua-lib <dir>        Lua gameplay dump dir (item_data/ability_data/
                         hero_data/threat_data.lua); explicit path only
  --wrapper-zip <path>   wrapper-master.zip snapshot; explicit path only
                         (missing = no wrapper input)
  --out <path>           manifest output (default tools/fenv-codegen/build/
                         manifest.json)
  --out-dir <dir>        generated header output (default tools/fenv-codegen/
                         build/out); sdk/include is refused
  --manifest <path>      --check-drift baseline
  --golden <dir>         --self-test fixture root
  --no-env               ignore FENTANYL_* environment discovery
```

Exit codes: `0` success / identical manifest / drift skipped (schema source is
`none`); `1` error or drift; `2` usage error (including an `--out-dir` inside
`sdk/include` or a fatal FNV-1a collision in the event tables); `3` legacy
`--emit` stub (the schema/event/localization families write and exit `0`).

## Source precedence

1. `<dump>/_all-modules.json` (dezlock dump v1), else `<dump>/fenv-ir.json` —
   the project dumper's `fenv::DumpIR`, validated against
   `source2-dump/fenv-schema/include/fenv/ir.hpp` (`fenv::kIrFormatVersion`,
   `fenv::kToolName`). Its flat `classes`/`fields`/`statics` collections are
   attached to their module (and kept in the flat tables), so class/field
   detail survives normalization; rows whose module or class is absent are
   counted. `meta.mode` is consumed: only `live` (the injected SchemaSystem
   worker) is a schema source. An offline `static` probe keeps its
   modules/exports/interfaces, its schema rows are ignored and counted
   (`fenv_ir_static_schema_ignored`, `fenv_static_schema_rows_ignored`), and
   the schema rows come from the committed manifest header instead;
2. committed `third_party/internal-sdk/_schema_manifest.hpp` +
   `_netprops.hpp` / `_globals.hpp`;
3. VPK (`pak01_dir.vpk` + shards) or an extracted snapshot for
   items/abilities/heroes/units/ability-ids, game events, localization;
4. committed generated headers for events/localization and engine interfaces.

Every skipped input increments a skip counter; nothing is silently dropped.
Source labels in the manifest stay the prototype vocabulary (`dump_json`,
`manifest_header`, `netprops_header`, `globals_header`, `d2d_header`,
`generated_header`, `vpk`, `cache`, `host_header`, `sdk_header`, `loc_header`,
`none`). Interfaces discovered in a fenv DumpIR are labelled `dump_json`
because that is where they came from.

## Manifest v2

`--emit-manifest` writes the byte-stable contract from `PROTOTYPE.md` §7:
sorted keys at every depth, 2-space indent, ASCII only (`\uXXXX` escapes),
integers only, LF, exactly one trailing newline, no absolute paths and no run
timestamp. `--self-test` proves byte equality against
`tools/fentanyl_codegen/tests/fixtures/golden/expected/manifest.json` and
identical bytes across two independent in-process runs; the `just` recipe can be
run twice and diffed for the process-level proof. The real-repository manifest
was also cross-checked byte-for-byte against the Python reference model during
the port (same inputs, 37 502 bytes).

Normalization follows `tools/fentanyl_codegen/normalize.py`: explicit sort key
per table, stable order, exact duplicates dropped and counted, FNV-1a 32
collisions reported and never removed.

## Schema registry emitters

`--emit schema-fields|schema-arrays|schema-blobs|schema-strings` resolve the
four `dota::schema` registries from the same normalized DumpIR and write
`schema_*.gen.hpp` into `--out-dir` (default `tools/fenv-codegen/build/out`).
Nothing is ever written under `sdk/include`; the run is refused if `--out-dir`
points there (both `--repo-root` and `--out-dir` are resolved to absolute
canonical paths first, so a relative `--repo-root` cannot bypass the guard). A
run that derives zero schema rows fails with `1` instead of writing an empty
registry; a requested family with no rows warns and still exits `0` when the
other families carry rows.

The rules mirror `tools/gen_domain_sdk.py` (the reference generator) so the
output is drop-in compatible with `dota/field_traits.hpp`:

- names and FNV-1a 32 hashes come from the dump spelling; identifiers are
  keyword-suffixed exactly like `schema_field_ident`;
- the canonical scalar table maps rich types to their SDK spelling
  (`Vector` -> `WorldPos` for scalar fields, `Vec3` for array elements),
  `CHandle<T>` -> 8-byte `Handle` with a 4-byte wire width, `void*` ->
  `uintptr_t`, enum widths to the matching integer type;
- fixed inline arrays become `FieldArrayTrait` with element/count/wire stride
  and compile-time size pins; `CUtlVector`/engine containers use the ABI
  container sizes so an array-of-container field reports the carrier size;
- opaque fields become `BlobTrait` with a coarse kind (vector / string /
  KeyValues / opaque) plus the `schema::blob` hash constants; native widths
  (1/2/4/8 bytes) are exposed as typed integer fields like the reference;
- `CUtlString`/`CUtlSymbolLarge` handles are `uintptr_t` string carriers;
  inline `char[N]` and pointer-backed carriers become `StringFieldTrait`
  entries keyed by field hash.

Every table is sorted by an explicit key (names for fields/arrays/blobs, hash
for strings), so two runs over the same dump produce identical bytes.
`--self-test` double-renders all four artifacts and, when a dump is available,
compares non-ambiguous entries with the committed headers on
count/hash/type/stride. Entries whose spelling resolves to more than one shape
are reported as `ambiguous` and excluded instead of guessed: the reference
resolves those through internal-sdk struct tiers, which a dump-only pipeline
does not have. Non-zero skip counters (`schema-skip: ...`) are printed so
nothing is dropped silently.

## Game-event and localization emitters

`--emit events`, `--emit event-payloads`, `--emit event-fire` and `--emit loc`
write `game_events.gen.hpp`, `game_event_payloads.gen.hpp`,
`game_event_fire.gen.hpp` and `loc_tokens.gen.hpp` into `--out-dir` (default
`tools/fenv-codegen/build/out`). The same guard refuses an `--out-dir` under
`sdk/include`, so a run can never rewrite the shipped headers.

Both event families read the normalized IR `events` table, which comes from
`resource/game.gameevents` in the VPK / VPK snapshot or, without one, from the
committed host/plugin `game_events.gen.hpp` (the host header keeps the
gameevents value spelling per key, so the type map stays exact). The rules are
a line-for-line port of `tools/gen_game_events.py`:

- `GameEventId` / `GameEventKey` enumerate the dump spelling in PascalCase,
  deduplicated in Python's `sorted()` order (`_2`, `_3`, ...) with a leading
  `_` for digit-first names and a trailing `_` on C++ keywords;
- `GameEventKeyType` maps `string/bool/byte/short/long/float/uint64/player`
  (plus `int -> Long` and `player_controller -> Player`); an unmapped spelling
  becomes `None` and increments `events-skip: events_unknown_key_type`;
- `kGameEventKeys` is sorted by `(event id, key hash)`, the name tables by
  identifier, and every event gets a payload `View` (identity + `Entity` even
  with no keys) plus `ViewFor`/`ViewOf` coverage and the `static_assert`
  mirror;
- every event also gets a fire `Params` struct plus a `Fire()` builder: one
  optional `fn::Option<T>` field per key (same order and member guard as the
  `View`), packed in table key order through the typed `Make*` helpers, with
  a per-event `static_assert` pinning the fire/payload key counts together;
- a FNV-1a 32 collision between two event ids or two key names is fatal (the
  reference generator raises there too): the run reports the pair and exits `1`
  without writing the artifact.

`--emit loc` rebuilds the SDK token index from the VPK / VPK snapshot when the
localization files are present: internals come from `scripts/npc/items.txt`,
`npc_abilities.txt`, `npc_heroes.txt` and per-hero `AbilityDefinitions`, and a
`Name`/`Description` row is emitted only when one of the reference generator's
candidate tokens exists. Icon rows use the first explicit icon field, else a
conventional `panorama/images/...` asset verified against the real VPK tree,
else the hero `Model` fallback — nothing is invented. Without those inputs the
committed `loc_tokens.gen.hpp` rows (which already carry token/internal/kind)
are the fallback source. Rows are sorted by `(kind, internal hash)`.

`--self-test` proves determinism for all three artifacts (double render, byte
equality) and, when the committed headers exist, compares them code line by
code line (comments and blank lines ignored) with the emitted artifacts, plus
the structural counts (`events/keys/slots`, `name/description/icon` rows). The
only intended difference is the provenance banner line.

## Domain id, recipe, talent and facet emitters

`--emit domain-ids|recipes|talents|facets` write the data-driven half of
`tools/gen_domain_sdk.py` into `--out-dir` (default
`tools/fenv-codegen/build/out`; `sdk/include` is refused):

| family | artifact | content |
| --- | --- | --- |
| `domain-ids` | `domain_ids.gen.hpp` | `SpecialKey`, `ItemId`, `AbilityId`, `HeroId`, `BuffId`, `UnitClassId`, `FacetId`, `TalentId`, `TalentSlot` |
| `recipes` | `game_database_recipes.gen.hpp` | `db::RecipeSpec` + `db::kRecipes` |
| `talents` | `game_database_talents.gen.hpp` | `db::HeroTalentSpec` + `db::kHeroTalents` |
| `facets` | `game_database_facets.gen.hpp` | `db::HeroFacetSpec` + `db::kHeroFacets` |

Every enum member is `FNV-1a 32(engine spelling)`: `item_blink`,
`npc_dota_hero_axe`, `tinker_laser`, `modifier_x`, `blink_range`,
`special_bonus_unique_axe`. Enumerator spelling follows the reference
(`sanitize_ident(to_pascal(...))`, `_2` dedup for special keys/facets, hash and
identifier conflict rules for talents). The reference's hand-curated
`CANONICAL_*` tables are ported into `src/canonical_tables.{hpp,cpp}`
(`CANONICAL_SPECIAL_KEYS`, `CANONICAL_SPECIAL_TYPE_BY_STR`, `CANONICAL_ITEMS`,
`CANONICAL_BUFFS`, `CANONICAL_ABILITIES`, `CANONICAL_ABILITY_CLASS_MAP`,
`CANONICAL_HEROES`, plus the Lua fallback keys): pinned rows are emitted first
with their exact spelling, so no discovery step can rename them. Inputs:

- **vdata + scripts** (`DumpIR` vdata table and the raw VPK / VPK snapshot):
  item, ability and ability-id names; `AbilityValues`/`AbilitySpecial` keys
  (`SpecialKey`); `ItemRequirements`/`ItemResult`/`ItemCost` (`RecipeSpec`); hero
  `Ability10..17` (`HeroTalentSpec`) and `Facets` blocks (`FacetId`,
  `HeroFacetSpec`). Hero ability definitions live in `AbilityDefinitions` inside
  per-hero files, so the scripts are parsed as well as the loader's vdata table.
  Like the reference, `item_recipe_*` scrolls are excluded from `ItemId` (they
  exist only in the recipe graph);
- **schema classes** (`DumpIR` classes, else
  `third_party/internal-sdk/{client/structs,client,server/structs,server}`):
  `BuffId` from `CDOTA_Modifier_*`, `UnitClassId` from the non-hero
  `C_DOTA_(BaseNPC|Unit|NPC)_*` classes, plus item/ability/hero classes the
  current script tree no longer carries (`C_DOTA_Item_*`, `C_DOTA_Ability_*`,
  `C_DOTA_Unit_Hero_*`);
- **wrapper snapshot** (`third_party/wrapper-master.zip`, `--wrapper-zip`): the
  TypeScript object names, `@WrapperClass` spellings and
  `tools/dumps/dump_mod_names.json`; a dependency-free ZIP/inflate reader
  (`src/wrapper_archive.cpp`) keeps the tool self-contained;
- **Lua gameplay dumps** (`src/lua_scan.cpp`, `--lua-lib` / `FENTANYL_LUA_LIB_DIR`
  / `third_party/lua-lib` / the umbrella lib): `ItemData.ITEMS`,
  `AbilityData.ABILITIES`, `HeroData.HEROES` and the `ThreatData` modifier
  tables. Without them the reference's embedded `FALLBACK_*` keys still apply.

`HeroId` is the wrapper/header/Lua class set, exactly like the reference (the
VPK hero roster only feeds talent/facet lookups). `TalentId` is the
`SpecialBonus*` subset of the final `AbilityId` enum, so the two can never
disagree on a talent row. `FacetId` comes from the VPK hero/unit `Facets`
blocks; the Lua hero facets are a strict subset on the current build, so they do
not add members (the parity gate would surface a build where they do).

Rows are ordered for their consumers, not for diffing: `kRecipes` by
`(result id, components)`, `kHeroTalents` by hero id, `kHeroFacets` by
`(hero id, facet hash)`, so the `RecipesFor`/`TalentsFor`/`FacetsFor` linear
scans see contiguous spans. Two runs over the same inputs produce identical
bytes (proven in-process and cross-process).

`--self-test` double-renders and rebuilds all four artifacts (byte equality),
recomputes `FNV-1a 32` for every emitted member (`domain: emitted ids are
FNV(spelling)`), and — when the committed headers are present — compares them
with `sdk/include/dota/generated/domain_ids.gen.hpp` and
`game_database.gen.hpp`:

- per enum: committed/emitted counts, `matched` (same hash), `renamed` (a
  spelling no committed alias of that hash uses), `missing` (committed only) and
  `extra` (emitted only);
- per fragment: row-set parity with identifiers resolved through the committed
  enums (`RecipeSpec` rows by result/components/mask/cost, `HeroTalentSpec` rows
  by hero/talents/count, `HeroFacetSpec` rows by hero/hash/name) plus a
  code-line comparison of the struct layout.

The self-test also fails — not merely reports — when a `CANONICAL_*` pin is
missing or renamed, and when a pinned `SpecialKey` loses its
`CANONICAL_SPECIAL_TYPE_BY_STR` value type. With complete inputs (VPK scripts +
wrapper snapshot + Lua dumps) the parity gate additionally requires exact
counts with no `missing`/`extra`/`renamed` row: on the current Dota build that
is `SpecialKey 4407`, `ItemId 788`, `AbilityId 3702`, `HeroId 132`,
`BuffId 3895`, `UnitClassId 111`, `FacetId 339`, `TalentId 1787`, plus `recipes
138/138`, `talents 127/127` and `facets 339/339`. With partial inputs the
check keeps the weaker overlap rule and prints `SKIP` for the exact gate.

## Data-driven game database emitter

`--emit game-database` writes `game_database.gen.hpp` into `--out-dir`
(default `tools/fenv-codegen/build/out`; `sdk/include` is refused) — the
data-driven core of `tools/gen_domain_sdk.py:write_game_database_header`:

| content | source |
| --- | --- |
| `db::ItemSpec` + `db::kItems` | `ItemData.ITEMS`, `ItemData.SAVE_GEOMETRY`, `ThreatData.SAVE_KIND` |
| `db::kLinkensPoppers` | active enemy unit-target items, curated priority order |
| `db::AbilitySpec` + `db::kAbilities` | `AbilityData.ABILITIES` values + `ThreatData` disable hints |
| `db::HeroSpec` + `db::kHeroes` | `HeroData.HEROES` |
| `db::ThreatSpec` + `db::kThreats` | `ThreatData.THREAT_PROFILE` / `THREAT_TETHER_RANGE` / `THREATS_ON_SELF` |
| `db::RecipeSpec` + `db::kRecipes` | resolved VPK `ItemRequirements` alternatives |
| `db::HeroTalentSpec` + `db::kHeroTalents` | hero `Ability10..17` slots |
| `db::HeroFacetSpec` + `db::kHeroFacets` | hero/unit `Facets` blocks |
| `FindItem/FindAbility/FindHero/FindThreat`, `ItemCost`, `ItemSaveKinds`, `ItemPushDistance`, `ItemSelfPushDistance`, `ThreatCounterMask`, `TetherBreakRange`, `LinkensPoppers`, `IsNuke/IsDisable/IsSave`, `IsNeutralItem`, `NeutralTier` | reads the item/ability/hero/threat tables above |
| `RecipesFor/HasRecipe`, `RecipeCost`, `ComponentsOf`, `BuildCost`, `TalentsFor/HasTalent`, `FacetsFor/FindFacet` | reads the recipe/talent/facet tables above |

The rich Lua reader lives in `src/lua_values.{hpp,cpp}`: it builds a small
value tree (`nil|bool|number|string|table`, keyed fields plus the positional
run of a list literal, mixed tables expose `_array`) exactly like the
reference `_parse_lua_table_src`, so `_num_first` / `_num_max` and the
`isinstance(..., list)` checks behave the same. Names whose FNV hash is not in
`ItemId`/`AbilityId`/`HeroId`/`BuffId` are dropped and counted
(`game_database_*_enum_missing`); nothing is emitted with an unresolved id.
`LoadLuaGameDatabase` seeds the reference's `FALLBACK_THREATS` /
`FALLBACK_TETHER_RANGES` before overlaying the dump (`src/lua_fallback.cpp`) —
that is what keeps `modifier_skywrath_mage_mystic_flare` in `kThreats` on the
current build.

Recipes, talents and facets are part of the composite artifact. Their struct
and array blocks use the same renderers as `--emit recipes`, `--emit talents`
and `--emit facets`, so standalone and composite output cannot drift in row
formatting. Rows are sorted by FNV id (poppers by priority/cost/id) and two runs
over the same inputs produce identical LF bytes with one trailing newline.

`--self-test` double-renders the artifact, checks the typed rows against a
hermetic fixture (item behavior/save kinds/geometry, ability values, hero
attributes, threat counters, popper selection, recipe/talent/facet rows,
fallback-only threats) and, with the real inputs, compares all eight array
counts and seven struct layouts with
`sdk/include/dota/generated/game_database.gen.hpp`: on the current build that is
`items 544/544`, `abilities 1949/1949`, `heroes 128/128`, `threats 260/260`,
`poppers 36/36`, `recipes 138/138`, `talents 127/127`, `facets 339/339` with `0`
mismatched struct lines (a full-input parity gate; a partial input only prints
the drift).

Documented gaps: the reference also embeds `FALLBACK_ITEMS`, `FALLBACK_HEROES`,
`FALLBACK_SAVE_KINDS` and `FALLBACK_SAVE_GEOMETRY`; this emitter reads those
four from the dumps only (the current dumps carry all of them), and
`AbilitySpec`'s role flags reproduce the reference lookup verbatim
(`ability_map` is keyed by the lowercased C++ class name, so only
`is_stun_or_disable`/`is_nuke`/`is_shield`/`is_heal`/`is_mana_restore` value and
threat-hint paths can set them).

## Item, ability and buff class emitters

`--emit items|abilities|buffs` write `items.gen.hpp`, `abilities.gen.hpp` and
`buffs.gen.hpp` into `--out-dir` (default `tools/fenv-codegen/build/out`;
`sdk/include` is refused exactly like the other families). They are the
class-declaration half of `tools/gen_domain_sdk.py` (`write_items_header`,
`write_abilities_header`, `write_buffs_header`):

- **items**: `CANONICAL_ITEMS` pins first (exact class, `ItemId` member,
  fallback base, pinned accessors), then data-derived items. The base class is
  `classify_ability_base` over the `DOTA_ABILITY_BEHAVIOR_*` tokens collected
  from the wrapper TS files, the VPK `AbilityBehavior` field and the Lua
  `behavior` arrays; a canonical item with no behavior keeps its pinned base.
  `ItemCost` (VPK) becomes additive `kCost` metadata. One typed accessor per
  `SpecialKey`, with `infer_special_type` resolving non-pinned value types.
- **abilities**: every `ability_map` class (wrapper TS names,
  internal-sdk `CDOTA_Ability_*` headers, VPK blocks, Lua-only names) with its
  behavioral base, role flags (`INuke`/`IDisable`/`IShield`/
  `IHealthRestore`/`IManaRestore`), `SpecialKey` accessors, and additive
  `kMaxLevel`/`kIsUltimate`/`kIsChannel` from the Lua gameplay dump
  (`AbilityData.ABILITIES` `type`/`max_level`/`channel_time`/`behavior`) with a
  VPK `MaxLevel`/`AbilityIsUltimate` fallback and the reference defaults
  (`3` for ultimates, else `4`) when neither source exists. Canonical renamed
  classes (`CANONICAL_ABILITY_CLASS_MAP`, e.g. `TinkerLaser`) stay in the hero
  headers exactly like the reference, so they are not duplicated here.
- **buffs**: `CANONICAL_BUFFS` pins first, then data-derived modifier structs
  in the reference's normalized-modifier order. Fields come from
  `third_party/internal-sdk/*/structs` `FIELD`/`FIELD_BLOB` rows (scalar type
  map shared with the schema registry, `FIELD_ARRAY` stays a counted skip) and
  become `ReadField<T>(schema::FieldId::m_*)` accessors named with the
  reference's `field_to_method_name` rules.

The reference's per-hero ability shard split is **not** reproduced yet: the
emitter writes one deterministic umbrella and keeps each class's wrapper group
as a `// group: <hero>` comment (also `DomainAbilityClass::group`). Schema-field
getters for item/ability classes and the reference's `[[deprecated]]` legacy
`Special_*` aliases are documented gaps as well.

`--self-test` double-renders all three artifacts (byte equality, one trailing
LF) and, when the committed headers are present, runs structural parity:

- class count/name set per artifact, `kId` enumerator and behavioral base per
  matched class;
- per-class accessor rows as sets (`SpecialKey::X` for items/abilities,
  `schema::FieldId::m_*` for buffs), with committed/emitted/matched/missing/
  extra counters and capped first-difference messages;
- abilities are parsed from every `generated/abilities/*.gen.hpp` shard (the
  umbrella itself only carries includes).

With complete inputs the class gate requires exact class and row sets, zero id
and base mismatches. With partial inputs it requires a majority class overlap,
non-zero matched rows and zero id mismatches, and reports base/row drift instead
of failing (the local checkout has the wrapper snapshot and internal-sdk
structs but no VPK, so behavior-derived bases and VPK specials are incomplete by
construction). Every unreadable input increments a `domain-skip` counter
(`special_key_unresolved`, `skip_field_type:*`, `skip_field_array`, ...).

On the current checkout without a VPK the emitters derive `items 789`
classes / `139` special rows, `abilities 2549` classes / `1148` special rows and
`buffs 3891` structs / `2768` field rows; parity reports the remaining
committed rows as missing rather than inventing them.

Every skipped input increments a counter (`domain-skip: <name>=<count>` on
stderr): `scripts_*_missing`, `vdata_source_missing`, `recipes_result_unresolved`,
`recipes_component_unresolved`, `recipes_consumed_mask_truncated`,
`heroes_without_script_block`, `hero_talents_ability_unresolved`,
`domain_ids_duplicate_*`, `domain_ids_talent_*`, `buff_source_missing`,
`unit_class_source_missing`, `special_key_source_missing`,
`facets_source_missing`, `talents_source_missing`, `wrapper_archive_missing`,
`wrapper_archive_entry_error`, `wrapper_mod_names_missing`,
`lua_source_missing`, `lua_*_missing`. Nothing is dropped silently and no
member is invented.

## Hero and unit/building class emitters

`--emit heroes` writes the reference's per-hero split into `--out-dir`
(default `tools/fenv-codegen/build/out`; `sdk/include` is refused):
`heroes/<hero>.gen.hpp` per class plus `heroes/all_heroes.gen.hpp`, which
includes every shard in sorted stem order and keeps the reference's
`AntiMage`/`QueenOfPain`/`VengefulSpirit` aliases.

`--emit units-buildings` writes `units_buildings.gen.hpp`: one class per
`UnitClassId` member, split into `dota::units` and `dota::buildings` by the
reference's `BUILDING_KEYS` stems, with the `SentryWard`/`Tormentor` and
`WisdomShrine`/`Outpost`/`Ancient`/`Shrine` aliases when their target exists.
Classes are ordered by lowercase class name (the reference's
`sorted(unit_by_key)`), so the artifact is a byte-level match for the committed
header apart from the banner.

Per hero (`write_hero_headers`):

- `class <Hero> : public CHero`, `static constexpr HeroId kHeroId`, the hero
  schema-field getters (`C_DOTA_Unit_Hero_*` `FIELD`/small `FIELD_BLOB` rows of
  the internal-sdk `structs` tiers) and the hero -> ability getters taken from
  the wrapper ability folder (`Abilities/<Hero>/*.ts`, deduplicated by class,
  sorted by engine spelling). The method name strips the hero stem and
  PascalCases the rest, with the reference's `HERO_BASE_RESERVED` renaming;
- the reference's pinned Tinker/ArcWarden rows (short `Laser`/`March`/`Rearm`/
  `KeenConveyance` names, the `March()`/`MarchOfTheMachines()` alias,
  `Flux`/`MagneticField`/`SparkWraith`/`TempestDouble`, and
  `ArcWarden::ActiveClone`), which cannot be derived from gameplay data. Tinker
  and ArcWarden also carry the canonical ability classes the reference defines
  in their shard (the abilities umbrella excludes the pinned renames),
  including the `TinkerMarchOfTheMachines = TinkerMarch` alias;
- the rich API block: `kSpec`, `Ultimate()` (VPK `Ability1..8` slot marked
  `ultimate` by the Lua gameplay dump, slot 6 first, else the lowest slot, else
  the Lua hero ability list; `CHero::Ultimate()` when neither source marks
  one), `Talents`/`TalentAt`/`Facets`/`Facet`, `Role`/`Roles` and `Complexity`
  from the VPK hero/unit block with the Lua `HeroData.HEROES` spec as fallback.
  A class with no data block (thin) keeps the same shape with empty fallbacks.

On the current Dota build (VPK + wrapper snapshot + Lua dumps) the emitters
derive 132 hero classes and 111 unit classes. Hero getters are 1 044, 131
heroes are data-backed (rich) and one (`TargetDummy`, no `npc_heroes`/`npc_units`
block) is thin; 5 heroes fall back to `CHero::Ultimate()`. Units split into 90
`dota::units` and 21 `dota::buildings` classes with 172 schema-field rows.

`--self-test` double-renders the hero file set (umbrella + one shard per class)
and, when the committed headers are present, runs structural parity:

- heroes: class set, `kHeroId`, hero -> ability getter rows (return class +
  method name), hero schema-field rows and the rich-API row set
  (`kSpec/Ultimate/Talents/TalentAt/Facets/Facet/Role/Roles/Complexity` plus
  `ActiveClone`), parsed inside `namespace dota::heroes` only (the Tinker/
  ArcWarden shards also declare ability classes in `dota::abilities`, which the
  emitted hero classes do not own);
- units-buildings: class set, `kClassId`, namespace placement
  (`dota::units` vs `dota::buildings`) and schema-field rows.

With complete inputs the gate requires exact class/id/row sets plus the data
counts above (`hero_classes 132`, `hero_rich 131`, `hero_thin 1`,
`hero_ult_fallbacks 5`, `unit_structs 111`) and no `base`/`building` mismatch;
with partial inputs it keeps the overlap rule and reports drift. The hero
shards are also byte-identical to the committed ones after stripping banners,
comments and blank lines, except Tinker/ArcWarden (below). Skips are counted:
`hero_ultimate_unresolved`, `hero_ultimate_class_missing`,
`hero_ability_ident_missing`, `hero_roles_truncated`,
`heroes_without_script_block`.

Documented gaps: the pinned hand-written ability methods
(`TinkerLaser::LaserDamage`, `TinkerRearm::ChannelDuration`, ...) and the
reference's `[[deprecated]] Special_*` aliases are not emitted, so the
Tinker/ArcWarden shards differ from the committed ones inside their
`dota::abilities` block (hero classes themselves match); hero shards include
the abilities umbrella instead of the reference's per-hero ability shards
(ability sharding is not reproduced); `FIELD_ARRAY` rows stay in the schema
array registry. Stale shards from a previous run are not pruned from
`heroes/` (the reference prunes its own tree); the umbrella only references the
classes this run emitted.

## AbilityValues and SpecialKey value-type emitters

`--emit ability-specials` writes `ability_specials.gen.hpp` (the reference's
`write_ability_specials_header`) into `--out-dir` (default
`tools/fenv-codegen/build/out`; `sdk/include` is refused). It reads the VPK
gameplay scripts the IR loader already exposes - `scripts/npc/items.txt`,
`scripts/npc/npc_abilities.txt`, `scripts/npc/heroes/*.txt` and the monolithic
`npc_heroes.txt` - and reproduces the reference's discovery:

- every block carrying `AbilityBehavior` / `AbilityValues` / `AbilitySpecial` /
  `ItemCost` is an ability root (`npc_dota_hero_*` roots always recurse);
  `items.txt` wins over the ability files on a duplicate name;
- one row per `(ability, key)`: `ability_hash = FNV(name)`,
  `key_hash = FNV(key)`. The per-level base run is the comma/space token list
  (scalar `n=1`, flag-only `n=0` stays a single value); a non-numeric token or
  a truthy `dynamic_value` counts as `dynamic_skipped` and drops the row;
- `special_bonus_scepter` / `special_bonus_shard` / `special_bonus_unique_*`
  deltas become additive offsets against the base run (`+n`, `-n`, `=n`, `xn`,
  `n%`; `%` and `=` resolve against the base value at the same index);
  `special_bonus_facet_*` is ignored (facet state is not modelled) and two
  deltas of the same category count as `ambiguous_skipped`;
- rows are sorted by `(ability_hash, key_hash)` and share one `float` pool:
  base, talent, scepter, shard per row. `FindAbilitySpecial` binary-searches
  the table, so no runtime string survives.

`--emit special-kinds` writes `special_kinds.gen.hpp` (the reference's
`write_special_kinds_header`): one sorted `(hash, SpecialValueKind)` row per
distinct `SpecialKey` hash plus `FindSpecialKind` and the `SpecialType<Key>`
trait. The kind is the canonical pin (`CANONICAL_SPECIAL_TYPE_BY_STR`), else the
kind already published by `<out-dir>/special_kinds.gen.hpp` (the reference's
cross-run authority, loaded before emission), else the naming heuristic. It
therefore needs the same inputs as `--emit domain-ids` (VPK scripts + wrapper
snapshot + Lua dumps) for the `SpecialKey` set.

Float literals are printed with a Python-`repr()` port (shortest round-trip,
fixed notation for a decimal point in `(-4, 16]`, `.0` for integral values,
`repr()` of the *double* even though the pool element is a `float`), so the
pool and row tables are byte-identical to the committed header. On the current
Dota build: **10 210 rows / 17 483 floats**, talent `1 245`, scepter `394`,
shard `320` (`dynamic_skipped 51`, `ambiguous_skipped 0`) and **4 404**
SpecialKey kinds (`Float 2 650`, `Bool 51`, `Duration 746`, `Distance 573`,
`Damage 314`, `Health 51`, `Mana 19`).

`--self-test` checks the `repr()` vectors, a synthetic fixture covering every
delta form and skip path, render byte-stability and the pin round trip, then -
with a VPK/VPK snapshot and the committed headers present - requires the emitted
pool/row text and the `kSpecialKinds[]` table to match the committed headers
line for line with the exact counts above (it also proves that feeding the
committed table back as `prev` moves no kind). Skips are counted as
`ability_specials_items_missing`, `ability_specials_abilities_missing` and
`ability_specials_empty`.

Documented deviations (unreachable on current data): a numeric token that
parses to a non-finite double is counted as dynamic instead of being printed as
the Python `inff`/`nanf` spelling, and a duplicated ability name across nested
blocks resolves by sorted key order (the reference keeps the last KV
assignment). The artifacts carry this tool's banner instead of the reference's;
everything from the pool table onward is byte-identical.

## Map-data emitter

`--emit map` writes `map_data.gen.hpp` (the reference's
`tools/gen_map_data.py`) into `--out-dir` (default
`tools/fenv-codegen/build/out`; `sdk/include` is refused). It reads the real
VPK bytes and never hardcodes coordinates:

- `scripts/ward_locations.txt` (`pak01_dir.vpk`): the
  `WARD_SUGGESTIONS/shapes` KeyValues block. Only observer suggestion zones
  (`type 0.0`) have a verified meaning; a non-zero type code is reported as
  `WARN` and skipped instead of being guessed as a sentry. The current VPK
  carries 100 observer zones and no sentry set, so every `is_sentry` is
  `false`.
- `resource/overviews/dota.txt`: the `pos_x` half extent (9472) used to
  validate coordinates; a missing/unparsable file falls back to 9472.
- Ward rows are finite, inside the overview bound + 32 margin, deduplicated on
  the canonical 3-decimal coordinate key, keyed by `FNV-1a("ward_spot:x:y:observer")`
  and sorted by id. Duplicates/out-of-bounds rows are counted and warned.
- `maps/dota.vpk`: `maps/dota/entities/default_ents.vents_c` is probed for the
  RED2 block count, the `3VK|` offsets, the payload GUID/version/params, the
  payload Shannon entropy and the readable targetname fragments. The
  entity-record payload is not decoded, so `kRuneSpawns`, `kCampBoxes`,
  `kLaneWaypoints` and `kObjectiveSpots` are emitted as valid zero-sized
  tables with a `WARN` and a probe comment; nothing is fabricated.
- The header carries `kWardSpots` plus `FindWardSpot` / `NearestWardSpot` and
  `Find*` / `Nearest*` for every table. A missing VPK leaves the existing
  artifact untouched (exit 0), like the reference.

On the current Dota build the artifact has **100 ward spots**, bounds
`|x|,|y| <= 9504.0` (overview 9472 + margin 32) and four empty tables. With a
VPK present, `--self-test` requires the committed
`sdk/include/dota/generated/map_data.gen.hpp` ward rows to match line for line
(size/order/FNV ids/float literals), the bound to be 9504.0 and the four
committed tables to be zero-sized; it also proves the render is byte-stable.
The probe comment reports Shannon entropy instead of the reference's zlib
ratio (the tool has no zlib dependency); the documented conclusion is the
same.

## Engine interface registry emitter

`--emit engine-interfaces` writes `engine_interfaces.gen.hpp` (registry **v2**)
into `--out-dir` (default `tools/fenv-codegen/build/out`; `sdk/include` is
refused). It is not a discovery step: the rows are a hand-verified data table in
`src/interface_registry.cpp`, each backed by
`docs/ida_contracts/interfaces_full.md` (vtable reached through the module's
`CreateInterface` export, class name decoded from RTTI, slot signature read from
pseudocode plus a call site). No IR, VPK or game process is read, so the artifact
depends on the seed alone.

| seed row | feature | status |
| --- | --- | --- |
| `schemasystem.dll` / `SchemaSystem_001` | `Schema` | `Callable` |
| `tier0.dll` / `VEngineCvar007` | `Cvars` | `LookupOnly` |
| `localize.dll` / `Localize_001` | `Localization` | `Callable` |
| `inputsystem.dll` / `InputSystemVersion001` | `Input` | `Callable` |
| `particles.dll` / `ParticleSystemMgr003` | `Particles` | `Callable` |
| `panorama.dll` / `PanoramaUIEngine001` | `Panorama` | `StatusOnly` |
| `resourcesystem.dll` / `ResourceSystem013` | `Resources` | `StatusOnly` |
| `navsystem.dll` / `NavSystem001` | `Navigation` | `StatusOnly` |

`InterfaceSpec` carries `id`, `module`, the 4-rung `names` ladder, `module_hash`,
`name_hash`, `feature`, `status` and `vt_probe`. `id` is
`FNV-1a 32("<module_stem>_dll::<name>")`, i.e. the `dota::InterfaceId` member
value; `module_hash` is `FNV(module)` and `name_hash` is `FNV(names[0])` — the
same two numbers v1 writes as `kModuleHash`/`kVersionHash`, so the v2 artifact
stays ABI-compatible with the host resolver. The seed stores only strings and
semantics: the builder derives the three numbers, so a renamed interface cannot
keep a stale hash.

The ladder is primary-only by design: an unused rung is `nullptr`, never an
invented `...006`/`...004` fallback. `vt_probe` is true exactly when the status
is `Callable` or `LookupOnly` (a status-only pointer is not to be called, so it
is not probed).

The header itself carries the compile-time checks: `name_hash == FNV(names[0])`
and `module_hash == FNV(module)` per row, primary-only ladders, unique ids
(`InterfaceIdsAreUnique()`), the descriptor-count pin
(`kInterfaceSpecCount == kInterfaceDescriptorCount`) and
`kInterfaceRegistryVersion == 2`. It is standalone (only `<cstddef>` /
`<cstdint>`), and the engine name strings exist only there — nothing is written
to `sdk/include`.

`--self-test` adds fourteen checks: the seed builds and matches the committed
descriptor count (8), every ladder is primary-only with exactly one rung, the
three hashes recompute from the strings, ids are unique, the pinned
feature/status/`vt_probe` table holds, the callability split is `4/1/3` with five
vt probes, the render is byte-stable (double render, LF, one trailing newline),
the header text carries the v2 contract, four tamper cases are rejected
(name-hash drift, duplicate id, invented fallback rung, dropped descriptor), and
— when the committed `sdk/include/dota/generated/{engine_interfaces,domain_ids}
.gen.hpp` are present — parity requires all 8 ids, module hashes and name hashes
to equal the v1 artifacts (`matched 8/8`, no missing, no drift).

## Netprop registry emitter

`--emit netprops` writes a sharded registry into `--out-dir` (default
`tools/fenv-codegen/build/out`; `sdk/include` is refused):

```
netprops.gen.hpp                       include-only umbrella (shard list + lookups)
netprops/netprop_types.gen.hpp         shared NetpropSpec/helpers (no rows)
netprops/<module>/part-000.gen.hpp     one contiguous whole-class row range
netprops/<module>/part-001.gen.hpp     ... per-module part split when needed
```

The split mirrors the abilities/heroes precedent: the umbrella includes every
shard exactly once and keeps only the aggregate counts, the shard views and
`FindNetprop` / `FindNetpropByClass`, while each shard carries its own rows,
count pin, row-level `static_assert`s and private engine indices. A shard is a
contiguous run of whole serializer classes, so a class block never crosses a
shard boundary. Modules are the row `module` (a `networksystem.dll`-only live
dump is one module) and a module is further split into `part-NNN` files when
its estimated emitted bytes would exceed 16 MiB. A shard that still renders
above 20 MiB re-plans with a tighter budget; an irreducible overshoot (one
class bigger than the cap) is an error, never a silent overshoot. The v2
umbrella replaces the single flat `kNetpropSpecs` array with the
`kNetpropShards` views; `FindNetprop`, `FindNetpropByClass` and the
`kNetprop*Count` pins keep their meaning.

A TU that includes the umbrella pulls every shard (the live registry is ~610 MB
of literals), so MSVC needs `/bigobj` for that TU; the shard headers themselves
compile with default flags. Prefer including the shard(s) you need.

It consumes the
project dumper's flattened-serializer rows (`fenv::NetpropIR`, DumpIR
`netprops`) from `networksystem.dll`
`CreateInterface("FlattenedSerializersVersion001")` — the graph documented in
`docs/ida_contracts/netprops_full.md`. No row is invented: a machine without a
live dump reports `SKIP netprops: no DumpIR serializer netprop rows` and leaves
any existing headers untouched (exit `0`, no artifact written).

Identity is the project hash over the engine strings:

| field | value |
| --- | --- |
| `class_hash` | `FNV-1a 32(class_name)` |
| `field_path_hash` | `FNV-1a 32(field_path)` |
| `field_path` | canonical `<class_name>.<field_name>` |

`NetpropSpec` carries the two hashes, `module`, `class_name`, `field_name`,
`field_path`, `type`, `encoder`, `user_group`, `change_callback`, `flags`,
`bit_count`, `encode_flags` and `serializer_version`. Storage offsets, offset
deltas and RVAs are **excluded**: this is an identity + wire-shape registry, not
a memory layout. Engine-side indices — 7-bit `priority`, `change_tag`,
user-group index and polymorphic count — exist only in each shard's
`detail::kNetpropEngineIndices` (row-aligned private data, reachable through
`detail::NetpropIndicesAt` over the shard views). The public spec deliberately
has no `priority` member, so an engine hint cannot turn into a memory access by
accident.

Rows are sorted by `(class_hash, field_path_hash)`; serializer permutations
that legitimately share a path are tie-broken by `serializer_version`, so
`FindNetprop` returns the lowest version. `FindNetpropByClass` returns the
contiguous `NetpropClassRange` for one class hash. Exact duplicate rows (same
emitted fields, e.g. the same field seen at another storage offset) are dropped
and counted as `netprop_duplicate_rows`; malformed rows are counted as
`netprop_rows_table_empty`, `netprop_rows_field_name_empty` or
`netprop_rows_path_mismatch` instead of being repaired.

The generated surface asserts at compile time, per shard, that every
`class_hash` / `field_path_hash` recomputes from its string, that `field_path`
equals `<class>.<field>`, that rows are sorted and distinct, that the
engine-index table stays row-aligned, and that the table/count pins match. The
umbrella additionally asserts that the shard row counts sum to
`kNetpropSpecCount`, that shard boundaries stay in registry order and that no
row is duplicated across a boundary. The split headers include only
`<cstddef>`, `<cstdint>` and the shared types header.

`--self-test` builds the registry from synthetic rows (derived path, duplicate
collapse, two versions of one path, malformed rows), checks the counts, hash
recomputation, both lookups, private-index alignment, five tamper rejections,
double-render byte stability of every shard, the structural layout gate
(include-only umbrella, count pins, per-row asserts, row coverage) and a
small-budget multi-module split that must cut at class boundaries. It then loads
a repository `fenv-ir.json` when one exists: non-empty rows must validate, the
shard plan must cover every row under the 20 MiB hard cap, the layout gate must
pass and the umbrella must render byte-stably; an absent dump or a dump with
zero serializer rows prints `SKIP`, never a false PASS.

## Wire message-ID emitter

The same `--emit netprops` run also writes `wire_ids.gen.hpp` into `--out-dir`
(`sdk/include` is refused by the same guard). It consumes raw
`FileDescriptorProto` blobs (protobuf binary wire format) from
`<dump-dir>/wire/` (`*.bin`, `*.fdpb`; explicit `--dump-dir` wins, then
`source2-dump/fenv-schema/build/wire/`, then the newest `schema-dump` entry) —
the descriptors the engine compiles into `engine2`, documented in
`docs/ida_contracts/netprops_full.md` §2. The blobs are *parsed* with a minimal
bounds-checked varint/LEN reader (`FileDescriptorProto` 1/5,
`EnumDescriptorProto` 1/2, `EnumValueDescriptorProto` 1/2); no address, RVA,
image base or code address enters the translation unit, and the header carries
none either. A machine without blobs reports
`SKIP wire-ids: no FileDescriptorProto blobs ...` and leaves any existing
header untouched (exit `0`, never a false PASS). The two halves are
independent: either, both or neither may emit.

Only the network message-ID enums are kept:

| enum | pinned range | member names |
| --- | --- | --- |
| `SVC_Messages` | 40–42 | VERIFIED §2.7: `svc_ServerInfo=40`, `svc_FlattenedSerializer=41`, `svc_ClassInfo=42` |
| `CLC_Messages` | 20–37 | UNVERIFIED (ranges only): range-checked, never name-pinned |
| `NET_Messages` | 0–4 | UNVERIFIED (ranges only): range-checked, never name-pinned |

Any other enum type in a blob is skipped and counted
(`wire_id_domain_skipped`). Identity is the project hash over the engine
strings: `domain_hash = FNV-1a 32(domain)`, `name_hash = FNV-1a 32(name)`.
`WireMsgSpec` carries the two hashes, the numeric `id` and the two strings.
Rows are sorted by `(domain_hash, id)` so `FindWireId` binary-searches;
`FindWireIdByName` covers the by-name direction. Exact duplicates across blobs
collapse into `wire_id_duplicate_rows`; a name/id conflict across blobs, an id
outside its domain range, or a captured `SVC_Messages` missing one of the
three VERIFIED pins fails the run closed (exit `1`, no partial artifact).

The generated header asserts at compile time that every hash recomputes from
its string, that rows are sorted and distinct, and that the table/count pins
match. It includes only `<cstddef>` and `<cstdint>`.

`--self-test` encodes synthetic descriptor blobs in-process (SVC pins, CLC/NET
boundary ids, an unknown enum), checks the counts and skip, hash
recomputation, both lookups, seven tamper rejections (hash drift, unsorted,
empty, out-of-range id, missing SVC pin, cross-blob conflict, truncated blob),
duplicate collapse, double-render byte stability and the address-free contract.
It then scans the dump `wire/` dir when one exists: non-empty blobs must
validate and render byte-stably; an absent dir prints `SKIP`, never a false
PASS.

Documented gaps: no live `FileDescriptorProto` capture exists yet - the dumper
does not emit `wire/` blobs, so the live path is UNVERIFIED on real engine
bytes (only the synthetic-blob parser is proven); CLC/NET enumerator spellings
are UNVERIFIED beyond their ranges; `FlattenedSerializersVersion001`
acquisition itself stays in the project dumper (`CreateInterface`, no RVA),
this emitter only parses that side's DropIR rows.

## Resource registry emitter

`--emit resources` writes `resources.gen.hpp` into `--out-dir` (`sdk/include`
is refused). It joins two offline sources and records identity only:

- **Layout rows** - every `panorama/layout/*` path from the same VPK tree or
  snapshot the HUD collector reads (`--vpk-dir` / `--vpk-cache`; a VPK-cache
  root is recognised by `scripts/npc/items.txt`). Paths are kept verbatim and
  never parsed; `path_hash = FNV-1a 32(path)`.
- **Panel cross-reference** - each layout's file stem and the HUD registry's
  panel names are reduced to a lowercase-alphanumeric key (`hud_chat.xml` ->
  `hudchat`, `HudChat` -> `hudchat`) and compared for equality. A match copies
  the HUD row's `panel`/`panel_id`; a miss keeps `panel == ""` and
  `panel_id == 0`. No prefix/suffix guessing (`hud.xml` does **not** link
  `DotaHud`) and `FindResourceLayoutForPanel` skips id `0`.
- **Manifest rows** - four documented interface literals with their evidence
  label and how the object is obtained:
  `ResourceSystem013` (`create-interface`; `interfaces_full.md` 8),
  `ResourceManifestRegistry001` and `ResourceHandleUtils001`
  (`query-interface-only`; 8.1 - the registry has no `InterfaceReg` node and is
  reached through `ResourceSystem013` slot 2), `ResourceCompilerSystem001`
  (`unstated`; only listed in the `vscript.dll` module metadata,
  `scripting_data.md` 5.1). `in_dump` records whether the live DumpIR
  interface list carried the same name; it is evidence, never a requirement.

No panel-id pins or manifest literals alone justify an artifact: without a
collected layout path the run prints `SKIP resources: no panorama/layout/*
path collected ...` and leaves an existing header untouched (exit `0`).
Validation rejects a hash/string drift, an unsorted or duplicated path, a
panel link whose normalized keys do not match, a panel the HUD registry cannot
carry, and a manifest row whose acquisition/evidence drifted from its pin.
The generated header asserts hash/string consistency, sorted unique layouts
and manifests, and `panel_id == 0` exactly when `panel == ""`.

`--self-test` 23 covers synthetic layouts (`hud_chat.xml`, `minimap.xml`, a
bare `hud.xml`, an off-prefix image), the linked/unlinked split, both manifest
pins, four tamper rejections, empty-input SKIP semantics, double-render byte
stability and the address-free contract.

## Script-ID (VScript/Lua binding surface) emitter

`--emit script-ids` writes `script_ids.gen.hpp` into `--out-dir`. It is
docs-backed identity: every row is a name plus `FNV-1a 32(name)` and the doc
citation it came from, and a row is emitted **only** when its needle is
present in its cited file. Both contracts are required, so a one-doc checkout
prints `SKIP script-ids: both docs/... are required ...` instead of dropping a
whole table, and a doc edit that loses a name drops that row (counted) rather
than re-synthesizing it.

| table | rows | evidence |
| --- | --- | --- |
| `kScriptVmIdentities` | `VScriptManager010` (`interface`) + 9 script-VM RTTI classes | `scripting_data.md` 1.1/1.2 |
| `kScriptBindingRoles` | 17 roles over scopes `function_binding` (9), `class_desc` (4), `script_object` (4), each with the doc's own field spelling when it has one | 2.3, 2.4 |
| `kScriptParamCodes` | 12 `m_ArgTypes[]` conversion codes (`0x00` null ... `0x27` qangle) - parameter tags, not offsets | 2.3 |
| `kScriptApiNames` | 12 verified ability-surface names (`GetCooldown` ... `GetChannelTime`), 3 entry names (`OnSpellStart`, `Activate`, `UpdateOnRemove`) and `IsNull` | `gameplay_core.md` 7, `scripting_data.md` 2.4 |

Identity only: the header declares no function pointer and no trampoline, and
carries no binding-struct offset, class-descriptor address or virtual-table
entry - the evidence states that Lua bindings are not qword-referenced, so no
address is claimed for any script name. Lookups are `FindScriptVmIdentity`,
`FindScriptBindingRole(scope, role)`, `FindScriptParamCode(code)` and
`FindScriptApi(scope, name)`; compile-time asserts check hash/string
consistency, the fixed scope/kind vocabularies, sorted order and ascending
unique conversion codes.

`--self-test` 24 renders from synthetic doc text, checks the counts against the
pin tables, both lookup directions, six tamper rejections (unknown scope,
drifted field, unsorted codes, api hash drift, duplicated row, single-doc
registry), needle-drop accounting, empty-input SKIP semantics, byte stability
and the address-free contract, then re-runs the builder over the committed
docs.

## Net-message catalog emitter

`--emit netmsgs` writes `net_messages.gen.hpp` into `--out-dir`: the wire IDs
(`<dump-dir>/wire/`, same discovery as the wire-ID half) joined with the
netprops serializer class coverage from the DumpIR. The join is a **coverage
report**, because the evidence contains no message -> class mapping:

- `kNetMessages` - one row per wire identity (`domain`, `id`, `name`, both
  hashes). `name_verified` is true only for the three doc-pinned SVC spellings
  (`svc_ServerInfo` 40, `svc_FlattenedSerializer` 41, `svc_ClassInfo` 42);
  `serializer_message` marks 41/42. The blob file name is deliberately not
  recorded - it is machine-dependent - and the tables are `std::array` so an
  empty table stays well-formed.
- `kNetMsgClassCoverage` - one row per netprops class that actually carries
  serializer rows: `class_hash`, `field_rows`, distinct `encoders`.
- `kNetMsgGaps` - report-only rows from a fixed vocabulary, never a build
  error and never a fabricated value:
  `serializer_coverage_missing` (wire catalog present, no class rows at all),
  `serializer_message_without_class_rows` (SVC 41/42 present but the class half
  is empty), `class_rows_without_serializer_message` (class rows exist but the
  catalog lost 41/42) and one `message_name_unverified` row per domain whose
  names the docs do not pin (all CLC/NET names).

Without wire blobs the run prints `SKIP netmsgs: no FileDescriptorProto blobs
...` (exit `0`) - the netprop half alone belongs to `--emit netprops`. The
command also prints every gap row it derived. Validation rejects an unpinned
verification claim, a serializer flag outside SVC 41/42, an out-of-order or
duplicated `(domain, id)`, an empty coverage row, an ambiguous class hash and a
malformed gap row; the header re-asserts the same invariants at compile time.

`--self-test` 25 builds synthetic wire + netprops tables, checks the counts,
verification/serializer flags, both lookups and per-domain unverified gaps, the
complete-join case (no coverage gap), five tamper rejections, both partial
joins (missing serializer half, missing serializer message), empty-input SKIP
semantics, byte stability and the address/blob-name-free contract, then parses
the real `wire/` dir when one exists.
## Global, player/team and entity-role registry emitters

Three identity-only families share the same contract: deterministic sorted
tables, FNV-1a 32 identity over the engine strings, compile-time assertions
inside the generated header, `--out-dir` only (`sdk/include` is refused) and
`SKIP` (exit `0`, no artifact) when the input carries no rows. None of them
reads or emits an RVA, a vtable slot or a storage offset.

### `--emit globals` (`globals.gen.hpp`)

Consumes DumpIR `globals` rows (`_all-modules.json` `globals` /
`pattern_globals`, or the committed `_globals.hpp` fallback). A row keeps
`name`, `name_hash`, `module`, `kind` (`static` singleton, `pointer` singleton,
`pattern` resolver) and `size` — the declaring schema class size when the
class census states one, with `size_known` distinguishing "unknown" from `0`.
RVA, vtable RVA and function count are dropped at build time.

Rows are sorted by `(name_hash, name, module, kind)`; an exact duplicate
collapses (`global_duplicate_rows`), one symbol resolved to two kinds keeps the
lowest enum order and counts `global_kind_conflict`, and an empty name/module
or unknown size is counted (`global_name_empty`, `global_module_unstated`,
`global_size_unstated`). The header exposes `FindGlobal(name_hash)` and asserts
that every hash recomputes, that `(name, module)` identities are unique and
that `size_known` agrees with `size`.

`--self-test` builds the registry from the golden fixture (2 rows: pointer and
pattern), checks the kind counts and the size resolution on a synthetic class
census, rejects five tampered tables (hash drift, unsorted, duplicate identity,
size/size_known drift, empty) and proves double-render byte stability plus an
address-free artifact. A live-dump cross-check against the committed
`_globals.hpp` prints `SKIP` on a machine without a game dump.

### `--emit players-teams` (`players_teams.gen.hpp`)

Pins the field contract of `C_DOTA_PlayerResource`, `C_DOTATeam`,
`DataTeamPlayer_t` and `C_DOTA_DataNonSpectator` (63 pins:
player/team/broadcaster vectors, team score and identity, gold/XP/net worth,
KDA, buyback, support counters, steam id, world/rune/ward/draft state) and
resolves each pin against the DumpIR field rows. A pin keeps the class/field
hashes, `field_path_hash` over `"<class>.<field>"`, the dump type spelling, the
canonical `WireShape`, the array element shape/count, the serialized wire width
and its contract role. `FieldIR::offset` is never read.

Rows are sorted by `(class_hash, field_hash)`; the class table always lists the
four pinned classes in order with their emitted field count. Missing classes or
fields are counted (`players_team_field_missing`), never invented; a field name
that resolves to two different shapes is dropped as ambiguous. The header
exposes `FindPlayerTeamField`, `FindPlayerTeamFieldByPath` and
`FindPlayerTeamFieldsForClass` (contiguous range) and asserts the three hashes
per row, `class.field` path composition, sort order/uniqueness, the pinned class
set and `(shape == Array) == (count != 0)`.

`--self-test` resolves a synthetic set of 9 pinned fields across all four
classes (including `char[N]`, `uint64[256]`, aliases and embedded-vector
containers), checks the wire shapes and counts, rejects four tampered tables and
proves byte stability. It also cross-checks every pin name against the committed
`third_party/internal-sdk/client/structs/*.hpp` headers and the emitted wire
widths against the widths those headers state — that part runs on any checkout.
The live-dump parity run prints `SKIP` when no game dump exists.

### `--emit entities-roles` (`entities_roles.gen.hpp`)

Census of Dota entity classes with the mandatory per-module rule from
`docs/dota_internals/README.md`: `C_DOTA*` is `client.dll`, `CDOTA*` is
`server.dll` (checked without the separator, so `C_DOTATeam` is client). Each
row carries `name`, `name_hash`, the rule-derived module, `side`, `kind` and
`role`, classified from the class-name suffix only (`Unit_Hero_*` →
unit/hero, `BaseNPC_Building*` → unit/building, `CDOTA_Modifier_*` →
modifier/modifier, `Buff`/`Buff_*` → buff/buff, `PlayerResource`/`PlayerResource_*`,
`DataNonSpectator`, ...; unknown suffixes → `EntityKind::Entity` /
`EntityRole::Other`). No class size, field offset or address is read.

A row whose stated module contradicts the prefix rule is dropped
(`entity_module_prefix_mismatch`); a non-client/server module or an unknown
side is counted too (`entity_module_unexpected`), an absent module is filled
from the rule and counted (`entity_module_unstated`). Rows are sorted by
`(name_hash, name, module)`; duplicates collapse. The header exposes
`FindEntityClass(name_hash)` and asserts hashes, `(name, module)` uniqueness,
module/side agreement and role/kind compatibility.

`--self-test` classifies a 10-class synthetic census (both sides, unit/hero,
creep, item, ability, modifier, buff, team, player-resource, player-data), checks
the skip counters for duplicate/mismatch/unexpected/unstated rows, rejects five
tampered tables and proves byte stability. A fixed sample of ten class names is
cross-checked against the committed module tree (`client/structs/<name>.hpp`
vs `server/<name>.hpp`), which runs on any checkout; the live-dump comparison
prints `SKIP` without game inputs.

## fenv DumpIR notes (format version 1)

- `schema_dump_id` and per-module vtable counts are not part of the dumper's
  format v1, so they stay `0` / `null` (`schema_dump_id_missing` appears in
  `problems` when classes are present). Nothing is fabricated.
- The dumper's netprop rows are the flattened-serializer graph, not the legacy
  metadata-flag mirror manifest v2 counts. They are kept in
  `serializer_netprops` (consumed by `--emit netprops`) and are not
  reinterpreted as metadata rows.
- fenv DumpIR v1 carries no enum widths, so enum-typed fields stay
  `TypeKind::Unknown` until the format adds a width (or the SchemaSystem walker
  lands).

## Not in this slice

- The legacy `--emit` families (`schema|interfaces|vdata`) only validate the
  family and report the available IR row count.
- The VPK-sourced localization rebuild was implemented against the reference
  generator but could only be exercised on the golden fixture inputs in this
  repository (no full Dota VPK is checked in); the header-sourced path is proven
  byte-identical. Icon selection for an entry that declares several icon fields
  follows the KV map's key order (the project's parser keeps blocks ordered, not
  document-ordered), which the parity check would surface on a real snapshot.
- Steam registry discovery for `--vpk-dir` (explicit path and
  `$FENTANYL_VPK_DIR` only); use `--vpk-cache` or the environment variable on
  machines without an extracted snapshot.
- Struct-tier resolution for field names reused by unrelated shapes: the dump
  has no module priority, so such names keep one representative and are
  reported as `ambiguous` instead of being silently pinned.
