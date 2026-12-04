# Actuation paths - binary contracts (build 6989 / SR 11264029)

Lead deep-research synthesis, READ-ONLY. No repo code/docs touched except this NEW file.
Children: 4x reverse-engineer (order-flush, damage-pipeline, projectile-lifecycle, nav-query),
each loaded rev-idapython + reverse-engineering and used IDA only via Code Mode execute,
rule claim -> instance_id -> address/output, no tool-result = UNVERIFIED. IDB saves: none.

Status: VERIFIED-fresh = fresh tool-result this pass (instance_id cited);
INFERRED-prior = VERIFIED in a prior session (key 19875331ec99 client / 74a7be2da231
server / b288e12bc047 host) but NOT re-verified now; INFERRED = reasoned, unproven;
UNRESOLVED = missing/contradictory + concrete experiment. Completeness is NOT claimed.

Live follow-up for this build: [live_probe_findings.md](live_probe_findings.md)
promotes selected claims to VERIFIED-fresh with read-only tool output:
UM id table (171 rows), server interface registry
(`0x4CDAC00`, `{name, global, flags}`, `DotaMapUtils001` global `0x555E1E8`),
DotaMapUtils identity chain (`host.dll+0x122CC0`, slot 15 `host.dll+0x17A90`),
projectile manager identity (`client.dll+0x63FEA80`, vtable `+0x4AC54E0`).
The section headers below keep their original labels; consult the findings file
for the updated status of U1/U5, the corrected interface layout, and the still
open items (`+0x2038` store, ApplyDamage body, U7 prototype).

## 0. Build identity (INFERRED-prior, partially fresh)

- ClientVersion=6989, ServerVersion=6989, SourceRevision=11264029, VersionDate Nov 20 2026
  (steam.inf); client.dll 109381784 B, server.dll 90155672 B; image base 0x180000000.
- Fresh: server copy base 0x180000000 VERIFIED (74a7be2da231 get_imagebase).
- Prior: srv7.dll.i64 (74a7be2da231) differs from server.dll by 5 bytes PE header at 0x200,
  same TimeDateStamp 0x6b00e1d8, INFERRED same build.
- This pass IDA health: order child saw list_databases = [{srv7 74a7be2da231, current}],
  open_database(client.dll) timed out (b-tree alloc + PySide6-GUI tracebacks), then
  execute_python timed out. Projectile child saw srv7 unavailable/timeout, no client.dll
  on disk (G:\ida has only srv7/server_nodebug/vtest). Nav child started with srv7 current,
  ended unavailable/timeout after heavy scans; one open_database = OPEN_FAIL. Damage child:
  close_database = {closed:true}, then unknown database instance. Result: client.dll was
  not openable in this pass; srv7 died mid-pass. Order + projectile = zero fresh IDA
  results; nav = partial fresh; damage = fresh negative (rdata, not code).

Skills used: rev-idapython, reverse-engineering (children loaded natively; lead synthesis only).

## 1. (a) ORDER FLUSH - [BLOCKED: NO_FRESH_IDA_RESULT]

Fresh status: no fresh VERIFIED. Only fresh tool-results: reference() alive,
list_databases, failed open_database/execute_python. All below = INFERRED-prior
from live_mechanisms.md S1 / contracts_coverage.md Se (instance 19875331ec99).

### INFERRED-prior (was VERIFIED on 19875331ec99)

- Enqueue sub_181C191E0 (0x181C191E0-0x181C1A6A7, RVA 0x1C191E0, 1359 insns / 1132 lines):
  variadic 9 logical args, __int64 (a1, u32, u32, i64*, ...) to va_arg v172/174/176/177/179.
- Queue on r14=a1=v5: count dword +2464 (0x9A0), mov edi,[r14+9A0h] idx1038;
  entries base +2472 (0x9A8), add r8,[r14+9A8h] + shl r8,6 idx1042-44, stride 64 B (0x40);
  dec [r14+9A0h] + lea rcx,[r14+9A0h] + call sub_181BE47B0 idx1126-29.
- Append sub_181BE47B0 (CUtlVector grow, shl 6, UtlVectorMemory_Alloc), sole code caller
  0x181C1A2CD inside 191E0. Dedup type sets {1,2,4,28,39} = MOVE_TO_POSITION=1,
  MOVE_TO_TARGET=2, ATTACK_TARGET=4, MOVE_TO_DIRECTION=28, MOVE_RELATIVE=39.
- Veto global qword_1863E30A0 (NOT ...A8; gameplay_core_full.md D1 resolved for 6989):
  (*(vtbl+1832))(obj) to (*(vtbl+1840))(obj,orderType,...) 9 args, return 0 on false.
  +1832/+1840 units = bytes (LL suffix), base class unnamed.
- a1 local player: v124 = sub_1817C7930(0), return qword_1863ABF70[a1], so
  O = qword_1863ABF70[0] (VA 0x1863ABF70, index = player id).
- Handle resolver sub_18161CC20(obj): *(a1+232) to chunk table qword_186026790,
  shr 9 / and 0x1FF, stride 112, check v3[4]==handle.
- V8 entry sub_181FF9530 (344 lines): reads OrderType/TargetIndex/Position/AbilityIndex/
  OrderIssuer/UnitIndex/Queue/QueueBehavior/ShowEffects, tail-calls 191E0 all 9 args
  (at 0x181FF9C60). TargetIndex default 0xFFFFFFFF (7 = tree path via sub_181C79E30);
  Position via sub_18341D680 to Vector*; Unit via sub_18198DED0 gated *(v87+1488)!=3 to 0;
  Queue 0 default / 2 if true, override by QueueBehavior; ShowEffects default true.
  About 109 code-callers (UI/AI/V8/panorama), a1 caller-dependent. No serialization inside.
- Independent reader sub_181C01D30(a1,a2): scan count/base stride 64, key *(entry+40)==a2.
- Flusher sub_181C2D570 (0x181C2D570, 113 lines): guard *(a1+2464)!=0; rate-limit
  Plat_FloatTime() vs *(a1+2372), 1.0/fmaxf(*(qword_1863FECE8+88),10.0); seq max
  *(entry+40) to *(a1+2496); last_order_latency from *(a1+2376)*1000.0;
  loop sub_181758BF0(entry, pb) into CDOTAClientMsg_ExecuteOrders_t
  (lea vftable at 0x181C2D6E9/702); send (*(v3+312))(v3,msg,0) at 0x181C2D78B
  (call [rax+138h]); marker (*(v3+328))(v3, C_DOTAPlayerController sendUnitOrders,0)
  at 0x181C2D7A1; wrap CNetMessagePB(350,CDOTAClientMsg_ExecuteOrders,14,0,1)
  (at 0x181C2D7A7/7B8); dtor sub_18096D0F0 at 0x181C2D7C4. Netchan
  v2=(*(qword_1867FAE88+184))() to v3=(*(v2+336))(v2,*(a1+1716)), +1716 = net owner.
- Caller sub_181C1B0D0 (0x181C1B0D0-0x181C1B4C3): sole code-caller of drainer
  (code_refs_to_ea(0x181C2D570) = 0x181c1b4be), calls it at end; no code-callers itself,
  5 OFFSET xrefs (vtable slots 0x184ABF048, 0x1857AF838/8A0/8B0, 0x186A1A1D0):
  virtual Update-style, same a1. Thread INFERRED = game main/client (virtual slot +
  no TLS/locks, queue + chunk table touched unlocked); no TLS-id proof.
- Direct write to queue without flush (INFERRED): CUtlVector growth, dedup/compaction via
  memcpy, risk FM-A3 (orders accumulate, no in-game effect, possible late burst).

### UNRESOLVED (a) - E1/E2/E3 remain

- U-a1 clear-writer: no *(a1+2464)=0 in 2D570. Candidates: sub_181C2EA20 path,
  server ack, B0D0 tail. Substitute: monotonic +2496 + rate marks +2368/+2372.
- U-a2 class of a1 (owner of +1716/+2320/+2464): name/RTTI unlifted; veto class unnamed;
  qword_1863E30A0 written from 6x sub_181A (init/shutdown).
- U-a3 C++ types of 9 args (target/ability/issuer/unit: entindex vs CBaseHandle vs
  CBaseEntity*): need sub_18198DED0 / sub_1817C7930 / sub_18341D680 / sub_181C79E30 sigs +
  entry reg-log. Queue 0/1/2 mapping and ShowEffects default mismatch (types.hpp false
  vs VScript 1) open; direction-only orders (28/30/34) + int_param expressibility open.
- E3 thread: fail-closed = INFERRED only.
- NEEDS-CHANGE carried: gameplay_core_full D1 (keep A0, annotate), D4 (byte units +
  base class), D5 (191E0 alone = append-only), D3 (field 1 vs order_type=2,units=3,seq=8,flags=9).
- Experiments: W1 HW write-WP O+2464 (4 B) + O+2472 (8 B); B1 exec-BP 0x181C1A2CD
  (rcx=O+2464, rdx=order ptr); B2 exec-BP 0x181C2D78B (require count over 0) + 0x181C2D7A1;
  B3 exec-BP 0x181C1B4BE (check a1==O); T1 thread-id/stack on B2/B3 vs frame thread;
  R1 reg-log entry, C1 vtable-hunt + XrefsTo(0x1863E30A0), S1 seq/clear invariant.
  Gate P3: live emission forbidden until E1+E2 pass; direct CLC-350 bypass forbidden
  (loses seq/latency/validation).

## 2. (b) DAMAGE PIPELINE - postulated VAs refuted; poll surface from repo statics

### VERIFIED-fresh (this pass, 74a7be2da231)

- Image base 0x180000000 (get_imagebase).
- 0x183d3b8f0 is NOT a function: it is .rdata string ApplyDamage
  (get_func=None, get_name=aApplydamage, db ApplyDamage,0, perm-4 segment
  0x182f897b0-0x184a55000). True ApplyDamage body + callers UNRESOLVED; honest next:
  xrefs.to_item(0x183d3b8f0) to binding table (style gameplay_core_full S1.1) to
  code_refs_to bound function.
- 0x182ff3746 is NOT a function: byte 0x65 mid string garbage
  (get_func=None, byte_182FF3746, db 65h, context ed + Set MaxRagdoll Count).
  True TakeDamage body UNRESOLVED (get_name_ea TakeDamage + VScript-binding scan live).
- Caveat: checked on srv7 copy (5-byte PE-header diff, same TimeDateStamp, INFERRED same
  build); .rdata string addresses practically stable, strict transfer to server.dll = INFERRED.
- Poll-field name presence VERIFIED in repo (offsets NOT baked, runtime SchemaSystem_001
  resolve only): DataTeamPlayer_t.hpp:23,44,70,71; C_DOTA_BaseNPC.hpp:55,99-100,160,176-177;
  C_BaseEntity.hpp:25,26,28,60,103; PlayerResourcePlayerTeamData_t.hpp:20-26,29.
- Game-event schema VERIFIED in repo: game_events.gen.hpp:238 (EntityHurt=0xcdbbf3c6),
  :934-938 (damage/float, damagebits, entindex_killed/attacker/inflictor), :206,882-900
  (dota_combatlog + 17 keys), kill-credit events (:58,200,202,214).
- Infra lesson: full-text/full-Names scans kill the single-threaded idat worker (2 heavy scans
  to timeout cascade); on srv7 only point indexed queries (get_name_ea, to_item, single
  get_func+decompile). Client DB absent from G:\ida; Steam client.dll path not found.

### INFERRED-prior / INFERRED (client path, not fresh)

- Client damage path exists at least as (a) game events entity_hurt/dota_combatlog (schema
  VERIFIED, live delivery to host unchecked) and (b) CDOTAUserMsg 471/472/518/519/622 client
  Dispatch + AddLinearProjectile (prior VERIFIED other team). Fresh status: UNRESOLVED/INFERRED-prior.
- I1: ApplyDamage string = VScript global ApplyDamage({victim,attacker,damage,...}); real
  executor is a server gameplay function (ability/item/DoT callers). Needs xref.
- I3: CDOTA_Buff / C_DOTA_ModifierManager barrier fields supplement, not rechecked.

### Read-only poll candidates for OnEntityHurt/OnEntityKilled (NO hooks)

- Hurt-detect: C_BaseEntity::m_iHealth + m_iMaxHealth, per-tick diff; non-monotonic.
- Attribution ctx: C_DOTA_BaseNPC::m_flMana, m_flPhysicalArmorValue, m_iDamageMin/Max,
  m_flHealthRegen/m_flManaRegen; context, not trigger.
- Kill-detect: C_BaseEntity::m_lifeState (is_alive: lifeState==0 and HP over 0);
  front 0 to nonzero, recheck with HP.
- Kill credit (heroes): PlayerResourcePlayerTeamData_t::m_iKills/m_iAssists/m_iDeaths/
  m_iStreak/m_iLevel/m_iRespawnSeconds/m_hSelectedHero; monotonic per match
  (except RespawnSeconds countdown); tick-diff = event.
- Aggregated dmg: DataTeamPlayer_t::m_flHeroDamage/m_flTowerDamage, m_iHeroKillGold,
  m_iLastHitCount; monotonic; diff = window damage/lasthits.
- Event path: entity_hurt{damage:float,damagebits,entindex_attacker/killed/inflictor},
  dota_combatlog{value,type,timestamp...} (no entindex, names only),
  dota_player_kill/killed, last_hit{EntKilled,HeroKill,TowerKill,FirstBlood},
  dota_team_kill_credit, dota_tower/barracks/roshan_kill{gold,pos}; on game-event arrival.
- Team: C_BaseEntity::m_iTeamNum, static per match.
- Caution: entity handles/entindexes recycle (serial changes), projectile handle_id needs a
  generation counter (live_mechanisms.md S6); prefer monotonic counters (m_iKills,
  m_flHeroDamage, m_iLastHitCount) as hook-free triggers.

### UNRESOLVED (b) + experiments

- U1 bodies+callers: live srv7 worker to xrefs.to_item(0x183d3b8f0) to table funcs to
  decompile + get_callers (ability/item/DoT classification); exec-BP on bound func in
  private lobby (fireball to stack).
- U2 client path: open client.dll to to_item on entity_hurt/dota_combatlog strings to
  consumer (HUD/combat-log panel?); UM-table 0x183EE4560 scan for Damage ids; VScript
  OnEntityHurt/OnTakeDamage strings to binding tables.
- U3 kill attribution: HP-diff vs m_iKills-diff vs entity_hurt stream in bot lobby
  (damage w/o last-hit / last-hit / deny).
- U4 combat-log ring buffer: look for C_DOTA_CombatLog-like class/singleton (CombatLog
  string to xrefs) or record absence and build Hurt/Killed on HP+events only.
- U5 offsets: never bake; runtime Schema resolve + fail-closed probe.

## 3. (c) PROJECTILE LIFECYCLE - [BLOCKED: no fresh result; prior contract carried]

Fresh: list_databases = [{srv7, unavailable/timeout}], execute_python timeout,
no client.dll on disk or repo; one explicit-instance attempt failed, static/PE fallback only.
All below = INFERRED-prior from 19875331ec99 (live_mechanisms.md S2/S4,
gameplay_core_full.md S2).

### INFERRED-prior

- Spawn sub_181BED250 = C_DOTA_ProjectileManager::AddLinearProjectile (string
  CL: ... list is full (%d == MAX_PROJECTILES), capacity 1024):
  void __fastcall (manager, params*), non-virtual; sole code-caller sub_181C25DC0
  (XrefsTo at 0x181C2604F iscode, rest unwind); absent from manager vtable 0x184AC54E0 (37+).
- Store m_hProjectiles[1024] at manager+8248 (0x2038) 8-B ptrs
  (v2=a1+8248; while(*v2){...}; *(a1+8*v4+8248)=new); element 0xB0=176 B
  (new(0xB0u)/delete(v9,0xB0u)); size at least 8248+8192=16440 (0x4038); no dedicated count
  (first-free-slot scan INFERRED).
- Element copies (position/velocity semantics INFERRED): +0/+8/+16 list node; +32 (8B),
  +40d, +44 float; +48 (16B via sub_1838D5810) effect [UNRESOLVED]; +64d =
  params+0 = handle/ID (create writes, destroy matches); +68 (12B) + +80 (12B) origins;
  +92 (12B) + +104 (12B) velocities; +100d=+112d=params+44; +116 (8B)=p+48;
  +124/128/132=p+56/60/64; +136B=p+68; +140=p+72; +144d=params+16 (source handle,
  entity-validated via qword_186026790); +148 untouched; +152=-1; +160=0.
  params: +8 effect-name (CBufferString + sub_183A2A0C0 + game/preview fallback),
  +20 RGB (CP15/16), +80/+88 extra-CP array stride 16.
- Destroy sub_181BF1920 via thunk 0x181C3C7C0 (mov edx,[rcx+58h]; mov rcx,[rcx+8]; jmp)
  from Func_impl_no_alloc lambda in UserMsg_DestroyLinearProjectile (0x184AC70E0+0x10):
  scan a1+8248, match *(slot+64)==handle, unlink +0/+8/+16, delete, slot=NULL.
- Second array +56, 1024xptr = tracking projectiles, different struct
  (movespeed+8, location+12, source+24/target+28, flags+52/53/54, expire, from debug-dump
  sub_181C34680, NOT destroy): presence VERIFIED-prior, layout INFERRED, poll-readability UNRESOLVED.
- Dispatch (prior VERIFIED): 471 0x181bf1cd0-9e / 472 0x181bf1ea0-6e / 518 0x181bf27b0-7e /
  519 0x181bf25e0-ae / 571 0x181bf2980-4e; parse sub_180D7xxx, delegate-bind
  sub_181BD9090/91B0/9750/9630/9870, destroy sub_180D8xxx; hook records step 0x38
  base 0x184AC56F8+; UM table 0x183EE4560 stride 0x20 171 entries; carrier svc_UserMessage=72,
  no central switch (registry + per-type Dispatch). Neighbors: 473 DodgeTracking at 0x181BF2070,
  622 UpdateLinearProjectileCPData at 0x181BF2B50.
- Owner = GameSystem singleton qword_1863FEA80 (RVA 0x63FEA80) (registration
  sub_180304810, factory 0x184AB8EE0, qword_1863FF6E0/6F8; RTTI
  R0 AV C_DOTA_ProjectileManager at 0x185F30F90 to COL at 0x18545DA70 to
  vtable at 0x184AC54E0); create chain UserMsg to hook 0x184AC56F0 to lambda 0x184AC70A8 to
  thunk 0x181C3C7B0 (lea rdx,[rcx+10h]; mov rcx,[rcx+8]; jmp sub_181C25DC0) to
  sub_181C25DC0 (INFERRED UserMsg_CreateLinearProjectile) to AddLinearProjectile.
- Vtable 0x184AC54E0: slot0 sub_1804F4950, 1-2/5-20 nullsub, 3-4 sub_181BF7880/181BF8150,
  21 sub_181C179D0 (per-frame-expiry CANDIDATE, unproven), 32 sub_181BF7390.
- Read-only poll shape (UNPROVEN until live check): validate *(mgr)==0x184AC54E0,
  iterate +8248 skip NULL (+64 handle, +68/+80 origin INFERRED, +92/+104 velocity
  INFERRED), +56 tracking skip NULL; cap 1024; creation via normal CDOTAUserMsg channel,
  never hand-crafted 92-B params.

### UNRESOLVED (c) + experiments

- U-b1 params: BP at sub_181BED250 call at 0x181C2604F, dump msg (+80/+88/+96/+104/+112/
  +120/+128 to +148) vs params side-by-side (+64==msg+128?, +144==msg+16?).
- U-b2 expiry: break slot-21 sub_181C179D0 + trace writes to +8248.
- U-poll: 10-min read-only poll vs observed hits (SEH mandatory); divergence over threshold = M3 invalid.
- U-hook-base: scan back from 0x184AC56F8 to first non-0x18, data-xrefs, decompile neighbors.

## 4. (d) NAV QUERY PATH - partial fresh + CONTESTED binding

### VERIFIED-fresh (this pass, 74a7be2da231, server)

- V1 sub_181C2BA60 (0x181C2BA60-0x181C2BB19): mov rcx,cs:qword_18555E1E8;
  mov rdx,rdi; r8=[rax+8] with test r8,r8 + jz fallback (non-null guard);
  rdi=[rax+0x30] or -1 (mov rdi,0FFFFFFFFFFFFFFFFh branch);
  movaps xmm3,xmm7; mov r9,[rax+78h] (rax=[rcx], i.e. S to vf[0x78] = slot 15);
  jmp r9; fallback call sub_180639AE0 + xorps xmm0,cs:xmmword_182FCEA20
  (negation idiom, -MaxCoord, name INFERRED). Stack: float from xmm6
  (incoming xmm2), int64 from [rsp+arg_30].
- V2 arg transport (register fact; roles INFERRED): rcx=S, rdx=ctx+0x30-or--1,
  r8=[rax+8] non-null, xmm3=position, stack float + stack int64.
- V3 E20 sub_1819AE750 to sub_182500340: entity-resolve
  (v4 = *(*qword_184F03790+232) ... if (*(v6+753)!=3) v6=0; return sub_182500340(a1,v6));
  E18 sub_18198F680 generic thunk. Name binding to GetGroundHeight = by-assignment only.
- V4 sub_182500340 per-NPC cache: reads *(a2+3924/3920/3908/3912), record step 12 B (xyz),
  compare *(base+12*i)==x, +4==y, return *(base+12*i+8) as z; miss calls
  sub_181C2BA60(v10,a2,a3,a4,...) (tail cut by output limit, write-back shape INFERRED).
  Offsets 3908/3912/3920/3924 VERIFIED; 3904 (range head) not in window.
- V5 triplet at 0x184CDAC08 entry 0 CONTESTED: {glob=0x18555E1E8, f=0x3,
  name to 0x183E31740 = HostUtils001}. Task claim S=DotaMapUtils001 via this entry
  does NOT hold; DotaMapUtils001 global/table slot UNRESOLVED (string/table scans killed worker).
- V6 infra: began current, ended unavailable/timeout; one open_database = OPEN_FAIL.
  0x183D3A2B0/2C8/2E0/2F8 to decompile None (binding-table DATA, bytes unread).

### INFERRED / INFERRED-prior

- Slot-15 byte shape: (S, i64 ctx_or_-1, void* nonnull, vec3 pos, float z stack, i64 flags stack) to float.
- sub_180639AE0 = g_flConfigMaxCoord getter; +753==3 = entity-class filter; cache =
  xyz ring (capacity/mask +3908).
- Host side (NOT opened this pass, BLOCKED): CDotaMapUtils : CGameAppSystem IDotaMapUtils,
  vtable at host 0x180122CC0 (23 slots), slot 15 = sub_180017A90 (heightfield a1+74 count /
  a1+80 24-B records mesh at +8; samplers sub_1800C8560 bilinear / sub_1800C8750 cell+8;
  flags and 0x8000; else physics raycast down via (*a3)+1272); CNavMesh vtable 0x1843DE258
  (37), ctor sub_182C8BAE0/dtor sub_182C8C8F0, sizeof 0x4C0; TheNavMesh
  qword_185573F30 (RVA 0x5573F30, 265 reads, SetTheNavMesh sub_182C8FA10);
  CNavGameSystem (72 B, at 0x1842E3660) holds mesh at +64 (bootstrap sub_1827F9FC0).

### UNRESOLVED (d) + experiments

- U1 DotaMapUtils001 table slot: walk 0x184CDAC08+i*0x18 (i=0..40, ONE addr per call,
  idat dies on full scans), raw get_bytes(name,32), find true MapUtils global; compare vs 0x18555E1E8.
- U2/U3 host filler + physics: needs host DB (b288e12bc047 unavailable now), BLOCKED.
- U4 TheNavMesh/owner: get_qword(0x185573F30) + vtable check, XrefsTo for writers,
  decompile sub_182B78BE0.
- U5 bindings bytes: get_bytes(0x183D3A2B0,0x60) (data, no decompile).
- U6 safety: null-S/null-r8/hull-off-table to fallback -MaxCoord, NEVER cache as valid;
  read-only-outside-frame + thread-safety unproven.
- U7 exact C++ prototype: BP 0x181C2BA60, log regs/stack on live Script_GetGroundHeight.

## 5. Cheapest + safest read-only experiments (explicit top-3)

1. UM-table oracle read (no hooks, no game needed): single get_qword/get_bytes pass over
   client UM table 0x183EE4560 (stride 0x20, 171 entries) + server base 0x1830E55D0
   neighborhood (471/472) to confirm msg-id to name mapping. Cost: about 10 indexed reads,
   one addr per call. Unblocks (c)/(b-event) naming without touching dispatch.
2. Triplet-table walk for DotaMapUtils001 (server, one addr per call): iterate
   0x184CDAC08+i*0x18, raw name bytes, find true MapUtils global; then
   get_qword(TheNavMesh 0x185573F30) + vtable qword check. Resolves the V5 CONTESTED binding
   and the mesh-instance owner with zero process mutation.
3. Binding-table bytes for V8 order entry + ApplyDamage xref (server, indexed only):
   get_bytes on sub_181FF9530-adjacent registration + xrefs.to_item(0x183d3b8f0)
   (single-ea xref, no full scan) to reach the true ApplyDamage bound function, then one
   get_func+decompile. Converts the two biggest UNRESOLVED (E1 sig context, U1 damage body)
   without scans/BPs.

Next heavier (lead-approved private lobby only): HW write-WP O+2464, exec-BP
0x181C1A2CD/0x181C2D78B/0x181C1B4BE, BP 0x181C2BA60 regs/stack log, HP-diff vs
m_iKills-diff vs entity_hurt reconciliation, 10-min projectile poll vs observed hits.

## 6. Fail-closed rules for the planner

- Live order emission forbidden until E1 (9 args + single owner instance) and E2
  (append to CLC-350 serialize to send to clear in one frame, B2 with count over 0) pass;
  direct CLC-350 bypass forbidden; tl_InWorkerThread must become a hard refusal;
  circuit breaker on +2464 baseline + +2496 stall; no Consume-bypass of the veto hook.
- Projectile feed: M3 read-poll first (validate *(mgr)==0x184AC54E0, 1024 cap, SEH, TTL +
  generation on handle_id); M2 post-decode hook only after E4/E5; M1 wire decoder excluded
  (no field types).
- Ground height: never call slot 15 until U1/U7 resolve exact prototype + owner; treat
  -MaxCoord as failure sentinel, never cache; CNavMesh::Load (slot 11) never hot-path.
- Damage: build Hurt/Killed on HP-diff + monotonic counters + game events only; no baked
  offsets (Schema runtime resolve); dota_combatlog names are not attribution.


---

## Re-anchor build 11305768 (2026-12-04, IDA headless worker, instance b2dbd868384)

Byte-level re-verification of the order-queue/flusher anchors against
client.dll 115 MB (game/dota/bin/win64), SourceRevision 11305768, VersionDate Dec 03 2026.
Existing `probe_patterns.hpp` signatures match UNCHANGED — no pattern edits needed.

- OrderQueueCount `41 8B BE ?? ?? ?? ?? 83 EF 01 0F 88 30 01 00 00`: tail unique (1 hit) at 0x181C1A188 `sub edi,1`; head `mov edi,[r14+9A0h]` at 0x181C1A181 (+0x9A0 intact).
- OrderQueueAppend `41 FF 8E ?? ?? ?? ?? ...`: `dec dword ptr [r14+9A0h]` at 0x181C1A2BA (+0x9A0 intact).
- OrderQueueEntries `... 49 03 9E A8 09 00 00`: unique (1 hit) at 0x181C1A223 `add rbx,[r14+9A8h]` (+0x9A8 intact, stride 0x40 confirmed in flusher loop `lea rdx,[rdx+40h]`).
- Flusher prologue `push rdi; sub rsp,90h` at 0x181C2D570 (same RVA as 6989 doc); guard `cmp dword ptr [rcx+9A0h],0` unique at 0x181C2D579; Plat_FloatTime + rate-limit via `qword_1863FECE8`; seq scan `cmp [rdi+9C0h],ecx` / store `mov [rdi+9C0h],ecx`; per-entry `shl rcx,6; add rcx,[rdi+9A8h]; call sub_181758BF0`; send `call qword ptr [rax+138h]` at 0x181C2D78B; marker `SendUnitOrders` + `[rax+148h]`; `CNetMessagePB<350,CDOTAClientMsg_ExecuteOrders,14,0,1>` wrap; caller code-ref at 0x181C1B4BE (same as 6989 doc).
- Function bounds (same IDA session): enqueue 0x181C191E0-0x181C1A6A7, flusher 0x181C2D570-0x181C2D7E2, caller 0x181C1B0D0-0x181C1B4C3 - all identical to the 6989 document. The code did not move between builds; only the game revision number changed.
- Conclusion: queue/flusher layout (+0x9A0/+0x9A8/+0x9C0, stride 0x40) unchanged between the documented build and 11305768; only ASLR-agnostic RVAs were re-confirmed, none moved.

