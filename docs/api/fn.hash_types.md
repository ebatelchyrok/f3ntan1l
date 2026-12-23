# API: `sdk/include/fn/hash_types.hpp`

## `fn::SchemaHash::FromRaw`

```cpp
static constexpr SchemaHash FromRaw(uint32_t v) noexcept {
```

- **What:** What: wrap an engine schema hash obtained from the host or the dumper IR.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations, no locks, constexpr.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations, no locks, constexpr.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).