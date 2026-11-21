# Gameplay P0 core contract - order / projectile / economy / census (client.dll + server.dll)

Status: **binary contract for the current build** (Steam `dota 2 beta`, `game\dota\bin\win64`), not a permanent ABI.
All addresses are **module-relative RVAs**; image base `0x180000000` (VA = base + RVA).

Evidence tiers: **VERIFIED** = observed in IDA (bytes/disassembly/pseudocode/xref);
**INFERRED** = follows from observed code but not proven by a second path;
**UNRESOLVED** = not established, with a concrete next experiment.

Method: IDA MCP session opened both DLLs headless (`idalib`, no GUI).
No `DATABASE_MEMORY` failure occurred; stale `client.dll.id0/.id1/.id2/.nam/.til` files exist
next to the DLL but did not block opening.
DB instance ids: server.dll = `73e5b870d884`, client.dll = `13b35e032661`.

## 0. Build identity

| Module | Size (bytes) | Notes |
|---|---|---|
| `client.dll` | `109381784` | matches `entity_system.md` (MD5 `5b600a79...`, 2026-11-21 build) |
| `server.dll` | `90155672` | same Steam install, `game\dota\bin\win64` |

Cross-check that this client.dll is the same build as `entity_system.md` (**VERIFIED**):
`sub_181C191E0` resolves entity handles via chunk-table pointer at VA `0x186026790`
and stride `112 (0x70)` with `>> 9 / & 0x1FF` masking, i.e. RVA `0x6026790`, stride `0x70`,
exactly the `CEntityIdentity` table contract (`entity_system.md` 2.1).
`qword_1863C82A8` maps to RVA `0x63C82A8`, the documented cached `CGameEntitySystem*`.

## 1. Order submission / queue (P0-1)

### 1.1 `PrepareUnitOrders` is a client VScript binding, not a native export

| Fact | Status |
|---|---|
| `PrepareUnitOrders` string at client VA `0x184BA3240` (1 hit in 171658 strings) | **VERIFIED** |
| Referenced from 3 sites in 2 functions: `0x181F19106` (in `sub_181F142C0`) and `0x181FCE6E5/0x181FCE709` (in `sub_181FCD8B0`) | **VERIFIED** |
| Both referencing functions are VScript-binding tables (`GetConvarInt`, `GetConvarFloat`, `GetMapInfo`, `PrepareUnitOrders`, `DropItemAtCursor` in sequence); help text at `0x181F19106` reads `Orders from the local player - takes a ...` | **VERIFIED** |
| Implementation bound to the name is `sub_181FF9530` (`lea rax, sub_181FF9530` + `lea rdx, aPrepareunitord` at `0x181FCE6F2`) | **VERIFIED** |
| No `PrepareUnitOrders` / `OnPrepareUnitOrders` string anywhere in server.dll | **VERIFIED** |

### 1.2 `sub_181FF9530` - V8 order-argument unpacker (client `0x181FF9530-0x181FF9C9F`, 342 pseudocode lines)

Reads fields from one JS object argument (all `v8::String::NewFromUtf8` + `Object::Get`):

| JS field | Local | Semantics |
|---|---|---|
| `OrderType` | `v126` | `DOTA_UNIT_ORDER_*` enum |
| `TargetIndex` | `v21` | entindex; if `OrderType == 7` resolved via `sub_181C79E30` (tree-target path) |
| `Position` | `v119/v120` via `sub_18341D680` | target position vector |
| `AbilityIndex` | `v49` | ability entindex |
| `OrderIssuer` | `v125` | issuer player/controller id |
| `UnitIndex` | `v74` | unit entity via `sub_18198DED0`, gated on `byte+1488 == 3` |
| `Queue` (bool) | `v5 = 2` when true | queue flag |
| `QueueBehavior` (number) | `v5` (overrides `Queue`) | queue behavior |
| `ShowEffects` | `v105` (default 1) | order effects flag |

Tail call: `sub_181C191E0(v123, orderType, target, &pos, ability, issuer, unit, queue, showFx)`.

### 1.3 `sub_181C191E0` - order queue builder (client `0x181C191E0-0x181C1A6A7`, 1132 lines)

| Fact | Status |
|---|---|
| First calls order-manager veto hook: `v8 = sub_18161CC20(qword_1863E30A8)`; if `(*v8+1832)(v8)` then `(*v8+1840)(v8, &orderType, &target, ...)` and **returns 0 when it returns false** | **INFERRED** veto-hook (`OnPrepareUnitOrders`-shaped; name unconfirmed) |
| Maintains order queue at `a1+2464` (count) / `a1+2472` (entries, stride `0x40` = 64 B): dedupes entries with type sets `{1,2,4,28,39}`, compacts with `memcpy`, appends via `sub_181BE47B0(a1: v5+2464, ...)` | **VERIFIED** |
| `sub_181BE47B0` has exactly one code caller (`0x181C1A2CD`, inside `sub_181C191E0`) | **VERIFIED** |
| Where the queue at `a1+2464/+2472` is flushed to the net channel (CLC send / `CDOTAMsg_UnitOrder` serialize) | **UNRESOLVED** - next: data-xref readers of the queue struct |

### 1.4 Server side - `CDOTAMsg_UnitOrder` protobuf plumbing only

| Fact | Status |
|---|---|
| Full `DOTA_UNIT_ORDER_*` enum descriptor + `CDOTAMsg_UnitOrder` FileDescriptorProto at `0x18307151D`; vtable at `0x18306A7D8` | **VERIFIED** |
| Ctor `sub_1808B59E0` (size `0x48`, fields `+0x18/+0x28/+0x30/+0x38/+0x40`), dtor `sub_1808715E0`; factory callers `sub_18086CC10`, `sub_18087C970` (varint parse loop, field 1 = order payload), `sub_1808BF4B0` (repeated-field copy) | **VERIFIED** |
| Server gameplay executor consuming the parsed order | **UNRESOLVED** - next: callers of parse output / server dispatch for the order message |

## 2. Projectiles - spawn/destroy paths (P0-2)

### 2.1 Message ids, from `CNetMessagePB<ID,...>` template args in dispatchers (client)

| Message | ID | Dispatcher | Status |
|---|---|---|---|
| `CDOTAUserMsg_CreateLinearProjectile` | **471** | `sub_181C3B1C0` | **VERIFIED** |
| `CDOTAUserMsg_DestroyLinearProjectile` | **472** | `sub_181C3B370` | **VERIFIED** |
| `CDOTAUserMsg_TE_Projectile` | **518** | `sub_181C3B880` | **VERIFIED** |
| `CDOTAUserMsg_TE_ProjectileLoc` | **519** | `sub_181C3BA30` | **VERIFIED** |
| `CDOTAUserMsg_TE_DestroyProjectile` | **571** | `sub_181C3B6D0` | **VERIFIED** |

Handler methods confirmed by RTTI lambda names (all on `C_DOTA_ProjectileManager`):
`UserMsg_CreateLinearProjectile`, `UserMsg_DestroyLinearProjectile`, `UserMsg_TEProjectile`,
`UserMsg_TEProjectileLoc`, `UserMsg_TEDestroyProjectile`, `UserMsg_DodgeTrackingProjectiles`.
Manager vtable at `0x184AC54E0` (factory `sub_181BBC8A0` references it).

### 2.2 Receive-hook infrastructure (client)

| Fact | Status |
|---|---|
| `CGameMessageDelegateHook<T>::vftable` per message (Create `0x184AC56F0`, TEProjectile `0x184AC5798`, ...); hook objects (size `0x48`) installed by `sub_181BF7880` with per-message callback + destructor (Create: callback `sub_181BE1ADC`, dtor `sub_181C3B1C0`), registered into global hook list at `dword_185AD7E78` with logging `%d hooked %s` | **VERIFIED** |
| Dispatch: `sub_181C3B1C0`-family builds `CDOTAUserMsg_*_t`, wraps in `CNetMessagePB<...>` + `CNetMessage`, invokes `std::function` lambda `UserMsg_*::lambda_1` (vtable call `+16`) | **VERIFIED** |
| Lambda invoke thunks: Create `sub_181C3C7B0` -> **`sub_181C25DC0`**; TEProjectile `sub_181C3CB40` -> **`sub_181C260D0`** (via `Func_impl_no_alloc` vtables `0x184AC70A8` / `0x184AC7118`) | **VERIFIED** |

### 2.3 `sub_181C25DC0` - `UserMsg_CreateLinearProjectile` body (`0x181C25DC0-0x181C260C6`)

| Fact | Status |
|---|---|
| Reads decoded `_t` fields at `+80` (particle-CF count), `+88` (CF array), `+96/+104/+112` (vectors via `_mm_unpacklo_ps` of `[6]/[7]` dwords), `+120` (entindex, resolved via `qword_1867FAC60+232` magic `1717792886`), `+128` (handle), `+132/+136/+140/+144/+148` (speed/distance/fow/flag scalars) | **VERIFIED** (offsets into decoded struct, **not** wire tags - use protobuf field maps for wire decode) |
| Ends in `sub_181BED250(projman, &parsed)` - internal spawn core | **VERIFIED** (next decompile target for store layout) |
| `svc_UserMessage` (72) carrier switch feeding these hooks | **INFERRED** (hook + id evidence solid; carrier switch not traced) |

## 3. Live economy / team entities (P0-4, P1-1, P1-2)

### 3.1 `C_DOTA_PlayerResource` schema binding - `sub_181C09E50` (`0x181C09E50-0x181C0AE75`)

Thread-safe schema registrar (`Init_thread_header`, `atexit(sub_183CE6CD0)`). Name hashing via
`sub_180574130` + Murmur-style multiply `1540483477 (0x5BD1E995)` - same family as the engine
MurmurHash2 path in `ida_findings.md` D0; do not equate with SDK FNV-1a.

| Fact | Status |
|---|---|
| Class `C_DOTA_PlayerResource`, wire size **13744**, align 2 | **VERIFIED** |
| `m_vecPlayerTeamData` @ **+1544**, `CUtlVectorEmbeddedNetworkVar<PlayerResourcePlayerTeamData_t, ..., PlayerID_t>`, stride **104** | **VERIFIED** |
| `m_vecPlayerData` @ **+1648**, `...<PlayerResourcePlayerData_t, ...>`, stride 104 | **VERIFIED** |
| `m_vecBrodcasterData` @ **+1752**, `...<PlayerResourceBroadcasterData_t, ...>` | **VERIFIED** |
| `m_vecEventsForDisplay` @ **+1856** (`CNetworkUtlVectorBase<uint32,...>`, stride 24) | **VERIFIED** |
| `+1880` int8, `+1884` uint32 = `m_nEventIDAssociatedWithEventData` with `OnObsoletePrimaryEventChanged` callback | **VERIFIED** |

### 3.2 Entity anchors for the economy singletons (client)

| Class string | VA | Referencing functions | Status |
|---|---|---|---|
| `C_DOTA_PlayerResource` | `0x184ABBAD8` | `sub_181BD4B40`, `sub_181C09E50`, `0x180302A80`-region | **VERIFIED** |
| `C_DOTATeam` | `0x184ABA060` | `sub_181C08040` (1174-line consumer, team-state reader candidate) | **VERIFIED** |
| `C_DOTA_DataNonSpectator` | `0x184A7BD90` | `sub_181B0CBE0`, `sub_181B35D00`, `sub_181B4B520` (resolver candidates) | **VERIFIED** |
| `DataTeamPlayer_t` gold network vars (`m_iReliableGold`, `m_iUnreliableGold`, `m_iTotalEarnedGold`, `m_iHeroKillGold`, `m_iCreepKillGold`, `m_iRoshanGold`, ...) as `CNetworkVarBase<..., DataTeamPlayer_t>` RTTI + `CUtlVectorEmbeddedNetworkVar<DataTeamPlayer_t, NetworkVar_m_vecDataTeam@C_DOTA_DataNonSpectator>` | RTTI `0x185E60100+`, vector `0x185E4CED0` | **VERIFIED** (presence + container; element offsets from schema/dump) |

## 4. Entity census / class map / roles (P0-3)

| Fact | Status |
|---|---|
| **2561** unique `C_DOTA_*` class-name strings in client.dll (of 171658 strings); **132** `C_Base*` names | **VERIFIED** (full string-table scan) |
| Client identity layout = documented contract: chunk table, `>>9 / &0x1FF`, stride `0x70` (live in `sub_181C191E0` via `qword_186026790` = RVA `0x6026790`) | **VERIFIED** |
| Role routing table (CG-2) still needs the dump base-chain walk; the in-binary class list is the census input | next step, not a binary fact |

## 5. Hook/dump targets for the host

| Target | Binary anchor (client RVA; VA = `0x180000000` + RVA) | Use |
|---|---|---|
| Order submit | `sub_181C191E0` @ RVA `0x1C191E0` (queue `+2464/+2472`, entry 64 B); veto hook = vtable `+1840` on `sub_18161CC20(qword_1863E30A0)` object | P0-1 send path |
| Order VScript entry | `sub_181FF9530` @ RVA `0x1FF9530` (fields OrderType/TargetIndex/Position/AbilityIndex/OrderIssuer/UnitIndex/Queue/QueueBehavior/ShowEffects) | `Order_Submit` parity |
| Linear spawn | dispatcher `sub_181C3B1C0`, handler `sub_181C25DC0`, spawn core `sub_181BED250` | P0-2 live feed |
| Tracking spawn | dispatcher `sub_181C3B880`, handler `sub_181C260D0` | P0-2 live feed |
| Destroy paths | `sub_181C3B370` (472), `sub_181C3B6D0` (571) | P0-2 expiry |
| Player economy | `sub_181C09E50` (PlayerResource binding +1544/+1648/+1752/+1856) | P0-4/P1-1 |
| Team state | `sub_181C08040` (C_DOTATeam consumer) | P1-2 |
| NonSpectator tables | `sub_181B0CBE0` / `sub_181B35D00` / `sub_181B4B520` | DT-4/DT-7 |

## 6. Unresolved (do not implement as fact)

1. Client queue flush to wire send (drainer of `a1+2464/+2472` into `CDOTAMsg_UnitOrder`/CLC).
2. Server order executor (consumer after `sub_18087C970` parse).
3. `svc_UserMessage` to hook carrier switch (ids verified at hook level only).
4. `sub_181BED250` spawn-core store layout (parsed block to projectile-manager slots/handles).
5. `sub_181C08040` team-reader field set (only class-string anchor confirmed).
6. `C_DOTA_DataNonSpectator` singleton acquisition + `m_vecDataTeam` index to player mapping.
7. All RVAs re-validate per client/server patch; fail closed on mismatch.

Skills used: `rev-idapython` (IDAPython/IDALib reference for execute_python queries),
`reverse-engineering` (workflow + reporting structure). No SDK/host/code files touched;
IDA databases left open in headless workers (no save requested).
