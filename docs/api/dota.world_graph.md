# API: `sdk/include/dota/world_graph.hpp`

## `dota::graph::MakeUnitNode`

```cpp
inline Node MakeUnitNode(CNPC unit) noexcept {
```

- **What:** What: unit node for a live unit handle.
- **Low-level:** Low-level: CNPC::NameHash verb for the type hash; pure wrap otherwise.
- **Cost:** Cost: one verb; no allocation, no locks.
- **Thread:** Thread: game thread, any tick phase that may read entities. Thread level: Game Phase: game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** one verb; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::graph::MakeAbilityNode`

```cpp
inline Node MakeAbilityNode(const CAbility &ability) noexcept {
```

- **What:** What: ability node for a live ability handle.
- **Low-level:** Low-level: CAbility::NameHash verb for the type hash; pure wrap.
- **Cost:** Cost: one verb; no allocation, no locks.
- **Thread:** Thread: game thread, any tick phase that may read entities. Thread level: Game Phase: game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** one verb; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::graph::MakeItemNode`

```cpp
inline Node MakeItemNode(const CItem &item) noexcept {
```

- **What:** What: item node for a live item handle.
- **Low-level:** Low-level: CItem::NameHash verb for the type hash; pure wrap.
- **Cost:** Cost: one verb; no allocation, no locks.
- **Thread:** Thread: game thread, any tick phase that may read entities. Thread level: Game Phase: game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** one verb; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::graph::MakeModifierNode`

```cpp
inline Node MakeModifierNode(CModifier mod) noexcept {
```

- **What:** What: modifier node for a live modifier handle.
- **Low-level:** Low-level: CModifier::NameHash verb for the type hash; pure wrap.
- **Cost:** Cost: one verb; no allocation, no locks.
- **Thread:** Thread: game thread, any tick phase that may read entities. Thread level: Game Phase: game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** one verb; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::graph::AbilitiesOf`

```cpp
inline size_t AbilitiesOf(CNPC unit, std::span<Node> out) noexcept {
```

- **What:** What: ability nodes owned by a unit (HasAbility edges), in verb order.
- **Low-level:** Low-level: one NPC_GetAbilities verb via CNPC::AbilitiesInto.
- **Cost:** Cost: one verb plus one NameHash per ability; no allocation, no locks.
- **Thread:** Thread: game thread, any tick phase that may read entities. Thread level: Game Phase: game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** one verb plus one NameHash per ability; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::graph::ItemsOf`

```cpp
inline size_t ItemsOf(CNPC unit, std::span<Node> out) noexcept {
```

- **What:** What: item nodes owned by a unit (HasItem edges), in verb order.
- **Low-level:** Low-level: one NPC_GetItems verb via CNPC::ItemsInto.
- **Cost:** Cost: one verb plus one NameHash per item; no allocation, no locks.
- **Thread:** Thread: game thread, any tick phase that may read entities. Thread level: Game Phase: game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** one verb plus one NameHash per item; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::graph::ModifiersOf`

```cpp
inline size_t ModifiersOf(CNPC unit, std::span<Node> out) noexcept {
```

- **What:** What: modifier nodes on a unit (HasModifier edges), in verb order.
- **Low-level:** Low-level: one NPC_GetModifiers verb via CNPC::ModifiersInto.
- **Cost:** Cost: one verb plus one NameHash per modifier; no allocation, no locks.
- **Thread:** Thread: game thread, any tick phase that may read entities. Thread level: Game Phase: game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** one verb plus one NameHash per modifier; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::graph::CasterOf`

```cpp
inline Node CasterOf(CModifier mod) noexcept {
```

- **What:** What: caster unit node of a modifier (CastBy edge); invalid when the
- **Low-level:** Low-level: one Modifier_GetCaster verb.
- **Cost:** Cost: one verb plus the type-hash verb; no allocation, no locks.
- **Thread:** Thread: game thread, any tick phase that may read entities. Thread level: Game Phase: game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** one verb plus the type-hash verb; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::graph::AbilityOf`

```cpp
inline Node AbilityOf(CModifier mod) noexcept {
```

- **What:** What: source ability node of a modifier (CreatedBy edge); invalid when
- **Low-level:** Low-level: one Modifier_GetAbility verb.
- **Cost:** Cost: one verb plus the type-hash verb; no allocation, no locks.
- **Thread:** Thread: game thread, any tick phase that may read entities. Thread level: Game Phase: game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** one verb plus the type-hash verb; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::graph::ParentOf`

```cpp
inline Node ParentOf(CModifier mod) noexcept {
```

- **What:** What: parent unit node carrying the modifier (ParentOf edge).
- **Low-level:** Low-level: one Modifier_GetParent verb.
- **Cost:** Cost: one verb plus the type-hash verb; no allocation, no locks.
- **Thread:** Thread: game thread, any tick phase that may read entities. Thread level: Game Phase: game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** one verb plus the type-hash verb; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::graph::OwnerOf`

```cpp
inline Node OwnerOf(const CAbility &ability) noexcept {
```

- **What:** What: owner unit node of an ability or item (OwnedBy edge); invalid
- **Low-level:** Low-level: one Ability_GetOwnerNPC verb.
- **Cost:** Cost: one verb plus the type-hash verb; no allocation, no locks.
- **Thread:** Thread: game thread, any tick phase that may read entities. Thread level: Game Phase: game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** one verb plus the type-hash verb; no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::graph::SlotOf`

```cpp
inline int32_t SlotOf(const CItem &item) noexcept { return item.Slot(); }
```

- **What:** What: inventory slot index of an item (SlottedIn edge target).
- **Low-level:** Low-level: CItem::Slot schema read; no new verbs.
- **Cost:** Cost: no allocation, no locks.
- **Thread:** Thread: game thread, any tick phase that may read entities. Thread level: Game Phase: game thread, any tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, any tick phase that may read entities.
- **Price:** no allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `dota::graph::CatalogHas`

```cpp
inline bool CatalogHas(NodeKind kind, Hash32 type) noexcept {
```

- **What:** What: whether a dump entity is reachable in the graph (plan_v3 B5-1
- **Low-level:** Low-level: db::FindItem/FindAbility/FindHero plus a linear
- **Cost:** Cost: no allocation, no verbs, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocation, no verbs, no locks.
- **Source:** db::FindItem
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).