# API: `sdk/include/fn/option_ops.hpp`

## `fn::Option::get_return_object_on_allocation_failure`

```cpp
static Option get_return_object_on_allocation_failure() noexcept {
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

## `fn::Option::get_return_object`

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

## `fn::Option::initial_suspend`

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

## `fn::Option::final_suspend`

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

## `fn::Option::return_value`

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

## `fn::Option::return_value`

```cpp
void return_value(Option o) noexcept(std::is_nothrow_move_constructible_v<T>) {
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

## `fn::Option::return_value`

```cpp
void return_value(std::nullopt_t) noexcept {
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

## `fn::Option::unhandled_exception`

```cpp
void unhandled_exception() noexcept {} };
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

## `fn::FromCoro`

```cpp
template <typename T> FN_NOINLINE Option<T> Option<T>::FromCoro(std::coroutine_handle<promise_type> h) noexcept {
```

- **What:** What: drain an Option coroutine ramp into a value (CoroCarrier conversion).
- **Low-level:** Low-level: coroutine_handle resume/destroy; frame via detail::CoroFrameAlloc.
- **Cost:** Cost: zero (one resume + destroy, no allocation).
- **Thread:** Thread: any (synchronous ramp: resumes inline on the caller thread).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (one resume + destroy, no allocation).
- **Source:** —
- **Since:** build 11300839

## `fn::Option::await_ready`

```cpp
bool await_ready() const noexcept { return opt.has_; }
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

## `fn::Option::await_suspend`

```cpp
void await_suspend(std::coroutine_handle<>) const noexcept {} const T& await_resume() const noexcept { return *opt.Ptr(); }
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

## `fn::Option::await_ready`

```cpp
bool await_ready() const noexcept { return opt.has_; }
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

## `fn::Option::await_suspend`

```cpp
void await_suspend(std::coroutine_handle<>) const noexcept {} T& await_resume() noexcept { return *opt.Ptr(); }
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

## `fn::Option::await_ready`

```cpp
bool await_ready() const noexcept { return opt.has_; }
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

## `fn::Option::await_suspend`

```cpp
void await_suspend(std::coroutine_handle<>) const noexcept {} T await_resume() noexcept(std::is_nothrow_move_constructible_v<T>) {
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

## `fn::Filter`

```cpp
template <typename T> template <typename Pred> Option<T> Option<T>::Filter(Pred&& pred) const& {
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
template <typename T> template <typename Pred> Option<T> Option<T>::Filter(Pred&& pred) && {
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
template <typename T> template <typename FnT> auto Option<T>::Map(FnT&& fn) const& -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>> {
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
template <typename T> template <typename FnT> auto Option<T>::Map(FnT&& fn) && -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>> {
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
template <typename T> template <typename FnT> auto Option<T>::AndThen(FnT&& fn) const& noexcept( std::is_nothrow_invocable_v<FnT, const T&> && detail::AndThenTraits<std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>>::kNothrow) {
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
template <typename T> template <typename FnT> auto Option<T>::AndThen(FnT&& fn) && noexcept( std::is_nothrow_invocable_v<FnT, T&&> && detail::AndThenTraits<std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>>::kNothrow) {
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
template <typename T> template <typename FnT> Option<T> Option<T>::OrElse(FnT&& fn) const& noexcept( std::is_nothrow_copy_constructible_v<T> && std::is_nothrow_invocable_v<FnT> && (std::is_void_v<std::invoke_result_t<FnT>> || std::is_nothro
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
template <typename T> template <typename FnT> Option<T> Option<T>::OrElse(FnT&& fn) && noexcept( std::is_nothrow_move_constructible_v<T> && std::is_nothrow_invocable_v<FnT> && (std::is_void_v<std::invoke_result_t<FnT>> || std::is_nothrow_co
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
template <typename T> template <typename FnT> const Option<T>& Option<T>::Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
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
template <typename T> template <typename FnT> Option<T>&& Option<T>::Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>) {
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

## `fn::Inspect`

```cpp
template <typename T> template <typename FnT> const Option<T>& Option<T>::Inspect(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
```

- **What:** What: observe the value without changing it (Tap alias, SAM-184).
- **Low-level:** Low-level: none (direct call).
- **Cost:** Cost: zero.
- **Thread:** Thread: any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero.
- **Source:** —
- **Since:** build 11300839

## `fn::Inspect`

```cpp
template <typename T> template <typename FnT> Option<T>&& Option<T>::Inspect(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>) {
```

- **What:** What: observe the value without changing it (Tap alias, SAM-184).
- **Low-level:** Low-level: none (direct call).
- **Cost:** Cost: zero.
- **Thread:** Thread: any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero.
- **Source:** —
- **Since:** build 11300839

## `fn::Try`

```cpp
template <typename T> detail::OptTryConst<T> Option<T>::Try(std::source_location loc) const& noexcept {
```

- **What:** What: named early-exit point; co_await it to leave on empty (SAM-184).
- **Low-level:** Low-level: Option awaiter in Option coroutines, ErrorTraits default in Result ones.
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
template <typename T> detail::OptTryMut<T> Option<T>::Try(std::source_location loc) & noexcept {
```

- **What:** What: named early-exit point; co_await it to leave on empty (SAM-184).
- **Low-level:** Low-level: Option awaiter in Option coroutines, ErrorTraits default in Result ones.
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
template <typename T> detail::OptTryMove<T> Option<T>::Try(std::source_location loc) && noexcept {
```

- **What:** What: named early-exit point; co_await it to leave on empty (SAM-184).
- **Low-level:** Low-level: Option awaiter in Option coroutines, ErrorTraits default in Result ones.
- **Cost:** Cost: zero (one pointer + source_location).
- **Thread:** Thread: any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (one pointer + source_location).
- **Source:** —
- **Since:** build 11300839

## `fn::Option::get_return_object_on_allocation_failure`

```cpp
static Option get_return_object_on_allocation_failure() noexcept {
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

## `fn::Option::get_return_object`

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

## `fn::Option::initial_suspend`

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

## `fn::Option::final_suspend`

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

## `fn::Option::return_value`

```cpp
void return_value(T& v) noexcept {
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

## `fn::Option::return_value`

```cpp
void return_value(Option o) noexcept {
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

## `fn::Option::return_value`

```cpp
void return_value(std::nullopt_t) noexcept {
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

## `fn::Option::unhandled_exception`

```cpp
void unhandled_exception() noexcept {} };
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

## `fn::FromCoro`

```cpp
template <typename T> FN_NOINLINE Option<T&> Option<T&>::FromCoro(std::coroutine_handle<promise_type> h) noexcept {
```

- **What:** What: drain an Option<T&> coroutine ramp into a value (CoroCarrier conversion).
- **Low-level:** Low-level: coroutine_handle resume/destroy; frame via detail::CoroFrameAlloc.
- **Cost:** Cost: zero (one resume + destroy, no allocation).
- **Thread:** Thread: any (synchronous ramp: resumes inline on the caller thread).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** zero (one resume + destroy, no allocation).
- **Source:** —
- **Since:** build 11300839

## `fn::Option::await_ready`

```cpp
bool await_ready() const noexcept { return opt.p_ != nullptr; }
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

## `fn::Option::await_suspend`

```cpp
void await_suspend(std::coroutine_handle<>) const noexcept {} const T& await_resume() const noexcept { return *opt.p_; }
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

## `fn::Option::await_ready`

```cpp
bool await_ready() const noexcept { return opt.p_ != nullptr; }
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

## `fn::Option::await_suspend`

```cpp
void await_suspend(std::coroutine_handle<>) const noexcept {} T& await_resume() noexcept { return *opt.p_; }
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

## `fn::Option::await_ready`

```cpp
bool await_ready() const noexcept { return opt.p_ != nullptr; }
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

## `fn::Option::await_suspend`

```cpp
void await_suspend(std::coroutine_handle<>) const noexcept {} T& await_resume() noexcept { return *opt.p_; }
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

## `fn::Filter`

```cpp
template <typename T> template <typename Pred> Option<T&> Option<T&>::Filter(Pred&& pred) const {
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
template <typename T> template <typename FnT> auto Option<T&>::Map(FnT&& fn) const -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>> {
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
template <typename T> template <typename FnT> auto Option<T&>::Map(FnT&& fn) -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, T&>>> {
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
template <typename T> template <typename FnT> auto Option<T&>::AndThen(FnT&& fn) const {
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
template <typename T> template <typename FnT> auto Option<T&>::AndThen(FnT&& fn) {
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
template <typename T> template <typename FnT> Option<T&> Option<T&>::OrElse(FnT&& fn) const {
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
template <typename T> template <typename FnT> const Option<T&>& Option<T&>::Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>) {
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
template <typename T> template <typename FnT> Option<T&>&& Option<T&>::Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>) {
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

## `fn::Tuple`

```cpp
template <typename... Ts> Tuple(Ts...) -> Tuple<Ts...>;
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

## `fn::Tuple::ToStdTuple`

```cpp
constexpr std::tuple<T0> ToStdTuple() const& requires std::is_copy_constructible_v<T0> { return {_0}; }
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

## `fn::Tuple::ToStdTuple`

```cpp
constexpr std::tuple<T0> ToStdTuple() && { return {std::move(_0)}; }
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

## `fn::Tuple::ToStdTuple`

```cpp
constexpr std::tuple<T0, T1> ToStdTuple() const& requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1>) { return {_0, _1}; }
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

## `fn::Tuple::ToStdTuple`

```cpp
constexpr std::tuple<T0, T1> ToStdTuple() && { return {std::move(_0), std::move(_1)}; }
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

## `fn::Tuple::ToStdTuple`

```cpp
constexpr std::tuple<T0, T1, T2> ToStdTuple() const& requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> && std::is_copy_constructible_v<T2>) { return {_0, _1, _2}; }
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

## `fn::Tuple::ToStdTuple`

```cpp
constexpr std::tuple<T0, T1, T2> ToStdTuple() && { return {std::move(_0), std::move(_1), std::move(_2)}; }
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

## `fn::Tuple::ToStdTuple`

```cpp
constexpr std::tuple<T0, T1, T2, T3> ToStdTuple() const& requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> && std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3>) {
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

## `fn::Tuple::ToStdTuple`

```cpp
constexpr std::tuple<T0, T1, T2, T3> ToStdTuple() && {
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

## `fn::Tuple::ToStdTuple`

```cpp
constexpr std::tuple<T0, T1, T2, T3, T4> ToStdTuple() const& requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> && std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> && std::is_copy_constructibl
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

## `fn::Tuple::ToStdTuple`

```cpp
constexpr std::tuple<T0, T1, T2, T3, T4> ToStdTuple() && {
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

## `fn::Tuple::ToStdTuple`

```cpp
constexpr std::tuple<T0, T1, T2, T3, T4, T5> ToStdTuple() const& requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> && std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> && std::is_copy_construc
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

## `fn::Tuple::ToStdTuple`

```cpp
constexpr std::tuple<T0, T1, T2, T3, T4, T5> ToStdTuple() && {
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

## `fn::Tuple::ToStdTuple`

```cpp
constexpr std::tuple<T0, T1, T2, T3, T4, T5, T6> ToStdTuple() const& requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> && std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> && std::is_copy_cons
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

## `fn::Tuple::ToStdTuple`

```cpp
constexpr std::tuple<T0, T1, T2, T3, T4, T5, T6> ToStdTuple() && {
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

## `fn::Tuple::ToStdTuple`

```cpp
constexpr std::tuple<T0, T1, T2, T3, T4, T5, T6, T7> ToStdTuple() const& requires (std::is_copy_constructible_v<T0> && std::is_copy_constructible_v<T1> && std::is_copy_constructible_v<T2> && std::is_copy_constructible_v<T3> && std::is_copy_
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

## `fn::Tuple::ToStdTuple`

```cpp
constexpr std::tuple<T0, T1, T2, T3, T4, T5, T6, T7> ToStdTuple() && {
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

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*