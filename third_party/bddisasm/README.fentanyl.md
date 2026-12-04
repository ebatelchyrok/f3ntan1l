# bddisasm (vendored) — notes for this repository

Upstream: <https://github.com/bitdefender/bddisasm> (Apache-2.0), pinned at
v1.37.0 — see `UPSTREAM_COMMIT` for the exact revision and the update
procedure (copy the new tree over this directory, re-apply the deletions
below, rebuild `//third_party/bddisasm:bddisasm` and `:bdshemu`).

## What was removed vs upstream

Tests, fuzzers, `disasmtool*`, bindings, code generators, docs and all
build-system files (the Buck targets in `BUCK` replace upstream CMake).
Two Buck targets mirror the upstream library split: `:bddisasm` (decoder)
and `:bdshemu` (emulator).

## What it is for

Decode/emulation backend for kananlib (`//third_party/kananlib`),
which the fenv-schema dumper uses for binary analysis. Host-only:
never add to COFF (.obj) plugin targets.
