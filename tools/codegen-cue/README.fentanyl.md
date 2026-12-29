# codegen-cue (vendored tool data) — notes for this repository

Pinned CUE toolchain: `v0.18.0` (`tools/codegen-cue/cue.mod/module.cue`,
installed in CI from `cuelang.org/go/cmd/cue@v0.18.0`). Crate/renderer
pins live in `tools/codegen-rs/` (Rust nightly `1.100.0`, Askama `0.16.1`).

## Consumers

- `just gen` / `just gen-check` (via `tools/codegen-gen.ps1` and
  `tools/codegen_pipeline.py`): `cue export` of `routing`, `manifests`,
  `canonicalConvars`, `canonicalConCommands`, `canonicalOrders`,
  `schemaViews` + `classTables`, `gcMessages` feeds `tools/codegen-rs`,
  which renders the committed `sdk/include/dota/generated/*.gen.hpp`
  (`entity_scan_families`, `easy_config`, `convars`, `concommands`,
  `orders`/`orders_issue`, `schema_views`, `protobuf_messages`).
- `just codegen-rs-parity`: renders `routing` and diffs the committed
  `entity_scan_families.gen.hpp` byte-for-byte (pilot CUE <-> header gate).
- `just codegen-inputs-check`: `canonical_inputs.cue` is the registry of
  every `codegen-rs` CLI flag with its single allowed source.
- `just cue-check`: `cue vet ./tools/codegen-cue` + every expression
  evaluates to JSON with `cue export`.
- `just verify` runs `cue-check`, `codegen-inputs-check` and `gen-check`;
  missing `cue` or CUE <-> header drift fails the pipeline red.

Live game inputs (`--dump-dir`, `--vpk-dir`, `--wrapper-zip`, `--loc`,
`--prev-header`, ...) stay outside CUE by design; `canonical_inputs.cue`
lists them with their non-CUE source so new inputs cannot silently bypass
the registry.

## Update procedure

1. Edit the relevant `canonical_*.cue` / `manifests` / overlays (or add a
   `canonical_inputs.cue` row for a new CLI flag).
2. Run `just cue-check`, then `just gen` to regenerate committed headers
   (never edit `*.gen.hpp` by hand), or `just gen-config <name>` for a
   script manifest.
3. Run `just codegen-inputs-check`, `just gen-check` and `just verify`.
4. Commit the `.cue` change together with the regenerated headers; the IR
   hash in every banner changes with the CUE snapshot.
