---
name: fentanyl-sdk-engineering
description: >-
  Guides end-to-end engineering workflows in the Fentanyl Dota 2 C++20/23 Dual-Backend SDK.
  Use when adding or extending CoreApiTable ABI functions, implementing host Source 2 bindings
  and mock world support, updating domain code generation in tools/gen_domain_sdk.py, designing
  strongly-typed dota::/fn:: wrappers, or verifying Buck2 builds, headless tests, and COFF .obj purity.
---

# Fentanyl SDK Engineering Runbook

## 1. Adding or Extending a Feature Across the Stack
Always keep all layers synchronized so no feature is ever left as a header-only stub:

1. **Declare ABI in `bridge_def.hpp`:**
   - Add the function to `DOTA_SDK_API_TABLE(X)` in `sdk/include/dota/detail/bridge_def.hpp`.
   - Bump `kCurrentApiVersion` in `sdk/include/dota/detail/abi_autogen.hpp` if signatures or table layout changed.
2. **Implement Both Live Source 2 & Mock World Support in `host/`:**
   - Implement the function in `host_impl` inside `host/src/schema_bridge.cpp`.
   - Read Source 2 fields exclusively via `sdk::schema` (`SchemaSystem_001`) or `_patterns.hpp`/`_globals.hpp` (zero hardcoded RVAs).
   - Provide deterministic mock hooks/state updates when `MockWorld` is active so headless tests exercise the real `CoreApiTable` path.
3. **Expose Strongly-Typed C++20 `dota::` / `fn::` Facades in `sdk/include/`:**
   - Prefer `Distance`, `Duration`, `Damage`, `Mana`, `Health`, `AngleDeg`, `Gold`, `Enum::*`, `fn::Option`, `fn::Result`, `fn::Variant` + `fn::Match`, and `UnitStream<T, Cap>`.
   - Enforce **Zero Syntactic User Macros**: never introduce `FN_TRY`, `FN_LET`, `FN_DEFER`, or similar macro DSLs; use CTAD (`fn::Defer`), native `co_await` on `fn::Option`/`fn::Result`, and pipeable `operator|`.
   - Mark any compatibility string overloads `[[deprecated("Use typed Hash32 enum / domain class")]]`.
   - Ensure RAII unsubscription via `PluginSubscriptionRegistry` for all callbacks/interceptors and cancel owner-scoped jobs on `OnUnload` via `Jobs_CancelByOwner(dota::detail::g_PluginOwnerToken)`.
4. **Update Codegen (when touching domain entities/items/abilities/buffs):**
   - Modify `tools/gen_domain_sdk.py` and regenerate headers:
     `python tools/gen_domain_sdk.py`
5. **Add / Update Headless Tests & Verify Production Gate:**
   - Cover both Direct `.dll` and COFF `.obj` behavior in `tests/fentanyl_sdk_tests.cpp`.
   - Run the verification script:
     `python .agents/skills/fentanyl-sdk-engineering/scripts/verify_sdk_production.py`

## 2. Common MSVC + COFF `.obj` Pitfalls
- **C++20 `operator==` suppression:** Declaring `friend constexpr bool operator==(Distance, float)` suppresses implicit `Distance == Distance` in C++20 unless `constexpr bool operator==(const Distance&) const = default;` is explicitly present.
- **Template local structs with `noexcept`:** Hoist callback holders or template functors to `namespace detail` instead of local structs with complex dependent `noexcept` specifiers to avoid MSVC C2065 errors.
- **COFF Unwind / Exceptions:** Never compile `.obj` targets with exceptions or generate code touching `__CxxFrameHandler4` (including `std::exception_ptr`). Always audit `.obj` symbol/relocation tables after edits.
- **Undeclared `#include` fragments go stale:** Buck2 only invalidates on declared inputs. Files under `host/src/detail/*.inl` are `#include`d by `.cpp` units, so `host/BUCK` must list them (`headers = glob(["include/**/*.hpp"]) + glob(["src/**/*.inl"])`). Symptom of a missing entry: `error LNK2019` for a symbol that visibly exists in the source, with the link action finishing in milliseconds because no recompile ran.
- **Forward declarations inside an anonymous namespace bind to the wrong entity:** declaring `bool Helper();` inside `namespace { ... }` and defining it at namespace scope produces `LNK2019` for `helper::<anonymous namespace>::Helper`. Declare outside the anonymous namespace, or call the already-available dependency directly.

## 3. Parallel Execution, Combat, Awareness & Hot-Reload Workflows

### `fn::par` — Data-Parallel Read-Only Evaluation
- Backed by `CoreApiTable::Jobs_ParallelFor` for parallelizing independent read-only evaluations across entity/candidate slices.
- Keep worker lambdas stateless and CRT-free: no `std::vector`/heap allocations, no exceptions, and no direct `Order_Submit` or UI mutations from worker threads. Write outputs into disjoint pre-allocated slots and issue orders/UI updates on the main tick.

### `fn::exec` — COFF-Pure P2300 Sender/Receiver Pipelines (Zero `std::exception_ptr`)
- Compose asynchronous and main-tick pipelines using pipeable `operator|` over lightweight sender/receiver types with zero `std::exception_ptr`, zero RTTI, and zero `__CxxFrameHandler4` unwind tables (errors flow via `fn::Result` / `fn::Option` / typed completion channels).
- Schedule background work and main-thread continuations through `CoreApiTable::Jobs_EnqueueAsync` and `CoreApiTable::Jobs_EnqueueMainTick`.
- Always bind scheduled work to `dota::detail::g_PluginOwnerToken` (initialized per `.dll`/`.obj` module in `InitCompatHost`) so `OnUnload` cleanly drains/cancels pending callbacks via `Jobs_CancelByOwner(dota::detail::g_PluginOwnerToken)`.

### `dota::combat` — Typed Target & Cast Orchestration
- Combines typed ability/item behavioral mixins (`CAbilityBase`, `CToggleAbility`, `CVectorTargetAbility`, `CAutoCastAbility`), `dota::traits` (`Traits_ClassifyAbility`, `Traits_CalcEffectiveDamage`, `Traits_CalcEffectiveDuration`), `dota::Spatial` AoE solvers, and linear `dota::Task` coroutines over `fn::exec` senders (`co_await` on wait/cast/order senders, one concurrency model).
- Bracket temporary per-frame combat search buffers with `Arena_SaveWatermark()` / `Arena_RestoreWatermark(...)` (for instance via `fn::Defer`) to keep per-tick scratch usage O(1) without leaking arena memory.

### `dota::awareness` — FoW Tracking, Cooldown Estimation & Hero Verification
- Query last-known enemy hero state via `Awareness_GetLastSeen(hero, &last_seen)` populating `LastSeenInfoAbi` (`last_pos`, `last_velocity`, `last_seen_game_time`, `fow_duration`, `max_reach_radius`, `last_hp`, `last_mana`, `is_in_fow`, `is_valid`).
- Estimate cooldowns across Fog of War via `Awareness_GetEstimatedCooldown(ability)` and disambiguate real heroes from illusions/clones via `Awareness_IsConfirmedRealHero(hero)`.
- Render awareness indicators with `Render_DrawIcon(Enum::IconKind::Hero/Ability/Item, ...)` and 2D/3D primitives (`Render_Line2D`, `Render_RectOutline`, `Render_GradientRect`, `Render_Arc2D`, `Render_Polyline2D`, `Render_Polyline3D`).

### `dota::HotState<T>` — Reload-Safe Persistent Plugin State
- Backed by `CoreApiTable::HotState_GetOrCreate(key_hash, size, align, type_tag, &out_existed)` and `HotState_Remove(key_hash)` using compile-time `dota::Hash64` keys so state persists across `.obj` / `.dll` hot-reloads when `(size, align, type_tag)` match.
- **Hot-Reload Safety Invariant:** `T` must be a zero-vtable, trivially relocatable / POD-compatible type with no pointers into plugin `.text`/`.rdata` (no vtables, function pointers, or CRT-managed heap pointers that dangle when the old module unloads). Use `HotState_Remove` for explicit reset.

## 4. Storage, HTTP and the ConVar / Permission ("sys_maxed") Surface
- `dota::Storage::SetRoot/GetRoot/Set/Get/GetT/SetT` (Storage API table) — per-key binary files under `<game root>\dota2\fenv\<KEY>.bin`; in headless runs root falls back to `dota2\fenv` relative.
- `dota::Http::Get` — WinHTTP GET (pragma-linked `winhttp.lib`) for outbound requests; always passes a null-terminated status buffer.
- ConVar facade: `dota::ConVar::Get/Set/Exists/HasChildCommand` accepts both `Hash32` and `Enum::ConVarId`; names live in `dota::kConVarSpecs` (`dota/types.hpp`) — the single registry (`FindConVarSpec`, `ConVarName`, `IsConVarChildOf`).
- Permission model: `dota::PermissionTier` User/Elevated/Maxed mirrors `sys_maxed`. `Permission::SetTier(Elevated)` enables writes; cheat-protected ConVars (`cheat_protected = true` in `kConVarSpecs`, e.g. `sv_cheats`) require Maxed, and additionally require `sv_cheats == 1`. Denied writes are no-ops and reported via `OutputDebugStringA` (`ReportDeniedConVarWrite` in `world_economy_trace.inl`). `Permission_CanWriteConVars`, `Permission_IsSvCheatsEnabled`, `Permission_SetTier` complete the surface.
- Config profiles (`dota::Config::Save/Load(profile)`) persist to Storage under `dota::Config::StorageKey(profile) = Hash(profile) ^ Hash("fenv.config.profile")` (kConfigProfileStorageSalt, `menu_and_callbacks.hpp`). The host serializer keys records by stable menu path hash; disk writes are skipped when no game root is found (`ConfigStorageAvailable()`), keeping headless tests from creating junk dirs.
- Headless coverage of the safe write layer, tier gates and persistence key stability lives in Suite 2 (ConVar/Permission) and Suite 7 (Config::Save/Load round-trip + `StorageKey` checks).
