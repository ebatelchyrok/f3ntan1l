# API: `sdk/include/fn/result_core.hpp`

## `fn::Result::ValPtr`

```cpp
T* ValPtr() noexcept { return reinterpret_cast<T*>(storage_); }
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

## `fn::Result::ValPtr`

```cpp
const T* ValPtr() const noexcept { return reinterpret_cast<const T*>(storage_); }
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

## `fn::Result::ErrPtr`

```cpp
E* ErrPtr() noexcept { return reinterpret_cast<E*>(storage_); }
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

## `fn::Result::ErrPtr`

```cpp
const E* ErrPtr() const noexcept { return reinterpret_cast<const E*>(storage_); }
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

## `fn::Result::DestroyActive`

```cpp
void DestroyActive() noexcept {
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

## `fn::Result::Ok`

```cpp
static Result Ok(T val) noexcept(std::is_nothrow_move_constructible_v<T>) {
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

## `fn::Result::Err`

```cpp
static Result Err(E err, std::source_location loc = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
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

## `fn::Result::Err`

```cpp
static Result Err(E err, std::source_location = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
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

## `fn::Result::MakeOk`

```cpp
static Result MakeOk(T val) noexcept(std::is_nothrow_move_constructible_v<T>) {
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

## `fn::Result::MakeErr`

```cpp
static Result MakeErr(E err, std::source_location loc = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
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

## `fn::Result::MakeErr`

```cpp
static Result MakeErr(E err, std::source_location = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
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

## `fn::Result::FromCoro`

```cpp
FN_NOINLINE static Result FromCoro(std::coroutine_handle<promise_type> h) noexcept;
```

- **What:** What: drain a Result coroutine ramp into a value (CoroCarrier conversion).
- **Low-level:** Low-level: coroutine_handle resume/destroy; frame via detail::CoroFrameAlloc.
- **Cost:** Cost: zero (one resume + destroy, no allocation).
- **Thread:** Thread: any (synchronous ramp: resumes inline on the caller thread). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (one resume + destroy, no allocation).
- **Source:** —
- **Since:** build 11300839

## `fn::Result::IsOk`

```cpp
constexpr bool IsOk() const noexcept { return ok_; }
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

## `fn::Result::IsErr`

```cpp
constexpr bool IsErr() const noexcept { return !ok_; }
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

## `fn::Result::Value`

```cpp
T& Value() noexcept { FN_ASSERT(ok_, ); return *ValPtr(); }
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

## `fn::Result::Value`

```cpp
const T& Value() const noexcept { FN_ASSERT(ok_, ); return *ValPtr(); }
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

## `fn::Result::Error`

```cpp
E& Error() noexcept { FN_ASSERT(!ok_, ); return *ErrPtr(); }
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

## `fn::Result::Error`

```cpp
const E& Error() const noexcept { FN_ASSERT(!ok_, ); return *ErrPtr(); }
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

## `fn::Result::where`

```cpp
std::source_location where() const noexcept {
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

## `fn::Result::ValueOr`

```cpp
T ValueOr(T fallback) const& noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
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

## `fn::Result::ValueOr`

```cpp
T ValueOr(T fallback) && noexcept(std::is_nothrow_move_constructible_v<T>) {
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

## `fn::Result::OkOption`

```cpp
Option<T> OkOption() const& noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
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

## `fn::Result::OkOption`

```cpp
Option<T> OkOption() && noexcept(std::is_nothrow_move_constructible_v<T>) {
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

## `fn::Result::ErrOption`

```cpp
Option<E> ErrOption() const& noexcept(std::is_nothrow_copy_constructible_v<E>) requires std::is_copy_constructible_v<E> {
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

## `fn::Result::ErrOption`

```cpp
Option<E> ErrOption() && noexcept(std::is_nothrow_move_constructible_v<E>) {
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

## `fn::Result::Map`

```cpp
template <typename FnT> auto Map(FnT&& fn) const&;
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

## `fn::Result::Map`

```cpp
template <typename FnT> auto Map(FnT&& fn) &&;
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

## `fn::Result::MapErr`

```cpp
template <typename FnT> auto MapErr(FnT&& fn) const&;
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

## `fn::Result::MapErr`

```cpp
template <typename FnT> auto MapErr(FnT&& fn) &&;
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

## `fn::Result::AndThen`

```cpp
template <typename FnT> auto AndThen(FnT&& fn) const&;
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

## `fn::Result::AndThen`

```cpp
template <typename FnT> auto AndThen(FnT&& fn) &&;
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

## `fn::Result::OrElse`

```cpp
template <typename FnT> auto OrElse(FnT&& fn) const&;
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

## `fn::Result::OrElse`

```cpp
template <typename FnT> auto OrElse(FnT&& fn) &&;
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

## `fn::Result::Tap`

```cpp
template <typename FnT> const Result& Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>);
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

## `fn::Result::Tap`

```cpp
template <typename FnT> Result&& Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>);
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

## `fn::Result::TapErr`

```cpp
template <typename FnT> const Result& TapErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>);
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

## `fn::Result::TapErr`

```cpp
template <typename FnT> Result&& TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>);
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

## `fn::Result::Inspect`

```cpp
template <typename FnT> const Result& Inspect(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
```

- **What:** What: observe the value without changing it (Tap alias, SAM-184).
- **Low-level:** Low-level: none (direct call).
- **Cost:** Cost: zero.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero.
- **Source:** —
- **Since:** build 11300839

## `fn::Result::Inspect`

```cpp
template <typename FnT> Result&& Inspect(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>) {
```

- **What:** What: observe the value without changing it (Tap alias, SAM-184).
- **Low-level:** Low-level: none (direct call).
- **Cost:** Cost: zero.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero.
- **Source:** —
- **Since:** build 11300839

## `fn::Result::InspectErr`

```cpp
template <typename FnT> const Result& InspectErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>) {
```

- **What:** What: observe the error without changing it (TapErr alias, SAM-184).
- **Low-level:** Low-level: none (direct call).
- **Cost:** Cost: zero.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero.
- **Source:** —
- **Since:** build 11300839

## `fn::Result::InspectErr`

```cpp
template <typename FnT> Result&& InspectErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>) {
```

- **What:** What: observe the error without changing it (TapErr alias, SAM-184).
- **Low-level:** Low-level: none (direct call).
- **Cost:** Cost: zero.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero.
- **Source:** —
- **Since:** build 11300839

## `fn::Result::Ok`

```cpp
Option<T> Ok() const& { return OkOption(); }
```

- **What:** What: value as Option (Some on Ok, empty on Err).
- **Low-level:** Low-level: none (small copy/move).
- **Cost:** Cost: one move/copy of T.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one move/copy of T.
- **Source:** —
- **Since:** build 11300839

## `fn::Result::Ok`

```cpp
Option<T> Ok() && { return std::move(*this).OkOption(); }
```

- **What:** What: value as Option (Some on Ok, empty on Err).
- **Low-level:** Low-level: none (small copy/move).
- **Cost:** Cost: one move/copy of T.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one move/copy of T.
- **Source:** —
- **Since:** build 11300839

## `fn::Result::Err`

```cpp
Option<E> Err() const& { return ErrOption(); }
```

- **What:** What: error as Option (Some on Err, empty on Ok).
- **Low-level:** Low-level: none (small copy/move).
- **Cost:** Cost: one move/copy of E.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one move/copy of E.
- **Source:** —
- **Since:** build 11300839

## `fn::Result::Err`

```cpp
Option<E> Err() && { return std::move(*this).ErrOption(); }
```

- **What:** What: error as Option (Some on Err, empty on Ok).
- **Low-level:** Low-level: none (small copy/move).
- **Cost:** Cost: one move/copy of E.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one move/copy of E.
- **Source:** —
- **Since:** build 11300839

## `fn::Result::Filter`

```cpp
template <typename PredT, typename MakeErrT> Result Filter(PredT&& pred, MakeErrT&& make_err) const&;
```

- **What:** What: keep Ok only if pred holds, else Err(make_err(value)) (SAM-184).
- **Low-level:** Low-level: none (direct call).
- **Cost:** Cost: one predicate + one error build on rejection.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one predicate + one error build on rejection.
- **Source:** —
- **Since:** build 11300839

## `fn::Result::Filter`

```cpp
template <typename PredT, typename MakeErrT> Result Filter(PredT&& pred, MakeErrT&& make_err) &&;
```

- **What:** What: keep Ok only if pred holds, else Err(make_err(std::move(value))) (SAM-184).
- **Low-level:** Low-level: none (direct call). The predicate observes (const T&).
- **Cost:** Cost: one predicate + one error build on rejection.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one predicate + one error build on rejection.
- **Source:** —
- **Since:** build 11300839

## `fn::Result::Try`

```cpp
detail::ResTryConst<T, E> Try(std::source_location loc = std::source_location::current()) const& noexcept;
```

- **What:** What: named early-exit point; co_await it to return the error (SAM-184).
- **Low-level:** Low-level: promise await_transform; appends loc to a Fault trace.
- **Cost:** Cost: zero (one pointer + source_location).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (one pointer + source_location).
- **Source:** —
- **Since:** build 11300839

## `fn::Result::Try`

```cpp
detail::ResTryMut<T, E> Try(std::source_location loc = std::source_location::current()) & noexcept;
```

- **What:** What: named early-exit point; co_await it to return the error (SAM-184).
- **Low-level:** Low-level: promise await_transform; appends loc to a Fault trace.
- **Cost:** Cost: zero (one pointer + source_location).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (one pointer + source_location).
- **Source:** —
- **Since:** build 11300839

## `fn::Result::Try`

```cpp
detail::ResTryMove<T, E> Try(std::source_location loc = std::source_location::current()) && noexcept;
```

- **What:** What: named early-exit point; co_await it to return the error (SAM-184).
- **Low-level:** Low-level: promise await_transform; appends loc to a Fault trace.
- **Cost:** Cost: zero (one pointer + source_location).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (one pointer + source_location).
- **Source:** —
- **Since:** build 11300839

## `fn::Result::ErrPtr`

```cpp
E* ErrPtr() noexcept { return reinterpret_cast<E*>(storage_); }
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

## `fn::Result::ErrPtr`

```cpp
const E* ErrPtr() const noexcept { return reinterpret_cast<const E*>(storage_); }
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

## `fn::Result::DestroyActive`

```cpp
void DestroyActive() noexcept {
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

## `fn::Result::Ok`

```cpp
static constexpr Result Ok() noexcept { return Result(OkTag{}); }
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

## `fn::Result::Err`

```cpp
static Result Err(E err, std::source_location loc = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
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

## `fn::Result::Err`

```cpp
static Result Err(E err, std::source_location = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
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

## `fn::Result::MakeOk`

```cpp
static constexpr Result MakeOk() noexcept { return Result(OkTag{}); }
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

## `fn::Result::MakeErr`

```cpp
static Result MakeErr(E err, std::source_location loc = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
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

## `fn::Result::MakeErr`

```cpp
static Result MakeErr(E err, std::source_location = std::source_location::current()) noexcept(std::is_nothrow_move_constructible_v<E>) {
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

## `fn::Result::where`

```cpp
std::source_location where() const noexcept {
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

## `fn::Result::FromCoro`

```cpp
FN_NOINLINE static Result FromCoro(std::coroutine_handle<promise_type> h) noexcept;
```

- **What:** What: drain a Result<void> coroutine ramp into a value (CoroCarrier conversion).
- **Low-level:** Low-level: coroutine_handle resume/destroy; frame via detail::CoroFrameAlloc.
- **Cost:** Cost: zero (one resume + destroy, no allocation).
- **Thread:** Thread: any (synchronous ramp: resumes inline on the caller thread). Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (one resume + destroy, no allocation).
- **Source:** —
- **Since:** build 11300839

## `fn::Result::IsOk`

```cpp
constexpr bool IsOk() const noexcept { return ok_; }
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

## `fn::Result::IsErr`

```cpp
constexpr bool IsErr() const noexcept { return !ok_; }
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

## `fn::Result::Value`

```cpp
void Value() const noexcept { FN_ASSERT(ok_, ); }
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

## `fn::Result::Error`

```cpp
E& Error() noexcept { FN_ASSERT(!ok_, ); return *ErrPtr(); }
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

## `fn::Result::Error`

```cpp
const E& Error() const noexcept { FN_ASSERT(!ok_, ); return *ErrPtr(); }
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

## `fn::Result::ErrOption`

```cpp
Option<E> ErrOption() const& noexcept(std::is_nothrow_copy_constructible_v<E>) requires std::is_copy_constructible_v<E> {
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

## `fn::Result::ErrOption`

```cpp
Option<E> ErrOption() && noexcept(std::is_nothrow_move_constructible_v<E>) {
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

## `fn::Result::Map`

```cpp
template <typename FnT> auto Map(FnT&& fn) const&;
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

## `fn::Result::Map`

```cpp
template <typename FnT> auto Map(FnT&& fn) &&;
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

## `fn::Result::MapErr`

```cpp
template <typename FnT> auto MapErr(FnT&& fn) const&;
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

## `fn::Result::MapErr`

```cpp
template <typename FnT> auto MapErr(FnT&& fn) &&;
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

## `fn::Result::AndThen`

```cpp
template <typename FnT> auto AndThen(FnT&& fn) const&;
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

## `fn::Result::AndThen`

```cpp
template <typename FnT> auto AndThen(FnT&& fn) &&;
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

## `fn::Result::OrElse`

```cpp
template <typename FnT> auto OrElse(FnT&& fn) const&;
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

## `fn::Result::OrElse`

```cpp
template <typename FnT> auto OrElse(FnT&& fn) &&;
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

## `fn::Result::Tap`

```cpp
template <typename FnT> const Result& Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT>);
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

## `fn::Result::Tap`

```cpp
template <typename FnT> Result&& Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT>);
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

## `fn::Result::TapErr`

```cpp
template <typename FnT> const Result& TapErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>);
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

## `fn::Result::TapErr`

```cpp
template <typename FnT> Result&& TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>);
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

## `fn::Result::Inspect`

```cpp
template <typename FnT> const Result& Inspect(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT>) {
```

- **What:** What: observe success without changing it (Tap alias, SAM-184).
- **Low-level:** Low-level: none (direct call).
- **Cost:** Cost: zero.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero.
- **Source:** —
- **Since:** build 11300839

## `fn::Result::Inspect`

```cpp
template <typename FnT> Result&& Inspect(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT>) {
```

- **What:** What: observe success without changing it (Tap alias, SAM-184).
- **Low-level:** Low-level: none (direct call).
- **Cost:** Cost: zero.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero.
- **Source:** —
- **Since:** build 11300839

## `fn::Result::InspectErr`

```cpp
template <typename FnT> const Result& InspectErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>) {
```

- **What:** What: observe the error without changing it (TapErr alias, SAM-184).
- **Low-level:** Low-level: none (direct call).
- **Cost:** Cost: zero.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero.
- **Source:** —
- **Since:** build 11300839

## `fn::Result::InspectErr`

```cpp
template <typename FnT> Result&& InspectErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>) {
```

- **What:** What: observe the error without changing it (TapErr alias, SAM-184).
- **Low-level:** Low-level: none (direct call).
- **Cost:** Cost: zero.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero.
- **Source:** —
- **Since:** build 11300839

## `fn::Result::Try`

```cpp
detail::ResVoidTryConst<E> Try(std::source_location loc = std::source_location::current()) const noexcept;
```

- **What:** What: named early-exit point; co_await it to return the error (SAM-184).
- **Low-level:** Low-level: promise await_transform; appends loc to a Fault trace.
- **Cost:** Cost: zero (one pointer + source_location).
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (one pointer + source_location).
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).