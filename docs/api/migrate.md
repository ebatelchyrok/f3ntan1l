# API: `sdk/include/fn/migrate.hpp`

## `fn::Migrator::Apply`

```cpp
static void Apply(const From& from, State& to) noexcept { to = from; }
```

- **What:** What: migrates one stored hop into the live state (same-layout default).
- **Low-level:** Low-level: plain field assignment; specializations replace From and body.
- **Cost:** Cost: one state copy, no allocations, no locks.
- **Thread:** Thread: any thread; runs on the reload path before the first tick.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** one state copy, no allocations, no locks.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*