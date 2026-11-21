/**
 * fenv-schema worker — injected DLL entry point
 *
 * On attach it starts one dump thread, resolves `SchemaSystem_001` through the
 * module's own `CreateInterface`, walks every type scope, scans RTTI, writes
 * `%TEMP%\fenv-ir.json` and signals `%TEMP%\fenv-schema-done`. Then it unloads.
 *
 * There is no injector in this tree yet: the DLL only compiles and is exercised
 * by `fenv-walker-self-test`, which drives the same walker against a synthetic
 * in-memory scope.
 *
 * Read-only: no hooks, no patches, no writes into game memory.
 */
#include "fenv/ir.hpp"
#include "ir_builder.hpp"
#include "ir_json.hpp"
#include "module_list.hpp"
#include "netprops_collector.hpp"
#include "rtti_scan.hpp"
#include "schema_walker.hpp"
#include "seh_memory.hpp"
#include "worker_log.hpp"
#include "worker_paths.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <Windows.h>

#include <cstdio>
#include <string>
#include <vector>

namespace {

constexpr wchar_t kIrFileName[] = L"fenv-ir.json";
constexpr wchar_t kDoneFileName[] = L"fenv-schema-done";
constexpr char kLogName[] = "fenv-schema-worker";

using CreateInterfaceFn = void *(*)(const char *, int *);

void *ResolveSchemaSystem() {
  HMODULE module = ::GetModuleHandleA("schemasystem.dll");
  if (module == nullptr) {
    fenv::worker::LogLine("schemasystem.dll is not loaded");
    return nullptr;
  }

  const auto create_interface = reinterpret_cast<CreateInterfaceFn>(
      ::GetProcAddress(module, "CreateInterface"));
  if (create_interface == nullptr) {
    fenv::worker::LogLine("CreateInterface export is missing");
    return nullptr;
  }

  int error = 0;
  void *schema_system = create_interface("SchemaSystem_001", &error);
  if (schema_system == nullptr) {
    fenv::worker::LogLine("SchemaSystem_001 unavailable (error=%d)", error);
    return nullptr;
  }
  fenv::worker::LogLine("SchemaSystem_001 = %p", schema_system);
  return schema_system;
}

// Scans RTTI in every non-system loaded image. Schema modules are included:
// their RTTI is what supplies the C++ parent chain and vtable locations.
std::vector<fenv::worker::RttiRecord> ScanAllRtti() {
  std::vector<fenv::worker::RttiRecord> records;

  for (const fenv::worker::LoadedModule &module :
       fenv::worker::ListLoadedModules()) {
    if (fenv::worker::IsSystemModulePath(module.path))
      continue;
    if (module.size < 0x10000)
      continue;

    std::vector<fenv::worker::RttiClass> classes =
        fenv::worker::ScanRttiModule(module.base, module.size);
    for (fenv::worker::RttiClass &entry : classes) {
      records.push_back(
          fenv::worker::RttiRecord{module.name, std::move(entry)});
    }
    if (!classes.empty()) {
      fenv::worker::LogLine("rtti: %s -> %d classes", module.name.c_str(),
                            static_cast<int>(classes.size()));
    }
  }

  return records;
}

void SignalDone(const char *status) {
  const std::wstring path = fenv::worker::TempPathW(kDoneFileName);
  if (path.empty())
    return;
  fenv::worker::WriteTextFileW(
      path, std::string(status != nullptr ? status : "") + "\n");
}

DWORD WINAPI WorkerThread(void *parameter) {
  const HMODULE module = static_cast<HMODULE>(parameter);

  fenv::worker::LogInit(kLogName);
  fenv::worker::LogLine("fenv-schema worker attached");

  // schemasystem.dll is the module that owns CreateInterface. An injector is
  // expected to inject after it is loaded; wait briefly instead of failing on a
  // race with process startup.
  for (int attempt = 0; attempt < 100; ++attempt) {
    if (::GetModuleHandleA("schemasystem.dll") != nullptr)
      break;
    ::Sleep(100);
  }

  void *schema_system = ResolveSchemaSystem();
  if (schema_system == nullptr) {
    SignalDone("error: SchemaSystem_001 not found");
    fenv::worker::LogShutdown();
    ::FreeLibraryAndExitThread(module, 1);
    return 1;
  }

  fenv::worker::SchemaWalker walker(schema_system);
  const int schema_modules = walker.WalkAllModules();

  const std::vector<fenv::worker::RttiRecord> rtti = ScanAllRtti();

  fenv::DumpIR ir;
  fenv::worker::BuildDumpIR(walker, rtti, ir);

  // Flattened serializers live in networksystem.dll, not in SchemaSystem.
  // Resolution is by interface name only (no RVA); an unavailable module or an
  // empty set is a zero-row result, never a failure of the schema dump.
  int netprop_rows = 0;
  void *flattened_serializers =
      fenv::worker::NetpropsCollector::ResolveSingleton();
  if (flattened_serializers != nullptr) {
    fenv::worker::NetpropsCollector collector(flattened_serializers);
    collector.Collect(ir.netprops);
    const fenv::worker::NetpropsStats &stats = collector.stats();
    netprop_rows = stats.rows;
    fenv::worker::LogLine(
        "netprops: rows=%d serializers=%d permutations=%d pages=%d "
        "page_errors=%d page_entries=%d duplicate_entries=%d cycles=%d "
        "invalid_serializers=%d truncated_chains=%d fields=%d "
        "invalid_fields=%d unreadable_strings=%d user_group_missing=%d "
        "encoder_unavailable=%d bitcount_unavailable=%d callback_truncated=%d",
        stats.rows, stats.serializers, stats.permutations, stats.pages,
        stats.page_errors, stats.page_entries, stats.duplicate_entries,
        stats.cycles, stats.invalid_serializers, stats.truncated_chains,
        stats.fields, stats.invalid_fields, stats.unreadable_strings,
        stats.user_group_missing, stats.encoder_unavailable,
        stats.bitcount_unavailable, stats.callback_truncated);
  }

  const std::string json = fenv::Serialize(ir, /*pretty=*/true);

  const std::wstring output_path = fenv::worker::TempPathW(kIrFileName);
  if (output_path.empty() || !fenv::worker::WriteTextFileW(output_path, json)) {
    fenv::worker::LogLine("failed to write fenv-ir.json");
    SignalDone("error: cannot write fenv-ir.json");
    fenv::worker::LogShutdown();
    ::FreeLibraryAndExitThread(module, 1);
    return 1;
  }

  char summary[320];
  std::snprintf(summary, sizeof(summary),
                "ok modules=%d classes=%d fields=%d statics=%d enums=%d "
                "rtti=%d netprops=%d bytes=%d",
                schema_modules, static_cast<int>(ir.classes.size()),
                static_cast<int>(ir.fields.size()),
                static_cast<int>(ir.statics.size()),
                static_cast<int>(ir.enums.size()),
                static_cast<int>(ir.rtti_classes.size()), netprop_rows,
                static_cast<int>(json.size()));
  fenv::worker::LogLine("%s", summary);
  SignalDone(summary);

  fenv::worker::LogShutdown();
  ::FreeLibraryAndExitThread(module, 0);
  return 0;
}

} // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
  if (reason == DLL_PROCESS_ATTACH) {
    ::DisableThreadLibraryCalls(module);
    // Raw Win32 thread: DllMain runs under the loader lock, so no CRT thread
    // machinery is used here.
    HANDLE thread =
        ::CreateThread(nullptr, 0, &WorkerThread, module, 0, nullptr);
    if (thread != nullptr)
      ::CloseHandle(thread);
  }
  return TRUE;
}
