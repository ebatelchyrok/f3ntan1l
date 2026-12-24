# API: `sdk/include/fn/kv.hpp`

## `fn::kv::ParseKeyValues`

```cpp
template <std::size_t Cap, std::size_t StrCap = Cap * 16> ::fn::json::Error ParseKeyValues(::fn::json::Doc<Cap, StrCap> &doc, std::string_view text) noexcept {
```

- **What:** What: разобрать KeyValues1-текст в дерево (неявный корень-объект).
- **Low-level:** Low-level: quoted-токены + скобки, комментарии //, ни во что не lowers.
- **Cost:** O(n + узлы); без аллокаций (переполнение -> Overflow).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n + узлы); без аллокаций (переполнение -> Overflow).
- **Source:** —
- **Since:** —

## `fn::kv::ParseKv3`

```cpp
template <std::size_t Cap, std::size_t StrCap = Cap * 16> ::fn::json::Error ParseKv3(::fn::json::Doc<Cap, StrCap> &doc, std::string_view text) noexcept {
```

- **What:** What: разобрать KV3-текст (шапка <!-- ... --> + JSON-тело) в дерево.
- **Low-level:** Low-level: пропуск шапки до -->, затем Doc::Parse, ни во что не lowers.
- **Cost:** O(n + узлы); без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n + узлы); без аллокаций.
- **Source:** —
- **Since:** —

## `fn::kv::WriteKeyValues`

```cpp
template <std::size_t Cap, std::size_t StrCap, typename Buf> void WriteKeyValues(const ::fn::json::Doc<Cap, StrCap> &doc, Buf &buf) {
```

- **What:** What: записать дерево как KeyValues1-текст (массивы — индексные блоки).
- **Low-level:** Low-level: quoted-ключи и отступы, числа/bool как строки, ни во что не lowers.
- **Cost:** O(узлы x глубина); без аллокаций (усечение — дело буфера).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(узлы x глубина); без аллокаций (усечение — дело буфера).
- **Source:** —
- **Since:** —

## `fn::kv::WriteKv3`

```cpp
template <std::size_t Cap, std::size_t StrCap, typename Buf> void WriteKv3(const ::fn::json::Doc<Cap, StrCap> &doc, Buf &buf) {
```

- **What:** What: записать дерево как KV3-текст (шапка + JSON-тело).
- **Low-level:** Low-level: шапка-константа + WriteDoc, ни во что не lowers.
- **Cost:** O(узлы); без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(узлы); без аллокаций.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).