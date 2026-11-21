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
just fenv-codegen-self-test    # 45 checks, golden bytes + determinism
```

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
  --emit <family>        stub: schema|netprops|globals|interfaces|vdata|
                         events|loc (exit 3, writes nothing)

  --repo-root <dir>      default: discovered from cwd (tools/fentanyl_codegen)
  --dump-dir <dir>       default: $FENTANYL_DUMP_DIR or newest
                         source2-dump/schema-dump/* with internal-sdk/
  --vpk-dir <dir>        directory with pak01_dir.vpk
  --vpk-cache <dir>      extracted VPK snapshot ($FENTANYL_VPK_CACHE,
                         source2-dump/vpk)
  --out <path>           manifest output (default tools/fenv-codegen/build/
                         manifest.json)
  --manifest <path>      --check-drift baseline
  --golden <dir>         --self-test fixture root
  --no-env               ignore FENTANYL_* environment discovery
```

Exit codes: `0` success / identical manifest / drift skipped (schema source is
`none`); `1` error or drift; `2` usage error; `3` `--emit` stub (this slice does
not write generated headers).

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

- Generated SDK headers: `--emit <family>` only validates the family and
  reports the available IR row count.
- Steam registry discovery for `--vpk-dir` (explicit path and
  `$FENTANYL_VPK_DIR` only); use `--vpk-cache` or the environment variable on
  machines without an extracted snapshot.
