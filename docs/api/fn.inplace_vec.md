# API: `sdk/include/fn/inplace_vec.hpp`

## `fn::Describe`

```cpp
constexpr const char* Describe(CapacityError e) noexcept {
```

- **What:** What: human-readable text for the capacity error value.
- **Low-level:** Low-level: pure switch, no host verbs.
- **Cost:** Cost: no allocations, no locks, constexpr.
- **Thread:** Thread: any thread, any tick phase. Thread level: Any Phase: any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** no allocations, no locks, constexpr.
- **Source:** —
- **Since:** build 11300839

## `fn::ErrorTraits::EmptyOption`

```cpp
static constexpr CapacityError EmptyOption() noexcept { return CapacityError::OutOfRange; }
```

- **What:** What: error standing in for an empty awaited Option.
- **Low-level:** Low-level: constant, no host verbs.
- **Cost:** Cost: no allocations, no locks, constexpr.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocations, no locks, constexpr.
- **Source:** —
- **Since:** build 11300839

## `fn::ErrorTraits::OutOfMemory`

```cpp
static constexpr CapacityError OutOfMemory() noexcept { return CapacityError::Full; }
```

- **What:** What: error standing in for coroutine out-of-memory.
- **Low-level:** Low-level: constant, no host verbs.
- **Cost:** Cost: no allocations, no locks, constexpr.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** no allocations, no locks, constexpr.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::Slot`

```cpp
T* Slot(uint32_t i) noexcept { return reinterpret_cast<T*>(buf_) + i; }
```

- **What:** What: address of slot i (live or reserved), no checks.
- **Low-level:** Low-level: pointer arithmetic, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::Slot`

```cpp
const T* Slot(uint32_t i) const noexcept { return reinterpret_cast<const T*>(buf_) + i; }
```

- **What:** What: const address of slot i (live or reserved), no checks.
- **Low-level:** Low-level: pointer arithmetic, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread while the vector is not mutated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::Bump`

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

## `fn::InplaceVec::OwnIndexOf`

```cpp
uint32_t OwnIndexOf(const T& v) const noexcept {
```

- **What:** What: live index of v when it points into our own storage, else UINT32_MAX.
- **Low-level:** Low-level: address range compare, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::Clone`

```cpp
InplaceVec Clone() const noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
```

- **What:** What: explicit deep copy, fails to compile when T is not copyable.
- **Low-level:** Low-level: placement-copy inline, no host verbs.
- **Cost:** Cost: O(size) copies, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(size) copies, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::Clear`

```cpp
void Clear() noexcept {
```

- **What:** What: destroy all elements, keep storage and generation bumped.
- **Low-level:** Low-level: runs T dtors inline, no host verbs.
- **Cost:** Cost: O(size) destructor calls, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(size) destructor calls, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::Push`

```cpp
Result<void, CapacityError> Push(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
```

- **What:** What: append a copy, Full error when no slot is left.
- **Low-level:** Low-level: placement-copy inline, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::Push`

```cpp
Result<void, CapacityError> Push(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** What: append by move, Full error when no slot is left.
- **Low-level:** Low-level: placement-move inline, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::push_back`

```cpp
Result<void, CapacityError> push_back(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
```

- **What:** What: std spelling of Push (same overflow Result).
- **Low-level:** What: std spelling of Push (same overflow Result). Low-level: forwards to Push, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::push_back`

```cpp
Result<void, CapacityError> push_back(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** What: std spelling of Push by move (same overflow Result).
- **Low-level:** What: std spelling of Push by move (same overflow Result). Low-level: forwards to Push, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::Emplace`

```cpp
template <typename... Args> Result<T*, CapacityError> Emplace(Args&&... args) noexcept(std::is_nothrow_constructible_v<T, Args&&...>) {
```

- **What:** What: build an element in place, Full error when no slot is left.
- **Low-level:** Low-level: placement-new inline, no host verbs.
- **Cost:** Cost: O(1) plus the T constructor, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) plus the T constructor, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::Insert`

```cpp
Result<void, CapacityError> Insert(uint32_t i, const T& v) noexcept( std::is_nothrow_copy_constructible_v<T> && std::is_nothrow_move_constructible_v<T>) requires std::is_copy_constructible_v<T> && std::is_move_constructible_v<T> {
```

- **What:** What: insert at index shifting the tail right, Full/OutOfRange errors.
- **Low-level:** Low-level: move-shift inline, no host verbs.
- **Cost:** Cost: O(size - i) moves, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(size - i) moves, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::Pop`

```cpp
void Pop() noexcept {
```

- **What:** What: drop the last element, no-op guard via FN_ASSERT on empty.
- **Low-level:** Low-level: runs one T dtor inline, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::At`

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

## `fn::InplaceVec::At`

```cpp
Option<const T*> At(size_t i) const noexcept {
```

- **What:** What: checked const element access, empty Option when out of range.
- **Low-level:** Low-level: bounds compare, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread while the vector is not mutated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::Len`

```cpp
uint32_t Len() const noexcept { return size_; }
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

## `fn::InplaceVec::size`

```cpp
size_t size() const noexcept { return size_; }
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

## `fn::InplaceVec::Size`

```cpp
uint32_t Size() const noexcept { return size_; }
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

## `fn::InplaceVec::Capacity`

```cpp
static constexpr size_t Capacity() noexcept { return N; }
```

- **What:** What: compile-time capacity.
- **Low-level:** Low-level: constant, no host verbs.
- **Cost:** Cost: free.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** free.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::Data`

```cpp
T* Data() noexcept { return reinterpret_cast<T*>(buf_); }
```

- **What:** What: pointer to the inline base; live prefix is [0, Size()).
- **Low-level:** Low-level: header address, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread while the vector is not mutated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::Data`

```cpp
const T* Data() const noexcept { return reinterpret_cast<const T*>(buf_); }
```

- **What:** What: const pointer to the inline base.
- **Low-level:** Low-level: header address, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread while the vector is not mutated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::IsEmpty`

```cpp
bool IsEmpty() const noexcept { return size_ == 0; }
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

## `fn::InplaceVec::empty`

```cpp
bool empty() const noexcept { return size_ == 0; }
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

## `fn::InplaceVec::Front`

```cpp
T& Front() noexcept {
```

- **What:** What: first element, FN_ASSERT on empty.
- **Low-level:** Low-level: pointer deref, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::Back`

```cpp
T& Back() noexcept {
```

- **What:** What: last element, FN_ASSERT on empty.
- **Low-level:** Low-level: pointer deref, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::First`

```cpp
Option<T> First() const {
```

- **What:** What: copy of the first element, empty Option when empty.
- **Low-level:** Low-level: one copy, no host verbs.
- **Cost:** Cost: O(1) plus the T copy, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) plus the T copy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::Last`

```cpp
Option<T> Last() const noexcept(std::is_nothrow_copy_constructible_v<T>) {
```

- **What:** What: copy of the last element, empty Option when empty.
- **Low-level:** Low-level: one copy, no host verbs.
- **Cost:** Cost: O(1) plus the T copy, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) plus the T copy, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::Contains`

```cpp
bool Contains(const T& val) const noexcept {
```

- **What:** What: true when an element compares equal to val.
- **Low-level:** Low-level: linear compare, no host verbs.
- **Cost:** Cost: O(size) comparisons, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(size) comparisons, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::RemoveSwap`

```cpp
Result<void, CapacityError> RemoveSwap(uint32_t i) noexcept( std::is_nothrow_move_assignable_v<T> || std::is_nothrow_move_constructible_v<T>) {
```

- **What:** What: remove index i by moving the last element over it, order not kept.
- **Low-level:** Low-level: one move-assign inline, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::ExtendFrom`

```cpp
template <typename U> Result<void, CapacityError> ExtendFrom(U&& src) noexcept( std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
```

- **What:** What: append every element of a range, stops with Full at capacity.
- **Low-level:** Low-level: placement-copy loop inline, no host verbs.
- **Cost:** Cost: O(n) copies, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n) copies, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::RetainIf`

```cpp
template <typename Pred> uint32_t RetainIf(Pred&& pred) noexcept( std::is_nothrow_invocable_v<Pred, const T&> && (std::is_nothrow_move_assignable_v<T> || std::is_nothrow_move_constructible_v<T>)) {
```

- **What:** What: keep elements matching pred, drop the rest in place.
- **Low-level:** Low-level: predicate sweep with move-compact, no host verbs.
- **Cost:** Cost: O(size) predicate calls plus moves, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(size) predicate calls plus moves, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::Mutation`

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

## `fn::InplaceVec::BasicIterator::Check`

```cpp
void Check() const noexcept {
```

- **What:** What: trap on use after the vector was mutated.
- **Low-level:** Low-level: generation compare, no host verbs.
- **Cost:** Cost: one branch, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one branch, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::begin`

```cpp
Iterator begin() noexcept { return Iterator(this, 0); }
```

- **What:** What: checked forward iterator over live elements.
- **Low-level:** Low-level: index walk with a generation snapshot, no host verbs.
- **Cost:** Cost: O(1) per step plus one generation compare, no locks.
- **Thread:** Thread: owning thread only. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) per step plus one generation compare, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::end`

```cpp
Iterator end() noexcept { return Iterator(this, size_); }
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

## `fn::InplaceVec::begin`

```cpp
ConstIterator begin() const noexcept { return ConstIterator(this, 0); }
```

- **What:** What: checked const forward iterator over live elements.
- **Low-level:** Low-level: index walk with a generation snapshot, no host verbs.
- **Cost:** Cost: O(1) per step plus one generation compare, no locks.
- **Thread:** Thread: any thread while the vector is not mutated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) per step plus one generation compare, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::end`

```cpp
ConstIterator end() const noexcept { return ConstIterator(this, size_); }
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

## `fn::InplaceVec::cbegin`

```cpp
ConstIterator cbegin() const noexcept { return ConstIterator(this, 0); }
```

- **What:** What: const end sentinel for explicit const iteration.
- **Low-level:** Low-level: constant, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::InplaceVec::cend`

```cpp
ConstIterator cend() const noexcept { return ConstIterator(this, size_); }
```

- **What:** What: const end sentinel for explicit const iteration.
- **Low-level:** Low-level: constant, no host verbs.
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