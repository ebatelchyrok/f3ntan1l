# API: `sdk/include/fn/deque.hpp`

## `fn::Deque::Phys`

```cpp
uint32_t Phys(uint32_t i) const noexcept { return (head_ + i) & (cap_ - 1); }
```

- **What:** physical slot of logical index i, no checks.
- **Low-level:** masked add (capacity stays pow2), no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::Bump`

```cpp
void Bump() noexcept { ++mut_; }
```

- **What:** bump the mutation generation after a mutating op.
- **Low-level:** counter increment, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::Realloc`

```cpp
void Realloc(uint32_t new_cap) {
```

- **What:** move all elements onto a bigger pow2 buffer.
- **Low-level:** policy Alloc/Free plus moves, no host verbs.
- **Cost:** O(count) moves, no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(count) moves, no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::GrowBack`

```cpp
template <typename... Args> T& GrowBack(Args&&... args) {
```

- **What:** grow the buffer and append the new element, building it BEFORE relocating the old ones (the new value may alias *this, e.g. PushBack(Front())).
- **Low-level:** policy Alloc/Free plus moves, no host verbs.
- **Cost:** O(count) moves on growth, no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(count) moves on growth, no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::GrowFront`

```cpp
template <typename... Args> T& GrowFront(Args&&... args) {
```

- **What:** grow the buffer and prepend the new element, building it BEFORE relocating the old ones (the new value may alias *this, e.g. PushFront(Back())).
- **Low-level:** policy Alloc/Free plus moves, no host verbs.
- **Cost:** O(count) moves on growth, no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(count) moves on growth, no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::Clone`

```cpp
Deque Clone() const noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
```

- **What:** explicit deep copy, fails to compile when T is not copyable.
- **Low-level:** policy Alloc plus placement-copy, no host verbs.
- **Cost:** O(count) copies plus one allocation, no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Heavy — O(count) copies plus one allocation, no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::Clear`

```cpp
void Clear() noexcept {
```

- **What:** destroy all elements, keep the buffer for reuse.
- **Low-level:** T dtors only, no host verbs.
- **Cost:** O(count) destructor calls, no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(count) destructor calls, no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::Reserve`

```cpp
void Reserve(uint32_t want) {
```

- **What:** grow the buffer to at least want slots (pow2 rounded).
- **Low-level:** policy Alloc/Free plus moves, no host verbs.
- **Cost:** O(count) moves on growth, no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(count) moves on growth, no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::PushBack`

```cpp
void PushBack(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
```

- **What:** append at the back, growing the buffer when full.
- **Low-level:** placement-copy plus policy growth, no host verbs.
- **Cost:** amortized O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — amortized O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::PushBack`

```cpp
void PushBack(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** append at the back by move, growing the buffer when full.
- **Low-level:** placement-move plus policy growth, no host verbs.
- **Cost:** amortized O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — amortized O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::push_back`

```cpp
void push_back(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
```

- **What:** std spelling of PushBack.
- **Low-level:** forwards to PushBack, no host verbs.
- **Cost:** amortized O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — amortized O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::push_back`

```cpp
void push_back(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** std spelling of PushBack by move.
- **Low-level:** forwards to PushBack, no host verbs.
- **Cost:** amortized O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — amortized O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::PushFront`

```cpp
void PushFront(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
```

- **What:** prepend at the front, growing the buffer when full.
- **Low-level:** placement-copy plus policy growth, no host verbs.
- **Cost:** amortized O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — amortized O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::PushFront`

```cpp
void PushFront(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** prepend at the front by move, growing the buffer when full.
- **Low-level:** placement-move plus policy growth, no host verbs.
- **Cost:** amortized O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — amortized O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::push_front`

```cpp
void push_front(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
```

- **What:** std spelling of PushFront.
- **Low-level:** forwards to PushFront, no host verbs.
- **Cost:** amortized O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — amortized O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::push_front`

```cpp
void push_front(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** std spelling of PushFront by move.
- **Low-level:** forwards to PushFront, no host verbs.
- **Cost:** amortized O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — amortized O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::EmplaceBack`

```cpp
template <typename... Args> T& EmplaceBack(Args&&... args) noexcept(std::is_nothrow_constructible_v<T, Args&&...>) {
```

- **What:** build at the back in place, growing the buffer when full.
- **Low-level:** placement-new plus policy growth, no host verbs.
- **Cost:** amortized O(1) plus the T constructor, no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — amortized O(1) plus the T constructor, no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::EmplaceFront`

```cpp
template <typename... Args> T& EmplaceFront(Args&&... args) noexcept(std::is_nothrow_constructible_v<T, Args&&...>) {
```

- **What:** build at the front in place, growing the buffer when full.
- **Low-level:** placement-new plus policy growth, no host verbs.
- **Cost:** amortized O(1) plus the T constructor, no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — amortized O(1) plus the T constructor, no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::PopBack`

```cpp
void PopBack() noexcept {
```

- **What:** drop the back element, FN_ASSERT on empty.
- **Low-level:** one T dtor, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::PopFront`

```cpp
void PopFront() noexcept {
```

- **What:** drop the front element, FN_ASSERT on empty.
- **Low-level:** one T dtor, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::At`

```cpp
Option<T*> At(size_t i) noexcept {
```

- **What:** checked element access, empty Option when out of range.
- **Low-level:** bounds compare, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::At`

```cpp
Option<const T*> At(size_t i) const noexcept {
```

- **What:** checked const element access, empty Option when out of range.
- **Low-level:** bounds compare, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** any thread while the deque is not mutated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::Front`

```cpp
T& Front() noexcept {
```

- **What:** front element, FN_ASSERT on empty.
- **Low-level:** head deref, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::Back`

```cpp
T& Back() noexcept {
```

- **What:** back element, FN_ASSERT on empty.
- **Low-level:** masked tail deref, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::Len`

```cpp
uint32_t Len() const noexcept { return count_; }
```

- **What:** live element count, fn spelling.
- **Low-level:** header load, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::size`

```cpp
size_t size() const noexcept { return count_; }
```

- **What:** live element count, std spelling.
- **Low-level:** header load, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::Size`

```cpp
uint32_t Size() const noexcept { return count_; }
```

- **What:** live element count, sized spelling.
- **Low-level:** header load, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::Capacity`

```cpp
uint32_t Capacity() const noexcept { return cap_; }
```

- **What:** allocated slots (always pow2 once allocated).
- **Low-level:** header load, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::IsEmpty`

```cpp
bool IsEmpty() const noexcept { return count_ == 0; }
```

- **What:** true when no elements are live, fn spelling.
- **Low-level:** header compare, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::empty`

```cpp
bool empty() const noexcept { return count_ == 0; }
```

- **What:** true when no elements are live, std spelling.
- **Low-level:** header compare, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::Mutation`

```cpp
uint32_t Mutation() const noexcept { return mut_; }
```

- **What:** mutation generation, bumps on every mutating op.
- **Low-level:** header load, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::BasicIterator::Check`

```cpp
void Check() const noexcept {
```

- **What:** trap on use after the deque was mutated.
- **Low-level:** generation compare, no host verbs.
- **Cost:** one branch, no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — one branch, no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::begin`

```cpp
Iterator begin() noexcept { return Iterator(this, 0); }
```

- **What:** checked forward iterator over logical order.
- **Low-level:** index walk with a generation snapshot, no host verbs.
- **Cost:** O(1) per step plus one generation compare, no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) per step plus one generation compare, no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::end`

```cpp
Iterator end() noexcept { return Iterator(this, count_); }
```

- **What:** end sentinel matching begin().
- **Low-level:** constant, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::begin`

```cpp
ConstIterator begin() const noexcept { return ConstIterator(this, 0); }
```

- **What:** checked const forward iterator over logical order.
- **Low-level:** index walk with a generation snapshot, no host verbs.
- **Cost:** O(1) per step plus one generation compare, no locks.
- **Thread:** any thread while the deque is not mutated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) per step plus one generation compare, no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::end`

```cpp
ConstIterator end() const noexcept { return ConstIterator(this, count_); }
```

- **What:** const end sentinel matching begin().
- **Low-level:** constant, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::cbegin`

```cpp
ConstIterator cbegin() const noexcept { return ConstIterator(this, 0); }
```

- **What:** const begin for explicit const iteration.
- **Low-level:** forwards to begin, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** any thread while the deque is not mutated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

## `fn::Deque::cend`

```cpp
ConstIterator cend() const noexcept { return ConstIterator(this, count_); }
```

- **What:** const end for explicit const iteration.
- **Low-level:** forwards to end, no host verbs.
- **Cost:** O(1), no locks.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1), no locks.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).