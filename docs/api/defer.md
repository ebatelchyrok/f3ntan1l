# API: `sdk/include/fn/defer.hpp`

## `fn::Defer::Dismiss`

```cpp
constexpr void Dismiss() noexcept { active_ = false; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Defer::IsActive`

```cpp
constexpr bool IsActive() const noexcept { return active_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Defer`

```cpp
template <typename FnT> Defer(FnT) -> Defer<FnT>;
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
