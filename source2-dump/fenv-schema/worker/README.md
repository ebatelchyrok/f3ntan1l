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
| netprops | `networksystem.dll!CreateInterface("FlattenedSerializersVersion001", &err)` |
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

- committed element count at `+0x0C`, peak allocation at `+0x10`;
- 256 buckets at `+0x60`, stride `0x18`: lock, `m_pFirst` (`+0x08`),
  `m_pFirstUncommitted` (`+0x10`);
- node (stride `0x18`): hash `+0x00`, `m_pNext` `+0x08`, value `+0x10`.

Chain orientation is **observed**, not assumed: the first live dump collected
exactly one entry per bucket (256 of 7116 pool elements for `client.dll`), which
is what a walk that stops at the chain head produces. The walk now follows
`m_pNext` from both `+0x10` and `+0x08`, deduplicating by node, so either
orientation of the two pointers yields the full chain; a per-bucket visited set
and a node cap bound a corrupt chain. A second phase walks the pool's
free/uncommitted chain (heads at `+0x18`/`+0x20`/`+0x28`, linked through the
node's `+0x00`, payload still at `+0x10`) for allocated entries that are not in
any bucket chain.

The enum container is a *second* `CUtlTSHash` after the class one, at a
build-dependent offset: the class hash's bucket array ends around `+0x1DE0`,
and a hardcoded `+0x1DD0` produced 7 enums for `client.dll` where the static
dump has 119. The walker probes a documented candidate list (`+0x1DD0` ..
`+0x1E50`, plus the legacy `+0x0BE8` family), requires a plausible pool header
(`blocks >= 1`, `peak >= blocks`), requires the resolved entry count to be
coherent with the declared block count, and keeps the candidate that yields the
most validated bindings. The chosen offset is logged.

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

## Netprops collector (`networksystem.dll`)

`src/netprops_collector.cpp` reads the flattened-serializer graph declared in
`src/netprops_abi.hpp` (contract `docs/ida_contracts/netprops_full.md` §12).
Acquisition is the interface named above; no code RVA is used.

Serializer map (`fs+0x38`): 32 pages of `0x90`, page 0 at `fs+0x48`.

| Member | Offset |
|---|---:|
| page entry count (`u16`) | `page+0x00` |
| page entry array (`16`-byte records, serializer at `+0x08`) | `page+0x08` |
| page `SRWLOCK` (acquired shared) | `page+0x78` |

`CFlattenedSerializer`: name `+0x00`, next permutation `+0x20`, field count
`+0x28`, field array `+0x30`, send-node name table `+0xA8`, version `+0x220`.

`FlattenedSerializerField_t` (stride 46): field serializer `+0x00`, child
serializer `+0x08`, polymorphic count `+0x10`, polymorphic table `+0x18`,
priority/flags `+0x26`, storage offset `+0x28`, send-node index `+0x2A`,
change-callback slots `+0x2B`, user-group index `+0x2C`, bucket index `+0x2D`.
The six bytes at `+0x20` are UNRESOLVED and never read.

Per-field serializer object: short name `+0x08`, priority `+0x26`, encoder
`+0x38`, offset delta `+0x4C`, change-callback vector `+0x68`, sized name
`+0x80/+0x88`, sized type `+0x90/+0x98`, type fallback `+0xB0`,
variant index `+0xC9`, flags `+0xD0`.

Output rows (`NetpropIR`): `module`, `table` (serializer/class name), `name`
(field), `type`, `offset`, `flags`, `path` (derived `<table>.<name>`), plus
`bit_count`, `encode_flags`, `priority`, `encoder`, `user_group`,
`offset_delta`, `serializer_version`, `change_callback`, `change_tag`,
`group_index` and `polymorphic_count`.

The walk de-duplicates serializer pointers, follows `+0x20` permutations with a
per-chain cycle guard, and bounds field counts and chain depth. Pages are read
under their shared lock and the lock is dropped before serializer objects are
walked, so writers are only delayed for the pointer copy. Skip counters are
logged (`netprops: rows=… pages=… cycles=…`), not hidden.

## Engine globals collector (`CreateInterface` names only)

`src/globals_collector.cpp` fills the IR `globals` collection. It never bakes
an RVA or a process address and never scans `.data` for vtable pointers. The
acquisition chain is the one documented for `SchemaSystem_001`:

| Step | Operation |
|---|---|
| interface table | `DocumentedInterfaces()` — `(module, CreateInterface token)` rows from `docs/ida_contracts/interfaces.md` §2 and `interfaces_full.md` §2 |
| resolve | `module!CreateInterface(name, &error)` (verified per-module `InterfaceReg` walk; factory takes no arguments and returns a pre-allocated singleton, `interfaces.md` §1.1) |
| validate | pointer inside a loaded image, 8-byte aligned, first qword readable through SEH |
| name | first qword must be a vtable the RTTI scan already recorded for that image; class name, parent and slot count come from that record |
| emit | one `GlobalIR` row per `(module, class)` with `kind=pointer`, `has_schema`, and the resolving `interface` token |

The module argument is load-bearing: `CreateInterface` only answers for names
registered in its own chain. A name documented as reachable only through
another object's `QueryInterface` (`ResourceManifestRegistry001`,
`ResourceHandleUtils001`) is deliberately not in the table — it can never
resolve through this path (`interfaces_full.md` §8.1/§10).

Every failure is a counted skip with a stable counter, not a row:
`module_absent`, `export_absent`, `not_registered`, `faults`,
`instance_invalid`, `instance_outside_image`, `vtable_unreadable`,
`vtable_outside_image`, `rtti_unresolved`, `duplicate`. The worker logs the
aggregate as `globals: rows=… specs=… …` and never emits an address: the JSON
row is `{module, name, parent?, kind, has_schema, function_count?, interface?}`.

The self-test drives the collector against a synthetic image with a real
`PAGE_NOACCESS`/reserved module page and a fake factory chain, and asserts one
proven row, every skip counter, deterministic serialization, and that the
serialized rows contain no `rva`/`vtable` key.



## Read-only gameplay probes

`worker/src/game_probes.cpp` observes the gameplay core without hooks, writes
or engine calls, and emits one `probes` row per probe (plus the `wire` blobs).
Every anchor comes from a signature in
`source2-dump/patterns.json#probe_entries`; the embedded copy is
`worker/src/probe_patterns.hpp`, and
`worker/tools/check_probe_patterns.py` proves they agree and still resolve
uniquely at the documented anchors:

```powershell
python source2-dump/fenv-schema/worker/tools/check_probe_patterns.py
python source2-dump/fenv-schema/worker/tools/check_probe_patterns.py --self-test
```

The same script now scans every Dota-relevant `patterns.json#entries` row
live, including the RIP globals (`dwEntityList`, `dwViewRender`, `dwGameRules`)
and the entity displacement cluster: each must match exactly once in the
installed module, and a `disp` entry must carry its expected displacement.
`--self-test` proves the gate offline on synthetic PE images (positive,
stale-signature, ambiguous-match and install-layout cases). `just
fenv-schema-self-test` runs the host self-test, `fenv-walker-self-test` and this
live gate, forwarding `--bin-dir` to the gate. The gate resolves module paths
like `fenv-schema`: `--bin-dir` (or `FENTANYL_DOTA2_BIN_DIR`) names the
`game/bin/win64` directory (`schemasystem.dll`, `engine2.dll`), `client.dll` and
`server.dll` come from `game/dota/bin/win64`; without either it falls back to
the Steam registry plus `libraryfolders.vdf`.

| Probe | Anchor | Status |
|---|---|---|
| `rip_globals` | `dwEntityList` / `dwViewRender` / `dwGameRules` (client) | each signature must match exactly once; any miss reports `blocked` / `rip-globals-pattern-drift` (fail closed) |
| `order_queue` | `OrderQueueCount` / `OrderQueueEntries` / `OrderQueueAppend` (client) | layout (+2464 count, +2472 entries, stride 64) proven at runtime; the queue owner `a1` has no verified resolver -> **Blocked**, nothing read |
| `projectile_store` | `ProjectileSpawnCore` (client) | spawn core exists; store layout is UNRESOLVED -> **Blocked** |
| `nav_mesh_instance` | `NavMeshGetGroundHeight` / `NavMeshGetNearestNav` (server) | both copies resolve; the `CNavMesh*` instance is UNRESOLVED -> **Blocked** |
| `team_state` | `GameEntitySystem` + schema base walk | entity walk + `C_Team` score/name read; counts only (values are volatile) |
| `world_tree_state` | same + `m_bWorldTreeState` | two samples diffed; only the sampled word count is serialized |
| `wire_descriptors` | descriptor scan | `FileDescriptorProto` blobs captured into `wire` |

`ReadOrderQueue` is the ready reader for the E1/E2 resolver: it validates the
owner, the count (0..64), the entry pointer and the entry byte range, and never
interprets the 64-byte entry layout. `m_bWorldTreeState` is resolved through the
schema base walk and then *validated* against the independently verified layout
(instance offset 1624, 2048 bytes); a mismatch blocks the slice instead of
reading a plausible-but-wrong bitmap.

## Wire descriptor capture

`worker/src/wire_capture.cpp` finds the engine's embedded
`FileDescriptorProto` blobs: `0x0A <len> "<name>.proto"`, then a strict
descriptor-schema parse (known `FileDescriptorProto` fields only, printable
strings, well-formed nested names), terminated by 8-byte re-alignment zero
padding. Each blob is emitted with `name`, `package`, `syntax`, message/enum/
service counts, module-relative `rva`, lowercase `sha256` and the exact bytes as
`data_base64`. Candidates that fail validation are counted and dropped; when a
module carries no descriptors the probe row reports `skip` with
`descriptors-absent`. Nothing is reconstructed.

- Every engine pointer read goes through `worker/src/seh_memory.cpp`
  (`__try/__except`); no C++ objects live inside a guarded region (MSVC C2712).
- Hash validators require a plausible name pointer and a printable ASCII run
  before a record is resolved.
- Counts are bounded (fields < 4096, bases < 32, metadata < 64, enum values <
  4096, hash chain lengths capped).
- Cross-project hash entries are skipped using `m_pszProject` (`+0x10`).
- Netprop serializers are validated (name string, field count, field array)
  before any field is read; chain depth is capped at 64, fields at 16384, and
  every pointer is read through SEH.
- Read-only: no hooks, patches or writes into game memory. The only engine
  calls are the verified schema vtable lookups and `CEntityInstance::vtable[0]`
  for the entity class name, whose target is validated to be inside a loaded
  module image before it is called.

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
- **Engine globals table** — the collector attempts only the 17
  `(module, CreateInterface name)` pairs documented in
  `docs/ida_contracts/interfaces.md` §2 and `interfaces_full.md` §2. A name
  outside that table is never guessed. Rows are interface-returned singletons
  only: `.data` vtable cross-reference scanning and pattern globals are not
  emitted by this worker. `fenv-codegen --emit globals` reads the dezlock
  `_all-modules.json` shape through `ir_load.cpp`; mapping the new
  `fenv::DumpIR.globals` collection there is a codegen-side slice, so a live
  dump currently produces the rows but the emitter still reports an empty
  source until that adapter lands.
- **Static fields** — the verified record has no static-field array, so the IR
  `statics` collection is always empty for live dumps; only static metadata is
  emitted.
- **Enum record tail** — `SchemaEnumInfoData_t +0x28` and past `+0x38` are
  unverified and not read; the header size `0x50` is INFERRED.
- **Netprops encoder probe** — `fieldSerializer+0x38` is probed for presence
  only; the vtable slots (`+0x10` name, `+0x18` range) are **never called**. The
  contract marks their argument/return shapes INFERRED, and a mis-shaped virtual
  call can write through a hidden sret pointer (i.e. mutate engine memory). The
  first live dump resolved 0 of 470,843 encoder pointers through that path, so
  the collector reports `encoder_unavailable` / `bitcount_unavailable` per field
  and the IR keeps `encoder=""`, `bit_count=0`, `encode_flags=0`. Re-enabling
  needs the exact signature from IDA plus a live proof.
- **Netprops send-node names** — 22,206 of 485,533 rows resolved a user group
  live; the rest are counted in `user_group_missing`. `path` is derived from the
  two verified names, not an engine `CFieldPath` (that layout is UNRESOLVED,
  §10.5).
- **Probe slices still blocked** — the order-queue owner (`a1`), the projectile
  store layout and the `CNavMesh*` instance are UNVERIFIED; those probes emit a
  `blocked` row with a reason token and read nothing. `C_Team` field offsets and
  the V8 order-argument mapping supplied with the world-tree anchor were not
  numeric in the hand-off, so no extra cross-check was added for them.
- **Netprop capture timing** — the serializer set is built during signon and
  cleared on disconnect. A dump that runs before signon or after disconnect
  returns zero rows with a diagnostic; the set is not mutated by the worker.
- **Vtable function bodies** — only the vtable RVA and slot count are emitted;
  signature bytes are a separate concern.
- **Live run** — not exercised against a running game yet: the module list,
  `CreateInterface` and the real hash tables are only covered by the synthetic
  fixture. The manual-map transport itself (relocations, imports, SEH
  registration, `DllMain`, marker write) is covered by `fenv-schema dump
  --self-test` / `--self-inject` and by a cross-process run into a throwaway
  process.
