# Interface registry -- module, version, callability, vtable shape

Status: **derived from committed artifacts only**. No IDA session was run to write this
document. Every claim carries an evidence tag and a `file:line` citation into
`docs/ida_raw/*` (raw IDA exports, evidence tier **E1**), `docs/ida_findings.md`
(lead-session IDA notes, tier **E2**), or project source (tier **E3**).

Build referenced by all E1/E2 evidence: local Steam Dota 2 install, 2026-11-21, image base
`0x180000000` (`docs/ida_raw/README.md:5-7`, `docs/ida_findings.md:5-7`).

## 0. Vocabulary (do not blur these)

| Term | Meaning |
|---|---|
| **Callable** | A committed call site exists in this repo **and** the vtable slot index plus argument order are confirmed by pseudocode in a committed artifact. Calling it is a supported action with a known ABI for the documented build. |
| **Status-only** | The resolver may hand out a pointer, but no slot index, argument order or object layout is verified anywhere in the repo. Calling any slot would be a guess. |
| **Attribution** | Which module's `InterfaceReg` chain owns the name. A name string inside a DLL does **not** prove ownership -- see 1.3. |
| Evidence | `E1` raw artifact, `E2` lead IDA notes, `E3` project source/tests, `E4` inference (explicitly labelled). |
| Verdict | `VERIFIED` / `INFERRED` / `UNRESOLVED`. |

## 1. Acquisition mechanism (verified)

### 1.1 `CreateInterface` is a per-module `InterfaceReg` walk

`schemasystem.dll!CreateInterface` (`0x180037490`) walks a singly linked list headed at
`qword_180071F30`, compares the requested name against `node+8`, and on a match calls the
factory at `node+0` with **no arguments** and clears `*error_out`; on exhaustion it sets
`*error_out = 1` and returns 0.
Evidence: `docs/ida_raw/schemasystem_functions.txt:39776-39818`; export address
`docs/ida_raw/schemasystem_exports.txt:2`.

Node layout `{ +0x00 factory, +0x08 name, +0x10 next }` is confirmed independently by the
networksystem registration thunk, which writes exactly those three fields and re-links the
head: `docs/ida_raw/networksystem_selected.txt:1-8`.

Consequences that constrain every design decision below:

1. The factory takes **no arguments** and returns a pre-allocated singleton, so repeated
   `CreateInterface` calls for the same name return the same pointer (`E1`; `E3`
   `source2-dump/dezlock-dump/src/interface-scanner.cpp:198-199` makes the same statement).
2. The chain is **per module**. `CreateInterface` in module A cannot answer for an
   interface registered in module B. The module argument in the resolver spec table is
   therefore load-bearing, not cosmetic (`E3` `host/src/engine_bridge.cpp:38-67`).
3. Failure is reported out-of-band (`*error_out`), so a null return with `*error_out == 0`
   never happens in this code shape -- but the resolver does not trust that and treats null
   as `NotFound` (`E3` `host/src/engine_bridge.cpp:333-336`).

### 1.2 `InstallSchemaBindings` is a registration entry point that can be fatal

`schemasystem.dll!InstallSchemaBindings` (`0x180038d10`) accepts only `SchemaSystem_001`
(`strcmp` guard), runs **once** (guard byte `byte_180071F88`), stores the schema system,
then enters `sub_180038B90`: it walks a callback chain at `qword_180071F80` for indices
`0..3`, retrying up to 999 times per index, and calls `Plat_FatalError` if a round never
succeeds; finally it calls `*(schema_system + 224)` -- **vtable slot 28** -- with a
registration object.
Evidence: `docs/ida_raw/schemasystem_functions.txt:41062-41074` and `:40972-41059`
(slot 28 read at line 41056, `Plat_FatalError` at 41049).

Engineering rule: never call it. It can terminate the process by design. This corroborates
`docs/ida_findings.md:41-54` and `source2-dump/fenv-schema/worker/README.md:38-39`.

### 1.3 A name string is not a registration

`schemasystem.dll` alone carries an ordered block of ~90 interface names
(`docs/ida_raw/schemasystem_strings.txt:133-246`, e.g. `VAsyncFileSystem2_001` at 139,
`NetworkClientService_001` at 215, `GameResourceServiceClientV001` at 229,
`Source2EngineToClient001` at 231, `NavSystem001` at 243) and `networksystem.dll` carries a
similar block (`docs/ida_raw/networksystem_strings.txt:1004-1109`). The blocks are grouped
in a plausible per-module order (`E4` inference), but grouping is not a registration record.
The project's own offline prober states the same limitation explicitly: interface names are
harvested from exports *and embedded strings*
(`source2-dump/fenv-schema/src/module_probe.hpp:8-15`,
`source2-dump/fenv-schema/README.md:85-87`), and its self-test only asserts
"schemasystem.dll **declares** InputSystemVersion001"
(`source2-dump/fenv-schema/src/main.cpp:564`).

Therefore, "name present in DLL X implies `X!CreateInterface(name)` answers" is
`UNRESOLVED` unless an `InterfaceReg` initializer is in the artifacts. The only such
initializer in the committed set is `FlattenedSerializersVersion001` in networksystem
(`docs/ida_raw/networksystem_selected.txt:1-8`).

### 1.4 What the host resolver actually guarantees

`EngineInterfaces` resolves lazily, validates, caches, and **never calls a vtable method**
(`E3` `host/include/engine_bridge.hpp:12-18`). Validation per successful candidate: pointer
inside the owning module image, vtable pointer inside the module, `slot0` executable
(`host/src/engine_bridge.cpp:337-352`, probe at `:275-286`, Win32 range check at `:105-135`).

That is a **memory-safety** check, not a layout check: it proves the pointer is a real C++
object in the right module, not that slot *n* is the function you want. `Status::Resolved`
must therefore be read as "object exists", never as "ABI confirmed". Failure taxonomy and
retry behaviour: `host/include/engine_bridge.hpp:34-45`,
`host/src/engine_bridge.cpp:71` (600-tick backoff), tests
`tests/fentanyl_sdk_tests.cpp:8613-8693`.

Public surface: `FentanylEngineInterface*` exports (`host/include/host_core.hpp:508-534`,
`host/src/dllmain.cpp:120-201`). It is host-internal, not a `CoreApiTable` entry, and does
not bump `kCurrentApiVersion` (`host/include/host_core.hpp:509-510`).

## 2. Registry

`Id` is the FNV-1a `dota::InterfaceId` (`sdk/include/dota/generated/domain_ids.gen.hpp`).
`Spec?` marks membership in the P0 resolver table (`host/src/engine_bridge.cpp:38-67`). All
109 interface descriptors and 20 global descriptors live in
`sdk/include/dota/generated/engine_interfaces.gen.hpp:31-231`.

### 2.1 P0 resolver table (7 specs)

| Module | Interface | Id | Spec? | Observed source | Acquisition | Callability | Required vtable shape | Fallback |
|---|---|---|---|---|---|---|---|---|
| `schemasystem.dll` | `SchemaSystem_001` | `0x357ECC42` | yes, probe | `schemasystem_strings.txt:690`; `CreateInterface` body `schemasystem_functions.txt:39776`; vtable `0x1800584B8` `ida_findings.md:65,198-204` | **VERIFIED** (E1 body + E2 vtable) | **Callable** -- slots 12, 13; scope/type sub-objects (sec. 3) | >=29 slots; slot 28 proven used (`functions.txt:41056`); 12/13 confirmed (`:9211-9255`, `:9172-9209`) | static generated offsets + `dw*` patterns (`third_party/internal-sdk/_patterns.hpp:156-170`); dynamic path is an overlay |
| `tier0.dll` | `VEngineCvar007` | `0xFC58A293` | yes, probe | name only: `schemasystem_strings.txt:134`, `networksystem_strings.txt:1004`; descriptor `engine_interfaces.gen.hpp:180` | **UNRESOLVED** -- `tier0.dll` absent from the checked-module list (`ida_findings.md:17-19`); no `InterfaceReg` initializer in artifacts | **Status-only** | unknown; none mapped | `dwBuildNumber`-class globals + pattern scan; no cvar interface in use today |
| `engine2.dll` | `Source2EngineToClient001` | `0x548C0870` | yes, probe | name string `schemasystem_strings.txt:231`; descriptor `engine_interfaces.gen.hpp:72`; module export presence `ida_findings.md:9-19` | **INFERRED** -- module is checked for `CreateInterface`; per-name registration not in artifacts | **Status-only** | unknown; none mapped | none needed (no consumer) |
| `engine2.dll` | `GameResourceServiceClientV001` | `0xD9B574EB` | yes, probe | descriptor `engine_interfaces.gen.hpp:56`; string `schemasystem_strings.txt:229`; dumper RVA note `engine_bridge.cpp:26-29` | **INFERRED** (attribution conflict: sec. 5.1) | **Status-only** | unknown; none mapped | VPK parsing stays authoritative |
| `localize.dll` | `Localize_001` | `0x696D8A76` | yes, probe | `ida_findings.md:125-133`; `engine_interfaces.gen.hpp:105`; module-local name asserted by self-test `fenv-schema/src/main.cpp:562-563` | **INFERRED** (module-local string + `Localize_Create` export) | **Status-only** | unknown; none mapped | offline English VPK table (`ida_findings.md:131-133`) |
| `inputsystem.dll` | `InputSystemVersion001` | `0x7187E259` | yes, probe | `ida_findings.md:145-149`; descriptor `engine_interfaces.gen.hpp:102` | **INFERRED** | **Status-only** | unknown; none mapped | existing input RVA/pattern path (`ida_findings.md:149`) |
| `engine2.dll` | `NetworkClientService_001` | `0xE9C9DA1C` | yes, probe | descriptor `engine_interfaces.gen.hpp:64`; string `schemasystem_strings.txt:215` | **INFERRED** -- not named in the engine2 section of `ida_findings.md:165-170` | **Status-only** | unknown; none mapped | none |

### 2.2 Catalogued but outside the resolver (documented, not callable)

| Module | Interface | Id | Observed source | Callability |
|---|---|---|---|---|
| `networksystem.dll` | `NetworkSystemVersion001` | `0x38899019` | string `networksystem_strings.txt:4329`; descriptor `:123` | Status-only |
| `networksystem.dll` | `NetworkMessagesVersion001` | `0x391CA2F0` | string `networksystem_strings.txt:4074`; descriptor `:122` | Status-only |
| `networksystem.dll` | `FlattenedSerializersVersion001` | `0xBBE137C4` | **registration verified**: `networksystem_selected.txt:1-8` (factory `sub_1800A8490`) | Status-only (registration known, vtable unknown) |
| `networksystem.dll` | `SerializedEntitiesVersion001` | `0x57289315` | string `networksystem_strings.txt:4459`; descriptor `:124` | Status-only |
| `particles.dll` | `ParticleSystemMgr003` | `0x378D04FF` | `ida_findings.md:151-155`; descriptor `:133` | Status-only |
| `panorama.dll` | `PanoramaUIEngine001` | `0x51B78721` | `ida_findings.md:157-163`; descriptor `:127` | Status-only |
| `resourcesystem.dll` | `ResourceSystem013` | `0x733C885A` | `ida_findings.md:135-143`; descriptor `:144` | Status-only |
| `vscript.dll` | `VScriptManager010` | `0x157441B6` | `ida_findings.md:172-177`; descriptor `:194` | Status-only |
| `navsystem.dll` | `NavSystem001` | `0xDD1A02FB` | descriptor `:118`; **conflict** with `ida_findings.md:179-184` (sec. 5.2) | Status-only, unattributed |

Netprop note: the netprop wire data lives in the networksystem flattened-serializer tables,
not in schema metadata; the current schema dump carries zero `MNetwork*` rows
(`ida_findings.md:121-123`, `source2-dump/fenv-schema/README.md:80`). RTTI names for the
four network interfaces exist in the binary
(`networksystem_strings.txt:5569,5599,5604,5616`: `.?AVIFlattenedSerializers@@`,
`.?AVINetworkMessages@@`, `.?AVINetworkSystem@@`, `.?AVISerializedEntities@@`), which means
their vtables are RTTI-locatable -- the cheapest route to a shape for them, not yet done.

## 3. Callable now: the SchemaSystem family

Only this family clears the bar. Everything is anchored on `schemasystem.dll`, the one module
with raw pseudocode artifacts.

### 3.1 `SchemaSystem_001`

Acquisition (both paths are the same call):

- production resolver: `host/src/engine_bridge.cpp:39-42` -> `CreateInterface("SchemaSystem_001")`
- working code path: `third_party/internal-sdk/schema_runtime.hpp:18-33`
- consumer of the working path: `host/src/schema_bridge.cpp:2108-2433` (offset resolution)

| Slot | Byte offset | Signature (verified) | Semantics | Evidence |
|---:|---:|---|---|---|
| 13 | `+0x68` | `void*(__fastcall)(this, const char* name, void** out_suffix)` | non-allocating lookup; `strchr(name,'!')` splits `Module!Suffix`, writes suffix ptr to `*out_suffix` only when non-null; symbol table at `this+0x1A8` | `schemasystem_functions.txt:9172-9209` |
| 12 | `+0x60` | same | find-or-**create**: allocates `13888` (`0x3640`) bytes via `g_pMemAlloc` slot 1, runs ctor `sub_180011860(obj, name, &qword_180072FD0)`, inserts into the symbol table | `schemasystem_functions.txt:9211-9255` |
| 11 | `+0x58` | `void*(__fastcall)(this)` | default-scope getter, used as slot 13's miss path | `schemasystem_functions.txt:9206`, `:9292` |
| 28 | `+0xE0` | `void(__fastcall)(this, void* registration)` | registration push during `InstallSchemaBindings` | `schemasystem_functions.txt:41056-41058` |

Call-shape corroboration from a second, engine-internal call site:
`sub_180011480` at `schemasystem_functions.txt:9272-9296` splits `Module!Class`, calls slot 13
with `(this, module_part, 0)`, then calls **slot 2** on the returned scope with
`(scope, &out, class_part)`; on the no-`!` path it calls slot 11 and then slot 2 the same
way. Both the slot order and the argument order used in `schema_runtime.hpp:37-55` are
confirmed by engine code, not merely by our own convention.

Hazards, all verified:

1. Slot 13 does not signal "module not found" by returning null. On a symbol-table miss it
   returns whatever slot 11 returns (`schemasystem_functions.txt:9205-9208`). Whether slot 11
   yields a live default scope or null is **UNRESOLVED** (slot 11's target is not in the
   artifacts). Consequence: a non-null scope does **not** prove the module name was known.
   Treat a scope as valid only after a class lookup inside it succeeds.
2. Slot 12 mutates engine state, allocates a persistent 13.8 KB object and inserts a symbol.
   Use slot 13 for lookups. The dispatcher `sub_180011440`
   (`schemasystem_functions.txt:9257-9264`) selects 12 vs 13 from a mode byte, which shows
   they are a matched pair -- never interchangeable.
3. Slot 28 is reachable only through the fatal `InstallSchemaBindings` path; do not call.

### 3.2 `CSchemaSystemTypeScope` (returned object, vtable `0x180058610`)

| Slot | Byte offset | Signature (verified) | Semantics | Evidence |
|---:|---:|---|---|---|
| 2 | `+0x10` | `void*(__fastcall)(this, void** out, const char* name)` | writes result to `*out` (or 0 on miss) and returns `out`; forwards to slot 25 with the same name | `schemasystem_functions.txt:12653-12664` |
| 3 | `+0x18` | `void*(__fastcall)(this, void** out, third arg)` | same out-param wrapper, forwards to slot 27 | `schemasystem_functions.txt:12666-12677` |
| 25 | `+0xC8` | `void*(this, const char* name)` | MurmurHash2 (seed `0xBAADFEED`, multiplier `1540483477`) name -> binding | `ida_findings.md:206-209` |
| 27 | `+0xD8` | `void*(this, int32 id)` | integer-id lookup, falls back to slot 26 of `this+264` | `ida_findings.md:210-213` |

Object facts: module-name buffer at `+0x08`, class `CUtlTSHash` at `+0x0560`
(`source2-dump/fenv-schema/worker/README.md:48-51`); allocation size `0x3640`
(`schemasystem_functions.txt:9248`) is consistent with that layout.

Hazard: slot 2 writes through `out` unconditionally (`*out = 0` on miss). Pass a writable
`void*` and check the written value, not the return.

### 3.3 `CSchemaType` (field width)

Slot 3 = `GetSizes(this, &size, &unknown)` (`fenv-schema/worker/README.md:36`,
`fenv-schema/worker/src/schema_walker.cpp:128`,
`dezlock-dump/docs/how-source2-schema-system-works.md:150`). Callable, but it is reached
through a class-info field record, so it is only usable once the class layout is validated.

### 3.4 Class record layout -- the real risk surface

`SchemaClassInfoData_t` differs per class between two layouts, detected by probing the
duplicate name pointer at `+0x18`:

| Member | Legacy | Current |
|---|---:|---:|
| field count | `0x1C` | `0x24` |
| static field count | `0x1E` | absent |
| metadata count | `0x22` | `0x26` |
| base count | `0x23` | `0x29` |
| fields ptr | `0x28` | `0x30` |
| bases ptr | `0x38` | `0x38` |
| metadata ptr | `0x48` | `0x48` |

Source: `source2-dump/fenv-schema/worker/README.md:67-83`. Two independent consumer
implementations agree: `third_party/internal-sdk/schema_runtime.hpp:115-127` and
`host/src/schema_bridge.cpp:1583-1614`. Strides: field `0x20`, base `0x10`, enumerator
`0x20`. This is a probed contract, and the probe (`alt_name == class_name`) is the only thing
standing between a build change and garbage offsets -- keep it.

## 4. What needs more IDA method mapping

Ordered by what unblocks the most. Each row names the artifact that is missing; none of these
questions can be answered from the committed files.

| # | Target | Known anchor | Question to answer | Why it matters |
|---:|---|---|---|---|
| 1 | `CSchemaSystem` slot 11 | vtable `0x1800584B8`, used at `functions.txt:9206,9292` | Does the default-scope getter return null or a shared scope? | Decides whether slot 13's null contract is sound (sec. 3.1 hazard 1) |
| 2 | `tier0.dll` exports | none | Does `tier0.dll` export `CreateInterface`? Dump its export table. | `VEngineCvar007` is the only P0 spec whose module is absent from the verified export list (`ida_findings.md:17-19`) |
| 3 | networksystem vtables | RTTI `.?AVIFlattenedSerializers@@` etc., `networksystem_strings.txt:5569,5599,5604,5616` | Slot count and slot 0..N semantics of each interface | Prerequisite for any netprop overlay; registration is already proven for `FlattenedSerializersVersion001` |
| 4 | `networksystem!CreateInterface` | export `0x1801c9320`, `networksystem_exports.txt:2` | Body shape (expected identical to `schemasystem!CreateInterface`) | Confirms the per-module chain assumption on a second module (currently `E4`) |
| 5 | `engine2!CreateInterface` | export presence per `ida_findings.md:17`; no raw export table | Export table + chain body | Four of seven P0 specs land here; attribution for two of them is `INFERRED` only |
| 6 | `ISchemaSystem` slots 25/26/27 | `functions.txt:8295` (`sub_1800102B0`) and neighbours | Exact return semantics (binding object vs index) and the slot-24 consumer | Needed before exposing class/enum enumeration beyond name lookup |
| 7 | `SchemaEnumInfoData_t` | none | Metadata pointer; enumerator record stride | `EnumIR::metadata` is deliberately empty today (`worker/README.md:115-116`) |
| 8 | `navsystem.dll` registration | none | Is `NavSystem001` registered there? | Resolves the open conflict in sec. 5.2 |
| 9 | `localize.dll`, `inputsystem.dll` chains | exports only | Per-name registration + vtable slots | Would promote two `INFERRED` rows to verified |

Rows 1-3 change a shipping decision. Rows 4-9 are completeness work.

## 5. Conflicts and mis-attributions found

### 5.1 `GameResourceServiceClientV001` module

- `docs/ida_findings.md:135-143` lists it among `resourcesystem.dll` interfaces (string
  evidence only).
- `host/src/engine_bridge.cpp:26-29` deliberately resolves it against `engine2.dll`,
  justified by a dumper RVA `0x61D6D0` **in engine2.dll**. That RVA is in no committed
  artifact and cannot be checked here.
- Corroborating (`E4`) evidence: the ordered name block in `schemasystem.dll` places it at
  `0x18004d0a0`, between `ClientServerSharedHandleSystem001` and
  `Source2EngineToClient001`/`Server` -- an engine2-looking group -- while the
  resourcesystem-looking group (`ResourceSystem013`, `ResourceManifestRegistry001`,
  `ResourceHandleUtils001`, `ResourceCompilerSystem001`,
  `schemasystem_strings.txt:140-143`) does **not** contain it.
- Verdict: the resolver's choice is correct *if* the engine2 attribution holds; the
  attribution is `INFERRED`, not `VERIFIED`. Failure is contained (`NotFound`, retried,
  never fatal), so the risk is a silent no-op rather than a crash.

### 5.2 `NavSystem001`

`engine_interfaces.gen.hpp:118` declares `navsystem_dll_NavSystem001`, but
`docs/ida_findings.md:179-184` explicitly says the name/version was not confirmed from the
export table and must not be assumed. The string does exist in the install
(`schemasystem_strings.txt:243`, `networksystem_strings.txt:1109`), but only inside foreign
modules' name blocks -- which by sec. 1.3 proves nothing about ownership. Verdict:
`UNRESOLVED`; treat the descriptor as a hypothesis until probed. It is outside the P0 table,
so nothing calls it today.

### 5.3 `InstallSchemaBindings` description

`docs/ida_findings.md:43-54` is accurate but omits two safety-relevant facts: the one-shot
guard byte, and `Plat_FatalError` on registration failure
(`schemasystem_functions.txt:41026-41050`). Its claim that the function "calls `ISchemaSystem`
vtable slot `[28]`" is confirmed at byte level: `*(a1 + 224)`
(`schemasystem_functions.txt:41056`).

### 5.4 `CreateInterface` export universality

`host/include/engine_bridge.hpp:5` states "Every engine module exports `CreateInterface`".
The verified module list is ten DLLs (`ida_findings.md:17-19`) and does **not** include
`tier0.dll`. The claim should read "the checked modules". See sec. 4 row 2.

## 6. Fallback matrix

| Need | Primary | Fallback | State today |
|---|---|---|---|
| Schema class/field offsets | `SchemaSystem_001` slot 13 -> scope slot 2 -> probed class layout | compile-time generated offsets + `dwEntityList` / `dwGameEntitySystem` pattern scan (`third_party/internal-sdk/_patterns.hpp:156-170`), per-field fallbacks in `schema_bridge.cpp:3732-3744` | primary in production, with SEH + validators (`schema_runtime.hpp:37-68`) |
| Type scope discovery | slot 13 (non-allocating) | slot 12 only when creation is intended -- never as a retry for 13 | slot 13 only |
| Entity list / locals | schema-resolved offsets | `dw*` pattern globals (`engine_interfaces.gen.hpp:201-231`) | both present |
| Netprops | networksystem flattened serializers | none -- schema dump has zero `MNetwork*` rows (`ida_findings.md:121-123`) | UNRESOLVED, no collector |
| Localization | `Localize_001` | offline English VPK snapshot (`ida_findings.md:131-133`) | static table is authoritative |
| Resources | `ResourceSystem013` / manifests | direct VPK parsing (`ida_findings.md:141-143`) | VPK authoritative |
| Input / particles / panorama / vscript | interface | existing pattern scanners (`ida_findings.md:149,155,162-163,176-177`) | patterns in use |
| Any P0 interface | `CreateInterface` + validated pointer | status report only (`Status`, retry after 600 ticks) | resolver is diagnostic, not load-bearing |

## 7. Re-verification checklist (per engine build)

1. `schemasystem!CreateInterface` still matches the name at `node+8` and calls `node+0` with
   no arguments (`functions.txt:39776`).
2. Vtable `0x1800584B8` slot 13 -> `sub_180011280`-shaped body: `strchr(name,'!')`, symbol
   table at `this+0x1A8`, null third argument tolerated.
3. Vtable `0x180058610` slot 2 -> out-param wrapper forwarding to slot 25 via `+0xC8`.
4. Class-layout probe at `+0x18` still distinguishes legacy vs current.
5. Allocation size `0x3640` still matches the scope ctor (cheap sanity bound for `+0x560`).
6. If any of the above changes: fail loudly, keep the static offset path, do not guess a new
   slot index (`ida_findings.md:88-91,186-196`).

## 8. Source index

- `docs/ida_raw/schemasystem_exports.txt` -- 7 exports incl. `CreateInterface` `0x180037490`,
  `InstallSchemaBindings` `0x180038d10`.
- `docs/ida_raw/schemasystem_functions.txt` -- 1089 Hex-Rays bodies; cited ranges:
  `39776-39818` (`CreateInterface`), `40972-41059` (`InstallSchemaBindings` helper),
  `41062-41074` (`InstallSchemaBindings`), `9172-9209` (slot 13), `9211-9255` (slot 12),
  `9257-9264` (12/13 dispatcher), `9272-9296` (`Module!Class` -> slots 13/11 then 2),
  `12653-12664` (scope slot 2), `12666-12677` (scope slot 3), `8295` (slot 25).
- `docs/ida_raw/schemasystem_strings.txt` -- `SchemaSystem_001` at 690; interface-name block
  at 133-246; `InstallSchemaBindings` at 736.
- `docs/ida_raw/networksystem_exports.txt` -- `CreateInterface` `0x1801c9320`.
- `docs/ida_raw/networksystem_selected.txt` -- `InterfaceReg` initializer at 1-8.
- `docs/ida_raw/networksystem_strings.txt` -- four interface names at 3701/4074/4329/4459;
  RTTI names at 5569/5599/5604/5616.
- `docs/ida_findings.md` -- vtable/slot contract, module export list, interface catalogues.
- `source2-dump/fenv-schema/worker/README.md` -- acquisition contract, layout facts, gaps.
- `source2-dump/fenv-schema/README.md` -- live worker steps, IR collections, netprop status.
- `third_party/internal-sdk/schema_runtime.hpp` -- the in-tree callable implementation.
- `host/include/engine_bridge.hpp`, `host/src/engine_bridge.cpp` -- resolver, statuses,
  validation, backoff.
- `host/include/host_core.hpp:508-534`, `host/src/dllmain.cpp:120-201` -- public exports.
- `tests/fentanyl_sdk_tests.cpp:8479-8693` -- spec-table and failure-status contract.
- `sdk/include/dota/generated/engine_interfaces.gen.hpp` -- 109 interface descriptors,
  20 globals.



