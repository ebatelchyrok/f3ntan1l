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

#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <mutex>
#include <string>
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
      return 1;
    }
    const std::wstring own = root + L'\\' + PluginStem(env->path);
    if (has_files) {
      out = root + L'\\' + rel;
      // Держать внутри корня: канон уже вырезал "..", префикс — пояс и
      // подтяжки (defense in depth, не нормализация).
      if (out.size() < root.size() ||
          out.compare(0, root.size(), root) != 0)
        return -1;
      return 1;
    }
    out = own + L'\\' + rel;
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
    const size_t slash = path.find_last_of(L"\\/ ");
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
  HANDLE h =
      CreateFileW(full.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
                  nullptr, OPEN_EXISTING, 0, nullptr);
  if (h == INVALID_HANDLE_VALUE)
    return IoCode(fn::io::IoResult::NotFound);
  const DWORD fsize = GetFileSize(h, nullptr);
  if (out_used)
    *out_used = static_cast<size_t>(fsize);
  bool ok = true;
  if (out && cap > 0 && fsize > 0) {
    if (static_cast<size_t>(fsize) > cap) {
      CloseHandle(h);
      return IoCode(fn::io::IoResult::TooBig);
    }
    DWORD read = 0;
    ok = ReadFile(h, out, fsize, &read, nullptr) && read == fsize;
  } else if (!out) {
    ok = true; // только размер
  } else if (fsize > 0) {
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
  return IoCode(WriteWholeFile(full, static_cast<const char *>(data), size)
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
  std::unordered_map<std::wstring, std::string> pending;
  try {
    std::lock_guard<std::mutex> lock(g_IoAppendMtx);
    pending.swap(g_IoAppend);
  } catch (...) {
    return IoCode(fn::io::IoResult::IoError);
  }
  for (const auto &[path, bytes] : pending) {
    if (bytes.empty())
      continue;
    HANDLE h = CreateFileW(path.c_str(), FILE_APPEND_DATA,
                           FILE_SHARE_READ, nullptr, OPEN_ALWAYS, 0, nullptr);
    if (h == INVALID_HANDLE_VALUE)
      return IoCode(fn::io::IoResult::IoError);
    DWORD written = 0;
    const bool ok =
        WriteFile(h, bytes.data(), static_cast<DWORD>(bytes.size()),
                  &written, nullptr) &&
        written == static_cast<DWORD>(bytes.size());
    CloseHandle(h);
    if (!ok)
      return IoCode(fn::io::IoResult::IoError);
  }
  return IoCode(fn::io::IoResult::Ok);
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
  uint64_t period = 0; // 0 = one-shot (в единицах шкалы)
  void (*fn)(void *) = nullptr;
  void *ctx = nullptr;
  uint64_t owner = 0;  // owner_token (CancelByOwner/AliveCount)
  uint64_t module = 0; // module_id (CloseOwner)
  const host::CoffEnvironment *env = nullptr; // dispatch на fire (null = тест)
  int8_t scale = -1; // 0 tick, 1 game, 2 engine, 3 wall
  fn::TimerNode nodes[4];
};

std::mutex g_TimerMtx;
KernelTimerWheels g_Wheels;
std::unordered_map<uint64_t, KernelTimer> g_Timers;
uint64_t g_NextTimerId = 1;
constexpr size_t kMaxKernelTimers = 4096;

uint64_t NowForClock(uint8_t clock) noexcept {
  using fn::timers::ClockKind;
  switch (static_cast<ClockKind>(clock)) {
  case ClockKind::Tick:
    return host::g_Runtime.tick_count;
  case ClockKind::Game: {
    const float t = host::g_Runtime.game_time;
    return t > 0.0f ? static_cast<uint64_t>(static_cast<double>(t) * 1e9) : 0;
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

// Отмена под замком + снятие трека ядра. Вызывающие держат g_TimerMtx.
void CancelTimerLocked(uint64_t id) noexcept {
  auto it = g_Timers.find(id);
  if (it == g_Timers.end())
    return;
  KernelTimer &tm = it->second;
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

// Thunk колеса: ctx — id таймера (колесо уже сняло узел и зовёт на тике).
void KernelTimerFireThunk(void *ctx) noexcept {
  const uint64_t id = static_cast<uint64_t>(reinterpret_cast<uintptr_t>(ctx));
  void (*fn)(void *) = nullptr;
  void *uctx = nullptr;
  const host::CoffEnvironment *env = nullptr;
  bool armed_env = false;
  {
    std::lock_guard<std::mutex> lock(g_TimerMtx);
    auto it = g_Timers.find(id);
    if (it == g_Timers.end())
      return; // отменили между срабатыванием и вызовом
    KernelTimer &tm = it->second;
    fn = tm.fn;
    uctx = tm.ctx;
    env = tm.env;
    armed_env = tm.module != 0;
    if (tm.period == 0) {
      // One-shot: снять трек ядра (выгрузка уже не найдёт id — и не должна).
      host::KernelObjects().ReleaseByPayload(host::KernelObjectType::Timer,
                                             id);
      g_Timers.erase(it);
    } else {
      // Периодический: перевзвод от огневого штампа (дрейф не копится).
      const uint64_t now = NowForClock(tm.clock);
      fn::TimerNode *node = &tm.nodes[tm.scale];
      switch (tm.scale) {
      case 0:
        g_Wheels.ticks.Schedule(node, now + tm.period, ctx,
                                &KernelTimerFireThunk);
        break;
      case 1:
        g_Wheels.game.Schedule(node, now + tm.period, ctx,
                               &KernelTimerFireThunk);
        break;
      case 2:
        g_Wheels.engine.Schedule(node, now + tm.period, ctx,
                                 &KernelTimerFireThunk);
        break;
      case 3:
        g_Wheels.wall.Schedule(node, now + tm.period, ctx,
                               &KernelTimerFireThunk);
        break;
      default:
        break;
      }
    }
  }
  if (!fn)
    return;
  if (armed_env && !host::GetModuleManager().IsLiveCodeAddress(
                        reinterpret_cast<const void *>(fn))) {
    // Образ уже выгружен, а CloseOwner почему-то не снял таймер: не зовём
    // в освобождённый код, добираем отмену (defense in depth).
    std::lock_guard<std::mutex> lock(g_TimerMtx);
    CancelTimerLocked(id);
    return;
  }
  // Вложенные вербы из колбэка атрибутируются модулю (песочница Io_*).
  // SEH — в InvokeTimerCallbackSeh (C2712 запрещает __try рядом с guard).
  bool faulted = false;
  {
    host::PluginDispatchGuard guard(env);
    faulted = InvokeTimerCallbackSeh(fn, uctx);
  }
  if (faulted) {
    char note[128]{};
    std::snprintf(note, sizeof(note),
                  "[Fentanyl] kernel timer %llu faulted, cancelled\n",
                  static_cast<unsigned long long>(id));
    OutputDebugStringA(note);
    std::lock_guard<std::mutex> lock(g_TimerMtx);
    CancelTimerLocked(id);
  }
}

} // namespace kernel

uint64_t Timer_Arm(uint8_t clock, uint64_t delay_units, uint64_t period_units,
                   void (*fn)(void *ctx), void *ctx, uint64_t owner) noexcept {
  using fn::timers::ClockKind;
  if (!fn || clock > static_cast<uint8_t>(ClockKind::Wall))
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
    id_ctx = reinterpret_cast<void *>(static_cast<uintptr_t>(id));
    kernel::KernelTimer tm;
    tm.id = id;
    tm.clock = clock;
    tm.period = period_units;
    tm.fn = fn;
    tm.ctx = ctx;
    tm.owner = owner;
    tm.module = module;
    tm.env = env;
    const uint64_t now = kernel::NowForClock(clock);
    bool ok = false;
    // deadline насыщаем: переполнение -> дальний горизонт колеса.
    const uint64_t at = now > UINT64_MAX - delay_units ? UINT64_MAX
                                                      : now + delay_units;
    switch (static_cast<ClockKind>(clock)) {
    case ClockKind::Tick:
      tm.scale = 0;
      ok = kernel::g_Wheels.ticks.Schedule(&tm.nodes[0], at, id_ctx,
                                   &kernel::KernelTimerFireThunk);
      break;
    case ClockKind::Game:
      tm.scale = 1;
      ok = kernel::g_Wheels.game.Schedule(&tm.nodes[1], at, id_ctx,
                                  &kernel::KernelTimerFireThunk);
      break;
    case ClockKind::Engine:
      tm.scale = 2;
      ok = kernel::g_Wheels.engine.Schedule(&tm.nodes[2], at, id_ctx,
                                    &kernel::KernelTimerFireThunk);
      break;
    case ClockKind::Wall:
    default:
      tm.scale = 3;
      ok = kernel::g_Wheels.wall.Schedule(&tm.nodes[3], at, id_ctx,
                                  &kernel::KernelTimerFireThunk);
      break;
    }
    if (!ok)
      return 0;
    kernel::g_Timers.emplace(id, tm);
  } catch (...) {
    return 0;
  }
  if (env && module != 0)
    host::TrackTimer(const_cast<host::CoffEnvironment *>(env), id);
  return id;
}

bool Timer_Cancel(uint64_t timer_id) noexcept {
  if (timer_id == 0)
    return false;
  try {
    std::lock_guard<std::mutex> lock(kernel::g_TimerMtx);
    if (kernel::g_Timers.find(timer_id) == kernel::g_Timers.end())
      return false;
    kernel::CancelTimerLocked(timer_id);
    return true;
  } catch (...) {
    return false;
  }
}

uint32_t Timer_CancelByOwner(uint64_t owner) noexcept {
  try {
    std::lock_guard<std::mutex> lock(kernel::g_TimerMtx);
    std::vector<uint64_t> ids;
    for (const auto &[id, tm] : kernel::g_Timers) {
      if (tm.owner == owner)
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
    std::lock_guard<std::mutex> lock(kernel::g_TimerMtx);
    uint32_t n = 0;
    for (const auto &[id, tm] : kernel::g_Timers) {
      (void)id;
      n += tm.owner == owner ? 1u : 0u;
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
void KernelTimersPump(uint32_t tick_count) noexcept {
  try {
    std::lock_guard<std::mutex> lock(host_impl::kernel::g_TimerMtx);
    host_impl::kernel::g_Wheels.ticks.Advance(tick_count);
    host_impl::kernel::g_Wheels.game.Advance(host_impl::kernel::NowForClock(
        static_cast<uint8_t>(fn::timers::ClockKind::Game)));
    host_impl::kernel::g_Wheels.engine.Advance(host_impl::kernel::NowForClock(
        static_cast<uint8_t>(fn::timers::ClockKind::Engine)));
    host_impl::kernel::g_Wheels.wall.Advance(host_impl::kernel::NowForClock(
        static_cast<uint8_t>(fn::timers::ClockKind::Wall)));
  } catch (...) {
  }
}

// Сброс счётных дописок (выгрузка/shutdown): лучшее усилие, не бросает.
void IoFlushAll() noexcept {
  host_impl::Io_Flush();
}

} // namespace host
