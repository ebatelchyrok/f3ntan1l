# API: `sdk/include/dota/access.hpp`

## `dota::access::ColorBlindKey`

```cpp
constexpr std::string_view ColorBlindKey(ColorBlind m) noexcept {
```

- **What:** ключ локализации имени режима (строка настроек из locale/*.json).
- **Low-level:** чистый switch, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::access::ClampFontScale`

```cpp
constexpr float ClampFontScale(float v) noexcept {
```

- **What:** зажать масштаб шрифта в [1.0, 2.0] (1.0 обычный, 1.25 крупный, 1.5+ экстра). Вне диапазона — clamp, не ошибка.
- **Low-level:** два сравнения, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::access::FontSizePx`

```cpp
constexpr float FontSizePx(float base_px, const AccessSettings &s) noexcept {
```

- **What:** кегль в пикселях из базового и настроек (базовый уже в dp-токенах).
- **Low-level:** умножение на clamp-нутый масштаб, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::access::LinearChannel`

```cpp
inline float LinearChannel(uint8_t c) noexcept {
```

- **What:** линеаризованная яркость канала sRGB (таблица 16 точек + lerp). Точный pow — CRT и вне белого списка COFF, поэтому аппроксимация:
- **Low-level:** табличный поиск, без вербов хоста и CRT.
- **Cost:** O(1), без аллокаций.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::access::ContrastRatio`

```cpp
inline float ContrastRatio(Color fg, Color bg) noexcept {
```

- **What:** коэффициент контраста пары цветов по WCAG (L+0.05)/(L+0.05).
- **Low-level:** LinearChannel обоих цветов, без вербов хоста и CRT.
- **Cost:** O(1), без аллокаций.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::access::MeetsContrast`

```cpp
inline bool MeetsContrast(Color fg, Color bg, bool large_text) noexcept {
```

- **What:** проходит ли пара проверку контраста (каждый оверлей, §24.38): обычный текст 4.5, крупный (шрифт 1.25+) 3.0.
- **Low-level:** ContrastRatio + порог, без вербов хоста.
- **Cost:** O(1), без аллокаций.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::access::EnsureContrast`

```cpp
inline Color EnsureContrast(Color fg, Color bg, bool large_text) noexcept {
```

- **What:** подтянуть цвет текста к проходящему: чёрный или белый — какой даёт больший контраст с фоном (high_contrast делает то же принудительно).
- **Low-level:** два ContrastRatio, без вербов хоста.
- **Cost:** O(1), без аллокаций.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::access::RemapForColorBlind`

```cpp
constexpr Color RemapForColorBlind(Color c, ColorBlind m) noexcept {
```

- **What:** пересчёт цвета под дефицит (палитра Okabe–Ito: красно-зелёную пару видно как рыжий/сине-зелёный, сине-жёлтую — как синий/жёлтый). Доминанта канала — разница >64; альфу не трогаем.
- **Low-level:** сравнения каналов, без вербов хоста.
- **Cost:** O(1), без аллокаций.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::access::AdvanceFocus`

```cpp
constexpr uint32_t AdvanceFocus(uint32_t current, uint32_t count, int step) noexcept {
```

- **What:** следующий индекс фокуса в кольце из count элементов (Tab/Shift+Tab): шаг +1/-1 с заворотом; пустое кольцо — 0.
- **Low-level:** целочисленная арифметика, без вербов хоста.
- **Cost:** O(1), без аллокаций.
- **Thread:** игровой поток.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(1), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::access::HintFocusKey`

```cpp
constexpr std::string_view HintFocusKey() noexcept {
```

- **What:** ключ подсказки фокуса панели (озвучить при keyboard_only/screen_reader).
- **Low-level:** константа, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::access::HintTimerKey`

```cpp
constexpr std::string_view HintTimerKey() noexcept {
```

- **What:** ключ подсказки таймера (звуковой сигнал вместо визуального, §24.38).
- **Low-level:** константа, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::access::HintConflictKey`

```cpp
constexpr std::string_view HintConflictKey() noexcept {
```

- **What:** ключ подсказки строки конфликта («кто кого перебил», U-19).
- **Low-level:** константа, без вербов хоста.
- **Cost:** ноль.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::access::HintText`

```cpp
inline locale::Resolved HintText(std::string_view key, const locale::Entry *table, size_t n, const locale::Entry *fallback_table, size_t fallback_n) noexcept {
```

- **What:** текст подсказки для читалки: ключ a11y.* через таблицы перевода с падением в запасной язык (Resolve). Хост озвучивает при screen_reader.
- **Low-level:** locale::Resolve, без вербов хоста.
- **Cost:** O(N), без аллокаций.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — O(N), без аллокаций.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).