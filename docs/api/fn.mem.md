# API: `sdk/include/fn/mem.hpp`

## `fn::QuotaPolicy::Alloc`

```cpp
static void* Alloc(size_t bytes, size_t align) {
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
- **Since:** —

## `fn::QuotaPolicy::Free`

```cpp
static void Free(void* p, size_t bytes, size_t align) noexcept {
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
- **Since:** —

## `fn::ScratchPolicy::Alloc`

```cpp
static void* Alloc(size_t bytes, size_t align) {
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
- **Since:** —

## `fn::ScratchPolicy::Free`

```cpp
static void Free(void*, size_t, size_t) noexcept {} };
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
- **Since:** —

## `fn::Allocator::Quota`

```cpp
static constexpr Allocator Quota() noexcept { return Allocator{nullptr, &kQuotaVTable}; }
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
- **Since:** —

## `fn::Allocator::Scratch`

```cpp
static constexpr Allocator Scratch() noexcept { return Allocator{nullptr, &kScratchVTable}; }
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
- **Since:** —

## `fn::Allocator::IsValid`

```cpp
constexpr bool IsValid() const noexcept { return vt != nullptr && vt->alloc != nullptr; }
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
- **Since:** —

## `fn::Allocator::Alloc`

```cpp
void* Alloc(size_t sz, size_t al = alignof(std::max_align_t)) const noexcept {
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
- **Since:** —

## `fn::Allocator::Free`

```cpp
void Free(void* p, size_t sz, size_t al = alignof(std::max_align_t)) const noexcept {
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
- **Since:** —

## `fn::Allocator::Create`

```cpp
template <typename T, typename... Args> T* Create(Args&&... args) const noexcept {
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
- **Since:** —

## `fn::Allocator::Destroy`

```cpp
template <typename T> void Destroy(T* p) const noexcept {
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
- **Since:** —

## `fn::Slab::At`

```cpp
T *At(size_t i) noexcept {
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
- **Since:** —

## `fn::Slab::Clear`

```cpp
void Clear() noexcept {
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
- **Since:** —

## `fn::Slab::Emplace`

```cpp
template <typename... Args> T *Emplace(Args &&...args) noexcept( std::is_nothrow_constructible_v<T, Args &&...>) {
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
- **Since:** —

## `fn::Slab::Free`

```cpp
void Free(T *p) noexcept {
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
- **Since:** —

## `fn::Slab::Size`

```cpp
constexpr size_t Size() const noexcept { return live_; }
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
- **Since:** —

## `fn::Slab::Capacity`

```cpp
static constexpr size_t Capacity() noexcept { return N; }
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
- **Since:** —

## `fn::Slab::Empty`

```cpp
constexpr bool Empty() const noexcept { return live_ == 0; }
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
- **Since:** —

## `fn::Slab::Full`

```cpp
constexpr bool Full() const noexcept { return live_ >= N; }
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
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).