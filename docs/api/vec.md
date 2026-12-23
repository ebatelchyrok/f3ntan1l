# API: `sdk/include/fn/vec.hpp`

## `fn::Vec::IsInline`

```cpp
bool IsInline() const noexcept { return data_ == reinterpret_cast<const T*>(inline_buf_); }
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

## `fn::Vec::Bump`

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

## `fn::Vec::OwnIndexOf`

```cpp
uint32_t OwnIndexOf(const T& v) const noexcept {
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

## `fn::Vec::GrowAndEmplace`

```cpp
template <typename... Args> T& GrowAndEmplace(Args&&... args) {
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

## `fn::Vec::MoveSlot`

```cpp
static void MoveSlot(T& dst, T& src) noexcept( std::is_move_assignable_v<T> ? std::is_nothrow_move_assignable_v<T> : std::is_nothrow_move_constructible_v<T>) {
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

## `fn::Vec::Realloc`

```cpp
void Realloc(uint32_t new_cap) {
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

## `fn::Vec::Clear`

```cpp
void Clear() noexcept {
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

## `fn::Vec::Reserve`

```cpp
void Reserve(uint32_t want) {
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

## `fn::Vec::Emplace`

```cpp
template <typename... Args> T& Emplace(Args&&... args) {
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

## `fn::Vec::Push`

```cpp
void Push(const T& v) {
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

## `fn::Vec::Push`

```cpp
void Push(T&& v) {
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

## `fn::Vec::Pop`

```cpp
void Pop() {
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

## `fn::Vec::Size`

```cpp
uint32_t Size() const noexcept { return size_; }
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

## `fn::Vec::size`

```cpp
size_t size() const noexcept { return size_; }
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

## `fn::Vec::Empty`

```cpp
bool Empty() const noexcept { return size_ == 0; }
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

## `fn::Vec::empty`

```cpp
bool empty() const noexcept { return size_ == 0; }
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

## `fn::Vec::Front`

```cpp
T& Front() noexcept { FN_ASSERT(size_ > 0, ); return data_[0]; }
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

## `fn::Vec::Front`

```cpp
const T& Front() const noexcept { FN_ASSERT(size_ > 0, ); return data_[0]; }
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

## `fn::Vec::Back`

```cpp
T& Back() noexcept { FN_ASSERT(size_ > 0, ); return data_[size_ - 1]; }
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

## `fn::Vec::Back`

```cpp
const T& Back() const noexcept { FN_ASSERT(size_ > 0, ); return data_[size_ - 1]; }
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

## `fn::Vec::Len`

```cpp
uint32_t Len() const noexcept { return size_; }
```

- **What:** What: live element count, fn spelling.
- **Low-level:** Low-level: header load, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread.
- **Unit:** uint32_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec::At`

```cpp
Option<T*> At(size_t i) noexcept {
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

## `fn::Vec::At`

```cpp
Option<const T*> At(size_t i) const noexcept {
```

- **What:** What: checked const element access, empty Option when out of range.
- **Low-level:** Low-level: bounds compare, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread while the vector is not mutated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec::push_back`

```cpp
void push_back(const T& v) { Push(v); }
```

- **What:** What: std spelling of Push by copy.
- **Low-level:** Low-level: forwards to Push, no host verbs.
- **Cost:** Cost: amortized O(1), no locks.
- **Thread:** Thread: owning thread only.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** amortized O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec::push_back`

```cpp
void push_back(T&& v) { Push(std::move(v)); }
```

- **What:** What: std spelling of Push by move.
- **Low-level:** Low-level: forwards to Push, no host verbs.
- **Cost:** Cost: amortized O(1), no locks.
- **Thread:** Thread: owning thread only.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** amortized O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec::data`

```cpp
T* data() noexcept { return data_; }
```

- **What:** What: raw pointer to the live range for C interop.
- **Low-level:** Low-level: header load, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec::data`

```cpp
const T* data() const noexcept { return data_; }
```

- **What:** What: const raw pointer to the live range for C interop.
- **Low-level:** Low-level: header load, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread while the vector is not mutated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec::Mutation`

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

## `fn::Vec::Insert`

```cpp
Result<void, CapacityError> Insert(size_t i, const T& v) requires std::is_copy_constructible_v<T> && std::is_move_constructible_v<T> {
```

- **What:** What: insert a copy at index shifting the tail right, OutOfRange on bad index.
- **Low-level:** Low-level: Reserve plus move-shift inline, no host verbs.
- **Cost:** Cost: O(size - i) moves, no locks.
- **Thread:** Thread: owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(size - i) moves, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec::RemoveSwap`

```cpp
Result<void, CapacityError> RemoveSwap(size_t i) noexcept( std::is_nothrow_move_assignable_v<T> || std::is_nothrow_move_constructible_v<T>) {
```

- **What:** What: remove index i by moving the last element over it, order not kept.
- **Low-level:** Low-level: one MoveSlot inline, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec::ExtendFrom`

```cpp
template <typename U> void ExtendFrom(U&& src) requires std::is_copy_constructible_v<T> {
```

- **What:** What: append every element of a range (must not alias this vector).
- **Low-level:** Low-level: Push loop, no host verbs.
- **Cost:** Cost: O(n) pushes, no locks.
- **Thread:** Thread: owning thread only.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(n) pushes, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec::RetainIf`

```cpp
template <typename Pred> uint32_t RetainIf(Pred&& pred) noexcept( std::is_nothrow_invocable_v<Pred, T&> && noexcept(MoveSlot(data_[0], data_[0]))) {
```

- **What:** What: keep elements matching pred, drop the rest in place, returns kept count.
- **Low-level:** Low-level: predicate sweep with move-compact, no host verbs.
- **Cost:** Cost: O(size) predicate calls plus moves, no locks.
- **Thread:** Thread: owning thread only.
- **Unit:** uint32_t (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(size) predicate calls plus moves, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec::begin`

```cpp
T* begin() noexcept { return data_; }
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

## `fn::Vec::end`

```cpp
T* end() noexcept { return data_ + size_; }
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

## `fn::Vec::begin`

```cpp
const T* begin() const noexcept { return data_; }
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

## `fn::Vec::end`

```cpp
const T* end() const noexcept { return data_ + size_; }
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

## `fn::Vec::AsSpan`

```cpp
std::span<const T> AsSpan() const noexcept { return {data_, size_}; }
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

## `fn::Vec::AsMutSpan`

```cpp
std::span<T> AsMutSpan() noexcept { return {data_, size_}; }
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

## `fn::Vec::First`

```cpp
Option<T> First() const {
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

## `fn::Vec::Last`

```cpp
Option<T> Last() const noexcept(std::is_nothrow_copy_constructible_v<T>) {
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

## `fn::Vec::Contains`

```cpp
bool Contains(const T& val) const noexcept {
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

## `fn::Vec::FindIf`

```cpp
template <typename Pred> Option<T> FindIf(Pred&& pred) const noexcept( std::is_nothrow_invocable_v<Pred, const T&> && std::is_nothrow_copy_constructible_v<T>) {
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

## `fn::Vec::CountIf`

```cpp
template <typename Pred> uint32_t CountIf(Pred&& pred) const noexcept(std::is_nothrow_invocable_v<Pred, const T&>) {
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

## `fn::Vec::SumBy`

```cpp
template <typename ScoreFn> float SumBy(ScoreFn&& fn) const noexcept(std::is_nothrow_invocable_v<ScoreFn, const T&>) {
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

## `fn::Vec::RemoveIf`

```cpp
template <typename Pred> uint32_t RemoveIf(Pred&& pred) noexcept( std::is_nothrow_invocable_v<Pred, T&> && noexcept(MoveSlot(data_[0], data_[0]))) {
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

## `fn::Vec::Take`

```cpp
Vec<T, 16, ScratchPolicy> Take(size_t max_n) const {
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

## `fn::Vec::InplaceMerge`

```cpp
template <typename CompareFn> static void InplaceMerge(T* a, uint32_t lo, uint32_t mid, uint32_t hi, CompareFn& cmp) noexcept( std::is_nothrow_invocable_v<CompareFn, const T&, const T&> && std::is_nothrow_move_constructible_v<T> && noexcept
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

## `fn::Vec::StableMergeSort`

```cpp
template <typename CompareFn> Vec& StableMergeSort(CompareFn&& cmp) noexcept( std::is_nothrow_invocable_v<CompareFn, const T&, const T&> && std::is_nothrow_move_constructible_v<T> && noexcept(MoveSlot(data_[0], data_[0]))) {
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

## `fn::Vec::Sort`

```cpp
template <typename CompareFn> Vec& Sort(CompareFn&& cmp) noexcept( std::is_nothrow_invocable_v<CompareFn, const T&, const T&> && std::is_nothrow_move_constructible_v<T> && noexcept(MoveSlot(data_[0], data_[0]))) {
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

## `fn::Vec::SortBy`

```cpp
template <typename KeyFn> Vec& SortBy(KeyFn&& key_fn) noexcept( noexcept(key_fn(std::declval<const T&>()) < key_fn(std::declval<const T&>())) && std::is_nothrow_move_constructible_v<T> && noexcept(MoveSlot(data_[0], data_[0]))) {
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

## `fn::Vec::ForEach`

```cpp
template <typename FnT> const Vec& ForEach(FnT&& fn) const noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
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

## `fn::Vec::Filter`

```cpp
template <typename Pred> Vec<T, 16, ScratchPolicy> Filter(Pred&& pred) const {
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

## `fn::Vec::Map`

```cpp
template <typename Mapper> auto Map(Mapper&& fn) const -> Vec<std::invoke_result_t<Mapper, const T&>, 16, ScratchPolicy> {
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

## `fn::Vec::Any`

```cpp
template <typename Pred> bool Any(Pred&& pred) const {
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

## `fn::Vec::All`

```cpp
template <typename Pred> bool All(Pred&& pred) const {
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

## `fn::Vec::MinBy`

```cpp
template <typename ScoreFn> Option<T> MinBy(ScoreFn&& score_fn) const {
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

## `fn::Vec::MaxBy`

```cpp
template <typename ScoreFn> Option<T> MaxBy(ScoreFn&& score_fn) const {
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

## `fn::Vec::CheckedIterator::Check`

```cpp
void Check() const noexcept {
```

- **What:** What: trap on use after the vector was mutated.
- **Low-level:** Low-level: generation compare, no host verbs.
- **Cost:** Cost: one branch, no locks.
- **Thread:** Thread: owning thread only.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** one branch, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec::CheckedBegin`

```cpp
CheckedIter CheckedBegin() noexcept { return CheckedIter(this, 0); }
```

- **What:** What: checked forward iterator trapping use after mutation.
- **Low-level:** Low-level: index walk with a generation snapshot, no host verbs.
- **Cost:** Cost: O(1) per step plus one generation compare, no locks.
- **Thread:** Thread: owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) per step plus one generation compare, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec::CheckedEnd`

```cpp
CheckedIter CheckedEnd() noexcept { return CheckedIter(this, size_); }
```

- **What:** What: end sentinel matching CheckedBegin().
- **Low-level:** Low-level: constant, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: owning thread only.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec::CheckedBegin`

```cpp
CheckedConstIter CheckedBegin() const noexcept { return CheckedConstIter(this, 0); }
```

- **What:** What: checked const forward iterator trapping use after mutation.
- **Low-level:** Low-level: index walk with a generation snapshot, no host verbs.
- **Cost:** Cost: O(1) per step plus one generation compare, no locks.
- **Thread:** Thread: any thread while the vector is not mutated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1) per step plus one generation compare, no locks.
- **Source:** —
- **Since:** build 11300839

## `fn::Vec::CheckedEnd`

```cpp
CheckedConstIter CheckedEnd() const noexcept { return CheckedConstIter(this, size_); }
```

- **What:** What: const end sentinel matching CheckedBegin().
- **Low-level:** Low-level: constant, no host verbs.
- **Cost:** Cost: O(1), no locks.
- **Thread:** Thread: any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1), no locks.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*