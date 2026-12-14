# API: `sdk/include/fn/fixed.hpp`

## `fn::FixedMap::Bucket::Key`

```cpp
K *Key() noexcept { return reinterpret_cast<K *>(key_buf); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::Bucket::Key`

```cpp
const K *Key() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::Bucket::Val`

```cpp
V *Val() noexcept { return reinterpret_cast<V *>(val_buf); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::Bucket::Val`

```cpp
const V *Val() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::StartIdx`

```cpp
static size_t StartIdx(const K &key) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::KeyEq`

```cpp
static bool KeyEq(const K &a, const K &b) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::ProbeFor`

```cpp
Probe ProbeFor(const K &key) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::Clear`

```cpp
void Clear() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::Find`

```cpp
V *Find(const K &key) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::Find`

```cpp
const V *Find(const K &key) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::Contains`

```cpp
bool Contains(const K &key) const noexcept { return Find(key) != nullptr; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::InsertOrAssign`

```cpp
V *InsertOrAssign(const K &key, const V &val) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::InsertOrAssign`

```cpp
V *InsertOrAssign(const K &key, V &&val) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::Remove`

```cpp
bool Remove(const K &key) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::GetOr`

```cpp
V GetOr(const K &key, V fallback) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::Size`

```cpp
constexpr size_t Size() const noexcept { return count_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::Capacity`

```cpp
static constexpr size_t Capacity() noexcept { return N; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::Empty`

```cpp
constexpr bool Empty() const noexcept { return count_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedMap::Full`

```cpp
constexpr bool Full() const noexcept { return count_ >= N; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedStack::At`

```cpp
T *At(size_t i) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedStack::Clear`

```cpp
void Clear() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedStack::Push`

```cpp
bool Push(const T &v) noexcept(std::is_nothrow_copy_constructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedStack::Push`

```cpp
bool Push(T &&v) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedStack::Emplace`

```cpp
template <typename... Args> T *Emplace(Args &&...args) noexcept( std::is_nothrow_constructible_v<T, Args &&...>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedStack::Pop`

```cpp
bool Pop() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedStack::Top`

```cpp
T *Top() noexcept { return size_ == 0 ? nullptr : At(size_ - 1); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedStack::Top`

```cpp
const T *Top() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedStack::begin`

```cpp
T *begin() noexcept { return reinterpret_cast<T *>(buf_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedStack::end`

```cpp
T *end() noexcept { return reinterpret_cast<T *>(buf_) + size_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedStack::begin`

```cpp
const T *begin() const noexcept { return reinterpret_cast<const T *>(buf_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedStack::end`

```cpp
const T *end() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedStack::Size`

```cpp
constexpr size_t Size() const noexcept { return size_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedStack::Capacity`

```cpp
static constexpr size_t Capacity() noexcept { return N; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedStack::Empty`

```cpp
constexpr bool Empty() const noexcept { return size_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedStack::Full`

```cpp
constexpr bool Full() const noexcept { return size_ >= N; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedQueue::At`

```cpp
T *At(size_t logical) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedQueue::At`

```cpp
const T *At(size_t logical) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedQueue::Clear`

```cpp
void Clear() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedQueue::PushBack`

```cpp
bool PushBack(const T &v) noexcept(std::is_nothrow_copy_constructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedQueue::PushBack`

```cpp
bool PushBack(T &&v) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedQueue::EmplaceBack`

```cpp
template <typename... Args> T *EmplaceBack(Args &&...args) noexcept( std::is_nothrow_constructible_v<T, Args &&...>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedQueue::PopFront`

```cpp
bool PopFront() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedQueue::Front`

```cpp
T *Front() noexcept { return size_ == 0 ? nullptr : At(0); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedQueue::Front`

```cpp
const T *Front() const noexcept { return size_ == 0 ? nullptr : At(0); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedQueue::Back`

```cpp
T *Back() noexcept { return size_ == 0 ? nullptr : At(size_ - 1); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedQueue::Back`

```cpp
const T *Back() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedQueue::Size`

```cpp
constexpr size_t Size() const noexcept { return size_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedQueue::Capacity`

```cpp
static constexpr size_t Capacity() noexcept { return N; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedQueue::Empty`

```cpp
constexpr bool Empty() const noexcept { return size_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FixedQueue::Full`

```cpp
constexpr bool Full() const noexcept { return size_ >= N; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
