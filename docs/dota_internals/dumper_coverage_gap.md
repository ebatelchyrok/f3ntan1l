# Dumper coverage audit - build 6989 / SR 11264029

Lane: `dumper-gap`. READ-ONLY audit of the Fentanyl dumper and of the host paths
that consume it. No repo code was changed by this pass.

Evidence labels: **[FACT]** = measured this pass from a file, a tool output or a
live dump; **[INFERRED]** = reasoned from code with no runtime check;
**[BLOCKED]** = no verifiable source in this checkout.

## 0. What "the dumper" means in this repo

Two independent producers exist and they must not be confused:

| producer | code | output | source of truth |
| --- | --- | --- | --- |
| live worker | `source2-dump/fenv-schema/worker/src/*`, injected into `dota2.exe` by `src/injector.cpp` | `fenv-ir.json` (226 MB live run) | engine memory walked at runtime |
| static PE dump | external `dezlock-dump` (not this repo's code) | `source2-dump/schema-dump/dota2/*.txt`, `_all-modules.json` (1.35 GB), `sdk/_all-vtables.hpp` | on-disk DLLs, no process |

`tools/fenv-codegen` prefers the live IR and falls back to the static dump or
committed headers (`tools/fenv-codegen/README.md` "Source precedence"). Many
"dumper gaps" below are already covered by the static dump or by the VPK data
path, so the report separates **live-only gaps** from **gaps that no source
covers**.

Live run facts, one run, `%TEMP%\fenv-ir.json` + `fenv-schema-worker.log`:

```
meta.mode=live modules=55 exports=0 interfaces=0
classes=15692 fields=40178 statics=0 enums=799 enumerators=11025
rtti_classes=57691 globals=17 netprops=485533 slots=0 convars=0
resources=0 gameevents_ex=0 huds=0 probes=6 wire=131
```

**[FACT]** Reconciliation of the briefing figure "interfaces 2158": no source in
this checkout supports it. `_all-modules.json` `interfaces` holds **133 names
across 32 modules**; the live IR holds **0**; the committed
`sdk/include/dota/generated/engine_interfaces.gen.hpp` holds **109**
`InterfaceDescriptor` rows, not 2158. Treat "2158" as unverified (it does not
match any count I measured).

### 0.1 Interpretation I had to choose (not stated by the requester)

Three readings were possible; these are the ones I committed to, so they can be
challenged cheaply:

1. **"The dumper" = the live `fenv-schema` worker**, not the external
   dezlock static dump and not `fenv-codegen`. Both siblings are described only
   where they mask a gap.
2. **"Useful for scripts" = gameplay automation/observation**, so priorities are
   ranked by *script class blocked* (P0), *feature family degraded* (P1),
   *data that another producer already owns* (P2) - not by data volume.
3. **"Callable entry points" were audited at the host API layer** (`DOTA_SDK_API_TABLE`
   implementations and the COFF capability gate), because that is the only
   surface a `fn::`/`dota::` script can actually call. Engine-internal calling
   conventions (e.g. whether slot 15 of `IDotaMapUtils` can be called safely)
   stay in `actuation_paths.md` and are not re-litigated here.

If the requester meant "what does the *static* dump miss" or "what do plugin
scripts lack at the SDK level", the P0/P1 tables still apply but the P2 section
would move to P0.

## 1. HAVE - what the live dumper actually captures

### 1.1 Schema (P0 read surface) - complete for declarations
- **[FACT]** 15 692 classes / 40 178 fields / 799 enums / 11 025 enumerators,
  per-module, with `FieldIR{offset,size,type,metadata}` and
  `ClassIR{parent,size,layout,bases,metadata}` (`include/fenv/ir.hpp:132-177`).
- **[FACT]** `statics=0`: `StaticFieldIR` is declared (`ir.hpp:156-163`) and
  serialized, but nothing populates it. Class static members are absent.
- **[FACT]** enum widths are carried (`EnumIR::size`), but the codegen README
  states fenv DumpIR v1 has no enum widths in practice
  (`tools/fenv-codegen/README.md:1078-1080`) - enum-typed fields stay
  `TypeKind::Unknown`. The IR field exists; this needs a live spot check before
  relying on it.
- Field offsets are runtime-resolved, never baked, which satisfies the project
  Zero-Hardcode invariant.

### 1.2 RTTI / vtables (P1 read surface) - identity only
- **[FACT]** 57 691 RTTI classes with `chain`, `vtable_rva`, `function_count`
  (`ir.hpp:181-188`). Enables hook targeting by class and slot count.
- **[FACT]** No per-slot data: `slots=0`. `SlotIR` (module/class/method/type/
  index/kind) exists (`ir.hpp:222-251`) and is serialized, but has no collector.
  So the live dump cannot name a virtual method or give slot N's address.
- **[FACT]** The static dump does have per-slot RVAs:
  `source2-dump/schema-dump/dota2/sdk/_all-vtables.hpp` (`idx_304 ... rva=0x...`).
  Names/signatures still absent in both.

### 1.3 Engine globals - 17 named singletons, verified
- **[FACT]** `globals=17`, `resolved=17`, `faults=0`
  (`fenv-schema-worker.log` "globals: done rows=17 specs=17 ..."). Each row
  carries module, RTTI class, parent, interface name, vtable slot count.
- **[FACT]** Coverage list: `SchemaSystem_001`, `VEngineCvar007`,
  `Localize_001`, `InputSystemVersion001`, `InputStackSystemVersion001`,
  `ParticleSystemMgr003`, `PanoramaUIEngine001`, `ResourceSystem013`,
  `FlattenedSerializersVersion001`, `NetworkSystemVersion001`,
  `NetworkMessagesVersion001`, `SerializedEntitiesVersion001`,
  `Source2EngineToClient001`, `GameResourceServiceClientV001`,
  `NetworkClientService_001`, `VScriptManager010`, `NavSystem001`.
- **[FACT]** The full globals registry used by the SDK comes from the **static**
  dump: `sdk/include/dota/generated/globals.gen.hpp` has **17 339**
  `GlobalKind::` rows. Live resolves 17 because only documented
  `CreateInterface` names are probed
  (`worker/src/globals_collector.cpp:39` `kDocumentedInterfaces`).

### 1.4 Netprops / flattened serializers - identity broad, wire shape partial
- **[FACT]** 485 533 field rows, 6 868 serializers, 6 768 page entries, 0 page
  errors, 0 cycles (`fenv-schema-worker.log`).
- **[FACT]** Degradation is large: `encoder_unavailable=470843`,
  `bitcount_unavailable=470843`, `user_group_missing=463327`. So only ~14 690 of
  485 533 rows carry an encoder/bit count. `encoder`/`bit_count`/`encode_flags`
  are present-but-zero for 97% of rows (`ir.hpp:190-220`).
- **[FACT]** The generated registry deliberately drops storage offsets
  (`tools/fenv-codegen/README.md` "Netprop registry emitter"), keeping identity
  + wire shape. With the 97% gap, identity is useful, wire shape mostly is not.

### 1.5 Protobuf / wire descriptors - captured, but under-consumed
- **[FACT]** 131 blobs, 891 834 bytes, 65 modules; `rejected=429480`
  (non-descriptor candidates), `duplicates=0`.
- **[FACT]** Parsed blob enums include `CLC_Messages`, `SVC_Messages`,
  `Bidirectional_Messages`, `SVC_Messages_LowFrequency` (netmessages.proto, 65
  messages); `EDotaClientMessages` (dota_clientmessages.proto, 119 messages);
  `EDotaUserMessages` + `EUserMessages`-adjacent enums (dota_usermessages.proto,
  175 messages); `EDOTAGCMsg` (dota_gcmessages_msgid.proto); `EBaseClientMessages`,
  `EClientUIEvent` (clientmessages.proto); `usercmd.proto` (5 messages).
  Measured by parsing `%TEMP%\fenv-wire\*.bin` with a minimal
  `FileDescriptorProto` reader.
- **[FACT]** The emitter keeps only three enums, with range pins: `SVC_Messages`
  40-42, `CLC_Messages` 20-37, `NET_Messages` 0-4
  (`tools/fenv-codegen/README.md:835-845`). `EDotaUserMessages` (175 messages),
  `EDotaClientMessages` (119), `EDOTAGCMsg` and `Bidirectional_Messages` are
  parsed by the worker and then discarded. This is a **cheap, additive**
  coverage win, not a capture gap.

### 1.6 Gameplay probes - 2 of 6 informative
- **[FACT]** `team_state ok observed=4`; `wire_descriptors ok observed=131`;
  `world_tree_state skip data-nonspectator-absent`;
  `order_queue blocked order-manager-root-unverified` (3 anchors resolved,
  RVAs 29 467 322 / 29 467 009 / 29 467 164 in client.dll, offset value 2464);
  `projectile_store blocked projectile-store-layout-unverified`;
  `nav_mesh_instance blocked cnavmesh-instance-unverified`.
- **[INFERRED]** A `blocked` probe still proves the pattern resolved; the row is
  usable as a hook anchor (it is how `fenv-ir.json` carries RVAs without baking
  them into headers).

### 1.7 Host read paths that are genuinely live
- **[FACT]** Entity/hero/creep/tower/ward/courier enumeration is populated from
  a real entity-system walk in `host/src/schema_bridge_world.cpp:942+`
  (`all_heroes.push_back`, ancestor-hash classification), so
  `World_Get*`/`Entity_Get*`/`NPC_Get*` reads are live, not mock.
- **[FACT]** Input read uses `GetAsyncKeyState` (`world_economy_trace.inl:583`),
  not the captured `CInputSystem`.
- **[FACT]** ConVar read is **not** live: `ConVar_GetFloat` returns the mock
  cache, else `dota_camera_distance` from the controller, else the caller's
  fallback; `GetVEngineCvar()` is called and its result discarded
  (`world_economy_trace.inl:668-690`). `kConVarSpecs` has 8 entries
  (`sdk/include/dota/types.hpp:1111-1121`).

## 2. MISSING - ranked, with the consuming path

### P0 - blocks a script class outright

| # | gap | evidence | consumer affected |
| --- | --- | --- | --- |
| P0-1 | **No live packet send/recv.** `Net_SendPacket`/`Net_SpoofRecvPacket` are empty bodies; `Net_InterceptPacket` only stores a callback, and no code ever invokes the stored list (only cleanup exists) | `host/src/detail/omni_pillars.inl:281-301`, cleanup `host/src/schema_bridge_tick.cpp:1057`; COFF gate nulls the whole `kCapNet` block at `host/src/coff_loader.cpp:816-831` | any "send order/chat/custom msg" or "observe traffic" plugin |
| P0-2 | **Current UserCmd is a host dummy.** `Net_GetCurrentUserCmd` returns `&host::g_Omni.current_cmd`, a zero-initialized struct never filled from the engine | `omni_pillars.inl:360-362`, struct at `schema_bridge_internal.hpp:417`; only other read is `cursor_world_pos` in `world_economy_trace.inl:551` | movement/aim/`usercmd` write plugins |
| P0-3 | **Live order emission absent.** `Order_Submit` publishes `OnPrepareUnitOrders`/`OnOrderIntercept`, then records only into the mock world; no call into the client order queue or CLC-350 flush. `Order_SetHumanizerMode` is an empty body too | `host/src/schema_bridge_abi_services.cpp:147-200` (tail is `if (g_Mock.enabled) recorded_orders.push_back`), `:202`; repo-wide grep finds no `OrderQueueAppend`/`ExecuteOrders`/`SendNetMsg` call site outside generated tables | every order/automation plugin |
| P0-4 | **Projectile observability is mock-only.** `Projectiles_GetLinear/GetTracking` index `g_Runtime` vectors that are only ever assigned from `g_Mock` | `host/src/schema_bridge_probe.cpp:1442-1443`; readers `world_economy_trace.inl:419-432` | dodge/aim-at-projectile, blink-dodge |
| P0-5 | **Netprops wire shape 97% unknown** (encoder/bit_count/user_group) | worker log counters above | any net-message decoder, serializer-driven state sync |

### P1 - degrades a whole feature family

| # | gap | evidence |
| --- | --- | --- |
| P1-1 | No ConVar enumeration at all: `convars=0`. Name/type/default/flags/help are unavailable; SDK hardcodes 8 names | IR count; `types.hpp:1111` |
| P1-2 | No GameEvent descriptors from the live dump: `gameevents_ex=0`. The IR struct exists and is serialized, but no collector runs | `ir_json.cpp` key `gameevents_ex`; `worker_entry.cpp` populates only schema/rtti/globals/netprops/probes/wire |
| P1-3 | No vtable slot surface: `slots=0`, so no method name, index mapping or per-slot address from the live path | `ir.hpp:222-251`; count |
| P1-4 | Class static fields: `statics=0` | count; `StaticFieldIR` unused |
| P1-5 | Interface enumeration: live IR `interfaces=0`; only 8 documented names are probed. The static dump lists 133 across 32 modules. The engine client/server factories are covered only through those names (`Source2EngineToClient001`, `GameResourceServiceClientV001`) | IR count; `globals_collector.cpp:39`; `_all-modules.json` |
| P1-6 | No navmesh data and no real ground query. Nav probe blocked; `Trace_GroundHeight` is a nearest-entity-z heuristic that returns `128.0f` on failure | probe row; `world_economy_trace.inl:955-993` |
| P1-7 | Entity lump / map payload undecoded: `maps/dota/entities/default_ents.vents_c` is probed but not parsed, so rune spawns, camp boxes, lane waypoints, objective spots are emitted as zero-sized tables | `tools/fenv-codegen/README.md` "Map-data emitter" |
| P1-8 | Panorama is status-only: 18 slots captured, no panel tree dump. Host `Panorama_IsPanelVisible` answers only `DotaHud` (+mock); `GetPanelRect` special-cases `Minimap`/`DotaHud`. No JS/layout surface | IR globals; `world_economy_trace.inl:921-940`; interface registry `Panorama` = `StatusOnly` |
| P1-9 | Sound events / sound system: no rows anywhere. Interface probes stop at name evidence; no event table, no soundevent names | `docs/dota_internals/contracts_coverage.md:11` |

What each P1 gap costs a script, concretely: P1-1 blocks any "read/override a
game setting by name" plugin beyond the 8 pinned names; P1-2 blocks event-driven
logic that must not poll (last-hit, kill credit, combat log) from the live path,
though the VPK fallback keeps the enums available; P1-3 blocks hooking a virtual
by name without the static `_all-vtables.hpp`; P1-4 blocks reading class-level
singletons through schema; P1-5 blocks using an interface that is not one of the
8 documented ones; P1-6 makes any ground-height/travel logic approximate; P1-7
keeps rune/camp/lane data empty; P1-8 limits UI automation to two panels; P1-9
blocks sound-triggered logic entirely.

### P2 - data-domain gaps that belong to another producer

These are missing from the dumper but **already covered** by `fenv-codegen`'s
VPK/Lua/static-dump inputs, so they are not blockers; they are listed so nobody
re-implements them in the worker:

- Items/abilities/heroes/units/talents/facets/recipes: VPK
  `scripts/npc/*.txt` + `AbilityValues`/`AbilitySpecial` + Lua dumps
  (`tools/fenv-codegen/README.md:294-428`). AbilitySpecial open keys beyond
  VData come from these scripts, not from memory.
- Game events + localization: `resource/game.gameevents` and
  `scripts/npc/*.txt` (`README.md:250-292`).
- Map ward spots: `scripts/ward_locations.txt` (100 rows).
- Resource layouts: `panorama/layout/*` (`resources=0` live, built from VPK).
- Script ids / VScript bindings: docs-backed identity only, explicitly no
  address claimed (`README.md:912-943`).
- Hero facets/talents and item/econ schema: VPK + Lua + wrapper snapshot.

### Extra P2 finding (capture is fine, filtering is wasteful)
- `EDotaUserMessages`, `EDotaClientMessages`, `EDOTAGCMsg`,
  `Bidirectional_Messages` blobs are captured and then dropped by the
  `wire_ids` emitter. Adding them widens message-id coverage with no new
  runtime probing.

## 3. Read vs manipulation - the honest split

"Observability" is in better shape than "actuation", but several read paths are
also mock-only. Measured status:

| capability | read | manipulation |
| --- | --- | --- |
| entities, heroes, units, buildings, wards, trees, runes, thinkers | **live** (entity-system walk) | model/glow writes partially live (`Scene_SetEntityGlow` writes real schema fields) |
| abilities/items/modifiers | live via schema fields | casts only through `Order_Submit`, which is **not wired** (P0-3) |
| orders | n/a | hook topics exist (`OnPrepareUnitOrders`, `OnOrderIntercept`); no engine enqueue (P0-3) |
| UserCmd | dummy struct (P0-2) | no write path |
| packets | intercept registry never dispatched (P0-1) | send/spoof are empty functions (P0-1) |
| CreateInterface / engine client / server | live through 8 documented names; 133 known statically | factory calls happen inside the host resolver; no plugin-facing "call any interface" API was found [INFERRED] |
| InputSystem | `GetAsyncKeyState` only; `CInputSystem` captured but unused | none |
| Panorama UI | 2 panels (`DotaHud`, `Minimap`), no layout tree | none (status-only interface) |
| ConVars | 8-name table + camera distance only | permission-gated overrides in mock cache, not engine |
| nav/ground | heuristic, failure sentinel `128.0f` | blockers are host-side obstacles, not engine navmesh |
| projectiles | mock-only (P0-4) | n/a |
| particles | `Particle_Create` exists in host services | no definitions list captured |

## 4. What to fix first (ordered, minimal scope)

1. **P0-1/P0-2/P0-3/P0-4**: either implement the live actuation path (net channel
   send, real UserCmd pointer, order queue append + CLC-350 flush, projectile
   post-decode hook) or make the API fail closed and document that these are
   headless-only. Today they silently no-op, which is worse than absent.
2. **P0-5**: close the encoder/bit-count probe gap in
   `NetpropsCollector`; 470 843 unknown rows is the difference between an
   identity registry and a wire decoder.
3. **P1-2**: add a `GameEventExIR` collector (VPK fallback already exists, so
   this is parity, not a blocker).
4. **P1-1**: add a ConVar enumeration off `VEngineCvar007` (slot 0 `FindVar`
   plus the convar linked list) and emit name/type/default/flags.
5. **P1-3**: populate `SlotIR` (name + index + class) from the static
   `_all-vtables.hpp`/RTTI pair; no address needed in the header.
6. **P1-6/P1-7**: keep the heuristic but rename it honestly; decode
   `default_ents.vents_c` only after the payload format is verified.
7. **P2**: extend `wire_ids` to `EDotaUserMessages`/`EDotaClientMessages`/
   `EDOTAGCMsg`/`Bidirectional_Messages`.

## 5. UNRESOLVED / needs a fresh check

- **[BLOCKED]** "interfaces 2158" - not reproducible from any artifact here
  (measured 0 live, 133 static, 109 committed). Needs the source of that number
  before it is quoted again.
- **[BLOCKED]** `EnumIR::size` actual non-zero rate in the live run; the struct
  carries it, the codegen README says v1 has no widths. One IR query settles it.
- **[BLOCKED]** Whether `Net_Messages` 0-4 pins are complete: the blob parser
  found `Bidirectional_Messages` but no `NET_Messages` enum in
  `netmessages.proto`; the pinned range may come from a different descriptor.
- **[INFERRED]** Interface count difference 133 (dump) vs 109 (header) is a
  filtering/curation step in `gen_domain_sdk.py`, not a capture difference; not
  verified line by line.
- **[INFERRED]** `Order_Submit`'s `OnPrepareUnitOrders` publish is the same topic
  name as the script hook, so a script callback and the host pipeline share one
  bus; whether the publish happens on the game thread for every order path was
  not verified.

## 6. Paths used

```
source2-dump/fenv-schema/include/fenv/ir.hpp
source2-dump/fenv-schema/src/{ir_json.cpp,injector.cpp,main.cpp}
source2-dump/fenv-schema/worker/src/{worker_entry.cpp,globals_collector.cpp,game_probes.cpp,probe_patterns.hpp}
source2-dump/schema-dump/dota2/{_all-modules.json,_all-vtables.hpp,sdk/,internal-sdk/}
source2-dump/patterns.json
tools/fenv-codegen/README.md + src/*.cpp
host/src/detail/{omni_pillars.inl,world_economy_trace.inl}
host/src/{schema_bridge_abi_services.cpp,schema_bridge_world.cpp,schema_bridge_tick.cpp,coff_loader.cpp}
sdk/include/dota/{types.hpp,net.hpp,engine_io.hpp,generated/*}
docs/dota_internals/{actuation_paths.md,contracts_coverage.md}
%TEMP%/fenv-ir.json, %TEMP%/fenv-schema-worker.log, %TEMP%/fenv-wire/*.bin
```
