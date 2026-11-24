# Dota 2 internals — knowledge base for fenv-schema / fenv-codegen

READ-ONLY research synthesis. Completeness is not claimed. Only claims backed by IDA
tool-results, live PE/VPK evidence or committed contracts are treated as VERIFIED;
everything else is UNVERIFIED. Build under study: `steam.inf` ClientVersion=6989,
ServerVersion=6989, SourceRevision=11264029 (Nov 20 2026), both modules
`source2_dota_rel_2019_win64`.

## 0. SchemaClassInfoData_t — single rule

`P` = address of the slot holding the class-name pointer; `B = P - 8` is the only base
to read. Pre-registration `qword[B] == 0` (canonical), `qword[B+8] == name`.
Read current-layout from `B`:

```
size +0x20, fieldCount +0x24, align +0x28, baseCount +0x29,
pFields +0x30, pBaseClasses +0x38, pTypeScope +0x50, flags +0x60
```

The static view (`name@+0`, `size@+0x18`) is the same address through `P`; it is NOT a
separate per-module layout. Do not add server/client layouts.

Evidence: server `73e5b870d884:R=0x184c7dd38→B (1408/55)`, client
`13b35e032661:R=0x185ccbc08→B (1704/53)`, engine `0x184CD9650/0x185D68C40 (0x70/12)`;
flags `0x243` in both modules; readers `0x18000FC00/0x180029D20` use only `B` offsets.

## 1. Verified subsystem map

### Entity / schema / netprops
- GES `0x67758F0` (alias `0x63C82A8`, vector `+0xBC0`) — build 6989 slots; build 6993 live-verified in `docs/ida_contracts/entity_system.md` §1.1 (`0x6774870` / `0x63C71E8`); chunk table 64 ptrs, 512
  identities/chunk, stride `0x70` (`imul` `0x18050C5D1`), handle `+0x10 & 0x7FFF`
  (`0x18050C5E0`).
- `CEntityIdentity` 0x70/12; `CEntityInstance` 0x30/3 (`m_pEntity@0x10`); `vt[0]`
  returns `CEntityClass*` (hash@0, name@8), not schema metadata.
- FNV-1a `0x811C9DC5`; engine Murmur2A `0xBAADFEED/1540483477`; scope 0x3640;
  `CUtlTSHash` pool 24×256; flattened serializer `fs+0x38`, 32×0x90, field stride 46,
  proxy masks 22/11/0, MNetwork 0–8.
- Dumper action: patterns with `expect` + fail-closed; netprops identity
  `(class_hash, path_hash)` without storage/RVA.

### GameRules / players / teams / economy
- Server gamerules only via `CDOTAGamerulesProxy` 1184/1 (`m_pGameRules+1176`); no
  standalone `CDOTAGamerules` on server.
- Client `C_DOTAGamerules` 65136/241: banned `+692`, selected `+788`, new `+904`,
  matchID `+2392`; buyback fields absent.
- `DataTeamPlayer_t` 4992/98 (gold `+48/+52`, KDA `+168/+172/+176`, customBB `+244`,
  lastBB `+196`); `PR` 61952/124; PR wire 13744/24 (`+1544/+1648`); team rows
  server `+1376`, client `+1704`.
- Buyback = custom override else unknown; cooldown `last+480−now` (480 s wire proof
  absent). Team score/name live in base `C_Team`, walk base chain.
- Per-module identity is mandatory (`CDOTA_*` server vs `C_DOTA_*` client).

### Orders / combat / projectiles
- Client queue `r14+0x9A0/+0x9A8`, stride `shl6`; append `sub_181BE47B0`; veto
  `qword_1863E30A0` (`+0x728/+0x730`); `PrepareUnitOrders→sub_181FF9530` (V8, 9 fields)
  → `sub_181C191E0`.
- Decoded payload `0x50–0x94` → `sub_181BED250`; hook `0x181BF7880`
  (`CGameMessageDelegateHook`). Projectile manager vtable `0x184AC54E0` is
  **VERIFIED live** (build 6989): global `0x63FEA80` → object → vtable match,
  slots 0/3/4/21 as documented; see
  [live_probe_findings.md](live_probe_findings.md). The store offset
  (`+0x2038`) is still unproven.
- Live emission is forbidden until E1–E7 (ABI/this/flush/thread/hook/layout). Use
  read-only observation first; `Net_*` stays no-op until a decoder exists.

> Live-verified status for this build (UM ids, interface registry, MapUtils and
> projectile identity chains) is tracked in
> [live_probe_findings.md](live_probe_findings.md).

### Abilities / items / modifiers / talents / facets
- Server: `CDOTABaseAbility` 1408/55, `CDOTA_Item` 1632/64, `CDOTA_Buff` 6904/39/2.
  Anchors `m_fCooldown 0x4dc`, `m_bInAbilityPhase 0x4d5`, `m_flCastStartTime 0x4f0`,
  charges `0x504/0x508`, overrides `0x510/0x514/0x518`, facet `0x520/0x52c`;
  item charges `0x60c/0x614`; buff `0x28/0x64`.
- `m_iMaxCharges` absent server, present client `0x6e8`; client shift `+0x15C` is stable;
  buff is byte-identical.
- Base chain: ability→`CBaseEntity@0` (0x184a8bbf0), item→ability, buff→field-less
  motion mixins; health/team in `CBaseEntity` 1176/85 (`+0x2d0/+0x2d4/+0x344`).
- vtable RVA claims are refuted (ASCII at base+RVA). Per-module split for
  ability/item; buff unified.

### Map / nav / camps / wards / runes
- `NavSystem001` loader-only (registrar `0x180001330`, factory `0x180009850`,
  `CreateInterface 0x1800C3E00`); `CNavSystem` 13 slots (slot10 `0x180009A20` vs old
  `0x180009A30` — one drift). Custom navlib; no Recast/Detour names.
- `GetGroundHeight 0x180037A70`, `GetNearestNav 0x180038030`,
  `PathFind_NavAreaBuildPath 0x18003D030`; server copies `0x182C94AE0/0x182C96230`.
- Client class strings exist: `C_DOTA_NeutralSpawner/MapTree/DataNonSpectator`,
  `m_vecKnownCampStacks`, `m_vPossibleWardPlacement`, `m_bWorldTreeState`,
  `m_nNextPowerRuneType`, `RuneSpawner` (offsets unverified).

### UI / Panorama / HUD
- `CUIEngine` vtable `0x1805151A0`: slot5 `RunFrame`, slot38 `RegisterEventHandler`,
  slot77 `RunScript` (V8). Bind via `CreateInterface`, not build-specific slots.
- Client: 40 `CDOTA_HUD_*` vtables / 23 classes over `CPanel2D` (820 vtables);
  panel IDs `DotaHud/HudChat/Minimap/scoreboard`; `shop` absent.
- HUD is NOT schema; build a separate RTTI + VPK `panorama/layout/*` collector.
  VGUI is dead (`CLegacyGameUI` only).

### Networking / GC / protobuf
- `INetChannel` is abstract (24 purecall slots); use constructor/steamnetworking, not
  vtable layout. `FlattenedSerializersVersion001` singleton `0x180273BA0` via
  `CreateInterface`.
- Wire IDs from `FileDescriptorProto` in engine2: CLC 20–37, NET 0–4, SVC 40–42.
- `CUserCmd/CUserCmdBase/CUserCmdBaseHost<CDota2UserCmdPB>`; `CUserCmdPB` is the
  decoder entry. GC base 4501 VERIFIED, 7000+ absent.

### VScript / animation / particles / sound / physics
- `VScriptManager010` via `CreateInterface`; `CLuaVM` 64 slots, `lua_State* @+0x08`,
  slot24 `RegisterFunction`; server/client consume the interface.
- Particles `ParticleSystemMgr003` slot17 `CreateParticleCollection`; no CP setter on
  the manager vtable; CP writes are on the effect object (unproven layout).
- Sound/VPhysics only registration; vtables not callable. `CAnimationState` does not
  exist as a class; use `CBaseAnimGraph`/sequence/Nm/ragdoll through schema.

## 2. Backlog

**P0** — freeze `B = P−8` + size/field probes (blocks wrong dumps). Add live probe
`SchemaSystem_001→vtable[13]→hash+0x560→B`, `FlattenedSerializers` and
`FileDescriptorProto` parser; fail closed on drift.

**P1** — class/field/base registry; economy/team pins; order-queue read-only reader
(no emission); buff unified / ability-item split; HUD RTTI+panel-id collector.

**P2** — projectile store layout; `CNavMesh*` instance; `C_Team` base-walk;
`m_bWorldTreeState` diff; V8→`sub_181C191E0` types; sound/UserCmd decoder.

**P3** — per-slot vtable probes (no hardcoded RVA), GC 7000+, `.vents_c`,
facet-effect runtime.

## 3. UNVERIFIED

Serial 17-bit; `GES+0x210/+0xC00`; `CEntityClass` beyond prefix; `+0x2C/+0x2E/+0x40`;
legacy readers; ChangeCallback stride/user-group; per-field serializer; wire SVC41/42
join; stride 104; `m_nStreak/m_iScore`; queue flush/veto class/thread; msg-ID
immediate; projectile store/vtable; `DOTAUrgency/C_DOTA_Order`; health-vs-`m_vecOrigin`;
facet-effect; `OverrideCastPoint==0`; `m_fCooldown` absolute; V8 pure slots;
sound/VPhysics vtables; `CAnimationState`; `shop` panel-id; buildID strings in DLL;
live `fenv-ir.json` (worker not run against the game); committed netprops.gen.hpp.

Verified since (do not re-list as unknown): UM id→name table (171 rows),
`DotaMapUtils001` interface global + owner + vtable + slot-15 address,
projectile manager global + vtable + slots 0/3/4/21, probe signatures 7/7.
Still open from that set: projectile store offset `+0x2038`, ApplyDamage
executor body, MapUtils slot-15 prototype (U7).
