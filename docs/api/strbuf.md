# API: `sdk/include/fn/strbuf.hpp`

## `fn::FloatSink::put`

```cpp
constexpr void put(char c) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FormatFloat`

```cpp
constexpr size_t FormatFloat(float v, int precision, std::span<char> out) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StrBuf::Append`

```cpp
StrBuf& Append(std::string_view sv) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StrBuf::AppendUInt`

```cpp
StrBuf& AppendUInt(uint64_t val) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StrBuf::AppendInt`

```cpp
StrBuf& AppendInt(int64_t val) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StrBuf::AppendFloatFmt`

```cpp
StrBuf& AppendFloatFmt(float val, int precision = 2) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StrBuf::AppendFloat`

```cpp
StrBuf& AppendFloat(float val, int decimals = 2) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StrBuf::Format`

```cpp
template <typename... Args> StrBuf& Format(const char* fmt, Args... args) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StrBuf::Clear`

```cpp
void Clear() noexcept { len_ = 0; trunc_ = false; buf_[0] = ; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StrBuf::Truncated`

```cpp
constexpr bool Truncated() const noexcept { return trunc_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StrBuf::Empty`

```cpp
constexpr bool Empty() const noexcept { return len_ == 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StrBuf::Size`

```cpp
constexpr size_t Size() const noexcept { return len_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StrBuf::View`

```cpp
constexpr std::string_view View() const noexcept { return {buf_, len_}; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::StrBuf::CStr`

```cpp
constexpr const char* CStr() const noexcept { return buf_; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FormatValue`

```cpp
template <size_t C> void FormatValue(StrBuf<C> &sb, int, bool v) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FormatValue`

```cpp
template <size_t C> void FormatValue(StrBuf<C> &sb, int, char v) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FormatValue`

```cpp
template <size_t C> void FormatValue(StrBuf<C> &sb, int, std::string_view v) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FormatValue`

```cpp
template <size_t C> void FormatValue(StrBuf<C> &sb, int, const char *v) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::FormatValue`

```cpp
void FormatValue(StrBuf<C> &sb, int, const T &v) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::EmitFmtAt`

```cpp
template <size_t C> void EmitFmtAt(StrBuf<C> &, int, size_t) noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::EmitFmtAt`

```cpp
template <size_t C, typename First, typename... Rest> void EmitFmtAt(StrBuf<C> &sb, int prec, size_t i, const First &f, const Rest &...r) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::AppendFmt`

```cpp
template <size_t C, typename... A> void AppendFmt(StrBuf<C> &sb, FmtString<std::type_identity_t<A>...> fmt, const A &...args) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Fmt`

```cpp
template <size_t N, typename... A> StrBuf<N> Fmt(FmtString<std::type_identity_t<A>...> fmt, const A &...args) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Str::Append`

```cpp
void Append(std::string_view sv) {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Str::View`

```cpp
std::string_view View() const noexcept {
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Str::CStr`

```cpp
const char* CStr() const noexcept { return chars_.Size() > 0 ? chars_.begin() : ; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO

## `fn::Str::Size`

```cpp
size_t Size() const noexcept { return chars_.Size() > 0 ? chars_.Size() - 1 : 0; }
```

- **What:** TODO
- **Low-level:** TODO
- **Cost:** TODO
- **Thread:** TODO
