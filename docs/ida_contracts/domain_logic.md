# Dota domain logic - dumper/codegen map (read-only analysis)

Source of truth: this checkout (2026-11-21) plus the vendored dump artifacts. This agent did NOT
call IDA; every engine-side claim either cites a repo file/line or is marked INFERRED/UNRESOLVED.
See `docs/ida_contracts/schema_abi.md` for schema ABI facts and `docs/ida_contracts/netprops.md`
for the flattened-serializer pipeline; this file does not restate either.

Status model (same as the sibling contracts):

- **VERIFIED** - directly observable in repo source or generated artifacts (`file:line`).
- **INFERRED** - follows from engine naming/patterns or from decompiler-era code, not confirmed live.
- **UNRESOLVED** - no evidence in this checkout; the required experiment is listed in section 14.

Priority model:

- **P0** - domain data that a live acting plugin needs, and that is currently fabricated, mock-only,
  or silently absent. Building gameplay on top of it produces wrong decisions, not just missing ones.
- **P1** - high-value data that the dump already contains; only the ABI/codegen surface is missing.
- **P2** - situational data (HUD reading, static bake, prediction fidelity), lower blast radius.

## 0. Scope

Answer three questions per domain: what can the SDK read today, what is missing that matters, and
where must that data come from (schema / VPK / network serializer / engine pattern / game event).
The output is a ranked target list for the dumper and the code generators, not an SDK redesign.

## 1. Data paths available to domain code

| Path | What it yields | Consumer today | Drift risk |
|---|---|---|---|
| Runtime schema (`SchemaSystem_001` hash -> offset) | class field values by `class+field` name | `sdk/include/dota/schema_proxy.hpp`, generated `FieldId` | rename/removal -> silent `-1` (see 2.1) |
| Vendored dump headers | 4,480 client + 7,654 server class layouts with `FIELD` macros that resolve through schema | `host/src/schema_bridge.cpp` includes `internal-sdk/client/structs/*` | same as above |
| VPK KeyValues (`scripts/npc/*.txt`) | hero/ability/item/unit game database, talents, facets, AbilityValues | `sdk/include/dota/generated/game_database.gen.hpp`, `ability_specials.gen.hpp`, `items.gen.hpp` | key names stable, values change every patch |
| `resource/game.gameevents` | event ids + key names/types | `game_events.gen.hpp`, `game_event_payloads.gen.hpp` | structure stable, key sets drift |
| Protobuf field tables (dump `_protobuf`) | 1,822 message field maps incl. 157 `CDOTAUserMsg_*` | `protobuf_fields.gen.hpp` (constants only) | low |
| Net message id enums (schema) | `EDotaUserMessages` (170), `SVC_Messages`, `NET_Messages`, `CLC_Messages` | `schema_enums_server.gen.hpp` (not aliased into `dota::Enum`) | low |
| Flattened serializers (networksystem) | per-class wire field set/bit counts/priority | none - see `netprops.md` | high, per build |
| PE patterns + GameEntitySystem walk | live entity identities -> handles | `ScanLiveEntityChunksLocked` | high, per build |
| Host runtime cache | `UnitBundle`, `g_Runtime.*` snapshots | all `Entity_*`/`NPC_*`/`World_*` ABI | n/a |
| Mock (`g_Mock`) | scripted units/projectiles/camps/panels | unit tests, `mock_world.inl` | n/a |

Measured surface (VERIFIED by counting the generated headers):

| Artifact | Count |
|---|---|
| Dump: classes / enums / fields | 16,566 / 875 / 44,635 (`third_party/internal-sdk/_schema_manifest.hpp:17-20`) |
| Dump per module: client / server / networksystem / navsystem / vphysics2 | 8,173 / 7,653 / 1 / 0 / 9 classes (`_schema_manifest.hpp:50,79,100-101,122`) |
| Typed schema registry | 14,067 `FieldId`, 432 `FieldArrayId`, 1,977 blob overlays, 923 string fields |
| Domain ids | 132 `HeroId`, 788 `ItemId`, 3,702 `AbilityId`, 3,895 `BuffId`, 4,407 `SpecialKey`, 339 `FacetId`, 111 `UnitClassId` |
| VPK ability-special rows / game events | 10,210 / 521 |
| ABI entries in `DOTA_SDK_API_TABLE` | 506 (`sdk/include/dota/detail/bridge_def.hpp`) |

## 2. Cross-cutting facts that constrain every domain

### 2.1 Offset resolution fails silently

`third_party/internal-sdk/schema_runtime.hpp:80-144` resolves `class+field -> offset` once and returns
`-1` on failure; the `FIELD` accessor (`:158-172`) then returns a zeroed static. A renamed field or a
class that moved modules therefore reads `0/false` with no error, and `dota::schema::FieldId` compile
checks cannot catch it because the registry is a flat **field-name** table (14,067 names), not a
`class x field` matrix (`sdk/include/dota/field_traits.hpp:31-40`).

Consequence: every P1+ read needs a startup contract probe (resolve the field set the plugin relies on;
refuse to arm the plugin when below threshold). Target CG-1 in section 10.

### 2.2 Handles are not pointers

Wire `CHandle` is 4 bytes (index:15 | serial:17); the SDK `Handle` is 8 bytes. All reads must go
through `detail::ReadSchemaFieldByChain` (`sdk/include/dota/schema_proxy.hpp:20-48`), and writes
through `WriteSchemaFieldByChain` (`:62-73`). A raw `sizeof(T)` copy of a handle field silently drops
the serial. VERIFIED by construction and by the explicit note at `sdk/include/dota/core_objects.hpp:19-21`.

### 2.3 Live vs mock is a runtime branch, not a build mode

`host/src/schema_bridge.cpp:2538-2541, 2888-2890, 6630-6633` and `detail/mock_world.inl` mean many
ABI entries are exercised only by `g_Mock` in tests. Green tests are therefore not evidence of a live
data path; each P0 below needs an explicit in-lobby check.

### 2.4 The live entity scan is a fixed-class whitelist

`ScanLiveEntityChunksLocked` (`host/src/schema_bridge.cpp:3593-3730`) walks 64 chunks x 512 identities
(`:3617-3628`) and routes each entity by **ancestor-name hash** against a hardcoded list of 14 class
names (`:3600-3613`). Anything not matching is only present in `all_live_entities` (`:3639`) and has
no kind, no position bundle, and no team. This is the single largest source of "missing" domain data
and is addressed by P0-3 / CG-2.

### 2.5 Entity-system layout is pattern-dependent

`patterns::client::EntityChunkTableDisp`, `EntityIdentityStride`, `EntityIdentityHandleDisp`
(`source2-dump/patterns.json`, emitted into `third_party/internal-sdk/_patterns.hpp:199-210`) are
byte patterns; the identity stride/handle displacement change with engine layout updates. Schema
resolution does not. Stability differs by source - see section 11.

### 2.6 Acting on the game is not implemented

- `Order_Submit` (`host/src/schema_bridge.cpp:6581-6634`) runs intercept hooks and, in mock mode,
  records the order; it never sends anything to the engine. All order paths (`Orders_SubmitTagged`
  at `:8028`, `Net_IssueStructuredOrder` at `detail/omni_pillars.inl:317-336`) funnel into it.
- `Engine_ExecuteCommand` (`:4969`) is an empty function.
- `Net_SendPacket`, `Net_SpoofRecvPacket`, `Net_RequestGC` (`detail/omni_pillars.inl:281-315`) are
  no-ops; `Net_GetCurrentUserCmd` (`:338-340`) returns a host-owned placeholder struct.
- `Order_SetHumanizerMode` (`:6636`) is empty.

VERIFIED. This is P0-1: today the SDK can (partially) observe but cannot act.

## 3. D1 - Entity system

### Available (VERIFIED)

| Surface | Evidence |
|---|---|
| 8-byte handle value types `CEntity` / `CNPC` / `CHero` / `CItem` / `CAbility` / `CModifier` | `sdk/include/dota/entities.hpp` - `CObject`/`CEntity` :99,:448, `CModifier` :679, `CAbility` :827, `CItem` :1224, `CNPC` :1437, `CHero` :2448 |
| Per-entity snapshot (kind, team, life state, hp/max hp, mana/max mana, regen, armor, mres, move speed, attack range, level, str/agi/intel, unit states, illusion/clone/real-hero, facet, position, yaw, dormant, unit name hash) | filled at `host/src/schema_bridge.cpp:2294-2372`; struct `dota::HeroInfo` in `sdk/include/dota/types.hpp` |
| Player owner id, index<->handle, class name, `IsA`, find-by-class, raw ptr<->handle | ABI `Entity_GetIndex`, `Entity_FromIndex`, `Schema_GetClassName`, `Schema_IsA`, `Schema_FindEntitiesByClass` (`schema_bridge.cpp:5355`), `Schema_ResolveRawPtr`, `Schema_HandleFromRawPtr` |
| Velocity | `C_BaseEntity::m_vecAbsVelocity` read at `schema_bridge.cpp:5947` (prediction path) |
| Unit state bitmask, magic immunity, status-resistance field | `m_nUnitState64`, `m_bMagicImmune`, `m_flStatusResistance` present in `schema_fields.gen.hpp` |
| Live identity walk | 64 chunks x 512 identities, `schema_bridge.cpp:3617-3628` |

### Missing high-value data

| Gap | Why it matters | Evidence of gap |
|---|---|---|
| Dynamic class -> domain-role classification | 14 hardcoded ancestor names; additive units, neutral creeps, shop/twin-gate/watch-tower/lotus-pool, rune spawners, map trees are never routed | `schema_bridge.cpp:3600-3613, 3654-3727` |
| Full class enumeration with counts | only `Schema_FindEntitiesByClass` (caller already knows the class); no "list all kinds present" | `:5355` |
| Collision/bounds (`m_Collision` hull, radius, AABB) | melee/ranged spacing, skill-shot width | `m_Collision` absent from `FieldId`; only `NPC_GetHullRadius` ABI |
| Damage min/max, attack point/backswing, projectile speed, attack speed in the snapshot | last-hit/deny timing, DPS math | snapshot has none of these; `m_iDamageMin/Max`, `m_flAttackPoint`, `m_iAttackSpeed`, `m_iProjectileSpeed` exist in the registry |
| Barrier per damage type | shield tracking (Roshan, Pipe, Barrier) returns 0 | `host/src/detail/omni_pillars.inl:46-54` -> `NPC_GetModifierProperty` handles only 3 functions (`:30-36`) |
| Status resistance | always 0 for the same reason | `omni_pillars.inl:42-44` |
| Visibility/true-sight flags per entity (`m_bProvidesVision`, team vision bitmask) | ward/vision reasoning | `m_bProvidesVision` absent from registry; `HeroInfo.visible_by_teams` is a parameter, not filled at `:2294-2372` |
| Generic designer name for non-NPC entities | item/thinker/rune naming | NPC-only path `:2362-2369`, item/thinker use the identity walker `:3710, 3721` |

### Likely source and stability

- Role/flags/combat stats: **schema** (`client.dll` classes already vendored, e.g.
  `third_party/internal-sdk/client/structs/C_DOTA_BaseNPC.hpp`, `C_BaseEntity.hpp`,
  `C_DOTA_UnitInventory.hpp`). Stable across patches unless the field is renamed; resolution is
  runtime so a rename degrades silently (2.1).
- Identity walk: **PE patterns** (`EntityChunkTableDisp` / `EntityIdentityStride` /
  `EntityIdentityHandleDisp`). Highest drift risk in the whole domain.
- Role table itself: **class names**, which are stable but expand every content patch (new hero /
  new event unit). Generated role table (CG-2) removes the manual maintenance burden.

## 4. D2 - Game rules

### Available (VERIFIED)

| Surface | Evidence |
|---|---|
| Typed facade `dota::CGameRules` (31 members) | `sdk/include/dota/core_objects.hpp:189-295` |
| ABI clock/state (game time, DOTA time, ping, tick, state, mode, daytime, nightstalker night, time of day, paused, frame time, next bounty/power/lotus/wisdom) | `sdk/include/dota/core_objects.hpp:206-252` |
| Live glyph/scan cooldowns and scan charges per team | `schema_bridge.cpp:3361-3401` reads `m_flGlyphCooldowns[15]`, `m_flRadarCooldowns[15]`, charge array; pushed at `:3804-3807` |
| Singleton acquisition by name hash | `GameRules_GetSingleton(SingletonId::...)`, used by `CGameRules::Resolve` (`core_objects.hpp:193-197`) |
| Game rules entity resolution via `C_DOTAGamerulesProxy::m_pGameRules` with `dwGameRules` fallback | `schema_bridge.cpp:3654-3658, 3745-3752` |

### Missing high-value data (all present in the dump class, none surfaced)

`third_party/internal-sdk/client/structs/C_DOTAGamerules.hpp` carries, and the ABI does not expose:

| Field(s) | Domain value |
|---|---|
| `m_BannedHeroes[24]`, `m_SelectedHeroes[24]`, `m_vecNewBannedHeroes`, `m_iCMModePickBanOrder`, `m_iCDModePickBanOrder`, `m_unPickOrder` (per-player, `PlayerResourcePlayerTeamData_t`) | draft/pick-ban reasoning |
| `m_nRadiantSeriesWins`, `m_nDireSeriesWins`, `m_nSeriesType` | series state |
| `m_bGGCalled`, `m_nGGTeam`, `m_flGGEndsAtTime` | surrender/early-end detection |
| `m_iGoodGlyphCharges`, `m_iBadGlyphCharges`, `m_fGoodGlyphCooldown`, `m_fBadGlyphCooldown` | glyph availability (only cooldown is surfaced) |
| `m_iCreepUpgradeState`, `m_iWaves`, `m_flCreepSpawntime`, `m_flNeutralInitialSpawnOffset` | lane state / siege timing |
| `m_iPlayerIDsInControl`, `m_bHeroRespawnEnabled`, `m_bIsRandomingEnabled` | control/ownership edge cases |
| `m_iCustomGameScore[2]`, `m_nCustomGameDifficulty`, custom-game override block | custom games |

Also missing: a single "match snapshot" that pairs game state with team scores and objective timers
(the pieces exist separately in `CGameRules`, `C_DOTATeam`, `C_DOTA_DataNonSpectator`).

### Likely source and stability

Schema only (`C_DOTAGamerules` / `C_DOTAGamerulesProxy` in `client.dll`). Field names are stable
across patches; values semantics (e.g. pick-ban ordering) change with game rules updates. The proxy
indirection (`m_pGameRules`) is an entity-graph lookup, not a pattern, so it is low risk. `dwGameRules`
fallback is pattern-based and therefore patch-fragile.

## 5. D3 - Player resource and teams

### Available (VERIFIED)

| Surface | Evidence |
|---|---|
| `dota::CPlayer` facade, `Players::ById/Local/AllInto` | `sdk/include/dota/player_economy.hpp:42-120` |
| `dota::CPlayerResource` (player count, hero handle, local id, per-player arrays `m_bSwapWillingness`, `m_iszName`, event counters) | `sdk/include/dota/core_objects.hpp:303-375` |
| `dota::CPlayerController` (player id, assigned hero, selected control group, selected units, teleport/channel flags, weather) | `sdk/include/dota/core_objects.hpp:383-468` |
| Per-player economy struct with 17 fields incl. gold split, net worth, LH/DN, KDA, buyback, GPM/XPM | `sdk/include/dota/types.hpp` (`PlayerEconomyAbi`) |
| ABI `Player_GetAllEconomies`, `Player_GetEconomy`, `Player_GetQuickBuy`, `Shop_Get*`, courier state | `host/src/detail/world_economy_trace.inl:94-257` |
| ABI `Player_GetPlayerInfo` (team, name hash, SteamID64, bot/HLTV, `has_identity`) | `world_economy_trace.inl`; live cache built in `ScanLiveEntityChunksLocked` from `CBasePlayerController` (`m_iszPlayerName`, `m_steamID`, `m_bIsHLTV`) + `C_DOTA_PlayerResource::m_vecPlayerData` (`PlayerResourcePlayerData_t`: `m_iPlayerSteamID`, `m_iPlayerTeam`, `m_bIsBot`). `userid` has no verified source (`-1`); no identity record -> `has_identity=false` |
| Live per-player fill from `C_DOTA_PlayerResource::m_vecPlayerTeamData` (element size from `PlayerResourcePlayerTeamData_t`) | `host/src/schema_bridge.cpp:3813-3841` |

### Missing / broken high-value data

| Gap | Evidence | Impact |
|---|---|---|
| **Economy fields are never populated live.** `ReadPlayerTeamDataElemSEH` fills only hero, kills, deaths, assists, buyback cost/cooldown, team | `schema_bridge.cpp:3569-3591` + `:3833-3836` | `Shop_CanPurchase` returns false whenever `total_gold` is needed (`world_economy_trace.inl:158`) because nothing ever writes `total_gold` (no writer in `host/src`). Gold/net worth/LH/DN/GPM/XPM in `CPlayer` read 0 live |
| `DataTeamPlayer_t` (~100 fields: reliable/unreliable gold, total earned gold/XP, net worth, last hits/denies/streaks, hero/tower damage, wards placed/killed, camps stacked, smoke use, neutral tokens, madstones, steam id, camera target, per-type damage taken/dealt) is never read | dump header `third_party/internal-sdk/client/structs/DataTeamPlayer_t.hpp`; no reference in `host/src` | all scoreboard/economy features are mock-only |
| Team state `C_DOTATeam` (`m_iHeroKills`, `m_iTowerKills`, `m_iBarracksKills`, `m_szTag`, `m_unTournamentTeamID`, logos, healthbar colour, `m_bTeamCanSeeExactRoshanTimer`) is never resolved | dump header `structs/C_DOTATeam.hpp`; documented absence in `sdk/include/dota/match_objects.hpp:16-20` | team score/tower/barracks counters are derived by summing player KDA or reported as 0 |
| Player colours, selected hero id/facet per player, `m_unPickOrder`, `m_iTeamSlot`, `m_bAFK`, `m_iRespawnSeconds`, `m_iStreak`, `m_flTeamFightParticipation` unused | `PlayerResourcePlayerTeamData_t.hpp` | scoreboard HUD replication missing |
| Per-player / per-team courier vectors (`m_hTeamCouriers`, `m_hPlayerCouriers`) unused | `C_DOTA_PlayerResource.hpp` | courier ownership must be inferred from the entity scan |
| Quick buy live path empty (only copied from mock) | `schema_bridge.cpp:2892`; `quick_buy` has no live writer | `Player_GetQuickBuy` returns 0 items live |
| Neutral item tier info, neutral stash, consumed neutrals | `C_DOTA_DataNonSpectator::m_vecNeutralItemsTierInfo`, `m_vecNeutralStashItems`, `m_vecNeutralItemsConsumed` | neutral item timing/decisions |

### Likely source and stability

All of the above is **schema** (`client.dll`): `C_DOTA_PlayerResource`, `DataTeamPlayer_t`,
`PlayerResourcePlayerTeamData_t`, `C_DOTATeam`, `C_DOTA_DataNonSpectator`. The classes are already
vendored; the missing work is host plumbing (resolve once, per-tick copy) plus ABI surface. Field
names are stable; the embedded-vector walk (`ReadEmbeddedNetworkVarVectorSEH`,
`schema_bridge.cpp:2264`) is the fragile part because it re-derives a CUtlVector header from a
network-var blob.

Note: `C_DOTA_DataNonSpectator` is an entity in the same entity system but is **not** in the scan
whitelist, so it is only reachable via `Schema_FindEntitiesByClass`.

## 6. D4 - Units, heroes, abilities, items, modifiers

### Available (VERIFIED)

| Surface | Evidence |
|---|---|
| `CNPC`/`CHero` typed wrappers, 8-byte handles, no vtable | `sdk/include/dota/entities.hpp:1437,2448` |
| `CAbility` API (level, ready, charges, mana, cd, cast range/point, behavior flags, `Special(SpecialKey, level)`, cast family, `CanCast`, `WillKill`) | `entities.hpp:827-1223` |
| `CItem` API (charges, secondary charges, cost, slot, combine lock, disassemblable) | `entities.hpp:1224-1422` |
| `CModifier` API (name, duration/die/remaining, stacks, debuff, aura/aura owner, ability/caster/parent, schema field reads) | `entities.hpp:679-826` |
| Typed per-hero classes (132 heroes) with `GetAbility<T>()`, `Ultimate()`, talents, facets | `sdk/include/dota/generated/heroes/*.gen.hpp` (132 + umbrella) |
| 190 ability shard headers (919 ability classes), 789 item classes, 3,878 typed modifier structs (3,895 `BuffId`) | `generated/abilities/*`, `generated/items.gen.hpp`, `generated/buffs.gen.hpp` |
| AbilityValues table 10,210 rows with base/talent/scepter/shard pools | `generated/ability_specials.gen.hpp:8-27` |
| 4,407 `SpecialKey`, 339 `FacetId`, 111 `UnitClassId` | `generated/domain_ids.gen.hpp` |
| Live enumeration: abilities from `C_DOTA_BaseNPC::m_vecAbilities`, items from `C_DOTA_UnitInventory::m_hItems`, modifiers from `CDOTA_ModifierManager` | `schema_bridge.cpp:2597-2674, 2676-2690` |
| `AbilitySpec` from VPK with behavior/damage type/cast range/cast point/cooldown/mana/channel/damage/radius | `generated/game_database.gen.hpp` (`AbilitySpec`), sample rows carry real cast points (0.15-0.5) |

### Missing / inconsistent high-value data

| Gap | Evidence | Impact |
|---|---|---|
| `Ability_GetCastPoint` live returns the **override** field only (`m_flOverrideCastPoint`, usually 0) and never falls back to `AbilitySpec::cast_point`, although the DB has the value | `schema_bridge.cpp:6357-6373`; `FillActionInfoFromRawSEH` also writes `out.cast_point = m_flOverrideCastPoint` (`:2400`); DB has 0.15-0.5 values | attack/cast timing, "will my cast land before X" logic breaks for every ability without an override |
| Charge restore time (`m_fAbilityChargeRestoreTimeRemaining`) not exposed | field present in `C_DOTABaseAbility.hpp`; ABI only has current/max charges | charge-based spells cannot be timed |
| Talent-gated ability overrides (`m_nMaxLevelOverride`, `m_nRequiredLevelOverride`, `m_nLevelsBetweenUpgradesOverride`, `m_bGrantedByFacet`, `m_nHeroFacetKey`) not exposed | `C_DOTABaseAbility.hpp` | facet/talent-shifted leveling rules invisible |
| Inventory slot model uses magic index ranges: `s <= 16`, backpack `6..8`, stash `9..14` | `schema_bridge.cpp:2636-2655` | violates the project's "no magic indices" invariant; neutral slot and future layout changes break silently |
| Modifier aggregation is stubbed: `NPC_GetModifierProperty` handles 3 functions, everything else 0 (barrier, status resistance, evasion, spell amp, cooldown reduction, lifesteal...) | `detail/omni_pillars.inl:30-54` | barrier = 0 always; `CTormentor::BarrierAmount()` returns 0 (`world_objects.hpp:399-401`) |
| Modifier list capped at 128 with fixed stack buffers; nested/aura-sourced modifiers are flattened | `schema_bridge.cpp:2677-2681` | deep aura chains under-reported |
| Per-modifier typed schema fields require name-hash reads (no generated per-modifier field sets) | e.g. `m_flDamageAbsorbed` read by hash at `world_objects.hpp:396` | no compile-time guarantee a modifier class still has the field (2.1) |

### Likely source and stability

- Values that change during a match: **schema** (ability/item/modifier entity fields) - stable names,
  silent degradation on rename.
- Static definitions: **VPK** `scripts/npc/{npc_abilities,items,npc_units,heroes/*}.txt` parsed by
  `tools/gen_domain_sdk.py:1965-2035`. Key names are the contract; values drift every patch by design.
- `ability_specials.gen.hpp` is built from the dump `AbilityValues` overlay, not from the entity -
  it is the authoritative per-level source and is patch-regenerated.

## 7. D5 - Projectiles and physics

### Available (VERIFIED)

| Surface | Evidence |
|---|---|
| `dota::prediction::TrackingProjectile` / `LinearProjectile` / `AttackRecord` facades | `sdk/include/dota/prediction.hpp:86,196,417` |
| ABI `Projectiles_GetTracking`, `Projectiles_GetLinear`, `Attacks_GetActive`, `HealthPred_IncomingDamage`, `HealthPred_PredictHP` | impl `host/src/detail/world_economy_trace.inl:262-330` |
| `monitors::LinearProjectileEvent` shape (source, ability, origin, velocity, max_dist/speed, fow_radius, handle id) | `sdk/include/dota/monitors.hpp:56-65` |
| `NPC_PredictPos`, `NPC_GetBonePos` | ABI; velocity source `schema_bridge.cpp:5947` |

### Missing - the whole live stream

`g_Runtime.tracking_projectiles`, `linear_projectiles` and `attacks` are **only** populated from
`g_Mock` (`schema_bridge.cpp:2888-2890`, feeds in `detail/mock_world.inl`). There is no live producer,
so `HealthPred_IncomingDamage` (`world_economy_trace.inl:279+`) always sees zero projectiles and zero
attacks outside tests. Its damage fallbacks (`50.0f` for attacks, `55.0f` for attack projectiles,
`:305,317`) are therefore the only values ever used live.

This is a data-source gap, not a codegen gap: the engine already broadcasts the full stream over the
network and every identifier needed to decode it is already generated in this repo:

| Message | Id | Field map | Status |
|---|---|---|---|
| `CDOTAUserMsg_TE_Projectile` (tracking projectile: source, target, move_speed, is_attack, expire_time, handle, ability, target_projectile_handle) | `DOTA_UM_TE_Projectile = 518` (`schema_enums_server.gen.hpp:5198`) | `protobuf_fields.gen.hpp:1930-1949` | VERIFIED present |
| `CDOTAUserMsg_TE_ProjectileLoc` (same + source_loc) | `519` (`:5199`) | `:1951-1968` | VERIFIED |
| `CDOTAUserMsg_CreateLinearProjectile` (origin, velocity, entindex, handle, acceleration, max_speed, fow_radius, distance, particle_cp_data) | `471` (`:5151`) | `:1234-1247` | VERIFIED |
| `CDOTAUserMsg_DestroyLinearProjectile` | `472` (`:5152`) | `:1296` | VERIFIED |
| `CDOTAUserMsg_UpdateLinearProjectileCPData` | `622` (`:5299`) | `:2037-2041` | VERIFIED |
| carrier: `svc_UserMessage` | `72` (`:8478`) | - | VERIFIED |

What is missing is (a) a receive hook, (b) a protobuf decoder, (c) mapping wire handles/entindex to
`dota::Handle`. `Net_InterceptPacket` exists but is never dispatched (`detail/omni_pillars.inl:281-315`),
and the plugin-side thunk in `sdk/include/dota/net.hpp:45-49` memcpy-casts the raw payload to
`sizeof(ProtoMsg)` - valid only for fixed-layout structs, never for wire protobuf.

Physics is absent end to end: `vphysics2.dll` contributes 9 schema classes and 5 enums
(`_schema_manifest.hpp:122`) and no interface is bound; `GridNav` / `Trace_*` are host heuristics
(section 8.2). Nothing in `sdk/include` exposes a rigid-body, hull, or collision-query API.

## 8. D6 - Map and world

### 8.1 Available (VERIFIED)

| Surface | Evidence |
|---|---|
| `World::` queries: creeps, towers, buildings, couriers, trees, runes, physical items, thinkers, wards, map objectives (by class hash) | `detail/world_economy_trace.inl:21-85` |
| Typed world facades `CTree`, `CRune`, `CPhysicalItem`, `CThinker`, `CWard`, `CLotusPool`, `CWisdomShrine`, `CTormentor`, `CWatcher`, `CTwinGate` | `sdk/include/dota/world_objects.hpp:21-471` |
| Static ward spots (100) | `generated/map_data.gen.hpp:59` |
| Camp discovery (class-name substring `NeutralSpawner`, else 4 hardcoded coordinates), stacking inferred from creep count > 1 in a +/-350 box | `schema_bridge.cpp:4258-4329` |
| Roshan status | entity-name heuristic + HP/pos, `schema_bridge.cpp:4171-4207`, `detail/omni_pillars.inl:217` |
| Teleport tracking, neutral camp list, camp boxes | `monitors.hpp:25-39,86-152`, `Camp_GetBoxes` |
| Next objective timers from game rules clocks | `sdk/include/dota/map_aware.hpp:208+`, `match_objects.hpp:226-262` |

### 8.2 Missing high-value data

| Gap | Evidence | Notes |
|---|---|---|
| Static tables for runes / camps / lane waypoints / objectives are **empty** | `generated/map_data.gen.hpp:163-169` (`std::array<...,0>`) | generator contract in `sdk/include/dota/map_data.hpp:5-11`; documented in `docs/plugin-authoring.md:475` (`.vents_c` payload encrypted) |
| Rune spawn points and next spawn time | `C_DOTA_Item_RuneSpawner` / `_Bounty` / `_Powerup` / `_XP` are in the dump with `m_nRuneType`, `m_flLastSpawnTime`, `m_flNextSpawnTime`, but the scan never routes them (`schema_bridge.cpp:3600-3613`) | best live substitute for the empty static table |
| Camp identity/stack truth | `DOTANeutralCampInfo_t { m_hNeutralSpawner, m_nStackCount }` reachable via `C_DOTA_DataNonSpectator::m_vecKnownCampStacks`; unused in `host/src` | replaces box-count guess and hardcoded fallback coordinates |
| Shop positions/type | `C_DOTA_BaseNPC_Shop { m_ShopType, m_vShopFXOrigin }` not routed; `IsInRangeOfShop` ABI must use something else | shop-range logic |
| Roshan truth | `C_DOTA_Unit_Roshan { m_iKillerTeam, m_iLastHealthPercent, m_hRadiantRoshanPit, m_hDireRoshanPit, m_bGoldenRoshan, m_hAttackingHeroes }`; `C_DOTA_RoshanSpawner { m_iKillCount, m_iLastKillerTeam, m_vRoshanAltLocation, m_hRoshan }`; `C_DOTA_DataNonSpectator::m_roshanSpawnInfo` | current status struct is derived from name matching |
| World tree grid | `C_DOTA_DataNonSpectator::m_bWorldTreeState[256]` (uint64 x 256 = 16,384 bits) plus `m_bNPCVisibleState[256]`; unused | INFERRED bitmap of tree-cell state; verify by cutting a tree |
| Static tree entities | `C_DOTA_MapTree : C_DOTA_BinaryObject { m_nBinaryID }`, `C_DotaTree { m_unOccluderID }` exist in the dump; only `C_DOTA_TempTree` is routed | permanent trees are invisible to `CTree` API today |
| Possible ward placements from the game | `C_DOTA_DataNonSpectator::m_vPossibleWardPlacement[100]` (Vector2D[100]) and `m_vPossibleWardRadii[100]` | the 100 static spots come from VPK `ward_locations.txt`; the entity carries the live list |
| Traversability / pathing truth | `GridNav_IsTraversable` only checks a host obstacle list (`schema_bridge.cpp:6693-6702`); `GridNav_BuildPath` returns a 2-point straight line (`:6704-6711`) | no navmesh at all |
| Ground height / LOS / raycast truth | `Trace_GroundHeight` returns the z of the nearest cached unit/tree/rune (`world_economy_trace.inl:794-817`); `Trace_HasLineOfSight` is 2D distance to tree/obstacle circles (`:819-843`); `Trace_RayCastWorld` intersects tree circles + a flat ground plane (`:845-899`) | every path safety, ward spot, and cast check inherits this error |
| Map geometry sources not bound | `navsystem.dll` strings `CNavMesh::GetGroundHeight`, `GetNearestNav`, `PathFind_NavAreaBuildPath` (`docs/ida_findings.md:179-184`); `vphysics2` module | interface name unconfirmed - see `ida_findings.md:183-184` |

### 8.3 Likely source and stability

- Live per-object data (rune spawners, shops, roshan, camps, trees): **schema + entity system**;
  these are ordinary entities, so once the role table exists the data is free (stable names, fragile
  identity layout).
- Static map geometry: **map entity lump inside `maps/dota.vpk`** (encrypted/compressed per
  `plugin-authoring.md:475`, UNRESOLVED) or **navmesh** via navsystem (preferred, but interface
  unconfirmed).
- Ward spots / camp boxes: prefer the client-replicated `C_DOTA_DataNonSpectator` tables over any
  offline bake, because they are what the game itself trusts.

## 9. D7 - UI and network

### 9.1 UI

Available (VERIFIED): `dota::ui` immediate-mode surface (`sdk/include/dota/ui_overlay.hpp`), host
ImGui renderer, `dota::Panel` facade with parent/child/child-count/visible/rect/text
(`sdk/include/dota/engine_io.hpp:344-410`), five HUD panel ids (`HudPanelId`, same file),
minimap bounds and world<->minimap mapping, camera state, world-to-screen.

Missing: the panel tree is **synthetic**. `Panorama_Find` / `Panorama_Child` / `Panorama_ChildAt` /
`Panorama_GetText` all read a host map seeded with five names (`schema_bridge.cpp:3225-3259,
8478-8510`); the mock map is the only other source (`world_economy_trace.inl:780-791`). Consequently:

- no real panel hierarchy, classes, styles, or attributes;
- no HUD ability-slot -> ability mapping (`Gui_LowerHudAbilitySlot` returns a rect only);
- no per-unit HUD elements, cooldown overlays, or tooltip text;
- no chat/scoreboard text extraction (chat arrives only as game events).

Source if needed: `panorama.dll` interfaces `PanoramaUIEngine001`, `PanoramaUIClient001`,
`PanoramaUIEngineInternal`, `PanoramaTextServices001` plus `CUIEngine::RegisterEventHandler` /
`RunScript` / `RunFrame` (`docs/ida_findings.md:157-163`); panel lookup by id is already the ABI
contract, so only the backend has to change. Stability: interface versions are explicit, panel id
strings are UI-layout dependent (change with HUD updates).

### 9.2 Network

Available (VERIFIED shapes, stub behavior):

| Surface | Evidence | State |
|---|---|---|
| Plugin-side `SendToServer` / `InterceptSend` / `InterceptRecv` / `Unintercept` / `RequestGC` | `sdk/include/dota/net.hpp:87-141` | registry works, no dispatch |
| `Net_InterceptPacket` registry with priority + owner tracking | `detail/omni_pillars.inl:285-310` | never invoked by a hook |
| `Net_SendPacket`, `Net_SpoofRecvPacket`, `Net_RequestGC` | `detail/omni_pillars.inl:281-315` | empty / `return false` |
| `Net_GetCurrentUserCmd` | `:338-340` | returns a zeroed host struct, not engine `CUserCmd` |
| `Net_GetChannelStats` | `detail/omni_pillars.inl` | no callable channel source: live returns `valid=false` (zeros), MockWorld returns a deterministic synthetic snapshot (`valid=true`) |
| Message ids | `EDotaUserMessages` (170), `SVC_Messages`, `NET_Messages`, `CLC_Messages` in `schema_enums_server.gen.hpp:1356,3483,5144,7998,8451` | ready to use |
| Protocol field maps | 1,822 message namespaces incl. 157 `CDOTAUserMsg_*` in `protobuf_fields.gen.hpp` | field constants only, no structs and no codec |
| Flattened serializers | `docs/ida_contracts/netprops.md:10-80` | no consumer in `sdk/` or `host/` |
| Game events | 521 ids, typed payload views for the top-40 events (`game_events.gen.hpp`, `game_event_payloads.gen.hpp`) | works via host feed; live feed needs the external bridge (`plugin-authoring.md:476`) |

Concrete defects that follow:

1. `net::InterceptRecv<T>` cannot receive a protobuf message: the thunk casts the payload to `T` and
   requires `size >= sizeof(T)` (`net.hpp:45-49`). Wire data is length-delimited; without a decoder the
   API is only usable with hand-faked structs.
2. No send path means no `CUserCmd` control (buttons, view angles, weapon select) and no order
   injection - see P0-1.
3. `Net_RequestGC` never reaches the GC, so `net::RequestGC` always returns `std::nullopt`
   (`net.hpp:129-141`).

Source for the missing layer: `networksystem.dll` (`NetworkMessagesVersion001`,
`FlattenedSerializersVersion001`, `SerializedEntitiesVersion001`,
`docs/ida_findings.md:102-123`) plus a netchannel hook in `client.dll` / `engine2.dll`
(`dwNetworkGameClient` is already patterned, `patterns.json`). Message decoding must use the
`network_connection.proto` descriptor found in the binary (`netprops.md:34`), not hand-written field
numbers.

## 10. Priority summary

### P0 - required before any live acting plugin is trustworthy

| Id | Gap | Evidence | Blocks |
|---|---|---|---|
| P0-1 | No engine order/command path: `Order_Submit` only hooks + records mock; `Engine_ExecuteCommand` empty | `schema_bridge.cpp:6581-6634, 4969` | every "do something in game" feature (last hit, combo, deny, shop) |
| P0-2 | Projectiles/attacks are mock-only; live wire stream not decoded | `schema_bridge.cpp:2888-2890`; messages exist (7. Missing) | health prediction, evade, orbwalk timing |
| P0-3 | Entity scan is a 14-name whitelist; additive units, neutral creeps, buildings subclasses, rune spawners, shops, map trees unclassified | `schema_bridge.cpp:3600-3613, 3654-3727` | every query that filters by kind/team |
| P0-4 | Economy never populated live (`total_gold`/net worth/LH/GPM unwritten); team scores never read | `schema_bridge.cpp:3569-3591`; `world_economy_trace.inl:158` | buying (`Shop_CanPurchase` fails for every priced item), economy decisions, scoreboard |
| P0-5 | World geometry is heuristic: fake navgrid, straight-line path, nearest-entity ground z, circle-based LOS/raycast | `schema_bridge.cpp:6680-6711`; `world_economy_trace.inl:794-899` | positioning, ward spots, path danger, cast feasibility |

### P1 - data already in the dump; surface it

| Id | Gap | Dump source |
|---|---|---|
| P1-1 | Full per-player stats (gold split, earned gold/XP, net worth, LH/DN, streaks, hero/tower damage, wards, stacks, smokes, madstones, steam id, camera target, per-type damage) | `DataTeamPlayer_t.hpp` |
| P1-2 | Team state (hero/tower/barracks kills, tag, tournament id, exact-roshan visibility) | `C_DOTATeam.hpp` |
| P1-3 | Roshan truth (pits, golden roshan, last HP %, kill count, next spawn) | `C_DOTA_Unit_Roshan.hpp`, `C_DOTA_RoshanSpawner.hpp`, `C_DOTA_DataNonSpectator::m_roshanSpawnInfo` |
| P1-4 | Rune spawners, shops, neutral spawners as first-class entities | `C_DOTA_Item_RuneSpawner*.hpp`, `C_DOTA_BaseNPC_Shop.hpp`, `C_DOTA_NeutralSpawner.hpp` |
| P1-5 | Map tables from `C_DOTA_DataNonSpectator` (100 possible ward placements + radii, known camp stacks, next power rune type/index, tracked teleports, tree-state bitmap) | `C_DOTA_DataNonSpectator.hpp` |
| P1-6 | Combat stats in the unit snapshot (damage min/max, attack point, attack speed, projectile speed, acquisition range) | `schema_fields.gen.hpp`; `C_DOTA_BaseNPC.hpp` |
| P1-7 | Barrier / status resistance / evasion / spell amp aggregation (currently 3 functions, rest 0) | `CDOTA_ModifierManager.hpp` + per-modifier fields |
| P1-8 | Cast point from DB fallback; charge restore time; talent/facet override fields | `game_database.gen.hpp` (`AbilitySpec::cast_point`), `C_DOTABaseAbility.hpp` |
| P1-9 | Typed inventory slots (no magic index ranges) | `C_DOTA_UnitInventory.hpp` |
| P1-10 | Class-scoped field contract (turn silent `-1` into a visible failure) | generated `FieldId` is flat (2.1) |

### P2 - situational

| Id | Gap |
|---|---|
| P2-1 | Real Panorama panel tree (only if HUD reading is a product requirement) |
| P2-2 | Offline static map bake (blocked by the encrypted `.vents_c` lump - `plugin-authoring.md:475`) |
| P2-3 | Neutral item tier / stash / consumed tracking |
| P2-4 | Per-player and per-team couriers, player colours/facets/pick order |
| P2-5 | Live quick-buy list |
| P2-6 | Runtime localization (`Localize_001`) instead of the static VPK table |
| P2-7 | Netprops/MNetwork overlay consumption for prediction and delta reconstruction (`netprops.md`) |

## 11. Concrete dumper targets

Ordered by unblock value. "Verified by" is the experiment that must pass before the target counts as
done; none of them is satisfied by mock tests alone (2.3).

### DT-1 - net receive hook + protobuf decode (unblocks P0-2, P2-7)

- Hook the net channel in `client.dll`/`engine2.dll` (`dwNetworkGameClient` is already patterned), unwrap
  `svc_UserMessage` (id 72), dispatch by `EDotaUserMessages` id, decode with the
  `network_connection.proto` descriptor (`netprops.md:34`), convert `entindex`/wire handles to
  `dota::Handle`, and feed the existing intercept registry + a runtime projectile/attack store.
- Messages: `TE_Projectile` (518), `TE_ProjectileLoc` (519), `CreateLinearProjectile` (471),
  `DestroyLinearProjectile` (472), `UpdateLinearProjectileCPData` (622).
- Verified by: in a local lobby, one ranged right-click produces exactly one `is_attack=true`
  `TE_Projectile` whose `source` resolves to the attacker and `target` to the victim; the ABI
  `Projectiles_GetTracking` count becomes non-zero and drops to zero after impact/expiry; no crash
  across 10 minutes of play.

### DT-2 - class role table + scan rewrite (unblocks P0-3)

- Emit role metadata per dump class (base-chain walk) instead of 14 hardcoded ancestor hashes; route
  `C_DOTA_BaseNPC_Additive`, `C_DOTA_BaseNPC_Creep_Neutral`, every `C_DOTA_BaseNPC_Building`
  subclass, `C_DOTA_Item_Rune*` + `C_DOTA_Item_RuneSpawner*`, `C_DOTA_BaseNPC_Shop`,
  `C_DOTA_NeutralSpawner`, `C_DOTA_MapTree`/`C_DotaTree`, `C_DOTA_Item_Physical`,
  `C_DOTA_TempTree`, `C_DOTA_DataNonSpectator`, `C_DOTATeam`.
- Verified by: in a lobby, unknown-class share of live identities < 1%; Roshan, all shop entities, all rune
  spawners, all neutral spawners appear with positions; `World::Creeps/Towers/Buildings` counts match a
  manual class dump of the same tick.

### DT-3 - order / command execution path (unblocks P0-1)

- No dump data can solve this; it needs IDA work on `client.dll`: locate the local order preparation
  (`CDOTAPlayerController` / `CDOTAPlayer::PrepareOrder`-shaped function) and/or the `CUserCmd` submit
  path used by `CNetworkGameClient`. Use owned-input (`m_iPlayerIDsInControl`) semantics.
- Verified by: a single `MoveToTarget` order moves the local hero; the `OnPrepareUnitOrders` intercept
  can veto it; 3 order kinds (move, attack-target, cast-position) succeed; no desync or kick over
  10 minutes.

### DT-4 - economy + team reader (unblocks P0-4, P1-1, P1-2)

- Resolve `C_DOTA_DataNonSpectator` once (class search), read `m_vecDataTeam`
  (`C_UtlVectorEmbeddedNetworkVar<DataTeamPlayer_t>`), map element -> player id, and fill the full
  `PlayerEconomyAbi` (+ a new stats block). Resolve `C_DOTATeam` per team number for
  `m_iHeroKills/m_iTowerKills/m_iBarracksKills`.
- Verified by: `total_gold == reliable_gold + unreliable_gold`; net worth/LH/DN match the scoreboard
  for all 10 players at two different game times; values are 0 when no match is running.

### DT-5 - world geometry truth (unblocks P0-5)

- Probe `navsystem.dll` for a nav interface (name UNRESOLVED, `ida_findings.md:183-184`), else hook the
  client trace function used by movement/cast checks. Bind ground height, LOS, raycast, and
  traversability to it; keep the current heuristics as a degraded fallback behind a capability flag.
- Verified by: ground z error < 16 units at 100 walkable sample points; LOS agrees with engine behaviour
  on 50 tree/obstacle pairs; a ray at a tree reports `hit` with a fraction consistent with the tree
  radius.

### DT-6 - objective entities (unblocks P1-3, P1-4)

- Roshan: `C_DOTA_Unit_Roshan` (pits, golden, last HP %), `C_DOTA_RoshanSpawner` (kill count, next
  spawn), `C_DOTA_DataNonSpectator::m_roshanSpawnInfo`.
- Rune spawners: `C_DOTA_Item_RuneSpawner*` (`m_nRuneType`, `m_flNextSpawnTime`) -> rune spawn points
  and timers that replace the empty static table.
- Shops: `C_DOTA_BaseNPC_Shop` (`m_ShopType`, position) for `IsInRangeOfShop` and shop selection.
- Verified by: spawner count and positions match a manual entity dump of the map, next-spawn time matches the HUD timer within one tick, shop hit-test agrees with the visible shop range.

### DT-7 - `C_DOTA_DataNonSpectator` map tables (unblocks P1-5, P2-2)

- Read `m_vPossibleWardPlacement[100]` + `m_vPossibleWardRadii[100]`, `m_vecKnownCampStacks`
  (`DOTANeutralCampInfo_t`), `m_nNextPowerRuneType/SpawnIndex`, `m_vecTrackedTeleports`,
  `m_bWorldTreeState[256]`.
- Verified by: 100 ward spots match `ward_locations.txt` within a few units; stacking a camp increments
  `m_nStackCount`; cutting a tree flips exactly one bit in `m_bWorldTreeState` (this is the INFERRED
  step that must be confirmed before relying on the bitmap).

### DT-8 - flattened serializer overlay

Follow `docs/ida_contracts/netprops.md` (entry points, attribute pipeline, `IsEqualSerializer` as the
match oracle). Deliverable: per-class wire field list with bit counts/priority, consumed by prediction
and by any delta-based reasoning. Not required for reading replicated values (schema already covers
those) - it is required for wire-level fidelity.

## 12. Concrete codegen targets

| Id | Output | Consumer | Why |
|---|---|---|---|
| CG-1 | `schema_classes.gen.hpp`: class hash, module, base chain, field list (name hash, type tag, dump size) | `dota::schema`, host probe | turns 2.1's silent `-1` into a codegen/runtime-visible failure; also the per-patch drift diff |
| CG-2 | `domain_roles.gen.hpp`: class -> domain role + typed handles | host scan, `EntityKind` | removes the 14-name whitelist and substring matching (`ci_contains("NeutralSpawner")`) |
| CG-3 | `player_stats.gen.hpp`: `PlayerSnapshot`/team snapshot from `DataTeamPlayer_t` + `PlayerResourcePlayerTeamData_t` + `C_DOTATeam` | new ABI block | one generator keeps ABI struct and dump in lockstep |
| CG-4 | `net_wire.gen.hpp`: `{msg_id, field_no, wire_type, semantic}` from protobuf field maps + `EDotaUserMessages` + flattened serializers | decoder, prediction | replaces `sizeof(ProtoMsg)` casting (`net.hpp:45-49`) with tag-driven decoding |
| CG-5 | `map_static.gen.hpp`: real ward/camp/rune/shop rows baked from DT-6/DT-7 | `dota::World` | keeps `map_data.hpp` contract, removes hardcoded fallback coordinates |
| CG-6 | `inventory_slots.gen.hpp`: typed slot map from `C_DOTA_UnitInventory` | `CInventory`, host bundle | removes `s<=16`, `6..8`, `9..14` magic ranges |
| CG-7 | `combat_stats.gen.hpp` (or extend `HeroInfo`): damage min/max, attack point, attack speed, projectile speed, acquisition range | `HeroInfo`, prediction | last-hit/DPS timing |

Cleanup that this codegen enables (all VERIFIED invariant debt in the host):

- damage fallbacks `50.0f` / `55.0f` (`world_economy_trace.inl:305,317`);
- four hardcoded camp coordinates (`schema_bridge.cpp:4278-4285`);
- inventory slot magic ranges (`:2636-2655`);
- 15-entry team-indexed arrays typed by a literal `15` (`:3361-3401`);
- 18 of 20 `dota::Hash("m_*")` field strings in the host already have typed `FieldId` entries; the other
  two (`m_Inventory`, `m_vecAbilities`) are blob-registered (`schema_blobs.gen.hpp:257,1551`).

## 13. Patch stability

| Source | Mechanism | Drift risk | Detection today | Required detection |
|---|---|---|---|---|
| Schema class/field offsets | runtime hash resolve (`schema_runtime.hpp:80-144`) | field rename/removal -> silent 0 | none | CG-1 probe at plugin arm time |
| Vendored class headers (`internal-sdk/*/structs`) | `FIELD` -> schema at runtime, no baked offsets | follows schema | regenerate per dump | same |
| Entity identity layout | byte patterns (`patterns.json`) | high per engine update | pattern miss -> empty world | identity self-test (resolve local hero from `dwLocalPlayerPawn`) |
| Class ancestry hashes | class names | new subclasses fall into "unknown" | none | CG-2 role table + unknown-share metric |
| VPK KeyValues | key names | values only | regen diff | regen diff (exists) |
| `game.gameevents` | structure | added/renamed keys | regen diff + payload regen | regen diff (exists) |
| Protobuf field maps | tag numbers | low | - | regen diff (proto dump) |
| Flattened serializers | per-build reconstruction | high | none | serializer count/hash self-test (`netprops.md:52-60`) |
| Panorama panel names | UI layout | medium | none | not planned (P2) |
| Map entity lump | engine/map format | medium | none | not planned; prefer live entities |

## 14. Open questions and next experiments

1. **Navsystem interface (UNRESOLVED)** - `ida_findings.md:183-184` explicitly warns not to assume a
   `NavSystem_001` string. Next: dump `navsystem.dll` exports + `CreateInterface` callers, then a live
   `CreateInterface` probe across candidate names.
2. **Map entity lump (UNRESOLVED)** - `.vents_c` payload is documented as encrypted/compressed
   (`plugin-authoring.md:475`). Next: only attempt if DT-6/DT-7 cannot cover a required location;
   otherwise do not invest.
3. **`m_bWorldTreeState` semantics (INFERRED)** - bitmap of tree-cell state. Next: cut one tree, diff
   the 256-word array, correlate the bit/index with `C_DOTA_MapTree` positions.
4. **`C_DOTA_DataNonSpectator` singleton + index mapping (UNRESOLVED)** - how `m_vecDataTeam` order maps
   to `player_id` (team slot vs array index). Next: compare `PlayerResourcePlayerTeamData_t::m_iTeamSlot`
   and `m_hSelectedHero` against `DataTeamPlayer_t::m_hCameraTarget`/`m_iPlayerSteamID`.
5. **Order path (UNRESOLVED)** - needs IDA on `client.dll` (DT-3). This is the only P0 with no
   dump-side shortcut.
6. **Combat-stat completeness (UNRESOLVED)** - `m_Collision`, `m_bProvidesVision`, `m_flAttackRange`
   are absent from the `FieldId` registry while `m_flAttackPoint`, `m_iDamageMin/Max`,
   `m_iAttackSpeed`, `m_iProjectileSpeed` are present. Next: audit with CG-1 (are they under different
   dump names, or genuinely not replicated to the client?).
7. **Serializer struct layout (UNRESOLVED)** - see `netprops.md:60`; needed before any wire-level
   prediction.

## 15. Rules for whoever implements this

1. Never add a new `Hash("m_...")` field read; extend CG-1 and use typed ids (project invariant 2).
2. Never bake an offset. The `FIELD` macro contract is "resolve at runtime by name"; keep it.
3. Do not treat a zero value as "field is zero" until the offset resolved - add the probe (CG-1).
4. Do not claim a live path works because mock tests pass (2.3). Each P0 needs its "Verified by"
   experiment recorded in this file.
5. Do not decode protobuf with `sizeof(struct)`; use tag-driven decoding (CG-4).
6. Do not add more static coordinates to compensate for a missing entity reader; route the entity
   instead (DT-2, DT-6).








