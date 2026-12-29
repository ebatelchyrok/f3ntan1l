# PolyHook 2.0 - vendored for Fentanyl (host-only)

- **Upstream:** <https://github.com/stevemk14ebr/PolyHook_2_0>
- **Commit:** `49a95d4566d47342b122303cf73585cf22653b0a` (2026-06-29, tip of `master`; upstream has no tags)
- **License:** MIT - see `LICENSE` (Copyright (c) 2018 Stephen Eckels)
- **Buck target:** `//third_party/PolyHook_2_0:polyhook2` (static library)
- **Consumer:** `//host:host_unsafe` -> `host/unsafe/unsafe_ops.cpp` (`InstallVmtHook`, `PLH::VTableSwapHook`)
- **Smoke tests:** `//tests:polyhook_smoke_test`, `//tests:polyhook_iat_smoke` (`just hooks-smoke`)

Provenance for every vendored revision, including the transitive
dependencies, is in `UPSTREAM_COMMIT`.

## Why it is vendored

PolyHook is the VMT/IAT hook provider of the host. The real consumer is
`//host:host_unsafe` (`host/unsafe/unsafe_ops.cpp`): `InstallVmtHook` uses
`PLH::VTableSwapHook` for the `VmtHook_Install`/`VmtHook_Remove` raw verbs
(`dota::raw::VmtHook`), including the RTTI-prefix handling and fault
checking around PolyHook's vtable scan. Detours (inline `jmp` with a
trampoline) deliberately stay with safetyhook (`//third_party/safetyhook`);
PolyHook's detour path is not used. The vendored copies replace the upstream
`git submodule` set so the build never depends on global installs
(vcpkg/conan/system Zydis), network access, or submodule state.

## Vendored tree

```text
third_party/PolyHook_2_0/
  LICENSE, README.md, CMakeLists.txt, polyhook_2-config.cmake.in
  UPSTREAM_COMMIT          provenance for all five projects
  polyhook2/               public headers (upstream layout: polyhook2/Detour/...)
  sources/                 library sources (includes InternalUtils.hpp)
  asmjit/                  AsmJit 1.17.0 - src/, LICENSE.md, README.md, CMakeLists.txt
  asmtk/                   AsmTK (commit-pinned) - src/, LICENSE.md, README.md, CMakeLists.txt
  zydis/                   Zydis 4.1.1 - include/, src/, resources/, cmake/, LICENSE, README.md
  zydis/dependencies/zycore/  Zycore 1.5.2 - include/, src/, cmake/, LICENSE, README.md
```

Directory nesting follows upstream exactly (the dependencies are PolyHook's
submodule paths, and Zycore sits where Zydis' `CMakeLists.txt` looks for it),
so the untouched upstream CMake files still describe a correct source tree.

Deliberately **not** vendored (not needed to build the library):

- `.git`, `.gitmodules`, `.github/`, `.idea/`, `.clang-format`
- PolyHook: `UnitTests/`, `Examples/`, `docs/`, `MainTests.cpp`, `Catch.hpp`,
  `CMakeSettings.json`, `Seal_of_Approval.png`
- AsmJit: `test/`, `tools/`, `db/` (instruction-database generator inputs)
- AsmTK: `test/`, `tools/`
- Zydis: `tools/`, `examples/`, `tests/`, `assets/`, `man/`, `msvc/`,
  `subprojects/` (meson wraps), `Doxyfile*`, `Makefile`, `meson.build`
- Zycore: `tests/`, `examples/`, `subprojects/`, `Doxyfile.in`, `meson.build`

Because `UnitTests/` is absent, the upstream `CMakeLists.txt` option
`-DPOLYHOOK_BUILD_DLL=OFF` (which builds PolyHook's own test executable) is
not usable from this tree. `-DPOLYHOOK_BUILD_DLL=ON` (the default, static
library) is unaffected.

## Build integration (Buck2)

`BUCK` defines five targets, all `preferred_linkage = "static"`:

| target | language | notes |
| --- | --- | --- |
| `:zycore` | C | `-DZYCORE_STATIC_BUILD=1` |
| `:zydis` | C | `-DZYDIS_STATIC_BUILD=1`, private include of `zydis/src` for the vendored `Generated/*.inc` tables; no Zydis generator step is needed |
| `:asmjit` | C++20 | `-DASMJIT_STATIC=1`; all backends (core/x86/arm) built, as upstream does; ABI namespace `v1_17` left at its default |
| `:asmtk` | C++20 | `-DASMTK_STATIC=1` |
| `:polyhook2` | C++20 | `-D` nothing extra; upstream sources use `polyhook2/PolyHookOs.hpp` to select the Windows/x64 path |

Notes on the Buck wiring, for whoever maintains it:

- `exported_deps` (not `deps`) is required for `:zycore` -> `:zydis`,
  `:asmjit` -> `:asmtk` and the three deps of `:polyhook2`, because their
  *public* headers include each other's headers; Buck2 only propagates the
  consumer-visible header path through exported deps.
- `exported_headers` is given as a dict so the header tree exposes the
  upstream include paths (`<Zydis/Zydis.h>`, `<asmjit/x86.h>`,
  `<asmtk/asmtk.h>`, `<Zycore/Zycore.h>`, `"polyhook2/..."`) without moving
  any vendored file.
- Zydis' `src/Generated/*.inc` tables are declared as `headers`, not `srcs`:
  Buck2's `CxxExtension` enum has no `.inc` element.
- `-DZYDIS_STATIC_BUILD` / `-DZYCORE_STATIC_BUILD` / `-DASMJIT_STATIC` /
  `-DASMTK_STATIC` are `exported_preprocessor_flags`, so no consumer ever sees
  a `__declspec(dllimport)` declaration for a statically linked symbol.

Upstream's CMake files are kept for reference and for consumers that build
outside Buck2, but they are not wired into this repository's build: the host
is built exclusively with Buck2 (`just build`, `just test`).

## Host-only invariant

PolyHook, AsmJit, AsmTK, Zydis and Zycore are **host-only**. They are C/C++
with a CRT, STL containers, `<format>`, `<filesystem>`, RTTI and `throw`, so
they must never appear in the `deps` of a COFF (`.obj`) plugin target - that
would fail the `CoffLoader` purity audit (external-symbol whitelist, no
`__CxxFrameHandler4` unwind tables). Only Direct-DLL host targets
(`//host:fentanyl_host`, via `//host:host_unsafe`) and host test binaries may
depend on `//third_party/PolyHook_2_0:*`.

Nothing in this directory is on the SDK ABI surface: `sdk/include/` must not
include PolyHook headers, and the polyhook types must not leak through
`DOTA_SDK_API_TABLE(X)`.

## Smoke test

`//tests:polyhook_smoke_test` (sources `tests/polyhook_smoke_test.cpp`,
`tests/hook_smoke_target.cpp`) installs `PLH::VTableSwapHook` on a local
polymorphic object, verifies redirection, forwarding through the saved
original slot, and restoration by `unHook()`. `//tests:polyhook_iat_smoke`
does the same for `PLH::IatHook` on the test executable's own IAT slot
(`GetTickCount64`). Neither touches Dota 2 or any other process and neither
uses a hardcoded RVA. The host VMT consumer path (`VmtHook_Install`) is
covered by Suite RAW in `//tests:fentanyl_sdk_tests`.

```powershell
just hooks-smoke      # all hook smoke binaries incl. PolyHook VMT/IAT
```

## Update procedure

```powershell
$tmp = "$env:TEMP\ph-update"; New-Item -ItemType Directory -Force $tmp | Out-Null
# 1. resolve the new PolyHook commit and the submodule SHAs it records:
git ls-remote https://github.com/stevemk14ebr/PolyHook_2_0 master
#    then read the gitlink SHAs for asmjit/, asmtk/, zydis/ at that commit
#    and, for zydis, the gitlink SHA of dependencies/zycore.
# 2. download codeload zips for the five commits, e.g.
#    https://codeload.github.com/stevemk14ebr/PolyHook_2_0/zip/<sha>  (and so on)
# 3. replace the file sets listed under "Vendored tree" above (keep the same
#    pruning), rebuild //third_party/PolyHook_2_0:polyhook2,
#    //host:fentanyl_host and //tests:polyhook_smoke_test /
#    //tests:polyhook_iat_smoke, run the smoke tests.
```

Then update `UPSTREAM_COMMIT`, and the commit/version lines at the top of
this file. If a dependency adds or removes a source file, update the explicit
source lists in `BUCK` (they intentionally mirror the upstream CMake source
lists instead of globbing).

## Licensing

| project | license | file |
| --- | --- | --- |
| PolyHook 2.0 | MIT | `LICENSE` |
| AsmJit | Zlib | `asmjit/LICENSE.md` |
| AsmTK | Zlib | `asmtk/LICENSE.md` |
| Zydis | MIT | `zydis/LICENSE` |
| Zycore | MIT | `zydis/dependencies/zycore/LICENSE` |

All are permissive, MIT/Zlib-compatible licenses that allow vendoring and
binary redistribution; only the copyright/permission notices must be kept,
which is why every `LICENSE`/`LICENSE.md` stays in the tree.
