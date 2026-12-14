# API: `sdk/include/fn/match.hpp`

## `fn::Match`

```cpp
template <typename T, typename OnSome, typename OnNone> constexpr auto Match(const Option<T> &opt, OnSome &&on_some, OnNone &&on_none) -> std::common_type_t<std::invoke_result_t<OnSome, const T &>, std::invoke_result_t<OnNone>> {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Match`

```cpp
template <typename T, typename OnSome, typename OnNone> constexpr auto Match(Option<T> &&opt, OnSome &&on_some, OnNone &&on_none) -> std::common_type_t<std::invoke_result_t<OnSome, T &&>, std::invoke_result_t<OnNone>> {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Match`

```cpp
template <typename T, typename E, typename OnOk, typename OnErr> constexpr auto Match(const Result<T, E> &res, OnOk &&on_ok, OnErr &&on_err) -> std::common_type_t<std::invoke_result_t<OnOk, const T &>, std::invoke_result_t<OnErr, const E &>
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Match`

```cpp
template <typename E, typename OnOk, typename OnErr> constexpr auto Match(const Result<void, E> &res, OnOk &&on_ok, OnErr &&on_err) -> std::common_type_t<std::invoke_result_t<OnOk>, std::invoke_result_t<OnErr, const E &>> {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
