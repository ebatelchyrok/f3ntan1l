# API: `sdk/include/fn/str.hpp`

## `fn::Describe`

```cpp
constexpr const char* Describe(ParseError e) noexcept {
```

- **What:** What: human-readable text for the error value (static string, never null).
- **Low-level:** Low-level: pure switch, no host verbs.
- **Cost:** no allocations, no locks, constexpr.
- **Thread:** any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Cheap — no allocations, no locks, constexpr.
- **Source:** —
- **Since:** —

## `fn::ErrorTraits::EmptyOption`

```cpp
static constexpr ParseError EmptyOption() noexcept { return ParseError::Empty; }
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
- **Since:** —

## `fn::ErrorTraits::OutOfMemory`

```cpp
static constexpr ParseError OutOfMemory() noexcept { return ParseError::Overflow; }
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
- **Since:** —

## `fn::TrimLeft`

```cpp
constexpr std::string_view TrimLeft(std::string_view s, std::string_view chars = ) noexcept {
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
- **Since:** —

## `fn::TrimRight`

```cpp
constexpr std::string_view TrimRight(std::string_view s, std::string_view chars = ) noexcept {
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
- **Since:** —

## `fn::Trim`

```cpp
constexpr std::string_view Trim(std::string_view s, std::string_view chars = ) noexcept {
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
- **Since:** —

## `fn::StartsWith`

```cpp
constexpr bool StartsWith(std::string_view s, std::string_view prefix) noexcept {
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
- **Since:** —

## `fn::EndsWith`

```cpp
constexpr bool EndsWith(std::string_view s, std::string_view suffix) noexcept {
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
- **Since:** —

## `fn::Split`

```cpp
template <typename Visit> inline void Split(std::string_view s, char delim, Visit &&visit, bool keep_empty = false) {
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
- **Since:** —

## `fn::ParseIntRawOk`

```cpp
constexpr bool ParseIntRawOk(std::string_view s, int32_t &out) noexcept {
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
- **Since:** —

## `fn::ParseUIntRawOk`

```cpp
constexpr bool ParseUIntRawOk(std::string_view s, uint32_t &out) noexcept {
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
- **Since:** —

## `fn::ParseFloatRawOk`

```cpp
constexpr bool ParseFloatRawOk(std::string_view s, float &out) noexcept {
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
- **Since:** —

## `fn::ParseInt`

```cpp
inline Result<int32_t, ParseError> ParseInt(std::string_view s) noexcept {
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
- **Since:** —

## `fn::ParseUInt`

```cpp
inline Result<uint32_t, ParseError> ParseUInt(std::string_view s) noexcept {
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
- **Since:** —

## `fn::ParseInt64`

```cpp
inline Result<int64_t, ParseError> ParseInt64(std::string_view s) noexcept {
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
- **Since:** —

## `fn::ParseUInt64`

```cpp
inline Result<uint64_t, ParseError> ParseUInt64(std::string_view s) noexcept {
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
- **Since:** —

## `fn::ParseFloat`

```cpp
inline Result<float, ParseError> ParseFloat(std::string_view s) noexcept {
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
- **Since:** —

## `fn::ParseDouble`

```cpp
inline Result<double, ParseError> ParseDouble(std::string_view s) noexcept {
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
- **Since:** —

## `fn::ToLowerChar`

```cpp
constexpr char ToLowerChar(char c) noexcept {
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
- **Since:** —

## `fn::ToUpperChar`

```cpp
constexpr char ToUpperChar(char c) noexcept {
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
- **Since:** —

## `fn::ToLower`

```cpp
inline void ToLower(std::span<char> s) noexcept {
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
- **Since:** —

## `fn::ToUpper`

```cpp
inline void ToUpper(std::span<char> s) noexcept {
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
- **Since:** —

## `fn::ToLowerCopy`

```cpp
inline size_t ToLowerCopy(std::string_view src, std::span<char> dst) noexcept {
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
- **Since:** —

## `fn::ToUpperCopy`

```cpp
inline size_t ToUpperCopy(std::string_view src, std::span<char> dst) noexcept {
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
- **Since:** —

## `fn::SplitTo`

```cpp
inline size_t SplitTo(std::string_view s, char delim, std::span<std::string_view> out, bool keep_empty = false) noexcept {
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
- **Since:** —

## `fn::Join`

```cpp
inline size_t Join(std::span<const std::string_view> parts, char delim, std::span<char> out) noexcept {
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
- **Since:** —

## `fn::JsonWriter::reset`

```cpp
void reset(Buf& b) noexcept { b_ = &b; depth_ = 0; first_[0] = true; expect_value_ = false; overflow_ = false; clipped_ = 0; }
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
- **Since:** —

## `fn::JsonWriter::Overflowed`

```cpp
bool Overflowed() const noexcept { return overflow_; }
```

- **What:** What: было ли отсечение слишком глубокого поддерева (см. класс).
- **Low-level:** Low-level: чтение липкого флага (сбрасывается только reset),
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::JsonWriter::preValue`

```cpp
void preValue() noexcept {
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
- **Since:** —

## `fn::JsonWriter::key`

```cpp
void key(std::string_view k) noexcept {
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
- **Since:** —

## `fn::JsonWriter::beginObject`

```cpp
void beginObject() noexcept { beginComposite(); }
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
- **Since:** —

## `fn::JsonWriter::endObject`

```cpp
void endObject() noexcept { endComposite(); }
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
- **Since:** —

## `fn::JsonWriter::beginArray`

```cpp
void beginArray() noexcept { beginComposite(); }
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
- **Since:** —

## `fn::JsonWriter::endArray`

```cpp
void endArray() noexcept { endComposite(); }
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
- **Since:** —

## `fn::JsonWriter::value`

```cpp
void value(std::string_view v) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); appendQuoted(v); }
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
- **Since:** —

## `fn::JsonWriter::value`

```cpp
void value(int64_t v) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->AppendInt(v); }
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
- **Since:** —

## `fn::JsonWriter::value`

```cpp
void value(uint64_t v) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->AppendUInt(v); }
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
- **Since:** —

## `fn::JsonWriter::value`

```cpp
void value(int32_t v) noexcept { value(static_cast<int64_t>(v)); }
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
- **Since:** —

## `fn::JsonWriter::value`

```cpp
void value(uint32_t v) noexcept { value(static_cast<uint64_t>(v)); }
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
- **Since:** —

## `fn::JsonWriter::value`

```cpp
void value(float v, int prec = 2) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->AppendFloatFmt(v, prec); }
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
- **Since:** —

## `fn::JsonWriter::value`

```cpp
void value(double v, int prec = 2) noexcept { value(static_cast<float>(v), prec); }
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
- **Since:** —

## `fn::JsonWriter::value`

```cpp
void value(bool v) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->Append(v ? : ); }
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
- **Since:** —

## `fn::JsonWriter::null`

```cpp
void null() noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->Append(); }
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
- **Since:** —

## `fn::JsonWriter::raw`

```cpp
void raw(std::string_view already_json) noexcept { if (b_ == nullptr || clipped_ != 0) return; preValue(); b_->Append(already_json); }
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
- **Since:** —

## `fn::JsonWriter::beginComposite`

```cpp
void beginComposite(std::string_view open) noexcept {
```

- **What:** What: открыть контейнер или null-заглушку за лимитом глубины.
- **Low-level:** Low-level: запятая родителя + "{" / "[" либо "null" + проглатывание.
- **Cost:** O(1) + Append.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) + Append.
- **Source:** —
- **Since:** —

## `fn::JsonWriter::endComposite`

```cpp
void endComposite(std::string_view close) noexcept {
```

- **What:** What: закрыть контейнер (за лимитом — проглотить до баланса).
- **Low-level:** Low-level: счётчик clipped_ либо "}" / "]" + depth--.
- **Cost:** O(1) + Append.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) + Append.
- **Source:** —
- **Since:** —

## `fn::JsonWriter::appendQuoted`

```cpp
void appendQuoted(std::string_view s) noexcept {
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
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).