# API: `sdk/include/fn/slot_map.hpp`

## `fn::SlotMap::At`

```cpp
T *At(size_t i) noexcept { return reinterpret_cast<T *>(slots_[i].mem); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::At`

```cpp
const T *At(size_t i) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::Stale`

```cpp
bool Stale(Handle<Tag> h) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::Capacity`

```cpp
constexpr size_t Capacity() const noexcept { return N; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::Size`

```cpp
constexpr size_t Size() const noexcept { return count_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::Empty`

```cpp
constexpr bool Empty() const noexcept { return count_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::Full`

```cpp
constexpr bool Full() const noexcept { return count_ == N; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::Insert`

```cpp
Option<Handle<Tag>> Insert(const T &v) noexcept( std::is_nothrow_copy_constructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::Erase`

```cpp
bool Erase(Handle<Tag> h) noexcept(std::is_nothrow_destructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::Get`

```cpp
Option<T *> Get(Handle<Tag> h) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::Get`

```cpp
Option<const T *> Get(Handle<Tag> h) const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::Contains`

```cpp
bool Contains(Handle<Tag> h) const noexcept { return !Stale(h); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::Clear`

```cpp
void Clear() noexcept(std::is_nothrow_destructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::Iter::SkipDead`

```cpp
void SkipDead() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::Iter::Key`

```cpp
Handle<Tag> Key() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::begin`

```cpp
Iterator begin() noexcept { return Iterator(this, 0); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::end`

```cpp
Iterator end() noexcept { return Iterator(this, N); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::begin`

```cpp
ConstIterator begin() const noexcept { return ConstIterator(this, 0); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SlotMap::end`

```cpp
ConstIterator end() const noexcept { return ConstIterator(this, N); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
