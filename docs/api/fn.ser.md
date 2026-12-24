# API: `sdk/include/fn/ser.hpp`

## `fn::ser::Describe`

```cpp
constexpr const char *Describe(Err e) noexcept {
```

- **What:** What: текст ошибки кодека (статическая строка, never null).
- **Low-level:** Low-level: чистый switch, ни во что не lowers.
- **Cost:** без аллокаций, constexpr.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — без аллокаций, constexpr.
- **Source:** —
- **Since:** —

## `fn::ser::Writer::Counting`

```cpp
static Writer Counting() noexcept { return Writer{nullptr, 0xFFFFFFFFu}; }
```

- **What:** What: счётный прогон (без буфера, только длина).
- **Low-level:** Low-level: те же методы с buf=nullptr, ни во что не lowers.
- **Cost:** O(поля).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля).
- **Source:** —
- **Since:** —

## `fn::ser::Writer::Status`

```cpp
Error Status() const noexcept { return err; }
```

- **What:** What: первая ошибка записи с номером поля.
- **Low-level:** Low-level: чтение полей, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::ser::Writer::Size`

```cpp
std::size_t Size() const noexcept { return pos; }
```

- **What:** What: занятые байты буфера.
- **Low-level:** Low-level: чтение счётчика, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::ser::Writer::Fail`

```cpp
bool Fail(Err c, uint32_t field) noexcept {
```

- **What:** What: липкая первая ошибка записи с номером поля.
- **Low-level:** Low-level: запись полей, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::ser::Writer::PutByte`

```cpp
bool PutByte(uint8_t v, uint32_t field) noexcept {
```

- **What:** What: положить один байт (переполнение липкое).
- **Low-level:** Low-level: запись + счётчик, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::ser::Writer::PutBytes`

```cpp
bool PutBytes(const void *v, std::size_t n, uint32_t field) noexcept {
```

- **What:** What: положить сырые байты (переполнение липкое).
- **Low-level:** Low-level: копия + счётчик, ни во что не lowers.
- **Cost:** O(n).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n).
- **Source:** —
- **Since:** —

## `fn::ser::Writer::WriteVarint`

```cpp
bool WriteVarint(uint64_t v, uint32_t field = 0) noexcept {
```

- **What:** What: записать varint (младшие группы по 7 бит, MSB = продолжение).
- **Low-level:** Low-level: цикл до 10 байт, ни во что не lowers.
- **Cost:** O(байты).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(байты).
- **Source:** —
- **Since:** —

## `fn::ser::Writer::WriteTag`

```cpp
bool WriteTag(uint32_t field, Wire wire, uint32_t ctx = 0) noexcept {
```

- **What:** What: записать тег (field << 3 | wire) varint-ом.
- **Low-level:** Low-level: WriteVarint, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::ser::Writer::WriteZig32`

```cpp
bool WriteZig32(int32_t v, uint32_t field = 0) noexcept {
```

- **What:** What: записать знаковое как zigzag-varint.
- **Low-level:** Low-level: сдвиг + WriteVarint, ни во что не lowers.
- **Cost:** O(байты).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(байты).
- **Source:** —
- **Since:** —

## `fn::ser::Writer::WriteZig64`

```cpp
bool WriteZig64(int64_t v, uint32_t field = 0) noexcept {
```

- **What:** What: записать 64-битное знаковое как zigzag-varint.
- **Low-level:** Low-level: сдвиг + WriteVarint, ни во что не lowers.
- **Cost:** O(байты).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(байты).
- **Source:** —
- **Since:** —

## `fn::ser::Writer::WriteFixed32`

```cpp
bool WriteFixed32(uint32_t v, uint32_t field = 0) noexcept {
```

- **What:** What: записать fixed32 little-endian (float через bit_cast).
- **Low-level:** Low-level: 4 байта LE, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::ser::Writer::WriteFixed64`

```cpp
bool WriteFixed64(uint64_t v, uint32_t field = 0) noexcept {
```

- **What:** What: записать fixed64 little-endian (double через bit_cast).
- **Low-level:** Low-level: 8 байт LE, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::ser::Writer::WriteBytes`

```cpp
bool WriteBytes(std::string_view v, uint32_t field = 0) noexcept {
```

- **What:** What: записать байты с u32 LE длиной.
- **Low-level:** Low-level: длина + копия, ни во что не lowers.
- **Cost:** O(n).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n).
- **Source:** —
- **Since:** —

## `fn::ser::Writer::WriteHeader`

```cpp
bool WriteHeader(uint16_t version) noexcept {
```

- **What:** What: записать заголовок кадра (magic + version).
- **Low-level:** Low-level: fixed32 + 2 байта LE, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::ser::Reader::Status`

```cpp
Error Status() const noexcept { return err; }
```

- **What:** What: первая ошибка чтения с номером поля.
- **Low-level:** Low-level: чтение полей, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::ser::Reader::Remaining`

```cpp
std::size_t Remaining() const noexcept {
```

- **What:** What: непрочитанный остаток в байтах.
- **Low-level:** Low-level: вычитание курсоров, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::ser::Reader::Fail`

```cpp
bool Fail(Err c, uint32_t field) noexcept {
```

- **What:** What: липкая первая ошибка чтения с номером поля.
- **Low-level:** Low-level: запись полей, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::ser::Reader::ReadVarint`

```cpp
bool ReadVarint(uint64_t &v, uint32_t field = 0) noexcept {
```

- **What:** What: прочитать varint (до 10 байт, обрыв = Truncated).
- **Low-level:** Low-level: цикл с MSB-продолжением, ни во что не lowers.
- **Cost:** O(байты).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(байты).
- **Source:** —
- **Since:** —

## `fn::ser::Reader::ReadTag`

```cpp
bool ReadTag(uint32_t &field, Wire &wire) noexcept {
```

- **What:** What: прочитать тег (номер поля + wire-тип).
- **Low-level:** Low-level: ReadVarint + маски, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::ser::Reader::ReadFixed32`

```cpp
bool ReadFixed32(uint32_t &v, uint32_t field = 0) noexcept {
```

- **What:** What: прочитать fixed32 little-endian.
- **Low-level:** Low-level: 4 байта LE, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::ser::Reader::ReadFixed64`

```cpp
bool ReadFixed64(uint64_t &v, uint32_t field = 0) noexcept {
```

- **What:** What: прочитать fixed64 little-endian.
- **Low-level:** Low-level: 8 байт LE, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::ser::Reader::ReadBytes`

```cpp
bool ReadBytes(std::string_view &v, uint32_t field = 0) noexcept {
```

- **What:** What: прочитать байты с u32 LE длиной (вид в исходный срез).
- **Low-level:** Low-level: длина + подсрез, ни во что не lowers.
- **Cost:** O(1) + потребление.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) + потребление.
- **Source:** —
- **Since:** —

## `fn::ser::Reader::Skip`

```cpp
bool Skip(Wire wire, uint32_t field = 0) noexcept {
```

- **What:** What: пропустить поле по wire-типу (для неизвестных номеров).
- **Low-level:** Low-level: varint/fixed — курсор, bytes — длина, ни во что не lowers.
- **Cost:** O(пропуск).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(пропуск).
- **Source:** —
- **Since:** —

## `fn::ser::Reader::ReadHeader`

```cpp
bool ReadHeader(uint16_t &version) noexcept {
```

- **What:** What: прочитать и проверить заголовок кадра (magic + version).
- **Low-level:** Low-level: 6 байт LE + сравнение magic, ни во что не lowers.
- **Cost:** O(1).
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1).
- **Source:** —
- **Since:** —

## `fn::ser::WriteMessage`

```cpp
template <typename T> ::fn::Result<Stats, Error> WriteMessage(Writer &w, const T &v, uint16_t version = Schema<T>::kVersion) {
```

- **What:** What: записать кадр сообщения (заголовок + поля) поверх буфера.
- **Low-level:** Low-level: WriteHeader + теги по порядку (аннотации номеров не тратят).
- **Cost:** два прохода (замер + запись); без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — два прохода (замер + запись); без аллокаций.
- **Source:** —
- **Since:** —

## `fn::ser::ParseMessage`

```cpp
template <typename T> ::fn::Result<Stats, Error> ParseMessage(Reader &r, T &out) {
```

- **What:** What: разобрать кадр (magic + версия, чужие поля — счётчик).
- **Low-level:** Low-level: курсор + пропуск по wire-типу; правило append-only.
- **Cost:** O(байты); без аллокаций.
- **Thread:** owning thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(байты); без аллокаций.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).