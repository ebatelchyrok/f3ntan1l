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

| Collection | Status | Content |
|---|---|---|
| `modules` | implemented | name, export name, arch, machine, PE timestamp, `SizeOfImage`, checksum, file size, counters |
| `exports` | implemented | module, name, absolute ordinal, RVA, forwarder target |
| `interfaces` | implemented | interface-like names discovered in exports and embedded strings |
| `classes` / `fields` / `enums` / `netprops` | placeholder | always emitted as `[]` until the SchemaSystem walker lands |

Interface-like names match `*_001` (`SchemaSystem_001`) or `*Version001`
(`InputSystemVersion001`) and must contain an uppercase letter, which filters
lowercase look-alikes from unrelated strings.

## Determinism

Identical inputs produce byte-identical output:

- collections are sorted (modules by name, exports by module/ordinal/name, …);
- integers use `std::to_chars`, never a locale-aware stream;
- strings are ASCII-escaped;
- no wall-clock or environment data is written — `meta.scan_root` is the only
  path and comes straight from the requested scan directory.

`--self-test` proves it by running two independent scans in one process, and the
recommended CI check is two process runs diffed against each other.
