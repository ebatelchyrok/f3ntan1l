# API: `sdk/include/fn/type_hash.hpp`

## `fn::TypeId`

```cpp
template <typename T> constexpr uint64_t TypeId() noexcept {
```

- **What:** What: 64-битный идентификатор типа (имя состояния/узла/события без строк).
- **Low-level:** Low-level: FNV-1a от __FUNCSIG__/__PRETTY_FUNCTION__, чистый constexpr.
- **Cost:** Cost: compile time; runtime — константа, без аллокаций.
- **Thread:** Thread: любой (константа времени компиляции).
- **Unit:** uint64_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** compile time; runtime — константа, без аллокаций.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*