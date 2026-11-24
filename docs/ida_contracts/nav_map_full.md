# NavSystem + entity-system contracts (IDA navsystem.dll / PE-level client+server)

Status: **live session evidence**, not derived from committed artifacts. Two evidence tiers are used
and never mixed:

* `VERIFIED (IDA)` — Hex-Rays / `idautil` output from an IDA `idat` worker on `navsystem.dll`.
* `VERIFIED (PE)` — read out of the on-disk PE image (section table → RVA, Capstone 5.0.7
  disassembly at instruction boundaries, function bounds from `.pdata`). Used for `client.dll` and
  `server.dll` because IDA could not load them (see 9.0).

Session evidence:

| What | Value |
|---|---|
| `navsystem.dll` | `G:\SteamLibrary\steamapps\common\dota 2 beta\game\bin\win64\navsystem.dll`, 1 334 424 bytes, mtime 2026-11-18 23:59 |
| `client.dll` | `G:\SteamLibrary\steamapps\common\dota 2 beta\game\dota\bin\win64\client.dll`, 109 381 784 bytes |
| `server.dll` | `G:\SteamLibrary\steamapps\common\dota 2 beta\game\dota\bin\win64\server.dll`, 90 155 672 bytes |
| IDA instance used | navsystem `5f1acba1f3a6` (idalib/`idat`) |
| IDA instance attempted | client `f10197687632` — opened, then killed the MCP host 3/3 times |
| Image base | `0x180000000` for all three |
| navsystem sections | `.text 0x180001000-0x1800FF000`, `.idata 0x1800FF000-0x1800FF670`, `.rdata 0x1800FF670-0x18012D000`, `.data 0x18012D000-0x180148000`, `.pdata 0x180148000-0x180153000` |
| client sections | `.text va 0x1000 sz 0x3D22B20`, `.rdata va 0x3D24000`, `.data va 0x5AD4000`, `.pdata va 0x684B000` |
| server sections | `.text va 0x1000 sz 0x2F86F30`, `.rdata va 0x2F88000`, `.data va 0x4A55000`, `.pdata va 0x55DD000` |

Tags: `VERIFIED` = observed in this session (address cited), `INFERRED` = reasoned from observed code
shape but not proven, `UNRESOLVED` = could not be established here.

Do not confuse this document with `interfaces.md`: that file reasons about interface *names* from
committed string dumps and explicitly marks `NavSystem001` as "name seen in schemasystem.dll strings".
This document proves which module actually **owns** the registration and what the vtable contains.

---

## 1. navsystem.dll exports (VERIFIED)

`ida_entry` enumeration, 2395 functions total:

| Export | Address |
|---|---|
| `BinaryProperties_GetValue` | `0x180009A60` |
| `CreateInterface` | `0x1800C3E00` |
| `ExtractModuleMetadata` | `0x180009EB0` |
| `GetResourceManifestCount` | `0x1800D9520` |
| `GetResourceManifests` | `0x1800D9530` |
| `InstallSchemaBindings` | `0x1800D9780` |
| `TlsCallback_0` / `TlsCallback_1` | `0x1800DA84C` / `0x1800DA8C4` |
| `DllEntryPoint` | `0x1800DA4D8` |

There is **no** exported nav-query function. Everything the host can reach from outside this module is
`CreateInterface`.

## 2. Registration chain: `NavSystem001` -> `CNavSystem` (VERIFIED)

### 2.1 `CreateInterface` (`0x1800C3E00`)

```c
__int64 __fastcall CreateInterface(__int64 name, _DWORD *err_out)
{
  v2 = qword_18013D540;                       // list head, .data
  if (v2) {
    while (1) {
      v5 = *(_QWORD **)(v2 + 8);               // node->name
      ...
      if (!strcmp_loop) break;
      v2 = *(_QWORD *)(v2 + 16);              // node->next
      if (!v2) goto LABEL_7;
    }
    if (err_out) *err_out = 0;
    return (*(__int64 (**)(void))v2)();       // node->factory(), no args
  }
LABEL_7:
  if (err_out) *err_out = 1;
  return 0;
}
```

Same shape as the `schemasystem.dll` copy already documented in `interfaces.md:25-34`:
node `{ +0x00 factory, +0x08 name, +0x10 next }`, head `qword_18013D540`.

### 2.2 The one and only registrar (`0x180001330`)

```c
_QWORD *sub_180001330()
{
  qword_180147800[1] = "NavSystem001";
  qword_180147800[0] = sub_180009850;
  qword_180147800[2] = qword_18013D540;
  qword_18013D540 = (__int64)qword_180147800;
  return qword_180147800;
}
```

Node lives at `0x180147800` (`.data`). `xrefs_to(0x180001330)` returns exactly one code/data site:
`0x1800FFC20` inside a static-initializer pointer table in `.rdata`
(neighbours `0x1800FFC08 -> 0x1800011C0`, `0x1800FFC10 -> 0x180001270`, `0x1800FFC18 -> 0x180001320`).

**This is the only interface navsystem.dll registers.** Walking the list manually yields one entry.

### 2.3 Factory (`0x180009850`) and object

```
0x180009850  lea rax, off_1801302C0
0x180009857  retn
```

`0x1801302C0` (`.data`) holds the vtable pointer `0x180114F30`. The qword immediately before the
vtable (`0x180114F28`) holds `0x1801192A8`, which is a Complete Object Locator:

| COL field | Value |
|---|---|
| signature | `1` |
| offset / cdOffset | `0` / `0` |
| pTypeDescriptor RVA | `0x138B58` -> `0x180138B58` |
| pClassDescriptor RVA | `0x1193A8` |

The type descriptor's name at `+0x10` is `.?AVCNavSystem@@`. The interface-name string
`"NavSystem001"` sits at `0x180114F18`, i.e. immediately before the COL/vtable pair.

A full RTTI sweep of `.rdata` (scan every qword for a pointer to a COL whose type name starts with
`.?A`) found exactly one `CNavSystem` vtable in the module: `0x180114F30`.

## 3. `CNavSystem` vtable `0x180114F30` — 13 slots (VERIFIED)

| # | Target | Body (from Hex-Rays) |
|---|---|---|
| 0 | `0x1800099D0` | `sub_1800C3AF0(&x,1); sub_1800D90C0(&x,1); ++*(u32*)(this+0x20); return 1;` |
| 1 | `0x180009930` | `sub_1800D9150(*(u64*)(this+0x10), *(u32*)(this+8)); while (*(i32*)(this+0x20) > 0) { --..; sub_1800D9100(); } return sub_1800C3CB0();` |
| 2 | `0x180009A40` | `return 0;` |
| 3 | `0x180009970` | `if (qword_18013CA38) sub_1800C38E0(0); return 1;` |
| 4 | `0x180009A10` | `if (qword_18013CA38) byte_18013CA20 = 0;` |
| 5 | `0x180009A50` | bare `retn` (no-op virtual; IDA name `_guard_check_icall_nop`) |
| 6 | `0x180009A40` | `return 0;` |
| 7 | `0x180009920` | `return 3;` (IDA label `__std_atomic_set_api_level` is a bogus CRT guess) |
| 8 | `0x180009990` | `sub_1800C3CF0(a2,a3); sub_1800D90C0(&x,1); ++*(u32*)(this+0x20);` |
| 9 | `0x180009A30` | `return 1;` |
| 10 | `0x180009A30` | `return 1;` |
| 11 | `0x180009860` | 9-arg nav-data loader, see 3.1 |
| 12 | `0x1800098F0` | `if (qword_18013CA30) { v = (*(*(qword_18013CA30)+0x90))(qword_18013CA30); sub_18001CFC0(v); }` |

Slots 0-10 and 12 read like `CBaseAppSystem`/`CTier*AppSystem` boilerplate (connect/disconnect/tier),
and the wrappers at `0x1800098xx-0x180009Axx` are linker-generated thunks in the CRT-neighbourhood of
`.text`, not nav code. `INFERRED`: `CNavSystem : CTier1AppSystem<INavSystem>` with `GetTier() == 3`
(slot 7) — the nesting is confirmed by RTTI strings
`.?AV?$CTier1AppSystem@VINavSystem@@$0A@@@` / `.?AV?$CTier2AppSystem@...` / `.?AV?$CTier3AppSystem@...`
/ `.?AV?$CBaseAppSystem@VINavSystem@@@@` at `0x180138B28-0x180138C48`.

### 3.1 Slot 11 — the only nav payload on the interface (VERIFIED)

```c
__int64 sub_180009860(this, a2, a3, a4, a5, char a6, char a7, char a8, a9)
{
  (*(void (__fastcall **)(__int64))(*(_QWORD *)this + 96))(this);   // slot 12 -> nav-space getter
  sub_180021DD0(0, a3, a4, a5, a6, a7, a9);                          // nav-gen / nav-space build
  if (a8 == 0)
    sub_18000B8D0(a3, a4, a9);                                       // CNavSpace grid generation
  return sub_180016B90(a3, a9);                                      // KV3 nav-graph deserialize
}
```

Callee identities from their own string literals:

* `0x180021DD0` — space build; strings `">>NAVGEN: -- Start --\n"`, `">>NAVGEN: stage %02d / %02d: "`,
  `">>NAVGEN: Skipped... no walkable seeds present\n"`.
* `0x18000B8D0` — grid generation; strings `"Space gen: %d cells\n"`,
  `"rSpaceInfo generating with %0.1f hull size\n"`, `"NONAVSPACE"`.
* `0x180016B90` — nav-graph deserializer; KV3 keys `"version"`, `"nodes"`, `"connections"`,
  `"nav_ids"`, `"nav_id"`, `"hull_index"`, `"flow_map"`, `"cost"`, `"center"`, `"hulls"`.

`INFERRED` signature: `LoadNavData(INavSystem*, const char* file, ..., bool a8 /*skip grid build*/)`.
`a8` gates only the `CNavSpace` cell generation, so this is "load the serialized nav graph, optionally
rebuild the walkable grid".

### 3.2 Negative result that matters for the host (VERIFIED)

I ran a depth-3 recursive callee scan from every one of the 13 slot bodies and tested for
`0x180037A70` (`CNavMesh::GetGroundHeight`), `0x180038030` (`CNavMesh::GetNearestNav`) and
`0x18003D030` (`PathFind_NavAreaBuildPath`). Result: **zero hits from every slot except slot 11's
build path**, which reaches nav generation, not runtime queries.

> The `NavSystem001` surface exposes **no** runtime ground-height, nearest-area, path-build or
> traversability slot. It is a loader/builder interface. Any host code that obtains `NavSystem001`
> and expects `GetGroundHeight` on it is wrong for this build.

Two module globals are used by the interface and are worth naming:
`qword_18013CA30` (object with a vtable of at least 19 slots; queried at `+0x90` by slot 12) and
`qword_18013CA38` (guarded by slots 3/4 and by `0x1800C38E0`/`0x1800C3E60`/`0x1800C4500`/`0x1800C4C20`
— `INFERRED`: module-level system/allocator lifetime object).

## 4. `CNavMesh` runtime queries (internal, non-virtual) (VERIFIED)

`CNavMesh` is a plain class, not an interface: it has no vtable. Both queries below are ordinary
member functions reachable only inside navsystem.dll (single caller each; `xrefs_to` for
`0x180037A70` yields only `0x1800383B9` inside `GetNearestNav`, and `0x180038030` only
`0x18000FBED` inside `CalculateAllPathsBetweenFlowMapNodes`, plus `.pdata` unwind entries).

### 4.1 `CNavMesh::GetGroundHeight` — `0x180037A70` (VERIFIED)

Source location baked into the function: `nav_mesh.cpp` (`0x180102210`) **line 2583** stored as
`*((_QWORD*)&loc+1) = 2583`, VProf scope `"CNavMesh::GetGroundHeight"` (`0x180102780`), budget group
`off_18012D140`.

`INFERRED` prototype (from use of each parameter):

```c
bool CNavMesh::GetGroundHeight(const Vector* pos,   // a2 in
                               Vector*       out_ground, // a3 (12 bytes written)
                               Vector*       out_normal, // a4, may be null
                               const Vector* up);        // a5 (usually (0,0,1))
```

Algorithm, verbatim structure:

```c
if (!*(void**)(this + 0x50)) return false;               // 0x50 = nav physics interface
start = pos + up * 10000.0f;                             // a5 scaled 10000
end   = pos - up * 35.501f;                              // 35.501f = 0x420DFFFF-ish constant in code
for (i = 0; i < 16; ++i) {
  (*(*(this+0x50) + 8))(this->phys, &end, &start, *(u32*)(this + 0xB0), &trace);  // iface slot 1
  if (trace.all_solid == 0 && (trace.fraction == 1.0f || dist2(trace_hit, probe) >= 1260.25f)) {
     *out_ground = trace.endpos;
     if (out_normal) *out_normal = (normal near zero) ? -up : trace.normal;
     return true;
  }
  /* re-anchor the probe on the hit point, keep drift < 100.0f, else bail out */
}
*out_ground = {0,0,0}; if (out_normal) *out_normal = -up; return false;
```

Facts to carry into the host:

* `1260.25 == 35.501^2`; the accept test is "the hit is not further than one probe-length away".
* Probe spans **35.501 units below** the query point and 10000 above, 16 refinement iterations,
  horizontal drift tolerance 100.0.
* Normal is `-up` when the returned surface normal is within `0.01` on every axis (degenerate).
* `this + 0x50` = `INavPhysicsInterface*`, `this + 0xB0` = collision mask/group passed to the trace.

### 4.2 `CNavMesh::GetNearestNav` — `0x180038030` (VERIFIED, signature INFERRED)

63 341 bytes of Hex-Rays, 2 103 lines, single caller `0x18000FAB0`
(`CalculateAllPathsBetweenFlowMapNodes`, string `"FLOWMAP path find ALLPATHS duration: %llums\n"`).

Call site (verbatim):

```c
*(_QWORD *)(v7 + 104) = sub_180038030(mesh /* = *(u64*)a1 */,
                                     v7 + 4,          // const Vector* pos
                                     (u32*)(a1 + 16), // u32* hull index (in/out)
                                     0,               // flags
                                     0,               // Vector* out nearest position (may be null)
                                     10000.0f,        // max radius
                                     &params);        // a7
```

`INFERRED` prototype:

```c
CNavArea* CNavMesh::GetNearestNav(const Vector* pos, u32* hull_index, u32 flags,
                                  Vector* out_nearest, float max_radius,
                                  const CNavNearestParams_t* params);
```

`flags` bits actually branched on (`a4`): `0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x400,
0x800, 0x1000`. `0x10` is decisive: it forces a ground-height refinement first and aborts with
`"GetNearestNav: Invalid Ground Height"` when `GetGroundHeight` fails:

```c
if (flags & 0x10 && !sub_180037A70(this, pos, &tmp, 0, params)) {
    log("GetNearestNav: Invalid Ground Height"); return 0;
}
```

`params` (`a7`) offsets used: `+0x10`, `+0x14`, `+0x18` (floats: lateral extents / side limit, used for
`sqrt(max(x,z)^2 + y^2)` and the "too far to the side" test), `+0x40` (byte switch that changes which
extent drives the search radius).

Grid addressing — this is the part the host currently fakes. **The grid is per hull**, not one flat
array:

| Offset | Type | Meaning |
|---|---|---|
| `+0xB8` (184) | `u32` | number of hull-grid entries |
| `+0xBC` (188) | `u32` | capacity; bit `0x80000000` = externally-owned (same tagging as `CUtlVector`) |
| `+0xC0` (192) | ptr | array of **16-byte per-hull grid descriptors** |
| `+0xC8` (200) | `float` | cell size |
| `+0xCC` (204) | `u32` | grid width (cells along X) |
| `+0xD0` (208) | `u32` | grid height (cells along Y) |
| `+0xD4` (212) | `float` | world origin X |
| `+0xD8` (216) | `float` | world origin Y |

Per-hull descriptor (16 bytes, indexed by the caller's hull index):

| Descriptor offset | Type | Meaning |
|---|---|---|
| `+0x0` | `u32` | "empty" marker: the `"GetNearestNav: Empty Grid"` early-out scans this dword over all entries |
| `+0x4` | `u32` | allocation tags; `& 0x7FFFFFFF` tested for "has storage" |
| `+0x8` | ptr | **bucket array** |

Bucket cell (24 bytes) — the ring search indexes it as `cx + cellsX * cy`:

| Bucket offset | Type | Meaning |
|---|---|---|
| `+0x00` | `i32` | number of `CNavArea*` in this cell |
| `+0x08` | `CNavArea**` | area pointer array (8 bytes per entry) |

Verbatim from the search loop:

```c
base   = *(u64*)(this + 0xC0);
entry  = base + 16 * hull;                               // per-hull descriptor
buckets = (*(u32*)(entry + 4) & 0x7FFFFFFF) ? *(u64*)(entry + 8) : 0;
cx = clamp(cell_x, 0, cellsX-1);                         // cellsX = *(u32*)(this+0xCC)
cy = clamp(cell_y, 0, cellsY-1);                         // cellsY = *(u32*)(this+0xD0)
idx = cx + cellsX * cy;
count  = *(i32*)(buckets + 24*idx);
areas  = *(CNavArea***)(buckets + 24*idx + 8);           // iterate count entries of 8 bytes
```

`INFERRED` world->cell conversion (the loop clamps rather than recomputing):
`cell_x = (int)((pos.x - *(f32*)(this+0xD4)) / *(f32*)(this+0xC8))`, same for Y with `+0xD8`.
The ring radius is `ceil(max_extent / cell_size)` from the `params` struct.

`CNavArea` fields recovered from the same function:

| Offset | Type | Meaning |
|---|---|---|
| `+0x08` | `i32` | index into the per-hull table reached through `+0x50` |
| `+0x0C` | `Vector` (x,y,z at +0x0C/+0x10/+0x14) | area center |
| `+0x40` | `u32` | flag word A (search tests `& 0x20000`) |
| `+0x48` | `u32` | flag word B (search tests `& 0x20`, `& 0x200`) |
| `+0x50` | ptr | per-hull area data; rows of **20 bytes**, the byte at `row + 0x10` is the per-hull cell count, `[area+0x50] + 0x70` is the index table used with `+0x08` |
| `+0x58` | `u8` | hull index (this is what `CNavPathCost::m_iHullIndex` is compared against) |
| `+0x60` | `i32` | id #1 (`nav_id`) |
| `+0x64` | `i32` | id #2 (every `GetNearestNav` log line prints this one) |

Debug logger: global `qword_180138F98`, verbosity gate `dword_18012D0CC >= 2`. Its vtable is used as:
slot `+0x00` begin-scope(name), `+0x18` text message, `+0x20` message + `Vector*`, `+0x50` node count
(compared against `2985` before emitting "TOO MANY NODES").

Rejection vocabulary (all present as literals at `0x180102260-0x180102770`): `blocked`, `split`,
`terminus`, `only has incoming connections`, `completely disconnected`, `only outside connections`,
`too far`, `too far above us`, `too far below us`, `too far to the side`, `failed LOS to original
point`, `attributes to include/exclude don't match`, `accept function rejected`, `Found valid area!`,
`Success! Returning area [%d]`.

## 5. Path build — `PathFind_NavAreaBuildPath` `0x18003D030` (VERIFIED)

Location strings: file `nav_pathfind.cpp` (`0x180102C90`), line **74**, VProf
`"PathFind_NavAreaBuildPath"` (the helper literal at `0x180102C70` is spelled slightly differently,
`Pathfind_NavAreaBuildPath`), budget group `off_18012D500`.

Signature: **one argument**, a parameter struct.

```c
bool __fastcall PathFind_NavAreaBuildPath(CNavPathParams_t* p);
```

Parameter struct, offsets read/written by the body (all VERIFIED):

| Offset | Type | Meaning |
|---|---|---|
| `+0x08` | `INavPathCost*` | movement profile (see section 6) |
| `+0x10` | `i32` | has start area (`== 1`) |
| `+0x18` | `CNavArea*` | start area |
| `+0x20` | `Vector` | start position |
| `+0x2C` | `u8` | has start position |
| `+0x30` | `i32` | has goal area (`== 1`) |
| `+0x38` | `CNavArea*` | goal area |
| `+0x40` | `Vector` | goal position |
| `+0x4C` | `u8` | has goal position |
| `+0x50` | `float` | max path length (`>= 0` enables the `"Max path length exceeded"` cut-off) |
| `+0x54` | `float` | goal tolerance added to the heuristic distance |
| `+0x5C` | `u8` | has destination override |
| `+0x60` | `i32` | override is an area (`== 1`) |
| `+0x68` | `CNavArea*` | destination override area |
| `+0x70` | `void*` | out: best path node `{ u32 type@0, CNavArea* area@8, float cost@16 }` (writes `{1, area, 0.0f}` on success) |
| `+0x78` | `float*` | out: path length |

Error strings proving the gates: `"Failed with no pStartArea"`, `"... and no start position"`,
`"Failed with no pGoalArea and no pGoalPos"`, `"Already in the goal area"`, `"Max path length
exceeded"`, `"Blocked area %d\n"`, `"Success"`, `"Failed"`.

Internals (VERIFIED by call targets):

* per-thread search context: `sub_180080340()` then `sub_180080370(ctx, params)`; on success
  `(*(*(u64*)ctx + 0x78))(ctx, &startNode, &endNode)` builds the `CNavPath`.
* open/closed list: `sub_18007CBE0`, `sub_18007CBF0`, `sub_18007CB10`, `sub_18007CC00`,
  `sub_18007F4E0`, `sub_18007F4F0`, `sub_18007F510`, `sub_18007F730`.
* successors: `sub_1800400B0(qword_180139040, area, &vec, 1)` — global adjacency container, **32-byte**
  link entries; the function also counts "outside detour limit" rejections.
* per-link cost: `sub_18003C830` (section 6.3); node push `sub_18003CED0`.
* `INFERRED`: `qword_180139040` is the nav adjacency/link table for the current mesh.
* debug/draw: `qword_18013C930` (line/arrow drawing) and `qword_18013C938` (area drawing);
  ConVars `qword_18013A2A0..qword_18013A300` are read as `*(u8|f32*)(cvar + 0x58)`.

## 6. Traversability — `INavPathCost` / `CNavPathCost` (VERIFIED)

RTTI strings: `.?AVINavPathCost@@` at `0x180100030`, `.?AVCNavPathCost@@` at `0x1801000E0`
(the strings sit immediately after their vtables, which is how the tables were delimited).
IDA resolves the symbols `??_7INavPathCost@@6B@` and `??_7CNavPathCost@@6B@`.

### 6.1 Vtables

`??_7INavPathCost@@6B@ = 0x1800FFFE8`, **9 slots** (`0x1800FFFE8 + 9*8 = 0x180100030`):

| # | Target | Note |
|---|---|---|
| 0 | `0x180019170` | dtor thunk |
| 1 | `0x18003BB70` | thunk -> `0x18003BB80` ParseKV |
| 2 | `0x18003B2D0` | thunk -> `0x18003B2E0` InitFromVData |
| 3 | `0x180016750` | thunk -> `0x180016740` debug/dump (`"CNavPathCost"` literal) |
| 4 | `0x18000DEE0` | unknown |
| 5 | `0x180009A50` | no-op |
| 6 | `0x1800DAD9C` | `_purecall` -> **abstract** |
| 7 | `0x1800DAD9C` | `_purecall` -> **abstract** |
| 8 | `0x1800DAD9C` | `_purecall` -> **abstract** |

`??_7CNavPathCost@@6B@ = 0x180100048`, **19 slots** (`+ 19*8 = 0x1801000E0`), i.e. MSVC layout
`9 overridden base slots + 10 appended virtuals`:

| # | Target | Semantics |
|---|---|---|
| 0 | `0x180019140` | dtor |
| 1 | `0x18003BB60` -> `0x18003BB80` | ParseKV: reads every profile field from KV3 |
| 2 | `0x18003B2C0` -> `0x18003B2E0` | Load from VData (uses `off_18012E518`, TLS-cached table `qword_18013A288`) |
| 3 | `0x180016740` | debug/dump |
| 4 | `0x18000DE80` | unknown |
| 5 | `0x180009A50` | no-op |
| 6 | `0x18003C700` | `return this->hull(+8) == area[+0x58] \|\| this->hull == -1;` — hull filter |
| 7 | `0x18003C750` | `Clone()`: `malloc(0x50)`, copies 0x50 bytes, sets `CNavPathCost` vftable |
| 8 | `0x18003C6E0` | `GetName()`: `strcmp("CNavPathCost", name) == 0` |
| 9 | `0x180011B50` | 3-byte stub |
| 10 | `0x180016110` | 5-byte stub |
| 11 | `0x180009A30` | `return 1;` |
| 12 | `0x180011B50` | stub |
| 13 | `0x18003C910` | cost query writing `{cost@0, pos@4..12}` (mirrors 6.3) |
| 14 | `0x18003CA30` | string-pull / smoothing pass |
| 15 | `0x1800191A0` | unknown |
| 16 | `0x180011B40` | 4-byte stub -> default "extra cost = 0" |
| 17 | `0x18003C480` | **per-link traversal cost (the gate)** |
| 18 | `0x18003C6A0` | link types 4..6 (ladder): cost `= link[+0x18]` **iff** `this[+0x2D] (m_bAllowLadders)`, else `-1.0f` |

### 6.2 `CNavPathCost` object layout (VERIFIED from `ParseKV` field writes + `Clone` copy of `0x50`)

| Offset | Type | KV3 key |
|---|---|---|
| `+0x00` | vftable | — |
| `+0x08` | `i32` | `m_iHullIndex` (INFERRED name; `-1` = wildcard, compared to `CNavArea+0x58`) |
| `+0x10` | `u8` | `m_bCanFly` |
| `+0x11` | `u8` | `m_bCanSwim` |
| `+0x12` | `u8` | `m_bOptimizeFlySpacePathfinds` |
| `+0x13` | `u8` | `m_bStringPullFlySpacePathfinds` |
| `+0x14` | `u8` | `m_bSupportsTransitions` |
| `+0x18` | `float` | `m_flWaterToGroundMaxHeight` |
| `+0x1C` | `float` | `m_flGroundToWaterMaxHeight` |
| `+0x20` | `float` | `m_flGroundToWaterTransitionDistance` |
| `+0x24` | `float` | `m_flWaterToGroundTransitionDistance` |
| `+0x28` | `float` | `m_flFlyingTransitionTolerance` |
| `+0x2C` | `u8` | `m_bAllowBlockingViaFloorAreaCost` |
| `+0x2D` | `u8` | `m_bAllowLadders` |
| `+0x30` | `float` | `m_flMaxDropDown` |
| `+0x34` | `float` | `m_flMaxClimbUp` |
| `+0x38` | `float` | `m_flDropDownPenaltyCostBase` |
| `+0x3C` | `float` | `m_flDropDownPenaltyCostScalar` |
| `+0x40` | `float` | `m_flClimbUpPenaltyCostBase` |
| `+0x44` | `float` | `m_flClimbUpPenaltyCostScalar` |
| `+0x48` | `float` | `m_flStepHeight` |
| `+0x4C` | `float` | `m_flTransitionPenalty` |
| `sizeof` | `0x50` | — |

These are the fields of `CNavPathCost` in `third_party/internal-sdk/_netprops.hpp:1410`
(`CNavPathCost` / `MGetKV3ClassDefaults`), and the same names appear in
`scripts/nav_hulls.vdata` / `scripts/nav_hulls_presets.vdata` (strings at `0x180100DB0/0x180100DD0`).

### 6.3 The traversal gate and the cost function

Dispatch (`0x18003C830`), verbatim:

```c
result = (*(*pCost + 0x30))(pCost, link->area0, from_area, link);   // slot 6: hull filter
if (!result) { *out_cost = -1.0f; return; }
type = *(u32*)(link + 8);
if (type <= 3 || type == 8)            (*(*pCost + 0x88))(...);      // slot 17
else if (type <= 6 && link[2] != 0)    (*(*pCost + 0x90))(...);      // slot 18
```

Cost function `0x18003C480` (slot 17):

```c
void cost(pCost, float* out, CNavArea* from, const Vector* goal_pos, const CNavLink* link,
          bool a6, bool a7, bool blocking, const Vector* pos_override)
{
  closest = project_on_link(link, from, a7, a6, pos_override);
  d_goal  = |goal_pos - closest|;
  dh      = sub_180034B70(from, link);                       // vertical delta (climb/drop)
  c = 0.0f;
  if (pCost->m_flMaxClimbUp >= 0) {
    if (dh >  m_flMaxClimbUp)            { *out = -1.0f; return; }   // too high to climb
    if (dh >  m_flStepHeight)              c = powf(dh, m_flClimbUpPenaltyCostScalar) + m_flClimbUpPenaltyCostBase;
  }
  if (pCost->m_flMaxDropDown >= 0) {
    if (-m_flMaxDropDown > dh)           { *out = -1.0f; return; }   // too far to drop
    if (-m_flStepHeight <= dh)             /* no drop penalty */;
    else                                   c = m_flDropDownPenaltyCostBase - dh * m_flDropDownPenaltyCostScalar;
  }
  if (c < 0) { *out = c; return; }
  if (blocking && !pCost->m_bAllowBlockingViaFloorAreaCost) goto accept_distance;
  extra = (*(*pCost + 0x80))(pCost, link, from);              // slot 16, default 0
  if (extra >= 0) { if (!blocking) c = extra + c; else goto accept_distance; }
  else { *out = extra; return; }                              // slot 16 can veto
accept_distance:
  *out = (extra >= 0 && !blocking) ? c : d_goal;
}
```

Two facts worth pinning down for the host:

1. `-1.0f` (`0xBF800000`) is the universal "not traversable" sentinel.
2. Traversability is expressed purely as **climb/drop height limits plus penalty slope**, not as
   polygon overlap — `m_flMaxClimbUp` / `m_flMaxDropDown` gate, `m_flStepHeight` + `*PenaltyCost*`
   shape the cost. `NAV_AREA_*` flags (below) only gate the *search*, not the cost.

### 6.4 `CNavArea` flag bits (partially VERIFIED)

The engine's `NAV_AREA_*` enum is already vendored at
`sdk/include/dota/generated/schema_enums_server.gen.hpp:8017-8038` (`NAV_AREA_MOVABLE = 8192`,
`NAV_AREA_NAV_LINK = 512`, `NAV_AREA_SPLIT_BY_OBSTACLE_MGR = 32`,
`NAV_AREA_HAS_TACTICAL_SEARCH_ANNOTATIONS = 131072`, ...). In `GetNearestNav` the code tests
`area+0x48 & 0x20` ("split"), `area+0x48 & 0x200` ("nav link"), `area+0x40 & 0x20000` and rejects
areas with `"is CROUCH"`, `"is CRAWL"`, `"is MOVABLE"`, `"is terminus"`, `"blocked"`, `"pending
destruction"`.
`INFERRED`: `area+0x48` is the `NAV_AREA_*` dword, `area+0x40` a second flag/attribute word.
`UNRESOLVED`: exact bit maps for `+0x40`.

## 7. `CNavSpace` and the nav physics interface (VERIFIED tables)

### 7.1 `CNavSpace` — COL `0x1801030D8`, vtable `0x1801030E0`, **8 slots**

| # | Target | Body gist |
|---|---|---|
| 0 | `0x1800443D0` | dtor |
| 1 | `0x1800461D0` | `return sub_180082E10(this+0x78, 0, 0);` |
| 2 | `0x1800461E0` | `u8* saved = this+0x120; *(this+0x120)=arg; r = sub_180083080(this+0x78); restore;` (re-entrancy latch) |
| 3 | `0x180009A50` | no-op |
| 4 | `0x180009A50` | no-op |
| 5 | `0x180044FD0` | allocates a `0x50`-byte cell (`sub_1800833A0`), hash-inserts into a map at `this+0x30` under `SRWLock`, assigns pool id at `+0x3C`, copies 40 bytes of the `CNavBlock`/cell descriptor |
| 6 | `0x180045170` | hash lookup/erase by key: buckets of 24 bytes at `this+0x38`, mask at `this+0x44`, capacity at `this+0x40`, key compare on `+0x8` |
| 7 | `0x180011B50` | stub |

Related literals: `"ForEachBlock"`, `"NavSearchResult_t"`, `"CNavSpace"` RTTI at `0x180136BD0`,
`"Space gen: %d cells\n"`. This grid/hash structure is the runtime "is this cell walkable / which block
is at (x,y)" layer; `INFERRED` slot 5 = add block, slot 6 = find/remove block.

### 7.2 Nav physics interface — `CNavToolsPhysicsInterface`, COL `0x1801016B0`, vtable `0x1801016B8`, 9 slots

| # | Target | Note |
|---|---|---|
| 0 | `0x180020A80` | dtor |
| 1 | `0x18007C410` | trace with default filter |
| 2 | `0x18007C470` | trace variant |
| 3 | `0x18007C500` | trace variant |
| 4 | `0x18007C540` | trace variant |
| 5 | `0x18007C240` | trace variant |
| 6 | `0x180009A50` | no-op |
| 7 | `0x180009A50` | no-op |

Slot 1 body (this is exactly what `GetGroundHeight` calls):

```c
// 0x18007C410
filter = { x:0, y:0, z:0, epsilon:0.05f, interactWithWorld:1 };
return (*(*this + 0x18))(this, &filter, start, end, mask, trace_out);   // slot 3
```

So the ground probe is ultimately an `IVPhysics2World` ray/sweep through `vphysics2.dll`, with
`0.05f` as the trace epsilon.

## 8. What this means for the host mocks

Current mock surface (project source, not IDA):

| Host symbol | Where | What it does today |
|---|---|---|
| `Trace_GroundHeight(dota::Vec2)` | `host/src/detail/world_economy_trace.inl:794-817` | returns the Z of the **nearest unit / tree / rune**; defaults to `128.0f` when nothing is near. No terrain at all. |
| `Trace_RayCastWorld` | `:845-899` | fake tree cylinders + the same fake "ground plane" |
| `Trace_HasLineOfSight` | `:819-843` | obstacle list + tree radius test |
| `Nav_AddCircleBlocker` / `Nav_AddSegmentBlocker` / `Nav_AddDangerPolygon` / `Nav_RemoveObstacle` / `Nav_FindSafePath` | declared `sdk/include/dota/detail/bridge_def.hpp:327-336`; implemented in host as an obstacle list | no engine involvement |
| `Trace_GroundHeight` bridge slot | `bridge_def.hpp:468` | same fake |

What the verified contracts say:

1. **Ground height can be replaced by a real implementation — but not through `NavSystem001`.**
   The real algorithm is `CNavMesh::GetGroundHeight` (navsystem `0x180037A70`, **server.dll
   `0x182C94AE0`**): downward probe from `pos + up*10000` to `pos - up*35.501`, accept if the trace
   fraction is not 1.0 and the hit is within `35.501` of the probe end, up to 16 refinements, `0.05`
   trace epsilon. Its only true dependency is the physics trace (`INavPhysicsInterface` slot 1 ->
   `IVPhysics2World`). Two viable replacements, in order of verification strength:
   * call `server.dll!CNavMesh::GetGroundHeight` at `0x182C94AE0` with a `CNavMesh*` (needs the
     instance, see open item 10.1);
   * or reproduce the probe shape through the host's own physics trace. Even against a mocked world
     this is strictly better than the current mock, because the current mock returns the Z of the
     **nearest unit/tree/rune** with a `128.0f` fallback (`world_economy_trace.inl:794-817`) — i.e. it
     is not a ground height at all.
2. **`GetNearestNav` is not callable through any interface in this build.**
   In navsystem.dll it has exactly one in-module caller and no export and no interface slot
   (section 3.2). Its real implementation, for the module that actually runs nav queries, is
   `server.dll!0x182C96230` (`VERIFIED (PE)` below). Any "nearest nav area" the host reports today is
   fabricated.
3. **navlib is statically linked into `server.dll`, not `client.dll`** (`VERIFIED (PE)`):
   `server.dll` contains `nav_mesh.cpp` (`0x1843DE40C`), `CNavMesh::GetGroundHeight`
   (`0x1843DEBC0`), `nav_pathfind.cpp` (`0x1843E24BC`), `PathFind_NavAreaBuildPath` (`0x1843E24D0`)
   and `CNavSpace` (`0x183051518`, ...). `client.dll` contains **none** of those strings. So the
   runtime nav contract to hook/replace is the server-side copy:
   `CNavMesh::GetGroundHeight @ 0x182C94AE0` (source line 2583 === navsystem's `0xA17`),
   `CNavMesh::GetNearestNav @ 0x182C96230`, and the `PathFind_NavAreaBuildPath` vprof block at
   `0x182D2627A` (source line 74 === navsystem's `0x4A`).
   Hooking `navsystem.dll`'s copies achieves nothing at runtime: those copies serve nav *generation*.
4. **Dynamic nav blockers exist engine-side.** `NAV_AREA_EXTERNALLY_CREATED`,
   `NAV_AREA_CREATED_BY_OBSTACLE_MGR`, `NAV_AREA_SPLIT_BY_OBSTACLE_MGR`,
   `NAV_AREA_SPLIT_OBS_CONTAINED`, `NAV_AREA_SHOULD_BE_DESTROYED`, `NAV_AREA_DEFORMABLE` are real enum
   bits (`schema_enums_server.gen.hpp:8017-8038`) and `GetNearestNav` has explicit
   `"pending destruction"` / `"split"` rejection messages. So the host's `Nav_AddCircleBlocker` /
   `Nav_AddSegmentBlocker` semantics map onto engine machinery (`CFuncNavBlocker`,
   `CFuncNavObstruction`, `CNavVolume*`), not onto a host-side list — but *driving* them is
   `UNRESOLVED` here (needs the server-side obstacle manager; not visible from navsystem.dll).
5. **Traversability is a profile, not geometry.** If the host exposes "can unit X walk from A to B",
   the verified contract is `INavPathCost` (9 virtuals, 3 abstract) with the
   `m_flMaxClimbUp` / `m_flMaxDropDown` / `m_flStepHeight` gate and the `-1.0f` sentinel. The current
   `Nav_AddDangerPolygon(traversal_cost_multiplier)` has no verified engine counterpart; the closest
   verified primitive is the per-link cost produced by slot 17 with the penalties in section 6.2,
   stacked on top of `CNavArea` flags (`NAV_AREA_*`) that gate the search.

### 8.1 Replace / keep, per host symbol

| Host symbol | Verdict | Replacement |
|---|---|---|
| `Trace_GroundHeight` | **replace** | `server.dll+0x2C94AE0` (`CNavMesh::GetGroundHeight`, probe shape above) or the same probe over the physics trace. The current nearest-unit-Z is wrong by construction. |
| `Trace_RayCastWorld` (ground part) | **replace** | same probe; keep the tree/obstacle part only as a placeholder until a real physics trace exists. |
| `Trace_HasLineOfSight` | **replace when possible** | `GetNearestNav` performs its own LOS through the nav physics interface (`"failed LOS to original point"`); the honest primitive is the physics ray, not a tree-radius test. |
| `Nav_FindSafePath` | **replace in server context** | `server.dll` `PathFind_NavAreaBuildPath` (vprof block `0x182D2627A`, params struct in section 5, profile in section 6.2). Requires the `CNavMesh*` and an `INavPathCost*`. |
| `Nav_AddCircleBlocker` / `Nav_AddSegmentBlocker` | **keep, document as mock** | engine has nav obstacle flags, but no verified callable surface from navsystem.dll. |
| `Nav_AddDangerPolygon` | **keep, document as mock** | no verified counterpart; `CNavPathCost` penalties are global profile values, not per-polygon. |
| `dwGameEntitySystem` / `EntityChunkTableDisp` / `EntityIdentityStride` / `EntityIdentityHandleDisp` | **constants stay, signatures are stale** | see section 9.3 — `0x10` / `0x70` / `0x10` are still the right values, but three of the four byte patterns no longer match this build. |

## 9. Entity system — `CGameEntitySystem` / chunk table / identity (client.dll + server.dll)

### 9.0 Evidence limitation (read this first)

I tried three times to open `client.dll` (109 381 784 bytes) in IDA via MCP `open_database`. Every
attempt ended with the MCP request timing out and then the IDA server restarting
(`Error: MCP tool "execute_python" ... Request timed out` → server restart). No Hex-Rays pseudocode
was ever produced for `client.dll` in this session, and the `.i64` was never saved to disk.

Everything in section 9 is therefore labelled **`VERIFIED (PE)`**: established by reading the
on-disk PE image (section table → RVA, then Capstone 5.0.7 disassembly at instruction boundaries,
function bounds from `.pdata`). It is *not* IDA output. The navsystem facts in sections 1-7 are
`VERIFIED (IDA)` and are unaffected.

### 9.1 The `dwGameEntitySystem` global (`VERIFIED (PE)` on build 6989; fresh note for 6993 below)

> Fresh build 6993 / SR 11269454 (2026-11-24): the 6989 site `0x1818773BB` is now padding
> (`CC CC CC CC CC 40 57 ...`, point-read `fenv-rva-read.txt`). The unique pattern-A match moved to
> `0x181876F2B` with site bytes `48 8B 1D 3E D9 EF 04 48 89 1D AF 02 B5 04 4C 63` (point-read MATCH).
> Resolution: `mov rbx,[rip+0x4EFD93E]` -> **`0x186774870`**,
> mirror `mov [rip+0x4B502AF],rbx` -> `0x1863C71E8`.
> **VERIFIED (live RPM 2026-11-24, PID 2660)**: site bytes live-identical,
> `[base+0x6774870] = 0x4E3087F4000` (heap), mirror slot equal, `GES+0xBC0`
> live `highest=2 / count=2 / flags=0x80000000`.
> Pinned anchors now live in
> `docs/ida_contracts/entity_system.md` (build 6993 header) and
> `source2-dump/fenv-schema/worker/src/probe_patterns.hpp`. The table below is the preserved 6989 evidence.

The vendored signature still matches exactly once in each module (build 6989):

| Module | Pattern site | Resolution | Mirror store | First field read |
|---|---|---|---|---|
| client.dll | `0x1818773BB` (fn `0x181877350-0x1818776F2`) | `mov rbx,[rip+0x4EFE52E]` -> **`0x1867758F0`** | `mov [rip+0x4B50EDF],rbx` -> `0x1863C82A8` | `movsxd r14,[rbx+0xBC0]` |
| server.dll | `0x181B931A8` (fn `0x181B93140-0x181B934E2`) | **`0x18555B040`** | `0x18526C908` | `+0xBC0` |

Client bytes at the site: `48 8b 1d 2e e5 ef 04 48 89 1d df 0e b5 04 4c 63 b3 c0 0b 00 00`.
After the load the code does:

```asm
mov   rbx, [g_pGameEntitySystem]      ; 0x1867758F0
mov   [g_pGameEntitySystemMirror], rbx ; 0x1863C82A8
movsxd r14, dword ptr [rbx + 0xBC0]   ; highest/next entity index
cmp   r14d, dword ptr [rbx + 0xBD0]
jne   ...
test  dword ptr [rbx + 0xBD4], 0x40000000
jne   ...
```

Writers of the global (which is what makes it a singleton, not a per-object field):

| Module | Site | Note |
|---|---|---|
| client.dll | `0x183732390` inside `0x183732340-0x1837323BE` | `new(0x20C0)` at `0x183732376`, ctor `0x18372CED0`, then `mov [0x1867758F0], rax` and `call 0x183739790` |
| client.dll | `0x18373D749` | second store path |
| server.dll | `0x182B3B120` inside `0x182B3B0D0-0x182B3B14E` | same shape |

Observed `CGameEntitySystem` fields (`INFERRED` names):

| Offset | Type | Evidence |
|---|---|---|
| `+0xBC0` | `i32` | `movsxd r14,[rbx+0xBC0]` at `0x1818773C9` |
| `+0xBD0` | `i32` | `cmp r14d,[rbx+0xBD0]` |
| `+0xBD4` | `u32` flags | `test dword [rbx+0xBD4], 0x40000000` |
| `+0xBEC` | `i32` | `mov [rbx+0xBEC],edi` in the initializer |
| `+0xC0A` | `u8` | `mov [rbx+0xC0A],al` in the initializer |
| `+0xCE8` | container | `lea rcx,[rbx+0xCE8]` + `mov edx,0x400` (1024 entries) in the initializer |

### 9.2 Chunk table and identity layout (`VERIFIED (PE)`)

The initializer `client.dll!0x183739790` publishes the chunk array explicitly (unrelated stores elided):

```asm
mov  rbx, rcx                  ; this = CGameEntitySystem
lea  rcx, [rbx + 0xCE8]
mov  edx, 0x400                ; 1024
call <container ctor>
lea  rax, [rbx + 0x10]         ; &this->m_EntityList
test rbx, rbx
cmove rax, r15                 ; (rbx ? &this->m_EntityList : null)
mov  qword ptr [rip + 0x28ECF65], rax   ; -> g_pEntityChunkTable = 0x186026790
```

So:

| Global | Address (VA) | RVA | Meaning |
|---|---|---|---|
| client `g_pEntityChunkTable` | `0x186026790` | `0x6026790` | `&CGameEntitySystem::m_EntityList` = `GES + 0x10`; 3 519 RIP-relative references |
| server `g_pEntityChunkTable` | `0x184EB1C10` | `0x4EB1C10` | same role (load at `0x1804F485F`: `mov r10,[rip+0x49BD3AA]`); 13 026 RIP-relative refs |

Identity lookup, byte-for-byte identical in client and server (`VERIFIED (PE)`):

```asm
; client.dll 0x180604A70-0x180604B2F ; 0x1810ACF90-0x1810AD0C9 ; server.dll 0x1804F4850-0x1804F490F
mov   edx, dword ptr [rcx + 0x10]   ; the CHandle living in the calling object
cmp   edx, -1
je    fail
mov   r10, qword ptr [g_pEntityChunkTable]
test  r10, r10
je    fail
cmp   edx, -2
je    fail
mov   r8d, edx
and   r8d, 0x7FFF                   ; 15-bit entity index
mov   eax, r8d
shr   rax, 9                        ; chunk     = index / 512
mov   ecx, r8d
mov   r11, qword ptr [r10 + rax*8]  ; chunk base
test  r11, r11
je    fail
and   ecx, 0x1FF                    ; slot      = index % 512
imul  rax, rcx, 0x70                ; identity  = chunkBase + slot * 0x70
add   rax, r11
cmp   dword ptr [rax + 0x10], edx   ; identity->m_EntityHandle == handle (full dword)
jne   fail
; caller-dependent tail:
mov   rcx, qword ptr [rax]          ; CEntityInstance* m_pInstance  (identity + 0x00)
mov   rax, qword ptr [rcx]          ; vtable
call  qword ptr [rax + 0xA90]       ; or: jmp qword ptr [rax + 0xB98]
```

Hard numbers that fall out of this and that the host can rely on:

| Fact | Value | Proof |
|---|---|---|
| chunks per entity list | **64** | index mask `0x7FFF` and `>>9` ⇒ 32768 slots = 64 × 512 |
| identities per chunk | **512** | `and 0x1FF` (slot) + `shr 9` (chunk) |
| identity stride | **`0x70`** (112) | `imul rax, rcx, 0x70` |
| `CHandle` bit split | index 15 / serial 17 | `and r8d, 0x7FFF` before the chunk split |
| handle inside identity | **`+0x10`** | `cmp dword ptr [rax+0x10], edx` |
| instance pointer | **`+0x00`** | `mov rcx, qword ptr [rax]` |
| instance vtable | `instance + 0x00` | `mov rax, qword ptr [rcx]` |
| `-1` / `-2` handles | invalid | two explicit `cmp`/`je` guards |

`INFERRED`: `identity+0x10` holding the *full* handle (not just the serial) means an "invalid handle"
test is `identity->m_EntityHandle != handle`, i.e. the host's identity validation must compare all 32
bits, not only the generation.

### 9.3 Why three of the four vendored patterns no longer fire (`VERIFIED (PE)`)

Scanned both modules for the exact `source2-dump/patterns.json` byte signatures:

| Pattern (as vendored) | Hits client | Hits server | Why |
|---|---|---|---|
| `dwGameEntitySystem` = `48 8B 1D ?? ?? ?? ?? 48 89 1D ?? ?? ?? ?? 4C 63 B3` | 1 | 1 | still valid |
| `EntityChunkTableDisp` = `4C 8B 49 ?? 4C 8B C2 48 C1 EA 09` | **0** | **0** | chunk table is now loaded from its own global (`mov r10,[0x186026790]`), not from `[reg+disp]` right before the shift |
| `EntityIdentityStride` = `48 69 C8 ?? ?? ?? ?? 49 03 0C C1` | **0** | **0** | compiler emitted `48 6B C8 70` (`imul r64, r/m64, imm8`) + `49 03 0C D1`, not the `imm32` form |
| `EntityIdentityHandleDisp` = `8B 41 ?? C1 E8 0F` | **0** | **0** | handle is compared whole (`cmp dword [rax+0x10], edx`), the `>>15` serial extraction is gone from this path |

The **values** the resolvers are supposed to produce are still correct (`0x10`, `0x70`, `0x10`); it is
the *signatures* that are stale. Consequence for the host: `resolve_entity_chunk_disp()`,
`resolve_entity_identity_stride()` and `resolve_entity_handle_disp()`
(`third_party/internal-sdk/_patterns.hpp:217-236`) cannot succeed on this build as written, so
`ScanLiveEntityChunksLocked` is running on fallbacks (or silently on zeros). Verified replacement
anchors (no code changed here, per instructions):

```c
/* client.dll */                 /* server.dll */
chunkTable = *(uint64_t*)(base + 0x6026790);   /* or *(uint64_t*)(GES + 0x10) */
/* server.dll */                 chunkTable = *(uint64_t*)(base + 0x4EB1C10);
uint32_t h      = *(uint32_t*)(entity + 0x10);          /* CHandle */
uint32_t idx    = h & 0x7FFF;
uint32_t chunk  = idx >> 9;
uint32_t slot   = idx & 0x1FF;
uint8_t *ident  = *(uint8_t**)(chunkTable + 8*chunk) + 0x70*slot;
if (!ident || *(uint32_t*)(ident + 0x10) != h) return nullptr;
void *instance  = *(void**)ident;
```

Pattern-side fix candidates (byte-level): `48 6B C8 70 49 03 0C D1` for the stride, and
`C7`-free `cmp dword ptr [r.. + 0x10], ..` is not a usable signature — the handle displacement is
better taken as `0x10` from the chunk code (which is stable because the mask/shift idiom is) than
resolved independently.

### 9.4 Map/entity iteration

* The verified code paths are **per-handle lookups**, not whole-map iteration. The host's
  `ScanLiveEntityChunksLocked` (64 chunks × 512 identities) is *structurally consistent* with the
  masks above, but no verified iteration bound (loop limit) was found in this pass.
* `server.dll 0x1804F48CF...` shows a fallback path iterating a container of **64-byte** nodes:
  `mov rcx,[r9+8]; mov rcx,[rcx+0x110]; mov rax,[rcx+8]; movsxd rdx,[rcx]; shl rdx,6; add rdx,rax`.
  `INFERRED`: that is the per-class ("by class name") entity list, node size `0x40`.
* Client-side `NavSystem001`: the string exists at `client.dll!0x185230238` (`.rdata`), but a full scan
  of `.text` for `lea reg,[rip+...]` pointing at it returns **0 references**. So the client does not
  reference it by a direct `lea`; it is a name-table string, exactly the trap described in
  `interfaces.md:62-80`. `UNRESOLVED`: whether the client ever calls
  `CreateInterface("NavSystem001")` at runtime (would need IDA xrefs or a runtime watch).

## 10. Open items / next checks

| Item | Status | Next measurable check |
|---|---|---|
| `CNavMesh*` instance for `server.dll+0x2C94AE0` | `UNRESOLVED` | find the caller of `GetGroundHeight` in server.dll (the `GetNearestNav` at `0x182C96230` calls it) and take its `rcx`; that is the mesh |
| `PathFind_NavAreaBuildPath` true entry in server.dll | `UNRESOLVED` | the vprof block sits in `.pdata` chunk `0x182D26259-0x182D263D4`; the entry is an earlier chunk — needs IDA function chunk merging |
| `NAV_AREA_*` bit mapping for `CNavArea+0x40` vs `+0x48` | `UNRESOLVED` | decompile the nav-graph deserializer (`navsystem 0x180016B90`) writes |
| `CNavSystem` slot 0/1/8/12 semantics | `INFERRED` | RTTI of `qword_18013CA30` + call sites of slot 12 |
| `Nav_AddCircleBlocker` engine equivalent | `UNRESOLVED` | server.dll nav obstacle manager pass |
| client.dll Hex-Rays confirmation of 9.1-9.4 | blocked by environment | re-open on a machine with enough RAM; `idat` on a 109 MB DLL killed the MCP host 3/3 times |
| whole-map iteration bound (64) | `INFERRED` from masks | find the loop that walks `chunkTable[0..N)` in client.dll |
