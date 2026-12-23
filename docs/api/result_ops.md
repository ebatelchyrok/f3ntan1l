# API: `sdk/include/fn/result_ops.hpp`

## `fn::Result::PVal`

```cpp
T* PVal() noexcept { return reinterpret_cast<T*>(pbuf_); }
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

## `fn::Result::PErr`

```cpp
E* PErr() noexcept { return reinterpret_cast<E*>(pbuf_); }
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

## `fn::Result::promise_type`

```cpp
~promise_type() noexcept {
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

## `fn::Result::SetErr`

```cpp
template <typename ErrArg> void SetErr(ErrArg&& e) noexcept {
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

## `fn::Result::SetDefaultErr`

```cpp
void SetDefaultErr() noexcept {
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

## `fn::Result::TraceErr`

```cpp
void TraceErr(std::source_location loc) noexcept {
```

- **What:** What: append a Try() site to a Fault trace; no-op for other E.
- **Low-level:** Low-level: none (fixed array push).
- **Cost:** Cost: O(1).
- **Thread:** Thread: any.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `fn::Result::get_return_object`

```cpp
CoroCarrier get_return_object() noexcept {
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

## `fn::Result::initial_suspend`

```cpp
std::suspend_always initial_suspend() noexcept { return {}; }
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

## `fn::Result::final_suspend`

```cpp
std::suspend_always final_suspend() noexcept { return {}; }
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

## `fn::Result::return_value`

```cpp
void return_value(T v) noexcept(std::is_nothrow_move_constructible_v<T>) {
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

## `fn::Result::return_value`

```cpp
void return_value(Result r) noexcept( std::is_nothrow_move_constructible_v<T> && std::is_nothrow_move_constructible_v<E>) {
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

## `fn::Result::return_value`

```cpp
template <typename U> requires std::is_constructible_v<T, U&&> void return_value(OkValue<U>&& ok) noexcept(std::is_nothrow_constructible_v<T, U&&>) {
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

## `fn::Result::return_value`

```cpp
template <typename U> requires std::is_constructible_v<T, const U&> void return_value(const OkValue<U>& ok) noexcept(std::is_nothrow_constructible_v<T, const U&>) {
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

## `fn::Result::return_value`

```cpp
template <typename G> requires std::is_constructible_v<E, G&&> void return_value(ErrValue<G>&& err) noexcept(std::is_nothrow_constructible_v<E, G&&>) {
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

## `fn::Result::return_value`

```cpp
template <typename G> requires std::is_constructible_v<E, const G&> void return_value(const ErrValue<G>& err) noexcept(std::is_nothrow_constructible_v<E, const G&>) {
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

## `fn::Result::unhandled_exception`

```cpp
void unhandled_exception() noexcept {} template <typename U, typename E2> requires std::is_constructible_v<E, const E2&> detail::ResAwaitConst<U, E2, promise_type> await_transform(const Result<U, E2>& r) noexcept {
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

## `fn::Result::await_transform`

```cpp
template <typename U, typename E2> requires std::is_constructible_v<E, const E2&> detail::ResAwaitMut<U, E2, promise_type> await_transform(Result<U, E2>& r) noexcept {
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

## `fn::Result::await_transform`

```cpp
template <typename U, typename E2> requires std::is_constructible_v<E, E2&&> detail::ResAwaitMove<U, E2, promise_type> await_transform(Result<U, E2>&& r) noexcept {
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

## `fn::Result::await_transform`

```cpp
template <typename G> requires std::is_constructible_v<E, const G&> detail::ErrValueAwaiter<const G&, promise_type> await_transform(const ErrValue<G>& e) noexcept {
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

## `fn::Result::await_transform`

```cpp
template <typename G> requires std::is_constructible_v<E, G&&> detail::ErrValueAwaiter<G&&, promise_type> await_transform(ErrValue<G>&& e) noexcept {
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

## `fn::Result::await_transform`

```cpp
template <typename U, typename E2> requires std::is_constructible_v<E, const E2&> detail::ResTryAwaitConst<U, E2, promise_type> await_transform(detail::ResTryConst<U, E2> t) noexcept {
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

## `fn::Result::await_transform`

```cpp
template <typename U, typename E2> requires std::is_constructible_v<E, const E2&> detail::ResTryAwaitMut<U, E2, promise_type> await_transform(detail::ResTryMut<U, E2> t) noexcept {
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

## `fn::Result::await_transform`

```cpp
template <typename U, typename E2> requires std::is_constructible_v<E, E2&&> detail::ResTryAwaitMove<U, E2, promise_type> await_transform(detail::ResTryMove<U, E2> t) noexcept {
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

## `fn::FromCoro`

```cpp
template <typename T, typename E> FN_NOINLINE Result<T, E> Result<T, E>::FromCoro( std::coroutine_handle<promise_type> h) noexcept {
```

- **What:** What: drain a Result coroutine ramp into a value (CoroCarrier conversion).
- **Low-level:** Low-level: coroutine_handle resume/destroy; frame via detail::CoroFrameAlloc.
- **Cost:** Cost: zero (one resume + destroy, no allocation).
- **Thread:** Thread: any (synchronous ramp: resumes inline on the caller thread).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (one resume + destroy, no allocation).
- **Source:** —
- **Since:** build 11300839

## `fn::Result::await_ready`

```cpp
bool await_ready() const noexcept { return res.ok_; }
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

## `fn::Result::await_suspend`

```cpp
void await_suspend(std::coroutine_handle<>) const noexcept {} const T& await_resume() const noexcept { return *res.ValPtr(); }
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

## `fn::Result::await_ready`

```cpp
bool await_ready() const noexcept { return res.ok_; }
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

## `fn::Result::await_suspend`

```cpp
void await_suspend(std::coroutine_handle<>) const noexcept {} T& await_resume() noexcept { return *res.ValPtr(); }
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

## `fn::Result::await_ready`

```cpp
bool await_ready() const noexcept { return res.ok_; }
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

## `fn::Result::await_suspend`

```cpp
void await_suspend(std::coroutine_handle<>) const noexcept {} T await_resume() noexcept { return std::move(*res.ValPtr()); }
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

## `fn::Map`

```cpp
template <typename T, typename E> template <typename FnT> auto Result<T, E>::Map(FnT&& fn) const& {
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

## `fn::Map`

```cpp
template <typename T, typename E> template <typename FnT> auto Result<T, E>::Map(FnT&& fn) && {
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

## `fn::MapErr`

```cpp
template <typename T, typename E> template <typename FnT> auto Result<T, E>::MapErr(FnT&& fn) const& {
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

## `fn::MapErr`

```cpp
template <typename T, typename E> template <typename FnT> auto Result<T, E>::MapErr(FnT&& fn) && {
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

## `fn::AndThen`

```cpp
template <typename T, typename E> template <typename FnT> auto Result<T, E>::AndThen(FnT&& fn) const& {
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

## `fn::AndThen`

```cpp
template <typename T, typename E> template <typename FnT> auto Result<T, E>::AndThen(FnT&& fn) && {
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

## `fn::OrElse`

```cpp
template <typename T, typename E> template <typename FnT> auto Result<T, E>::OrElse(FnT&& fn) const& {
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

## `fn::OrElse`

```cpp
template <typename T, typename E> template <typename FnT> auto Result<T, E>::OrElse(FnT&& fn) && {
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

## `fn::Tap`

```cpp
template <typename T, typename E> template <typename FnT> const Result<T, E>& Result<T, E>::Tap(FnT&& fn) const& noexcept( std::is_nothrow_invocable_v<FnT, const T&>) {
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

## `fn::Tap`

```cpp
template <typename T, typename E> template <typename FnT> Result<T, E>&& Result<T, E>::Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>) {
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

## `fn::TapErr`

```cpp
template <typename T, typename E> template <typename FnT> const Result<T, E>& Result<T, E>::TapErr(FnT&& fn) const& noexcept( std::is_nothrow_invocable_v<FnT, const E&>) {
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

## `fn::TapErr`

```cpp
template <typename T, typename E> template <typename FnT> Result<T, E>&& Result<T, E>::TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>) {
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

## `fn::Filter`

```cpp
template <typename T, typename E> template <typename PredT, typename MakeErrT> Result<T, E> Result<T, E>::Filter(PredT&& pred, MakeErrT&& make_err) const& {
```

- **What:** What: keep Ok only if pred holds, else Err(make_err(value)) (SAM-184).
- **Low-level:** Low-level: none (direct call).
- **Cost:** Cost: one predicate + one error build on rejection.
- **Thread:** Thread: any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one predicate + one error build on rejection.
- **Source:** —
- **Since:** build 11300839

## `fn::Filter`

```cpp
template <typename T, typename E> template <typename PredT, typename MakeErrT> Result<T, E> Result<T, E>::Filter(PredT&& pred, MakeErrT&& make_err) && {
```

- **What:** What: keep Ok only if pred holds, else Err(make_err(std::move(value))) (SAM-184).
- **Low-level:** Low-level: none (direct call). The predicate observes (const T&): it must
- **Cost:** Cost: one predicate + one error build on rejection.
- **Thread:** Thread: any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** one predicate + one error build on rejection.
- **Source:** —
- **Since:** build 11300839

## `fn::Try`

```cpp
template <typename T, typename E> detail::ResTryConst<T, E> Result<T, E>::Try(std::source_location loc) const& noexcept {
```

- **What:** What: named early-exit point; co_await it to return the error (SAM-184).
- **Low-level:** Low-level: promise await_transform; appends loc to a Fault trace.
- **Cost:** Cost: zero (one pointer + source_location).
- **Thread:** Thread: any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (one pointer + source_location).
- **Source:** —
- **Since:** build 11300839

## `fn::Try`

```cpp
template <typename T, typename E> detail::ResTryMut<T, E> Result<T, E>::Try(std::source_location loc) & noexcept {
```

- **What:** What: named early-exit point; co_await it to return the error (SAM-184).
- **Low-level:** Low-level: promise await_transform; appends loc to a Fault trace.
- **Cost:** Cost: zero (one pointer + source_location).
- **Thread:** Thread: any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (one pointer + source_location).
- **Source:** —
- **Since:** build 11300839

## `fn::Try`

```cpp
template <typename T, typename E> detail::ResTryMove<T, E> Result<T, E>::Try(std::source_location loc) && noexcept {
```

- **What:** What: named early-exit point; co_await it to return the error (SAM-184).
- **Low-level:** Low-level: promise await_transform; appends loc to a Fault trace.
- **Cost:** Cost: zero (one pointer + source_location).
- **Thread:** Thread: any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (one pointer + source_location).
- **Source:** —
- **Since:** build 11300839

## `fn::Expect`

```cpp
inline Result<void, Fault> Expect(bool cond, Fault fault) noexcept {
```

- **What:** What: checked condition as Result<void, Fault>; Err carries the Fault.
- **Low-level:** Low-level: none (pure value).
- **Cost:** Cost: zero.
- **Thread:** Thread: any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero.
- **Source:** —
- **Since:** build 11300839

## `fn::Expect`

```cpp
inline Result<void, Fault> Expect(bool cond, const char* why, std::source_location loc = std::source_location::current()) noexcept {
```

- **What:** What: checked condition as Result<void, Fault>; message becomes an Assert Fault.
- **Low-level:** Low-level: none (pure value).
- **Cost:** Cost: zero.
- **Thread:** Thread: any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero.
- **Source:** —
- **Since:** build 11300839

## `fn::Result::PErr`

```cpp
E* PErr() noexcept { return reinterpret_cast<E*>(pbuf_); }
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

## `fn::Result::promise_type`

```cpp
~promise_type() noexcept {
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

## `fn::Result::SetErr`

```cpp
template <typename ErrArg> void SetErr(ErrArg&& e) noexcept {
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

## `fn::Result::SetDefaultErr`

```cpp
void SetDefaultErr() noexcept {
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

## `fn::Result::TraceErr`

```cpp
void TraceErr(std::source_location loc) noexcept {
```

- **What:** What: append a Try() site to a Fault trace; no-op for other E.
- **Low-level:** Low-level: none (fixed array push).
- **Cost:** Cost: O(1).
- **Thread:** Thread: any.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(1).
- **Source:** —
- **Since:** build 11300839

## `fn::Result::get_return_object`

```cpp
CoroCarrier get_return_object() noexcept {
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

## `fn::Result::initial_suspend`

```cpp
std::suspend_always initial_suspend() noexcept { return {}; }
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

## `fn::Result::final_suspend`

```cpp
std::suspend_always final_suspend() noexcept { return {}; }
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

## `fn::Result::return_void`

```cpp
void return_void() noexcept { state_ = State::Ok; }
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

## `fn::Result::unhandled_exception`

```cpp
void unhandled_exception() noexcept {} template <typename U, typename E2> requires std::is_constructible_v<E, const E2&> detail::ResAwaitConst<U, E2, promise_type> await_transform(const Result<U, E2>& r) noexcept {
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

## `fn::Result::await_transform`

```cpp
template <typename U, typename E2> requires std::is_constructible_v<E, const E2&> detail::ResAwaitMut<U, E2, promise_type> await_transform(Result<U, E2>& r) noexcept {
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

## `fn::Result::await_transform`

```cpp
template <typename U, typename E2> requires std::is_constructible_v<E, E2&&> detail::ResAwaitMove<U, E2, promise_type> await_transform(Result<U, E2>&& r) noexcept {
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

## `fn::Result::await_transform`

```cpp
template <typename G> requires std::is_constructible_v<E, const G&> detail::ErrValueAwaiter<const G&, promise_type> await_transform(const ErrValue<G>& e) noexcept {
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

## `fn::Result::await_transform`

```cpp
template <typename G> requires std::is_constructible_v<E, G&&> detail::ErrValueAwaiter<G&&, promise_type> await_transform(ErrValue<G>&& e) noexcept {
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

## `fn::Result::await_transform`

```cpp
template <typename E2> requires std::is_constructible_v<E, const E2&> detail::ResTryAwaitConst<void, E2, promise_type> await_transform(detail::ResVoidTryConst<E2> t) noexcept {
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

## `fn::Result::await_transform`

```cpp
template <typename U, typename E2> requires std::is_constructible_v<E, const E2&> detail::ResTryAwaitConst<U, E2, promise_type> await_transform(detail::ResTryConst<U, E2> t) noexcept {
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

## `fn::Result::await_transform`

```cpp
template <typename U, typename E2> requires std::is_constructible_v<E, const E2&> detail::ResTryAwaitMut<U, E2, promise_type> await_transform(detail::ResTryMut<U, E2> t) noexcept {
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

## `fn::Result::await_transform`

```cpp
template <typename U, typename E2> requires std::is_constructible_v<E, E2&&> detail::ResTryAwaitMove<U, E2, promise_type> await_transform(detail::ResTryMove<U, E2> t) noexcept {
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

## `fn::FromCoro`

```cpp
template <typename E> FN_NOINLINE Result<void, E> Result<void, E>::FromCoro( std::coroutine_handle<promise_type> h) noexcept {
```

- **What:** What: drain a Result<void> coroutine ramp into a value (CoroCarrier conversion).
- **Low-level:** Low-level: coroutine_handle resume/destroy; frame via detail::CoroFrameAlloc.
- **Cost:** Cost: zero (one resume + destroy, no allocation).
- **Thread:** Thread: any (synchronous ramp: resumes inline on the caller thread).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (one resume + destroy, no allocation).
- **Source:** —
- **Since:** build 11300839

## `fn::Result::await_ready`

```cpp
bool await_ready() const noexcept { return res.ok_; }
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

## `fn::Result::await_suspend`

```cpp
void await_suspend(std::coroutine_handle<>) const noexcept {} void await_resume() const noexcept {} };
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

## `fn::Map`

```cpp
template <typename E> template <typename FnT> auto Result<void, E>::Map(FnT&& fn) const& {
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

## `fn::Map`

```cpp
template <typename E> template <typename FnT> auto Result<void, E>::Map(FnT&& fn) && {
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

## `fn::MapErr`

```cpp
template <typename E> template <typename FnT> auto Result<void, E>::MapErr(FnT&& fn) const& {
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

## `fn::MapErr`

```cpp
template <typename E> template <typename FnT> auto Result<void, E>::MapErr(FnT&& fn) && {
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

## `fn::AndThen`

```cpp
template <typename E> template <typename FnT> auto Result<void, E>::AndThen(FnT&& fn) const& {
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

## `fn::AndThen`

```cpp
template <typename E> template <typename FnT> auto Result<void, E>::AndThen(FnT&& fn) && {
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

## `fn::OrElse`

```cpp
template <typename E> template <typename FnT> auto Result<void, E>::OrElse(FnT&& fn) const& {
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

## `fn::OrElse`

```cpp
template <typename E> template <typename FnT> auto Result<void, E>::OrElse(FnT&& fn) && {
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

## `fn::Tap`

```cpp
template <typename E> template <typename FnT> const Result<void, E>& Result<void, E>::Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT>) {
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

## `fn::Tap`

```cpp
template <typename E> template <typename FnT> Result<void, E>&& Result<void, E>::Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT>) {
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

## `fn::TapErr`

```cpp
template <typename E> template <typename FnT> const Result<void, E>& Result<void, E>::TapErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>) {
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

## `fn::TapErr`

```cpp
template <typename E> template <typename FnT> Result<void, E>&& Result<void, E>::TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>) {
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

## `fn::Try`

```cpp
template <typename E> detail::ResVoidTryConst<E> Result<void, E>::Try(std::source_location loc) const noexcept {
```

- **What:** What: named early-exit point; co_await it to return the error (SAM-184).
- **Low-level:** Low-level: promise await_transform; appends loc to a Fault trace.
- **Cost:** Cost: zero (one pointer + source_location).
- **Thread:** Thread: any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (one pointer + source_location).
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*