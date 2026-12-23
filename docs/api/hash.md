# API: `sdk/include/fn/hash.hpp`

## `fn::Fnv1a32Step`

```cpp
constexpr uint32_t Fnv1a32Step(uint32_t hash, char c) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint32_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Fnv1a64Step`

```cpp
constexpr uint64_t Fnv1a64Step(uint64_t hash, char c) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint64_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Fnv1a32`

```cpp
constexpr uint32_t Fnv1a32(std::string_view s) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint32_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Fnv1a64`

```cpp
constexpr uint64_t Fnv1a64(std::string_view s) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint64_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::FoldHashChar`

```cpp
constexpr char FoldHashChar(char c) noexcept {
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

## `fn::Fnv1a32Nocase`

```cpp
constexpr uint32_t Fnv1a32Nocase(std::string_view s) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint32_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Fnv1a64Nocase`

```cpp
constexpr uint64_t Fnv1a64Nocase(std::string_view s) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint64_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::HashBytes`

```cpp
inline uint64_t HashBytes(const void *data, size_t size) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint64_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::HashValue`

```cpp
template <typename T> inline uint64_t HashValue(const T &v) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint64_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Mix64`

```cpp
constexpr uint64_t Mix64(uint64_t x) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint64_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::HashCombine`

```cpp
constexpr uint64_t HashCombine(uint64_t seed, uint64_t lane) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint64_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::HashCombine`

```cpp
constexpr uint64_t HashCombine(uint64_t seed, std::string_view lane) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** uint64_t (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::HexEncode`

```cpp
inline size_t HexEncode(std::span<const uint8_t> src, std::span<char> out) noexcept {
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

## `fn::HexVal`

```cpp
constexpr int HexVal(char c) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** int (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::HexDecode`

```cpp
inline size_t HexDecode(std::string_view hex, std::span<uint8_t> out) noexcept {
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