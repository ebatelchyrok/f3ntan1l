# API: `sdk/include/fn/vec.hpp`

## `fn::Vec::IsInline`

```cpp
bool IsInline() const noexcept { return data_ == reinterpret_cast<const T*>(inline_buf_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::OwnIndexOf`

```cpp
uint32_t OwnIndexOf(const T& v) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::GrowAndEmplace`

```cpp
template <typename... Args> T& GrowAndEmplace(Args&&... args) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::MoveSlot`

```cpp
static void MoveSlot(T& dst, T& src) noexcept( std::is_move_assignable_v<T> ? std::is_nothrow_move_assignable_v<T> : std::is_nothrow_move_constructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Realloc`

```cpp
void Realloc(uint32_t new_cap) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Clear`

```cpp
void Clear() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Reserve`

```cpp
void Reserve(uint32_t want) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Emplace`

```cpp
template <typename... Args> T& Emplace(Args&&... args) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Push`

```cpp
void Push(const T& v) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Push`

```cpp
void Push(T&& v) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Pop`

```cpp
void Pop() {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Size`

```cpp
uint32_t Size() const noexcept { return size_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::size`

```cpp
size_t size() const noexcept { return size_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Empty`

```cpp
bool Empty() const noexcept { return size_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::empty`

```cpp
bool empty() const noexcept { return size_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Front`

```cpp
T& Front() noexcept { FN_ASSERT(size_ > 0, ); return data_[0]; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Front`

```cpp
const T& Front() const noexcept { FN_ASSERT(size_ > 0, ); return data_[0]; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Back`

```cpp
T& Back() noexcept { FN_ASSERT(size_ > 0, ); return data_[size_ - 1]; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Back`

```cpp
const T& Back() const noexcept { FN_ASSERT(size_ > 0, ); return data_[size_ - 1]; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::begin`

```cpp
T* begin() noexcept { return data_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::end`

```cpp
T* end() noexcept { return data_ + size_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::begin`

```cpp
const T* begin() const noexcept { return data_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::end`

```cpp
const T* end() const noexcept { return data_ + size_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::AsSpan`

```cpp
std::span<const T> AsSpan() const noexcept { return {data_, size_}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::AsMutSpan`

```cpp
std::span<T> AsMutSpan() noexcept { return {data_, size_}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::First`

```cpp
Option<T> First() const {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Last`

```cpp
Option<T> Last() const noexcept(std::is_nothrow_copy_constructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Contains`

```cpp
bool Contains(const T& val) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::FindIf`

```cpp
template <typename Pred> Option<T> FindIf(Pred&& pred) const noexcept( std::is_nothrow_invocable_v<Pred, const T&> && std::is_nothrow_copy_constructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::CountIf`

```cpp
template <typename Pred> uint32_t CountIf(Pred&& pred) const noexcept(std::is_nothrow_invocable_v<Pred, const T&>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::SumBy`

```cpp
template <typename ScoreFn> float SumBy(ScoreFn&& fn) const noexcept(std::is_nothrow_invocable_v<ScoreFn, const T&>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::RemoveIf`

```cpp
template <typename Pred> uint32_t RemoveIf(Pred&& pred) noexcept( std::is_nothrow_invocable_v<Pred, T&> && noexcept(MoveSlot(data_[0], data_[0]))) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Take`

```cpp
Vec<T, 16, ScratchPolicy> Take(size_t max_n) const {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::InplaceMerge`

```cpp
template <typename CompareFn> static void InplaceMerge(T* a, uint32_t lo, uint32_t mid, uint32_t hi, CompareFn& cmp) noexcept( std::is_nothrow_invocable_v<CompareFn, const T&, const T&> && std::is_nothrow_move_constructible_v<T> && noexcept
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::StableMergeSort`

```cpp
template <typename CompareFn> Vec& StableMergeSort(CompareFn&& cmp) noexcept( std::is_nothrow_invocable_v<CompareFn, const T&, const T&> && std::is_nothrow_move_constructible_v<T> && noexcept(MoveSlot(data_[0], data_[0]))) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Sort`

```cpp
template <typename CompareFn> Vec& Sort(CompareFn&& cmp) noexcept( std::is_nothrow_invocable_v<CompareFn, const T&, const T&> && std::is_nothrow_move_constructible_v<T> && noexcept(MoveSlot(data_[0], data_[0]))) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::SortBy`

```cpp
template <typename KeyFn> Vec& SortBy(KeyFn&& key_fn) noexcept( noexcept(key_fn(std::declval<const T&>()) < key_fn(std::declval<const T&>())) && std::is_nothrow_move_constructible_v<T> && noexcept(MoveSlot(data_[0], data_[0]))) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::ForEach`

```cpp
template <typename FnT> const Vec& ForEach(FnT&& fn) const noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Filter`

```cpp
template <typename Pred> Vec<T, 16, ScratchPolicy> Filter(Pred&& pred) const {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Map`

```cpp
template <typename Mapper> auto Map(Mapper&& fn) const -> Vec<std::invoke_result_t<Mapper, const T&>, 16, ScratchPolicy> {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::Any`

```cpp
template <typename Pred> bool Any(Pred&& pred) const {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::All`

```cpp
template <typename Pred> bool All(Pred&& pred) const {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::MinBy`

```cpp
template <typename ScoreFn> Option<T> MinBy(ScoreFn&& score_fn) const {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Vec::MaxBy`

```cpp
template <typename ScoreFn> Option<T> MaxBy(ScoreFn&& score_fn) const {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
