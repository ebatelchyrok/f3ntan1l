# API: `sdk/include/fn/ring_buffer.hpp`

## `fn::RingBuffer::Bump`

```cpp
void Bump() noexcept { ++mut_; }
```

- **What:** What: bump the mutation generation after a mutating op.
- **Low-level:** Low-level: counter increment, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::RingBuffer::SlotAt`

```cpp
T* SlotAt(size_t phys) noexcept {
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

## `fn::RingBuffer::SlotAt`

```cpp
const T* SlotAt(size_t phys) const noexcept {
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

## `fn::RingBuffer::PhysAt`

```cpp
size_t PhysAt(size_t idx) const noexcept {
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

## `fn::RingBuffer::ElemAt`

```cpp
T& ElemAt(size_t idx) noexcept {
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

## `fn::RingBuffer::ElemAt`

```cpp
const T& ElemAt(size_t idx) const noexcept {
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

## `fn::RingBuffer::DestroyAll`

```cpp
void DestroyAll() noexcept {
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

## `fn::RingBuffer::Push`

```cpp
void Push(const T& val) noexcept(std::is_nothrow_copy_constructible_v<T>) {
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

## `fn::RingBuffer::Push`

```cpp
void Push(T&& val) noexcept(std::is_nothrow_move_constructible_v<T>) {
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

## `fn::RingBuffer::Emplace`

```cpp
template <typename... Args> T& Emplace(Args&&... args) noexcept(std::is_nothrow_constructible_v<T, Args&&...>) {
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

## `fn::RingBuffer::CopyTo`

```cpp
size_t CopyTo(std::span<T> dst) const noexcept(std::is_nothrow_copy_assignable_v<T>) {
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

## `fn::RingBuffer::Size`

```cpp
size_t Size() const noexcept { return count_; }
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

## `fn::RingBuffer::Len`

```cpp
size_t Len() const noexcept { return count_; }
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

## `fn::RingBuffer::At`

```cpp
Option<T*> At(size_t idx) noexcept {
```

- **What:** What: checked element access, empty Option when out of range.
- **Low-level:** Low-level: bounds compare, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::RingBuffer::At`

```cpp
Option<const T*> At(size_t idx) const noexcept {
```

- **What:** What: checked const element access, empty Option when out of range.
- **Low-level:** Low-level: bounds compare, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread while the buffer is not mutated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::RingBuffer::Mutation`

```cpp
uint32_t Mutation() const noexcept { return mut_; }
```

- **What:** What: mutation generation, bumps on every mutating op.
- **Low-level:** Low-level: header load, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread.
- **Unit:** uint32_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::RingBuffer::MaxCapacity`

```cpp
static constexpr size_t MaxCapacity() noexcept { return Capacity; }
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

## `fn::RingBuffer::Empty`

```cpp
bool Empty() const noexcept { return count_ == 0; }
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

## `fn::RingBuffer::Full`

```cpp
bool Full() const noexcept { return count_ == Capacity; }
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

## `fn::RingBuffer::Clear`

```cpp
void Clear() noexcept {
```

- **What:** What: destroy all elements, keep capacity.
- **Low-level:** Low-level: T dtors only, no host verbs.
- **Cost:** Cost: O(count) destructor calls, no locks.
- **Thread:** Thread: owning thread only.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(count) destructor calls, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::RingBuffer::Latest`

```cpp
const T& Latest() const {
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

## `fn::RingBuffer::Oldest`

```cpp
const T& Oldest() const {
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

## `fn::RingBuffer::begin`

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

## `fn::RingBuffer::end`

```cpp
Iterator end() noexcept { return Iterator(this, count_); }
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

## `fn::RingBuffer::begin`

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

## `fn::RingBuffer::end`

```cpp
ConstIterator end() const noexcept { return ConstIterator(this, count_); }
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

## `fn::RingBuffer::cbegin`

```cpp
ConstIterator cbegin() const noexcept { return ConstIterator(this, 0); }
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

## `fn::RingBuffer::cend`

```cpp
ConstIterator cend() const noexcept { return ConstIterator(this, count_); }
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

## `fn::RingBuffer::FindLastIf`

```cpp
template <typename Pred> Option<T> FindLastIf(Pred&& pred) const noexcept( std::is_nothrow_invocable_v<Pred, const T&> && std::is_nothrow_copy_constructible_v<T>) {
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

## `fn::RingBuffer::AverageBy`

```cpp
template <typename ScoreFn> float AverageBy(ScoreFn&& fn) const noexcept(std::is_nothrow_invocable_v<ScoreFn, const T&>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
- **Unit:** float (тип возврата)
- **Thread level:** —
- **Phase:** —
- **Price:** —
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*