# API: `sdk/include/dota/item_base.hpp`

## `dota::ItemOf::Cost`

```cpp
static Gold Cost() noexcept { return Gold{host_data::ItemCost(Id)}; }
```

- **What:** What: Gold shop cost of this item type (0 when the item is unknown).
- **Low-level:** Low-level: host_data::ItemCost, one Data_FindItemSpec verb (rows live in the host image).
- **Cost:** What: Gold shop cost of this item type (0 when the item is unknown). Low-level: host_data::ItemCost, one Data_FindItemSpec verb (rows live in the host image). Cost: no allocation; one verb call.
- **Thread:** Thread: any thread; host rows are immutable. Thread level: Any
- **Unit:** Gold (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call.
- **Source:** Data_FindItemSpec
- **Since:** build 11300839

## `dota::ItemOf::Components`

```cpp
static std::span<const ItemId> Components() noexcept { return host_data::ComponentsOf(Id); }
```

- **What:** What: Recipe components of the first recipe alternative of this item type.
- **Low-level:** Low-level: host_data::ComponentsOf over the Data_RecipesFor verb; span into host .rdata.
- **Cost:** Cost: no allocation; one verb call.
- **Thread:** Thread: any thread; the span stays valid for the host lifetime. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call.
- **Source:** Data_RecipesFor
- **Since:** build 11300839

## `dota::ItemOf::NeutralTierOf`

```cpp
static uint8_t NeutralTierOf() noexcept { return host_data::NeutralTier(Id); }
```

- **What:** What: Neutral-item tier of this item type (0 when not a neutral item).
- **Low-level:** Low-level: host_data::NeutralTier, one Data_FindItemSpec verb.
- **Cost:** Cost: no allocation; one verb call.
- **Thread:** Thread: any thread; host rows are immutable. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; one verb call.
- **Source:** Data_FindItemSpec
- **Since:** build 11300839

## `dota::ItemOf::AsItem`

```cpp
CItem AsItem() const noexcept { return CItem(this->h_); }
```

- **What:** What: Views this typed item as the untyped CItem facade.
- **Low-level:** Low-level: wraps the same handle; no verbs.
- **Cost:** Cost: no allocation; handle copy.
- **Thread:** Thread: any thread; no entity read. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocation; handle copy.
- **Source:** —
- **Since:** build 11300839

## `dota::ItemOf::Charges`

```cpp
int32_t Charges() const noexcept { return CItem(this->h_).Charges(); }
```

- **What:** What: Returns the current charges of this item instance.
- **Low-level:** Low-level: CItem::Charges schema read.
- **Cost:** Cost: no allocation; one schema read.
- **Thread:** Thread: game thread, tick phase that may read entities. Thread level: Game Phase: game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** no allocation; one schema read.
- **Source:** —
- **Since:** build 11300839

## `dota::ItemOf::Slot`

```cpp
int32_t Slot() const noexcept { return CItem(this->h_).Slot(); }
```

- **What:** What: Returns the inventory slot index holding this item.
- **Low-level:** Low-level: CItem::Slot schema read.
- **Cost:** Cost: no allocation; one schema read.
- **Thread:** Thread: game thread, tick phase that may read entities. Thread level: Game Phase: game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** no allocation; one schema read.
- **Source:** —
- **Since:** build 11300839

## `dota::ItemOf::InActiveSlot`

```cpp
bool InActiveSlot() const noexcept { return CItem(this->h_).InActiveSlot(); }
```

- **What:** What: True when the item sits in one of the six active slots.
- **Low-level:** Low-level: CItem::InActiveSlot (slot index check).
- **Cost:** Cost: no allocation; one schema read.
- **Thread:** Thread: game thread, tick phase that may read entities. Thread level: Game Phase: game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** no allocation; one schema read.
- **Source:** —
- **Since:** build 11300839

## `dota::ItemOf::InBackpack`

```cpp
bool InBackpack() const noexcept { return CItem(this->h_).InBackpack(); }
```

- **What:** What: True when the item sits in one of the three backpack slots.
- **Low-level:** Low-level: CItem::InBackpack (slot index check).
- **Cost:** Cost: no allocation; one schema read.
- **Thread:** Thread: game thread, tick phase that may read entities. Thread level: Game Phase: game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** no allocation; one schema read.
- **Source:** —
- **Since:** build 11300839

## `dota::ItemOf::InStash`

```cpp
bool InStash() const noexcept { return CItem(this->h_).InStash(); }
```

- **What:** What: True when the item sits in one of the six stash slots.
- **Low-level:** Low-level: CItem::InStash (slot index check).
- **Cost:** Cost: no allocation; one schema read.
- **Thread:** Thread: game thread, tick phase that may read entities. Thread level: Game Phase: game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** no allocation; one schema read.
- **Source:** —
- **Since:** build 11300839

## `dota::ItemOf::Ready`

```cpp
bool Ready() const noexcept { return CItem(this->h_).IsReady(); }
```

- **What:** What: Typed readiness (cooldown elapsed, no post-damage block).
- **Low-level:** Low-level: CItem::IsReady.
- **Cost:** Cost: no allocation; one verb read.
- **Thread:** Thread: game thread, tick phase that may read entities. Thread level: Game Phase: game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** no allocation; one verb read.
- **Source:** —
- **Since:** build 11300839

## `dota::ItemOf::GetCost`

```cpp
int32_t GetCost() const noexcept { return CItem(this->h_).GetCost(); }
```

- **What:** What: Returns the gold cost of this item.
- **Low-level:** Low-level: CItem::GetCost schema/table read.
- **Cost:** What: Returns the gold cost of this item. Low-level: CItem::GetCost schema/table read. Cost: no allocation; one read.
- **Thread:** Thread: game thread, tick phase that may read entities. Thread level: Game Phase: game thread, tick phase that may read entities.
- **Unit:** —
- **Thread level:** Game
- **Phase:** game thread, tick phase that may read entities.
- **Price:** no allocation; one read.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).