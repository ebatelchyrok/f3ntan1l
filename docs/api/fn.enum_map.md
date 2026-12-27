# API: `sdk/include/fn/enum_map.hpp`

## `fn::EnumMap::Ix`

```cpp
static constexpr size_t Ix(E e) noexcept {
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
- **Since:** —

## `fn::EnumMap::size`

```cpp
static constexpr size_t size() noexcept { return N; }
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
- **Since:** —

## `fn::EnumMap::Len`

```cpp
static constexpr size_t Len() noexcept { return N; }
```

- **What:** enumerator count, fn spelling of size().
- **Low-level:** constant, no host verbs.
- **Cost:** free.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** free.
- **Source:** —
- **Since:** —

## `fn::EnumMap::At`

```cpp
Option<T*> At(E e) noexcept {
```

- **What:** checked element access, empty Option on bad enumerators.
- **Low-level:** bounds compare, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::EnumMap::At`

```cpp
Option<const T*> At(E e) const noexcept {
```

- **What:** checked const element access, empty Option on bad enumerators.
- **Low-level:** bounds compare, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** any thread while the map is not mutated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::EnumMap::begin`

```cpp
constexpr T* begin() noexcept { return v_; }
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
- **Since:** —

## `fn::EnumMap::end`

```cpp
constexpr T* end() noexcept { return v_ + N; }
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
- **Since:** —

## `fn::EnumMap::begin`

```cpp
constexpr const T* begin() const noexcept { return v_; }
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
- **Since:** —

## `fn::EnumMap::end`

```cpp
constexpr const T* end() const noexcept { return v_ + N; }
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
- **Since:** —

## `fn::EnumMap::Fill`

```cpp
constexpr void Fill(const T& x) noexcept { for (auto& e : v_) e = x; }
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
- **Since:** —

## `fn::EnumSet::Bit`

```cpp
static constexpr uint64_t Bit(E e) noexcept {
```

- **What:** bit mask of one enumerator.
- **Low-level:** pure header code, no host verbs.
- **Cost:** no allocations beyond the container policy, no locks.
- **Thread:** any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Cheap — no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** —

## `fn::EnumSet::Insert`

```cpp
constexpr void Insert(E e) noexcept { bits_ |= Bit(e); }
```

- **What:** add an element.
- **Low-level:** pure header code, no host verbs.
- **Cost:** no allocations beyond the container policy, no locks.
- **Thread:** any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Cheap — no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** —

## `fn::EnumSet::Erase`

```cpp
constexpr void Erase(E e) noexcept { bits_ &= ~Bit(e); }
```

- **What:** remove an element.
- **Low-level:** pure header code, no host verbs.
- **Cost:** no allocations beyond the container policy, no locks.
- **Thread:** any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Cheap — no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** —

## `fn::EnumSet::Contains`

```cpp
constexpr bool Contains(E e) const noexcept { return (bits_ & Bit(e)) != 0; }
```

- **What:** membership test.
- **Low-level:** pure header code, no host verbs.
- **Cost:** no allocations beyond the container policy, no locks.
- **Thread:** any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Cheap — no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** —

## `fn::EnumSet::Count`

```cpp
constexpr size_t Count() const noexcept {
```

- **What:** number of set elements.
- **Low-level:** pure header code, no host verbs.
- **Cost:** no allocations, no locks.
- **Thread:** any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Cheap — no allocations, no locks.
- **Source:** —
- **Since:** —

## `fn::EnumSet::Empty`

```cpp
constexpr bool Empty() const noexcept { return bits_ == 0; }
```

- **What:** true when nothing is stored.
- **Low-level:** pure header code, no host verbs.
- **Cost:** no allocations beyond the container policy, no locks.
- **Thread:** any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Cheap — no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** —

## `fn::EnumSet::Clear`

```cpp
constexpr void Clear() noexcept { bits_ = 0; }
```

- **What:** remove all elements.
- **Low-level:** pure header code, no host verbs.
- **Cost:** no allocations beyond the container policy, no locks.
- **Thread:** any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Cheap — no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** —

## `fn::EnumSet::Raw`

```cpp
constexpr uint64_t Raw() const noexcept { return bits_; }
```

- **What:** underlying bit mask.
- **Low-level:** pure header code, no host verbs.
- **Cost:** no allocations, no locks.
- **Thread:** any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Cheap — no allocations, no locks.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).