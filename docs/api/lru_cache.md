# API: `sdk/include/fn/lru_cache.hpp`

## `fn::LruCache::KeyAt`

```cpp
K *KeyAt(uint32_t s) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::KeyAt`

```cpp
const K *KeyAt(uint32_t s) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::ValAt`

```cpp
V *ValAt(uint32_t s) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::ValAt`

```cpp
const V *ValAt(uint32_t s) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::KeyEq`

```cpp
static bool KeyEq(const K &a, const K &b) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::FindCell`

```cpp
size_t FindCell(const K &key, uint64_t h) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::CellForInsert`

```cpp
size_t CellForInsert(uint64_t h, const K &key) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::Unlink`

```cpp
void Unlink(uint32_t s) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::PushFront`

```cpp
void PushFront(uint32_t s) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::MoveToFront`

```cpp
void MoveToFront(uint32_t s) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::DropCell`

```cpp
void DropCell(size_t cell) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::Capacity`

```cpp
constexpr size_t Capacity() const noexcept { return N; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::Size`

```cpp
constexpr size_t Size() const noexcept { return count_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::Empty`

```cpp
constexpr bool Empty() const noexcept { return count_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::Full`

```cpp
constexpr bool Full() const noexcept { return count_ == N; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::Get`

```cpp
Option<V *> Get(const K &key) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::Get`

```cpp
Option<const V *> Get(const K &key) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::Contains`

```cpp
bool Contains(const K &key) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::Put`

```cpp
bool Put(const K &key, const V &val) noexcept( std::is_nothrow_copy_constructible_v<K> && std::is_nothrow_copy_constructible_v<V>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::Remove`

```cpp
bool Remove(const K &key) noexcept(std::is_nothrow_destructible_v<K> && std::is_nothrow_destructible_v<V>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::Clear`

```cpp
void Clear() noexcept(std::is_nothrow_destructible_v<K> && std::is_nothrow_destructible_v<V>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::Iter::Key`

```cpp
const K &Key() const noexcept { return *m_->KeyAt(s_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::begin`

```cpp
Iterator begin() noexcept { return Iterator(this, head_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::end`

```cpp
Iterator end() noexcept { return Iterator(this, kEnd); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::begin`

```cpp
ConstIterator begin() const noexcept { return ConstIterator(this, head_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::end`

```cpp
ConstIterator end() const noexcept { return ConstIterator(this, kEnd); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::Newest`

```cpp
Option<const K *> Newest() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::LruCache::Oldest`

```cpp
Option<const K *> Oldest() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
