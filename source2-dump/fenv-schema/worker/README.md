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

Per `docs/ida_contracts/schema_abi_full.md`:

| Step | Probe |
|---|---|
| interface | `schemasystem.dll!CreateInterface("SchemaSystem_001", &err)` |
| type scope | `CSchemaSystem::vtable[13](this, module_name, nullptr)` |
| class lookup | `CSchemaSystemTypeScope::vtable[2](this, &out, class_name)` |
| field width | `CSchemaType::vtable[3](this, &size, &unknown)` |

`InstallSchemaBindings` is a module-registration entry point, not an
enumerator, and is **never** called.

These vtable indices (and every offset below) are a verified contract for one
build, not a permanent ABI. On an engine update, re-verify the targets and
expect the dump to come back empty with a diagnostic in
`%TEMP%\fenv-schema-worker.log` until the contract is updated.

## Engine layout facts used

All of them are declared once in `src/schema_abi.hpp`, together with shadow
structs whose member offsets are pinned by `static_assert`.

Class scope (`CSchemaSystemTypeScope`, `sizeof` 0x3640):

- `+0x08` — module name buffer (256 bytes);
- `+0x0560` — class `CUtlTSHash`;
- `+0x1DD0` — enum `CUtlTSHash`.

`CUtlTSHash` (both containers, span 0x1870):

- element count at `+0x0C`;
- 256 buckets at `+0x60`, stride `0x18`: lock, `m_pFirst` (`+0x08`),
  `m_pLast` (`+0x10`);
- node (stride `0x18`): hash `+0x00`, `m_pNext` `+0x08`, value `+0x10`.
  Insertion links each new node in front of the previous tail, so a chain is
  walked from `m_pLast` through `m_pNext` to `m_pFirst`.

`SchemaClassInfoData_t` — one layout (contract §4.4):

| Member | Offset |
|---|---:|
| name / project / name symbol | `0x08` / `0x10` / `0x18` |
| `sizeof` | `0x20` |
| field count | `0x24` |
| static metadata count | `0x26` |
| align | `0x28` |
| base class count | `0x29` |
| fields | `0x30` |
| base classes | `0x38` |
| static metadata | `0x48` |
| type scope / declared type | `0x50` / `0x58` |

There is no static-field array in this record (only static metadata), and no
second/legacy layout. Record strides: field `0x20`, base `0x10`, metadata entry
`0x10`.

`SchemaEnumInfoData_t`: name `0x08`, byte size `0x18`, enumerator count `0x1C`,
static metadata count `0x1E`, enumerators `0x20`, static metadata `0x30`;
enumerator stride `0x20` (name `+0x00`, value `+0x08`).

## Safety

- Every engine pointer read goes through `worker/src/seh_memory.cpp`
  (`__try/__except`); no C++ objects live inside a guarded region (MSVC C2712).
- Hash validators require a plausible name pointer and a printable ASCII run
  before a record is resolved.
- Counts are bounded (fields < 4096, bases < 32, metadata < 64, enum values <
  4096, hash chain lengths capped).
- Cross-project hash entries are skipped using `m_pszProject` (`+0x10`).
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

- **Class record tail** — `SchemaClassInfoData_t +0x2E` (no reader/writer) and
  `+0x40` (no reader; historically `m_pStaticFields`) are declared but never
  read. The struct size `0x70` is INFERRED from the binding-size calculator.
- **Static fields** — the verified record has no static-field array, so the IR
  `statics` collection is always empty for live dumps; only static metadata is
  emitted.
- **Enum record tail** — `SchemaEnumInfoData_t +0x28` and past `+0x38` are
  unverified and not read; the header size `0x50` is INFERRED.
- **Netprops** — not collected here; the authoritative data is the
  `networksystem` flattened-serializer tables.
- **Vtable function bodies** — only the vtable RVA and slot count are emitted;
  signature bytes are a separate concern.
- **Live run** — not exercised against a running game yet: the module list,
  `CreateInterface` and the real hash tables are only covered by the synthetic
  fixture. The manual-map transport itself (relocations, imports, SEH
  registration, `DllMain`, marker write) is covered by `fenv-schema dump
  --self-test` / `--self-inject` and by a cross-process run into a throwaway
  process.
