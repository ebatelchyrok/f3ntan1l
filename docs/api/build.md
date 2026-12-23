# API: `sdk/include/dota/build.hpp`

## `dota::build::BuildCost`

```cpp
inline Gold BuildCost(ItemId id, int32_t depth = 0) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** Gold (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** Recursive total cost of `id` over recipe alternatives, depth-capped at 4,
- **Source:** —
- **Since:** build 11300839

## `dota::build::NextBuy`

```cpp
inline BuyStep NextBuy(CNPC me, std::span<const ItemId> build) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** —
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*