# API: `sdk/include/dota/world_graph.hpp`

## `dota::graph::MakeUnitNode`

```cpp
inline Node MakeUnitNode(CNPC unit) noexcept {
```

- **What:** unit node for a live unit handle.
- **Low-level:** CNPC::NameHash verb for the type hash; pure wrap otherwise.
- **Cost:** one verb; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — one verb; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::graph::MakeAbilityNode`

```cpp
inline Node MakeAbilityNode(const CAbility &ability) noexcept {
```

- **What:** ability node for a live ability handle.
- **Low-level:** CAbility::NameHash verb for the type hash; pure wrap.
- **Cost:** one verb; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — one verb; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::graph::MakeItemNode`

```cpp
inline Node MakeItemNode(const CItem &item) noexcept {
```

- **What:** item node for a live item handle.
- **Low-level:** CItem::NameHash verb for the type hash; pure wrap.
- **Cost:** one verb; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — one verb; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::graph::MakeModifierNode`

```cpp
inline Node MakeModifierNode(CModifier mod) noexcept {
```

- **What:** modifier node for a live modifier handle.
- **Low-level:** CModifier::NameHash verb for the type hash; pure wrap.
- **Cost:** one verb; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — one verb; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::graph::AbilitiesOf`

```cpp
inline size_t AbilitiesOf(CNPC unit, std::span<Node> out) noexcept {
```

- **What:** ability nodes owned by a unit (HasAbility edges), in verb order.
- **Low-level:** one NPC_GetAbilities verb via CNPC::AbilitiesInto.
- **Cost:** one verb plus one NameHash per ability; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — one verb plus one NameHash per ability; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::graph::ItemsOf`

```cpp
inline size_t ItemsOf(CNPC unit, std::span<Node> out) noexcept {
```

- **What:** item nodes owned by a unit (HasItem edges), in verb order.
- **Low-level:** one NPC_GetItems verb via CNPC::ItemsInto.
- **Cost:** one verb plus one NameHash per item; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — one verb plus one NameHash per item; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::graph::ModifiersOf`

```cpp
inline size_t ModifiersOf(CNPC unit, std::span<Node> out) noexcept {
```

- **What:** modifier nodes on a unit (HasModifier edges), in verb order.
- **Low-level:** one NPC_GetModifiers verb via CNPC::ModifiersInto.
- **Cost:** one verb plus one NameHash per modifier; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — one verb plus one NameHash per modifier; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::graph::CasterOf`

```cpp
inline Node CasterOf(CModifier mod) noexcept {
```

- **What:** caster unit node of a modifier (CastBy edge); invalid when the caster is not visible.
- **Low-level:** one Modifier_GetCaster verb.
- **Cost:** one verb plus the type-hash verb; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — one verb plus the type-hash verb; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::graph::AbilityOf`

```cpp
inline Node AbilityOf(CModifier mod) noexcept {
```

- **What:** source ability node of a modifier (CreatedBy edge); invalid when the modifier was applied without an ability.
- **Low-level:** one Modifier_GetAbility verb.
- **Cost:** one verb plus the type-hash verb; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — one verb plus the type-hash verb; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::graph::ParentOf`

```cpp
inline Node ParentOf(CModifier mod) noexcept {
```

- **What:** parent unit node carrying the modifier (ParentOf edge).
- **Low-level:** one Modifier_GetParent verb.
- **Cost:** one verb plus the type-hash verb; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — one verb plus the type-hash verb; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::graph::OwnerOf`

```cpp
inline Node OwnerOf(const CAbility &ability) noexcept {
```

- **What:** owner unit node of an ability or item (OwnedBy edge); invalid when the owner is not visible. Items are abilities to the engine, so CItem binds to the const CAbility& without slicing.
- **Low-level:** one Ability_GetOwnerNPC verb.
- **Cost:** one verb plus the type-hash verb; no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — one verb plus the type-hash verb; no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::graph::SlotOf`

```cpp
inline int32_t SlotOf(const CItem &item) noexcept { return item.Slot(); }
```

- **What:** inventory slot index of an item (SlottedIn edge target).
- **Low-level:** CItem::Slot schema read; no new verbs.
- **Cost:** no allocation, no locks.
- **Thread:** game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** Cheap — no allocation, no locks.
- **Source:** —
- **Since:** —

## `dota::graph::CatalogHas`

```cpp
inline bool CatalogHas(NodeKind kind, Hash32 type) noexcept {
```

- **What:** whether a dump entity is reachable in the graph (plan_v3 B5-1 catalog groundwork for the B5-11 completeness check): items, abilities and heroes resolve through the generated game-database tables, modifiers and unit classes through the generated name tables.
- **Low-level:** db::FindItem/FindAbility/FindHero plus a linear EnumInfo<BuffId>/EnumInfo<UnitClassId> scan; pure header code.
- **Cost:** no allocation, no verbs, no locks.
- **Thread:** any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Costly — no allocation, no verbs, no locks.
- **Source:** db::FindItem
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).