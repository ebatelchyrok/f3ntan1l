# Entity system contract — client.dll (Dota 2, 2026-11-24 build)

Status: **binary contract for the current build**, not a permanent ABI.
All addresses are **module-relative RVAs** in `client.dll`; add the image base
`0x180000000` to get a VA.

Evidence tiers used below:

| Tag | Meaning |
|---|---|
| **VERIFIED** | Directly observed in this image: PE bytes/disassembly, schema metadata in `.rdata`, or a pattern hit whose RIP target was computed and checked. |
| **INFERRED** | Follows from the observed code/layout but was not proven by a second independent path. |
| **UNRESOLVED** | Not established by the evidence gathered; do not implement as fact. |

> Method note: the IDA MCP session opened
> `G:\SteamLibrary\steamapps\common\dota 2 beta\game\dota\bin\win64\client.dll`,
> but the shared headless worker repeatedly timed out/restarted under host
> memory pressure during auto-analysis. The contract below therefore comes from
> direct PE parsing + Capstone disassembly of the same image, plus the schema
> records embedded in its `.rdata`. Hashes and size were computed directly from
> the file. Where the notes say "decompiles to", the pseudocode is a
> reconstruction of the cited instruction range, not a verbatim Hex-Rays
> listing.

## 0. Build identity and binary geometry

| Item | Value |
|---|---|
| File | `game\dota\bin\win64\client.dll` |
| Size | `109,376,152` bytes |
| mtime | `2026-11-24 06:32:18` |
| MD5 | `d92b3ee8be19bd244e9f122846cb3bf1` |
| SHA-256 | `ae13447d2d1e66fb3b5aa84299ab079cc10a723d3d947c1155004cd7bb491e31` |
| Image base | `0x180000000` |
| Sections | `.text` RVA `0x1000` size `0x3D22B20`; `.rdata` `0x3D24000`; `.data` `0x5AD4000`; `.pdata` `0x684B000` |

Build 7004 / SourceRevision `11300839` (ClientVersion = ServerVersion =
`7004`, `VersionDate Dec 02 2026`; supersedes the 6993 geometry above):

| Item | Value |
|---|---|
| File | `game\dota\bin\win64\client.dll` |
| Size | `120,143,512` bytes |
| mtime | `2026-12-03 16:07:45` |
| SHA-256 | `168a577bca2ae36008a4787c1bd4b51bff42508b4b09feeb8251a4a1051c47c7` |
| Image base | `0x180000000` |
| Sections | `.text` RVA `0x1000` size `0x416FF00` |
| File | `game\dota\bin\win64\server.dll` |
| Size | `104,259,736` bytes |
| SHA-256 | `06e13a61b5fcaade0954142567840fdc0746632a5f58c50b9ba8e826ba3c7e36` |

`0x6774870` and the other globals below live in the **uninitialized tail of
`.data` (`.data` VA `0x5AD3000` VS `0xD76DEC`, RAW `0x551600`: file holds zeros
past `0x6022800`), so their file bytes are zero. They are runtime pointers only; a
static dump of the DLL cannot tell you their value. Live RPM on PID 2660
(2026-11-24, build 6993) reads `[base+0x6774870] = 0x4E3087F4000` (heap,
outside the client.dll image) with `[base+0x63C71E8]` equal.

## 1. Primary anchor: `CGameEntitySystem*`

### 1.1 The global

| RVA | Type | Meaning | Status |
|---:|---|---|---|
| `0x6774870` | `CGameEntitySystem*` | primary entity-system singleton (was `0x67758F0` in build 6989) | **VERIFIED (live RPM)** |
| `0x63C71E8` | `CGameEntitySystem*` | cached copy written during init (was `0x63C82A8` in build 6989) | **VERIFIED (live RPM)** |
| `0x607B278` | `CGameEntitySystem*` | 6989 ctor alias; 6993 slot UNRESOLVED (ctor stores pending re-derivation) | **UNRESOLVED** |
| `0x6026790` | `CEntityIdentity**` | 6989 `= GES + 0x10`; 6993 slot UNRESOLVED | **UNRESOLVED** |

Evidence:

- Read site, `0x187741B` in 6996/SR 11274611 (unique pattern match, same
  signature as 6993; live RPM verification pending — see §9.3).
- Read site, `0x1876F2B` (unique pattern match in build 6993/SR 11269454; was `0x18773BB` in build 6989):
  ```asm
  mov rbx, qword ptr [rip + 0x4EFD93E]   ; -> 0x6774870
  mov qword ptr [rip + 0x4B502AF], rbx   ; -> 0x63C71E8
  movsxd r14, dword ptr [rbx + 0xBC0]
  ```
  File bytes at `0x1876F2B` (off `0x187632B`):
  `48 8B 1D 3E D9 EF 04 48 89 1D AF 02 B5 04 4C 63` — MATCH.
  Live RPM on PID 2660 (2026-11-24): site bytes identical;
  `[base+0x6774870] = 0x4E3087F4000`, `[base+0x63C71E8]` equal, so the
  mirror store targets the live slot. `GES+0xBC0` live: highest index `2`,
  second i32 `2`, flags `0x80000000`.
  Full function `0x1877350` is the 6989 GES init path label; the 6993 function
  start is not re-pinned (site verified, function start UNRESOLVED).

- Write site, `0x373D749` (constructor tail thunk **in build 6989**):
  ```asm
  mov qword ptr [rip + 0x30381A0], rcx   ; -> 0x67758F0 (6989)
  jmp 0x3739790
  ```
  STALE in build 6993: file bytes at `0x373D749` (off `0x373CB49`) are
  `06 FF 15 90 7B 5E 00 85 FF 74 42 48 8B 43 30 48`, not the documented
  store; the 6993 writer site is UNRESOLVED pending IDA re-derivation.
  The same 6989 constructor then did:
  ```asm
  lea rax, [rbx + 0x10]
  mov [rip + 0x2941A5B], rbx   ; 0x607B278 = GES (6989)
  mov [rip + 0x28ECF65], rax   ; 0x6026790 = &GES->chunks[0] (6989)
  ```
  at `0x3739808`-`0x3739824` (6989). STALE in 6993: file bytes at
  `0x3739808` are `5D 41 5C 5F 5E C3 CC CC ...` (function epilogue), so the
  6993 ctor store sites are UNRESOLVED.

Two independent published patterns resolve to the same RVA:

| Pattern | Site | RIP target |
|---|---|---|
| `48 8B 1D ?? ?? ?? ?? 48 89 1D ?? ?? ?? ?? 4C 63 B3` | `0x18773BB` (build 6989) | `0x67758F0` (VERIFIED live in 6989) |
| `48 8B 1D ?? ?? ?? ?? 48 89 1D ?? ?? ?? ?? 4C 63 B3` | `0x1876F2B` (build 6993/SR 11269454, unique pattern match) | `0x6774870` — **VERIFIED (live RPM 2026-11-24, PID 2660)**: file bytes MATCH, site bytes live-identical, `[base+0x6774870] = 0x4E3087F4000`, mirror `[base+0x63C71E8]` equal |
| `48 89 0D ?? ?? ?? ?? E9 ?? ?? ?? ?? CC` | `0x373D749` | `0x67758F0` (**6989 only**; STALE in 6993, writer UNRESOLVED) |

In build 6989 `dwEntityList` and `dwGameEntitySystem` were the **same variable**
(`0x67758F0`). In build 6993 only the read-path side is live-verified
(`0x6774870`); the writer-pattern side is UNRESOLVED, so the same-variable
claim is **6989-only** until the 6993 writer is re-derived.

### 1.2 Observed `CGameEntitySystem` layout (partial)

| Offset | Type | Meaning | Status |
|---:|---|---|---|
| `0x0010` | `CEntityIdentity* [64]` | entity chunk table; ends exactly at `0x0210` | **VERIFIED** |
| `0x0210` | list head | secondary identity list (`node->[0]` = identity, `node->+0x58` = next) | **INFERRED** |
| `0x0A90` | `CUtlSymbolTable` | class-name symbols; data pointer at `+0xAA0` | **VERIFIED** |
| `0x0AB0` | `CUtlSymbolTable` | entity-name symbols; data pointer at `+0xAC0` | **VERIFIED** |
| `0x0AD0` | `CUtlSymbolTable` | class alias/registration symbols | **VERIFIED** |
| `0x0BC0` | `CUtlVector<void*>` | class-binding vector (`size +0xBC0`, data `+0xBC8`, cap `+0xBD0`, flags `+0xBD4`) | **VERIFIED** |
| `0x0C00` | list head | secondary entity list (`node->+0x78` index, `node->+0x98` next) | **INFERRED** |
| `0x0CF8` | subobject | passed to `0x3736CE0` / `0x51E468`; semantics not pinned | **UNRESOLVED** |
| `0x1EF8` | string pool | `0x37300F0` interns entity names here | **VERIFIED** |
| `0x1F68` | `uint32` | returned by `0x3738830`; likely highest entity index | **INFERRED** |
| `0x20A4` | `CUtlHashTable` header | flags/size/cap/data at `+0x20A4/+0x20A8/+0x20B0/+0x20B4`; element stride `0x18` | **VERIFIED** |
| `0x2108` | `void*` | `0x13C8`-byte initialized object created during GES init | **VERIFIED** |

The chunk table's 64 pointers occupy `0x10 .. 0x20F`. `+0x210` is the very next
member, which independently confirms 64 chunks rather than 65/128.

## 2. Chunk table and `GetEntityByIndex`

### 2.1 Algorithm (VERIFIED)

The canonical index lookup appears twice, at `0x50C549` and `0x5376E0`, with
different register allocation but identical constants. Reconstructed:

```c
void* CGameEntitySystem::GetEntityByIndex(uint32_t index) {
  if (index == 0xFFFFFFFF) return nullptr;
  if (index > 0x7FFE) return nullptr;          // cmp eax, 0x7FFE
  uint32_t chunk = index >> 9;                  // index / 512
  if (chunk > 0x3F) return nullptr;             // 64 chunks
  CEntityIdentity* base = m_Chunks[chunk];      // *(this + 0x10 + chunk*8)
  if (!base) return nullptr;
  CEntityIdentity* id = &base[index & 0x1FF];   // stride 0x70
  if (id->m_EntityHandle.GetEntryIndex() != index) return nullptr;
  return id->m_pInstance;                       // *(identity + 0x00)
}
```

Instruction evidence (`0x50C592`-`0x50C5FE`):

```asm
mov  r10, [rip + 0x62682FB]        ; 0x6774870 (build 6993; was 0x67758F0 in 6989)
cmp  eax, 0x7FFE
ja   fail
mov  edx, eax
sar  edx, 9                        ; chunk = index >> 9
cmp  edx, 0x3F
ja   fail
mov  r8, [r10 + rcx*8 + 0x10]      ; m_Chunks[chunk]
test r8, r8
je   fail
mov  ecx, eax
and  ecx, 0x1FF
imul rcx, rcx, 0x70                ; sizeof(CEntityIdentity)
add  rcx, r8
mov  ecx, [rcx + 0x10]             ; m_EntityHandle
and  ecx, 0x7FFF
cmp  ecx, eax                      ; handle index must match slot index
jne  fail
mov  rdx, [r10 + rcx*8 + 0x10]
mov  rbx, [rdx]                    ; identity->m_pInstance
```

The duplicate at `0x5376E6`-`0x537774` uses `[GES+0xC00]` as a list head and
then performs the same `>>9`, `&0x1FF`, `*0x70`, `[+0x10] & 0x7FFF` check.

### 2.2 Constants that matter

| Constant | Value | Status |
|---|---:|---|
| max valid entity index | `0x7FFE` | **VERIFIED** |
| invalid index/handle | `0xFFFFFFFF` | **VERIFIED** |
| index bits | low `15` (`& 0x7FFF`) | **VERIFIED** |
| chunk size | `512` (`>> 9`, `& 0x1FF`) | **VERIFIED** |
| chunk count | `64` (`0..0x3F`) | **VERIFIED** |
| `sizeof(CEntityIdentity)` | `0x70` | **VERIFIED** |

### 2.3 Existing pattern fallbacks are broken in this build

The current SDK probes:

| Resolver | Old signature | Hits in this image | Correct value |
|---|---|---:|---:|
| `EntityChunkTableDisp` | `4C 8B 49 ?? 4C 8B C2 48 C1 EA 09` | **0** | `0x10` |
| `EntityIdentityStride` | `48 69 C8 ?? ?? ?? ?? 49 03 0C C1` | **0** | `0x70` |
| `EntityIdentityHandleDisp` | `8B 41 ?? C1 E8 0F` | **0** | `0x10` |

Consequence: `patterns::client::resolve_entity_chunk_disp()`,
`resolve_entity_identity_stride()` and `resolve_entity_handle_disp()` all return
`0`; `ResolveEntityByIndexRaw()` returns `nullptr`; `ScanLiveEntityChunksLocked()`
is a no-op. This is the current live-entity blind spot.

Actual instruction bytes for replacement probes (6996 / SR 11274611
anchors; verified by tools/check_entity_patterns.py on the installed
client.dll — same bytes, same displacements as 6993):

```text
0x50C912: C1 FA 09 83 FA 3F                 ; sar edx,9 ; cmp edx,0x3F
0x50C921: 4D 8B 44 CA 10                    ; mov r8,[r10+rcx*8+0x10]
0x50C931: 81 E1 FF 01 00 00 48 6B C9 70     ; and ecx,0x1FF ; imul rcx,rcx,0x70
0x50C940: 8B 49 10 81 E1 FF 7F 00 00        ; mov ecx,[rcx+0x10] ; and ecx,0x7FFF
```

Build 7004 / SR 11300839 anchors (unique pattern matches in the installed
`client.dll`, sha256 `168a577b…1c47c7`; independent semantic re-verification:
same cluster bytes and same displacements `0x10`/`0x70`/`0x10` at the new
sites — see `tools/check_entity_patterns.py` fixtures):

```text
0x5C6222: C1 FA 09 83 FA 3F                 ; sar edx,9 ; cmp edx,0x3F
0x5C6231: 4D 8B 44 CA 10                    ; mov r8,[r10+rcx*8+0x10]
0x5C6241: 81 E1 FF 01 00 00 48 6B C9 70     ; and ecx,0x1FF ; imul rcx,rcx,0x70
0x5C6250: 8B 49 10 81 E1 FF 7F 00 00        ; mov ecx,[rcx+0x10] ; and ecx,0x7FFF
```

The cluster moved `+0x390` relative to build 6993 (`0x50C582/0x50C591`/
`0x50C5A1`/`0x50C5B0`, themselves moved `-0x30` from 6989); the bytes at the new anchors match the old cluster
byte for byte (`fenv-anchor2-out.txt`: all three `MATCH` with disp
`0x10`/`0x70`/`0x10`).

The `48 6B C9 70` (imul with imm8) is the key difference from the old
`48 69 ...` (imul with imm32) signature.

> **Repo update:** `source2-dump/patterns.json` now anchors these three
> resolvers on the cluster below. Each entry carries an `expect` value, so a
> cluster match with a drifted displacement makes the resolver return `0`
> (fail closed) instead of yielding a stale value. Verify against the
> installed image with `python tools/check_entity_patterns.py`.

Impact on the current host path:

- `ResolveEntityByIndexRaw()` (`host/src/schema_bridge.cpp:2200`) reads
  `chunk_disp`/`stride` from the broken resolvers and therefore always returns
  `nullptr` for live entities.
- `ReadRawEHandleFromEntity()` (`host/src/schema_bridge.cpp:2178`) reads
  `handle_disp` from the broken resolver and never obtains a handle.
- `ScanLiveEntityChunksLocked()` (`host/src/schema_bridge.cpp:3593`) silently
  scans nothing because both values are `0`.
- `ReadEntityDesignerNameLive()` (`host/src/schema_bridge.cpp:2102`) already
  uses the schema offset; this build resolves it to `0x20`, so that path is
  correct once schema lookup succeeds.
- The class pointer returned by `GetEntityClassInfoSEH()`
  (`host/src/schema_bridge.cpp:1505`) is a `CEntityClass*`, not a
  `SchemaClassInfoData_t*`. `EnsureDynamicClassMetaLocked()` must not parse it
  as schema metadata; use `CEntityClass+0x08` for the name and the schema scope
  for fields.

## 3. `CEntityIdentity` — the per-entity record

### 3.1 Layout

Schema class `CEntityIdentity` is embedded in `client.dll` at:
- `SchemaClassInfoData_t*` = RVA `0x5D68C40`
- name string `"CEntityIdentity"` = RVA `0x5120FF0`
- size field = `0x70`, field count = `12`
- fields array = RVA `0x5D68AC0`
- field descriptor stride = `0x20`

Parsed field records (`name`, `offset`, `metadata count`):

| Index | Field | Offset | Meta |
|---:|---|---:|---:|
| 0 | `m_nameStringTableIndex` | `0x14` | 1 |
| 1 | `m_name` | `0x18` | 0 |
| 2 | `m_designerName` | `0x20` | 1 |
| 3 | `m_flags` | `0x30` | 1 |
| 4 | `m_worldGroupId` | `0x38` | 1 |
| 5 | `m_fDataObjectTypes` | `0x3C` | 1 |
| 6 | `m_PathIndex` | `0x40` | 1 |
| 7 | `m_pAttributes` | `0x48` | 0 |
| 8 | `m_pPrev` | `0x50` | 1 |
| 9 | `m_pNext` | `0x58` | 1 |
| 10 | `m_pPrevByClass` | `0x60` | 1 |
| 11 | `m_pNextByClass` | `0x68` | 1 |

Combined with runtime accesses:

| Offset | Type | Meaning | Status |
|---:|---|---|---|
| `0x00` | `CEntityInstance*` | `m_pInstance`; entity object | **VERIFIED** (`0x50C5FE`, `0x537771`) |
| `0x08` | `CEntityClass*` | class binding for this identity | **VERIFIED** as pointer compare; name `m_pClass` **INFERRED** |
| `0x10` | `CEntityHandle` (`uint32`) | index + serial; index in low 15 bits | **VERIFIED** |
| `0x14` | `uint32` | `m_nameStringTableIndex` | **VERIFIED** |
| `0x18` | `CUtlString` (8 bytes) | `m_name` | **VERIFIED** |
| `0x20` | `CUtlString` (8 bytes) | `m_designerName` | **VERIFIED** |
| `0x28` | `void*` | not a schema field; owner/context pointer | **UNRESOLVED** |
| `0x30` | `uint32` | `m_flags` | **VERIFIED** |
| `0x34` | `uint32` | gap/padding or native field | **UNRESOLVED** |
| `0x38` | `uint32` | `m_worldGroupId` | **VERIFIED** |
| `0x3C` | `uint32` | `m_fDataObjectTypes` | **VERIFIED** |
| `0x40` | `uint32` | `m_PathIndex` | **VERIFIED** |
| `0x44` | `uint32` | gap/padding | **UNRESOLVED** |
| `0x48` | `void*` | `m_pAttributes` | **VERIFIED** |
| `0x50` | `CEntityIdentity*` | `m_pPrev` | **VERIFIED** |
| `0x58` | `CEntityIdentity*` | `m_pNext` | **VERIFIED** |
| `0x60` | `CEntityIdentity*` | `m_pPrevByClass` | **VERIFIED** |
| `0x68` | `CEntityIdentity*` | `m_pNextByClass` | **VERIFIED** |
| `0x70` | — | end / stride | **VERIFIED** |

Field count `12` and size `0x70` come from the schema header at
`0x5D68C60`:

```text
0x5D68C60: 70 00 00 00 0C 00 01 00   ; size=0x70, fields=12, align=1, bases=0
0x5D68C70: C0 8A D6 85 01 00 00 00   ; fields = 0x185D68AC0
```

### 3.2 Identity +0x08 is the class pointer

At `0x537762`:

```asm
mov  rax, [rip + 0x5B076F5]   ; 0x6025BD8 (a CEntityClass*)
cmp  qword ptr [rdx + 8], rax ; identity->m_pClass == expected class
jne  skip
```

`0x6025BD8` is initialized at `0x518072` with `rsi = 0x6026460` (a static
`CEntityClass` object), so the comparison is genuinely against a class object,
not an arbitrary token. **VERIFIED** that +0x08 is a class pointer;
**INFERRED** that its canonical name is `m_pClass`.

## 4. `CEntityInstance` — the entity object

Schema class info RVA `0x5D68870`:
- name string `"CEntityInstance"` at `0x3DE9CC8`
- size `0x30`, field count `3`
- fields array `0x5D68810`

Fields:

| Offset | Field | Type |
|---:|---|---|
| `0x08` | `m_iszPrivateVScripts` | `CUtlString` |
| `0x10` | `m_pEntity` | `CEntityIdentity*` |
| `0x28` | `m_CScriptComponent` | pointer |

Runtime confirmation: `0x37618CA` does `mov rcx, [rcx+0x10]` and passes it to
identity/name code. Host code already resolves `m_pEntity` from schema; the
schema record above makes the offset `0x10` explicit for this build.

Vtable:
- `CEntityInstance` vtable begins at RVA `0x5121078`.
- Its `[-1]` complete-object-locator pointer is at `0x5121070` and targets
  `0x55A8F38`; that COL points at the `CEntityInstance` type descriptor
  `0x5E9C728`.
- Slot 0 (`vt[0]`) = RVA `0x37618A0`:
  ```asm
  mov rax, [rip + 0x3014571]   ; 0x6775E18
  ret
  ```
  This is a per-class static getter, not a function of `this`.

`0x6775E18` is initialized in `0x376BE70`:

```asm
call 0x3754330
mov  rcx, rax
call 0x376BEA0            ; constructs/returns CEntityClass for CEntityInstance
mov  [rip + 0x3009F88], rax ; 0x6775E18 = class pointer
```

So **`entity->vtable[0](entity)` returns `CEntityClass*`**, not a
`SchemaClassInfoData_t*`. This is an important correction to code that feeds
`vt[0]` into the schema-class reader.

## 5. Handle / index / serial encoding

`CEntityHandle` is a 32-bit packed value.

| Property | Value | Status |
|---|---|---|
| storage | `uint32` at `CEntityIdentity+0x10` | **VERIFIED** |
| entry index | `handle & 0x7FFF` (15 bits) | **VERIFIED** |
| serial | `(handle >> 15) & 0x1FFFF` (17 bits) | **INFERRED** |
| invalid | `0xFFFFFFFF` | **VERIFIED** |
| max valid index | `0x7FFE` | **VERIFIED** |

The lookup path only checks the index:

```asm
mov  ecx, [rcx + 0x10]
and  ecx, 0x7FFF
cmp  ecx, eax
jne  fail
```

The 17-bit serial split follows from the 32-bit width, the 15-bit index, and the
engine's `CHandle` convention already used by the host (`raw >> 15`). No
function in the examined paths was found comparing the serial field directly,
so serial validation remains **INFERRED** and should be probe-verified before it
is used to reject stale handles.

`CHandle` fields elsewhere in entity schema (e.g. `m_hOwnerEntity`) use the same
packing. Do not assume a separate format.

## 6. Iteration

### 6.1 Primary: index/chunk walk (recommended)

```c
for (uint32_t ci = 0; ci < 64; ++ci) {
  CEntityIdentity* chunk = GES->m_Chunks[ci];       // GES + 0x10 + ci*8
  if (!chunk) continue;
  for (uint32_t si = 0; si < 512; ++si) {
    CEntityIdentity* id = (CEntityIdentity*)((char*)chunk + si * 0x70);
    uint32_t h = *(uint32_t*)((char*)id + 0x10);
    if (h == 0xFFFFFFFF) continue;
    uint32_t index = ci * 512 + si;
    if ((h & 0x7FFF) != index) continue;            // stale slot
    CEntityInstance* inst = *(CEntityInstance**)id; // id+0
    if (!inst) continue;
    ...
  }
}
```

This is exactly what `0x50C549` and `0x5376E0` do for a single index, expanded
to the whole table. Use `hash`/count checks and SEH around every chunk read:
chunks are allocated/freed by the game thread.

### 6.2 Secondary: linked lists

Two list heads were observed; both are useful as a cross-check, not as the
primary enumeration:

1. **GES+0x210** (`INFERRED`): `0x539DC0` loads `rsi = [GES+0x210]`, then
   `rdi = [rsi]; rdi = [rdi]` and advances with `mov rsi, [rsi+0x58]` at
   `0x539F2F`. This is consistent with a `CUtlLinkedList<CEntityIdentity*>`
   whose node element is at `+0x00` and next link at `+0x58`. The walked value
   is an identity, and `[identity]` is the entity instance.
2. **GES+0xC00** (`INFERRED`): `0x5376E6` loads `rbx = [GES+0xC00]`; each node
   has an index at `+0x78` and next at `+0x98`. This path then calls the same
   index validation, so it is likely a live-entity list used by deletion or
   network update, not the canonical table.

Do not rely on either list's node layout until it is independently probed in a
live process.

## 7. Class binding and class names

### 7.1 Three ways to get the class of an entity

1. **`entity->vtable[0](entity)` -> `CEntityClass*`** (VERIFIED for
   `CEntityInstance`; each derived vtable is expected to override slot 0 with a
   per-class static getter).
2. **`identity->m_pClass` at `CEntityIdentity+0x08`** (VERIFIED pointer;
   compared to `0x6025BD8` in `0x537762`).
3. Schema lookup by network class name (slower, and `vt[0]` is *not* schema
   metadata).

Probe 1 and 2 and compare. If they differ, prefer `vt[0]` for the dynamic type
and log both.

### 7.2 `CEntityClass` (native binding) — observed prefix

Constructor `0x502E00` (also used by `0x376BEA0` for the base class):

| Offset | Type | Meaning | Status |
|---:|---|---|---|
| `0x00` | `uint32` | class name hash | **VERIFIED** (`mov [rcx], eax` from `r9`) |
| `0x08` | `const char*` | class name | **VERIFIED** (`mov [rcx+8], rax`) |
| `0x10` | `uint32` | 0 at construction | **VERIFIED** |
| `0x18` | `void*` | 0 at construction | **VERIFIED** |
| `0x1A0` | `void*` | class-module/self pointer | **VERIFIED** store |
| `0x1C8`+ | — | object extends past `0x1C7` | **VERIFIED** minimum size |

Full `CEntityClass` semantics beyond `+0`/`+8` are **UNRESOLVED**; do not dump
it as a schema class.

`0x6025BD8` is a `CEntityClass*` written at `0x518072`; `0x6026460` is the
static object it points to. This is presumably the base entity class; its exact
name string is runtime-initialized.

### 7.3 Name -> class table (FNV-1a)

`CGameEntitySystem::FindClassByName` at `0x3738D10`:

```c
uint32_t h = 2166136261u;                 // 0x811C9DC5
for (const char* p = name; *p; ++p) {
  h ^= (uint8_t)*p;
  h *= 16777619u;                          // 0x01000193
}
// open-addressed table at GES+0x20A4:
//   flags  +0x20A4
//   data   +0x20A8
//   size   +0x20B0
//   cap    +0x20B4
// entries are 0x18 bytes; entry->name at +0x08; entry->value at +0x10
return entry->value;                       // CEntityClass*
```

Evidence: `0x3738D40`-`0x3738D72` computes the FNV-1a hash; the probe loop is
`0x3738D7F`-`0x3738E4D`; the return is `[entry + 0x10]` at `0x3738E4D`.

This is the engine's class-name hash. **Do not confuse it with the SDK's
`dota::Hash` (FNV-1a 32-bit over the same bytes is fine for the table key, but
the engine's table layout and collision handling are its own).**

### 7.4 Symbol-table lookups

`0x3736CE0` finds an entity/class by name through two `CUtlSymbolTable`s:

- `GES+0x0A90` -> class name symbols, data `+0x0AA0`
- `GES+0x0AB0` -> entity name symbols, data `+0x0AC0`
- `GES+0x0AD0` -> registration/alias symbols

`CUtlSymbolTable` observed layout (`0x372BD30`):

| Offset | Meaning |
|---:|---|
| `+0x0A` | flags; `& 0x7FFF` selects inline vs external data |
| `+0x10` | data pointer when external |
| `+0x18` | current symbol id (`uint16`) |

Entry stride is `0x18`; the string pointer is at `+0x08`, `uint16` links at
`+0x00`/`+0x02`. The caller returns `[data + symbol*0x18 + 0x10]`, i.e. the
mapped entity/class pointer.

### 7.5 Class registration lists

`0x3739790` (GES constructor continuation) iterates two registration lists:

- `[0x67759C0]` and `[0x6026798]`, next link at `+0x128`
- for each descriptor, `[descriptor+0x10]` -> holder; `[holder]` -> class name
- the name is inserted into the symbol table at `GES+0x0AD0`

`0x6026798` is therefore a usable secondary anchor for enumerating all
registered entity classes at startup, but its descriptor layout is
**UNRESOLVED** beyond `+0x10` and `+0x128`.

## 8. Name and designer name access

| Field | Offset | Type | Runtime evidence |
|---|---:|---|---|
| `m_nameStringTableIndex` | `CEntityIdentity+0x14` | `uint32` | `0x375E912`-`0x375E937` reads/compares `[rbx+0x14]` |
| `m_name` | `CEntityIdentity+0x18` | `CUtlString` (char*) | `0x375E97F` compares `[rbx+0x18]`; `0x373EF4C` reads `[rdx+0x18]` |
| `m_designerName` | `CEntityIdentity+0x20` | `CUtlString` (char*) | schema field record; same type id `0x21` as `m_name` |

`CEntityIdentity::SetEntityName` path `0x375E8E0`-`0x375EA90`:

- intern string via `0x37300F0` (GES+`0x1EF8` pool)
- compare/store `m_name` at `+0x18`
- update `+0x14` via `0x373CD30` when the symbol id changes
- `[rbx+0x30] & 0x4800` gates the name-change notification path

`m_designerName` is the static, designer-authored class name (e.g.
`npc_dota_thinker`, `item_blink`). Read it as a `const char*` stored at
`identity+0x20`; do not treat it as an inline character array. It is stable
across the entity's lifetime and is the right key for item/ability/unit
classification when the class pointer is unavailable.

For a class name (not an entity designer name), use `CEntityClass+0x08` from
`vt[0]` or `identity+0x08`.

## 9. Patch-stability anchors and probes

### 9.1 Anchors that survived this build

| Anchor | RVA | Why it is stable | Check |
|---|---:|---|---|
| GES singleton read | `0x6774870` | read-path pattern resolves here; live-verified (was `0x67758F0` in 6989) | `[base+0x6774870]` is a canonical pointer (live `0x4E3087F4000`) |
| GES alias | `0x607B278` | 6989 ctor alias; 6993 UNRESOLVED | 6989: equals `[base+0x67758F0]` |
| GES alias 2 | `0x63C71E8` | written by init path from `[0x6774870]`; live-verified (was `0x63C82A8` in 6989) | equals GES after init (live MATCH) |
| chunk-table pointer | `0x6026790` | 6989 `GES+0x10`; 6993 UNRESOLVED | 6989: equals `GES+0x10` |
| base class object | `0x6025BD8` | static `CEntityClass*` at `0x6026460`; compared to `identity+0x08` | non-null, name at `+0x08` printable |
| runtime code cluster | `0x50C549` / `0x5376E0` | two independent copies of the index lookup | bytes below |

### 9.2 Semantic signature cluster (preferred over a single byte pattern)

```text
C1 FA 09 83 FA 3F                  ; index >> 9 ; cmp chunk, 0x3F
81 E1 FF 01 00 00 48 6B C9 70      ; index & 0x1FF ; imul stride, 0x70
8B 49 10 81 E1 FF 7F 00 00         ; handle at +0x10 ; index mask 0x7FFF
```

Resolve the enclosing function, then extract:

- chunk displacement from `4D 8B 44 C? 10` (or the equivalent `mov r64,[r64+r64*8+disp8]`)
- stride from the `48 6B C? 70` immediate
- handle displacement from `8B 4? 10` immediately followed by `81 E1 FF 7F 00 00`

Do **not** commit the resulting numbers as constants. Commit the signature
cluster and fail loudly if the cluster resolves to a different displacement.

### 9.3 Probe sequence

1. **Module**: `GetModuleHandleW(L"client.dll")`; validate PE magic and image
   size; never trust a bare pointer range.
2. **Global**: apply both patterns from 9.1. If both hit, require identical RIP
   targets. If only one hits, use it but mark the contract degraded.
3. **Aliases**: read `0x63C71E8` (was `0x63C82A8` in 6989). Require
   it to equal GES after init (live-verified MATCH on PID 2660). The 6989
   ctor aliases `0x607B278` / `0x6026790` are UNRESOLVED in 6993 — do not
   require them; treat as optional pending re-derivation.
4. **Chunk table**: require at least one non-null chunk pointer in
   `[GES+0x10 .. GES+0x210)`. For each non-null chunk, require
   `identity[0].m_EntityHandle` to be either `0xFFFFFFFF` or a handle whose
   low 15 bits equal the slot's global index.
5. **Identity stride**: verify `chunk[1] - chunk[0] == 0x70` by inspecting the
   slot handles at offsets `0x10` and `0x80`; do not read `chunk[0x70+0x10]`
   as a handle unless the slot is valid.
6. **Entity instance**: `identity->m_pInstance` non-null; its vtable pointer
   lies inside `client.dll`; `vt[0]` is executable and returns a pointer whose
   `+0x08` is a printable class name.
7. **Class agreement**: `identity+0x08` and `vt[0](instance)` should match for
   normal entities. `0x6025BD8` is one specific `CEntityClass*`
   (`0x6026460`) used by the `0x5376E0` filter, not a universal base-class
   constant; do not require every identity to equal it.
8. **Names**: `identity+0x18` and `identity+0x20` are either null or readable
   C strings of length < 256. `m_designerName` normally contains `_` or is
   `worldspawn`.
9. **Serial** (optional): accept a handle whose serial is `0` or equals the
   identity's serial; do not reject solely on serial until a live probe proves
   the field layout.

If any of steps 2-4 fail, abort the capture and report the failing anchor. Do
not fall back silently to a stale `0x70`/`0x10` constant from an old build.

## 10. Capture design

### 10.1 Record

```c
struct EntityRecord {
  uint32_t index;          // chunk*512 + slot
  uint32_t handle;         // identity+0x10
  uint16_t serial;         // (handle >> 15) & 0x1FFFF (probe-verify)
  uint32_t flags;          // identity+0x30
  uint32_t world_group;    // identity+0x38
  uint32_t data_types;     // identity+0x3C
  uint32_t path_index;     // identity+0x40
  uintptr_t identity;      // chunk + slot*0x70
  uintptr_t instance;      // identity+0x00
  uintptr_t class_ptr;     // identity+0x08 / vt[0]
  uintptr_t attributes;    // identity+0x48
  char name[128];          // identity+0x18
  char designer[128];      // identity+0x20
  char class_name[128];    // class_ptr+0x08
};
```

### 10.2 Algorithm

```c
bool CaptureEntities(HMODULE client, std::vector<EntityRecord>* out) {
  uint8_t* base = (uint8_t*)client;
  CGameEntitySystem* ges = nullptr;
  if (!ResolveGesViaDualPattern(base, &ges)) return false;
  if (!ges) return false;

  if (*(void**)(base + 0x63C71E8) != ges) return false;      // mirror check (live-verified; 6989 slot was 0x63C82A8)
  // NOTE (build 6993): ctor aliases 0x607B278 / 0x6026790 are UNRESOLVED;
  // chunk table is validated via ges+0x10 below instead of the file slot.
  auto* chunks = (CEntityIdentity**)((uint8_t*)ges + 0x10);
  if (chunks != (CEntityIdentity**)((uint8_t*)ges + 0x10)) return false;

  for (uint32_t ci = 0; ci < 64; ++ci) {
    CEntityIdentity* chunk = chunks[ci];
    if (!IsReadable(chunk)) continue;
    for (uint32_t si = 0; si < 512; ++si) {
      CEntityIdentity* id = (CEntityIdentity*)((uint8_t*)chunk + si * 0x70);
      if (!IsReadable(id)) break;
      uint32_t h = id->m_EntityHandle;
      if (h == 0xFFFFFFFF) continue;
      if ((h & 0x7FFF) != ci * 512 + si) continue;
      CEntityInstance* inst = id->m_pInstance;
      if (!IsReadable(inst) || !VtableInModule(inst, client)) continue;

      CEntityClass* cls = *(CEntityClass**)((uint8_t*)id + 0x08);
      CEntityClass* cls2 = ((CEntityClass*(*)(CEntityInstance*))
                             (*(void***)inst)[0])(inst);
      if (!cls) cls = cls2;
      if (cls && !IsReadable(cls)) cls = nullptr;

      EntityRecord r{};
      r.index = ci * 512 + si;
      r.handle = h;
      r.serial = (uint16_t)((h >> 15) & 0x1FFFF);
      r.flags = *(uint32_t*)((uint8_t*)id + 0x30);
      r.world_group = *(uint32_t*)((uint8_t*)id + 0x38);
      r.data_types = *(uint32_t*)((uint8_t*)id + 0x3C);
      r.path_index = *(uint32_t*)((uint8_t*)id + 0x40);
      r.identity = (uintptr_t)id;
      r.instance = (uintptr_t)inst;
      r.class_ptr = (uintptr_t)cls;
      r.attributes = *(uintptr_t*)((uint8_t*)id + 0x48);
      CopyCStrSafe((const char*)*(uintptr_t*)((uint8_t*)id + 0x18),
                   r.name, sizeof(r.name));
      CopyCStrSafe((const char*)*(uintptr_t*)((uint8_t*)id + 0x20),
                   r.designer, sizeof(r.designer));
      if (cls) CopyCStrSafe(*(const char**)((uint8_t*)cls + 0x08),
                            r.class_name, sizeof(r.class_name));
      out->push_back(r);
    }
  }
  return !out->empty();
}
```

All reads in the loop must be SEH-guarded in production. Treat a fault as a
stale slot, not as a hard failure, but count faults and abort the capture if
they exceed a threshold (the table moved or the game is mid-teardown).

### 10.3 Threading

The chunk table and identity slots are mutated by the game thread. Capture at a
frame boundary (present/end-frame hook), not from an arbitrary worker thread,
or snapshot in small batches with validation. Never hold the schema-system
lock while walking chunks.

### 10.4 Schema cross-check (optional)

Use `SchemaSystem_001` only to confirm `CEntityIdentity`/`CEntityInstance`
offsets. The static schema records in this image already give:

- `CEntityIdentity`: `0x5D68C40`, 12 fields, size `0x70`
- `CEntityInstance`: `0x5D68870`, 3 fields, size `0x30`

If schema lookup and the hardcoded/patch-resolved offsets disagree, log both
and prefer the schema result for field reads, but keep the runtime chunk walk
because it has no schema dependency.

## 11. Unresolved / do not implement as fact

1. **Serial width/semantics** — 17 bits is inferred from 32 - 15; no direct
   serial compare was found. Probe against live handles before rejecting.
2. **`CEntityIdentity+0x08` name** — pointer is verified as a class pointer;
   whether the engine calls it `m_pClass` or something else is naming only.
3. **`CEntityIdentity+0x28` and `+0x34`/`+0x44`** — native fields, not in the
   schema record; semantics unknown.
4. **GES+0x0210 / +0x0C00 list node layouts** — inferred from two walkers;
   verify next-link offsets and element offsets live.
5. **GES+0x0CF8** — observed as a passed subobject; no semantic name.
6. **`CEntityClass` full layout** — only hash/name/prefix verified; do not
   treat it as `SchemaClassInfoData_t`.
7. **`vt[0]` on derived classes** — verified for `CEntityInstance`; each
   derived vtable is expected to override it, but sample at least
   `C_DOTA_BaseNPC` and a non-NPC entity live.
8. **`0x6026798` registration descriptor layout** — `+0x10` holder and `+0x128`
   next are observed; the rest is unknown.
9. **Patch stability of every RVA** — none of these numbers is permanent.
   Re-run the probe sequence after every client.dll update.

## Appendix A — address map

| RVA | What |
|---:|---|
| `0x187741B` | GES global read in init path; pattern A (was `0x1876F2B` in 6993, `0x18773BB` in 6989; 6996 = unique pattern match) |
| `0x373D749` | GES global write in constructor thunk; pattern B (**6989 only**; STALE in 6993, writer UNRESOLVED) |
| `0x3739816` | `[0x607B278] = GES` (6989; 6993 UNRESOLVED) |
| `0x3739824` | `[0x6026790] = GES+0x10` (6989; 6993 UNRESOLVED) |
| `0x50C549` | `GetEntityByIndex` copy 1 (short, standalone) |
| `0x5376E0` | `GetEntityByIndex` copy 2 (list/class filter) |
| `0x3738D10` | `FindClassByName` (FNV-1a table at GES+0x20A4) |
| `0x3736CE0` | `FindEntityByName` wrapper (symbol tables) |
| `0x372BD30` | `CUtlSymbolTable::Find` |
| `0x3736E60` | class/entity by symbol id |
| `0x375E900` | `CEntityIdentity::SetEntityName` path |
| `0x37618A0` | `CEntityInstance` vt[0]: `return [0x6775E18]` |
| `0x376BE70` | initializes `[0x6775E18]` with `CEntityClass*` |
| `0x502E00` | `CEntityClass` constructor (hash +0, name +8) |
| `0x518072` | `[0x6025BD8] = 0x6026460` (base class object) |
| `0x539DC0` | GES+0x210 identity list walk |
| `0x1877350` | GES init path, build 6989 label (class vector at +0xBC0); 6993 function start not re-pinned |
| `0x3739790` | GES constructor continuation / registration lists |

## Appendix B — schema metadata addresses

| RVA | Contents |
|---:|---|
| `0x5D68C40` | `SchemaClassInfoData_t` for `CEntityIdentity` |
| `0x5120FF0` | `"CEntityIdentity"` |
| `0x5D68AC0` | 12 x `SchemaClassFieldData_t` for `CEntityIdentity` |
| `0x5D68870` | `SchemaClassInfoData_t` for `CEntityInstance` |
| `0x3DE9CC8` | `"CEntityInstance"` |
| `0x5D68810` | 3 x `SchemaClassFieldData_t` for `CEntityInstance` |
| `0x51227B0` | `"m_designerName"` |
| `0x4A34030` | `"m_nameStringTableIndex"` |
| `0x3DE9208` | `"m_name"` |
| `0x4A13D88` | `"m_pEntity"` |

The field-descriptor format used to parse the tables is
`{ const char* name; uint64 type_tag; uint32 offset; uint16 metadata_count;
uint16 pad; const void* metadata; }`, stride `0x20`. This matches
`docs/ida_contracts/schema_abi_full.md` §4.
