# Scripting & gameplay-data layer -- VScript/Lua, game events, resource/localize, data extraction

Status: **new session, 2026-11-21.** Three targets: `vscript.dll`, `server.dll`, `client.dll`
from the local Steam install (`G:\SteamLibrary\steamapps\common\dota 2 beta\`).
All addresses are **preferred-base virtual addresses**, image base `0x180000000` for every
module (so `RVA = VA - 0x180000000`). ASLR/rebasing is real; use RVAs in code.

## 0. Evidence tiers used in this document (read this first)

The two large modules could **not** be auto-analysed by IDA in this environment. The IDA
worker died with

```
Database ... server.dll.id0: bTree error: allocating 527875 bytes:
NOT ENOUGH MEMORY - change DATABASE_MEMORY in IDA.CFG
```

(`IDAPython` also failed to initialise: `Failed to load Python library
"G:\tools\dev\python\python312.dll"`). Attempts to reopen `server.dll`/`client.dll` killed
the IDA MCP server repeatedly (stale `.id0/.id1/.$$$` from the killed worker then triggered
interactive "repair database?" prompts). `vscript.dll` is small enough and **was** fully
analysed (3504 functions).

Therefore every claim below carries one of:

| Tag | Meaning |
|---|---|
| **V1** | Direct IDA observation on `vscript.dll` in this session (pseudocode / vtable dump / xref). Highest confidence. |
| **V2** | Byte-exact static evidence on `server.dll`/`client.dll`: PE section parse, C-string RVAs, MSVC RTTI type-descriptor + CompleteObjectLocator -> vtable resolution, `.pdata` RUNTIME_FUNCTION ranges, RIP-relative `lea` xref scan. Addresses and data layouts are exact; **function semantics are not decompiled**. |
| **I** | Inference (documented reasoning, not observed). |
| **U** | Unresolved -- needs a probe (section 8). |

If a claim about `server.dll`/`client.dll` looks like behaviour, it is `I` unless it is a
string, a vtable, a function boundary, or a data field that was read byte-for-byte.

Reproduce the V2 evidence with the scripts described in section 8.4.

---

## 1. Module topology and interface anchors

Source 2 modules expose interfaces through a per-module `InterfaceReg` chain walked by the
exported `CreateInterface(name, int* error_out)`.

### 1.1 `vscript.dll` (V1)

| Fact | Address | Evidence |
|---|---|---|
| `CreateInterface` export | `0x180064100` (ordinal 2) | V1 |
| Interface chain head (static) | `qword_180145940` | V1 |
| `VScriptManager010` registration node | `0x180146988` = `{factory, "VScriptManager010", next}` | V1 |
| `VScriptManager010` factory | `0x180005230` | V1 |
| `TestScriptMgr001` registration (name at `0x18010E308`) | separate node, same shape | V1 (name), I (node) |
| RTTI: `IScriptManager`, `CScriptManager`, `CNopVM`, `IScriptVM`, `CLuaVM`, `IScriptDebugger`, `CLuaDbg`, `CLuaDbgInspector`, `CLuaDBGp`, `CSHA1` | see `.data` names `0x18013E7B8..0x18013EA48` | V1 |

`CreateInterface` is the canonical `{factory, name, next}` walk and calls the factory with
**zero arguments**, returning a cached singleton (V1, same shape as the other Source 2
modules documented in `interfaces.md`).

### 1.2 `server.dll` (V2)

`server.dll!ConnectTier1/2/3Libraries`-equivalent factory list is the function
**`0x181CC1F90`** (1045 bytes). Its RIP-relative string set is the module's consumed-interface
manifest, including:

```
Source2EngineToServer001, Source2EngineToServerStringTable001, VFileSystem017,
GameEventSystemServerV001, VScriptManager010, GameConfigServerV001, INETSUPPORT_001, ...
```

| Fact | Address |
|---|---|
| interface-manifest function | `0x181CC1F90` |
| `"VScriptManager010"` literal used there | `0x183E31C20` (xref site `0x181CC22E9`) |
| `"GameEventSystemServerV001"` literal | `0x183DF7A20` (xref site `0x181CC2345`) |

So the server gets its VM by `CreateInterface("VScriptManager010", &err)` on `vscript.dll`
and then talks to it **only** through the `IScriptVM`/`IScriptManager` vtables in section 2.
That is the single cross-module ABI boundary for scripting (V2 for the strings/reference,
I for "only through vtables").

### 1.3 `client.dll` (V2)

| Fact | Address |
|---|---|
| interface-manifest function | `0x1819E72B0` (xref to the literal below) |
| `"VScriptManager010"` literal | `0x184A5CB00` |
| `"GameEventSystemClientV001"` | `0x184A5C918` |
| `"Localize_001"` (name table, no code xref) | `0x18522FBF8` |

Client and server therefore use the *same* VM interface and the *same* event-manager
interface version; only the client/server game-event hookup differs.

---

## 2. `vscript.dll`: the script VM contract (all V1)

### 2.1 Object model

```
IScriptVM      vtable 0x1801279D0   (64 slots; only dtor + slot 35 non-pure on the base)
CLuaVM         vtable 0x180127C30   (64 slots, all implemented; next vtable at 0x180127BE0)
IScriptManager vtable 0x18012AF38   (14 virtual slots, all pure on the base)
CScriptManager vtable 0x18012AFB0   (starts right after IScriptManager: 0x12AF38 + 14*8)
CNopVM         vtable 0x18012ACD0
IScriptDebugger 0x18013E880 (TD), CLuaDbg vtable 0x180128110
CLuaDbgInspector vtable 0x18012A0F0, CLuaDBGp vtable 0x18012A1F8
```

Slot counts were determined by walking qwords until the first pointer that is not inside
`.text` (V1). Do not infer "vtable end" from a scalar scan when two vtables are adjacent in
`.rdata` -- `IScriptManager` and `CScriptManager` are exactly adjacent.

`CLuaVM` layout facts proven from code:

| Offset | Field |
|---|---|
| `+0x00` | vtable |
| `+0x08` | `lua_State* m_pLuaState` (every Lua call in the class loads `[this+8]`) |
| `+0x80` | `bool` cleared by slot 3 |

Evidence: slot 2 (`0x18000E680`) does `lua_close(*(this+8))`; slot 24/25/26 all begin by
loading `[this+8]`.

### 2.2 `CLuaVM` vtable slots (verified subset)

| Slot | Address | Observed behaviour (pseudocode, or string evidence where marked) |
|---|---|---|
| 0 | `0x180014410` | destructor thunk |
| 1 | `0x18000DCB0` | **Init**: builds the Lua state and installs the type-marshalling helpers. Its string set is the variant type vocabulary (`CDesc`, `EDesc`, `FDesc`, `DebuggerBreak`, `Int64`, `QAngle`) |
| 2 | `0x18000E680` | **Shutdown**: disconnect debugger, `lua_close([this+8])`, null the state |
| 3 | `0x18000E6D0` | clears `this+0x80` |
| 9 | `0x180012AC0` | opens a Lua library: `lua_pushcfunction`, `lua_setglobal("io")`-style registration |
| 15 | `0x18000EB40` | **CompileScript(const char* buf, const char* name)** -- produces a function object; consults `-vscriptdebug_script` and can block waiting for the debugger (`"WAITING FOR VSCRIPT DEBUGGER CONNECTION for script '%s'"`, `0x180127060`) |
| 18 | `0x18000E920` | sets `__index` metamethod |
| 24 | `0x180011F70` | **RegisterFunction(ScriptFunctionBinding_t\*)** -- pushes the trampoline as a closure with the binding as its single upvalue and stores it into the pseudo-index `-1002` table (this fork's globals) under `binding->m_pszScriptName`, then writes Lua debug info (`FDesc`/`CDesc`) |
| 25 | `0x1800120D0` | **RegisterClass(ScriptClassDesc_t\*)** -- recurses to the base class, builds the metatable, sets `__index = 0x180011550`, creates member bindings, sets `IsNull`, iterates `m_pFunctions` |
| 26 | `0x1800125F0` | **CreateScriptInstance**: builds a 0x58-byte userdata (see 2.4) and a `__self` table |
| 27 | `0x180012770` | **SetInstanceName(void\* p, const char\* name)** (writes `userdata+0x18`, 63 bytes) |
| 31-47 | `0x18000FA60..0x18000FCD0` | variant push/convert helpers (referenced by the trampoline) |
| 63 | `0x18000E870` | debug/`__sourceid` helper |

`IScriptVM` slot 35 (`0x18000CBF0` on the pure base, real impl per VM) is the only non-pure
slot besides the destructor.

> Slot numbering is `VA = vtable + 8*index`, i.e. slot 24 is called as `call [reg+0xC0]`.
> The *index* is the contract; do not key on the target address.

### 2.3 `ScriptFunctionBinding_t` -- layout proven by the trampoline (`0x180011700`)

The single generic Lua C-function that every script binding funnels through is
`0x180011700`. It reads the binding from the closure's upvalue (`lua_touserdata`) and
dereferences:

```c
v4 = lua_touserdata(L, -1003);              // closure upvalue 1 == binding
if (!v4) luaL_error(L, "No function binding found!");
nargs   = lua_gettop(L);                    // actual Lua arg count
is_method = (v4[9] & 1) != 0;               // +0x48 flags, bit 0
maxargs   = *(int8*)(v4+0x1A) + (is_method ? 1 : 0);
optional  = *(int8*)(v4+0x19);              // +0x19 optional trailing arg count
minargs   = ((optional & 0x80) == 0) ? maxargs - optional : maxargs;
...
if (is_method) {
    ud = lua_touserdata(L, 1);
    if (*(void**)(ud+0x10) != v4[6])       // +0x30 script class descriptor
        luaL_error(L, "Invalid object passed to %s.", v4[0]);
    obj = *(void**)(ud+0x08);
    if (!obj) luaL_error(L, "This object has been deleted from C++ ...");
    this_arg = 2; --nargs;
}

/* per-argument conversion from the byte array at v4+0x1B */
...
ScriptVariant_t ret;                        // zeroed
ScriptVariant_t* pret = *((uint8*)v4+0x18) ? &ret : nullptr;   // +0x18 = has return
((void (*)(void* user, void* obj, ScriptVariant_t* args, int nargs,
           ScriptVariant_t* ret))v4[7])(v4[8], obj, args, nargs, pret);
if (pret) convert_lua_return(L, &ret);
```

> Pseudo-indices in this Lua fork are shifted relative to stock 5.1: the constants actually
> passed are `-1000` (registry), `-1002` (globals), `-1003` (upvalue 1) and `-2` (top).
> That is V1 for the constants; the mapping to stock `LUA_GLOBALSINDEX/-REGISTRYINDEX` is I.

Resulting layout (x64, **V1**):

| Offset | Type | Field |
|---|---|---|
| `+0x00` | `const char*` | `m_pszScriptName` (used verbatim in error strings) |
| `+0x08` | `const char*` | unused by the trampoline |
| `+0x10` | `const char*` | unused by the trampoline |
| `+0x18` | `bool` | `m_bHasReturnValue` -- if set, a `ScriptVariant_t*` return slot is passed and converted back to Lua |
| `+0x19` | `int8` | optional-argument count. If bit `0x80` is set the field is ignored and every declared argument is required |
| `+0x1A` | `int8` | `m_nArgCount` (hard limit 16, else `"The function %s requires too many parameters."`). For a method the effective max is `+1` (implicit `this`) |
| `+0x1B` | `uint8[16]` | `m_ArgTypes[]` -- one param type code per declared argument |
| `+0x30` | `const void*` | `m_pScriptClassDesc` (compare-only identity for methods) |
| `+0x38` | `void*` fn | native implementation, signature `(void* user, void* obj, ScriptVariant_t* args, int nargs, ScriptVariant_t* ret)` |
| `+0x40` | `void*` | `m_pUserData` -- passed as `user` |
| `+0x48` | `uint32` | flags; **bit 0 == is-method** (first Lua arg is the bound object) |
| total | `0x50` | stride of statically emitted binding arrays **(I)** |

Param/variant type codes observed in the conversion switch (V1). They are *behaviourally*
identified, not named:

| Code | Meaning (observed conversion) |
|---|---|
| `0x00` | null |
| `0x03` | `Vector` (3 floats; `luaL_checktype`-style + `"Vector"` metatable) |
| `0x05` | `int32` |
| `0x08` | `bool`/`char` (single byte) |
| `0x0D` | `int32`, default `-1` when the Lua value is 0 |
| `0x0E` | `Vector` flattened to 12-byte blob |
| `0x1E` | "null-ish" (accepts nil, string, handle) |
| `0x1F` | script object (userdata) |
| `0x22` | **numeric** -- the generic Lua double; converted to float/int/int64 per expected type |
| `0x26` | string -> `CUtlStringToken` (hash with seed `0x31415926`, `sub_18000C820`) |
| `0x27` | `QAngle` |
| `0x25` | int64 |

Every mismatch is reported as `"%s parameter %d: expected %s but got %s.\n"` and then
`"Parameter type mismatch"` (`0x180127268`, `0x180127298`).

### 2.4 `ScriptClassDesc_t` and script object userdata (V1)

From slot 25 (`0x1800120D0`) and slot 26 (`0x1800125F0`):

```
ScriptClassDesc_t
  +0x00  const char*            m_pszClassname          // v4[0] / a2[0]
  +0x08  const char*            description (I)
  +0x10  ?                      (I)
  +0x18  ScriptClassDesc_t*     m_pBaseDesc             // a2[3], recursed
  +0x20  int32                  m_nFunctionCount        // *((int*)a2+8)
  +0x28  ScriptFunctionBinding_t** m_pFunctions         // a2[5]

script object userdata (0x58 bytes; slot 26 = `0x1800125F0`)
  +0x00  void*   type identity marker  (sub_180012470 - unique per class)
  +0x08  void*   native C++ object     // NULL == "deleted from C++", see trampoline
  +0x10  ScriptClassDesc_t*
  +0x18  char    name[64]              // SetInstanceName writes 63 bytes + NUL at +0x57
```

Consequence for a host integration: a script `CEntity`/`CAbility` handle is
`{unitype, ptr, classdesc, name[64]}`; the identity compare is
`userdata+0x10 == binding->m_pScriptClassDesc`, not `typeid`, and the liveness check is
`*(void**)(userdata+0x08) != nullptr` (error text: `"This object has been deleted from C++
and no longer exists. (Use :IsNull() to detect this.)"`).

### 2.5 Lua runtime, module resolution, script paths (V1)

Strings inside `vscript.dll` (V1):

| Address | String |
|---|---|
| `0x1801142D8` | `"Lua 5.1"` |
| `0x180114448` | `"luaJIT_BC_%s"` |
| `0x180114438` | `"luaopen_%s"` |
| `0x180114630` | `".\\?.lua;!\\lua\\?.lua;!\\lua\\?\\init.lua;"` |
| `0x180127600` | `"scripts\\vscripts"` |
| `0x180127630` | `"scripts\\vscripts\\%s"` |
| `0x18012AB50` | `LoadAndCompileScriptFile: No filesystem found\n` |
| `0x18012AB80` | `LoadAndCompileScriptFile: Script file "%s" type does not match VM type\n` |
| `0x18012ABD0` | `LoadAndCompileScriptFile: Failed to compile script file "%s"\n` |

`CLuaVM` is **Lua 5.1** (string `0x1801142D8`). A `luaJIT_BC_%s` string exists at
`0x180114448`, but the retail loader path rejects anything that is not `.lua` (see
`LoadAndCompileScriptFile` below), so shipped `scripts/vscripts` content is source text, not
bytecode -- treat LuaJIT support as **U** until a `.luac`-style bundle is observed.

Module resolver -- **`0x180013BD0`** (V1, decompiled):

```c
path = lua_tostring(L, 1);  lua_pushstring/... ; V_FixSlashes(path, '\\');
if (strstr(path,"steamapps\\workshop\\content") ||
    strstr(path,"scripts\\vscripts")            ||
    strstr(path,"\\var\\srcds\\shared\\dota"))
      full = path;                               // already rooted
else  full = CBufferString::Format("scripts\\vscripts\\%s", path);
for (p = full; *p; ++p) if (*p=='.' && strncmp(p,".local",6) && strncmp(p,".steam",6)) *p='/';
CBufferString::Insert(full, ".lua");
if (!g_pFullFileSystem->FileExists(full, "GAME")) return 0;
...
```

So `require("foo.bar")` resolves to `scripts/vscripts/foo/bar.lua` on the `GAME` search path.

Script file loading -- **`0x18003EFA0`** `CLuaVM::LoadAndCompileScriptFile` (V1):

```c
if (!g_pFullFileSystem) return 3;                       // 3 = no filesystem
if (path has no extension) path += ".lua";
else if (extension != ".lua") return 3;                 // VM type mismatch
FixSlashes(path);
if (!g_pFullFileSystem->ReadFile(path, &buf, 0, 0, 0)) return 1;
if (!buf.m_nAllocatedSize) return 1;
name = g_pFullFileSystem->...(path);                    // short name for errors
compiled = CLuaVM::CompileScript(this, buf.m_pData, name);   // vtable slot 15
if (!compiled) { log("LoadAndCompileScriptFile: Failed to compile script file \"%s\""); return 2; }
*out = compiled; return 0;
```

Status codes observed: `0` ok, `1` file missing/empty, `2` compile failed, `3` wrong VM
type / no filesystem. `g_pFullFileSystem` is the global at `0x180144E88` (V1).

File-system vtable indices used here (V1): `+168` = `FileExists`, `+200` = `ReadFile`,
`+328` = "get short/qualified name". These are `IFileSystem` slot indices, i.e. 21 / 25 / 41.

### 2.6 Debug interfaces (V1)

`vscript.dll` carries a full Chrome-DevTools-protocol debugger (`CLuaDbgInspector`,
`CLuaDBGp`, `CSHA1`) plus the "LuaDBGp" IDE protocol:

| Address | String |
|---|---|
| `0x1801287A0` | `[{"description":"Lua VM Debugging","devtoolsFrontendUrl":"/devtools/inspector.html?ws=localhost:41000/process/%u/%s", ...}]` |
| `0x180129298` | `vscript.LuaDbg` |
| `0x18012A320` | `LuaDBGp: Trying to connect to %s:%d` |
| `0x180129F28` | `Debugger.scriptParsed` |

The debugger is reachable only when launched with `-vscriptdebug` /
`-vscriptdebug_script` (V1, `0x180127060`, `0x183021DC0` on server side).

---

## 3. `server.dll`: the scripting surface (V2 strings, I semantics)

All binding tables are built **at runtime** on the stack: the registration functions
reference description strings and name strings in pairs and call
`IScriptVM::RegisterFunction` (slot 24). There is no static array of
`ScriptFunctionBinding_t` in `.data` (V2: no qword references to the name strings
`0x18301F3F8`, `0x18301F530`), so *static* mining must parse the registration functions'
string pairs, and *dynamic* mining must hook slot 24.

### 3.1 Registration hubs

| Function | Size | Role | Anchor strings inside |
|---|---|---|---|
| `0x180697890` | 34 588 B, 474 calls | `CVScriptGameSystem::RegisterScriptFunctions` (engine-level helpers: `FrameTime`, `RandomInt`, `RandomFloat`, `SplineVectors`, `ExponentialDecay`, `CancelEntityIOEvents`, `GetMaxOutputDelay`, `ListenToGameEvent`, `FireGameEvent`, ...) | `"Get the time spent on the server in the last frame"`, `ListenToGameEvent`, `ScriptListenToGameEvent` |
| `0x181978650` | 34 245 B, 474 calls | `CDOTAVScriptGameSystem::RegisterScriptFunctions` (Dota domain API: `CreateUnitByName`, `CreateHeroForPlayer`, `CreateItem`, `RollPercentage`, `GetWorldMinX`, `PauseGame`, `Precache*`) | `DOTA_VScript_CreateUnitByName` … `DOTA_VScript_Hero_Spawn`, `LinkLuaModifier` |
| `0x181759134` | 14 830 B, 319 calls | `CDOTABaseGameMode` script API (`SetCanSellAnywhere`, `AddItemToCustomShop`, `SetTPScrollSlotItemOverride`, whitelists, HUD flags) | `"Base game mode class"`, `CDOTABaseGameMode` |
| `0x18180CEAE` | 314 B | `CDOTAGameManager` script API (`GetHeroNameByID`, `GetHeroIDByName`, `GetHeroNameForUnitName`, `GetHeroUnitNameByID`, `GetHeroLocTokenByID`, `GetHeroDataByName_Script`) | `"Get the hero unit "`, `GetHeroDataByName_Script` |
| `0x1817A9028` | 1 182 B | `DOTA` game-system registration (creates `DOTA_VScriptGameSystem`, `NavGameSystem`, `DOTA_BotCommander`, `DOTA_Tutorial`, `DOTA_QuestSystem`, `DOTAFogOfWarSystem`, addon `gamemode`/`customgamemode`) | `DOTA_VScriptGameSystem`, `gamemode`, `customgamemode`, `scripts/custom.gameevents` |

`GetHeroDataByName_Script` (`0x183CEC410`) is the single most useful **documented** runtime
data hook: it returns a table of hero fields, and it is registered by the game manager
itself (V2 strings `"Get the hero unit "`, `"Get the hero name given a hero ID."`, …).

### 3.2 Lua-backed game entities (V2 strings)

| Class | vtable | Name key |
|---|---|---|
| `CDOTA_Ability_Lua` | `0x18317AE88` | `ability_lua` (`0x183176810`) |
| `CDOTA_Item_Lua` | `0x18317E970` | `item_lua` (`0x183177F30`) |
| `CDOTA_Modifier_Lua` | `0x183180DD8` | `modifier_lua` (`0x183177D20`) |
| `CDOTA_Modifier_Lua_Horizontal_Motion` | `0x183177400` | `modifier_lua_horizontal_motion` |
| `CDOTA_Modifier_Lua_Vertical_Motion` | `0x183177858` | `modifier_lua_vertical_motion` |
| `CDOTA_Modifier_Lua_Motion_Both` | `0x183177CB8` | `modifier_lua_motion_both` |
| `CDOTALuaModifierEntry` (RTTI only) | — | `CDOTALuaModifierEntry` (`0x183105192`) |

Lua modifier linkage is a **string-table** transaction, not a vtable call:

```
"Lua Modifier String Table not found!"                        (0x183180E28)
"Lua Modifier Registration not found in string table, aborting modifier creation" (0x183180E50)
"Error parsing lua modifier from string table!"               (0x183180EA8)
"Link a lua-defined modifier with the associated class ( className, fileName, LuaModifierType)."
"LinkLuaModifier"                                             (0x183D3C2B0 -> code in 0x181978650)
```

`LuaModifierType` enum strings: `LUA_MODIFIER_INVALID`, `LUA_MODIFIER_MOTION_NONE`,
`LUA_MODIFIER_MOTION_HORIZONTAL`, `LUA_MODIFIER_MOTION_VERTICAL`, `LUA_MODIFIER_MOTION_BOTH`
(`0x183176700..0x183176780`).

Implication: Lua abilities/items/modifiers of the **base game** are not data-driven from
Lua files; the Lua classes are the hooks for *custom games* (`scripts/vscripts/`), while
base-game ability/item numbers live in KV (section 6). `ability_lua` is the `BaseClass` used
inside KV when a custom ability is defined.

---

## 4. Game event layer

### 4.1 `IGameEventManager2` -- identical 16-slot contract in both binaries (V2)

| | server | client |
|---|---|---|
| vtable | `0x183DF87E8` | `0x184A2DB38` |
| slot byte sizes | `52,22,7,283,342,6,6,185,138,192,156,21,25,34,67,117` | **identical** |
| `IGameEventManager2` type descriptor | present, no vtable | — |
| `CGameEventListener` vtable | `0x182FBA620` | — |
| `CVScriptGameEventListener` vtable | `0x183013588` | `0x183DC9A40` |

Identical slot sizes across two independent modules is strong evidence that the interface
layout is stable and shared (V2). Mapping to the classic Source `IGameEventManager2`
(**I**, sizes consistent):

| Slot | Method | Size (both) |
|---|---|---|
| 0 | `~IGameEventManager2` | 52 |
| 1 | `LoadEventsFromFile(const char*)` | 22 |
| 2 | `Reset()` | 7 |
| 3 | `AddListener(IGameEventListener2*, const char*, bool)` | 283 |
| 4 | `AddListener(IGameEventListener2*, bool)` | 342 |
| 5 | `RemoveListener(IGameEventListener2*)` | 6 |
| 6 | `CreateEvent(const char*, bool, uint32)` | 6 (thunk) |
| 7 | `FireEvent(IGameEvent*)` | 185 |
| 8 | `FireEventClientSide(IGameEvent*)` | 138 |
| 9 | `DuplicateEvent(IGameEvent*)` | 192 |
| 10 | `FreeEvent(IGameEvent*)` | 156 |
| 11 | `SerializeEvent(IGameEvent*, bf_write*)` | 21 |
| 12 | `UnserializeEvent(bf_read*)` | 25 |
| 13 | `Init()` | 34 |
| 14 | `Shutdown()` | 67 |
| 15 | `GetEventDataTypes(...)` | 117 |

`IGameEvent` implementation: `CGameEvent` vtable `0x183DF86D0` (server) -- 12 slots expected
(`GetName`, `IsReliable`, `GetBool/GetInt/GetFloat/GetString/GetWString/GetInt64/GetUint64`,
`Set*`, `GetDataKeys`) -- **I**; the vtable address itself is V2.

### 4.2 Event definitions are data files (V2 strings)

| Path | Address |
|---|---|
| `resource/core.gameevents` | `0x183DF8888` |
| `resource/game.gameevents` | `0x183DF88A8` |
| `resource/mod.gameevents` | `0x183DF88C8` |
| `scripts/custom.gameevents` | `0x183CED1A8` (referenced from `0x1817A9028`) |

The only function referencing the three `resource/*.gameevents` literals is **`0x181B6A250`**
(83 B, zero `call` instructions -- an accessor/static initialiser, not a parser; role not
decompiled). Actual parsing is `LoadEventsFromFile` (slot 1 of the manager, **I**).

`.gameevents` is KeyValues text carrying the **event schema**: event name, field names,
field types (`local`, `string`, `int`, `float`, `bool`, `uint64` -- standard Source event
schema, **I**). This is the authoritative source for "what events exist and what fields do
they carry".

### 4.3 Script-facing event API (V2 strings)

Registered by `0x180697890` and `0x181978650`:

| Lua name | Purpose |
|---|---|
| `ListenToGameEvent` / `ScriptListenToGameEvent` | register a Lua callback for a named event |
| `StopListeningToGameEvent` / `ScriptStopListeningToGameEvent` | remove |
| `StopListeningToAllGameEvents` | remove all |
| `FireGameEvent` / `ScriptFireGameEvent` | server-side fire |
| `FireGameEventLocal` / `ScriptFireGameEventLocal` | fire without network |
| `__RegisterGameEventListeners` | internal bulk registration (server boot) |

Error paths: `"ScriptListenToGameEvent error: event %s given a nil function."`
(`0x18301DB78`), `"VScript error: ..."` at `0x18301DDA0`.

Dispatcher data structure name leaked by RTTI-demangled type strings (V2):

```
CUtlOrderedMapBase<int, CUtlVector<CVScriptGameEventListener::GameEventFunc_t,...>>
```

i.e. listeners are keyed by integer event id with a growable per-event callback vector.

### 4.4 Custom game events (V2)

`CCustomGameEventManager` (`vtable 0x18300F440` server; RTTI
`CGameSystemStaticFactory<CCustomGameEventManager>` `0x18300AEA0`), with these verified
log strings:

```
CCustomGameEventManager::Script_RegisterListener - Invalid event name / Invalid callback /
    Failed to duplicate callback / Registered %s
CCustomGameEventManager::Script_UnregisterListener - Invalid ID / ID %d not found.
CCustomGameEventManager::ScriptSend_ServerToPlayer - Invalid player
```

Wire format: `CClientMsg_CustomGameEvent`, `CClientMsg_CustomGameEventBounce`,
`CUserMsg_CustomGameEvent` (all three present in **both** binaries as
`CBaseCmdKeyValues<T>`; V2). `CBaseCmdKeyValues` implies a KeyValues payload, so a runtime
custom-game event capture should be decodable as KV (**I**).

---

## 5. Resource and localization

### 5.1 Interfaces

| Interface | Provider | Consumer evidence |
|---|---|---|
| `VFileSystem017` | engine filesystem module (`CreateInterface("VFileSystem017")`) | vscript `0x180144E88` (V1); server literal `0x183E31A68` (xref `0x181CC2192`) (V2) |
| `Localize_001` | `localize.dll` | client literal `0x18522FBF8`; server literal `0x1843FB7C8`; `"Failed to initialize a localization instance!"` `0x184A77998` (V2) |
| `ResourceSystem013`, `ResourceManifestRegistry001`, `ResourceCompilerSystem001`, `ResourceHandleUtils001` | engine | listed in `vscript.dll` module metadata (`0x18010E360`..), V1 |

`vscript.dll` exports a resource-manifest hook used by the engine:
`GetResourceManifestCount` `0x180064940`, `GetResourceManifests` `0x180064950`,
`InstallSchemaBindings` `0x180064BA0`, `ExtractModuleMetadata` `0x18003FD10` (V1).

### 5.2 Localization files (V2 strings)

| File | server | client |
|---|---|---|
| `resource/localization/abilities_english.txt` | `0x183CCFFC8` | `0x184934B50` |
| `resource/localization` (dir) | — | `0x184B89830` |
| `panorama/localization` (dir) | — | `0x184B89848` |
| `panorama/localization/addon_%language%.txt` | — | `0x184945CC8` |
| `resource/localization/chat_%language%.txt` | — | `0x184B8C748` |

Console surface (client, V2): `dota_check_localization` (`0x184939808`, "Look over unit and
ability data to verify that all the expected localization strings are present"),
`dota_localization_create` (`0x184B89918`), `dota_localization_rearrange` (`0x184B89758`).

Server-side localization reference site: `0x18176917A` (function that consumes
`abilities_english.txt`).

### 5.3 Localization tokens are already in the data model

Every `CMsgGameData*` string field is a **token**, not a translated string:
`name_loc`, `desc_loc`, `lore_loc`, `notes_loc`, `shard_loc`, `scepter_loc`, `facets_loc`,
`heading_loc`, `title_loc`, `description_loc`, `name_english_loc`. Resolve them through
`Localize_001` (`ILocalize::Find` / `GetTokenAsUTF8`) or by parsing the
`resource/localization/*_english.txt` KV directly.

---

## 6. Full gameplay data model and extraction

### 6.1 Authoritative source: KeyValues text files (V2, exact paths)

Loader: **`CDOTAGameManager::SetupGameKeyValues` `0x181902B10`** (6432 bytes; string set is
exactly the file list + root keys + the custom-file merge). The base file list is a static
pointer array at **`0x184C28C58`**:

| # | Pointer slot | Path |
|---|---|---|
| 0 | `0x184C28C58` | `scripts/npc/npc_heroes.txt` (`0x183CEC128`) |
| 1 | `0x184C28C60` | `scripts/npc/npc_units.txt` (`0x183CEC148`) |
| 2 | `0x184C28C68` | `scripts/npc/npc_abilities.txt` (`0x183CEC168`) |
| 3 | `0x184C28C70` | `scripts/npc/npc_ability_ids.txt` (`0x183CEC188`) |
| 4 | `0x184C28C78` | `scripts/npc/items.txt` (`0x183CEC1A8`) |
| 5 | `0x184C28C80` | `scripts/npc/neutral_items.txt` (`0x183CEC1C0`) |
| 6 | `0x184C28C88` | `scripts/npc/npc_popular_items.txt` (`0x183CEC1E0`) |
| — | `0x184C28C90` | terminator `0` |

Auxiliary files merged by the same function (V2 strings in `0x183CECD00..0x183CED200`):

```
scripts/npc/npc_heroes_custom.txt        npc_units_custom.txt
scripts/npc/npc_abilities_custom.txt     npc_items_custom.txt
scripts/npc/npc_neutral_items_custom.txt npc_abilities_override.txt
scripts/npc/npc_ability_ids_custom.txt   herolist.txt
scripts/npc/activelist.txt               scripts/npc/portraits.txt
scripts/npc/portraits_staging.txt        scripts/npc/portraits_custom.txt
scripts/shop_tags.txt                    scripts/animation_statues.txt
scripts/regions.txt                      scripts/divisions.txt
scripts/matchgroups.txt                  scripts/ward_locations.txt
scripts/survey_questions.txt             scripts/bot_scripts_dedicated_server.txt
scripts/npc/                                  (addon root)
```

KV **root keys** used by the loader (V2, literals at `0x183CECEB8..0x183CECF18`):

```
DOTAHeroes      DOTAUnits        DOTAAbilitiesAndItems   DOTAAbilityIds
DOTANeutralItems  DOTAAbilities   "GAME"                  HeroID / Enabled / CustomHeroList
```

`"Failed to load. pName='%s', bIncrementVersion=%s, list: "` (`0x183CECDA0`) and
`"[%s](%s)CDOTAGameManager::SetupGameKeyValues took %f msecs"` (`0x183CECFE0`) are the
loader's error/timing output -- useful to confirm the hook fired.

`CDOTAGameManager::SetupUnitSchema` exists too (`0x183CECF40` timing string).

### 6.2 Exact schema: `CMsgGameData*` protobufs (V2, field names read from the descriptors)

Both `server.dll` and `client.dll` carry the *complete* gameplay-data protobuf schema. This
is the cleanest machine-readable model of "heroes / abilities / items / talents / facets".
The client-side game-manager mirror `C_DOTAGameManagerProxy` (vtable `0x184944E58`) is the
obvious consumer, but the exact linkage is **I** (see probe 8.3).

```
CMsgGameDataHeroes            { repeated CMsgGameDataHero heroes }
CMsgGameDataHero {
    HeroID_t id; uint32 order_id;
    string name_loc, bio_loc, hype_loc, npe_desc_loc;
    repeated Facet facets;                       // Facet { color, title_loc, description_loc,
                                                 //         gradient_id, index }
    float str_base, str_gain, agi_base, agi_gain, int_base, int_gain;
    uint32 primary_attr, complexity, attack_capability;
    repeated uint32 role_levels;
    float damage_min, damage_max, attack_rate, attack_range, projectile_speed,
          armor, magic_resistance, movement_speed, turn_rate,
          sight_range_day, sight_range_night, max_health, health_regen,
          max_mana, mana_regen;
    repeated CMsgGameDataAbilityOrItem abilities;     // hero's own abilities
    repeated CMsgGameDataAbilityOrItem talents;       // TALENTS = ability records
    repeated CMsgGameDataAbilityOrItemList facet_abilities;
}

CMsgGameDataAbilities         { repeated CMsgGameDataAbilityOrItem abilities }
CMsgGameDataItems             { repeated CMsgGameDataAbilityOrItem items }

CMsgGameDataAbilityOrItem {
    AbilityID_t id; string name_loc, desc_loc, lore_loc, notes_loc,
                                  shard_loc, scepter_loc, facets_loc;
    uint32 behavior, target_team, target_type, flags, damage, immunity, dispellable;
    uint32 max_level;
    repeated float cast_ranges, cast_points, channel_times,
                   cooldowns, durations, damages, mana_costs,
                   gold_costs, health_costs;
    repeated CMsgGameDataSpecialValues special_values;
    bool is_item, ability_has_scepter, ability_has_shard,
         ability_is_granted_by_scepter, ability_is_granted_by_shard, ability_is_innate;
    uint32 item_cost, item_initial_charges, item_neutral_tier,
           item_stock_max, item_stock_time, item_quality;
}

CMsgGameDataSpecialValues {
    repeated float values_float; bool is_percentage; string heading_loc;
    repeated CMsgGameDataSpecialValueBonus bonuses;   // { float value; uint32 operation; }
    repeated float values_shard, values_scepter;
    CMsgGameDataFacetAbilityBonus facet_bonus;        // { string required_facet;
                                                      //   repeated float values;
                                                      //   uint32 operation; }
}

CMsgGameDataHeroList       { repeated HeroInfo heroes }   // HeroInfo: id, name_loc,
                                                          // name_english_loc, primary_attr, complexity
CMsgGameDataItemAbilityList{ repeated ItemAbilityInfo itemabilities }
                             // ItemAbilityInfo: id, name_loc, name_english_loc,
                             //   neutral_item_tier, is_pregame_suggested, is_earlygame_suggested,
                             //   is_lategame_suggested, is_innate, repeated Recipe recipes
```

Message class vtables (V2), useful as RTTI anchors:

| Message | server | client |
|---|---|---|
| `CMsgGameDataHeroes` | `0x183069248` | `0x183E83940` |
| `CMsgGameDataHero` | `0x183065C10` | `0x183E808D8` |
| `CMsgGameDataHero_Facet` | `0x1830626F8` | `0x183E74A08` |
| `CMsgGameDataAbilities` | `0x183066080` | `0x183E80FC8` |
| `CMsgGameDataItems` | `0x183067928` | `0x183E81958` |
| `CMsgGameDataAbilityOrItem` | `0x18305EA58` | `0x183E73188` |
| `CMsgGameDataSpecialValues` | `0x1830592A8` | `0x183E6DDB0` |
| `CMsgGameDataFacetAbilityBonus` | `0x18305CA70` | `0x183E71430` |
| `CMsgGameDataHeroList` | `0x18306BF28` | `0x183E84E88` |
| `CMsgGameDataItemAbilityList` | `0x183073B78` | `0x183E89DE0` |

Field-name strings live contiguously in `.rdata` -- server `0x18307DDAE..0x18307EA9F`; the
client carries the same generated block starting at `0x183E7C1AD`. That region is itself a
stable extraction anchor: it is the generated descriptor blob, so a simple offset walk
yields every field name.

### 6.3 Extraction paths, ranked

1. **Offline VPK text (best signal/noise).** Extract and parse
   `scripts/npc/{npc_heroes,npc_units,npc_abilities,npc_ability_ids,items,neutral_items}.txt`
   and `resource/{core,game,mod}.gameevents`, `resource/localization/*_english.txt`.
   These are KeyValues text; root keys are listed in 6.1. Talents appear as
   `special_bonus_*` ability entries referenced from each hero's talent list (I, supported by
   the `special_bonus_facet` and `AbilityTalentStart` literals); facets appear as per-hero
   facet blocks plus `facets_loc` tokens (I). Deterministic, versioned, no process
   needed. Downside: base-game VPKs are rebuilt per patch and `npc_heroes.txt` is large
   (tens of MB of text).
2. **Runtime KV hook (most faithful).** Breakpoint/hook `0x181902B10`
   (`SetupGameKeyValues`) and walk the resulting `CKeyValues` tree, or hook the
   `IFileSystem::ReadFile` calls it makes (`g_pFullFileSystem` slot 25) and dump the buffers.
   Gives exactly what the running build uses, including custom/addon overlays.
3. **Script-level query.** From Lua, `GetHeroDataByName(name)` / `GetHeroNameByID` /
   `GetHeroUnitNameByID` / `GetHeroLocTokenByID` (registered by `0x18180CEAE`) return the
   resolved per-hero table. Cheap, but not a full dump (no ability graphs).
4. **Network/protobuf capture.** If the game-data messages are transported in the current
   build, hooking the `CMsgGameData*` serializer yields the whole model in one shot with
   tokens resolved to ids, and it is already the shape a host would consume.
   Transport is **U** -- see probe 8.3.
5. **Enumerate the Lua API surface.** Hook `IScriptVM::RegisterFunction` (slot 24,
   `vscript.dll!0x180011F70`) and dump `binding->m_pszScriptName` (+0x00), the method flag
   (`*(uint32*)(binding+0x48) & 1`), `m_nArgCount` (+0x1A), `m_ArgTypes[]` (+0x1B),
   `m_bHasReturnValue` (+0x18) and `m_pScriptClassDesc` (+0x30). That gives the complete,
   exact `dota.*`/`GameRules.*`/class-method surface plus arities at runtime.

---

## 7. Patch risks and stability assessment

| Anchor | Stability | Risk |
|---|---|---|
| `CreateInterface` export + name string `"VScriptManager010"` | **High** -- exported, versioned interface name | Interface bump (`...011`) is a deliberate break; detect by string scan, not by hardcoding the number |
| `IScriptVM` slot **indices** (24 RegisterFunction, 25 RegisterClass, 26 CreateInstance, 15 CompileScript, 1/2 init/shutdown) | **High** -- append-only interface | Still verify the 64-slot count per build; a new virtual inserted earlier shifts everything |
| `ScriptFunctionBinding_t` field offsets (`+0x18/+0x19/+0x1A/+0x1B/+0x30/+0x38/+0x40/+0x48`, stride `0x50`) | **Medium** -- internal struct, no version tag | Re-validate with the trampoline disassembly (section 8.2) every patch |
| Script userdata layout `{type,ptr,classdesc,name[64]}` (0x58) | **Medium** | Same as above; check `CreateScriptInstance` (slot 26) |
| `CLuaVM` vtable `0x180127C30`, `IScriptVM` `0x1801279D0` | **Low** as literals (shift every build due to `.rdata` growth) | Always re-resolve via RTTI name `.?AVCLuaVM@@` -> COL -> vtable, or via `CreateInterface("VScriptManager010")` -> `[obj]` |
| `g_pFullFileSystem` (`vscript.dll!0x180144E88`) | **Low** as literal | Re-find via `ReadFile`/`FileExists` vtable slots used in `LoadAndCompileScriptFile` |
| Script path constants (`scripts\vscripts`, `scripts/npc/*.txt`) | **High** -- content contract | Path strings move; the *values* are stable |
| `IGameEventManager2` 16-slot layout | **High** | Slots 3/4/7/8/9/10 are the useful ones; verify by identical slot byte-size fingerprint across server+client (section 4.1) |
| `CVScriptGameEventListener` vtable (server `0x183013588`, client `0x183DC9A40`) | Medium | RTTI-resolvable (`CVScriptGameEventListener`) |
| `CMsgGameData*` field numbers | **High** (protobuf) / **Low** (class addresses) | Resolve classes by RTTI `.?AVCMsgGameDataHero@@`; field numbers are in the descriptor, use names not numbers |
| Registration function addresses (`0x180697890`, `0x181978650`, `0x181759134`, `0x18180CEAE`) | **Low** as literals | Re-locate by scanning for the description-string pairs they reference |
| `.pdata` function boundaries | high (exact) | Good for re-locating functions by size+string-set fingerprint |

Additional hazards observed:

- `vscript.dll` is built with `/EHs` and hidden exception state (Hex-Rays reports
  `Hidden C++ exception states: #wind=N` at almost every function). Do not assume
  `noexcept` across the boundary.
- Script callbacks can `luaL_error` (longjmp) **through** the trampoline. Any host hook that
  calls into the VM must not hold non-trivial C++ objects that need unwinding.
- `LoadAndCompileScriptFile` returns `3` for a VM-type mismatch -- if a future build ships
  `luajit` bytecode (`.luac`/`luaJIT_BC_`) instead of source, source-only extraction of
  `scripts/vscripts` breaks.
- The BSP/entity `Think` path can run scripts mid-frame; `Plat_FatalError` is reachable from
  the schema install path (`InstallSchemaBindings`), so never call it speculatively.

---

## 8. Probes

### 8.1 Confirm the VM interface is the same object the game uses

```
1. GetModuleHandle("vscript.dll"), resolve export CreateInterface.
2. p = CreateInterface("VScriptManager010", &err);  assert err == 0 && p != null.
3. Read vt = *(void***)p; assert vt has >= 64 entries and vt[24] != vt[25].
4. Cross-check: the first 8 bytes of the CScriptManager singleton recorded by
   server.dll at module init (breakpoint on 0x181CC1F90 return, watch for a
   CreateInterface call whose argument is the literal at 0x183E31C20) should equal p.
```

Expected: same pointer, `err == 0`, 64+ slots.

### 8.2 Re-validate `ScriptFunctionBinding_t` on a new build

```
1. Locate the trampoline: search .text for the unique string sequence
   "No function binding found!" -> its only xref is the trampoline.
2. Disassemble: expect `lua_touserdata(L,-1003)` then byte loads at +0x18 (has-return),
   +0x19 (optional count), +0x1A (arg count), qword loads at +0x30, +0x38, +0x40, +0x48,
   and a byte-array walk starting at +0x1B bounded by +0x1A (<= 16).
3. Verify RegisterFunction (slot 24) pushes the trampoline with exactly 1 upvalue
   (`lua_pushcclosure(L, trampoline, 1)`).
4. Only then use the documented offsets.
```

Expected offsets: `0x18/0x19/0x1A/0x1B/0x30/0x38/0x40/0x48`, stride `0x50`.

### 8.3 Determine whether `CMsgGameData*` is on the wire (U)

```
1. RTTI-resolve CMsgGameDataHeroes in client.dll (TD ".?AVCMsgGameDataHeroes@@").
2. Break on its serializer (first virtual that takes a google::protobuf::io::CodedOutputStream*)
   and on C_DOTAGameManagerProxy methods that take the message by const&.
3. If it fires during connect/hero-select, capture the serialized buffer, decode with the
   field names in 6.2 -> full hero/ability/item/facet/talent dump, no VPK needed.
4. If it never fires in normal online play, the path is tools/custom-game only; fall back
   to 6.3 path 1 or 2.
```

### 8.4 Rebuild the V2 evidence set (no IDA needed)

```python
# 1. parse PE, map file offset <-> RVA                     (pe_scan.load)
# 2. dump C-strings with RVAs, grep for the anchors above   (pe_scan.strings)
# 3. RTTI: find ".?AV<name>@@" -> type descriptor at name-0x10
#          -> CompleteObjectLocator {sig=1, ..., pTypeDescriptor(RVA), ...}
#          -> any qword == COL VA; vtable = that slot + 8
# 4. .pdata: RUNTIME_FUNCTION {begin,end,unwind} triples -> exact function ranges
# 5. xrefs: scan .text for `48/4C 8D|8B|89 ... modrm&0xC7==0x05` + rel32 == target
```

Validated on this build: 19 091 RTTI classes in `server.dll`, 26 386 in `client.dll`,
250 018 / 340 504 `.pdata` function ranges respectively. Every `server.dll`/`client.dll`
address in this document was produced or cross-checked by that pipeline.

### 8.5 Enumerate the entire script API at runtime (highest-value probe)

```
Hook IScriptVM slot 24 (vtable + 0xC0) in the vscript.dll module:
   on entry: rcx = IScriptVM*, rdx = ScriptFunctionBinding_t*
   record: *(char**)(rdx+0x00)   -> name
           *(uint8*)(rdx+0x18)   -> has return value
           *(int8*)(rdx+0x19)    -> optional arg count (bit 0x80 = ignore)
           *(int8*)(rdx+0x1A)    -> arg count
           bytes at rdx+0x1B[0..argcount-1] -> arg type codes
           *(void**)(rdx+0x38)   -> native impl (RVA -> owning module)
           *(uint32*)(rdx+0x48) & 1 -> is-method flag
Then correlate impl RVAs with the owning module (vscript vs server vs client) to split
engine API from Dota API. Repeat for slot 25 (class registration) to get class -> methods.
```

Expected: several thousand bindings, organised into classes whose names match the
`ScriptClassDesc_t` at `binding+0x30`.

---

## 9. Open questions (U)

1. **`CMsgGameData*` transport.** Schema confirmed in both binaries; whether it is sent in a
   normal online match, only in tools/custom games, or only GC-side is unverified (8.3).
2. **`CDOTAGameManager` singleton address.** The object is reachable from
   `SetupGameKeyValues` (`0x181902B10`) but the global has not been resolved without
   decompilation. Probe: breakpoint at `0x181902B10`, read `rcx`.
3. **`IGameEventManager2` slot 3 vs 4.** Both are `AddListener`-shaped (283 vs 342 bytes);
   which one takes an explicit event name needs one decompiled body or a live call trace.
4. **Exact variant type-code enum names.** Codes are behaviourally mapped in 2.3; the
   symbolic names live in the (unavailable) PDB.
5. **`ScriptFunctionBinding_t` stride `0x50`** is inferred from the trampoline's field
   extent; the true `sizeof` needs a static array of bindings, which this build does not
   appear to contain (all bindings are stack-built).

---

## 10. Session log (for reproducibility)

* `vscript.dll` -- IDA 9.2 idalib, full auto-analysis, 3 504 functions, 2 318 strings,
  image base `0x180000000`, `.text 0x180001000-0x1800FD000`.
  Source lines quoted above are Hex-Rays output from this session.
* `server.dll` / `client.dll` -- IDA auto-analysis failed with
  `bTree error ... NOT ENOUGH MEMORY - change DATABASE_MEMORY in IDA.CFG`; stale
  `server.dll.id0/.$$$` files left by the killed worker caused a repair-prompt hang on
  reopen. All big-module claims come from the byte-exact pipeline in 8.4.
* Artifacts: `docs/ida_contracts/interfaces.md` (module/interface registry) is the
  companion document for the `CreateInterface` machinery used in section 1.
* The V2 pipeline scripts live in the session temp dir
  (`%TEMP%\opencode\`: `pe_scan.py`, `rtti.py`, `binlib.py`, `fdump.py`). They are
  throwaway; re-create from the five bullets in 8.4 if the temp dir is gone.
* No project source or binary was modified. The only files written are this document and
  the IDA scratch databases (`*.i64`) that IDA itself creates next to the DLLs.
