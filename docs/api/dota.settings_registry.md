# API: `sdk/include/dota/settings_registry.hpp`

## `dota::settings::Describe`

```cpp
constexpr const char *Describe(JsonError e) noexcept {
```

- **What:** What: текст вида ошибки разбора для журнала.
- **Low-level:** Low-level: чистый constexpr switch, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::SchemaVersion`

```cpp
template <typename S> constexpr uint32_t SchemaVersion() noexcept {
```

- **What:** What: версия схемы (kSettingsVersion поля или 1); смена тянет миграцию.
- **Low-level:** Low-level: чистый if constexpr, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::Current`

```cpp
const Schema &Current() const noexcept { return live; }
```

- **What:** What: живая схема для чтения/записи плагином (cfg->safe_dist).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** 0 байт в .obj; один регистр.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::Current`

```cpp
Schema &Current() noexcept { return live; }
```

- **What:** What: живая схема для записи плагином (редактирование значений).
- **Low-level:** Low-level: чтение поля, ни во что не lowers.
- **Cost:** 0 байт в .obj; один регистр.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — 0 байт в .obj; один регистр.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::ActiveProfileName`

```cpp
std::string_view ActiveProfileName() const noexcept {
```

- **What:** What: имя активного профиля ("" = база без профиля).
- **Low-level:** Low-level: чтение поля/слота, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::ProfileCount`

```cpp
uint32_t ProfileCount() const noexcept {
```

- **What:** What: число занятых слотов профилей.
- **Low-level:** Low-level: счётчик used, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::Load`

```cpp
LoadReport Load(std::string_view text) noexcept {
```

- **What:** What: загрузить реестр из текста settings.json (ошибка = отчёт, не крах).
- **Low-level:** Low-level: ручной парсер + reflect-применение + RenamedFrom-миграция.
- **Cost:** O(поля); нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::LoadFile`

```cpp
LoadReport LoadFile() noexcept {
```

- **What:** What: загрузить settings.json из каталога плагина (буфер реестра).
- **Low-level:** Low-level: верб Io_Load + Load выше (вне каталога файл не читается).
- **Cost:** одна копия файла (до 4 КБ); нет аллокаций.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — одна копия файла (до 4 КБ); нет аллокаций.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::Save`

```cpp
size_t Save(char *out, size_t cap) noexcept {
```

- **What:** What: сохранить реестр в буфер (возврат = полный размер, как snprintf).
- **Low-level:** Low-level: reflect-обход + ручная эмиссия JSON, без вербов хоста.
- **Cost:** нет аллокаций; больше cap — усечение, размер всё равно полный.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций; больше cap — усечение, размер всё равно полный.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::SaveFile`

```cpp
bool SaveFile() noexcept {
```

- **What:** What: сохранить settings.json в каталог плагина.
- **Low-level:** Low-level: виджеты в live, live — в базу (без профиля) или в снимок
- **Cost:** одна запись файла; нет аллокаций.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — одна запись файла; нет аллокаций.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::SetActiveProfile`

```cpp
bool SetActiveProfile(std::string_view name) noexcept {
```

- **What:** What: выбрать активный профиль ("" = база); живая схема перестраивается.
- **Low-level:** Low-level: SelectProfile ниже + bulk-событие подписчикам.
- **Cost:** O(поля); нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::SetActiveHero`

```cpp
template <typename E> requires std::is_enum_v<E> bool SetActiveHero(E id) noexcept {
```

- **What:** What: выбрать активный профиль-герой по enum (cfg.For = чтение, это —
- **Low-level:** Low-level: StrBuf-имя + SetActiveProfile выше.
- **Cost:** O(профили); нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(профили); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::StoreProfile`

```cpp
bool StoreProfile(std::string_view name) noexcept {
```

- **What:** What: снять снимок живой схемы в слот профиля (создаёт при отсутствии).
- **Low-level:** Low-level: копия live + маска всех полей; виджеты сбрасываются.
- **Cost:** O(поля); нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::For`

```cpp
Schema For(std::string_view name) const noexcept {
```

- **What:** What: снимок схемы с применённым профилем (одноразовое чтение cfg.For).
- **Low-level:** Low-level: копия base_ + поверх снимок профиля по маске present.
- **Cost:** O(поля) на стеке вызывающего; нет аллокаций.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля) на стеке вызывающего; нет аллокаций.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::For`

```cpp
template <typename HeroT> Schema For() const noexcept {
```

- **What:** What: снимок схемы для типа героя (cfg.For<heroes::Lion>()).
- **Low-level:** Low-level: HeroT::kHeroId -> For(HeroId) выше; без вербов.
- **Cost:** O(поля) на стеке вызывающего; нет аллокаций.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля) на стеке вызывающего; нет аллокаций.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::For`

```cpp
template <typename E> requires std::is_enum_v<E> Schema For(E id) const noexcept {
```

- **What:** What: снимок схемы для героя (cfg.For(HeroId::Lion), имя "hero:<число>").
- **Low-level:** Low-level: StrBuf-имя + For выше.
- **Cost:** O(поля) на стеке вызывающего; нет аллокаций.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля) на стеке вызывающего; нет аллокаций.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::SyncFromWidgets`

```cpp
void SyncFromWidgets() noexcept {
```

- **What:** What: подтянуть все локальные поля из виджетов меню (перед Save/Store).
- **Low-level:** Low-level: PullFromWidget по полям, без вербов, кроме Menu_Get*.
- **Cost:** O(поля); нет аллокаций, нет блокировок.
- **Thread:** любой поток; виджеты — игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** любой поток; виджеты — игровой тик.
- **Price:** Cheap — O(поля); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::BuildMenu`

```cpp
void BuildMenu(uint64_t group_id, bool show_advanced = false) noexcept {
```

- **What:** What: построить экран настроек (виджеты по типам полей + подсказки).
- **Low-level:** Low-level: вербы Menu_CreateWidget (0 bool, 1 int, 2 float, 4 hotkey),
- **Cost:** по вербу на поле; нет аллокаций.
- **Thread:** любой поток (обычно OnLoad).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — по вербу на поле; нет аллокаций.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::SubscribeChanges`

```cpp
bool SubscribeChanges(ChangeCallback cb, void *ctx) noexcept {
```

- **What:** What: подписаться на изменения (false = нет мест, уже kMaxChangeSubs).
- **Low-level:** Low-level: первый свободный слот, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::UnsubscribeChanges`

```cpp
void UnsubscribeChanges(ChangeCallback cb, void *ctx) noexcept {
```

- **What:** What: отписаться (нет такой пары = no-op).
- **Low-level:** Low-level: сброс слота, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::ChangeGuard::reset`

```cpp
void reset() noexcept {
```

- **What:** What: досрочно отписаться (деструктор делает то же самое).
- **Low-level:** Low-level: UnsubscribeChanges выше, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::BindProfileHotkey`

```cpp
void BindProfileHotkey(Hotkey hk) noexcept { profile_hotkey_ = hk; }
```

- **What:** What: привязать хоткей циклического переключения профилей (vk 0 = нет).
- **Low-level:** Low-level: запись поля, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::PollProfileHotkey`

```cpp
bool PollProfileHotkey() noexcept {
```

- **What:** What: опросить хоткей профилей (на игровом тике): нажат — переключить на
- **Low-level:** Low-level: Input_WasKeyPressed + SetActiveProfile выше.
- **Cost:** O(профили); нет аллокаций.
- **Thread:** игровой тик (фронт нажатия — WasKeyPressed).
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик (фронт нажатия — WasKeyPressed).
- **Price:** Cheap — O(профили); нет аллокаций.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::HandleCommand`

```cpp
bool HandleCommand(std::string_view line) noexcept {
```

- **What:** What: текстовая команда реестра (плагин зовёт из своего обработчика
- **Low-level:** Low-level: разбор строки + SetFieldByName/SetActiveProfile/Load/Save,
- **Cost:** O(поля); нет аллокаций.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля); нет аллокаций.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::NotifyChanged`

```cpp
void NotifyChanged(std::string_view name) noexcept {
```

- **What:** What: разослать событие подписчикам (name валидно только во время вызова).
- **Low-level:** Low-level: прямой обход слотов, без вербов хоста.
- **Cost:** O(подписчики); нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(подписчики); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::WidgetChangedThunk`

```cpp
static void WidgetChangedThunk(void *ctx) noexcept {
```

- **What:** What: thunk виджет-колбэка меню (ctx = маршрут поля).
- **Low-level:** Low-level: каст + OnWidgetChanged, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** игровой тик (колбэк меню).
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик (колбэк меню).
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::OnWidgetChanged`

```cpp
void OnWidgetChanged(uint8_t index, std::string_view name) noexcept {
```

- **What:** What: правка в меню: подтянуть поле из виджета и дать точечное событие.
- **Low-level:** Low-level: reflect-обход по индексу + PullFromWidget + NotifyChanged.
- **Cost:** O(поля); нет аллокаций, нет блокировок.
- **Thread:** игровой тик (колбэк меню).
- **Unit:** —
- **Thread level:** Game
- **Phase:** игровой тик (колбэк меню).
- **Price:** Cheap — O(поля); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::SetFieldByName`

```cpp
bool SetFieldByName(std::string_view name, std::string_view raw) noexcept {
```

- **What:** What: применить "set <поле> <значение>" (точечное событие с именем поля).
- **Low-level:** Low-level: поиск по имени + DecodeInto выше (он же клампит и пушит в
- **Cost:** O(поля); нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::NoteError`

```cpp
static LoadReport &NoteError(LoadReport &rep, JsonError e, uint32_t line) noexcept {
```

- **What:** What: записать первую ошибку отчёта (повторные считают молча).
- **Low-level:** Low-level: чистое присваивание, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::Fail`

```cpp
LoadReport Fail(LoadReport &rep, JsonError e, uint32_t line) noexcept {
```

- **What:** What: откат реестра в дефолт при ошибке (невалидный файл = значения по
- **Low-level:** Low-level: сброс base_/профилей + RebuildLive, без вербов хоста.
- **Cost:** O(поля); нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::ResetToDefaults`

```cpp
void ResetToDefaults() noexcept {
```

- **What:** What: сбросить базу, профили и активный слот в значения по умолчанию.
- **Low-level:** Low-level: присваивание схемы + флаги, без вербов хоста.
- **Cost:** O(поля); нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::SettingsFieldCount`

```cpp
static size_t SettingsFieldCount() noexcept {
```

- **What:** What: число полей-настроек схемы (без маркеров миграции).
- **Low-level:** Low-level: reflect-обход со счётчиком, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::AllSettingsMask`

```cpp
static uint64_t AllSettingsMask() noexcept {
```

- **What:** What: битовая маска всех полей-настроек (для снимков профилей).
- **Low-level:** Low-level: reflect-обход с индексом, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::ClearWidgets`

```cpp
static void ClearWidgets(Schema &s) noexcept {
```

- **What:** What: сбросить привязки виджетов в снимке (снимок — данные, не UI).
- **Low-level:** Low-level: reflect-обход, widget_ = 0, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::CopyMasked`

```cpp
static void CopyMasked(Schema &dst, const Schema &src, uint64_t mask) noexcept {
```

- **What:** What: copiar поля по маске (применение профиля поверх базы).
- **Low-level:** Low-level: reflect-обход двух схем, без вербов хоста.
- **Cost:** O(поля); нет аллокаций, нет блокировок.
- **Thread:** любой поток. Значения копируются, привязки виджетов dst НЕ трогаются: RebuildLive обязан сохранять меню-подписки живой схемы (иначе меню отваливалось от значений). Снимки чистят виджеты сами, явно (StoreProfile и ниже).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::RebuildLive`

```cpp
void RebuildLive() noexcept {
```

- **What:** What: перестроить живую схему (база + активный профиль).
- **Low-level:** Low-level: копия + CopyMasked выше, без вербов хоста.
- **Cost:** O(поля); нет аллокаций, нет блокировок.
- **Thread:** любой поток. Привязки виджетов живут только в live (base_/снимки их чистят), поэтому голая копия base_ стирала бы меню-подписки и Get/Set переставал ходить в Menu_*. Привязки сохраняются, значения проталкиваются в виджеты.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::SelectProfile`

```cpp
bool SelectProfile(std::string_view name) noexcept {
```

- **What:** What: тихое переключение профиля без события (для Load: событие одно,
- **Low-level:** Low-level: копия base_ + поверх снимок профиля по маске present.
- **Cost:** O(поля); нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::CollectWidgets`

```cpp
static void CollectWidgets(const Schema &s, uint64_t *out) noexcept {
```

- **What:** What: снять привязки виджетов живой схемы в счётный массив.
- **Low-level:** Low-level: reflect-обход, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::RestoreWidgets`

```cpp
static void RestoreWidgets(Schema &s, const uint64_t *in) noexcept {
```

- **What:** What: вернуть привязки виджетов в живую схему после копии из базы.
- **Low-level:** Low-level: reflect-обход, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::PushToWidgets`

```cpp
static void PushToWidgets(Schema &s) noexcept {
```

- **What:** What: протолкнуть текущие значения в построенные виджеты меню.
- **Low-level:** Low-level: Setting::Set (кламп + Menu_Set*), без вербов, кроме Menu_*.
- **Cost:** O(поля); нет аллокаций, нет блокировок.
- **Thread:** любой поток; виджеты — игровой тик.
- **Unit:** —
- **Thread level:** Game
- **Phase:** любой поток; виджеты — игровой тик.
- **Price:** Cheap — O(поля); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::DecodeInto`

```cpp
template <typename T> static bool DecodeInto(Setting<T> &s, std::string_view raw, uint32_t line, LoadReport &rep) noexcept {
```

- **What:** What: декодировать сырое JSON-значение в поле (диапазон = default+ошибка).
- **Low-level:** Low-level: ParseNumber/ParseBool + ClampRaw-валидация, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::ApplyEntries`

```cpp
void ApplyEntries(Schema &dst, detail_settings::Entry *entries, size_t count, LoadReport &rep, bool keep_unknown) noexcept {
```

- **What:** What: применить пары секции к схеме (прямые ключи + RenamedFrom + unknown).
- **Low-level:** Low-level: reflect-обходы по индексу, без вербов хоста.
- **Cost:** O(поля x пары); нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля x пары); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::ApplyRename`

```cpp
template <FixedString Old, FixedString New> void ApplyRename(Schema &dst, RenamedFrom<Old, New>, detail_settings::Entry *entries, size_t count, bool *used, uint64_t &seen, LoadReport &rep) noexcept {
```

- **What:** What: один маркер RenamedFrom (старый ключ -> новое поле).
- **Low-level:** Low-level: поиск индексов по именам + DecodeInto, без вербов хоста.
- **Cost:** O(поля); нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::StoreProfileEntries`

```cpp
void StoreProfileEntries(std::string_view name, detail_settings::Entry *entries, size_t count, LoadReport &rep) noexcept {
```

- **What:** What: разобрать слот профиля из его пар (поверх копии базы).
- **Low-level:** Low-level: ApplyEntries без сохранения unknown, без вербов хоста.
- **Cost:** O(поля x пары); нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля x пары); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::ProfilePresentMask`

```cpp
static uint64_t ProfilePresentMask(const Schema &snap, const Schema &base) noexcept {
```

- **What:** What: маска полей, где снимок отличается от базы (границы профиля).
- **Low-level:** Low-level: побайтовое сравнение Setting-полей, без вербов хоста.
- **Cost:** O(поля); нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — O(поля); нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::FieldSame`

```cpp
template <typename T> static bool FieldSame(const Setting<T> &a, const Setting<T> &b) noexcept {
```

- **What:** What: равенство значений двух настроек (для границ профиля).
- **Low-level:** Low-level: сравнение value (Hotkey — по полям), без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::HeroProfileNameInto`

```cpp
static size_t HeroProfileNameInto(uint32_t id, char *out, size_t cap) noexcept {
```

- **What:** What: имя слота героя ("hero:<число>") в буфер вызывающего.
- **Low-level:** Low-level: ручная запись, без вербов хоста.
- **Cost:** нет аллокаций; 16 байт на стеке вызывающего.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций; 16 байт на стеке вызывающего.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::EmitUint`

```cpp
template <typename Put> static size_t EmitUint(detail_settings::OutCursor &w, uint64_t v, Put &put) noexcept {
```

- **What:** What: эмиссия uint в счётный курсор (возврат = занятые байты need).
- **Low-level:** Low-level: ручной цикл, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::EmitEscaped`

```cpp
template <typename Put> static size_t EmitEscaped(detail_settings::OutCursor &w, std::string_view s, Put &put) noexcept {
```

- **What:** What: эмиссия строки с escape (", \, control-символы) в счётный курсор.
- **Low-level:** Low-level: ручной цикл, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::EmitFloat`

```cpp
template <typename Put> static size_t EmitFloat(detail_settings::OutCursor &w, float v, Put &put) noexcept {
```

- **What:** What: эмиссия float без CRT (6 знаков, нули справа режутся).
- **Low-level:** Low-level: целая/дробь вручную; NaN/inf/вне int64 — как 0.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::EmitSetting`

```cpp
template <typename T, typename Put> static size_t EmitSetting(detail_settings::OutCursor &w, const Setting<T> &s, Put &put) noexcept {
```

- **What:** What: эмиссия значения настройки в JSON (bool/число/hotkey-объект).
- **Low-level:** Low-level: EmitUint/EmitFloat выше, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `dota::settings::Registry::BuildOne`

```cpp
template <typename T> static void BuildOne(uint64_t group_id, std::string_view name, Setting<T> &s, bool show_advanced) noexcept {
```

- **What:** What: один виджет меню под поле (тип -> kind 0/1/2/4 + tip + visible).
- **Low-level:** Low-level: вербы Menu_CreateWidget/Menu_SetWidgetMeta.
- **Cost:** по вербу на поле; нет аллокаций.
- **Thread:** любой поток (обычно OnLoad).
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** Cheap — по вербу на поле; нет аллокаций.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).