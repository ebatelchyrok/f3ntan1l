# fenv-schema

C++20 foundation for the project's own Source 2 dumper. Reads game DLLs as plain
files and emits a deterministic JSON IR (modules, export tables, interface-like
names) — no Python, no DLL loading, no game process.

## Safety model

- Files are read into a byte buffer and parsed with bounds-checked reads only.
- `LoadLibrary`, `LdrLoadDll`, section mapping and code execution never happen;
  `--self-test` asserts that the probed DLLs are not present in the process.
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
```

Direct CLI:

```
fenv-schema scan       [--bin-dir <dir>] [--module <name.dll>]... [--out <file>]
                       [--compact] [--no-strings] [--quiet] [--verbose]
fenv-schema self-test  [--bin-dir <dir>] [--out <file>] [--verbose]
fenv-schema locate
fenv-schema --version | --help
```

Without `--out` the JSON goes to stdout and the summary to stderr.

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
| `classes` | live worker | module, name, size, detected class layout, schema bases, metadata |
| `fields` | live worker | declaring class, name, type, offset, size, metadata |
| `statics` | live worker | class-level static member name/type/size/metadata (no process address) |
| `enums` | live worker | module, name, byte width, enumerators |
| `rtti_classes` | live worker | MSVC x64 parent/chain, module-relative vtable RVA, slot count |
| `netprops` | future collector | always empty; flattened serializers live in `networksystem` |

`meta.mode` is `static` for the file probe and `live` for the injected worker.
IR format version 1 evolves additively: consumers must ignore unknown keys.

Interface-like names match `*_001` (`SchemaSystem_001`) or `*Version001`
(`InputSystemVersion001`) and must contain an uppercase letter, which filters
lowercase look-alikes from unrelated strings.

## Live schema worker

`worker/` is the injected DLL that walks the running SchemaSystem and writes the
same `fenv-ir.json` contract. It is buildable and unit-tested, but there is no
injector in this tree yet.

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
2. walks every loaded module's type scope through `CSchemaSystem::vtable[13]`
   and the `CUtlTSHash` at scope `+0x0560`;
3. probes the enum hash after the class hash, resolving each class with
   `CSchemaSystemTypeScope::vtable[2]` and field widths with
   `CSchemaType::vtable[3]`;
4. detects the per-class `SchemaClassInfoData_t` layout (legacy vs current);
5. scans MSVC x64 RTTI for parent chains and vtable RVAs;
6. writes `%TEMP%\fenv-ir.json` plus a `%TEMP%\fenv-schema-done` marker and
   unloads.

See `worker/README.md` for the probed offsets and what remains unverified.

## Determinism

Identical inputs produce byte-identical output:

- collections are sorted (modules by name, exports by module/ordinal/name, …);
- integers use `std::to_chars`, never a locale-aware stream;
- strings are ASCII-escaped;
- no wall-clock or environment data is written — `meta.scan_root` is the only
  path and comes straight from the requested scan directory.

`--self-test` proves it by running two independent scans in one process, and the
recommended CI check is two process runs diffed against each other.
