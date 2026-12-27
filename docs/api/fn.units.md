# API: `sdk/include/fn/units.hpp`

## `fn::Quantity::Raw`

```cpp
constexpr Rep Raw() const noexcept { return rep_; }
```

- **What:** голое число (единственный явный выход из единицы).
- **Low-level:** чистое чтение поля, ни во что не lowers.
- **Cost:** 0 байт в .obj; один регистр.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** —

## `fn::TicksToDuration`

```cpp
constexpr Duration TicksToDuration(int32_t ticks, float tick_dt = 1.0f / kDefaultTickHz) noexcept {
```

- **What:** тики игрового времени в Duration (дефолт kDefaultTickHz).
- **Low-level:** чистое constexpr-умножение, ни во что не lowers.
- **Cost:** 0 байт в .obj; один регистр.
- **Thread:** any; constant-evaluated.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** —

## `fn::literals_detail::ParseIntLiteral`

```cpp
consteval unsigned long long ParseIntLiteral(const char* s, std::size_t n) noexcept {
```

- **What:** значение десятичной строки на компиляции (движок int-литералов _ticks/_hp/_gold); переполнение глушится в kCap + 1, не-цифры — в 0.
- **Low-level:** чистый consteval-цикл без исключений (AGENTS.md §3).
- **Cost:** только время компиляции; в .obj попадает готовое число.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** только время компиляции; в .obj попадает готовое число.
- **Source:** —
- **Since:** —

## `fn::literals_detail::AllDec`

```cpp
consteval bool AllDec(const char* s, std::size_t n) noexcept {
```

- **What:** проверка «строка — непустые десятичные цифры» для int-литералов (шестнадцатеричные/разделители отклоняются с [SAM166-E32]).
- **Low-level:** чистый consteval-цикл, ни во что не lowers.
- **Cost:** только время компиляции.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** только время компиляции.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).