#include "coff_env.hpp"
#include "dota/detail/api_verbs_gen.hpp"
#include "dota/detail/patch_disabled_gen.hpp"
#include "dota/menu_and_callbacks.hpp"
#include "dota/order_pipeline.hpp"
#include "dota/reload.hpp"
#include "host_core.hpp"
#include "pool_trace.hpp"
#include "unsafe_ops.hpp"

namespace host {
// SAM-164: last import-denial reason, readable by headless tests via
// FentanylCoffGetApiProcDenyForTest.
std::mutex g_ImportDenyMtx;
char g_ImportDenyLast[256]{};
} // namespace host

// Forward declarations of the global host_impl Storage verbs (defined in
// schema_bridge.cpp, declared in schema_bridge_internal.hpp which this TU
// does not include to stay light).
namespace host_impl {
bool Storage_Set(uint32_t key, const void *data, size_t size);
bool Storage_Get(uint32_t key, void *out, size_t size, size_t *out_size);
} // namespace host_impl

#include <algorithm>
#include <climits>
#include <cmath>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <mutex>
#include <string>
#include <unordered_map>
#include <vector>

extern "C" void __chkstk();

namespace host {

namespace {

// Keep the historical no-op/error stubs for STL sentinel externals.
extern "C" int _fltused_stub = 1;

void __cdecl StdTerminateStub() { std::abort(); }
void __cdecl StdXErrorStub(const char *msg) {
  if (auto *api = host_impl::GetHostApiTable(); api && api->Crt_Panic) {
    api->Crt_Panic(msg ? msg : "STL bounds error", "stl", 0);
  }
}
void __cdecl InvalidParamStub() {}
void __cdecl InvokeWatsonStub(const wchar_t *, const wchar_t *, const wchar_t *,
                              unsigned int, uintptr_t) {}
int __cdecl AtexitStub(void (*)(void)) { return 0; }

// --- Quota-routed CRT shims offered to COFF modules ---
// Every allocation attributes to the calling module (return-address owner)
// and is mirrored to the global aggregate by QuotaAllocForEnv.

void *__cdecl CoffMalloc(size_t size) noexcept {
  return QuotaAllocForEnv(ResolveCallerCoffEnv(), size,
                          __STDCPP_DEFAULT_NEW_ALIGNMENT__);
}
void *__cdecl CoffCalloc(size_t count, size_t size) noexcept {
  if (count != 0 && size > (SIZE_MAX / count))
    return nullptr;
  void *p = QuotaAllocForEnv(ResolveCallerCoffEnv(), count * size,
                             __STDCPP_DEFAULT_NEW_ALIGNMENT__);
  if (p)
    std::memset(p, 0, count * size);
  return p;
}
void __cdecl CoffFree(void *ptr) noexcept {
  QuotaFreeForEnv(ResolveCallerCoffEnv(), ptr, 0, __STDCPP_DEFAULT_NEW_ALIGNMENT__);
}
void *__cdecl CoffRealloc(void *ptr, size_t size) noexcept {
  if (!ptr)
    return CoffMalloc(size);
  if (size == 0) {
    CoffFree(ptr);
    return nullptr;
  }
  size_t old_sz = QuotaAllocSize(ptr);
  void *fresh =
      QuotaAllocForEnv(ResolveCallerCoffEnv(), size, __STDCPP_DEFAULT_NEW_ALIGNMENT__);
  if (!fresh)
    return nullptr;
  std::memcpy(fresh, ptr, old_sz < size ? old_sz : size);
  QuotaFreeForEnv(ResolveCallerCoffEnv(), ptr, 0, __STDCPP_DEFAULT_NEW_ALIGNMENT__);
  return fresh;
}

// operator new/delete shims (MSVC x64 manglings) for COFF modules that
// still reference them. fn::-based code uses Crt_QuotaAlloc directly.
void *__cdecl CoffOpNew(size_t size) noexcept { return CoffMalloc(size); }
void __cdecl CoffOpDelete(void *ptr) noexcept { CoffFree(ptr); }
void __cdecl CoffOpDeleteSized(void *ptr, size_t) noexcept { CoffFree(ptr); }

using EntryFn = bool (*)(const dota::detail::CoreApiTable *,
                         dota::PluginCallbacks *);
using OnLoadFn = bool (*)(void *);
using OnUnloadFn = void (*)(void *);

bool CallEntryInner(EntryFn fn, const dota::detail::CoreApiTable *api,
                    dota::PluginCallbacks *cb) noexcept {
  bool ok = false;
  __try {
    ok = fn(api, cb);
  } __except (RecordSehFault(GetExceptionCode(), GetExceptionInformation())) {
    ok = false;
  }
  return ok;
}

bool CallEntrySEH(EntryFn fn, const dota::detail::CoreApiTable *api,
                  dota::PluginCallbacks *cb,
                  const CoffEnvironment *env) noexcept {
  PluginDispatchGuard guard(env);
  // SAM-191: entry runs inside the watchdog flight registry so a hang is
  // visible to PollWatchdog; a returned overrun only marks the profile.
  const void *addr = reinterpret_cast<const void *>(fn);
  const int tok = WatchdogFlights().EnterAt(addr, 0, HostQpcUs());
  const bool ok = CallEntryInner(fn, api, cb);
  uint64_t elapsed = 0;
  if (tok >= 0)
    WatchdogFlights().ExitAt(tok, HostQpcUs(), &elapsed);
  const WatchdogPolicy::Verdict wv = HostWatchdogExit(addr, 0, elapsed);
  if (!ok) {
    // Load-time: модуль ещё не активен, изолировать нечего — только гасим
    // TLS, чтобы чужой крэш не подобрала следующая граница этого потока.
    uint32_t code = 0;
    const void *fault = nullptr;
    void *stack[64]{};
    TakeLastSehFault(&code, &fault);
    TakeLastSehStack(stack, 64);
  }
  if (wv == WatchdogPolicy::Verdict::Hang)
    return false; // 3 s in entry: reject the image like a crash
  return ok;
}

bool CallOnLoadInner(OnLoadFn fn, void *instance) noexcept {
  bool ok = true;
  __try {
    ok = fn(instance);
  } __except (RecordSehFault(GetExceptionCode(), GetExceptionInformation())) {
    ok = false;
  }
  return ok;
}

bool CallOnLoadSEH(OnLoadFn fn, void *instance,
                   const CoffEnvironment *env) noexcept {
  PluginDispatchGuard guard(env);
  // SAM-191: OnLoad runs inside the watchdog flight registry (same reason
  // as the entry above); a 3 s hang rejects the load like a crash.
  const void *addr = reinterpret_cast<const void *>(fn);
  const int tok = WatchdogFlights().EnterAt(addr, 0, HostQpcUs());
  const bool ok = CallOnLoadInner(fn, instance);
  uint64_t elapsed = 0;
  if (tok >= 0)
    WatchdogFlights().ExitAt(tok, HostQpcUs(), &elapsed);
  const WatchdogPolicy::Verdict wv = HostWatchdogExit(addr, 0, elapsed);
  if (!ok) {
    uint32_t code = 0;
    const void *fault = nullptr;
    void *stack[64]{};
    TakeLastSehFault(&code, &fault);
    TakeLastSehStack(stack, 64);
  }
  if (wv == WatchdogPolicy::Verdict::Hang)
    return false;
  return ok;
}

void CallOnUnloadInner(OnUnloadFn fn, void *instance) noexcept {
  __try {
    fn(instance);
  } __except (RecordSehFault(GetExceptionCode(), GetExceptionInformation())) {
  }
}

void CallOnUnloadSEH(OnUnloadFn fn, void *instance,
                     const CoffEnvironment *env) noexcept {
  PluginDispatchGuard guard(env);
  CallOnUnloadInner(fn, instance);
  uint32_t code = 0; // unload-путь: только гасим TLS, как выше
  const void *addr = nullptr;
  void *stack[64]{};
  TakeLastSehFault(&code, &addr);
  TakeLastSehStack(stack, 64);
}

// --- Controlled external table ---
// Single source for LookupSafeCoffExternal + CheckExternal + audit errors.
// NOTE for maintainers: .agents/skills/fentanyl-sdk-engineering/scripts/
// verify_sdk_production.py parses COFF_EXT("name", ...) rows, so keep the
// literal X-macro row format (do not hide names behind further macros).

struct CoffExternalEntry {
  const char *name;
  dota::coff::ExternalCategory category;
  void *(*resolve)() noexcept;
};

#define COFF_EXT(name, cat, expr)                                              \
  {name, dota::coff::ExternalCategory::cat,                                    \
   []() noexcept -> void * { return (expr); }},

void *ResolveMemcpy() noexcept {
  return reinterpret_cast<void *>(&std::memcpy);
}

const CoffExternalEntry kCoffExternalTable[] = {
    // Memory
    COFF_EXT("memcpy", Memory, ResolveMemcpy()) COFF_EXT(
        "memset", Memory, reinterpret_cast<void *>(&std::memset))
        COFF_EXT("memmove", Memory, reinterpret_cast<void *>(&std::memmove))
            COFF_EXT("memcmp", Memory, reinterpret_cast<void *>(&std::memcmp))
    // String
    COFF_EXT("strlen", String, reinterpret_cast<void *>(&std::strlen)) COFF_EXT(
        "strnlen", String, reinterpret_cast<void *>(&strnlen))
        COFF_EXT("strcmp", String, reinterpret_cast<void *>(&std::strcmp))
            COFF_EXT("strncmp", String, reinterpret_cast<void *>(&std::strncmp))
    // Format
    COFF_EXT("snprintf", Format,
             reinterpret_cast<void *>(
                 static_cast<int (*)(char *, size_t, const char *, ...)>(
                     &std::snprintf)))
        COFF_EXT(
            "vsnprintf", Format,
            reinterpret_cast<void *>(
                static_cast<int (*)(char *, size_t, const char *, va_list)>(
                    &std::vsnprintf)))
            COFF_EXT("_vsnprintf", Format,
                     reinterpret_cast<void *>(&_vsnprintf))
                COFF_EXT("__stdio_common_vsprintf", Format,
                         reinterpret_cast<void *>(&::__stdio_common_vsprintf))
    // Float math (historical *f set)
    COFF_EXT("hypotf", Math,
             reinterpret_cast<void *>(
                 static_cast<float (*)(float, float)>(&std::hypot)))
        COFF_EXT("_hypotf", Math,
                 reinterpret_cast<void *>(static_cast<float (*)(float, float)>(
                     &std::hypot))) COFF_EXT("sqrtf", Math,
                                             reinterpret_cast<void *>(
                                                 static_cast<float (*)(float)>(
                                                     &std::sqrt)))
            COFF_EXT(
                "cosf", Math,
                reinterpret_cast<void *>(static_cast<float (*)(float)>(
                    &std::cos))) COFF_EXT("sinf", Math,
                                          reinterpret_cast<void *>(
                                              static_cast<float (*)(float)>(
                                                  &std::sin)))
                COFF_EXT(
                    "tanf",
                    Math,
                    reinterpret_cast<void *>(static_cast<float (*)(float)>(
                        &std::tan))) COFF_EXT("acosf", Math,
                                              reinterpret_cast<void *>(
                                                  static_cast<float (*)(float)>(
                                                      &std::acos)))
                    COFF_EXT("asinf", Math,
                             reinterpret_cast<void *>(
                                 static_cast<float (*)(float)>(&std::asin)))
                        COFF_EXT("atanf", Math,
                                 reinterpret_cast<void *>(
                                     static_cast<float (*)(float)>(&std::atan)))
                            COFF_EXT("atan2f", Math,
                                     reinterpret_cast<void *>(
                                         static_cast<float (*)(float, float)>(
                                             &std::atan2)))
                                COFF_EXT(
                                    "fmodf",
                                    Math,
                                    reinterpret_cast<void *>(
                                        static_cast<float (*)(float, float)>(
                                            &std::fmod)))
                                    COFF_EXT("floorf", Math,
                                             reinterpret_cast<void *>(
                                                 static_cast<float (*)(float)>(
                                                     &std::floor)))
                                        COFF_EXT(
                                            "ceilf", Math,
                                            reinterpret_cast<void *>(
                                                static_cast<float (*)(float)>(
                                                    &std::ceil)))
                                            COFF_EXT(
                                                "roundf", Math,
                                                reinterpret_cast<void *>(
                                                    static_cast<float (*)(
                                                        float)>(&std::round)))
                                                COFF_EXT(
                                                    "fabsf", Math,
                                                    reinterpret_cast<void *>(
                                                        static_cast<float (*)(
                                                            float)>(
                                                            &std::fabs)))
    // STL-runtime sentinels (CRT-free modules still reference these)
    COFF_EXT("__std_min_element_1", Sentinel,
             reinterpret_cast<void *>(
                 &::__std_min_element_1)) COFF_EXT("__std_min_1u", Sentinel,
                                                   reinterpret_cast<void *>(
                                                       &::__std_min_1u))
        COFF_EXT("_fltused", Sentinel, reinterpret_cast<void *>(&_fltused_stub))
            COFF_EXT("__std_terminate", Sentinel,
                     reinterpret_cast<void *>(&StdTerminateStub))
                COFF_EXT("?_Xout_of_range@std@@YAXPEBD@Z", Sentinel,
                         reinterpret_cast<void *>(&StdXErrorStub))
                    COFF_EXT("?_Xlength_error@std@@YAXPEBD@Z", Sentinel,
                             reinterpret_cast<void *>(&StdXErrorStub))
                        COFF_EXT("_invalid_parameter_noinfo_noreturn", Sentinel,
                                 reinterpret_cast<void *>(&InvalidParamStub))
                            COFF_EXT(
                                "_invoke_watson", Sentinel,
                                reinterpret_cast<void *>(&InvokeWatsonStub))
                                COFF_EXT("__chkstk", Sentinel,
                                         reinterpret_cast<void *>(&::__chkstk))
                                    COFF_EXT(
                                        "atexit", Sentinel,
                                        reinterpret_cast<void *>(&AtexitStub))
    // Quota-routed allocation shims
    COFF_EXT("malloc", CAlloc, reinterpret_cast<void *>(&CoffMalloc)) COFF_EXT(
        "calloc", CAlloc, reinterpret_cast<void *>(&CoffCalloc))
        COFF_EXT("realloc", CAlloc, reinterpret_cast<void *>(&CoffRealloc))
            COFF_EXT(
                "free", CAlloc,
                reinterpret_cast<void *>(
                    &CoffFree)) COFF_EXT("??2@YAPEAX_K@Z", CAlloc,
                                         reinterpret_cast<void *>(&CoffOpNew))
                COFF_EXT("??_U@YAPEAX_K@Z", CAlloc,
                         reinterpret_cast<void *>(&CoffOpNew))
                    COFF_EXT("??2@YAPEAX_KW4align_val_t@std@@@Z", CAlloc,
                             reinterpret_cast<void *>(
                                 &CoffOpNew)) COFF_EXT("??3@YAXPEAX@Z", CAlloc,
                                                       reinterpret_cast<void *>(
                                                           &CoffOpDelete))
                        COFF_EXT("??3@YAXPEAX_K@Z", CAlloc,
                                 reinterpret_cast<void *>(&CoffOpDeleteSized))
                            COFF_EXT("??_V@YAXPEAX@Z", CAlloc,
                                     reinterpret_cast<void *>(&CoffOpDelete))
                                COFF_EXT("??_V@YAXPEAX_K@Z", CAlloc,
                                         reinterpret_cast<void *>(
                                             &CoffOpDeleteSized))
                                    COFF_EXT("??3@YAXPEAXW4align_val_t@std@@@Z",
                                             CAlloc,
                                             reinterpret_cast<void *>(
                                                 &CoffOpDelete))};

#undef COFF_EXT

// Explicitly banned: exception unwinding, TLS plumbing, CRT throw helpers.
// Anything here fails the audit even if it looks resolvable.
bool IsBannedCoffExternal(const char *name) noexcept {
  if (!name)
    return false;
  static const char *const kBanned[] = {
      "__CxxFrameHandler4",
      "__CxxFrameHandler3",
      "_CxxThrowException",
      "_tls_index",
      "__tls_index",
      "_tls_used",
      "__dyn_tls_init_callback",
  };
  for (const char *b : kBanned) {
    if (std::strcmp(name, b) == 0)
      return true;
  }
  return false;
}

void *LookupSafeCoffExternal(const char *name) noexcept {
  if (!name)
    return nullptr;
  for (const auto &e : kCoffExternalTable) {
    if (std::strcmp(name, e.name) == 0)
      return e.resolve();
  }
  return nullptr;
}

// Bounded: a hostile strtab must fail the audit, never over-read the buffer.
std::string ReadSymbolName(const IMAGE_SYMBOL &sym, const char *string_table,
                           size_t str_tab_sz) {
  if (sym.N.Name.Short != 0) {
    char buf[9]{};
    std::memcpy(buf, sym.N.ShortName, 8);
    buf[8] = '\0';
    return std::string(buf, strnlen(buf, 8));
  }
  uint32_t off = sym.N.Name.Long;
  // First 4 strtab bytes are the size field, not name data: an offset there
  // (or past the end) is corruption, never a name.
  if (!string_table || off < 4 || off >= str_tab_sz)
    return {};
  const size_t max_len = str_tab_sz - off;
  const size_t len = strnlen(string_table + off, max_len);
  if (len == max_len)
    return {}; // unterminated: corrupt strtab, not a name
  return std::string(string_table + off, len);
}

size_t AlignUp(size_t v, size_t align) noexcept {
  size_t a = align > 0 ? align : 16;
  return (v + a - 1) & ~(a - 1);
}

struct StubSlot {
  uint8_t jmp_ff25[6]; // FF 25 <rel32 to target>
  uint64_t target;
};
static_assert(offsetof(StubSlot, target) == 8,
              "StubSlot::target must be 8-byte aligned at +8");

// Thread-local last failure for diagnostics.
thread_local std::string tl_LastError;

// SAM-159: every loader failure carries its E1xxx code up front so
// `f3n explain <code>` (K-16, wave 2) resolves without parsing prose.
std::string WithLoadCode(LoadError e, const std::string &msg) {
  const char *code = LoadErrorCodeText(e);
  const size_t codelen = std::char_traits<char>::length(code);
  if (msg.compare(0, codelen, code) == 0)
    return msg;
  return std::string(code) + " " + msg;
}

// SAM-159: one-line load report to the debug channel (K-04 step timings,
// the K-16 journal seed). The per-module journal lives on CoffEnvironment.
void PrintLoadJournal(const CoffEnvironment &env, bool ok, LoadError code) {
  char note[1024]{};
  int w = std::snprintf(note, sizeof(note), "[Fentanyl] load '%ls' %s %s",
                        env.path.c_str(), ok ? "ok" : "failed",
                        LoadErrorCodeText(code));
  for (uint8_t i = 0;
       i < env.load_journal.count && w > 0 &&
       static_cast<size_t>(w) < sizeof(note) - 32;
       ++i) {
    w += std::snprintf(note + w, sizeof(note) - static_cast<size_t>(w),
                       " %s=%lluus",
                       LoadStepName(env.load_journal.entries[i].step),
                       static_cast<unsigned long long>(
                           env.load_journal.entries[i].duration_us));
  }
  OutputDebugStringA(note);
}

uint64_t Fnv1a64(const void *data, size_t size,
                 uint64_t seed = 1469598103934665603ULL) noexcept {
  const auto *bytes = static_cast<const uint8_t *>(data);
  uint64_t h = seed;
  for (size_t i = 0; i < size; ++i) {
    h ^= bytes[i];
    h *= 1099511628211ULL;
  }
  return h;
}

std::wstring CanonicalPath(const std::wstring &path) {
  std::error_code ec;
  auto canon =
      std::filesystem::weakly_canonical(std::filesystem::path(path), ec);
  if (ec)
    canon = std::filesystem::absolute(std::filesystem::path(path), ec);
  return canon.wstring();
}

struct ObjSection {
  std::string name;
  uint32_t raw_size = 0;
  uint32_t raw_ptr = 0;
  uint32_t reloc_ptr = 0;
  uint16_t reloc_count = 0;
  uint32_t chars = 0;
};

struct ParsedObj {
  const uint8_t *data = nullptr;
  size_t size = 0;
  uint16_t nsec = 0;
  const IMAGE_SECTION_HEADER *secs = nullptr;
  uint32_t nsym = 0;
  const IMAGE_SYMBOL *syms = nullptr;
  const char *str_tab = nullptr;
  size_t str_tab_sz = 0;
};

// Hostile .obj caps: bounding the audit loops and the image before touching
// them. Real plugin objects are single TUs (dozens of sections, thousands of
// symbols); anything past these is corruption or a fuzzing DoS.
constexpr size_t kMaxObjSections = 4096;
constexpr size_t kMaxObjSymbols = 131072;
constexpr size_t kMaxObjFileBytes = 32u * 1024u * 1024u;
constexpr size_t kMaxImageBytes = 64u * 1024u * 1024u;

// Sections the image never holds: debug records and linker directives.
bool IsNotLoaded(const IMAGE_SECTION_HEADER &sec) noexcept {
  return (sec.Characteristics &
          (IMAGE_SCN_LNK_REMOVE | IMAGE_SCN_MEM_DISCARDABLE)) != 0;
}

bool ParseObjBytes(const uint8_t *data, size_t size, ParsedObj &out,
                   std::string &err) {
  out = {};
  if (size < sizeof(IMAGE_FILE_HEADER)) {
    err = "truncated COFF header";
    return false;
  }
  const auto *hdr = reinterpret_cast<const IMAGE_FILE_HEADER *>(data);
  if (hdr->Machine != IMAGE_FILE_MACHINE_AMD64) {
    err = "unsupported machine (need AMD64)";
    return false;
  }
  if (hdr->NumberOfSections > kMaxObjSections) {
    err = "section count beyond hostile-object cap";
    return false;
  }
  if (hdr->NumberOfSymbols > kMaxObjSymbols) {
    err = "symbol count beyond hostile-object cap";
    return false;
  }
  size_t sec_off = sizeof(IMAGE_FILE_HEADER) + hdr->SizeOfOptionalHeader;
  if (sec_off + static_cast<size_t>(hdr->NumberOfSections) *
                    sizeof(IMAGE_SECTION_HEADER) >
      size) {
    err = "truncated section table";
    return false;
  }
  const uint64_t sym_end =
      static_cast<uint64_t>(hdr->PointerToSymbolTable) +
      static_cast<uint64_t>(hdr->NumberOfSymbols) * sizeof(IMAGE_SYMBOL);
  if (hdr->PointerToSymbolTable == 0 || sym_end > size) {
    err = "truncated symbol table";
    return false;
  }
  out.data = data;
  out.size = size;
  out.nsec = hdr->NumberOfSections;
  out.secs = reinterpret_cast<const IMAGE_SECTION_HEADER *>(data + sec_off);
  out.nsym = hdr->NumberOfSymbols;
  out.syms =
      reinterpret_cast<const IMAGE_SYMBOL *>(data + hdr->PointerToSymbolTable);
  size_t str_off =
      hdr->PointerToSymbolTable + hdr->NumberOfSymbols * sizeof(IMAGE_SYMBOL);
  if (str_off + 4 <= size) {
    uint32_t sz = *reinterpret_cast<const uint32_t *>(data + str_off);
    if (str_off + sz <= size) {
      out.str_tab = reinterpret_cast<const char *>(data + str_off);
      out.str_tab_sz = sz;
    }
  }
  return true;
}

const char *AuditCodeMessage(CoffLoader::AuditCode code) noexcept {
  switch (code) {
  case CoffLoader::AuditCode::Ok:
    return "ok";
  case CoffLoader::AuditCode::Truncated:
    return "truncated object";
  case CoffLoader::AuditCode::BadMachine:
    return "unsupported machine";
  case CoffLoader::AuditCode::TlsSection:
    return "TLS section rejected";
  case CoffLoader::AuditCode::XcuPayload:
    return "dynamic-initializer payload rejected";
  case CoffLoader::AuditCode::BannedExternal:
    return "banned external";
  case CoffLoader::AuditCode::DeniedExternal:
    return "external not on the safe list";
  case CoffLoader::AuditCode::BadReloc:
    return "unsupported relocation type";
  case CoffLoader::AuditCode::UnresolvedReloc:
    return "unresolved relocation";
  case CoffLoader::AuditCode::MissingEntry:
    return "DotaPluginEntry missing";
  case CoffLoader::AuditCode::OverflowRelocs:
    return "extended relocation counts unsupported";
  case CoffLoader::AuditCode::WritableExecutable:
    return "writable-executable section rejected";
  }
  return "unknown";
}

// Full audit shared by Load() and the AuditBuffer() test hook.
CoffLoader::AuditCode AuditParsed(const ParsedObj &obj, bool require_entry,
                                  std::string &err, size_t *out_xcu_slots) {
  using AC = CoffLoader::AuditCode;
  char sec_name[9]{};
  for (uint16_t i = 0; i < obj.nsec; ++i) {
    const auto &sec = obj.secs[i];
    std::memcpy(sec_name, sec.Name, 8);
    sec_name[8] = '\0';
    std::string sname(sec_name, strnlen(sec_name, 8));

    if (sname == ".tls" || sname.rfind(".tls$", 0) == 0 || sname == "$TSS" ||
        sname == ".tdata" || sname == ".tbss") {
      err = "section '" + sname +
            "' rejected: COFF modules must not carry TLS (no .tls/TLS "
            "directory support in the controlled loader)";
      return AC::TlsSection;
    }
    if (sname.rfind(".CRT$XCU", 0) == 0) {
      // Dynamic initializers never execute (the loader has no CRT init
      // runner), so a payload here is either dead weight or a sign of
      // unexpected static construction. Zero-filled slots (today: one
      // ADDR64 slot for the Scheduler registry initializer, all zeros)
      // are tolerated with a diagnostic; anything else is rejected.
      bool nonzero = false;
      // 64-bit end: DWORD+DWORD wraps before a 32-bit compare (hostile .obj
      // reads out of bounds inside the audit itself).
      const uint64_t xcu_end =
          static_cast<uint64_t>(sec.PointerToRawData) + sec.SizeOfRawData;
      if (sec.PointerToRawData != 0 && xcu_end <= obj.size &&
          (sec.Characteristics & IMAGE_SCN_CNT_UNINITIALIZED_DATA) == 0) {
        const uint8_t *raw = obj.data + sec.PointerToRawData;
        for (uint32_t k = 0; k < sec.SizeOfRawData; ++k) {
          if (raw[k] != 0) {
            nonzero = true;
            break;
          }
        }
      }
      if (nonzero) {
        err = "section '" + sname +
              "' rejected: non-zero .CRT$XCU payload means dynamic "
              "initialization the loader would silently skip";
        return AC::XcuPayload;
      }
      if (out_xcu_slots)
        *out_xcu_slots += sec.SizeOfRawData / 8;
    }
    // SAM-159: W^X (K-04). A mapped section must never be writable AND
    // executable; the loader no longer silently drops W from RX pages.
    // Discardable sections are never mapped, so they are exempt.
    if (!IsNotLoaded(sec) &&
        (sec.Characteristics & IMAGE_SCN_MEM_WRITE) != 0 &&
        (sec.Characteristics & IMAGE_SCN_MEM_EXECUTE) != 0) {
      err = "section '" + sname +
            "' asks W+X: rebuild without writable-executable sections";
      return AC::WritableExecutable;
    }
    // Raw-data bounds (uint64 arithmetic: DWORD+DWORD may wrap). BSS has no
    // raw data; anything else must sit fully inside the file.
    const uint64_t raw_end =
        static_cast<uint64_t>(sec.PointerToRawData) + sec.SizeOfRawData;
    if ((sec.Characteristics & IMAGE_SCN_CNT_UNINITIALIZED_DATA) == 0 &&
        (sec.SizeOfRawData != 0 &&
         (sec.PointerToRawData == 0 || raw_end > obj.size))) {
      err = "section '" + sname + "' has raw data outside the file";
      return AC::Truncated;
    }
    if (sec.Characteristics & IMAGE_SCN_LNK_NRELOC_OVFL) {
      err = "section '" + sname +
            "' uses extended relocation counts (unsupported)";
      return AC::OverflowRelocs;
    }
    const uint64_t rel_end =
        static_cast<uint64_t>(sec.PointerToRelocations) +
        static_cast<uint64_t>(sec.NumberOfRelocations) *
            sizeof(IMAGE_RELOCATION);
    if (sec.NumberOfRelocations != 0 &&
        (sec.PointerToRelocations == 0 || rel_end > obj.size)) {
      err = "section '" + sname + "' has a truncated relocation table";
      return AC::Truncated;
    }
    // Discardable sections (.debug$S/T from /Zi, .drectve) are never mapped
    // or relocated, so their SECREL/SECTION fixups are not audited either.
    for (uint16_t r = 0; !IsNotLoaded(sec) && r < sec.NumberOfRelocations;
         ++r) {
      const auto *rel = reinterpret_cast<const IMAGE_RELOCATION *>(
          obj.data + sec.PointerToRelocations + r * sizeof(IMAGE_RELOCATION));
      uint32_t patch_size = 0;
      switch (rel->Type) {
      case IMAGE_REL_AMD64_ABSOLUTE:
        break;
      case IMAGE_REL_AMD64_ADDR64:
        patch_size = 8;
        break;
      case IMAGE_REL_AMD64_ADDR32NB:
      case IMAGE_REL_AMD64_REL32:
      case IMAGE_REL_AMD64_REL32_1:
      case IMAGE_REL_AMD64_REL32_2:
      case IMAGE_REL_AMD64_REL32_3:
      case IMAGE_REL_AMD64_REL32_4:
      case IMAGE_REL_AMD64_REL32_5:
        patch_size = 4;
        break;
      default: {
        char buf[128]{};
        std::snprintf(buf, sizeof(buf),
                      "section '%s' uses unsupported relocation type %u "
                      "(only ABSOLUTE/ADDR64/ADDR32NB/REL32* are handled)",
                      sname.c_str(), rel->Type);
        err = buf;
        return AC::BadReloc;
      }
      }
      if (rel->SymbolTableIndex >= obj.nsym) {
        err = "section '" + sname +
              "' has a relocation with an out-of-range symbol";
        return AC::UnresolvedReloc;
      }
      if (patch_size != 0 &&
          static_cast<uint64_t>(rel->VirtualAddress) + patch_size >
              sec.SizeOfRawData) {
        err = "section '" + sname + "' has a relocation patch outside the "
                                    "section raw data";
        return AC::Truncated;
      }
    }
  }

  bool saw_entry = false;
  for (uint32_t i = 0; i < obj.nsym;) {
    const auto &s = obj.syms[i];
    std::string sname = ReadSymbolName(s, obj.str_tab, obj.str_tab_sz);
    if (s.StorageClass == IMAGE_SYM_CLASS_EXTERNAL) {
      if (sname.empty()) {
        err = "corrupt symbol name (bad strtab offset or unterminated name)";
        return AC::Truncated;
      }
      if (s.NumberOfAuxSymbols != 0) {
        err = "external '" + sname + "' carries aux records (corrupt)";
        return AC::Truncated;
      }
      if (s.SectionNumber > 0) {
        if (s.SectionNumber > obj.nsec) {
          err = "symbol '" + sname + "' defined in a missing section";
          return AC::Truncated;
        }
        if (sname == "DotaPluginEntry")
          saw_entry = true;
      } else if (s.SectionNumber == IMAGE_SYM_UNDEFINED) {
        if (sname == "__ImageBase")
          ; // handled by the mapper
        else if (IsBannedCoffExternal(sname.c_str())) {
          err = "banned external '" + sname +
                "': exception unwinding / TLS / CRT-throw machinery is "
                "forbidden in COFF modules (build CRT-free: /Zl /GS- "
                "/EHs-c- /GR-)";
          return AC::BannedExternal;
        } else if (!LookupSafeCoffExternal(sname.c_str())) {
          err = "external '" + sname +
                "' is not on the controlled-environment safe list";
          return AC::DeniedExternal;
        }
      }
    }
    uint32_t adv = 1 + s.NumberOfAuxSymbols;
    if (adv == 0)
      break;
    i += adv;
  }

  if (require_entry && !saw_entry) {
    err = "DotaPluginEntry not defined in this object";
    return AC::MissingEntry;
  }
  return AC::Ok;
}

struct MappedSection {
  uint16_t index = 0;
  size_t offset = 0; // offset inside the image
};

} // namespace

// Definition of host::SetLastErrorStr (declared in host_core.hpp, shared by
// the DLL and manual-map paths). Lives at host scope — not in the anonymous
// namespace above — so unqualified calls below resolve unambiguously.
void SetLastErrorStr(const std::string &msg) { tl_LastError = msg; }

// Definition of host::QpcDeltaUs (declared in host_core.hpp). Single host-scope
// definition: previously a duplicate lived in the anonymous namespace above,
// which made unqualified host-scope calls ambiguous on MSVC (C2668).
uint64_t QpcDeltaUs(const LARGE_INTEGER &t0, const LARGE_INTEGER &t1,
                    const LARGE_INTEGER &freq) noexcept {
  if (freq.QuadPart <= 0 || t1.QuadPart < t0.QuadPart)
    return 0;
  return static_cast<uint64_t>(t1.QuadPart - t0.QuadPart) * 1000000ULL /
         static_cast<uint64_t>(freq.QuadPart);
}

// Definition of host::ModuleIdForPath (declared in host_core.hpp). Moved to
// host scope out of the anonymous namespace above so the manual-map path
// (manual_map.cpp) can share the same id domain; same precedent as
// SetLastErrorStr/QpcDeltaUs.
uint64_t ModuleIdForPath(const std::wstring &path) noexcept {
  // Lowercase ASCII fold so C:/x.obj and c:/X.OBJ map to one module.
  std::string narrow;
  narrow.reserve(path.size());
  for (wchar_t c : path) {
    char ch = c < 128 ? static_cast<char>(c) : '?';
    if (ch >= 'A' && ch <= 'Z')
      ch = static_cast<char>(ch + ('a' - 'A'));
    else if (ch == '/')
      ch = '\\';
    narrow.push_back(ch);
  }
  return Fnv1a64(narrow.data(), narrow.size());
}

// --- host:: dispatch + env registry ---

// Image teardown with OS unwind-table release (defined at host scope below;
// MapAndProtect/LoadInto run inside the anonymous block further down).
void UnregisterFuncTable(CoffLoader::LoadedCoff &image) noexcept;
void FreeMappedImage(CoffLoader::LoadedCoff &image) noexcept;

namespace {
std::atomic<int> g_DispatchDepth{0};
thread_local const CoffEnvironment *tl_DispatchEnv = nullptr;
} // namespace

int PluginDispatchDepth() noexcept {
  return g_DispatchDepth.load(std::memory_order_acquire);
}

const CoffEnvironment *CurrentDispatchEnv() noexcept { return tl_DispatchEnv; }

void SetCurrentDispatchEnv(const CoffEnvironment *env) noexcept {
  tl_DispatchEnv = env;
}

CoffEnvironment *CoffEnvForAddress(const void *addr) noexcept {
  return GetModuleManager().FindEnvByAddress(addr);
}

CoffEnvironment *ResolveCallerCoffEnv() noexcept {
  if (tl_DispatchEnv)
    return const_cast<CoffEnvironment *>(tl_DispatchEnv);
  void *ret = _ReturnAddress();
  if (!ret)
    return nullptr;
  return CoffEnvForAddress(ret);
}

PluginDispatchGuard::PluginDispatchGuard() noexcept {
  const int depth = g_DispatchDepth.fetch_add(1, std::memory_order_acq_rel);
  active_ = true;
  if (depth == 0) {
    // Outermost host->plugin transition. Manually mapped modules emulate their
    // implicit TLS with a TlsAlloc index that ntdll may have handed to a module
    // it loaded later, so re-assert ownership before any mapped code runs
    // (see host/include/manual_map.hpp). Cheap: one TlsGetValue per module.
    GetModuleManager().EnsureManualMapTls();
  }
}

PluginDispatchGuard::PluginDispatchGuard(const CoffEnvironment *env) noexcept
    : PluginDispatchGuard() {
  // Вложенный host->plugin переход сохраняет внешнее окружение: dtor
  // вернёт его, а не nullptr (иначе внешний COFF-плагин после возврата из
  // реентерабельного Publish/FireMenuCallback терял атрибуцию и его вербы
  // шли доверенным путём хоста).
  prev_ = tl_DispatchEnv;
  tl_DispatchEnv = env;
}

PluginDispatchGuard::~PluginDispatchGuard() {
  if (active_) {
    tl_DispatchEnv = prev_;
    g_DispatchDepth.fetch_sub(1, std::memory_order_acq_rel);
  }
}

// SAM-236: defined below BuildModuleApiCopy, next to the other nulling pass.
static void NullPatchDisabledVerbs(CoffEnvironment &env) noexcept;

void BuildModuleApiCopy(CoffEnvironment &env) noexcept {
  using dota::coff::kCapConfig;
  using dota::coff::kCapCore;
  using dota::coff::kCapDebug;
  using dota::coff::kCapJobs;
  using dota::coff::kCapNet;
  using dota::coff::kCapPanorama;
  using dota::coff::kCapRaw;
  using dota::coff::kCapServices;
  using dota::coff::kCapUI;
  env.api = std::make_unique<dota::detail::CoreApiTable>(
      *host_impl::GetHostApiTable());
  auto *api = env.api.get();
  // SAM-175: права открывают свои группы (kCapFiles -> Config, ...), поэтому
  // маска только из прав тоже работает без явных групп.
  const uint64_t caps =
      env.capabilities | kCapCore | dota::coff::RightsToGroups(env.capabilities);
  if ((caps & kCapUI) == 0) {
    api->Menu_CreateTab = nullptr;
    api->Menu_CreateSubTab = nullptr;
    api->Menu_CreateGroup = nullptr;
    api->Menu_CreateWidget = nullptr;
    api->Menu_GetBool = nullptr;
    api->Menu_SetBool = nullptr;
    api->Menu_GetInt = nullptr;
    api->Menu_SetInt = nullptr;
    api->Menu_GetHotkeyVk = nullptr;
    api->Menu_GetHotkeyMode = nullptr;
    api->Menu_SetHotkey = nullptr;
    api->Menu_GetFloat = nullptr;
    api->Menu_SetFloat = nullptr;
    api->Menu_GetColor = nullptr;
    api->Menu_SetColor = nullptr;
    api->Menu_SetWidgetMeta = nullptr;
    api->Menu_SetWidgetCallback = nullptr;
    api->Menu_CreateCombo = nullptr;
    api->Menu_CreateMultiSelect = nullptr;
    api->Menu_GetMultiSelectMask = nullptr;
    api->Menu_SetMultiSelectMask = nullptr;
    api->Menu_CreatePriorityList = nullptr;
    api->Menu_GetPriorityOrder = nullptr;
    api->Menu_SetPriorityOrder = nullptr;
    api->Menu_CreateButton = nullptr;
    api->Menu_CreateText = nullptr;
    api->Menu_GetText = nullptr;
    api->Menu_SetText = nullptr;
    api->Menu_SetSearch = nullptr;
    api->Menu_WidgetMatches = nullptr;
    api->Menu_SetThemeColor = nullptr;
    api->Menu_GetThemeColor = nullptr;
    api->Ui_BeginWindow = nullptr;
    api->Ui_EndWindow = nullptr;
    api->Ui_BeginChild = nullptr;
    api->Ui_EndChild = nullptr;
    api->Ui_TreeNode = nullptr;
    api->Ui_TreePop = nullptr;
    api->Ui_CollapsingHeader = nullptr;
    api->Ui_Text = nullptr;
    api->Ui_TextColored = nullptr;
    api->Ui_Separator = nullptr;
    api->Ui_SameLine = nullptr;
    api->Ui_NewLine = nullptr;
    api->Ui_Spacing = nullptr;
    api->Ui_Button = nullptr;
    api->Ui_Checkbox = nullptr;
    api->Ui_SliderInt = nullptr;
    api->Ui_SliderFloat = nullptr;
    api->Ui_Combo = nullptr;
    api->Ui_InputText = nullptr;
    api->Ui_ColorEdit = nullptr;
    api->Ui_ProgressBar = nullptr;
    api->Ui_PlotLines = nullptr;
    api->Ui_PushStyleVar = nullptr;
    api->Ui_PopStyleVar = nullptr;
    api->Ui_PushStyleColor = nullptr;
    api->Ui_PopStyleColor = nullptr;
    api->Ui_SetNextWindowPos = nullptr;
    api->Ui_SetNextWindowSize = nullptr;
    api->Ui_IsItemHovered = nullptr;
    api->Ui_IsItemClicked = nullptr;
    api->Ui_GetItemRect = nullptr;
    api->Ui_GetCursorScreenPos = nullptr;
    api->Ui_WantCaptureMouse = nullptr;
    api->Ui_WantCaptureKeyboard = nullptr;
    api->Ui_PushId = nullptr;
    api->Ui_PopId = nullptr;
    api->Ui_BeginTable = nullptr;
    api->Ui_EndTable = nullptr;
    api->Ui_TableNextRow = nullptr;
    api->Ui_TableNextColumn = nullptr;
    api->Ui_TableSetupColumn = nullptr;
    api->Render_LoadFont = nullptr;
    api->Render_WorldToScreen = nullptr;
    api->Render_ScreenSize = nullptr;
    api->Render_TextSize = nullptr;
    api->Render_Text = nullptr;
    api->Render_FilledRect = nullptr;
    api->Render_Circle2D = nullptr;
    api->Render_Circle3D = nullptr;
    api->Render_Line3D = nullptr;
    api->Render_Line2D = nullptr;
    api->Render_RectOutline = nullptr;
    api->Render_GradientRect = nullptr;
    api->Render_Arc2D = nullptr;
    api->Render_Polyline2D = nullptr;
    api->Render_Polyline3D = nullptr;
    api->Render_DrawIcon = nullptr;
    api->Render_RoundedProgressRect = nullptr;
    api->Render_ShadowRect = nullptr;
    api->Render_ShadowCircle = nullptr;
    api->Render_PushClip = nullptr;
    api->Render_PopClip = nullptr;
    api->Render_SetGlobalAlpha = nullptr;
    api->Render_ResetGlobalAlpha = nullptr;
    api->Render_CenteredNotification = nullptr;
    api->Particle_Create = nullptr;
    api->Particle_SetControlPoint = nullptr;
    api->Particle_Destroy = nullptr;
    api->Particle_SetControlPointEnt = nullptr;
    api->Particle_SetShouldDraw = nullptr;
    api->Scene_SetWorldLighting = nullptr;
    api->Scene_SetWeatherMode = nullptr;
    api->Scene_SetRiverPaint = nullptr;
    api->Scene_ReplaceTreeModels = nullptr;
    api->Scene_SetFogClip = nullptr;
    api->Scene_SetEntityModel = nullptr;
    api->Scene_SetMeshGroupMask = nullptr;
    api->Scene_SetArcanaColorGem = nullptr;
    api->Scene_SetEntityGlow = nullptr;
    api->Gfx_CompileShader = nullptr;
    api->Gfx_SetShaderUniform = nullptr;
    api->Gfx_CreateBakedSurface = nullptr;
    api->Gfx_InvalidateBakedSurface = nullptr;
    api->Gfx_RenderBakedSurface = nullptr;
    api->Gfx_BlurBakedSurface = nullptr;
    api->Gfx_BlurScreenRect = nullptr;
    api->Gfx_DrawPolygon3D = nullptr;
    api->Gui_TopBarHeroPortrait = nullptr;
    api->Gui_TopBarUltimateIndicator = nullptr;
    api->Gui_LowerHudAbilitySlot = nullptr;
    api->Gui_LowerHudInventorySlot = nullptr;
    api->Gui_MinimapBounds = nullptr;
    api->Gui_MinimapToWorld = nullptr;
    api->Gui_WorldToMinimap = nullptr;
    api->MiniMap_Ping = nullptr;
    api->Sound_Play = nullptr;
    api->MiniMap_DrawCircle = nullptr;
    api->MiniMap_DrawHeroIcon = nullptr;
    api->MiniMap_IsCursorOnMinimap = nullptr;
    api->MiniMap_DrawLine = nullptr;
  }
  if ((caps & kCapPanorama) == 0) {
    api->Panorama_Find = nullptr;
    api->Panorama_Child = nullptr;
    api->Panorama_Parent = nullptr;
    api->Panorama_ChildCount = nullptr;
    api->Panorama_ChildAt = nullptr;
    api->Panorama_PanelVisible = nullptr;
    api->Panorama_PanelRect = nullptr;
    api->Panorama_GetText = nullptr;
    api->Panorama_SetText = nullptr;
    api->Panorama_IsPanelVisible = nullptr;
    api->Panorama_GetPanelRect = nullptr;
  }
  if ((caps & kCapNet) == 0) {
    api->Net_SendPacket = nullptr;
    api->Net_SpoofRecvPacket = nullptr;
    api->Net_InterceptPacket = nullptr;
    api->Net_RequestGC = nullptr;
    api->Net_IssueStructuredOrder = nullptr;
    api->Net_GetCurrentUserCmd = nullptr;
    api->Net_UninterceptPacket = nullptr;
    api->Net_GetChannelStats = nullptr;
    api->Http_Get = nullptr;
    api->Http_Request = nullptr;
    api->Chat_PrintClient = nullptr;
    api->Chat_Say = nullptr;
    api->Chat_Roll = nullptr;
    api->Chat_Flip = nullptr;
  }
  if ((caps & kCapJobs) == 0) {
    api->Jobs_ParallelFor = nullptr;
    api->Jobs_ParallelForEx = nullptr;
    api->Jobs_EnqueueAsync = nullptr;
    api->Jobs_EnqueueMainTick = nullptr;
    api->Jobs_CancelByOwner = nullptr;
    api->Jobs_PoolInfo = nullptr;
    api->Jobs_Spawn = nullptr;
    api->Jobs_Join2 = nullptr;
    api->Jobs_IsMainThread = nullptr;
    api->Jobs_ScopeEnter = nullptr;
    api->Jobs_ScopeExit = nullptr;
    api->Jobs_YieldNow = nullptr;
    api->Jobs_NowNs = nullptr;
    api->Jobs_TickRemainingNs = nullptr;
    api->Jobs_SnapshotAcquire = nullptr;
    api->Jobs_SnapshotRelease = nullptr;
    api->Jobs_LaneSubmit = nullptr;
    api->Jobs_LastRejectReason = nullptr;
    api->Jobs_PoolStats = nullptr;
    api->Jobs_CurrentTask = nullptr;
    api->Jobs_BoostTask = nullptr;
    api->Jobs_UnboostTask = nullptr;
    api->Exec_EnqueueGame = nullptr;
    api->Exec_EnqueuePool = nullptr;
    api->Exec_EnqueueIdle = nullptr;
    api->Planner_SubmitIntent = nullptr;
    api->Planner_IsScopePreempted = nullptr;
    api->Planner_ReleaseScope = nullptr;
  }
  if ((caps & kCapConfig) == 0) {
    api->Config_SaveProfile = nullptr;
    api->Config_LoadProfile = nullptr;
    api->Storage_SetRoot = nullptr;
    api->Storage_GetRoot = nullptr;
    api->Storage_Get = nullptr;
    api->Storage_Set = nullptr;
  }
  // SAM-175 (plan_v3 K-08/K-11): открытие и выдача handle сервисов — только
  // с правом kCapServices, выданным хостом И объявленным плагином
  // (как kCapRaw: сам манифест права не выдаёт, но без него права нет).
  // Без права глаголы null (import gate в ModuleApiProcByName отказывает
  // с тем же битом и кодом E1007).
  if ((caps & kCapServices) == 0 ||
      (env.declared_caps & kCapServices) == 0) {
    api->Service_Register = nullptr;
    api->Service_Query = nullptr;
    api->Service_RegisterVersioned = nullptr;
    api->Service_QueryVersioned = nullptr;
  }
  // SAM-U: сырые вербы — только при выданном хостом И объявленном плагином
  // kCapRaw (LoadInto обнуляет бит, если манифест его не просит).
  if ((caps & kCapRaw) == 0 || (env.declared_caps & kCapRaw) == 0) {
    api->Mem_ReadGuarded = nullptr;
    api->Mem_WriteGuarded = nullptr;
    api->Unsafe_Guard = nullptr;
    api->Pattern_Resolve = nullptr;
    api->Module_Info = nullptr;
    api->Detour_Install = nullptr;
    api->Detour_Remove = nullptr;
    api->VmtHook_Install = nullptr;
    api->VmtHook_Remove = nullptr;
    api->Unsafe_LedgerCount = nullptr;
    api->Unsafe_LedgerAt = nullptr;
  }
  if ((caps & kCapDebug) == 0) {
    api->Profiler_BeginZone = nullptr;
    api->Profiler_EndZone = nullptr;
    api->Trace_ZoneBegin = nullptr;
    api->Trace_ZoneEnd = nullptr;
    api->DevTools_IsInspectorOpen = nullptr;
    api->DevTools_SetInspectorOpen = nullptr;
    api->Watchdog_GetLastElapsedUs = nullptr;
    api->Recorder_Log = nullptr;
    api->Recorder_GetRecent = nullptr;
    api->Recorder_DumpToFile = nullptr;
    api->Log_Write = nullptr;
  }
  // SAM-175 round-2: права по дескрипторам закрывают и копию таблицы, а не
  // только import gate: плагин исполняется через копию (g_Api), и живое поле
  // при отказе в праве — это выданный адрес глагола. Зеркалит
  // ModuleApiProcByName: без выданного права — null; kCapRaw/kCapServices —
  // только с объявлением в манифесте. Групповые вербы (cap=0) гейтятся только
  // блоками выше; cleanup-парники (cap=0) остаются живы. Тики едут через
  // Hook_Subscribe, но верб открыт (cap 0): свои lifecycle-топики хост
  // разрешает без kCapIntercept, чужие — отклоняет в самом вербе.
#define DOTA_COFF_NULL_BY_DESC(ret, name, args)                                 \
  do {                                                                          \
    if (const dota::abi::ApiVerbDesc *d = dota::abi::FindVerbDesc(#name);       \
        d != nullptr && d->cap != 0) {                                          \
      const uint64_t need = d->cap;                                             \
      const bool granted = (env.capabilities & need) == need;                   \
      const bool declared = (env.declared_caps & need) == need;                 \
      const bool needs_manifest = need == kCapRaw || need == kCapServices;      \
      if (!granted || (needs_manifest && !declared))                            \
        api->name = nullptr;                                                    \
    }                                                                           \
  } while (0);
  DOTA_SDK_API_TABLE(DOTA_COFF_NULL_BY_DESC)
#undef DOTA_COFF_NULL_BY_DESC
  NullPatchDisabledVerbs(env);
}

// SAM-236 (plan_v3 V-05): patch-day schema gate. Verbs whose backing schema
// field broke or shifted in the current game build (tools/patch_day.py output
// in patch_disabled_gen.hpp) stay nulled: the plugin keeps running, the verb
// reads as unavailable, and the deny message names the field (same channel
// as the capability gate above). Rebuilds go through BuildModuleApiCopy, so
// a regenerated header takes effect on the next load.
static void NullPatchDisabledVerbs(CoffEnvironment &env) noexcept {
  if (!env.api)
    return;
  for (unsigned i = 0; i < dota::abi::kPatchDisabledVerbCount; ++i) {
    const auto &d = dota::abi::kPatchDisabledVerbs[i];
#define DOTA_PATCH_NULL_ONE(ret_, verb_, args_)                                 \
  if (std::strcmp(d.name, #verb_) == 0)                                       \
    env.api->verb_ = nullptr;
    DOTA_SDK_API_TABLE(DOTA_PATCH_NULL_ONE)
#undef DOTA_PATCH_NULL_ONE
  }
}

// SAM-196 (plan_v3 K-10, trial): mute the order-issuing verbs of a freshly
// reloaded generation for its first Running tick. The plugin wrappers treat
// nulled verbs as unavailable (same as a missing kCapOrders grant); clearing
// goes through BuildModuleApiCopy, which restores exactly the granted set.
static void NullOrderVerbs(CoffEnvironment &env) noexcept {
  if (!env.api)
    return;
  env.api->Order_Submit = nullptr;
  env.api->Net_IssueStructuredOrder = nullptr;
  env.api->Orders_SubmitTagged = nullptr;
}

// SAM-164 round-1: noexcept-safe import-denial record. The diagnostics
// (std::string, mutex) are best-effort: any failure still denies the
// address, so this function never throws.
static void NoteApiProcDeny(const char *proc_name, const char *detail) noexcept {
  try {
    char buf[192]{};
    std::snprintf(buf, sizeof(buf), "verb '%s' %s", proc_name ? proc_name : "?",
                  detail ? detail : "denied");
    const std::string full = WithLoadCode(LoadError::DeniedExternal, buf);
    SetLastErrorStr(full);
    std::lock_guard<std::mutex> lock(g_ImportDenyMtx);
    std::snprintf(g_ImportDenyLast, sizeof(g_ImportDenyLast), "%s",
                  full.c_str());
  } catch (...) {
    // Best-effort diagnostics only; the denial itself still holds.
  }
}

const void *ModuleApiProcByName(const CoffEnvironment &env,
                                const char *proc_name) noexcept {
  if (!env.api || !proc_name)
    return nullptr;
  // SAM-164 (plan_v3 K-05/K-08): import-time capability gate. The verb is
  // looked up in the single descriptor table; a missing capability denies the
  // address with an E1007 reason naming the verb (no stub: calling a denied
  // verb must fail loudly at the plugin's null check, not run host code).
  // The refusal code travels via the last-error channel (and the
  // FentanylCoffGetApiProcDenyForTest accessor); the plugin itself gets no
  // address, per the task scope.
  if (const dota::abi::ApiVerbDesc *d =
          dota::abi::FindVerbDesc(proc_name)) {
    const uint64_t need = d->cap;
    if (need != 0) {
      const bool granted = (env.capabilities & need) == need;
      const bool declared = (env.declared_caps & need) == need;
      // kCapRaw и kCapServices действуют только при объявлении в манифесте
      // (сам манифест права не выдаёт, но без него права нет): хост выдал,
      // но плагин не просил — отказ, как раньше было только для kCapRaw.
      const bool needs_manifest = need == dota::coff::kCapRaw ||
                                  need == dota::coff::kCapServices;
      if (!granted || (needs_manifest && !declared)) {
        // SAM-175: текст отказа называет нужное право (одноимённо с битом),
        // ветка kCapRaw — дословно как раньше (на неё завязаны тесты).
        if (need == dota::coff::kCapRaw) {
          NoteApiProcDeny(proc_name,
                           !granted
                               ? "requires kCapRaw (host did not grant it to "
                                 "this module)"
                               : "requires kCapRaw (plugin did not declare "
                                 "DotaPluginCaps)");
        } else {
          char capped[192]{};
          const std::string_view cap_name = fn::caps::CapName(need);
          // Необязательное право (declared_caps_optional) потребитель
          // видит в тексте: отказ — это сокращённый режим, а не поломка.
          const bool is_optional =
              (env.declared_caps_optional & need) != 0;
          std::snprintf(capped, sizeof(capped),
                        "requires %.*s (%s)%s",
                        static_cast<int>(cap_name.size()), cap_name.data(),
                        !granted ? "host did not grant it to this module"
                                 : "plugin did not declare DotaPluginCaps",
                        is_optional ? "; optional right, reduced mode" : "");
          NoteApiProcDeny(proc_name, capped);
        }
        // SAM-178 (plan_v3 K-16): каждый отказ права — одно Deny-событие
        // (code = индекс бита права, 0 при дрейфе дескрипторов).
        HostJournal().Record(CurrentTickCount(), CoreEvent::Deny,
                             env.module_id, CapBitIndex(need));
        return nullptr;
      }
    }
    // SAM-236 (plan_v3 V-05): patch-day schema gate. A verb whose backing
    // field broke or shifted is denied with the field in the message while
    // the plugin keeps running on the remaining verbs (same Deny channel).
    if (const char *why = dota::abi::FindPatchDisabledReason(proc_name)) {
      NoteApiProcDeny(proc_name, why);
      HostJournal().Record(CurrentTickCount(), CoreEvent::Deny, env.module_id,
                           0);
      return nullptr;
    }
  } else {
    // SAM-164 round-1: fail closed on descriptor drift. Every X-table name
    // has a generated descriptor (api-verbs-check enforces it); a missing
    // one means the snapshot is stale, so deny instead of handing out the
    // address without a capability check.
    NoteApiProcDeny(proc_name, "has no descriptor (snapshot drift), denied");
    HostJournal().Record(CurrentTickCount(), CoreEvent::Deny, env.module_id,
                         0);
    return nullptr;
  }
  const auto *t = env.api.get();
#define DOTA_COFF_PROC_LOOKUP(ret, name, args)                                 \
  if (std::strcmp(proc_name, #name) == 0)                                      \
    return reinterpret_cast<const void *>(t->name);
  DOTA_SDK_API_TABLE(DOTA_COFF_PROC_LOOKUP)
#undef DOTA_COFF_PROC_LOOKUP
  return nullptr;
}

// SAM-159: kernel object names live in \Plugins\<stem>\... (K-06).
std::string KernelObjectName(const CoffEnvironment *env,
                             KernelObjectType type, uint64_t payload_id) {
  std::string stem = "unknown";
  if (env && !env->path.empty()) {
    const std::wstring &p = env->path;
    const size_t slash = p.find_last_of(L"/\\");
    const std::wstring base =
        slash == std::wstring::npos ? p : p.substr(slash + 1);
    stem.clear();
    stem.reserve(base.size());
    for (wchar_t c : base)
      stem.push_back(c < 128 ? static_cast<char>(c) : '?');
  }
  char buf[160]{};
  std::snprintf(buf, sizeof(buf), "\\Plugins\\%s\\%s\\%llu", stem.c_str(),
                KernelObjectTypeName(type),
                static_cast<unsigned long long>(payload_id));
  return buf;
}

void TrackHookSub(CoffEnvironment *env, uint64_t sub_id) noexcept {
  // Owner 0 is the legacy static CoffLoader::Load path (no PluginProcess):
  // keep its historical untracked behavior and stay out of the manager.
  if (!env || sub_id == 0 || env->module_id == 0)
    return;
  KernelObjects().Create(KernelObjectType::Subscription, env->module_id,
                         sub_id,
                         KernelObjectName(env, KernelObjectType::Subscription,
                                          sub_id)
                             .c_str());
}

void TrackUnsafeHook(CoffEnvironment *env, uint64_t hook_id) noexcept {
  if (!env || hook_id == 0 || env->module_id == 0)
    return;
  KernelObjects().Create(KernelObjectType::UnsafeHook, env->module_id, hook_id,
                         KernelObjectName(env, KernelObjectType::UnsafeHook,
                                          hook_id)
                             .c_str());
}

void TrackMenuWidget(CoffEnvironment *env, uint64_t widget_id) noexcept {
  if (!env || widget_id == 0 || env->module_id == 0)
    return;
  KernelObjects().Create(KernelObjectType::MenuWidget, env->module_id,
                         widget_id,
                         KernelObjectName(env, KernelObjectType::MenuWidget,
                                          widget_id)
                             .c_str());
}

void IoFlushAll() noexcept; // SAM-179: impl — schema_bridge_kernel.cpp

void TrackTimer(CoffEnvironment *env, uint64_t timer_id) noexcept {
  // SAM-179 (K-13): ядерный таймер принадлежит модулю; выгрузка закрывает
  // его через CloseOwner тем же путём, что подписки (K-06).
  if (!env || timer_id == 0 || env->module_id == 0)
    return;
  KernelObjects().Create(KernelObjectType::Timer, env->module_id, timer_id,
                         KernelObjectName(env, KernelObjectType::Timer,
                                          timer_id)
                             .c_str());
}

void TrackNetIntercept(CoffEnvironment *env, uint64_t intercept_id) noexcept {
  if (!env || intercept_id == 0 || env->module_id == 0)
    return;
  KernelObjects().Create(KernelObjectType::NetIntercept, env->module_id,
                         intercept_id,
                         KernelObjectName(env, KernelObjectType::NetIntercept,
                                          intercept_id)
                             .c_str());
}

void ClearCoffOwnership(CoffEnvironment *env) noexcept {
  if (!env)
    return;
  // SAM-159: single close-all for the process (K-06). Each type knows how
  // to die inside KernelObjectManager::CloseOwner (unsafe hooks first, so no
  // trampoline points into freed code); leftovers are printed with names.
  KernelObjects().CloseOwner(env->module_id);
}

// --- CoffLoader ---

CoffLoader::AuditCode CoffLoader::AuditBuffer(const void *data, size_t size,
                                              std::string *err) {
  std::string local;
  if (!data || size == 0) {
    local = WithLoadCode(LoadError::FileTruncated, "empty object buffer");
    if (err)
      *err = local;
    SetLastErrorStr(local);
    return AuditCode::Truncated;
  }
  ParsedObj obj{};
  if (!ParseObjBytes(static_cast<const uint8_t *>(data), size, obj, local)) {
    local = WithLoadCode(LoadError::FileTruncated, local);
    if (err)
      *err = local;
    SetLastErrorStr(local);
    return AuditCode::Truncated;
  }
  size_t xcu_slots = 0;
  AuditCode code = AuditParsed(obj, true, local, &xcu_slots);
  if (code != AuditCode::Ok)
    local = WithLoadCode(LoadErrorFromAudit(static_cast<int>(code)), local);
  if (err)
    *err = code == AuditCode::Ok ? std::string() : local;
  if (code != AuditCode::Ok)
    SetLastErrorStr(local);
  return code;
}

const char *CoffLoader::LastError() noexcept { return tl_LastError.c_str(); }

bool CoffLoader::CheckExternal(const char *name,
                               uint32_t *out_category) noexcept {
  if (!name)
    return false;
  for (const auto &e : kCoffExternalTable) {
    if (std::strcmp(name, e.name) == 0) {
      if (out_category)
        *out_category = static_cast<uint32_t>(e.category);
      return true;
    }
  }
  return false;
}

namespace {

// File snapshot for hot-reload watching.
struct FileSnap {
  uint64_t mtime = 0;
  uint64_t size = 0;
  uint64_t hash = 0;
  bool valid = false;
};

FileSnap SnapshotFile(const std::wstring &path) {
  FileSnap snap{};
  HANDLE h = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr,
                         OPEN_EXISTING, 0, nullptr);
  if (h == INVALID_HANDLE_VALUE)
    return snap;
  LARGE_INTEGER fsz{};
  FILETIME wt{};
  if (GetFileSizeEx(h, &fsz) && GetFileTime(h, nullptr, nullptr, &wt)) {
    snap.mtime =
        (static_cast<uint64_t>(wt.dwHighDateTime) << 32) | wt.dwLowDateTime;
    snap.size = static_cast<uint64_t>(fsz.QuadPart);
    // Content hash: files are small (< a few MB); read fully. Files past the
    // hostile-object cap are never loaded, so skip hashing them as well.
    std::vector<uint8_t> bytes;
    if (fsz.QuadPart > 0 &&
        fsz.QuadPart <= static_cast<LONGLONG>(kMaxObjFileBytes)) {
      bytes.resize(static_cast<size_t>(fsz.QuadPart));
      DWORD got = 0;
      if (ReadFile(h, bytes.data(), static_cast<DWORD>(bytes.size()), &got,
                   nullptr) &&
          got == bytes.size()) {
        snap.hash = Fnv1a64(bytes.data(), bytes.size());
        snap.valid = true;
      }
    } else if (fsz.QuadPart == 0) {
      snap.hash = Fnv1a64("", 0);
      snap.valid = true;
    }
  }
  CloseHandle(h);
  return snap;
}

bool SnapChanged(const FileSnap &snap, const CoffEnvironment &env) {
  if (!snap.valid)
    return false;
  return snap.mtime != env.file_mtime || snap.size != env.file_size ||
         snap.hash != env.file_hash;
}

// Map + relocate + W^X-protect. On success fills out and *out_entry; the
// entry address is resolved from the defined-symbol table.
bool MapAndProtect(const ParsedObj &obj, CoffEnvironment &env,
                   CoffLoader::LoadedCoff &out, EntryFn *out_entry,
                   std::string &err, LoadError *out_code) {
  // SAM-159: journal clock for the map/reloc/protect steps.
  LARGE_INTEGER qpc_freq{};
  QueryPerformanceFrequency(&qpc_freq);
  LARGE_INTEGER t_map0{};
  QueryPerformanceCounter(&t_map0);
  auto set_code = [&](LoadError c) {
    if (out_code)
      *out_code = c;
  };
  // Group sections for W^X: [exec][stubs][ro][rw], page-aligned.
  constexpr size_t kPage = 4096;
  std::vector<size_t> sec_offsets(obj.nsec, 0);
  size_t exec_size = 0, ro_size = 0, rw_size = 0;
  auto group_of = [&](uint16_t i) -> int {
    uint32_t ch = obj.secs[i].Characteristics;
    if (ch & IMAGE_SCN_MEM_EXECUTE)
      return 0;
    if (ch & IMAGE_SCN_MEM_WRITE)
      return 2;
    return 1;
  };
  for (uint16_t i = 0; i < obj.nsec; ++i) {
    if (IsNotLoaded(obj.secs[i]))
      continue;
    size_t sz = obj.secs[i].SizeOfRawData;
    int g = group_of(i);
    if (g == 0) {
      exec_size = AlignUp(exec_size, 16);
      sec_offsets[i] = exec_size;
      exec_size += sz;
    } else if (g == 1) {
      ro_size = AlignUp(ro_size, 16);
      sec_offsets[i] = ro_size;
      ro_size += sz;
    } else {
      rw_size = AlignUp(rw_size, 16);
      sec_offsets[i] = rw_size;
      rw_size += sz;
    }
  }
  exec_size = AlignUp(exec_size, 16);
  ro_size = AlignUp(ro_size, 16);
  rw_size = AlignUp(rw_size, 16);

  // Image cap: a hostile .obj packs huge SizeOfRawData values; bounding the
  // summed raw image (and the final committed allocation) keeps one file
  // from exhausting host memory (kMaxImageBytes, see caps above).
  const uint64_t raw_total = static_cast<uint64_t>(exec_size) +
                             static_cast<uint64_t>(ro_size) +
                             static_cast<uint64_t>(rw_size);
  if (raw_total > kMaxImageBytes) {
    err = "image exceeds hostile-object cap";
    set_code(LoadError::ImageTooBig);
    return false;
  }
  size_t max_stubs = obj.nsym + 1;
  size_t exec_total = exec_size + max_stubs * sizeof(StubSlot);
  size_t ro_base = AlignUp(exec_total, kPage);
  size_t rw_base = AlignUp(ro_base + ro_size, kPage);
  size_t alloc_size = AlignUp(rw_base + rw_size, kPage);
  if (alloc_size == 0) {
    err = "empty image";
    set_code(LoadError::FileTruncated);
    return false;
  }
  if (alloc_size > kMaxImageBytes) {
    err = "image exceeds hostile-object cap";
    set_code(LoadError::ImageTooBig);
    return false;
  }

  HANDLE heap = HeapCreate(0, 0, 0);
  void *image = VirtualAlloc(nullptr, alloc_size, MEM_COMMIT | MEM_RESERVE,
                             PAGE_EXECUTE_READWRITE);
  if (!heap || !image) {
    if (heap)
      HeapDestroy(heap);
    if (image)
      VirtualFree(image, 0, MEM_RELEASE);
    err = "VirtualAlloc/HeapCreate failed";
    set_code(LoadError::ProtectFailed);
    return false;
  }

  auto *base_bytes = static_cast<uint8_t *>(image);
  auto *exec_bytes = base_bytes;
  auto *ro_bytes = base_bytes + ro_base;
  auto *rw_bytes = base_bytes + rw_base;
  auto group_base = [&](uint16_t i) -> uint8_t * {
    int g = group_of(i);
    return g == 0 ? exec_bytes : (g == 1 ? ro_bytes : rw_bytes);
  };

  for (uint16_t i = 0; i < obj.nsec; ++i) {
    if (obj.secs[i].SizeOfRawData == 0 || IsNotLoaded(obj.secs[i]))
      continue;
    uint8_t *dst = group_base(i) + sec_offsets[i];
    if ((obj.secs[i].Characteristics & IMAGE_SCN_CNT_UNINITIALIZED_DATA) != 0) {
      std::memset(dst, 0, obj.secs[i].SizeOfRawData);
    } else if (obj.secs[i].PointerToRawData != 0 &&
               obj.secs[i].PointerToRawData + obj.secs[i].SizeOfRawData <=
                   obj.size) {
      std::memcpy(dst, obj.data + obj.secs[i].PointerToRawData,
                  obj.secs[i].SizeOfRawData);
    }
  }

  {
    LARGE_INTEGER t_now{};
    QueryPerformanceCounter(&t_now);
    env.load_journal.Record(LoadStep::MapSections,
                            QpcDeltaUs(t_map0, t_now, qpc_freq));
    t_map0 = t_now;
  }

  auto *stub_area = reinterpret_cast<StubSlot *>(exec_bytes + exec_size);
  size_t stub_used = 0;
  std::unordered_map<uint32_t, uintptr_t> sym_addrs;
  std::unordered_map<std::string, uintptr_t> global_defined_syms;

  auto sec_addr = [&](uint16_t sec_idx, uint32_t value) -> uintptr_t {
    return reinterpret_cast<uintptr_t>(group_base(sec_idx) +
                                       sec_offsets[sec_idx] + value);
  };

  // First pass: defined section symbols.
  for (uint32_t i = 0; i < obj.nsym;) {
    const auto &s = obj.syms[i];
    std::string sname = ReadSymbolName(s, obj.str_tab, obj.str_tab_sz);
    // Symbols of unmapped sections get no address: a loaded fixup aimed at
    // one fails as unresolved instead of patching in a bogus pointer.
    if (s.SectionNumber > 0 && s.SectionNumber <= obj.nsec &&
        !IsNotLoaded(obj.secs[s.SectionNumber - 1])) {
      uintptr_t addr =
          sec_addr(static_cast<uint16_t>(s.SectionNumber - 1), s.Value);
      sym_addrs[i] = addr;
      if (!sname.empty() && s.StorageClass == IMAGE_SYM_CLASS_EXTERNAL) {
        global_defined_syms.try_emplace(sname, addr);
      }
    }
    uint32_t adv = 1 + s.NumberOfAuxSymbols;
    if (adv == 0)
      break;
    i += adv;
  }

  // Second pass: externals (COMDAT-defined, __ImageBase, safe whitelist).
  for (uint32_t i = 0; i < obj.nsym;) {
    const auto &s = obj.syms[i];
    if (s.SectionNumber == IMAGE_SYM_UNDEFINED) {
      std::string sname = ReadSymbolName(s, obj.str_tab, obj.str_tab_sz);
      uintptr_t addr = 0;
      if (sname == "__ImageBase") {
        addr = reinterpret_cast<uintptr_t>(image);
      } else if (auto it = global_defined_syms.find(sname);
                 it != global_defined_syms.end()) {
        addr = it->second;
      } else if (sname == "_fltused") {
        // _fltused data integer in-image so any REL32 reference stays
        // within +-2GB and reads 1.
        if (stub_used >= max_stubs) {
          HeapDestroy(heap);
          VirtualFree(image, 0, MEM_RELEASE);
          err = "stub area exhausted";
          set_code(LoadError::ImageTooBig);
          return false;
        }
        StubSlot &slot = stub_area[stub_used++];
        std::memset(&slot, 0, sizeof(slot));
        uint32_t one = 1u;
        std::memcpy(&slot, &one, sizeof(one));
        addr = reinterpret_cast<uintptr_t>(&slot);
      } else if (void *ext = LookupSafeCoffExternal(sname.c_str())) {
        if (stub_used >= max_stubs) {
          HeapDestroy(heap);
          VirtualFree(image, 0, MEM_RELEASE);
          err = "stub area exhausted";
          set_code(LoadError::ImageTooBig);
          return false;
        }
        StubSlot &slot = stub_area[stub_used++];
        constexpr uint32_t disp =
            static_cast<uint32_t>(offsetof(StubSlot, target) - 6);
        slot.jmp_ff25[0] = 0xFF;
        slot.jmp_ff25[1] = 0x25;
        std::memcpy(&slot.jmp_ff25[2], &disp, sizeof(disp));
        slot.target = reinterpret_cast<uint64_t>(ext);
        addr = reinterpret_cast<uintptr_t>(&slot);
      }
      sym_addrs[i] = addr;
    }
    uint32_t adv = 1 + s.NumberOfAuxSymbols;
    if (adv == 0)
      break;
    i += adv;
  }

  // Apply AMD64 relocations (audit already restricted the type set).
  for (uint16_t si = 0; si < obj.nsec; ++si) {
    if (obj.secs[si].NumberOfRelocations == 0 || IsNotLoaded(obj.secs[si]))
      continue;
    if (obj.secs[si].PointerToRelocations +
            obj.secs[si].NumberOfRelocations * sizeof(IMAGE_RELOCATION) >
        obj.size) {
      HeapDestroy(heap);
      VirtualFree(image, 0, MEM_RELEASE);
      err = "truncated relocation table";
      set_code(LoadError::FileTruncated);
      return false;
    }
    const auto *rels = reinterpret_cast<const IMAGE_RELOCATION *>(
        obj.data + obj.secs[si].PointerToRelocations);
    uint8_t *sec_base = group_base(si) + sec_offsets[si];

    for (uint16_t ri = 0; ri < obj.secs[si].NumberOfRelocations; ++ri) {
      const auto &r = rels[ri];
      if (r.SymbolTableIndex >= obj.nsym) {
        HeapDestroy(heap);
        VirtualFree(image, 0, MEM_RELEASE);
        err = "relocation references an out-of-range symbol";
        set_code(LoadError::UnresolvedReloc);
        return false;
      }
      uint8_t *patch = sec_base + r.VirtualAddress;
      auto it_sym = sym_addrs.find(r.SymbolTableIndex);
      uintptr_t target = (it_sym != sym_addrs.end()) ? it_sym->second : 0;
      if (!target && r.Type != IMAGE_REL_AMD64_ABSOLUTE) {
        HeapDestroy(heap);
        VirtualFree(image, 0, MEM_RELEASE);
        err = "unresolved relocation (external failed the audit)";
        set_code(LoadError::UnresolvedReloc);
        return false;
      }

      switch (r.Type) {
      case IMAGE_REL_AMD64_ABSOLUTE:
        break;
      case IMAGE_REL_AMD64_ADDR64: {
        uint64_t val = 0;
        std::memcpy(&val, patch, sizeof(val));
        val += static_cast<uint64_t>(target);
        std::memcpy(patch, &val, sizeof(val));
        break;
      }
      case IMAGE_REL_AMD64_ADDR32NB: {
        uint32_t val = 0;
        std::memcpy(&val, patch, sizeof(val));
        int64_t disp =
            static_cast<int64_t>(target) -
            static_cast<int64_t>(reinterpret_cast<uintptr_t>(image)) +
            static_cast<int32_t>(val);
        uint32_t out_disp = static_cast<uint32_t>(disp);
        std::memcpy(patch, &out_disp, sizeof(out_disp));
        break;
      }
      case IMAGE_REL_AMD64_REL32:
      case IMAGE_REL_AMD64_REL32_1:
      case IMAGE_REL_AMD64_REL32_2:
      case IMAGE_REL_AMD64_REL32_3:
      case IMAGE_REL_AMD64_REL32_4:
      case IMAGE_REL_AMD64_REL32_5: {
        int64_t extra = static_cast<int64_t>(r.Type - IMAGE_REL_AMD64_REL32);
        int32_t addend = 0;
        std::memcpy(&addend, patch, sizeof(addend));
        uintptr_t next_ip = reinterpret_cast<uintptr_t>(patch) + 4 +
                            static_cast<uintptr_t>(extra);
        int64_t rel = static_cast<int64_t>(target) -
                      static_cast<int64_t>(next_ip) +
                      static_cast<int64_t>(addend);
        if (rel < INT32_MIN || rel > INT32_MAX) {
          HeapDestroy(heap);
          VirtualFree(image, 0, MEM_RELEASE);
          err = "REL32 relocation out of range (image too far from target)";
          set_code(LoadError::BadReloc);
          return false;
        }
        int32_t rel32 = static_cast<int32_t>(rel);
        std::memcpy(patch, &rel32, sizeof(rel32));
        break;
      }
      default:
        HeapDestroy(heap);
        VirtualFree(image, 0, MEM_RELEASE);
        err = "unsupported relocation type";
        set_code(LoadError::BadReloc);
        return false;
      }
    }
  }
  {
    LARGE_INTEGER t_now{};
    QueryPerformanceCounter(&t_now);
    env.load_journal.Record(LoadStep::Relocate,
                            QpcDeltaUs(t_map0, t_now, qpc_freq));
    t_map0 = t_now;
  }

  // Entry must exist (audit already verified when require_entry was set,
  // but re-check the mapped image for the load path).
  auto it_entry = global_defined_syms.find("DotaPluginEntry");
  if (it_entry == global_defined_syms.end()) {
    HeapDestroy(heap);
    VirtualFree(image, 0, MEM_RELEASE);
    err = "DotaPluginEntry not defined in this object";
    set_code(LoadError::MissingEntry);
    return false;
  }
  if (out_entry)
    *out_entry = reinterpret_cast<EntryFn>(it_entry->second);
  // SAM-U: манифест возможностей (`const uint64_t DotaPluginCaps`). Секции
  // уже скопированы и перемещены: значение читается из образа.
  env.declared_caps = 0;
  env.declared_caps_found = false;
  {
    auto it_caps = global_defined_syms.find(dota::coff::kManifestSymbol);
    if (it_caps != global_defined_syms.end()) {
      uint64_t v = 0;
      std::memcpy(&v, reinterpret_cast<const void *>(it_caps->second),
                  sizeof(v));
      env.declared_caps = v;
      env.declared_caps_found = true;
    }
  }
  // SAM-175: необязательные права (`const uint64_t DotaPluginCapsOptional`,
  // подмножество DotaPluginCaps). Отсутствие экспорта = всё required.
  env.declared_caps_optional = 0;
  {
    auto it_opt =
        global_defined_syms.find(dota::coff::kManifestOptionalSymbol);
    if (it_opt != global_defined_syms.end()) {
      uint64_t v = 0;
      std::memcpy(&v, reinterpret_cast<const void *>(it_opt->second),
                  sizeof(v));
      env.declared_caps_optional = v;
    }
  }
  // SAM-175 round-1: манифеста нет (legacy-объект до K-08) — считаем, что
  // плагин просит все права, кроме kCapRaw (сырость остаётся opt-in, как
  // раньше): поведение старых загрузок не меняется, гейты по declared для
  // них не срабатывают. Манифест есть — действует как написан.
  if (!env.declared_caps_found) {
    env.declared_caps =
        dota::coff::kCapKnownMask & ~dota::coff::kCapRaw;
  }
  // SAM-175: чужой бит в манифесте или optional вне required — ошибка
  // загрузки E1019 с текстом, а не тихий игнор (план K-08: «лишний cap»).
  // Предикат — dota::coff::ValidateManifestCaps (тот же код покрыт сьютом).
  {
    if (const char *bad = dota::coff::ValidateManifestCaps(
            env.declared_caps, env.declared_caps_optional)) {
      HeapDestroy(heap);
      VirtualFree(image, 0, MEM_RELEASE);
      err = bad;
      set_code(LoadError::BadManifest);
      return false;
    }
    env.declared_caps &= dota::coff::kCapKnownMask;
    env.declared_caps_optional &= dota::coff::kCapKnownMask;
  }
  // SAM-160: групповой манифест (`const char DotaPluginAbiRequires[]`).
  // Адрес в образе; текст ограниченно читается гейтом в LoadInto.
  env.abi_requires = nullptr;
  {
    auto it_req = global_defined_syms.find(dota::abi::kAbiRequiresSymbol);
    if (it_req != global_defined_syms.end())
      env.abi_requires = reinterpret_cast<const char *>(it_req->second);
  }
  // SAM-178: режимы/имя (`const uint32_t DotaPluginModes`,
  // `const char DotaPluginName[]`). Отсутствие = kModeAny / пусто (имя
  // подставит загрузчик из stem файла). Строки читаются ограниченно
  // (AbiRequiresImageView), копия имени — в env (для `f3n ps`).
  env.manifest_modes = ::fn::kModeAny;
  env.manifest_name.clear();
  {
    auto it_modes = global_defined_syms.find(dota::coff::kManifestModesSymbol);
    if (it_modes != global_defined_syms.end()) {
      // SAM-178: crafted symbol near the image end must not read past it.
      const uintptr_t maddr = it_modes->second;
      const uintptr_t mbase = reinterpret_cast<uintptr_t>(image);
      if (maddr < mbase ||
          maddr + sizeof(uint32_t) > mbase + alloc_size) {
        HeapDestroy(heap);
        VirtualFree(image, 0, MEM_RELEASE);
        err = "plugin manifest modes symbol outside image (DotaPluginModes)";
        set_code(LoadError::BadManifest);
        return false;
      }
      uint32_t v = 0;
      std::memcpy(&v, reinterpret_cast<const void *>(maddr), sizeof(v));
      env.manifest_modes = v;
    }
    auto it_name = global_defined_syms.find(dota::coff::kManifestNameSymbol);
    if (it_name != global_defined_syms.end()) {
      std::string_view v = host::AbiRequiresImageView(
          reinterpret_cast<const char *>(it_name->second), image, alloc_size,
          256);
      bool ok = !v.empty();
      for (char c : v)
        if (!::fn::detail_manifest::IsDepNameChar(c)) {
          ok = false;
          break;
        }
      if (ok)
        env.manifest_name.assign(v.data(), v.size());
    }
    // NOTE: DotaPluginDeps is consumed only pre-load (PreReadObjManifest for
    // the dependency order); no post-load copy is kept.
  }
  // SAM-178: чужой бит режимов — E1019 (предикат покрыт сьютом, как caps).
  {
    if (const char *bad =
            dota::coff::ValidateManifestModes(env.manifest_modes)) {
      HeapDestroy(heap);
      VirtualFree(image, 0, MEM_RELEASE);
      err = bad;
      set_code(LoadError::BadManifest);
      return false;
    }
  }
  // SAM-191: стратегия супервизии (`const uint32_t DotaPluginRestart`).
  // Отсутствие = OneForOne; чужое значение — E1019, как режимы выше.
  env.restart_strategy = 0;
  {
    auto it_rs = global_defined_syms.find(dota::coff::kManifestRestartSymbol);
    if (it_rs != global_defined_syms.end()) {
      // Crafted symbol near the image end must not read past it (same shape
      // as DotaPluginModes above).
      const uintptr_t raddr = it_rs->second;
      const uintptr_t rbase = reinterpret_cast<uintptr_t>(image);
      if (raddr < rbase ||
          raddr + sizeof(uint32_t) > rbase + alloc_size) {
        HeapDestroy(heap);
        VirtualFree(image, 0, MEM_RELEASE);
        err = "plugin manifest restart symbol outside image (DotaPluginRestart)";
        set_code(LoadError::BadManifest);
        return false;
      }
      uint32_t v = 0;
      std::memcpy(&v, reinterpret_cast<const void *>(raddr), sizeof(v));
      if (const char *bad = dota::coff::ValidateManifestRestart(v)) {
        HeapDestroy(heap);
        VirtualFree(image, 0, MEM_RELEASE);
        err = bad;
        set_code(LoadError::BadManifest);
        return false;
      }
      env.restart_strategy = v;
    }
  }
  // SAM-230: издание API (`const uint32_t DotaPluginEdition`, V-03).
  // Отсутствие экспорта = legacy (0): грузится как раньше, без гейта.
  // Значение читается здесь (образ ещё доступен), проверяется в LoadInto
  // до выполнения кода (см. EditionGateCheck ниже).
  env.manifest_edition = 0;
  env.manifest_edition_found = false;
  {
    auto it_ed =
        global_defined_syms.find(dota::coff::kManifestEditionSymbol);
    if (it_ed != global_defined_syms.end()) {
      // Crafted symbol near the image end must not read past it (same shape
      // as DotaPluginModes/DotaPluginRestart above).
      const uintptr_t eaddr = it_ed->second;
      const uintptr_t ebase = reinterpret_cast<uintptr_t>(image);
      if (eaddr < ebase ||
          eaddr + sizeof(uint32_t) > ebase + alloc_size) {
        HeapDestroy(heap);
        VirtualFree(image, 0, MEM_RELEASE);
        err = "plugin manifest edition symbol outside image (DotaPluginEdition)";
        set_code(LoadError::BadManifest);
        return false;
      }
      uint32_t v = 0;
      std::memcpy(&v, reinterpret_cast<const void *>(eaddr), sizeof(v));
      env.manifest_edition = v;
      env.manifest_edition_found = true;
    }
  }
  // SAM-204: звенья конвейера приказов (`const char DotaPluginOrderLinks[]`,
  // грамматика fn::CheckManifest). Отсутствие/пусто = звеньев нет (legacy).
  // Читается и валидируется ДО OnLoad: код плагина с битым манифестом не
  // выполняется. Копия — в env для `f3n ps` (порядок виден без выполнения
  // кода); гейт — CheckManifestLinks против ВЫДАННЫХ хостом caps
  // (env.capabilities уже назначен): глобальные/движковые звенья без гранта,
  // дубликаты и циклы — BadManifest до выполнения кода.
  env.manifest_order_links.clear();
  {
    auto it_links =
        global_defined_syms.find(dota::coff::kManifestOrderLinksSymbol);
    if (it_links != global_defined_syms.end()) {
      std::string_view v = host::AbiRequiresImageView(
          reinterpret_cast<const char *>(it_links->second), image, alloc_size,
          1024);
      if (const char *bad = dota::coff::ValidateManifestOrderLinks(v)) {
        HeapDestroy(heap);
        VirtualFree(image, 0, MEM_RELEASE);
        err = bad;
        set_code(LoadError::BadManifest);
        return false;
      }
      if (!v.empty()) {
        env.manifest_order_links.assign(v.data(), v.size());
        // M-13/M-18/M-22: гейт по ВЫДАННЫМ хостом caps (env.capabilities —
        // грант уже назначен выше), а не по самодекларации манифеста
        // (legacy-синтез declared_caps из kKnownMask включал бы kCapIntercept
        // каждому). Циклы/дубликаты — тоже здесь, до выполнения кода.
        const dota::order_pipe::ManifestLinksVerdict gate =
            dota::order_pipe::CheckManifestLinks<dota::order_pipe::OrderCtx>(
                env.manifest_order_links, env.capabilities,
                /*is_host=*/false);
        if (gate.error != nullptr) {
          HeapDestroy(heap);
          VirtualFree(image, 0, MEM_RELEASE);
          err = gate.error;
          set_code(LoadError::BadManifest);
          return false;
        }
      }
    }
  }

  // W^X: code RX, data RW without execute, const RO after relocations.
  // The layout guarantees page-aligned group bases, so no page is both
  // writable and executable afterwards. The audit rejects W+X sections, so
  // the rw group holds no executable code. The heap stays RW (quota
  // allocations live there).
  DWORD old_prot = 0;
  if (exec_total > 0) {
    if (!VirtualProtect(exec_bytes, exec_total, PAGE_EXECUTE_READ, &old_prot)) {
      HeapDestroy(heap);
      VirtualFree(image, 0, MEM_RELEASE);
      err = "failed to protect executable pages (RX)";
      set_code(LoadError::ProtectFailed);
      return false;
    }
  }
  if (ro_size > 0) {
    if (!VirtualProtect(ro_bytes, ro_size, PAGE_READONLY, &old_prot)) {
      HeapDestroy(heap);
      VirtualFree(image, 0, MEM_RELEASE);
      err = "failed to protect read-only pages";
      set_code(LoadError::ProtectFailed);
      return false;
    }
  }
  if (rw_size > 0) {
    if (!VirtualProtect(rw_bytes, rw_size, PAGE_READWRITE, &old_prot)) {
      HeapDestroy(heap);
      VirtualFree(image, 0, MEM_RELEASE);
      err = "failed to protect data pages (RW)";
      set_code(LoadError::ProtectFailed);
      return false;
    }
  }
  {
    LARGE_INTEGER t_now{};
    QueryPerformanceCounter(&t_now);
    env.load_journal.Record(LoadStep::Protect,
                            QpcDeltaUs(t_map0, t_now, qpc_freq));
  }

  FlushInstructionCache(GetCurrentProcess(), image, alloc_size);

  // Register the image's .pdata unwind table with the OS so that SEH
  // exceptions raised inside plugin code propagate through COFF frames to
  // the host's __try handlers (without registration the unwinder cannot
  // walk the manually mapped image and any plugin AV is uncatchable).
  {
    std::vector<RUNTIME_FUNCTION> collected;
    for (uint16_t i = 0; i < obj.nsec; ++i) {
      char sname[9]{};
      std::memcpy(sname, obj.secs[i].Name, 8);
      if (std::strncmp(sname, ".pdata", 6) != 0)
        continue;
      const auto *arr = reinterpret_cast<const RUNTIME_FUNCTION *>(
          group_base(i) + sec_offsets[i]);
      size_t count = obj.secs[i].SizeOfRawData / sizeof(RUNTIME_FUNCTION);
      for (size_t k = 0; k < count; ++k) {
        if (arr[k].BeginAddress == 0 ||
            arr[k].BeginAddress >= arr[k].EndAddress)
          continue;
        if (arr[k].EndAddress > alloc_size)
          continue;
        if (arr[k].UnwindData >= alloc_size)
          continue;
        collected.push_back(arr[k]);
      }
    }
    std::sort(collected.begin(), collected.end(),
              [](const RUNTIME_FUNCTION &a, const RUNTIME_FUNCTION &b) {
                return a.BeginAddress < b.BeginAddress;
              });
    collected.erase(
        std::unique(collected.begin(), collected.end(),
                    [](const RUNTIME_FUNCTION &a, const RUNTIME_FUNCTION &b) {
                      return a.BeginAddress == b.BeginAddress &&
                             a.EndAddress == b.EndAddress &&
                             a.UnwindData == b.UnwindData;
                    }),
        collected.end());
    if (!collected.empty()) {
      auto *table = new (std::nothrow) RUNTIME_FUNCTION[collected.size()];
      if (table) {
        std::memcpy(table, collected.data(),
                    collected.size() * sizeof(RUNTIME_FUNCTION));
        if (RtlAddFunctionTable(table, static_cast<DWORD>(collected.size()),
                                reinterpret_cast<DWORD64>(image))) {
          out.func_table = table;
          out.func_table_count = static_cast<uint32_t>(collected.size());
        } else {
          delete[] table;
          OutputDebugStringA(
              "[Fentanyl] RtlAddFunctionTable failed; plugin AVs stay "
              "uncatchable for this module\n");
        }
      }
    }
  }

  // SAM-217 U-03: COFF section map + address->file:line map from .debug$S
  // (CV_SIGNATURE_C13: DEBUG_S_LINES/STRINGTABLE/FILECHKSMS). Best-effort:
  // malformed or absent debug records leave the map empty, never fail load.
  {
    const uintptr_t img = reinterpret_cast<uintptr_t>(image);
    auto rd16 = [](const uint8_t *p) {
      uint16_t v = 0;
      std::memcpy(&v, p, 2);
      return v;
    };
    auto rd32 = [](const uint8_t *p) {
      uint32_t v = 0;
      std::memcpy(&v, p, 4);
      return v;
    };
    constexpr size_t kMaxSectionRows = 256;
    for (uint16_t i = 0;
         i < obj.nsec && out.sections.size() < kMaxSectionRows; ++i) {
      if (IsNotLoaded(obj.secs[i]) || obj.secs[i].SizeOfRawData == 0)
        continue;
      char sn[9]{};
      std::memcpy(sn, obj.secs[i].Name, 8);
      CoffLoader::SectionMapEntry e{};
      e.name = std::string(sn, strnlen(sn, 8));
      e.rva = static_cast<uint64_t>(sec_addr(i, 0) - img);
      e.size = obj.secs[i].SizeOfRawData;
      out.sections.push_back(std::move(e));
    }
    struct Span {
      const uint8_t *p = nullptr;
      size_t n = 0;
    };
    // MSVC /Z7 emits one .debug$S per COMDAT function: line-only sections
    // reference the shared string/checksum tables in the main .debug$S.
    // Keep every section copy alive while resolving those references.
    struct DebugSec {
      std::vector<Span> lines;
      Span strings{};
      Span checksums{};
    };
    std::vector<std::vector<uint8_t>> debug_blobs;
    std::vector<DebugSec> debug_secs;
    Span global_strings{}, global_checksums{};
    for (uint16_t i = 0; i < obj.nsec; ++i) {
      const auto &sec = obj.secs[i];
      // .debug$S is discardable (never mapped) but stays in the raw object.
      if (sec.SizeOfRawData < 8 || sec.PointerToRawData == 0)
        continue;
      char sn[9]{};
      std::memcpy(sn, sec.Name, 8);
      sn[8] = '\0';
      if (std::strncmp(sn, ".debug$S", 8) != 0)
        continue;
      if (static_cast<uint64_t>(sec.PointerToRawData) +
              sec.SizeOfRawData >
          obj.size)
        continue;
      const uint8_t *dbg = obj.data + sec.PointerToRawData;
      const size_t dsz = sec.SizeOfRawData;
      std::vector<uint8_t> dbgbuf(dbg, dbg + dsz);
      // In an object the fragment offset/segment and NameIndex fields are
      // relocation targets (fixed by the linker); apply SECREL/SECTION
      // fixups on the copy so unlinked .obj records resolve.
      if (sec.NumberOfRelocations != 0 && sec.PointerToRelocations != 0 &&
          sec.NumberOfRelocations <= 4096 &&
          static_cast<uint64_t>(sec.PointerToRelocations) +
                  static_cast<uint64_t>(sec.NumberOfRelocations) *
                      sizeof(IMAGE_RELOCATION) <=
              obj.size) {
        const auto *rels = reinterpret_cast<const IMAGE_RELOCATION *>(
            obj.data + sec.PointerToRelocations);
        for (uint16_t ri = 0; ri < sec.NumberOfRelocations; ++ri) {
          const auto &r = rels[ri];
          if (r.SymbolTableIndex >= obj.nsym)
            continue;
          const auto &sym = obj.syms[r.SymbolTableIndex];
          if (r.Type == 0x000Au) { // IMAGE_REL_AMD64_SECTION
            if (static_cast<uint64_t>(r.VirtualAddress) + 2 > dsz)
              continue;
            const uint16_t add = rd16(dbgbuf.data() + r.VirtualAddress);
            const uint16_t v =
                static_cast<uint16_t>(sym.SectionNumber) + add;
            std::memcpy(dbgbuf.data() + r.VirtualAddress, &v, 2);
          } else if (r.Type == 0x000Bu) { // IMAGE_REL_AMD64_SECREL
            if (static_cast<uint64_t>(r.VirtualAddress) + 4 > dsz)
              continue;
            const uint32_t add = rd32(dbgbuf.data() + r.VirtualAddress);
            const uint32_t v = sym.Value + add;
            std::memcpy(dbgbuf.data() + r.VirtualAddress, &v, 4);
          }
        }
      }
      if (dsz < 4 || rd32(dbgbuf.data()) != 4u) // CV_SIGNATURE_C13
        continue;
      debug_blobs.push_back(std::move(dbgbuf));
      const uint8_t *bp = debug_blobs.back().data();
      DebugSec ds{};
      size_t off = 4;
      while (off + 8 <= dsz) {
        const uint32_t kind = rd32(bp + off);
        const uint32_t len = rd32(bp + off + 4);
        off += 8;
        if (len > dsz - off)
          break;
        Span sp{bp + off, len};
        if (kind == 0xF3u) // DEBUG_S_STRINGTABLE
          ds.strings = sp;
        else if (kind == 0xF4u) // DEBUG_S_FILECHKSMS
          ds.checksums = sp;
        else if (kind == 0xF2u) // DEBUG_S_LINES
          ds.lines.push_back(sp);
        off += (static_cast<size_t>(len) + 3u) & ~size_t{3};
      }
      if (ds.strings.p != nullptr)
        global_strings = ds.strings;
      if (ds.checksums.p != nullptr)
        global_checksums = ds.checksums;
      debug_secs.push_back(std::move(ds));
    }
    constexpr size_t kMaxLineRows = 1024;
    for (const DebugSec &ds : debug_secs) {
      if (out.lines.size() >= kMaxLineRows)
        break;
      const Span use_strings = ds.strings.p ? ds.strings : global_strings;
      const Span use_checksums =
          ds.checksums.p ? ds.checksums : global_checksums;
      if (use_strings.p == nullptr || use_checksums.p == nullptr)
        continue;
      for (const Span &ls : ds.lines) {
        const uint8_t *p2 = ls.p;
        const uint8_t *end = ls.p + ls.n;
        if (static_cast<size_t>(end - p2) < 12)
          continue;
        const uint32_t frag_off = rd32(p2);
        const uint16_t frag_seg = rd16(p2 + 4);
        const uint16_t frag_flags = rd16(p2 + 6);
        const uint32_t frag_size = rd32(p2 + 8);
        p2 += 12;
        if (frag_seg == 0 || frag_seg > obj.nsec ||
            IsNotLoaded(obj.secs[frag_seg - 1]))
          continue;
        const uintptr_t frag_base =
            sec_addr(static_cast<uint16_t>(frag_seg - 1), frag_off);
        if (frag_base < img)
          continue;
        const bool have_cols = (frag_flags & 1u) != 0;
        while (p2 + 12 <= end && out.lines.size() < kMaxLineRows) {
          const uint32_t name_idx = rd32(p2);
          const uint32_t num_lines = rd32(p2 + 4);
          const uint32_t block_size = rd32(p2 + 8);
          p2 += 12;
          if (block_size < 12 ||
              block_size - 12 > static_cast<size_t>(end - p2))
            break;
          const size_t body = block_size - 12u;
          const size_t need =
              static_cast<size_t>(num_lines) * (have_cols ? 12u : 8u);
          if (need > body) {
            p2 += body;
            continue;
          }
          const uint8_t *lines_ptr = p2;
          p2 += body;
          if (num_lines == 0)
            continue;
          uint32_t raw_name = 0;
          if (use_checksums.n >= 4 && name_idx <= use_checksums.n - 4)
            raw_name = rd32(use_checksums.p + name_idx);
          std::string file;
          if (raw_name < use_strings.n) {
            const char *str =
                reinterpret_cast<const char *>(use_strings.p + raw_name);
            const size_t maxn = use_strings.n - raw_name;
            const size_t fn = strnlen(str, maxn);
            if (fn > 0 && fn < maxn && fn < 160)
              file.assign(str, fn);
          }
          if (file.empty())
            continue;
          for (uint32_t k = 0;
               k < num_lines && out.lines.size() < kMaxLineRows; ++k) {
            const uint32_t lo = rd32(lines_ptr + k * 8);
            const uint32_t lf = rd32(lines_ptr + k * 8 + 4);
            uint32_t next = (k + 1 < num_lines)
                                ? rd32(lines_ptr + (k + 1) * 8)
                                : frag_size;
            if (next <= lo)
              next = lo + 1;
            CoffLoader::LineMapEntry le{};
            le.rva = static_cast<uint64_t>((frag_base - img) + lo);
            le.size = next - lo;
            le.file = file;
            le.line = lf & 0xFFFFFFu;
            if (le.line != 0)
              out.lines.push_back(std::move(le));
          }
        }
      }
    }
  }

  out.heap = heap;
  out.image_base = image;
  out.image_size = alloc_size;
  out.callbacks = {};
  return true;
}

// Map + audit + protect + enter. On any failure the module is fully torn
// down, err carries an E1xxx code, and the journal stops at the failed step.
// success_token records the Jobs owner token when the plugin enqueues work
// (wired through the API copy at entry time). read_us is the file-read time
// measured by the caller (the journal starts after the read, so it is passed
// in to keep every step on record, K-04).
bool LoadInto(const std::vector<uint8_t> &raw, CoffEnvironment &env,
              CoffLoader::LoadedCoff &out, std::string &err,
              LoadError *out_code, uint64_t read_us) {
  out = {};
  env.load_journal.Reset();
  env.load_journal.Record(LoadStep::ReadFile, read_us);
  LARGE_INTEGER qpc_freq{};
  QueryPerformanceFrequency(&qpc_freq);
  LARGE_INTEGER t0{};
  QueryPerformanceCounter(&t0);
  auto set_code = [&](LoadError c) {
    if (out_code)
      *out_code = c;
  };
  // CloseOwner is a safe no-op for owners with no live objects, so every
  // failure path below runs it: anything the entry/OnLoad tracked before
  // failing is released, and the manager never keeps a dead owner. Owner 0
  // is the legacy static path (no PluginProcess): nothing is tracked there,
  // so closing it could only hit somebody else's live owner-0 entry.
  auto fail = [&](LoadError c, const std::string &msg) {
    err = WithLoadCode(c, msg);
    set_code(c);
    SetLastErrorStr(err);
    if (env.module_id != 0)
      KernelObjects().CloseOwner(env.module_id);
    SweepQuotaForModule(&env);
    PrintLoadJournal(env, false, c);
    // SAM-178: every failed load is one journal event (K-16).
    HostJournal().Record(CurrentTickCount(), CoreEvent::Load, env.module_id,
                         static_cast<uint32_t>(c));
  };
  ParsedObj obj{};
  if (!ParseObjBytes(raw.data(), raw.size(), obj, err)) {
    fail(LoadError::FileTruncated, err);
    FreeMappedImage(out);
    return false;
  }
  {
    LARGE_INTEGER t1{};
    QueryPerformanceCounter(&t1);
    env.load_journal.Record(LoadStep::Parse, QpcDeltaUs(t0, t1, qpc_freq));
    t0 = t1;
  }
  size_t xcu_slots = 0;
  {
    std::string audit_err;
    CoffLoader::AuditCode ac =
        AuditParsed(obj, true, audit_err, &xcu_slots);
    LARGE_INTEGER t1{};
    QueryPerformanceCounter(&t1);
    env.load_journal.Record(LoadStep::Audit, QpcDeltaUs(t0, t1, qpc_freq));
    t0 = t1;
    if (ac != CoffLoader::AuditCode::Ok) {
      fail(LoadErrorFromAudit(static_cast<int>(ac)), audit_err);
      FreeMappedImage(out);
      return false;
    }
  }
  if (xcu_slots > 0) {
    char note[512]{};
    std::snprintf(note, sizeof(note),
                  "[Fentanyl] COFF module '%ls': %zu .CRT$XCU slot(s) present "
                  "but never executed (dynamic init unsupported)\n",
                  env.path.c_str(), xcu_slots);
    OutputDebugStringA(note);
  }
  BuildModuleApiCopy(env);
  EntryFn entry = nullptr;
  LoadError map_code = LoadError::Ok;
  if (!MapAndProtect(obj, env, out, &entry, err, &map_code)) {
    fail(map_code, err);
    return false;
  }
  // SAM-U: kCapRaw действует, только если хост выдал бит И плагин объявил
  // его в манифесте (BuildModuleApiCopy проверяет оба). Объявленный, но не
  // выданный — пишем в журнал, вербы остаются null.
  {
    const bool granted = (env.capabilities & dota::coff::kCapRaw) != 0;
    const bool declared = (env.declared_caps & dota::coff::kCapRaw) != 0;
    if (declared && !granted) {
      char note[512]{};
      std::snprintf(note, sizeof(note),
                    "[Fentanyl] COFF module '%ls' declares kCapRaw but the "
                    "host policy does not grant it (release build or "
                    "LoadPluginEx without kCapRaw): unsafe verbs disabled\n",
                    env.path.c_str());
      OutputDebugStringA(note);
    }
    // До отображения образа манифест неизвестен (Raw и Services были
    // обнулены): пересобираем копию таблицы с учётом объявленных
    // возможностей. Пересборка идемпотентна (таблица строится из хостовой
    // заново), поэтому делаем её всегда, а не только при выданном Raw.
    BuildModuleApiCopy(env);
    LARGE_INTEGER t1{};
    QueryPerformanceCounter(&t1);
    env.load_journal.Record(LoadStep::BuildApi, QpcDeltaUs(t0, t1, qpc_freq));
    t0 = t1;
    // Entry address was resolved from the mapped image inside MapAndProtect
    // (no separate step to time).
    env.load_journal.Record(LoadStep::ResolveEntry, 0);
  }
  if (!entry) {
    fail(LoadError::MissingEntry, "DotaPluginEntry not defined in this object");
    FreeMappedImage(out);
    env.api.reset();
    return false;
  }

  dota::PluginCallbacks cb{};
  if (!CallEntrySEH(entry, env.api.get(), &cb, &env)) {
    // Record the failed step BEFORE fail() prints the journal.
    {
      LARGE_INTEGER t1{};
      QueryPerformanceCounter(&t1);
      env.load_journal.Record(LoadStep::RunEntry,
                              QpcDeltaUs(t0, t1, qpc_freq));
    }
    fail(LoadError::EntryFailed,
         "DotaPluginEntry failed (returned false, version mismatch, or "
         "crashed)");
    FreeMappedImage(out);
    env.api.reset();
    return false;
  }
  {
    LARGE_INTEGER t1{};
    QueryPerformanceCounter(&t1);
    env.load_journal.Record(LoadStep::RunEntry, QpcDeltaUs(t0, t1, qpc_freq));
    t0 = t1;
  }
  if (!cb.instance) {
    // Entry may return true after a failed instance allocation (e.g. a
    // 1-byte module quota). Calling OnLoad/OnUnload with a null instance
    // dereferences null inside plugin code; reject before any callback.
    fail(LoadError::QuotaExhausted,
         "plugin instance allocation failed (module quota exhausted)");
    FreeMappedImage(out);
    env.api.reset();
    return false;
  }
  {
    // SAM-160: единый гейт DecideTableLoad (major + групповой манифест).
    // Same major без манифеста грузится: таблица append-only.
    const std::string_view req_text =
        host::AbiRequiresImageView(env.abi_requires, out.image_base,
                                   out.image_size);
    const std::string refuse =
        host::AbiGateCheck(cb.api_version, cb.api_pin, req_text);
    if (!refuse.empty()) {
      if (cb.OnUnload)
        CallOnUnloadSEH(cb.OnUnload, cb.instance, &env);
      fail(LoadError::AbiMismatch, refuse);
      FreeMappedImage(out);
      env.api.reset();
      return false;
    }
    // SAM-230: издание API (V-03): чужое издание — отказ до OnLoad
    // с командой миграции; legacy без экспорта грузится как раньше.
    const std::string edition_refuse = host::EditionGateCheck(
        env.manifest_edition_found, env.manifest_edition);
    if (!edition_refuse.empty()) {
      if (cb.OnUnload)
        CallOnUnloadSEH(cb.OnUnload, cb.instance, &env);
      fail(LoadError::BadManifest, edition_refuse);
      FreeMappedImage(out);
      env.api.reset();
      return false;
    }
  }

  if (cb.OnLoad && !CallOnLoadSEH(cb.OnLoad, cb.instance, &env)) {
    if (cb.OnUnload)
      CallOnUnloadSEH(cb.OnUnload, cb.instance, &env);
    // Record the failed step BEFORE fail() prints the journal.
    {
      LARGE_INTEGER t1{};
      QueryPerformanceCounter(&t1);
      env.load_journal.Record(LoadStep::RunOnLoad,
                              QpcDeltaUs(t0, t1, qpc_freq));
    }
    fail(LoadError::OnLoadFailed, "plugin OnLoad failed");
    FreeMappedImage(out);
    env.api.reset();
    return false;
  }
  {
    LARGE_INTEGER t1{};
    QueryPerformanceCounter(&t1);
    if (cb.OnLoad)
      env.load_journal.Record(LoadStep::RunOnLoad,
                              QpcDeltaUs(t0, t1, qpc_freq));
  }

  // SAM-159: the process owns a Heap kernel object from here on; the quota
  // sweep on unload releases the memory, CloseOwner drops the bookkeeping.
  // Owner 0 is the legacy static path (no PluginProcess): Track* skips it,
  // so the Heap does too — otherwise the entry would outlive the module and
  // a later fail() with CloseOwner(0) could close a live module's entry.
  if (env.module_id != 0)
    KernelObjects().Create(KernelObjectType::Heap, env.module_id,
                           env.module_id,
                           KernelObjectName(&env, KernelObjectType::Heap,
                                            env.module_id)
                               .c_str());
  out.callbacks = cb;
  set_code(LoadError::Ok);
  // RegisterImage lands before the print so the success report shows the
  // whole chain (K-04); the slot publish itself follows in the caller and is
  // a pointer-sized, untimed step.
  env.load_journal.Record(LoadStep::RegisterImage, 0);
  PrintLoadJournal(env, true, LoadError::Ok);
  // SAM-178: every successful load is one journal event (K-16).
  HostJournal().Record(CurrentTickCount(), CoreEvent::Load, env.module_id,
                       static_cast<uint32_t>(LoadError::Ok));
  return true;
}

} // namespace

// Release an OS-registered unwind table, if any.
void UnregisterFuncTable(CoffLoader::LoadedCoff &image) noexcept {
  if (image.func_table) {
    RtlDeleteFunctionTable(static_cast<PRUNTIME_FUNCTION>(image.func_table));
    delete[] static_cast<RUNTIME_FUNCTION *>(image.func_table);
    image.func_table = nullptr;
    image.func_table_count = 0;
  }
}

// Free a mapped image: unregister unwind info first, then heap + pages.
void FreeMappedImage(CoffLoader::LoadedCoff &image) noexcept {
  UnregisterFuncTable(image);
  if (image.heap) {
    HeapDestroy(image.heap);
    image.heap = nullptr;
  }
  if (image.image_base) {
    if (image.image_size != 0) {
      const auto base = reinterpret_cast<uintptr_t>(image.image_base);
      host::GetEventBus().UnsubscribeInRange(base, base + image.image_size);
    }
    VirtualFree(image.image_base, 0, MEM_RELEASE);
    image.image_base = nullptr;
  }
  image.image_size = 0;
  image.callbacks = {};
}

// --- CoffLoader ---

bool CoffLoader::Load(const std::wstring &path,
                      const dota::detail::CoreApiTable * /*api*/,
                      LoadedCoff &out) {
  // Legacy entry point: default capabilities and quota.
  out = {};
  LARGE_INTEGER read_freq{};
  QueryPerformanceFrequency(&read_freq);
  LARGE_INTEGER read_t0{};
  QueryPerformanceCounter(&read_t0);
  HANDLE hfile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                             nullptr, OPEN_EXISTING, 0, nullptr);
  if (hfile == INVALID_HANDLE_VALUE)
    return false;
  LARGE_INTEGER fsz{};
  if (!GetFileSizeEx(hfile, &fsz) ||
      fsz.QuadPart < static_cast<LONGLONG>(sizeof(IMAGE_FILE_HEADER)) ||
      fsz.QuadPart > static_cast<LONGLONG>(kMaxObjFileBytes)) {
    CloseHandle(hfile);
    return false;
  }
  std::vector<uint8_t> raw(static_cast<size_t>(fsz.QuadPart));
  DWORD bytes_read = 0;
  bool read_ok = ReadFile(hfile, raw.data(), static_cast<DWORD>(raw.size()),
                          &bytes_read, nullptr) != FALSE;
  CloseHandle(hfile);
  LARGE_INTEGER read_t1{};
  QueryPerformanceCounter(&read_t1);
  if (!read_ok || bytes_read != raw.size())
    return false;
  CoffEnvironment env{};
  env.capabilities = dota::coff::kCapAll;
  std::string err;
  // module_id stays 0 on the legacy static path: Track* skips owner-0
  // environments, so nothing is attributed to the manager (as before).
  LoadError code = LoadError::Ok;
  return LoadInto(raw, env, out, err, &code,
                  QpcDeltaUs(read_t0, read_t1, read_freq));
}

void CoffLoader::Unload(LoadedCoff &mod) {
  if (mod.callbacks.OnUnload) {
    PluginDispatchGuard guard;
    CallOnUnloadSEH(mod.callbacks.OnUnload, mod.callbacks.instance, nullptr);
  }
  FreeMappedImage(mod);
  // SAM-178: CoreEvent::Load covers loaded AND unloaded; the legacy free
  // path reports the unload side too (manager path below reports its own).
  HostJournal().Record(CurrentTickCount(), CoreEvent::Load, 0,
                       static_cast<uint32_t>(LoadError::Ok));
}

// --- ModuleManager ---

namespace {

// SAM-178 (plan_v3 K-01): manifest identity without executing code.
// Effective name = DotaPluginName export, else filename stem (lossy narrow).
struct PreReadManifest {
  std::string name;
  std::string deps;
  // SAM-178 (plan_v3 K-08): required caps for the per-module grant below.
  // caps_found mirrors LoadInto's legacy rule (no export = legacy plugin).
  uint64_t caps_required = 0;
  bool caps_found = false;
  // SAM-204: сырой текст DotaPluginOrderLinks (грамматика fn::CheckManifest).
  // Пусто = звеньев нет. Валидируется при загрузке (BadManifest); читатель —
  // журнал предзагрузки в LoadPluginsOrdered (порядок виден до кода).
  std::string order_links;
};

std::string NarrowStem(const std::wstring &path) {
  std::wstring stem = std::filesystem::path(path).stem().wstring();
  std::string out;
  out.reserve(stem.size());
  for (wchar_t c : stem)
    out.push_back(c < 128 ? static_cast<char>(c) : '?');
  return out;
}

// Bounded NUL-terminated string over [base, base + limit), at most cap.
std::string_view BoundedFileString(const uint8_t *base, size_t limit,
                                   size_t cap) noexcept {
  size_t n = 0;
  while (n < limit && n < cap && base[n] != '\0')
    ++n;
  return std::string_view(reinterpret_cast<const char *>(base), n);
}

bool PreReadObjManifest(const uint8_t *data, size_t size,
                        PreReadManifest &out) {
  ParsedObj obj{};
  std::string err;
  if (!ParseObjBytes(data, size, obj, err))
    return false;
  for (uint32_t i = 0; i < obj.nsym;) {
    const auto &s = obj.syms[i];
    uint32_t adv = 1 + s.NumberOfAuxSymbols;
    // Defined sections are 1..nsec only: 0 is UNDEF, negatives are
    // ABS (-1)/DEBUG (-2)/etc and must not index secs[] (else OOB read
    // on hostile .obj before load). Same shape as the audit at :715.
    if (s.SectionNumber <= 0 || s.SectionNumber > obj.nsec) {
      if (adv == 0)
        break;
      i += adv;
      continue;
    }
    std::string sname = ReadSymbolName(s, obj.str_tab, obj.str_tab_sz);
    const bool want_name = sname == dota::coff::kManifestNameSymbol;
    const bool want_deps = sname == dota::coff::kManifestDepsSymbol;
    const bool want_caps = sname == dota::coff::kManifestSymbol;
    const bool want_links = sname == dota::coff::kManifestOrderLinksSymbol;
    if (!want_name && !want_deps && !want_caps && !want_links) {
      if (adv == 0)
        break;
      i += adv;
      continue;
    }
    // Defined const data only: BSS (no raw bytes) reads as absent.
    const auto &sec = obj.secs[s.SectionNumber - 1];
    const uint64_t off = static_cast<uint64_t>(sec.PointerToRawData) + s.Value;
    const size_t max_in_sec =
        (sec.PointerToRawData != 0 && s.Value <= sec.SizeOfRawData)
            ? sec.SizeOfRawData - s.Value
            : 0;
    const size_t max_in_file =
        (off <= size) ? size - static_cast<size_t>(off) : 0;
    const size_t limit = max_in_sec < max_in_file ? max_in_sec : max_in_file;
    if (want_caps) {
      // uint64 LE required-caps export (8 bytes must fit in section+file).
      if (limit >= sizeof(uint64_t)) {
        uint64_t v = 0;
        std::memcpy(&v, data + static_cast<size_t>(off), sizeof(v));
        out.caps_required = v;
        out.caps_found = true;
      }
      if (adv == 0)
        break;
      i += adv;
      continue;
    }
    std::string_view v =
        BoundedFileString(data + static_cast<size_t>(off), limit,
                          want_name ? 256 : 1024);
    if (want_name) {
      bool ok = !v.empty();
      for (char c : v)
        if (!::fn::detail_manifest::IsDepNameChar(c)) {
          ok = false;
          break;
        }
      if (ok)
        out.name.assign(v.data(), v.size());
    } else if (want_links) {
      out.order_links.assign(v.data(), v.size());
    } else {
      out.deps.assign(v.data(), v.size());
    }
    if (adv == 0)
      break;
    i += adv;
  }
  return true;
}

bool PreReadDllManifest(const std::wstring &path, PreReadManifest &out) {
  HMODULE h = LoadLibraryExW(path.c_str(), nullptr,
                             DONT_RESOLVE_DLL_REFERENCES);
  if (!h)
    return false;
  if (const char *pn = reinterpret_cast<const char *>(
          GetProcAddress(h, dota::coff::kManifestNameSymbol))) {
    std::string_view v = host::AbiRequiresView(pn, 256);
    bool ok = !v.empty();
    for (char c : v)
      if (!::fn::detail_manifest::IsDepNameChar(c)) {
        ok = false;
        break;
      }
    if (ok)
      out.name.assign(v.data(), v.size());
  }
  if (const char *pd = reinterpret_cast<const char *>(
          GetProcAddress(h, dota::coff::kManifestDepsSymbol))) {
    std::string_view v = host::AbiRequiresView(pd, 1024);
    out.deps.assign(v.data(), v.size());
  }
  // SAM-204: звенья конвейера (сырой текст; валидируется при загрузке).
  if (const char *pl = reinterpret_cast<const char *>(
          GetProcAddress(h, dota::coff::kManifestOrderLinksSymbol))) {
    std::string_view v = host::AbiRequiresView(pl, 1024);
    out.order_links.assign(v.data(), v.size());
  }
  // SAM-178 (plan_v3 K-08): same required-caps pre-read as the .obj path
  // above, for the per-module services grant in LoadPluginsOrdered.
  if (const auto *pc = reinterpret_cast<const uint64_t *>(
          GetProcAddress(h, dota::coff::kManifestSymbol))) {
    out.caps_required = *pc;
    out.caps_found = true;
  }
  FreeLibrary(h);
  return true;
}

// SAM-178 fix: атрибуция сервисов DLL-загрузки (см. host_core.hpp).
// Перекрытие живёт только на время entry/OnLoad в этом потоке; RAII
// гарантирует сброс на каждом раннем выходе. Commit — успешная загрузка
// (чистка — в UnloadAll/ReloadPlugin по записи LoadedDll); без Commit
// деструктор сразу откатывает регистрации неудавшейся загрузки, как
// fail() делает CloseOwner для COFF.
struct DllServiceOwnerScope {
  uint64_t owner = 0;
  bool committed = false;
  explicit DllServiceOwnerScope(uint64_t o) : owner(o) {
    host::SetDllServiceOwner(o);
  }
  void Commit() noexcept {
    committed = true;
    host::SetDllServiceOwner(0);
  }
  ~DllServiceOwnerScope() {
    host::SetDllServiceOwner(0);
    if (!committed && owner != 0) {
      try {
        host::KernelObjects().RevokeOwner(owner);
        host::Service_UnregisterByOwner(owner);
      } catch (...) {
        // Best-effort откат: загрузка уже неуспешна.
      }
    }
  }
};

// SAM-191 review (K-09) forward declarations: определения — ниже
// (HangHoldStorageKey et al.), использования — в LoadPluginsOrdered и
// ReloadCoffAt выше по файлу. Без них MSVC падает с C3861.
std::vector<std::wstring> LoadHangHoldList();
void ClearHangHold(const std::wstring &canon);

} // namespace

bool ModuleManager::LoadPlugin(const std::wstring &path) {
  // SAM-178: the single-file path runs the same ordered pipeline (manifest
  // pre-read, Kahn, journaled steps) as a batch of one, so production loads
  // never depend on filename order even outside LoadPluginsOrdered.
  return LoadPluginsOrdered(&path, 1);
}

bool ModuleManager::LoadPluginEx(const std::wstring &path, uint64_t caps,
                                 size_t quota_limit_bytes) {
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  std::filesystem::path p(path);
  auto ext = p.extension().wstring();
  const bool is_coff =
      (ext == L".obj" || ext == L".OBJ" || ext == L".coff" || ext == L".COFF");
  const bool is_dll = (ext == L".dll" || ext == L".DLL");

  if (is_coff) {
    LARGE_INTEGER read_freq{};
    QueryPerformanceFrequency(&read_freq);
    LARGE_INTEGER read_t0{};
    QueryPerformanceCounter(&read_t0);
    HANDLE hfile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                               nullptr, OPEN_EXISTING, 0, nullptr);
    if (hfile == INVALID_HANDLE_VALUE)
      return false;
    LARGE_INTEGER fsz{};
    if (!GetFileSizeEx(hfile, &fsz) ||
        fsz.QuadPart < static_cast<LONGLONG>(sizeof(IMAGE_FILE_HEADER)) ||
        fsz.QuadPart > static_cast<LONGLONG>(kMaxObjFileBytes)) {
      CloseHandle(hfile);
      return false;
    }
    std::vector<uint8_t> raw(static_cast<size_t>(fsz.QuadPart));
    DWORD bytes_read = 0;
    bool read_ok = ReadFile(hfile, raw.data(), static_cast<DWORD>(raw.size()),
                            &bytes_read, nullptr) != FALSE;
    CloseHandle(hfile);
    LARGE_INTEGER read_t1{};
    QueryPerformanceCounter(&read_t1);
    const uint64_t read_us = QpcDeltaUs(read_t0, read_t1, read_freq);
    if (!read_ok || bytes_read != raw.size())
      return false;

    // Allocate the final stable CoffModule before LoadInto: quota records and
    // the private API copy capture &env, so moving it afterwards would leave
    // dangling owner pointers and leak/free the wrong heap.
    auto mod = std::make_unique<CoffModule>();
    mod->env.module_id = ModuleIdForPath(CanonicalPath(path));
    mod->env.path = CanonicalPath(path);
    mod->env.pdb_path = PdbPathForObj(mod->env.path);
    mod->env.generation = 1;
    mod->env.capabilities = caps;
    mod->env.quota_limit.store(
        quota_limit_bytes != 0
            ? quota_limit_bytes
            : static_cast<size_t>(dota::coff::kDefaultModuleQuotaBytes),
        std::memory_order_relaxed);
    mod->env.watched = hot_reload_enabled_;
    FileSnap snap = SnapshotFile(path);
    if (snap.valid) {
      mod->env.file_mtime = snap.mtime;
      mod->env.file_size = snap.size;
      mod->env.file_hash = snap.hash;
    }
    std::string err;
    LoadError code = LoadError::Ok;
    if (!LoadInto(raw, mod->env, mod->image, err, &code, read_us)) {
      SweepQuotaForModule(&mod->env);
      return false;
    }
    // SAM-196: this boot committed: its bytes are the rollback baseline for
    // the next reload (a failed reload reboots from memory, not from disk).
    mod->last_good_image = raw;
    mod->loaded = true;
    // SAM-159: Loading -> Ready on the kernel path (K-02). First FentanylTick
    // moves Ready modules to Running via MarkTicked.
    PluginStateTryEnter(mod->state, PluginState::Ready);
    // SAM-159: RegisterImage journal step lands in LoadInto (before its
    // success print); here only the slot publish runs.
    PublishEnvRange(*mod);
    coff_modules_.push_back(std::move(mod));
    return true;
  }

  if (is_dll) {
    std::error_code ec;
    std::filesystem::path cache_dir = p.parent_path() / L".cache";
    std::filesystem::create_directories(cache_dir, ec);
    std::wstring shadow_name = p.stem().wstring() + L".shadow_" +
                               std::to_wstring(GetTickCount64()) + L".dll";
    std::filesystem::path shadow = cache_dir / shadow_name;
    if (!CopyFileW(path.c_str(), shadow.c_str(), FALSE))
      return false;

    HMODULE hmod = LoadLibraryW(shadow.c_str());
    if (!hmod)
      return false;

    // SAM-178 fix: owner сервисов этой DLL-загрузки (домен отделён от
    // ModuleIdForPath префиксом; shadow уникален счётчиком времени).
    // Без Commit деструктор откатит регистрации неудавшейся загрузки.
    DllServiceOwnerScope dll_services(
        ModuleIdForPath(L"dll-svc-owner:" + shadow.wstring()));

    auto entry =
        reinterpret_cast<EntryFn>(GetProcAddress(hmod, "DotaPluginEntry"));
    if (!entry) {
      FreeLibrary(hmod);
      return false;
    }

    dota::PluginCallbacks cb{};
    {
      PluginDispatchGuard guard;
      if (!CallEntrySEH(entry, host_impl::GetHostApiTable(), &cb, nullptr)) {
        FreeLibrary(hmod);
        return false;
      }
    }
    if (!cb.instance) {
      FreeLibrary(hmod);
      return false;
    }
    {
      // SAM-160: единый гейт DecideTableLoad; отказ виден и в LastError,
      // а не только в отладчике.
      const auto *req = reinterpret_cast<const char *>(
          GetProcAddress(hmod, dota::abi::kAbiRequiresSymbol));
      const std::string refuse = host::AbiGateCheck(
          cb.api_version, cb.api_pin, host::AbiRequiresView(req));
      if (!refuse.empty()) {
        if (cb.OnUnload)
          CallOnUnloadSEH(cb.OnUnload, cb.instance, nullptr);
        host::SetLastErrorStr(refuse);
        OutputDebugStringA(("[Fentanyl] " + refuse + "\n").c_str());
        FreeLibrary(hmod);
        return false;
      }
    }
    // SAM-178: режимы/имя DLL (опциональные экспорты, как в COFF). Читаются
    // и проверяются ДО OnLoad: код плагина с битым манифестом не выполняется.
    // SAM-204: звенья конвейера — тот же гейт, что в COFF (читать до OnLoad,
    // битый текст/звено без прав/цикл — отказ). DLL получают полную таблицу
    // без фильтрации, поэтому эффективный грант — все известные права
    // (kCapKnownMask); EngineGuard при этом всё равно только хосту.
    // Права в тике — через RunPipeChecked поверх того же гранта.
    uint32_t dll_modes = ::fn::kModeAny;
    std::string dll_name;
    std::string dll_order_links;
    if (const auto *pm = reinterpret_cast<const uint32_t *>(
            GetProcAddress(hmod, dota::coff::kManifestModesSymbol)))
      dll_modes = *pm;
    if (const char *pl = reinterpret_cast<const char *>(
            GetProcAddress(hmod, dota::coff::kManifestOrderLinksSymbol))) {
      std::string_view v = host::AbiRequiresView(pl, 1024);
      if (const char *bad = dota::coff::ValidateManifestOrderLinks(v)) {
        host::SetLastErrorStr(bad);
        FreeLibrary(hmod);
        return false;
      }
      if (!v.empty())
        dll_order_links.assign(v.data(), v.size());
      // Единый гейт M-18 с COFF/manual-map: разбор + права + резолв/циклы.
      const dota::order_pipe::ManifestLinksVerdict gate =
          dota::order_pipe::CheckManifestLinks<dota::order_pipe::OrderCtx>(
              dll_order_links, dota::coff::kCapKnownMask,
              /*is_host=*/false);
      if (gate.error != nullptr) {
        host::SetLastErrorStr(gate.error);
        FreeLibrary(hmod);
        return false;
      }
    }
    if (const char *pn = reinterpret_cast<const char *>(
            GetProcAddress(hmod, dota::coff::kManifestNameSymbol))) {
      std::string_view v = host::AbiRequiresView(pn);
      bool ok = !v.empty();
      for (char c : v)
        if (!::fn::detail_manifest::IsDepNameChar(c)) {
          ok = false;
          break;
        }
      if (ok)
        dll_name.assign(v.data(), v.size());
    }
    if (const char *bad = dota::coff::ValidateManifestModes(dll_modes)) {
      host::SetLastErrorStr(bad);
      FreeLibrary(hmod);
      return false;
    }
    // SAM-191: стратегия супервизии едина для COFF и DLL: чужое значение —
    // отказ загрузки, как режимы выше (лестницы у DLL нет, значение не
    // хранится).
    if (const auto *pr = reinterpret_cast<const uint32_t *>(
            GetProcAddress(hmod, dota::coff::kManifestRestartSymbol))) {
      if (const char *bad = dota::coff::ValidateManifestRestart(*pr)) {
        host::SetLastErrorStr(bad);
        FreeLibrary(hmod);
        return false;
      }
    }
    // SAM-230: издание API едино для COFF и DLL (V-03): отсутствие экспорта —
    // legacy, грузится как раньше; чужое издание — отказ до OnLoad с командой
    // миграции (как режимы выше).
    {
      uint32_t dll_edition = 0;
      bool dll_edition_found = false;
      if (const auto *pe = reinterpret_cast<const uint32_t *>(
              GetProcAddress(hmod, dota::coff::kManifestEditionSymbol))) {
        dll_edition = *pe;
        dll_edition_found = true;
      }
      const std::string edition_refuse =
          host::EditionGateCheck(dll_edition_found, dll_edition);
      if (!edition_refuse.empty()) {
        host::SetLastErrorStr(edition_refuse);
        FreeLibrary(hmod);
        return false;
      }
    }
    if (cb.OnLoad) {
      PluginDispatchGuard guard;
      if (!CallOnLoadSEH(cb.OnLoad, cb.instance, nullptr)) {
        if (cb.OnUnload)
          CallOnUnloadSEH(cb.OnUnload, cb.instance, nullptr);
        FreeLibrary(hmod);
        return false;
      }
    }

    LoadedDll rec{hmod, cb, path, shadow.wstring()};
    rec.manifest_modes = dll_modes;
    rec.manifest_name = std::move(dll_name);
    rec.manifest_order_links = std::move(dll_order_links);
    rec.service_owner = dll_services.owner;
    dll_services.Commit();
    dll_modules_.push_back(std::move(rec));
    // A mode-mismatched DLL is suspended from birth (Publish filter): the
    // fast-path hint must see it without waiting for a mode switch.
    any_suspended_hint_.store(ComputeAnySuspendedLocked(),
                              std::memory_order_relaxed);
    return true;
  }

  return false;
}

// true = модуль выгружен; false = карантин (§6.4 Р7): задачи owner живы,
// образ и память плагина не тронуты, модуль остаётся загруженным —
// повторный unload/reload после завершения задач добьёт дренирование.
//
// Порядок обязателен: сначала дренирование, затем OnUnload (ровно один раз
// за выгрузку, флаг on_unload_called), затем free. OnUnload до дренирования —
// UAF (плагин освобождает состояние, на которое ссылаются ctx живых задач).
// Карантин до OnUnload возвращается с невызванным OnUnload; карантин после
// OnUnload (OnUnload сам спавнит задачу owner'а или гонка спавна между
// дренированием и free) возвращается с уже вызванным OnUnload — повторная
// попытка пропускает OnUnload и только добирает дренирование.
//
// SAM-196: forward declaration — определение ниже (перед ReloadCoffAt),
// использование — в MarkTicked выше по файлу. Без него MSVC падает с C3861.
static void RecordReloadStep(uint64_t module_id, dota::reload::ReloadStep step,
                             uint64_t duration_us);
bool ModuleManager::UnloadCoffAt(size_t index) {
  if (index >= coff_modules_.size())
    return true;
  CoffModule &mod = *coff_modules_[index];
  if (!CancelJobsByOwner(mod.env.owner_token.load(std::memory_order_relaxed)))
    return false; // карантин: OnUnload не вызван, образ и память не тронуты
  if (!mod.on_unload_called) {
    PluginDispatchGuard guard(&mod.env);
    if (mod.image.callbacks.OnUnload)
      CallOnUnloadSEH(mod.image.callbacks.OnUnload,
                      mod.image.callbacks.instance, &mod.env);
    mod.on_unload_called = true;
  }
  if (!CancelJobsByOwner(mod.env.owner_token.load(std::memory_order_relaxed)))
    return false; // карантин: выгружать образ из-под живых задач — UAF
  quarantine_retry_ms_.erase(mod.env.module_id);
  // SAM-159: kernel state hop (K-02). Reloading is kept: the slot is being
  // swapped by ReloadCoffAt, Unloading would lose that.
  const uint32_t tick = CurrentTickCount();
  if (mod.state != PluginState::Reloading &&
      PluginStateTryEnter(mod.state, PluginState::Unloading))
    HostJournal().Record(tick, CoreEvent::StateChange, mod.env.module_id,
                         static_cast<uint32_t>(PluginState::Unloading));
  SweepQuotaForModule(&mod.env);
  // Heap memory is gone via the sweep; drop its bookkeeping silently so the
  // close-all below reports only real handle leaks (K-06).
  KernelObjects().ReleaseByPayload(KernelObjectType::Heap, mod.env.module_id);
  IoFlushAll(); // SAM-179 (K-12): сброс дописок перед free
  ClearCoffOwnership(&mod.env);
  // SAM-119: нейтрализация зон до unmap — экспорт больше не читает память
  // модуля (обе метки: зоны несут owner_token или module_id как fallback).
  MarkZoneOwnerUnloaded(mod.env.owner_token.load(std::memory_order_relaxed));
  MarkZoneOwnerUnloaded(mod.env.module_id);
  RetractEnvRange(mod);
  FreeMappedImage(mod.image);
  mod.env.api.reset();
  mod.loaded = false;
  if (PluginStateTryEnter(mod.state, PluginState::Gone))
    HostJournal().Record(tick, CoreEvent::StateChange, mod.env.module_id,
                         static_cast<uint32_t>(PluginState::Gone));
  // SAM-178: Load covers loaded AND unloaded — the unload side lands here.
  HostJournal().Record(tick, CoreEvent::Load, mod.env.module_id,
                       static_cast<uint32_t>(LoadError::Ok));
  return true;
}

void ModuleManager::MarkTicked() noexcept {
  // SAM-159: first tick after load moves Ready modules to Running (K-02).
  // Kernel-only transition, called from FentanylTick.
  // SAM-178: Ready promotion immediately suspends on mode mismatch (Ready ->
  // Suspended has no table edge, so it hops through Running).
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  const uint32_t mode = host_mode_.load(std::memory_order_relaxed);
  const uint32_t tick = CurrentTickCount();
  for (auto &m : coff_modules_) {
    // SAM-196 (plan_v3 K-10, trial): an armed generation muted its order
    // verbs at reload; the mute covers exactly one full Running tick.
    if (m->reload_trial_armed && m->loaded) {
      if (m->faulted) {
        // Isolation interrupted the trial: unmute, disarm, no Trial event.
        m->env.trial_mute_orders.store(false, std::memory_order_relaxed);
        BuildModuleApiCopy(m->env);
        m->reload_trial_armed = false;
      } else if (m->state == PluginState::Running &&
                 m->env.trial_mute_orders.load(std::memory_order_relaxed)) {
        m->env.trial_mute_orders.store(false, std::memory_order_relaxed);
        BuildModuleApiCopy(m->env);
        RecordReloadStep(m->env.module_id, dota::reload::ReloadStep::Trial, 0);
        m->reload_trial_armed = false;
      }
    }
    if (!m->loaded || m->faulted)
      continue;
    if (m->state != PluginState::Ready)
      continue;
    if (!PluginStateTryEnter(m->state, PluginState::Running))
      continue;
    HostJournal().Record(tick, CoreEvent::StateChange, m->env.module_id,
                         static_cast<uint32_t>(PluginState::Running));
    // SAM-196: the reloaded generation commits here (first promotion), not
    // at the end of ReloadCoffAt: Switch opens the order-muted trial tick.
    if (m->reload_trial_armed)
      RecordReloadStep(m->env.module_id, dota::reload::ReloadStep::Switch, 0);
    const PluginState want =
        ModeTargetState(m->state, m->env.manifest_modes, mode);
    if (want != m->state && PluginStateTryEnter(m->state, want))
      HostJournal().Record(tick, CoreEvent::StateChange, m->env.module_id,
                           static_cast<uint32_t>(want));
  }
  // The Ready->Running hop above can suspend on mode mismatch: refresh the
  // Publish fast-path hint while still under mtx_.
  any_suspended_hint_.store(ComputeAnySuspendedLocked(),
                            std::memory_order_relaxed);
}

uint32_t ModuleManager::GetHostMode() const noexcept {
  return host_mode_.load(std::memory_order_relaxed);
}

void ModuleManager::SetHostMode(uint32_t mode) {
  // Single known bit only; anything else (Any, multi-bit, unknown) is a
  // no-op — the host owns the mode, plugins only observe it.
  if (mode == 0 || (mode & (mode - 1)) != 0 ||
      (mode & ::fn::kModeKnownMask) == 0)
    return;
  LARGE_INTEGER freq{};
  QueryPerformanceFrequency(&freq);
  LARGE_INTEGER t0{};
  QueryPerformanceCounter(&t0);
  dota::ModeChangedPayload payload{};
  uint64_t us = 0;
  {
    std::lock_guard<std::recursive_mutex> lock(mtx_);
    if (mode == host_mode_.load(std::memory_order_relaxed))
      return;
    payload.prev_mode = host_mode_.load(std::memory_order_relaxed);
    payload.mode = mode;
    host_mode_.store(mode, std::memory_order_relaxed);
    const uint32_t tick = CurrentTickCount();
    for (auto &m : coff_modules_) {
      if (!m->loaded || m->faulted)
        continue;
      const PluginState want =
          ModeTargetState(m->state, m->env.manifest_modes, mode);
      if (want != m->state && PluginStateTryEnter(m->state, want))
        HostJournal().Record(tick, CoreEvent::StateChange, m->env.module_id,
                             static_cast<uint32_t>(want));
    }
    // Mode switch is the Suspended entry path: refresh the Publish
    // fast-path hint (COFF states and DLL mode masks) under the same lock.
    any_suspended_hint_.store(ComputeAnySuspendedLocked(),
                              std::memory_order_relaxed);
    // SAM-178: BootLog has no internal lock; the mode switch record lands
    // here under mtx_ like every LoadPluginsOrdered step, never beside it.
    LARGE_INTEGER t1{};
    QueryPerformanceCounter(&t1);
    us = QpcDeltaUs(t0, t1, freq);
    HostBootLog().Record(BootStep::EnterMode, us, BootStatus::Ran);
  }
  HostJournal().Record(CurrentTickCount(), CoreEvent::Boot, 0,
                       static_cast<uint32_t>(BootStep::EnterMode), us);
  GetEventBus().Publish(dota::Topic::OnModeChanged, &payload, sizeof(payload));
}

bool ModuleManager::LoadPluginsOrdered(const std::wstring *paths,
                                       size_t count) {
  if (count != 0 && !paths)
    return false;
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  BootLog &bl = HostBootLog();
  const uint32_t tick = CurrentTickCount();
  LARGE_INTEGER freq{};
  QueryPerformanceFrequency(&freq);
  auto stamp_us = [&](LARGE_INTEGER from) {
    LARGE_INTEGER now{};
    QueryPerformanceCounter(&now);
    return QpcDeltaUs(from, now, freq);
  };
  // Step 1 (K-01.3): read manifests without executing code.
  LARGE_INTEGER t0{};
  QueryPerformanceCounter(&t0);
  std::vector<PreReadManifest> mans;
  mans.reserve(count);
  for (size_t k = 0; k < count; ++k) {
    PreReadManifest m;
    std::wstring ext = std::filesystem::path(paths[k]).extension().wstring();
    for (auto &c : ext)
      if (c >= L'A' && c <= L'Z')
        c = static_cast<wchar_t>(c + (L'a' - L'A'));
    if (ext == L".obj" || ext == L".coff") {
      HANDLE hfile = CreateFileW(paths[k].c_str(), GENERIC_READ,
                                 FILE_SHARE_READ, nullptr, OPEN_EXISTING, 0,
                                 nullptr);
      if (hfile != INVALID_HANDLE_VALUE) {
        LARGE_INTEGER fsz{};
        if (GetFileSizeEx(hfile, &fsz) &&
            fsz.QuadPart >=
                static_cast<LONGLONG>(sizeof(IMAGE_FILE_HEADER)) &&
            fsz.QuadPart <= static_cast<LONGLONG>(kMaxObjFileBytes)) {
          std::vector<uint8_t> raw(static_cast<size_t>(fsz.QuadPart));
          DWORD bytes_read = 0;
          if (ReadFile(hfile, raw.data(), static_cast<DWORD>(raw.size()),
                       &bytes_read, nullptr) != FALSE &&
              bytes_read == raw.size())
            PreReadObjManifest(raw.data(), raw.size(), m);
        }
        CloseHandle(hfile);
      }
      // Unreadable files keep the empty manifest: LoadPluginEx below fails
      // loudly with the file error, the order step stays silent.
    } else if (ext == L".dll") {
      PreReadDllManifest(paths[k], m);
    }
    if (m.name.empty())
      m.name = NarrowStem(paths[k]);
    mans.push_back(std::move(m));
  }
  // SAM-204: порядок звеньев виден ДО выполнения кода — предзагруженный
  // текст уходит в отладочный журнал здесь (читатель
  // PreReadManifest.order_links); после загрузки тот же порядок — в `f3n ps`
  // (поле order_links). Плагинов без звеньев журнал не спамит.
  for (const auto &m : mans) {
    if (!m.order_links.empty())
      OutputDebugStringA(("[Fentanyl] order links (pre-load) '" + m.name +
                           "': " + m.order_links + "\n")
                              .c_str());
  }
  const uint64_t read_us = stamp_us(t0);
  bl.Record(BootStep::ReadManifests, read_us, BootStatus::Ran);
  HostJournal().Record(tick, CoreEvent::Boot, 0,
                       static_cast<uint32_t>(BootStep::ReadManifests), read_us);
  // Step 2 (K-01.4): dependency order. Cycle among known modules refuses
  // the whole batch with the cycle members named (E1019).
  QueryPerformanceCounter(&t0);
  std::vector<ManifestNode> nodes;
  nodes.reserve(count);
  for (const auto &m : mans)
    nodes.push_back(ManifestNode{m.name, m.deps});
  std::vector<size_t> order(count), indeg(count), queue(count);
  size_t cyc0 = 0, cyc1 = 0;
  const bool sorted = OrderByManifestDeps(
      nodes.data(), count, order.data(), indeg.data(), queue.data(), &cyc0,
      &cyc1);
  const uint64_t sort_us = stamp_us(t0);
  bl.Record(BootStep::SortDeps, sort_us,
            sorted ? BootStatus::Ran : BootStatus::Failed);
  HostJournal().Record(tick, CoreEvent::Boot, 0,
                       static_cast<uint32_t>(BootStep::SortDeps), sort_us);
  if (!sorted) {
    const std::string msg = std::string("dependency cycle: ") +
                            mans[cyc0].name + " <-> " + mans[cyc1].name +
                            " (E1019)";
    host::SetLastErrorStr(msg);
    OutputDebugStringA(("[Fentanyl] " + msg + "\n").c_str());
    return false;
  }
  // Step 3 (K-01.5): load in dependency order. Per-module grant from the
  // LoadPlugin defaults (LoadPlugin itself routes here; calling it would
  // recurse): K-08 default-No holds, so kCapServices is granted only to a
  // module whose REQUIRED DotaPluginCaps declares it (explicit issuance;
  // Optional-only is not enough - the user may withhold it, and there is no
  // user in this path). No manifest (legacy) means no required services,
  // like the old single LoadPlugin. The LoadInto gate still nulls Service_*
  // verbs for undeclared modules even when granted here.
  QueryPerformanceCounter(&t0);
  // SAM-191 review (K-09): pinned-зависание держит плагин выключенным после
  // перезапуска игры, пока пользователь его не включит. Батч пропускает
  // held-пути (ожидаемый пропуск — не ошибка батча); снимают hold ForceEnable
  // и обновление (FileChanged в ReloadCoffAt). Без игрового корня Storage
  // недоступен — список пуст, поведение как раньше.
  const std::vector<std::wstring> hang_hold = LoadHangHoldList();
  auto is_held = [&](const std::wstring &p) {
    const std::wstring canon = CanonicalPath(p);
    for (const auto &h : hang_hold)
      if (h == canon)
        return true;
    return false;
  };
  bool all_ok = true;
  for (size_t k = 0; k < count; ++k) {
    if (is_held(paths[order[k]])) {
      char note[256]{};
      std::snprintf(note, sizeof(note),
                    "[Fentanyl] LoadPluginsOrdered: '%ls' held disabled after "
                    "a hang, skipped until ForceEnable or update\n",
                    paths[order[k]].c_str());
      OutputDebugStringA(note);
      continue;
    }
    uint64_t module_caps = dota::coff::kCapDefault;
    if ((mans[order[k]].caps_required & dota::coff::kCapServices) != 0)
      module_caps |= dota::coff::kCapServices;
    if (!LoadPluginEx(paths[order[k]], module_caps,
                      static_cast<size_t>(
                          dota::coff::kDefaultModuleQuotaBytes)))
      all_ok = false;
  }
  const uint64_t load_us = stamp_us(t0);
  bl.Record(BootStep::LoadPackages, load_us,
            all_ok ? BootStatus::Ran : BootStatus::Failed);
  HostJournal().Record(tick, CoreEvent::Boot, 0,
                       static_cast<uint32_t>(BootStep::LoadPackages), load_us);
  return all_ok;
}

// SAM-178 (plan_v3 K-16/K-19, `f3n ps` задел): one JSON snapshot over live
// COFF + DLL modules. Names stay alive in `names` for the whole call;
// WritePluginPsJson only borrows them.
size_t ModuleManager::WritePsJson(char *out, size_t cap) {
  std::vector<std::string> names;
  std::vector<std::string> link_strs;
  std::vector<PsRow> rows;
  {
    std::lock_guard<std::recursive_mutex> lock(mtx_);
    const uint32_t mode = host_mode_.load(std::memory_order_relaxed);
    names.reserve(coff_modules_.size() + dll_modules_.size() +
                  manual_modules_.size());
    // Резерв заранее: указатели r.order_links живут в rows, реаллокация
    // после взятия c_str() их бы порушила (та же схема, что у names).
    link_strs.reserve(coff_modules_.size() + dll_modules_.size() +
                      manual_modules_.size());
    rows.reserve(coff_modules_.size() + dll_modules_.size() +
                 manual_modules_.size());
    for (auto &m : coff_modules_) {
      names.emplace_back(!m->env.manifest_name.empty()
                             ? m->env.manifest_name
                             : (m->image.callbacks.name != nullptr
                                    ? m->image.callbacks.name
                                    : ""));
      // SAM-204: порядок звеньев — в ps (читатель manifest_order_links).
      link_strs.emplace_back(m->env.manifest_order_links);
      PsRow r{};
      r.name = names.back().c_str();
      r.order_links = link_strs.back().c_str();
      r.state = PluginStateName(m->state);
      r.loaded = m->loaded;
      r.faulted = m->faulted;
      r.fault_code = m->fault_code;
      r.widgets = KernelObjects().LiveCountFor(m->env.module_id,
                                              KernelObjectType::MenuWidget);
      r.hooks = KernelObjects().LiveCountFor(m->env.module_id,
                                            KernelObjectType::Subscription);
      r.quota_used =
          m->env.quota_used.load(std::memory_order_relaxed);
      r.quota_limit =
          m->env.quota_limit.load(std::memory_order_relaxed);
      rows.push_back(r);
    }
    for (auto &d : dll_modules_) {
      names.emplace_back(!d.manifest_name.empty()
                             ? d.manifest_name
                             : (d.callbacks.name != nullptr ? d.callbacks.name
                                                            : ""));
      link_strs.emplace_back(d.manifest_order_links);
      PsRow r{};
      r.name = names.back().c_str();
      r.order_links = link_strs.back().c_str();
      // DLLs carry no PluginState: a mode-mismatched DLL is filtered in
      // Publish exactly like Suspended, so ps reports it honestly.
      r.state = d.faulted ? "Faulted"
                          : (::fn::ModeAllowed(d.manifest_modes, mode)
                                 ? "Running"
                                 : "Suspended");
      r.loaded = true;
      r.faulted = d.faulted;
      r.fault_code = d.fault_code;
      rows.push_back(r);
    }
    // Manual-map modules (FentanylLoadPluginManual): same mode gate as DLLs,
    // otherwise a Match-only manual plugin kept ticking in Lobby stays
    // invisible here while Publish filters it.
    for (auto &m : manual_modules_) {
      if (m.base == nullptr)
        names.emplace_back("");
      else if (!m.manifest_name.empty())
        names.emplace_back(m.manifest_name);
      else
        names.emplace_back(NarrowStem(m.path));
      link_strs.emplace_back(m.manifest_order_links);
      PsRow r{};
      r.name = names.back().c_str();
      r.order_links = link_strs.back().c_str();
      r.state = ::fn::ModeAllowed(m.manifest_modes, mode) ? "Running"
                                                           : "Suspended";
      r.loaded = m.base != nullptr;
      rows.push_back(r);
    }
  }
  return WritePluginPsJson(rows.data(), rows.size(), out, cap);
}

// SAM-217 (plan_v3 U-03): COFF-section map for the debugger: every loaded
// module with its image base + size and PDB path (windbg `sympath` / VS
// solution attach). Hex base as a string (exact for 64-bit pointers);
// unknown sizes/PDBs are 0/"". Whole rows only, valid JSON always.
namespace {
std::string WideToUtf8HangHold(const std::wstring &w);
// UTF-8, not lossy ASCII: a Cyrillic/non-Latin PDB path must stay usable in
// the windbg/VS instructions (JSON carries UTF-8).
std::string NarrowLossy(const std::wstring &w) {
  return WideToUtf8HangHold(w);
}
void EmitHex(std::string &doc, uintptr_t v) {
  char b[18]{};
  b[0] = '0';
  b[1] = 'x';
  for (int i = 0; i < 16; ++i)
    b[2 + i] = "0123456789abcdef"[(v >> (60 - i * 4)) & 0xF];
  doc.append(b, sizeof(b));
}
void EmitEscaped(std::string &doc, const std::string &s) {
  for (char c : s) {
    if (c == '"' || c == '\\') {
      doc += '\\';
      doc += c;
    } else if (static_cast<unsigned char>(c) < 0x20) {
      char b[7]{};
      std::snprintf(b, sizeof(b), "\\u%04x",
                    static_cast<unsigned>(static_cast<unsigned char>(c)));
      doc += b;
    } else {
      doc += c;
    }
  }
}
} // namespace

size_t ModuleManager::WriteDebugModulesJson(char *out, size_t cap) {
  struct SecRow {
    std::string name;
    uintptr_t base = 0;
    size_t size = 0;
  };
  struct LineRow {
    uintptr_t base = 0;
    uint32_t size = 0;
    std::string file;
    uint32_t line = 0;
  };
  struct Row {
    std::string kind;
    std::string name;
    uintptr_t base = 0;
    size_t size = 0;
    std::string pdb;
    std::vector<SecRow> sections;
    std::vector<LineRow> lines;
  };
  std::vector<Row> rows;
  {
    std::lock_guard<std::recursive_mutex> lock(mtx_);
    rows.reserve(coff_modules_.size() + dll_modules_.size() +
                 manual_modules_.size());
    for (auto &m : coff_modules_) {
      Row r{};
      r.kind = "coff";
      r.name = !m->env.manifest_name.empty()
                   ? m->env.manifest_name
                   : (!m->env.path.empty() ? NarrowStem(m->env.path) : "");
      r.base = reinterpret_cast<uintptr_t>(m->image.image_base);
      r.size = m->image.image_size;
      r.pdb = NarrowLossy(m->env.pdb_path);
      r.sections.reserve(m->image.sections.size());
      for (const auto &sc : m->image.sections) {
        SecRow sr{};
        sr.name = sc.name;
        sr.base = r.base + static_cast<uintptr_t>(sc.rva);
        sr.size = static_cast<size_t>(sc.size);
        r.sections.push_back(std::move(sr));
      }
      r.lines.reserve(m->image.lines.size());
      for (const auto &ln : m->image.lines) {
        LineRow lr{};
        lr.base = r.base + static_cast<uintptr_t>(ln.rva);
        lr.size = ln.size;
        lr.file = ln.file;
        lr.line = ln.line;
        r.lines.push_back(std::move(lr));
      }
      rows.push_back(std::move(r));
    }
    for (auto &d : dll_modules_) {
      Row r{};
      r.kind = "dll";
      r.name = !d.manifest_name.empty()
                   ? d.manifest_name
                   : (!d.original_path.empty() ? NarrowStem(d.original_path)
                                              : "");
      r.base = reinterpret_cast<uintptr_t>(d.hmod);
      rows.push_back(std::move(r));
    }
    for (auto &m : manual_modules_) {
      Row r{};
      r.kind = "manual";
      r.name = m.base != nullptr ? NarrowStem(m.path) : "";
      r.base = reinterpret_cast<uintptr_t>(m.base);
      r.size = m.image_size;
      rows.push_back(std::move(r));
    }
  }
  auto build_row = [](const Row &r, bool first) {
    std::string row(first ? "{" : ",{");
    row += "\"kind\":\"";
    row += r.kind;
    row += "\",\"name\":\"";
    EmitEscaped(row, r.name);
    row += "\",\"base\":\"";
    EmitHex(row, r.base);
    row += "\",\"size\":";
    row += std::to_string(r.size);
    row += ",\"pdb\":\"";
    EmitEscaped(row, r.pdb);
    row += "\",\"sections\":[";
    bool fs = true;
    for (const SecRow &sc : r.sections) {
      if (!fs)
        row += ',';
      fs = false;
      row += "{\"name\":\"";
      EmitEscaped(row, sc.name);
      row += "\",\"base\":\"";
      EmitHex(row, sc.base);
      row += "\",\"size\":";
      row += std::to_string(sc.size);
      row += '}';
    }
    row += "],\"lines\":[";
    bool fl = true;
    for (const LineRow &ln : r.lines) {
      if (!fl)
        row += ',';
      fl = false;
      row += "{\"base\":\"";
      EmitHex(row, ln.base);
      row += "\",\"size\":";
      row += std::to_string(ln.size);
      row += ",\"file\":\"";
      EmitEscaped(row, ln.file);
      row += "\",\"line\":";
      row += std::to_string(ln.line);
      row += '}';
    }
    row += "]}";
    return row;
  };
  std::string doc("{\"modules\":[");
  bool first = true;
  for (const Row &r : rows) {
    // Whole-row commit: measure, then append only when it fits with the
    // 2-byte tail + NUL reserved.
    std::string row = build_row(r, first);
    if (doc.size() + row.size() + 3 <= cap || out == nullptr || cap == 0) {
      doc += row;
      first = false;
    }
    // Else: drop the row (valid JSON preserved; length still counted via
    // the full rebuild below — rows are deterministic, so recompute).
  }
  doc += "]}";
  // Full length (snprintf semantics): rebuild cost is one cold-path pass.
  size_t full = 12; // {"modules":[
  bool f2 = true;
  for (const Row &r : rows) {
    full += build_row(r, f2).size();
    f2 = false;
  }
  full += 2; // ]}
  if (out && cap > 0) {
    // Rows are committed whole with the 2-byte tail + NUL reserved, so a
    // short doc only means the bare skeleton itself does not fit: emit
    // empty (never a truncated prefix) and still report the full length.
    if (doc.size() + 1 > cap) {
      out[0] = '\0';
    } else {
      std::memcpy(out, doc.data(), doc.size());
      out[doc.size()] = '\0';
    }
  }
  return full;
}

bool ModuleManager::ComputeAnySuspendedLocked() noexcept {
  const uint32_t mode = host_mode_.load(std::memory_order_relaxed);
  for (const auto &m : coff_modules_) {
    if (m->loaded && !m->faulted && m->state == PluginState::Suspended)
      return true;
  }
  for (const auto &d : dll_modules_) {
    if (!d.faulted && !::fn::ModeAllowed(d.manifest_modes, mode))
      return true;
  }
  // Manual-map modules carry no PluginState: like DLLs they are gated purely
  // by the Publish filter, so a mode-mismatched one sets the hint too.
  for (const auto &m : manual_modules_) {
    if (m.base != nullptr && !::fn::ModeAllowed(m.manifest_modes, mode))
      return true;
  }
  return false;
}

bool ModuleManager::AnySuspended() noexcept {
  // Fast path for the hot tick path: no suspended module is the common
  // case, proven by the hint without taking mtx_.
  if (!any_suspended_hint_.load(std::memory_order_relaxed))
    return false;
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  const bool any = ComputeAnySuspendedLocked();
  any_suspended_hint_.store(any, std::memory_order_relaxed);
  return any;
}

bool ModuleManager::IsSuspendedCodeAddress(const void *addr) noexcept {
  if (!addr)
    return false;
  const auto a = reinterpret_cast<uintptr_t>(addr);
  const uint32_t mode = host_mode_.load(std::memory_order_relaxed);
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  for (const auto &m : coff_modules_) {
    if (m->loaded && !m->faulted && m->state == PluginState::Suspended &&
        m->image.image_base && m->image.image_size != 0) {
      const auto base = reinterpret_cast<uintptr_t>(m->image.image_base);
      if (a >= base && a < base + m->image.image_size)
        return true;
    }
  }
  // SAM-178: DLL modules carry no PluginState, so mode gating is purely the
  // Publish filter above: a callback inside a mode-mismatched DLL is
  // suspended. HMODULE is the image base, which resolves the owner.
  // GetModuleHandleExW takes the loader lock: only call it when DLL modules
  // exist at all. The manual-map range check below runs unconditionally: an
  // early return here would blind it for the DLL-free (manual-only) case.
  if (!dll_modules_.empty()) {
    HMODULE hm = nullptr;
    if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                           reinterpret_cast<LPCWSTR>(addr), &hm) &&
        hm) {
      for (const auto &d : dll_modules_) {
        if (d.hmod == hm && !::fn::ModeAllowed(d.manifest_modes, mode))
          return true;
      }
    }
  }
  // Manual-map images are invisible to the loader, so the HMODULE lookup
  // above never finds them: range-check them directly (same gate as DLLs).
  for (const auto &m : manual_modules_) {
    if (m.base != nullptr && m.image_size != 0 &&
        !::fn::ModeAllowed(m.manifest_modes, mode)) {
      const auto base = reinterpret_cast<uintptr_t>(m.base);
      if (a >= base && a < base + m.image_size)
        return true;
    }
  }
  return false;
}

// SAM-196 (plan_v3 K-10): one kernel-journal line per reload-transaction
// step. code = dota::reload::ReloadStep, duration_us = measured step time
// (0 when the step is a state hop rather than work).
static void RecordReloadStep(uint64_t module_id, dota::reload::ReloadStep step,
                             uint64_t duration_us) {
  HostJournal().Record(CurrentTickCount(), CoreEvent::Reload, module_id,
                       static_cast<uint32_t>(step), duration_us);
}

bool ModuleManager::ReloadCoffAt(size_t index, ReloadReason reason) {
  if (index >= coff_modules_.size())
    return false;
  // SAM-191: the gate runs before any image work. FileChanged always reloads
  // (new bits are an update). Ladder restarts a faulted RestartAfterPause
  // module past its pause and reloads a healthy module plain (no counter
  // motion, e.g. the Suite 159f quarantine retry). Explicit is a host/user
  // restart decision for the same bits: it bypasses only the pause, so an
  // immediate retry (Suite 159f reload-after-fault) succeeds. MatchBoundary
  // restarts only disabled-till-match-end modules at a fresh match. Anything
  // Disabled otherwise refuses without touching the image. Success clears
  // Faulted; only FileChanged clears the ladder.
  CoffModule &gate = *coff_modules_[index];
  if (reason != ReloadReason::FileChanged && reason != ReloadReason::Force &&
      gate.faulted) {
    if (gate.recovery.broken_till_update)
      return false; // broken till update: only ForceEnable reloads
    const RecoveryAction ga = gate.last_decision.action;
    if (reason == ReloadReason::Ladder) {
      if (ga != RecoveryAction::RestartAfterPause)
        return false; // disabled till match end: waits for the boundary
      if (GetTickCount64() < gate.recover_not_before_ms)
        return false; // pause not elapsed: caller (poll) retries later
    } else if (reason == ReloadReason::MatchBoundary) {
      if (ga != RecoveryAction::DisableTillMatchEnd)
        return false; // fresh ladder / restart pauses ride the poll, not this
    } else { // Explicit: user/host restart of the same bits.
      if (ga != RecoveryAction::RestartAfterPause)
        return false; // disabled till match end / update: no silent restart
    }
  }
  std::wstring path = coff_modules_[index]->env.path;
  uint64_t module_id = coff_modules_[index]->env.module_id;
  uint32_t generation = coff_modules_[index]->env.generation + 1;
  uint64_t caps = coff_modules_[index]->env.capabilities;
  size_t quota =
      coff_modules_[index]->env.quota_limit.load(std::memory_order_relaxed);
  bool watched = coff_modules_[index]->env.watched;

  // SAM-196 (plan_v3 K-10, step 1: prepare): read the new image bytes.
  // A read failure rolls back before anything was touched: the old
  // generation is still live, the journal shows only the rollback.
  LARGE_INTEGER read_freq{};
  QueryPerformanceFrequency(&read_freq);
  LARGE_INTEGER read_t0{};
  QueryPerformanceCounter(&read_t0);
  HANDLE hfile = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ,
                             nullptr, OPEN_EXISTING, 0, nullptr);
  if (hfile == INVALID_HANDLE_VALUE) {
    RecordReloadStep(module_id, dota::reload::ReloadStep::Rollback, 0);
    return false;
  }
  LARGE_INTEGER fsz{};
  if (!GetFileSizeEx(hfile, &fsz) ||
      fsz.QuadPart < static_cast<LONGLONG>(sizeof(IMAGE_FILE_HEADER)) ||
      fsz.QuadPart > static_cast<LONGLONG>(kMaxObjFileBytes)) {
    CloseHandle(hfile);
    RecordReloadStep(module_id, dota::reload::ReloadStep::Rollback, 0);
    return false;
  }
  std::vector<uint8_t> raw(static_cast<size_t>(fsz.QuadPart));
  DWORD bytes_read = 0;
  bool read_ok = ReadFile(hfile, raw.data(), static_cast<DWORD>(raw.size()),
                          &bytes_read, nullptr) != FALSE;
  CloseHandle(hfile);
  LARGE_INTEGER read_t1{};
  QueryPerformanceCounter(&read_t1);
  const uint64_t read_us = QpcDeltaUs(read_t0, read_t1, read_freq);
  if (!read_ok || bytes_read != raw.size()) {
    RecordReloadStep(module_id, dota::reload::ReloadStep::Rollback, 0);
    return false;
  }
  RecordReloadStep(module_id, dota::reload::ReloadStep::Prepare, read_us);
  // SAM-196 (plan_v3 K-10, step 2: compat): parse + audit + a staging
  // map/entry/manifest probe of the new bytes BEFORE the old generation is
  // touched. The staging map runs next to the still-live old generation (no
  // entry call, no stash verbs, no publish), so mapping, relocation, entry
  // and manifest faults fail here with the old generation untouched. A
  // failure journals only the rollback: steps journal on completion.
  {
    LARGE_INTEGER compat_t0{};
    QueryPerformanceCounter(&compat_t0);
    ParsedObj probe{};
    std::string probe_err;
    size_t probe_xcu = 0;
    const bool probe_ok =
        ParseObjBytes(raw.data(), raw.size(), probe, probe_err) &&
        AuditParsed(probe, true, probe_err, &probe_xcu) ==
            CoffLoader::AuditCode::Ok;
    bool stage_ok = false;
    std::string stage_err;
    if (probe_ok) {
      // Scratch environment: the probe must not clobber the live manifest
      // fields, track kernel objects, or journal under the live module id.
      CoffEnvironment stage_env;
      stage_env.module_id = 0;
      stage_env.path = path;
      CoffLoader::LoadedCoff stage_image{};
      EntryFn stage_entry = nullptr;
      LoadError stage_code = LoadError::Ok;
      stage_ok = MapAndProtect(probe, stage_env, stage_image, &stage_entry,
                               stage_err, &stage_code) &&
                 stage_entry != nullptr;
      FreeMappedImage(stage_image);
      if (!stage_ok && stage_err.empty())
        stage_err = "staging map/entry probe failed";
    }
    LARGE_INTEGER compat_t1{};
    QueryPerformanceCounter(&compat_t1);
    const uint64_t compat_us = QpcDeltaUs(compat_t0, compat_t1, read_freq);
    if (!probe_ok || !stage_ok) {
      SetLastErrorStr(!probe_ok ? probe_err : stage_err);
      RecordReloadStep(module_id, dota::reload::ReloadStep::Rollback, 0);
      return false;
    }
    RecordReloadStep(module_id, dota::reload::ReloadStep::Compat, compat_us);
  }

  // SAM-159: Running/Ready/Faulted/Suspended -> Reloading on the kernel path.
  // UnloadCoffAt keeps Reloading (no Unloading hop) so the swap reads as one.
  // SAM-178: the Reloading hops bracket the quarantine window, so a stuck
  // drain is visible in the journal as Reloading without a matching Ready.
  const PluginState prev_state = coff_modules_[index]->state;
  if (!PluginStateTryEnter(coff_modules_[index]->state, PluginState::Reloading))
    return false;
  HostJournal().Record(CurrentTickCount(), CoreEvent::StateChange, module_id,
                       static_cast<uint32_t>(PluginState::Reloading));
  // SAM-196 (plan_v3 K-10, step 3: freeze): the old generation is suspended
  // on a tick boundary here (dispatch depth is zero by the caller contract)
  // and its owner jobs drain inside UnloadCoffAt.
  if (!UnloadCoffAt(index)) {
    // Карантин: старое поколение остаётся активным до дренирования.
    // Откладываем повторную попытку, чтобы опрос не вставал в дренирование
    // на каждой итерации (§6.4 Р7). Состояние откатываем к до-reload: иначе
    // слот навсегда застрянет в Reloading (повторный Reloading->Reloading
    // запрещён таблицей) и горячая перезагрузка умрёт при живом модуле.
    quarantine_retry_ms_[module_id] = GetTickCount64() + 30'000ULL;
    if (PluginStateTryEnter(coff_modules_[index]->state, prev_state))
      HostJournal().Record(CurrentTickCount(), CoreEvent::StateChange,
                           module_id, static_cast<uint32_t>(prev_state));
    RecordReloadStep(module_id, dota::reload::ReloadStep::Rollback, 0);
    return false;
  }
  quarantine_retry_ms_.erase(module_id);
  // SAM-196: the freeze completes when the old generation drained without
  // losing its state (its OnUnload stashed into the host-owned stash).
  RecordReloadStep(module_id, dota::reload::ReloadStep::Freeze, 0);

  // Reload in place into the already-stable CoffModule: quota records and the
  // private API copy must keep pointing at this exact CoffEnvironment.
  CoffModule &slot = *coff_modules_[index];
  slot.env.generation = generation;
  slot.env.capabilities = caps;
  slot.env.quota_limit.store(quota, std::memory_order_relaxed);
  slot.env.watched = watched;
  FileSnap snap = SnapshotFile(path);
  if (snap.valid) {
    slot.env.file_mtime = snap.mtime;
    slot.env.file_size = snap.size;
    slot.env.file_hash = snap.hash;
  }
  // SAM-196: snapshot the stash blob before the new generation boots. The
  // take is destructive, so the bytes go right back; the copy lets a failed
  // boot restore the old blob even when the new generation consumed it
  // (a successful restore followed by a refused entry/OnLoad).
  std::vector<uint8_t> stash_snapshot;
  if (auto *host_api = host_impl::GetHostApiTable();
      host_api && host_api->Reload_TakeState && host_api->Reload_StashState) {
    const size_t need = host_api->Reload_TakeState(nullptr, 0);
    if (need > 0 && need <= 65536) {
      stash_snapshot.resize(need);
      const size_t got = host_api->Reload_TakeState(stash_snapshot.data(),
                                                    stash_snapshot.size());
      stash_snapshot.resize((std::min)(got, stash_snapshot.size()));
      if (!stash_snapshot.empty())
        host_api->Reload_StashState(stash_snapshot.data(),
                                    stash_snapshot.size());
      else
        stash_snapshot.clear();
    }
  }
  std::string err;
  LoadError code = LoadError::Ok;
  // SAM-196 (plan_v3 K-10, step 4: transfer): the new image boots here and
  // takes over state/branches through the stash verbs in its entry/OnLoad.
  // Step 5 (switch) journals later, when MarkTicked promotes the generation
  // to Running and opens the order-muted trial tick.
  if (!LoadInto(raw, slot.env, slot.image, err, &code, read_us)) {
    // Boot failed after the old generation was unloaded: reboot the old
    // generation in place from its kept image (the disk already holds the
    // broken new bytes) and hand it the snapshotted blob. The slot is never
    // erased, so PollHotReload keeps seeing the module.
    if (auto *host_api = host_impl::GetHostApiTable();
        host_api && host_api->Reload_StashState && !stash_snapshot.empty())
      host_api->Reload_StashState(stash_snapshot.data(), stash_snapshot.size());
    if (!slot.last_good_image.empty() &&
        LoadInto(slot.last_good_image, slot.env, slot.image, err, &code, 0)) {
      slot.on_unload_called = false;
      slot.loaded = true;
      if (PluginStateTryEnter(slot.state, PluginState::Ready))
        HostJournal().Record(CurrentTickCount(), CoreEvent::StateChange,
                             slot.env.module_id,
                             static_cast<uint32_t>(PluginState::Ready));
      PublishEnvRange(slot);
      slot.faulted = false;
      slot.fault_code = 0;
      slot.fault_tick = 0;
      slot.fault_report.clear();
      slot.recover_not_before_ms = 0;
      // The old generation rebooted and consumed the stash: the transfer
      // did complete, into the old generation; the rollback closes it.
      RecordReloadStep(module_id, dota::reload::ReloadStep::Transfer, 0);
      RecordReloadStep(module_id, dota::reload::ReloadStep::Rollback, 0);
      return false;
    }
    RecordReloadStep(module_id, dota::reload::ReloadStep::Rollback, 0);
    return false;
  }
  RecordReloadStep(module_id, dota::reload::ReloadStep::Transfer, 0);
  slot.last_good_image = raw; // this boot committed: new rollback baseline
  // SAM-196 (plan_v3 K-10, trial): arm the order mute before the first
  // tick; MarkTicked journals Switch at promotion and Trial when the mute
  // clears. The mute also covers a verb table rebuilt by BuildModuleApiCopy
  // at unmute time, restoring exactly the granted set.
  slot.reload_trial_armed = true;
  slot.env.trial_mute_orders.store(true, std::memory_order_relaxed);
  NullOrderVerbs(slot.env);
  slot.on_unload_called = false; // новое поколение — новый OnUnload
  slot.loaded = true;
  // SAM-159: Reloading -> Ready; the next tick moves it to Running.
  // RegisterImage already landed in LoadInto (before its success print).
  if (PluginStateTryEnter(slot.state, PluginState::Ready))
    HostJournal().Record(CurrentTickCount(), CoreEvent::StateChange,
                         slot.env.module_id,
                         static_cast<uint32_t>(PluginState::Ready));
  PublishEnvRange(slot);
  if (reason == ReloadReason::FileChanged) {
    slot.recovery.NoteUpdated(); // new bits = plugin update: ladder clears
    // K-09: обновление — конец ожидания и для pinned-hold (ждём обновление).
    ClearHangHold(path);
  }
  // SAM-125: успешный reload гасит Faulted — плагин снова в работе.
  // Ladder/MatchBoundary/Explicit keep the counters (fresh pauses still
  // apply to the next fault in this match); only FileChanged resets them.
  slot.faulted = false;
  slot.fault_code = 0;
  slot.fault_tick = 0;
  slot.fault_report.clear();
  slot.recover_not_before_ms = 0;
  return true;
}

bool ModuleManager::ReloadPlugin(const std::wstring &path) {
  if (PluginDispatchDepth() > 0)
    return false; // plugin code on the stack: caller retries later
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  std::wstring canon = CanonicalPath(path);
  for (size_t i = 0; i < coff_modules_.size(); ++i) {
    if (coff_modules_[i]->env.path == canon) {
      // SAM-191: a changed file is an update (FileChanged, ladder clears);
      // the same file is an explicit restart decision (Explicit: Disabled
      // refuses, the ladder pause is bypassed, counters are kept).
      const FileSnap snap = SnapshotFile(canon);
      const ReloadReason reason =
          SnapChanged(snap, coff_modules_[i]->env)
              ? ReloadReason::FileChanged
              : ReloadReason::Explicit;
      return ReloadCoffAt(i, reason);
    }
  }
  // DLL path: unload + fresh load (new shadow copy).
  for (size_t i = 0; i < dll_modules_.size(); ++i) {
    std::filesystem::path p(dll_modules_[i].original_path);
    std::error_code ec;
    if (std::filesystem::weakly_canonical(p, ec) == canon ||
        dll_modules_[i].original_path == path) {
      if (dll_modules_[i].callbacks.OnUnload) {
        PluginDispatchGuard guard;
        CallOnUnloadSEH(dll_modules_[i].callbacks.OnUnload,
                        dll_modules_[i].callbacks.instance, nullptr);
      }
      // SAM-178 fix: сервисы DLL умирают с ней (как COFF через CloseOwner),
      // иначе owner-0 запись вечно блокировала бы тот же id (Suite 159f).
      if (dll_modules_[i].service_owner != 0) {
        KernelObjects().RevokeOwner(dll_modules_[i].service_owner);
        Service_UnregisterByOwner(dll_modules_[i].service_owner);
      }
      if (dll_modules_[i].hmod)
        FreeLibrary(dll_modules_[i].hmod);
      if (!dll_modules_[i].shadow_path.empty())
        DeleteFileW(dll_modules_[i].shadow_path.c_str());
      dll_modules_.erase(dll_modules_.begin() + static_cast<ptrdiff_t>(i));
      // Recursive mutex: re-entering LoadPlugin below is safe.
      return LoadPlugin(canon);
    }
  }
  return false;
}

void ModuleManager::EnableHotReload(bool enable) {
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  hot_reload_enabled_ = enable;
  for (auto &m : coff_modules_)
    m->env.watched = enable;
}

int ModuleManager::PollHotReload() {
  uint64_t now = GetTickCount64();
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  if (PluginDispatchDepth() > 0)
    return 0;
  int changed = 0;
  // SAM-191: due ladder restarts ride no file change, so they skip the
  // 200 ms file debounce below: the pause (100 ms / 2 s) is the schedule.
  // Disabled modules (till match end / update) never restart here, except a
  // deferred match boundary (NotifyMatchEnd under dispatch).
  if (match_boundary_pending_) {
    match_boundary_pending_ = false;
    bool drain_stuck = false;
    for (size_t i = 0; i < coff_modules_.size();) {
      const CoffModule &m = *coff_modules_[i];
      if (m.loaded && m.faulted && !m.recovery.broken_till_update &&
          m.last_decision.action == RecoveryAction::DisableTillMatchEnd) {
        // Карантин §6.4 Р7, как в лестничном и файловом циклах ниже: пока
        // дренирование не вышло, опрос не встаёт в него на каждой итерации —
        // pending держим, повтор будет на ближайшем опросе после паузы.
        const auto qr = quarantine_retry_ms_.find(m.env.module_id);
        if (qr != quarantine_retry_ms_.end() && now < qr->second) {
          ++i;
          drain_stuck = true;
          continue;
        }
        if (ReloadCoffAt(i, ReloadReason::MatchBoundary)) {
          ++changed;
          ++i;
          continue;
        }
        if (i < coff_modules_.size() && coff_modules_[i]->loaded) {
          ++i; // drain stuck: ближайший PollHotReload повторит, а не граница
          drain_stuck = true;
          continue;
        }
        continue; // slot erased, do not advance
      }
      ++i;
    }
    // Review: флаг сбрасывался до дренирования — застрявший на drain модуль
    // ждал бы лишнюю границу матча вместо ближайшего PollHotReload.
    if (drain_stuck)
      match_boundary_pending_ = true;
  }
  for (size_t i = 0; i < coff_modules_.size();) {
    const CoffModule &m = *coff_modules_[i];
    if (m.loaded && m.faulted &&
        m.last_decision.action == RecoveryAction::RestartAfterPause &&
        now >= m.recover_not_before_ms &&
        (quarantine_retry_ms_.find(m.env.module_id) ==
             quarantine_retry_ms_.end() ||
         now >= quarantine_retry_ms_[m.env.module_id])) {
      if (ReloadCoffAt(i, ReloadReason::Ladder)) {
        ++changed;
        ++i;
        continue;
      }
      if (i < coff_modules_.size() && coff_modules_[i]->loaded) {
        ++i; // pause elapsed but drain stuck: retry after quarantine
        continue;
      }
      // Reload failed: slot erased, do not advance.
      continue;
    }
    ++i;
  }
  if (!hot_reload_enabled_)
    return changed;
  if (now - last_poll_ms_ < 200)
    return changed;
  last_poll_ms_ = now;
  for (size_t i = 0; i < coff_modules_.size();) {
    if (coff_modules_[i]->loaded && coff_modules_[i]->env.watched) {
      const auto qr = quarantine_retry_ms_.find(
          coff_modules_[i]->env.module_id);
      if (qr != quarantine_retry_ms_.end() && now < qr->second) {
        ++i; // карантин §6.4 Р7: следующая попытка — по таймеру выше
        continue;
      }
      FileSnap snap = SnapshotFile(coff_modules_[i]->env.path);
      if (SnapChanged(snap, coff_modules_[i]->env)) {
        // New bits are a plugin update: success clears the ladder.
        if (ReloadCoffAt(i, ReloadReason::FileChanged)) {
          ++changed;
          ++i;
          continue;
        }
        if (i < coff_modules_.size() && coff_modules_[i]->loaded) {
          ++i; // карантин: слот жив, повтор — по таймеру quarantine_retry_ms_
          continue;
        }
        // Reload failed: slot erased, do not advance.
        continue;
      }
    }
    ++i;
  }
  return changed;
}

void ModuleManager::PublishEnvRange(CoffModule &m) noexcept {
  const auto base = reinterpret_cast<uintptr_t>(m.image.image_base);
  if (!base || m.image.image_size == 0)
    return;
  RetractEnvRange(m);
  for (auto &r : env_ranges_) {
    if (r.base.load(std::memory_order_relaxed) != 0)
      continue;
    r.env.store(&m.env, std::memory_order_relaxed);
    r.size.store(m.image.image_size, std::memory_order_relaxed);
    r.base.store(base, std::memory_order_release);
    return;
  }
}

void ModuleManager::RetractEnvRange(const CoffModule &m) noexcept {
  for (auto &r : env_ranges_)
    if (r.env.load(std::memory_order_relaxed) == &m.env)
      r.base.store(0, std::memory_order_release);
}

CoffEnvironment *ModuleManager::FindEnvByAddress(const void *addr) noexcept {
  if (!addr)
    return nullptr;
  // Lock-free (see env_ranges_): a module's range is retracted only after its
  // owner drained, so no job of that module can be resolving here then.
  const auto p = reinterpret_cast<uintptr_t>(addr);
  for (auto &r : env_ranges_) {
    const uintptr_t base = r.base.load(std::memory_order_acquire);
    if (base == 0 || p < base)
      continue;
    const size_t size = r.size.load(std::memory_order_relaxed);
    CoffEnvironment *env = r.env.load(std::memory_order_relaxed);
    if (p - base < size && r.base.load(std::memory_order_acquire) == base)
      return env;
  }
  return nullptr;
}

bool ModuleManager::IsLiveCodeAddress(const void *addr) noexcept {
  if (!addr)
    return false;
  HMODULE mod = nullptr;
  if (GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                             GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                         reinterpret_cast<LPCWSTR>(addr), &mod) &&
      mod) {
    return true;
  }
  const auto a = reinterpret_cast<uintptr_t>(addr);
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  for (const auto &m : coff_modules_) {
    if (m->loaded && m->image.image_base && m->image.image_size != 0) {
      const auto base = reinterpret_cast<uintptr_t>(m->image.image_base);
      if (a >= base && a < base + m->image.image_size)
        return true;
    }
  }
  for (const auto &m : manual_modules_) {
    if (m.base && m.image_size != 0) {
      const auto base = reinterpret_cast<uintptr_t>(m.base);
      if (a >= base && a < base + m.image_size)
        return true;
    }
  }
  return false;
}

CoffEnvironment *
ModuleManager::FindEnvByPath(const std::wstring &path) noexcept {
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  std::wstring canon = CanonicalPath(path);
  for (auto &m : coff_modules_) {
    if (m->env.path == canon)
      return &m->env;
  }
  return nullptr;
}

const void *ModuleManager::ModuleApiProc(const std::wstring &path,
                                         const char *proc_name) noexcept {
  if (!proc_name)
    return nullptr;
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  std::wstring canon = CanonicalPath(path);
  for (auto &m : coff_modules_) {
    if (m->env.path == canon)
      return ModuleApiProcByName(m->env, proc_name);
  }
  return nullptr;
}

const void *ModuleManager::ModuleApiTableField(
    const std::wstring &path, const char *proc_name) noexcept {
  if (!proc_name)
    return nullptr;
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  std::wstring canon = CanonicalPath(path);
  for (auto &m : coff_modules_) {
    if (m->env.path != canon || !m->env.api)
      continue;
    const auto *t = m->env.api.get();
#define DOTA_COFF_TABLE_FIELD_LOOKUP(ret, name, args)                          \
  if (std::strcmp(proc_name, #name) == 0)                                      \
    return reinterpret_cast<const void *>(t->name);
    DOTA_SDK_API_TABLE(DOTA_COFF_TABLE_FIELD_LOOKUP)
#undef DOTA_COFF_TABLE_FIELD_LOOKUP
    return nullptr;
  }
  return nullptr;
}

uint64_t ModuleManager::ModuleReducedCaps(
    const std::wstring &path) noexcept {
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  std::wstring canon = CanonicalPath(path);
  for (auto &m : coff_modules_) {
    if (m->env.path == canon)
      return m->env.declared_caps_optional & ~m->env.capabilities;
  }
  return 0;
}

bool ModuleManager::ModuleStats(const std::wstring &path,
                                uint64_t *out_generation,
                                uint64_t *out_module_id, size_t *out_widgets,
                                size_t *out_hooks, size_t *out_quota_used,
                                size_t *out_quota_limit) noexcept {
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  std::wstring canon = CanonicalPath(path);
  for (auto &m : coff_modules_) {
    if (m->env.path != canon)
      continue;
    if (out_generation)
      *out_generation = m->env.generation;
    if (out_module_id)
      *out_module_id = m->env.module_id;
    if (out_widgets)
      *out_widgets = KernelObjects().LiveCountFor(
          m->env.module_id, KernelObjectType::MenuWidget);
    if (out_hooks)
      *out_hooks = KernelObjects().LiveCountFor(
          m->env.module_id, KernelObjectType::Subscription);
    if (out_quota_used)
      *out_quota_used = m->env.quota_used.load(std::memory_order_relaxed);
    if (out_quota_limit)
      *out_quota_limit = m->env.quota_limit.load(std::memory_order_relaxed);
    return true;
  }
  return false;
}

// SAM-125: Faulted-статусы для меню + изоляция упавшего модуля.
void ModuleManager::PluginStatuses(std::vector<PluginStatusInfo> &out) {
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  for (auto &m : coff_modules_) {
    PluginStatusInfo s{};
    s.path = m->env.path;
    s.loaded = m->loaded;
    s.faulted = m->faulted;
    s.fault_code = m->fault_code;
    s.fault_tick = m->fault_tick;
    s.report_path = m->fault_report;
    out.push_back(std::move(s));
  }
  for (auto &d : dll_modules_) {
    PluginStatusInfo s{};
    s.path = d.original_path;
    s.loaded = true;
    s.faulted = d.faulted;
    s.fault_code = d.fault_code;
    out.push_back(std::move(s));
  }
}

namespace {
// SAM-159: uncapped payload snapshot for the fault path. CollectPayloads
// reports the total even past the buffer, so a second pass with the exact
// size leaves no revocation behind (a fixed cap would strand the tail with
// pointers into the faulted image after RevokeOwner drops the bookkeeping).
void CollectAllKernelPayloads(uint64_t owner, KernelObjectType type,
                              std::vector<uint64_t> &out) {
  uint64_t buf[512]{};
  const size_t n = KernelObjects().CollectPayloads(owner, type, buf, 512);
  out.assign(buf, buf + (n < 512 ? n : 512));
  if (n > 512) {
    out.resize(n);
    KernelObjects().CollectPayloads(owner, type, out.data(), out.size());
  }
}
} // namespace

// SAM-191 review (K-09): pinned-зависание Game/Hook держит плагин
// выключенным после перезапуска игры, пока пользователь его не включит.
// Список держится в Storage (best-effort: без игрового корня запись молча не
// происходит, слот-флаг всё равно блокирует авторестарт в этой сессии);
// читает его LoadPluginsOrdered и пропускает held-пути, снимают hold
// ForceEnable и FileChanged-перезагрузка (обновление = конец ожидания).
namespace {

// K-09 review: Note/Clear бегут с игрового и со сторожевого потоков
// (MarkFaultedByEnv зовёт Note уже без mtx_). Листовой мьютекс сериализует
// read-modify-write списка, файловый I/O под большим loader-локом не нужен.
std::mutex &HangHoldMutex() {
  static std::mutex m;
  return m;
}

uint32_t HangHoldStorageKey() {
  // Канонический FNV-1a реестр (то же правило, что LayoutStorageKey: ключ
  // никогда не пересекает ABI плагинов).
  return dota::Hash("fentanyl/hang_hold_v1");
}

std::string WideToUtf8HangHold(const std::wstring &w) {
  if (w.empty())
    return {};
  const int n = WideCharToMultiByte(CP_UTF8, 0, w.data(),
                                    static_cast<int>(w.size()), nullptr, 0,
                                    nullptr, nullptr);
  if (n <= 0)
    return {};
  std::string s(static_cast<size_t>(n), '\0');
  WideCharToMultiByte(CP_UTF8, 0, w.data(), static_cast<int>(w.size()), s.data(),
                      n, nullptr, nullptr);
  return s;
}

std::wstring Utf8ToWideHangHold(const char *data, size_t size) {
  if (!data || size == 0)
    return {};
  const int n = MultiByteToWideChar(CP_UTF8, 0, data, static_cast<int>(size),
                                    nullptr, 0);
  if (n <= 0)
    return {};
  std::wstring w(static_cast<size_t>(n), L'\0');
  MultiByteToWideChar(CP_UTF8, 0, data, static_cast<int>(size), w.data(), n);
  return w;
}

// Блоб: uint32 LE count, дальше на путь: uint32 LE длина UTF-8 + байты.
// Кап 64 пути / 8 КиБ: переполнение отказывает в чтении и записи (fail-closed).
std::vector<std::wstring> LoadHangHoldList() {
  std::vector<std::wstring> out;
  uint8_t blob[8192]{};
  size_t have = 0;
  if (!host_impl::Storage_Get(HangHoldStorageKey(), blob, sizeof(blob),
                              &have) ||
      have < 4 || have > sizeof(blob))
    return out;
  uint32_t n = 0;
  std::memcpy(&n, blob, 4);
  if (n > 64)
    return out;
  size_t off = 4;
  for (uint32_t i = 0; i < n && off + 4 <= have; ++i) {
    uint32_t len = 0;
    std::memcpy(&len, blob + off, 4);
    off += 4;
    if (len > 1024 || off + len > have)
      break;
    std::wstring w = Utf8ToWideHangHold(
        reinterpret_cast<const char *>(blob + off), len);
    off += len;
    if (!w.empty())
      out.push_back(std::move(w));
  }
  return out;
}

bool SaveHangHoldList(const std::vector<std::wstring> &paths) {
  if (paths.size() > 64)
    return false;
  std::string blob;
  blob.reserve(256);
  auto wr32 = [&](uint32_t v) {
    blob.append(reinterpret_cast<const char *>(&v), 4);
  };
  wr32(static_cast<uint32_t>(paths.size()));
  for (const auto &p : paths) {
    const std::string u = WideToUtf8HangHold(p);
    if (u.empty() || u.size() > 1024)
      return false;
    wr32(static_cast<uint32_t>(u.size()));
    blob.append(u);
    if (blob.size() > 8192)
      return false;
  }
  return host_impl::Storage_Set(HangHoldStorageKey(), blob.data(),
                                blob.size());
}

void NoteHangHold(const std::wstring &canon) {
  std::lock_guard<std::mutex> lock(HangHoldMutex());
  auto list = LoadHangHoldList();
  for (const auto &p : list)
    if (p == canon)
      return; // already held
  list.push_back(canon);
  SaveHangHoldList(list);
}

void ClearHangHold(const std::wstring &canon) {
  std::lock_guard<std::mutex> lock(HangHoldMutex());
  auto list = LoadHangHoldList();
  const size_t before = list.size();
  list.erase(std::remove(list.begin(), list.end(), canon), list.end());
  if (list.size() != before)
    SaveHangHoldList(list);
}

} // namespace

// Первый крэш побеждает: находка + установка флага под замком, вся очистка
// (хуки, сервисы, event bus, меню, net, задачи) — после, уже без mtx_, своим
// порядком локов. Образ не трогаем: он нужен символизатору и последующему
// ReloadPlugin.
bool ModuleManager::MarkFaultedByEnv(const CoffEnvironment *env,
                                    uint32_t code, const void *fault_addr,
                                    CrashReportSnapshot *out_snap,
                                    bool hold_till_update) {
  if (!env || !out_snap)
    return false;
  void *image_base = nullptr;
  size_t image_size = 0;
  uint64_t module_id = 0;
  uint64_t owner_token = 0;
  std::vector<uint64_t> widgets;
  std::vector<uint64_t> intercepts;
  std::vector<uint64_t> unsafe_hooks;
  std::wstring hold_path_to_save; // K-09 pinned-hold: персист после лока
  {
    std::lock_guard<std::recursive_mutex> lock(mtx_);
    CoffModule *found = nullptr;
    for (auto &m : coff_modules_) {
      if (&m->env == env) {
        found = m.get();
        break;
      }
    }
    if (!found || !found->loaded || found->faulted)
      return false;
    // SAM-159: kernel state hop (K-02); a rejected hop keeps the state and
    // fails the fault transition instead of corrupting it.
    if (!PluginStateTryEnter(found->state, PluginState::Faulted))
      return false;
    found->faulted = true;
    found->fault_code = code;
    found->fault_tick = CurrentTickCount();
    // SAM-191: единая лестница — счёт на модуль, решение и срок повтора.
    found->last_decision = found->recovery.NoteFault();
    if (found->last_decision.action == RecoveryAction::RestartAfterPause)
      found->recover_not_before_ms =
          GetTickCount64() + found->last_decision.pause_ms;
    if (hold_till_update) {
      // K-09 pinned-зависание (Game/Hook): вытеснить код нельзя, игра стоит
      // вместе с плагином — вместо лестничного решения модуль сразу держится
      // выключенным до обновления или включения пользователем. Персист пути —
      // после лока (файловый I/O не держит mtx_).
      found->recovery.broken_till_update = true;
      found->last_decision.action = RecoveryAction::DisableTillUpdate;
      found->last_decision.pause_ms = 0;
      found->recover_not_before_ms = 0;
      hold_path_to_save = found->env.path;
    }
    image_base = found->image.image_base;
    image_size = found->image.image_size;
    module_id = found->env.module_id;
    owner_token = found->env.owner_token.load(std::memory_order_relaxed);
    // SAM-159: payload lists come from the manager table (K-06), then the
    // bookkeeping is revoked: resources are already dead, handles must not
    // outlive the fault. Unsafe hooks and services need the same explicit
    // teardown as the unload path — otherwise the detour and the g_Services
    // entry keep pointing into the faulted image (UAF in the host).
    CollectAllKernelPayloads(module_id, KernelObjectType::MenuWidget, widgets);
    CollectAllKernelPayloads(module_id, KernelObjectType::NetIntercept,
                             intercepts);
    CollectAllKernelPayloads(module_id, KernelObjectType::UnsafeHook,
                             unsafe_hooks);
    KernelObjects().RevokeOwner(module_id);
    CrashReportSnapshot snap{};
    snap.plugin_path = found->env.path;
    snap.pdb_path = found->env.pdb_path;
    if (found->image.callbacks.name)
      snap.plugin_name = found->image.callbacks.name;
    snap.module_id = module_id;
    snap.generation = found->env.generation;
    snap.api_version = found->image.callbacks.api_version;
    snap.api_pin = found->image.callbacks.api_pin;
    snap.code = code;
    snap.tick = found->fault_tick;
    snap.recovery_action = found->last_decision.action;
    snap.fault_addr = fault_addr;
    snap.image_base = image_base;
    snap.image_size = image_size;
    snap.owner_token = owner_token;
    *out_snap = std::move(snap);
    // SAM-178 (plan_v3 K-16): contained crash is one Fault journal event
    // plus the StateChange into Faulted (transitions are journalled, not
    // just the crash itself).
    HostJournal().Record(found->fault_tick, CoreEvent::Fault, module_id, code);
    HostJournal().Record(found->fault_tick, CoreEvent::StateChange, module_id,
                         static_cast<uint32_t>(PluginState::Faulted));
  }
  // K-09 pinned-hold персистится без mtx_ (файловый I/O после лока).
  if (!hold_path_to_save.empty())
    NoteHangHold(hold_path_to_save);
  // Unsafe hooks go first: no trampoline may point into freed image code
  // (same order as KernelObjectManager::CloseOwner; the image is still
  // mapped here, the code only becomes garbage on unload/reload).
  if (!unsafe_hooks.empty())
    UnsafeRemoveHooks(unsafe_hooks);
  if (image_base && image_size)
    GetEventBus().UnsubscribeInRange(reinterpret_cast<uintptr_t>(image_base),
                                    reinterpret_cast<uintptr_t>(image_base) +
                                        image_size);
  if (module_id != 0) {
    ClearMenuWidgetsForModule(module_id, widgets);
    UninterceptNetForModule(intercepts);
    // Always revoke: the table entry must die with the module even when the
    // bookkeeping already dropped it (no-op when nothing is registered).
    Service_UnregisterByOwner(module_id);
    // SAM-179 review раунд 2 (M4): ядерные таймеры faulted-модуля иначе
    // остаются в колесе (IsLiveCodeAddress для ещё замапленного образа
    // истинна) и срабатывают в мёртвый плагин после отзыва kernel-объектов.
    host::TimerCancelForModule(module_id);
  }
  CancelJobsByOwner(owner_token);
  // Стек и FN_ASSERT забирает HostOnPluginFault (тот же поток) до/после нас.
  return true;
}

// Test hook (Suite 159f): same containment as a real crash, without one.
// Finds the module by path outside the manager lock, then runs the fault.
bool ModuleManager::FaultModuleByPathForTest(const std::wstring &path) {
  CoffEnvironment *env = nullptr;
  {
    std::lock_guard<std::recursive_mutex> lock(mtx_);
    const std::wstring canon = CanonicalPath(path);
    for (auto &m : coff_modules_) {
      if (m->loaded && !m->faulted && m->env.path == canon) {
        env = &m->env;
        break;
      }
    }
  }
  if (!env)
    return false;
  CrashReportSnapshot snap{};
  return MarkFaultedByEnv(env, 0xF159, nullptr, &snap);
}

// SAM-191: match boundary for the single ladder (prod: SchemaBridge OnGameEnd,
// tests: FentanylNotifyMatchEndForTest). Counters reset here; modules disabled
// till match end restart now (MatchBoundary). Under dispatch the restarts ride
// the next PollHotReload via match_boundary_pending_.
void ModuleManager::NotifyMatchEnd() {
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  for (auto &m : coff_modules_)
    m->recovery.NoteMatchBoundary(m->recovery.faults_in_match > 0);
  if (PluginDispatchDepth() > 0) {
    match_boundary_pending_ = true;
    return;
  }
  bool drain_stuck = false;
  for (size_t i = 0; i < coff_modules_.size();) {
    const CoffModule &m = *coff_modules_[i];
    if (m.loaded && m.faulted && !m.recovery.broken_till_update &&
        m.last_decision.action == RecoveryAction::DisableTillMatchEnd) {
      if (ReloadCoffAt(i, ReloadReason::MatchBoundary)) {
        ++i;
        continue;
      }
      if (i < coff_modules_.size() && coff_modules_[i]->loaded) {
        ++i; // drain stuck: ближайший PollHotReload повторит, а не граница
        drain_stuck = true;
        continue;
      }
      continue; // slot erased, do not advance
    }
    ++i;
  }
  // Review: застрявший на drain модуль перевзводится на ближайший
  // PollHotReload, а не ждёт лишнюю границу матча.
  if (drain_stuck)
    match_boundary_pending_ = true;
}

// SAM-191: user "enable anyway" for a module the ladder parked (broken till
// update or disabled till match end). Clears only broken_till_update and
// reloads with Force: the gate bypasses the disabled/pause refusals in this
// one explicit decision, while the ladder counters stay (fresh pauses still
// apply to the next fault in this match).
bool ModuleManager::ForceEnableModule(const std::wstring &path) {
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  const std::wstring canon = CanonicalPath(path);
  for (size_t i = 0; i < coff_modules_.size(); ++i) {
    if (coff_modules_[i]->env.path != canon)
      continue;
    // Review: защита «сломан до обновления» снимается только успешным
    // reload — провал на дренировании (карантин) не должен молча её терять:
    // иначе модуль остаётся Faulted с inconsistent-счётчиками.
    if (!ReloadCoffAt(i, ReloadReason::Force))
      return false;
    coff_modules_[i]->recovery.broken_till_update = false;
    ClearHangHold(canon);
    return true;
  }
  // Слота нет (батч пропустил held-путь после перезапуска игры): снятие hold
  // и есть включение — грузим через тот же упорядоченный путь с манифестными
  // правами. Hold снимается только после успешной загрузки: провал LoadPlugin
  // не должен терять hold, как и провал ReloadCoffAt в слот-пути выше.
  for (const auto &h : LoadHangHoldList())
    if (h == canon) {
      if (!LoadPlugin(canon))
        return false;
      ClearHangHold(canon);
      return true;
    }
  return false;
}

// SAM-191: declared OTP restart strategy (DotaPluginRestart, default
// OneForOne as a raw value). False when the module is missing.
bool ModuleManager::RestartStrategyFor(const std::wstring &path,
                                      uint32_t *out) noexcept {
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  const std::wstring canon = CanonicalPath(path);
  for (auto &m : coff_modules_) {
    if (m->env.path == canon) {
      if (out)
        *out = m->env.restart_strategy;
      return true;
    }
  }
  return false;
}

// SAM-191: component fault (OTP scope). Shared core behind OnComponentFault
// (host-side, by path) and the Supervision_ReportComponentFault verb (from
// the image, caller env): counts on the single ladder and returns the
// restart set for the in-image supervisor; at the ladder top the fault
// escalates to a module fault. False for bad indices, an unknown/faulted
// module, or at the ladder top (escalated, the image is dead).
bool ModuleManager::OnComponentFaultEnv(CoffEnvironment *env, uint32_t failed,
                                       uint32_t total, uint32_t *out_begin,
                                       uint32_t *out_count) {
  // Контракт верба: false всегда с пустым scope (out 0/0), не только на
  // верху лестницы — вызывающий не обязан пред-инициализировать.
  if (!env || total == 0 || failed >= total) {
    if (out_begin)
      *out_begin = 0;
    if (out_count)
      *out_count = 0;
    return false; // bad component index, nothing to supervise
  }
  // Single critical section for the peek and the count: a peek-then-count
  // across two locks lets a concurrent fault change the decision between
  // them (the scope is already out, the count goes elsewhere). Below the top
  // the count stays here (no containment, the image restarts the scope
  // itself); the top escalation faults outside the lock, as before.
  bool escalate = false;
  {
    std::lock_guard<std::recursive_mutex> lock(mtx_);
    for (auto &m : coff_modules_) {
      if (&m->env != env)
        continue;
      if (!m->loaded || m->faulted) {
        if (out_begin)
          *out_begin = 0;
        if (out_count)
          *out_count = 0;
        return false; // unknown caller or already-faulted module
      }
      const SuperviseScope scope = SuperviseRestartSet(
          static_cast<fn::RestartStrategy>(m->env.restart_strategy), failed,
          total);
      if (out_begin)
        *out_begin = scope.begin;
      if (out_count)
        *out_count = scope.count;
      RecoveryPolicy peek = m->recovery; // decide on a copy: the peek
      if (peek.NoteFault().action !=         // itself must not move the count
          RecoveryAction::RestartAfterPause) {
        escalate = true; // ladder top: the module fault below replaces this
        break;           // slot's count (decided here, executed after unlock)
      }
      m->last_decision = m->recovery.NoteFault();
      if (m->last_decision.action == RecoveryAction::RestartAfterPause)
        m->recover_not_before_ms =
            GetTickCount64() + m->last_decision.pause_ms;
      return true;
    }
  }
  if (escalate) {
    // Ladder top (reliability.hpp: the verb contract): the fault escalates
    // to a module fault and nothing in-image restarts — the scope above is
    // void, so report false with an empty range even though the module fault
    // itself was contained. Supervision::ReportFaultAndRestart then returns
    // false without calling restart_one.
    if (out_begin)
      *out_begin = 0;
    if (out_count)
      *out_count = 0;
    HostOnPluginFault(env, RecoveryPolicy::kComponentFaultCode, nullptr);
    return false;
  }
  // Env не найден в таблице (протухший указатель): тот же пустой scope.
  if (out_begin)
    *out_begin = 0;
  if (out_count)
    *out_count = 0;
  return false;
}

// SAM-191: host-side component fault by module path (Suite 191g + the
// supervision-verb test hook). Same core, same ladder as the verb.
bool ModuleManager::OnComponentFault(const std::wstring &path, uint32_t failed,
                                     uint32_t total, uint32_t *out_begin,
                                     uint32_t *out_count) {
  CoffEnvironment *env = nullptr;
  {
    std::lock_guard<std::recursive_mutex> lock(mtx_);
    const std::wstring canon = CanonicalPath(path);
    for (auto &m : coff_modules_) {
      if (m->loaded && !m->faulted && m->env.path == canon) {
        env = &m->env;
        break;
      }
    }
  }
  return OnComponentFaultEnv(env, failed, total, out_begin, out_count);
}

// SAM-191: hung flight entries (older than kHangUs) fault every tick. The
// exit path only sees code that returned; this is what catches code that
// never returns, with fault_addr = the hung callback (symbolication names
// the "hang in Y" function in the mini-dump).
void ModuleManager::PollWatchdog() {
  const uint64_t now = HostQpcUs();
  if (now == 0)
    return; // clock not initialized yet (the first tick arms it)
  WatchdogFlight::Slot hung[8];
  int hung_tok[8]{};
  const size_t n = WatchdogFlights().CollectHung(now, hung, hung_tok, 8);
  for (size_t i = 0; i < n; ++i) {
    CoffEnvironment *env = FindEnvByAddress(hung[i].addr);
    // K-09: pinned-зависание (Game/Hook) вытеснить нельзя — модуль сразу
    // держится выключенным до обновления/включения (hold вместо лестницы,
    // PollHotReload его сам не перезапустит); Worker/Idle едет обычной
    // лестницей с перезапуском.
    const bool pinned = WatchdogPolicy::IsPinned(hung[i].level);
    if (env)
      HostOnPluginFault(env, WatchdogPolicy::kHangFaultCode, hung[i].addr,
                        pinned);
    else
      MarkDllFaulted(hung[i].addr, WatchdogPolicy::kHangFaultCode);
    // Identity drop, not by address: parallel pool items share one callback
    // address, and the hung thread's late ExitAt must see a stale token.
    WatchdogFlights().DropToken(hung_tok[i]);
  }
}

// SAM-191 review (K-09): опрос только из FentanylTick не ловит зависание
// игрового потока (повисший тик-подписчик — сам этот опрос). Отдельный тред
// опрашивает реестр каждые 100 мс: детект pinned-зависания — 3.0-3.1 с.
// PollWatchdog потокобезопасен; containment первого сбоя побеждает под mtx_.
void ModuleManager::EnsureWatchdogThread() {
  std::call_once(watchdog_once_, [this] {
    watchdog_stop_.store(false, std::memory_order_relaxed);
    watchdog_thread_ = std::thread([this] {
      while (!watchdog_stop_.load(std::memory_order_relaxed)) {
        PollWatchdog();
        for (int i = 0; i < 10 &&
                        !watchdog_stop_.load(std::memory_order_relaxed);
             ++i)
          Sleep(10);
      }
    });
  });
}

void ModuleManager::StopWatchdogThread() {
  watchdog_stop_.store(true, std::memory_order_relaxed);
  if (watchdog_thread_.joinable())
    watchdog_thread_.join();
}

ModuleManager::~ModuleManager() { StopWatchdogThread(); }

// SAM-191: the shared watchdog exit path with an explicit clock (no sleeps).
// Hang advances the ladder without a report thread (Suite 191); the faulted
// image stays mapped for symbolication, like FaultModuleByPathForTest.
int ModuleManager::WatchdogSimulateForTest(const std::wstring &path,
                                           uint64_t elapsed_us) {
  CoffEnvironment *env = nullptr;
  const void *addr = nullptr;
  uint32_t tag = 0;
  {
    std::lock_guard<std::recursive_mutex> lock(mtx_);
    const std::wstring canon = CanonicalPath(path);
    for (auto &m : coff_modules_) {
      if (m->loaded && m->env.path == canon) {
        env = &m->env;
        addr = m->image.image_base;
        tag = static_cast<uint32_t>(m->env.module_id);
        break;
      }
    }
  }
  if (!env || !addr)
    return -1;
  const WatchdogPolicy::Verdict v = HostWatchdogExit(addr, tag, elapsed_us);
  if (v == WatchdogPolicy::Verdict::Hang) {
    CrashReportSnapshot snap{};
    MarkFaultedByEnv(env, WatchdogPolicy::kHangFaultCode, addr, &snap);
  }
  return static_cast<int>(v);
}

// SAM-191: plant one flight entry aged age_us for the module image. The next
// FentanylTick faults it through the real PollWatchdog (Suite 191k proves
// the registry -> poll -> ladder path with no sleeps).
int ModuleManager::WatchdogEnterHangForTest(const std::wstring &path,
                                            uint64_t age_us) {
  const void *addr = nullptr;
  {
    std::lock_guard<std::recursive_mutex> lock(mtx_);
    const std::wstring canon = CanonicalPath(path);
    for (auto &m : coff_modules_) {
      if (m->loaded && m->env.path == canon) {
        addr = m->image.image_base;
        break;
      }
    }
  }
  if (!addr)
    return -1;
  const uint64_t now = HostQpcUs();
  const uint64_t start = now >= age_us ? now - age_us : 0;
  return WatchdogFlights().EnterAt(
      addr, static_cast<uint32_t>(0xE191E191u), start);
}

// SAM-191: run the real supervision verb under the module dispatch scope,
// exactly as a plugin call resolves (dispatch env first). Suite 191j covers
// scope math, below-top counting and top escalation through this path.
bool ModuleManager::SupervisionVerbForTest(const std::wstring &path,
                                           uint32_t failed, uint32_t total,
                                           uint32_t *out_begin,
                                           uint32_t *out_count) {
  CoffEnvironment *env = nullptr;
  {
    std::lock_guard<std::recursive_mutex> lock(mtx_);
    const std::wstring canon = CanonicalPath(path);
    for (auto &m : coff_modules_) {
      if (m->loaded && m->env.path == canon) {
        env = &m->env;
        break;
      }
    }
  }
  if (!env)
    return false;
  PluginDispatchGuard guard(env);
  return host_impl::Supervision_ReportComponentFault(failed, total, out_begin,
                                                     out_count);
}

namespace {
// Suite 191h probe: drained in Decide of the next tick with its TickLate
// mark (FentanylTick owns the drain, this only enqueues).
void ProbeDecideFn(void *, ::dota::TickLate) noexcept {}
} // namespace

// SAM-191: enqueue one Decide probe stamped from_tick (Suite 191h).
bool ModuleManager::DeferDecideForTest(uint32_t from_tick) {
  return TickDriver().Defer(&ProbeDecideFn, nullptr, from_tick);
}

// SAM-191 review: детерминированный Suite 191h без реальных Sleep — паузы
// лестницы (100 мс / 2 с) и карантинная отсрочка истекают немедленно, продовые
// пороги не трогаем.
bool ModuleManager::ExpireLadderPauseForTest(const std::wstring &path) {
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  const std::wstring canon = CanonicalPath(path);
  for (auto &m : coff_modules_) {
    if (m->env.path == canon) {
      m->recover_not_before_ms = 0;
      quarantine_retry_ms_.erase(m->env.module_id);
      return true;
    }
  }
  return false;
}

void ModuleManager::SetFaultReport(uint64_t module_id,
                                   const std::string &path) {
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  for (auto &m : coff_modules_) {
    if (m->env.module_id == module_id) {
      m->fault_report = path;
      return;
    }
  }
}

void ModuleManager::MarkDllFaulted(const void *cb_addr,
                                   uint32_t code) noexcept {
  if (!cb_addr)
    return;
  uint64_t fault_owner = 0;
  {
    std::lock_guard<std::recursive_mutex> lock(mtx_);
    for (auto &d : dll_modules_) {
      if (d.faulted)
        continue;
      // HMODULE — база образа; точный размер без psapi неизвестен, поэтому
      // сверяем окрестность: адрес в пределах первых 64 МБ от базы (модули в
      // памяти далеко друг от друга), а точное равенство — ниже.
      const uintptr_t base = reinterpret_cast<uintptr_t>(d.hmod);
      const uintptr_t addr = reinterpret_cast<uintptr_t>(cb_addr);
      const bool near_image = addr >= base && addr < base + 0x4000000ULL;
      const bool known_cb =
          cb_addr == reinterpret_cast<const void *>(d.callbacks.OnLoad) ||
          cb_addr == reinterpret_cast<const void *>(d.callbacks.OnUnload);
      if (near_image || known_cb) {
        d.faulted = true;
        d.fault_code = code;
        // SAM-178 (plan_v3 K-16): DLL containment has no module_id
        // (host-wide).
        const uint32_t tick = CurrentTickCount();
        HostJournal().Record(tick, CoreEvent::Fault, 0, code);
        HostJournal().Record(tick, CoreEvent::StateChange, 0,
                             static_cast<uint32_t>(PluginState::Faulted));
        fault_owner = d.service_owner;
        break;
      }
    }
  }
  // Like the COFF fault path (manager lock already released): the service
  // entry must not outlive the faulted image (same UAF), even though the
  // image stays mapped. Best-effort: containment must stay noexcept.
  if (fault_owner != 0) {
    KernelObjects().RevokeOwner(fault_owner);
    try {
      Service_UnregisterByOwner(fault_owner);
    } catch (...) {
    }
  }
}

const char *ModuleManager::ModuleNameForOwner(uint64_t owner) noexcept {
  if (owner == 0)
    return nullptr;
  thread_local std::string buf;
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  for (auto &m : coff_modules_) {
    if (!m->loaded)
      continue;
    if (owner != m->env.module_id &&
        owner != m->env.owner_token.load(std::memory_order_relaxed))
      continue;
    const std::wstring &p = m->env.path;
    const size_t slash = p.find_last_of(L"/\\");
    const std::wstring base =
        slash == std::wstring::npos ? p : p.substr(slash + 1);
    buf.clear();
    buf.reserve(base.size());
    for (wchar_t c : base)
      buf.push_back(c < 128 ? static_cast<char>(c) : '?');
    return buf.empty() ? nullptr : buf.c_str();
  }
  return nullptr;
}

bool ModuleManager::QuotaForOwner(uint64_t owner, size_t *out_used,
                                 size_t *out_limit) noexcept {
  if (owner == 0)
    return false;
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  for (auto &m : coff_modules_) {
    if (!m->loaded)
      continue;
    if (owner != m->env.module_id &&
        owner != m->env.owner_token.load(std::memory_order_relaxed))
      continue;
    if (out_used)
      *out_used = m->env.quota_used.load(std::memory_order_relaxed);
    if (out_limit)
      *out_limit = m->env.quota_limit.load(std::memory_order_relaxed);
    return true;
  }
  return false;
}

bool ModuleManager::SetModuleQuota(const std::wstring &path, size_t max_bytes) {
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  std::wstring canon = CanonicalPath(path);
  for (auto &m : coff_modules_) {
    if (m->env.path == canon) {
      m->env.quota_limit.store(max_bytes, std::memory_order_relaxed);
      return true;
    }
  }
  return false;
}

bool ModuleManager::IsMenuWidgetTrackedElsewhere(uint64_t self_module_id,
                                                 uint64_t widget_id) noexcept {
  // SAM-159: sharing is answered by the manager table (K-06), not by
  // per-module vectors. Note: unloaded generations already dropped their
  // objects via CloseOwner, so only live owners answer here.
  (void)this;
  return KernelObjects().IsPayloadOwnedElsewhere(
      KernelObjectType::MenuWidget, self_module_id, widget_id);
}

void ModuleManager::UnloadAll() {
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  UnloadManualLocked();
  // Карантин (§6.4 Р7): модули с живыми задачами остаются загруженными,
  // стираются только чисто выгруженные. Карантин не молчит: причина видна в
  // дебаг-канале (OnUnload для таких модулей либо отложен, либо уже вызван
  // ровно один раз — повторный UnloadAll/Reload добьёт выгрузку без
  // повторного OnUnload).
  for (size_t i = 0; i < coff_modules_.size();) {
    if (UnloadCoffAt(i))
      coff_modules_.erase(coff_modules_.begin() + static_cast<ptrdiff_t>(i));
    else {
      char note[256]{};
      std::snprintf(note, sizeof(note),
                    "[Fentanyl] UnloadAll: module '%ls' quarantined (owner "
                    "tasks still live, OnUnload %s)\n",
                    coff_modules_[i]->env.path.c_str(),
                    coff_modules_[i]->on_unload_called ? "already called once"
                                                      : "deferred");
      OutputDebugStringA(note);
      ++i;
    }
  }

  for (auto &d : dll_modules_) {
    if (d.callbacks.OnUnload) {
      PluginDispatchGuard guard;
      CallOnUnloadSEH(d.callbacks.OnUnload, d.callbacks.instance, nullptr);
    }
    // SAM-178 fix: см. ReloadPlugin выше — сервисы DLL умирают с ней.
    if (d.service_owner != 0) {
      KernelObjects().RevokeOwner(d.service_owner);
      Service_UnregisterByOwner(d.service_owner);
    }
    if (d.hmod)
      FreeLibrary(d.hmod);
    if (!d.shadow_path.empty())
      DeleteFileW(d.shadow_path.c_str());
  }
  dll_modules_.clear();
}

size_t ModuleManager::PluginCount() {
  std::lock_guard<std::recursive_mutex> lock(mtx_);
  return coff_modules_.size() + dll_modules_.size();
}

} // namespace host