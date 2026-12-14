#pragma once

// Fentanyl COFF controlled-environment capability & external-category ABI.
//
// Pure compile-time constants shared by the host DLL and the headless tests.
// Adding values here does NOT change CoreApiTable layout, so no ABI bump
// (kCurrentApiVersion) is required. (SAM-U: kCapRaw добавлен вместе с bump
// ABI из-за новых вербов, сам бит таблицу не меняет.)

#include <cstdint>

namespace dota::coff {

// Per-module API capability groups. A module receives a private copy of
// CoreApiTable with every function pointer outside its capability set nulled.
// Core is always forced on: memory, engine, schema, entities, hooks, HotState
// and the micro-CRT stay available so operator new/delete keeps working.
inline constexpr uint64_t kCapCore = 1ULL << 0;
inline constexpr uint64_t kCapUI = 1ULL
                                   << 1; // Menu_*, Ui_*, Render_*, Particle_*,
                                         // Scene_*, Gfx_*, Gui_*, MiniMap_*
inline constexpr uint64_t kCapPanorama = 1ULL << 2; // Panorama_*
inline constexpr uint64_t kCapNet = 1ULL << 3;      // Net_*, Http_*, Chat_*
inline constexpr uint64_t kCapJobs = 1ULL << 4;     // Jobs_*, Planner_*
inline constexpr uint64_t kCapConfig = 1ULL << 5;   // Config_*, Storage_*
inline constexpr uint64_t kCapDebug =
    1ULL << 6; // Profiler_*, DevTools_*, Watchdog_*, Recorder_*, Log_Write

// SAM-U: сырой доступ эксперта (dota::unsafe, <dota/unsafe.hpp>): Mem_*Guarded,
// Unsafe_Guard, Pattern_Resolve, Module_Info, Detour_*, VmtHook_*,
// Unsafe_Ledger*. Модуль получает вербы, только если (1) хост выдал бит
// (политика: kCapDefault) И (2) плагин объявил потребность в манифесте —
// экспортируемой константой DotaPluginCaps (см. dota::unsafe::kManifestCaps).
// Самоповышение невозможно: бит нельзя запросить вербом, только объявить.
inline constexpr uint64_t kCapRaw = 1ULL << 7;

// Легаси-набор «всё безопасное». kCapRaw в него НЕ входит: старые вызовы
// LoadPluginEx(path, kCapAll, ..) не получают сырых вербов молча.
inline constexpr uint64_t kCapAll = kCapCore | kCapUI | kCapPanorama | kCapNet |
                                    kCapJobs | kCapConfig | kCapDebug;

// Все биты, включая kCapRaw (локальная разработка, подписанные владельцем).
inline constexpr uint64_t kCapAllRaw = kCapAll | kCapRaw;

// Политика по умолчанию для ModuleManager::LoadPlugin: kCapRaw включён в
// локальных и dev-сборках, выключен в релизных (FENTANYL_RELEASE_BUILD).
#if defined(FENTANYL_RELEASE_BUILD)
inline constexpr uint64_t kCapDefault = kCapAll;
#else
inline constexpr uint64_t kCapDefault = kCapAllRaw;
#endif

// Имя экспортируемого символа манифеста: `const uint64_t DotaPluginCaps`.
// Ноль/отсутствие = плагин сырых вербов не просит.
inline constexpr char kManifestSymbol[] = "DotaPluginCaps";

// Default quota for a freshly loaded COFF module (16 MiB, matches the
// historical global quota heap default in the host).
inline constexpr uint64_t kDefaultModuleQuotaBytes = 16ULL * 1024ULL * 1024ULL;

// Categories for the LookupSafeCoffExternal whitelist. Used for load-time
// logging, FentanylCoffCheckExternal diagnostics and Suite 21 coverage.
enum class ExternalCategory : uint32_t {
  Memory = 0,   // memcpy/memmove/memset/memcmp
  String = 1,   // strlen/strnlen/strcmp/strncmp
  Math = 2,     // hypotf/sqrtf/cosf/sinf/... (*f float math)
  Format = 3,   // snprintf/vsnprintf/_vsnprintf/__stdio_common_vsprintf
  Sentinel = 4, // _fltused/__std_terminate/_Xout_of_range/_Xlength_error/
                // _invalid_parameter_noinfo_noreturn/_invoke_watson/__chkstk/
                // atexit/__std_min_element_1/__std_min_1u
  CAlloc = 5,   // malloc/calloc/realloc/free + operator new/delete shims routed
                // through the owning module's quota heap
};

} // namespace dota::coff
