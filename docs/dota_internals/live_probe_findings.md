# Live probe findings — build 6989 / SR 11264029 (2026-11-22)

Read-only live verification pass on a running client. This file records what was
**VERIFIED-fresh** in this session, what it corrects in
[actuation_paths.md](actuation_paths.md), and what stayed UNRESOLVED.

## 0. Discipline actually applied

- No hooks, no injection, no process writes, no order emission, no CLC-350, no
  MapUtils slot-15 call.
- The probe opens the target with `PROCESS_QUERY_LIMITED_INFORMATION |
  PROCESS_VM_READ` only (never `VM_WRITE`, never `CREATE_THREAD`).
- Every read is independent and fault-closed: a failed `ReadProcessMemory`
  marks that field unreadable instead of retrying or guessing.
- No address from this pass became an SDK constant. RVAs appear here as
  evidence only; `sdk/include` and `plugins/` learn nothing from this file.
  Runtime resolution stays `SchemaSystem_001` + PE patterns.

Tooling: [tools/live_probe](../../tools/live_probe) — `um_oracle.cpp` (bounded
RPM reader with one-dereference chain), plus offline PE helpers
`pe_string_refs.py` and `pe_dump.py`.

## 1. Live process identity — VERIFIED-fresh

| Item | Value |
|---|---|
| process | `dota2.exe` PID 3444 |
| `steam.inf` | `ClientVersion=6989`, `ServerVersion=6989`, `SourceRevision=11264029`, `VersionDate=Nov 20 2026` |
| `client.dll` | 109 381 784 B, sha256 `2c3cb9b7dd45d0b51fab36b9ee4272b68faf9257b07d224a46ba5fe23ffb4e71` |
| `server.dll` | 90 155 672 B, sha256 `914f72d25d39a24e3279c1ca8de5057fa34aaec7b0a9f3d305e0616fe8bda869` |
| `host.dll` | present and loaded; contains the MapUtils implementation object |

Build matches the plan header, so the earlier provenance caveats still hold
per-experiment rather than as global drift.

## 2. Probe-pattern agreement — VERIFIED-fresh (offline, zero process contact)

`python source2-dump/fenv-schema/worker/tools/check_probe_patterns.py` against the
installed images: **7 entries, unique matches at documented anchors**.

| probe | anchor |
|---|---|
| `GameEntitySystem` | `client.dll+0x18773BB` |
| `NavMeshGetGroundHeight` | `server.dll+0x2C94AE0` |
| `NavMeshGetNearestNav` | `server.dll+0x2C96230` |
| `OrderQueueAppend` | `client.dll+0x1C1A2BA`, disp[3]=`0x9a0` |
| `OrderQueueCount` | `client.dll+0x1C1A181`, disp[3]=`0x9a0` |
| `OrderQueueEntries` | `client.dll+0x1C1A21C`, disp[6]=`0x6` |
| `ProjectileSpawnCore` | `client.dll+0x1BED250` |

This confirms `patterns.json` and `probe_patterns.hpp` agree with each other and
still describe the installed build. It does not promote any order/projectile
claim from INFERRED to VERIFIED; it only proves the signatures are current.

## 3. UserMessage registry — VERIFIED-fresh (was INFERRED)

`client.dll` RVA `0x3EE4560`, stride `0x20`, **171 entries**, all readable.
Row layout as observed: `{ name_ptr @+0x00, msg_id @+0x08 (dword), 0, 0 }`.

Ids span **464..638** with gaps at `469, 531, 586, 599`.

Key rows (id → name), previously INFERRED or wrong:

| id | name | note |
|---|---|---|
| 471 | `DOTA_UM_CreateLinearProjectile` | matches prior claim |
| 472 | `DOTA_UM_DestroyLinearProjectile` | matches prior claim |
| 473 | `DOTA_UM_DodgeTrackingProjectiles` | matches prior claim |
| 518 | `DOTA_UM_TE_Projectile` | **corrected**: TE effect message, not a Dispatcher |
| 519 | `DOTA_UM_TE_ProjectileLoc` | **corrected**: TE effect message |
| 547 | `DOTA_UM_SpectatorPlayerUnitOrders` | order-adjacent |
| 554 | `DOTA_UM_CombatLogDataHLTV` | |
| 562 | `DOTA_UM_KillcamDamageTaken` | damage-adjacent |
| 571 | `DOTA_UM_TE_DestroyProjectile` | **corrected**: TE destroy effect |
| 575 | `DOTA_UM_DamageReport` | damage-adjacent |
| 590 | `DOTA_UM_QueuedOrderRemoved` | order-adjacent |
| 622 | `DOTA_UM_UpdateLinearProjectileCPData` | matches prior claim |

Full mapping dump: `buck-out/live_um_client_map.txt` (regenerate with
`tools/live_probe/extract_um_map.py`).

## 4. Server interface registry — VERIFIED-fresh, layout corrected

The earlier entry point was off by 8 bytes and the field order was assumed
wrongly. Corrected:

- table base: **`server.dll` RVA `0x4CDAC00`** (not `0x4CDAC08`)
- stride: `0x18`
- layout: **`{ name_ptr, global_ptr, flags }`** (not `{global, flags, name}`)

Full registry (9 real entries, then unrelated data):

| # | interface | global (server RVA) | flags |
|---|---|---|---|
| 0 | `DotaMapUtils001` | `0x555E1E8` | 3 |
| 1 | `HostUtils001` | `0x555E1F0` | 3 |
| 2 | `PredictionDiffManager001` | `0x555E1D8` | 3 |
| 3 | `DebugDrawQueueManager001` | `0x555E1E0` | 3 |
| 4 | `ResponseRulesCache001` | `0x555E208` | 3 |
| 5 | `GameSystem2HostHook` | `0x555E210` | 3 |
| 6 | `SinglePlayerSharedMemory001` | `0x555E218` | 3 |
| 7 | `EntitySubclassUtilsV001` | `0x555E220` | 2 |
| 8 | `EconVData001` | `0x555E228` | 3 |

**Resolves U1 and the CONTESTED V5 item from the plan.** The original claim
(`DotaMapUtils001` reachable through entry 0 of this table, global
`0x18555E1E8`) was right; only the base offset and field order were wrong. The
`srv7`-era confusion came from starting the walk 8 bytes late, which shifted
every row and made entry 0 read `HostUtils001`.

## 5. DotaMapUtils identity chain — VERIFIED-fresh

```
server.dll RVA 0x555E1E8  (interface global)
        -> object  (heap, e.g. 0x7FF8BECA6140)
        -> vtable = host.dll + 0x122CC0      MATCH (cross-module: registry in
           server.dll, implementation in host.dll; the probe resolves the
           expectation with --expect-module host.dll)
```

- The instance is allocated in **`host.dll`** (`host.dll + 0x146140` in this
  boot), not in `server.dll`. The plan listed the host side as BLOCKED because
  the host database was unavailable; it is now resolved without `host` IDB.
- vtable slots `0..22` are non-null, slot `23` is null.
- **slot 15 = `host.dll + 0x17A90`**, matching the documented handler and
  therefore matching the slot-15 jump taken by `sub_181C2BA60`
  (`mov r9,[rax+78h]`).

Consequence for the fail-closed gate: the earlier "never call slot 15 until
U1/U7 resolve" rule is now half-resolved. U1 (global + owner + vtable + slot
address) is VERIFIED; U7 (exact C++ prototype: which argument is the hull/flags
pair and what the return sentinel is on failure) is still open, so slot 15 stays
uncalled.

## 6. Projectile manager identity chain — VERIFIED-fresh

```
client.dll RVA 0x63FEA80  (GameSystem singleton global)
        -> object  (heap, 0x000004BFBF7BB000 in this boot)
        -> vtable = client.dll + 0x4AC54E0   MATCH documented 0x184AC54E0
```

Vtable slots re-verified against the documented map:

| slot | value | documented |
|---|---|---|
| 0 | `client.dll+0x4F4950` | `sub_1804F4950` — match |
| 3 | `client.dll+0x1BF7880` | `sub_181BF7880` — match |
| 4 | `client.dll+0x1BF8150` | `sub_181BF8150` — match |
| 21 | `client.dll+0x1C179D0` | `sub_181C179D0` (expiry candidate) — match |

This is the identity gate M3 needs, and it can be implemented host-side as a
vtable-shape check with zero baked VA (resolve the expected vtable through the
same PE-pattern path, then compare).

### Store read — honest UNRESOLVED

Reading `manager + 0x2038` (the documented `m_hProjectiles[1024]` head) returned
eight zero qwords. That is **consistent with an empty store** but does not prove
the offset, because no linear projectile was in flight during the read. Do not
treat `+0x2038` as confirmed until a live linear projectile is observed at that
address.

### Tracking array at `manager + 0x38` — live pointers observed (partially decoded)

The documented "second array at +56" does hold live per-projectile pointers in
this boot. Two consecutive samples of `manager + 0x38` (8 slots) returned
non-null heap pointers that changed between samples seconds apart, with zeros
after the tail — i.e. a dense append list of live records, not a fixed table.

One element decoded cleanly (`--raw` dump of a pointer taken from slot 0):

| offset | value | interpretation |
|---|---|---|
| `+0x00` | heap pointer | next/link field |
| `+0x08` | `0x2EE` (750) | speed-like integer |
| `+0x0C` | `0x43ECAA64`, `0x43DBBBBD`, `0x43641745` | **vec3 ≈ (473.3, 439.5, 228.1)** — plausible world position |
| `+0x18` | `0x01C701D8` | two u16 handles: source `0x01D8` (472), target `0x01C7` (455) |
| `+0x20` | `0xFFFFFFFF` | sentinel |
| `+0x24` | `0x43EA2717`, `0x43D8AAA1`, `0x43607451` | **vec3 ≈ (468.3, 433.3, 224.5)** — plausible target position |

That matches the plan's inferred shape (speed near `+8`, position near `+12`,
source/target near `+24`) with one correction: source and target are **16-bit
handles at `+0x18` / `+0x1A`**, not two dwords at `+24` / `+28`.

A second pointer sampled a few seconds later decoded as a different float
pattern and did not match the same layout, so element records are **not proven
homogeneous**. Treat `+0x38` as "live record array, element layout partly
known" until a controlled scenario (bot lobby, one known ranged attack) confirms
it. Do not build a consumer on these offsets yet; M3 stays on the mock/runtime
store plus the identity gate.

## 7. ApplyDamage — still UNRESOLVED, with one new fact

Offline string and reference scan of `server.dll`:

- `"ApplyDamage"` at RVA `0x3D3B8F0` (matches the previously verified VA).
- Neighbouring pool, in order: `"Damage an npc."`, `"ApplyDamage"`,
  `"DOTA_VScript_ApplyDamage"`, then the next record's
  `"Create a rune of the specified type (vLocation, iRuneType)."`,
  `"CreateRune"`, `"Script_CreateRune"`.
  So VScript bindings live in a **`description | script-name | binding-name`**
  string trio pool, not in a flat name table.
- **Zero** absolute-qword references and **zero** u32-RVA references to either
  `ApplyDamage` string anywhere in the image.

Conclusion: the pool is reached indirectly (runtime-computed base plus offset,
or a hash lookup), so static reference chasing cannot find the bound function.
The real executor body stays UNRESOLVED without disassembly. Correspondingly,
`OnEntityHurt`/`OnEntityKilled` stay built on HP-diff + monotonic counters +
`entity_hurt`/`dota_combatlog` game events, exactly as the plan's fail-closed
rule states.

## 8. What changed for the plan

| Plan item | Before | Now |
|---|---|---|
| UM id → name mapping | INFERRED-prior | **VERIFIED-fresh** (171 rows) |
| 518/519/571 semantics | assumed Dispatch/TE mix | **TE effect messages**, confirmed |
| `DotaMapUtils001` global | UNRESOLVED (U1) / CONTESTED (V5) | **VERIFIED**: table `0x4CDAC00`, layout `{name, global, flags}`, global RVA `0x555E1E8` |
| MapUtils owner + vtable | host side BLOCKED | **VERIFIED**: `host.dll+0x122CC0`, instance in `host.dll` |
| MapUtils slot 15 | INFERRED | **VERIFIED address** `host.dll+0x17A90`; prototype (U7) still open |
| Projectile manager identity | INFERRED-prior | **VERIFIED**: global `0x63FEA80`, vtable `client.dll+0x4AC54E0`, slots 0/3/4/21 match |
| Projectile store `+0x2038` | INFERRED-prior | **still UNRESOLVED** (empty store, offset unproven) |
| Tracking array `+0x38` | INFERRED-prior | **live pointers observed**; one element layout partly decoded, homogeneity unproven |
| ApplyDamage executor | UNRESOLVED | **still UNRESOLVED**; pool layout documented, no static refs |
| Probe signatures vs build | untested | **VERIFIED**: 7/7 unique at documented anchors |

Next cheapest moves, unchanged in spirit:

1. Re-read `manager + 0x2038` while a linear projectile is visibly in flight; if a
   pointer appears, walk the element and compare `+64` (handle) with the
   observed projectile. That closes M3's store offset.
2. Revisit the tracking array while a ranged attack is in flight in a controlled
   lobby and confirm whether elements match one layout or several. The current
   samples came from a live boot with unknown game state.
3. For U7, the host handler at `host.dll+0x17A90` is the place to confirm the
   calling convention: dump its full body and the call sites around the
   `sub_181C2BA60` tail jump before slot 15 is ever invoked. The client wrapper
   prologue-scan did not close this; its entry is not a standard prologue.
4. U4 update: `TheNavMesh` global reads **zero** (null) in this boot — the mesh
   was not instantiated in the observed game state. The neighbouring server
   registry slot at `+0xF0` is a separate entry, not the mesh owner.
5. Keep order flush at append-only: E1/E2 still require the B2 experiment
   (count > 0 at the flush call), which this pass did not attempt.

## 9. What this pass did not touch

- The client wrapper at `client.dll+0xC2BA60`-area was read but only its tail
  and mid-body landed in the dumps: the presumed entry bytes are padding, so no
  function start (and no U7 prototype) is claimed from it.
- `GetGroundHeight` VScript names exist only in the server image (four hits, no
  reference rows), and no client-side copy was found. The server bindings pool
  is reached indirectly, like `ApplyDamage`.
