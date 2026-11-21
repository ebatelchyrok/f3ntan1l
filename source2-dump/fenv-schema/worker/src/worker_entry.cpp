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
#include "rtti_scan.hpp"
#include "schema_walker.hpp"
#include "seh_memory.hpp"
#include "worker_log.hpp"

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

constexpr char kIrFileName[] = "fenv-ir.json";
constexpr char kDoneFileName[] = "fenv-schema-done";
constexpr char kLogName[] = "fenv-schema-worker";

std::string TempPath(const char *file_name) {
  char temp_dir[MAX_PATH] = {};
  if (::GetTempPathA(MAX_PATH, temp_dir) == 0)
    return {};
  return std::string(temp_dir) + file_name;
}

bool WriteTextFile(const std::string &path, const std::string &text) {
  std::FILE *file = std::fopen(path.c_str(), "wb");
  if (file == nullptr)
    return false;
  const std::size_t written = std::fwrite(text.data(), 1, text.size(), file);
  std::fclose(file);
  return written == text.size();
}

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
  const std::string path = TempPath(kDoneFileName);
  if (path.empty())
    return;
  WriteTextFile(path, std::string(status != nullptr ? status : "") + "\n");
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
  const std::string json = fenv::Serialize(ir, /*pretty=*/true);

  const std::string output_path = TempPath(kIrFileName);
  if (output_path.empty() || !WriteTextFile(output_path, json)) {
    fenv::worker::LogLine("failed to write %s", kIrFileName);
    SignalDone("error: cannot write fenv-ir.json");
    fenv::worker::LogShutdown();
    ::FreeLibraryAndExitThread(module, 1);
    return 1;
  }

  char summary[256];
  std::snprintf(
      summary, sizeof(summary),
      "ok modules=%d classes=%d fields=%d statics=%d enums=%d "
      "rtti=%d bytes=%d",
      schema_modules, static_cast<int>(ir.classes.size()),
      static_cast<int>(ir.fields.size()), static_cast<int>(ir.statics.size()),
      static_cast<int>(ir.enums.size()),
      static_cast<int>(ir.rtti_classes.size()), static_cast<int>(json.size()));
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
