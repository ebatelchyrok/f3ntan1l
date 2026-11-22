/**
 * fenv-schema worker — loaded-module enumeration (implementation)
 */
#include "module_list.hpp"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
// clang-format off
#include <Windows.h>
#include <Psapi.h>
// clang-format on

#include <cctype>
#include <cstring>

namespace fenv::worker {

std::vector<LoadedModule> ListLoadedModules() {
  std::vector<LoadedModule> modules;

  HMODULE handles[1024] = {};
  DWORD needed = 0;
  if (!::EnumProcessModules(::GetCurrentProcess(), handles, sizeof(handles),
                            &needed)) {
    return modules;
  }

  const DWORD count = needed / sizeof(HMODULE);
  if (count > (sizeof(handles) / sizeof(handles[0])))
    return modules;

  modules.reserve(count);
  for (DWORD index = 0; index < count; ++index) {
    char name[MAX_PATH] = {};
    if (::GetModuleBaseNameA(::GetCurrentProcess(), handles[index], name,
                             MAX_PATH) == 0) {
      continue;
    }

    char path[MAX_PATH] = {};
    ::GetModuleFileNameA(handles[index], path, MAX_PATH);

    MODULEINFO info = {};
    if (!::GetModuleInformation(::GetCurrentProcess(), handles[index], &info,
                                sizeof(info))) {
      continue;
    }

    LoadedModule module;
    module.name = name;
    module.path = path;
    module.base = reinterpret_cast<std::uintptr_t>(info.lpBaseOfDll);
    module.size = static_cast<std::size_t>(info.SizeOfImage);
    modules.push_back(std::move(module));
  }

  return modules;
}

const LoadedModule *FindLoadedModule(const std::vector<LoadedModule> &modules,
                                     const char *name) {
  if (name == nullptr || *name == '\0')
    return nullptr;
  const std::size_t length = std::strlen(name);
  for (const LoadedModule &module : modules) {
    if (module.name.size() != length)
      continue;
    bool equal = true;
    for (std::size_t i = 0; i < length && equal; ++i) {
      equal = std::tolower(static_cast<unsigned char>(module.name[i])) ==
              std::tolower(static_cast<unsigned char>(name[i]));
    }
    if (equal)
      return &module;
  }
  return nullptr;
}

bool IsSystemModulePath(const std::string &path) {
  std::string lowered;
  lowered.reserve(path.size());
  for (char c : path)
    lowered.push_back(
        static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
  return lowered.find("\\windows\\") != std::string::npos;
}

} // namespace fenv::worker
