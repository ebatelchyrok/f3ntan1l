# IDA-MCP findings — Dota 2 engine modules

Verified by opening the local Dota 2 DLLs in IDA Pro (headless `idat`) and reading exports/vtables/pseudocode. This file is evidence for dumper/codegen design, **not** an ABI and **not** a place for committed RVAs.

Image base: `0x180000000`. Game build: local Steam install, 2026-11-21.

## Common module contract

Every checked DLL exports:

- `CreateInterface`
- `InstallSchemaBindings`
- `BinaryProperties_GetValue`
- `ExtractModuleMetadata`
- `GetResourceManifestCount` / `GetResourceManifests`

Checked: `schemasystem.dll`, `networksystem.dll`, `engine2.dll`, `localize.dll`,
`resourcesystem.dll`, `vscript.dll`, `inputsystem.dll`, `particles.dll`,
`panorama.dll`, `navsystem.dll`.

This is a generic module discovery surface. It is safer than per-module RVA
patterns for interface acquisition; it does **not** replace the schema hash →
offset resolver.

## schemasystem.dll

### Exports

`CreateInterface`, `InstallSchemaBindings`, `BinaryProperties_GetValue`,
`ExtractModuleMetadata`, `GetResourceManifestCount`, `GetResourceManifests`.

### `CreateInterface`

```c
__int64 CreateInterface(const char* name, int* error_out);
```

Returns an interface pointer, or null with `*error_out = 1` when absent.
`"SchemaSystem_001"` is the schema-system interface name.

### `InstallSchemaBindings`

```c
char InstallSchemaBindings(char* name, __int64 schema_system);
```

- Accepts only `"SchemaSystem_001"`.
- Stores `schema_system` and walks an internal callback list (0..3), invoking
  each callback with the schema system and a registration object.
- Then calls `ISchemaSystem` vtable slot `[28]` with a registration object.

**It is a module-registration entry point, not a class/enum enumerator.**
A dumper must not use it to enumerate schema; use `CreateInterface` +
`ISchemaSystem` / `ISchemaSystemTypeScope`.

### `BinaryProperties_GetValue`

```c
bool BinaryProperties_GetValue(int property, CBufferString* out);
```

Property ids observed: `0 = "Release"`, `3 = "schemasystem"`, plus numeric
build flags. This is build metadata, not a module/class list.

### `CSchemaSystem` vtable (0x1800584b8)

Confirmed slots used by current dumper:

| Slot | Target | Inferred role |
|---:|---|---|
| 12 | `sub_180011350` | find-or-create type scope by module name; allocates a scope if absent, returns from a `CUtlSymbolTable`-backed array |
| 13 | `sub_180011280` | find type scope by module name; returns existing scope or the default scope |
| 2 | `sub_180017B90` | returns 0 (pure/placeholder) |

`sub_180011280(this, const char* name, void** out)` and
`sub_180011350(this, const char* name, void** out)` both parse a `!` suffix
separator and use a symbol table; slot 13 is the non-allocating lookup used by
`FindTypeScopeForModule`.

### `CSchemaSystemTypeScope` vtable (0x180058610)

| Slot | Target | Inferred role |
|---:|---|---|
| 2 | `sub_1800161C0` | wrapper: calls `this->vtable[25](name)`, writes result to out; `FindDeclaredClass` shape |
| 3 | `sub_180016200` | wrapper: calls `this->vtable[27](name)`, writes result to out; likely enum lookup |
| 28 | `?GetLocaleT@_LocaleUpdate...` | CRT locale helper, not schema |

The existing dumper's use of `CSchemaSystem::vtable[13]` and
`CSchemaSystemTypeScope::vtable[2]` is consistent with this table for this
build. Treat the indices as a **probed contract**, not a permanent ABI: verify
the targets on every engine build and fail loudly if they change.

### Type layouts in `schema-manager.cpp`

Current/legacy `SchemaClassInfoData_t` detection and `CUtlTSHash` walking are
documented in `source2-dump/dezlock-dump/src/schema-manager.cpp` and its
header comments. They remain dump-version-sensitive:
`+0x0560` class hash, enum hash probed in `0x1DD0..0x1E50` / scan
`0x1D00..0x2800`, field stride `0x20`, base stride `0x10`, enum record `0x20`.
The dumper must keep the existing SEH guards and validators.

## networksystem.dll

Interface/string evidence:

- `FlattenedSerializersVersion001`
- `NetworkMessagesVersion001`
- `NetworkSystemVersion001`
- `SerializedEntitiesVersion001`
- `CSVCMsg_FlattenedSerializer`
- `ProtoFlattenedSerializerField_t`
- `CSVCMsg_ClassInfo`
- `svc_FlattenedSerializer`
- `MNetworkSerializer`, `MNetworkEncoder`, `MNetworkChangeCallback`,
  `MNetworkChangeTag`, `MNetworkBitCount`, `MNetworkUserGroup`,
  `MNetworkPriority`, `MNetworkOutOfPVSUpdates`, `MNetworkRemoveAll`
- `CFlattenedSerializer::GatherAllFieldOffsets_R`,
  `CFlattenedSerializer::ValidateSerializedEntity`,
  `CFlattenedSerializer::WriteFieldList`

The schema dump currently carries **zero** `MNetwork*` rows. The runtime
flattened-serializer tables are the authoritative source for wire field data;
this must be a separate collector/overlay, not inferred from schema metadata.

## localize.dll

- Exports `Localize_Create`, `Localize_EconProvider_Create`, `CreateInterface`.
- Interfaces/strings: `Localize_001`, `VStringTokenSystem001`,
  `#GameUI_Language_*`, `CLocalize::FindSafe`, `CLocalize::AddFile`,
  `CLocalize::ConstructString`.
- Current SDK localization is an offline English VPK snapshot. A runtime
  `Localize_001` binding can resolve the active language and richer tokens;
  keep the static table as fallback.

## resourcesystem.dll

- Interfaces: `ResourceSystem013`, `ResourceManifestRegistry001`,
  `ResourceHandleUtils001`, `GameResourceServiceClientV001`,
  `GameResourceServiceServerV001`.
- Exports `GetResourceManifestCount` / `GetResourceManifests`,
  `ExtractModuleMetadata`, `BinaryProperties_GetValue`.
- Useful for live resource manifests and validation; keep VPK parsing as the
  offline deterministic source.

## inputsystem.dll

- Interfaces/strings: `InputSystemVersion001`, `InputStackSystemVersion001`,
  `InputService_001`, `InputSystem`, `InputStackSystem`.
- Prefer interface acquisition over input RVA/pattern scanning.

## particles.dll

- Interfaces/strings: `ParticleSystemMgr003`, `ParticlesLib`,
  `IParticleSystemDefinition`, `CParticleCollection`.
- Prefer `ParticleSystemMgr003` where the current SDK uses patterns.

## panorama.dll

- Interfaces: `PanoramaUIEngine001`, `PanoramaUIClient001`,
  `PanoramaUIEngineInternal`, `PanoramaTextServices001`.
- Exports `CreatePanoramaUIEngineInternal`, `CreateInterface`.
- UI engine has `CUIEngine::RegisterEventHandler`, `RunScript`, `RunFrame`;
  these are candidates for robust Panorama integration.

## engine2.dll

- Interfaces/strings: `SchemaSystem_001`, `NetworkMessagesVersion001`,
  `VScript`, `VScriptDbg`, `CNetworkGameClient`, `CNetworkGameServer`.
- `VScript` / `VScriptDbg` are runtime scripting interfaces; `VScriptManager010`
  lives in `vscript.dll`.

## vscript.dll

- Interfaces/strings: `VScriptManager010`, `TestScriptMgr001`,
  `IScriptVM`, `CLuaVM`, Lua 5.1, `CLuaVM::HandleError`.
- Lua is currently codegen-only (`LuaGameDatabase`); runtime binding is a
  host-side experiment, not a plugin ABI.

## navsystem.dll

- Strings: `NavSystem`, `NavMesh`, `CNavMesh::GetGroundHeight`,
  `GetNearestNav`, `PathFind_NavAreaBuildPath`, `NavHull_t`.
- Interface name/version was not confirmed from the export table; do not
  assume a `NavSystem_001` string without a live probe.

## Rules derived

1. Acquire interfaces via `CreateInterface` with explicit version; never commit
   RVAs or vtable indices as permanent.
2. Verify vtable targets/prologues per build; fail loudly and fall back to the
   existing pattern scanners.
3. `InstallSchemaBindings` is registration, not enumeration.
4. Netprops come from `networksystem` flattened serializers, not schema
   metadata in this dump.
5. Runtime localization/resource/input/particle/panorama interfaces are
   optional overlays; offline VPK remains deterministic source of truth.

## D0 — independent schema ABI contracts (verified 2026-11-21)

- `CSchemaSystem` vtable (0x1800584B8): slot 13 = `sub_180011280`
  (`FindTypeScopeForModule`), slot 12 = `sub_180011350` (find-or-create).
  Both use `CUtlSymbolTable` at `this+0x1A8`; slot 13 falls back to the
  default scope via vtable+88.
- `CSchemaSystemTypeScope` vtable (0x180058610):
  - slot 2 = `sub_1800161C0` -> calls slot 25 with a name; wrapper for
    `FindDeclaredClass`.
  - slot 25 = `sub_1800102B0`: hashes the class name with MurmurHash2
    (seed `0xBAADFEED`, multiplier `1540483477`) and calls slot 24 with the
    hash. This is the class-name -> binding path.
  - slot 26 = `sub_1800103F0`: same name hashing, calls its slot target with a
    different map (enum path).
  - slot 27 = `sub_1800104D0`: lookup by integer id; calls slot 26 of the
    object at `+264` as fallback.
- Consequence: schema name lookup inside the engine is **MurmurHash2**, not
  FNV-1a. The SDK's FNV-1a IDs are our ABI, not the engine's internal hash.
  A dumper must not assume `FNV(name)` is the engine hash.
- `InstallSchemaBindings` remains a module-registration entry, not an
  enumerator (see above).

Remaining D0 work: verify `SchemaClassInfoData_t`, `SchemaClassFieldData_t`,
base/static/enum record offsets and `CUtlTSHash` layout by decompiling the
slot 24/25/26 consumers; then replace inherited dezlock offsets in the worker
with these contracts and add contract self-tests.
