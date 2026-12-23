# API: `sdk/include/dota/data_host.hpp`

## `dota::host_data::FindHero`

```cpp
inline const db::HeroSpec *FindHero(HeroId hero) noexcept {
```

- **What:** What: Looks up the static hero spec row for a hero id (base stats, attack shape, costs).
- **Low-level:** Low-level: Data_FindHeroSpec verb in bridge builds, db::FindHero in Direct builds; null when absent.
- **Cost:** What: Looks up the static hero spec row for a hero id (base stats, attack shape, costs). Cost: no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
- **Thread:** Thread: any thread; host rows are immutable for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
- **Source:** Data_FindHeroSpec db::FindHero db::HeroSpec
- **Since:** build 11300839

## `dota::host_data::FindAbility`

```cpp
inline const db::AbilitySpec *FindAbility(AbilityId ability) noexcept {
```

- **What:** What: Looks up the static ability spec row for an ability id (behavior, damage, costs).
- **Low-level:** Low-level: Data_FindAbilitySpec verb in bridge builds, db::FindAbility in Direct builds; null when absent.
- **Cost:** What: Looks up the static ability spec row for an ability id (behavior, damage, costs). Cost: no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
- **Thread:** Thread: any thread; host rows are immutable for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
- **Source:** Data_FindAbilitySpec db::AbilitySpec db::FindAbility
- **Since:** build 11300839

## `dota::host_data::FindItem`

```cpp
inline const db::ItemSpec *FindItem(ItemId item) noexcept {
```

- **What:** What: Looks up the static item spec row for an item id (cost, behavior, ranges).
- **Low-level:** Low-level: Data_FindItemSpec verb in bridge builds, db::FindItem in Direct builds; null when absent.
- **Cost:** What: Looks up the static item spec row for an item id (cost, behavior, ranges). Cost: no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
- **Thread:** Thread: any thread; host rows are immutable for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
- **Source:** Data_FindItemSpec db::FindItem db::ItemSpec
- **Since:** build 11300839

## `dota::host_data::FindGlobal`

```cpp
inline const globals::GlobalSpec *FindGlobal(uint32_t name_hash) noexcept {
```

- **What:** What: Looks up an engine-global spec row by FNV-1a name hash (module, finder, size).
- **Low-level:** Low-level: Data_FindGlobalSpec verb in bridge builds, globals::FindGlobal in Direct builds; null when absent.
- **Cost:** Cost: no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
- **Thread:** Thread: any thread; host rows are immutable for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
- **Source:** Data_FindGlobalSpec
- **Since:** build 11300839

## `dota::host_data::LinkensPoppers`

```cpp
inline std::span<const ItemId> LinkensPoppers() noexcept {
```

- **What:** What: Returns the set of items that pop Linken's Sphere.
- **Low-level:** Low-level: Data_LinkensPoppers verb returns a span over host .rdata; Direct builds use db::LinkensPoppers.
- **Cost:** Cost: no allocation; one verb call, the span is not copied; it borrows host .rdata.
- **Thread:** Thread: any thread; the span stays valid for the host lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call, the span is not copied; it borrows host .rdata.
- **Source:** Data_LinkensPoppers db::LinkensPoppers
- **Since:** build 11300839

## `dota::host_data::ItemCastRange`

```cpp
inline float ItemCastRange(ItemId item) noexcept {
```

- **What:** What: Returns the static cast range of an item, 0 when the item is unknown.
- **Low-level:** Low-level: Data_ItemCastRange scalar verb; Direct builds read db::FindItem(...)->cast_range.
- **Cost:** Cost: no allocation; one verb call.
- **Thread:** Thread: any thread; host rows are immutable for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call.
- **Source:** Data_ItemCastRange db::FindItem
- **Since:** build 11300839

## `dota::host_data::FindThreat`

```cpp
inline const db::ThreatSpec *FindThreat(BuffId buff) noexcept {
```

- **What:** What: Looks up the static threat spec row for a buff id (counter mask, timing, delivery).
- **Low-level:** Low-level: Data_FindThreatSpec verb in bridge builds, db::FindThreat in Direct builds; null when absent.
- **Cost:** Cost: no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
- **Thread:** Thread: any thread; host rows are immutable for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call, binary search host-side; the pointer borrows host .rdata.
- **Source:** Data_FindThreatSpec db::FindThreat db::ThreatSpec
- **Since:** build 11300839

## `dota::host_data::RecipesFor`

```cpp
inline std::span<const db::RecipeSpec> RecipesFor(ItemId item) noexcept {
```

- **What:** What: Returns every recipe alternative that combines into an item.
- **Low-level:** Low-level: Data_RecipesFor verb returns a span over host .rdata; Direct builds use db::RecipesFor.
- **Cost:** Cost: no allocation; one verb call, the span is not copied; the span borrows host .rdata.
- **Thread:** Thread: any thread; the span stays valid for the host lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call, the span is not copied; the span borrows host .rdata.
- **Source:** Data_RecipesFor db::RecipeSpec db::RecipesFor
- **Since:** build 11300839

## `dota::host_data::ComponentsOf`

```cpp
inline std::span<const ItemId> ComponentsOf(ItemId item) noexcept {
```

- **What:** What: Returns the components of the first recipe alternative of an item.
- **Low-level:** Low-level: first row of RecipesFor(item) (Data_RecipesFor verb); span into host .rdata.
- **Cost:** Cost: no allocation; one verb call.
- **Thread:** Thread: any thread; the span stays valid for the host lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call.
- **Source:** Data_RecipesFor
- **Since:** build 11300839

## `dota::host_data::TalentsFor`

```cpp
inline std::span<const AbilityId> TalentsFor(HeroId hero) noexcept {
```

- **What:** What: Returns the level 10..25 talent abilities of a hero (may be empty).
- **Low-level:** Low-level: Data_TalentsFor verb returns a span over host .rdata; Direct builds use db::TalentsFor.
- **Cost:** Cost: no allocation; one verb call, the span is not copied; the span borrows host .rdata.
- **Thread:** Thread: any thread; the span stays valid for the host lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call, the span is not copied; the span borrows host .rdata.
- **Source:** Data_TalentsFor db::TalentsFor
- **Since:** build 11300839

## `dota::host_data::HasTalent`

```cpp
inline bool HasTalent(HeroId hero, AbilityId talent) noexcept {
```

- **What:** What: Tests whether a hero has the given talent ability (whether the talent id is in the hero's list).
- **Low-level:** Low-level: Linear scan over TalentsFor(hero) (at most 8 entries).
- **Cost:** Cost: no allocation; one TalentsFor verb call plus up to 8 compares.
- **Thread:** Thread: any thread; host rows are immutable for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one TalentsFor verb call plus up to 8 compares.
- **Source:** —
- **Since:** build 11300839

## `dota::host_data::FacetsFor`

```cpp
inline std::span<const db::HeroFacetSpec> FacetsFor(HeroId hero) noexcept {
```

- **What:** What: Returns the selectable facets declared for a hero (name and hash only).
- **Low-level:** Low-level: Data_FacetsFor verb returns a span over host .rdata; Direct builds use db::FacetsFor.
- **Cost:** Cost: no allocation; one verb call, the span is not copied; the span borrows host .rdata.
- **Thread:** Thread: any thread; the span stays valid for the host lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call, the span is not copied; the span borrows host .rdata.
- **Source:** Data_FacetsFor db::FacetsFor db::HeroFacetSpec
- **Since:** build 11300839

## `dota::host_data::FindFacet`

```cpp
inline const db::HeroFacetSpec *FindFacet(HeroId hero, uint32_t name_hash) noexcept {
```

- **What:** What: Finds one facet of a hero by FNV-1a name hash; null when absent.
- **Low-level:** Low-level: Data_FindFacet verb in bridge builds, db::FindFacet in Direct builds.
- **Cost:** Cost: no allocation; one verb call; the pointer borrows host .rdata.
- **Thread:** Thread: any thread; host rows are immutable for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call; the pointer borrows host .rdata.
- **Source:** Data_FindFacet db::FindFacet db::HeroFacetSpec
- **Since:** build 11300839

## `dota::host_data::GlobalCount`

```cpp
inline std::size_t GlobalCount() noexcept {
```

- **What:** What: Returns the number of known engine-global spec rows.
- **Low-level:** Low-level: Data_GlobalCount verb; Direct builds use globals::kGlobalCount.
- **Cost:** Cost: no allocation; one verb call.
- **Thread:** Thread: any thread; host rows are immutable; the census is fixed for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call.
- **Source:** Data_GlobalCount
- **Since:** build 11300839

## `dota::host_data::ThreatCounterMask`

```cpp
inline Enum::SaveKind ThreatCounterMask(BuffId buff) noexcept {
```

- **What:** What: Returns which save kinds counter a threat (None when unknown).
- **Low-level:** Low-level: FindThreat(buff)->counter_mask, i.e. one Data_FindThreatSpec verb.
- **Cost:** Cost: no allocation; one verb call.
- **Thread:** Thread: any thread; host rows are immutable for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call.
- **Source:** Data_FindThreatSpec
- **Since:** build 11300839

## `dota::host_data::ItemSaveKinds`

```cpp
inline Enum::SaveKind ItemSaveKinds(ItemId item) noexcept {
```

- **What:** What: Returns the save kinds an item provides (None for ordinary items, None when unknown).
- **Low-level:** Low-level: FindItem(item)->save_kinds, i.e. one Data_FindItemSpec verb.
- **Cost:** Cost: no allocation; one verb call.
- **Thread:** Thread: any thread; host rows are immutable for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call.
- **Source:** Data_FindItemSpec
- **Since:** build 11300839

## `dota::host_data::ItemCost`

```cpp
inline int32_t ItemCost(ItemId item) noexcept {
```

- **What:** What: Returns the shop cost of an item in gold, 0 when unknown or the row is missing.
- **Low-level:** Low-level: FindItem(item)->cost, i.e. one Data_FindItemSpec verb.
- **Cost:** What: Returns the shop cost of an item in gold, 0 when unknown or the row is missing. Low-level: FindItem(item)->cost, i.e. one Data_FindItemSpec verb. Cost: no allocation; one verb call.
- **Thread:** Thread: any thread; host rows are immutable for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call.
- **Source:** Data_FindItemSpec
- **Since:** build 11300839

## `dota::host_data::NeutralTier`

```cpp
inline uint8_t NeutralTier(ItemId item) noexcept {
```

- **What:** What: Returns the neutral-drop tier of an item, 0 for non-neutral drops.
- **Low-level:** Low-level: FindItem(item)->neutral_tier, i.e. one Data_FindItemSpec verb.
- **Cost:** Cost: no allocation; one verb call.
- **Thread:** Thread: any thread; host rows are immutable for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call.
- **Source:** Data_FindItemSpec
- **Since:** build 11300839

## `dota::host_data::ItemPushDistance`

```cpp
inline Distance ItemPushDistance(ItemId item) noexcept {
```

- **What:** What: Returns how far an item pushes its target as a typed Distance, 0 when the row is missing.
- **Low-level:** Low-level: FindItem(item)->push_distance, i.e. one Data_FindItemSpec verb.
- **Cost:** Cost: no allocation; one verb call.
- **Thread:** Thread: any thread; host rows are immutable for the process lifetime. Thread level: Any
- **Unit:** Distance (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call.
- **Source:** Data_FindItemSpec
- **Since:** build 11300839

## `dota::host_data::TetherBreakRange`

```cpp
inline Distance TetherBreakRange(BuffId buff) noexcept {
```

- **What:** What: Returns the range at which a tether buff breaks as a typed Distance, 0 when unknown.
- **Low-level:** Low-level: FindThreat(buff)->tether_break_range, i.e. one Data_FindThreatSpec verb.
- **Cost:** Cost: no allocation; one verb call.
- **Thread:** Thread: any thread; host rows are immutable for the process lifetime. Thread level: Any
- **Unit:** Distance (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call.
- **Source:** Data_FindThreatSpec
- **Since:** build 11300839

## `dota::host_data::IsNuke`

```cpp
inline bool IsNuke(AbilityId id) noexcept {
```

- **What:** What: Tests whether an ability deals damage and is classified as a nuke (flagged nuke or damage > 0).
- **Low-level:** Low-level: FindAbility(id) flags is_nuke or damage > 0, i.e. one Data_FindAbilitySpec verb.
- **Cost:** Cost: no allocation; one verb call.
- **Thread:** Thread: any thread; host rows are immutable for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call.
- **Source:** Data_FindAbilitySpec
- **Since:** build 11300839

## `dota::host_data::IsDisable`

```cpp
inline bool IsDisable(AbilityId id) noexcept {
```

- **What:** What: Tests whether an ability stuns or otherwise disables (a stun or other hard disable).
- **Low-level:** Low-level: FindAbility(id)->is_stun_or_disable, i.e. one Data_FindAbilitySpec verb.
- **Cost:** Cost: no allocation; one verb call.
- **Thread:** Thread: any thread; host rows are immutable for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call.
- **Source:** Data_FindAbilitySpec
- **Since:** build 11300839

## `dota::host_data::IsSave`

```cpp
inline bool IsSave(AbilityId id) noexcept {
```

- **What:** What: Tests whether an ability heals, shields or restores mana (a save).
- **Low-level:** Low-level: FindAbility(id) flags is_heal/is_shield/is_mana_restore, i.e. one Data_FindAbilitySpec verb.
- **Cost:** Cost: no allocation; one verb call.
- **Thread:** Thread: any thread; host rows are immutable for the process lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call.
- **Source:** Data_FindAbilitySpec
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).