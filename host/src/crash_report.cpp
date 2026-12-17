// crash_report.cpp — SAM-125: Faulted-путь и отчёт о крэше плагина.
//
// Только хост (DOTA_HOST_BUILD): std и WinAPI разрешены, COFF сюда не смотрит.
// Тяжёлая часть (DbgHelp, файл, сканирование колец трейса) выполняется на
// отдельном detached-потоке: игровой поток и воркеры пула не блокируются.

#include "host_core.hpp"

#include "schema_bridge_internal.hpp"

#include <Dbghelp.h>
#pragma comment(lib, "dbghelp.lib")

#include <array>
#include <cstdio>
#include <filesystem>
#include <thread>

namespace host {
namespace {

thread_local uint32_t tl_fault_code = 0;
thread_local const void *tl_fault_addr = nullptr;
thread_local bool tl_fault_pending = false;
thread_local std::array<void *, 64> tl_fault_stack{};
thread_local size_t tl_fault_stack_n = 0;

thread_local const char *tl_panic_msg = nullptr;
thread_local const char *tl_panic_file = nullptr;
thread_local int32_t tl_panic_line = 0;
thread_local bool tl_panic_pending = false;

std::string NarrowStem(const std::wstring &path) {
  std::string out;
  out.reserve(path.size());
  size_t slash = path.find_last_of(L"/\\");
  const size_t base = (slash == std::wstring::npos) ? 0 : slash + 1;
  size_t dot = path.find_last_of(L'.');
  if (dot == std::wstring::npos || dot < base)
    dot = path.size();
  for (size_t i = base; i < dot && out.size() < 64; ++i) {
    const wchar_t c = path[i];
    out.push_back(c < 128 ? static_cast<char>(c) : '?');
  }
  if (out.empty())
    out = "plugin";
  return out;
}

std::string NarrowPath(const std::wstring &path) {
  std::string out;
  out.reserve(path.size());
  for (wchar_t c : path)
    out.push_back(c < 128 ? static_cast<char>(c) : '?');
  return out;
}

void AppendLine(std::string &dst, const char *s) {
  dst += s;
  dst += "\r\n";
}

void AppendFmt(std::string &dst, const char *fmt, uint64_t a, uint64_t b) {
  char buf[192]{};
  std::snprintf(buf, sizeof(buf), fmt, a, b);
  dst += buf;
  dst += "\r\n";
}

const char *PoolTraceKindName(uint32_t packed) noexcept {
  switch (PoolTraceKindBase(packed)) {
  case static_cast<uint32_t>(PoolTraceKind::Submit):
    return "Submit";
  case static_cast<uint32_t>(PoolTraceKind::Start):
    return "Start";
  case static_cast<uint32_t>(PoolTraceKind::End):
    return "End";
  case static_cast<uint32_t>(PoolTraceKind::Steal):
    return "Steal";
  case static_cast<uint32_t>(PoolTraceKind::Park):
    return "Park";
  case static_cast<uint32_t>(PoolTraceKind::Wake):
    return "Wake";
  case static_cast<uint32_t>(PoolTraceKind::TickBegin):
    return "TickBegin";
  case static_cast<uint32_t>(PoolTraceKind::TickEnd):
    return "TickEnd";
  case static_cast<uint32_t>(PoolTraceKind::Order):
    return "Order";
  case static_cast<uint32_t>(PoolTraceKind::ZoneBegin):
    return "ZoneBegin";
  case static_cast<uint32_t>(PoolTraceKind::ZoneEnd):
    return "ZoneEnd";
  case static_cast<uint32_t>(PoolTraceKind::Governor):
    return "Governor";
  default:
    return "?";
  }
}

// Последние события кольца для owner (newest-first, best-effort: живой
// читатель во время записи — контракт PoolTraceRing это допускает).
void CollectOwnerTrace(uint64_t owner, std::string &dst) {
  if (owner == 0 || !PoolTraceEnabled()) {
    AppendLine(dst, owner == 0 ? "trace: no owner token"
                               : "trace: pool trace disabled");
    return;
  }
  struct Hit {
    uint64_t tsc = 0;
    PoolTraceEvent ev{};
  };
  std::array<Hit, 64> top{};
  size_t n = 0;
  uint64_t min_tsc = 0;
  std::lock_guard<std::mutex> lock(PoolTraceRingsMutex());
  for (PoolTraceRing *ring : PoolTraceRings()) {
    if (!ring)
      continue;
    const uint64_t head = ring->Head();
    const uint64_t scan = head > 8192 ? 8192 : head;
    for (uint64_t i = 0; i < scan; ++i) {
      const uint64_t seq = head - 1 - i;
      const PoolTraceEvent &e = ring->At(seq);
      if (e.owner_token != owner)
        continue;
      if (n < top.size()) {
        top[n++] = {e.tsc, e};
        if (n == top.size()) {
          min_tsc = top[0].tsc;
          for (size_t k = 1; k < n; ++k)
            if (top[k].tsc < min_tsc)
              min_tsc = top[k].tsc;
        }
      } else if (e.tsc > min_tsc) {
        size_t worst = 0;
        for (size_t k = 1; k < n; ++k)
          if (top[k].tsc < top[worst].tsc)
            worst = k;
        top[worst] = {e.tsc, e};
        min_tsc = top[0].tsc;
        for (size_t k = 1; k < n; ++k)
          if (top[k].tsc < min_tsc)
            min_tsc = top[k].tsc;
      }
    }
  }
  // Вставками — событий мало (<=64).
  for (size_t i = 1; i < n; ++i) {
    Hit h = top[i];
    size_t j = i;
    while (j > 0 && top[j - 1].tsc < h.tsc) {
      top[j] = top[j - 1];
      --j;
    }
    top[j] = h;
  }
  char buf[160]{};
  std::snprintf(buf, sizeof(buf), "trace: last %zu events of owner 0x%llX",
                n, static_cast<unsigned long long>(owner));
  AppendLine(dst, buf);
  for (size_t i = 0; i < n; ++i) {
    std::snprintf(
        buf, sizeof(buf), "  tsc=%llu %-9s job=0x%llX worker=0x%X",
        static_cast<unsigned long long>(top[i].tsc),
        PoolTraceKindName(top[i].ev.kind),
        static_cast<unsigned long long>(top[i].ev.job_id),
        static_cast<unsigned>(top[i].ev.worker_or_cpu));
    AppendLine(dst, buf);
  }
}

std::string WideToUtf8(const wchar_t *s) {
  if (!s || !*s)
    return {};
  const int n = WideCharToMultiByte(CP_UTF8, 0, s, -1, nullptr, 0, nullptr,
                                    nullptr);
  if (n <= 1)
    return {};
  std::string out(static_cast<size_t>(n - 1), '\0');
  WideCharToMultiByte(CP_UTF8, 0, s, -1, out.data(), n, nullptr, nullptr);
  return out;
}

// Символизация одного адреса; out пуст, когда символов нет.
void SymbolizeOne(HANDLE proc, DWORD64 base, const void *addr,
                  std::string &out) {
  out.clear();
  const DWORD64 daddr = static_cast<DWORD64>(
      reinterpret_cast<uintptr_t>(addr));
  alignas(SYMBOL_INFOW) uint8_t sym_buf[sizeof(SYMBOL_INFOW) +
                                       256 * sizeof(wchar_t)]{};
  SYMBOL_INFOW *sym = reinterpret_cast<SYMBOL_INFOW *>(sym_buf);
  sym->SizeOfStruct = sizeof(SYMBOL_INFOW);
  sym->MaxNameLen = 255;
  DWORD64 disp = 0;
  std::string fn;
  if (SymFromAddrW(proc, daddr, &disp, sym))
    fn = WideToUtf8(sym->Name);
  IMAGEHLP_LINEW64 line{};
  line.SizeOfStruct = sizeof(line);
  DWORD line_disp = 0;
  std::string file;
  uint32_t lineno = 0;
  if (SymGetLineFromAddrW64(proc, daddr, &line_disp, &line)) {
    file = WideToUtf8(line.FileName);
    lineno = line.LineNumber;
  }
  char buf[512]{};
  if (!fn.empty() && lineno != 0) {
    std::snprintf(buf, sizeof(buf), "%s+0x%llX (%s:%u)", fn.c_str(),
                  static_cast<unsigned long long>(disp), file.c_str(),
                  static_cast<unsigned>(lineno));
  } else if (!fn.empty()) {
    std::snprintf(buf, sizeof(buf), "%s+0x%llX", fn.c_str(),
                  static_cast<unsigned long long>(disp));
  } else {
    std::snprintf(
        buf, sizeof(buf), "<no symbols> module+0x%llX",
        static_cast<unsigned long long>(daddr - base));
  }
  out = buf;
}

void WriteCrashReportFile(CrashReportSnapshot snap) {
  std::string body;
  body.reserve(8192);
  AppendLine(body, "FENTANYL PLUGIN CRASH REPORT (SAM-125)");
  {
    char buf[512]{};
    std::snprintf(buf, sizeof(buf), "plugin: %s",
                  NarrowPath(snap.plugin_path).c_str());
    AppendLine(body, buf);
    std::snprintf(buf, sizeof(buf),
                  "name: %s  generation: %llu  api: 0x%08X pin: 0x%08X",
                  snap.plugin_name.empty() ? "?" : snap.plugin_name.c_str(),
                  static_cast<unsigned long long>(snap.generation),
                  static_cast<unsigned>(snap.api_version),
                  static_cast<unsigned>(snap.api_pin));
    AppendLine(body, buf);
    const uintptr_t base = reinterpret_cast<uintptr_t>(snap.image_base);
    const uintptr_t addr = reinterpret_cast<uintptr_t>(snap.fault_addr);
    std::snprintf(
        buf, sizeof(buf), "tick: %u  code: 0x%08X  fault: 0x%p (module+0x%llX)",
        static_cast<unsigned>(snap.tick), static_cast<unsigned>(snap.code),
        snap.fault_addr,
        static_cast<unsigned long long>(addr >= base ? addr - base : 0));
    AppendLine(body, buf);
  }
  if (snap.has_panic) {
    char buf[512]{};
    std::snprintf(buf, sizeof(buf), "assert: %s at %s:%d",
                  snap.panic_msg.c_str(), snap.panic_file.c_str(),
                  static_cast<int>(snap.panic_line));
    AppendLine(body, buf);
  }

  const HANDLE proc = GetCurrentProcess();
  // Один писатель за раз: DbgHelp-контекст общий на процесс.
  static std::mutex s_sym_mtx;
  std::lock_guard<std::mutex> sym_lock(s_sym_mtx);
  const DWORD64 base =
      static_cast<DWORD64>(reinterpret_cast<uintptr_t>(snap.image_base));
  bool sym_ok = false;
  if (SymInitializeW(proc, nullptr, FALSE)) {
    DWORD64 mod = SymLoadModuleExW(
        proc, nullptr, snap.pdb_path.c_str(), nullptr, base,
        static_cast<DWORD>(snap.image_size), nullptr, 0);
    if (mod == 0) {
      // Без PDB (или чужой PDB): пробуем хотя бы по образу — безымянно.
      mod = SymLoadModuleExW(proc, nullptr, nullptr, nullptr, base,
                             static_cast<DWORD>(snap.image_size), nullptr, 0);
    }
    sym_ok = (mod != 0);
    char buf[384]{};
    std::snprintf(buf, sizeof(buf), "pdb: %s (%s)",
                  NarrowPath(snap.pdb_path).c_str(),
                  sym_ok ? "loaded" : "missing, addresses only");
    AppendLine(body, buf);
    {
      std::string sym;
      SymbolizeOne(proc, base, snap.fault_addr, sym);
      body += "symbol: ";
      body += sym;
      body += "\r\n";
    }
    body += "stack (in-plugin frames, newest first):\r\n";
    size_t shown = 0;
    for (void *pc : snap.stack) {
      const uintptr_t a = reinterpret_cast<uintptr_t>(pc);
      const uintptr_t b = reinterpret_cast<uintptr_t>(snap.image_base);
      if (a < b || a >= b + snap.image_size)
        continue;
      std::string sym;
      SymbolizeOne(proc, base, pc, sym);
      char fbuf[640]{};
      std::snprintf(fbuf, sizeof(fbuf), "  #%zu 0x%p %s",
                    shown, pc, sym.c_str());
      AppendLine(body, fbuf);
      ++shown;
    }
    if (shown == 0)
      AppendLine(body, "  <no in-plugin frames captured>");
    SymCleanup(proc);
  } else {
    char buf[384]{};
    std::snprintf(buf, sizeof(buf), "pdb: %s (SymInitialize failed)",
                  NarrowPath(snap.pdb_path).c_str());
    AppendLine(body, buf);
    AppendFmt(body, "  fault module+0x%llX (no symbol engine)",
              static_cast<uint64_t>(reinterpret_cast<uintptr_t>(
                                        snap.fault_addr) -
                                    reinterpret_cast<uintptr_t>(
                                        snap.image_base)),
              0);
  }

  CollectOwnerTrace(snap.owner_token, body);

  const std::wstring dir = host_impl::StorageRootDir();
  std::error_code ec;
  std::filesystem::create_directories(dir, ec);
  char name[160]{};
  std::snprintf(name, sizeof(name), "crash_%s_tick%u_0x%08X.log",
                NarrowStem(snap.plugin_path).c_str(),
                static_cast<unsigned>(snap.tick),
                static_cast<unsigned>(snap.code));
  wchar_t wname[160]{};
  MultiByteToWideChar(CP_UTF8, 0, name, -1, wname, 160);
  const std::wstring path = dir.empty() ? std::wstring(wname)
                                        : dir + L"\\" + wname;
  HANDLE h = CreateFileW(path.c_str(), GENERIC_WRITE, FILE_SHARE_READ, nullptr,
                         CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h != INVALID_HANDLE_VALUE) {
    DWORD written = 0;
    WriteFile(h, body.data(), static_cast<DWORD>(body.size()), &written,
              nullptr);
    CloseHandle(h);
    GetModuleManager().SetFaultReport(snap.module_id, NarrowPath(path));
    char toast[192]{};
    std::snprintf(toast, sizeof(toast), "Crash report: %s", name);
    ImGui_Notify(3, toast);
  } else {
    ImGui_Notify(3, "Crash report write failed");
  }
}

} // namespace

void SetLastSehFault(uint32_t code, const void *addr) noexcept {
  tl_fault_code = code;
  tl_fault_addr = addr;
  tl_fault_pending = true;
}

bool TakeLastSehFault(uint32_t *out_code, const void **out_addr) noexcept {
  if (!tl_fault_pending)
    return false;
  tl_fault_pending = false;
  if (out_code)
    *out_code = tl_fault_code;
  if (out_addr)
    *out_addr = tl_fault_addr;
  return true;
}

size_t TakeLastSehStack(void **out, size_t cap) noexcept {
  const size_t n =
      tl_fault_stack_n < cap ? tl_fault_stack_n : cap;
  for (size_t i = 0; i < n; ++i)
    out[i] = tl_fault_stack[i];
  tl_fault_stack_n = 0;
  return n;
}

void SetLastPanic(const char *msg, const char *file,
                  int32_t line) noexcept {
  tl_panic_msg = msg;
  tl_panic_file = file;
  tl_panic_line = line;
  tl_panic_pending = true;
}

bool TakeLastPanic(const char **out_msg, const char **out_file,
                   int32_t *out_line) noexcept {
  if (!tl_panic_pending)
    return false;
  tl_panic_pending = false;
  if (out_msg)
    *out_msg = tl_panic_msg;
  if (out_file)
    *out_file = tl_panic_file;
  if (out_line)
    *out_line = tl_panic_line;
  return true;
}

uint32_t RecordSehFault(uint32_t code, EXCEPTION_POINTERS *p) noexcept {
  SetLastSehFault(code, SehFaultAddress(p));
  tl_fault_stack_n = CaptureStackBackTrace(
      1, static_cast<DWORD>(tl_fault_stack.size()), tl_fault_stack.data(),
      nullptr);
  return EXCEPTION_EXECUTE_HANDLER;
}

uint32_t CurrentTickCount() noexcept { return g_Runtime.tick_count; }

std::wstring PdbPathForObj(const std::wstring &obj_path) {
  std::filesystem::path p(obj_path);
  p.replace_extension(L".pdb");
  return p.wstring();
}

bool HostOnPluginFault(const CoffEnvironment *env, uint32_t code,
                       const void *fault_addr,
                       bool hold_till_update) noexcept {
  if (!env)
    return false;
  CrashReportSnapshot snap{};
  if (!GetModuleManager().MarkFaultedByEnv(env, code, fault_addr, &snap,
                                           hold_till_update))
    return false; // чужой env или уже Faulted: containment уже применён
  {
    // Тот же поток, флаги ещё висят: стек крэша и последний FN_ASSERT.
    void *addrs[64]{};
    const size_t n = TakeLastSehStack(addrs, 64);
    snap.stack.assign(addrs, addrs + n);
    const char *msg = nullptr;
    const char *file = nullptr;
    int32_t line = 0;
    if (TakeLastPanic(&msg, &file, &line)) {
      snap.has_panic = true;
      if (msg)
        snap.panic_msg = msg;
      if (file)
        snap.panic_file = file;
      snap.panic_line = line;
    }
  }
  {
    dota::FlightRecordEntry rec{};
    rec.tick = snap.tick;
    rec.game_time = g_Runtime.game_time;
    rec.category = 3; // Anomaly
    rec.tag_hash = code;
    // RecordInternalLocked — locked-форма: зовём строго под g_Ind.mtx.
    std::lock_guard<std::mutex> lock(g_Ind.mtx);
    RecordInternalLocked(rec);
  }
  {
    // SAM-191: short user text by recovery profile (recovery.md); the full
    // report is the crash-report file (path in the plugin status).
    char toast[192]{};
    std::snprintf(toast, sizeof(toast), "Plugin %s: %s (0x%08X)",
                  NarrowStem(snap.plugin_path).c_str(),
                  RecoveryPolicy::UserText(snap.recovery_action),
                  static_cast<unsigned>(code));
    ImGui_Notify(3, toast);
  }
  RequestCrashReport(std::move(snap));
  return true;
}

void RequestCrashReport(CrashReportSnapshot snap) {
  std::thread([s = std::move(snap)]() mutable {
    WriteCrashReportFile(std::move(s));
  }).detach();
}

} // namespace host
