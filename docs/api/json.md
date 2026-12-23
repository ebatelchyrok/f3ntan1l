# API: `sdk/include/fn/json.hpp`

## `fn::json::Describe`

```cpp
constexpr const char *Describe(Err e) noexcept {
```

- **What:** What: текст ошибки парсера (статическая строка, never null).
- **Low-level:** Low-level: чистый switch, ни во что не lowers.
- **Cost:** Cost: без аллокаций, constexpr.
- **Thread:** Thread: any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** без аллокаций, constexpr.
- **Source:** —
- **Since:** build 11300839

## `fn::json::HexVal`

```cpp
constexpr uint32_t HexVal(char c) noexcept {
```

- **What:** What: значение hex-цифры (0xFF когда не hex).
- **Low-level:** Low-level: сравнения, ни во что не lowers.
- **Cost:** Cost: O(1).
- **Thread:** Thread: any.
- **Unit:** uint32_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `fn::json::UnescapeTo`

```cpp
inline uint32_t UnescapeTo(std::string_view raw, std::span<char> out) noexcept {
```

- **What:** What: развернуть escapes JSON-строки в буфер вызывающего.
- **Low-level:** Low-level: проход по срезу с записью, ни во что не lowers.
- **Cost:** Cost: O(n); пишет не более out.size(), возвращает нужную длину.
- **Thread:** Thread: any.
- **Unit:** uint32_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n); пишет не более out.size(), возвращает нужную длину.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*