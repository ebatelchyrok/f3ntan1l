# API: `sdk/include/dota/access.hpp`

## `dota::access::ColorBlindKey`

```cpp
constexpr std::string_view ColorBlindKey(ColorBlind m) noexcept {
```

- **What:** What: ключ локализации имени режима (строка настроек из locale/*.json).
- **Low-level:** Low-level: чистый switch, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `dota::access::ClampFontScale`

```cpp
constexpr float ClampFontScale(float v) noexcept {
```

- **What:** What: зажать масштаб шрифта в [1.0, 2.0] (1.0 обычный, 1.25 крупный,
- **Low-level:** Low-level: два сравнения, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::access::FontSizePx`

```cpp
constexpr float FontSizePx(float base_px, const AccessSettings &s) noexcept {
```

- **What:** What: кегль в пикселях из базового и настроек (базовый уже в dp-токенах).
- **Low-level:** Low-level: умножение на clamp-нутый масштаб, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::access::LinearChannel`

```cpp
inline float LinearChannel(uint8_t c) noexcept {
```

- **What:** What: линеаризованная яркость канала sRGB (таблица 16 точек + lerp).
- **Low-level:** Low-level: табличный поиск, без вербов хоста и CRT.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::access::ContrastRatio`

```cpp
inline float ContrastRatio(Color fg, Color bg) noexcept {
```

- **What:** What: коэффициент контраста пары цветов по WCAG (L+0.05)/(L+0.05).
- **Low-level:** Low-level: LinearChannel обоих цветов, без вербов хоста и CRT.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::access::MeetsContrast`

```cpp
inline bool MeetsContrast(Color fg, Color bg, bool large_text) noexcept {
```

- **What:** What: проходит ли пара проверку контраста (каждый оверлей, §24.38):
- **Low-level:** Low-level: ContrastRatio + порог, без вербов хоста.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::access::EnsureContrast`

```cpp
inline Color EnsureContrast(Color fg, Color bg, bool large_text) noexcept {
```

- **What:** What: подтянуть цвет текста к проходящему: чёрный или белый — какой даёт
- **Low-level:** Low-level: два ContrastRatio, без вербов хоста.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::access::RemapForColorBlind`

```cpp
constexpr Color RemapForColorBlind(Color c, ColorBlind m) noexcept {
```

- **What:** What: пересчёт цвета под дефицит (палитра Okabe–Ito: красно-зелёную пару
- **Low-level:** Low-level: сравнения каналов, без вербов хоста.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::access::AdvanceFocus`

```cpp
constexpr uint32_t AdvanceFocus(uint32_t current, uint32_t count, int step) noexcept {
```

- **What:** What: следующий индекс фокуса в кольце из count элементов (Tab/Shift+Tab):
- **Low-level:** Low-level: целочисленная арифметика, без вербов хоста.
- **Cost:** Cost: O(1), без аллокаций.
- **Thread:** Thread: игровой поток. Thread level: Game
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** O(1), без аллокаций.
- **Source:** —
- **Since:** build 11300839

## `dota::access::HintFocusKey`

```cpp
constexpr std::string_view HintFocusKey() noexcept {
```

- **What:** What: ключ подсказки фокуса панели (озвучить при keyboard_only/screen_reader).
- **Low-level:** Low-level: константа, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::access::HintTimerKey`

```cpp
constexpr std::string_view HintTimerKey() noexcept {
```

- **What:** What: ключ подсказки таймера (звуковой сигнал вместо визуального, §24.38).
- **Low-level:** Low-level: константа, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::access::HintConflictKey`

```cpp
constexpr std::string_view HintConflictKey() noexcept {
```

- **What:** What: ключ подсказки строки конфликта («кто кого перебил», U-19).
- **Low-level:** Low-level: константа, без вербов хоста.
- **Cost:** Cost: ноль.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** build 11300839

## `dota::access::HintText`

```cpp
inline locale::Resolved HintText(std::string_view key, const locale::Entry *table, size_t n, const locale::Entry *fallback_table, size_t fallback_n) noexcept {
```

- **What:** What: текст подсказки для читалки: ключ a11y.* через таблицы перевода
- **Low-level:** Low-level: locale::Resolve, без вербов хоста.
- **Cost:** Cost: O(N), без аллокаций.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** O(N), без аллокаций.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).