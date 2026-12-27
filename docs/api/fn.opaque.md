# API: `sdk/include/fn/opaque.hpp`

## `fn::Opaque::Raw`

```cpp
constexpr T Raw() const noexcept { return raw_; }
```

- **What:** голое значение индекса (единственный явный выход из обёртки).
- **Low-level:** чистое чтение поля, ни во что не lowers.
- **Cost:** 0 байт в .obj; один регистр.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).