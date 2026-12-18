# API: `sdk/include/fn/option_core.hpp`

## `fn::Ok`

```cpp
template <typename T> constexpr OkValue<std::decay_t<T>> Ok(T&& val) noexcept( std::is_nothrow_constructible_v<std::decay_t<T>, T&&>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Ok`

```cpp
constexpr OkValue<void> Ok() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Err`

```cpp
template <typename E> constexpr ErrValue<std::decay_t<E>> Err(E&& err, std::source_location loc = std::source_location::current()) noexcept( std::is_nothrow_constructible_v<std::decay_t<E>, E&&>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::Ptr`

```cpp
T* Ptr() noexcept { return reinterpret_cast<T*>(storage_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::Ptr`

```cpp
const T* Ptr() const noexcept { return reinterpret_cast<const T*>(storage_); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::__declspec`

```cpp
__declspec(noinline) static Option FromCoro(std::coroutine_handle<promise_type> h) noexcept;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::Reset`

```cpp
void Reset() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::HasValue`

```cpp
constexpr bool HasValue() const noexcept { return has_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::Value`

```cpp
T& Value() noexcept { FN_ASSERT(has_, ); return *Ptr(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::Value`

```cpp
const T& Value() const noexcept { FN_ASSERT(has_, ); return *Ptr(); }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::ValueOr`

```cpp
T ValueOr(T fallback) const& noexcept(std::is_nothrow_copy_constructible_v<T>) requires std::is_copy_constructible_v<T> {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::ValueOr`

```cpp
T ValueOr(T fallback) && noexcept(std::is_nothrow_move_constructible_v<T>) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::Filter`

```cpp
template <typename Pred> Option Filter(Pred&& pred) const&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::Filter`

```cpp
template <typename Pred> Option Filter(Pred&& pred) &&;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::Map`

```cpp
template <typename FnT> auto Map(FnT&& fn) const& -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>>;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::Map`

```cpp
template <typename FnT> auto Map(FnT&& fn) && -> Option<std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>>;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::AndThen`

```cpp
template <typename FnT> auto AndThen(FnT&& fn) const& noexcept( std::is_nothrow_invocable_v<FnT, const T&> && detail::AndThenTraits<std::remove_cvref_t<std::invoke_result_t<FnT, const T&>>>::kNothrow);
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::AndThen`

```cpp
template <typename FnT> auto AndThen(FnT&& fn) && noexcept( std::is_nothrow_invocable_v<FnT, T&&> && detail::AndThenTraits<std::remove_cvref_t<std::invoke_result_t<FnT, T&&>>>::kNothrow);
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::OrElse`

```cpp
template <typename FnT> Option OrElse(FnT&& fn) const& noexcept( std::is_nothrow_copy_constructible_v<T> && std::is_nothrow_invocable_v<FnT> && (std::is_void_v<std::invoke_result_t<FnT>> || std::is_nothrow_constructible_v<Option, std::invok
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::OrElse`

```cpp
template <typename FnT> Option OrElse(FnT&& fn) && noexcept( std::is_nothrow_move_constructible_v<T> && std::is_nothrow_invocable_v<FnT> && (std::is_void_v<std::invoke_result_t<FnT>> || std::is_nothrow_constructible_v<Option, std::invoke_re
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::Tap`

```cpp
template <typename FnT> const Option& Tap(FnT&& fn) const& noexcept(std::is_nothrow_invocable_v<FnT, const T&>);
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Option::Tap`

```cpp
template <typename FnT> Option&& Tap(FnT&& fn) && noexcept(std::is_nothrow_invocable_v<FnT, T&>);
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
