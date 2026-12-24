# API: `sdk/include/fn/json.hpp`

## `fn::json::Describe`

```cpp
constexpr const char *Describe(Err e) noexcept {
```

- **What:** What: текст ошибки парсера (статическая строка, never null).
- **Low-level:** Low-level: чистый switch, ни во что не lowers.
- **Cost:** без аллокаций, constexpr.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций, constexpr.
- **Source:** —
- **Since:** —

## `fn::json::HexVal`

```cpp
constexpr uint32_t HexVal(char c) noexcept {
```

- **What:** What: значение hex-цифры (0xFF когда не hex).
- **Low-level:** Low-level: сравнения, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::json::UnescapeTo`

```cpp
inline uint32_t UnescapeTo(std::string_view raw, std::span<char> out) noexcept {
```

- **What:** What: развернуть escapes JSON-строки в буфер вызывающего.
- **Low-level:** Low-level: проход по срезу с записью, ни во что не lowers.
- **Cost:** O(n); пишет не более out.size(), возвращает нужную длину.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n); пишет не более out.size(), возвращает нужную длину.
- **Source:** —
- **Since:** —

## `fn::json::FormatDouble`

```cpp
inline uint32_t FormatDouble(double v, std::span<char> out, int digits = 17) noexcept {
```

- **What:** What: записать double текстом с round-trip parse(write(x)) == x
- **Low-level:** Low-level: ExactMantissa (точная целая арифметика) + FormatDec, одна
- **Cost:** O(цифры + порядок); стек ~0.6 КБ.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(цифры + порядок); стек ~0.6 КБ.
- **Source:** —
- **Since:** —

## `fn::json::WriteDoubleRaw`

```cpp
template <typename Buf> void WriteDoubleRaw(::fn::JsonWriter<Buf> &w, double v, int digits = 17) noexcept {
```

- **What:** What: записать число в JsonWriter через FormatDouble (round-trip).
- **Low-level:** Low-level: FormatDouble в стек + raw, ни во что не lowers.
- **Cost:** O(цифры); без аллокаций (стек 40 байт).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(цифры); без аллокаций (стек 40 байт).
- **Source:** —
- **Since:** —

## `fn::json::SaxParse`

```cpp
template <typename Handler> Error SaxParse(std::string_view text, Handler &h) noexcept {
```

- **What:** What: разобрать JSON SAX-обработчиком без аллокаций.
- **Low-level:** Low-level: один проход по срезу, вызовы H::On*, ни во что не lowers.
- **Cost:** O(n); без аллокаций.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n); без аллокаций.
- **Source:** —
- **Since:** —

## `fn::json::Doc::Parse`

```cpp
Error Parse(std::string_view text) noexcept {
```

- **What:** What: разобрать JSON-текст в дерево (узлы — в арене вызывающего).
- **Low-level:** Low-level: SaxParse + DomBuilder, ни во что не lowers.
- **Cost:** O(n + узлы); без аллокаций (переполнение -> Overflow).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n + узлы); без аллокаций (переполнение -> Overflow).
- **Source:** —
- **Since:** —

## `fn::json::Doc::Count`

```cpp
uint32_t Count() const noexcept { return nodes.Size(); }
```

- **What:** What: число узлов в дереве.
- **Low-level:** Low-level: чтение размера, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::json::Doc::Root`

```cpp
uint32_t Root() const noexcept { return root; }
```

- **What:** What: корень документа (kNone когда пуст).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::json::Doc::At`

```cpp
const Node *At(uint32_t idx) const noexcept {
```

- **What:** What: узел по индексу (nullptr вне диапазона).
- **Low-level:** Low-level: проверка границ, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::json::Doc::Children`

```cpp
uint32_t Children(uint32_t idx) const noexcept {
```

- **What:** What: число прямых детей узла.
- **Low-level:** Low-level: проход по next_sibling, ни во что не lowers.
- **Cost:** O(дети).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(дети).
- **Source:** —
- **Since:** —

## `fn::json::Doc::ChildAt`

```cpp
uint32_t ChildAt(uint32_t idx, uint32_t n) const noexcept {
```

- **What:** What: n-й прямой ребёнок узла (kNone когда нет).
- **Low-level:** Low-level: проход по next_sibling, ни во что не lowers.
- **Cost:** O(дети).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(дети).
- **Source:** —
- **Since:** —

## `fn::json::Doc::Find`

```cpp
::fn::Option<uint32_t> Find(uint32_t idx, std::string_view key) const noexcept {
```

- **What:** What: ребёнок объекта по ключу (пусто когда нет).
- **Low-level:** Low-level: линейный проход по детям, ни во что не lowers.
- **Cost:** O(дети x len).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(дети x len).
- **Source:** —
- **Since:** —

## `fn::json::Doc::AppendChild`

```cpp
::fn::Option<uint32_t> AppendChild(uint32_t parent, Node n) noexcept {
```

- **What:** What: добавить ребёнка к узлу (kNone = новый корень).
- **Low-level:** Low-level: Push + сшивка sibling, ни во что не lowers.
- **Cost:** O(1) при последовательных вставках в тот же узел (хинт хвоста), O(дети) при смене родителя; Overflow когда арена полна.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) при последовательных вставках в тот же узел (хинт хвоста), O(дети) при смене родителя; Overflow когда арена полна.
- **Source:** —
- **Since:** —

## `fn::json::Doc::AsInt`

```cpp
int64_t AsInt(uint32_t idx, int64_t fallback = 0) const noexcept {
```

- **What:** What: целое значение узла (fallback когда не число/строка-число).
- **Low-level:** Low-level: чтение поля или ScanMagnitude, ни во что не lowers.
- **Cost:** O(len) для строк, O(1) иначе.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(len) для строк, O(1) иначе.
- **Source:** —
- **Since:** —

## `fn::json::Doc::AsDouble`

```cpp
double AsDouble(uint32_t idx, double fallback = 0.0) const noexcept {
```

- **What:** What: вещественное значение узла (fallback когда не число).
- **Low-level:** Low-level: чтение поля или ScanFloat, ни во что не lowers.
- **Cost:** O(len) для строк, O(1) иначе.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(len) для строк, O(1) иначе.
- **Source:** —
- **Since:** —

## `fn::json::Doc::AsBool`

```cpp
bool AsBool(uint32_t idx, bool fallback = false) const noexcept {
```

- **What:** What: логическое значение узла (строки "true"/"false" тоже).
- **Low-level:** Low-level: чтение поля или сравнение, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::json::Parse`

```cpp
template <typename T, std::size_t Cap, std::size_t StrCap> ::fn::Result<uint32_t, Error> Parse(const Doc<Cap, StrCap> &doc, T &out) noexcept {
```

- **What:** What: разобрать готовое дерево в агрегат (неизвестные поля — счётчик).
- **Low-level:** Low-level: ForEachField + Find по ключам, ни во что не lowers.
- **Cost:** O(поля x дети); без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля x дети); без аллокаций.
- **Source:** —
- **Since:** —

## `fn::json::Write`

```cpp
template <typename Buf, typename T> void Write(::fn::JsonWriter<Buf> &w, const T &v) {
```

- **What:** What: записать агрегат в JSON-строитель (аннотации пропускаются).
- **Low-level:** Low-level: только Append-вызовы JsonWriter, ни во что не lowers.
- **Cost:** O(поля); без аллокаций. Вложенность глубже 32 контейнеров — fail-closed: поддерево заменяется
- **Thread:** owning thread (строитель принадлежит вызывающему).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля); без аллокаций. Вложенность глубже 32 контейнеров — fail-closed: поддерево заменяется
- **Source:** —
- **Since:** —

## `fn::json::WriteDoc`

```cpp
template <typename Buf, std::size_t Cap, std::size_t StrCap> void WriteDoc(::fn::JsonWriter<Buf> &w, const Doc<Cap, StrCap> &doc, uint32_t node) {
```

- **What:** What: записать готовое дерево как JSON (для снимков и KV3-тела).
- **Low-level:** Low-level: только Append-вызовы JsonWriter, ни во что не lowers.
- **Cost:** O(узлы); без аллокаций. Вложенность глубже 32 контейнеров — fail-closed: поддерево заменяется
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(узлы); без аллокаций. Вложенность глубже 32 контейнеров — fail-closed: поддерево заменяется
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).