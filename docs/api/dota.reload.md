# API: `sdk/include/dota/reload.hpp`

## `dota::reload::ReloadStepName`

```cpp
constexpr std::string_view ReloadStepName(ReloadStep s) noexcept {
```

- **What:** names one K-10 transaction step for logs and the overlay.
- **Low-level:** table lookup, no verbs.
- **Cost:** none at runtime (constexpr string_view data).
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none at runtime (constexpr string_view data).
- **Source:** —
- **Since:** —

## `dota::reload::DecideBranchFate`

```cpp
constexpr BranchFate DecideBranchFate(uint32_t saved_version, uint32_t current_version) noexcept {
```

- **What:** picks the Z-07 owner decision for a branch payload version.
- **Low-level:** integer compare, no verbs.
- **Cost:** none at runtime.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none at runtime.
- **Source:** —
- **Since:** —

## `dota::reload::CheckBranchCarry`

```cpp
constexpr BranchCarryReport CheckBranchCarry(uint32_t saved_version, uint32_t current_version) noexcept {
```

- **What:** проверяет перенос ветви и называет причину (W-16): совпала версия — перенос с привязкой к основе; нет — отказ с причиной и пересчёт с той же основы, никогда не вслепую. Чистые данные без лога — тестируемое ядро, журнал ведёт CarryBranch.
- **Low-level:** сравнение версий, вербов нет.
- **Cost:** ноль; без аллокаций и локов.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль; без аллокаций и локов.
- **Source:** —
- **Since:** —

## `dota::reload::CarryBranch`

```cpp
inline BranchFate CarryBranch(const BranchAnchor& saved, uint32_t current_version, std::string_view label) noexcept {
```

- **What:** carries one branch/search anchor across the reload and journals why.
- **Low-level:** CheckBranchCarry plus one host log line, no other verbs.
- **Cost:** one log write on the reload path.
- **Thread:** game thread on the transfer step (new generation, before first tick). A carried anchor must be re-anchored from its base epoch, never resumed blindly; a recomputed one restarts from the same base (Z-07 p.3).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread on the transfer step (new generation, before first tick). A carried anchor must be re-anchored from its base epoch, never resumed blindly; a recomputed one restarts from the same base (Z-07 p.3).
- **Price:** one log write on the reload path.
- **Source:** —
- **Since:** —

## `dota::reload::CarryStashedBranches`

```cpp
template <typename T> uint32_t CarryStashedBranches(const T& state, uint32_t current_version, std::string_view plugin) noexcept {
```

- **What:** carries every BranchAnchor stored in the restored state, journaling why (production caller of CarryBranch on the load path).
- **Low-level:** one reflect walk, one host log line per anchor, no other verbs.
- **Cost:** O(fields); no allocations.
- **Thread:** load path only (new generation, before the first tick).
- **Unit:** —
- **Thread level:** Any
- **Phase:** load path only (new generation, before the first tick).
- **Price:** Cheap — O(fields); no allocations.
- **Source:** —
- **Since:** —

## `dota::reload::StashStateVersioned`

```cpp
template <typename T> bool StashStateVersioned(const T& obj, std::string_view plugin, uint32_t version) noexcept {
```

- **What:** stashes reflectable plugin state with its schema version.
- **Low-level:** config blob codec + Reload_StashState verb + Mem_Alloc/Free.
- **Cost:** two passes over the fields (dry count, then fill), one host alloc.
- **Thread:** game thread on the freeze step (before unload hands the blob over).
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Heavy — two passes over the fields (dry count, then fill), one host alloc.
- **Source:** —
- **Since:** —

## `dota::reload::RestoreMigrated`

```cpp
template <typename T, uint32_t kCurV, uint32_t... kFromVs> StateRestore RestoreMigrated(T& to, std::string_view plugin) noexcept {
```

- **What:** restores versioned plugin state, migrating or refusing with a reason.
- **Low-level:** Reload_TakeState (+StashState to put back) + reflect codec.
- **Cost:** one blob parse + one field pass; one host alloc, freed before return.
- **Thread:** game thread on the transfer step (new generation, before first tick).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread on the transfer step (new generation, before first tick).
- **Price:** Heavy — one blob parse + one field pass; one host alloc, freed before return.
- **Source:** —
- **Since:** —

## `dota::reload::RestoreWithFroms`

```cpp
template <typename T> StateRestore RestoreWithFroms(T& t, std::string_view plugin) noexcept {
```

- **What:** restores through the declared Migrator set, or legacy when unversioned.
- **Low-level:** RestoreMigrated (versioned) or config::RestoreInstance (legacy).
- **Cost:** one stash take; freed or put back before return.
- **Thread:** game thread on the transfer step (new generation, before first tick).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread on the transfer step (new generation, before first tick).
- **Price:** one stash take; freed or put back before return.
- **Source:** —
- **Since:** —

## `dota::reload::RestoreReloadedState`

```cpp
template <typename T> StateRestore RestoreReloadedState(T& inst, std::string_view plugin, ReloadInfo& info) noexcept {
```

- **What:** restores reload state and reports it as ReloadInfo (K-10 hook payload).
- **Low-level:** versioned path when kStateVersion is declared, legacy otherwise.
- **Cost:** one stash take; freed or put back before return.
- **Thread:** game thread on load (new generation, before the first tick).
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread on load (new generation, before the first tick).
- **Price:** one stash take; freed or put back before return.
- **Source:** —
- **Since:** —

## `dota::reload::ReloadEntryMayProceed`

```cpp
constexpr bool ReloadEntryMayProceed(StateRestore::Status s) noexcept {
```

- **What:** the entry may proceed after a restore (fail-closed only on data loss).
- **Low-level:** two status compares, no verbs.
- **Cost:** none at runtime.
- **Thread:** load path only (entry, new generation).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** none at runtime.
- **Source:** —
- **Since:** —

## `dota::reload::StashReloadedState`

```cpp
template <typename T> bool StashReloadedState(const T& obj, std::string_view plugin) noexcept {
```

- **What:** versioned-or-legacy stash on the framework unload path.
- **Low-level:** StashStateVersioned when kStateVersion is declared, legacy
- **Cost:** two field passes; no allocations beyond the stash blob.
- **Thread:** unload path only (old generation, inside its OnUnload).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — two field passes; no allocations beyond the stash blob.
- **Source:** —
- **Since:** —

## `dota::reload::WireReloadedState`

```cpp
template <typename T> StateRestore WireReloadedState(T& inst, std::string_view plugin) {
```

- **What:** Plugin<T> load path — versioned-or-legacy restore, persisted-config fallback, menu build, branch carry, then the K-10 OnReload hook.
- **Low-level:** RestoreReloadedState + config::LoadPersisted/BuildMenu + CarryStashedBranches + hook.
- **Cost:** one stash take plus menu verbs on first build.
- **Thread:** load path only (entry, new generation).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one stash take plus menu verbs on first build.
- **Source:** —
- **Since:** —

## `dota::reload::WireScriptReload`

```cpp
template <typename T> StateRestore WireScriptReload(T& inst, std::string_view plugin) {
```

- **What:** DOTA_SCRIPT load path — versioned restore, branch carry, hook.
- **Low-level:** RestoreReloadedState + CarryStashedBranches + hook.
- **Cost:** one stash take when versioned, none otherwise.
- **Thread:** load path only (entry, new generation). Returns the restore outcome like WireReloadedState (the entry must fail on kNoRoute/kFieldMismatch); the hook fires on every proceeding load, with or without kStateVersion, exactly like the Plugin<T> path.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one stash take when versioned, none otherwise.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).