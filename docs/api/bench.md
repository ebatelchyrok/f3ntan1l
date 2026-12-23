# API: `sdk/include/fn/bench.hpp`

## `fn::bench::double`

```cpp
using ClockFn = double (*)() noexcept;
```

- **What:** What: часы замера в наносекундах (тесты или CrtApi::NanoTime).
- **Low-level:** Low-level: указатель на функцию без состояния, ни во что не lowers.
- **Cost:** Cost: один вызов на границу замера.
- **Thread:** Thread: any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** один вызов на границу замера.
- **Source:** —
- **Since:** build 11300839

## `fn::bench::NowNs`

```cpp
inline double NowNs() noexcept {
```

- **What:** What: текущее время в наносекундах (часы теста, CrtApi::NanoTime, иначе 0).
- **Low-level:** Low-level: CrtApi::NanoTime * 1e9 без аллокаций.
- **Cost:** Cost: один вызов верба.
- **Thread:** Thread: any.
- **Unit:** double (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** один вызов верба.
- **Source:** —
- **Since:** build 11300839

## `fn::bench::HasClock`

```cpp
inline bool HasClock() noexcept {
```

- **What:** What: известен ли источник времени (часы теста или верб хоста).
- **Low-level:** Low-level: чтение указателя/таблицы, ни во что не lowers.
- **Cost:** Cost: ноль в замере.
- **Thread:** Thread: any.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль в замере.
- **Source:** —
- **Since:** build 11300839

## `fn::bench::WriteGatewayJson`

```cpp
template <size_t N> void WriteGatewayJson(StrBuf<N>& sb, std::span<const Entry> entries, double regression_threshold_pct = 20.0) {
```

- **What:** What: отчёт в JSON схемы шлюза (schema 1, как bench/sdk_current.json).
- **Low-level:** Low-level: только Append-вызовы JsonWriter, без аллокаций и файлов.
- **Cost:** Cost: O(число сценариев).
- **Thread:** Thread: any.
- **Unit:** void (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** O(число сценариев).
- **Source:** —
- **Since:** build 11300839

## `fn::bench::IsRegression`

```cpp
constexpr bool IsRegression(double base_ns, double cur_ns, double threshold_pct) noexcept {
```

- **What:** What: регрессия ли текущий замер против базового (сигнал CI, R-20).
- **Low-level:** Low-level: чистая арифметика, ни во что не lowers.
- **Cost:** Cost: ноль.
- **Thread:** Thread: any; constant-evaluated.
- **Unit:** bool (тип возврата)
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · изменения (`python tools/changelog.py --docs-out docs/api/CHANGES.md`). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).*