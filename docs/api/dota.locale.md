# API: `sdk/include/dota/locale.hpp`

## `dota::locale::FindText`

```cpp
inline const char *FindText(const Entry *table, size_t n, std::string_view key) noexcept {
```

- **What:** текст по ключу в одной таблице; nullptr, если ключа нет.
- **Low-level:** линейный поиск по малой таблице (ключи пакета — десятки), без вербов хоста.
- **Cost:** O(N) сравнений строк, без аллокаций.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(N) сравнений строк, без аллокаций.
- **Source:** —
- **Since:** —

## `dota::locale::Resolve`

```cpp
inline Resolved Resolve(std::string_view key, const Entry *table, size_t n, const Entry *fallback_table, size_t fallback_n) noexcept {
```

- **What:** разрешить ключ: сначала активная таблица языка, затем запасная (английская, en.json покрывает все ключи). Ключа нет нигде — текст "?", fell_back=true (пустой строки в UI не бывает).
- **Low-level:** два FindText, без вербов хоста.
- **Cost:** O(N), без аллокаций.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(N), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::locale::GroupSep`

```cpp
constexpr char GroupSep(Lang lang) noexcept {
```

- **What:** разделитель групп разрядов: RU — пробел, EN — запятая.
- **Low-level:** тернарник, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::locale::DecimalSep`

```cpp
constexpr char DecimalSep(Lang lang) noexcept {
```

- **What:** десятичный разделитель: RU — запятая, EN — точка.
- **Low-level:** тернарник, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::locale::AppendGrouped`

```cpp
template <size_t N> void AppendGrouped(::fn::StrBuf<N> &out, uint64_t value, Lang lang) noexcept {
```

- **What:** целая часть числа группами по три с языковым разделителем.
- **Low-level:** стековый буфер цифр, без вербов хоста и CRT.
- **Cost:** O(цифры), без аллокаций.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(цифры), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::locale::FormatNumber`

```cpp
template <size_t N> void FormatNumber(::fn::StrBuf<N> &out, int64_t value, Lang lang) noexcept {
```

- **What:** целое со знаком с группировкой ("1 234 567" / "1,234,567").
- **Low-level:** знак + AppendGrouped, без вербов хоста и CRT.
- **Cost:** O(цифры), без аллокаций.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(цифры), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::locale::FormatNumber`

```cpp
template <size_t N> void FormatNumber(::fn::StrBuf<N> &out, double value, int precision, Lang lang) noexcept {
```

- **What:** дробное с фиксированной точностью и языковыми разделителями ("3,14" / "3.14", "1 234,50" / "1,234.50").
- **Low-level:** знак + целая часть + округление дроби полувверх, без вербов хоста и CRT.
- **Cost:** O(цифры), без аллокаций.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(цифры), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::locale::FormatClock`

```cpp
template <size_t N> void FormatClock(::fn::StrBuf<N> &out, double seconds) noexcept {
```

- **What:** длительность компактными часами "M:SS" / "H:MM:SS" (таймеры, кулдауны). Цифры одинаковы в обоих языках; отрицательное — "0:00".
- **Low-level:** целочисленная арифметика + AppendUInt, без вербов хоста и CRT.
- **Cost:** O(1), без аллокаций.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).