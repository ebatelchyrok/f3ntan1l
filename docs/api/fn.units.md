# API: `sdk/include/fn/units.hpp`

## `fn::Quantity::Raw`

```cpp
constexpr Rep Raw() const noexcept { return rep_; }
```

- **What:** What: голое число (единственный явный выход из единицы).
- **Low-level:** Low-level: чистое чтение поля, ни во что не lowers.
- **Cost:** Cost: 0 байт в .obj; один регистр.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** build 11300839

## `fn::TicksToDuration`

```cpp
constexpr Duration TicksToDuration(int32_t ticks, float tick_dt = 1.0f / kDefaultTickHz) noexcept {
```

- **What:** What: тики игрового времени в Duration (дефолт kDefaultTickHz).
- **Low-level:** Low-level: чистое constexpr-умножение, ни во что не lowers.
- **Cost:** Cost: 0 байт в .obj; один регистр.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** build 11300839

## `fn::literals_detail::ParseIntLiteral`

```cpp
consteval unsigned long long ParseIntLiteral(const char* s, std::size_t n) noexcept {
```

- **What:** What: значение десятичной строки на компиляции (движок int-литералов
- **Low-level:** Low-level: чистый consteval-цикл без исключений (AGENTS.md §3).
- **Cost:** Cost: только время компиляции; в .obj попадает готовое число.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** только время компиляции; в .obj попадает готовое число.
- **Source:** —
- **Since:** build 11300839

## `fn::literals_detail::AllDec`

```cpp
consteval bool AllDec(const char* s, std::size_t n) noexcept {
```

- **What:** What: проверка «строка — непустые десятичные цифры» для int-литералов
- **Low-level:** Low-level: чистый consteval-цикл, ни во что не lowers.
- **Cost:** Cost: только время компиляции.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** только время компиляции.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).