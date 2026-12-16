// SAM-179 (plan_v3 K-12/K-13): файлы плагина через ядро и таймеры как
// объекты ядра на общем колесе. Host-only TU, подхватывается glob'ом
// host/BUCK (src/**/*.cpp): новый файл отдельным правилом не регистрируется.
//
// Io_*: пути в канонической форме fn::io (та же функция режет побеги и в
// плагине, и здесь); корень — StorageRootDir (уважает Storage_SetRoot в
// тестах). Свой каталог (<root>\<stem>) — всем; вне своего, но под корнем —
// только с kCapFiles; вне корня — отказ всем. Вербы открыты (cap 0):
// право проверяется по пути внутри верба, отказ — код IoResult.
//
// Timer_*: один TickWheel под тики + по одному NanosWheel под каждые ns-часы
// (Game/Engine/Wall — разные эпохи, одно колесо на масштаб, общее для всех
// плагинов). Трек — KernelObjectType::Timer (payload = id таймера);
// выгрузка закрывает таймеры через CloseOwner тем же путём, что подписки.

#include "schema_bridge_internal.hpp"

#include "coff_env.hpp"
#include "fn/io.hpp"
#include "fn/timer_wheel.hpp"
#include "fn/timers.hpp"
#include "kernel_process.hpp"

#include <condition_variable>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <filesystem>
#include <limits>
#include <map>
#include <mutex>
#include <new>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>

namespace host_impl {

namespace {

// --- Песочница ввода-вывода (K-12) ---

// Лимиты ядра: одна запись и один append-буфер файла (защита диска).
constexpr size_t kMaxIoWriteBytes = 8u * 1024u * 1024u;
constexpr size_t kMaxIoAppendBuf = 1u * 1024u * 1024u;

// Счётные дописки: файл -> накопленные байты (сброс — Io_Flush/выгрузка).
std::mutex g_IoAppendMtx;
std::unordered_map<std::wstring, std::string> g_IoAppend;

// Имя каталога плагина: stem пути модуля (та же вырезка, что в
// KernelObjectName из coff_loader.cpp).
std::wstring PluginStem(const std::wstring &path) {
  const size_t slash = path.find_last_of(L"/\\");
  const std::wstring base =
      slash == std::wstring::npos ? path : path.substr(slash + 1);
  const size_t dot = base.rfind(L'.');
  return dot == std::wstring::npos ? base : base.substr(0, dot);
}

// Что: stem обязан быть обычным именем каталога: непустой, не "."/"..",
// без разделителей и без хвостовых точек/пробелов. Модуль ".dll" даёт stem
// "" (свой каталог = корень), "...dll" — stem ".." (выход за корень): оба
// отклоняются здесь, а не префиксом ниже. Win32-нормализация CreateFileW
// срезает хвостовые точки и пробелы сегмента (".. " -> "..", "..." -> ".",
// ".. ." -> ".."), поэтому отсев идёт по обрезанному хвосту, а не по
// точному сравнению: иначе специально названный модуль (".. .dll", "...dll")
// выходит из-под корня песочницы без kCapFiles.
bool IsValidStem(const std::wstring &stem) noexcept {
  if (stem.empty())
    return false;
  if (stem.find_first_of(L"/\\") != std::wstring::npos)
    return false;
  size_t end = stem.size();
  while (end > 0 && (stem[end - 1] == L'.' || stem[end - 1] == L' '))
    --end;
  if (end != stem.size())
    return false; // хвост точек/пробелов: нормализация сменит каталог
  if (end == 0)
    return false;
  if (end == 1 && stem[0] == L'.')
    return false;
  if (end == 2 && stem[0] == L'.' && stem[1] == L'.')
    return false;
  return true;
}

// Что: итог обязан лежать под корнем песочницы (пояс и подтяжки поверх
// канона ValidatePluginPath, не нормализация).
bool UnderRoot(const std::wstring &root, const std::wstring &out) noexcept {
  return out.size() > root.size() && out.compare(0, root.size(), root) == 0 &&
         out[root.size()] == L'\\';
}

// Разрешить путь: 0 = свой каталог, 1 = корень (нужен kCapFiles), -1 = отказ.
int ResolveIoPath(const wchar_t *rel_wide, host::CoffEnvironment *env,
                  std::wstring &out) noexcept {
  try {
    if (!rel_wide)
      return -1;
    std::wstring rel = rel_wide;
    for (wchar_t &ch : rel) {
      if (ch == L'/')
        ch = L'\\';
    }
    const std::wstring root = StorageRootDir();
    if (root.empty())
      return -1;
    const bool has_files =
        env && (env->capabilities & dota::coff::kCapFiles) != 0;
    if (!env) {
      // Хост/тест без модуля: доверенный вызывающий, корень песочницы.
      out = root + L'\\' + rel;
      return UnderRoot(root, out) ? 1 : -1;
    }
    const std::wstring stem = PluginStem(env->path);
    if (!IsValidStem(stem))
      return -1;
    // Ревью-1 (m_stem): свой каталог = stem + "_" + 8 hex module_id (FNV-1a
    // канонического пути): два модуля с одинаковым stem из разных каталогов
    // (или отличающиеся регистром) больше не делят settings.json и логи без
    // kCapFiles. module_id стабилен на путь — layout стабилен между
    // запусками; смена layout одноразовая (старые файлы не мигрируют).
    std::wstring own = root + L'\\' + stem + L'_';
    {
      uint64_t id = env->module_id;
      wchar_t hex[8]{};
      for (int i = 7; i >= 0; --i) {
        hex[i] = L"0123456789abcdef"[id & 0xFULL];
        id >>= 4;
      }
      own.append(hex, 8);
    }
    if (!UnderRoot(root, own))
      return -1;
    if (has_files) {
      out = root + L'\\' + rel;
      // Держать внутри корня: канон уже вырезал "..", префикс — пояс и
      // подтяжки (defense in depth, не нормализация).
      if (!UnderRoot(root, out))
        return -1;
      return 1;
    }
    out = own + L'\\' + rel;
    if (!UnderRoot(root, out))
      return -1;
    return 0;
  } catch (...) {
    return -1;
  }
}

int32_t IoCode(fn::io::IoResult r) noexcept {
  return static_cast<int32_t>(r);
}

// Запись всего буфера в файл (создаёт каталоги). Вызывающий держит данные.
bool WriteWholeFile(const std::wstring &path, const char *data,
                    size_t size) noexcept {
  try {
    // Набор разделителей — только каталоги: пробел здесь обрезал бы путь
    // с пробелом в имени файла и создал чужой каталог.
    const size_t slash = path.find_last_of(L"\\/");
    if (slash != std::wstring::npos) {
      std::error_code ec;
      std::filesystem::create_directories(path.substr(0, slash), ec);
    }
    HANDLE h =
        CreateFileW(path.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS,
                    FILE_ATTRIBUTE_NORMAL, nullptr);
    if (h == INVALID_HANDLE_VALUE)
      return false;
    bool ok = true;
    if (size > 0 && data) {
      DWORD written = 0;
      ok = WriteFile(h, data, static_cast<DWORD>(size), &written, nullptr) &&
           written == static_cast<DWORD>(size);
    }
    CloseHandle(h);
    return ok;
  } catch (...) {
    return false;
  }
}

} // namespace

// --- Фоновый писарь (K-12): диск трогает только свой поток ---
//
// Io_Write/Append лишь ставят операции в очередь и возвращаются: игровой
// поток никогда не ждёт диска. Один поток-писарь разгребает очередь FIFO;
// Io_Flush ждёт её осушения, Io_Load — тоже (чтение после записи видит
// свежее). Поток переживает выгрузки (очередь общая); останавливает его
// IoShutdown из SchemaBridge::Shutdown после финального осушения.

struct FileOp {
  std::wstring path;
  std::string bytes;
  bool append = false; // false = перезаписать целиком, true = дописать
  uint64_t err_tag = 0; // Flush-владелец для атрибуции ошибок (0 = ничей)
};

std::mutex g_FileMtx;
std::condition_variable g_FileCv;
std::deque<FileOp> g_FileQueue;
uint64_t g_FileInflight = 0; // поставлено, но не дописано писарем
// Сколько операций каждого пути ещё не дописано: Io_Load ждёт только свой
// файл, а не осушения всего писаря (иначе чтение с игрового тика стоит за
// чужими записями). Глобальный счётчик выше остаётся для Io_Flush.
std::unordered_map<std::wstring, uint64_t> g_FileInflightPath;
// Ревью-1 (M8): ошибки писаря с тегом Flush-владельца, а не общим счётчиком
// со сбросом: Io_Write возвращается оптимистично (Ok при постановке), и его
// ошибка, случившаяся до чужого/своего Flush, раньше терялась в сбросе —
// теперь она ждёт наблюдателя в g_FileErrUntagged. Flush забирает только
// свои тегированные дописки + накопившиеся ничейные (sticky until observed:
// два параллельных Flush увидят ничейную ошибку оба — она реальна).
// Ревью-1 (m_queue): очередь писаря ограничена (иначе COFF-плагин одним
// циклом 8МБ-записей забивал память хоста): сверх лимита EnqueueFileOp
// отказывает и вызывающий пишет синхронно (Io_Write) или дописывает сам
// (Io_Flush) — корректность та же, страдает только поток вызывающего.
constexpr size_t kMaxFileQueueOps = 4096;
constexpr uint64_t kMaxFileQueueBytes = 64ULL * 1024ULL * 1024ULL;
uint64_t g_FileQueuedBytes = 0; // байты, ждущие писаря в g_FileQueue
uint64_t g_FlushSeq = 0;        // счётчик владельцев Flush
uint64_t g_FileErrUntagged = 0; // неуспехи прямых записей (ждут наблюдателя)
std::unordered_map<uint64_t, uint64_t> g_FileErrTag; // тег -> неуспехи
bool g_FileStop = false;
bool g_FileThreadOn = false;
std::thread g_FileThread;

// Одна операция — на диске, в потоке писаря. Каталоги создаются и для
// дописок (вложенные пути Append), ошибки копятся вызывающим Flush.
bool RunFileOp(const FileOp &op) noexcept {
  try {
    if (!op.append)
      return WriteWholeFile(op.path, op.bytes.data(), op.bytes.size());
    const size_t slash = op.path.find_last_of(L"\\/");
    if (slash != std::wstring::npos) {
      std::error_code ec;
      std::filesystem::create_directories(op.path.substr(0, slash), ec);
    }
    HANDLE h = CreateFileW(op.path.c_str(), FILE_APPEND_DATA,
                           FILE_SHARE_READ, nullptr, OPEN_ALWAYS, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE)
      return false;
    DWORD written = 0;
    const bool ok =
        op.bytes.empty() ||
        (WriteFile(h, op.bytes.data(), static_cast<DWORD>(op.bytes.size()),
                   &written, nullptr) &&
         written == static_cast<DWORD>(op.bytes.size()));
    CloseHandle(h);
    return ok;
  } catch (...) {
    return false;
  }
}

void FileThreadMain() noexcept {
  for (;;) {
    FileOp op;
    try {
      std::unique_lock<std::mutex> lock(g_FileMtx);
      g_FileCv.wait(lock,
                    [] { return g_FileStop || !g_FileQueue.empty(); });
      if (g_FileQueue.empty()) {
        if (g_FileStop)
          return; // очередь пуста и велено стоять: писарь уходит
        continue;
      }
      op = std::move(g_FileQueue.front());
      g_FileQueuedBytes -=
          (std::min)(g_FileQueuedBytes, static_cast<uint64_t>(op.bytes.size()));
      g_FileQueue.pop_front();
    } catch (...) {
      return;
    }
    const bool ok = RunFileOp(op);
    try {
      std::lock_guard<std::mutex> lock(g_FileMtx);
      if (!ok) {
        if (op.err_tag != 0) {
          try {
            ++g_FileErrTag[op.err_tag];
          } catch (...) {
            ++g_FileErrUntagged; // карту не дали — ошибка всё равно не теряется
          }
        } else {
          ++g_FileErrUntagged;
        }
      }
      if (g_FileInflight > 0)
        --g_FileInflight;
      auto itp = g_FileInflightPath.find(op.path);
      if (itp != g_FileInflightPath.end()) {
        if (itp->second > 1)
          --itp->second;
        else
          g_FileInflightPath.erase(itp);
      }
    } catch (...) {
    }
    g_FileCv.notify_all();
  }
}

// Писарь ленивый: первый вызов из любого потока. Вызывающий держит g_FileMtx.
void EnsureFileThreadLocked() noexcept {
  if (g_FileThreadOn)
    return;
  try {
    g_FileThread = std::thread(&FileThreadMain);
    g_FileThreadOn = true;
  } catch (...) {
    // Нет потока — вызывающий пишет синхронно (деградация, не отказ).
  }
}

// Поставить операцию писарю; false = нет потока, пишите сами.
// Принимает по константной ссылке: при отказе очередь не тронута и
// вызывающий дописывает тем же объектом синхронно.
bool EnqueueFileOp(const FileOp &op) noexcept {
  try {
    std::lock_guard<std::mutex> lock(g_FileMtx);
    if (g_FileStop)
      return false;
    EnsureFileThreadLocked();
    if (!g_FileThreadOn)
      return false;
    // Лимит очереди: сверх — отказ, вызывающий пишет синхронно сам.
    if (g_FileQueue.size() >= kMaxFileQueueOps ||
        g_FileQueuedBytes + static_cast<uint64_t>(op.bytes.size()) >
            kMaxFileQueueBytes)
      return false;
    g_FileQueue.push_back(op);
    g_FileQueuedBytes += static_cast<uint64_t>(op.bytes.size());
    ++g_FileInflight;
    try {
      ++g_FileInflightPath[op.path];
    } catch (...) {
      // Счётчик пути — оптимизация ожидания: его потеря лишь расширяет
      // ожидание Load до глобального, корректность держит g_FileInflight.
    }
  } catch (...) {
    return false;
  }
  g_FileCv.notify_one();
  return true;
}

// Дождаться осушения очереди (Flush: сброс видит все свои записи).
void WaitFileIdle() noexcept {
  try {
    std::unique_lock<std::mutex> lock(g_FileMtx);
    g_FileCv.wait(lock, [] { return g_FileInflight == 0; });
  } catch (...) {
  }
}

// Дождаться дописки одного файла (Load после Write: чтение видит свежее,
// но не стоит за чужими записями писаря).
void WaitFileIdleFor(const std::wstring &path) noexcept {
  try {
    std::unique_lock<std::mutex> lock(g_FileMtx);
    g_FileCv.wait(lock, [&path] {
      auto it = g_FileInflightPath.find(path);
      return it == g_FileInflightPath.end() || it->second == 0;
    });
  } catch (...) {
  }
}

int32_t Io_Load(const char *path, void *out, size_t cap,
                size_t *out_used) noexcept {
  if (out_used)
    *out_used = 0;
  if (!path)
    return IoCode(fn::io::IoResult::BadPath);
  if (fn::io::ValidatePluginPath(path) != fn::io::IoResult::Ok)
    return IoCode(fn::io::IoResult::BadPath);
  std::wstring full;
  if (ResolveIoPath(ToWide(path).c_str(), host::ResolveCallerCoffEnv(),
                    full) < 0)
    return IoCode(fn::io::IoResult::Denied);
  // Свои недописанные — дождаться, но только свой файл: чужые записи
  // писаря чтение не касаются (иначе Load с игрового тика стоит за диском).
  WaitFileIdleFor(full);
  // Ревью-1 (M5): снимок хвоста дописок и чтение диска — под обоими замками
  // (g_FileMtx, затем g_IoAppendMtx; вложенности в обратном порядке нет
  // нигде — см. Io_Write/Io_Flush/FileThreadMain). Иначе Flush, закрывшийся
  // между снимком и чтением, давал дубль хвоста, а Write после снимка —
  // смесь новой записи со старым хвостом. Писарь на время чтения стоит
  // (pop — под g_FileMtx), файлы песочницы малы, дедлока нет по построению.
  std::lock_guard<std::mutex> file_lock(g_FileMtx);
  std::lock_guard<std::mutex> append_lock(g_IoAppendMtx);
  // Недосброшенные дописки живут в памяти, а не в очереди писаря: слить их
  // в ответ, иначе Append-then-Load читает устаревший файл с диска.
  std::string tail;
  try {
    auto it = g_IoAppend.find(full);
    if (it != g_IoAppend.end())
      tail = it->second;
  } catch (...) {
  }
  HANDLE h =
      CreateFileW(full.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                  nullptr, OPEN_EXISTING, 0, nullptr);
  if (h == INVALID_HANDLE_VALUE) {
    // Файла на диске нет, но дописки накоплены: логическое содержимое —
    // один хвост (Append-then-Load без единого Flush).
    if (tail.empty())
      return IoCode(fn::io::IoResult::NotFound);
    if (out_used)
      *out_used = tail.size();
    if (!out)
      return IoCode(fn::io::IoResult::Ok); // только размер
    if (tail.size() > cap)
      return IoCode(fn::io::IoResult::TooBig);
    try {
      std::memcpy(out, tail.data(), tail.size());
    } catch (...) {
      return IoCode(fn::io::IoResult::IoError);
    }
    return IoCode(fn::io::IoResult::Ok);
  }
  // Ревью-1 (M7): размер — через GetFileSizeEx: файл >4 ГБ раньше усекался
  // до младшего DWORD и возвращался как Ok, а ошибка чтения размера
  // (INVALID_FILE_SIZE) была неотличима от валидного размера.
  LARGE_INTEGER fsize{};
  if (!GetFileSizeEx(h, &fsize) || fsize.QuadPart < 0) {
    CloseHandle(h);
    return IoCode(fn::io::IoResult::IoError);
  }
  const uint64_t disk = static_cast<uint64_t>(fsize.QuadPart);
  const size_t total =
      disk > (std::numeric_limits<size_t>::max)() - tail.size()
          ? (std::numeric_limits<size_t>::max)()
          : static_cast<size_t>(disk) + tail.size(); // диск + хвост дописок
  if (out_used)
    *out_used = total;
  bool ok = true;
  if (out && cap > 0 && total > 0) {
    if (total > cap) {
      CloseHandle(h);
      return IoCode(fn::io::IoResult::TooBig);
    }
    // Чтение чанками по <=1 ГБ: ReadFile берёт DWORD за вызов.
    size_t done = 0;
    while (done < disk) {
      const uint64_t rest = disk - done;
      const DWORD chunk =
          rest > 0x40000000ULL ? 0x40000000UL : static_cast<DWORD>(rest);
      DWORD read = 0;
      if (!ReadFile(h, static_cast<char *>(out) + done, chunk, &read,
                    nullptr) ||
          read != chunk) {
        ok = false;
        break;
      }
      done += read;
    }
    if (ok && !tail.empty()) {
      try {
        std::memcpy(static_cast<char *>(out) + done, tail.data(),
                    tail.size());
      } catch (...) {
        ok = false;
      }
    }
  } else if (!out) {
    ok = true; // только размер
  } else if (total > 0) {
    ok = false;
  }
  CloseHandle(h);
  return IoCode(ok ? fn::io::IoResult::Ok : fn::io::IoResult::IoError);
}

int32_t Io_Write(const char *path, const void *data, size_t size) noexcept {
  if (!path)
    return IoCode(fn::io::IoResult::BadPath);
  if (fn::io::ValidatePluginPath(path) != fn::io::IoResult::Ok)
    return IoCode(fn::io::IoResult::BadPath);
  if (size > kMaxIoWriteBytes)
    return IoCode(fn::io::IoResult::TooBig);
  std::wstring full;
  if (ResolveIoPath(ToWide(path).c_str(), host::ResolveCallerCoffEnv(),
                    full) < 0)
    return IoCode(fn::io::IoResult::Denied);
  if (size > 0 && !data)
    return IoCode(fn::io::IoResult::IoError);
  // Асинхронно: ставит операцию писарю и возвращается; диск будет тронут
  // только потоком писаря. Гарантия видимости — Io_Flush/выгрузка.
  std::string bytes;
  try {
    bytes.assign(static_cast<const char *>(data),
                 static_cast<const char *>(data) + size);
  } catch (...) {
    return IoCode(fn::io::IoResult::IoError);
  }
  // Перезапись отменяет накопленные дописки того же файла: иначе Flush
  // положит поверх свежей записи старый хвост ("перезапись, затем дописка"
  // вместо последовательного Append-then-Write).
  try {
    std::lock_guard<std::mutex> lock(g_IoAppendMtx);
    g_IoAppend.erase(full);
  } catch (...) {
  }
  FileOp op;
  op.path = full;
  op.bytes = bytes;
  op.append = false;
  if (EnqueueFileOp(op))
    return IoCode(fn::io::IoResult::Ok);
  // Деградация без писаря: синхронно в вызывающем потоке.
  return IoCode(WriteWholeFile(full, bytes.data(), bytes.size())
                    ? fn::io::IoResult::Ok
                    : fn::io::IoResult::IoError);
}

int32_t Io_Append(const char *path, const void *data, size_t size) noexcept {
  if (!path)
    return IoCode(fn::io::IoResult::BadPath);
  if (fn::io::ValidatePluginPath(path) != fn::io::IoResult::Ok)
    return IoCode(fn::io::IoResult::BadPath);
  if (size > kMaxIoWriteBytes)
    return IoCode(fn::io::IoResult::TooBig);
  if (size > 0 && !data)
    return IoCode(fn::io::IoResult::IoError);
  std::wstring full;
  if (ResolveIoPath(ToWide(path).c_str(), host::ResolveCallerCoffEnv(),
                    full) < 0)
    return IoCode(fn::io::IoResult::Denied);
  try {
    std::lock_guard<std::mutex> lock(g_IoAppendMtx);
    std::string &buf = g_IoAppend[full];
    if (buf.size() + size > kMaxIoAppendBuf)
      return IoCode(fn::io::IoResult::TooBig);
    buf.append(static_cast<const char *>(data), size);
    return IoCode(fn::io::IoResult::Ok);
  } catch (...) {
    return IoCode(fn::io::IoResult::IoError);
  }
}

int32_t Io_Flush() noexcept {
  // Сериализация Flush: счётчик ошибок относится к осушению целиком.
  static std::mutex flush_mtx;
  std::lock_guard<std::mutex> flush_guard(flush_mtx);
  std::unordered_map<std::wstring, std::string> pending;
  try {
    std::lock_guard<std::mutex> lock(g_IoAppendMtx);
    pending.swap(g_IoAppend);
  } catch (...) {
    return IoCode(fn::io::IoResult::IoError);
  }
  // Ревью-1 (M8): без общего сброса — свой тег владельца: дописки этого Flush
  // едут писарю с тегом, итог забирает только свои + накопившиеся ничейные
  // (ошибки прямых Io_Write, случившиеся до Flush, раньше терялись в сбросе
  // и приписывались чужому итогу). Тег забирается и стирается под g_FileMtx;
  // ничейные — sticky until observed.
  uint64_t my_tag = 0;
  try {
    std::lock_guard<std::mutex> lock(g_FileMtx);
    my_tag = ++g_FlushSeq;
    if (my_tag == 0) // переполнение счётчика за время жизни процесса
      my_tag = ++g_FlushSeq;
  } catch (...) {
  }
  // Дописки — писарю пачкой (каталоги создаст он, вложенные пути тоже).
  // Синхронная деградация копит ошибки, но добирает все остальные дописки:
  // первый же упавший append не теряет уже изъятые из буфера.
  uint64_t sync_errors = 0;
  for (auto &[path, bytes] : pending) {
    if (bytes.empty())
      continue;
    FileOp op;
    op.path = path;
    op.bytes = bytes;
    op.append = true;
    op.err_tag = my_tag;
    if (!EnqueueFileOp(op)) {
      // Деградация без писаря/при переполнении очереди: дописать синхронно,
      // остальные не терять.
      if (!RunFileOp(op))
        ++sync_errors;
    }
  }
  WaitFileIdle();
  // Терпимый итог: дописано всё поставленное; любая ошибка (писаря или
  // синхронной деградации) лишь красит код, дописки не теряются.
  uint64_t errors = sync_errors;
  try {
    std::lock_guard<std::mutex> lock(g_FileMtx);
    if (my_tag != 0) {
      auto it = g_FileErrTag.find(my_tag);
      if (it != g_FileErrTag.end()) {
        errors += it->second;
        g_FileErrTag.erase(it);
      }
    }
    errors += g_FileErrUntagged;
    g_FileErrUntagged = 0;
  } catch (...) {
  }
  return IoCode(errors == 0 ? fn::io::IoResult::Ok
                            : fn::io::IoResult::IoError);
}

// Останов писаря: осушить, велеть стоять, дождаться. Вызывается один раз
// из SchemaBridge::Shutdown (писарь не берёт лоадер-лок, join в detach
// безопасен: поток ждёт только на condition_variable).
void IoShutdownFileThread() noexcept {
  WaitFileIdle();
  try {
    std::unique_lock<std::mutex> lock(g_FileMtx);
    if (!g_FileThreadOn)
      return;
    g_FileStop = true;
    lock.unlock();
    g_FileCv.notify_all();
    if (g_FileThread.joinable())
      g_FileThread.join();
    g_FileThreadOn = false;
  } catch (...) {
  }
}

namespace kernel {

// --- Таймеры ядра (K-13) ---
//
// Общее колесо: один TickWheel + три NanosWheel (Game/Engine/Wall —
// разные эпохи, поэтому масштабы не смешиваются). Одно на всех плагинов:
// таймер привязан к плагину полями owner/module, а не своим колесом.
// Именованный (не анонимный) неймспейс: отмена по владельцу ядра вызывается
// из host::TimerCancelForModule ниже.
struct KernelTimerWheels {
  fn::TickWheel ticks;
  fn::NanosWheel game;
  fn::NanosWheel engine;
  fn::NanosWheel wall;
};

struct KernelTimer {
  uint64_t id = 0;
  uint8_t clock = 0; // fn::timers::ClockKind
  uint8_t level = 0; // fn::timers::FireLevel (0 = тик, 1 = воркер)
  uint64_t period = 0; // 0 = one-shot (в единицах шкалы)
  void (*fn)(void *) = nullptr;
  void *ctx = nullptr;
  uint64_t owner = 0;  // owner_token (CancelByOwner/AliveCount)
  uint64_t module = 0; // module_id (CloseOwner + проверка Cancel)
  const host::CoffEnvironment *env = nullptr; // dispatch на fire (null = тест)
  int8_t scale = -1; // 0 tick, 1 game, 2 engine, 3 wall
  fn::TimerNode nodes[4];
};

// Два замка, строгий порядок взятия: сначала g_TimerMtx, потом g_WheelMtx
// (обратного порядка нет нигде — дедлока нет по построению). Карта живёт
// под g_TimerMtx; колёса и список сработавших — под g_WheelMtx. Колбэки
// вызываются БЕЗ обоих замков: FireThunk лишь записывает id, разбор и
// вызов — позже, в KernelTimersPump/WorkerFireThunk.
std::mutex g_TimerMtx;
std::mutex g_WheelMtx;
KernelTimerWheels g_Wheels;
// std::map, а не unordered_map: адреса узлов колеса обязаны стоять
// (rehash unordered_map двигал бы запланированные TimerNode).
std::map<uint64_t, KernelTimer> g_Timers;
std::vector<uint64_t> g_FiredIds; // только поток прокачки, под g_WheelMtx
uint64_t g_NextTimerId = 1;
constexpr size_t kMaxKernelTimers = 4096;

uint64_t NowForClock(uint8_t clock) noexcept {
  using fn::timers::ClockKind;
  switch (static_cast<ClockKind>(clock)) {
  case ClockKind::Tick:
    return host::g_Runtime.tick_count;
  case ClockKind::Game: {
    // Предматчевый отсчёт отрицателен: кламп в 0 сжимал бы шкалу, и таймеры,
    // взведённые до старта, срабатывали бы позже срока на длину отсчёта.
    // Вместо этого — биекция int64->uint64 через старший бит: порядок
    // сохраняется, отрицательные метки живут легально, RebaseIfRewound и
    // Advance работают как раньше (все читатели часов идут через эту точку).
    const double t = static_cast<double>(host::g_Runtime.game_time) * 1e9;
    const double lo = static_cast<double>((std::numeric_limits<int64_t>::min)());
    const double hi = static_cast<double>((std::numeric_limits<int64_t>::max)());
    const double c = t < lo ? lo : (t > hi ? hi : t);
    const auto ns = static_cast<int64_t>(c);
    return static_cast<uint64_t>(ns) ^ 0x8000000000000000ULL;
  }
  case ClockKind::Engine: {
    const float t = host_impl::Clock_GetEngineTime();
    return t > 0.0f ? static_cast<uint64_t>(static_cast<double>(t) * 1e9) : 0;
  }
  case ClockKind::Wall:
  default: {
    const float t = host_impl::Clock_GetRealTime();
    return t > 0.0f ? static_cast<uint64_t>(static_cast<double>(t) * 1e9) : 0;
  }
  }
}

// Перемотка часов назад (новый матч: GameTime/Tick сбрасываются в ноль, а
// колёса ещё стоят на горизонте прошлого матча). Без перебазировки Advance
// игнорирует ход назад, а Schedule клампит новые deadlines в старый now_+1:
// таймеры прошлого матча спят, пока часы не догонят его конец. Допуск гасит
// дробный джиттер ns-часов; у тиков любой строгий ход назад — новый матч.
template <unsigned L, unsigned B, uint32_t M>
void RebaseIfRewound(fn::TimerWheel<L, B, M> &wheel, uint64_t now,
                     uint64_t tol) noexcept {
  const uint64_t cur = wheel.Now();
  if (now < cur && cur - now > tol)
    wheel.Rebase(now);
}

constexpr uint64_t kTickRewindTol = 0;        // тики: строго назад = перемотка
constexpr uint64_t kNanosRewindTol = 1000000u; // ns-часы: 1 мс на джиттер

// Отмена + снятие трека ядра. Вызывающий держит g_TimerMtx (карту);
// колесо берётся внутри (порядок map -> wheel един везде).
void CancelTimerLocked(uint64_t id) noexcept {
  auto it = g_Timers.find(id);
  if (it == g_Timers.end())
    return;
  KernelTimer &tm = it->second;
  {
    std::lock_guard<std::mutex> wlock(g_WheelMtx);
    switch (tm.scale) {
    case 0:
      g_Wheels.ticks.Cancel(&tm.nodes[0]);
      break;
    case 1:
      g_Wheels.game.Cancel(&tm.nodes[1]);
      break;
    case 2:
      g_Wheels.engine.Cancel(&tm.nodes[2]);
      break;
    case 3:
      g_Wheels.wall.Cancel(&tm.nodes[3]);
      break;
    default:
      break;
    }
  }
  host::KernelObjects().ReleaseByPayload(host::KernelObjectType::Timer, id);
  g_Timers.erase(it);
}

// SEH-изоляция вызова колбэка: в функции с __try MSVC (C2712) запрещает
// любые C++-объекты с деструкторами, поэтому здесь только сырые указатели,
// а guard/lock живут у вызывающего. Возвращает true, если колбэк упал.
bool InvokeTimerCallbackSeh(void (*fn)(void *), void *uctx) noexcept {
  __try {
    fn(uctx);
  } __except (EXCEPTION_EXECUTE_HANDLER) {
    return true;
  }
  return false;
}

// Thunk колеса: ctx — id таймера. Вызывается колесом синхронно из Advance
// под g_WheelMtx: замков и карты здесь НЕТ, только запись id в список
// сработавших — разбор (one-shot/period, уровень) и сам вызов позже, уже
// без замков, иначе первый же сработавший таймер вешал игровой поток.
void KernelTimerFireThunk(void *ctx) noexcept {
  const uint64_t id = static_cast<uint64_t>(reinterpret_cast<uintptr_t>(ctx));
  try {
    g_FiredIds.push_back(id);
  } catch (...) {
  }
}

// Один готовый вызов (снимок под g_TimerMtx, исполнение — без замков).
struct ReadyFire {
  void (*fn)(void *) = nullptr;
  void *uctx = nullptr;
  const host::CoffEnvironment *env = nullptr;
  uint64_t module = 0;
  uint64_t owner = 0;
  uint64_t id = 0;
};

// Общий финал вызова: проверка живости кода, dispatch-атрибуция модулю,
// SEH, отмена при падении. Замков не держит; отмена берёт g_TimerMtx.
void FinishFire(const ReadyFire &r) noexcept {
  if (!r.fn)
    return;
  if (r.module != 0 && !host::GetModuleManager().IsLiveCodeAddress(
                           reinterpret_cast<const void *>(r.fn))) {
    // Образ уже выгружен, а CloseOwner почему-то не снял таймер: не зовём
    // в освобождённый код, добираем отмену (defense in depth).
    try {
      std::lock_guard<std::mutex> lock(g_TimerMtx);
      CancelTimerLocked(r.id);
    } catch (...) {
    }
    return;
  }
  // Вложенные вербы из колбэка атрибутируются модулю (песочница Io_*).
  // SEH — в InvokeTimerCallbackSeh (C2712 запрещает __try рядом с guard).
  bool faulted = false;
  {
    host::PluginDispatchGuard guard(r.env);
    faulted = InvokeTimerCallbackSeh(r.fn, r.uctx);
  }
  if (faulted) {
    char note[128]{};
    std::snprintf(note, sizeof(note),
                  "[Fentanyl] kernel timer %llu faulted, cancelled\n",
                  static_cast<unsigned long long>(r.id));
    OutputDebugStringA(note);
    try {
      std::lock_guard<std::mutex> lock(g_TimerMtx);
      CancelTimerLocked(r.id);
    } catch (...) {
    }
  }
}

// Пакет воркер-уровня: FinishFire в пуле задач (владелец — tm.owner,
// выгрузка всё равно чистится по модулю через CloseOwner).
struct WorkerFire {
  ReadyFire ready;
};

void WorkerFireThunk(void *p) noexcept {
  WorkerFire *w = static_cast<WorkerFire *>(p);
  const ReadyFire r = w->ready;
  delete w;
  FinishFire(r);
}

} // namespace kernel

uint64_t Timer_Arm(uint8_t clock, uint64_t delay_units, uint64_t period_units,
                   void (*fn)(void *ctx), void *ctx, uint64_t owner,
                   uint8_t level) noexcept {
  using fn::timers::ClockKind;
  using fn::timers::FireLevel;
  if (!fn || clock > static_cast<uint8_t>(ClockKind::Wall))
    return 0;
  if (level > static_cast<uint8_t>(FireLevel::Worker))
    return 0;
  if (delay_units == 0)
    delay_units = 1;
  const uint64_t max_delay =
      clock == static_cast<uint8_t>(ClockKind::Tick)
          ? fn::timers::kMaxTimerDelayTicks
          : fn::timers::kMaxTimerDelayNs;
  if (delay_units > max_delay)
    return 0;
  if (period_units > (clock == static_cast<uint8_t>(ClockKind::Tick)
                          ? fn::timers::kMaxTimerDelayTicks
                          : fn::timers::kMaxTimerPeriodNs))
    return 0;
  void *id_ctx = nullptr;
  uint64_t id = 0;
  const host::CoffEnvironment *env = host::ResolveCallerCoffEnv();
  const uint64_t module = env ? env->module_id : 0;
  try {
    std::lock_guard<std::mutex> lock(kernel::g_TimerMtx);
    if (kernel::g_Timers.size() >= kernel::kMaxKernelTimers)
      return 0;
    id = kernel::g_NextTimerId++;
    if (id == 0)
      id = kernel::g_NextTimerId++; // 0 — invalid id, пропускаем
    // Сначала запись в карте (std::map: адрес стоит), потом Schedule —
    // колесо хранит указатель на узел КАРТЫ, не на стековый временный.
    kernel::KernelTimer &tm = kernel::g_Timers[id];
    tm.id = id;
    tm.clock = clock;
    tm.level = level;
    tm.period = period_units;
    tm.fn = fn;
    tm.ctx = ctx;
    tm.owner = owner;
    tm.module = module;
    tm.env = env;
    id_ctx = reinterpret_cast<void *>(static_cast<uintptr_t>(id));
    const uint64_t now = kernel::NowForClock(clock);
    bool ok = false;
    // deadline насыщаем: переполнение -> дальний горизонт колеса.
    const uint64_t at = now > UINT64_MAX - delay_units ? UINT64_MAX
                                                      : now + delay_units;
    {
      // Порядок map -> wheel един везде (см. CancelTimerLocked).
      std::lock_guard<std::mutex> wlock(kernel::g_WheelMtx);
      // Ревью-1 (M2): часы могли отмотать назад (новый матч) после прошлого
      // KernelTimersPump: без перебазировки здесь Schedule клампит свежий
      // deadline в now_+1 старого горизонта, а следующий Rebase сдвигает его
      // обратно — таймер срабатывает почти сразу вместо своей задержки.
      // Перебазировка тем же предикатом, что в KernelTimersPump, чинит
      // порядок до клампа Schedule (он остаётся backstop на гонку часов).
      switch (static_cast<ClockKind>(clock)) {
      case ClockKind::Tick:
        kernel::RebaseIfRewound(kernel::g_Wheels.ticks, now,
                               kernel::kTickRewindTol);
        tm.scale = 0;
        ok = kernel::g_Wheels.ticks.Schedule(&tm.nodes[0], at, id_ctx,
                                             &kernel::KernelTimerFireThunk);
        break;
      case ClockKind::Game:
        kernel::RebaseIfRewound(kernel::g_Wheels.game, now,
                               kernel::kNanosRewindTol);
        tm.scale = 1;
        ok = kernel::g_Wheels.game.Schedule(&tm.nodes[1], at, id_ctx,
                                            &kernel::KernelTimerFireThunk);
        break;
      case ClockKind::Engine:
        kernel::RebaseIfRewound(kernel::g_Wheels.engine, now,
                               kernel::kNanosRewindTol);
        tm.scale = 2;
        ok = kernel::g_Wheels.engine.Schedule(&tm.nodes[2], at, id_ctx,
                                              &kernel::KernelTimerFireThunk);
        break;
      case ClockKind::Wall:
      default:
        kernel::RebaseIfRewound(kernel::g_Wheels.wall, now,
                               kernel::kNanosRewindTol);
        tm.scale = 3;
        ok = kernel::g_Wheels.wall.Schedule(&tm.nodes[3], at, id_ctx,
                                            &kernel::KernelTimerFireThunk);
        break;
      }
    }
    if (!ok) {
      kernel::g_Timers.erase(id);
      return 0;
    }
    // Ревью-1 (M6): трек ядра — под тем же g_TimerMtx, что вставка в карту:
    // выгрузка между вставкой и TrackTimer проходила CloseOwner мимо
    // таймера (объекта ядра ещё нет, а map уже есть — и TimerCancelForModule
    // не звали из-за if (!timers.empty())), затем TrackTimer создавал объект
    // ядра мёртвого модуля до первого срабатывания. Порядок замков
    // g_TimerMtx -> g_KernelObjectsMtx согласуется с CancelTimerLocked.
    if (env && module != 0)
      host::TrackTimer(const_cast<host::CoffEnvironment *>(env), id);
  } catch (...) {
    // Недозапланированная запись не остаётся: erase под своим замком
    // (прошлый lock_guard уже отпущен размоткой).
    try {
      if (id != 0) {
        std::lock_guard<std::mutex> lock(kernel::g_TimerMtx);
        kernel::g_Timers.erase(id);
      }
    } catch (...) {
    }
    return 0;
  }
  return id;
}

// Чужой ли вызывающий этому таймеру: модуль из ResolveCallerCoffEnv
// против tm.module. Хост/тест (env == null) — доверенный, видит все.
bool IsForeignTimer(const host::CoffEnvironment *env,
                    const kernel::KernelTimer &tm) noexcept {
  return env && env->module_id != 0 && tm.module != env->module_id;
}

bool Timer_Cancel(uint64_t timer_id) noexcept {
  if (timer_id == 0)
    return false;
  try {
    const host::CoffEnvironment *env = host::ResolveCallerCoffEnv();
    std::lock_guard<std::mutex> lock(kernel::g_TimerMtx);
    auto it = kernel::g_Timers.find(timer_id);
    if (it == kernel::g_Timers.end())
      return true; // идемпотентно: нет (уже сработал/отменён) = no-op
    if (IsForeignTimer(env, it->second))
      return false; // чужой таймер: id не перебираются
    kernel::CancelTimerLocked(timer_id);
    return true;
  } catch (...) {
    return false;
  }
}

uint32_t Timer_CancelByOwner(uint64_t owner) noexcept {
  try {
    const host::CoffEnvironment *env = host::ResolveCallerCoffEnv();
    std::lock_guard<std::mutex> lock(kernel::g_TimerMtx);
    std::vector<uint64_t> ids;
    for (const auto &[id, tm] : kernel::g_Timers) {
      if (tm.owner != owner)
        continue;
      if (IsForeignTimer(env, tm))
        continue; // свой модуль чистит только своё
      ids.push_back(id);
    }
    for (uint64_t id : ids)
      kernel::CancelTimerLocked(id);
    return static_cast<uint32_t>(ids.size());
  } catch (...) {
    return 0;
  }
}

uint32_t Timer_AliveCount(uint64_t owner) noexcept {
  try {
    const host::CoffEnvironment *env = host::ResolveCallerCoffEnv();
    std::lock_guard<std::mutex> lock(kernel::g_TimerMtx);
    uint32_t n = 0;
    for (const auto &[id, tm] : kernel::g_Timers) {
      (void)id;
      if (tm.owner != owner)
        continue;
      if (IsForeignTimer(env, tm))
        continue;
      ++n;
    }
    return n;
  } catch (...) {
    return 0;
  }
}

} // namespace host_impl

namespace host {

// Отмена всех таймеров модуля (закрытие по владельцу ядра, K-06).
// Вызывается из KernelObjectManager::CloseOwner без его замка; реестр
// таймеров берёт свой.
void TimerCancelForModule(uint64_t module_id) noexcept {
  try {
    std::lock_guard<std::mutex> lock(host_impl::kernel::g_TimerMtx);
    std::vector<uint64_t> ids;
    for (const auto &[id, tm] : host_impl::kernel::g_Timers) {
      if (tm.module == module_id)
        ids.push_back(id);
    }
    for (uint64_t id : ids)
      host_impl::kernel::CancelTimerLocked(id);
  } catch (...) {
  }
}

// Прокачка ядерных колёс на игровом тике: все масштабы — к своим чтениям.
// Вызывается из SchemaBridge::BeginTick (игровой поток).
//
// Три фазы, замки не держатся через вызовы: (1) Advance под g_WheelMtx —
// thunk лишь складывает id в g_FiredIds; (2) разбор под g_TimerMtx —
// one-shot стираются, периодические перевзводятся, готовятся ReadyFire;
// (3) исполнение БЕЗ замков: Game — здесь же, Worker — в пул задач.
// Отмена между (1) и (2) подавляет вызов: Cancel выигрывает гонку.
void KernelTimersPump(uint32_t tick_count) noexcept {
  using fn::timers::FireLevel;
  std::vector<uint64_t> fired;
  try {
    std::lock_guard<std::mutex> wlock(host_impl::kernel::g_WheelMtx);
    namespace kk = host_impl::kernel;
    using fn::timers::ClockKind;
    // Сначала перебазировка: новый матч мотает часы назад, колёса — нет.
    kk::RebaseIfRewound(kk::g_Wheels.ticks, tick_count,
                        kk::kTickRewindTol);
    kk::g_Wheels.ticks.Advance(tick_count);
    const uint64_t game_now =
        kk::NowForClock(static_cast<uint8_t>(ClockKind::Game));
    kk::RebaseIfRewound(kk::g_Wheels.game, game_now, kk::kNanosRewindTol);
    kk::g_Wheels.game.Advance(game_now);
    const uint64_t engine_now =
        kk::NowForClock(static_cast<uint8_t>(ClockKind::Engine));
    kk::RebaseIfRewound(kk::g_Wheels.engine, engine_now, kk::kNanosRewindTol);
    kk::g_Wheels.engine.Advance(engine_now);
    const uint64_t wall_now =
        kk::NowForClock(static_cast<uint8_t>(ClockKind::Wall));
    kk::RebaseIfRewound(kk::g_Wheels.wall, wall_now, kk::kNanosRewindTol);
    kk::g_Wheels.wall.Advance(wall_now);
    fired.swap(kk::g_FiredIds);
  } catch (...) {
    return;
  }
  if (fired.empty())
    return;
  std::vector<host_impl::kernel::ReadyFire> game;
  std::vector<host_impl::kernel::ReadyFire> worker;
  try {
    std::lock_guard<std::mutex> lock(host_impl::kernel::g_TimerMtx);
    for (uint64_t id : fired) {
      try {
        auto it = host_impl::kernel::g_Timers.find(id);
        if (it == host_impl::kernel::g_Timers.end())
          continue; // отменили между срабатыванием и разбором
        host_impl::kernel::KernelTimer &tm = it->second;
        host_impl::kernel::ReadyFire r;
        r.fn = tm.fn;
        r.uctx = tm.ctx;
        r.env = tm.env;
        r.module = tm.module;
        r.owner = tm.owner;
        r.id = id;
        // Уровень — до стирания: one-shot ниже инвалидирует ссылку tm.
        const uint8_t fire_level = tm.level;
        const uint64_t fire_period = tm.period;
        if (fire_period == 0) {
          // One-shot: снять трек ядра (выгрузка уже не найдёт id).
          host::KernelObjects().ReleaseByPayload(
              host::KernelObjectType::Timer, id);
          host_impl::kernel::g_Timers.erase(it);
        } else {
          // Периодический: перевзвод от штампа разбора (не копится).
          const uint64_t now = host_impl::kernel::NowForClock(tm.clock);
          const uint64_t at =
              now > UINT64_MAX - tm.period ? UINT64_MAX : now + tm.period;
          void *id_ctx =
              reinterpret_cast<void *>(static_cast<uintptr_t>(id));
          fn::TimerNode *node = &tm.nodes[tm.scale];
          bool ok = false;
          {
            // Порядок map -> wheel един везде.
            std::lock_guard<std::mutex> wlock(host_impl::kernel::g_WheelMtx);
            switch (tm.scale) {
            case 0:
              ok = host_impl::kernel::g_Wheels.ticks.Schedule(
                  node, at, id_ctx, &host_impl::kernel::KernelTimerFireThunk);
              break;
            case 1:
              ok = host_impl::kernel::g_Wheels.game.Schedule(
                  node, at, id_ctx, &host_impl::kernel::KernelTimerFireThunk);
              break;
            case 2:
              ok = host_impl::kernel::g_Wheels.engine.Schedule(
                  node, at, id_ctx, &host_impl::kernel::KernelTimerFireThunk);
              break;
            case 3:
              ok = host_impl::kernel::g_Wheels.wall.Schedule(
                  node, at, id_ctx, &host_impl::kernel::KernelTimerFireThunk);
              break;
            default:
              break;
            }
          }
          if (!ok) {
            // Колесо переполнено: таймер умирает, как при отмене.
            host::KernelObjects().ReleaseByPayload(
                host::KernelObjectType::Timer, id);
            host_impl::kernel::g_Timers.erase(it);
            continue;
          }
        }
        if (fire_level == static_cast<uint8_t>(FireLevel::Worker))
          worker.push_back(r);
        else
          game.push_back(r);
      } catch (...) {
        // Исключение здесь — только bad_alloc: пропускаем id, остальные
        // разбираются (процесс при этом уже обречён).
        continue;
      }
    }
  } catch (...) {
    return;
  }
  for (const auto &r : game)
    host_impl::kernel::FinishFire(r);
  for (const auto &r : worker) {
    // Best-effort async: пакет в пул; не встал — добить здесь же.
    host_impl::kernel::WorkerFire *w = nullptr;
    try {
      w = new (std::nothrow) host_impl::kernel::WorkerFire{r};
    } catch (...) {
      w = nullptr;
    }
    if (w) {
      // Ревью-1 (m_worker): в отстыковке процесса пул не принимает задачи —
      // EnqueueAsync дропнул бы пакет молча (утечка WorkerFire + невызов).
      // Колбэк в умирающем процессе не зовём (код мог уже выгрузиться), пакет
      // просто удаляем: с карты таймер уже снят выше, трек ядра закрыт там же.
      if (g_InDllDetach.load(std::memory_order_acquire)) {
        delete w;
      } else {
        host::g_JobSystem.EnqueueAsync(&host_impl::kernel::WorkerFireThunk, w,
                                       r.owner);
      }
    } else {
      host_impl::kernel::FinishFire(r);
    }
  }
}

// Сброс счётных дописок (выгрузка/shutdown): лучшее усилие, не бросает.
void IoFlushAll() noexcept {
  host_impl::Io_Flush();
}

// Останов фонового писаря после осушения (ровно один раз, из Shutdown).
void IoShutdown() noexcept {
  host_impl::IoShutdownFileThread();
}

} // namespace host
