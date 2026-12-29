# tools/codegen-cue — declarative routing IR (CUE)

Single source of the curated codegen tables: scan-family/pin name sets and
the canonical rosters consumed by `tools/codegen-rs` (`canonical_*.cue`).
Hashes are never stored here; every consumer recomputes them (FNV-1a =
`dota::Hash32`). Who consumes what: `README.fentanyl.md`.

## Layout

- `schema.cue` — `#Family` / `#Pin` / `#Routing` contracts (closed shapes,
  class-spelling regex). A typo fails `cue vet` instead of shipping.
- `families.cue` — base data, keyed by C++ suffix (`Hero` → `kScanHero`).
  Duplicates are a CUE error, not a generator special case.
- `overlays/` — per-patch additive deltas. `7004.cue` is the zero-delta
  baseline for the verified build; the next patch lands its additions here.
- `testdata/` — committed fixtures (additive overlay that must merge;
  invalid spelling that must fail vet). Never exported as a package on
  their own.
- `manifest_<name>.cue` — one declarative script-config manifest per COFF
  script (`manifests.<name>`). Validated by the same `cue vet`: member
  names must be C++ identifiers, every `path` must live under the script's
  `page/`, ranges must hold (`min <= default <= max` where applicable).
- `canonical_*.cue` — curated rosters/facts (abilities, buffs, items,
  orders, convars, concommands, effects, events, class/schema tables, ...)
  exported by the matching `cue export -e <expr>` and fed to codegen-rs.
- `canonical_inputs.cue` — registry of every codegen-rs CLI input and its
  single allowed source; enforced by `just codegen-inputs-check`.
- `game_ir.cue` — versioned GameIR contract (`gameIR` export).

## Workflow

```powershell
just cue-check                  # vet + every export evaluates
just gen                        # CUE -> codegen-rs -> committed generated/*.gen.hpp
just gen-check                  # regen to temp dir, diff vs tree (CUE <-> header = red)
just codegen-rs-parity          # routing Rust render vs committed scan-family header
just codegen-inputs-check       # every codegen-rs --flag has one allowed source
cue export ./tools/codegen-cue -e routing --out json -f -o ir.json
```

`just verify` runs `cue-check`, `codegen-inputs-check` and `gen-check`, so
CUE is the source of truth for the pilot tables on every verified change.

Script manifests (`just gen-config <name>` → `sdk/.../<name>_config.gen.hpp`):

```powershell
cue export ./tools/codegen-cue -e manifests --out json -f -o ir.json
just gen-config easy            # Rust render (production) into generated/
just gen-config-verify easy     # Rust render differs from committed header = red
```

Rules are the same as for routing: additive overlays only, no renaming
through overlays (a renamed path fails loudly instead of orphaning a
widget), committed fixtures cover the mechanism.

Overlays apply by explicit file list (additive only):

```powershell
cue export tools/codegen-cue/schema.cue tools/codegen-cue/families.cue `
  tools/codegen-cue/overlays/7005-additions.cue -e routing --out json -f -o ir.json
```

Removals/renames are NOT overlayable by design: a renamed engine class must
fail `just gen-check` (fail-closed), then the base is fixed and re-verified
against census + fresh dump.

## Versions (pinned, verified)

- CUE `v0.18.0` (`cue.mod/module.cue` + CI install; `go install
  cuelang.org/go/cmd/cue@v0.18.0`; binary lives outside the repo, resolved
  from PATH like Go itself)
- Rust nightly `1.100.0` + Askama `0.16.1` (see `tools/codegen-rs/`)
