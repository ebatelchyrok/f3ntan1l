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
just fenv-codegen-self-test    # 67 checks, golden bytes + determinism
```

`--self-test` adds one more check when a schema dump with `_all-modules.json`
is available (`--dump-dir` or `source2-dump/schema-dump/*`): parity of the four
generated schema registries against the committed headers. Without a dump the
check prints `SKIP` and does not fail. Three further checks compare the emitted
event, payload-view and localization artifacts with the committed headers
(`ids/keys/types/views`, `token/internal/kind`, code line by code line); they
also print `SKIP` when those committed headers are absent.

Direct CMake:

```powershell
cmake -S tools/fenv-codegen -B tools/fenv-codegen/build -G "Visual Studio 17 2022" -A x64
cmake --build tools/fenv-codegen/build --config Release --parallel
```

The target is compiled with `/W4 /permissive- /utf-8 /EHsc- /GR-`, the static
CRT, and no exception/RTTI use in project code. `nlohmann/json` is the vendored
`source2-dump/dezlock-dump/vendor/json.hpp`, built with `JSON_NOEXCEPTION`.

## CLI

```
fenv-codegen [options] <action>

  --self-test            golden-fixture semantics + determinism checks
  --emit-manifest        load IR, normalize, write manifest v2
  --check-drift          exit 1 when the manifest differs from the baseline
  --emit <family>        schema-fields|schema-arrays|schema-blobs|
                         schema-strings|events|event-payloads|loc write
                         their header into --out-dir; the remaining
                         families (schema|netprops|globals|interfaces|
                         vdata) stay stubs (exit 3, write nothing)

  --repo-root <dir>      default: discovered from cwd (tools/fentanyl_codegen)
  --dump-dir <dir>       default: $FENTANYL_DUMP_DIR or newest
                         source2-dump/schema-dump/* with internal-sdk/
  --vpk-dir <dir>        directory with pak01_dir.vpk
  --vpk-cache <dir>      extracted VPK snapshot ($FENTANYL_VPK_CACHE,
                         source2-dump/vpk)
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
   `fenv::kToolName`);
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
points there.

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

`--emit events`, `--emit event-payloads` and `--emit loc` write
`game_events.gen.hpp`, `game_event_payloads.gen.hpp` and `loc_tokens.gen.hpp`
into `--out-dir` (default `tools/fenv-codegen/build/out`). The same guard
refuses an `--out-dir` under `sdk/include`, so a run can never rewrite the
shipped headers.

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

## fenv DumpIR notes (format version 1)

- `schema_dump_id` and per-module vtable counts are not part of the dumper's
  format v1, so they stay `0` / `null` (`schema_dump_id_missing` appears in
  `problems` when classes are present). Nothing is fabricated.
- The dumper's netprop rows describe `(table, name, type, offset, flags)`;
  manifest v2 counts metadata-flag rows. They are counted as
  `netprops_ir_unmapped` instead of being reinterpreted.
- fenv DumpIR v1 carries no enum widths, so enum-typed fields stay
  `TypeKind::Unknown` until the format adds a width (or the SchemaSystem walker
  lands).

## Not in this slice

- The legacy `--emit` families (`schema|netprops|globals|interfaces|vdata`)
  only validate the family and report the available IR row count.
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
