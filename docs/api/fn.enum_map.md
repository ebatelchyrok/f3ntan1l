# API: `sdk/include/fn/enum_map.hpp`

## `fn::EnumSet::Bit`

```cpp
static constexpr uint64_t Bit(E e) noexcept {
```

- **What:** What: bit mask of one enumerator.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::EnumSet::Insert`

```cpp
constexpr void Insert(E e) noexcept { bits_ |= Bit(e); }
```

- **What:** What: add an element.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::EnumSet::Erase`

```cpp
constexpr void Erase(E e) noexcept { bits_ &= ~Bit(e); }
```

- **What:** What: remove an element.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::EnumSet::Contains`

```cpp
constexpr bool Contains(E e) const noexcept { return (bits_ & Bit(e)) != 0; }
```

- **What:** What: membership test.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::EnumSet::Count`

```cpp
constexpr size_t Count() const noexcept {
```

- **What:** What: number of set elements.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::EnumSet::Empty`

```cpp
constexpr bool Empty() const noexcept { return bits_ == 0; }
```

- **What:** What: true when nothing is stored.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::EnumSet::Clear`

```cpp
constexpr void Clear() noexcept { bits_ = 0; }
```

- **What:** What: remove all elements.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations beyond the container policy, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations beyond the container policy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::EnumSet::Raw`

```cpp
constexpr uint64_t Raw() const noexcept { return bits_; }
```

- **What:** What: underlying bit mask.
- **Low-level:** Low-level: pure header code, no host verbs.
- **Cost:** Cost: no allocations, no locks.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations, no locks.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).