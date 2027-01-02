# Post-patch runbook — loud, fail-closed recovery after a Dota 2 update

> **TOOLCHAIN NOTE (2026-12).** The Python checker layer (`tools/check_*.py`,
> `patch_preflight.py`, `just regen`/`just patch-check`, live VPK probes) was
> removed with the Python toolchain; `dezlock` and `tools/fenv-codegen` are
> gone too. Sections below that invoke them (§1 rows 0/1/3/4/5/6, §2.1 steps
> 1/4/5, §2.3 steps 1–2, §2.4, §2.5 live part, §3 tooling) are **suspended**,
> not green: live-drift detection has no oracle until emission moves to
> `codegen-rs` and dumping to `fenv-schema`. What still works: `just
> fenv-schema*` (dump), `just codegen-rs-check`, `just build`, `just test`,
> `just hooks-smoke`, per-family `*-check` gates for orders/convars/concommands.

**Scope.** What to do the moment `steam.inf` shows a new build. The SDK's promise
is *fail-closed*: a stale signature or layout must break a gate or disable a
probe, never silently return wrong data. This runbook is the ordered recovery
plan and the map from evidence layer to the checker that guards it.

Entry point:

```powershell
just patch-check
```

Exit 0 only when every gate is GREEN. Any RED exits 1 and prints the exact next
command. Nothing below may be skipped because "it usually works".

---

<a id="0-build-identity"></a>

## 0. Build identity — `source2-dump/EXPECTED_REVISION`

`just patch-check` starts with the identity gate:

- reads `game/dota/steam.inf` (`ClientVersion`, `ServerVersion`, `SourceRevision`);
- compares `SourceRevision` with the single line in `source2-dump/EXPECTED_REVISION`;
- a `ClientVersion != ServerVersion` mixed install is also RED.

On mismatch the gate prints:

```text
revision-pin  RED  contract UNVERIFIED for this build, do not trust live paths -- ...
```

Interpretation: every live-path result (entity scan, probe scan, dump probe)
describes *the installed binary*, not the pinned contract. The remaining gates
still run, but their GREEN is printed with
`NOTE: build identity is unverified; any GREEN above is diagnostic only`.
Treat the whole SDK as untrusted until §2.6 completes.

Negative-path test (no pin edit required):

```powershell
just patch-check --expected-revision 1
$env:FENTANYL_EXPECTED_REVISION = '1'; just patch-check
```

Other knobs: `--steam-dota-dir` / `FENTANYL_STEAM_DOTA_DIR`,
`--pin`, `--fenv-schema-exe` / `FENV_SCHEMA_EXE`, `--live-ir` / `FENTANYL_LIVE_IR`.

**Install layout (verified on this machine, build 6989).** The game DLLs are not
all in one directory:

| Path | Contents |
|---|---|
| `…\dota 2 beta\game\dota\bin\win64\` | `client.dll`, `server.dll` |
| `…\dota 2 beta\game\bin\win64\` | `engine2.dll`, `schemasystem.dll`, … |
| `…\dota 2 beta\game\dota\steam.inf` | build identity |

---

## 1. Evidence layers ↔ checker map

| Layer | What can break | Guarded by | Failure signal |
|---|---|---|---|
| 0. Build identity | a different binary than the pinned contract | `patch_preflight.py` revision-pin | hard RED, "do not trust live paths" |
| 1. Patterns / signatures | RIP globals, probe anchors, entity cluster | `tools/check_patterns.py` (header↔`patterns.json`), `tools/check_entity_patterns.py` (live cluster), `worker/tools/check_probe_patterns.py` (live probes) | unique-match / displacement mismatch |
| 2. Vtable slots, interface versions | `SchemaSystem_001` vtable 13/2/3, `FlattenedSerializersVersion001` | **no preflight gate** — compile-time constants, runtime failure only | worker log: interface unavailable, class/field counts 0 |
| 3. Struct layouts | schema/netprops/entity/order-queue offsets | partially: `check_entity_patterns.py` (0x10/0x70/0x10), `check_probe_patterns.py` (0x9A0/0x9A8/stride 6) | displacement RED, or dump counters (`encoder_unavailable`) |
| 4. Regeneration | generated SDK vs dump | `tools/check_schema_manifest.py`, `tools/check_codegen_baseline.py`, `tools/check_header_structure.py` (`just verify`) | manifest drift, baseline mismatch |
| 5. Parity (live vs offline) | codegen-on-live output vs committed headers | **process step**, §2.5 | diff review |
| 6. Live re-dump | injector + worker still map/collect | `patch_preflight.py` dump-probe (`fenv-schema dump --dry-run` when built, else source-mode PE + live-IR check) | PE invalid / artifact unreadable |

`schema-check` reports **RED** when `source2-dump/schema-dump/` is absent or
unreadable — without live evidence schema drift cannot be ruled out (fail-closed).
A SKIP is never printed as GREEN; any SKIP makes the preflight exit 2.

---

## 2. Ordered recovery

Do not reorder. Each step's exit criterion is "the named command exits 0".

<a id="layer-1-pattern-signatures"></a>

### 2.1 Patterns (Layer 1)

1. `just patch-check` — read which gate is RED. `patterns-check` RED means the
   generated headers no longer agree with `patterns.json` (a stale namespace or a
   missing resolver).
2. Refresh the dump first: `just dump` (read-only; if Dota 2 runs elevated the
   live injector needs matching elevation).
3. `just regen` — re-emits `third_party/internal-sdk/_patterns.hpp` /
   `_globals.hpp` from `patterns.json`.
4. `just patterns-check` must be GREEN.
5. `just entity-patterns-check` and the probe gate are RED? → §3.

Do **not** hand-edit generated headers. Do **not** add an RVA to make a gate
pass; refresh the signature instead (Zero-Hardcode invariant).

### 2.2 Slots (Layer 2 — vtable indices, interface versions)

Nothing preflight-checks this layer. Recovery:

1. Run the live dump: `just fenv-schema-dump` (needs a built injector:
   `just fenv-schema-build`).
2. Read the worker log `%TEMP%\fenv-schema-worker.log`:
   - `SchemaSystem_001 unavailable` → interface version bumped → §3.2;
   - class/field/enum counters 0 or fields without names → a vtable slot or
     header layout moved → §3.3;
   - `FlattenedSerializersVersion001 unavailable` → netprops layer disabled
     (fail-closed: netprops absent, schema still fine).
3. If the dump is clean but the committed constants disagree with the contract,
   the contract doc (`docs/ida_contracts/schema_abi.md`) must be re-derived and
   the header updated — not guessed.

<a id="layer-3-struct-layouts"></a>

### 2.3 Layouts (Layer 3 — struct strides and displacements)

1. `just entity-patterns-check` — proves `chunk table +0x10`, `identity stride
   0x70`, `handle +0x10` in the installed `client.dll` (unique match at the
   documented anchor). RED → §3.1.
2. `just patch-check` probe gate — proves order-queue `+0x9A0` (count/append),
   `+0x9A8` (entries) and the `shl 6` stride, plus the navmesh/projectile
   prologues. RED → §3.1.
3. Netprops and schema struct offsets have **no** pattern gate: their only
   evidence is a live dump with non-zero counts and no `*_unavailable` flood.
   A dump that "runs" but reports zero netprops is a RED for this layer even if
   no gate says so.

### 2.4 Regen (Layer 4)

```powershell
just regen
just verify        # codegen baseline + header structure + SDK hygiene
just test          # headless SDK/plugin tests (DLL + COFF)
```

`just regen` runs `check_codegen_baseline.py` at the end; `just verify` re-adds
the header-structure and production checks.

### 2.5 Parity (Layer 5)

Compare the codegen produced from the *live* dump with the committed generated
headers before trusting a diff:

1. Codegen from the live IR: `tools/fenv-codegen` against
   `G:\live-fenv\fenv-ir.json` (outputs land in `G:\live-fenv\out\`:
   `schema_fields.gen.hpp`, `netprops.gen.hpp`, `entities_roles.gen.hpp`,
   `players_teams.gen.hpp`).
2. Diff the live output against `third_party/internal-sdk/` generated headers.
3. Expected diffs after a real patch: enum/field additions, hero/item/special-key
   deltas. Unexpected diffs: field *offset* changes without a type change, class
   size changes, disappeared classes → treat as Layer 3 drift, go back to §2.3.
4. Only after both dumps (offline and live) agree on class/field counts and the
   parity diff is understood may the pins be updated.

### 2.6 Live re-dump (Layer 6)

1. `just fenv-schema-build` (CMake + MSVC x64).
2. `just fenv-schema-dump --dry-run` — validates the worker PE, nothing injected.
3. `just fenv-schema-dump` — full live IR.
4. `just patch-check` — the dump-probe gate now uses the native dry run instead
   of the source-mode PE/live-IR check.
5. Confirm `%TEMP%\fenv-schema-done` exists and `%TEMP%\fenv-ir.json` is a
   `"mode": "live"` dump with non-zero `schema_class_count`.

---

<a id="escalate"></a>

## 3. When to escalate to IDA re-derivation

Escalate when a gate is RED and the *semantic* anchor is gone — i.e. refreshing
the dump or regenerating cannot fix it. Concretely:

| Trigger | Escalate |
|---|---|
| `probe-patterns-check` / `entity-patterns-check` RED and no matching signature at any anchor | signature re-derivation, §3.1 |
| worker log "interface unavailable" | interface version re-derivation, §3.2 |
| dump runs but classes/fields are unnamed or counts collapse | vtable slot / struct layout re-derivation, §3.3 |
| netprops rows exist but every field is empty | netprops ABI re-derivation, §3.4 |

Rules for every re-derivation:

- **Read-only.** Open the game DLL as a file/IDB; never patch the game.
- Start from the **function name or the semantic cluster**, not from an old RVA.
- Record: module, image base, function name, address, the instruction that proves
  the number, and the build identity (`SourceRevision`). A number without that
  evidence is a guess and must not enter `patterns.json` or a `*_abi.hpp`.
- Prefer a semantic cluster (index shift → mask → stride → handle mask) over a
  single byte pattern.

### 3.1 Pattern / displacement re-derivation

1. Open `client.dll` (or `server.dll`) at image base `0x180000000`.
2. Find the semantic operation, e.g. for the order queue: the function that
   decrements the queue count and indexes the entries. Observed in build
   11264029 as `sub_181C191E0` with `mov edi,[r14+9A0h]`, `shl r8,6`,
   `add r8,[r14+9A8h]` (evidence E1 below).
3. Extract the displacement(s) and the stride immediate from the instructions,
   then build the shortest signature that still matches **exactly once** in the
   image (keep the displacement bytes wildcarded; pin them through
   `disp_offset`/`disp_width`/`expect` instead).
4. Update `source2-dump/patterns.json` `probe_entries` **and**
   `worker/src/probe_patterns.hpp` in the same change (the two are compared byte
   for byte).
5. Add/refresh the documented anchor fixture in
   `worker/tools/check_probe_patterns.py` from the contract doc, then run
   `just patch-check`.

For the entity cluster the procedure is the same, starting from
`docs/ida_contracts/entity_system.md` §9.2 and asserting the four-step sequence
`index >> 9` → `cmp chunk, 0x3F` → `imul stride` → `handle & 0x7FFF`.

### 3.2 Interface version re-derivation

`CreateInterface("SchemaSystem_001")` is a versioned contract; a bump makes the
worker fail closed (it reports "unavailable" and stops).

1. Scan `schemasystem.dll` for `SchemaSystem_0??` and
   `FlattenedSerializersVersion???` strings.
2. Pick the highest version that exists, update the single string in
   `worker/src/worker_entry.cpp` (schema) or `netprops_collector.hpp` (netprops).
3. Re-run `just fenv-schema-dump`; a wrong version is caught immediately (null
   singleton), which is the intended failure mode.

### 3.3 Vtable slot / struct layout re-derivation

1. From the interface name, get the vtable: RTTI name `??_7…@@6B@` for classes,
   or the object returned by `CreateInterface` for interfaces.
2. Confirm the slot by what it *returns*, not by its index in an old build:
   - `SchemaSystem` type-scope lookup (index 13 today) returns an object whose
     `+0x08` is a readable scope name (`client`, `server`, …);
   - `TypeScope::FindDeclaredClass` (index 2) returns a class record; its
     `+0x08` name must be printable and its `+0x24` field count plausible;
   - `SchemaType::GetSizes` (index 3) writes two small integers.
3. Re-walk one known class (`C_DOTA_BaseNPC`) and assert name/field count before
   updating `worker/src/schema_abi.hpp`.
4. Struct offsets (`0x70` class record, `0x18` field, `0x50` enum) are proven by
   the consuming function, not by a struct dump: cite the function and the
   member access in the commit message.

### 3.4 Netprops ABI re-derivation

1. `CreateInterface("FlattenedSerializersVersion001")` from `networksystem.dll`.
2. Page table at `fs+0x38`, `0x90` stride, 16-byte entries, `+0x08` serializer.
3. Field record stride `46` (`0x2E`) is unusual and must be re-measured, not
   assumed: verify by stepping the record array and checking name/priority
   plausibility for several records.
4. Keep the fail-closed rule: an unproven member is reported as
   `*_unavailable`, never read. The encoder call is *disabled* by design until
   its signature is proven (see `netprops_collector.cpp` comment).

---

<a id="update-pin"></a>

## 4. Updating `EXPECTED_REVISION`

`source2-dump/EXPECTED_REVISION` is the statement "the committed contract was
proven against this build". Update it **only** when all of the following are true:

1. `just patch-check` is GREEN with the *old* pin overridden to the new revision
   (`--expected-revision <new>`), i.e. gate 1 is the only thing that moved;
2. the offline dump is refreshed (`just dump`, `just regen`, `just verify`);
3. the live re-dump succeeded (§2.6) and the parity diff (§2.5) is understood;
4. `just test` passes.

Then:

```powershell
# single line, no quotes, no comments
Set-Content -Path source2-dump/EXPECTED_REVISION -Value 11264029 -NoNewline
just patch-check
```

Never update the pin to silence a RED. The pin is the only thing that makes the
next patch loud.

---

<a id="fragility"></a>

## 5. Fragility table — hardcoded assumptions, ranked

Ranking = probability that a normal game patch invalidates the assumption.
"Detected by" is the *earliest* mechanism that notices; `none` means only a
runtime symptom.

| # | Assumption | Where it lives | Evidence (build 11264029) | Fragility | Detected by |
|---|---|---|---|---|---|
| 1 | 7 probe signatures + displacements (`+0x9A0`, `+0x9A8`, `shl 6`, prologues) | `worker/src/probe_patterns.hpp`, `patterns.json:probe_entries` | E1, E2 | **high** — exact instruction encodings, register allocation, immediates | `check_probe_patterns.py` (live) |
| 2 | entity semantic cluster (chunk `+0x10`, stride `0x70`, handle `+0x10`, masks `0x3F`/`0x1FF`/`0x7FFF`) | `patterns.json` (`Entity*Disp`), `worker/src/gameplay_abi.hpp` | E2, E3 | **high** — 4-instruction cluster, but semantic anchor | `check_entity_patterns.py` (live) + runtime handle self-check |
| 3 | RIP global patterns (`dwEntityList`, `dwViewRender`/`dwViewMatrix`, `dwGameRules`, `dwPrediction`, `dwBuildNumber`, `dwNetworkGameClient`, window size) | `patterns.json:entries` → `_patterns.hpp` / `_globals.hpp` | E3 (only `dwGameEntitySystem` is also probed live) | **high** — exact pattern bytes | `check_probe_patterns.py` (live unique match, run by `just fenv-schema-self-test`) + worker `rip_globals` probe (runs live when the worker is injected; the self-test exercises it on synthetic images) |
| 4 | `SchemaSystem_001` / `FlattenedSerializersVersion001` strings | `worker_entry.cpp:62`, `netprops_collector.hpp:70` | E5 | medium — versioned, bumps are explicit | `CreateInterface` returns null → worker fails closed |
| 5 | schema struct layouts (class `0x70`, field `0x18`, enum `0x50`, type scope `0x3640`) | `worker/src/schema_abi.hpp` | contract `docs/ida_contracts/schema_abi*.md` (prior build) | medium — unversioned internals | per-field sanity in walker; dump counters |
| 6 | schema vtable slots 13 / 2 / 3 | `worker/src/schema_abi.hpp:225-229` | contract `schema_abi.md`; slots stable under `_001` | low–medium | wrong slot → null/implausible result, dump collapses |
| 7 | netprops container `fs+0x38`, `0x90` stride, 46-byte field record, serializer offsets up to `0x220` | `worker/src/netprops_abi.hpp` | contract `netprops_full.md` (sha256 `b3eaeb52…` for networksystem.dll, still matches) | medium–high — deep unversioned layout | dump row counts, `encoder_unavailable` / `bitcount_unavailable` |
| 8 | order-queue `+0x9A0` / `+0x9A8` / 64 B stride | `worker/src/gameplay_abi.hpp` | E1 | medium — pinned by three probes | probe gate + `kMaxOrderQueueEntries` sanity |
| 9 | entity layout used by the walker (`0x70` stride, `+0x10` handle, instance at `+0x00`) | `worker/src/gameplay_abi.hpp` | E2 | low–medium — anchored by 3 patterns, self-checked | entity gate + handle self-check |
| 10 | `CEntityClass` reached via instance `vt[0]`, name at `+0x08` | `gameplay_abi.hpp` (`kEntityClassVtableSlot = 0`), `entity_call.cpp` | E4 (slot 0 body), name-at-`+0x08` **UNVERIFIED statically** | medium | class-cache: unreadable name ⇒ empty entry, no crash |
| 11 | MSVC x64 RTTI / COL layout | `worker/src/rtti_scan.cpp` | compiler ABI, stable | low | vtable pass skipped → `rtti_class_count` drops |
| 12 | build number / version semantics | `fenv-schema/src/main.cpp` (`--version`), revision gate | — | low | revision gate |

---

## 6. Constants that should become runtime probes

The pattern is: a number that is *reachable from bytes we already match* must be
read, not compiled in; a number that is only reachable by a versioned call should
be validated by that call's result.

| Constant today | Replace with | Why |
|---|---|---|
| `kEntityChunkCount = 64`, `kEntityChunkSlots = 512`, `kEntitySlotMask = 0x1FF`, `kEntityIndexMask = 0x7FFF` (`gameplay_abi.hpp`) | derive `chunk_limit` from the `cmp edx, 3Fh` immediate, `slot_mask` from `and ecx,1FFh`, `index_mask` from `and ecx,7FFFh` at the same anchor | already matched bytes; removes 4 layout constants |
| `kOrderQueueEntryStride = 64` | read the `shl` immediate (`disp_offset 6, width 1, expect 6`) | already pinned by `OrderQueueEntries` |
| `kMaxOrderQueueEntries = 64` | keep as a *sanity bound*, not a layout fact | it is a heuristic, must not be used to size buffers from the dump |
| `kTypeScopeSize = 0x3640` | read the allocation-size result of the `SchemaSystem` vtable slot that produces the scope (documented as `vtable[12]`) | removes a struct-size constant |
| `SchemaClassInfoData_t` size `0x70` | read it from the binding-size calculator result instead of hardcoding | same reason |
| fixed `"SchemaSystem_001"` literal | probe an ordered candidate list (`_001`, `_002`, …) and log which bound | turns a silent version bump into a logged, explicit binding |
| `kEntityClassVtableSlot = 0` | keep 0, but assert `identity+0x08` class pointer == `vt[0](instance)` and record a counter on mismatch (today: silent empty name) | makes slot drift visible in the dump instead of only in IR gaps |
| global RIP patterns | **done**: live "exactly one match" gate for every Dota-relevant `patterns.json:entries` row + worker `rip_globals` probe | closes the "no live gate" hole in row #3 |

None of these changes are part of this runbook commit; they are the ranked
follow-up list, with the gate hole (#3) closed.

---

## 7. Recorded IDA evidence (build 11264029)

All claims below were produced read-only from the installed binaries. IDB
instances were closed after the pass; addresses are image-base-relative
(`client.dll` image base `0x180000000`).

**E1 — order queue.** instance `19875331ec99`, `client.dll`
(sha256 `2c3cb9b7dd45d0b51fab36b9ee4272b68faf9257b07d224a46ba5fe23ffb4e71`),
function `sub_181C191E0`:

```text
181C1A181 mov edi, [r14+9A0h]     ; queue count
181C1A197 shl r8, 6               ; entry stride 64
181C1A19B add r8, [r14+9A8h]      ; entries base
```

**E2 — entity lookup.** same instance, `sub_18050C430`:

```text
18050C59E mov r10, cs:qword_1867758F0   ; GES global
18050C5B2 sar edx, 9                    ; chunk = index >> 9
18050C5B5 cmp edx, 3Fh                  ; chunk < 64
18050C5C1 mov r8, [r10+rcx*8+10h]       ; chunk table at GES+0x10
18050C5D1 and ecx, 1FFh                 ; slot = index & 0x1FF
18050C5D7 imul rcx, 70h                 ; identity stride 0x70
18050C5E0 mov ecx, [rcx+10h]            ; handle at identity+0x10
18050C5E3 and ecx, 7FFFh                ; handle index mask
18050C5E9 cmp ecx, eax                  ; self-check: handle encodes (chunk,slot)
```

decompiled: `v20 = *(_QWORD *)(*(_QWORD *)(qword_1867758F0 + 8*v17 + 16) + 112*result)`
→ instance pointer at `identity+0x00`.

**E3 — `dwGameEntitySystem` names the global the walker reads.** same instance,
pattern match at `0x1818773BB` inside `sub_181877350`:
`mov rbx, cs:qword_1867758F0`. Xrefs to `qword_1867758F0` include `0x18050C59E`
(E2) and `0x1818773BB`, so the signature and the entity walk agree on one global.

**E4 — `vt[0]` is a per-class static getter.** same instance:

```text
??_7CEntityInstance@@6B@ @ 0x185121078 -> slot0 sub_1837618A0 { return qword_186775E18; }
??_7C_BaseEntity@@6B@    @ 0x184A44848 -> slot0 sub_18197ACC0 { return qword_186114668; }
```

Distinct globals per class = the slot returns the class record, not instance
data. Both globals read `0xFFFFFFFFFFFFFFFF` in the static image, so "class
name at `+0x08`" cannot be proven without a live process — **UNVERIFIED
statically** (the runtime class cache degrades to an empty name, fail-closed).

**E5 — interface strings exist once per module.** byte scan:

| File | String | File offset |
|---|---|---|
| `game/bin/win64/schemasystem.dll` (444,568 B, sha256 `ff7f00c3a911ca8f…`) | `SchemaSystem_001` | `0x553C0` (next to `schema_meta_stats`) |
| same | `FlattenedSerializersVersion001` | `0x4B5D8` |
| same | `Source2Client002` | `0x4B638` |
| same | `NetworkSystemVersion001` | `0x4B5A0` |

`networksystem.dll` (2,822,296 B, sha256 `b3eaeb529cd6a3df…`) carries the same
four strings; that hash matches the one recorded in `netprops_abi.hpp`, so the
netprops contract still describes this binary at the interface level.

---

## 8. UNVERIFIED / limits

- **Future builds are untestable by definition.** Every gate proves the *current*
  binaries. A green run says nothing about the next patch; that is why the pin
  gate exists.
- `schema-check` FAILs (exit 1) on a machine without a readable
  `source2-dump/schema-dump/_all-modules.json`; missing evidence is not evidence
  of schema stability.
- Layer 2 (vtable slots / interface versions) has no preflight gate; it is only
  observable by running the injector and reading the worker log.
- `class name at CEntityClass+0x08` is contract+runtime evidence (E4), not
  statically proven.
- The entity identity's remaining 0x70-byte content and the order-queue 64-byte
  entry payload stay unread/UNRESOLVED by design (counting only).
- Probe/pattern gates read whole DLLs (~200 MB), so they need roughly 1 GB of free
  memory. On a loaded workstation the checker can die with `MemoryError`; the
  preflight reports that as RED "resource error, not signature drift" instead of
  a false drift verdict.
- fenv-ir worker coverage gaps are restored from git HEAD by
  `tools/render_internal_sdk.py` (`carried.json` manifest: 876 class headers +
  76 enums in engine2/materialsystem2/panorama/rendersystemdx11/resourcesystem/
  scenesystem/schemasystem/soundsystem/vphysics2, plus reclaimed-entry
  reporting). The carry-over is byte-identical quiet only while the live dump
  keeps missing the same names; a newly-appearing live row reclaims its slot
  automatically. If the worker ever emits one of those names under a different
  spelling, the mirror will carry a stale duplicate — the C++ schema-enums
  parity gate (missing/extra row names) is the tripwire.
- Netprops (`_netprops.hpp`, 7045 rows) come from live fenv-ir field/class
  metadata only (MKV3/MNetwork/MProperty flags); the legacy dezlock count
  (12129) additionally covered rtti/statics metadata the live worker does not
  emit. Treat the live table as authoritative-but-partial, never as complete.
- Legacy `source2-dump/schema-dump/dota2/_all-modules.json` (dezlock, 6993)
  is stale and only a fallback: `tools/schema_manifest.py` and
  `tools/import_schema.py --only netprops` prefer live `fenv-ir.json` whenever
  present. Do not refresh the legacy file with dezlock-dump.exe on new patches
  (it crashes); delete-or-replace it only via the fenv pipeline.
- Incoming minimap pings have NO verified live read path. The local
  emit/mock ring (`Events_CopyPings` / `feed::RecentPings`, fed by
  `MiniMap_Ping` and `Events_PostPing`) exists, but it does not capture ally
  pings from the game. Wire schema is known (`CDOTAUserMsg_LocationPing` /
  `CDOTAMsg_LocationPing`, msg ids 477/481), but no live receive dispatcher
  or readable ping-state field is verified: `Net_InterceptPacket` only
  registers callbacks (no live producer), and the
  `CGameMessageDelegateHook<...>::Dispatch` + installer (`sub_181BF7880`)
  ABI, object ownership, threading and lifetime are unverified
  (see `docs/ida_contracts/orders_projectiles_plan.md`). Do not wire or
  claim live incoming ping capture until the hook contract is proven by
  decompilation.
