# fenv-schema worker

Injected DLL that walks the live Source 2 SchemaSystem and emits the same
`fenv-ir.json` contract as the offline probe (`include/fenv/ir.hpp`, IR format
version 1, additive keys only).

There is an injector: `fenv-schema dump` manual-maps this DLL
(`../src/injector.{hpp,cpp}`). The walker itself is still compile-checked and
driven by `fenv-walker-self-test` against synthetic in-memory images, and the
injection path has been exercised end-to-end into `fenv-schema` itself and into
a throwaway x64 process (see the root README), but not yet against a live Dota 2
client.

## Build

```powershell
cmake -S source2-dump/fenv-schema -B source2-dump/fenv-schema/build -G "Visual Studio 17 2022" -A x64
cmake --build source2-dump/fenv-schema/build --config Release --parallel 1
```

Outputs:

- `build/bin/Release/fenv-schema-worker.dll` — the worker;
- `build/bin/Release/fenv-walker-self-test.exe` — synthetic-fixture test;
- `ctest -C Release --test-dir source2-dump/fenv-schema/build` also runs it.

## Acquisition contract

Per `docs/ida_findings.md`:

| Step | Probe |
|---|---|
| interface | `schemasystem.dll!CreateInterface("SchemaSystem_001", &err)` |
| type scope | `CSchemaSystem::vtable[13](this, module_name, nullptr)` |
| class lookup | `CSchemaSystemTypeScope::vtable[2](this, &out, class_name)` |
| field width | `CSchemaType::vtable[3](this, &size, &unknown)` |

`InstallSchemaBindings` is a module-registration entry point, not an
enumerator, and is **never** called.

These vtable indices are a probed contract for the build documented in
`docs/ida_findings.md`, not a permanent ABI. On an engine update, re-verify the
targets and expect the dump to come back empty with a diagnostic in
`%TEMP%\fenv-schema-worker.log` until the probe is updated.

## Engine layout facts used

Class scope (`CSchemaSystemTypeScope`):

- `+0x08` — module name buffer (256 bytes);
- `+0x0560` — class `CUtlTSHash`.

`CUtlTSHash` V2 (Win x64):

- pool header size is probed from `{0x60, 0x28, 0x30, ...}` and accepted only
  after three bucket hits;
- `+0x0C` blocks allocated, `+0x10` peak allocation;
- buckets: `pool + 0x18 * index`, `m_pFirst` at `+0x08`,
  `m_pFirstUncommitted` at `+0x10`;
- node (`HashFixedData_t`): key `+0x00`, next `+0x08`, data `+0x10`;
- free-list heads probed at `+0x18`, `+0x20`, `+0x28`.

Enum hash: probed after the class hash (`0x1DD0..0x1E50`, legacy
`0x0BE8..0x0C10`), then a 8-byte scan of `0x1D00..0x2800`; a candidate must
have a plausible pool header and validated enum entries.

`SchemaClassInfoData_t` (detected per class by probing the duplicate name
pointer at `+0x18`):

| Member | Legacy | Current |
|---|---:|---:|
| `sizeof` | `0x18` | `0x20` |
| field count | `0x1C` | `0x24` |
| static field count | `0x1E` | absent |
| metadata count | `0x22` | `0x26` |
| base count | `0x23` | `0x29` |
| fields | `0x28` | `0x30` |
| static fields | `0x30` | absent |
| bases | `0x38` | `0x38` |
| metadata | `0x48` | `0x48` |

Record strides: field `0x20`, base `0x10`, metadata entry `0x10`, enumerator
`0x20`.

## Safety

- Every engine pointer read goes through `worker/src/seh_memory.cpp`
  (`__try/__except`); no C++ objects live inside a guarded region (MSVC C2712).
- Hash validators require a plausible name pointer and a printable ASCII run
  before a record is resolved.
- Counts are bounded (fields < 4096, bases < 32, static fields < 1024,
  metadata < 64, enum values < 4096, chain lengths capped).
- Cross-module hash entries are skipped using `m_pszModule` (`+0x10`).
- Read-only: no hooks, patches or writes into game memory.

## Output

- `%TEMP%\fenv-ir.json` — `fenv::Serialize(ir, /*pretty=*/true)`;
- `%TEMP%\fenv-schema-done` — `ok ...` summary or `error: ...`;
- `%TEMP%\fenv-schema-worker.log` — pass-by-pass diagnostics.

All three paths are resolved with `GetTempPathW` and opened with `_wfopen`, the
same way the host resolves them (`inject::TempPath`). `GetTempPathA` was avoided
deliberately: its ANSI conversion can fail or produce a different spelling of a
non-ASCII `%TEMP%`, which would leave the host waiting on a marker the worker
wrote elsewhere.

The worker calls `FreeLibraryAndExitThread` after writing. A manual-mapped image
is not registered with the loader, so that call cannot release it; `fenv-schema
dump --unmap` performs the actual release with a second stub (RtlDeleteFunctionTable
+ VirtualFree) after the completion marker appears.

## Known gaps / unverified contracts

- **Enum metadata** — no verified metadata pointer in `SchemaEnumInfoData_t`;
  `EnumIR::metadata` is always empty rather than guessed.
- **Static field metadata** — the metadata block overlaps the static instance
  pointer's upper half; it is skipped (same decision as the reference walker).
- **Netprops** — not collected here; the authoritative data is the
  `networksystem` flattened-serializer tables.
- **Vtable function bodies** — only the vtable RVA and slot count are emitted;
  signature bytes are a separate concern.
- **Live run** — not exercised against a running game yet: the module list,
  `CreateInterface` and the real hash probes are only covered by the synthetic
  fixture. The manual-map transport itself (relocations, imports, SEH
  registration, `DllMain`, marker write) is covered by `fenv-schema dump
  --self-test` / `--self-inject` and by a cross-process run into a throwaway
  process.
