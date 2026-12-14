# API: `sdk/include/fn/result_ops.hpp`

## `fn::Result::PVal`

```cpp
T* PVal() noexcept { return reinterpret_cast<T*>(pbuf_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::PErr`

```cpp
E* PErr() noexcept { return reinterpret_cast<E*>(pbuf_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::promise_type`

```cpp
~promise_type() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::SetErr`

```cpp
template <typename ErrArg> void SetErr(ErrArg&& e) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::SetDefaultErr`

```cpp
void SetDefaultErr() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::get_return_object`

```cpp
CoroCarrier get_return_object() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::initial_suspend`

```cpp
std::suspend_always initial_suspend() noexcept { return {}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::final_suspend`

```cpp
std::suspend_always final_suspend() noexcept { return {}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::return_value`

```cpp
void return_value(T v) noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::return_value`

```cpp
void return_value(Result r) noexcept( std::is_nothrow_move_constructible_v<T> && std::is_nothrow_move_constructible_v<E>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::return_value`

```cpp
template <typename U> requires std::is_constructible_v<T, U&&> void return_value(OkValue<U>&& ok) noexcept(std::is_nothrow_constructible_v<T, U&&>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::return_value`

```cpp
template <typename U> requires std::is_constructible_v<T, const U&> void return_value(const OkValue<U>& ok) noexcept(std::is_nothrow_constructible_v<T, const U&>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::return_value`

```cpp
template <typename G> requires std::is_constructible_v<E, G&&> void return_value(ErrValue<G>&& err) noexcept(std::is_nothrow_constructible_v<E, G&&>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::return_value`

```cpp
template <typename G> requires std::is_constructible_v<E, const G&> void return_value(const ErrValue<G>& err) noexcept(std::is_nothrow_constructible_v<E, const G&>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::unhandled_exception`

```cpp
void unhandled_exception() noexcept {} template <typename U, typename E2> requires std::is_constructible_v<E, const E2&> detail::ResAwaitConst<U, E2, promise_type> await_transform(const Result<U, E2>& r) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::await_transform`

```cpp
template <typename U, typename E2> requires std::is_constructible_v<E, const E2&> detail::ResAwaitMut<U, E2, promise_type> await_transform(Result<U, E2>& r) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::await_transform`

```cpp
template <typename U, typename E2> requires std::is_constructible_v<E, E2&&> detail::ResAwaitMove<U, E2, promise_type> await_transform(Result<U, E2>&& r) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::await_transform`

```cpp
template <typename G> requires std::is_constructible_v<E, const G&> detail::ErrValueAwaiter<const G&, promise_type> await_transform(const ErrValue<G>& e) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::await_transform`

```cpp
template <typename G> requires std::is_constructible_v<E, G&&> detail::ErrValueAwaiter<G&&, promise_type> await_transform(ErrValue<G>&& e) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::__declspec`

```cpp
template <typename T, typename E> __declspec(noinline) Result<T, E> Result<T, E>::FromCoro( std::coroutine_handle<promise_type> h) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::await_ready`

```cpp
bool await_ready() const noexcept { return res.ok_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::await_suspend`

```cpp
void await_suspend(std::coroutine_handle<>) const noexcept {} const T& await_resume() const noexcept { return *res.ValPtr(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::await_ready`

```cpp
bool await_ready() const noexcept { return res.ok_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::await_suspend`

```cpp
void await_suspend(std::coroutine_handle<>) const noexcept {} T& await_resume() noexcept { return *res.ValPtr(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::await_ready`

```cpp
bool await_ready() const noexcept { return res.ok_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::await_suspend`

```cpp
void await_suspend(std::coroutine_handle<>) const noexcept {} T await_resume() noexcept { return std::move(*res.ValPtr()); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Map`

```cpp
template <typename T, typename E> template <typename FnT> auto Result<T, E>::Map(FnT&& fn) const& {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Map`

```cpp
template <typename T, typename E> template <typename FnT> auto Result<T, E>::Map(FnT&& fn) && {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::MapErr`

```cpp
template <typename T, typename E> template <typename FnT> auto Result<T, E>::MapErr(FnT&& fn) const& {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::MapErr`

```cpp
template <typename T, typename E> template <typename FnT> auto Result<T, E>::MapErr(FnT&& fn) && {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::AndThen`

```cpp
template <typename T, typename E> template <typename FnT> auto Result<T, E>::AndThen(FnT&& fn) const& {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::AndThen`

```cpp
template <typename T, typename E> template <typename FnT> auto Result<T, E>::AndThen(FnT&& fn) && {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::OrElse`

```cpp
template <typename T, typename E> template <typename FnT> auto Result<T, E>::OrElse(FnT&& fn) const& {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::OrElse`

```cpp
template <typename T, typename E> template <typename FnT> auto Result<T, E>::OrElse(FnT&& fn) && {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Tap`

```cpp
template <typename T, typename E> template <typename FnT> const Result<T, E>& Result<T, E>::Tap(FnT&& fn) const& noexcept( std::is_nothrow_invocable_v<FnT, const T&>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Tap`

```cpp
template <typename T, typename E> template <typename FnT> Result<T, E>&& Result<T, E>::Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::TapErr`

```cpp
template <typename T, typename E> template <typename FnT> const Result<T, E>& Result<T, E>::TapErr(FnT&& fn) const& noexcept( std::is_nothrow_invocable_v<FnT, const E&>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::TapErr`

```cpp
template <typename T, typename E> template <typename FnT> Result<T, E>&& Result<T, E>::TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::PErr`

```cpp
E* PErr() noexcept { return reinterpret_cast<E*>(pbuf_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::promise_type`

```cpp
~promise_type() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::SetErr`

```cpp
template <typename ErrArg> void SetErr(ErrArg&& e) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::SetDefaultErr`

```cpp
void SetDefaultErr() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::get_return_object`

```cpp
CoroCarrier get_return_object() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::initial_suspend`

```cpp
std::suspend_always initial_suspend() noexcept { return {}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::final_suspend`

```cpp
std::suspend_always final_suspend() noexcept { return {}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::return_void`

```cpp
void return_void() noexcept { state_ = State::Ok; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::unhandled_exception`

```cpp
void unhandled_exception() noexcept {} template <typename U, typename E2> requires std::is_constructible_v<E, const E2&> detail::ResAwaitConst<U, E2, promise_type> await_transform(const Result<U, E2>& r) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::await_transform`

```cpp
template <typename U, typename E2> requires std::is_constructible_v<E, const E2&> detail::ResAwaitMut<U, E2, promise_type> await_transform(Result<U, E2>& r) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::await_transform`

```cpp
template <typename U, typename E2> requires std::is_constructible_v<E, E2&&> detail::ResAwaitMove<U, E2, promise_type> await_transform(Result<U, E2>&& r) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::await_transform`

```cpp
template <typename G> requires std::is_constructible_v<E, const G&> detail::ErrValueAwaiter<const G&, promise_type> await_transform(const ErrValue<G>& e) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::await_transform`

```cpp
template <typename G> requires std::is_constructible_v<E, G&&> detail::ErrValueAwaiter<G&&, promise_type> await_transform(ErrValue<G>&& e) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::__declspec`

```cpp
template <typename E> __declspec(noinline) Result<void, E> Result<void, E>::FromCoro( std::coroutine_handle<promise_type> h) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::await_ready`

```cpp
bool await_ready() const noexcept { return res.ok_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Result::await_suspend`

```cpp
void await_suspend(std::coroutine_handle<>) const noexcept {} void await_resume() const noexcept {} };
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Map`

```cpp
template <typename E> template <typename FnT> auto Result<void, E>::Map(FnT&& fn) const& {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Map`

```cpp
template <typename E> template <typename FnT> auto Result<void, E>::Map(FnT&& fn) && {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::MapErr`

```cpp
template <typename E> template <typename FnT> auto Result<void, E>::MapErr(FnT&& fn) const& {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::MapErr`

```cpp
template <typename E> template <typename FnT> auto Result<void, E>::MapErr(FnT&& fn) && {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::AndThen`

```cpp
template <typename E> template <typename FnT> auto Result<void, E>::AndThen(FnT&& fn) const& {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::AndThen`

```cpp
template <typename E> template <typename FnT> auto Result<void, E>::AndThen(FnT&& fn) && {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::OrElse`

```cpp
template <typename E> template <typename FnT> auto Result<void, E>::OrElse(FnT&& fn) const& {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::OrElse`

```cpp
template <typename E> template <typename FnT> auto Result<void, E>::OrElse(FnT&& fn) && {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Tap`

```cpp
template <typename E> template <typename FnT> const Result<void, E>& Result<void, E>::Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Tap`

```cpp
template <typename E> template <typename FnT> Result<void, E>&& Result<void, E>::Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::TapErr`

```cpp
template <typename E> template <typename FnT> const Result<void, E>& Result<void, E>::TapErr(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const E&>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::TapErr`

```cpp
template <typename E> template <typename FnT> Result<void, E>&& Result<void, E>::TapErr(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, E&>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
