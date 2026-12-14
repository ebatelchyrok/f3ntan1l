# API: `sdk/include/fn/format.hpp`

## `fn::FormatTo`

```cpp
template <typename Sink, typename... A> void FormatTo(Sink &s, FmtString<std::type_identity_t<A>...> fmt, const A &...args) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Format`

```cpp
template <size_t N, typename... A> StrBuf<N> Format(FmtString<std::type_identity_t<A>...> fmt, const A &...args) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
