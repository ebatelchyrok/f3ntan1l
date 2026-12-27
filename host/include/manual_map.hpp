#pragma once

// Host-only manual-map loader for `.dll` plugins.
//
// Loads a PE x64 DLL without `LoadLibrary` (no shadow copy, no loader
// registration): maps headers/sections, applies base relocations, resolves
// imports (incl. delay imports), runs implicit-TLS callbacks, registers the
// exception table, calls `DllMain`, and resolves `DotaPluginEntry` from the
// export table by hand.
//
// Lifetime: `ManualMapLoad` performs every step up to and including
// `DllMain(DLL_PROCESS_ATTACH)`. The caller (`ModuleManager`) then invokes
// `DotaPluginEntry`/`OnLoad` under SEH exactly like the `LoadLibrary` path.
// `ManualMapUnload` runs `DllMain(DLL_PROCESS_DETACH)`, TLS
// `DLL_PROCESS_DETACH` callbacks, and releases every resource.
//
// Known limitation (documented, no loader notifications exist for a manual
// map): implicit TLS (`__declspec(thread)` template block) is installed with
// `TlsAlloc`/`TlsSetValue` for the *calling thread only*. Threads created
// later do not receive the implicit-TLS block. Prefer explicit TLS or
// thread-local state keyed by thread id in manually mapped plugins.
//
// Implicit TLS index ownership: ntdll assigns implicit-TLS indices to the
// modules *it* loads from its own monotonic counter, independently of the
// `TlsAlloc` bitmap. A module loaded (or whose TLS snap work completes) after
// the manual map can therefore receive the same index and overwrite
// `ThreadLocalStoragePointer[index]` with its own block. If the mapped image
// kept that index, every `__declspec(thread)` variable in it would resolve
// into a foreign module's TLS block (small writes past that block corrupt the
// process heap). `ManualMapEnsureTls` detects the theft on the dispatch thread
// and migrates the image's `_tls_index` slot to a freshly allocated index
// instead of reusing a slot another module owns.

#include "dota/fentanyl.hpp"

#include "fn/manifest.hpp"

#include <Windows.h>

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace host {

// `DotaPluginEntry` signature, identical to the `LoadLibrary` path.
using EntryFn = bool (*)(const dota::detail::CoreApiTable *api,
                         dota::PluginCallbacks *callbacks);
using DllMainFn = BOOL(WINAPI *)(HMODULE hinst, DWORD reason, LPVOID reserved);

struct ManualMapModule {
  void *base = nullptr;
  size_t image_size = 0;
  EntryFn entry = nullptr;
  dota::PluginCallbacks callbacks{};
  // SAM-160: адрес экспорта DotaPluginAbiRequires в образе (nullptr — нет
  // манифеста). Заполняется ManualMapLoad при разборе export table.
  const char *abi_requires = nullptr;
  std::wstring path;
  std::vector<HMODULE> dependencies;
  std::vector<void *> tls_callbacks;
  bool tls_index_allocated = false;
  DWORD tls_index = 0;
  uint32_t tls_index_rva = 0; // image slot holding `_tls_index`
  void *tls_block = nullptr;
  // Internal bookkeeping (set by ManualMapLoad, consumed by ManualMapUnload).
  DllMainFn dll_main = nullptr;
  void *func_table = nullptr;
  bool tls_attached = false;
  bool dllmain_attached = false;
  // SAM-178 fix: owner for services registered by this load's entry/OnLoad
  // (manual-map dispatch has no CoffEnvironment, without this everything
  // landed in owner 0 and survived UnloadAll, like the LoadLibrary path
  // before its own service_owner). 0 = none attributed yet.
  uint64_t service_owner = 0;
  // SAM-178 (plan_v3 K-15): режимы/имя manual-map модуля (опциональные
  // экспорты DotaPluginModes/DotaPluginName, как в LoadLibrary-пути).
  // Отсутствие = kModeAny/пусто (legacy работает везде). Читаются в
  // ManualMapLoad из таблицы экспорта образа и проверяются ДО OnLoad.
  uint32_t manifest_modes = ::fn::kModeAny;
  std::string manifest_name; // копия имени для `f3n ps`
  // SAM-230 (plan_v3 V-03): издание API (опциональный экспорт
  // DotaPluginEdition, как в LoadLibrary-пути). Отсутствие = legacy (0),
  // грузится как раньше; проверяется ДО OnLoad.
  uint32_t manifest_edition = 0;
  bool manifest_edition_found = false;
  // SAM-204: копия DotaPluginOrderLinks для `f3n ps` (поле order_links;
  // при загрузке — единый гейт CheckManifestLinks, как в COFF/DLL).
  std::string manifest_order_links;
};

// Maps `path` and runs TLS callbacks + `DllMain(DLL_PROCESS_ATTACH)`.
// Returns false on any validation/resolution/runtime failure without leaving
// a partial image behind (no code executes before relocations and imports
// are fully applied). `api` is reserved for parity with the loader paths
// and is currently unused. `error` receives a short reason when non-null.
bool ManualMapLoad(const std::wstring &path,
                   const dota::detail::CoreApiTable *api, ManualMapModule &out,
                   std::wstring *error);

// Detaches (TLS `DLL_PROCESS_DETACH`, `DllMain(DLL_PROCESS_DETACH)`,
// `RtlDeleteFunctionTable`) and frees everything. Safe on empty modules.
void ManualMapUnload(ManualMapModule &mod);

// Re-asserts this thread's implicit-TLS block for a mapped module and repairs
// the image's `_tls_index` slot if ntdll handed the emulated index to another
// module (see the header comment). Must run on the thread that is about to
// execute mapped code; cheap when the slot is still owned (one TlsGetValue).
// Returns false only when a repair was needed and could not be completed.
bool ManualMapEnsureTls(ManualMapModule &mod) noexcept;

} // namespace host
