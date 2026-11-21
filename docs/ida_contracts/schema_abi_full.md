# schemasystem.dll — full schema ABI contract

Status: reverse-engineered from a live IDA database. **Nothing in this document was
executed**; every claim is either decompiled code, parsed RTTI/vtable bytes, or a PE export.

| item | value |
|---|---|
| IDA database | `G:\SteamLibrary\steamapps\common\dota 2 beta\game\bin\win64\schemasystem.dll` (instance `fdea60eb4aee`, backend `idat`) |
| image base | `0x180000000` |
| sha256 | `ff7f00c3a911ca8f1e40f9e6dde756258f5e5996533301fe746db1637882777d` |
| md5 | `086e0632bbf290623f7d820c5d58f859` |
| functions | 1089 |
| exports | `CreateInterface` `InstallSchemaBindings` `ExtractModuleMetadata` `BinaryProperties_GetValue` `GetResourceManifestCount` `GetResourceManifests` |
| build string | `C:\buildworker\source2_dota_rel_2019_win64\build\src\schemasystem\schemasystem.cpp` (verified: embedded in logging calls at `0x18000FC00`, `0x18000FF90`, `0x18000A370`) |

Evidence legend:

* **VERIFIED** — read directly from decompiled code / parsed RTTI; address given.
* **INFERRED** — follows from verified behaviour but the identifier (name/role) is a
  reconstruction, not a string found in the binary.
* **UNVERIFIED** — no reader of that byte range was found in this module.

> Global state note: `CSchemaSystem` is a **static global object** at `0x180076610`
> (`qword_180076610 = &CSchemaSystem::`vftable'` in ctor `0x18000D890`), and the global
> `ISchemaSystemTypeScope` lives at `0x180072FD0`. Both are in a `.bss`-like segment, so
> their contents in the IDB are `0xFF` fill — only their *width* could be observed.

---

## 1. RTTI / class hierarchy (VERIFIED)

Parsed from `RTTICompleteObjectLocator` at `vtable-8` (`pTypeDescriptor`/`pClassDescriptor`
are RVAs from image base). Signature `= 1`, CHD attributes `= 0`, MSVC x64 layout.

```
CSchemaSystem            : CTier2AppSystem<ISchemaSystem> : CTier1AppSystem<ISchemaSystem>
                         : CTier0AppSystem<ISchemaSystem> : CBaseAppSystem<ISchemaSystem>
                         : ISchemaSystem : IAppSystem          (7 base descriptors)
CSchemaSystemTypeScope   : ISchemaSystemTypeScope              (2)
CSchemaType                                     (1)  -- abstract base of the type tree
CSchemaType_Builtin      : CSchemaType           (2)
CSchemaType_Ptr          : CSchemaType
CSchemaType_FixedArray   : CSchemaType
CSchemaType_Bitfield     : CSchemaType
CSchemaType_Atomic       : CSchemaType
CSchemaType_Atomic_T / _I / _TT / _CollectionOfT : CSchemaType_Atomic
CSchemaType_DeclaredClass: CSchemaType
CSchemaType_DeclaredEnum : CSchemaType
```

Relevant RTTI/name addresses (all verified by symbol + `??_R4...@@6B@` COL):

| symbol | RVA |
|---|---|
| `??_7CSchemaSystem@@6B@` | `0x1800584B8` |
| `??_7CSchemaSystemTypeScope@@6B@` | `0x180058610` |
| `??_7CSchemaType@@6B@` | `0x180058850` |
| `??_7CSchemaType_Builtin@@6B@` | `0x1800588E0` |
| `??_7CSchemaType_Atomic@@6B@` | `0x180058730` |
| `??_7CSchemaType_Atomic_T@@6B@` | `0x180058398` |
| `??_7CSchemaType_Atomic_I@@6B@` | `0x1800587C0` |
| `??_7CSchemaType_Atomic_TT@@6B@` | `0x180058428` |
| `??_7CSchemaType_Atomic_CollectionOfT@@6B@` | `0x180058970` |
| `??_7CSchemaType_DeclaredClass@@6B@` | `0x180058A00` |
| `??_7CSchemaType_DeclaredEnum@@6B@` | `0x180058268` |
| `??_7CSchemaType_FixedArray@@6B@` | `0x180058A90` |
| `??_7CSchemaType_Ptr@@6B@` | `0x180058B20` |
| `??_7CSchemaType_Bitfield@@6B@` | `0x1800582F8` |

---

## 2. `CSchemaSystem` — vtable and object layout

Vtable `0x1800584B8`, **40 slots** (`0..39`; the qword right after slot 39 at
`0x1800585F8` is not a code pointer, so the walk stops). The complete-object locator is
`vtable[-1]` → `??_R4CSchemaSystem@@6B@` at `0x18005BC00`. The object is the static global
`0x180076610`.

`CreateInterface` (`0x180037490`, exported) walks a linked list
`{void* fn; const char* name; node* next}` and calls `node->fn()`; `InstallSchemaBindings`
(`0x180038D10`, exported) accepts only `"SchemaSystem_001"`, then calls `0x180038B90`,
which runs 4 registration passes over the callback list at `0x180071F80` and finally calls
`slot 28 (this, sub_180026730())`.

### 2.1 Slot map

`A` marks the IAppSystem prefix (standard ordering, behaviour verified); every slot below was
decompiled.

| slot | RVA | observed behaviour (evidence) | conf |
|---|---|---|---|
| 0 | `0x18000E090` | `bool Connect(factory)`: sets `this+0x189=1`, `sub_180036E40`, `sub_180038AC0`, `++this[+0x20]`, returns 1 | VERIFIED |
| 1 | `0x180017AF0` | `Disconnect()`: `sub_180038B50`, drains `this+0x20`, `sub_180037000` | VERIFIED |
| 2 | `0x180017B90` | `void* QueryInterface(name)` → returns **0** (ICF'd `returns_0`) | VERIFIED |
| 3 | `0x18000E0E0` | `Init()`: `sub_180036C30`, `sub_1800273F0`, returns 1 | VERIFIED |
| 4 | `0x18000E110` | `Shutdown()`: `Plat_UnloadModule` over `this+0x158`/`this+0x160` (`count`/`array`) | VERIFIED |
| 5 | `0x180017B80` | `GetDependencies()` → 0 (ICF'd `ret`) | INFERRED |
| 6 | `0x18000E080` | returns `&0x1800768C8` (static object) | VERIFIED |
| 7 | `0x180017B30` | `Reconnect(factory,name)`: `sub_180037040`, `sub_180038AC0`, `++[+0x20]` | VERIFIED |
| 8 | `0x180017B40` | `IsSingleton()` → 1 (ICF'd `returns_1`) | INFERRED |
| 9 | `0x18000CFE0` | returns 1 | VERIFIED |
| 10 | `0x180017B30` | same code as 7 (ICF) | VERIFIED |
| 11 | `0x180011270` | `GlobalTypeScope()` → `&0x180072FD0` (static global `ISchemaSystemTypeScope`) | VERIFIED |
| 12 | `0x180011350` | **`FindOrCreateTypeScopeForModule(name, const char** pRest)`** — splits at `'!'` (0x21), `CUtlSymbolTable::Find(this+0x1A8,...)`, on miss allocates **13888 bytes** (`0x3640`) and runs ctor `0x180011860`, registers in `this+0x190/+0x198`; returns `this[0x198][index]` | VERIFIED |
| 13 | `0x180011280` | `FindTypeScopeForModule(name)` — same symbol lookup, **no creation**; miss ⇒ `GlobalTypeScope()` | VERIFIED |
| 14 | `0x180011440` | `FindTypeScopeForModule(tier, name)` dispatcher: `tier != 0 && (tier != 2 || this[0x188]) ? slot12 : slot13` | VERIFIED |
| 15 | `0x180011470` | returns `this[0x188]` (byte) | VERIFIED |
| 16 | `0x180011480` | `FindClass(name)`: `"module!Class"` → slot13 then typescope+16 (slot 2); no `'!'` → global scope slot 2 | VERIFIED |
| 17 | `0x180011510` | `GetClassFullName(CBufferString&, binding)`: `"%s%c%s"` (`'!'`) using `scope+224/232` | VERIFIED |
| 18 | `0x1800115C0` | `FindEnum(name)` (typescope+24, slot 3) | VERIFIED |
| 19 | `0x180011650` | `GetEnumFullName(CBufferString&, binding)` | VERIFIED |
| 20 | `0x180011700` | `ForEachScope(fn, ...)`: calls `sub_180010BB0(scope,...)` on `this[0x198]`, then repeats with `this[0x190]` count | VERIFIED |
| 21 | `0x180010700` | **`LoadSchemaDataForModules(const char** names, int count)`** — `Plat_LoadModule` each name, `Plat_GetModuleProcAddress(module,"InstallSchemaBindings")`, invoke with `("SchemaSystem_001", this)`, push handle into `this+0x158/+0x160` (`+0x168/+0x16C` = vector cap/flags); unloads on failure | VERIFIED |
| 22 | `0x180010AD0` | **`GetBinaryNameForAddress(void* p)`** — linear scan of `this+0x208` ranges (`uint16 count`, 16-byte `{lo,hi}`), then the packed string table (`+0x248` offsets, `+0x258` shift, `+0x25C` mask, `+0x260` bucket count, `+0x264` flags, `+0x268` buckets); fallback `"<No schema binary for binding>"` | VERIFIED |
| 23 | `0x180010BA0` | returns `*(void**)(arg2+0x10)` (the `project` pointer stored in schema data) | VERIFIED |
| 24 | `0x180010AD0` | duplicate of 22 (ICF) | VERIFIED |
| 25 | `0x180010BA0` | duplicate of 23 (ICF) | VERIFIED |
| 26 | `0x18000D870` | returns `this[0x189]` (byte) | VERIFIED |
| 27 | `0x1800057F0` | **`VerifySchemaBindingConsistency`** — walks the binding list, `0x18000E5A0` class-diff / `0x18000F4F0` enum-diff, logs `"Mismatch - %s\n\tModule 1 - %s\n\tModule 2 - %s"`, `"ENTERING THE DANGER ZONE"`, and aborts via `"Exiting due to fatal schema validation errors"` | VERIFIED |
| 28 | `0x180016250` | `UnregisterTypeScope(moduleName)`: symbol lookup `this+0x1A8` → `sub_180014CA0(scope)` | VERIFIED |
| 29 | `0x180016240` | `sub_1800162F0(&0x180072FD0)` — init global scope | VERIFIED |
| 30 | `0x18000C090` | **`Stats(const char*)`** — counts class/enum bindings over all scopes, prints `"%s schema bindings in %u modules (%s classes, %s enums)"` | VERIFIED |
| 31 | `0x18000C340` | **`MetaStats(const char* filter)`** — `"class"`/`"enum"`, prints metadata histogram | VERIFIED |
| 32 | `0x180010530` | `RegisterSchemaData` driver: `for (cb = *a6; cb; ++cb) slot29(this)` (CConCommand-style callbacks) | VERIFIED |
| 33 | `0x180010580` | `for (cb : a6) sub_180029840(cb, this, a2, a3)` — **enum registration** driver | VERIFIED |
| 34 | `0x1800105F0` | `for (cb : a6) ok &= sub_180029D20(cb, this, a2, a3, a4, a5, a7)` — **class registration** driver | VERIFIED |
| 35 | `0x1800106A0` | `ValidateAll(cb[] )` → `sub_18002A570` per callback, `Plat_FatalError` on failure | VERIFIED |
| 36 | `0x180008650` | `ConvertOldIntrospectedResourceDataToKV3(...)` | VERIFIED |
| 37 | `0x1800117D0` | broadcast to global scope + every scope: `sub_180011120(scope, name, x, out)` | VERIFIED |
| 38 | `0x1800162B0` | global-scope forward: `GlobalTypeScope()->slot5(...)` | VERIFIED |
| 39 | `0x18000DDA0` | deleting destructor | VERIFIED |

### 2.2 Object fields actually touched (VERIFIED)

| offset | type | evidence |
|---|---|---|
| `0x000` | vtable | ctor `0x18000D890` |
| `0x020` | `int32` reference/connect count | `++*(DWORD*)(a1+32)` in slots 0/7 (`0x18000E090`,`0x180017B40`) |
| `0x028` | `CAtomicMutex` (lock/refcount/owner) | `0x180076638`/`0x18007663C` used by `0x180016660`/`0x180016930` |
| `0x158` | `int32` module handle count | slot 4 `*(int*)(a1+344)` |
| `0x160` | `HMODULE*` module handle array | slot 4 `*(QWORD*)(a1+352)` |
| `0x168` / `0x16C` | `int32` that vector's capacity / flags | slot 21 (`a1+360`, `a1+364`) |
| `0x188` | `bool` "has module-local scopes" | slot 14/15 |
| `0x189` | `bool` connected/installed | slot 0 (`*(BYTE*)(a1+393) = 1`), slot 26 |
| `0x190` | `uint16` type-scope count | slot 12 (`a1+400`), `0x18000C090` |
| `0x198` | `CSchemaSystemTypeScope**` type-scope array | slot 12/20, `0x18000C090` |
| `0x1A8` | `CUtlSymbolTable` module→index | `CUtlSymbolTable::Find(a1+424,...)` in slot 12/13/28 |
| `0x208` | `uint16` module-address-range count | slot 22 (`*(WORD*)(a1+520)`) |
| `0x210` | `{uint64 lo; uint64 hi}[]` (stride 16) | slot 22 (`*(QWORD*)(a1+528)`) |
| `0x248` | `uint32*` packed address→name offsets | slot 22 (`*(DWORD*)(a1+584)` indexed by range index) |
| `0x250` | (not observed) | — |
| `0x258` | `uint32` shift applied to the offset | slot 22 (`>> *(_DWORD*)(a1+600)`) |
| `0x25C` | `uint32` offset mask | slot 22 (`v7 & *(_DWORD*)(a1+604)`) |
| `0x260` | `uint32` string-bucket count | slot 22 (`v8 < *(_DWORD*)(a1+608)`) |
| `0x264` | `uint32` bucket-vector flags/count (masked `0x7FFFFFFF`) | slot 22 |
| `0x268` | `{uint64, const char* base}[]` string buckets (stride 16, base at `+8`) | slot 22 |
| `0x280` | `uint32` registrations | `0x18000C090` (`a1+640`) |
| `0x284` | `uint32` redundant | `a1+644` |
| `0x288` | `uint32` ignored | `a1+648` |
| `0x290` | `uint64` ignored bytes | `a1+656` |

---

## 3. `CSchemaSystemTypeScope`

Vtable `0x180058610`, **35 slots** (`0..34`; `35` is RTTI data `0x18005B480`).
`sizeof(CSchemaSystemTypeScope) == 0x3640 (13888)` — VERIFIED: slot 12 (`0x180011350`)
allocates exactly `13888` bytes and calls ctor `0x180011860`.

### 3.1 Object map (VERIFIED, from ctor `0x180011860` + slot bodies)

| offset | type | evidence |
|---|---|---|
| `0x000` | vtable | `*(QWORD*)a1 = &CSchemaSystemTypeScope::`vftable'` |
| `0x008` | `char m_pszName[256]` | `V_strncpy(a1+8, a2, 256)` |
| `0x108` | `ISchemaSystemTypeScope* m_pLinkedScope` | ctor stores arg `a3`; every slot does `p = *(this+0x108); if (p) return p->slotN(...)`; `0x1800162F0` walks `this=this->+0x108` to the root |
| `0x110` | `bool m_bBuiltinsInitialized` | slot 5 `0x180012240` sets it after filling builtins |
| `0x118` | `CSchemaType_Builtin m_Builtins[14]` (stride `0x28`) | ctor loop `for (i = 14) { *(v+8)=0; *(v+16)=0; *(v+24)=1280; *v=&CSchemaType_Builtin::vftable; v+=40; }` |
| `0x348` … `0x530` | 11 × 48-byte "type kind maps" | see §3.4 |
| `0x560` | class-binding `CUtlTSHash` (6256 bytes) | see §7 |
| `0x1DD0` | enum-binding `CUtlTSHash` (6256 bytes) | see §7 |

Builtin record layout (VERIFIED, `0x180012240` / `0x180016AD0` / `0x18000D040`):
`+0x00` CUtlString name, `+0x08` `CSchemaSystemTypeScope*`, `+0x18` category byte (`0`),
`+0x19` atomic-category byte (`5`), `+0x20` `int32` builtin index, `+0x24` `uint8` size.
Lookup by name returns `this + 0x28*(index + 7)` (`0x180016AD0`); lookup by index returns
`this + 0x28*(index+7)` (`0x180012240`) — i.e. array base is `this+0x118`.
The 14 names are created in order:
`Invalid, void, char, int8, uint8, int16, uint16, int32, uint32, int64, uint64, float32, float64, bool`
with sizes `-1,0,1,1,1,2,2,4,4,8,8,4,8,1` (VERIFIED, slot 5 pseudo-code).

### 3.2 Slot map

| slot | RVA | role | conf |
|---|---|---|---|
| 0 | `0x18000FC00` | **`InsertNewClassBinding(const char* name, SchemaClassInfoData_t* data) -> data*`** — string `"CSchemaSystemTypeScope::InsertNewClassBinding"` / `schemasystem.cpp:394`; duplicate detection, `slot 12` (`Type_DeclaredClass`) to build the type, `sub_180029B10` patches base-class info pointers | VERIFIED |
| 1 | `0x18000FF90` | **`InsertNewEnumBinding(name, SchemaEnumInfoData_t* data) -> data*`** — string `...::InsertNewEnumBinding` / line `:442`; `slot 13` (`Type_DeclaredEnum`), stores `data` at `type+0x20` | VERIFIED |
| 2 | `0x1800161C0` | `FindClass(name) -> *out` — tail of `slot 25` (vtable `+200`) | VERIFIED |
| 3 | `0x180016200` | `FindEnum(name) -> *out` — tail of `slot 27` (vtable `+216`) | VERIFIED |
| 4 | `0x180016AD0` | `FindBuiltinTypeByName(const char*) -> CSchemaType_Builtin*` (scans the 14 inline records) | VERIFIED |
| 5 | `0x180012240` | `FindBuiltinTypeByIndex(uint32) -> CSchemaType_Builtin*` (lazy-init the 14) | VERIFIED |
| 6 | `0x1800125D0` | `Type_Ptr(CSchemaType* inner)` → `CSchemaType_Ptr` (`40 bytes`), name `"%s*"`, map `+0x348` | VERIFIED |
| 7 | `0x1800131F0` | `Type_Atomic(name, hash, atomicCategory, flag)` → `CSchemaType_Atomic` (`48`), map `+0x378` | VERIFIED |
| 8 | `0x180013800` | `Type_Atomic_T(name, innerType, ...)` → `CSchemaType_Atomic_T` (`56`), map `+0x3A8` | VERIFIED |
| 9 | `0x180013BB0` | `Type_Atomic_CollectionOfT` (`80`), map `+0x3D8` | VERIFIED |
| 10 | `0x180013FD0` | `Type_Atomic_TT` (`64`), map `+0x408` | VERIFIED |
| 11 | `0x180014370` | `Type_Atomic_I(name, int, ...)` (`56`), map `+0x438` | VERIFIED |
| 12 | `0x180014840` | **`Type_DeclaredClass(name)`** — string `"CSchemaSystemTypeScope::Type_DeclaredClass"`; `48` bytes, map `+0x468` | VERIFIED |
| 13 | `0x1800160B0` | `Type_DeclaredEnum(name)` → `48` bytes, map `+0x498` | VERIFIED |
| 14 | `0x180012920` | `Type_FixedArray(elementType, count, stride, flag)` → `48`, map `+0x4F8` | VERIFIED |
| 15 | `0x180012B90` | `Type_FixedArrayMultiDim(...)` — folds dimensions via slot 14 recursion | VERIFIED |
| 16 | `0x180012EC0` | `Type_Bitfield(bits)` → `40`, map `+0x528` | VERIFIED |
| 17 | `0x180013460` | thin wrapper over `sub_180013480` (Atomic cache lookup/insert by hash) | VERIFIED |
| 18 | `0x1800136A0` | wrapper over `sub_1800136D0` (Atomic_T) | VERIFIED |
| 19 | `0x180013A30` | wrapper over `sub_180013A70` (CollectionOfT) | VERIFIED |
| 20 | `0x180013E70` | wrapper over `sub_180013EA0` (Atomic_TT) | VERIFIED |
| 21 | `0x180014220` | wrapper over `sub_180014250` (Atomic_I) | VERIFIED |
| 22 | `0x180014580` | lookup by **string hash** in the DeclaredClass type map `+0x468` (mutex `+0x488`) | VERIFIED |
| 23 | `0x1800149E0` | lookup by string hash in the DeclaredEnum type map `+0x498` (mutex `+0x4B8`) | VERIFIED |
| 24 | `0x180010390` | **`FindClassByHash(uint32) -> SchemaClassInfoData_t*`** — `sub_180018810(this+0x560, hash)`, returns `node+0x10`; miss forwards to `m_pLinkedScope->slot24` | VERIFIED |
| 25 | `0x1800102B0` | `FindClass(name)` — string hash then `slot 24` | VERIFIED |
| 26 | `0x1800104D0` | **`FindEnumByHash`** (`this+0x1DD0`), forward `+0xD0` (=slot 26) | VERIFIED |
| 27 | `0x1800103F0` | `FindEnum(name)` — string hash then `slot 26` | VERIFIED |
| 28 | `0x1800121A0` | **`const char* GetName()`** → `this + 0x08` (the inline `m_pszName` buffer); ICF-matched to an unrelated CRT function by the compiler | VERIFIED |
| 29 | `0x1800121B0` | returns `*(QWORD*)(this+0x108) == 0` (`IsGlobalScope`) | VERIFIED |
| 30 | `0x1800121C0` | resolves `name` via `slot 12`, then `type->+0x18==5 && type->+0x19`, sets `result[+0x28]=1` | VERIFIED |
| 31 | `0x180012200` | resolves via `slot 13`, then `type->+0x18==6`, sets `result[+0x28]=1` | VERIFIED |
| 32 | `0x180016660` | resolve-or-create helper on map `+0x4C8` keyed by `int` (global mutex `0x18007663C`) | VERIFIED |
| 33 | `0x180016930` | under global mutex: `if (*out == 0) slot 3(this,...,name)` | VERIFIED |
| 34 | `0x180016A00` | under global mutex: `if (*out == 0) slot 2(this,...,name)` | VERIFIED |

### 3.3 String hash used everywhere (VERIFIED)

All name lookups use the same 32-bit string hash (Murmur2A-family, seed
`0xBAADFEED`, multiplier `1540483477`), visible in slots 4-16, 22-27 and
`0x18000FC00`:

```c
h = len ^ 0xBAADFEED;
for each 4 bytes w: h = (1540483477 * (w * 1540483477 ^ HIBYTE(w*1540483477))) ^ (1540483477 * h);
/* tail 1..3 bytes folded in, then: */
h = (1540483477 * (h ^ (h>>13))) ^ ((1540483477 * (h ^ (h>>13))) >> 15);
```

### 3.4 The 11 per-kind type maps (48 bytes each, VERIFIED)

Bases (byte offsets in the scope) and the slot that uses them:

| base | map | node stride |
|---|---|---|
| `0x348` (840) | `CSchemaType_Ptr` cache, key `CSchemaType*` | 24 |
| `0x378` (888) | `CSchemaType_Atomic`, key `uint32` atomic id | 24 |
| `0x3A8` (936) | `CSchemaType_Atomic_T`, key `CSchemaType*` | 24 |
| `0x3D8` (984) | `CSchemaType_Atomic_CollectionOfT` | 24 |
| `0x408` (1032) | `CSchemaType_Atomic_TT` | 24 |
| `0x438` (1080) | `CSchemaType_Atomic_I`, key `{hash, int}` | 24 |
| `0x468` (1128) | `CSchemaType_DeclaredClass`, key `uint32` name-hash | 24 |
| `0x498` (1176) | `CSchemaType_DeclaredEnum`, key `uint32` name-hash | 24 |
| `0x4C8` (1224) | helper map used by slot 32 | 24 |
| `0x4F8` (1272) | `CSchemaType_FixedArray`, key `{CSchemaType*, int32 count}` | **32** |
| `0x528` (1320) | `CSchemaType_Bitfield`, key `int32 bits` | 24 |

Layout (VERIFIED from ctor `0x180011860` and the inline lookups in slots 6/7/16):

```
+0x00  uint8   m_bInitialized / dirty flag          (ctor: `*(BYTE*)(base)=0`)
+0x08  uint16  m_nGrowSize                          (ctor zeroes the dword at +8)
+0x0A  uint16  m_nNumAllocated   (masked with 0x7FFF before use)
+0x10  void*   m_pElements       (node array)
+0x18  uint16  m_Root = 0xFFFF
+0x1A  uint16  (initialised 0xFFFF, role not observed)
+0x1C  uint16  m_FirstFree = 0xFFFF
+0x20  CAtomicMutex { int32 lock; uint16 refcount; uint16 pad; int32 ownerTid; (pad) }
+0x30  end (next map)
```

Node (`stride 24`, used by 10 maps) — VERIFIED (`0x1800125D0`, `0x180012EC0`):

```
+0x00 int16  m_Left        (16-bit RB-tree index)
+0x02 int16  m_Right
+0x04 int16  m_Parent
+0x06 int16  m_Tag
+0x08 key    (qword pointer, or uint32 hash + 4 pad)
+0x10 value  (qword)
```

For `FixedArray` (`stride 32`, `0x180012920`): `+0x08` = `CSchemaType*` element type,
`+0x10` = `int32` element count, `+0x18` = **value** (`0x180012920` loads
`*(QWORD*)(32*idx + m_pElements + 24)`); `+0x14` is padding inside the padded 16-byte key.

---

## 4. `SchemaClassInfoData_t` — the real class-info record

All offsets below were read by more than one independent consumer. This is the struct that
`CSchemaSystemTypeScope::InsertNewClassBinding` (`0x18000FC00`) receives and that all class
dumps/validation iterate. `sizeof` is very likely `0x70` — INFERRED from the constant `112`
added by the "static binding size" calculator `0x180029B50`.

| off | type | member (reconstructed) | VERIFIED evidence |
|---|---|---|---|
| `0x00` | `SchemaClassInfoData_t*` | `m_pCanonical` (self, or the first-registered duplicate) | `0x180029D20`: `if (*(QWORD*)a1) return 1;` … `*(QWORD*)a1 = (<typescope slot0>)(scope, name, a1)` |
| `0x08` | `const char*` | `m_pszName` | `0x18000FC00` `v9 = *(BYTE**)(a3+8)`; `0x18000A230`/`0x18000B870` print `*(char**)(v14+8)`; `0x180029D20` `MakeGlobalSymbolCaseSensitive(*(QWORD*)(a1+8))` |
| `0x10` | `const char*` | `m_pszProject` | `0x180029D20`: `*(QWORD*)(a1+16) = a4`, `a4` then used as `%s` in `"%s:%s needs base %s:%s"`; `CSchemaSystem::slot 23` (`0x180010BA0`) returns `arg+0x10` and `0x18002A100` prints it as `"Project: '%s'"`. (The *binary* name is derived by address lookup via slot 22, `0x180010AD0`.) |
| `0x18` | `uint64` (CUtlSymbol handle) | `m_NameSymbol` (case-sensitive interned name) | `0x180029D20`: `*(QWORD*)(a1+24) = MakeGlobalSymbolCaseSensitive(*(QWORD*)(a1+8))` |
| `0x20` | `int32` | `m_nSize` | `0x18000B050` `*((DWORD*)v13+8)`; `0x18000B870`/`0x18000BE20` `*(DWORD*)(v14+32)`; `0x18002A100` `SizeOf: %d`; `0x18002C160` size source |
| `0x24` | `uint16` | `m_nFieldCount` | `0x180029B50` `v1 = *(uint16*)(a1+36)`; `0x18002AD10`/`0x18002B3E0` `*(WORD*)(cls+36)`; `0x18000B050` sums it |
| `0x26` | `uint16` | `m_nStaticMetadataCount` | `0x180029B20` copies it into `binding+0x10`; `0x18000C340` counts `binding+0x10` metadata tags; `0x18000E5A0` compares `*(uint16*)(cls+38)` labelled **"Static Metadata Count"** (`sub_18000E430`) |
| `0x28` | `uint8` | `m_nAlign` | `0x18000B870` `"Alignment: %d bytes"` ← `*(BYTE*)(v14+40)`; `0x18002A100` `"AlignOf: %d"` ← `*(BYTE*)(a1+40)`; `0x18002C160` align source |
| `0x29` | `uint8` | `m_nBaseClassCount` (≤255) | `0x18000FC00` `*(BYTE*)(a3+41)`; `0x18002B5C0` `v10 = *(BYTE*)(a2+41)`; `0x18000B870` prints `"%d base classe%s"` |
| `0x2A` | `uint16` | `m_nBaseClassDepth` = 1 + max(depth of bases) | `0x180029D20`: `*(WORD*)(a1+42) = max(...)+1` using recursive `0x180029A50` (returns `1 + max` over `pBaseClasses`) |
| `0x2C` | `uint16` | UNVERIFIED (written by `0x180029D20` = `0x180029AB0(firstBase)+1`, i.e. length of the `pBaseClasses[0]` chain + 1) | VERIFIED write, role INFERRED |
| `0x2E` | `uint16` | UNVERIFIED — no reader found | UNVERIFIED |
| `0x30` | `SchemaClassFieldData_t*` | `m_pFields` | `0x180029B50` `*(QWORD*)(a1+48)`; `0x18002AD10` / `0x18002B3E0` `*(QWORD*)(cls+48)`; `0x180029D20` iterates it with stride `0x20` (`*(QWORD*)(a1+48) + 32*i`) |
| `0x38` | `SchemaClassBaseClassData_t*` | `m_pBaseClasses` | `0x18000FC00` `*(QWORD*)(a3+56)` + stride 16; `0x18002B5C0`; `0x18000B870` `*(QWORD*)(v14+56)` |
| `0x40` | `void*` | UNVERIFIED (no reader; historically `m_pStaticFields`) | UNVERIFIED |
| `0x48` | `SchemaMetadataEntryData_t*` | `m_pStaticMetadata` | `0x180029B20` copies `cls+0x48` into `binding+8`; `0x18000C340` reads tag strings through it; `0x18000E5A0` compares `*(QWORD*)(cls+72)` |
| `0x50` | `CSchemaSystemTypeScope*` | `m_pTypeScope` (resolved at registration) | `0x180029D20`: `*(QWORD*)(a1+80) = <typescope from slot14>` |
| `0x58` | `CSchemaType_DeclaredClass*` | `m_pDeclaredType` | `0x180029D20`: `*(QWORD*)(a1+88) = *(<typescope slot12 result>)` |
| `0x60` | `uint32` | `m_nFlags` (see §4.3) | `0x18000B870`, `0x18002A100`, `0x18002A570`, `0x18002A7D0`, `0x18000E5A0` |
| `0x68` | `void (*)(int action, SchemaClassInfoData_t*, void*)` | optional finalize callback (`action==1` before, `action==0` after registration) | `0x180029D20`: `v11 = *(void**) (a1+104); if (v11) v11(1, a1, 0);` later `v24(0, a1, 0)` |

### 4.1 `SchemaClassFieldData_t` (stride `0x20`) — VERIFIED

| off | type | member | evidence |
|---|---|---|---|
| `0x00` | `const char*` | `m_pszName` | `0x180029B50` stride `0x20`; `0x18002B4A0` returns `*(QWORD*)field`; `0x18000E5A0` `*(char**)(f)` |
| `0x08` | `CSchemaType*` | `m_pType` | `0x18002B540` returns `*(QWORD*)(f+8)`; `0x180029D20` rewrites `f+8` when it is a tagged fixup index (`& 0xF000000000000000 == 0xF000000000000000`) |
| `0x10` | `int32` | `m_nOffset` | `0x18002B480` = `entryBase + *(DWORD*)(f+0x10)`; `0x18000E5A0` compares `*(DWORD*)(f+16)` → `"Field Offset"` mismatch |
| `0x14` | `uint16` | `m_nMetadataCount` (read as u16; high bytes never touched) | `0x180029B50` `16 * *(WORD*)(f+0x14)` extra bytes; `0x18000E5A0` builds `{*(u16*)(f+20), *(QWORD*)(f+24)}` |
| `0x16` | `uint16` | padding / unused | UNVERIFIED (no reader) |
| `0x18` | `SchemaMetadataEntryData_t*` | `m_pMetadata` | `0x18000E5A0` passes `*(QWORD*)(f+24)` as the tag-array of the `{count,ptr}` pair consumed by `0x18002C520` |

### 4.2 `SchemaClassBaseClassData_t` (stride `0x10`) — VERIFIED

| off | type | member | evidence |
|---|---|---|---|
| `0x00` | `int32` | `m_nOffset` | `0x18002B5C0` `*(DWORD*)(entry + pBaseClasses)`; `0x18002A100` `"Offset: %d"` |
| `0x08` | `SchemaClassInfoData_t*` | `m_pClassInfo` | `0x18002B5C0` `*(QWORD*)(entry + 8)`; `0x18000B870` prints `*(char**)(baseInfo+8)` |

`0x04` is padding (the decompiler always loads `+0x00` as `int32` and `+0x08` as pointer).

### 4.3 Class flag bits (`m_nFlags` at `+0x60`) — VERIFIED from `0x18000E5A0`

`0x18000E5A0` prints one flag per differing bit; the strings are the schema macro names:

| bit | name |
|---|---|
| 0 | `SCHEMA_CF1_HAS_VIRTUAL_MEMBERS` |
| 1 | `SCHEMA_CF1_IS_ABSTRACT` |
| 2 | `SCHEMA_CF1_HAS_TRIVIAL_CONSTRUCTOR` |
| 3 | `SCHEMA_CF1_HAS_TRIVIAL_DESTRUCTOR` |
| 4 | `SCHEMA_CF1_LIMITED_METADATA` |
| 6 | `SCHEMA_CF1_MODULE_LOCAL_TYPE_SCOPE` |
| 7 | `SCHEMA_CF1_GLOBAL_TYPE_SCOPE` |
| 8 | `SCHEMA_CF1_CONSTRUCT_ALLOWED` |
| 9 | `SCHEMA_CF1_CONSTRUCT_DISALLOWED` |
| 10 | `SCHEMA_CF1_INFO_TAG_MNetworkAssumeNotNetworkable` |
| 11 | `SCHEMA_CF1_INFO_TAG_MNetworkNoBase` |
| 12 | `SCHEMA_CF1_INFO_TAG_MIgnoreTypeScopeMetaChecks` |
| 13 | `SCHEMA_CF1_INFO_TAG_MDisableDataDescValidation` |
| 14 | `SCHEMA_CF1_INFO_TAG_MClassHasEntityLimitedDataDesc` |
| 15 | `SCHEMA_CF1_INFO_TAG_MClassHasCustomAlignedNewDelete` |
| 18 | `SCHEMA_CF1_INFO_TAG_MHasKV3TransferPolymorphicClassname` |

Additionally, `0x18002A7D0`/`0x180029D20` test `0x1000` and `0x20000` (the latter only with
`MConstructibleClassBase`-style diagnostics in `0x18002A570`, so `0x20000` is
`MConstructibleClassBase` — INFERRED from the message text).

### 4.4 Legacy offsets — **not present in this module**

There is exactly one class-info layout in `schemasystem.dll`. Every consumer
(`0x18000FC00`, `0x18000FF90`, `0x180029B50`, `0x180029D20`, `0x18002A100`,
`0x18002A570`, `0x18002A7D0`, `0x18000B870`, `0x18000E5A0`, `0x18002AD10`,
`0x18002B3E0`, `0x18002B5C0`) uses the offsets in §4, and no function performs a
version test or holds a second set of offsets. The "old" data in this DLL is the **KV3
introspection** format handled by `ConvertOldIntrospectedResourceDataToKV3`
(`0x180008650` → `0x180006AE0`), which is unrelated to `SchemaClassInfoData_t`.

The layout that public dumps historically called *legacy*
(`name@0x00, module@0x08, size@0x10, fieldCount@0x14, staticFieldCount@0x16,
metadataCount@0x18, align@0x1A, baseClassCount@0x1C, pFields@0x20, pBaseClasses@0x28,
pStaticFields@0x30, pMetadata@0x38, pTypeScope@0x40`) is **UNVERIFIED** here and is
*not* what this binary reads: this binary's record is that layout **shifted by `+0x10`
from `size` on**, with `m_pCanonical`/`m_NameSymbol` added and
`staticFieldCount`→`staticMetadataCount`. Treat the legacy table as unsupported for this
build until a reader is found (see §10).

---

## 5. `SchemaEnumInfoData_t` (`sizeof` ≈ `0x50`, INFERRED from `+80` in `0x1800297C0`)

| off | type | member | VERIFIED evidence |
|---|---|---|---|
| `0x00` | `SchemaEnumInfoData_t*` | `m_pCanonical` | `0x180029840` `if (*(QWORD*)a1) ...` / `*(QWORD*)a1 = <canonical>` |
| `0x08` | `const char*` | `m_pszName` | `0x18000FF90` `*(BYTE**)(a3+8)`; `0x18000B870` `*(char**)(v9+8)` |
| `0x10` | `const char*` | `m_pszProject` | `0x180029840` `*(QWORD*)(a1+16) = a4` |
| `0x18` | `uint8` | `m_nSize` (reported by `CSchemaType_DeclaredEnum::GetSize`, `0x18002C1D0` reads `enumData+0x18`) | VERIFIED read |
| `0x19` | `uint8` | `m_nAlign` (same function reads `enumData+0x19`) | VERIFIED read |
| `0x1A` | `uint16` | `m_nFlags` (`0x18002A7D0` tests bits `0x2`, `0x4`, `0x40`) | VERIFIED |
| `0x1C` | `uint16` | `m_nEnumeratorCount` | `0x18000B870` `*(uint16*)(v9+28)`; `0x18000F4F0` compares `+28`; `0x1800297C0` |
| `0x1E` | `uint16` | `m_nStaticMetadataCount` | `0x180029790` copies `enum+0x1E` into `binding+0x10`; `0x1800297C0` adds `16*count` |
| `0x20` | `SchemaEnumeratorInfoData_t*` | `m_pEnumerators` | `0x18000B870` `*(QWORD*)(v9+32)`; `0x1800297C0` stride 32 |
| `0x28` | `void*` | per-enumerator `uint16[]` side array (added `2*count` bytes by `0x1800297C0`) | VERIFIED existence, role INFERRED |
| `0x30` | `SchemaMetadataEntryData_t*` | `m_pStaticMetadata` | `0x180029790` copies `enum+0x30` into `binding+8`; `0x18000C340` reads tags |
| `0x38`+ | — | no readers observed | UNVERIFIED |

### 5.1 `SchemaEnumeratorInfoData_t` (stride `0x20`) — VERIFIED

| off | type | member | evidence |
|---|---|---|---|
| `0x00` | `const char*` | `m_pszName` | `0x18000B870` `*(char**)(elem+0)` |
| `0x08` | `int64` | `m_nValue` | `0x18000B870` prints `"%-40s = 0x%016llX (%lld)"` from `elem+8` |
| `0x10` | `uint16` | `m_nMetadataCount` | `0x1800297C0` `16 * *(WORD*)(elem+0x10)` |
| `0x18` | `SchemaMetadataEntryData_t*` | `m_pMetadata` | INFERRED (parallel to the field record; the size formula implies a 16-byte entry array) |

### 5.2 `SchemaMetadataEntryData_t` (`stride 0x10`) — VERIFIED

`{ const char* m_pszName; const char* m_pszValue; }` — `0x18002C520` walks
`count` entries of 16 bytes, compares `entry[0]` with `strcmp`, returns `entry[1]`
(used for `"MFieldVerificationName"` and tag enumeration in `0x18000C340`).

---

## 6. Internal binding record (40 bytes) — VERIFIED

Produced by `0x180029B20` (class) and `0x180029790` (enum), consumed by
`0x18000B050` (the `schema_*_list_bindings` printer) and `0x18000C340`:

```
+0x00 const char*  m_pszName          (= data+0x08)
+0x08 void*        m_pStaticMetadata  (class data+0x48 / enum data+0x30)
+0x10 int32        m_nStaticMetaCount (= data+0x26 / data+0x1E, u16 widened)
+0x18 void*        m_pClassData       (0 for enums)
+0x20 void*        m_pEnumData        (0 for classes)
```

`0x18000B050`: `v13 = entry[3]` (class), `v24 = entry[4]` (enum);
`0x18000C340`: `count = *(int*)(entry+0x10)`, `tags = *(void**)(entry+8)`.

---

## 7. `CUtlTSHash` — class/enum binding containers (VERIFIED)

Ctor calls in `0x180011860`:

```c
CUtlMemoryPoolBase::CUtlMemoryPoolBase((void*)(this + 1376), 24, 256, 8, GROW_MODE(2), 0, 0);
... 256 buckets at this+1472, 24 bytes each ...
*(BYTE*)(this + 7616) = 0;                       // "dirty"/rehash flag
CUtlMemoryPoolBase::CUtlMemoryPoolBase((void*)(this + 7632), 24, 256, 8, GROW_MODE(2), 0, 0);
... 256 buckets at this+7728 ...
*(BYTE*)(this + 13872) = 0;
```

Consequences (all VERIFIED):

* class hash at `scope+0x560` (1376), spans `[0x560, 0x1DD0)` = **6256 bytes**;
  enum hash at `scope+0x1DD0` (7632), same size; `0x1DD0 + 0x1870 = 0x3640 = sizeof(scope)`.
* **node pool**: `CUtlMemoryPoolBase`, block size **24 bytes**, **256 blocks per blob**
  (6144-byte blobs), grow mode 2, no name/attribute.
* **element/node count** at `hash+0x0C` (`*(int*)(scope+0x56C)` / `+0x1DDC`) — it sits inside
  the pool header that starts at `hash+0x00` (allocated-block counter; the block size is the
  node size, so blocks == nodes). `0x18000AAD0` / `0x18000AD90` trust it as the exact element
  count when reserving their snapshot array.
* **256 buckets**, `hash+0x60` (96) .. `+0x1860`, stride **24**:

```
+0x00  CThreadSpinRWLock  m_lock      (8-byte SRWLOCK)
+0x08  node*              m_pFirst
+0x10  node*              m_pLast
```

  (`0x180018920` uses `(char*)hash + 24*idx + 96` and `bucket[1]`/`bucket[2]`.)
* **node** (24 bytes) — `0x180018920`:

```
+0x00  uint32   m_nHash   (int32 key: already-hashed name)
+0x04  (pad)
+0x08  node*    m_pNext
+0x10  void*    m_pValue  (→ SchemaClassInfoData_t* / SchemaEnumInfoData_t*)
```

* lookup `0x180018810(hash, key)` mixes the key a second time
  (`(4097*k + 2127912214) ^ (...>>19) ^ 0xC76123C`, then
  `(33*x + 374761393) << 9`, further folded) and uses the low byte as the bucket index;
  it walks `bucket->m_pFirst` … `m_pLast` comparing `node->m_hash`.
  **Collisions are only detected later** by `0x18000FC00`/`0x18000FF90`, which compare the
  stored name strings and `Plat_FatalError("Structure name collision: '%s' and '%s' (%d)")`.
* insert `0x180018920` takes the bucket lock exclusively, `CUtlMemoryPoolBase::Alloc`
  allocates the 24-byte node, links it as the new `m_pLast`, sets `hash+0x1860 = 1`.

Container header `+0x00..+0x5F` is the `CUtlMemoryPoolBase`-derived pool object (its internals
live in `tier0.dll`; of it, only `+0x0C` is read by this module). The half-word `& 0x7FFF`
masks seen in the inline lookups of §3.4 belong to the *type-kind maps*, not to these two
hash containers.

---

## 8. `CSchemaType` and subclasses

Base layout (VERIFIED by destructor `0x18000CD60` + `GetDebugName` `0x18002B7E0` +
`IsInTypeScope` `0x18000CD50`):

```
+0x00 void**  vtable
+0x08 CUtlString m_szName        (8-byte handle; the qword stored here IS the raw `char*`)
+0x10 CSchemaSystemTypeScope* m_pTypeScope
+0x18 uint8   m_nTypeCategory
+0x19 uint8   m_nAtomicCategory
+0x1A uint8[6] pad
= 0x20
```

`sizeof(CSchemaType) == 0x20` (INFERRED — every derived class adds its first member at
`+0x20`).

| class | size | added members | evidence |
|---|---|---|---|
| `CSchemaType` | `0x20` | — | dtor clears name only |
| `CSchemaType_Builtin` | `0x28` | `+0x20 int32 m_nIndex`, `+0x24 uint8 m_nSize` | inline in scope, ctor `0x180012240` (`*(DWORD*)(rec+0x20)=index`, `*(BYTE*)(rec+0x24)=size`), `GetSize` `0x18000D040`, `IsBuiltinIndex` `0x18000D0D0` |
| `CSchemaType_Ptr` | `0x28` | `+0x20 CSchemaType* m_pInner` | alloc 40 in `0x1800125D0`; `0x18000CDE0` returns `+0x20` |
| `CSchemaType_Bitfield` | `0x28` | `+0x20 int32 m_nBits` | alloc 40 in `0x180012EC0`; `0x18000CFF0` |
| `CSchemaType_DeclaredClass` | `0x30` | `+0x20 SchemaClassInfoData_t* m_pClassInfo`, `+0x28 uint8` | alloc 48 in `0x180014840`; `0x18002C3B0` writes/validates `+0x20` |
| `CSchemaType_DeclaredEnum` | `0x30` | `+0x20 SchemaEnumInfoData_t* m_pEnumInfo` | alloc 48 in `0x1800160B0`; `*(QWORD*)(type+32) = enumData` |
| `CSchemaType_FixedArray` | `0x30` | `+0x20 int32 m_nCount`, `+0x24 uint16 m_nStride`, `+0x26 uint8 m_nAlign`, `+0x28 CSchemaType* m_pElement` | alloc 48 in `0x180012920`; `GetSize` `0x18000CF30` = `count*stride` |
| `CSchemaType_Atomic` | `0x30` | `+0x20 void* m_pResolvedData`, `+0x28 uint32 m_nAtomicId`, `+0x2C uint16 m_nSize`, `+0x2E uint8 m_nAlign` | alloc 48 in `0x1800131F0`; `GetSize`/`GetAlign` `0x18000D0E0` reads `+0x2C/+0x2E`; `IsAtomicId` `0x18000D210` reads `+0x28` |
| `CSchemaType_Atomic_T` | `0x38` | atomic + `+0x30 CSchemaType* m_pTemplateArg` | alloc 56 in `0x180013800` |
| `CSchemaType_Atomic_I` | `0x38` | atomic + `+0x30 int32 m_nValue` | alloc 56 in `0x180014370` |
| `CSchemaType_Atomic_TT` | `0x40` | atomic + `+0x30`, `+0x38` | alloc 64 in `0x180013FD0` |
| `CSchemaType_Atomic_CollectionOfT` | `0x50` | atomic + `+0x30`, `+0x38`, `+0x40 uint16`, `+0x48 size_t` | alloc 80 in `0x180013BB0` |

### 8.1 Type categories (VERIFIED from the `*(WORD*)(obj+24)` stores in the ctors)

`m_nTypeCategory` / `m_nAtomicCategory` pairs written by each constructor:

| literal | cat | atomicCat | class |
|---|---|---|---|
| `1280` = `0x0500` | 0 | 5 | `CSchemaType_Builtin` (ctor `0x180011860`) |
| `1281` = `0x0501` | 1 | 5 | `CSchemaType_Ptr` |
| `1282` = `0x0502` | 2 | 5 | `CSchemaType_Bitfield` |
| `1283` = `0x0503` | 3 | 5 | `CSchemaType_FixedArray` |
| `4` = `0x0004` | 4 | 0 | `CSchemaType_Atomic` |
| `260` = `0x0104` | 4 | 1 | `CSchemaType_Atomic_T` |
| `516` = `0x0204` | 4 | 2 | `CSchemaType_Atomic_CollectionOfT` |
| `772` = `0x0304` | 4 | 3 | `CSchemaType_Atomic_TT` |
| `1028` = `0x0404` | 4 | 4 | `CSchemaType_Atomic_I` |
| `1285` = `0x0505` | 5 | 5 | `CSchemaType_DeclaredClass` |
| `1286` = `0x0506` | 5 | 6 | `CSchemaType_DeclaredEnum` |

(`IsA` is literally the slot-8 default `this->cat==cat && (this->atomicCat==atomicCat || atomicCat==0)`,
`0x18000CD30`.)

### 8.2 `CSchemaType` vtable — 17 slots, `0x180058850`

Roles from the override matrix + bodies:

| slot | role | base impl | notable overrides |
|---|---|---|---|
| 0 | `bool EnsureResolved()` — lazily materialise the bound class/enum/atomic data; returns "is resolved" | `0x18000CCE0` → 0 | `DeclaredClass` `0x18000D660` (`+0x20 != 0`, *no* lazy path — `+0x20` is set at registration by `0x18002C3B0`), `DeclaredEnum` `0x18000D740` (calls scope **slot 33** `0x180016930`), `Atomic` `0x18000D220` / `Atomic_T` `0x18000D280` (call scope **slot 32** `0x180016660` with the atomic id), `Ptr` `0x18000CDB0`, `FixedArray` `0x18000CEF0` (delegate to the inner type) |
| 1 | `void GetDebugName(CBufferString&, bool bReset)` → `"<name, cat N>"` | `0x18002B7E0` | per-class |
| 2 | `void DebugPrint(LoggingChannel, const char* tag)` → `"%s Schema Type: %s\n"` | `0x18002C4A0` | `DeclaredClass` `0x18002C510` |
| 3 | `bool GetSize(int* pSize, uint8* pAlign)` | `_purecall` | `Builtin` `0x18000D040`, `Ptr` `0x18000CE10` (8/8), `FixedArray` `0x18000CF30`, `Bitfield` `0x18000CFF0`, `Atomic` `0x18000D0E0`, `DeclaredClass` `0x18002C160`, `DeclaredEnum` `0x18002C1D0` |
| 4 | `bool IsSameObject(const CSchemaType*)` — pointer identity | `0x18000CCF0` (`this == a2`) | `DeclaredClass` `0x18002B770` (walks `m_pBaseClasses[0]` chain) |
| 5 | `CSchemaType* GetInnerType()` | `0x18000CD00` → 0 | `Atomic_T` `0x18000D300` (`+0x30`), `Ptr` `0x18000CDE0` (`+0x20`), `FixedArray` `0x18000CF00` (`+0x28`) |
| 6 | `bool GetInnerType(CSchemaType** out)` | `0x18000CD10` (`*out = this`) | same three |
| 7 | `bool IsDerivedFrom(const CSchemaType*)` | `0x18000CD20` (`a2 == this`) | `DeclaredClass` `0x18000D670` (`0x180029FE0(a,b) >= 0`), `Ptr` `0x18000CE20` |
| 8 | `bool IsA(uint8 cat, uint8 atomicCat)` | `0x18000CD30` | `Atomic_T` `0x18000D330`, `Ptr` `0x18000CEC0`, `FixedArray` `0x18000CF50` |
| 9 | `bool IsSameType(const CSchemaType*)` (deep equality) | `_purecall` | `Builtin` `0x18000D060`, `Atomic` `0x18000D110`, `Ptr` `0x18000CE60`, `FixedArray` `0x18000CF80`, `Bitfield` `0x18000D000`, `CollectionOfT` `0x18000D460`, `DeclaredClass` `0x18000D6B0`, `DeclaredEnum` `0x18000D790` |
| 10 | `bool IsNamed(const char*)` | `0x18000CCE0` → 0 | `Builtin` `0x18000D090` (strcmp with `+0x08`), `DeclaredClass` `0x18002C2B0` |
| 11 | `bool IsBuiltinIndex(int)` | `0x18000CCE0` → 0 | `Builtin` `0x18000D0D0` (`+0x20 == idx`) |
| 12 | `bool IsAtomicId(int)` | `0x18000CCE0` → 0 | all `Atomic*` `0x18000D210` (`+0x28 == id`) |
| 13 | `bool IsClassName(const char*)` | `0x18000CCE0` | `DeclaredClass` `0x18002C2B0` |
| 14 | `bool IsEnumName(const char*)` | `0x18000CCE0` | `DeclaredEnum` `0x18002C310` |
| 15 | `bool IsInTypeScope(const void* scope)` | `0x18000CD50` (`+0x10 == a2`) | — |
| 16 | `void* scalar deleting destructor` | `0x18000CD60` | — |

---

## 9. Registration pipeline (how the structures are used)

1. A module calls the exported `InstallSchemaBindings` → `0x180038B90` → 4 passes over the
   callback list at `0x180071F80`; `CSchemaSystem::slot 34` (`0x1800105F0`) then runs each
   per-module callback through `sub_180029D20` (class) and `CSchemaSystem::slot 33`
   (`0x180010580`) through `sub_180029840` (enum).
2. `sub_180029D20(classData, sys, moduleName /*a3*/, projectName /*a4*/, baseInfos, tier, err)`:
   bails out if `classData->m_pCanonical (+0x00)` is already set; runs the
   `+0x68` finalize callback with `action=1`; fixes up field types encoded as
   `0xF000000000000000 | index` into `baseInfos[index]`; stores
   `+0x10 = projectName`, `+0x18 = MakeGlobalSymbolCaseSensitive(name)`;
   resolves the scope with `sys->slot 14 (tier, moduleName)` → `+0x50`;
   calls `CSchemaSystemTypeScope::InsertNewClassBinding` (slot 0) → `+0x00`;
   then `CSchemaSystemTypeScope::Type_DeclaredClass` (slot 12) → `+0x58`;
   computes `+0x2A` / `+0x2C` from the base-class graph.
3. `InsertNewClassBinding` (`0x18000FC00`) hashes `data->m_pszName (0x08)`, looks the name
   up in the class hash `+0x560`, registers `Type_DeclaredClass`, then for each of
   `m_nBaseClassCount (0x29)` base records `m_pBaseClasses (0x38) + 16*i` resolves
   `baseInfo = *(baseRec + 8)` via `FindClass(baseInfo->m_pszName)` and patches it back with
   `sub_180029B10`; a base registered after its derived class is a fatal error
   (`"subclass '%s' registered before base class '%s'"`).
4. Enums: `sub_180029840` → `InsertNewEnumBinding` (slot 1) which stores
   `enumData` at `declaredEnumType + 0x20`.

---

## 10. Remaining unverified contracts

| # | question | why it is unresolved | concrete next check |
|---|---|---|---|
| 1 | `SchemaClassInfoData_t +0x2C` and `+0x2E` | written by `0x180029D20` (`+0x2C = 0x180029AB0(firstBase)+1`), but **no reader** in this module; `+0x2E` has neither reader nor writer | open a module that *produces* schema data (e.g. `client.dll`) and inspect its `SchemaClassInfoData_t` initialisers; or check an older/newer `schemasystem.dll` where a consumer reads them |
| 2 | `SchemaClassInfoData_t +0x40` | no reader/writer in this module; historically `m_pStaticFields` | same as #1 — look for a dumper that walks static fields |
| 3 | whether a *static-field* array exists at all in this build | `0x180029B50` accounts for exactly `sizeof(classdata) + 0x20*f + 0x10*fieldMeta + 0x10*bases + 0x10*staticMeta`; nothing else | grep producers in `client.dll`/`engine2.dll` for the `static_field` registration macro output |
| 4 | "legacy" `SchemaClassInfoData_t` (`size@0x10`, `pFields@0x20`, `pTypeScope@0x40`) | no code path in `schemasystem.dll` reads that layout; no version test found | search the whole `bin/win64` set for a consumer using `+0x10 as int32 size`; until then treat legacy as unsupported |
| 5 | `CSchemaType` base `sizeof == 0x20` | inferred (no allocation of the abstract base exists) | none needed unless an object of exact base type is observed |
| 6 | role of the 48-byte map header bytes `+0x18..+0x1F`, `+0x1A` in particular | ctor writes `0xFFFF` there, no reader observed | decompile `CUtlRBTree`-style insert helpers `0x180017570/0x180017700/0x180017830` beyond the inlined fast path |
| 7 | `SchemaEnumInfoData_t +0x28` (uint16-per-enumerator array) and `+0x38..` | only referenced by the size calculator `0x1800297C0`, not by any accessor | same producer check as #1 |
| 8 | `CSchemaTypeScope` slots 30/31/32 semantics (`+0x28 = 1` writes) | bodies verified, purpose unclear | trace callers of `slot 30/31` |
| 9 | `CUtlTSHash` header `+0x00..+0x0B` (pool internals) | lives in `tier0.dll`; only `+0x0C (count)` is read locally | not required by a dumper; only if pool-block accounting matters |
| 10 | `m_nFlags` bits `0x1000`, `0x20000` names | only tested, the enum name is inferred from message text | find the flag-name table (not present as strings in this DLL) |

---

## 11. Citation index (function → what it proves)

| function | proves |
|---|---|
| `0x180011860` | `CSchemaSystemTypeScope` ctor: size `0x3640`, name buffer, builtins[14], 11 maps, 2 hash containers, pool geometry |
| `0x180011350` | scope allocation size 13888; module→scope table `+0x190/+0x198/+0x1A8` |
| `0x180011270` | global scope at `0x180072FD0` |
| `0x18000FC00` | `InsertNewClassBinding`; class `name@0x08`, `baseCount@0x29`, `pBaseClasses@0x38` (stride 16), `baseInfo+0x08` = name |
| `0x18000FF90` | `InsertNewEnumBinding`; enum `name@0x08`, `DeclaredEnum.m_pEnumInfo@+0x20` |
| `0x1800102B0`/`0x180010390` | class hash `+0x560`, node value at `+0x10` |
| `0x1800103F0`/`0x1800104D0` | enum hash `+0x1DD0` |
| `0x180018810`/`0x180018920` | hash node/bucket/list geometry, key at `node+0`, value at `node+0x10`, 24-byte stride |
| `0x18000AAD0`/`0x18000AD90` | element count at container `+0x0C`; buckets at `+0x60`, 256 × 24 |
| `0x18000B050` | binding record 40 bytes; class `size@0x20`, `fieldCount@0x24`; enum `count@0x1C` |
| `0x18000B870` | class `size+0x20`, `align+0x28`, `flags+0x60`, `baseCount+0x29`, `pBaseClasses+0x38`; enum `name+0x08`, `count+0x1C`, `pEnumerators+0x20` (stride 32, value `+0x08`) |
| `0x18000BE20` | class `size@0x20` again |
| `0x18002A100` | dump: `SizeOf+0x20`, `AlignOf+0x28`, flags, bases, fields |
| `0x18002AD10`, `0x18002B290`, `0x18002B3E0`, `0x18002B480`, `0x18002B4A0`, `0x18002B540` | field iteration: `fieldCount@0x24`, `pFields@0x30`, `name@+0x00`, `type@+0x08`, `offset@+0x10` |
| `0x18002B5C0`, `0x180029A50`, `0x180029AB0` | base-class iteration: `pBaseClasses@0x38`, `+0x08` base info, `offset@+0x00`, `baseCount@0x29` |
| `0x180029B50` | class static-binding size: `0x70` header, `0x20`/field, `0x10`/field-meta, `0x10`/base, `0x10`/static-meta |
| `0x1800297C0` | enum static-binding size: `0x50` header, `0x20`/enumerator, `0x10`/enum-meta |
| `0x180029B20`/`0x180029790` | binding record fields; class `staticMeta = +0x48/+0x26`, enum `+0x30/+0x1E` |
| `0x18000C340` | metadata tag arrays are 16-byte `{name,value}`, bound to `binding+8/+0x10` |
| `0x18000E430` | the class-level metadata is labelled **"Static Metadata Count" / "Meta tag name"** |
| `0x18000E5A0` | flag names + `fieldCount+0x24`, `size+0x20`, field `name/+0x00`, `offset/+0x10`, `metaCount/+0x14`, `metaPtr/+0x18` |
| `0x180029D20` | class finalize: `+0x00` canonical, `+0x10` project, `+0x18` symbol, `+0x50` scope, `+0x58` declared type, `+0x60` flags, `+0x68` callback, `+0x2A/+0x2C` base depths |
| `0x18002A7D0` | enum `+0x1A` flags; class-field type-scope validation |
| `0x18002C160`/`0x18002C1D0` | `DeclaredClass` size/align from `classInfo+0x20/+0x28`; `DeclaredEnum` from `enumInfo+0x18/+0x19` |
| `0x18002C3B0` | `CSchemaType_DeclaredClass.m_pClassInfo` at `+0x20` |
| `0x18002C520` | metadata lookup `{int count; entry* }`, 16-byte entries |
| `0x1800125D0`, `0x1800131F0`, `0x180013800`, `0x180013BB0`, `0x180013FD0`, `0x180014370`, `0x180014840`, `0x1800160B0`, `0x180012920`, `0x180012EC0` | `CSchemaType*` sizes, category words, per-kind map bases |
| `0x18000CD60`, `0x18000CD50`, `0x18002B7E0` | `CSchemaType` base layout (`name@0x08`, `scope@0x10`, cats `@0x18/0x19`) |
| `0x18000D890` | `CSchemaSystem` global at `0x180076610`, console command handlers, `CSchemaSystem` ctor |
| `0x180037490` | exported `CreateInterface` dispatch |
| `0x180038D10`, `0x180038B90` | exported `InstallSchemaBindings`, 4-pass registration |

---

## Appendix A — verbatim decompiler excerpts (Hex-Rays, trimmed with `…`)

### A.1 `0x180011860` — `CSchemaSystemTypeScope` ctor (geometry proof)

```c
*(_QWORD *)a1 = &CSchemaSystemTypeScope::`vftable';
v4 = a1 + 280;
*(_QWORD *)(a1 + 264) = 0;
*(_BYTE *)(a1 + 272) = 0;
for ( i = 14; i != 0; --i )
{
  *(_QWORD *)(v4 + 8) = 0;
  *(_QWORD *)(v4 + 16) = 0;
  *(_WORD *)(v4 + 24) = 1280;
  *(_QWORD *)v4 = &CSchemaType_Builtin::`vftable';
  v4 += 40;
}
…
CUtlMemoryPoolBase::CUtlMemoryPoolBase(
  (CUtlMemoryPoolBase *)(a1 + 1376),
  24, 256, 8, (enum MemoryPoolGrowType_t)2, nullptr, (enum MemAllocAttribute_t)0);
v8 = (_QWORD *)(a1 + 1472);
for ( j = 256; j != 0; --j ) { *v8 = 0; v8 += 3; }
*(_BYTE *)(a1 + 7616) = 0;
v10 = (_QWORD *)(a1 + 1488);
for ( k = 256; k != 0; --k ) { *(v10 - 1) = 0; *v10 = 0; v10 += 3; }
CUtlMemoryPoolBase::CUtlMemoryPoolBase(
  (CUtlMemoryPoolBase *)(a1 + 7632),
  24, 256, 8, (enum MemoryPoolGrowType_t)2, nullptr, (enum MemAllocAttribute_t)0);
v12 = (_QWORD *)(a1 + 7728);
for ( m = 256; m != 0; --m ) { *v12 = 0; v12 += 3; }
*(_BYTE *)(a1 + 13872) = 0;
…
V_strncpy(a1 + 8, a2, 256);
*(_QWORD *)(a1 + 264) = a3;
```

### A.2 `0x180016AD0` / `0x180012240` — builtin array base `this+0x118`

```c
// 0x180016AD0 (find by name)
v9 = (unsigned __int8 **)(a1 + 288);
v10 = 0;
while ( 1 ) {
  …strcmp against *v9…
  if ( v14 == 0 ) break;
  ++v8; ++v10; v9 += 5;                  // stride 40 bytes (5 qwords)
  if ( v10 >= 14 ) { *a2 = 0; return a2; }
}
*a2 = a1 + 40 * (v8 + 7LL);              // 0x118 + 0x28*index
```

### A.3 `0x180029B50` — class "static binding size" (field/base/static-meta geometry)

```c
v1 = *(unsigned __int16 *)(a1 + 36);                       // m_nFieldCount @0x24
if ( *(_WORD *)(a1 + 36) != 0 )
{
  v4 = (_WORD *)(*(_QWORD *)(a1 + 48) + 20LL);             // pFields @0x30, +0x14 metadata count
  do {
    v5 = 0;
    if ( *v4 != 0 ) v5 = 16LL * (unsigned __int16)*v4;
    v4 += 16;                                              // +32 bytes per field
    v3 += v5 + 32;
    --v1;
  } while ( v1 != 0 );
}
v6 = 0;
if ( *(_BYTE *)(a1 + 41) != 0 ) v6 = 16LL * *(unsigned __int8 *)(a1 + 41);   // baseCount@0x29, 16B/base
v7 = v6 + v3;
v8 = *(unsigned __int16 *)(a1 + 38);                      // static metadata count @0x26
if ( (_WORD)v8 != 0 ) return v7 + 16 * v8 + 112;
else                  return v7 + 112;
```

### A.4 `0x18002B5C0` — base-class recursion (`pBaseClasses@0x38`, stride 0x10)

```c
v10 = *(unsigned __int8 *)(a2 + 41);                       // baseClassCount
…
do {
  v20 = sub_18002B5C0(
          a1,
          *(_QWORD *)(v19 + *(_QWORD *)(a2 + 56) + 8),      // baseInfo @ pBaseClasses+16*i+8
          v7,
          *(_DWORD *)(v19 + *(_QWORD *)(a2 + 56)) + a4,     // baseOffset @ pBaseClasses+16*i
          a5, a6);
  …
  v19 = v28 + 16;
} while ( !v23 );
```

### A.5 `0x18000FC00` — `InsertNewClassBinding` (name/base fixup)

```c
v9 = *(unsigned __int8 **)(a3 + 8);        // m_pszName @0x08
… murmu2a hash of v9 …
v40 = a3;
v17 = sub_180018810(a1 + 172);             // class hash @ +0x560 (172 qwords)
…
sub_180018920(a1 + 172, v16, &v40);
v26 = (*(__int64 (__fastcall **)(_QWORD *, unsigned __int64 *, _QWORD))(*a1 + 96LL))(
        a1, &v40, *(_QWORD *)(a3 + 8));    // slot 12 = Type_DeclaredClass
sub_18002C3B0(*v26, a3);
v27 = *(unsigned __int8 *)(a3 + 41);       // baseClassCount @0x29
if ( *(_BYTE *)(a3 + 41) != 0 ) {
  do {
    v40 = *(_QWORD *)(*(_QWORD *)(a3 + 56) + 16LL * (int)v10 + 8);   // baseInfo
    v29 = (*(__int64 (__fastcall **)(_QWORD *, _QWORD))(v28 + 200))(a1, *(_QWORD *)(v40 + 8)); // FindClass(name)
    if ( v29 == 0 ) Plat_FatalError("Schema registration error - subclass '%s' registered before base class '%s'\n", …);
    sub_180029B10(a3, v10++, v29);         // pBaseClasses[16*i+8] = resolved info
  } while ( (int)v10 < v27 );
}
```

### A.6 `0x180029D20` — class finalize (`+0x10`, `+0x18`, `+0x50`, `+0x58`, `+0x2A`, `+0x2C`)

```c
if ( *(_QWORD *)a1 != 0 ) return 1;                        // already registered
v11 = *(void (__fastcall **)(__int64, __int64, _QWORD))(a1 + 104);   // +0x68 finalize callback
if ( v11 != nullptr ) v11(1, a1, 0);
…
v15 = 0;
*(_QWORD *)(a1 + 16) = a4;                                 // +0x10 project string
if ( *(_WORD *)(a1 + 36) != 0 ) {                          // fieldCount @0x24
  do {
    v17 = *(_QWORD *)(a1 + 48) + 32LL * v15;               // pFields @0x30
    v18 = *(_QWORD *)(v17 + 8);
    if ( (v18 & 0xF000000000000000uLL) == 0xF000000000000000uLL )
      *(_QWORD *)(v17 + 8) = *(_QWORD *)(v16 + 8LL * (unsigned int)v18);  // tagged fixup
    ++v15;
  } while ( v15 < *(_WORD *)(a1 + 36) );
}
v19 = *(_DWORD *)(a1 + 96);                                // flags @0x60
if ( (v19 & 0x80) != 0 ) v20 = 0;
else                     v20 = ((v19 & 0x40) == 0) + 1;    // tier selector
v22 = (*(__int64 (__fastcall **)(__int64, _QWORD, __int64, _QWORD))(*(_QWORD *)a2 + 112LL))(a2, v20, a3, 0);
*(_QWORD *)(a1 + 80) = v22;                                // +0x50 m_pTypeScope
…
v25 = (**(__int64 (__fastcall ***)(__int64, __int64, __int64))v23)(v23, a3, a1);  // typescope slot 0
v26 = *(_QWORD *)(a1 + 8);
*(_QWORD *)a1 = v25;                                       // +0x00 canonical
v28 = *(_QWORD *)(a1 + 8);
*(_QWORD *)(a1 + 24) = MakeGlobalSymbolCaseSensitive(v26); // +0x18
v29 = (__int64 *)(*(__int64 (__fastcall **)(__int64, char *, __int64))(*(_QWORD *)v23 + 96LL))(v23, &v37, v28);
…
*(_QWORD *)(a1 + 88) = v31;                                // +0x58 declared type
if ( (_BYTE)v32 != 0 ) {
  … for each base: v36 = max(v36, sub_180029A50(baseInfo)) …
  *(_WORD *)(a1 + 42) = v36 + 1;                           // +0x2A depth
  LOWORD(v12) = sub_180029AB0(*(_QWORD *)(*(_QWORD *)v33 + 8LL)) + 1;
} else *(_WORD *)(a1 + 42) = 1;
*(_WORD *)(a1 + 44) = v12;                                 // +0x2C
```

### A.7 `0x18000E430` — the class-level metadata tag array is *static metadata*

```c
if ( *a5 != *a6 )
{
  v8 = sub_18000C970((__int64)v18, "%s: %d != %d", "Static Metadata Count", *a5, *a6);
  …
}
v11 = min(*a5, *a6);
if ( v11 > 0 ) {
  do {
    v14 = *(const char **)(v13 + *((_QWORD *)a5 + 1));      // entry[0] = name
    if ( strcmp(v14, *(const char **)(v13 + *((_QWORD *)a6 + 1))) != 0 )
      … "%s: '%s' != '%s'", "Meta tag name", v14, …
    v13 += 16;                                             // 16-byte entries
  } while ( --v12 );
}
```

### A.8 `0x180018920` — hash insert (bucket/node geometry)

```c
v9 = (RTL_SRWLOCK *)((char *)a1 + 24 * idx + 96);           // bucket = hash+0x60, stride 24
…
AcquireSRWLockExclusive(v9);
v13 = (RTL_SRWLOCK *)v9[1].Ptr;                            // m_pFirst
v10 = (RTL_SRWLOCK *)v9[2].Ptr;                            // m_pLast
if ( v10 == v13 ) goto LABEL_20;
while ( LODWORD(v10->Ptr) != a2 ) { v10 = (RTL_SRWLOCK *)v10[1].Ptr; if ( v10 == v13 ) goto LABEL_20; }
…
LABEL_20:
  *((_BYTE *)a1 + 6240) = 1;                               // dirty flag
  v10 = (RTL_SRWLOCK *)CUtlMemoryPoolBase::Alloc(a1);
  v10[1].Ptr = v9[2].Ptr;                                  // node->m_pNext = bucket last
  v9[2].Ptr = v10;                                         // bucket last = node
  LODWORD(v10->Ptr) = a2;                                  // node->m_nHash
  v10[2].Ptr = *a3;                                        // node->m_pValue
ReleaseSRWLockExclusive(v9);
```

### A.9 `0x1800125D0` — `CSchemaType_Ptr` construction (type layout + category word)

```c
v24 = (*(__int64 (__fastcall **)(_QWORD, __int64))(*g_pMemAlloc + 8LL))(g_pMemAlloc, 40);
v25 = v24;
if ( v24 != 0 )
{
  *(_QWORD *)(v24 + 8) = 0;             // CUtlString name
  *(_QWORD *)(v24 + 16) = a1;           // m_pTypeScope
  *(_WORD *)(v24 + 24) = 1281;          // cat=1, atomicCat=5  (0x0501)
  *(_QWORD *)v24 = &CSchemaType_Ptr::`vftable';
  *(_QWORD *)(v24 + 32) = 0;            // m_pInner
}
…
CUtlString::Set((CUtlString *)(v25 + 8), v8);
*(_QWORD *)(v25 + 32) = v34;            // m_pInner = inner type
*a2 = sub_180017830(a1 + 840, &v34, &v33);   // Ptr cache @ +0x348
```

### A.10 `0x18000B870` — `schema_dump_binding` (class + enum field offsets in one place)

```c
// class branch (v14 = SchemaClassInfoData_t*)
LoggingSystem_Log(…, "Size: %d bytes (%d unaccounted, of which %d is likely alignment)\n",
                  *(_DWORD *)(v14 + 32), v29, v28);                 // +0x20
LoggingSystem_Log(…, "Alignment: %d bytes%s\n", *(unsigned __int8 *)(v14 + 40), v15);  // +0x28
LoggingSystem_Log(…, "Is Polymorphic: %s\n", (*(_BYTE *)(v14 + 96) & 1) ? "Yes" : "No");   // +0x60 bit0
…
v19 = *(unsigned __int8 *)(v14 + 41);                               // +0x29 baseClassCount
for ( i = v19; i != 0; --i ) {
  v23 = *(_QWORD *)(v4 + *(_QWORD *)(v14 + 56) + 8);                 // +0x38 pBaseClasses, stride 16
  LoggingSystem_Log(…, " - %s\n", *(const char **)(v23 + 8));        // baseInfo->m_pszName
  v4 += 16;
}
// enum branch (v9 = SchemaEnumInfoData_t*)
LoggingSystem_Log(…, "Enum '%s' …", *(const char **)(v9 + 8), …);     // +0x08
LoggingSystem_Log(…, "%d enumerators:\n", *(unsigned __int16 *)(v9 + 28));   // +0x1C
v13 = *(_QWORD *)(v9 + 32);                                          // +0x20 pEnumerators
LoggingSystem_Log(…, "%-40s = 0x%016llX (%lld)\n",
                  *(const char **)(v12 + v13), *(_QWORD *)(v12 + v13 + 8), …);  // name@0, value@8
v12 += 32;
```

