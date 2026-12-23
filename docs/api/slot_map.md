# API: `sdk/include/fn/slot_map.hpp`

## `fn::SlotMap::At`

```cpp
T *At(size_t i) noexcept { return reinterpret_cast<T *>(slots_[i].mem); }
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

## `fn::SlotMap::At`

```cpp
const T *At(size_t i) const noexcept {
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

## `fn::SlotMap::Stale`

```cpp
bool Stale(Handle<Tag> h) const noexcept {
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

## `fn::SlotMap::Capacity`

```cpp
constexpr size_t Capacity() const noexcept { return N; }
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

## `fn::SlotMap::Size`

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

## `fn::SlotMap::Len`

```cpp
constexpr size_t Len() const noexcept { return count_; }
```

- **What:** What: live element count, fn spelling.
- **Low-level:** Low-level: header load, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::SlotMap::Empty`

```cpp
constexpr bool Empty() const noexcept { return count_ == 0; }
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

## `fn::SlotMap::Full`

```cpp
constexpr bool Full() const noexcept { return count_ == N; }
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

## `fn::SlotMap::Insert`

```cpp
Option<Handle<Tag>> Insert(const T &v) noexcept( std::is_nothrow_copy_constructible_v<T>) {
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

## `fn::SlotMap::Emplace`

```cpp
template <typename... Args> Option<Handle<Tag>> Emplace(Args &&...args) noexcept( std::is_nothrow_constructible_v<T, Args &&...>) {
```

- **What:** What: build a T in a free slot and hand out a generational handle.
- **Low-level:** Low-level: placement new into the free-list head slot.
- **Cost:** Cost: O(1); null Option when full or T is not nothrow-constructible.
- **Thread:** Thread: owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1); null Option when full or T is not nothrow-constructible.
- **Source:** —
- **Since:** build 11300839

## `fn::SlotMap::Erase`

```cpp
bool Erase(Handle<Tag> h) noexcept(std::is_nothrow_destructible_v<T>) {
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

## `fn::SlotMap::Get`

```cpp
Option<T *> Get(Handle<Tag> h) noexcept {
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

## `fn::SlotMap::Get`

```cpp
Option<const T *> Get(Handle<Tag> h) const noexcept {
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

## `fn::SlotMap::Contains`

```cpp
bool Contains(Handle<Tag> h) const noexcept { return !Stale(h); }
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

## `fn::SlotMap::Get`

```cpp
Option<T *> Get(WeakRef w) noexcept { return Get(w.h); }
```

- **What:** What: resolve a weak handle to a live object, empty when stale.
- **Low-level:** Low-level: index + generation compare on the wrapped handle, no lookup.
- **Cost:** Cost: O(1), branch-predictable on live handles.
- **Thread:** Thread: owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), branch-predictable on live handles.
- **Source:** —
- **Since:** build 11300839

## `fn::SlotMap::Get`

```cpp
Option<const T *> Get(WeakRef w) const noexcept { return Get(w.h); }
```

- **What:** What: resolve a weak handle without mutable access, empty when stale.
- **Low-level:** Low-level: index + generation compare on the wrapped handle, no lookup.
- **Cost:** Cost: O(1), branch-predictable on live handles.
- **Thread:** Thread: owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), branch-predictable on live handles.
- **Source:** —
- **Since:** build 11300839

## `fn::SlotMap::Contains`

```cpp
bool Contains(WeakRef w) const noexcept { return Contains(w.h); }
```

- **What:** What: true when the weak handle still names its live object.
- **Low-level:** Low-level: index + generation compare on the wrapped handle, no lookup.
- **Cost:** Cost: O(1).
- **Thread:** Thread: owning thread only.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `fn::SlotMap::Clear`

```cpp
void Clear() noexcept(std::is_nothrow_destructible_v<T>) {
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

## `fn::SlotMap::Iter::SkipDead`

```cpp
void SkipDead() noexcept {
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

## `fn::SlotMap::Iter::Key`

```cpp
Handle<Tag> Key() const noexcept {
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

## `fn::SlotMap::begin`

```cpp
Iterator begin() noexcept { return Iterator(this, 0); }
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

## `fn::SlotMap::end`

```cpp
Iterator end() noexcept { return Iterator(this, N); }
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

## `fn::SlotMap::begin`

```cpp
ConstIterator begin() const noexcept { return ConstIterator(this, 0); }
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

## `fn::SlotMap::end`

```cpp
ConstIterator end() const noexcept { return ConstIterator(this, N); }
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