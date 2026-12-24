# API: `sdk/include/fn/migrate.hpp`

## `fn::Migrator::Apply`

```cpp
static void Apply(const From& from, State& to) noexcept { to = from; }
```

- **What:** What: migrates one stored hop into the live state (same-layout default).
- **Low-level:** Low-level: plain field assignment; specializations replace From and body.
- **Cost:** one state copy, no allocations, no locks.
- **Thread:** any thread; runs on the reload path before the first tick.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread; runs on the reload path before the first tick.
- **Price:** Cheap — one state copy, no allocations, no locks.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).