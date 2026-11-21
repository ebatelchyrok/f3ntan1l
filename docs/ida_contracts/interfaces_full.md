# Interface method contracts — full slot maps (tier0 / localize / inputsystem / particles / panorama / resourcesystem)

Status: **produced from a live IDA Pro 9.5 session via the IDA MCP (`execute_python` /
Hex-Rays) on 2026-11-21.** Every slot, address and signature below was read out of the
open databases during this session; nothing is copied from a prior document and nothing is
inferred from a symbol name alone without saying so.

This document supersedes the "Status-only / unknown; none mapped" cells for these
interfaces in [`interfaces.md`](interfaces.md) §2.1–2.2. It does **not** replace that
document's acquisition rules (§1) — they still hold and were re-confirmed here.

Companion docs: [`schema_abi.md`](schema_abi.md), [`netprops.md`](netprops.md).

---

## 0. Vocabulary and evidence tags

| Term | Meaning in this file |
|---|---|
| **CALLABLE** | Slot index, x64 argument order and return type are all read from pseudocode, and at least one call site inside the same module confirms the argument order. Safe to call with a correct `this`. |
| **CALLABLE\*** | Slot index and body verified, but the *semantic name* is inferred from data flow, not from a symbol or string. Calling is safe; relying on the meaning is a judgement call. |
| **STATUS-ONLY** | The object is reachable and its vtable is known, but the slot that would do the work is not identified. Do not call by guess. |
| **UNRESOLVED** | Feature is not exposed through this interface at all (verified absence), or the evidence is contradictory. |
| Evidence | `E1` = pseudocode/disassembly read in this session (addresses given). `E2` = type/registration data read in this session (RTTI, `InterfaceReg` nodes). `E3` = project source. |

Build: local Steam Dota 2, `game/bin/win64`, image base `0x180000000` for **all six**
modules (asserted per database; `idaapi.get_imagebase()` returned `0x180000000` in each).
All addresses below are VA; subtract `0x180000000` for RVA.

`.text` spans `0x180001000..0x1803bf000` in tier0; per-module code ranges differ, so
"is a code pointer" tests below used each module's own segment bounds.

---

## 1. Method: how each vtable was actually found

The same three-step chain worked in all six modules and is reproducible:

1. `CreateInterface` export → decompile → the walk reads `node+8` (name), calls `node+0`
   (factory) with **no arguments**, follows `node+0x10` (next), head is a global.
   Node layout `{+0x00 factory, +0x08 name, +0x10 next}` (E1).
2. The `InterfaceReg` static initializer is a function that writes
   `node[1] = "<name>"; node[0] = <factory>; node[2] = <old head>; <head> = node`.
   Found by taking data xrefs to the interface-name string. This gives the factory (E1/E2).
3. The factory is one instruction: `return &g_singleton;`. Data xrefs to `g_singleton`
   give the constructor, which writes ``mov qword ptr [obj], offset <Class>::`vftable'``.
   The vtable, its `RTTICompleteObjectLocator` at `vtable-8`, and thus the real C++ class
   name come out of that (E1/E2).

Cross-check: for every vtable below the COL's `pTypeDescriptor` was decoded and the
demangled class name is quoted, so the slot list is attached to a *named* class, not to a
guess.

Factory returning a singleton also means: **`CreateInterface` is idempotent** and the
pointer you get is a global object; two callers share it.

---

## 2. Acquisition table (all six modules)

| Module | `CreateInterface` export | `InterfaceReg` list head | Standard walk? |
|---|---|---|---|
| `tier0.dll` | `0x180211A00` | `qword_18049A610` | yes, E1 (`0x180211A00`) |
| `localize.dll` | `0x180031000` | `qword_180059480` | export present E2; initializer found E1 |
| `inputsystem.dll` | `0x180016EC0` | `qword_180046000` | export present E2; initializers found E1 |
| `particles.dll` | `0x180401CE0` | `qword_1805E3B90` | export present E2; initializer found E1 |
| `panorama.dll` | `0x1803BA8D0` | `qword_180626620` | export present E2; initializer found E1 |
| `resourcesystem.dll` | `0x18004B710` | `qword_18008F990` | yes, E1 (`0x18004B710`) |

`tier0.dll` **does** export `CreateInterface` — this closes row 2 of
[`interfaces.md`](interfaces.md) §4 ("Does `tier0.dll` export `CreateInterface`?" → yes) and
the §5.4 caveat.

`panorama.dll` additionally exports `CreatePanoramaUIEngineInternal` at `0x1800A2050`
(E2), which matters in §7.

---

## 3. `tier0.dll` — `VEngineCvar007` (class `CCvar`)

Registration (E1/E2):

- initializer `sub_180001B20`: `qword_1804A1E50 = { sub_180069110, "VEngineCvar007", next }`
- factory `sub_180069110` → `&qword_1804A1E70`
- constructor `sub_180069130` line 1: `qword_1804A1E70 = (__int64)&CCvar::`vftable'`
- **vtable `0x180403908`**, COL `0x180432890` (mdisp 0), type `.?AVCCvar@@`
- vtable length **46 slots** (`0..45`); slot 46 would be `0x180403A78`, which is the
  `-8` COL slot of the *next* vtable (`CConCommandMemberAccessor<CCvar>`, `0x180403A80`).

The interface is `ICvar` with the Source 2 logging-channel surface folded into the same
table (constructor registers `find`, `log_dumpchannels`, `log_level`, `log_verbosity`,
`log_color`, `log_flags`, `differences`, `cvarlist`, `help`, `findflags`).

### 3.1 Mapped slots

| Slot | Offset | Target | Signature (verified) | Meaning | Status |
|---:|---:|---|---|---|---|
| 0 | `+0x00` | `0x1800795C0` | `bool(this, CreateInterfaceFn)` | `Connect`; hands the factory to `sub_180211030(factory, 1)`, returns 1 | CALLABLE |
| 1 | `+0x08` | `0x1800795B0` | `void(this)` | `Disconnect` (thunk) | CALLABLE |
| 2 | `+0x10` | `0x18006A110` | `void*(this, const char*)` | `QueryInterface`; `strcmp(name,"VEngineCvar007")`, returns `this` else 0 | CALLABLE |
| 3 | `+0x18` | `0x180069AB0` | `int(this)` | `Init`; loops 18 logging channels | do not call |
| 4 | `+0x20` | `0x180069C00` | `int(this, const BYTE*)` | `Shutdown` | do not call |
| **11** | **`+0x58`** | `0x18006D220` | `uint32_t*(this, uint32_t* out, const char* name, int allow_hidden)` | **`FindCommandBase`**; returns `out`; `*out = 0xFFFFFFFF` on miss | **CALLABLE** |
| 12 | `+0x60` | `0x18006D430` | `uint32_t*(this, uint32_t* out)` | `GetFirstCommand`; `*out = 0xFFFFFFFF` at end | CALLABLE |
| 13 | `+0x68` | `0x18006D570` | `uint32_t*(this, uint32_t* out, int prev)` | `GetNextCommand` | CALLABLE |
| **17** | **`+0x88`** | `0x18006D680` | `uint16_t*(this, uint16_t* out, const char* name, int allow_hidden)` | **`FindConVar`**; `*out = 0xFFFF` on miss | **CALLABLE** |
| 18 | `+0x90` | `0x18006D870` | `uint16_t*(this, uint16_t* out)` | `GetFirstConVar`; `0xFFFF` at end | CALLABLE |
| 19 | `+0x98` | `0x18006D990` | `uint16_t*(this, uint16_t* out, int prev)` | `GetNextConVar` | CALLABLE |
| **44** | **`+0x160`** | `0x18006DA90` | `void*(this, uint16_t handle)` | **handle → `ConCommandBase*`** (56-byte record) | **CALLABLE** |
| 45 | `+0x168` | `0x18006BFD0` | `void(this, cmd*, int, void*, void*)` | deferred-command queue insert | avoid |

Slots 5–10 and 20–43 are the logging-channel surface, the command-registration mutex
helpers and the *internal* `ConVar` value plumbing; they were signature-surveyed but not
each individually named. Nothing in that range takes a `(name, value)` pair.

### 3.2 Cross-checks (engine call sites, not our convention)

`help` handler `sub_180076410`:

```c
v5 = (*(...)(*(_QWORD *)a1 + 88LL))(a1, &v8, v4, 1);   // slot 11, allow_hidden = 1
...
v8 = *(...)(*(_QWORD *)a1 + 136LL)(a1, &v8, v4, 0);    // slot 17, allow_hidden = 0
if ( v8 == 0xFFFF ) ConMsg("help:  no cvar or command named %s\n", v4);
```

`cvarlist` handler `sub_180075150`:

```c
+96   (0x60)  GetFirstCommand(out)        -> terminator 0xFFFFFFFF
+104  (0x68)  GetNextCommand(out, handle)
+144  (0x90)  GetFirstConVar(out)         -> terminator 0xFFFF
+152  (0x98)  GetNextConVar(out, handle)
+352  (0x160) GetCommandBase(handle)      -> record*; reads *(rec+16) as flags
```

`sub_1800761D0` (help printer) establishes the record layout after slot 44:

```c
v4 = slot44(this, handle);          // rec
name  = *(const char**)rec;         // rec+0x00
help  = *(const char**)(rec+8);     // rec+0x08
flags = *(_QWORD*)(rec+16);         // rec+0x10 (11 known flag bits at unk_18048A290)
```

Note the **two different handle widths**: command handles are 32-bit (`0xFFFFFFFF`
invalid, slot 11/12/13) while convar handles are 16-bit (`0xFFFF` invalid, slot 17/18/19).

### 3.3 `ConVar` value get/set — the honest answer

* **Get (name / help / flags):** CALLABLE via slot 17 → slot 44, as above.
* **Get (value string):** **not** an `ICvar` slot. The function that formats
  `"%s = %s ("` is `sub_180075B80`, and it calls module-internal helpers, not the vtable:

  | helper | observed use |
  |---|---|
  | `sub_180211B30(&wrapper, handle, -1)` | handle → `{ ?, ConCommandBase* }` wrapper (`wrapper+8` = base) |
  | `sub_1802124C0(wrapper, -1, CBufferString* out)` | **current value as string** |
  | `sub_1802128A0(wrapper, -1)` | "is a convar / has default" |
  | `sub_1802122C0 / sub_180212360 / sub_1802122F0` | default / min / max as string |
  | `sub_180212E90(wrapper, -1)` | reset to default |
  | `sub_180213220(wrapper, index, value, dest, flags)` | **actual setter** (reached from `sub_180212E90`) |

* **Set:** verified **absent** from the vtable. The signature survey of all 46 slots finds
  no slot that takes a `(const char* name, const char* value)` pair; the only slots that
  take a name string and return a command/convar handle are 11 and 17.

Two adjacent slots do touch values and are worth naming so nobody mistakes them for an API:
slot 29 (`+0xE8`, `sub_180073A20`) is `save-config-snapshot(this, uint64 flag_mask)` — it
allocates a 160-byte snapshot (`CUtlSymbolTable` at `+24`, mask at `+152`) and copies the
current value of every command whose flags match, via `sub_1802124C0`; slot 30
(`+0xF0`, `sub_180073CD0`) is the matching apply/diff pass. Both are persistent-allocation
mutators of engine state, not getters/setters.

**Verdict:** ConVar *lookup* is CALLABLE; ConVar *value* read/write is STATUS-ONLY and
requires a build-pinned RVA to the helpers above, not an interface call. Anything that
claims "set a convar through `VEngineCvar007`" in this build is wrong.

---

## 4. `localize.dll` — `Localize_001` (class `CLocalize`)

Registration (E1/E2):

- initializer `sub_180001060`: `qword_18005A540 = { sub_180020560, "Localize_001", next }`
- factory `sub_180020560` → `&unk_18005A120`
- `sub_18003F5B0` → `sub_180020970(&unk_18005A120)`, which stamps ``CLocalize::`vftable'``
  at `obj+0` and `obj+40`. That is what identifies the singleton's class as `CLocalize`
  and puts a second base sub-object at `this+0x28`.
- **primary vtable `0x18004E058`**, COL `0x18004FA28` (mdisp 0), type `.?AVCLocalize@@`
- secondary vtable `0x18004E328`, COL `0x18004FCA8` (**mdisp 40**) — the base sub-object at
  `this+0x28`; 14 real slots, no `_purecall`. It is followed immediately by the
  `ILocalize_EconProvider` vtable (that vtable's `-8` slot holds COL
  `??_R4ILocalize_EconProvider@@6B@`).
- primary vtable length **89 slots** (`0..88`)
- `ILocalize` itself has an all-`_purecall` vtable at `0x18004E420` (COL `0x18004FD50`);
  never use that one.

### 4.1 Mapped slots

| Slot | Offset | Target | Signature (verified) | Meaning | Status |
|---:|---:|---|---|---|---|
| 12 | `+0x60` | `0x180003390` | `char(this, const char* name, int)` | token register/add candidate | STATUS-ONLY |
| **17** | **`+0x88`** | `0x180022B60` | `const char*(this, const char* token)` | **token lookup (`FindSafe`)** | **CALLABLE** |
| **19** | **`+0x98`** | `0x180025190` | `const char*(this, const char* token)` | **token lookup (`Find`)** | **CALLABLE** |
| **46** | **`+0x170`** | `0x1800251F0` | `const char*(this)` | **active language** | **CALLABLE** |
| 48 | `+0x180` | `0x180025310` | `const char*(this)` | language detection from OS locale | CALLABLE\* |
| 50 | `+0x190` | `0x180025780` | `int(this)` | small getter | STATUS-ONLY |

### 4.2 Slot 17 evidence (`FindSafe`)

```c
const char *__fastcall sub_180022B60(__int64 a1, _BYTE *a2)
{
  if ( a2 == nullptr ) return &Str;                       // &Str = the empty-string literal
  if ( *a2 == 0 || *(_BYTE *)(a1 + 549) != 0 ) return &Str;
  v5 = a2;
  if (*a2 == '#') { v5 = a2 + 1; }                        // '#' prefix tolerated
  sub_180028080(a1 + 568, &v10, &v11);                    // hash/token table at this+568
  if ( v10 != -1 && *(_BYTE *)(a1 + 548) != 0 ) sub_180026620(a1, v10, v5);
  if ( (_DWORD)v6 == -1 ) {
      v7 = *(_QWORD *)(a1 + 560);
      if ( v7 ) return (const char*)(*(...)(*(_QWORD *)v7 + 136LL))(v7, a2);  // provider slot 17
      sub_180026730(a1, "CLocalize::FindSafe", a2);        // <- literal class::method name
      return a2;                                           // miss -> echo the token
  }
  return sub_180023340(a1, ...);
}
```

Behavioural contract worth encoding:
1. `nullptr` / `""` → returns the **empty string**, not `nullptr`.
2. On a miss it **returns the input token**, so "not found" is indistinguishable from
   "translated value equals the token". Do not use it as an existence test.
3. A `'#'` prefix is stripped for the lookup (Source 2 `#Token` form).
4. The provider chain is the object at `this+560`; its slot 17 (`+0x88`) is consulted
   before the echo. (The pointer is verified; naming that object
   `ILocalize_EconProvider` is an inference from the RTTI block, not from a symbol.)

### 4.3 Slot 19 vs slot 17

`sub_180025190` first calls `sub_180024EC0()` (a global override table) and only on a
`nullptr` result falls through to `sub_180022B60` — i.e. slot 19 = "Find with override
table first", slot 17 = "FindSafe". Both return `const char*` owned by the engine: **do not
free, do not store past the frame that needs it** (the returned pointer can be the caller's
own token on the miss path).

### 4.4 Slot 46 evidence (`language`)

```c
v1 = *(_BYTE *)(a1 + 88);           // 16-byte cached language tag at this+0x58
if (v1 == 0) {
    ... CommandLine()->vtable[+24] (has-var test), then [+88] (get value, default "US")
    V_strncpy(v2, v7, 16);
    if (*v2 && *v2 != '_' && V_stricmp_fast(v2,"unknown")) return v2;
    *v2 = 0;
    ... fall back to global qword_180058930 vtable[+168]
    ... finally sub_180025310(a1)  (slot 48)
}
if (v1 == '_') return &Str;         // "_" == "no language"
return v2;
```

Contract: returns a **16-byte-max, upper-case, NUL-terminated** tag (`"US"`, `"DE"`, …);
`""` means "unset"; the buffer is cached in the object at `this+0x58` and reused.

---

## 5. `inputsystem.dll` — `InputSystemVersion001` / `InputStackSystemVersion001`

### 5.1 `InputSystemVersion001` (class `CInputSystem`)

Registration (E1/E2): initializer `sub_180001410` →
`qword_180049620 = { sub_1800029D0, "InputSystemVersion001", next }`; factory
`sub_1800029D0` → `&qword_180046D40`; constructor `sub_1800029E0` writes
``CInputSystem::`vftable'``.

- **vtable `0x180039410`**, COL `0x18003D010` (mdisp 0), type `.?AVCInputSystem@@`
- length **106 slots** (`0..105`)

| Slot | Offset | Target | Signature (verified) | Meaning | Status |
|---:|---:|---|---|---|---|
| 0 | `+0x00` | `0x180003570` | `bool(this, CreateInterfaceFn)` | `Connect`; also caches `"PanoramaUIEngine001"` and `"IMEManager001"` into `qword_180045628` / `qword_180045640` | CALLABLE |
| 2 | `+0x10` | `0x180002830` | `void*()` | `QueryInterface` returns 0 (verified stub) | CALLABLE |
| **19** | **`+0x98`** | `0x180005E50` | `bool(this, int button)` | bit test of 512-bit set at `this+4792` | **CALLABLE\*** |
| 20 | `+0xa0` | `0x180005E70` | `bool(this, int)` | bit test at `this+4860` | CALLABLE\* |
| 21 | `+0xa8` | `0x180005E90` | `bool(this, int)` | bit test at `this+4928` | CALLABLE\* |
| 22 | `+0xb0` | `0x180005EB0` | `bool(this, int)` | bit test at `this+4996` | CALLABLE\* |
| 18 | `+0x90` | `0x180005E20` | `bool(this)` | "any bit set in the `+4792` set" (ORs 16 dwords) | CALLABLE\* |
| 23 | `+0xb8` | `0x180005EF0` | `uint32(this, int i)` | `this+5064+4*i` | CALLABLE\* |
| 24 | `+0xc0` | `0x180005F00` | `uint32(this, int i)` | `this+7128+4*i` | CALLABLE\* |
| **25** | **`+0xc8`** | `0x180005ED0` | `float(this, int i)` | `this+9300+4*i` → **cursor x (i=0), y (i=1)** | **CALLABLE\*** |
| 26 | `+0xd0` | `0x180005EE0` | `float(this, int i)` | `this+9192+4*i` | CALLABLE\* |
| 27 | `+0xd8` | `0x180005F10` | `uint32(this)` | `this+9408` | CALLABLE\* |
| 29 | `+0xe8` | `0x180005F30` | `void*(this)` | address `this+9408` | CALLABLE\* |
| 16 | `+0x80` | `0x180005E00` | `uint32(this)` | `this+9468` | CALLABLE\* |
| 17 | `+0x88` | `0x180005E10` | `double(this)` | `this+9480` (float time) | CALLABLE\* |
| 31 | `+0xf8` | `0x180005DA0` | `uint32(this)` | `this+9496` | CALLABLE\* |
| 46 | `+0x170` | `0x180005D50` | `uint32(this)` | `this+9476` | CALLABLE\* |
| **47** | **`+0x178`** | `0x1800060A0` | `void(this, float* out_x, float* out_y, HWND hwnd)` | **`GetCursorPosition`** with window bias/scale | **CALLABLE** |
| 53 | `+0x1a8` | `0x18000A450` | `bool(this)` | `this+10349 == 0` | CALLABLE\* |
| 54 | `+0x1b0` | `0x18000A460` | `bool(this)` | `this+10349 == 0 && this+10348 != 0` | CALLABLE\* |
| 62 | `+0x1f0` | `0x1800062E0` | `uint8(this)` | `this+83` | CALLABLE\* |
| 63 | `+0x1f8` | `0x1800064A0` | `bool(this, void** out_hwnd, int* x, int* y, int* sx, int* sy)` | **read cursor bias + target window** | **CALLABLE** |
| **64** | **`+0x200`** | `0x1800064D0` | `char(this, HWND hwnd, float x, float y, float sx, float sy)` | **set cursor bias/scale** (writes `+88/+92/+96/+100/+104`) | **CALLABLE** |
| 67 | `+0x218` | `0x18000AF30` | `bool(this)` | `*(this+9792) != 0` | CALLABLE\* |
| 68 | `+0x220` | `0x180002920` | `bool(this)` | `this+76` (focus flag, per `sub_18000B2F0`) | CALLABLE\* |
| 70 | `+0x230` | `0x180002930` | `bool(this)` | `this+77` (active flag) | CALLABLE\* |
| 69 | `+0x228` | `0x18000B290` | `const char*(this, uint32 code)` | input-event code → name table | CALLABLE |
| 71 | `+0x238` | `0x180003940` | `bool(this)` | `*(int*)(this+9496) > 0` | CALLABLE\* |
| 80 | `+0x280` | `0x18000B4D0` | `int(this, int i)` | `dword_18004B160[i]` (key-name table) | CALLABLE\* |
| 85 | `+0x2a8` | `0x18000B560` | `int(this, int)` | SDL call through `Plat_RequireSDL(...)+616` | STATUS-ONLY |
| 86 | `+0x2b0` | `0x18000B580` | `int(this, int)` | SDL call through `Plat_RequireSDL(...)+624` | STATUS-ONLY |

Slot 47 body (`GetCursorPosition`) — the important one for cursor work:

```c
void __fastcall sub_1800060A0(__int64 a1, float *a2, float *a3, __int64 a4 /*HWND*/)
{
  v5 = *(float *)(a1 + 9304);   // raw cursor Y
  v8 = *(float *)(a1 + 9300);   // raw cursor X
  if ( a4 != 0 ) {
      Plat_WindowToScreenCoords(a4, &v15, &v16);
      v11 = v8 - (float)v15;
      if ( a4 == *(_QWORD *)(a1 + 104) ) {          // same window => apply bias+scale
          *a2 = v11 * *(float *)(a1 + 96);
          v13 = ((float)v5 - (float)v16) * *(float *)(a1 + 100);
      } else { *a2 = v11; v13 = (float)v5 - (float)v16; }
      *a3 = v13;
  } else { *a2 = v8; *a3 = v5; }                    // no window => raw
}
```

Contract: pass `hwnd = 0` to get raw floats at `this+0x2454`/`this+0x2458`; pass the game
window to get the same coordinates the UI uses. Slot 64 is the matching setter of the bias
that slot 47 consumes — call it only if you are deliberately overriding the UI cursor
mapping.

Caveat on `CALLABLE*`: these slots are **raw bit-field accessors**. Which of slots
19/20/21/22 is "down", "pressed", "released" or "analog active" was **not** determined
(there is no string or call-site evidence inside the module). Treat them as four distinct
512-bit state sets at known offsets and validate by observation, never assume
`slot19 == IsButtonDown` from the offset alone.

### 5.2 `InputStackSystemVersion001` (class `CInputStackSystem`)

Registration: initializer `sub_1800010D0` →
`qword_180046CF0 = { sub_1800017C0, "InputStackSystemVersion001", next }`; factory
`sub_1800017C0` → `&off_180045010` (the singleton **object**, not an accessor); the
object's first qword at `0x180045010` is `0x180037930`.

- **vtable `0x180037930`**, COL `0x18003CE38` (mdisp 0), type `.?AVCInputStackSystem@@`
- length **30 slots** (`0..29`)
- There is **no** `` ??_7CInputStackSystem@@6B@ `` symbol in the database; the vtable was
  reached by RTTI + the object pointer, not by name.

All 30 slots are unmapped (STATUS-ONLY). Slots 0–10 replicate the app-system prologue
(`Connect`/`Disconnect`/`QueryInterface`/`Init`/`Shutdown`; slot 2 = `0x180002830` returns
0, slot 9 = `0x180002810` returns 1). Slots 11–29 take a mixture of `(this, entry*,
uint32)`, `(this, entry*, char)` and one `(this)` — consistent with a push/pop stack of
input-destination entries, but no call site was analysed, so **do not call them**.

---

## 6. `particles.dll` — `ParticleSystemMgr003` (class `CParticleSystemMgr`)

Registration (E1/E2): initializer `sub_180004820` →
`qword_1805E84B0 = { sub_1800B9F60, "ParticleSystemMgr003", next }`; factory
`sub_1800B9F60` → `&qword_1805E84F0`; constructor `sub_1800BA110` writes
``CParticleSystemMgr::`vftable'`` to `+0`, `+0x28`, `+0x30`… (three sub-object tables).

- **primary vtable `0x180466E48`**, COL `0x1804C92D8` (mdisp 0), type `.?AVCParticleSystemMgr@@`
- additional tables: `0x180466E38` (COL `0x1804C95D0`, mdisp 40),
  `0x180466858` (COL `0x1804C93D0`, mdisp 48)
- primary length **65 slots** (`0..64`)

| Slot | Offset | Target | Signature (verified) | Meaning | Status |
|---:|---:|---|---|---|---|
| **14** | **`+0x70`** | `0x1800BC5E0` | `handle*(this, handle* out, const char* name, char)` | **`FindParticleSystem`** — VProf literal `"CParticleSystemMgr::FindParticleSystem"` in body | **CALLABLE** |
| **16** | **`+0x80`** | `0x1800BC930` | `effect*(this, collection, int, int, char, int, int)` | **create effect instance from a collection** | **CALLABLE\*** |
| **17** | **`+0x88`** | `0x1800BC7F0` | `effect*(this, const char* name, int, int, char, int, int)` | **`CreateParticleCollection( Name String )`** — VProf literal + `Warning("Attempted to create unknown particle system type %s\n")` | **CALLABLE** |
| 11 | `+0x58` | `0x1800BC590` | `void(this, float, float, float, int)` | writes vec3 → `this+332/336/340`, int → `this+344` | CALLABLE\* |
| 22 | `+0xb0` | `0x1800BC0C0` | `const char*(this, int i)` | `off_180466870[i]` (name table) | CALLABLE\* |
| 23 | `+0xb8` | `0x1800BC1D0` | `uint32(this, int i)` | `this + 24*i + 56` | CALLABLE\* |
| 24 | `+0xc0` | `0x1800BC1E0` | `void*(this, int i, int j)` | `*( *(this + 24*i + 64) + 8*j )` | CALLABLE\* |
| 31 | `+0xf8` | `0x180021240` | `void*(this, effect*, _OWORD* v)` | spawns child collection, copies `*v` → `eff+0x100` | CALLABLE\* |
| 32 | `+0x100` | `0x180021430` | `void(this, effect*, _OWORD* v)` | copies `v[0..1]` → `eff+0x100`/`eff+0x110`, then notifies `*(eff+0xC0)` | CALLABLE\* |
| 34 | `+0x110` | `0x1800BD8E0` | `int32(this, effect*, int lo, int hi)` | deterministic random in `[lo,hi]` | CALLABLE\* |

`CreateParticleCollection` body proves the 14 → 16 chain:

```c
v13 = *(...)(*(_QWORD *)a1 + 112LL)(a1, &v20, a2, 1);   // slot 14, allow_missing = 1
if (v13 == 0 || *(int*)(v13+32) <= 0 || *(_QWORD*)v13 == 0) {
    Warning("Attempted to create unknown particle system type %s\n", a2);
    v13 = qword_1805EEB68;                              // fallback "error.vpcf" collection
}
v15 = (*(...)(*(_QWORD *)a1 + 128LL))(a1, v13, a3, a4, a5, a6, a7);  // slot 16
return v15;
```

Contract for **create**: slot 17 is the one-call form (`name` + 5 opaque control args).
Slot 14 returns the *collection asset*, not a live effect. An unknown name does **not**
fail — it silently substitutes `error.vpcf`, so a null-check is not a validity check.

### 6.1 Control points — not an interface slot

`SetControlPoint(instance, n, vec)` is **not** on this vtable. The effect object returned
by slots 16/17 owns its control points (fields `+0xC0`, `+0x100..+0x110`, `+0x100` transform
in slot 32). Slots 31/32 write a 32-byte transform into the instance and then notify
through `*(instance+0xC0)`, which is the closest verified analogue, but the exact
`(cp_index, vec3)` accessor was **not** located.

**Verdict:** particle *create* CALLABLE (slots 14/16/17); control-point set **UNRESOLVED**.

---

## 7. `panorama.dll` — `PanoramaUIEngine001`

Registration (E1/E2): initializer `sub_180048D70` →
`qword_180672748 = { sub_18006D1E0, "PanoramaUIEngine001", next }`; factory `sub_18006D1E0`
→ `&off_1805D1030` (object); the object's `[0]` is `0x18050E3F0`.

- **vtable `0x18050E3F0`**, COL `0x180536D40` (mdisp 0), class `CPanoramaUIEngine`
- length **18 slots** (`0..17`) — this is a *facade*, not the big engine

| Slot | Offset | Target | Signature (verified) | Meaning | Status |
|---:|---:|---|---|---|---|
| 0 | `+0x00` | `0x18006D200` | `bool(this, CreateInterfaceFn)` | `Connect`; caches `"IMEManager001"` | CALLABLE |
| 2 | `+0x10` | `0x18006D2C0` | `void*(this, const char*)` | `QueryInterface`: `V_strncmp(name,"PanoramaUIEngine001",20)` → `this` else 0 | CALLABLE |
| **11** | **`+0x58`** | `0x18006D330` | `bool(this)` | **initialise**: `*(this+40) = CreatePanoramaUIEngineInternal()`; true on success | **CALLABLE** |
| 12 | `+0x60` | `0x18006D350` | `void*(this)` | destroy internal: `internal->slot3()`, then `internal->slot0(1)`, `*(this+40)=0` | CALLABLE |
| 14 | `+0x70` | `0x18006D3A0` | `char(this, void** id, CUtlVector<panel*>*, char)` | scans a panel vector; tests `panel->slot44(+352)`, `slot20(+160)`, `slot19(+152)`, fields `+408`, `+441` | CALLABLE\* |
| 15 | `+0x78` | `0x18006D460` | `void(this, uint8)` | `internal->slot18(+144)` → `->slot28(+224)(flag)` | CALLABLE\* |
| 16 | `+0x80` | `0x18006D4A0` | `uint(this)` | `internal->slot131(+1048)` = all panels; per panel `slot57(+456)` → `slot65(+520)(1)` | CALLABLE\* |
| 17 | `+0x88` | `0x18006D630` | `char(this, panelHolder*, CUtlVector*)` | `internal->slot2(+16)` then `sub_180094F50(that, vec)` (registration-list edit) | CALLABLE\* |

**The important structural fact:** `PanoramaUIEngine001` does nothing by itself. Slot 11
must succeed before anything else works, and every real operation goes through
`*(this+0x28)` = the object returned by the exported `CreatePanoramaUIEngineInternal`
(`0x1800A2050`). That function allocates **3200 (0xC80) bytes** and stamps
``panorama::CUIEngineSource2::`vftable'`` at `+0`, `+3008`, `+3016`, `+3024`.

- internal engine **vtable `0x18050F870`**, COL `0x180537650` (mdisp 0), class
  `panorama::CUIEngineSource2`, **150 slots** (verified length by code-pointer scan)
- offsets observed being used on it by the facade: `+16` (slot 2), `+144` (slot 18),
  `+1048` (slot 131)

### 7.1 Find panel / set text — **UNRESOLVED**

There is no `"FindPanel"` / `"GetPanel"` / `"GetPanelByPath"` / `"SetText"` string
anywhere in `panorama.dll` (full-image byte search), and no call site inside the facade
that resolves a panel by name. The 150-slot `CUIEngineSource2` table was not enumerated;
slot 16 proves a panel list is retrievable (slot 131) and that panels expose slots at
`+152/+160/+352/+456/+520` with fields `+408/+441`, which is where a name-based lookup
must live.

**Verdict:** acquisition + panel-list enumeration are CALLABLE; find-by-name and set-text
are **STATUS-ONLY**. Do not guess a slot in the 150-entry table.

---

## 8. `resourcesystem.dll` — `ResourceSystem013` + `ResourceManifestRegistry001`

Registration (E1/E2):

- initializer `sub_1800013A0` → `qword_180096F70 = { sub_180018090, "ResourceSystem013", next }`
- factory `sub_180018090` → `&qword_180096FA0` (the `CResourceSystem` singleton)
- constructor `sub_1800180A0` stamps four sub-object vtables

Sub-object map read from the constructor's `lea`/`mov` pairs (operand values via
`idc.get_operand_value`, E1):

| Object offset | Vtable | COL | RTTI mdisp | Interface obtained via `QueryInterface` |
|---:|---|---|---:|---|
| `+0x00` | `0x18006BC78` | `0x180071490` | 0 | `ResourceSystem013` (the returned pointer) |
| `+0x28` | `0x18006C000` | `0x180071B18` | 40 | — (internal) |
| `+0x30` | `0x18006C1A0` | `0x1800713A0` | 48 | `ResourceHandleUtils001` |
| `+0x38` | `0x18006C120` | `0x180071D00` | 56 | **`ResourceManifestRegistry001`** |

All four COLs decode to `.?AVCResourceSystem@@`.

### 8.1 `QueryInterface` is the only route to the registry

`slot 2` of the primary vtable = `sub_180019130` (`0x180019130`, E1):

```c
if (V_stricmp_fast(a2, "ResourceHandleUtils001") != 0) {
    if (V_stricmp_fast(a2, "ResourceManifestRegistry001") != 0) {
        if (qword_18008EE50
            && slot176(qword_18008EE50) == 0) slot184(qword_18008EE50);
        return 0;
    } else { return a1 ? a1 + 56 : 0; }     // ResourceManifestRegistry001
} else { return a1 ? a1 + 48 : 0; }         // ResourceHandleUtils001
```

Consequences:
1. `ResourceManifestRegistry001` has **no `InterfaceReg` node** in `resourcesystem.dll`.
   Searching for its name only finds this `strcmp`-style comparison — exactly the
   "a name string is not a registration" trap in [`interfaces.md`](interfaces.md) §1.3.
   It is nevertheless **attributed to this module, VERIFIED**, via this comparison.
2. It is reachable two ways, both equivalent: `CreateInterface("ResourceSystem013")`
   then vtable slot 2 with the registry name, or `(char*)resourceSystem + 0x38`.
3. `QueryInterface` also does a lazy one-shot init on the global `qword_18008EE50`
   (calls its slots 22/23 = offsets 176/184) on the *miss* path — harmless but it means a
   failed lookup has a side effect.

### 8.2 `ResourceSystem013` (vtable `0x18006BC78`, 119 slots)

Slots 0–10 are the standard app-system prologue. Slot 2 = `QueryInterface` above.
Slot 42 `sub_18001B450`, 43 `sub_18001B4D0`, 44 `sub_18001B4E0(this,int* out)`,
45 `sub_18001B670`, 49 `sub_18001B810`, 50 `sub_18001B850`, 51 `sub_18001B7F0`,
79 `sub_18001AA00` are all reachable from the registry sub-object (see 8.3) and were
signature-surveyed, but **none was confirmed as a manifest count/index accessor**.

### 8.3 `ResourceManifestRegistry001` (vtable `0x18006C120`, 27 slots)

| Slot | Offset | Target | Signature (verified) | Meaning | Status |
|---:|---:|---|---|---|---|
| 8 | `+0x40` | `0x180005FC0` | `const char*(this)` | `this+34` or literal `"JobSource"` | CALLABLE\* |
| 9 | `+0x48` | `0x180005FE0` | `void(this, const char*)` | `V_strncpy(this+34, s, 32)` | CALLABLE\* |
| 10 | `+0x50` | `0x180006000` | `void(this)` | `(**this)(this, 1)` — virtual release | CALLABLE |
| 12 | `+0x60` | `0x180006070` | `void(this)` | calls own slots 6 and 7 | CALLABLE |
| **13** | **`+0x68`** | `0x180026700` | `void(this)` | **manifest list teardown**: walks vector at `this+0x50` (count) / `this+0x58` (data), resolves each through the handle table, calls `manifest->slot9(+72)`, sets `manifest+104 = 2`, drops a refcount | **CALLABLE** (destructive) |
| 16 | `+0x80` | `0x1800176F0` | `handle(this, int)` | forwards to primary `+632` (slot 79) | CALLABLE\* |
| 22 | `+0xb0` | `0x180017720` | `void*(this)` | forwards to primary `+392` (slot 49) | CALLABLE\* |
| 23 | `+0xb8` | `0x180017730` | `void*(this)` | forwards to primary `+288` (slot 36) | CALLABLE\* |
| 25 | `+0xc8` | `0x18001C730` | `handle*(this, handle* out, void* p)` | validates a `CStrongHandle` (tag dword `13676565` = `0xD0B015` or `5719836` = `0x57471C`) | CALLABLE |
| 26 | `+0xd0` | `0x18001C780` | `void*(this, handle)` | same validation, returns raw pointer or 0 | CALLABLE |

Slot 13 full body is the strongest evidence in this module:

```c
v1 = *(_QWORD **)(a1 + 88);                       // this+0x58 data
for (i = &v1[*(int *)(a1 + 80)]; v1 != i; ++v1) { // this+0x50 count
    v4 = *v1;                                     // CResourceManifest*
    ...
    (*(...)(**(_QWORD **)(v6 + 8) + 72LL))(*(_QWORD *)(v6 + 8), *v1, *(unsigned int*)(v5+96));
    *(_DWORD *)(v5 + 104) = 2;
    if (_InterlockedExchangeAdd((volatile signed __int32*)(v4 + 32), 0xFFFFFFFF) == 1)
        (*(...)(*(_QWORD *)qword_18008EF38 + 16LL))(qword_18008EF38, v4);
}
_InterlockedDecrement((volatile signed __int32 *)(*(_QWORD *)(a1 + 72) + 11388));
```

That gives a **verified manifest vector layout** (`this+0x50` count, `this+0x58` pointer,
24-byte stride implied by the handle-table record, element = manifest pointer) but **no
count/index getter**: `sub_18001B810` (primary slot 49) turned out to be a string-length
helper, not a manifest accessor.

**Verdict:** manifest *enumeration* is **UNRESOLVED**. Reading `*(int*)(this+0x50)` and
iterating `*(void***)(this+0x58)` reproduces what slot 13 iterates, but that is field
access with no interface guarantee — do not ship it as a contract.

---

## 9. Callability matrix (what the SDK may actually call)

| Need | Slot | Status | Notes |
|---|---|---|---|
| ConVar lookup by name | `VEngineCvar007` slot 17 | **CALLABLE** | u16 handle, `0xFFFF` = miss |
| Command lookup by name | slot 11 | **CALLABLE** | u32 handle, `0xFFFFFFFF` = miss |
| ConVar/command enumerate | slots 18/19 (convar), 12/13 (command) | **CALLABLE** | terminator differs: `0xFFFF` vs `0xFFFFFFFF` |
| handle → `ConCommandBase*` | slot 44 | **CALLABLE** | record `{name+0, help+8, flags+16}` |
| **ConVar value read** | — | **STATUS-ONLY** | internal `sub_1802124C0`, not a slot |
| **ConVar value write** | — | **UNRESOLVED** | no `(name,value)` slot exists; internal `sub_180213220` |
| Localize token lookup | `Localize_001` slot 17 / 19 | **CALLABLE** | miss echoes the token — not an existence test |
| Localize active language | slot 46 | **CALLABLE** | ≤16-byte upper-case tag, `""` = unset |
| Input button/axis state | `InputSystemVersion001` slots 19–22, 23–26 | **CALLABLE\*** | four distinct 512-bit sets; names not proven |
| Input cursor position | slot 47 (+0x178) | **CALLABLE** | `(this, float* x, float* y, HWND)`; `hwnd=0` → raw |
| Input cursor bias | slot 63 / 64 | **CALLABLE** | read / write the same fields slot 47 uses |
| Input stack push/pop | `InputStackSystemVersion001` slots 11–29 | **STATUS-ONLY** | 30-slot table, nothing mapped |
| Particle create | `ParticleSystemMgr003` slot 17 (or 14→16) | **CALLABLE** | unknown name silently becomes `error.vpcf` |
| Particle set control point | — | **UNRESOLVED** | lives on the effect object, not this vtable |
| Panorama init / internal engine | `PanoramaUIEngine001` slot 11 | **CALLABLE** | mandatory before any panel work |
| Panorama panel list | slot 16 → internal `+1048` | **CALLABLE\*** | returns panel pointers |
| Panorama find panel / set text | — | **UNRESOLVED** | 150-slot internal table not enumerated |
| Resource system object | `ResourceSystem013` | **CALLABLE** | vtable `0x18006BC78`, 119 slots |
| Resource manifest registry object | slot 2 → `this+0x38` | **CALLABLE** | no own `InterfaceReg` node |
| Manifest enumeration | — | **UNRESOLVED** | vector at `this+0x50/+0x58` only |

---

## 10. Hazards (all verified in this session)

1. **Two handle widths in one interface.** `ICvar` command handles are `uint32`
   (`0xFFFFFFFF` invalid) and convar handles are `uint16` (`0xFFFF` invalid). Mixing them
   indexes the wrong table.
2. **`Localize_001` slot 17 returns the input token on a miss.** A "translated" string
   equal to the token proves nothing.
3. **`ParticleSystemMgr003` slot 17 never returns null for a bad name** — it warns and
   falls back to the `error.vpcf` collection (`qword_1805EEB68`).
4. **`PanoramaUIEngine001` is dead until slot 11 succeeds.** `*(this+0x28)` is null before
   that; slots 12/14/15/16/17 dereference it without a null check on the hot path
   (slot 16 checks, slots 15/17 do not).
5. **`PanoramaUIEngine001::QueryInterface` compares 20 bytes.** `V_strncmp(name, 20)`
   over a 19-character name means it also accepts a longer string that starts with
   `PanoramaUIEngine001` and has no NUL in the first 20 bytes.
6. **`ResourceManifestRegistry001` cannot be obtained from a fresh `CreateInterface`** —
   only via `ResourceSystem013`'s `QueryInterface` or `+0x38`. Any resolver entry that
   tries `CreateInterface("ResourceManifestRegistry001")` returns null.
7. **Registry slot 13 is destructive** (unloads every manifest, clears an engine counter).
   Never call it as a probe.
8. **All six factories return global singletons**, so `this` is shared with the engine;
   mutating engine state through slots marked CALLABLE\* is observable everywhere.

---

## 11. What is still not known (do not invent it)

| # | Open question | Concrete next step |
|---:|---|---|
| 1 | Which of `CInputSystem` slots 19/20/21/22 is down / pressed / released / analog | set one input via a planted window event and diff the four 512-bit sets at `+4792/+4860/+4928/+4996` |
| 2 | `CInputStackSystem` 30-slot semantics | decompile `0x1800018A0` (slot 11) and its callers; the entry struct fields are the contract |
| 3 | Particle control-point accessor on the effect object | start from `effect+0xC0` (the notify sink used by slot 32) and `effect+0x100` |
| 4 | Panorama find-panel / set-text in `CUIEngineSource2` (150 slots) | enumerate slots that take a `const char*` panel path and reference `'#'` (`0x23`) or `'.'` |
| 5 | Resource manifest count/index | find the writer of `this+0x50`/`+0x58` (the vector fill) instead of the reader |
| 6 | ConVar value via a *callable* path | check whether the game's own cvar-value reads go through `sub_1802124C0` only, i.e. whether an RVA pin is the only option |

---

## 12. Reproduction recipe (per module)

```python
import idaapi, ida_bytes, ida_xref, ida_hexrays
base = idaapi.get_imagebase()

def drefs(t):
    out, x = [], ida_xref.get_first_dref_to(t)
    while x != idaapi.BADADDR:
        out.append(x); x = ida_xref.get_next_dref_to(t, x)
    return out

name_ea = ...                       # find_bytes(b"<InterfaceName>", base, maxea)
init    = idaapi.get_func(drefs(name_ea)[0])   # InterfaceReg static initializer
print(ida_hexrays.decompile(init.start_ea))    # -> node, factory, head
factory = ...                       # qword stored next to the name in that body
print(ida_hexrays.decompile(factory))          # -> return &singleton
singleton = ...                     # from the factory body
for d in drefs(singleton):                     # ctor writes `Class::`vftable'`
    c = str(ida_hexrays.decompile(idaapi.get_func(d).start_ea))
    if "vftable" in c: print(c.splitlines()[:6])

# vtable -> class name via RTTI
vt  = ...                           # vtable address
col = ida_bytes.get_qword(vt - 8)
td  = base + ida_bytes.get_dword(col + 0xC)
print(ida_bytes.get_strlit_contents(td + 16, 96, 0))   # ".?AVClass@@"
```

To dump a table safely (avoids the "18 slots then a string" trap that a bare
`get_func()` test produces):

```python
n = 0
while base + 0x1000 <= ida_bytes.get_qword(vt + n*8) < base + 0x400000:
    n += 1
```

---

## 13. Address index

```
tier0.dll          CreateInterface 0x180211A00   head qword_18049A610
                   VEngineCvar007  node 0x1804A1E50  factory 0x180069110
                                   singleton 0x1804A1E70  ctor 0x180069130
                                   vtable 0x180403908  COL 0x180432890  CCvar  46 slots

localize.dll       CreateInterface 0x180031000
                   Localize_001    node 0x18005A540  factory 0x180020560
                                   singleton 0x18005A120
                                   vtable 0x18004E058  COL 0x18004FA28  CLocalize 89 slots
                                   sub    0x18004E328  COL 0x18004FCA8  (mdisp 40)
                                   abstract ILocalize 0x18004E420 (purecall)

inputsystem.dll    CreateInterface 0x180016EC0
                   InputSystemVersion001      node 0x180049620  factory 0x1800029D0
                                              singleton 0x180046D40  ctor 0x1800029E0
                                              vtable 0x180039410  COL 0x18003D010  106 slots
                   InputStackSystemVersion001 node 0x180046CF0  factory 0x1800017C0
                                              object 0x180045010  vtable 0x180037930
                                              COL 0x18003CE38  30 slots

particles.dll      CreateInterface 0x180401CE0
                   ParticleSystemMgr003 node 0x1805E84B0  factory 0x1800B9F60
                                        singleton 0x1805E84F0  ctor 0x1800BA110
                                        vtable 0x180466E48  COL 0x1804C92D8  65 slots
                                        sub 0x180466E38 (mdisp 40) / 0x180466858 (mdisp 48)

panorama.dll       CreateInterface 0x1803BA8D0   CreatePanoramaUIEngineInternal 0x1800A2050
                   PanoramaUIEngine001 node 0x180672748  factory 0x18006D1E0
                                       object 0x1805D1030   vtable 0x18050E3F0
                                       COL 0x180536D40  CPanoramaUIEngine  18 slots
                   panorama::CUIEngineSource2 vtable 0x18050F870  COL 0x180537650  150 slots

resourcesystem.dll CreateInterface 0x18004B710   head qword_18008F990
                   ResourceSystem013   node 0x180096F70  factory 0x180018090
                                       singleton 0x180096FA0  ctor 0x1800180A0
                                       vtable 0x18006BC78  COL 0x180071490  119 slots
                   sub-objects: +0x28 -> 0x18006C000 (mdisp 40)
                                +0x30 -> 0x18006C1A0 (mdisp 48) = ResourceHandleUtils001
                                +0x38 -> 0x18006C120 (mdisp 56) = ResourceManifestRegistry001
                                         COL 0x180071D00  27 slots
                   QueryInterface = slot 2 = sub_180019130
```

---

## 14. Re-verification checklist (per engine build)

1. Each of the six `CreateInterface` exports still walks `{fn+0,name+8,next+0x10}` and calls
   the factory with zero arguments.
2. `CCvar` primary vtable still starts at the address that `sub_180069130` writes into
   `qword_1804A1E70`, and slot 2 still `strcmp`s `"VEngineCvar007"`.
3. `Localize_001`: slot 17 still contains the literal `"CLocalize::FindSafe"` (cheapest
   fingerprint in the whole set), slot 46 still `V_strncpy(..., 16)` into `this+0x58`.
4. `CInputSystem`: slot 47 still calls `Plat_WindowToScreenCoords` and reads
   `this+9300/9304/96/100`.
5. `CParticleSystemMgr`: slot 17 still contains
   `"CParticleSystemMgr::CreateParticleCollection( Name String )"` and still tail-calls
   `this+112` then `this+128`.
6. `CPanoramaUIEngine`: slot 11 still stores `CreatePanoramaUIEngineInternal()` at
   `this+0x28`; the internal object is still `0xC80` bytes.
7. `CResourceSystem`: `QueryInterface` still returns `this+48` / `this+56`, and the four
   sub-object vtables are still at `+0/+0x28/+0x30/+0x38`.
8. If any check fails: drop to the existing static offset/pattern path, do **not**
   re-guess a slot index.
