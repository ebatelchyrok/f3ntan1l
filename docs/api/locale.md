# API: `sdk/include/dota/locale.hpp`

## `dota::locale::FindText`

```cpp
inline const char *FindText(const Entry *table, size_t n, std::string_view key) noexcept {
```

- **What:** What: текст по ключу в одной таблице; nullptr, если ключа нет.
- **Low-level:** Low-level: линейный поиск по малой таблице (ключи пакета — десятки),
- **Cost:** Cost: O(N) сравнений строк, без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::locale::Resolve`

```cpp
inline Resolved Resolve(std::string_view key, const Entry *table, size_t n, const Entry *fallback_table, size_t fallback_n) noexcept {
```

- **What:** What: разрешить ключ: сначала активная таблица языка, затем запасная
- **Low-level:** Low-level: два FindText, без вербов хоста.
- **Cost:** Cost: O(N), без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::locale::GroupSep`

```cpp
constexpr char GroupSep(Lang lang) noexcept {
```

- **What:** What: разделитель групп разрядов: RU — пробел, EN — запятая.
- **Low-level:** Low-level: тернарник, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::locale::DecimalSep`

```cpp
constexpr char DecimalSep(Lang lang) noexcept {
```

- **What:** What: десятичный разделитель: RU — запятая, EN — точка.
- **Low-level:** Low-level: тернарник, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::locale::AppendGrouped`

```cpp
template <size_t N> void AppendGrouped(::fn::StrBuf<N> &out, uint64_t value, Lang lang) noexcept {
```

- **What:** What: целая часть числа группами по три с языковым разделителем.
- **Low-level:** Low-level: стековый буфер цифр, без вербов хоста и CRT.
- **Cost:** Cost: O(цифры), без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::locale::FormatNumber`

```cpp
template <size_t N> void FormatNumber(::fn::StrBuf<N> &out, int64_t value, Lang lang) noexcept {
```

- **What:** What: целое со знаком с группировкой ("1 234 567" / "1,234,567").
- **Low-level:** Low-level: знак + AppendGrouped, без вербов хоста и CRT.
- **Cost:** Cost: O(цифры), без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::locale::FormatNumber`

```cpp
template <size_t N> void FormatNumber(::fn::StrBuf<N> &out, double value, int precision, Lang lang) noexcept {
```

- **What:** What: дробное с фиксированной точностью и языковыми разделителями
- **Low-level:** Low-level: знак + целая часть + округление дроби полувверх,
- **Cost:** Cost: O(цифры), без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика.

## `dota::locale::FormatClock`

```cpp
template <size_t N> void FormatClock(::fn::StrBuf<N> &out, double seconds) noexcept {
```

- **What:** What: длительность компактными часами "M:SS" / "H:MM:SS" (таймеры, кулдауны).
- **Low-level:** Low-level: целочисленная арифметика + AppendUInt, без вербов хоста и CRT.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика.
