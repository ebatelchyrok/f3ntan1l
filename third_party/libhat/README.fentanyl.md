# libhat (vendored) — notes for this repository

Upstream: <https://github.com/BasedInc/libhat> (MIT), pinned at v0.11.1 —
see `UPSTREAM_COMMIT` for the exact revision and the update procedure
(copy the new tree over this directory, re-apply the deletions below,
rebuild `//third_party/libhat:libhat`).

## What was removed vs upstream

`test/`, `examples/`, `bench/`, `scripts/`, `logos/`, `bindings/` (C API),
`cmake/`, `module/` and all top-level build/meta files except
`CMakeLists.txt` (kept as an upstream-build reference). The Buck target in
`BUCK` replaces upstream's CMake build.

Windows x64 only: `src/arch/arm/*`, `src/os/{linux,mac,unix}/*` exist
upstream but are not compiled here (see the `srcs` list in `BUCK`).

## What it is for

SIMD pattern scanning over mapped game images in host-side tooling
(`scan_result` / `find_pattern` over `hat::process` ranges). Replaces
hand-rolled byte loops where a strict, tested scanner matters — e.g. the
fenv-schema worker's `pattern_scan` (see `source2-dump/fenv-schema`).

Host-only: never add to COFF (.obj) plugin targets (CRT/STL/OS APIs).
