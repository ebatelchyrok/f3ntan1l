# API: `sdk/include/fn/small_string.hpp`

## `fn::SmallString::Append`

```cpp
SmallString &Append(std::string_view sv) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SmallString::AppendUInt`

```cpp
SmallString &AppendUInt(uint64_t val) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SmallString::AppendInt`

```cpp
SmallString &AppendInt(int64_t val) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SmallString::AppendFloatFmt`

```cpp
SmallString &AppendFloatFmt(float val, int precision = 2) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SmallString::Format`

```cpp
template <typename... A> SmallString &Format(FmtString<std::type_identity_t<A>...> fmt, const A &...args) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SmallString::Clear`

```cpp
void Clear() noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SmallString::Truncated`

```cpp
constexpr bool Truncated() const noexcept { return trunc_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SmallString::Empty`

```cpp
constexpr bool Empty() const noexcept { return len_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SmallString::Size`

```cpp
constexpr size_t Size() const noexcept { return len_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SmallString::MaxSize`

```cpp
constexpr size_t MaxSize() const noexcept { return N - 1; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SmallString::View`

```cpp
constexpr std::string_view View() const noexcept { return {buf_, len_}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::SmallString::CStr`

```cpp
constexpr const char *CStr() const noexcept { return buf_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
