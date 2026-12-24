# API: `sdk/include/fn/timers.hpp`

## `fn::timers::Timer::Invalidate`

```cpp
constexpr void Invalidate() noexcept { id_ = 0; }
```

- **What:** What: отметить ручку мёртвой без верба (свой one-shot уже сработал).
- **Low-level:** Low-level: запись поля, ни во что не lowers.
- **Cost:** 0 байт в .obj; один регистр.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** —

## `fn::timers::Timer::Cancel`

```cpp
bool Cancel() noexcept {
```

- **What:** What: отменить таймер (повторная отмена — no-op, true).
- **Low-level:** Low-level: один верб Timer_Cancel (ядро идемпотентно: нет id = true).
- **Cost:** O(1) в ядерной таблице.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(1) в ядерной таблице.
- **Source:** —
- **Since:** —

## `fn::timers::After`

```cpp
inline Timer After(GameTime at, void (*fn)(void *ctx), void *ctx, uint64_t owner = dota::detail::g_PluginOwnerToken, FireLevel level = FireLevel::Game) noexcept {
```

- **What:** What: поставить одно-shot срабатывание на точку часов (тип точки = часы).
- **Low-level:** Low-level: один верб Timer_Arm (задержка = точка минус сейчас, минимум 1).
- **Cost:** O(1) в колесе; будильник срабатывает на ближайшем игровом тике.
- **Thread:** любой поток; колбэк — уровень level.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) в колесе; будильник срабатывает на ближайшем игровом тике.
- **Source:** —
- **Since:** —

## `fn::timers::After`

```cpp
inline Timer After(Tick at, void (*fn)(void *ctx), void *ctx, uint64_t owner = dota::detail::g_PluginOwnerToken, FireLevel level = FireLevel::Game) noexcept {
```

- **What:** What: поставить одно-shot срабатывание на тик (тип точки = часы Tick).
- **Low-level:** Low-level: один верб Timer_Arm (задержка — в тиках, минимум 1).
- **Cost:** O(1) в колесе; срабатывает на тике BeginTick.
- **Thread:** любой поток; колбэк — уровень level.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) в колесе; срабатывает на тике BeginTick.
- **Source:** —
- **Since:** —

## `fn::timers::After`

```cpp
inline Timer After(EngineTime at, void (*fn)(void *ctx), void *ctx, uint64_t owner = dota::detail::g_PluginOwnerToken, FireLevel level = FireLevel::Game) noexcept {
```

- **What:** What: поставить одно-shot срабатывание на точку движка.
- **Low-level:** Low-level: один верб Timer_Arm (задержка = точка минус сейчас, минимум тик).
- **Cost:** O(1) в колесе; будильник срабатывает на ближайшем игровом тике.
- **Thread:** любой поток; колбэк — уровень level.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) в колесе; будильник срабатывает на ближайшем игровом тике.
- **Source:** —
- **Since:** —

## `fn::timers::After`

```cpp
inline Timer After(WallTime at, void (*fn)(void *ctx), void *ctx, uint64_t owner = dota::detail::g_PluginOwnerToken, FireLevel level = FireLevel::Game) noexcept {
```

- **What:** What: поставить одно-shot срабатывание на точку монотонных часов.
- **Low-level:** Low-level: один верб Timer_Arm (задержка = точка минус сейчас, минимум тик).
- **Cost:** O(1) в колесе; будильник срабатывает на ближайшем игровом тике.
- **Thread:** любой поток; колбэк — уровень level.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) в колесе; будильник срабатывает на ближайшем игровом тике.
- **Source:** —
- **Since:** —

## `fn::timers::AfterGame`

```cpp
inline Timer AfterGame(Duration d, void (*fn)(void *ctx), void *ctx, uint64_t owner = dota::detail::g_PluginOwnerToken, FireLevel level = FireLevel::Game) noexcept {
```

- **What:** What: задержка на игровых часах (точка = сейчас + d).
- **Low-level:** Low-level: After(GameTime) поверх GameRules_GetGameTime.
- **Cost:** O(1) в колесе.
- **Thread:** любой поток; колбэк — уровень level.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) в колесе.
- **Source:** —
- **Since:** —

## `fn::timers::EveryGame`

```cpp
inline Timer EveryGame(Duration d, void (*fn)(void *ctx), void *ctx, uint64_t owner = dota::detail::g_PluginOwnerToken, FireLevel level = FireLevel::Game) noexcept {
```

- **What:** What: периодический таймер на игровых часах (первое срабатывание через d).
- **Low-level:** Low-level: один верб Timer_Arm с периодом; остановка — Cancel/выгрузка.
- **Cost:** O(1) на срабатывание; дрейф не копится (от огневого штампа).
- **Thread:** любой поток; колбэк — уровень level.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) на срабатывание; дрейф не копится (от огневого штампа).
- **Source:** —
- **Since:** —

## `fn::timers::AfterTick`

```cpp
inline Timer AfterTick(Duration d, void (*fn)(void *ctx), void *ctx, uint64_t owner = dota::detail::g_PluginOwnerToken, FireLevel level = FireLevel::Game) noexcept {
```

- **What:** What: задержка в тиках (точка = сейчас + d).
- **Low-level:** Low-level: Timer_Arm на шкале Tick (минимум 1 тик).
- **Cost:** O(1) в колесе.
- **Thread:** любой поток; колбэк — уровень level.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) в колесе.
- **Source:** —
- **Since:** —

## `fn::timers::AfterEngine`

```cpp
inline Timer AfterEngine(Duration d, void (*fn)(void *ctx), void *ctx, uint64_t owner = dota::detail::g_PluginOwnerToken, FireLevel level = FireLevel::Game) noexcept {
```

- **What:** What: задержка на часах движка (точка = сейчас + d).
- **Low-level:** Low-level: Timer_Arm на шкале Engine (идёт на паузе).
- **Cost:** O(1) в колесе.
- **Thread:** любой поток; колбэк — уровень level.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) в колесе.
- **Source:** —
- **Since:** —

## `fn::timers::AfterWall`

```cpp
inline Timer AfterWall(Duration d, void (*fn)(void *ctx), void *ctx, uint64_t owner = dota::detail::g_PluginOwnerToken, FireLevel level = FireLevel::Game) noexcept {
```

- **What:** What: задержка на монотонных часах (точка = сейчас + d).
- **Low-level:** Low-level: Timer_Arm на шкале Wall.
- **Cost:** O(1) в колесе.
- **Thread:** любой поток; колбэк — уровень level.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) в колесе.
- **Source:** —
- **Since:** —

## `fn::timers::EveryTick`

```cpp
inline Timer EveryTick(Duration d, void (*fn)(void *ctx), void *ctx, uint64_t owner = dota::detail::g_PluginOwnerToken, FireLevel level = FireLevel::Game) noexcept {
```

- **What:** What: периодический таймер на тиках (первое срабатывание через d).
- **Low-level:** Low-level: один верб Timer_Arm с периодом в тиках.
- **Cost:** O(1) на срабатывание; дрейф не копится (от огневого штампа).
- **Thread:** любой поток; колбэк — уровень level.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) на срабатывание; дрейф не копится (от огневого штампа).
- **Source:** —
- **Since:** —

## `fn::timers::EveryEngine`

```cpp
inline Timer EveryEngine(Duration d, void (*fn)(void *ctx), void *ctx, uint64_t owner = dota::detail::g_PluginOwnerToken, FireLevel level = FireLevel::Game) noexcept {
```

- **What:** What: периодический таймер на часах движка (первое срабатывание через d).
- **Low-level:** Low-level: один верб Timer_Arm с периодом в наносекундах.
- **Cost:** O(1) на срабатывание; дрейф не копится (от огневого штампа).
- **Thread:** любой поток; колбэк — уровень level.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) на срабатывание; дрейф не копится (от огневого штампа).
- **Source:** —
- **Since:** —

## `fn::timers::EveryWall`

```cpp
inline Timer EveryWall(Duration d, void (*fn)(void *ctx), void *ctx, uint64_t owner = dota::detail::g_PluginOwnerToken, FireLevel level = FireLevel::Game) noexcept {
```

- **What:** What: периодический таймер на монотонных часах (первое через d).
- **Low-level:** Low-level: один верб Timer_Arm с периодом в наносекундах.
- **Cost:** O(1) на срабатывание; дрейф не копится (от огневого штампа).
- **Thread:** любой поток; колбэк — уровень level.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) на срабатывание; дрейф не копится (от огневого штампа).
- **Source:** —
- **Since:** —

## `fn::timers::CancelByOwner`

```cpp
inline uint32_t CancelByOwner(uint64_t owner) noexcept {
```

- **What:** What: отменить все таймеры владельца (аварийный/тестовый путь выгрузки).
- **Low-level:** Low-level: один верб Timer_CancelByOwner.
- **Cost:** O(n) отменённых.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(n) отменённых.
- **Source:** —
- **Since:** —

## `fn::timers::AliveCount`

```cpp
inline uint32_t AliveCount(uint64_t owner) noexcept {
```

- **What:** What: число живых таймеров владельца (гейт выгрузки: после unload — 0).
- **Low-level:** Low-level: один верб Timer_AliveCount.
- **Cost:** O(1) счётчик реестра.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(1) счётчик реестра.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).