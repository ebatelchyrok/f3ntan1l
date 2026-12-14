# API: `sdk/include/fn/result_core.hpp`

## `fn::Result::ValPtr`

```cpp
T* ValPtr() noexcept { return reinterpret_cast<T*>(storage_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::ValPtr`

```cpp
const T* ValPtr() const noexcept { return reinterpret_cast<const T*>(storage_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::ErrPtr`

```cpp
E* ErrPtr() noexcept { return reinterpret_cast<E*>(storage_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::ErrPtr`

```cpp
const E* ErrPtr() const noexcept { return reinterpret_cast<const E*>(storage_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::DestroyActive`

```cpp
void DestroyActive() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Ok`

```cpp
static Result Ok(T val) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Err`

```cpp
static Result Err(E err, std::source_location loc = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Err`

```cpp
static Result Err(E err, std::source_location = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::MakeOk`

```cpp
static Result MakeOk(T val) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::MakeErr`

```cpp
static Result MakeErr(E err, std::source_location loc = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::MakeErr`

```cpp
static Result MakeErr(E err, std::source_location = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::__declspec`

```cpp
__declspec(noinline) static Result FromCoro(std::coroutine_handle<promise_type> h) noexcept;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::IsOk`

```cpp
constexpr bool IsOk() const noexcept { return ok_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::IsErr`

```cpp
constexpr bool IsErr() const noexcept { return !ok_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Value`

```cpp
T& Value() noexcept { FN_ASSERT(ok_, ); return *ValPtr(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Value`

```cpp
const T& Value() const noexcept { FN_ASSERT(ok_, ); return *ValPtr(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Error`

```cpp
E& Error() noexcept { FN_ASSERT(!ok_, ); return *ErrPtr(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Error`

```cpp
const E& Error() const noexcept { FN_ASSERT(!ok_, ); return *ErrPtr(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::where`

```cpp
std::source_location where() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::ValueOr`

```cpp
T ValueOr(T fallback) const& noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::ValueOr`

```cpp
T ValueOr(T fallback) && noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::OkOption`

```cpp
Option<T> OkOption() const& noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::OkOption`

```cpp
Option<T> OkOption() && noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::ErrOption`

```cpp
Option<E> ErrOption() const& noexcept(std::is_nothrow_copy_constructible_v<E>) requires std::is_copy_constructible_v<E> {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::ErrOption`

```cpp
Option<E> ErrOption() && noexcept(std::is_nothrow_move_constructible_v<E>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Map`

```cpp
template <typename FnT> auto Map(FnT&& fn) const&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Map`

```cpp
template <typename FnT> auto Map(FnT&& fn) &&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::MapErr`

```cpp
template <typename FnT> auto MapErr(FnT&& fn) const&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::MapErr`

```cpp
template <typename FnT> auto MapErr(FnT&& fn) &&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::AndThen`

```cpp
template <typename FnT> auto AndThen(FnT&& fn) const&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::AndThen`

```cpp
template <typename FnT> auto AndThen(FnT&& fn) &&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::OrElse`

```cpp
template <typename FnT> auto OrElse(FnT&& fn) const&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::OrElse`

```cpp
template <typename FnT> auto OrElse(FnT&& fn) &&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Tap`

```cpp
template <typename FnT> const Result& Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>);
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Tap`

```cpp
template <typename FnT> Result&& Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>);
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::TapErr`

```cpp
template <typename FnT> const Result& TapErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>);
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::TapErr`

```cpp
template <typename FnT> Result&& TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>);
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::ErrPtr`

```cpp
E* ErrPtr() noexcept { return reinterpret_cast<E*>(storage_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::ErrPtr`

```cpp
const E* ErrPtr() const noexcept { return reinterpret_cast<const E*>(storage_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::DestroyActive`

```cpp
void DestroyActive() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Ok`

```cpp
static constexpr Result Ok() noexcept { return Result(OkTag{}); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Err`

```cpp
static Result Err(E err, std::source_location loc = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Err`

```cpp
static Result Err(E err, std::source_location = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::MakeOk`

```cpp
static constexpr Result MakeOk() noexcept { return Result(OkTag{}); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::MakeErr`

```cpp
static Result MakeErr(E err, std::source_location loc = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::MakeErr`

```cpp
static Result MakeErr(E err, std::source_location = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::where`

```cpp
std::source_location where() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::__declspec`

```cpp
__declspec(noinline) static Result FromCoro(std::coroutine_handle<promise_type> h) noexcept;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::IsOk`

```cpp
constexpr bool IsOk() const noexcept { return ok_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::IsErr`

```cpp
constexpr bool IsErr() const noexcept { return !ok_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Value`

```cpp
void Value() const noexcept { FN_ASSERT(ok_, ); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Error`

```cpp
E& Error() noexcept { FN_ASSERT(!ok_, ); return *ErrPtr(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Error`

```cpp
const E& Error() const noexcept { FN_ASSERT(!ok_, ); return *ErrPtr(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::ErrOption`

```cpp
Option<E> ErrOption() const& noexcept(std::is_nothrow_copy_constructible_v<E>) requires std::is_copy_constructible_v<E> {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::ErrOption`

```cpp
Option<E> ErrOption() && noexcept(std::is_nothrow_move_constructible_v<E>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Map`

```cpp
template <typename FnT> auto Map(FnT&& fn) const&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Map`

```cpp
template <typename FnT> auto Map(FnT&& fn) &&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::MapErr`

```cpp
template <typename FnT> auto MapErr(FnT&& fn) const&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::MapErr`

```cpp
template <typename FnT> auto MapErr(FnT&& fn) &&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::AndThen`

```cpp
template <typename FnT> auto AndThen(FnT&& fn) const&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::AndThen`

```cpp
template <typename FnT> auto AndThen(FnT&& fn) &&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::OrElse`

```cpp
template <typename FnT> auto OrElse(FnT&& fn) const&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::OrElse`

```cpp
template <typename FnT> auto OrElse(FnT&& fn) &&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Tap`

```cpp
template <typename FnT> const Result& Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT>);
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::Tap`

```cpp
template <typename FnT> Result&& Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT>);
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::TapErr`

```cpp
template <typename FnT> const Result& TapErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>);
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::TapErr`

```cpp
template <typename FnT> Result&& TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>);
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
