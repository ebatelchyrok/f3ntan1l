# API: `sdk/include/fn/io.hpp`

## `fn::io::Describe`

```cpp
constexpr const char *Describe(IoResult r) noexcept {
```

- **What:** текст кода файлового запроса для ошибок и журнала.
- **Low-level:** чистый constexpr switch, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `fn::io::ValidatePluginPath`

```cpp
constexpr IoResult ValidatePluginPath(std::string_view path) noexcept {
```

- **What:** проверить путь до обращения к ядру (та же функция режет побеги в хосте).
- **Low-level:** один проход по байтам, без вербов хоста.
- **Cost:** нет аллокаций, нет блокировок.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** —

## `fn::io::MakeIoPath`

```cpp
inline IoPathBuf MakeIoPath(std::string_view path) noexcept {
```

- **What:** построить IoPathBuf из string_view (валидация + NUL-терминатор).
- **Low-level:** ValidatePluginPath плюс ручной цикл, без вербов хоста.
- **Cost:** нет аллокаций; 129 байт на стеке вызывающего.
- **Thread:** любой поток, любая фаза тика.
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** Cheap — нет аллокаций; 129 байт на стеке вызывающего.
- **Source:** —
- **Since:** —

## `fn::io::Load`

```cpp
inline IoResult Load(std::string_view path, void *out, size_t cap, size_t *out_used) noexcept {
```

- **What:** прочитать файл плагина; out == nullptr — только узнать размер.
- **Low-level:** один верб Io_Load (сначала ждёт дописку своего файла — чтение после Write/Append видит свежее, включая недосброшенный хвост, — затем читает синхронно).
- **Cost:** одна копия в буфер вызывающего; блокировок плагина нет.
- **Thread:** любой поток; колбэк ядра не требуется.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** одна копия в буфер вызывающего; блокировок плагина нет.
- **Source:** —
- **Since:** —

## `fn::io::Write`

```cpp
inline IoResult Write(std::string_view path, const void *data, size_t size) noexcept {
```

- **What:** перезаписать файл плагина целиком (settings.json пишет этим).
- **Low-level:** один верб Io_Write (операция ставится фоновому писарю ядра; диск трогает только его поток, игровой не ждёт). Видимость на диске — после Flush/выгрузки; Load после Write видит свежее (ждёт очередь).
- **Cost:** одна копия в очередь ядра; диска может не быть до Flush.
- **Thread:** любой поток; колбэк ядра не требуется.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** одна копия в очередь ядра; диска может не быть до Flush.
- **Source:** —
- **Since:** —

## `fn::io::Append`

```cpp
inline IoResult Append(std::string_view path, const void *data, size_t size) noexcept {
```

- **What:** дописать в конец файла; ядро копит мелкие дописки и сбрасывает пачкой.
- **Low-level:** один верб Io_Append (сброс — Flush или выгрузка плагина).
- **Cost:** копия в ядерный буфер дописок; диска может не быть до Flush.
- **Thread:** любой поток; колбэк ядра не требуется.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** копия в ядерный буфер дописок; диска может не быть до Flush.
- **Source:** —
- **Since:** —

## `fn::io::Flush`

```cpp
inline IoResult Flush() noexcept {
```

- **What:** сбросить все накопленные Append-дописки плагина на диск.
- **Low-level:** один верб Io_Flush.
- **Cost:** одна групповая запись на файл с pending-дописками.
- **Thread:** любой поток; выгрузка плагина сбрасывает автоматически.
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** одна групповая запись на файл с pending-дописками.
- **Source:** —
- **Since:** —

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../choose-style.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).