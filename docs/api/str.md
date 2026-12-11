# API: `sdk/include/fn/str.hpp`

## `fn::TrimLeft`

```cpp
constexpr std::string_view TrimLeft(std::string_view s, std::string_view chars = ) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::TrimRight`

```cpp
constexpr std::string_view TrimRight(std::string_view s, std::string_view chars = ) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Trim`

```cpp
constexpr std::string_view Trim(std::string_view s, std::string_view chars = ) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StartsWith`

```cpp
constexpr bool StartsWith(std::string_view s, std::string_view prefix) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::EndsWith`

```cpp
constexpr bool EndsWith(std::string_view s, std::string_view suffix) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Split`

```cpp
template <typename Visit> inline void Split(std::string_view s, char delim, Visit &&visit, bool keep_empty = false) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
