# SDK/API gap roadmap — what is missing for full Dota 2 scripting

Date: 2026-11-22. Master `7d1e5f46`. Read-only audit across six agents; nothing
in this file changes code. Source reports: `buck-out/gap_inventory.md`,
`gap_gameplay.md`, `gap_world.md`, `gap_events_ui.md`, `gap_codegen.md`,
`gap_ergonomics.md`. Current surface: **510 bridge entries**, 59 `dota::`
headers, 15 `fn::` headers, 14 067 schema fields, 9 958 special keys, 131 rich
heroes, 12 plugins.

## How to read this

- **P0** — blocks whole script classes; fix first.
- **P1** — high-value single features; each unlocks a script family.
- **P2** — polish/robustness; do after P0/P1.
- Every item names the exact file/table to touch and the gate that guards it.

## P0 — fail-closed gates (nothing else matters until these move)

### P0-1. Order emission E1/E2 (B2 experiment)
Whole PRESENT-actuation column (~25 facades) is emission-unproven. Run the B2
probe (count > 0 at flush call): `buck-out/actuation_next_plan.md` §2.6,
`docs/dota_internals/actuation_paths.md` §1. Promotes `Order_Submit`,
`Net_IssueStructuredOrder`, `Planner_SubmitIntent` and everything above them.

### P0-2. Damage attribution (hurt/killed with attacker/inflictor/damagebits)
ApplyDamage executor UNRESOLVED (VScript trio-pool, zero static refs). Today:
HP-diff + monotonic counters (`m_iKills`, `m_flHeroDamage`, `m_iLastHitCount`) +
`entity_hurt`/`dota_combatlog` streams. `dota_combatlog` names are not
attribution. Needs disassembly work, not a facade.

### P0-3. Projectile M3 store offsets (`+0x2038`, `+0x38`)
Host-ABI observation works (`Projectiles_GetTracking/GetLinear` + TTL/generation
in `host_core.hpp`), but the linear store read was empty and the tracking layout
is only partly decoded (one element: speed@+8, vec3@+12, u16 handles@+18, second
element did not match). Needs a controlled lobby re-read with a projectile in
flight. No consumer on raw offsets meanwhile.

### P0-4. RIP globals have no live gate — CLOSED
`check_patterns.py` proves headers match `patterns.json`, but only the entity
cluster and worker probes are scanned live. Stale `dwEntityList`/`dwViewRender`/
`dwGameRules` passes preflight and fails at runtime. Extend a live single-match
scan to the RIP set (like `check_entity_patterns.py`).

Closed with the surviving toolchain: `check_probe_patterns.py` scans every
Dota-relevant `patterns.json#entries` row (the three RIP globals included) for
an exact unique match and has an offline negative self-test;
`fenv-schema-worker` runs the same three signatures as the `rip_globals` probe
when injected and blocks on drift; `just fenv-schema-self-test` runs the live
scan gate (the worker probe is covered there by a synthetic walker self-test).

## P1 — unlocks a script family each

### P1-1. Incoming minimap pings (read)
Local emit/mock read surface added: `Events_CopyPings` + `feed::RecentPings`,
`Topic::OnPing`, ring fed by `MiniMap_Ping` and `Events_PostPing`
(`kCapIntercept`). Live incoming ally ping capture has no verified dispatcher
(`docs/post-patch-runbook.md`), so the ring stays local until the hook
contract is proven.

### P1-2. Sound query surface
`Events_CopySounds` + `feed::RecentSounds` added for the local ring (in mock
fed by `Sound_Play`); live observed game sounds still have no host producer
(`OnGameSound` remains push-only in live). Needs a verified audio-event hook
for audio cues (smoke, rosh, teleports, item activations).

### P1-3. Ten order facades + smoke + neutral-stash-take — DONE
`MoveToUnit`/`MoveToTarget`, `Taunt`, `CastRune`, `PingAbility`, `Continue`,
`VectorTargetCanceled`, `CastRiverPaint`, `PregameAdjustItemAssignment`,
`MoveRelative`, `CastToggleAlt`, `ConsumeItem` (smoke, order 41) and neutral-
stash-take (order 38, `TakeFromStash`) are all thin `Submit*Order` one-liners
in `sdk/include/dota/entities.hpp`, covered by `orders_issue.gen.hpp`
builders and the `orders` enums. Verified 2026-12 against SAM-34.

### P1-4. Talent picks + arbitrary purchase
`TrainAbility` covers abilities; talent level-ups have no order
(`Hero_TalentIsLearned` is read-only). Purchase is quickbuy-list-only
(`Shop_CanPurchase` + `PurchaseQuickBuy`); no confirmed arbitrary
`PurchaseItem(item_id)` path. `BestNeutralFor` selects but cannot enchant/take.

### P1-5. Sound playback (emit)
`Sound_Play` ABI added (Draw, `kCapDraw`; mock publishes local
`OnGameSound`/ring, outside mock `NoteLiveDrop`). Live engine playback call
stays UNVERIFIED until a hook contract is proven.

### P1-6. Backdoor query
Zero `Backdoor` surface in `sdk/include/dota`. Tower-dive math
(`IsUnderEnemyTower`, `PathDanger`) cannot see the one tower-state bit that
flips it.

### P1-7. Map DB beyond ward spots
`default_ents.vents_c` v2 payload undecodable → rune/camp/waypoint/objective
tables emit empty. Ward z is 0, `kRuneSpawns`/`kCampBoxes`/`kLaneWaypoints`
empty. Needs format work or an alternate VPK/script source.

### P1-8. VPK-absent regen is silently stale
Localization/gameevents/mapdata warn+skip exit 0; gameevents bootstraps from the
old header. `just regen` without Dota looks green on pre-patch tables. Add a
strict mode (`--require-vpk`) or CI assertion.

## P2 — robustness and ergonomics

- **Lua-lib + wrapper inputs unpinned** (`game_database` costs/behaviors/threats,
  `omni_enums` modifier functions). Pin hashes + lower-bound row checks.
- **Sounds/particles/game-modes/recipes/neutral rotation** have module enums but
  no generated tables. They surface only as schema-enum drift.
- **Structured-async ladder missing from docs.** `TaskScope`/`co_await`/`exec`/
  `Defer` exist in headers and `industrial_showcase.cpp` but cookbook §9 teaches
  only `par_for` + `spawn/Join`. Add one recipe each.
- **Two entry headers, no rule** (`script.hpp` vs `omni.hpp`). Document
  `script.hpp` as the human default; normalize plugin includes.
- **No silent-defaults table.** Fallback-0 reads, sentinel caching, stale handles
  are documented across 4+ files. One table: API → silent value → detection.
- **Error types without a story.** `Result`/`Option` exist; docs give one line.
  Add cast-or-skip / ValueOr-chain / timeout patterns.
- **Example ladder without order.** Add header comments, a reading list,
  one tiny `combat` and one tiny `awareness` plugin.
- **Notifications single-banner; images DrawIcon-only; storage numeric-only.**
  Toast stack, `LoadTexture/DrawImage`, named-file enumerate/list/delete.
- **Doxygen ~2 days stale**, regenerates only on manual `just docs`. Stamp with
  `kCurrentApiVersion` + freshness check.

## Suggested execution order

1. P0-1 (B2) — promotes the most rows per experiment.
2. P0-4 (RIP live gate) — cheapest resilience win.
3. P1-3 (order facades) — pure SDK work, no live game needed.
4. P1-1 + P1-2 (pings + sounds query) — small ABI additions, big script value.
5. P1-4, P1-6, P1-5 — actuation depth.
6. P0-2, P0-3 — live-research heavy; run in parallel with 1-5.
7. P1-7, P1-8, P2 — codegen + docs; fold into `just verify`.

## McDota reference (references/McDota-master) — what was adopted

McDota is a Linux internal (13 VMT hooks + 2 inline hard-hooks via subhook,
pattern-scanned addresses, protobuf packet inspection). No script engine of
its own (Lua mentioned, unused). Adopted mapping:

- **Inline/mid hooks → safetyhook**, not subhook. Surveyed subhook
  (Zeex/subhook, C89, ~2 files, DISCONTINUED upstream): it brings nothing
  safetyhook lacks, and subhook's remove/call/reinstall trampoline idiom is
  racy. Deliberately NOT vendored; `//third_party/safetyhook` covers it.
- **VMT/IAT hooks → PolyHook**: VMT — реальный потребитель
  `host/unsafe/unsafe_ops.cpp` (`InstallVmtHook` → `PLH::VTableSwapHook`,
  верб `VmtHook_*`), smoke — `//tests:polyhook_smoke_test` (VTableSwap) и
  `//tests:polyhook_iat_smoke` (own-IAT slot swap). The old PolyHook detour
  smoke test was retired so detours stay unused (safetyhook owns them).
- **HardHooks pattern replicated 1:1** in `tests/hard_hooks.hpp` +
  `//tests:hardhooks_smoke_test`: libhat pattern → exactly-once address →
  safetyhook install/toggle/RAII, with a real trampoline call instead of
  McDota's Remove/Call/Install race. Graduates to `host/src/` when the
  first production consumer lands (GC protobuf interception is the
  candidate: McDota's `Hard_BAsyncSendProto`/`DispatchPacket` equivalent).
- **libhat** (`//third_party/libhat`) already replaced the worker's
  hand-rolled byte loop (`fenv-schema/worker/src/pattern_scan.cpp`).
- **kananlib** (`//third_party/kananlib` + bddisasm + spdlog): string
  anchors, RTTI walk, emulation for future hook-target probes; proven by
  the worker self-test (RTTI exact-match + string-anchor resolve).
- McDota practices NOT adopted (out of scope on purpose): hardcoded VMT
  indices (violates Zero-Hardcode; our `verify` gates do the staleness job
  at build time instead of their runtime Integrity check), paint/panorama
  render hooks, particle hooks (textures/particles excluded), sound hooks.
