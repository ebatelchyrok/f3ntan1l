# API: `sdk/include/fn/refined.hpp`

## `fn::Refined::Make`

```cpp
static Result<Refined, RefineFault> Make(T v) noexcept {
```

- **What:** What: проверяемое создание; вне диапазона предиката — Err(OutOfRange).
- **Low-level:** Low-level: чистый предикат + Result, ни во что не lowers.
- **Cost:** Cost: 0 байт в .obj сверх Result; предикат инлайнится.
- **Thread:** Thread: any. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** 0 байт в .obj сверх Result; предикат инлайнится.
- **Source:** —
- **Since:** build 11300839

## `fn::Refined::MakeChecked`

```cpp
template <auto V> static constexpr Refined MakeChecked() noexcept {
```

- **What:** What: создание с проверкой при компиляции; вне диапазона — [SAM166-E30].
- **Low-level:** Low-level: static_assert над предикатом, ни во что не lowers.
- **Cost:** Cost: только время компиляции; в .obj попадает готовое значение.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** только время компиляции; в .obj попадает готовое значение.
- **Source:** —
- **Since:** build 11300839

## `fn::Refined::Value`

```cpp
constexpr T Value() const noexcept { return value_; }
```

- **What:** What: голое значение (единственный явный выход из обёртки).
- **Low-level:** Low-level: чистое чтение поля, ни во что не lowers.
- **Cost:** Cost: 0 байт в .obj; один регистр.
- **Thread:** Thread: any; constant-evaluated. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).