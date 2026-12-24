# API: `sdk/include/fn/type_hash.hpp`

## `fn::TypeId`

```cpp
template <typename T> constexpr uint64_t TypeId() noexcept {
```

- **What:** What: 64-битный идентификатор типа (имя состояния/узла/события без строк).
- **Low-level:** Low-level: FNV-1a от __FUNCSIG__/__PRETTY_FUNCTION__, чистый constexpr.
- **Cost:** compile time; runtime — константа, без аллокаций.
- **Thread:** любой (константа времени компиляции).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — compile time; runtime — константа, без аллокаций.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).