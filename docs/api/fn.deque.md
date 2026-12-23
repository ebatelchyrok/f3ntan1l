# API: `sdk/include/fn/deque.hpp`

## `fn::Deque::Phys`

```cpp
uint32_t Phys(uint32_t i) const noexcept { return (head_ + i) & (cap_ - 1); }
```

- **What:** What: physical slot of logical index i, no checks.
- **Low-level:** Low-level: masked add (capacity stays pow2), no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::Bump`

```cpp
void Bump() noexcept { ++mut_; }
```

- **What:** What: bump the mutation generation after a mutating op.
- **Low-level:** Low-level: counter increment, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::Realloc`

```cpp
void Realloc(uint32_t new_cap) {
```

- **What:** What: move all elements onto a bigger pow2 buffer.
- **Low-level:** Low-level: policy Alloc/Free plus moves, no host verbs.
- **Cost:** Cost: O(count) moves, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(count) moves, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::GrowBack`

```cpp
template <typename... Args> T& GrowBack(Args&&... args) {
```

- **What:** What: grow the buffer and append the new element, building it BEFORE
- **Low-level:** Low-level: policy Alloc/Free plus moves, no host verbs.
- **Cost:** Cost: O(count) moves on growth, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(count) moves on growth, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::GrowFront`

```cpp
template <typename... Args> T& GrowFront(Args&&... args) {
```

- **What:** What: grow the buffer and prepend the new element, building it BEFORE
- **Low-level:** Low-level: policy Alloc/Free plus moves, no host verbs.
- **Cost:** Cost: O(count) moves on growth, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(count) moves on growth, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::Clone`

```cpp
Deque Clone() const noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
```

- **What:** What: explicit deep copy, fails to compile when T is not copyable.
- **Low-level:** Low-level: policy Alloc plus placement-copy, no host verbs.
- **Cost:** Cost: O(count) copies plus one allocation, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(count) copies plus one allocation, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::Clear`

```cpp
void Clear() noexcept {
```

- **What:** What: destroy all elements, keep the buffer for reuse.
- **Low-level:** Low-level: T dtors only, no host verbs.
- **Cost:** Cost: O(count) destructor calls, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(count) destructor calls, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::Reserve`

```cpp
void Reserve(uint32_t want) {
```

- **What:** What: grow the buffer to at least want slots (pow2 rounded).
- **Low-level:** Low-level: policy Alloc/Free plus moves, no host verbs.
- **Cost:** Cost: O(count) moves on growth, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(count) moves on growth, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::PushBack`

```cpp
void PushBack(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
```

- **What:** What: append at the back, growing the buffer when full.
- **Low-level:** Low-level: placement-copy plus policy growth, no host verbs.
- **Cost:** Cost: amortized O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** amortized O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::PushBack`

```cpp
void PushBack(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** What: append at the back by move, growing the buffer when full.
- **Low-level:** Low-level: placement-move plus policy growth, no host verbs.
- **Cost:** Cost: amortized O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** amortized O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::push_back`

```cpp
void push_back(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
```

- **What:** What: std spelling of PushBack.
- **Low-level:** Low-level: forwards to PushBack, no host verbs.
- **Cost:** Cost: amortized O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** amortized O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::push_back`

```cpp
void push_back(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** What: std spelling of PushBack by move.
- **Low-level:** Low-level: forwards to PushBack, no host verbs.
- **Cost:** Cost: amortized O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** amortized O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::PushFront`

```cpp
void PushFront(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
```

- **What:** What: prepend at the front, growing the buffer when full.
- **Low-level:** Low-level: placement-copy plus policy growth, no host verbs.
- **Cost:** Cost: amortized O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** amortized O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::PushFront`

```cpp
void PushFront(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** What: prepend at the front by move, growing the buffer when full.
- **Low-level:** Low-level: placement-move plus policy growth, no host verbs.
- **Cost:** Cost: amortized O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** amortized O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::push_front`

```cpp
void push_front(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
```

- **What:** What: std spelling of PushFront.
- **Low-level:** Low-level: forwards to PushFront, no host verbs.
- **Cost:** Cost: amortized O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** amortized O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::push_front`

```cpp
void push_front(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** What: std spelling of PushFront by move.
- **Low-level:** Low-level: forwards to PushFront, no host verbs.
- **Cost:** Cost: amortized O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** amortized O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::EmplaceBack`

```cpp
template <typename... Args> T& EmplaceBack(Args&&... args) noexcept(std::is_nothrow_constructible_v<T, Args&&...>) {
```

- **What:** What: build at the back in place, growing the buffer when full.
- **Low-level:** Low-level: placement-new plus policy growth, no host verbs.
- **Cost:** Cost: amortized O(1) plus the T constructor, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** amortized O(1) plus the T constructor, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::EmplaceFront`

```cpp
template <typename... Args> T& EmplaceFront(Args&&... args) noexcept(std::is_nothrow_constructible_v<T, Args&&...>) {
```

- **What:** What: build at the front in place, growing the buffer when full.
- **Low-level:** Low-level: placement-new plus policy growth, no host verbs.
- **Cost:** Cost: amortized O(1) plus the T constructor, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** amortized O(1) plus the T constructor, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::PopBack`

```cpp
void PopBack() noexcept {
```

- **What:** What: drop the back element, FN_ASSERT on empty.
- **Low-level:** Low-level: one T dtor, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::PopFront`

```cpp
void PopFront() noexcept {
```

- **What:** What: drop the front element, FN_ASSERT on empty.
- **Low-level:** Low-level: one T dtor, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::At`

```cpp
Option<T*> At(size_t i) noexcept {
```

- **What:** What: checked element access, empty Option when out of range.
- **Low-level:** Low-level: bounds compare, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::At`

```cpp
Option<const T*> At(size_t i) const noexcept {
```

- **What:** What: checked const element access, empty Option when out of range.
- **Low-level:** Low-level: bounds compare, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread while the deque is not mutated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::Front`

```cpp
T& Front() noexcept {
```

- **What:** What: front element, FN_ASSERT on empty.
- **Low-level:** Low-level: head deref, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::Back`

```cpp
T& Back() noexcept {
```

- **What:** What: back element, FN_ASSERT on empty.
- **Low-level:** Low-level: masked tail deref, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::Len`

```cpp
uint32_t Len() const noexcept { return count_; }
```

- **What:** What: live element count, fn spelling.
- **Low-level:** Low-level: header load, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::size`

```cpp
size_t size() const noexcept { return count_; }
```

- **What:** What: live element count, std spelling.
- **Low-level:** Low-level: header load, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::Size`

```cpp
uint32_t Size() const noexcept { return count_; }
```

- **What:** What: live element count, sized spelling.
- **Low-level:** Low-level: header load, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::Capacity`

```cpp
uint32_t Capacity() const noexcept { return cap_; }
```

- **What:** What: allocated slots (always pow2 once allocated).
- **Low-level:** Low-level: header load, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::IsEmpty`

```cpp
bool IsEmpty() const noexcept { return count_ == 0; }
```

- **What:** What: true when no elements are live, fn spelling.
- **Low-level:** Low-level: header compare, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::empty`

```cpp
bool empty() const noexcept { return count_ == 0; }
```

- **What:** What: true when no elements are live, std spelling.
- **Low-level:** Low-level: header compare, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::Mutation`

```cpp
uint32_t Mutation() const noexcept { return mut_; }
```

- **What:** What: mutation generation, bumps on every mutating op.
- **Low-level:** Low-level: header load, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::BasicIterator::Check`

```cpp
void Check() const noexcept {
```

- **What:** What: trap on use after the deque was mutated.
- **Low-level:** Low-level: generation compare, no host verbs.
- **Cost:** Cost: one branch, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one branch, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::begin`

```cpp
Iterator begin() noexcept { return Iterator(this, 0); }
```

- **What:** What: checked forward iterator over logical order.
- **Low-level:** Low-level: index walk with a generation snapshot, no host verbs.
- **Cost:** Cost: O(1) per step plus one generation compare, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) per step plus one generation compare, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::end`

```cpp
Iterator end() noexcept { return Iterator(this, count_); }
```

- **What:** What: end sentinel matching begin().
- **Low-level:** Low-level: constant, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::begin`

```cpp
ConstIterator begin() const noexcept { return ConstIterator(this, 0); }
```

- **What:** What: checked const forward iterator over logical order.
- **Low-level:** Low-level: index walk with a generation snapshot, no host verbs.
- **Cost:** Cost: O(1) per step plus one generation compare, no locks.
- **Thread:** Thread: any thread while the deque is not mutated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) per step plus one generation compare, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::end`

```cpp
ConstIterator end() const noexcept { return ConstIterator(this, count_); }
```

- **What:** What: const end sentinel matching begin().
- **Low-level:** Low-level: constant, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::cbegin`

```cpp
ConstIterator cbegin() const noexcept { return ConstIterator(this, 0); }
```

- **What:** What: const begin for explicit const iteration.
- **Low-level:** Low-level: forwards to begin, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread while the deque is not mutated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Deque::cend`

```cpp
ConstIterator cend() const noexcept { return ConstIterator(this, count_); }
```

- **What:** What: const end for explicit const iteration.
- **Low-level:** Low-level: forwards to end, no host verbs.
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