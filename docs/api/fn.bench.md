# API: `sdk/include/fn/bench.hpp`

## `fn::bench::double`

```cpp
using ClockFn = double (*)() noexcept;
```

- **What:** What: часы замера в наносекундах (тесты или CrtApi::NanoTime).
- **Low-level:** Low-level: указатель на функцию без состояния, ни во что не lowers.
- **Cost:** один вызов на границу замера.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — один вызов на границу замера.
- **Source:** —
- **Since:** —

## `fn::bench::SetClockForTests`

```cpp
inline void SetClockForTests(ClockFn c) noexcept { detail::g_clock = c; }
```

- **What:** What: подмена часов детерминированным источником для тестов.
- **Low-level:** Low-level: чтение/запись указателя, ни во что не lowers.
- **Cost:** один указатель; ноль в замере.
- **Thread:** вызывать до замеров, не во время.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — один указатель; ноль в замере.
- **Source:** —
- **Since:** —

## `fn::bench::NowNs`

```cpp
inline double NowNs() noexcept {
```

- **What:** What: текущее время в наносекундах (часы теста, CrtApi::NanoTime, иначе 0).
- **Low-level:** Low-level: CrtApi::NanoTime * 1e9 без аллокаций.
- **Cost:** один вызов верба.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — один вызов верба.
- **Source:** —
- **Since:** —

## `fn::bench::HasClock`

```cpp
inline bool HasClock() noexcept {
```

- **What:** What: известен ли источник времени (часы теста или верб хоста).
- **Low-level:** Low-level: чтение указателя/таблицы, ни во что не lowers.
- **Cost:** ноль в замере.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль в замере.
- **Source:** —
- **Since:** —

## `fn::bench::WriteGatewayJson`

```cpp
template <size_t N> void WriteGatewayJson(StrBuf<N>& sb, std::span<const Entry> entries, double regression_threshold_pct = 20.0) {
```

- **What:** What: отчёт в JSON схемы шлюза (schema 1, как bench/sdk_current.json).
- **Low-level:** Low-level: только Append-вызовы JsonWriter, без аллокаций и файлов.
- **Cost:** O(число сценариев).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(число сценариев).
- **Source:** —
- **Since:** —

## `fn::bench::IsRegression`

```cpp
constexpr bool IsRegression(double base_ns, double cur_ns, double threshold_pct) noexcept {
```

- **What:** What: регрессия ли текущий замер против базового (сигнал CI, R-20).
- **Low-level:** Low-level: чистая арифметика, ни во что не lowers.
- **Cost:** ноль.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — ноль.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).