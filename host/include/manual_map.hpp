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

#include "dota/fentanyl.hpp"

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
  std::wstring path;
  std::vector<HMODULE> dependencies;
  std::vector<void *> tls_callbacks;
  bool tls_index_allocated = false;
  DWORD tls_index = 0;
  void *tls_block = nullptr;
  // Internal bookkeeping (set by ManualMapLoad, consumed by ManualMapUnload).
  DllMainFn dll_main = nullptr;
  void *func_table = nullptr;
  bool tls_attached = false;
  bool dllmain_attached = false;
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

} // namespace host
