# fenv-schema

C++20 foundation for the project's own Source 2 dumper. The offline path reads
game DLLs as plain files and emits a deterministic JSON IR (modules, export
tables, interface-like names) - no Python, no DLL loading, no game process. The
live path manual-maps `fenv-schema-worker.dll` into the running Dota 2 client and
collects the same IR from the engine's SchemaSystem.

## Safety model

- Files are read into a byte buffer and parsed with bounds-checked reads only.
- `scan`, `self-test`, `locate` and `dump --dry-run`/`--self-test` never call
  `LoadLibrary`, never map an image and never execute game code; `--self-test`
  asserts that the probed DLLs are not present in the process.
- `dump` parses the worker DLL as untrusted input, verifies that the target maps
  `kernel32.dll`/`ntdll.dll` at the same addresses as the tool, then manual-maps
  the worker with a position-independent stub. The stub bounds every relocation,
  import pointer and TLS callback by `SizeOfImage`, registers `.pdata` with
  `RtlAddFunctionTable` (the worker's `__try/__except` depends on it) and fails
  if registration does not succeed instead of running without SEH.
- Malformed headers/arrays produce a per-module diagnostic instead of an
  out-of-bounds read; one broken DLL does not abort the scan.

## Build (Windows, MSVC x64)

```powershell
just fenv-schema-build
# or
cmake -S source2-dump/fenv-schema -B source2-dump/fenv-schema/build -G "Visual Studio 17 2022" -A x64
cmake --build source2-dump/fenv-schema/build --config Release --parallel
```

Output: `source2-dump/fenv-schema/build/bin/Release/fenv-schema.exe`.

## Usage

```powershell
just fenv-schema                       # full scan -> build/fenv-ir.json
just fenv-schema --module schemasystem.dll
just fenv-schema-self-test             # checks + determinism proof
just fenv-schema-self-test --verbose
just fenv-schema-dump                  # live IR from the running Dota 2 client
just fenv-schema-dump --dry-run        # path/PE validation, nothing injected
just fenv-schema-disasm --module schemasystem.dll --rva 0x1234 --count 12
                                        # offline x64 decode/emulate at a module RVA
```

Direct CLI:

```
fenv-schema scan       [--bin-dir <dir>] [--module <name.dll>]... [--out <file>]
                       [--compact] [--no-strings] [--quiet] [--verbose]
fenv-schema self-test  [--bin-dir <dir>] [--out <file>] [--verbose]
fenv-schema locate
fenv-schema disasm     --module <name.dll> --rva <hex|dec> [--count <n>]
                       [--emulate <n>] [--bin-dir <dir>]
fenv-schema dump       [--process <exe>] [--worker <dll>] [--timeout <sec>]
                       [--wait <sec>] [--out <file>] [--dry-run] [--self-test]
                       [--self-inject] [--unmap] [--quiet] [--verbose]
fenv-schema --version | --help
```

Without `--out` the scan JSON goes to stdout and the summary to stderr.

The bin directory is resolved from `--bin-dir`, then `$FENTANYL_DOTA2_BIN_DIR`,
then the Steam registry (`HKCU\Software\Valve\Steam\SteamPath`, HKLM
`InstallPath`) plus `steamapps\libraryfolders.vdf`. A candidate is accepted only
if it contains `schemasystem.dll`.

## IR

`include/fenv/ir.hpp` defines `DumpIR`:

| Collection | Producer | Content |
|---|---|---|
| `modules` | both | name, export name, arch, machine, PE timestamp, `SizeOfImage`, checksum, file size, counters |
| `exports` | offline probe | module, name, absolute ordinal, RVA, forwarder target |
| `interfaces` | offline probe | interface-like names discovered in exports and embedded strings |
| `classes` | live worker | module, name, size, verified layout label, schema bases, metadata |
| `fields` | live worker | declaring class, name, type, offset, size, metadata |
| `statics` | live worker | always empty: the verified class record has no static-field array |
| `enums` | live worker | module, name, byte width, enumerators |
| `rtti_classes` | live worker | MSVC x64 parent/chain, module-relative vtable RVA, slot count |
| `netprops` | live worker (`networksystem`) | flattened serializer class/field/path, flags, bit count, priority, encoder, user group, callback |

`meta.mode` is `static` for the file probe and `live` for the injected worker.
IR format version 1 evolves additively: consumers must ignore unknown keys.

Interface-like names match `*_001` (`SchemaSystem_001`) or `*Version001`
(`InputSystemVersion001`) and must contain an uppercase letter, which filters
lowercase look-alikes from unrelated strings.

## Live schema worker

`worker/` is the injected DLL that walks the running SchemaSystem and writes the
same `fenv-ir.json` contract. `src/injector.{hpp,cpp}` is the manual-map
injector, ported from `source2-dump/dezlock-dump`:

```powershell
cmake --build source2-dump/fenv-schema/build --config Release --parallel 1
# -> build/bin/Release/fenv-schema-worker.dll
#    build/bin/Release/fenv-walker-self-test.exe
```

`fenv-walker-self-test` builds synthetic in-memory schema and RTTI images,
drives the real walker/vtable/SEH code and validates the emitted JSON. It does
not touch the game.

The worker at runtime:

1. resolves `CreateInterface("SchemaSystem_001")` from `schemasystem.dll`
   (`InstallSchemaBindings` is registration, never enumeration);
2. walks every loaded module's type scope through `CSchemaSystem::vtable[13]`,
   the class `CUtlTSHash` at scope `+0x0560` and the enum `CUtlTSHash`
   (candidate offsets plus a validated fallback scan, first live dump
   evidence);
3. resolves every class with the single verified `SchemaClassInfoData_t`
   layout (`+0x20` size, `+0x24` field count, `+0x30` fields, `+0x38` bases,
   `+0x48` static metadata) and field widths with `CSchemaType::vtable[3]`;
4. scans MSVC x64 RTTI for parent chains and vtable RVAs;
5. resolves `CreateInterface("FlattenedSerializersVersion001")` from
   `networksystem.dll` and walks the 32-page flattened-serializer table
   (`fs+0x38`, page stride `0x90`) under each page's shared SRWLOCK, emitting
   `netprops` rows (class/field/path, flags, encoder bit count, priority,
   encoder name, user group, change callback);
6. writes `%TEMP%\fenv-ir.json` plus a `%TEMP%\fenv-schema-done` marker and
   unloads.

See `worker/README.md` for the verified offsets and what remains unverified.

## `dump`: live IR collection

```
fenv-schema dump [--process dota2.exe] [--worker <dll>] [--timeout 120]
                 [--wait 0] [--out <file>] [--dry-run] [--self-test]
                 [--self-inject] [--unmap] [--verbose]
```

Flow:

1. resolve the worker DLL: `--worker`, `$FENV_SCHEMA_WORKER`, the directory of
   `fenv-schema.exe`, then the CMake build output directory baked in at
   configure time;
2. parse and validate it as an untrusted x64 PE image (`LoadPeImage` +
   `ValidatePeImage`: page-aligned `SizeOfImage`, in-image sections and
   directories, file-backed `DIR64` relocation blocks, entry point, `.pdata`);
3. locate the client (`dota2.exe` by default) and verify that its
   `kernel32.dll`/`ntdll.dll` bases match the tool's (`SYSTEM_DLL_BASE_MISMATCH`
   otherwise) - the shellcode passes function pointers from the tool process, so
   this precondition is checked, not assumed;
4. clear stale `%TEMP%` markers, manual-map the worker and wait for
   `%TEMP%\fenv-schema-done` (written after `%TEMP%\fenv-ir.json`);
5. treat a marker starting with `error:` as a failure, validate the IR with
   `fenv::ValidateIrDocument` (well-formed JSON, every top-level key,
   `format_version == 1`, `meta.mode == "live"`) and reject a dump with zero
   schema classes;
6. optionally copy the IR to `--out`;
7. `--unmap` releases the image with a second stub (delay, then
   `RtlDeleteFunctionTable` + `VirtualFree`); the default leaves it mapped,
   because the loader does not own a manual map and freeing it while the worker
   thread is still exiting would be a use-after-free in the game. When
   `--unmap` is given, every error path *after* the worker signalled completion
   (marker `error:`, unreadable/invalid/empty IR, `--out` failure) releases the
   map too; only the timeout path skips it, because the worker may still run.

`--timeout` and `--wait` are bounded to `0..86400` seconds at parse time and the
100 ms poll count is computed with saturating 64-bit arithmetic, so a huge value
cannot overflow `seconds * 10`.

Worker DLL resolution failures print every candidate that was checked, and
`--dry-run` prints the resolved path, PE fields and process state without
touching any process. `--self-test` runs the host-side checks: PE validation,
eight malformed-variant rejections, the `fenvshl` shellcode section (size,
entry offsets, position independence) and the live-IR accept/reject paths.
`--self-inject` maps the worker into `fenv-schema` itself; the expected marker is
`error: SchemaSystem_001 not found`, which proves relocations, imports, SEH
registration, `DllMain` and the release stub on any machine. Neither
`--self-test` nor `--self-inject` needs Dota 2.

Manual-map caveats that are known and deliberate:

- delay-load imports are not processed (the worker does not use them);
- TLS callbacks are invoked only when the TLS directory is present;
- the image is mapped `PAGE_EXECUTE_READWRITE` (the stub writes relocations);
- a manual map is invisible to the loader, so the worker's
  `FreeLibraryAndExitThread` cannot actually unload it.

## Dump-state coverage

Schema registration is state-dependent: a menu-state client registers
fewer types than a client with a live match world. Three consecutive
menu-state dumps of the same build were byte-identical (15690 classes)
while a same-build dump taken with a match world up carried ~340 more
(animation-graph nodes, voice containers, VMix descriptors, pulse
cells: present in RTTI, absent from every walked scope at menu).
Scope enumeration itself is complete (every dezlock schema module is
represented, small scopes match 1:1), so the gap is registration
state, not walker coverage.

Practical rule: **full dumps are taken in-match** (demo hero or lobby
is enough, the world must be spinning). Menu-state dumps are fine for
smoke-testing the pipeline but must not replace committed headers.
The dump log (`%TEMP%\fenv-schema-worker.log`) records per-scope class
counts, so a state gap shows up as a census delta, not silence.

## Determinism

Identical inputs produce byte-identical output:

- collections are sorted (modules by name, exports by module/ordinal/name, …);
- integers use `std::to_chars`, never a locale-aware stream;
- strings are ASCII-escaped;
- no wall-clock or environment data is written — `meta.scan_root` is the only
  path and comes straight from the requested scan directory.

`--self-test` proves it by running two independent scans in one process, and the
recommended CI check is two process runs diffed against each other.
