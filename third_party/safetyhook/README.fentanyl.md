# SafetyHook (vendored) — notes for this repository

Upstream: <https://github.com/cursey/safetyhook> (MIT), pinned at v0.7.0 —
see `UPSTREAM_COMMIT` for the exact revision and the update procedure
(copy the new tree over this directory, re-apply the deletions below,
rebuild `//third_party/safetyhook:safetyhook` and the smoke tests).

## What was removed vs upstream

`test/`, `example/`, `docs/`, `.github/`, `cmake/`, `module/` and the
cmkr/CMake helper files (`cmake.toml`, `cmkr.cmake`, `vcpkg.json`,
`format.ps1`, `amalgamate.py`, `.clang-format`). The Buck target in `BUCK`
replaces upstream's CMake build; `//tests:safetyhook_smoke_*` replaces
upstream's own tests.

## What was kept

- `include/safetyhook/**` — public headers (`<safetyhook/...>`).
- `src/*.cpp` + `src/mid_hook.x86_64-windows.asm` — Windows x64 build only.
  `os.linux.cpp`, the Linux and x86-32 asm stubs are intentionally absent:
  this repository builds Windows x64 host binaries only.
- `src/vmt_hook.cpp` is built (the easy API references it) but must stay
  unused: VMT hooks belong to PolyHook (`//third_party/PolyHook_2_0`).
- `LICENSE`, `README.md` (upstream), `CMakeLists.txt` (reference only).

## Duties split

- safetyhook — inline hooks (`SafetyHookInline` / `create_inline`) and
  mid-function hooks (`SafetyHookMid` / `create_mid`).
- polyhook2 — VMT (`VTableSwap`) and IAT hooks only.

The split is enforced by the smoke tests in `tests/`:
`safetyhook_smoke_*` covers inline + mid; the PolyHook detour smoke test
is retired in favor of a VMT smoke test so PolyHook's detour path stays
provably unused.
