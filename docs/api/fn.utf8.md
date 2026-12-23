# API: `sdk/include/fn/utf8.hpp`

## `fn::Utf8::SeqLen`

```cpp
constexpr uint8_t SeqLen(uint8_t b) noexcept {
```

- **What:** What: length of the UTF-8 sequence starting with lead byte b (0 on invalid).
- **Low-level:** Low-level: table-free range check, no host verbs.
- **Cost:** Cost: O(1), no locks, constexpr.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks, constexpr.
- **Source:** —
- **Since:** build 11300839

## `fn::Utf8::DecodeAt`

```cpp
inline Option<Decoded> DecodeAt(std::string_view s, size_t i) noexcept {
```

- **What:** What: decode one code point at byte i, empty Option past the end.
- **Low-level:** Low-level: range checks plus overlong/surrogate rejection, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Utf8::IsValid`

```cpp
inline bool IsValid(std::string_view s) noexcept {
```

- **What:** What: true when the whole view is well-formed UTF-8 (empty counts as valid).
- **Low-level:** Low-level: DecodeAt sweep, no host verbs.
- **Cost:** Cost: O(n), no locks.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Utf8::Count`

```cpp
inline size_t Count(std::string_view s) noexcept {
```

- **What:** What: code-point count, invalid bytes count as one replacement each.
- **Low-level:** Low-level: DecodeAt sweep with one-byte lossy advance, no host verbs.
- **Cost:** Cost: O(n), no locks.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Utf8::Truncate`

```cpp
inline std::string_view Truncate(std::string_view s, size_t max_bytes) noexcept {
```

- **What:** What: longest prefix within max_bytes that ends on a code-point boundary.
- **Low-level:** Low-level: backward scan over continuation bytes, no host verbs.
- **Cost:** Cost: O(sequence length), no locks.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(sequence length), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Utf8::Encode`

```cpp
inline size_t Encode(char32_t cp, char* buf, size_t cap) noexcept {
```

- **What:** What: encode a code point into buf, returns bytes written (0 when invalid).
- **Low-level:** Low-level: range checks plus surrogate rejection, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).