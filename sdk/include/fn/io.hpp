#pragma once

// fn::io — файловые запросы плагина через ядро (plan_v3 K-12, SAM-179).
//
// Плагин не трогает файловую систему напрямую: чтение, запись и дописывание
// идут вербами Io_* в каталог плагина. Записи асинхронны: Write ставит
// операцию фоновому писарю ядра, мелкие Append копятся в ядерном буфере,
// сброс — Io_Flush или выгрузка; диск трогает только поток писаря, игровой
// не ждёт и не пишет. Пути — относительные файлы внутри песочницы хоста;
// валидация одна на обе стороны (ValidatePluginPath ниже): хост ею же режет
// побеги, поэтому обход песочницы невозможен по построению.
//
// Права: вербы открыты всем (cap 0, как Hook_Subscribe), право проверяется
// по пути внутри верба: свой каталог — всегда, вне своего — только с
// kCapFiles, вне корня песочницы — отказ всем. Код отказа — IoResult,
// не падение и не null-верб.

#include "dota/detail/abi_autogen.hpp"

#include <cstddef>
#include <cstdint>
#include <string_view>

namespace fn::io {

// What: код исхода файлового запроса (и в плагине, и в хосте один enum).
// Low-level: чистое enum, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
enum class IoResult : int32_t {
  Ok = 0,      // запрос выполнен (Load: out_used — число байт)
  Denied = 1,  // вне своего каталога без kCapFiles или вне корня песочницы
  NotFound = 2, // чтение отсутствующего файла
  TooBig = 3,  // буфер мал (Load) или запись больше лимита ядра
  IoError = 4, // ошибка ОС при чтении/записи/сбросе
  BadPath = 5, // путь не в канонической форме (см. ValidatePluginPath)
};

// What: текст кода файлового запроса для ошибок и журнала.
// Low-level: чистый constexpr switch, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr const char *Describe(IoResult r) noexcept {
  switch (r) {
  case IoResult::Ok:
    return "ok";
  case IoResult::Denied:
    return "path outside the plugin directory without kCapFiles";
  case IoResult::NotFound:
    return "file not found";
  case IoResult::TooBig:
    return "buffer too small or write over the kernel limit";
  case IoResult::IoError:
    return "os file error";
  case IoResult::BadPath:
    return "path is not canonical plugin-relative";
  }
  return "unknown io result";
}

// Каноническая форма пути (K-12): 1..128 байт, только '/' как разделитель,
// без абсолютных путей, дисков, NUL, пустых сегментов, сегментов из одних
// точек ("...", ".. .") и сегментов с точкой/пробелом на конце (".. ", "x ").
// Win32-нормализация CreateFileW сводит такие хвосты к "." / ".." /
// совпадающему имени, поэтому канон режет их заранее: нормализации нет,
// один канон на плагин и хост.
inline constexpr size_t kMaxIoPathLen = 128;

// What: проверить путь до обращения к ядру (та же функция режет побеги в хосте).
// Low-level: один проход по байтам, без вербов хоста.
// Cost: нет аллокаций, нет блокировок.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций, нет блокировок.
// Source: —
// Since: —
constexpr IoResult ValidatePluginPath(std::string_view path) noexcept {
  if (path.empty() || path.size() > kMaxIoPathLen)
    return IoResult::BadPath;
  if (path.front() == '/' || path.back() == '/')
    return IoResult::BadPath;
  size_t seg = 0;
  bool all_dots = true; // сегмент пока состоит из одних точек
  char last = '\0';     // последний байт сегмента (хвосты Win32)
  for (size_t i = 0; i <= path.size(); ++i) {
    const char c = i < path.size() ? path[i] : '/';
    if (c == '\\' || c == ':' || c == '\0')
      return IoResult::BadPath;
    if (c == '/') {
      if (seg == 0)
        return IoResult::BadPath; // пустой сегмент ("a//b")
      if (all_dots)
        return IoResult::BadPath; // ".", "..", "..." (побег из песочницы)
      if (last == '.' || last == ' ')
        return IoResult::BadPath; // ".. ", ".. .", "x " сводит CreateFileW
      seg = 0;
      all_dots = true;
      last = '\0';
      continue;
    }
    ++seg;
    if (c != '.')
      all_dots = false;
    last = c;
    if (seg > kMaxIoPathLen)
      return IoResult::BadPath;
  }
  return IoResult::Ok;
}

// What: скопировать путь в NUL-терминированный стековый буфер для верба.
// Low-level: ручной цикл, без вербов хоста.
// Cost: нет аллокаций; 129 байт на стеке вызывающего.
// Thread: любой поток, любая фаза тика.
struct IoPathBuf {
  char buf[kMaxIoPathLen + 1]{};
  bool ok = false;
};

// What: построить IoPathBuf из string_view (валидация + NUL-терминатор).
// Low-level: ValidatePluginPath плюс ручной цикл, без вербов хоста.
// Cost: нет аллокаций; 129 байт на стеке вызывающего.
// Thread: любой поток, любая фаза тика.
// Unit: —
// Thread level: Any
// Phase: любой поток, любая фаза тика.
// Price: Cheap — нет аллокаций; 129 байт на стеке вызывающего.
// Source: —
// Since: —
inline IoPathBuf MakeIoPath(std::string_view path) noexcept {
  IoPathBuf out{};
  if (ValidatePluginPath(path) != IoResult::Ok)
    return out;
  for (size_t i = 0; i < path.size(); ++i)
    out.buf[i] = path[i];
  out.buf[path.size()] = '\0';
  out.ok = true;
  return out;
}

// What: прочитать файл плагина; out == nullptr — только узнать размер.
// Low-level: один верб Io_Load (сначала ждёт дописку своего файла — чтение
// после Write/Append видит свежее, включая недосброшенный хвост, — затем
// читает синхронно).
// Cost: одна копия в буфер вызывающего; блокировок плагина нет.
// Thread: любой поток; колбэк ядра не требуется.
// Unit: —
// Thread level: Any
// Phase: —
// Price: одна копия в буфер вызывающего; блокировок плагина нет.
// Source: —
// Since: —
inline IoResult Load(std::string_view path, void *out, size_t cap,
                     size_t *out_used) noexcept {
  const IoPathBuf p = MakeIoPath(path);
  if (!p.ok)
    return IoResult::BadPath;
  if (!dota::detail::g_Api || !dota::detail::g_Api->Io_Load)
    return IoResult::IoError;
  return static_cast<IoResult>(
      dota::detail::g_Api->Io_Load(p.buf, out, cap, out_used));
}

// What: перезаписать файл плагина целиком (settings.json пишет этим).
// Low-level: один верб Io_Write (операция ставится фоновому писарю ядра;
// диск трогает только его поток, игровой не ждёт). Видимость на диске —
// после Flush/выгрузки; Load после Write видит свежее (ждёт очередь).
// Cost: одна копия в очередь ядра; диска может не быть до Flush.
// Thread: любой поток; колбэк ядра не требуется.
// Unit: —
// Thread level: Any
// Phase: —
// Price: одна копия в очередь ядра; диска может не быть до Flush.
// Source: —
// Since: —
inline IoResult Write(std::string_view path, const void *data,
                      size_t size) noexcept {
  const IoPathBuf p = MakeIoPath(path);
  if (!p.ok)
    return IoResult::BadPath;
  if (!dota::detail::g_Api || !dota::detail::g_Api->Io_Write)
    return IoResult::IoError;
  return static_cast<IoResult>(
      dota::detail::g_Api->Io_Write(p.buf, data, size));
}

// What: дописать в конец файла; ядро копит мелкие дописки и сбрасывает пачкой.
// Low-level: один верб Io_Append (сброс — Flush или выгрузка плагина).
// Cost: копия в ядерный буфер дописок; диска может не быть до Flush.
// Thread: любой поток; колбэк ядра не требуется.
// Unit: —
// Thread level: Any
// Phase: —
// Price: копия в ядерный буфер дописок; диска может не быть до Flush.
// Source: —
// Since: —
inline IoResult Append(std::string_view path, const void *data,
                       size_t size) noexcept {
  const IoPathBuf p = MakeIoPath(path);
  if (!p.ok)
    return IoResult::BadPath;
  if (!dota::detail::g_Api || !dota::detail::g_Api->Io_Append)
    return IoResult::IoError;
  return static_cast<IoResult>(
      dota::detail::g_Api->Io_Append(p.buf, data, size));
}

// What: сбросить все накопленные Append-дописки плагина на диск.
// Low-level: один верб Io_Flush.
// Cost: одна групповая запись на файл с pending-дописками.
// Thread: любой поток; выгрузка плагина сбрасывает автоматически.
// Unit: —
// Thread level: Any
// Phase: —
// Price: одна групповая запись на файл с pending-дописками.
// Source: —
// Since: —
inline IoResult Flush() noexcept {
  if (!dota::detail::g_Api || !dota::detail::g_Api->Io_Flush)
    return IoResult::IoError;
  return static_cast<IoResult>(dota::detail::g_Api->Io_Flush());
}

namespace io_checks {
// Проверки без фигурных скобок в строках: api_docs-парсер видит
// static_assert первым словом и пропускает строку целиком.
static_assert(ValidatePluginPath("") == IoResult::BadPath);
static_assert(ValidatePluginPath("settings.json") == IoResult::Ok);
static_assert(ValidatePluginPath("logs/kills.jsonl") == IoResult::Ok);
static_assert(ValidatePluginPath("/abs/path") == IoResult::BadPath);
static_assert(ValidatePluginPath("c:/win") == IoResult::BadPath);
static_assert(ValidatePluginPath("../escape") == IoResult::BadPath);
static_assert(ValidatePluginPath("a/../../b") == IoResult::BadPath);
static_assert(ValidatePluginPath("a//b") == IoResult::BadPath);
static_assert(ValidatePluginPath("a/./b") == IoResult::BadPath);
static_assert(ValidatePluginPath("...") == IoResult::BadPath);
static_assert(ValidatePluginPath("a/.../b") == IoResult::BadPath);
static_assert(ValidatePluginPath(".. ") == IoResult::BadPath);
static_assert(ValidatePluginPath("a/.. /b") == IoResult::BadPath);
static_assert(ValidatePluginPath("a/.. ./b") == IoResult::BadPath);
static_assert(ValidatePluginPath("a/b ") == IoResult::BadPath);
static_assert(ValidatePluginPath("a/b.") == IoResult::BadPath);
static_assert(ValidatePluginPath("a/b c/d.json") == IoResult::Ok);
static_assert(ValidatePluginPath("a\\b") == IoResult::BadPath);
static_assert(ValidatePluginPath("dir/") == IoResult::BadPath);
static_assert(Describe(IoResult::Ok) == std::string_view("ok"));
static_assert(static_cast<int32_t>(IoResult::BadPath) == 5);
} // namespace io_checks

} // namespace fn::io
