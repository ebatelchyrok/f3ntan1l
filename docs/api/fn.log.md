# API: `sdk/include/fn/log.hpp`

## `fn::log::LevelName`

```cpp
constexpr std::string_view LevelName(Level l) noexcept {
```

- **What:** имя уровня строкой для текста записи.
- **Low-level:** таблица из четырёх строк, ни во что не lowers.
- **Cost:** ноль.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `fn::log::Module`

```cpp
constexpr uint32_t Module(std::string_view name) noexcept {
```

- **What:** модуль-источник записи хешем имени (уровни — по модулю).
- **Low-level:** FNV-1a при компиляции, ни во что не lowers.
- **Cost:** ноль в рантайме.
- **Thread:** any; constant-evaluated.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль в рантайме.
- **Source:** —
- **Since:** —

## `fn::log::InstallSink`

```cpp
inline void InstallSink(SinkFn sink, void* ctx) noexcept {
```

- **What:** установка синхронного синка хоста (копирует запись до возврата).
- **Low-level:** запись двух указателей, ни во что не lowers.
- **Cost:** ноль на запись.
- **Thread:** вызывать при загрузке, до первых записей.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль на запись.
- **Source:** —
- **Since:** —

## `fn::log::Dropped`

```cpp
inline uint32_t Dropped() noexcept { return detail::g_dropped; }
```

- **What:** число отброшенных записей (ниже уровня, без синка) плюс число потерянных настроек SetModuleLevel при переполнении таблицы модулей.
- **Low-level:** чтение счётчика, ни во что не lowers.
- **Cost:** ноль.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `fn::log::SetDefaultLevel`

```cpp
inline void SetDefaultLevel(Level level) noexcept {
```

- **What:** уровень по умолчанию для модулей без своей строки.
- **Low-level:** запись байта, ни во что не lowers.
- **Cost:** ноль.
- **Thread:** инициализация/переконфигурация.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `fn::log::SetModuleLevel`

```cpp
inline bool SetModuleLevel(uint32_t module, Level level) noexcept {
```

- **What:** уровень одного модуля; переключение без перезагрузки. Возвращает false, когда таблица из 16 слотов полна и настройка потеряна: потеря считается в Dropped(), молчаливой потери больше нет.
- **Low-level:** линейный поиск/свободный слот из 16, ни во что не lowers.
- **Cost:** O(16).
- **Thread:** инициализация/переконфигурация.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(16).
- **Source:** —
- **Since:** —

## `fn::log::LevelForModule`

```cpp
inline Level LevelForModule(uint32_t module) noexcept {
```

- **What:** действующий уровень модуля (свой или по умолчанию).
- **Low-level:** линейный поиск до 16 слотов, ни во что не lowers.
- **Cost:** O(слоты).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(слоты).
- **Source:** —
- **Since:** —

## `fn::log::ShouldLog`

```cpp
inline bool ShouldLog(uint32_t module, Level level) noexcept {
```

- **What:** пройдёт ли запись уровня через фильтр (горячая проверка).
- **Low-level:** LevelForModule, ни во что не lowers.
- **Cost:** O(слоты).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(слоты).
- **Source:** —
- **Since:** —

## `fn::log::Log`

```cpp
template <typename... A> void Log(Level level, const Site& s, FmtString<std::type_identity_t<A>...> fmt, const A&... args) {
```

- **What:** запись с формат-строкой, проверенной при компиляции.
- **Low-level:** AppendFmt в стековый буфер + Emit, без аллокаций.
- **Cost:** форматирование до 512 Б.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** форматирование до 512 Б.
- **Source:** —
- **Since:** —

## `fn::log::Info`

```cpp
template <typename... A> void Info(const Site& s, FmtString<std::type_identity_t<A>...> fmt, const A&... args) {
```

- **What:** Info-запись с формат-строкой, проверенной при компиляции.
- **Low-level:** Log(Level::Info, ...), без аллокаций.
- **Cost:** форматирование до 512 Б.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** форматирование до 512 Б.
- **Source:** —
- **Since:** —

## `fn::log::Warn`

```cpp
template <typename... A> void Warn(const Site& s, FmtString<std::type_identity_t<A>...> fmt, const A&... args) {
```

- **What:** Warn-запись с формат-строкой, проверенной при компиляции.
- **Low-level:** Log(Level::Warn, ...), без аллокаций.
- **Cost:** форматирование до 512 Б.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** форматирование до 512 Б.
- **Source:** —
- **Since:** —

## `fn::log::Error`

```cpp
template <typename... A> void Error(const Site& s, FmtString<std::type_identity_t<A>...> fmt, const A&... args) {
```

- **What:** Error-запись с формат-строкой, проверенной при компиляции.
- **Low-level:** Log(Level::Error, ...), без аллокаций.
- **Cost:** форматирование до 512 Б.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** форматирование до 512 Б.
- **Source:** —
- **Since:** —

## `fn::log::Debug`

```cpp
template <typename... A> void Debug(const Site& s, FmtString<std::type_identity_t<A>...> fmt, const A&... args) {
```

- **What:** Debug-запись с формат-строкой, проверенной при компиляции.
- **Low-level:** Log(Level::Debug, ...), без аллокаций.
- **Cost:** форматирование до 512 Б.
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** форматирование до 512 Б.
- **Source:** —
- **Since:** —

## `fn::log::LogFields`

```cpp
inline void LogFields(Level level, const Site& s, std::string_view msg, std::span<const Field> fields) {
```

- **What:** запись со структурными полями без форматирования текста.
- **Low-level:** прямой Emit, без аллокаций.
- **Cost:** O(слоты).
- **Thread:** any.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** O(слоты).
- **Source:** —
- **Since:** —

## `fn::log::Allow`

```cpp
inline bool Allow(Throttle& t, uint32_t every_n) noexcept {
```

- **What:** пропуск N-1 из N вызовов с одного места (лог в цикле не заливает).
- **Low-level:** счётчик по модулю, ни во что не lowers.
- **Cost:** ноль.
- **Thread:** поток места вызова.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** ноль.
- **Source:** —
- **Since:** —

## `fn::log::InfoLimited`

```cpp
template <typename... A> void InfoLimited(Throttle& t, uint32_t every_n, const Site& s, FmtString<std::type_identity_t<A>...> fmt, const A&... args) {
```

- **What:** Info-запись не чаще одной на every_n вызовов с этого места.
- **Low-level:** Allow + Info, без аллокаций.
- **Cost:** форматирование до 512 Б на пропущенную запись.
- **Thread:** поток места вызова.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** форматирование до 512 Б на пропущенную запись.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).