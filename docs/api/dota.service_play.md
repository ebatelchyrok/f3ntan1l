# API: `sdk/include/dota/service_play.hpp`

## `dota::view::OnScreen`

```cpp
inline bool OnScreen(Vector world, float margin_px = 0.0f) noexcept {
```

- **What:** видно ли место на экране (§24.29): проекция в экранные координаты и проверка попадания в прямоугольник окна с полем margin_px (dp).
- **Low-level:** Render_WorldToScreen + Render_ScreenSize; без API или верба — false.
- **Cost:** два верба отрисовки, без аллокаций и блокировок.
- **Thread:** draw thread.
- **Unit:** —
- **Thread level:** Draw
- **Phase:** —
- **Price:** Cheap — два верба отрисовки, без аллокаций и блокировок.
- **Source:** —
- **Since:** —

## `dota::notify::Prune`

```cpp
inline void Prune(Feed &f, float now_s) noexcept {
```

- **What:** убрать истёкшие уведомления (has_expiry и expires_s <= now_s).
- **Low-level:** проход по фиксированному массиву, без вербов хоста.
- **Cost:** O(kFeedCap)=O(8), без аллокаций и блокировок.
- **Thread:** any thread; one owner serializes writes.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(kFeedCap)=O(8), без аллокаций и блокировок.
- **Source:** —
- **Since:** —

## `dota::notify::Push`

```cpp
inline bool Push(Feed &f, const Note &n, float now_s) noexcept {
```

- **What:** поставить уведомление в ленту с учётом общего лимита частоты и
- **Low-level:** Prune + запись в фиксированный массив, без вербов хоста.
- **Cost:** O(kFeedCap)=O(8), без аллокаций и блокировок.
- **Thread:** any thread; one owner serializes writes.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(kFeedCap)=O(8), без аллокаций и блокировок.
- **Source:** —
- **Since:** —

## `dota::notify::Current`

```cpp
inline const Note *Current(const Feed &f, float now_s) noexcept {
```

- **What:** что показано сейчас — элемент с наибольшим priority среди неистёкших; nullptr, если лента пуста или всё истекло.
- **Low-level:** проход по фиксированному массиву, без вербов хоста.
- **Cost:** O(kFeedCap)=O(8), без аллокаций и блокировок.
- **Thread:** any thread; one owner serializes writes.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(kFeedCap)=O(8), без аллокаций и блокировок.
- **Source:** —
- **Since:** —

## `dota::notify::Toast`

```cpp
inline bool Toast(Feed &f, float now_s, std::string_view text, Duration show_for, uint8_t priority = 1) noexcept {
```

- **What:** всплывающее уведомление на show_for секунд (§24.31); show_for <= 0 — отказ без изменения ленты.
- **Low-level:** Note + Push, без вербов хоста.
- **Cost:** O(kFeedCap), без аллокаций.
- **Thread:** any thread; one owner serializes writes.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(kFeedCap), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::notify::Countdown`

```cpp
inline bool Countdown(Feed &f, float now_s, std::string_view label, Duration remaining, Vector pos = Vector(), uint8_t priority = 2) noexcept {
```

- **What:** обратный отсчёт до события: живёт remaining секунд, помнит остаток в value_s и мировой якорь pos; remaining <= 0 — отказ.
- **Low-level:** Note + Push, без вербов хоста.
- **Cost:** O(kFeedCap), без аллокаций.
- **Thread:** any thread; one owner serializes writes.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(kFeedCap), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::notify::World`

```cpp
inline bool World(Feed &f, float now_s, std::string_view text, Vector pos, Duration show_for, uint8_t priority = 1) noexcept {
```

- **What:** подпись у мировой точки на show_for секунд; show_for <= 0 — отказ.
- **Low-level:** Note + Push, без вербов хоста.
- **Cost:** O(kFeedCap), без аллокаций.
- **Thread:** any thread; one owner serializes writes.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(kFeedCap), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::chat::Allow`

```cpp
inline bool Allow(RateGate &g, uint32_t key, float now_s, float min_interval_s) noexcept {
```

- **What:** можно ли снова пинговать/писать ключ key в момент now_s: не чаще min_interval_s (<= 0 — без ограничения); ключ ника не хранит.
- **Low-level:** линейный поиск по 8 слотам, без вербов хоста.
- **Cost:** O(kCap)=O(8), без аллокаций и блокировок.
- **Thread:** game thread, обработчик действия пользователя.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** Cheap — O(kCap)=O(8), без аллокаций и блокировок.
- **Source:** —
- **Since:** —

## `dota::chat::Reset`

```cpp
inline void Reset(RateGate &g) noexcept { g = RateGate{}; }
```

- **What:** очистить ограничитель (новая игра, реплей, возврат в меню).
- **Low-level:** сброс фиксированного массива, без вербов хоста.
- **Cost:** ноль.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::net::WithLatency`

```cpp
inline Duration WithLatency(Enum::UnitOrder kind, Duration base) noexcept {
```

- **What:** тайминг с поправкой на задержку приказа (O-22/§24.36): base + OrderLatencyFor(kind) при доверии > 0; без сигнала хоста — base как есть.
- **Low-level:** OrderLatencyFor (один верб статистики канала), без аллокаций.
- **Cost:** O(Kinds + Cap^2), без аллокаций.
- **Thread:** any thread, any tick phase.
- **Unit:** Duration (тип возврата)
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Cheap — O(Kinds + Cap^2), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::net::HighLatency`

```cpp
inline bool HighLatency(Enum::UnitOrder kind, Duration threshold) noexcept {
```

- **What:** предупреждать ли о высокой задержке для точной фичи (§24.36): оценка есть (доверие > 0) и строго больше порога threshold.
- **Low-level:** OrderLatencyFor, без вербов сверх него и аллокаций.
- **Cost:** O(Kinds + Cap^2), без аллокаций.
- **Thread:** any thread, any tick phase.
- **Unit:** —
- **Thread level:** Any
- **Phase:** any thread, any tick phase.
- **Price:** Cheap — O(Kinds + Cap^2), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::modes::Supports`

```cpp
constexpr bool Supports(uint32_t plugin_modes, uint32_t host_mode) noexcept {
```

- **What:** поддерживает ли плагин режим хоста (K-15, §24.34): kModeAny — любой известный одиночный бит; иначе бит host_mode обязан входить в plugin_modes. Неизвестный/нулевой/мультибитный host_mode — отказ (fail closed).
- **Low-level:** чистое сравнение битов, без вербов хоста.
- **Cost:** ноль.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `dota::patch::VerbDisabled`

```cpp
inline bool VerbDisabled(const char *verb) noexcept {
```

- **What:** сломан ли верб текущим патчем (таблица отключённых вербов patch_disabled_gen.hpp).
- **Low-level:** FindPatchDisabledReason, без вербов хоста.
- **Cost:** O(kPatchDisabledVerbCount), без аллокаций.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(kPatchDisabledVerbCount), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::patch::PluginAffected`

```cpp
inline bool PluginAffected(const char *const *verbs, size_t count) noexcept {
```

- **What:** затронут ли плагин патчем (§24.37): хотя бы один из его вербов отключён в этой сборке.
- **Low-level:** VerbDisabled по списку, без вербов хоста.
- **Cost:** O(count x kPatchDisabledVerbCount), без аллокаций.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Costly — O(count x kPatchDisabledVerbCount), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::patch::BuildChanged`

```cpp
constexpr bool BuildChanged() noexcept {
```

- **What:** сменилась ли сборка между старым и новым дампом (kPatchDisabledOldBuild против kPatchDisabledNewBuild из patch_disabled_gen.hpp).
- **Low-level:** посимвольное сравнение, без вербов хоста.
- **Cost:** O(длина строки сборки), без аллокаций.
- **Thread:** any thread.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(длина строки сборки), без аллокаций.
- **Source:** —
- **Since:** —

## `dota::safety::CanIssueOrders`

```cpp
inline bool CanIssueOrders(const user::KillSwitch &ks, uint32_t plugin_id, bool observed, uint32_t host_mode) noexcept {
```

- **What:** можно ли плагину сейчас отправлять приказы (§24.39): выключатель пользователя не блокирует плагин, плагин не в Observe, режим хоста допускает ордера (Match/Test, см. coff::ModeAllowsOrders).
- **Low-level:** IsBlocked + ModeAllowsOrders, без вербов хоста.
- **Cost:** ноль.
- **Thread:** game thread.
- **Unit:** —
- **Thread level:** Game
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).