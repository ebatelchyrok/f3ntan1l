# kananlib (vendored) — notes for this repository

Upstream: <https://github.com/cursey/kananlib> (Boost Software License 1.0),
pinned at the 2026-11-25 main tip — see `UPSTREAM_COMMIT` for the exact
revision and the update procedure (copy the new tree over this directory,
re-apply the deletions below, rebuild `//third_party/kananlib:kananlib`).

## What was removed vs upstream

`test/`, `docs/`, `cmake/`, `src/cli/`, build-system helpers (`cmake.toml`,
`cmkr.cmake`, `vcpkg.json`, `.gitignore`) and these translation units,
excluded from the Buck target (present on disk for reference):

- `src/PDB.cpp` — needs the DIA SDK (`KANANLIB_USE_DIA_SDK` stays off;
  symbol-server resolution is out of scope for the dumper).
- `src/PointerHook.cpp`, `src/VtableHook.cpp` — hooking belongs to
  safetyhook (inline/mid) and PolyHook (VMT/IAT), not here.

## /EHa is mandatory

kananlib's `KANANLIB_AV_TRY` guards are plain `try`/`catch(...)`, which only
catch access violations under `/EHa` (the unit's own header says so). With
the default `/EHsc` the RTTI/string walks AV instead of skipping bad pages
— verified by crashing `fenv-walker-self-test` until the flag was set.
Both the Buck target and the CMake `fenv_kananlib` helper use `/EHa`;
any future consumer must do the same. Keep `/EHsc` for everything else.
- `src/PDB.hpp`, `src/PointerHook.hpp`, `src/VtableHook.hpp` stay on disk
  but are never compiled or included by the build.

## What it is for

Binary analysis for the fenv-schema dumper: string anchors, pattern scan,
MSVC RTTI walk, module enumeration and emulation-backed function discovery
(`utility::{Scan,String,RTTI,Module,Pattern,Emulation,...}`). Host-only:
never add to COFF (.obj) plugin targets.
