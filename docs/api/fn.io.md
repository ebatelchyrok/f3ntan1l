# API: `sdk/include/fn/io.hpp`

## `fn::io::Describe`

```cpp
constexpr const char *Describe(IoResult r) noexcept {
```

- **What:** What: текст кода файлового запроса для ошибок и журнала.
- **Low-level:** Low-level: чистый constexpr switch, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `fn::io::ValidatePluginPath`

```cpp
constexpr IoResult ValidatePluginPath(std::string_view path) noexcept {
```

- **What:** What: проверить путь до обращения к ядру (та же функция режет побеги в хосте).
- **Low-level:** Low-level: один проход по байтам, без вербов хоста.
- **Cost:** Cost: нет аллокаций, нет блокировок.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций, нет блокировок.
- **Source:** —
- **Since:** build 11300839

## `fn::io::MakeIoPath`

```cpp
inline IoPathBuf MakeIoPath(std::string_view path) noexcept {
```

- **What:** What: построить IoPathBuf из string_view (валидация + NUL-терминатор).
- **Low-level:** Low-level: ValidatePluginPath плюс ручной цикл, без вербов хоста.
- **Cost:** Cost: нет аллокаций; 129 байт на стеке вызывающего.
- **Thread:** Thread: любой поток, любая фаза тика. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** любой поток, любая фаза тика.
- **Price:** нет аллокаций; 129 байт на стеке вызывающего.
- **Source:** —
- **Since:** build 11300839

## `fn::io::Load`

```cpp
inline IoResult Load(std::string_view path, void *out, size_t cap, size_t *out_used) noexcept {
```

- **What:** What: прочитать файл плагина; out == nullptr — только узнать размер.
- **Low-level:** Low-level: один верб Io_Load (сначала ждёт дописку своего файла — чтение
- **Cost:** Cost: одна копия в буфер вызывающего; блокировок плагина нет.
- **Thread:** Thread: любой поток; колбэк ядра не требуется. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** одна копия в буфер вызывающего; блокировок плагина нет.
- **Source:** —
- **Since:** build 11300839

## `fn::io::Write`

```cpp
inline IoResult Write(std::string_view path, const void *data, size_t size) noexcept {
```

- **What:** What: перезаписать файл плагина целиком (settings.json пишет этим).
- **Low-level:** Low-level: один верб Io_Write (операция ставится фоновому писарю ядра;
- **Cost:** Cost: одна копия в очередь ядра; диска может не быть до Flush.
- **Thread:** Thread: любой поток; колбэк ядра не требуется. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** одна копия в очередь ядра; диска может не быть до Flush.
- **Source:** —
- **Since:** build 11300839

## `fn::io::Append`

```cpp
inline IoResult Append(std::string_view path, const void *data, size_t size) noexcept {
```

- **What:** What: дописать в конец файла; ядро копит мелкие дописки и сбрасывает пачкой.
- **Low-level:** Low-level: один верб Io_Append (сброс — Flush или выгрузка плагина).
- **Cost:** Cost: копия в ядерный буфер дописок; диска может не быть до Flush.
- **Thread:** Thread: любой поток; колбэк ядра не требуется. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** копия в ядерный буфер дописок; диска может не быть до Flush.
- **Source:** —
- **Since:** build 11300839

## `fn::io::Flush`

```cpp
inline IoResult Flush() noexcept {
```

- **What:** What: сбросить все накопленные Append-дописки плагина на диск.
- **Low-level:** Low-level: один верб Io_Flush.
- **Cost:** Cost: одна групповая запись на файл с pending-дописками.
- **Thread:** Thread: любой поток; выгрузка плагина сбрасывает автоматически. Thread level: Any
- **Unit:** —
- **Thread level:** Any
- **Phase:** —
- **Price:** одна групповая запись на файл с pending-дописками.
- **Source:** —
- **Since:** build 11300839

---
*См. также: [справочник ошибок](../errors/README.md) · [как выбрать стиль](../paradigms.md) · [изменения](CHANGES.md). Сгенерировано `tools/api_docs.py --gen` из заголовков + `docs/api/ir_enrichment.json` (SAM-222).