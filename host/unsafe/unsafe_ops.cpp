// SAM-206: реализация вербов dota::raw (kCapRaw), только хост.
//
// Собирается как отдельная библиотека с /std:c++latest (safetyhook и libhat
// требуют std::expected), см. host/BUCK :host_unsafe. Типы safetyhook/libhat/
// PolyHook не выходят за пределы этого файла (host/include/unsafe_ops.hpp).
// Разделение обязанностей: safetyhook — inline-детуры, PolyHook — VMT-хуки
// (VmtHook_Install/Remove).
//
// Инварианты:
//  * любая ошибка — это UnsafeFault, не краш и не исключение (noexcept);
//  * SEH-острова содержат только POD-локали (ограничение __try под /EHsc);
//  * сигнатура ищется exactly-once, иначе Ambiguous (как у хоста для
//    patterns.json); «нашлось N раз» возвращается в UnsafePatternResult;
//  * каждый вызов оставляет запись в реестре причин (Ledger) и строку
//    в OutputDebugString при первом появлении (владелец, глагол, причина).

#include "unsafe_ops.hpp"

#include <libhat/scanner.hpp>
#include <libhat/signature.hpp>
#include <polyhook2/Virtuals/VTableSwapHook.hpp>
#include <safetyhook/inline_hook.hpp>

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <memory>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

#include <psapi.h>

namespace host::unsafe_ops {
namespace {

using dota::UnsafeFault;
using dota::UnsafeFaultKind;
using dota::UnsafeVerb;

// ---------------------------------------------------------------------------
// Хеш (FNV-1a 32) = dota::Hash из dota/types.hpp; продублирован, чтобы не
// тянуть весь SDK в C++23-единицу. Совпадение проверяется в тестах.
// ---------------------------------------------------------------------------
constexpr uint32_t Fnv1a(std::string_view s) noexcept {
  uint32_t h = 2166136261u;
  for (char c : s) {
    h ^= static_cast<uint8_t>(c);
    h *= 16777619u;
  }
  return h;
}

void SetFault(UnsafeFault *f, UnsafeFaultKind kind, uint64_t addr,
              uint32_t code = 0) noexcept {
  if (!f)
    return;
  f->kind = kind;
  f->addr = addr;
  f->code = code;
}

void ClearFault(UnsafeFault *f) noexcept {
  if (f)
    *f = UnsafeFault{};
}

// ---------------------------------------------------------------------------
// Реестр причин (Ledger).
// ---------------------------------------------------------------------------
struct LedgerKey {
  uint64_t owner;
  uint32_t reason_hash;
  uint8_t verb;
  bool operator==(const LedgerKey &o) const noexcept {
    return owner == o.owner && reason_hash == o.reason_hash && verb == o.verb;
  }
};
struct LedgerKeyHash {
  size_t operator()(const LedgerKey &k) const noexcept {
    uint64_t h = k.owner * 0x9E3779B97F4A7C15ull;
    h ^= (static_cast<uint64_t>(k.reason_hash) << 8) | k.verb;
    h *= 0xC2B2AE3D27D4EB4Full;
    return static_cast<size_t>(h ^ (h >> 29));
  }
};

constexpr size_t kLedgerCap = 512;

std::mutex g_ledger_mtx;
std::unordered_map<LedgerKey, size_t, LedgerKeyHash> g_ledger_index;
std::vector<dota::UnsafeLedgerEntry> g_ledger;

const char *VerbName(UnsafeVerb v) noexcept {
  switch (v) {
  case UnsafeVerb::Read: return "read";
  case UnsafeVerb::Write: return "write";
  case UnsafeVerb::Call: return "call";
  case UnsafeVerb::Pattern: return "pattern";
  case UnsafeVerb::Module: return "module";
  case UnsafeVerb::Detour: return "detour";
  case UnsafeVerb::VmtHook: return "vmt";
  }
  return "?";
}

void Note(uint64_t owner, UnsafeVerb verb, uint64_t addr,
          std::string_view reason, bool ok) noexcept {
  if (reason.empty())
    reason = "(no reason given)";
  const LedgerKey key{owner, Fnv1a(reason), static_cast<uint8_t>(verb)};
  bool first = false;
  {
    std::lock_guard<std::mutex> lock(g_ledger_mtx);
    auto it = g_ledger_index.find(key);
    size_t idx;
    if (it == g_ledger_index.end()) {
      if (g_ledger.size() >= kLedgerCap) {
        // Переполнение: учитываем в последней записи, новые причины не
        // растят таблицу (защита хоста от плагина в цикле генерации причин).
        idx = g_ledger.size() - 1;
      } else {
        dota::UnsafeLedgerEntry e{};
        const size_t n = std::min(reason.size(), sizeof(e.reason) - 1);
        std::memcpy(e.reason, reason.data(), n);
        e.module_id = owner;
        e.verb = verb;
        g_ledger.push_back(e);
        idx = g_ledger.size() - 1;
        g_ledger_index.emplace(key, idx);
        first = true;
      }
    } else {
      idx = it->second;
    }
    auto &e = g_ledger[idx];
    e.addr = addr;
    ++e.hits;
    if (!ok)
      ++e.faults;
  }
  if (first) {
    char line[256]{};
    std::snprintf(line, sizeof(line),
                  "[Fentanyl][raw] module=%016llx verb=%s reason=\"%.*s\"\n",
                  static_cast<unsigned long long>(owner), VerbName(verb),
                  static_cast<int>(std::min<size_t>(reason.size(), 120)),
                  reason.data());
    OutputDebugStringA(line);
  }
}

// ---------------------------------------------------------------------------
// SEH-острова. Только POD-локали.
// ---------------------------------------------------------------------------
struct SehInfo {
  uint32_t code = 0;
  uint64_t addr = 0;
};

int SehFilter(EXCEPTION_POINTERS *ep, SehInfo *out) noexcept {
  const auto code = ep->ExceptionRecord->ExceptionCode;
  // Отладочные исключения не наши: пусть дойдут до отладчика.
  if (code == EXCEPTION_BREAKPOINT || code == EXCEPTION_SINGLE_STEP)
    return EXCEPTION_CONTINUE_SEARCH;
  out->code = static_cast<uint32_t>(code);
  out->addr = (code == EXCEPTION_ACCESS_VIOLATION ||
               code == EXCEPTION_IN_PAGE_ERROR) &&
                      ep->ExceptionRecord->NumberParameters >= 2
                  ? static_cast<uint64_t>(ep->ExceptionRecord->ExceptionInformation[1])
                  : reinterpret_cast<uint64_t>(ep->ExceptionRecord->ExceptionAddress);
  return EXCEPTION_EXECUTE_HANDLER;
}

UnsafeFaultKind KindOf(uint32_t code) noexcept {
  switch (code) {
  case EXCEPTION_ACCESS_VIOLATION:
  case EXCEPTION_IN_PAGE_ERROR:
    return UnsafeFaultKind::Access;
  case EXCEPTION_GUARD_PAGE:
  case EXCEPTION_STACK_OVERFLOW:
    return UnsafeFaultKind::Guard;
  case EXCEPTION_DATATYPE_MISALIGNMENT:
    return UnsafeFaultKind::Misaligned;
  case EXCEPTION_ILLEGAL_INSTRUCTION:
  case EXCEPTION_PRIV_INSTRUCTION:
    return UnsafeFaultKind::Illegal;
  case EXCEPTION_INT_DIVIDE_BY_ZERO:
  case EXCEPTION_INT_OVERFLOW:
  case EXCEPTION_FLT_DIVIDE_BY_ZERO:
  case EXCEPTION_FLT_INVALID_OPERATION:
  case EXCEPTION_FLT_OVERFLOW:
    return UnsafeFaultKind::Arith;
  default:
    return UnsafeFaultKind::Other;
  }
}

bool CopyIsland(void *dst, const void *src, size_t n, SehInfo *info) noexcept {
  __try {
    std::memcpy(dst, src, n);
    return true;
  } __except (SehFilter(GetExceptionInformation(), info)) {
    return false;
  }
}

bool CallIsland(void (*thunk)(void *), void *ctx, SehInfo *info) noexcept {
  __try {
    thunk(ctx);
    return true;
  } __except (SehFilter(GetExceptionInformation(), info)) {
    return false;
  }
}

struct ScanOut {
  const std::byte *hit = nullptr;
};

bool ScanIsland(const std::byte *begin, const std::byte *end,
                const hat::signature_view *sig, ScanOut *out,
                SehInfo *info) noexcept {
  __try {
    const auto found = hat::find_pattern(begin, end, *sig);
    out->hit = found.has_result() ? found.get() : nullptr;
    return true;
  } __except (SehFilter(GetExceptionInformation(), info)) {
    return false;
  }
}

// ---------------------------------------------------------------------------
// Проверка страниц перед обращением (не заменяет SEH: гонки возможны).
// ---------------------------------------------------------------------------
bool IsReadableProt(DWORD p) noexcept {
  if (p & (PAGE_GUARD | PAGE_NOACCESS))
    return false;
  constexpr DWORD kReadable = PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY |
                              PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE |
                              PAGE_EXECUTE_WRITECOPY;
  return (p & kReadable) != 0;
}

bool IsWritableProt(DWORD p) noexcept {
  if (p & (PAGE_GUARD | PAGE_NOACCESS))
    return false;
  constexpr DWORD kWritable = PAGE_READWRITE | PAGE_WRITECOPY |
                              PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
  return (p & kWritable) != 0;
}

bool IsExecProt(DWORD p) noexcept {
  if (p & (PAGE_GUARD | PAGE_NOACCESS))
    return false;
  constexpr DWORD kExec = PAGE_EXECUTE | PAGE_EXECUTE_READ |
                          PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY;
  return (p & kExec) != 0;
}

// Диапазон целиком закоммичен и удовлетворяет предикату. addr_bad получает
// первый плохой адрес.
template <typename Pred>
bool RangeOk(uint64_t addr, size_t n, Pred pred, uint64_t *addr_bad) noexcept {
  uint64_t cur = addr;
  const uint64_t end = addr + n;
  if (end < addr) {
    *addr_bad = addr;
    return false;
  }
  while (cur < end) {
    MEMORY_BASIC_INFORMATION mbi{};
    if (VirtualQuery(reinterpret_cast<LPCVOID>(cur), &mbi, sizeof(mbi)) == 0 ||
        mbi.State != MEM_COMMIT || !pred(mbi.Protect)) {
      *addr_bad = cur;
      return false;
    }
    const uint64_t region_end =
        reinterpret_cast<uint64_t>(mbi.BaseAddress) + mbi.RegionSize;
    if (region_end <= cur) {
      *addr_bad = cur;
      return false;
    }
    cur = region_end;
  }
  return true;
}

// ---------------------------------------------------------------------------
// Модули по хешу имени (нижний регистр, как dota::Hash("client.dll")).
// ---------------------------------------------------------------------------
struct ModuleRef {
  uint64_t base = 0;
  uint32_t size = 0;
};

bool FindModule(uint32_t module_hash, ModuleRef *out) noexcept {
  HMODULE mods[1024];
  DWORD needed = 0;
  if (!EnumProcessModules(GetCurrentProcess(), mods, sizeof(mods), &needed))
    return false;
  const size_t count = std::min<size_t>(needed / sizeof(HMODULE), 1024);
  for (size_t i = 0; i < count; ++i) {
    wchar_t wname[MAX_PATH]{};
    if (GetModuleFileNameW(mods[i], wname, MAX_PATH) == 0)
      continue;
    const wchar_t *base_name = wname;
    for (const wchar_t *p = wname; *p; ++p)
      if (*p == L'\\' || *p == L'/')
        base_name = p + 1;
    char name[MAX_PATH]{};
    size_t n = 0;
    for (; base_name[n] && n + 1 < sizeof(name); ++n) {
      wchar_t c = base_name[n];
      if (c > 0x7f) {
        n = 0;
        break;
      }
      if (c >= L'A' && c <= L'Z')
        c = static_cast<wchar_t>(c - L'A' + L'a');
      name[n] = static_cast<char>(c);
    }
    if (n == 0 || Fnv1a(std::string_view(name, n)) != module_hash)
      continue;
    MODULEINFO mi{};
    if (!GetModuleInformation(GetCurrentProcess(), mods[i], &mi, sizeof(mi)))
      continue;
    out->base = reinterpret_cast<uint64_t>(mi.lpBaseOfDll);
    out->size = mi.SizeOfImage;
    return true;
  }
  return false;
}

struct SectionRange {
  const std::byte *begin = nullptr;
  const std::byte *end = nullptr;
};

// Заголовки модуля читаются под SEH (модуль мог выгрузиться).
bool ReadHeaders(const ModuleRef &m, IMAGE_NT_HEADERS64 *nt,
                 std::vector<IMAGE_SECTION_HEADER> *secs) noexcept {
  IMAGE_DOS_HEADER dos{};
  SehInfo info;
  if (!CopyIsland(&dos, reinterpret_cast<const void *>(m.base), sizeof(dos),
                  &info) ||
      dos.e_magic != IMAGE_DOS_SIGNATURE || dos.e_lfanew <= 0 ||
      dos.e_lfanew > 0x1000)
    return false;
  if (!CopyIsland(nt, reinterpret_cast<const void *>(m.base + dos.e_lfanew),
                  sizeof(*nt), &info) ||
      nt->Signature != IMAGE_NT_SIGNATURE)
    return false;
  const uint32_t count = nt->FileHeader.NumberOfSections;
  if (count == 0 || count > 96)
    return false;
  secs->resize(count);
  const uint64_t first = m.base + dos.e_lfanew + sizeof(DWORD) +
                         sizeof(IMAGE_FILE_HEADER) +
                         nt->FileHeader.SizeOfOptionalHeader;
  return CopyIsland(secs->data(), reinterpret_cast<const void *>(first),
                    count * sizeof(IMAGE_SECTION_HEADER), &info);
}

// ---------------------------------------------------------------------------
// Кэш сигнатур: (модуль, хеш сигнатуры, флаги) -> адрес; сбрасывается, если
// база модуля поменялась.
// ---------------------------------------------------------------------------
struct PatKey {
  uint32_t module;
  uint32_t sig;
  uint32_t flags;
  bool operator==(const PatKey &o) const noexcept {
    return module == o.module && sig == o.sig && flags == o.flags;
  }
};
struct PatKeyHash {
  size_t operator()(const PatKey &k) const noexcept {
    return (static_cast<size_t>(k.module) * 1000003u) ^
           (static_cast<size_t>(k.sig) * 16777619u) ^ k.flags;
  }
};
struct PatVal {
  uint64_t base;
  uint64_t addr;
  uint32_t matches;
};
std::mutex g_pat_mtx;
std::unordered_map<PatKey, PatVal, PatKeyHash> g_pat_cache;

// ---------------------------------------------------------------------------
// Хуки.
// ---------------------------------------------------------------------------
struct HookEntry {
  uint64_t owner = 0;
  bool is_vmt = false;
  safetyhook::InlineHook inline_hook;
  // vmt_orig объявлена раньше vmt: VTableSwapHook::~VTableSwapHook читает
  // карту оригиналов при unHook().
  PLH::VFuncMap vmt_orig;
  std::unique_ptr<PLH::VTableSwapHook> vmt;
};
std::mutex g_hook_mtx;
std::unordered_map<uint64_t, std::unique_ptr<HookEntry>> g_hooks;
uint64_t g_next_hook_id = 1;

// PolyHook считает vfunc-слоты до первого невалидного указателя и не
// поддерживает > 500 слотов (countVFuncs). Слоты за этим пределом отдаём как
// HookFailed до вызова PolyHook (иначе его assert/чтение за границей vtable).
constexpr uint32_t kMaxVmtSlot = 501;
constexpr uint32_t kPolyHookVmtScanLimit = 501;

// Зеркало PLH::VTableSwapHook::countVFuncs() под SEH: иначе кривая vtable
// роняет процесс (AV/assert) вместо UnsafeFault. Возвращает число слотов
// (0..501); mem_ok=false и bad_addr при недоступной памяти/странице.
uint32_t CountVmtSlots(uint64_t vtable, uint64_t *bad_addr, bool *mem_ok) noexcept {
  *mem_ok = true;
  for (uint32_t i = 0; i <= kPolyHookVmtScanLimit; ++i) {
    const uint64_t addr = vtable + static_cast<uint64_t>(i) * sizeof(void *);
    if (!RangeOk(addr, sizeof(void *), IsReadableProt, bad_addr)) {
      *mem_ok = false;
      return 0;
    }
    uint64_t entry = 0;
    SehInfo info;
    if (!CopyIsland(&entry, reinterpret_cast<const void *>(addr), sizeof(entry),
                    &info)) {
      *bad_addr = info.addr;
      *mem_ok = false;
      return 0;
    }
    if (!PLH::IsValidPtr(reinterpret_cast<void *>(entry)) ||
        i == kPolyHookVmtScanLimit)
      return i;
  }
  return kPolyHookVmtScanLimit;
}

bool ValidScanSig(const hat::signature &sig) noexcept {
  // Хотя бы один конкретный байт: сплошная маска не якорь.
  for (const auto &e : sig)
    if (e.any())
      return true;
  return false;
}

} // namespace

// ---------------------------------------------------------------------------
// Публичный интерфейс.
// ---------------------------------------------------------------------------

bool ReadGuarded(uint64_t owner, uint64_t addr, void *out, size_t n,
                 std::string_view reason, UnsafeFault *fault) noexcept {
  ClearFault(fault);
  bool ok = false;
  if (!addr || !out || n == 0 || n > dota::kUnsafeMaxCopy) {
    SetFault(fault, UnsafeFaultKind::BadArgs, addr);
  } else {
    uint64_t bad = 0;
    if (!RangeOk(addr, n, IsReadableProt, &bad)) {
      SetFault(fault, UnsafeFaultKind::Access, bad);
    } else {
      SehInfo info;
      if (CopyIsland(out, reinterpret_cast<const void *>(addr), n, &info)) {
        ok = true;
      } else {
        SetFault(fault, KindOf(info.code), info.addr, info.code);
      }
    }
  }
  Note(owner, UnsafeVerb::Read, addr, reason, ok);
  return ok;
}

bool WriteGuarded(uint64_t owner, uint64_t addr, const void *in, size_t n,
                  std::string_view reason, UnsafeFault *fault) noexcept {
  ClearFault(fault);
  bool ok = false;
  if (!addr || !in || n == 0 || n > dota::kUnsafeMaxCopy) {
    SetFault(fault, UnsafeFaultKind::BadArgs, addr);
  } else {
    uint64_t bad = 0;
    if (!RangeOk(addr, n, IsWritableProt, &bad)) {
      // Код/RO-страницы не патчатся молча: для этого есть Detour/VmtHook.
      SetFault(fault, UnsafeFaultKind::Access, bad);
    } else {
      SehInfo info;
      if (CopyIsland(reinterpret_cast<void *>(addr), in, n, &info)) {
        ok = true;
      } else {
        SetFault(fault, KindOf(info.code), info.addr, info.code);
      }
    }
  }
  Note(owner, UnsafeVerb::Write, addr, reason, ok);
  return ok;
}

bool Guard(uint64_t owner, void (*thunk)(void *), void *ctx, uint64_t addr_hint,
           std::string_view reason, UnsafeFault *fault) noexcept {
  ClearFault(fault);
  bool ok = false;
  if (!thunk) {
    SetFault(fault, UnsafeFaultKind::BadArgs, addr_hint);
  } else {
    SehInfo info;
    if (CallIsland(thunk, ctx, &info)) {
      ok = true;
    } else {
      SetFault(fault, KindOf(info.code), info.addr, info.code);
    }
  }
  Note(owner, UnsafeVerb::Call, addr_hint, reason, ok);
  return ok;
}

bool ResolvePattern(uint64_t owner, uint32_t module_hash,
                    std::string_view signature, uint32_t flags,
                    std::string_view reason, dota::UnsafePatternResult *out,
                    UnsafeFault *fault) noexcept {
  ClearFault(fault);
  dota::UnsafePatternResult res{};
  bool ok = false;
  do {
    if (signature.empty() || signature.size() > 512) {
      SetFault(fault, UnsafeFaultKind::BadArgs, 0);
      break;
    }
    ModuleRef mod;
    if (!FindModule(module_hash, &mod)) {
      SetFault(fault, UnsafeFaultKind::NotFound, 0);
      break;
    }
    const PatKey ck{module_hash, Fnv1a(signature), flags};
    if (!(flags & dota::kPatNoCache)) {
      std::lock_guard<std::mutex> lock(g_pat_mtx);
      auto it = g_pat_cache.find(ck);
      if (it != g_pat_cache.end() && it->second.base == mod.base) {
        res.addr = it->second.addr;
        res.module_base = mod.base;
        res.rva = static_cast<uint32_t>(res.addr - mod.base);
        res.matches = it->second.matches;
        res.cached = 1;
        ok = res.matches == 1 || (flags & dota::kPatFirstMatch) != 0;
        if (!ok)
          SetFault(fault, UnsafeFaultKind::Ambiguous, 0);
        break;
      }
    }
    // libhat принимает string_view-совместимый ввод; NUL-terminated копия.
    std::string sig_text(signature);
    const auto parsed = hat::parse_signature(sig_text);
    if (!parsed.has_value() || parsed.value().empty() ||
        !ValidScanSig(parsed.value())) {
      SetFault(fault, UnsafeFaultKind::BadArgs, 0);
      break;
    }
    const hat::signature_view view{parsed.value().data(),
                                   parsed.value().size()};
    IMAGE_NT_HEADERS64 nt{};
    std::vector<IMAGE_SECTION_HEADER> secs;
    if (!ReadHeaders(mod, &nt, &secs)) {
      SetFault(fault, UnsafeFaultKind::NotFound, mod.base);
      break;
    }
    uint32_t matches = 0;
    const std::byte *first_hit = nullptr;
    for (const auto &sh : secs) {
      const bool exec = (sh.Characteristics & IMAGE_SCN_MEM_EXECUTE) != 0;
      const bool readable = (sh.Characteristics & IMAGE_SCN_MEM_READ) != 0;
      const bool discard = (sh.Characteristics & IMAGE_SCN_MEM_DISCARDABLE) != 0;
      if (!readable || discard || sh.Misc.VirtualSize == 0)
        continue;
      if ((flags & dota::kPatExecOnly) && !exec)
        continue;
      const auto *b =
          reinterpret_cast<const std::byte *>(mod.base + sh.VirtualAddress);
      const auto *e = b + sh.Misc.VirtualSize;
      const std::byte *cur = b;
      while (cur < e && matches < 2) {
        ScanOut so;
        SehInfo info;
        if (!ScanIsland(cur, e, &view, &so, &info)) {
          // Секция частично недоступна: пропускаем остаток, но не падаем.
          break;
        }
        if (!so.hit)
          break;
        if (!first_hit)
          first_hit = so.hit;
        ++matches;
        cur = so.hit + 1;
      }
      if (matches >= 2)
        break;
    }
    res.matches = matches;
    res.module_base = mod.base;
    if (first_hit) {
      res.addr = reinterpret_cast<uint64_t>(first_hit);
      res.rva = static_cast<uint32_t>(res.addr - mod.base);
    }
    {
      std::lock_guard<std::mutex> lock(g_pat_mtx);
      if (g_pat_cache.size() > 4096)
        g_pat_cache.clear();
      g_pat_cache[ck] = PatVal{mod.base, res.addr, matches};
    }
    if (matches == 0) {
      SetFault(fault, UnsafeFaultKind::NotFound, 0);
    } else if (matches > 1 && !(flags & dota::kPatFirstMatch)) {
      SetFault(fault, UnsafeFaultKind::Ambiguous, res.addr);
    } else {
      ok = true;
    }
  } while (false);
  if (out)
    *out = res;
  Note(owner, UnsafeVerb::Pattern, res.addr, reason, ok);
  return ok;
}

bool ModuleInfo(uint64_t owner, uint32_t module_hash,
                std::string_view reason, dota::UnsafeModuleInfo *out) noexcept {
  bool ok = false;
  uint64_t addr = 0;
  if (out) {
    *out = dota::UnsafeModuleInfo{};
    ModuleRef mod;
    if (FindModule(module_hash, &mod)) {
      addr = mod.base;
      out->base = mod.base;
      out->size = mod.size;
      IMAGE_NT_HEADERS64 nt{};
      std::vector<IMAGE_SECTION_HEADER> secs;
      if (ReadHeaders(mod, &nt, &secs)) {
        out->section_count = static_cast<uint32_t>(secs.size());
        const size_t n = std::min(secs.size(), dota::kUnsafeMaxSections);
        for (size_t i = 0; i < n; ++i) {
          std::memcpy(out->sections[i].name, secs[i].Name, 8);
          out->sections[i].rva = secs[i].VirtualAddress;
          out->sections[i].size = secs[i].Misc.VirtualSize;
          out->sections[i].characteristics = secs[i].Characteristics;
        }
      }
      ok = true;
    }
  }
  Note(owner, UnsafeVerb::Module, addr, reason, ok);
  return ok;
}

uint64_t InstallDetour(uint64_t owner, uint64_t target, void *destination,
                       void **out_original, std::string_view reason,
                       UnsafeFault *fault) noexcept {
  ClearFault(fault);
  uint64_t id = 0;
  if (out_original)
    *out_original = nullptr;
  uint64_t bad = 0;
  if (!target || !destination || !out_original) {
    SetFault(fault, UnsafeFaultKind::BadArgs, target);
  } else if (!RangeOk(target, 16, IsExecProt, &bad)) {
    SetFault(fault, UnsafeFaultKind::Access, bad);
  } else {
    auto created = safetyhook::InlineHook::create(
        reinterpret_cast<void *>(target), destination);
    if (!created) {
      SetFault(fault, UnsafeFaultKind::HookFailed, target,
               static_cast<uint32_t>(created.error().type));
    } else {
      auto entry = std::make_unique<HookEntry>();
      entry->owner = owner;
      entry->inline_hook = std::move(*created);
      *out_original = entry->inline_hook.original<void *>();
      std::lock_guard<std::mutex> lock(g_hook_mtx);
      id = g_next_hook_id++;
      g_hooks.emplace(id, std::move(entry));
    }
  }
  Note(owner, UnsafeVerb::Detour, target, reason, id != 0);
  return id;
}

uint64_t InstallVmtHook(uint64_t owner, uint64_t object, uint32_t slot,
                        void *destination, void **out_original,
                        std::string_view reason, UnsafeFault *fault) noexcept {
  ClearFault(fault);
  uint64_t id = 0;
  if (out_original)
    *out_original = nullptr;
  uint64_t bad = 0;
  uint64_t vtable = 0;
  if (!object || !destination || !out_original || slot >= kMaxVmtSlot) {
    SetFault(fault, UnsafeFaultKind::BadArgs, object);
  } else if (!RangeOk(object, sizeof(void *), IsReadableProt, &bad)) {
    SetFault(fault, UnsafeFaultKind::Access, bad);
  } else {
    SehInfo info;
    if (!CopyIsland(&vtable, reinterpret_cast<const void *>(object),
                    sizeof(vtable), &info) ||
        !vtable ||
        !RangeOk(vtable + static_cast<uint64_t>(slot) * sizeof(void *),
                 sizeof(void *), IsReadableProt, &bad)) {
      SetFault(fault, UnsafeFaultKind::Access, vtable ? bad : object);
    } else {
      uint64_t bad_slot = 0;
      bool mem_ok = true;
      const uint32_t vmt_count = CountVmtSlots(vtable, &bad_slot, &mem_ok);
      if (!mem_ok) {
        SetFault(fault, UnsafeFaultKind::Access, bad_slot);
      } else if (vmt_count == 0 || slot >= vmt_count) {
        SetFault(fault, UnsafeFaultKind::HookFailed, object);
      } else {
        auto entry = std::make_unique<HookEntry>();
        entry->owner = owner;
        entry->is_vmt = true;
        PLH::VFuncMap redirect;
        redirect[static_cast<uint16_t>(slot)] =
            reinterpret_cast<uint64_t>(destination);
        // RTTI-префикс (MSVC: 1 указатель перед vtable[0]) копируем, только
        // если он читаем; иначе vtable без префикса (VTableRTTIMode::None).
        uint64_t prefix_bad = 0;
        const bool has_prefix =
            vtable > sizeof(void *) &&
            RangeOk(vtable - sizeof(void *), sizeof(void *), IsReadableProt,
                    &prefix_bad);
        entry->vmt = std::make_unique<PLH::VTableSwapHook>(
            static_cast<uint64_t>(object), redirect, &entry->vmt_orig,
            has_prefix ? PLH::VTableRTTIMode::Default
                       : PLH::VTableRTTIMode::None);
        if (!entry->vmt->hook()) {
          SetFault(fault, UnsafeFaultKind::HookFailed, object);
        } else {
          auto it = entry->vmt_orig.find(static_cast<uint16_t>(slot));
          if (it == entry->vmt_orig.end()) {
            SetFault(fault, UnsafeFaultKind::HookFailed, object);
          } else {
            *out_original = reinterpret_cast<void *>(it->second);
            std::lock_guard<std::mutex> lock(g_hook_mtx);
            id = g_next_hook_id++;
            g_hooks.emplace(id, std::move(entry));
          }
        }
      }
    }
  }
  Note(owner, UnsafeVerb::VmtHook, object, reason, id != 0);
  return id;
}

bool RemoveHook(uint64_t id) noexcept {
  std::unique_ptr<HookEntry> entry;
  {
    std::lock_guard<std::mutex> lock(g_hook_mtx);
    auto it = g_hooks.find(id);
    if (it == g_hooks.end())
      return false;
    entry = std::move(it->second);
    g_hooks.erase(it);
  }
  // Деструктор снимает патч (вне мьютекса: safetyhook замораживает потоки,
  // PolyHook возвращает защиту страницы объекта через MemoryProtector).
  entry.reset();
  return true;
}

size_t LedgerCount() noexcept {
  std::lock_guard<std::mutex> lock(g_ledger_mtx);
  return g_ledger.size();
}

bool LedgerAt(size_t index, dota::UnsafeLedgerEntry *out) noexcept {
  if (!out)
    return false;
  std::lock_guard<std::mutex> lock(g_ledger_mtx);
  if (index >= g_ledger.size())
    return false;
  *out = g_ledger[index];
  return true;
}

size_t LiveHookCount(uint64_t owner) noexcept {
  std::lock_guard<std::mutex> lock(g_hook_mtx);
  if (owner == 0)
    return g_hooks.size();
  size_t n = 0;
  for (const auto &[id, e] : g_hooks)
    if (e->owner == owner)
      ++n;
  return n;
}

} // namespace host::unsafe_ops

namespace host {
void UnsafeRemoveHooks(const std::vector<uint64_t> &ids) noexcept {
  for (uint64_t id : ids)
    unsafe_ops::RemoveHook(id);
}
} // namespace host
