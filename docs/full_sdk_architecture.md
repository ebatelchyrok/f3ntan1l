# Fentanyl Full SDK Architecture — beyond a class dumper

`source2gen` is the **minimum baseline**, not the target. A raw struct dump answers
"what bytes live where", not "what can I do with a hero, item, modifier, order or
projectile on this tick". The target is a full game-semantics SDK with strongly
typed facades, hand-written ergonomic verbs, discoverability, patch resilience,
COFF/no-CRT safety, incremental codegen and exact parity gates.

## Why a dump is insufficient

- Raw layout has no hero/ability/item/modifier/talent/facet/recipe semantics,
  orders, projectiles, teams/players/rules, map/nav, UI/net/scripting.
- Baked `sizeof`/`offsetof` asserts break on every engine patch.
- Dumped headers assume full C++23/CRT, RTTI and unconstrained allocation.
- No front door, units, error model, examples or discoverability.
- Full-tree regeneration has no drift/parity story.

## Layering

```
L0 raw IR        fenv-schema DumpIR: modules/exports/interfaces/classes/fields/
                 enums/rtti/netprops + VPK/Lua/PE patterns/SchemaSystem_001
L1 key registries domain_ids / schema_fields,arrays,blobs,strings / script_surface /
                 netprops(identity+wire, no offsets) / game_events+payloads /
                 loc / engine_interfaces(v2) / map_data / ability_specials /
                 special_kinds / game_database — FNV-keyed, deterministic
L2 typed facades heroes/<Hero>, abilities/<group>, items, buffs, units, enums —
                 Handle wrappers, SpecialKey accessors, ReadField<T>
L3 domain verbs  CEntity/CNPC/CHero/CAbility/CItem/CModifier + World/UnitStream +
                 orders + projectiles + rules/players/teams + damage/combo/threat/
                 targeting/farm/build/play/saves/channel/map_aware/nav + monitors +
                 UI/menu/Panorama + engine_io/services/net/feed
L4 authoring UX  script.hpp front door + cookbook + core-objects + docs + omni/
                 umbrella_parity + Doxygen + just map/find
```

Rules: L1/L2 generated; L3/L4 hand-written; generated files never hand-edited; new
binary surface only through `DOTA_SDK_API_TABLE(X)` + `kCurrentApiVersion` bump; no
syntactic user macros; COFF-safe containers only.

## Semantic coverage

- **Entities/NPC/heroes**: kind/team/health/mana/armor/resists/spells/items/
  modifiers/talents/facets/respawn; `World::*` + `UnitStream` pipelines.
- **Players/teams/rules**: game rules, player resource, controller, match/team/
  player/objective, economy/buyback, team score/kills/gold.
- **Orders**: typed move/attack/cast/train/buy/courier + pre-cast `orders::Gate`
  (cooldown/mana/silence/stun/range) returning `CastReport`; main-thread only.
- **Projectiles/attacks/particles/sounds**: unified active poll + events;
  particles/render; sound feed only.
- **Abilities/items/modifiers/talents/facets**: typed accessors, specials,
  recipes/build cost, talent/facet tables, damage/time-to-kill, combo/save/channel.
- **Map/nav**: real ward spots; runes/camps/waypoints/objectives stay honest-empty
  until `.vents_c` decoder proof; grid path + danger polygons.
- **UI/Panorama/menu/HUD**: retained menu, immediate ImGui, Panorama helpers,
  localization; live DX11/ConVar/vents_c remain explicitly UNVERIFIED.
- **Net/scripting/physics/sound**: netprops as identity+wire registry (never storage
  offsets); VScript carrier only; physics verbs only; sound event feed only;
  interfaces `StatusOnly` until per-slot proof.

## Codegen design

Inputs, in precedence order: live `fenv-ir.json`/`_all-modules.json`; committed
manifest/netprops/globals; VPK/Lua/wrapper; committed generated fallback. Every skip
is counted; FNV collisions are fatal.

Generator contract (COFF-consumable subset): props/pad/bitfield/enum/include/
forward-decl/comment/size/offset only; no `std::format`/iostream; no resolver bodies
in headers. Backends: C++ primary, C/IDA parity later. Per-module/class output with
include-only umbrellas; hash-compare before replace; prune report; manifest hashes.

Gates: exact counts and per-enum matched/renamed/missing/extra; `SKIP` on partial
inputs; FNV recomputation for every member; header-structure check; COFF audit; and a
**verb-coverage gate** — every cookbook recipe maps to a tested API. A facade without
a recipe and test is not coverage.

## Build order (authoring power, not class count)

- **P0** preserve `script.hpp`, `UnitStream`, `CanCast/Result`, units, cookbook;
  build/test/verify/schema/patterns/header-structure green.
- **P1** orders gate, targeting hysteresis, damage instance complement.
- **P2** unified projectile poll, prediction clamp, monitor goldens.
- **P3** map/nav goldens; keep vents_c empty+WARN until decoder proof.
- **P4** generic class/enum emitter only if it serves L3; no class-count parity chase.
- **P5** net/interfaces/globals/vdata last; `StatusOnly`/`SKIP` on unproven rows.

## Stop rules

Engine hash is Murmur2(0xBAADFEED), never FNV. Unverified layout/tail/encoder args
stop the dependent emitter (`SKIP`/`StatusOnly`/comment-only), never guess. Escalate
to `planner-critical` before promoting a row to `Callable` or asserting a new layout.
COFF/TLS/exception drift is blocking.
