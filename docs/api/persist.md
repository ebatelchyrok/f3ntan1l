# API: `sdk/include/fn/persist.hpp`

## `fn::PersistKey`

```cpp
constexpr uint32_t PersistKey(std::string_view name) noexcept {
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

## `fn::TypeTag`

```cpp
template <typename T> constexpr uint32_t TypeTag() noexcept {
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

## `fn::Store::Find`

```cpp
constexpr const Entry *Find(uint32_t key) const noexcept {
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

## `fn::Store::Find`

```cpp
constexpr Entry *Find(uint32_t key) noexcept {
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

## `fn::Store::Size`

```cpp
constexpr size_t Size() const noexcept { return count_; }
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

## `fn::Store::MaxSize`

```cpp
static constexpr size_t MaxSize() noexcept { return Capacity; }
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

## `fn::Store::Clear`

```cpp
constexpr void Clear() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** void (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Store::Put`

```cpp
constexpr bool Put(uint32_t key, uint32_t version, const void *data, size_t size) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Store::Get`

```cpp
constexpr bool Get(uint32_t key, uint32_t version, void *out, size_t size) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Store::Put`

```cpp
template <typename T> constexpr bool Put(uint32_t key, uint32_t version, const T &value) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Store::Get`

```cpp
template <typename T> constexpr bool Get(uint32_t key, uint32_t version, T &out) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `fn::Store::LoadOr`

```cpp
template <typename T> constexpr T LoadOr(uint32_t key, uint32_t version, const T &fallback) const noexcept {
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

## `fn::Store::Remove`

```cpp
constexpr bool Remove(uint32_t key) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

## `FnPersistRoundtrip`

```cpp
constexpr bool FnPersistRoundtrip() {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** bool (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*